@ Canopy Mire dungeon - proof of concept.
@ One reusable floor map (LAYOUT_CANOPY_MIRE, same 20x20 donor as the
@ lobby). Floors 1-25 share this map; VAR_MIRE_FLOOR is the floor counter.
@ Each floor: 9 trainer battles, then the BRELOOM boss, then the stairs.
@ Trainer parties scale in 5 bands (floors 1-5, 6-10, 11-15, 16-20,
@ 21-25). The 9 floor objects are the same 9 trainers every floor;
@ the band picks which TRAINER_MIRE_Bx_NN party they use. OnLoad clears
@ the current band's trainer flags, so every floor visit is re-fightable.
@ Entry: lobby warp [2] (13,12) -> this map's warp [0] (10,19).
@ Exit: warp [0] (10,19) -> lobby warp [2]. The stairs are at (10,2),
@ gated by the coord trigger at (10,3): warps cannot be gated, so the
@ trigger script runs instead. No wild encounters on floors
@ (no wild_encounters.json entry) - trainers only.
@ Egg roll: script-side only, in the trainer scripts below (90% chance
@ of an egg of a random party mon of the trainer just beaten). The
@ global wild rates (1/25, 1/50, 1/100, 1/250) are untouched.
@ Boss: wild BRELOOM, level 18/22/26/30/34 by band, via the
@ CreateWildMonFromVars special (setwildbattle takes a literal level
@ only). Boss egg chance is 30% on every boss win (raised from 15%).

CanopyMireFloor_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, CanopyMireFloor_OnLoad
	.byte 0

@ First entry from the lobby: VAR_MIRE_FLOOR is 0, so start at floor 1.
@ Every load: fresh floor attempt - count and boss flag reset, and the
@ current band's trainer flags cleared so all 9 are re-fightable.
CanopyMireFloor_OnLoad:
	goto_if_eq VAR_MIRE_FLOOR, 0, CanopyMireFloor_OnLoadFirstEntry
	goto CanopyMireFloor_OnLoadClear
	end

CanopyMireFloor_OnLoadFirstEntry:
	setvar VAR_MIRE_FLOOR, 1
CanopyMireFloor_OnLoadClear:
	setvar VAR_MIRE_FLOOR_COUNT, 0
	setvar VAR_MIRE_FLOOR_BOSS, 0
	goto_if_lt VAR_MIRE_FLOOR, 6, CanopyMireFloor_OnLoadClearBand1
	goto_if_lt VAR_MIRE_FLOOR, 11, CanopyMireFloor_OnLoadClearBand2
	goto_if_lt VAR_MIRE_FLOOR, 16, CanopyMireFloor_OnLoadClearBand3
	goto_if_lt VAR_MIRE_FLOOR, 21, CanopyMireFloor_OnLoadClearBand4
	cleartrainerflag TRAINER_MIRE_B5_01
	cleartrainerflag TRAINER_MIRE_B5_02
	cleartrainerflag TRAINER_MIRE_B5_03
	cleartrainerflag TRAINER_MIRE_B5_04
	cleartrainerflag TRAINER_MIRE_B5_05
	cleartrainerflag TRAINER_MIRE_B5_06
	cleartrainerflag TRAINER_MIRE_B5_07
	cleartrainerflag TRAINER_MIRE_B5_08
	cleartrainerflag TRAINER_MIRE_B5_09
	end

CanopyMireFloor_OnLoadClearBand1:
	cleartrainerflag TRAINER_MIRE_B1_01
	cleartrainerflag TRAINER_MIRE_B1_02
	cleartrainerflag TRAINER_MIRE_B1_03
	cleartrainerflag TRAINER_MIRE_B1_04
	cleartrainerflag TRAINER_MIRE_B1_05
	cleartrainerflag TRAINER_MIRE_B1_06
	cleartrainerflag TRAINER_MIRE_B1_07
	cleartrainerflag TRAINER_MIRE_B1_08
	cleartrainerflag TRAINER_MIRE_B1_09
	end

CanopyMireFloor_OnLoadClearBand2:
	cleartrainerflag TRAINER_MIRE_B2_01
	cleartrainerflag TRAINER_MIRE_B2_02
	cleartrainerflag TRAINER_MIRE_B2_03
	cleartrainerflag TRAINER_MIRE_B2_04
	cleartrainerflag TRAINER_MIRE_B2_05
	cleartrainerflag TRAINER_MIRE_B2_06
	cleartrainerflag TRAINER_MIRE_B2_07
	cleartrainerflag TRAINER_MIRE_B2_08
	cleartrainerflag TRAINER_MIRE_B2_09
	end

CanopyMireFloor_OnLoadClearBand3:
	cleartrainerflag TRAINER_MIRE_B3_01
	cleartrainerflag TRAINER_MIRE_B3_02
	cleartrainerflag TRAINER_MIRE_B3_03
	cleartrainerflag TRAINER_MIRE_B3_04
	cleartrainerflag TRAINER_MIRE_B3_05
	cleartrainerflag TRAINER_MIRE_B3_06
	cleartrainerflag TRAINER_MIRE_B3_07
	cleartrainerflag TRAINER_MIRE_B3_08
	cleartrainerflag TRAINER_MIRE_B3_09
	end

CanopyMireFloor_OnLoadClearBand4:
	cleartrainerflag TRAINER_MIRE_B4_01
	cleartrainerflag TRAINER_MIRE_B4_02
	cleartrainerflag TRAINER_MIRE_B4_03
	cleartrainerflag TRAINER_MIRE_B4_04
	cleartrainerflag TRAINER_MIRE_B4_05
	cleartrainerflag TRAINER_MIRE_B4_06
	cleartrainerflag TRAINER_MIRE_B4_07
	cleartrainerflag TRAINER_MIRE_B4_08
	cleartrainerflag TRAINER_MIRE_B4_09
	end

CanopyMireFloor_EventScript_Trainer01::
	lock
	faceplayer
	goto_if_lt VAR_MIRE_FLOOR, 6, CanopyMireFloor_EventScript_Trainer01_Band1
	goto_if_lt VAR_MIRE_FLOOR, 11, CanopyMireFloor_EventScript_Trainer01_Band2
	goto_if_lt VAR_MIRE_FLOOR, 16, CanopyMireFloor_EventScript_Trainer01_Band3
	goto_if_lt VAR_MIRE_FLOOR, 21, CanopyMireFloor_EventScript_Trainer01_Band4
	goto CanopyMireFloor_EventScript_Trainer01_Band5
	end

CanopyMireFloor_EventScript_Trainer01_Band1::
	goto_if_defeated TRAINER_MIRE_B1_01, CanopyMireFloor_EventScript_Trainer01_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_WURMPLE
	setvar VAR_0x8005, SPECIES_CATERPIE
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_MIRE_B1_01, CanopyMireFloor_Text_Trainer01Intro, CanopyMireFloor_Text_Trainer01Defeated
	goto CanopyMireFloor_EventScript_Trainer01_Win
	end

CanopyMireFloor_EventScript_Trainer01_Band2::
	goto_if_defeated TRAINER_MIRE_B2_01, CanopyMireFloor_EventScript_Trainer01_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_BEAUTIFLY
	setvar VAR_0x8005, SPECIES_WURMPLE
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_MIRE_B2_01, CanopyMireFloor_Text_Trainer01Intro, CanopyMireFloor_Text_Trainer01Defeated
	goto CanopyMireFloor_EventScript_Trainer01_Win
	end

