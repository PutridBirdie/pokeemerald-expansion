@ Storm Ridge dungeon.
@ One reusable floor map (LAYOUT_STORM_RIDGE, same 20x20 donor as the
@ lobby). Floors 1-25 share this map; VAR_RIDGE_FLOOR is the floor counter.
@ Each floor: 9 trainer battles, then the ELECTIVIRE boss, then the stairs.
@ Trainer parties scale in 5 bands (floors 1-5, 6-10, 11-15, 16-20,
@ 21-25). The 9 floor objects are the same 9 trainers every floor;
@ the band picks which TRAINER_RIDGE_Bx_NN party they use. OnLoad clears
@ the current band's trainer flags, so every floor visit is re-fightable.
@ Entry: lobby warp [2] (10,10) -> this map's warp [0] (10,19).
@ Exit: warp [0] (10,19) -> lobby warp [2]. The stairs are at (10,2),
@ gated by the coord trigger at (10,3): warps cannot be gated, so the
@ trigger script runs instead. No wild encounters on floors
@ (no wild_encounters.json entry) - trainers only.
@ Egg roll: script-side only, in the trainer scripts below (90% chance
@ of an egg of a random party mon of the trainer just beaten). The
@ global wild rates (1/25, 1/50, 1/100, 1/250) are untouched.
@ Boss: wild ELECTIVIRE, level 30/34/38/42/46 by band, via the
@ CreateWildMonFromVars special (setwildbattle takes a literal level
@ only). Boss egg chance is 30% on every boss win (raised from 15%).

StormRidgeFloor_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, StormRidgeFloor_OnLoad
	.byte 0

@ First entry from the lobby: VAR_RIDGE_FLOOR is 0, so start at floor 1.
@ Every load: fresh floor attempt - count and boss flag reset, and the
@ current band's trainer flags cleared so all 9 are re-fightable.
StormRidgeFloor_OnLoad:
	goto_if_eq VAR_RIDGE_FLOOR, 0, StormRidgeFloor_OnLoadFirstEntry
	goto StormRidgeFloor_OnLoadClear
	end

StormRidgeFloor_OnLoadFirstEntry:
	setvar VAR_RIDGE_FLOOR, 1
StormRidgeFloor_OnLoadClear:
	setvar VAR_RIDGE_FLOOR_COUNT, 0
	setvar VAR_RIDGE_FLOOR_BOSS, 0
	goto_if_lt VAR_RIDGE_FLOOR, 6, StormRidgeFloor_OnLoadClearBand1
	goto_if_lt VAR_RIDGE_FLOOR, 11, StormRidgeFloor_OnLoadClearBand2
	goto_if_lt VAR_RIDGE_FLOOR, 16, StormRidgeFloor_OnLoadClearBand3
	goto_if_lt VAR_RIDGE_FLOOR, 21, StormRidgeFloor_OnLoadClearBand4
	cleartrainerflag TRAINER_RIDGE_B5_01
	cleartrainerflag TRAINER_RIDGE_B5_02
	cleartrainerflag TRAINER_RIDGE_B5_03
	cleartrainerflag TRAINER_RIDGE_B5_04
	cleartrainerflag TRAINER_RIDGE_B5_05
	cleartrainerflag TRAINER_RIDGE_B5_06
	cleartrainerflag TRAINER_RIDGE_B5_07
	cleartrainerflag TRAINER_RIDGE_B5_08
	cleartrainerflag TRAINER_RIDGE_B5_09
	end

StormRidgeFloor_OnLoadClearBand1:
	cleartrainerflag TRAINER_RIDGE_B1_01
	cleartrainerflag TRAINER_RIDGE_B1_02
	cleartrainerflag TRAINER_RIDGE_B1_03
	cleartrainerflag TRAINER_RIDGE_B1_04
	cleartrainerflag TRAINER_RIDGE_B1_05
	cleartrainerflag TRAINER_RIDGE_B1_06
	cleartrainerflag TRAINER_RIDGE_B1_07
	cleartrainerflag TRAINER_RIDGE_B1_08
	cleartrainerflag TRAINER_RIDGE_B1_09
	end

StormRidgeFloor_OnLoadClearBand2:
	cleartrainerflag TRAINER_RIDGE_B2_01
	cleartrainerflag TRAINER_RIDGE_B2_02
	cleartrainerflag TRAINER_RIDGE_B2_03
	cleartrainerflag TRAINER_RIDGE_B2_04
	cleartrainerflag TRAINER_RIDGE_B2_05
	cleartrainerflag TRAINER_RIDGE_B2_06
	cleartrainerflag TRAINER_RIDGE_B2_07
	cleartrainerflag TRAINER_RIDGE_B2_08
	cleartrainerflag TRAINER_RIDGE_B2_09
	end

StormRidgeFloor_OnLoadClearBand3:
	cleartrainerflag TRAINER_RIDGE_B3_01
	cleartrainerflag TRAINER_RIDGE_B3_02
	cleartrainerflag TRAINER_RIDGE_B3_03
	cleartrainerflag TRAINER_RIDGE_B3_04
	cleartrainerflag TRAINER_RIDGE_B3_05
	cleartrainerflag TRAINER_RIDGE_B3_06
	cleartrainerflag TRAINER_RIDGE_B3_07
	cleartrainerflag TRAINER_RIDGE_B3_08
	cleartrainerflag TRAINER_RIDGE_B3_09
	end

StormRidgeFloor_OnLoadClearBand4:
	cleartrainerflag TRAINER_RIDGE_B4_01
	cleartrainerflag TRAINER_RIDGE_B4_02
	cleartrainerflag TRAINER_RIDGE_B4_03
	cleartrainerflag TRAINER_RIDGE_B4_04
	cleartrainerflag TRAINER_RIDGE_B4_05
	cleartrainerflag TRAINER_RIDGE_B4_06
	cleartrainerflag TRAINER_RIDGE_B4_07
	cleartrainerflag TRAINER_RIDGE_B4_08
	cleartrainerflag TRAINER_RIDGE_B4_09
	end

StormRidgeFloor_EventScript_Trainer01::
	lock
	faceplayer
	goto_if_lt VAR_RIDGE_FLOOR, 6, StormRidgeFloor_EventScript_Trainer01_Band1
	goto_if_lt VAR_RIDGE_FLOOR, 11, StormRidgeFloor_EventScript_Trainer01_Band2
	goto_if_lt VAR_RIDGE_FLOOR, 16, StormRidgeFloor_EventScript_Trainer01_Band3
	goto_if_lt VAR_RIDGE_FLOOR, 21, StormRidgeFloor_EventScript_Trainer01_Band4
	goto StormRidgeFloor_EventScript_Trainer01_Band5
	end

StormRidgeFloor_EventScript_Trainer01_Band1::
	goto_if_defeated TRAINER_RIDGE_B1_01, StormRidgeFloor_EventScript_Trainer01_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_PIKACHU
	setvar VAR_0x8005, SPECIES_MAREEP
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_RIDGE_B1_01, StormRidgeFloor_Text_Trainer01Intro, StormRidgeFloor_Text_Trainer01Defeated
	goto StormRidgeFloor_EventScript_Trainer01_Win
	end

StormRidgeFloor_EventScript_Trainer01_Band2::
	goto_if_defeated TRAINER_RIDGE_B2_01, StormRidgeFloor_EventScript_Trainer01_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_RAICHU
	setvar VAR_0x8005, SPECIES_MAREEP
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_RIDGE_B2_01, StormRidgeFloor_Text_Trainer01Intro, StormRidgeFloor_Text_Trainer01Defeated
	goto StormRidgeFloor_EventScript_Trainer01_Win
	end

