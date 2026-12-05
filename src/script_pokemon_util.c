#include "global.h"
#include "battle.h"
#include "battle_gfx_sfx_util.h"
#include "berry.h"
#include "caps.h"
#include "data.h"
#include "daycare.h"
#include "decompress.h"
#include "event_data.h"
#include "field_specials.h"
#include "international_string_util.h"
#include "item.h"
#include "link.h"
#include "link_rfu.h"
#include "main.h"
#include "menu.h"
#include "overworld.h"
#include "ow_abilities.h"
#include "palette.h"
#include "party_menu.h"
#include "pokedex.h"
#include "pokemon.h"
#include "pokemon_storage_system.h"
#include "random.h"
#include "random_mon_generation.h"
#include "script.h"
#include "sprite.h"
#include "string_util.h"
#include "tv.h"
#include "wild_encounter.h"
#include "constants/abilities.h"
#include "constants/items.h"
#include "constants/battle_frontier.h"

static void CB2_ReturnFromChooseHalfParty(void);
static void CB2_ReturnFromChooseBattleFrontierParty(void);
static void HealPlayerBoxes(void);

void HealPlayerParty(void)
{
    u32 i;
    for (i = 0; i < gPartiesCount[B_TRAINER_PLAYER]; i++)
        HealPokemon(&gParties[B_TRAINER_PLAYER][i]);
    if (OW_PC_HEAL >= GEN_8)
        HealPlayerBoxes();

    // Recharge Tera Orb, if possible.
    if (!IsTeraOrbCharged() && HasPlayerUnlockedGimmick(GIMMICK_TERA))
        FlagSet(B_FLAG_TERA_ORB_CHARGED);
}

static void HealPlayerBoxes(void)
{
    int boxId, boxPosition;
    struct BoxPokemon *boxMon;

    for (boxId = 0; boxId < TOTAL_BOXES_COUNT; boxId++)
    {
        for (boxPosition = 0; boxPosition < IN_BOX_COUNT; boxPosition++)
        {
            boxMon = &gPokemonStoragePtr->boxes[boxId][boxPosition];
            if (GetBoxMonData(boxMon, MON_DATA_SANITY_HAS_SPECIES))
                HealBoxPokemon(boxMon);
        }
    }
}

u8 ScriptGiveEgg(enum Species species)
{
    struct Pokemon mon;
    u8 isEgg;

    CreateEgg(&mon, species, TRUE);
    isEgg = TRUE;
    SetMonData(&mon, MON_DATA_IS_EGG, &isEgg);

    return GiveCapturedMonToPlayer(&mon);
}

// Buyer hack (Oldale Mart): how many eggs are in the player's party.
// Called from script as: specialvar VAR_RESULT, CountPartyEggs
u32 CountPartyEggs(void)
{
    u32 i;
    u32 count = 0;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        if (GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_IS_EGG))
            count++;
    }
    return count;
}

// Petalburg School Visit + Ever Grande Veteran's Trial: how many distinct
// types are in the player's party. Counts primary + secondary types, each
// once, over hatched party members (eggs don't count). Returns 0-18.
// Called from script as: specialvar VAR_RESULT, CountPartyDistinctTypes
// NOTE (5 Dec 2026): this counts secondary types too, so the Ever Grande
// trial (5+ distinct types) can pass with fewer than 5 distinct primary
// types. That is the shared Petalburg version, by design.
u32 CountPartyDistinctTypes(void)
{
    u32 i;
    u32 count = 0;
    bool8 seen[NUMBER_OF_MON_TYPES] = {FALSE};

    for (i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];
        if (GetMonData(mon, MON_DATA_SANITY_HAS_SPECIES)
            && !GetMonData(mon, MON_DATA_IS_EGG))
        {
            enum Species species = GetMonData(mon, MON_DATA_SPECIES);
            enum Type type1 = GetSpeciesType(species, 0);
            enum Type type2 = GetSpeciesType(species, 1);

            if (type1 != TYPE_NONE && !seen[type1])
            {
                seen[type1] = TRUE;
                count++;
            }
            if (type2 != TYPE_NONE && type2 != type1 && !seen[type2])
            {
                seen[type2] = TRUE;
                count++;
            }
        }
    }
    return count;
}

