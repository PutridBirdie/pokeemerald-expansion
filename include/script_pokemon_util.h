#ifndef GUARD_SCRIPT_POKEMON_UTIL_H
#define GUARD_SCRIPT_POKEMON_UTIL_H

u32 ScriptGiveMon(enum Species species, u8 level, enum Item item);
u8 ScriptGiveEgg(enum Species species);
u32 CountPartyEggs(void);
u32 CountPartyDistinctTypes(void);
void RemoveSelectedPartyMon(void);
void RemovePartyMonBySpecies(void);
u32 AddFountainFriendship(void);
u32 GetSelectedMonEvolutionStage(void);
void SetSelectedMonPokedexCaught(void);
u32 GiveBirchResearchReward(void);
u32 CheckPartyHasSpeciesEgg(void);
u32 GetHeaviestPartyMonWeight(void);
u32 CheckPartyHasSpeciesMon(void);
void CreateWildMonFromVars(void);
void CreateScriptedWildMon(enum Species species, u8 level, enum Item item);
void CreateScriptedDoubleWildMon(enum Species species, u8 level, enum Item item, enum Species species2, u8 level2, enum Item item2);
void ScriptSetMonMoveSlot(u8 monIndex, enum Move move, enum MoveSlot slot);
void ReducePlayerPartyToSelectedMons(void);
void HealPlayerParty(void);
void Script_GetChosenMonOffensiveEVs(void);
void Script_GetChosenMonDefensiveEVs(void);
void Script_GetChosenMonOffensiveIVs(void);
void Script_GetChosenMonDefensiveIVs(void);
u32 ScriptGiveMonParameterized(u8 side, u8 slot, struct PokemonTemplate *monTemplate);
u8 HasEnoughMonsForDoubleBattle2(void);

#endif // GUARD_SCRIPT_POKEMON_UTIL_H