StormRidgeFloor_EventScript_Trainer01_Band3::
	goto_if_defeated TRAINER_RIDGE_B3_01, StormRidgeFloor_EventScript_Trainer01_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_RAICHU
	setvar VAR_0x8005, SPECIES_AMPHAROS
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_RIDGE_B3_01, StormRidgeFloor_Text_Trainer01Intro, StormRidgeFloor_Text_Trainer01Defeated
	goto StormRidgeFloor_EventScript_Trainer01_Win
	end

StormRidgeFloor_EventScript_Trainer01_Band4::
	goto_if_defeated TRAINER_RIDGE_B4_01, StormRidgeFloor_EventScript_Trainer01_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_RAICHU
	setvar VAR_0x8005, SPECIES_AMPHAROS
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_RIDGE_B4_01, StormRidgeFloor_Text_Trainer01Intro, StormRidgeFloor_Text_Trainer01Defeated
	goto StormRidgeFloor_EventScript_Trainer01_Win
	end

StormRidgeFloor_EventScript_Trainer01_Band5::
	goto_if_defeated TRAINER_RIDGE_B5_01, StormRidgeFloor_EventScript_Trainer01_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_RAICHU
	setvar VAR_0x8005, SPECIES_AMPHAROS
	setvar VAR_0x8006, SPECIES_PIKACHU
	trainerbattle_single TRAINER_RIDGE_B5_01, StormRidgeFloor_Text_Trainer01Intro, StormRidgeFloor_Text_Trainer01Defeated
	goto StormRidgeFloor_EventScript_Trainer01_Win
	end

StormRidgeFloor_EventScript_Trainer01_Win::
	addvar VAR_RIDGE_FLOOR_COUNT, 1
	msgbox StormRidgeFloor_Text_HealOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, StormRidgeFloor_EventScript_Trainer01_NoHeal
	special HealPlayerParty
	msgbox StormRidgeFloor_Text_Healed, MSGBOX_DEFAULT
StormRidgeFloor_EventScript_Trainer01_NoHeal::
	call StormRidgeFloor_EventScript_EggRoll
	goto_if_eq VAR_RIDGE_FLOOR_COUNT, 9, StormRidgeFloor_EventScript_Trainer01_BossReady
	release
	end

StormRidgeFloor_EventScript_Trainer01_BossReady::
	msgbox StormRidgeFloor_Text_BossReady, MSGBOX_DEFAULT
	release
	end

StormRidgeFloor_EventScript_Trainer01_AlreadyBeaten::
	msgbox StormRidgeFloor_Text_AlreadyBeaten, MSGBOX_DEFAULT
	release
	end

StormRidgeFloor_EventScript_Trainer02::
	lock
	faceplayer
	goto_if_lt VAR_RIDGE_FLOOR, 6, StormRidgeFloor_EventScript_Trainer02_Band1
	goto_if_lt VAR_RIDGE_FLOOR, 11, StormRidgeFloor_EventScript_Trainer02_Band2
	goto_if_lt VAR_RIDGE_FLOOR, 16, StormRidgeFloor_EventScript_Trainer02_Band3
	goto_if_lt VAR_RIDGE_FLOOR, 21, StormRidgeFloor_EventScript_Trainer02_Band4
	goto StormRidgeFloor_EventScript_Trainer02_Band5
	end

StormRidgeFloor_EventScript_Trainer02_Band1::
	goto_if_defeated TRAINER_RIDGE_B1_02, StormRidgeFloor_EventScript_Trainer02_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_MAREEP
	setvar VAR_0x8005, SPECIES_PIKACHU
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_RIDGE_B1_02, StormRidgeFloor_Text_Trainer02Intro, StormRidgeFloor_Text_Trainer02Defeated
	goto StormRidgeFloor_EventScript_Trainer02_Win
	end

StormRidgeFloor_EventScript_Trainer02_Band2::
	goto_if_defeated TRAINER_RIDGE_B2_02, StormRidgeFloor_EventScript_Trainer02_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_AMPHAROS
	setvar VAR_0x8005, SPECIES_PIKACHU
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_RIDGE_B2_02, StormRidgeFloor_Text_Trainer02Intro, StormRidgeFloor_Text_Trainer02Defeated
	goto StormRidgeFloor_EventScript_Trainer02_Win
	end

StormRidgeFloor_EventScript_Trainer02_Band3::
	goto_if_defeated TRAINER_RIDGE_B3_02, StormRidgeFloor_EventScript_Trainer02_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_AMPHAROS
	setvar VAR_0x8005, SPECIES_RAICHU
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_RIDGE_B3_02, StormRidgeFloor_Text_Trainer02Intro, StormRidgeFloor_Text_Trainer02Defeated
	goto StormRidgeFloor_EventScript_Trainer02_Win
	end

StormRidgeFloor_EventScript_Trainer02_Band4::
	goto_if_defeated TRAINER_RIDGE_B4_02, StormRidgeFloor_EventScript_Trainer02_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_AMPHAROS
	setvar VAR_0x8005, SPECIES_RAICHU
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_RIDGE_B4_02, StormRidgeFloor_Text_Trainer02Intro, StormRidgeFloor_Text_Trainer02Defeated
	goto StormRidgeFloor_EventScript_Trainer02_Win
	end

StormRidgeFloor_EventScript_Trainer02_Band5::
	goto_if_defeated TRAINER_RIDGE_B5_02, StormRidgeFloor_EventScript_Trainer02_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_AMPHAROS
	setvar VAR_0x8005, SPECIES_RAICHU
	setvar VAR_0x8006, SPECIES_MAREEP
	trainerbattle_single TRAINER_RIDGE_B5_02, StormRidgeFloor_Text_Trainer02Intro, StormRidgeFloor_Text_Trainer02Defeated
	goto StormRidgeFloor_EventScript_Trainer02_Win
	end

StormRidgeFloor_EventScript_Trainer02_Win::
	addvar VAR_RIDGE_FLOOR_COUNT, 1
	msgbox StormRidgeFloor_Text_HealOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, StormRidgeFloor_EventScript_Trainer02_NoHeal
	special HealPlayerParty
	msgbox StormRidgeFloor_Text_Healed, MSGBOX_DEFAULT
StormRidgeFloor_EventScript_Trainer02_NoHeal::
	call StormRidgeFloor_EventScript_EggRoll
	goto_if_eq VAR_RIDGE_FLOOR_COUNT, 9, StormRidgeFloor_EventScript_Trainer02_BossReady
	release
	end

StormRidgeFloor_EventScript_Trainer02_BossReady::
	msgbox StormRidgeFloor_Text_BossReady, MSGBOX_DEFAULT
	release
	end

StormRidgeFloor_EventScript_Trainer02_AlreadyBeaten::
	msgbox StormRidgeFloor_Text_AlreadyBeaten, MSGBOX_DEFAULT
	release
	end

StormRidgeFloor_EventScript_Trainer03::
	lock
	faceplayer
	goto_if_lt VAR_RIDGE_FLOOR, 6, StormRidgeFloor_EventScript_Trainer03_Band1
	goto_if_lt VAR_RIDGE_FLOOR, 11, StormRidgeFloor_EventScript_Trainer03_Band2
	goto_if_lt VAR_RIDGE_FLOOR, 16, StormRidgeFloor_EventScript_Trainer03_Band3
	goto_if_lt VAR_RIDGE_FLOOR, 21, StormRidgeFloor_EventScript_Trainer03_Band4
	goto StormRidgeFloor_EventScript_Trainer03_Band5
	end

StormRidgeFloor_EventScript_Trainer03_Band1::
	goto_if_defeated TRAINER_RIDGE_B1_03, StormRidgeFloor_EventScript_Trainer03_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_MAGNEMITE
	setvar VAR_0x8005, SPECIES_PIKACHU
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_RIDGE_B1_03, StormRidgeFloor_Text_Trainer03Intro, StormRidgeFloor_Text_Trainer03Defeated
	goto StormRidgeFloor_EventScript_Trainer03_Win
	end