// Buyer hack (Oldale Mart): remove the party mon in gSpecialVar_0x8004
// (the slot picked with ChoosePartyMon), then close the gap in the party.
void RemoveSelectedPartyMon(void)
{
    ZeroMonData(&gParties[B_TRAINER_PLAYER][gSpecialVar_0x8004]);
    CompactPartySlots();
    CalculatePlayerPartyCount();
}

// Fountain hack (Central Hub): +30 friendship for every hatched Pokemon
// in the party. Called from script as: specialvar VAR_RESULT, AddFountainFriendship
// Returns how many Pokemon were boosted (0 if the party is all eggs).
// The once-per-day check lives in the fountain script (GetLocalDayCount).
#define FOUNTAIN_FRIENDSHIP_BOOST 30
u32 AddFountainFriendship(void)
{
    u32 i;
    u32 count = 0;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];
        if (GetMonData(mon, MON_DATA_SANITY_HAS_SPECIES)
            && !GetMonData(mon, MON_DATA_IS_EGG))
        {
            s32 friendship = GetMonData(mon, MON_DATA_FRIENDSHIP, 0);
            friendship += FOUNTAIN_FRIENDSHIP_BOOST;
            if (friendship > MAX_FRIENDSHIP)
                friendship = MAX_FRIENDSHIP;
            SetMonData(mon, MON_DATA_FRIENDSHIP, &friendship);
            count++;
        }
    }
    return count;
}

// TODO verify that this is really always the same output as the script special variant
u8 HasEnoughMonsForDoubleBattle2(void)
{
    return GetMonsStateToDoubles() == PLAYER_HAS_TWO_USABLE_MONS;
}

void HasEnoughMonsForDoubleBattle(void)
{
    switch (GetMonsStateToDoubles())
    {
    case PLAYER_HAS_TWO_USABLE_MONS:
        gSpecialVar_Result = PLAYER_HAS_TWO_USABLE_MONS;
        break;
    case PLAYER_HAS_ONE_MON:
        gSpecialVar_Result = PLAYER_HAS_ONE_MON;
        break;
    case PLAYER_HAS_ONE_USABLE_MON:
        gSpecialVar_Result = PLAYER_HAS_ONE_USABLE_MON;
        break;
    }
}

static bool32 CheckPartyMonHasHeldItem(enum Item item)
{
    int i;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        enum Species species = GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_SPECIES_OR_EGG);
        if (species != SPECIES_NONE && species != SPECIES_EGG && GetMonData(&gParties[B_TRAINER_PLAYER][i], MON_DATA_HELD_ITEM) == item)
            return TRUE;
    }
    return FALSE;
}

bool8 DoesPartyHaveEnigmaBerry(void)
{
    bool8 hasItem = CheckPartyMonHasHeldItem(ITEM_ENIGMA_BERRY_E_READER);
    if (hasItem == TRUE)
        GetBerryNameByBerryType(BERRY_ID_ENGIMA_E_READER, gStringVar1);

    return hasItem;
}

void CreateScriptedWildMon(enum Species species, u8 level, enum Item item)
{
    u8 heldItem[2];

    ZeroEnemyPartyMons();
    u32 personality = GetMonPersonality(species,
        GetSynchronizedGender(STATIC_WILDMON_ORIGIN, species),
        GetSynchronizedNature(STATIC_WILDMON_ORIGIN, species),
        RANDOM_UNOWN_LETTER);
    CreateMonWithIVs(&gParties[B_TRAINER_OPPONENT_A][0], species, level, personality, OTID_STRUCT_PLAYER_ID, USE_RANDOM_IVS);
    GiveMonInitialMoveset(&gParties[B_TRAINER_OPPONENT_A][0]);
    if (item)
    {
        heldItem[0] = item;
        heldItem[1] = item >> 8;
        SetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_HELD_ITEM, heldItem);
    }
}
void CreateScriptedDoubleWildMon(enum Species species1, u8 level1, enum Item item1, enum Species species2, u8 level2, enum Item item2)
{
    u8 heldItem1[2];
    u8 heldItem2[2];

    ZeroEnemyPartyMons();
    u32 personality = GetMonPersonality(species1,
        GetSynchronizedGender(STATIC_WILDMON_ORIGIN, species1),
        GetSynchronizedNature(STATIC_WILDMON_ORIGIN, species1),
        RANDOM_UNOWN_LETTER);
    CreateMonWithIVs(&gParties[B_TRAINER_OPPONENT_A][0], species1, level1, personality, OTID_STRUCT_PLAYER_ID, USE_RANDOM_IVS);
    GiveMonInitialMoveset(&gParties[B_TRAINER_OPPONENT_A][0]);
    if (item1)
    {
        heldItem1[0] = item1;
        heldItem1[1] = item1 >> 8;
        SetMonData(&gParties[B_TRAINER_OPPONENT_A][0], MON_DATA_HELD_ITEM, heldItem1);
    }

    personality = GetMonPersonality(species2,
        GetSynchronizedGender(STATIC_WILDMON_ORIGIN, species2),
        GetSynchronizedNature(STATIC_WILDMON_ORIGIN, species2),
        RANDOM_UNOWN_LETTER);
    CreateMonWithIVs(&gParties[B_TRAINER_OPPONENT_A][1], species2, level2, personality, OTID_STRUCT_PLAYER_ID, USE_RANDOM_IVS);
    GiveMonInitialMoveset(&gParties[B_TRAINER_OPPONENT_A][1]);
    if (item2)
    {
        heldItem2[0] = item2;
        heldItem2[1] = item2 >> 8;
        SetMonData(&gParties[B_TRAINER_OPPONENT_A][1], MON_DATA_HELD_ITEM, heldItem2);
    }
}