CanopyMireFloor_EventScript_Trainer01_Band3::
	goto_if_defeated TRAINER_MIRE_B3_01, CanopyMireFloor_EventScript_Trainer01_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_BEAUTIFLY
	setvar VAR_0x8005, SPECIES_DUSTOX
	setvar VAR_0x8006, SPECIES_SURSKIT
	trainerbattle_single TRAINER_MIRE_B3_01, CanopyMireFloor_Text_Trainer01Intro, CanopyMireFloor_Text_Trainer01Defeated
	goto CanopyMireFloor_EventScript_Trainer01_Win
	end

CanopyMireFloor_EventScript_Trainer01_Band4::
	goto_if_defeated TRAINER_MIRE_B4_01, CanopyMireFloor_EventScript_Trainer01_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_BEAUTIFLY
	setvar VAR_0x8005, SPECIES_MASQUERAIN
	setvar VAR_0x8006, SPECIES_DUSTOX
	trainerbattle_single TRAINER_MIRE_B4_01, CanopyMireFloor_Text_Trainer01Intro, CanopyMireFloor_Text_Trainer01Defeated
	goto CanopyMireFloor_EventScript_Trainer01_Win
	end

CanopyMireFloor_EventScript_Trainer01_Band5::
	goto_if_defeated TRAINER_MIRE_B5_01, CanopyMireFloor_EventScript_Trainer01_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_BEAUTIFLY
	setvar VAR_0x8005, SPECIES_MASQUERAIN
	setvar VAR_0x8006, SPECIES_DUSTOX
	trainerbattle_single TRAINER_MIRE_B5_01, CanopyMireFloor_Text_Trainer01Intro, CanopyMireFloor_Text_Trainer01Defeated
	goto CanopyMireFloor_EventScript_Trainer01_Win
	end

CanopyMireFloor_EventScript_Trainer01_Win::
	addvar VAR_MIRE_FLOOR_COUNT, 1
	msgbox CanopyMireFloor_Text_HealOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CanopyMireFloor_EventScript_Trainer01_NoHeal
	special HealPlayerParty
	msgbox CanopyMireFloor_Text_Healed, MSGBOX_DEFAULT
CanopyMireFloor_EventScript_Trainer01_NoHeal::
	call CanopyMireFloor_EventScript_EggRoll
	goto_if_eq VAR_MIRE_FLOOR_COUNT, 9, CanopyMireFloor_EventScript_Trainer01_BossReady
	release
	end

CanopyMireFloor_EventScript_Trainer01_BossReady::
	msgbox CanopyMireFloor_Text_BossReady, MSGBOX_DEFAULT
	release
	end

CanopyMireFloor_EventScript_Trainer01_AlreadyBeaten::
	msgbox CanopyMireFloor_Text_AlreadyBeaten, MSGBOX_DEFAULT
	release
	end

CanopyMireFloor_EventScript_Trainer02::
	lock
	faceplayer
	goto_if_lt VAR_MIRE_FLOOR, 6, CanopyMireFloor_EventScript_Trainer02_Band1
	goto_if_lt VAR_MIRE_FLOOR, 11, CanopyMireFloor_EventScript_Trainer02_Band2
	goto_if_lt VAR_MIRE_FLOOR, 16, CanopyMireFloor_EventScript_Trainer02_Band3
	goto_if_lt VAR_MIRE_FLOOR, 21, CanopyMireFloor_EventScript_Trainer02_Band4
	goto CanopyMireFloor_EventScript_Trainer02_Band5
	end

CanopyMireFloor_EventScript_Trainer02_Band1::
	goto_if_defeated TRAINER_MIRE_B1_02, CanopyMireFloor_EventScript_Trainer02_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_LOTAD
	setvar VAR_0x8005, SPECIES_SHROOMISH
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_MIRE_B1_02, CanopyMireFloor_Text_Trainer02Intro, CanopyMireFloor_Text_Trainer02Defeated
	goto CanopyMireFloor_EventScript_Trainer02_Win
	end

CanopyMireFloor_EventScript_Trainer02_Band2::
	goto_if_defeated TRAINER_MIRE_B2_02, CanopyMireFloor_EventScript_Trainer02_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_LOMBRE
	setvar VAR_0x8005, SPECIES_SHROOMISH
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_MIRE_B2_02, CanopyMireFloor_Text_Trainer02Intro, CanopyMireFloor_Text_Trainer02Defeated
	goto CanopyMireFloor_EventScript_Trainer02_Win
	end

CanopyMireFloor_EventScript_Trainer02_Band3::
	goto_if_defeated TRAINER_MIRE_B3_02, CanopyMireFloor_EventScript_Trainer02_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_LOMBRE
	setvar VAR_0x8005, SPECIES_BRELOOM
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_MIRE_B3_02, CanopyMireFloor_Text_Trainer02Intro, CanopyMireFloor_Text_Trainer02Defeated
	goto CanopyMireFloor_EventScript_Trainer02_Win
	end

CanopyMireFloor_EventScript_Trainer02_Band4::
	goto_if_defeated TRAINER_MIRE_B4_02, CanopyMireFloor_EventScript_Trainer02_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_LUDICOLO
	setvar VAR_0x8005, SPECIES_BRELOOM
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_MIRE_B4_02, CanopyMireFloor_Text_Trainer02Intro, CanopyMireFloor_Text_Trainer02Defeated
	goto CanopyMireFloor_EventScript_Trainer02_Win
	end

CanopyMireFloor_EventScript_Trainer02_Band5::
	goto_if_defeated TRAINER_MIRE_B5_02, CanopyMireFloor_EventScript_Trainer02_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_LUDICOLO
	setvar VAR_0x8005, SPECIES_BRELOOM
	setvar VAR_0x8006, SPECIES_LOMBRE
	trainerbattle_single TRAINER_MIRE_B5_02, CanopyMireFloor_Text_Trainer02Intro, CanopyMireFloor_Text_Trainer02Defeated
	goto CanopyMireFloor_EventScript_Trainer02_Win
	end

CanopyMireFloor_EventScript_Trainer02_Win::
	addvar VAR_MIRE_FLOOR_COUNT, 1
	msgbox CanopyMireFloor_Text_HealOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CanopyMireFloor_EventScript_Trainer02_NoHeal
	special HealPlayerParty
	msgbox CanopyMireFloor_Text_Healed, MSGBOX_DEFAULT
CanopyMireFloor_EventScript_Trainer02_NoHeal::
	call CanopyMireFloor_EventScript_EggRoll
	goto_if_eq VAR_MIRE_FLOOR_COUNT, 9, CanopyMireFloor_EventScript_Trainer02_BossReady
	release
	end

CanopyMireFloor_EventScript_Trainer02_BossReady::
	msgbox CanopyMireFloor_Text_BossReady, MSGBOX_DEFAULT
	release
	end

CanopyMireFloor_EventScript_Trainer02_AlreadyBeaten::
	msgbox CanopyMireFloor_Text_AlreadyBeaten, MSGBOX_DEFAULT
	release
	end

CanopyMireFloor_EventScript_Trainer03::
	lock
	faceplayer
	goto_if_lt VAR_MIRE_FLOOR, 6, CanopyMireFloor_EventScript_Trainer03_Band1
	goto_if_lt VAR_MIRE_FLOOR, 11, CanopyMireFloor_EventScript_Trainer03_Band2
	goto_if_lt VAR_MIRE_FLOOR, 16, CanopyMireFloor_EventScript_Trainer03_Band3
	goto_if_lt VAR_MIRE_FLOOR, 21, CanopyMireFloor_EventScript_Trainer03_Band4
	goto CanopyMireFloor_EventScript_Trainer03_Band5
	end