StormRidgeFloor_EventScript_Trainer03_Band2::
	goto_if_defeated TRAINER_RIDGE_B2_03, StormRidgeFloor_EventScript_Trainer03_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_MAGNETON
	setvar VAR_0x8005, SPECIES_PIKACHU
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_RIDGE_B2_03, StormRidgeFloor_Text_Trainer03Intro, StormRidgeFloor_Text_Trainer03Defeated
	goto StormRidgeFloor_EventScript_Trainer03_Win
	end

StormRidgeFloor_EventScript_Trainer03_Band3::
	goto_if_defeated TRAINER_RIDGE_B3_03, StormRidgeFloor_EventScript_Trainer03_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_MAGNETON
	setvar VAR_0x8005, SPECIES_RAICHU
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_RIDGE_B3_03, StormRidgeFloor_Text_Trainer03Intro, StormRidgeFloor_Text_Trainer03Defeated
	goto StormRidgeFloor_EventScript_Trainer03_Win
	end

StormRidgeFloor_EventScript_Trainer03_Band4::
	goto_if_defeated TRAINER_RIDGE_B4_03, StormRidgeFloor_EventScript_Trainer03_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_MAGNETON
	setvar VAR_0x8005, SPECIES_RAICHU
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_RIDGE_B4_03, StormRidgeFloor_Text_Trainer03Intro, StormRidgeFloor_Text_Trainer03Defeated
	goto StormRidgeFloor_EventScript_Trainer03_Win
	end

StormRidgeFloor_EventScript_Trainer03_Band5::
	goto_if_defeated TRAINER_RIDGE_B5_03, StormRidgeFloor_EventScript_Trainer03_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_MAGNETON
	setvar VAR_0x8005, SPECIES_RAICHU
	setvar VAR_0x8006, SPECIES_MAGNEMITE
	trainerbattle_single TRAINER_RIDGE_B5_03, StormRidgeFloor_Text_Trainer03Intro, StormRidgeFloor_Text_Trainer03Defeated
	goto StormRidgeFloor_EventScript_Trainer03_Win
	end

StormRidgeFloor_EventScript_Trainer03_Win::
	addvar VAR_RIDGE_FLOOR_COUNT, 1
	msgbox StormRidgeFloor_Text_HealOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, StormRidgeFloor_EventScript_Trainer03_NoHeal
	special HealPlayerParty
	msgbox StormRidgeFloor_Text_Healed, MSGBOX_DEFAULT
StormRidgeFloor_EventScript_Trainer03_NoHeal::
	call StormRidgeFloor_EventScript_EggRoll
	goto_if_eq VAR_RIDGE_FLOOR_COUNT, 9, StormRidgeFloor_EventScript_Trainer03_BossReady
	release
	end

StormRidgeFloor_EventScript_Trainer03_BossReady::
	msgbox StormRidgeFloor_Text_BossReady, MSGBOX_DEFAULT
	release
	end

StormRidgeFloor_EventScript_Trainer03_AlreadyBeaten::
	msgbox StormRidgeFloor_Text_AlreadyBeaten, MSGBOX_DEFAULT
	release
	end

StormRidgeFloor_EventScript_Trainer04::
	lock
	faceplayer
	goto_if_lt VAR_RIDGE_FLOOR, 6, StormRidgeFloor_EventScript_Trainer04_Band1
	goto_if_lt VAR_RIDGE_FLOOR, 11, StormRidgeFloor_EventScript_Trainer04_Band2
	goto_if_lt VAR_RIDGE_FLOOR, 16, StormRidgeFloor_EventScript_Trainer04_Band3
	goto_if_lt VAR_RIDGE_FLOOR, 21, StormRidgeFloor_EventScript_Trainer04_Band4
	goto StormRidgeFloor_EventScript_Trainer04_Band5
	end

StormRidgeFloor_EventScript_Trainer04_Band1::
	goto_if_defeated TRAINER_RIDGE_B1_04, StormRidgeFloor_EventScript_Trainer04_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_WINGULL
	setvar VAR_0x8005, SPECIES_DRIFLOON
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_RIDGE_B1_04, StormRidgeFloor_Text_Trainer04Intro, StormRidgeFloor_Text_Trainer04Defeated
	goto StormRidgeFloor_EventScript_Trainer04_Win
	end

StormRidgeFloor_EventScript_Trainer04_Band2::
	goto_if_defeated TRAINER_RIDGE_B2_04, StormRidgeFloor_EventScript_Trainer04_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_PELIPPER
	setvar VAR_0x8005, SPECIES_DRIFLOON
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_RIDGE_B2_04, StormRidgeFloor_Text_Trainer04Intro, StormRidgeFloor_Text_Trainer04Defeated
	goto StormRidgeFloor_EventScript_Trainer04_Win
	end

StormRidgeFloor_EventScript_Trainer04_Band3::
	goto_if_defeated TRAINER_RIDGE_B3_04, StormRidgeFloor_EventScript_Trainer04_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_PELIPPER
	setvar VAR_0x8005, SPECIES_DRIFBLIM
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_RIDGE_B3_04, StormRidgeFloor_Text_Trainer04Intro, StormRidgeFloor_Text_Trainer04Defeated
	goto StormRidgeFloor_EventScript_Trainer04_Win
	end

StormRidgeFloor_EventScript_Trainer04_Band4::
	goto_if_defeated TRAINER_RIDGE_B4_04, StormRidgeFloor_EventScript_Trainer04_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_PELIPPER
	setvar VAR_0x8005, SPECIES_DRIFBLIM
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_RIDGE_B4_04, StormRidgeFloor_Text_Trainer04Intro, StormRidgeFloor_Text_Trainer04Defeated
	goto StormRidgeFloor_EventScript_Trainer04_Win
	end

StormRidgeFloor_EventScript_Trainer04_Band5::
	goto_if_defeated TRAINER_RIDGE_B5_04, StormRidgeFloor_EventScript_Trainer04_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_PELIPPER
	setvar VAR_0x8005, SPECIES_DRIFBLIM
	setvar VAR_0x8006, SPECIES_WINGULL
	trainerbattle_single TRAINER_RIDGE_B5_04, StormRidgeFloor_Text_Trainer04Intro, StormRidgeFloor_Text_Trainer04Defeated
	goto StormRidgeFloor_EventScript_Trainer04_Win
	end

StormRidgeFloor_EventScript_Trainer04_Win::
	addvar VAR_RIDGE_FLOOR_COUNT, 1
	msgbox StormRidgeFloor_Text_HealOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, StormRidgeFloor_EventScript_Trainer04_NoHeal
	special HealPlayerParty
	msgbox StormRidgeFloor_Text_Healed, MSGBOX_DEFAULT
StormRidgeFloor_EventScript_Trainer04_NoHeal::
	call StormRidgeFloor_EventScript_EggRoll
	goto_if_eq VAR_RIDGE_FLOOR_COUNT, 9, StormRidgeFloor_EventScript_Trainer04_BossReady
	release
	end

StormRidgeFloor_EventScript_Trainer04_BossReady::
	msgbox StormRidgeFloor_Text_BossReady, MSGBOX_DEFAULT
	release
	end

StormRidgeFloor_EventScript_Trainer04_AlreadyBeaten::
	msgbox StormRidgeFloor_Text_AlreadyBeaten, MSGBOX_DEFAULT
	release
	end