void ScriptSetMonMoveSlot(u8 monIndex, enum Move move, enum MoveSlot slot)
{
// Allows monIndex to go out of bounds of gParties[B_TRAINER_PLAYER]. Doesn't occur in vanilla
#ifdef BUGFIX
    if (monIndex >= PARTY_SIZE)
#else
    if (monIndex > PARTY_SIZE)
#endif
        monIndex = gPartiesCount[B_TRAINER_PLAYER] - 1;

    SetMonMoveSlot(&gParties[B_TRAINER_PLAYER][monIndex], move, slot);
}

// Note: When control returns to the event script, gSpecialVar_Result will be
// TRUE if the party selection was successful.
void ChoosePartyForBattle(void)
{
    gMain.savedCallback = CB2_ReturnFromChooseHalfParty;
    VarSet(VAR_FRONTIER_FACILITY, FACILITY_MULTI_OR_EREADER);
    InitChoosePartyForBattle(0);
}

static void CB2_ReturnFromChooseHalfParty(void)
{
    switch (gSelectedOrderFromParty[0])
    {
    case 0:
        gSpecialVar_Result = FALSE;
        break;
    default:
        gSpecialVar_Result = TRUE;
        break;
    }

    SetMainCallback2(CB2_ReturnToFieldContinueScriptPlayMapMusic);
}

void ChoosePartyForBattleFrontier(void)
{
    gMain.savedCallback = CB2_ReturnFromChooseBattleFrontierParty;
    InitChoosePartyForBattle(gSpecialVar_0x8004 + 1);
}

static void CB2_ReturnFromChooseBattleFrontierParty(void)
{
    switch (gSelectedOrderFromParty[0])
    {
    case 0:
        gSpecialVar_Result = FALSE;
        break;
    default:
        gSpecialVar_Result = TRUE;
        break;
    }

    SetMainCallback2(CB2_ReturnToFieldContinueScriptPlayMapMusic);
}

void ReducePlayerPartyToSelectedMons(void)
{
    // No selected party order present - return early
    if (gSelectedOrderFromParty[0] == 0)
    {
        CalculatePlayerPartyCount();
        return;
    }

    struct Pokemon party[PARTY_SIZE];

    CpuFill32(0, party, sizeof party);

    // copy the selected Pokémon according to the order.
    for (enum PartySlot i = 0; i < PARTY_SIZE; i++)
    {
        if (gSelectedOrderFromParty[i]) // as long as the order keeps going (did the player select 1 mon? 2? 3?), do not stop
        {
            party[i] = gParties[B_TRAINER_PLAYER][gSelectedOrderFromParty[i] - 1]; // index is 0 based, not literal
        }
    }

    CpuFill32(0, gParties[B_TRAINER_PLAYER], sizeof gParties[B_TRAINER_PLAYER]);

    // overwrite with the order copied to.
    for (enum PartySlot i = 0; i < PARTY_SIZE; i++)
    {
        gParties[B_TRAINER_PLAYER][i] = party[i];
    }

    CalculatePlayerPartyCount();
}