CanopyMireFloor_EventScript_Trainer03_Band1::
	goto_if_defeated TRAINER_MIRE_B1_03, CanopyMireFloor_EventScript_Trainer03_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_SEEDOT
	setvar VAR_0x8005, SPECIES_SHROOMISH
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_MIRE_B1_03, CanopyMireFloor_Text_Trainer03Intro, CanopyMireFloor_Text_Trainer03Defeated
	goto CanopyMireFloor_EventScript_Trainer03_Win
	end

CanopyMireFloor_EventScript_Trainer03_Band2::
	goto_if_defeated TRAINER_MIRE_B2_03, CanopyMireFloor_EventScript_Trainer03_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_NUZLEAF
	setvar VAR_0x8005, SPECIES_SHROOMISH
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_MIRE_B2_03, CanopyMireFloor_Text_Trainer03Intro, CanopyMireFloor_Text_Trainer03Defeated
	goto CanopyMireFloor_EventScript_Trainer03_Win
	end

CanopyMireFloor_EventScript_Trainer03_Band3::
	goto_if_defeated TRAINER_MIRE_B3_03, CanopyMireFloor_EventScript_Trainer03_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_NUZLEAF
	setvar VAR_0x8005, SPECIES_BRELOOM
	setvar VAR_0x8006, SPECIES_SEEDOT
	trainerbattle_single TRAINER_MIRE_B3_03, CanopyMireFloor_Text_Trainer03Intro, CanopyMireFloor_Text_Trainer03Defeated
	goto CanopyMireFloor_EventScript_Trainer03_Win
	end

CanopyMireFloor_EventScript_Trainer03_Band4::
	goto_if_defeated TRAINER_MIRE_B4_03, CanopyMireFloor_EventScript_Trainer03_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_SHIFTRY
	setvar VAR_0x8005, SPECIES_BRELOOM
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_MIRE_B4_03, CanopyMireFloor_Text_Trainer03Intro, CanopyMireFloor_Text_Trainer03Defeated
	goto CanopyMireFloor_EventScript_Trainer03_Win
	end

CanopyMireFloor_EventScript_Trainer03_Band5::
	goto_if_defeated TRAINER_MIRE_B5_03, CanopyMireFloor_EventScript_Trainer03_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_SHIFTRY
	setvar VAR_0x8005, SPECIES_BRELOOM
	setvar VAR_0x8006, SPECIES_NUZLEAF
	trainerbattle_single TRAINER_MIRE_B5_03, CanopyMireFloor_Text_Trainer03Intro, CanopyMireFloor_Text_Trainer03Defeated
	goto CanopyMireFloor_EventScript_Trainer03_Win
	end

CanopyMireFloor_EventScript_Trainer03_Win::
	addvar VAR_MIRE_FLOOR_COUNT, 1
	msgbox CanopyMireFloor_Text_HealOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CanopyMireFloor_EventScript_Trainer03_NoHeal
	special HealPlayerParty
	msgbox CanopyMireFloor_Text_Healed, MSGBOX_DEFAULT
CanopyMireFloor_EventScript_Trainer03_NoHeal::
	call CanopyMireFloor_EventScript_EggRoll
	goto_if_eq VAR_MIRE_FLOOR_COUNT, 9, CanopyMireFloor_EventScript_Trainer03_BossReady
	release
	end

CanopyMireFloor_EventScript_Trainer03_BossReady::
	msgbox CanopyMireFloor_Text_BossReady, MSGBOX_DEFAULT
	release
	end

CanopyMireFloor_EventScript_Trainer03_AlreadyBeaten::
	msgbox CanopyMireFloor_Text_AlreadyBeaten, MSGBOX_DEFAULT
	release
	end

CanopyMireFloor_EventScript_Trainer04::
	lock
	faceplayer
	goto_if_lt VAR_MIRE_FLOOR, 6, CanopyMireFloor_EventScript_Trainer04_Band1
	goto_if_lt VAR_MIRE_FLOOR, 11, CanopyMireFloor_EventScript_Trainer04_Band2
	goto_if_lt VAR_MIRE_FLOOR, 16, CanopyMireFloor_EventScript_Trainer04_Band3
	goto_if_lt VAR_MIRE_FLOOR, 21, CanopyMireFloor_EventScript_Trainer04_Band4
	goto CanopyMireFloor_EventScript_Trainer04_Band5
	end

CanopyMireFloor_EventScript_Trainer04_Band1::
	goto_if_defeated TRAINER_MIRE_B1_04, CanopyMireFloor_EventScript_Trainer04_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_CATERPIE
	setvar VAR_0x8005, SPECIES_WURMPLE
	setvar VAR_0x8006, SPECIES_SURSKIT
	trainerbattle_single TRAINER_MIRE_B1_04, CanopyMireFloor_Text_Trainer04Intro, CanopyMireFloor_Text_Trainer04Defeated
	goto CanopyMireFloor_EventScript_Trainer04_Win
	end

CanopyMireFloor_EventScript_Trainer04_Band2::
	goto_if_defeated TRAINER_MIRE_B2_04, CanopyMireFloor_EventScript_Trainer04_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_BUTTERFREE
	setvar VAR_0x8005, SPECIES_SURSKIT
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_MIRE_B2_04, CanopyMireFloor_Text_Trainer04Intro, CanopyMireFloor_Text_Trainer04Defeated
	goto CanopyMireFloor_EventScript_Trainer04_Win
	end

CanopyMireFloor_EventScript_Trainer04_Band3::
	goto_if_defeated TRAINER_MIRE_B3_04, CanopyMireFloor_EventScript_Trainer04_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_BUTTERFREE
	setvar VAR_0x8005, SPECIES_MASQUERAIN
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_MIRE_B3_04, CanopyMireFloor_Text_Trainer04Intro, CanopyMireFloor_Text_Trainer04Defeated
	goto CanopyMireFloor_EventScript_Trainer04_Win
	end

CanopyMireFloor_EventScript_Trainer04_Band4::
	goto_if_defeated TRAINER_MIRE_B4_04, CanopyMireFloor_EventScript_Trainer04_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_BUTTERFREE
	setvar VAR_0x8005, SPECIES_MASQUERAIN
	setvar VAR_0x8006, SPECIES_BEAUTIFLY
	trainerbattle_single TRAINER_MIRE_B4_04, CanopyMireFloor_Text_Trainer04Intro, CanopyMireFloor_Text_Trainer04Defeated
	goto CanopyMireFloor_EventScript_Trainer04_Win
	end

CanopyMireFloor_EventScript_Trainer04_Band5::
	goto_if_defeated TRAINER_MIRE_B5_04, CanopyMireFloor_EventScript_Trainer04_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_BUTTERFREE
	setvar VAR_0x8005, SPECIES_MASQUERAIN
	setvar VAR_0x8006, SPECIES_DUSTOX
	trainerbattle_single TRAINER_MIRE_B5_04, CanopyMireFloor_Text_Trainer04Intro, CanopyMireFloor_Text_Trainer04Defeated
	goto CanopyMireFloor_EventScript_Trainer04_Win
	end