StormRidgeFloor_EventScript_Trainer05::
	lock
	faceplayer
	goto_if_lt VAR_RIDGE_FLOOR, 6, StormRidgeFloor_EventScript_Trainer05_Band1
	goto_if_lt VAR_RIDGE_FLOOR, 11, StormRidgeFloor_EventScript_Trainer05_Band2
	goto_if_lt VAR_RIDGE_FLOOR, 16, StormRidgeFloor_EventScript_Trainer05_Band3
	goto_if_lt VAR_RIDGE_FLOOR, 21, StormRidgeFloor_EventScript_Trainer05_Band4
	goto StormRidgeFloor_EventScript_Trainer05_Band5
	end

StormRidgeFloor_EventScript_Trainer05_Band1::
	goto_if_defeated TRAINER_RIDGE_B1_05, StormRidgeFloor_EventScript_Trainer05_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_DRIFLOON
	setvar VAR_0x8005, SPECIES_WINGULL
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_RIDGE_B1_05, StormRidgeFloor_Text_Trainer05Intro, StormRidgeFloor_Text_Trainer05Defeated
	goto StormRidgeFloor_EventScript_Trainer05_Win
	end

StormRidgeFloor_EventScript_Trainer05_Band2::
	goto_if_defeated TRAINER_RIDGE_B2_05, StormRidgeFloor_EventScript_Trainer05_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_DRIFBLIM
	setvar VAR_0x8005, SPECIES_WINGULL
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_RIDGE_B2_05, StormRidgeFloor_Text_Trainer05Intro, StormRidgeFloor_Text_Trainer05Defeated
	goto StormRidgeFloor_EventScript_Trainer05_Win
	end

StormRidgeFloor_EventScript_Trainer05_Band3::
	goto_if_defeated TRAINER_RIDGE_B3_05, StormRidgeFloor_EventScript_Trainer05_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_DRIFBLIM
	setvar VAR_0x8005, SPECIES_PELIPPER
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_RIDGE_B3_05, StormRidgeFloor_Text_Trainer05Intro, StormRidgeFloor_Text_Trainer05Defeated
	goto StormRidgeFloor_EventScript_Trainer05_Win
	end

StormRidgeFloor_EventScript_Trainer05_Band4::
	goto_if_defeated TRAINER_RIDGE_B4_05, StormRidgeFloor_EventScript_Trainer05_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_DRIFBLIM
	setvar VAR_0x8005, SPECIES_PELIPPER
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_RIDGE_B4_05, StormRidgeFloor_Text_Trainer05Intro, StormRidgeFloor_Text_Trainer05Defeated
	goto StormRidgeFloor_EventScript_Trainer05_Win
	end

StormRidgeFloor_EventScript_Trainer05_Band5::
	goto_if_defeated TRAINER_RIDGE_B5_05, StormRidgeFloor_EventScript_Trainer05_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_DRIFBLIM
	setvar VAR_0x8005, SPECIES_PELIPPER
	setvar VAR_0x8006, SPECIES_DRIFLOON
	trainerbattle_single TRAINER_RIDGE_B5_05, StormRidgeFloor_Text_Trainer05Intro, StormRidgeFloor_Text_Trainer05Defeated
	goto StormRidgeFloor_EventScript_Trainer05_Win
	end

StormRidgeFloor_EventScript_Trainer05_Win::
	addvar VAR_RIDGE_FLOOR_COUNT, 1
	msgbox StormRidgeFloor_Text_HealOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, StormRidgeFloor_EventScript_Trainer05_NoHeal
	special HealPlayerParty
	msgbox StormRidgeFloor_Text_Healed, MSGBOX_DEFAULT
StormRidgeFloor_EventScript_Trainer05_NoHeal::
	call StormRidgeFloor_EventScript_EggRoll
	goto_if_eq VAR_RIDGE_FLOOR_COUNT, 9, StormRidgeFloor_EventScript_Trainer05_BossReady
	release
	end

StormRidgeFloor_EventScript_Trainer05_BossReady::
	msgbox StormRidgeFloor_Text_BossReady, MSGBOX_DEFAULT
	release
	end

StormRidgeFloor_EventScript_Trainer05_AlreadyBeaten::
	msgbox StormRidgeFloor_Text_AlreadyBeaten, MSGBOX_DEFAULT
	release
	end

StormRidgeFloor_EventScript_Trainer06::
	lock
	faceplayer
	goto_if_lt VAR_RIDGE_FLOOR, 6, StormRidgeFloor_EventScript_Trainer06_Band1
	goto_if_lt VAR_RIDGE_FLOOR, 11, StormRidgeFloor_EventScript_Trainer06_Band2
	goto_if_lt VAR_RIDGE_FLOOR, 16, StormRidgeFloor_EventScript_Trainer06_Band3
	goto_if_lt VAR_RIDGE_FLOOR, 21, StormRidgeFloor_EventScript_Trainer06_Band4
	goto StormRidgeFloor_EventScript_Trainer06_Band5
	end

StormRidgeFloor_EventScript_Trainer06_Band1::
	goto_if_defeated TRAINER_RIDGE_B1_06, StormRidgeFloor_EventScript_Trainer06_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_PIKACHU
	setvar VAR_0x8005, SPECIES_MAGNEMITE
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_RIDGE_B1_06, StormRidgeFloor_Text_Trainer06Intro, StormRidgeFloor_Text_Trainer06Defeated
	goto StormRidgeFloor_EventScript_Trainer06_Win
	end

StormRidgeFloor_EventScript_Trainer06_Band2::
	goto_if_defeated TRAINER_RIDGE_B2_06, StormRidgeFloor_EventScript_Trainer06_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_RAICHU
	setvar VAR_0x8005, SPECIES_MAGNETON
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_RIDGE_B2_06, StormRidgeFloor_Text_Trainer06Intro, StormRidgeFloor_Text_Trainer06Defeated
	goto StormRidgeFloor_EventScript_Trainer06_Win
	end

StormRidgeFloor_EventScript_Trainer06_Band3::
	goto_if_defeated TRAINER_RIDGE_B3_06, StormRidgeFloor_EventScript_Trainer06_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_RAICHU
	setvar VAR_0x8005, SPECIES_MAGNETON
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_RIDGE_B3_06, StormRidgeFloor_Text_Trainer06Intro, StormRidgeFloor_Text_Trainer06Defeated
	goto StormRidgeFloor_EventScript_Trainer06_Win
	end

StormRidgeFloor_EventScript_Trainer06_Band4::
	goto_if_defeated TRAINER_RIDGE_B4_06, StormRidgeFloor_EventScript_Trainer06_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_RAICHU
	setvar VAR_0x8005, SPECIES_MAGNETON
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_RIDGE_B4_06, StormRidgeFloor_Text_Trainer06Intro, StormRidgeFloor_Text_Trainer06Defeated
	goto StormRidgeFloor_EventScript_Trainer06_Win
	end

StormRidgeFloor_EventScript_Trainer06_Band5::
	goto_if_defeated TRAINER_RIDGE_B5_06, StormRidgeFloor_EventScript_Trainer06_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_RAICHU
	setvar VAR_0x8005, SPECIES_MAGNETON
	setvar VAR_0x8006, SPECIES_ELECTABUZZ
	trainerbattle_single TRAINER_RIDGE_B5_06, StormRidgeFloor_Text_Trainer06Intro, StormRidgeFloor_Text_Trainer06Defeated
	goto StormRidgeFloor_EventScript_Trainer06_Win
	end

StormRidgeFloor_EventScript_Trainer06_Win::
	addvar VAR_RIDGE_FLOOR_COUNT, 1
	msgbox StormRidgeFloor_Text_HealOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, StormRidgeFloor_EventScript_Trainer06_NoHeal
	special HealPlayerParty
	msgbox StormRidgeFloor_Text_Healed, MSGBOX_DEFAULT
StormRidgeFloor_EventScript_Trainer06_NoHeal::
	call StormRidgeFloor_EventScript_EggRoll
	goto_if_eq VAR_RIDGE_FLOOR_COUNT, 9, StormRidgeFloor_EventScript_Trainer06_BossReady
	release
	end