void CanHyperTrain(struct ScriptContext *ctx)
{
    u32 stat = ScriptReadByte(ctx);
    u32 partyIndex = VarGet(ScriptReadHalfword(ctx));

    Script_RequestEffects(SCREFF_V1);

    assertf(stat < NUM_STATS, "invalid stat: %d", stat)
    {
        gSpecialVar_Result = FALSE;
        return;
    }

    CalculatePlayerPartyCount();
    assertf(partyIndex < gPartiesCount[B_TRAINER_PLAYER], "invalid party index: %d", partyIndex)
    {
        gSpecialVar_Result = FALSE;
        return;
    }

    if (!GetMonData(&gParties[B_TRAINER_PLAYER][partyIndex], MON_DATA_HYPER_TRAINED_HP + stat)
     && GetMonData(&gParties[B_TRAINER_PLAYER][partyIndex], MON_DATA_HP_IV + stat) < MAX_PER_STAT_IVS)
    {
        gSpecialVar_Result = TRUE;
    }
    else
    {
        gSpecialVar_Result = FALSE;
    }
}

void HyperTrain(struct ScriptContext *ctx)
{
    u32 stat = ScriptReadByte(ctx);
    u32 partyIndex = VarGet(ScriptReadHalfword(ctx));

    Script_RequestEffects(SCREFF_V1 | SCREFF_SAVE);

    assertf(stat < NUM_STATS, "invalid stat: %d", stat)
    {
        return;
    }

    CalculatePlayerPartyCount();
    assertf(partyIndex < gPartiesCount[B_TRAINER_PLAYER], "invalid party index: %d", partyIndex)
    {
        return;
    }

    bool32 data = TRUE;
    SetMonData(&gParties[B_TRAINER_PLAYER][partyIndex], MON_DATA_HYPER_TRAINED_HP + stat, &data);
    CalculateMonStats(&gParties[B_TRAINER_PLAYER][partyIndex]);
}

void HasGigantamaxFactor(struct ScriptContext *ctx)
{
    u32 partyIndex = VarGet(ScriptReadHalfword(ctx));

    Script_RequestEffects(SCREFF_V1);

    if (partyIndex < PARTY_SIZE)
        gSpecialVar_Result = GetMonData(&gParties[B_TRAINER_PLAYER][partyIndex], MON_DATA_GIGANTAMAX_FACTOR);
    else
        gSpecialVar_Result = FALSE;
}

void ToggleGigantamaxFactor(struct ScriptContext *ctx)
{
    u32 partyIndex = VarGet(ScriptReadHalfword(ctx));

    Script_RequestEffects(SCREFF_V1 | SCREFF_SAVE);

    gSpecialVar_Result = FALSE;

    if (partyIndex < PARTY_SIZE)
    {
        bool32 gigantamaxFactor;

        if (gSpeciesInfo[SanitizeSpeciesId(GetMonData(&gParties[B_TRAINER_PLAYER][partyIndex], MON_DATA_SPECIES))].isMythical)
            return;

        gigantamaxFactor = GetMonData(&gParties[B_TRAINER_PLAYER][partyIndex], MON_DATA_GIGANTAMAX_FACTOR);
        gigantamaxFactor = !gigantamaxFactor;
        SetMonData(&gParties[B_TRAINER_PLAYER][partyIndex], MON_DATA_GIGANTAMAX_FACTOR, &gigantamaxFactor);
        gSpecialVar_Result = TRUE;
    }
}

void CheckTeraType(struct ScriptContext *ctx)
{
    u32 partyIndex = VarGet(ScriptReadHalfword(ctx));

    Script_RequestEffects(SCREFF_V1);

    gSpecialVar_Result = TYPE_NONE;

    if (partyIndex < PARTY_SIZE)
        gSpecialVar_Result = GetMonData(&gParties[B_TRAINER_PLAYER][partyIndex], MON_DATA_TERA_TYPE);
}

void SetTeraType(struct ScriptContext *ctx)
{
    enum Type type = ScriptReadByte(ctx);
    u32 partyIndex = VarGet(ScriptReadHalfword(ctx));

    Script_RequestEffects(SCREFF_V1 | SCREFF_SAVE);

    if (type < NUMBER_OF_MON_TYPES && partyIndex < PARTY_SIZE)
        SetMonData(&gParties[B_TRAINER_PLAYER][partyIndex], MON_DATA_TERA_TYPE, &type);
}