CanopyMireFloor_EventScript_Trainer04_Win::
	addvar VAR_MIRE_FLOOR_COUNT, 1
	msgbox CanopyMireFloor_Text_HealOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CanopyMireFloor_EventScript_Trainer04_NoHeal
	special HealPlayerParty
	msgbox CanopyMireFloor_Text_Healed, MSGBOX_DEFAULT
CanopyMireFloor_EventScript_Trainer04_NoHeal::
	call CanopyMireFloor_EventScript_EggRoll
	goto_if_eq VAR_MIRE_FLOOR_COUNT, 9, CanopyMireFloor_EventScript_Trainer04_BossReady
	release
	end

CanopyMireFloor_EventScript_Trainer04_BossReady::
	msgbox CanopyMireFloor_Text_BossReady, MSGBOX_DEFAULT
	release
	end

CanopyMireFloor_EventScript_Trainer04_AlreadyBeaten::
	msgbox CanopyMireFloor_Text_AlreadyBeaten, MSGBOX_DEFAULT
	release
	end

CanopyMireFloor_EventScript_Trainer05::
	lock
	faceplayer
	goto_if_lt VAR_MIRE_FLOOR, 6, CanopyMireFloor_EventScript_Trainer05_Band1
	goto_if_lt VAR_MIRE_FLOOR, 11, CanopyMireFloor_EventScript_Trainer05_Band2
	goto_if_lt VAR_MIRE_FLOOR, 16, CanopyMireFloor_EventScript_Trainer05_Band3
	goto_if_lt VAR_MIRE_FLOOR, 21, CanopyMireFloor_EventScript_Trainer05_Band4
	goto CanopyMireFloor_EventScript_Trainer05_Band5
	end

CanopyMireFloor_EventScript_Trainer05_Band1::
	goto_if_defeated TRAINER_MIRE_B1_05, CanopyMireFloor_EventScript_Trainer05_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_SHROOMISH
	setvar VAR_0x8005, SPECIES_LOTAD
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_MIRE_B1_05, CanopyMireFloor_Text_Trainer05Intro, CanopyMireFloor_Text_Trainer05Defeated
	goto CanopyMireFloor_EventScript_Trainer05_Win
	end

CanopyMireFloor_EventScript_Trainer05_Band2::
	goto_if_defeated TRAINER_MIRE_B2_05, CanopyMireFloor_EventScript_Trainer05_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_BRELOOM
	setvar VAR_0x8005, SPECIES_LOTAD
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_MIRE_B2_05, CanopyMireFloor_Text_Trainer05Intro, CanopyMireFloor_Text_Trainer05Defeated
	goto CanopyMireFloor_EventScript_Trainer05_Win
	end

CanopyMireFloor_EventScript_Trainer05_Band3::
	goto_if_defeated TRAINER_MIRE_B3_05, CanopyMireFloor_EventScript_Trainer05_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_BRELOOM
	setvar VAR_0x8005, SPECIES_LOMBRE
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_MIRE_B3_05, CanopyMireFloor_Text_Trainer05Intro, CanopyMireFloor_Text_Trainer05Defeated
	goto CanopyMireFloor_EventScript_Trainer05_Win
	end

CanopyMireFloor_EventScript_Trainer05_Band4::
	goto_if_defeated TRAINER_MIRE_B4_05, CanopyMireFloor_EventScript_Trainer05_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_BRELOOM
	setvar VAR_0x8005, SPECIES_LUDICOLO
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_MIRE_B4_05, CanopyMireFloor_Text_Trainer05Intro, CanopyMireFloor_Text_Trainer05Defeated
	goto CanopyMireFloor_EventScript_Trainer05_Win
	end

CanopyMireFloor_EventScript_Trainer05_Band5::
	goto_if_defeated TRAINER_MIRE_B5_05, CanopyMireFloor_EventScript_Trainer05_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_BRELOOM
	setvar VAR_0x8005, SPECIES_LUDICOLO
	setvar VAR_0x8006, SPECIES_SHROOMISH
	trainerbattle_single TRAINER_MIRE_B5_05, CanopyMireFloor_Text_Trainer05Intro, CanopyMireFloor_Text_Trainer05Defeated
	goto CanopyMireFloor_EventScript_Trainer05_Win
	end

CanopyMireFloor_EventScript_Trainer05_Win::
	addvar VAR_MIRE_FLOOR_COUNT, 1
	msgbox CanopyMireFloor_Text_HealOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CanopyMireFloor_EventScript_Trainer05_NoHeal
	special HealPlayerParty
	msgbox CanopyMireFloor_Text_Healed, MSGBOX_DEFAULT
CanopyMireFloor_EventScript_Trainer05_NoHeal::
	call CanopyMireFloor_EventScript_EggRoll
	goto_if_eq VAR_MIRE_FLOOR_COUNT, 9, CanopyMireFloor_EventScript_Trainer05_BossReady
	release
	end

CanopyMireFloor_EventScript_Trainer05_BossReady::
	msgbox CanopyMireFloor_Text_BossReady, MSGBOX_DEFAULT
	release
	end

CanopyMireFloor_EventScript_Trainer05_AlreadyBeaten::
	msgbox CanopyMireFloor_Text_AlreadyBeaten, MSGBOX_DEFAULT
	release
	end

CanopyMireFloor_EventScript_Trainer06::
	lock
	faceplayer
	goto_if_lt VAR_MIRE_FLOOR, 6, CanopyMireFloor_EventScript_Trainer06_Band1
	goto_if_lt VAR_MIRE_FLOOR, 11, CanopyMireFloor_EventScript_Trainer06_Band2
	goto_if_lt VAR_MIRE_FLOOR, 16, CanopyMireFloor_EventScript_Trainer06_Band3
	goto_if_lt VAR_MIRE_FLOOR, 21, CanopyMireFloor_EventScript_Trainer06_Band4
	goto CanopyMireFloor_EventScript_Trainer06_Band5
	end

CanopyMireFloor_EventScript_Trainer06_Band1::
	goto_if_defeated TRAINER_MIRE_B1_06, CanopyMireFloor_EventScript_Trainer06_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_SEEDOT
	setvar VAR_0x8005, SPECIES_LOTAD
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_MIRE_B1_06, CanopyMireFloor_Text_Trainer06Intro, CanopyMireFloor_Text_Trainer06Defeated
	goto CanopyMireFloor_EventScript_Trainer06_Win
	end

CanopyMireFloor_EventScript_Trainer06_Band2::
	goto_if_defeated TRAINER_MIRE_B2_06, CanopyMireFloor_EventScript_Trainer06_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_NUZLEAF
	setvar VAR_0x8005, SPECIES_LOMBRE
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_MIRE_B2_06, CanopyMireFloor_Text_Trainer06Intro, CanopyMireFloor_Text_Trainer06Defeated
	goto CanopyMireFloor_EventScript_Trainer06_Win
	end

CanopyMireFloor_EventScript_Trainer06_Band3::
	goto_if_defeated TRAINER_MIRE_B3_06, CanopyMireFloor_EventScript_Trainer06_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_SHIFTRY
	setvar VAR_0x8005, SPECIES_LOMBRE
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_MIRE_B3_06, CanopyMireFloor_Text_Trainer06Intro, CanopyMireFloor_Text_Trainer06Defeated
	goto CanopyMireFloor_EventScript_Trainer06_Win
	end

CanopyMireFloor_EventScript_Trainer06_Band4::
	goto_if_defeated TRAINER_MIRE_B4_06, CanopyMireFloor_EventScript_Trainer06_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_SHIFTRY
	setvar VAR_0x8005, SPECIES_LUDICOLO
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_MIRE_B4_06, CanopyMireFloor_Text_Trainer06Intro, CanopyMireFloor_Text_Trainer06Defeated
	goto CanopyMireFloor_EventScript_Trainer06_Win
	end