StormRidgeFloor_EventScript_Trainer06_BossReady::
	msgbox StormRidgeFloor_Text_BossReady, MSGBOX_DEFAULT
	release
	end

StormRidgeFloor_EventScript_Trainer06_AlreadyBeaten::
	msgbox StormRidgeFloor_Text_AlreadyBeaten, MSGBOX_DEFAULT
	release
	end

StormRidgeFloor_EventScript_Trainer07::
	lock
	faceplayer
	goto_if_lt VAR_RIDGE_FLOOR, 6, StormRidgeFloor_EventScript_Trainer07_Band1
	goto_if_lt VAR_RIDGE_FLOOR, 11, StormRidgeFloor_EventScript_Trainer07_Band2
	goto_if_lt VAR_RIDGE_FLOOR, 16, StormRidgeFloor_EventScript_Trainer07_Band3
	goto_if_lt VAR_RIDGE_FLOOR, 21, StormRidgeFloor_EventScript_Trainer07_Band4
	goto StormRidgeFloor_EventScript_Trainer07_Band5
	end

StormRidgeFloor_EventScript_Trainer07_Band1::
	goto_if_defeated TRAINER_RIDGE_B1_07, StormRidgeFloor_EventScript_Trainer07_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_MAREEP
	setvar VAR_0x8005, SPECIES_WINGULL
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_RIDGE_B1_07, StormRidgeFloor_Text_Trainer07Intro, StormRidgeFloor_Text_Trainer07Defeated
	goto StormRidgeFloor_EventScript_Trainer07_Win
	end

StormRidgeFloor_EventScript_Trainer07_Band2::
	goto_if_defeated TRAINER_RIDGE_B2_07, StormRidgeFloor_EventScript_Trainer07_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_AMPHAROS
	setvar VAR_0x8005, SPECIES_PELIPPER
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_RIDGE_B2_07, StormRidgeFloor_Text_Trainer07Intro, StormRidgeFloor_Text_Trainer07Defeated
	goto StormRidgeFloor_EventScript_Trainer07_Win
	end

StormRidgeFloor_EventScript_Trainer07_Band3::
	goto_if_defeated TRAINER_RIDGE_B3_07, StormRidgeFloor_EventScript_Trainer07_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_AMPHAROS
	setvar VAR_0x8005, SPECIES_PELIPPER
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_RIDGE_B3_07, StormRidgeFloor_Text_Trainer07Intro, StormRidgeFloor_Text_Trainer07Defeated
	goto StormRidgeFloor_EventScript_Trainer07_Win
	end

StormRidgeFloor_EventScript_Trainer07_Band4::
	goto_if_defeated TRAINER_RIDGE_B4_07, StormRidgeFloor_EventScript_Trainer07_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_AMPHAROS
	setvar VAR_0x8005, SPECIES_PELIPPER
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_RIDGE_B4_07, StormRidgeFloor_Text_Trainer07Intro, StormRidgeFloor_Text_Trainer07Defeated
	goto StormRidgeFloor_EventScript_Trainer07_Win
	end

StormRidgeFloor_EventScript_Trainer07_Band5::
	goto_if_defeated TRAINER_RIDGE_B5_07, StormRidgeFloor_EventScript_Trainer07_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_AMPHAROS
	setvar VAR_0x8005, SPECIES_PELIPPER
	setvar VAR_0x8006, SPECIES_DRIFBLIM
	trainerbattle_single TRAINER_RIDGE_B5_07, StormRidgeFloor_Text_Trainer07Intro, StormRidgeFloor_Text_Trainer07Defeated
	goto StormRidgeFloor_EventScript_Trainer07_Win
	end

StormRidgeFloor_EventScript_Trainer07_Win::
	addvar VAR_RIDGE_FLOOR_COUNT, 1
	msgbox StormRidgeFloor_Text_HealOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, StormRidgeFloor_EventScript_Trainer07_NoHeal
	special HealPlayerParty
	msgbox StormRidgeFloor_Text_Healed, MSGBOX_DEFAULT
StormRidgeFloor_EventScript_Trainer07_NoHeal::
	call StormRidgeFloor_EventScript_EggRoll
	goto_if_eq VAR_RIDGE_FLOOR_COUNT, 9, StormRidgeFloor_EventScript_Trainer07_BossReady
	release
	end

StormRidgeFloor_EventScript_Trainer07_BossReady::
	msgbox StormRidgeFloor_Text_BossReady, MSGBOX_DEFAULT
	release
	end

StormRidgeFloor_EventScript_Trainer07_AlreadyBeaten::
	msgbox StormRidgeFloor_Text_AlreadyBeaten, MSGBOX_DEFAULT
	release
	end

StormRidgeFloor_EventScript_Trainer08::
	lock
	faceplayer
	goto_if_lt VAR_RIDGE_FLOOR, 6, StormRidgeFloor_EventScript_Trainer08_Band1
	goto_if_lt VAR_RIDGE_FLOOR, 11, StormRidgeFloor_EventScript_Trainer08_Band2
	goto_if_lt VAR_RIDGE_FLOOR, 16, StormRidgeFloor_EventScript_Trainer08_Band3
	goto_if_lt VAR_RIDGE_FLOOR, 21, StormRidgeFloor_EventScript_Trainer08_Band4
	goto StormRidgeFloor_EventScript_Trainer08_Band5
	end

StormRidgeFloor_EventScript_Trainer08_Band1::
	goto_if_defeated TRAINER_RIDGE_B1_08, StormRidgeFloor_EventScript_Trainer08_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_ELECTABUZZ
	setvar VAR_0x8005, SPECIES_PIKACHU
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_RIDGE_B1_08, StormRidgeFloor_Text_Trainer08Intro, StormRidgeFloor_Text_Trainer08Defeated
	goto StormRidgeFloor_EventScript_Trainer08_Win
	end

StormRidgeFloor_EventScript_Trainer08_Band2::
	goto_if_defeated TRAINER_RIDGE_B2_08, StormRidgeFloor_EventScript_Trainer08_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_ELECTABUZZ
	setvar VAR_0x8005, SPECIES_RAICHU
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_RIDGE_B2_08, StormRidgeFloor_Text_Trainer08Intro, StormRidgeFloor_Text_Trainer08Defeated
	goto StormRidgeFloor_EventScript_Trainer08_Win
	end

StormRidgeFloor_EventScript_Trainer08_Band3::
	goto_if_defeated TRAINER_RIDGE_B3_08, StormRidgeFloor_EventScript_Trainer08_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_ELECTABUZZ
	setvar VAR_0x8005, SPECIES_RAICHU
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_RIDGE_B3_08, StormRidgeFloor_Text_Trainer08Intro, StormRidgeFloor_Text_Trainer08Defeated
	goto StormRidgeFloor_EventScript_Trainer08_Win
	end

StormRidgeFloor_EventScript_Trainer08_Band4::
	goto_if_defeated TRAINER_RIDGE_B4_08, StormRidgeFloor_EventScript_Trainer08_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_ELECTABUZZ
	setvar VAR_0x8005, SPECIES_RAICHU
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_RIDGE_B4_08, StormRidgeFloor_Text_Trainer08Intro, StormRidgeFloor_Text_Trainer08Defeated
	goto StormRidgeFloor_EventScript_Trainer08_Win
	end

StormRidgeFloor_EventScript_Trainer08_Band5::
	goto_if_defeated TRAINER_RIDGE_B5_08, StormRidgeFloor_EventScript_Trainer08_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_ELECTABUZZ
	setvar VAR_0x8005, SPECIES_RAICHU
	setvar VAR_0x8006, SPECIES_MAGNETON
	trainerbattle_single TRAINER_RIDGE_B5_08, StormRidgeFloor_Text_Trainer08Intro, StormRidgeFloor_Text_Trainer08Defeated
	goto StormRidgeFloor_EventScript_Trainer08_Win
	end

