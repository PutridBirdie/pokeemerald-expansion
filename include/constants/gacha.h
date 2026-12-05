#ifndef GUARD_CONSTANTS_GACHA_H
#define GUARD_CONSTANTS_GACHA_H

// Gacha pool ids. Passed to the ShowGachaMenu special in VAR_0x8004 —
// see include/gacha_menu.h for the gSpecialVar_Result contract.
// Shared by the map scripts (data/event_scripts.s) and src/gacha_menu.c,
// so the numbers here and the pools in src/gacha_menu.c must stay in sync.

#define GACHA_POOL_STARTERS   0
#define GACHA_POOL_COMMON     1
#define GACHA_POOL_UNCOMMON   2
#define GACHA_POOL_RARE       3
#define GACHA_POOL_ULTRA_RARE 4
#define GACHA_POOL_COUNT      5

#endif // GUARD_CONSTANTS_GACHA_H