CanopyMireFloor_EventScript_Trainer06_Band5::
	goto_if_defeated TRAINER_MIRE_B5_06, CanopyMireFloor_EventScript_Trainer06_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_SHIFTRY
	setvar VAR_0x8005, SPECIES_LUDICOLO
	setvar VAR_0x8006, SPECIES_NUZLEAF
	trainerbattle_single TRAINER_MIRE_B5_06, CanopyMireFloor_Text_Trainer06Intro, CanopyMireFloor_Text_Trainer06Defeated
	goto CanopyMireFloor_EventScript_Trainer06_Win
	end

CanopyMireFloor_EventScript_Trainer06_Win::
	addvar VAR_MIRE_FLOOR_COUNT, 1
	msgbox CanopyMireFloor_Text_HealOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CanopyMireFloor_EventScript_Trainer06_NoHeal
	special HealPlayerParty
	msgbox CanopyMireFloor_Text_Healed, MSGBOX_DEFAULT
CanopyMireFloor_EventScript_Trainer06_NoHeal::
	call CanopyMireFloor_EventScript_EggRoll
	goto_if_eq VAR_MIRE_FLOOR_COUNT, 9, CanopyMireFloor_EventScript_Trainer06_BossReady
	release
	end

CanopyMireFloor_EventScript_Trainer06_BossReady::
	msgbox CanopyMireFloor_Text_BossReady, MSGBOX_DEFAULT
	release
	end

CanopyMireFloor_EventScript_Trainer06_AlreadyBeaten::
	msgbox CanopyMireFloor_Text_AlreadyBeaten, MSGBOX_DEFAULT
	release
	end

CanopyMireFloor_EventScript_Trainer07::
	lock
	faceplayer
	goto_if_lt VAR_MIRE_FLOOR, 6, CanopyMireFloor_EventScript_Trainer07_Band1
	goto_if_lt VAR_MIRE_FLOOR, 11, CanopyMireFloor_EventScript_Trainer07_Band2
	goto_if_lt VAR_MIRE_FLOOR, 16, CanopyMireFloor_EventScript_Trainer07_Band3
	goto_if_lt VAR_MIRE_FLOOR, 21, CanopyMireFloor_EventScript_Trainer07_Band4
	goto CanopyMireFloor_EventScript_Trainer07_Band5
	end

CanopyMireFloor_EventScript_Trainer07_Band1::
	goto_if_defeated TRAINER_MIRE_B1_07, CanopyMireFloor_EventScript_Trainer07_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_SURSKIT
	setvar VAR_0x8005, SPECIES_WURMPLE
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_MIRE_B1_07, CanopyMireFloor_Text_Trainer07Intro, CanopyMireFloor_Text_Trainer07Defeated
	goto CanopyMireFloor_EventScript_Trainer07_Win
	end

CanopyMireFloor_EventScript_Trainer07_Band2::
	goto_if_defeated TRAINER_MIRE_B2_07, CanopyMireFloor_EventScript_Trainer07_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_MASQUERAIN
	setvar VAR_0x8005, SPECIES_WURMPLE
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_MIRE_B2_07, CanopyMireFloor_Text_Trainer07Intro, CanopyMireFloor_Text_Trainer07Defeated
	goto CanopyMireFloor_EventScript_Trainer07_Win
	end

CanopyMireFloor_EventScript_Trainer07_Band3::
	goto_if_defeated TRAINER_MIRE_B3_07, CanopyMireFloor_EventScript_Trainer07_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_MASQUERAIN
	setvar VAR_0x8005, SPECIES_DUSTOX
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_MIRE_B3_07, CanopyMireFloor_Text_Trainer07Intro, CanopyMireFloor_Text_Trainer07Defeated
	goto CanopyMireFloor_EventScript_Trainer07_Win
	end

CanopyMireFloor_EventScript_Trainer07_Band4::
	goto_if_defeated TRAINER_MIRE_B4_07, CanopyMireFloor_EventScript_Trainer07_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_MASQUERAIN
	setvar VAR_0x8005, SPECIES_BEAUTIFLY
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_MIRE_B4_07, CanopyMireFloor_Text_Trainer07Intro, CanopyMireFloor_Text_Trainer07Defeated
	goto CanopyMireFloor_EventScript_Trainer07_Win
	end

CanopyMireFloor_EventScript_Trainer07_Band5::
	goto_if_defeated TRAINER_MIRE_B5_07, CanopyMireFloor_EventScript_Trainer07_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_MASQUERAIN
	setvar VAR_0x8005, SPECIES_BEAUTIFLY
	setvar VAR_0x8006, SPECIES_BUTTERFREE
	trainerbattle_single TRAINER_MIRE_B5_07, CanopyMireFloor_Text_Trainer07Intro, CanopyMireFloor_Text_Trainer07Defeated
	goto CanopyMireFloor_EventScript_Trainer07_Win
	end

CanopyMireFloor_EventScript_Trainer07_Win::
	addvar VAR_MIRE_FLOOR_COUNT, 1
	msgbox CanopyMireFloor_Text_HealOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CanopyMireFloor_EventScript_Trainer07_NoHeal
	special HealPlayerParty
	msgbox CanopyMireFloor_Text_Healed, MSGBOX_DEFAULT
CanopyMireFloor_EventScript_Trainer07_NoHeal::
	call CanopyMireFloor_EventScript_EggRoll
	goto_if_eq VAR_MIRE_FLOOR_COUNT, 9, CanopyMireFloor_EventScript_Trainer07_BossReady
	release
	end

CanopyMireFloor_EventScript_Trainer07_BossReady::
	msgbox CanopyMireFloor_Text_BossReady, MSGBOX_DEFAULT
	release
	end

CanopyMireFloor_EventScript_Trainer07_AlreadyBeaten::
	msgbox CanopyMireFloor_Text_AlreadyBeaten, MSGBOX_DEFAULT
	release
	end

CanopyMireFloor_EventScript_Trainer08::
	lock
	faceplayer
	goto_if_lt VAR_MIRE_FLOOR, 6, CanopyMireFloor_EventScript_Trainer08_Band1
	goto_if_lt VAR_MIRE_FLOOR, 11, CanopyMireFloor_EventScript_Trainer08_Band2
	goto_if_lt VAR_MIRE_FLOOR, 16, CanopyMireFloor_EventScript_Trainer08_Band3
	goto_if_lt VAR_MIRE_FLOOR, 21, CanopyMireFloor_EventScript_Trainer08_Band4
	goto CanopyMireFloor_EventScript_Trainer08_Band5
	end

CanopyMireFloor_EventScript_Trainer08_Band1::
	goto_if_defeated TRAINER_MIRE_B1_08, CanopyMireFloor_EventScript_Trainer08_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_LOTAD
	setvar VAR_0x8005, SPECIES_CATERPIE
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_MIRE_B1_08, CanopyMireFloor_Text_Trainer08Intro, CanopyMireFloor_Text_Trainer08Defeated
	goto CanopyMireFloor_EventScript_Trainer08_Win
	end

CanopyMireFloor_EventScript_Trainer08_Band2::
	goto_if_defeated TRAINER_MIRE_B2_08, CanopyMireFloor_EventScript_Trainer08_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_LOMBRE
	setvar VAR_0x8005, SPECIES_BUTTERFREE
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_MIRE_B2_08, CanopyMireFloor_Text_Trainer08Intro, CanopyMireFloor_Text_Trainer08Defeated
	goto CanopyMireFloor_EventScript_Trainer08_Win
	end