/* Creates a Pokemon via script
 * if side/slot are assigned, it will create the mon at the assigned party location
 * if slot == PARTY_SIZE, it will give the mon to first available party or storage slot
 */
u32 ScriptGiveMonParameterized(u8 side, u8 slot, struct PokemonTemplate *monTemplate)
{
    struct Pokemon mon;

    CreateMonFromTemplate(&mon, monTemplate);

    if (side == B_SIDE_PLAYER)
        return GiveScriptedMonToPlayer(&mon, slot);

    assertf(slot < PARTY_SIZE, "invalid slot: %d", slot)
    {
        return MON_CANT_GIVE;
    }
    CopyMon(&gParties[B_TRAINER_OPPONENT_A][slot], &mon, sizeof(struct Pokemon));
    return MON_GIVEN_TO_PARTY;
}

u32 ScriptGiveMon(enum Species species, u8 level, enum Item item)
{
    struct Pokemon mon;
    u8 heldItem[2];

    CreateRandomMon(&mon, species, level);
    if (item)
    {
        heldItem[0] = item;
        heldItem[1] = item >> 8;
        SetMonData(&mon, MON_DATA_HELD_ITEM, heldItem);
    }

    return GiveScriptedMonToPlayer(&mon, PARTY_SIZE);
}

#define PARSE_FLAG(n, default_) (flags & (1 << (n))) ? VarGet(ScriptReadHalfword(ctx)) : (default_)

/* Give or create a mon to either player or opponent
 */

void ScrCmd_createmon(struct ScriptContext *ctx)
{
    u32 i;
    u8 side                   = ScriptReadByte(ctx);
    u8 slot                   = ScriptReadByte(ctx);

    struct PokemonTemplate monTemplate = {0};
    monTemplate.species      = VarGet(ScriptReadHalfword(ctx));
    monTemplate.level        = VarGet(ScriptReadHalfword(ctx));

    u32 flags                 = ScriptReadWord(ctx);
    monTemplate.heldItem     = PARSE_FLAG(0, ITEM_NONE);
    if (flags & (1 << 1))
    {
        monTemplate.ball = VarGet(ScriptReadHalfword(ctx));
        monTemplate.doNotUseDefaultBall = TRUE;
    }
    monTemplate.nature       = PARSE_FLAG(2, NATURE_RANDOM);
    if (flags & (1 << 3))
    {
        monTemplate.abilityNum = VarGet(ScriptReadHalfword(ctx));
        monTemplate.doNotUseDefaultAbility = TRUE;
    }
    monTemplate.gender       = PARSE_FLAG(4, MON_GENDER_RANDOM);

    for (i = 0; i < NUM_STATS; i++)
        monTemplate.evs[i]   = PARSE_FLAG(5 + i, 0);

    for (i = 0; i < NUM_STATS; i++)
        monTemplate.ivs[i]   = PARSE_FLAG(11 + i, USE_RANDOM_IVS);

    for (i = 0; i < MAX_MON_MOVES; i++)
        monTemplate.moves[i] = PARSE_FLAG(17 + i, MOVE_DEFAULT);

    if (flags & (1 << 21))
    {
        monTemplate.isShiny = VarGet(ScriptReadHalfword(ctx));
        monTemplate.doNotUseDefaultShinyness = TRUE;
    }

    monTemplate.gmaxFactor   = PARSE_FLAG(22, FALSE);
    if (flags & (1 << 23))
    {
        monTemplate.teraType = VarGet(ScriptReadHalfword(ctx));
        monTemplate.doNotUseDefaultTeraType = TRUE;
    }
    monTemplate.dmaxLevel    = PARSE_FLAG(24, 0);
    monTemplate.isEgg        = PARSE_FLAG(25, FALSE);
    if (side == B_SIDE_PLAYER)
    {
        Script_RequestEffects(SCREFF_V1 | SCREFF_SAVE);
        monTemplate.origin = GIFTMON_ORIGIN;
    }
    else
    {
        Script_RequestEffects(SCREFF_V1);
        monTemplate.origin = STATIC_WILDMON_ORIGIN;
    }

    monTemplate.ignoreTotalEvCheck = flags >> 26;

    gSpecialVar_Result = ScriptGiveMonParameterized(side, slot, &monTemplate);
}

#undef PARSE_FLAG

