#include "global.h"
#include "event_data.h"
#include "pokedex.h"

#define SPECIAL_FLAGS_SIZE  (NUM_SPECIAL_FLAGS / 8)  // 8 flags per byte
#define TEMP_FLAGS_SIZE     (NUM_TEMP_FLAGS / 8)
#define DAILY_FLAGS_SIZE    (NUM_DAILY_FLAGS / 8)
#define TEMP_VARS_SIZE      (NUM_TEMP_VARS * 2)      // 1/2 var per byte

EWRAM_DATA u16 gSpecialVar_0x8000 = 0;
EWRAM_DATA u16 gSpecialVar_0x8001 = 0;
EWRAM_DATA u16 gSpecialVar_0x8002 = 0;
EWRAM_DATA u16 gSpecialVar_0x8003 = 0;
EWRAM_DATA u16 gSpecialVar_0x8004 = 0;
EWRAM_DATA u16 gSpecialVar_0x8005 = 0;
EWRAM_DATA u16 gSpecialVar_0x8006 = 0;
EWRAM_DATA u16 gSpecialVar_0x8007 = 0;
EWRAM_DATA u16 gSpecialVar_0x8008 = 0;
EWRAM_DATA u16 gSpecialVar_0x8009 = 0;
EWRAM_DATA u16 gSpecialVar_0x800A = 0;
EWRAM_DATA u16 gSpecialVar_0x800B = 0;
EWRAM_DATA u16 gSpecialVar_Result = 0;
EWRAM_DATA u16 gSpecialVar_LastTalked = 0;
EWRAM_DATA u16 gSpecialVar_Facing = 0;
EWRAM_DATA u16 gSpecialVar_MonBoxId = 0;
EWRAM_DATA u16 gSpecialVar_MonBoxPos = 0;
EWRAM_DATA u16 gSpecialVar_Unused_0x8014 = 0;
EWRAM_DATA static u8 sSpecialFlags[SPECIAL_FLAGS_SIZE] = {0};

#if TESTING
#define TEST_FLAGS_SIZE     1
#define TEST_VARS_SIZE      8
EWRAM_DATA static u8 sTestFlags[TEST_FLAGS_SIZE] = {0};
EWRAM_DATA static u16 sTestVars[TEST_VARS_SIZE] = {0};
#endif // TESTING

extern u16 *const gSpecialVars[];

const u16 gBadgeFlags[NUM_BADGES] =
{
    FLAG_BADGE01_GET,
    FLAG_BADGE02_GET,
    FLAG_BADGE03_GET,
    FLAG_BADGE04_GET,
    FLAG_BADGE05_GET,
    FLAG_BADGE06_GET,
    FLAG_BADGE07_GET,
    FLAG_BADGE08_GET,
};

void InitEventData(void)
{
    memset(gSaveBlock1Ptr->flags, 0, sizeof(gSaveBlock1Ptr->flags));
    memset(gSaveBlock1Ptr->vars, 0, sizeof(gSaveBlock1Ptr->vars));
    memset(sSpecialFlags, 0, sizeof(sSpecialFlags));
}

void ClearTempFieldEventData(void)
{
    memset(&gSaveBlock1Ptr->flags[TEMP_FLAGS_START / 8], 0, TEMP_FLAGS_SIZE);
    memset(&gSaveBlock1Ptr->vars[TEMP_VARS_START - VARS_START], 0, TEMP_VARS_SIZE);
    FlagClear(FLAG_SYS_ENC_UP_ITEM);
    FlagClear(FLAG_SYS_ENC_DOWN_ITEM);
    FlagClear(FLAG_SYS_USE_STRENGTH);
    FlagClear(FLAG_SYS_CTRL_OBJ_DELETE);
    FlagClear(FLAG_NURSE_UNION_ROOM_REMINDER);
}

void ClearDailyFlags(void)
{
    memset(&gSaveBlock1Ptr->flags[DAILY_FLAGS_START / 8], 0, DAILY_FLAGS_SIZE);
}

void DisableNationalPokedex(void)
{
    u16 *nationalDexVar = GetVarPointer(VAR_NATIONAL_DEX);
    gSaveBlock2Ptr->pokedex.nationalMagic = 0;
    *nationalDexVar = 0;
    FlagClear(FLAG_SYS_NATIONAL_DEX);
}