StormRidgeFloor_EventScript_Trainer08_Win::
	addvar VAR_RIDGE_FLOOR_COUNT, 1
	msgbox StormRidgeFloor_Text_HealOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, StormRidgeFloor_EventScript_Trainer08_NoHeal
	special HealPlayerParty
	msgbox StormRidgeFloor_Text_Healed, MSGBOX_DEFAULT
StormRidgeFloor_EventScript_Trainer08_NoHeal::
	call StormRidgeFloor_EventScript_EggRoll
	goto_if_eq VAR_RIDGE_FLOOR_COUNT, 9, StormRidgeFloor_EventScript_Trainer08_BossReady
	release
	end

StormRidgeFloor_EventScript_Trainer08_BossReady::
	msgbox StormRidgeFloor_Text_BossReady, MSGBOX_DEFAULT
	release
	end

StormRidgeFloor_EventScript_Trainer08_AlreadyBeaten::
	msgbox StormRidgeFloor_Text_AlreadyBeaten, MSGBOX_DEFAULT
	release
	end

StormRidgeFloor_EventScript_Trainer09::
	lock
	faceplayer
	goto_if_lt VAR_RIDGE_FLOOR, 6, StormRidgeFloor_EventScript_Trainer09_Band1
	goto_if_lt VAR_RIDGE_FLOOR, 11, StormRidgeFloor_EventScript_Trainer09_Band2
	goto_if_lt VAR_RIDGE_FLOOR, 16, StormRidgeFloor_EventScript_Trainer09_Band3
	goto_if_lt VAR_RIDGE_FLOOR, 21, StormRidgeFloor_EventScript_Trainer09_Band4
	goto StormRidgeFloor_EventScript_Trainer09_Band5
	end

StormRidgeFloor_EventScript_Trainer09_Band1::
	goto_if_defeated TRAINER_RIDGE_B1_09, StormRidgeFloor_EventScript_Trainer09_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_PIKACHU
	setvar VAR_0x8005, SPECIES_MAGNEMITE
	setvar VAR_0x8006, SPECIES_MAREEP
	trainerbattle_single TRAINER_RIDGE_B1_09, StormRidgeFloor_Text_Trainer09Intro, StormRidgeFloor_Text_Trainer09Defeated
	goto StormRidgeFloor_EventScript_Trainer09_Win
	end

StormRidgeFloor_EventScript_Trainer09_Band2::
	goto_if_defeated TRAINER_RIDGE_B2_09, StormRidgeFloor_EventScript_Trainer09_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_RAICHU
	setvar VAR_0x8005, SPECIES_MAGNETON
	setvar VAR_0x8006, SPECIES_AMPHAROS
	trainerbattle_single TRAINER_RIDGE_B2_09, StormRidgeFloor_Text_Trainer09Intro, StormRidgeFloor_Text_Trainer09Defeated
	goto StormRidgeFloor_EventScript_Trainer09_Win
	end

StormRidgeFloor_EventScript_Trainer09_Band3::
	goto_if_defeated TRAINER_RIDGE_B3_09, StormRidgeFloor_EventScript_Trainer09_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_RAICHU
	setvar VAR_0x8005, SPECIES_MAGNETON
	setvar VAR_0x8006, SPECIES_AMPHAROS
	trainerbattle_single TRAINER_RIDGE_B3_09, StormRidgeFloor_Text_Trainer09Intro, StormRidgeFloor_Text_Trainer09Defeated
	goto StormRidgeFloor_EventScript_Trainer09_Win
	end

StormRidgeFloor_EventScript_Trainer09_Band4::
	goto_if_defeated TRAINER_RIDGE_B4_09, StormRidgeFloor_EventScript_Trainer09_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_RAICHU
	setvar VAR_0x8005, SPECIES_MAGNETON
	setvar VAR_0x8006, SPECIES_AMPHAROS
	trainerbattle_single TRAINER_RIDGE_B4_09, StormRidgeFloor_Text_Trainer09Intro, StormRidgeFloor_Text_Trainer09Defeated
	goto StormRidgeFloor_EventScript_Trainer09_Win
	end

StormRidgeFloor_EventScript_Trainer09_Band5::
	goto_if_defeated TRAINER_RIDGE_B5_09, StormRidgeFloor_EventScript_Trainer09_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_RAICHU
	setvar VAR_0x8005, SPECIES_MAGNETON
	setvar VAR_0x8006, SPECIES_AMPHAROS
	trainerbattle_single TRAINER_RIDGE_B5_09, StormRidgeFloor_Text_Trainer09Intro, StormRidgeFloor_Text_Trainer09Defeated
	goto StormRidgeFloor_EventScript_Trainer09_Win
	end

StormRidgeFloor_EventScript_Trainer09_Win::
	addvar VAR_RIDGE_FLOOR_COUNT, 1
	msgbox StormRidgeFloor_Text_HealOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, StormRidgeFloor_EventScript_Trainer09_NoHeal
	special HealPlayerParty
	msgbox StormRidgeFloor_Text_Healed, MSGBOX_DEFAULT
StormRidgeFloor_EventScript_Trainer09_NoHeal::
	call StormRidgeFloor_EventScript_EggRoll
	goto_if_eq VAR_RIDGE_FLOOR_COUNT, 9, StormRidgeFloor_EventScript_Trainer09_BossReady
	release
	end

StormRidgeFloor_EventScript_Trainer09_BossReady::
	msgbox StormRidgeFloor_Text_BossReady, MSGBOX_DEFAULT
	release
	end

StormRidgeFloor_EventScript_Trainer09_AlreadyBeaten::
	msgbox StormRidgeFloor_Text_AlreadyBeaten, MSGBOX_DEFAULT
	release
	end

@ Egg roll (dungeon-only by construction: only the floor trainer
@ scripts call it). VAR_0x8004/0x8005/0x8006 hold the beaten trainer's
@ party species (SPECIES_NONE for empty slots), set before the call.
@ 90% chance of an egg; if it hits, one of the 3 slots is picked at
@ random. Empty slot or full party: no egg, no message spam (full
@ party gets one short line). The boss does NOT get this roll.
StormRidgeFloor_EventScript_EggRoll::
	randompercentage 90
	goto_if_eq VAR_RESULT, FALSE, StormRidgeFloor_EventScript_EggRollEnd
	random 3
	goto_if_eq VAR_RESULT, 0, StormRidgeFloor_EventScript_EggRollSlot1
	goto_if_eq VAR_RESULT, 1, StormRidgeFloor_EventScript_EggRollSlot2
	copyvar VAR_RESULT, VAR_0x8006
	goto StormRidgeFloor_EventScript_EggRollCheck
	end

StormRidgeFloor_EventScript_EggRollSlot1::
	copyvar VAR_RESULT, VAR_0x8004
	goto StormRidgeFloor_EventScript_EggRollCheck
	end

StormRidgeFloor_EventScript_EggRollSlot2::
	copyvar VAR_RESULT, VAR_0x8005
	goto StormRidgeFloor_EventScript_EggRollCheck
	end

StormRidgeFloor_EventScript_EggRollCheck::
	goto_if_eq VAR_RESULT, SPECIES_NONE, StormRidgeFloor_EventScript_EggRollEnd
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, StormRidgeFloor_EventScript_EggRollPartyFull
	bufferspeciesname STR_VAR_1, VAR_RESULT
	playfanfare MUS_OBTAIN_ITEM
	message StormRidgeFloor_Text_ReceivedEgg
	waitfanfare
	giveegg VAR_RESULT
StormRidgeFloor_EventScript_EggRollEnd::
	return