void Script_GetChosenMonOffensiveEVs(void)
{
    ConvertIntToDecimalStringN(gStringVar1, GetMonData(&gParties[B_TRAINER_PLAYER][gSpecialVar_0x8004], MON_DATA_ATK_EV), STR_CONV_MODE_LEFT_ALIGN, 3);
    ConvertIntToDecimalStringN(gStringVar2, GetMonData(&gParties[B_TRAINER_PLAYER][gSpecialVar_0x8004], MON_DATA_SPATK_EV), STR_CONV_MODE_LEFT_ALIGN, 3);
    ConvertIntToDecimalStringN(gStringVar3, GetMonData(&gParties[B_TRAINER_PLAYER][gSpecialVar_0x8004], MON_DATA_SPEED_EV), STR_CONV_MODE_LEFT_ALIGN, 3);
}

void Script_GetChosenMonDefensiveEVs(void)
{
    ConvertIntToDecimalStringN(gStringVar1, GetMonData(&gParties[B_TRAINER_PLAYER][gSpecialVar_0x8004], MON_DATA_HP_EV), STR_CONV_MODE_LEFT_ALIGN, 3);
    ConvertIntToDecimalStringN(gStringVar2, GetMonData(&gParties[B_TRAINER_PLAYER][gSpecialVar_0x8004], MON_DATA_DEF_EV), STR_CONV_MODE_LEFT_ALIGN, 3);
    ConvertIntToDecimalStringN(gStringVar3, GetMonData(&gParties[B_TRAINER_PLAYER][gSpecialVar_0x8004], MON_DATA_SPDEF_EV), STR_CONV_MODE_LEFT_ALIGN, 3);
}

void Script_GetChosenMonOffensiveIVs(void)
{
    ConvertIntToDecimalStringN(gStringVar1, GetMonData(&gParties[B_TRAINER_PLAYER][gSpecialVar_0x8004], MON_DATA_ATK_IV), STR_CONV_MODE_LEFT_ALIGN, 3);
    ConvertIntToDecimalStringN(gStringVar2, GetMonData(&gParties[B_TRAINER_PLAYER][gSpecialVar_0x8004], MON_DATA_SPATK_IV), STR_CONV_MODE_LEFT_ALIGN, 3);
    ConvertIntToDecimalStringN(gStringVar3, GetMonData(&gParties[B_TRAINER_PLAYER][gSpecialVar_0x8004], MON_DATA_SPEED_IV), STR_CONV_MODE_LEFT_ALIGN, 3);
}

void Script_GetChosenMonDefensiveIVs(void)
{
    ConvertIntToDecimalStringN(gStringVar1, GetMonData(&gParties[B_TRAINER_PLAYER][gSpecialVar_0x8004], MON_DATA_HP_IV), STR_CONV_MODE_LEFT_ALIGN, 3);
    ConvertIntToDecimalStringN(gStringVar2, GetMonData(&gParties[B_TRAINER_PLAYER][gSpecialVar_0x8004], MON_DATA_DEF_IV), STR_CONV_MODE_LEFT_ALIGN, 3);
    ConvertIntToDecimalStringN(gStringVar3, GetMonData(&gParties[B_TRAINER_PLAYER][gSpecialVar_0x8004], MON_DATA_SPDEF_IV), STR_CONV_MODE_LEFT_ALIGN, 3);
}

void Script_SetStatus1(struct ScriptContext *ctx)
{
    u32 status1 = VarGet(ScriptReadHalfword(ctx));
    u32 slot = VarGet(ScriptReadHalfword(ctx));

    Script_RequestEffects(SCREFF_V1 | SCREFF_SAVE);

    if (slot >= PARTY_SIZE)
    {
        enum Species species;

        for (slot = 0; slot < PARTY_SIZE; slot++)
        {
            species = GetMonData(&gParties[B_TRAINER_PLAYER][slot], MON_DATA_SPECIES);
            if (species != SPECIES_NONE
             && species != SPECIES_EGG
             && GetMonData(&gParties[B_TRAINER_PLAYER][slot], MON_DATA_HP) != 0)
                SetMonData(&gParties[B_TRAINER_PLAYER][slot], MON_DATA_STATUS, &status1);
        }
    }
    else
    {
        SetMonData(&gParties[B_TRAINER_PLAYER][slot], MON_DATA_STATUS, &status1);
    }
}