CanopyMireFloor_EventScript_Trainer08_Band3::
	goto_if_defeated TRAINER_MIRE_B3_08, CanopyMireFloor_EventScript_Trainer08_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_LUDICOLO
	setvar VAR_0x8005, SPECIES_BUTTERFREE
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_MIRE_B3_08, CanopyMireFloor_Text_Trainer08Intro, CanopyMireFloor_Text_Trainer08Defeated
	goto CanopyMireFloor_EventScript_Trainer08_Win
	end

CanopyMireFloor_EventScript_Trainer08_Band4::
	goto_if_defeated TRAINER_MIRE_B4_08, CanopyMireFloor_EventScript_Trainer08_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_LUDICOLO
	setvar VAR_0x8005, SPECIES_BEAUTIFLY
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_MIRE_B4_08, CanopyMireFloor_Text_Trainer08Intro, CanopyMireFloor_Text_Trainer08Defeated
	goto CanopyMireFloor_EventScript_Trainer08_Win
	end

CanopyMireFloor_EventScript_Trainer08_Band5::
	goto_if_defeated TRAINER_MIRE_B5_08, CanopyMireFloor_EventScript_Trainer08_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_LUDICOLO
	setvar VAR_0x8005, SPECIES_BEAUTIFLY
	setvar VAR_0x8006, SPECIES_MASQUERAIN
	trainerbattle_single TRAINER_MIRE_B5_08, CanopyMireFloor_Text_Trainer08Intro, CanopyMireFloor_Text_Trainer08Defeated
	goto CanopyMireFloor_EventScript_Trainer08_Win
	end

CanopyMireFloor_EventScript_Trainer08_Win::
	addvar VAR_MIRE_FLOOR_COUNT, 1
	msgbox CanopyMireFloor_Text_HealOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CanopyMireFloor_EventScript_Trainer08_NoHeal
	special HealPlayerParty
	msgbox CanopyMireFloor_Text_Healed, MSGBOX_DEFAULT
CanopyMireFloor_EventScript_Trainer08_NoHeal::
	call CanopyMireFloor_EventScript_EggRoll
	goto_if_eq VAR_MIRE_FLOOR_COUNT, 9, CanopyMireFloor_EventScript_Trainer08_BossReady
	release
	end

CanopyMireFloor_EventScript_Trainer08_BossReady::
	msgbox CanopyMireFloor_Text_BossReady, MSGBOX_DEFAULT
	release
	end

CanopyMireFloor_EventScript_Trainer08_AlreadyBeaten::
	msgbox CanopyMireFloor_Text_AlreadyBeaten, MSGBOX_DEFAULT
	release
	end

CanopyMireFloor_EventScript_Trainer09::
	lock
	faceplayer
	goto_if_lt VAR_MIRE_FLOOR, 6, CanopyMireFloor_EventScript_Trainer09_Band1
	goto_if_lt VAR_MIRE_FLOOR, 11, CanopyMireFloor_EventScript_Trainer09_Band2
	goto_if_lt VAR_MIRE_FLOOR, 16, CanopyMireFloor_EventScript_Trainer09_Band3
	goto_if_lt VAR_MIRE_FLOOR, 21, CanopyMireFloor_EventScript_Trainer09_Band4
	goto CanopyMireFloor_EventScript_Trainer09_Band5
	end

CanopyMireFloor_EventScript_Trainer09_Band1::
	goto_if_defeated TRAINER_MIRE_B1_09, CanopyMireFloor_EventScript_Trainer09_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_SHROOMISH
	setvar VAR_0x8005, SPECIES_SEEDOT
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_MIRE_B1_09, CanopyMireFloor_Text_Trainer09Intro, CanopyMireFloor_Text_Trainer09Defeated
	goto CanopyMireFloor_EventScript_Trainer09_Win
	end

CanopyMireFloor_EventScript_Trainer09_Band2::
	goto_if_defeated TRAINER_MIRE_B2_09, CanopyMireFloor_EventScript_Trainer09_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_BRELOOM
	setvar VAR_0x8005, SPECIES_NUZLEAF
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_MIRE_B2_09, CanopyMireFloor_Text_Trainer09Intro, CanopyMireFloor_Text_Trainer09Defeated
	goto CanopyMireFloor_EventScript_Trainer09_Win
	end

CanopyMireFloor_EventScript_Trainer09_Band3::
	goto_if_defeated TRAINER_MIRE_B3_09, CanopyMireFloor_EventScript_Trainer09_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_BRELOOM
	setvar VAR_0x8005, SPECIES_SHIFTRY
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_MIRE_B3_09, CanopyMireFloor_Text_Trainer09Intro, CanopyMireFloor_Text_Trainer09Defeated
	goto CanopyMireFloor_EventScript_Trainer09_Win
	end

CanopyMireFloor_EventScript_Trainer09_Band4::
	goto_if_defeated TRAINER_MIRE_B4_09, CanopyMireFloor_EventScript_Trainer09_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_BRELOOM
	setvar VAR_0x8005, SPECIES_SHIFTRY
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_MIRE_B4_09, CanopyMireFloor_Text_Trainer09Intro, CanopyMireFloor_Text_Trainer09Defeated
	goto CanopyMireFloor_EventScript_Trainer09_Win
	end

CanopyMireFloor_EventScript_Trainer09_Band5::
	goto_if_defeated TRAINER_MIRE_B5_09, CanopyMireFloor_EventScript_Trainer09_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_BRELOOM
	setvar VAR_0x8005, SPECIES_SHIFTRY
	setvar VAR_0x8006, SPECIES_LUDICOLO
	trainerbattle_single TRAINER_MIRE_B5_09, CanopyMireFloor_Text_Trainer09Intro, CanopyMireFloor_Text_Trainer09Defeated
	goto CanopyMireFloor_EventScript_Trainer09_Win
	end

CanopyMireFloor_EventScript_Trainer09_Win::
	addvar VAR_MIRE_FLOOR_COUNT, 1
	msgbox CanopyMireFloor_Text_HealOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CanopyMireFloor_EventScript_Trainer09_NoHeal
	special HealPlayerParty
	msgbox CanopyMireFloor_Text_Healed, MSGBOX_DEFAULT
CanopyMireFloor_EventScript_Trainer09_NoHeal::
	call CanopyMireFloor_EventScript_EggRoll
	goto_if_eq VAR_MIRE_FLOOR_COUNT, 9, CanopyMireFloor_EventScript_Trainer09_BossReady
	release
	end

CanopyMireFloor_EventScript_Trainer09_BossReady::
	msgbox CanopyMireFloor_Text_BossReady, MSGBOX_DEFAULT
	release
	end

CanopyMireFloor_EventScript_Trainer09_AlreadyBeaten::
	msgbox CanopyMireFloor_Text_AlreadyBeaten, MSGBOX_DEFAULT
	release
	end