StormRidgeFloor_EventScript_EggRollPartyFull::
	msgbox StormRidgeFloor_Text_PartyFull, MSGBOX_DEFAULT
	return

@ Boss: only talks when all 9 trainers on the floor are beaten.
@ Lose or run and the boss stays - retry any time.
@ (Battle/outcome pattern: Route120 Kecleon, old lobby boss.)
StormRidgeFloor_EventScript_ElectivireBoss::
	lock
	faceplayer
	goto_if_eq VAR_RIDGE_FLOOR_BOSS, 1, StormRidgeFloor_EventScript_ElectivireBossDone
	goto_if_eq VAR_RIDGE_FLOOR_COUNT, 9, StormRidgeFloor_EventScript_ElectivireBossBattle
	msgbox StormRidgeFloor_Text_BossLocked, MSGBOX_DEFAULT
	release
	end

StormRidgeFloor_EventScript_ElectivireBossDone::
	msgbox StormRidgeFloor_Text_BossDone, MSGBOX_DEFAULT
	release
	end

StormRidgeFloor_EventScript_ElectivireBossBattle::
	msgbox StormRidgeFloor_Text_ElectivireBoss, MSGBOX_DEFAULT
	goto_if_eq VAR_RIDGE_REMATCH_QUEST, 1, StormRidgeFloor_EventScript_ElectivireBossRematchCheck
StormRidgeFloor_EventScript_ElectivireBossLevels::
	goto_if_lt VAR_RIDGE_FLOOR, 6, StormRidgeFloor_EventScript_ElectivireBossLv30
	goto_if_lt VAR_RIDGE_FLOOR, 11, StormRidgeFloor_EventScript_ElectivireBossLv34
	goto_if_lt VAR_RIDGE_FLOOR, 16, StormRidgeFloor_EventScript_ElectivireBossLv38
	goto_if_lt VAR_RIDGE_FLOOR, 21, StormRidgeFloor_EventScript_ElectivireBossLv42
	setvar VAR_0x8005, 46
	goto StormRidgeFloor_EventScript_ElectivireBossFight
	end

StormRidgeFloor_EventScript_ElectivireBossLv30::
	setvar VAR_0x8005, 30
	goto StormRidgeFloor_EventScript_ElectivireBossFight
	end

StormRidgeFloor_EventScript_ElectivireBossLv34::
	setvar VAR_0x8005, 34
	goto StormRidgeFloor_EventScript_ElectivireBossFight
	end

StormRidgeFloor_EventScript_ElectivireBossLv38::
	setvar VAR_0x8005, 38
	goto StormRidgeFloor_EventScript_ElectivireBossFight
	end

StormRidgeFloor_EventScript_ElectivireBossLv42::
	setvar VAR_0x8005, 42
	goto StormRidgeFloor_EventScript_ElectivireBossFight
	end

@ Rematch quest party check: only when the kid's quest is active
@ (VAR_RIDGE_REMATCH_QUEST == 1). The ELECTIVIRE will only fight a
@ party of exactly two POKéMON for the kid's challenge — any other
@ count is refused here, before the level branches, with no fight
@ and no change to the floor count or boss state. Count == 2 jumps
@ back to the level branches and the fight runs as before. When the
@ quest var is 0 or 2 this label is never reached.
StormRidgeFloor_EventScript_ElectivireBossRematchCheck::
	specialvar VAR_RESULT, CalculatePlayerPartyCount
	goto_if_eq VAR_RESULT, 2, StormRidgeFloor_EventScript_ElectivireBossLevels
	msgbox StormRidgeFloor_Text_ElectivireBossRematchRefusal, MSGBOX_DEFAULT
	release
	end

StormRidgeFloor_EventScript_ElectivireBossFight::
	setvar VAR_0x8004, SPECIES_ELECTIVIRE
	special CreateWildMonFromVars
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, StormRidgeFloor_EventScript_ElectivireBossWin
	release
	end

@ Win: guaranteed loot first (bag-space checks FIRST - full bag means
@ the boss is NOT beaten and the stairs stay locked), then the 30%
@ egg roll (raised from the old 15%).
StormRidgeFloor_EventScript_ElectivireBossWin::
	checkitemspace ITEM_RARE_TOKEN
	goto_if_eq VAR_RESULT, FALSE, StormRidgeFloor_EventScript_ElectivireBossNoRoom
	checkitemspace ITEM_THUNDER_SHARD, 2
	goto_if_eq VAR_RESULT, FALSE, StormRidgeFloor_EventScript_ElectivireBossNoRoom
	checkitemspace ITEM_HYPER_POTION
	goto_if_eq VAR_RESULT, FALSE, StormRidgeFloor_EventScript_ElectivireBossNoRoom
	giveitem ITEM_RARE_TOKEN
	giveitem ITEM_THUNDER_SHARD, 2
	giveitem ITEM_HYPER_POTION
	setflag FLAG_RIDGE_BOSS_BEATEN
	randompercentage 30
	goto_if_eq VAR_RESULT, TRUE, StormRidgeFloor_EventScript_ElectivireBossEgg
	goto StormRidgeFloor_EventScript_ElectivireBossBeaten
	end

StormRidgeFloor_EventScript_ElectivireBossNoRoom::
	msgbox StormRidgeFloor_Text_ElectivireBossNoRoom, MSGBOX_DEFAULT
	release
	end

@ Egg roll won. Party-full check first, Mart style. If the party is
@ full the egg is lost for this win - the boss is still beaten and
@ the stairs still open, so make room before the next floor.
StormRidgeFloor_EventScript_ElectivireBossEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, StormRidgeFloor_EventScript_ElectivireBossEggNoRoom
	playfanfare MUS_OBTAIN_ITEM
	message StormRidgeFloor_Text_ReceivedBeldumEgg
	waitfanfare
	giveegg SPECIES_BELDUM
	goto StormRidgeFloor_EventScript_ElectivireBossBeaten
	end

StormRidgeFloor_EventScript_ElectivireBossEggNoRoom::
	msgbox StormRidgeFloor_Text_ElectivireBossEggNoRoom, MSGBOX_DEFAULT
	goto StormRidgeFloor_EventScript_ElectivireBossBeaten
	end

StormRidgeFloor_EventScript_ElectivireBossBeaten::
	setvar VAR_RIDGE_FLOOR_BOSS, 1
	goto_if_eq VAR_RIDGE_REMATCH_QUEST, 1, StormRidgeFloor_EventScript_ElectivireBossBeatenRematch
	goto StormRidgeFloor_EventScript_ElectivireBossBeatenMsg
	end

@ Rematch quest win: only when the quest is active (var == 1).
@ The kid's reward is collected from him in the lobby; the flag
@ is NOT touched when the quest var is 0 or 2. (The NoRoom branch
@ above never reaches this label, so the boss is not beaten there.)
StormRidgeFloor_EventScript_ElectivireBossBeatenRematch::
	setflag FLAG_RIDGE_REMATCH_WON
StormRidgeFloor_EventScript_ElectivireBossBeatenMsg::
	msgbox StormRidgeFloor_Text_StairsOpen, MSGBOX_DEFAULT
	release
	end

@ Stairs gate (coord trigger at (10,3), in front of the stairs at
@ (10,2)). Floor 25: dungeon complete, back to the lobby. Boss not
@ beaten: blocked, walk the player one step back down (lab door
@ pattern: LittlerootTown_ProfessorBirchsLab). Else: climb one floor
@ and re-enter this map - OnLoad resets count/boss and clears the
@ next band's trainer flags.
StormRidgeFloor_EventScript_Stairs::
	lockall
	goto_if_eq VAR_RIDGE_FLOOR, 25, StormRidgeFloor_EventScript_StairsTop
	goto_if_eq VAR_RIDGE_FLOOR_BOSS, 0, StormRidgeFloor_EventScript_StairsBlocked
	addvar VAR_RIDGE_FLOOR, 1
	setvar VAR_RIDGE_FLOOR_COUNT, 0
	setvar VAR_RIDGE_FLOOR_BOSS, 0
	warp MAP_STORM_RIDGE_FLOOR, 0
	waitstate