void Script_SetKO(struct ScriptContext *ctx)
{
    u32 slot = VarGet(ScriptReadHalfword(ctx));

    Script_RequestEffects(SCREFF_V1 | SCREFF_SAVE);

    if (slot < PARTY_SIZE)
    {
        u32 hp = 0;
        SetMonData(&gParties[B_TRAINER_PLAYER][slot], MON_DATA_HP, &hp);
    }
}

void Script_GiveRandomBerry(struct ScriptContext *ctx)
{
    enum BerryId loBerry = ScriptReadByte(ctx);
    enum BerryId hiBerry = ScriptReadByte(ctx);

    gSpecialVar_Result = BerryTypeToItemId(RandomUniform(RNG_RANDOM_BERRY, loBerry, hiBerry));
}

// Birch research hack (lab hand-ins): evolution stage of the selected party
// mon (the slot picked with ChoosePartyMon, in gSpecialVar_0x8004).
// Called from script as: specialvar VAR_RESULT, GetSelectedMonEvolutionStage
// Returns 1 for a base species, 2 for once-evolved, 3 for twice-evolved
// (capped at 3). Stage is counted by walking the pre-evolution chain with
// GetSpeciesPreEvolution.
u32 GetSelectedMonEvolutionStage(void)
{
    enum Species species = GetMonData(&gParties[B_TRAINER_PLAYER][gSpecialVar_0x8004], MON_DATA_SPECIES);
    enum Species preEvolution;
    u32 stage = 1;

    preEvolution = GetSpeciesPreEvolution(species);
    while (preEvolution != SPECIES_NONE && stage < 3)
    {
        stage++;
        preEvolution = GetSpeciesPreEvolution(preEvolution);
    }
    return stage;
}

// Birch research hack: mark the selected party mon's species as caught in
// the POKéDEX. Called from script as: special SetSelectedMonPokedexCaught
// (Belt and braces — hatching already sets this flag; the hand-in
// guarantees it is set for the species being handed over.)
void SetSelectedMonPokedexCaught(void)
{
    enum Species species = GetMonData(&gParties[B_TRAINER_PLAYER][gSpecialVar_0x8004], MON_DATA_SPECIES);
    GetSetPokedexFlag(SpeciesToNationalPokedexNum(species), FLAG_SET_CAUGHT);
}

// Birch research hack: grant the hand-in reward for an evolution stage
// (stage in gSpecialVar_0x8005: 1, 2 or 3). Stage 1 = 1 Common Token +
// 1 random shard; stage 2 = 1 Uncommon Token + 2 random shards; stage 3
// = 1 Rare Token + 3 random shards. Money is paid by the script
// (addmoney takes a literal). Bag space for the token and every shard is
// checked FIRST — if anything does not fit, nothing is given and 0 is
// returned, so the script can refuse and the player keeps the mon.
// Called from script as: specialvar VAR_RESULT, GiveBirchResearchReward
u32 GiveBirchResearchReward(void)
{
    enum Item token;
    enum Item shards[3];
    u32 shardCount;
    u32 i, j;

    switch (gSpecialVar_0x8005)
    {
    case 2:
        token = ITEM_UNCOMMON_TOKEN;
        shardCount = 2;
        break;
    case 3:
        token = ITEM_RARE_TOKEN;
        shardCount = 3;
        break;
    default:
        token = ITEM_COMMON_TOKEN;
        shardCount = 1;
        break;
    }

    for (i = 0; i < shardCount; i++)
    {
        switch (RandomUniform(RNG_NONE, 0, 5))
        {
        case 0:
            shards[i] = ITEM_FIRE_SHARD;
            break;
        case 1:
            shards[i] = ITEM_WATER_SHARD;
            break;
        case 2:
            shards[i] = ITEM_THUNDER_SHARD;
            break;
        case 3:
            shards[i] = ITEM_LEAF_SHARD;
            break;
        case 4:
            shards[i] = ITEM_MOON_SHARD;
            break;
        default:
            shards[i] = ITEM_SUN_SHARD;
            break;
        }
    }

    if (!CheckBagHasSpace(token, 1))
        return 0;

    for (i = 0; i < shardCount; i++)
    {
        u32 count = 0;
        bool32 seenBefore = FALSE;

        for (j = 0; j < i; j++)
        {
            if (shards[j] == shards[i])
                seenBefore = TRUE;
        }
        if (seenBefore)
            continue;
        for (j = i; j < shardCount; j++)
        {
            if (shards[j] == shards[i])
                count++;
        }
        if (!CheckBagHasSpace(shards[i], count))
            return 0;
    }

    AddBagItem(token, 1);
    for (i = 0; i < shardCount; i++)
        AddBagItem(shards[i], 1);
    return 1;
}