@ Egg roll (dungeon-only by construction: only the floor trainer
@ scripts call it). VAR_0x8004/0x8005/0x8006 hold the beaten trainer's
@ party species (SPECIES_NONE for empty slots), set before the call.
@ 90% chance of an egg; if it hits, one of the 3 slots is picked at
@ random. Empty slot or full party: no egg, no message spam (full
@ party gets one short line). The boss does NOT get this roll.
CanopyMireFloor_EventScript_EggRoll::
	randompercentage 90
	goto_if_eq VAR_RESULT, FALSE, CanopyMireFloor_EventScript_EggRollEnd
	random 3
	goto_if_eq VAR_RESULT, 0, CanopyMireFloor_EventScript_EggRollSlot1
	goto_if_eq VAR_RESULT, 1, CanopyMireFloor_EventScript_EggRollSlot2
	copyvar VAR_RESULT, VAR_0x8006
	goto CanopyMireFloor_EventScript_EggRollCheck
	end

CanopyMireFloor_EventScript_EggRollSlot1::
	copyvar VAR_RESULT, VAR_0x8004
	goto CanopyMireFloor_EventScript_EggRollCheck
	end

CanopyMireFloor_EventScript_EggRollSlot2::
	copyvar VAR_RESULT, VAR_0x8005
	goto CanopyMireFloor_EventScript_EggRollCheck
	end

CanopyMireFloor_EventScript_EggRollCheck::
	goto_if_eq VAR_RESULT, SPECIES_NONE, CanopyMireFloor_EventScript_EggRollEnd
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, CanopyMireFloor_EventScript_EggRollPartyFull
	bufferspeciesname STR_VAR_1, VAR_RESULT
	playfanfare MUS_OBTAIN_ITEM
	message CanopyMireFloor_Text_ReceivedEgg
	waitfanfare
	giveegg VAR_RESULT
CanopyMireFloor_EventScript_EggRollEnd::
	return

CanopyMireFloor_EventScript_EggRollPartyFull::
	msgbox CanopyMireFloor_Text_PartyFull, MSGBOX_DEFAULT
	return

@ Boss: only talks when all 9 trainers on the floor are beaten.
@ Lose or run and the boss stays - retry any time.
@ (Battle/outcome pattern: Route120 Kecleon, old lobby boss.)
CanopyMireFloor_EventScript_BreloomBoss::
	lock
	faceplayer
	goto_if_eq VAR_MIRE_FLOOR_BOSS, 1, CanopyMireFloor_EventScript_BreloomBossDone
	goto_if_eq VAR_MIRE_FLOOR_COUNT, 9, CanopyMireFloor_EventScript_BreloomBossBattle
	msgbox CanopyMireFloor_Text_BossLocked, MSGBOX_DEFAULT
	release
	end

CanopyMireFloor_EventScript_BreloomBossDone::
	msgbox CanopyMireFloor_Text_BossDone, MSGBOX_DEFAULT
	release
	end

CanopyMireFloor_EventScript_BreloomBossBattle::
	msgbox CanopyMireFloor_Text_BreloomBoss, MSGBOX_DEFAULT
	goto_if_lt VAR_MIRE_FLOOR, 6, CanopyMireFloor_EventScript_BreloomBossLv18
	goto_if_lt VAR_MIRE_FLOOR, 11, CanopyMireFloor_EventScript_BreloomBossLv22
	goto_if_lt VAR_MIRE_FLOOR, 16, CanopyMireFloor_EventScript_BreloomBossLv26
	goto_if_lt VAR_MIRE_FLOOR, 21, CanopyMireFloor_EventScript_BreloomBossLv30
	setvar VAR_0x8005, 34
	goto CanopyMireFloor_EventScript_BreloomBossFight
	end

CanopyMireFloor_EventScript_BreloomBossLv18::
	setvar VAR_0x8005, 18
	goto CanopyMireFloor_EventScript_BreloomBossFight
	end

CanopyMireFloor_EventScript_BreloomBossLv22::
	setvar VAR_0x8005, 22
	goto CanopyMireFloor_EventScript_BreloomBossFight
	end

CanopyMireFloor_EventScript_BreloomBossLv26::
	setvar VAR_0x8005, 26
	goto CanopyMireFloor_EventScript_BreloomBossFight
	end

CanopyMireFloor_EventScript_BreloomBossLv30::
	setvar VAR_0x8005, 30
	goto CanopyMireFloor_EventScript_BreloomBossFight
	end

CanopyMireFloor_EventScript_BreloomBossFight::
	setvar VAR_0x8004, SPECIES_BRELOOM
	special CreateWildMonFromVars
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, CanopyMireFloor_EventScript_BreloomBossWin
	release
	end

@ Win: guaranteed loot first (bag-space checks FIRST - full bag means
@ the boss is NOT beaten and the stairs stay locked), then the 30%
@ egg roll (raised from the old 15%).
CanopyMireFloor_EventScript_BreloomBossWin::
	checkitemspace ITEM_RARE_TOKEN
	goto_if_eq VAR_RESULT, FALSE, CanopyMireFloor_EventScript_BreloomBossNoRoom
	checkitemspace ITEM_LEAF_SHARD, 2
	goto_if_eq VAR_RESULT, FALSE, CanopyMireFloor_EventScript_BreloomBossNoRoom
	checkitemspace ITEM_HYPER_POTION
	goto_if_eq VAR_RESULT, FALSE, CanopyMireFloor_EventScript_BreloomBossNoRoom
	giveitem ITEM_RARE_TOKEN
	giveitem ITEM_LEAF_SHARD, 2
	giveitem ITEM_HYPER_POTION
	setflag FLAG_MIRE_BOSS_BEATEN
	randompercentage 30
	goto_if_eq VAR_RESULT, TRUE, CanopyMireFloor_EventScript_BreloomBossEgg
	goto CanopyMireFloor_EventScript_BreloomBossBeaten
	end

CanopyMireFloor_EventScript_BreloomBossNoRoom::
	msgbox CanopyMireFloor_Text_BreloomBossNoRoom, MSGBOX_DEFAULT
	release
	end

@ Egg roll won. Party-full check first, Mart style. If the party is
@ full the egg is lost for this win - the boss is still beaten and
@ the stairs still open, so make room before the next floor.
CanopyMireFloor_EventScript_BreloomBossEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, CanopyMireFloor_EventScript_BreloomBossEggNoRoom
	playfanfare MUS_OBTAIN_ITEM
	message CanopyMireFloor_Text_ReceivedShroomishEgg
	waitfanfare
	giveegg SPECIES_SHROOMISH
	goto CanopyMireFloor_EventScript_BreloomBossBeaten
	end

CanopyMireFloor_EventScript_BreloomBossEggNoRoom::
	msgbox CanopyMireFloor_Text_BreloomBossEggNoRoom, MSGBOX_DEFAULT
	goto CanopyMireFloor_EventScript_BreloomBossBeaten
	end

CanopyMireFloor_EventScript_BreloomBossBeaten::
	setvar VAR_MIRE_FLOOR_BOSS, 1
	msgbox CanopyMireFloor_Text_StairsOpen, MSGBOX_DEFAULT
	release
	end

@ Stairs gate (coord trigger at (10,3), in front of the stairs at
@ (10,2)). Floor 25: dungeon complete, back to the lobby. Boss not
@ beaten: blocked, walk the player one step back down (lab door
@ pattern: LittlerootTown_ProfessorBirchsLab). Else: climb one floor
@ and re-enter this map - OnLoad resets count/boss and clears the
@ next band's trainer flags.
CanopyMireFloor_EventScript_Stairs::
	lockall
	goto_if_eq VAR_MIRE_FLOOR, 25, CanopyMireFloor_EventScript_StairsTop
	goto_if_eq VAR_MIRE_FLOOR_BOSS, 0, CanopyMireFloor_EventScript_StairsBlocked
	addvar VAR_MIRE_FLOOR, 1
	setvar VAR_MIRE_FLOOR_COUNT, 0
	setvar VAR_MIRE_FLOOR_BOSS, 0
	warp MAP_CANOPY_MIRE_FLOOR, 0
	waitstate