void EnableNationalPokedex(void)
{
    u16 *nationalDexVar = GetVarPointer(VAR_NATIONAL_DEX);
    gSaveBlock2Ptr->pokedex.nationalMagic = 0xDA;
    *nationalDexVar = 0x302;
    FlagSet(FLAG_SYS_NATIONAL_DEX);
    gSaveBlock2Ptr->pokedex.mode = DEX_MODE_NATIONAL;
    gSaveBlock2Ptr->pokedex.order = 0;
    ResetPokedexScrollPositions();
}

bool32 IsNationalPokedexEnabled(void)
{
    if (gSaveBlock2Ptr->pokedex.nationalMagic == 0xDA && VarGet(VAR_NATIONAL_DEX) == 0x302 && FlagGet(FLAG_SYS_NATIONAL_DEX))
        return TRUE;
    else
        return FALSE;
}

bool32 IsMysteryEventEnabled(void)
{
    return FlagGet(FLAG_SYS_MYSTERY_EVENT_ENABLE);
}

bool32 IsMysteryGiftEnabled(void)
{
    return FlagGet(FLAG_SYS_MYSTERY_GIFT_ENABLE);
}

void ClearMysteryGiftFlags(void)
{
    FlagClear(FLAG_MYSTERY_GIFT_DONE);
    FlagClear(FLAG_MYSTERY_GIFT_1);
    FlagClear(FLAG_MYSTERY_GIFT_2);
    FlagClear(FLAG_MYSTERY_GIFT_3);
    FlagClear(FLAG_MYSTERY_GIFT_4);
    FlagClear(FLAG_MYSTERY_GIFT_5);
    FlagClear(FLAG_MYSTERY_GIFT_6);
    FlagClear(FLAG_MYSTERY_GIFT_7);
    FlagClear(FLAG_MYSTERY_GIFT_8);
    FlagClear(FLAG_MYSTERY_GIFT_9);
    FlagClear(FLAG_MYSTERY_GIFT_10);
    FlagClear(FLAG_MYSTERY_GIFT_11);
    FlagClear(FLAG_MYSTERY_GIFT_12);
    FlagClear(FLAG_MYSTERY_GIFT_13);
    FlagClear(FLAG_MYSTERY_GIFT_14);
    FlagClear(FLAG_MYSTERY_GIFT_15);
}