// Quest-marker / quest hack: does the party hold a HATCHED mon of the
// species passed in gSpecialVar_0x8004 (set it with
// "setvar VAR_0x8004, SPECIES_X")? Mirrors CheckPartyHasSpeciesEgg
// below, but matches non-egg mons instead of eggs.
// Called from script as: specialvar VAR_RESULT, CheckPartyHasSpeciesMon
// Returns TRUE if such a mon is in the party, FALSE otherwise.
u32 CheckPartyHasSpeciesMon(void)
{
    u32 i;
    u16 species = gSpecialVar_0x8004;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];
        if (GetMonData(mon, MON_DATA_SANITY_HAS_SPECIES)
            && !GetMonData(mon, MON_DATA_IS_EGG)
            && GetMonData(mon, MON_DATA_SPECIES) == species)
            return TRUE;
    }
    return FALSE;
}

// Quest hack: remove the first HATCHED party mon of the species passed
// in gSpecialVar_0x8004, then close the gap in the party. Mirrors
// RemoveSelectedPartyMon above, but finds the mon by species instead
// of by party slot.
// Called from script as: special RemovePartyMonBySpecies
void RemovePartyMonBySpecies(void)
{
    u32 i;
    u16 species = gSpecialVar_0x8004;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];
        if (GetMonData(mon, MON_DATA_SANITY_HAS_SPECIES)
            && !GetMonData(mon, MON_DATA_IS_EGG)
            && GetMonData(mon, MON_DATA_SPECIES) == species)
        {
            ZeroMonData(mon);
            break;
        }
    }
    CompactPartySlots();
    CalculatePlayerPartyCount();
}

// Quest-marker hack: does the party hold an egg of the species passed
// in gSpecialVar_0x8004 (set it with "setvar VAR_0x8004, SPECIES_X")?
// Called from script as: specialvar VAR_RESULT, CheckPartyHasSpeciesEgg
// Returns TRUE if such an egg is in the party, FALSE otherwise.
u32 CheckPartyHasSpeciesEgg(void)
{
    u32 i;
    u16 species = gSpecialVar_0x8004;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];
        if (GetMonData(mon, MON_DATA_SANITY_HAS_SPECIES)
            && GetMonData(mon, MON_DATA_IS_EGG)
            && GetMonData(mon, MON_DATA_SPECIES) == species)
            return TRUE;
    }
    return FALSE;
}

// Dewford "Heavy Load" quest: find the heaviest non-egg Pokémon in the
// player's party and store its weight (hectograms) in VAR_0x8005, so the
// script can compare it against the 50 kg threshold (500 hectograms).
// Eggs are skipped: they have no weight on a winch. Also returns the
// weight, so scripts may use specialvar VAR_RESULT instead.
// Called from script as: special GetHeaviestPartyMonWeight
u32 GetHeaviestPartyMonWeight(void)
{
    u32 i;
    u32 heaviest = 0;

    for (i = 0; i < PARTY_SIZE; i++)
    {
        struct Pokemon *mon = &gParties[B_TRAINER_PLAYER][i];
        u32 weight;
        if (!GetMonData(mon, MON_DATA_SANITY_HAS_SPECIES)
            || GetMonData(mon, MON_DATA_IS_EGG))
            continue;
        weight = GetSpeciesWeight((enum Species)GetMonData(mon, MON_DATA_SPECIES));
        if (weight > heaviest)
            heaviest = weight;
    }
    gSpecialVar_0x8005 = heaviest;
    return heaviest;
}

// Mire dungeon hack: build a scripted wild mon from script vars, so the
// boss level can scale with the dungeon floor (setwildbattle takes a
// literal level only). Species in gSpecialVar_0x8004, level in
// gSpecialVar_0x8005. No held item.
// Called from script as: special CreateWildMonFromVars
void CreateWildMonFromVars(void)
{
    CreateScriptedWildMon((enum Species)gSpecialVar_0x8004, (u8)gSpecialVar_0x8005, ITEM_NONE);
}