CanopyMireFloor_EventScript_StairsTop::
	msgbox CanopyMireFloor_Text_Top, MSGBOX_DEFAULT
	setvar VAR_MIRE_FLOOR, 0
	setvar VAR_MIRE_FLOOR_COUNT, 0
	setvar VAR_MIRE_FLOOR_BOSS, 0
	warp MAP_CANOPY_MIRE, 2
	waitstate

CanopyMireFloor_EventScript_StairsBlocked::
	msgbox CanopyMireFloor_Text_StairsBlocked, MSGBOX_DEFAULT
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkDown
	waitmovement 0
	releaseall
	end

CanopyMireFloor_EventScript_Sign::
	buffernumberstring STR_VAR_1, VAR_MIRE_FLOOR
	@ Immersion: the sign reads differently as the
	@ player descends - one short flavour page per
	@ trainer band (1-5, 6-10, 11-15, 16-20, 21-25).
	@ The floor number stays on the first page.
	@ No mechanic change: same sign, same script slot.
	goto_if_lt VAR_MIRE_FLOOR, 6, CanopyMireFloor_EventScript_SignBand1
	goto_if_lt VAR_MIRE_FLOOR, 11, CanopyMireFloor_EventScript_SignBand2
	goto_if_lt VAR_MIRE_FLOOR, 16, CanopyMireFloor_EventScript_SignBand3
	goto_if_lt VAR_MIRE_FLOOR, 21, CanopyMireFloor_EventScript_SignBand4
	msgbox CanopyMireFloor_Text_SignBand5, MSGBOX_SIGN
	end

CanopyMireFloor_EventScript_SignBand1::
	msgbox CanopyMireFloor_Text_Sign, MSGBOX_SIGN
	end

CanopyMireFloor_EventScript_SignBand2::
	msgbox CanopyMireFloor_Text_SignBand2, MSGBOX_SIGN
	end

CanopyMireFloor_EventScript_SignBand3::
	msgbox CanopyMireFloor_Text_SignBand3, MSGBOX_SIGN
	end

CanopyMireFloor_EventScript_SignBand4::
	msgbox CanopyMireFloor_Text_SignBand4, MSGBOX_SIGN
	end

CanopyMireFloor_Text_HealOffer:
	.string "Take a breather?\nI'll heal your team.$"
CanopyMireFloor_Text_Healed:
	.string "Your team is healed.\nGood luck up ahead.$"
CanopyMireFloor_Text_AlreadyBeaten:
	.string "We already battled.\nThe BRELOOM waits.$"
CanopyMireFloor_Text_BossReady:
	.string "That's all 9!\nThe BRELOOM is ready.$"
CanopyMireFloor_Text_PartyFull:
	.string "Your party is full!\nThe egg is lost.$"
CanopyMireFloor_Text_ReceivedEgg:
	.string "{PLAYER} received the {STR_VAR_1} EGG!$"
CanopyMireFloor_Text_BossLocked:
	.string "Beat all 9 trainers\non this floor first.$"
CanopyMireFloor_Text_BossDone:
	.string "The stairs are open.\nClimb when ready.$"
CanopyMireFloor_Text_BreloomBoss:
	.string "The BRELOOM blocks\nthe stairs. It glares!$"
CanopyMireFloor_Text_BreloomBossNoRoom:
	.string "Your BAG is full.\nMake room, then come back.$"
CanopyMireFloor_Text_ReceivedShroomishEgg:
	.string "{PLAYER} received the SHROOMISH EGG!$"
CanopyMireFloor_Text_BreloomBossEggNoRoom:
	.string "Your party is full!\nThe SHROOMISH EGG is lost.$"
CanopyMireFloor_Text_StairsOpen:
	.string "The stairs are open!\nClimb to the next floor.$"
CanopyMireFloor_Text_StairsBlocked:
	.string "The stairs are blocked.\nBeat the BRELOOM first.$"
CanopyMireFloor_Text_Top:
	.string "You reached the top\nof the mire dungeon!$"
CanopyMireFloor_Text_Sign:
	.string "CANOPY MIRE - FLOOR {STR_VAR_1} / 25\p"
	.string "The canopy drips.\n"
	.string "Something rustles above.$"

@ --- Immersion: deeper-floor sign pages ---
CanopyMireFloor_Text_SignBand2:
	.string "CANOPY MIRE - FLOOR {STR_VAR_1} / 25\p"
	.string "The mud is deeper here.\n"
	.string "Footsteps vanish behind you.$"

CanopyMireFloor_Text_SignBand3:
	.string "CANOPY MIRE - FLOOR {STR_VAR_1} / 25\p"
	.string "The air smells of rain\n"
	.string "and old leaves.$"

CanopyMireFloor_Text_SignBand4:
	.string "CANOPY MIRE - FLOOR {STR_VAR_1} / 25\p"
	.string "Roots crowd the walls.\n"
	.string "The mire is closing in.$"

CanopyMireFloor_Text_SignBand5:
	.string "CANOPY MIRE - FLOOR {STR_VAR_1} / 25\p"
	.string "It is quiet. Too quiet.\n"
	.string "Even the SHROOMISH are still.$"
CanopyMireFloor_Text_Trainer01Intro:
	.string "The mire is crawling!\nLet's battle!$"
CanopyMireFloor_Text_Trainer01Defeated:
	.string "Ugh... the bugs\nabandoned me...$"
CanopyMireFloor_Text_Trainer02Intro:
	.string "The mire is lovely\nwhen it isn't swallowing boots.$"
CanopyMireFloor_Text_Trainer02Defeated:
	.string "Fine! The mire\nlikes you better.$"
CanopyMireFloor_Text_Trainer03Intro:
	.string "I hike the mire\nevery day. Every day!$"
CanopyMireFloor_Text_Trainer03Defeated:
	.string "Hmph. Strong legs,\nstronger trainer...$"
CanopyMireFloor_Text_Trainer04Intro:
	.string "I'm the fastest\nin the mire!$"
CanopyMireFloor_Text_Trainer04Defeated:
	.string "Too fast for me...$"
CanopyMireFloor_Text_Trainer05Intro:
	.string "The mire tests everyone.\nEven me.$"
CanopyMireFloor_Text_Trainer05Defeated:
	.string "Test passed.\nOn to the next...$"
CanopyMireFloor_Text_Trainer06Intro:
	.string "I picnic where\nthe SHROOMISH sing.$"
CanopyMireFloor_Text_Trainer06Defeated:
	.string "The singing stopped...\nYou win.$"
CanopyMireFloor_Text_Trainer07Intro:
	.string "Bugs, bugs, everywhere!\nCatch me if you can!$"
CanopyMireFloor_Text_Trainer07Defeated:
	.string "My bugs... scattered...$"
CanopyMireFloor_Text_Trainer08Intro:
	.string "The mire blooms\nfor battlers.$"
CanopyMireFloor_Text_Trainer08Defeated:
	.string "What a bloom\nof a battle...$"
CanopyMireFloor_Text_Trainer09Intro:
	.string "This mire is my gym.\nMy swamp gym!$"
CanopyMireFloor_Text_Trainer09Defeated:
	.string "Hmph. The swamp\nchose you today.$"