void ClearMysteryGiftVars(void)
{
    VarSet(VAR_GIFT_PICHU_SLOT, 0);
    VarSet(VAR_GIFT_UNUSED_1, 0); // also zeroes VAR_STORM_RIDGE_BOSS_DAY (0x40DE alias)
    VarSet(VAR_MOSSDEEP_EGG_SUPER, 0); // was VAR_GIFT_UNUSED_2
    VarSet(VAR_QUARRY_BOSS_DAY, 0); // was VAR_GIFT_UNUSED_3
    VarSet(VAR_SOOTOPOLIS_EGG_STOCK_DAY, 0); // was VAR_GIFT_UNUSED_4
    VarSet(VAR_SOOTOPOLIS_EGG_COMMON, 0); // was VAR_GIFT_UNUSED_5
    VarSet(VAR_SOOTOPOLIS_EGG_UNCOMMON, 0); // was VAR_GIFT_UNUSED_6
    VarSet(VAR_SOOTOPOLIS_EGG_RARE, 0); // was VAR_GIFT_UNUSED_7
    VarSet(VAR_MIRE_FLOOR, 0);
    VarSet(VAR_MIRE_FLOOR_COUNT, 0);
    VarSet(VAR_MIRE_FLOOR_BOSS, 0);
    VarSet(VAR_QUARRY_FLOOR, 0);
    VarSet(VAR_QUARRY_FLOOR_COUNT, 0);
    VarSet(VAR_QUARRY_FLOOR_BOSS, 0);
    VarSet(VAR_COVES_FLOOR, 0);
    VarSet(VAR_COVES_FLOOR_COUNT, 0);
    VarSet(VAR_COVES_FLOOR_BOSS, 0);
    VarSet(VAR_RIDGE_FLOOR, 0);
    VarSet(VAR_RIDGE_FLOOR_COUNT, 0);
    VarSet(VAR_RIDGE_FLOOR_BOSS, 0);
    VarSet(VAR_MIRE_HATCH_QUEST, 0);
    VarSet(VAR_QUARRY_DELIVERY_QUEST, 0);
    VarSet(VAR_COVES_FEEBAS_QUEST, 0);
    VarSet(VAR_RIDGE_REMATCH_QUEST, 0);
    VarSet(VAR_NOTES_QUEST, 0);
    VarSet(VAR_AIDE_TEST_QUEST, 0);
    VarSet(VAR_VANISHED_EGG_QUEST, 0);
    VarSet(VAR_EGG_MERCHANT_QUEST, 0);
    VarSet(VAR_RUSTBORO_TUNNEL_QUEST, 0);
    VarSet(VAR_RUSTBORO_MACHINE_QUEST, 0);
    VarSet(VAR_RUSTBORO_NIGHT_SHIFT_QUEST, 0);
    VarSet(VAR_RUSTBORO_FOSSIL_QUEST, 0);
    VarSet(VAR_MAY_BREAKIN_STATE, 0);
    VarSet(VAR_DEWFORD_GAUNTLET_QUEST, 0);
    VarSet(VAR_DEWFORD_RIDDLE_QUEST, 0);
    VarSet(VAR_DEWFORD_LEDGER_QUEST, 0);
    VarSet(VAR_DEWFORD_LOAD_QUEST, 0);
    VarSet(VAR_SLATEPORT_HAGGLE_QUEST, 0);
    VarSet(VAR_SLATEPORT_WATCH_QUEST, 0);
    VarSet(VAR_MAUVILLE_WAGER_QUEST, 0);
    VarSet(VAR_MAUVILLE_RACE_QUEST, 0);
    VarSet(VAR_MAUVILLE_MACHINE_QUEST, 0);
    VarSet(VAR_MAUVILLE_POWER_QUEST, 0);
    VarSet(VAR_LAVARIDGE_NURSE_QUEST, 0);
    VarSet(VAR_LAVARIDGE_TRAIL_QUEST, 0);
    VarSet(VAR_LAVARIDGE_COAL_QUEST, 0);
    VarSet(VAR_LAVARIDGE_FURNACE_QUEST, 0);
    VarSet(VAR_PETALBURG_ESCORT_QUEST, 0);
    VarSet(VAR_PETALBURG_FISHING_QUEST, 0);
    VarSet(VAR_PETALBURG_SCHOOL_QUEST, 0);
    VarSet(VAR_PETALBURG_WOODS_QUEST, 0);
    VarSet(VAR_VERDANTURF_WINDMILL_QUEST, 0);
    VarSet(VAR_VERDANTURF_JUDGE_QUEST, 0);
    VarSet(VAR_FALLARBOR_METEOR_QUEST, 0);
    VarSet(VAR_FALLARBOR_METEOR_COUNT, 0);
    VarSet(VAR_FALLARBOR_DIG_QUEST, 0);
    VarSet(VAR_FORTREE_GARDEN_QUEST, 0);
    VarSet(VAR_FORTREE_HIDEOUT_QUEST, 0);
    VarSet(VAR_FORTREE_LEDGER_QUEST, 0);
    VarSet(VAR_FORTREE_THIEF_QUEST, 0);
    VarSet(VAR_FORTREE_GARDEN_DAY, 0);
    VarSet(VAR_LILYCOVE_AUCTION_QUEST, 0);
    VarSet(VAR_LILYCOVE_DONATION_QUEST, 0);
    VarSet(VAR_MOSSDEEP_TOUR_QUEST, 0);
    VarSet(VAR_MOSSDEEP_MIND_QUEST, 0);
    VarSet(VAR_MOSSDEEP_ROCK_QUEST, 0);
    VarSet(VAR_MOSSDEEP_FLOOR_QUEST, 0);
    VarSet(VAR_SOOTOPOLIS_DIVE_QUEST, 0);
    VarSet(VAR_SOOTOPOLIS_BAKE_QUEST, 0);
    VarSet(VAR_SOOTOPOLIS_SPONSOR_QUEST, 0);
    VarSet(VAR_SOOTOPOLIS_SPONSOR_SPECIES, 0);
    VarSet(VAR_SOOTOPOLIS_WATCHER_QUEST, 0);
    VarSet(VAR_PACIFIDLOG_BOTTLE_QUEST, 0);
    VarSet(VAR_PACIFIDLOG_WAILMER_QUEST, 0);
    VarSet(VAR_EVERGRANDE_TRIAL_QUEST, 0);
    VarSet(VAR_EVERGRANDE_GUESTBOOK_QUEST, 0);
    VarSet(VAR_EVERGRANDE_ADVICE, 0);
    FlagClear(FLAG_VANISHED_EGG_ASKED_GIRL);
    FlagClear(FLAG_VANISHED_EGG_ASKED_WATCHER);
    FlagClear(FLAG_HIDE_RUSTURF_TUNNEL_NESTER_1);
    FlagClear(FLAG_HIDE_RUSTURF_TUNNEL_NESTER_2);
    FlagClear(FLAG_HIDE_RUSTURF_TUNNEL_NESTER_3);
    FlagClear(FLAG_HIDE_RUSTBORO_CITY_FOSSIL_SUSPECT);
    FlagClear(FLAG_HIDE_RUSTBORO_CITY_FOSSIL_STRANGER);
}