StormRidgeFloor_EventScript_StairsTop::
	msgbox StormRidgeFloor_Text_Top, MSGBOX_DEFAULT
	setvar VAR_RIDGE_FLOOR, 0
	setvar VAR_RIDGE_FLOOR_COUNT, 0
	setvar VAR_RIDGE_FLOOR_BOSS, 0
	warp MAP_STORM_RIDGE, 2
	waitstate

StormRidgeFloor_EventScript_StairsBlocked::
	msgbox StormRidgeFloor_Text_StairsBlocked, MSGBOX_DEFAULT
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkDown
	waitmovement 0
	releaseall
	end

StormRidgeFloor_EventScript_Sign::
	buffernumberstring STR_VAR_1, VAR_RIDGE_FLOOR
	@ Immersion: the sign reads differently as the
	@ player descends - one short flavour page per
	@ trainer band (1-5, 6-10, 11-15, 16-20, 21-25).
	@ The floor number stays on the first page.
	@ No mechanic change: same sign, same script slot.
	goto_if_lt VAR_RIDGE_FLOOR, 6, StormRidgeFloor_EventScript_SignBand1
	goto_if_lt VAR_RIDGE_FLOOR, 11, StormRidgeFloor_EventScript_SignBand2
	goto_if_lt VAR_RIDGE_FLOOR, 16, StormRidgeFloor_EventScript_SignBand3
	goto_if_lt VAR_RIDGE_FLOOR, 21, StormRidgeFloor_EventScript_SignBand4
	msgbox StormRidgeFloor_Text_SignBand5, MSGBOX_SIGN
	end

StormRidgeFloor_EventScript_SignBand1::
	msgbox StormRidgeFloor_Text_Sign, MSGBOX_SIGN
	end

StormRidgeFloor_EventScript_SignBand2::
	msgbox StormRidgeFloor_Text_SignBand2, MSGBOX_SIGN
	end

StormRidgeFloor_EventScript_SignBand3::
	msgbox StormRidgeFloor_Text_SignBand3, MSGBOX_SIGN
	end

StormRidgeFloor_EventScript_SignBand4::
	msgbox StormRidgeFloor_Text_SignBand4, MSGBOX_SIGN
	end

StormRidgeFloor_Text_HealOffer:
	.string "Take a breather?\nI'll heal your team.$"
StormRidgeFloor_Text_Healed:
	.string "Your team is healed.\nGood luck up ahead.$"
StormRidgeFloor_Text_AlreadyBeaten:
	.string "We already battled.\nThe ELECTIVIRE waits.$"
StormRidgeFloor_Text_BossReady:
	.string "That's all 9!\nThe ELECTIVIRE is ready.$"
StormRidgeFloor_Text_PartyFull:
	.string "Your party is full!\nThe egg is lost.$"
StormRidgeFloor_Text_ReceivedEgg:
	.string "{PLAYER} received the {STR_VAR_1} EGG!$"
StormRidgeFloor_Text_BossLocked:
	.string "Beat all 9 trainers\non this floor first.$"
StormRidgeFloor_Text_BossDone:
	.string "The stairs are open.\nClimb when ready.$"
StormRidgeFloor_Text_ElectivireBoss:
	.string "The ELECTIVIRE blocks\nthe stairs. It crackles!$"
StormRidgeFloor_Text_ElectivireBossRematchRefusal:
	.string "Bring just two POKéMON.\nThe kid asked for two!$"
StormRidgeFloor_Text_ElectivireBossNoRoom:
	.string "Your BAG is full.\nMake room, then come back.$"
StormRidgeFloor_Text_ReceivedBeldumEgg:
	.string "{PLAYER} received the BELDUM EGG!$"
StormRidgeFloor_Text_ElectivireBossEggNoRoom:
	.string "Your party is full!\nThe BELDUM EGG is lost.$"
StormRidgeFloor_Text_StairsOpen:
	.string "The stairs are open!\nClimb to the next floor.$"
StormRidgeFloor_Text_StairsBlocked:
	.string "The stairs are blocked.\nBeat the ELECTIVIRE first.$"
StormRidgeFloor_Text_Top:
	.string "You reached the top\nof the ridge dungeon!$"
StormRidgeFloor_Text_Sign:
	.string "STORM RIDGE - FLOOR {STR_VAR_1} / 25\p"
	.string "Thunder mutters through the rock.$"

@ --- Immersion: deeper-floor sign pages ---
StormRidgeFloor_Text_SignBand2:
	.string "STORM RIDGE - FLOOR {STR_VAR_1} / 25\p"
	.string "Your hair stands up.\n"
	.string "The air tastes of lightning.$"

StormRidgeFloor_Text_SignBand3:
	.string "STORM RIDGE - FLOOR {STR_VAR_1} / 25\p"
	.string "Sparks crawl along the walls.$"

StormRidgeFloor_Text_SignBand4:
	.string "STORM RIDGE - FLOOR {STR_VAR_1} / 25\p"
	.string "The storm is inside now.\n"
	.string "It never leaves.$"

StormRidgeFloor_Text_SignBand5:
	.string "STORM RIDGE - FLOOR {STR_VAR_1} / 25\p"
	.string "Lightning splits the dark below.\n"
	.string "The top is close.$"
StormRidgeFloor_Text_Trainer01Intro:
	.string "My legs are fast"
	.string "as lightning! Race me!$"
StormRidgeFloor_Text_Trainer01Defeated:
	.string "Zapped... you were"
	.string "faster than the storm...$"
StormRidgeFloor_Text_Trainer02Intro:
	.string "I train in the rain"
	.string "every single day!$"
StormRidgeFloor_Text_Trainer02Defeated:
	.string "Soaked... and beaten."
	.string "The storm chose you.$"
StormRidgeFloor_Text_Trainer03Intro:
	.string "My MAGNEMITE hums"
	.string "when the lightning strikes!$"
StormRidgeFloor_Text_Trainer03Defeated:
	.string "The humming stopped..."
	.string "You win.$"
StormRidgeFloor_Text_Trainer04Intro:
	.string "The WINGULL ride"
	.string "the storm winds! Watch!$"
StormRidgeFloor_Text_Trainer04Defeated:
	.string "Blown away..."
	.string "Just like the wind.$"
StormRidgeFloor_Text_Trainer05Intro:
	.string "I climb this ridge"
	.string "in every storm. Every one!$"
StormRidgeFloor_Text_Trainer05Defeated:
	.string "The ridge is steep..."
	.string "And so are you.$"
StormRidgeFloor_Text_Trainer06Intro:
	.string "I camp where the"
	.string "lightning splits the sky!$"
StormRidgeFloor_Text_Trainer06Defeated:
	.string "My tent is fried..."
	.string "You win.$"
StormRidgeFloor_Text_Trainer07Intro:
	.string "I picnic where the"
	.string "storm clouds gather!$"
StormRidgeFloor_Text_Trainer07Defeated:
	.string "The picnic is ruined..."
	.string "Take the win.$"
StormRidgeFloor_Text_Trainer08Intro:
	.string "The storm is my"
	.string "training partner. Fight!$"
StormRidgeFloor_Text_Trainer08Defeated:
	.string "Even the storm"
	.string "could not save me...$"
StormRidgeFloor_Text_Trainer09Intro:
	.string "I have mastered"
	.string "the storm. Prove me wrong!$"
StormRidgeFloor_Text_Trainer09Defeated:
	.string "Mastered... for now."
	.string "The storm moves on.$"
