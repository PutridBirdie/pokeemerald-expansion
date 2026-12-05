#ifndef GUARD_GACHA_MENU_H
#define GUARD_GACHA_MENU_H

// Gacha pull menu — one shared screen for every gacha machine (lab starter,
// hub Common/Uncommon/Rare/Ultra-Rare, Oldale Common).
//
// Opened from a map script with:
//     setvar VAR_0x8004, GACHA_POOL_<X>
//     special ShowGachaMenu
// (ShowGachaMenu is registered waitstate=1, so the script blocks until the
// menu closes and calls ScriptContext_Enable().)
//
// gSpecialVar_Result contract (read by the script as VAR_RESULT):
//     0 = the player left without pulling anything
//     1 = at least one mon was successfully pulled this session
//
// Pools, token types and pull costs live in src/gacha_menu.c. A pull costs
// 1 token of that machine's type and gives a level-5 mon, exactly like the
// old script-only givemon flow. A token is spent only when its pull
// succeeds (MON_CANT_GIVE spends nothing and stops the batch).

// Pool ids live in include/constants/gacha.h (shared with the map
// scripts via data/event_scripts.s) — 0=STARTERS, 1=COMMON, 2=UNCOMMON,
// 3=RARE, 4=ULTRA_RARE.
#include "constants/gacha.h"

void ShowGachaMenu(void);

#endif // GUARD_GACHA_MENU_H