void DisableResetRTC(void)
{
    VarSet(VAR_RESET_RTC_ENABLE, 0);
    FlagClear(FLAG_SYS_RESET_RTC_ENABLE);
}

void EnableResetRTC(void)
{
    VarSet(VAR_RESET_RTC_ENABLE, 0x920);
    FlagSet(FLAG_SYS_RESET_RTC_ENABLE);
}

bool32 CanResetRTC(void)
{
    if (FlagGet(FLAG_SYS_RESET_RTC_ENABLE) && VarGet(VAR_RESET_RTC_ENABLE) == 0x920)
        return TRUE;
    else
        return FALSE;
}

u16 *GetVarPointer(u16 id)
{
    if (id < VARS_START)
        return NULL;
    else if (id < SPECIAL_VARS_START)
        return &gSaveBlock1Ptr->vars[id - VARS_START];
#if TESTING
    else if (id >= TESTING_VARS_START)
        return &sTestVars[id - TESTING_VARS_START];
#endif // TESTING
    else
        return gSpecialVars[id - SPECIAL_VARS_START];
}

u16 VarGet(u16 id)
{
    u16 *ptr = GetVarPointer(id);
    if (!ptr)
        return id;
    return *ptr;
}

u16 VarGetIfExist(u16 id)
{
    u16 *ptr = GetVarPointer(id);
    if (!ptr)
        return 65535;
    return *ptr;
}

bool8 VarSet(u16 id, u16 value)
{
    u16 *ptr = GetVarPointer(id);
    if (!ptr)
        return FALSE;
    *ptr = value;
    return TRUE;
}

u16 VarGetObjectEventGraphicsId(u8 id)
{
    return VarGet(VAR_OBJ_GFX_ID_0 + id);
}

u8 *GetFlagPointer(u16 id)
{
    if (id == 0)
        return NULL;
    else if (id < SPECIAL_FLAGS_START)
        return &gSaveBlock1Ptr->flags[id / 8];
#if TESTING
    else if (id >= TESTING_FLAGS_START)
        return &sTestFlags[(id - TESTING_FLAGS_START) / 8];
#endif // TESTING
    else
        return &sSpecialFlags[(id - SPECIAL_FLAGS_START) / 8];
}

u8 FlagSet(u16 id)
{
    u8 *ptr = GetFlagPointer(id);
    if (ptr)
        *ptr |= 1 << (id & 7);
    return 0;
}

u8 FlagToggle(u16 id)
{
    u8 *ptr = GetFlagPointer(id);
    if (ptr)
        *ptr ^= 1 << (id & 7);
    return 0;
}

u8 FlagClear(u16 id)
{
    u8 *ptr = GetFlagPointer(id);
    if (ptr)
        *ptr &= ~(1 << (id & 7));
    return 0;
}

bool8 FlagGet(u16 id)
{
    u8 *ptr = GetFlagPointer(id);

    if (!ptr)
        return FALSE;

    if (!(((*ptr) >> (id & 7)) & 1))
        return FALSE;

    return TRUE;
}
