@ Tidal Coves dungeon.
@ One reusable floor map (LAYOUT_TIDAL_COVES, same 20x20 donor as the
@ lobby). Floors 1-25 share this map; VAR_COVES_FLOOR is the floor counter.
@ Each floor: 9 trainer battles, then the GYARADOS boss, then the stairs.
@ Trainer parties scale in 5 bands (floors 1-5, 6-10, 11-15, 16-20,
@ 21-25). The 9 floor objects are the same 9 trainers every floor;
@ the band picks which TRAINER_COVES_Bx_NN party they use. OnLoad clears
@ the current band's trainer flags, so every floor visit is re-fightable.
@ Entry: lobby warp [2] (13,11) -> this map's warp [0] (10,19).
@ Exit: warp [0] (10,19) -> lobby warp [2]. The stairs are at (10,2),
@ gated by the coord trigger at (10,3): warps cannot be gated, so the
@ trigger script runs instead. No wild encounters on floors
@ (no wild_encounters.json entry) - trainers only.
@ Egg roll: script-side only, in the trainer scripts below (90% chance
@ of an egg of a random party mon of the trainer just beaten). The
@ global wild rates (1/25, 1/50, 1/100, 1/250) are untouched.
@ Boss: wild GYARADOS, level 26/30/34/38/42 by band, via the
@ CreateWildMonFromVars special (setwildbattle takes a literal level
@ only). Boss egg chance is 30% on every boss win (raised from 15%).
@ Floor object tiles were verified walkable in the DewfordTown donor
@ map.bin (sand 0x124/0x11C/0x239, collision bit 0). NOTE: the real
@ data/layouts/TidalCoves/map.bin is missing locally, so re-check
@ these tiles against it once Brodie copies the .bin files in.

TidalCovesFloor_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, TidalCovesFloor_OnLoad
	.byte 0

@ First entry from the lobby: VAR_COVES_FLOOR is 0, so start at floor 1.
@ Every load: fresh floor attempt - count and boss flag reset, and the
@ current band's trainer flags cleared so all 9 are re-fightable.
TidalCovesFloor_OnLoad:
	goto_if_eq VAR_COVES_FLOOR, 0, TidalCovesFloor_OnLoadFirstEntry
	goto TidalCovesFloor_OnLoadClear
	end

TidalCovesFloor_OnLoadFirstEntry:
	setvar VAR_COVES_FLOOR, 1
TidalCovesFloor_OnLoadClear:
	setvar VAR_COVES_FLOOR_COUNT, 0
	setvar VAR_COVES_FLOOR_BOSS, 0
	goto_if_lt VAR_COVES_FLOOR, 6, TidalCovesFloor_OnLoadClearBand1
	goto_if_lt VAR_COVES_FLOOR, 11, TidalCovesFloor_OnLoadClearBand2
	goto_if_lt VAR_COVES_FLOOR, 16, TidalCovesFloor_OnLoadClearBand3
	goto_if_lt VAR_COVES_FLOOR, 21, TidalCovesFloor_OnLoadClearBand4
	cleartrainerflag TRAINER_COVES_B5_01
	cleartrainerflag TRAINER_COVES_B5_02
	cleartrainerflag TRAINER_COVES_B5_03
	cleartrainerflag TRAINER_COVES_B5_04
	cleartrainerflag TRAINER_COVES_B5_05
	cleartrainerflag TRAINER_COVES_B5_06
	cleartrainerflag TRAINER_COVES_B5_07
	cleartrainerflag TRAINER_COVES_B5_08
	cleartrainerflag TRAINER_COVES_B5_09
	end

TidalCovesFloor_OnLoadClearBand1:
	cleartrainerflag TRAINER_COVES_B1_01
	cleartrainerflag TRAINER_COVES_B1_02
	cleartrainerflag TRAINER_COVES_B1_03
	cleartrainerflag TRAINER_COVES_B1_04
	cleartrainerflag TRAINER_COVES_B1_05
	cleartrainerflag TRAINER_COVES_B1_06
	cleartrainerflag TRAINER_COVES_B1_07
	cleartrainerflag TRAINER_COVES_B1_08
	cleartrainerflag TRAINER_COVES_B1_09
	end

TidalCovesFloor_OnLoadClearBand2:
	cleartrainerflag TRAINER_COVES_B2_01
	cleartrainerflag TRAINER_COVES_B2_02
	cleartrainerflag TRAINER_COVES_B2_03
	cleartrainerflag TRAINER_COVES_B2_04
	cleartrainerflag TRAINER_COVES_B2_05
	cleartrainerflag TRAINER_COVES_B2_06
	cleartrainerflag TRAINER_COVES_B2_07
	cleartrainerflag TRAINER_COVES_B2_08
	cleartrainerflag TRAINER_COVES_B2_09
	end

TidalCovesFloor_OnLoadClearBand3:
	cleartrainerflag TRAINER_COVES_B3_01
	cleartrainerflag TRAINER_COVES_B3_02
	cleartrainerflag TRAINER_COVES_B3_03
	cleartrainerflag TRAINER_COVES_B3_04
	cleartrainerflag TRAINER_COVES_B3_05
	cleartrainerflag TRAINER_COVES_B3_06
	cleartrainerflag TRAINER_COVES_B3_07
	cleartrainerflag TRAINER_COVES_B3_08
	cleartrainerflag TRAINER_COVES_B3_09
	end

TidalCovesFloor_OnLoadClearBand4:
	cleartrainerflag TRAINER_COVES_B4_01
	cleartrainerflag TRAINER_COVES_B4_02
	cleartrainerflag TRAINER_COVES_B4_03
	cleartrainerflag TRAINER_COVES_B4_04
	cleartrainerflag TRAINER_COVES_B4_05
	cleartrainerflag TRAINER_COVES_B4_06
	cleartrainerflag TRAINER_COVES_B4_07
	cleartrainerflag TRAINER_COVES_B4_08
	cleartrainerflag TRAINER_COVES_B4_09
	end

TidalCovesFloor_EventScript_Trainer01::
	lock
	faceplayer
	goto_if_lt VAR_COVES_FLOOR, 6, TidalCovesFloor_EventScript_Trainer01_Band1
	goto_if_lt VAR_COVES_FLOOR, 11, TidalCovesFloor_EventScript_Trainer01_Band2
	goto_if_lt VAR_COVES_FLOOR, 16, TidalCovesFloor_EventScript_Trainer01_Band3
	goto_if_lt VAR_COVES_FLOOR, 21, TidalCovesFloor_EventScript_Trainer01_Band4
	goto TidalCovesFloor_EventScript_Trainer01_Band5
	end

TidalCovesFloor_EventScript_Trainer01_Band1::
	goto_if_defeated TRAINER_COVES_B1_01, TidalCovesFloor_EventScript_Trainer01_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_MAGIKARP
	setvar VAR_0x8005, SPECIES_TENTACOOL
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_COVES_B1_01, TidalCovesFloor_Text_Trainer01Intro, TidalCovesFloor_Text_Trainer01Defeated
	goto TidalCovesFloor_EventScript_Trainer01_Win
	end

TidalCovesFloor_EventScript_Trainer01_Band2::
	goto_if_defeated TRAINER_COVES_B2_01, TidalCovesFloor_EventScript_Trainer01_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_MAGIKARP
	setvar VAR_0x8005, SPECIES_TENTACOOL
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_COVES_B2_01, TidalCovesFloor_Text_Trainer01Intro, TidalCovesFloor_Text_Trainer01Defeated
	goto TidalCovesFloor_EventScript_Trainer01_Win
	end

TidalCovesFloor_EventScript_Trainer01_Band3::
	goto_if_defeated TRAINER_COVES_B3_01, TidalCovesFloor_EventScript_Trainer01_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_GYARADOS
	setvar VAR_0x8005, SPECIES_TENTACOOL
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_COVES_B3_01, TidalCovesFloor_Text_Trainer01Intro, TidalCovesFloor_Text_Trainer01Defeated
	goto TidalCovesFloor_EventScript_Trainer01_Win
	end

TidalCovesFloor_EventScript_Trainer01_Band4::
	goto_if_defeated TRAINER_COVES_B4_01, TidalCovesFloor_EventScript_Trainer01_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_GYARADOS
	setvar VAR_0x8005, SPECIES_TENTACRUEL
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_COVES_B4_01, TidalCovesFloor_Text_Trainer01Intro, TidalCovesFloor_Text_Trainer01Defeated
	goto TidalCovesFloor_EventScript_Trainer01_Win
	end

TidalCovesFloor_EventScript_Trainer01_Band5::
	goto_if_defeated TRAINER_COVES_B5_01, TidalCovesFloor_EventScript_Trainer01_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_GYARADOS
	setvar VAR_0x8005, SPECIES_TENTACRUEL
	setvar VAR_0x8006, SPECIES_MAGIKARP
	trainerbattle_single TRAINER_COVES_B5_01, TidalCovesFloor_Text_Trainer01Intro, TidalCovesFloor_Text_Trainer01Defeated
	goto TidalCovesFloor_EventScript_Trainer01_Win
	end

TidalCovesFloor_EventScript_Trainer01_Win::
	addvar VAR_COVES_FLOOR_COUNT, 1
	msgbox TidalCovesFloor_Text_HealOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, TidalCovesFloor_EventScript_Trainer01_NoHeal
	special HealPlayerParty
	msgbox TidalCovesFloor_Text_Healed, MSGBOX_DEFAULT
TidalCovesFloor_EventScript_Trainer01_NoHeal::
	call TidalCovesFloor_EventScript_EggRoll
	goto_if_eq VAR_COVES_FLOOR_COUNT, 9, TidalCovesFloor_EventScript_Trainer01_BossReady
	release
	end

TidalCovesFloor_EventScript_Trainer01_BossReady::
	msgbox TidalCovesFloor_Text_BossReady, MSGBOX_DEFAULT
	release
	end

TidalCovesFloor_EventScript_Trainer01_AlreadyBeaten::
	msgbox TidalCovesFloor_Text_AlreadyBeaten, MSGBOX_DEFAULT
	release
	end

TidalCovesFloor_EventScript_Trainer02::
	lock
	faceplayer
	goto_if_lt VAR_COVES_FLOOR, 6, TidalCovesFloor_EventScript_Trainer02_Band1
	goto_if_lt VAR_COVES_FLOOR, 11, TidalCovesFloor_EventScript_Trainer02_Band2
	goto_if_lt VAR_COVES_FLOOR, 16, TidalCovesFloor_EventScript_Trainer02_Band3
	goto_if_lt VAR_COVES_FLOOR, 21, TidalCovesFloor_EventScript_Trainer02_Band4
	goto TidalCovesFloor_EventScript_Trainer02_Band5
	end

TidalCovesFloor_EventScript_Trainer02_Band1::
	goto_if_defeated TRAINER_COVES_B1_02, TidalCovesFloor_EventScript_Trainer02_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_WINGULL
	setvar VAR_0x8005, SPECIES_TENTACOOL
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_COVES_B1_02, TidalCovesFloor_Text_Trainer02Intro, TidalCovesFloor_Text_Trainer02Defeated
	goto TidalCovesFloor_EventScript_Trainer02_Win
	end

TidalCovesFloor_EventScript_Trainer02_Band2::
	goto_if_defeated TRAINER_COVES_B2_02, TidalCovesFloor_EventScript_Trainer02_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_WINGULL
	setvar VAR_0x8005, SPECIES_TENTACOOL
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_COVES_B2_02, TidalCovesFloor_Text_Trainer02Intro, TidalCovesFloor_Text_Trainer02Defeated
	goto TidalCovesFloor_EventScript_Trainer02_Win
	end

TidalCovesFloor_EventScript_Trainer02_Band3::
	goto_if_defeated TRAINER_COVES_B3_02, TidalCovesFloor_EventScript_Trainer02_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_PELIPPER
	setvar VAR_0x8005, SPECIES_TENTACRUEL
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_COVES_B3_02, TidalCovesFloor_Text_Trainer02Intro, TidalCovesFloor_Text_Trainer02Defeated
	goto TidalCovesFloor_EventScript_Trainer02_Win
	end

TidalCovesFloor_EventScript_Trainer02_Band4::
	goto_if_defeated TRAINER_COVES_B4_02, TidalCovesFloor_EventScript_Trainer02_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_PELIPPER
	setvar VAR_0x8005, SPECIES_TENTACRUEL
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_COVES_B4_02, TidalCovesFloor_Text_Trainer02Intro, TidalCovesFloor_Text_Trainer02Defeated
	goto TidalCovesFloor_EventScript_Trainer02_Win
	end

TidalCovesFloor_EventScript_Trainer02_Band5::
	goto_if_defeated TRAINER_COVES_B5_02, TidalCovesFloor_EventScript_Trainer02_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_PELIPPER
	setvar VAR_0x8005, SPECIES_TENTACRUEL
	setvar VAR_0x8006, SPECIES_WINGULL
	trainerbattle_single TRAINER_COVES_B5_02, TidalCovesFloor_Text_Trainer02Intro, TidalCovesFloor_Text_Trainer02Defeated
	goto TidalCovesFloor_EventScript_Trainer02_Win
	end

TidalCovesFloor_EventScript_Trainer02_Win::
	addvar VAR_COVES_FLOOR_COUNT, 1
	msgbox TidalCovesFloor_Text_HealOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, TidalCovesFloor_EventScript_Trainer02_NoHeal
	special HealPlayerParty
	msgbox TidalCovesFloor_Text_Healed, MSGBOX_DEFAULT
TidalCovesFloor_EventScript_Trainer02_NoHeal::
	call TidalCovesFloor_EventScript_EggRoll
	goto_if_eq VAR_COVES_FLOOR_COUNT, 9, TidalCovesFloor_EventScript_Trainer02_BossReady
	release
	end

TidalCovesFloor_EventScript_Trainer02_BossReady::
	msgbox TidalCovesFloor_Text_BossReady, MSGBOX_DEFAULT
	release
	end

TidalCovesFloor_EventScript_Trainer02_AlreadyBeaten::
	msgbox TidalCovesFloor_Text_AlreadyBeaten, MSGBOX_DEFAULT
	release
	end

TidalCovesFloor_EventScript_Trainer03::
	lock
	faceplayer
	goto_if_lt VAR_COVES_FLOOR, 6, TidalCovesFloor_EventScript_Trainer03_Band1
	goto_if_lt VAR_COVES_FLOOR, 11, TidalCovesFloor_EventScript_Trainer03_Band2
	goto_if_lt VAR_COVES_FLOOR, 16, TidalCovesFloor_EventScript_Trainer03_Band3
	goto_if_lt VAR_COVES_FLOOR, 21, TidalCovesFloor_EventScript_Trainer03_Band4
	goto TidalCovesFloor_EventScript_Trainer03_Band5
	end

TidalCovesFloor_EventScript_Trainer03_Band1::
	goto_if_defeated TRAINER_COVES_B1_03, TidalCovesFloor_EventScript_Trainer03_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_CORSOLA
	setvar VAR_0x8005, SPECIES_WINGULL
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_COVES_B1_03, TidalCovesFloor_Text_Trainer03Intro, TidalCovesFloor_Text_Trainer03Defeated
	goto TidalCovesFloor_EventScript_Trainer03_Win
	end

TidalCovesFloor_EventScript_Trainer03_Band2::
	goto_if_defeated TRAINER_COVES_B2_03, TidalCovesFloor_EventScript_Trainer03_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_CORSOLA
	setvar VAR_0x8005, SPECIES_PELIPPER
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_COVES_B2_03, TidalCovesFloor_Text_Trainer03Intro, TidalCovesFloor_Text_Trainer03Defeated
	goto TidalCovesFloor_EventScript_Trainer03_Win
	end

TidalCovesFloor_EventScript_Trainer03_Band3::
	goto_if_defeated TRAINER_COVES_B3_03, TidalCovesFloor_EventScript_Trainer03_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_CORSOLA
	setvar VAR_0x8005, SPECIES_PELIPPER
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_COVES_B3_03, TidalCovesFloor_Text_Trainer03Intro, TidalCovesFloor_Text_Trainer03Defeated
	goto TidalCovesFloor_EventScript_Trainer03_Win
	end

TidalCovesFloor_EventScript_Trainer03_Band4::
	goto_if_defeated TRAINER_COVES_B4_03, TidalCovesFloor_EventScript_Trainer03_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_CORSOLA
	setvar VAR_0x8005, SPECIES_PELIPPER
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_COVES_B4_03, TidalCovesFloor_Text_Trainer03Intro, TidalCovesFloor_Text_Trainer03Defeated
	goto TidalCovesFloor_EventScript_Trainer03_Win
	end

TidalCovesFloor_EventScript_Trainer03_Band5::
	goto_if_defeated TRAINER_COVES_B5_03, TidalCovesFloor_EventScript_Trainer03_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_CORSOLA
	setvar VAR_0x8005, SPECIES_PELIPPER
	setvar VAR_0x8006, SPECIES_TENTACRUEL
	trainerbattle_single TRAINER_COVES_B5_03, TidalCovesFloor_Text_Trainer03Intro, TidalCovesFloor_Text_Trainer03Defeated
	goto TidalCovesFloor_EventScript_Trainer03_Win
	end

TidalCovesFloor_EventScript_Trainer03_Win::
	addvar VAR_COVES_FLOOR_COUNT, 1
	msgbox TidalCovesFloor_Text_HealOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, TidalCovesFloor_EventScript_Trainer03_NoHeal
	special HealPlayerParty
	msgbox TidalCovesFloor_Text_Healed, MSGBOX_DEFAULT
TidalCovesFloor_EventScript_Trainer03_NoHeal::
	call TidalCovesFloor_EventScript_EggRoll
	goto_if_eq VAR_COVES_FLOOR_COUNT, 9, TidalCovesFloor_EventScript_Trainer03_BossReady
	release
	end

TidalCovesFloor_EventScript_Trainer03_BossReady::
	msgbox TidalCovesFloor_Text_BossReady, MSGBOX_DEFAULT
	release
	end

TidalCovesFloor_EventScript_Trainer03_AlreadyBeaten::
	msgbox TidalCovesFloor_Text_AlreadyBeaten, MSGBOX_DEFAULT
	release
	end

TidalCovesFloor_EventScript_Trainer04::
	lock
	faceplayer
	goto_if_lt VAR_COVES_FLOOR, 6, TidalCovesFloor_EventScript_Trainer04_Band1
	goto_if_lt VAR_COVES_FLOOR, 11, TidalCovesFloor_EventScript_Trainer04_Band2
	goto_if_lt VAR_COVES_FLOOR, 16, TidalCovesFloor_EventScript_Trainer04_Band3
	goto_if_lt VAR_COVES_FLOOR, 21, TidalCovesFloor_EventScript_Trainer04_Band4
	goto TidalCovesFloor_EventScript_Trainer04_Band5
	end

TidalCovesFloor_EventScript_Trainer04_Band1::
	goto_if_defeated TRAINER_COVES_B1_04, TidalCovesFloor_EventScript_Trainer04_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_LUVDISC
	setvar VAR_0x8005, SPECIES_MAGIKARP
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_COVES_B1_04, TidalCovesFloor_Text_Trainer04Intro, TidalCovesFloor_Text_Trainer04Defeated
	goto TidalCovesFloor_EventScript_Trainer04_Win
	end

TidalCovesFloor_EventScript_Trainer04_Band2::
	goto_if_defeated TRAINER_COVES_B2_04, TidalCovesFloor_EventScript_Trainer04_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_LUVDISC
	setvar VAR_0x8005, SPECIES_TENTACOOL
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_COVES_B2_04, TidalCovesFloor_Text_Trainer04Intro, TidalCovesFloor_Text_Trainer04Defeated
	goto TidalCovesFloor_EventScript_Trainer04_Win
	end

TidalCovesFloor_EventScript_Trainer04_Band3::
	goto_if_defeated TRAINER_COVES_B3_04, TidalCovesFloor_EventScript_Trainer04_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_LUVDISC
	setvar VAR_0x8005, SPECIES_TENTACRUEL
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_COVES_B3_04, TidalCovesFloor_Text_Trainer04Intro, TidalCovesFloor_Text_Trainer04Defeated
	goto TidalCovesFloor_EventScript_Trainer04_Win
	end

TidalCovesFloor_EventScript_Trainer04_Band4::
	goto_if_defeated TRAINER_COVES_B4_04, TidalCovesFloor_EventScript_Trainer04_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_LUVDISC
	setvar VAR_0x8005, SPECIES_TENTACRUEL
	setvar VAR_0x8006, SPECIES_PELIPPER
	trainerbattle_single TRAINER_COVES_B4_04, TidalCovesFloor_Text_Trainer04Intro, TidalCovesFloor_Text_Trainer04Defeated
	goto TidalCovesFloor_EventScript_Trainer04_Win
	end

TidalCovesFloor_EventScript_Trainer04_Band5::
	goto_if_defeated TRAINER_COVES_B5_04, TidalCovesFloor_EventScript_Trainer04_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_LUVDISC
	setvar VAR_0x8005, SPECIES_TENTACRUEL
	setvar VAR_0x8006, SPECIES_GYARADOS
	trainerbattle_single TRAINER_COVES_B5_04, TidalCovesFloor_Text_Trainer04Intro, TidalCovesFloor_Text_Trainer04Defeated
	goto TidalCovesFloor_EventScript_Trainer04_Win
	end

TidalCovesFloor_EventScript_Trainer04_Win::
	addvar VAR_COVES_FLOOR_COUNT, 1
	msgbox TidalCovesFloor_Text_HealOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, TidalCovesFloor_EventScript_Trainer04_NoHeal
	special HealPlayerParty
	msgbox TidalCovesFloor_Text_Healed, MSGBOX_DEFAULT
TidalCovesFloor_EventScript_Trainer04_NoHeal::
	call TidalCovesFloor_EventScript_EggRoll
	goto_if_eq VAR_COVES_FLOOR_COUNT, 9, TidalCovesFloor_EventScript_Trainer04_BossReady
	release
	end

TidalCovesFloor_EventScript_Trainer04_BossReady::
	msgbox TidalCovesFloor_Text_BossReady, MSGBOX_DEFAULT
	release
	end

TidalCovesFloor_EventScript_Trainer04_AlreadyBeaten::
	msgbox TidalCovesFloor_Text_AlreadyBeaten, MSGBOX_DEFAULT
	release
	end

TidalCovesFloor_EventScript_Trainer05::
	lock
	faceplayer
	goto_if_lt VAR_COVES_FLOOR, 6, TidalCovesFloor_EventScript_Trainer05_Band1
	goto_if_lt VAR_COVES_FLOOR, 11, TidalCovesFloor_EventScript_Trainer05_Band2
	goto_if_lt VAR_COVES_FLOOR, 16, TidalCovesFloor_EventScript_Trainer05_Band3
	goto_if_lt VAR_COVES_FLOOR, 21, TidalCovesFloor_EventScript_Trainer05_Band4
	goto TidalCovesFloor_EventScript_Trainer05_Band5
	end

TidalCovesFloor_EventScript_Trainer05_Band1::
	goto_if_defeated TRAINER_COVES_B1_05, TidalCovesFloor_EventScript_Trainer05_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_TENTACOOL
	setvar VAR_0x8005, SPECIES_MAGIKARP
	setvar VAR_0x8006, SPECIES_WINGULL
	trainerbattle_single TRAINER_COVES_B1_05, TidalCovesFloor_Text_Trainer05Intro, TidalCovesFloor_Text_Trainer05Defeated
	goto TidalCovesFloor_EventScript_Trainer05_Win
	end

TidalCovesFloor_EventScript_Trainer05_Band2::
	goto_if_defeated TRAINER_COVES_B2_05, TidalCovesFloor_EventScript_Trainer05_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_TENTACOOL
	setvar VAR_0x8005, SPECIES_MAGIKARP
	setvar VAR_0x8006, SPECIES_WINGULL
	trainerbattle_single TRAINER_COVES_B2_05, TidalCovesFloor_Text_Trainer05Intro, TidalCovesFloor_Text_Trainer05Defeated
	goto TidalCovesFloor_EventScript_Trainer05_Win
	end

TidalCovesFloor_EventScript_Trainer05_Band3::
	goto_if_defeated TRAINER_COVES_B3_05, TidalCovesFloor_EventScript_Trainer05_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_TENTACRUEL
	setvar VAR_0x8005, SPECIES_GYARADOS
	setvar VAR_0x8006, SPECIES_PELIPPER
	trainerbattle_single TRAINER_COVES_B3_05, TidalCovesFloor_Text_Trainer05Intro, TidalCovesFloor_Text_Trainer05Defeated
	goto TidalCovesFloor_EventScript_Trainer05_Win
	end

TidalCovesFloor_EventScript_Trainer05_Band4::
	goto_if_defeated TRAINER_COVES_B4_05, TidalCovesFloor_EventScript_Trainer05_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_TENTACRUEL
	setvar VAR_0x8005, SPECIES_GYARADOS
	setvar VAR_0x8006, SPECIES_PELIPPER
	trainerbattle_single TRAINER_COVES_B4_05, TidalCovesFloor_Text_Trainer05Intro, TidalCovesFloor_Text_Trainer05Defeated
	goto TidalCovesFloor_EventScript_Trainer05_Win
	end

TidalCovesFloor_EventScript_Trainer05_Band5::
	goto_if_defeated TRAINER_COVES_B5_05, TidalCovesFloor_EventScript_Trainer05_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_TENTACRUEL
	setvar VAR_0x8005, SPECIES_GYARADOS
	setvar VAR_0x8006, SPECIES_PELIPPER
	trainerbattle_single TRAINER_COVES_B5_05, TidalCovesFloor_Text_Trainer05Intro, TidalCovesFloor_Text_Trainer05Defeated
	goto TidalCovesFloor_EventScript_Trainer05_Win
	end

TidalCovesFloor_EventScript_Trainer05_Win::
	addvar VAR_COVES_FLOOR_COUNT, 1
	msgbox TidalCovesFloor_Text_HealOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, TidalCovesFloor_EventScript_Trainer05_NoHeal
	special HealPlayerParty
	msgbox TidalCovesFloor_Text_Healed, MSGBOX_DEFAULT
TidalCovesFloor_EventScript_Trainer05_NoHeal::
	call TidalCovesFloor_EventScript_EggRoll
	goto_if_eq VAR_COVES_FLOOR_COUNT, 9, TidalCovesFloor_EventScript_Trainer05_BossReady
	release
	end

TidalCovesFloor_EventScript_Trainer05_BossReady::
	msgbox TidalCovesFloor_Text_BossReady, MSGBOX_DEFAULT
	release
	end

TidalCovesFloor_EventScript_Trainer05_AlreadyBeaten::
	msgbox TidalCovesFloor_Text_AlreadyBeaten, MSGBOX_DEFAULT
	release
	end

TidalCovesFloor_EventScript_Trainer06::
	lock
	faceplayer
	goto_if_lt VAR_COVES_FLOOR, 6, TidalCovesFloor_EventScript_Trainer06_Band1
	goto_if_lt VAR_COVES_FLOOR, 11, TidalCovesFloor_EventScript_Trainer06_Band2
	goto_if_lt VAR_COVES_FLOOR, 16, TidalCovesFloor_EventScript_Trainer06_Band3
	goto_if_lt VAR_COVES_FLOOR, 21, TidalCovesFloor_EventScript_Trainer06_Band4
	goto TidalCovesFloor_EventScript_Trainer06_Band5
	end

TidalCovesFloor_EventScript_Trainer06_Band1::
	goto_if_defeated TRAINER_COVES_B1_06, TidalCovesFloor_EventScript_Trainer06_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_WINGULL
	setvar VAR_0x8005, SPECIES_LUVDISC
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_COVES_B1_06, TidalCovesFloor_Text_Trainer06Intro, TidalCovesFloor_Text_Trainer06Defeated
	goto TidalCovesFloor_EventScript_Trainer06_Win
	end

TidalCovesFloor_EventScript_Trainer06_Band2::
	goto_if_defeated TRAINER_COVES_B2_06, TidalCovesFloor_EventScript_Trainer06_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_PELIPPER
	setvar VAR_0x8005, SPECIES_LUVDISC
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_COVES_B2_06, TidalCovesFloor_Text_Trainer06Intro, TidalCovesFloor_Text_Trainer06Defeated
	goto TidalCovesFloor_EventScript_Trainer06_Win
	end

TidalCovesFloor_EventScript_Trainer06_Band3::
	goto_if_defeated TRAINER_COVES_B3_06, TidalCovesFloor_EventScript_Trainer06_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_PELIPPER
	setvar VAR_0x8005, SPECIES_LUVDISC
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_COVES_B3_06, TidalCovesFloor_Text_Trainer06Intro, TidalCovesFloor_Text_Trainer06Defeated
	goto TidalCovesFloor_EventScript_Trainer06_Win
	end

TidalCovesFloor_EventScript_Trainer06_Band4::
	goto_if_defeated TRAINER_COVES_B4_06, TidalCovesFloor_EventScript_Trainer06_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_PELIPPER
	setvar VAR_0x8005, SPECIES_LUVDISC
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_COVES_B4_06, TidalCovesFloor_Text_Trainer06Intro, TidalCovesFloor_Text_Trainer06Defeated
	goto TidalCovesFloor_EventScript_Trainer06_Win
	end

TidalCovesFloor_EventScript_Trainer06_Band5::
	goto_if_defeated TRAINER_COVES_B5_06, TidalCovesFloor_EventScript_Trainer06_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_PELIPPER
	setvar VAR_0x8005, SPECIES_LUVDISC
	setvar VAR_0x8006, SPECIES_TENTACRUEL
	trainerbattle_single TRAINER_COVES_B5_06, TidalCovesFloor_Text_Trainer06Intro, TidalCovesFloor_Text_Trainer06Defeated
	goto TidalCovesFloor_EventScript_Trainer06_Win
	end

TidalCovesFloor_EventScript_Trainer06_Win::
	addvar VAR_COVES_FLOOR_COUNT, 1
	msgbox TidalCovesFloor_Text_HealOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, TidalCovesFloor_EventScript_Trainer06_NoHeal
	special HealPlayerParty
	msgbox TidalCovesFloor_Text_Healed, MSGBOX_DEFAULT
TidalCovesFloor_EventScript_Trainer06_NoHeal::
	call TidalCovesFloor_EventScript_EggRoll
	goto_if_eq VAR_COVES_FLOOR_COUNT, 9, TidalCovesFloor_EventScript_Trainer06_BossReady
	release
	end

TidalCovesFloor_EventScript_Trainer06_BossReady::
	msgbox TidalCovesFloor_Text_BossReady, MSGBOX_DEFAULT
	release
	end

TidalCovesFloor_EventScript_Trainer06_AlreadyBeaten::
	msgbox TidalCovesFloor_Text_AlreadyBeaten, MSGBOX_DEFAULT
	release
	end

TidalCovesFloor_EventScript_Trainer07::
	lock
	faceplayer
	goto_if_lt VAR_COVES_FLOOR, 6, TidalCovesFloor_EventScript_Trainer07_Band1
	goto_if_lt VAR_COVES_FLOOR, 11, TidalCovesFloor_EventScript_Trainer07_Band2
	goto_if_lt VAR_COVES_FLOOR, 16, TidalCovesFloor_EventScript_Trainer07_Band3
	goto_if_lt VAR_COVES_FLOOR, 21, TidalCovesFloor_EventScript_Trainer07_Band4
	goto TidalCovesFloor_EventScript_Trainer07_Band5
	end

TidalCovesFloor_EventScript_Trainer07_Band1::
	goto_if_defeated TRAINER_COVES_B1_07, TidalCovesFloor_EventScript_Trainer07_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_MAGIKARP
	setvar VAR_0x8005, SPECIES_CORSOLA
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_COVES_B1_07, TidalCovesFloor_Text_Trainer07Intro, TidalCovesFloor_Text_Trainer07Defeated
	goto TidalCovesFloor_EventScript_Trainer07_Win
	end

TidalCovesFloor_EventScript_Trainer07_Band2::
	goto_if_defeated TRAINER_COVES_B2_07, TidalCovesFloor_EventScript_Trainer07_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_GYARADOS
	setvar VAR_0x8005, SPECIES_CORSOLA
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_COVES_B2_07, TidalCovesFloor_Text_Trainer07Intro, TidalCovesFloor_Text_Trainer07Defeated
	goto TidalCovesFloor_EventScript_Trainer07_Win
	end

TidalCovesFloor_EventScript_Trainer07_Band3::
	goto_if_defeated TRAINER_COVES_B3_07, TidalCovesFloor_EventScript_Trainer07_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_GYARADOS
	setvar VAR_0x8005, SPECIES_CORSOLA
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_COVES_B3_07, TidalCovesFloor_Text_Trainer07Intro, TidalCovesFloor_Text_Trainer07Defeated
	goto TidalCovesFloor_EventScript_Trainer07_Win
	end

TidalCovesFloor_EventScript_Trainer07_Band4::
	goto_if_defeated TRAINER_COVES_B4_07, TidalCovesFloor_EventScript_Trainer07_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_GYARADOS
	setvar VAR_0x8005, SPECIES_CORSOLA
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_COVES_B4_07, TidalCovesFloor_Text_Trainer07Intro, TidalCovesFloor_Text_Trainer07Defeated
	goto TidalCovesFloor_EventScript_Trainer07_Win
	end

TidalCovesFloor_EventScript_Trainer07_Band5::
	goto_if_defeated TRAINER_COVES_B5_07, TidalCovesFloor_EventScript_Trainer07_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_GYARADOS
	setvar VAR_0x8005, SPECIES_CORSOLA
	setvar VAR_0x8006, SPECIES_PELIPPER
	trainerbattle_single TRAINER_COVES_B5_07, TidalCovesFloor_Text_Trainer07Intro, TidalCovesFloor_Text_Trainer07Defeated
	goto TidalCovesFloor_EventScript_Trainer07_Win
	end

TidalCovesFloor_EventScript_Trainer07_Win::
	addvar VAR_COVES_FLOOR_COUNT, 1
	msgbox TidalCovesFloor_Text_HealOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, TidalCovesFloor_EventScript_Trainer07_NoHeal
	special HealPlayerParty
	msgbox TidalCovesFloor_Text_Healed, MSGBOX_DEFAULT
TidalCovesFloor_EventScript_Trainer07_NoHeal::
	call TidalCovesFloor_EventScript_EggRoll
	goto_if_eq VAR_COVES_FLOOR_COUNT, 9, TidalCovesFloor_EventScript_Trainer07_BossReady
	release
	end

TidalCovesFloor_EventScript_Trainer07_BossReady::
	msgbox TidalCovesFloor_Text_BossReady, MSGBOX_DEFAULT
	release
	end

TidalCovesFloor_EventScript_Trainer07_AlreadyBeaten::
	msgbox TidalCovesFloor_Text_AlreadyBeaten, MSGBOX_DEFAULT
	release
	end

TidalCovesFloor_EventScript_Trainer08::
	lock
	faceplayer
	goto_if_lt VAR_COVES_FLOOR, 6, TidalCovesFloor_EventScript_Trainer08_Band1
	goto_if_lt VAR_COVES_FLOOR, 11, TidalCovesFloor_EventScript_Trainer08_Band2
	goto_if_lt VAR_COVES_FLOOR, 16, TidalCovesFloor_EventScript_Trainer08_Band3
	goto_if_lt VAR_COVES_FLOOR, 21, TidalCovesFloor_EventScript_Trainer08_Band4
	goto TidalCovesFloor_EventScript_Trainer08_Band5
	end

TidalCovesFloor_EventScript_Trainer08_Band1::
	goto_if_defeated TRAINER_COVES_B1_08, TidalCovesFloor_EventScript_Trainer08_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_CORSOLA
	setvar VAR_0x8005, SPECIES_TENTACOOL
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_COVES_B1_08, TidalCovesFloor_Text_Trainer08Intro, TidalCovesFloor_Text_Trainer08Defeated
	goto TidalCovesFloor_EventScript_Trainer08_Win
	end

TidalCovesFloor_EventScript_Trainer08_Band2::
	goto_if_defeated TRAINER_COVES_B2_08, TidalCovesFloor_EventScript_Trainer08_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_CORSOLA
	setvar VAR_0x8005, SPECIES_TENTACRUEL
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_COVES_B2_08, TidalCovesFloor_Text_Trainer08Intro, TidalCovesFloor_Text_Trainer08Defeated
	goto TidalCovesFloor_EventScript_Trainer08_Win
	end

TidalCovesFloor_EventScript_Trainer08_Band3::
	goto_if_defeated TRAINER_COVES_B3_08, TidalCovesFloor_EventScript_Trainer08_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_CORSOLA
	setvar VAR_0x8005, SPECIES_TENTACRUEL
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_COVES_B3_08, TidalCovesFloor_Text_Trainer08Intro, TidalCovesFloor_Text_Trainer08Defeated
	goto TidalCovesFloor_EventScript_Trainer08_Win
	end

TidalCovesFloor_EventScript_Trainer08_Band4::
	goto_if_defeated TRAINER_COVES_B4_08, TidalCovesFloor_EventScript_Trainer08_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_CORSOLA
	setvar VAR_0x8005, SPECIES_TENTACRUEL
	setvar VAR_0x8006, SPECIES_LUVDISC
	trainerbattle_single TRAINER_COVES_B4_08, TidalCovesFloor_Text_Trainer08Intro, TidalCovesFloor_Text_Trainer08Defeated
	goto TidalCovesFloor_EventScript_Trainer08_Win
	end

TidalCovesFloor_EventScript_Trainer08_Band5::
	goto_if_defeated TRAINER_COVES_B5_08, TidalCovesFloor_EventScript_Trainer08_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_CORSOLA
	setvar VAR_0x8005, SPECIES_TENTACRUEL
	setvar VAR_0x8006, SPECIES_LUVDISC
	trainerbattle_single TRAINER_COVES_B5_08, TidalCovesFloor_Text_Trainer08Intro, TidalCovesFloor_Text_Trainer08Defeated
	goto TidalCovesFloor_EventScript_Trainer08_Win
	end

TidalCovesFloor_EventScript_Trainer08_Win::
	addvar VAR_COVES_FLOOR_COUNT, 1
	msgbox TidalCovesFloor_Text_HealOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, TidalCovesFloor_EventScript_Trainer08_NoHeal
	special HealPlayerParty
	msgbox TidalCovesFloor_Text_Healed, MSGBOX_DEFAULT
TidalCovesFloor_EventScript_Trainer08_NoHeal::
	call TidalCovesFloor_EventScript_EggRoll
	goto_if_eq VAR_COVES_FLOOR_COUNT, 9, TidalCovesFloor_EventScript_Trainer08_BossReady
	release
	end

TidalCovesFloor_EventScript_Trainer08_BossReady::
	msgbox TidalCovesFloor_Text_BossReady, MSGBOX_DEFAULT
	release
	end

TidalCovesFloor_EventScript_Trainer08_AlreadyBeaten::
	msgbox TidalCovesFloor_Text_AlreadyBeaten, MSGBOX_DEFAULT
	release
	end

TidalCovesFloor_EventScript_Trainer09::
	lock
	faceplayer
	goto_if_lt VAR_COVES_FLOOR, 6, TidalCovesFloor_EventScript_Trainer09_Band1
	goto_if_lt VAR_COVES_FLOOR, 11, TidalCovesFloor_EventScript_Trainer09_Band2
	goto_if_lt VAR_COVES_FLOOR, 16, TidalCovesFloor_EventScript_Trainer09_Band3
	goto_if_lt VAR_COVES_FLOOR, 21, TidalCovesFloor_EventScript_Trainer09_Band4
	goto TidalCovesFloor_EventScript_Trainer09_Band5
	end

TidalCovesFloor_EventScript_Trainer09_Band1::
	goto_if_defeated TRAINER_COVES_B1_09, TidalCovesFloor_EventScript_Trainer09_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_MAGIKARP
	setvar VAR_0x8005, SPECIES_WINGULL
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_COVES_B1_09, TidalCovesFloor_Text_Trainer09Intro, TidalCovesFloor_Text_Trainer09Defeated
	goto TidalCovesFloor_EventScript_Trainer09_Win
	end

TidalCovesFloor_EventScript_Trainer09_Band2::
	goto_if_defeated TRAINER_COVES_B2_09, TidalCovesFloor_EventScript_Trainer09_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_MAGIKARP
	setvar VAR_0x8005, SPECIES_PELIPPER
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_COVES_B2_09, TidalCovesFloor_Text_Trainer09Intro, TidalCovesFloor_Text_Trainer09Defeated
	goto TidalCovesFloor_EventScript_Trainer09_Win
	end

TidalCovesFloor_EventScript_Trainer09_Band3::
	goto_if_defeated TRAINER_COVES_B3_09, TidalCovesFloor_EventScript_Trainer09_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_GYARADOS
	setvar VAR_0x8005, SPECIES_PELIPPER
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_COVES_B3_09, TidalCovesFloor_Text_Trainer09Intro, TidalCovesFloor_Text_Trainer09Defeated
	goto TidalCovesFloor_EventScript_Trainer09_Win
	end

TidalCovesFloor_EventScript_Trainer09_Band4::
	goto_if_defeated TRAINER_COVES_B4_09, TidalCovesFloor_EventScript_Trainer09_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_GYARADOS
	setvar VAR_0x8005, SPECIES_PELIPPER
	setvar VAR_0x8006, SPECIES_NONE
	trainerbattle_single TRAINER_COVES_B4_09, TidalCovesFloor_Text_Trainer09Intro, TidalCovesFloor_Text_Trainer09Defeated
	goto TidalCovesFloor_EventScript_Trainer09_Win
	end

TidalCovesFloor_EventScript_Trainer09_Band5::
	goto_if_defeated TRAINER_COVES_B5_09, TidalCovesFloor_EventScript_Trainer09_AlreadyBeaten
	setvar VAR_0x8004, SPECIES_GYARADOS
	setvar VAR_0x8005, SPECIES_PELIPPER
	setvar VAR_0x8006, SPECIES_TENTACRUEL
	trainerbattle_single TRAINER_COVES_B5_09, TidalCovesFloor_Text_Trainer09Intro, TidalCovesFloor_Text_Trainer09Defeated
	goto TidalCovesFloor_EventScript_Trainer09_Win
	end

TidalCovesFloor_EventScript_Trainer09_Win::
	addvar VAR_COVES_FLOOR_COUNT, 1
	msgbox TidalCovesFloor_Text_HealOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, TidalCovesFloor_EventScript_Trainer09_NoHeal
	special HealPlayerParty
	msgbox TidalCovesFloor_Text_Healed, MSGBOX_DEFAULT
TidalCovesFloor_EventScript_Trainer09_NoHeal::
	call TidalCovesFloor_EventScript_EggRoll
	goto_if_eq VAR_COVES_FLOOR_COUNT, 9, TidalCovesFloor_EventScript_Trainer09_BossReady
	release
	end

TidalCovesFloor_EventScript_Trainer09_BossReady::
	msgbox TidalCovesFloor_Text_BossReady, MSGBOX_DEFAULT
	release
	end

TidalCovesFloor_EventScript_Trainer09_AlreadyBeaten::
	msgbox TidalCovesFloor_Text_AlreadyBeaten, MSGBOX_DEFAULT
	release
	end

@ Egg roll (dungeon-only by construction: only the floor trainer
@ scripts call it). VAR_0x8004/0x8005/0x8006 hold the beaten trainer's
@ party species (SPECIES_NONE for empty slots), set before the call.
@ 90% chance of an egg; if it hits, one of the 3 slots is picked at
@ random. Empty slot or full party: no egg, no message spam (full
@ party gets one short line). The boss does NOT get this roll.
TidalCovesFloor_EventScript_EggRoll::
	randompercentage 90
	goto_if_eq VAR_RESULT, FALSE, TidalCovesFloor_EventScript_EggRollEnd
	random 3
	goto_if_eq VAR_RESULT, 0, TidalCovesFloor_EventScript_EggRollSlot1
	goto_if_eq VAR_RESULT, 1, TidalCovesFloor_EventScript_EggRollSlot2
	copyvar VAR_RESULT, VAR_0x8006
	goto TidalCovesFloor_EventScript_EggRollCheck
	end

TidalCovesFloor_EventScript_EggRollSlot1::
	copyvar VAR_RESULT, VAR_0x8004
	goto TidalCovesFloor_EventScript_EggRollCheck
	end

TidalCovesFloor_EventScript_EggRollSlot2::
	copyvar VAR_RESULT, VAR_0x8005
	goto TidalCovesFloor_EventScript_EggRollCheck
	end

TidalCovesFloor_EventScript_EggRollCheck::
	goto_if_eq VAR_RESULT, SPECIES_NONE, TidalCovesFloor_EventScript_EggRollEnd
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, TidalCovesFloor_EventScript_EggRollPartyFull
	bufferspeciesname STR_VAR_1, VAR_RESULT
	playfanfare MUS_OBTAIN_ITEM
	message TidalCovesFloor_Text_ReceivedEgg
	waitfanfare
	giveegg VAR_RESULT
TidalCovesFloor_EventScript_EggRollEnd::
	return

TidalCovesFloor_EventScript_EggRollPartyFull::
	msgbox TidalCovesFloor_Text_PartyFull, MSGBOX_DEFAULT
	return

@ Boss: only talks when all 9 trainers on the floor are beaten.
@ Lose or run and the boss stays - retry any time.
@ (Battle/outcome pattern: Route120 Kecleon, old lobby boss.)
TidalCovesFloor_EventScript_GyaradosBoss::
	lock
	faceplayer
	goto_if_eq VAR_COVES_FLOOR_BOSS, 1, TidalCovesFloor_EventScript_GyaradosBossDone
	goto_if_eq VAR_COVES_FLOOR_COUNT, 9, TidalCovesFloor_EventScript_GyaradosBossBattle
	msgbox TidalCovesFloor_Text_BossLocked, MSGBOX_DEFAULT
	release
	end

TidalCovesFloor_EventScript_GyaradosBossDone::
	msgbox TidalCovesFloor_Text_BossDone, MSGBOX_DEFAULT
	release
	end

TidalCovesFloor_EventScript_GyaradosBossBattle::
	msgbox TidalCovesFloor_Text_GyaradosBoss, MSGBOX_DEFAULT
	goto_if_lt VAR_COVES_FLOOR, 6, TidalCovesFloor_EventScript_GyaradosBossLv26
	goto_if_lt VAR_COVES_FLOOR, 11, TidalCovesFloor_EventScript_GyaradosBossLv30
	goto_if_lt VAR_COVES_FLOOR, 16, TidalCovesFloor_EventScript_GyaradosBossLv34
	goto_if_lt VAR_COVES_FLOOR, 21, TidalCovesFloor_EventScript_GyaradosBossLv38
	setvar VAR_0x8005, 42
	goto TidalCovesFloor_EventScript_GyaradosBossFight
	end

TidalCovesFloor_EventScript_GyaradosBossLv26::
	setvar VAR_0x8005, 26
	goto TidalCovesFloor_EventScript_GyaradosBossFight
	end

TidalCovesFloor_EventScript_GyaradosBossLv30::
	setvar VAR_0x8005, 30
	goto TidalCovesFloor_EventScript_GyaradosBossFight
	end

TidalCovesFloor_EventScript_GyaradosBossLv34::
	setvar VAR_0x8005, 34
	goto TidalCovesFloor_EventScript_GyaradosBossFight
	end

TidalCovesFloor_EventScript_GyaradosBossLv38::
	setvar VAR_0x8005, 38
	goto TidalCovesFloor_EventScript_GyaradosBossFight
	end

TidalCovesFloor_EventScript_GyaradosBossFight::
	setvar VAR_0x8004, SPECIES_GYARADOS
	special CreateWildMonFromVars
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, TidalCovesFloor_EventScript_GyaradosBossWin
	release
	end

@ Win: guaranteed loot first (bag-space checks FIRST - full bag means
@ the boss is NOT beaten and the stairs stay locked), then the 30%
@ egg roll (raised from the old 15%).
@ Loot mirrors the old lobby boss exactly: 1 RARE TOKEN, 2 WATER
@ SHARDS, 1 HYPER POTION. FLAG_COVES_BOSS_BEATEN is set here (never
@ cleared) so the lobby beachgoer's after-line still works.
TidalCovesFloor_EventScript_GyaradosBossWin::
	checkitemspace ITEM_RARE_TOKEN
	goto_if_eq VAR_RESULT, FALSE, TidalCovesFloor_EventScript_GyaradosBossNoRoom
	checkitemspace ITEM_WATER_SHARD, 2
	goto_if_eq VAR_RESULT, FALSE, TidalCovesFloor_EventScript_GyaradosBossNoRoom
	checkitemspace ITEM_HYPER_POTION
	goto_if_eq VAR_RESULT, FALSE, TidalCovesFloor_EventScript_GyaradosBossNoRoom
	giveitem ITEM_RARE_TOKEN
	giveitem ITEM_WATER_SHARD, 2
	giveitem ITEM_HYPER_POTION
	setflag FLAG_COVES_BOSS_BEATEN
	randompercentage 30
	goto_if_eq VAR_RESULT, TRUE, TidalCovesFloor_EventScript_GyaradosBossEgg
	goto TidalCovesFloor_EventScript_GyaradosBossBeaten
	end

TidalCovesFloor_EventScript_GyaradosBossNoRoom::
	msgbox TidalCovesFloor_Text_GyaradosBossNoRoom, MSGBOX_DEFAULT
	release
	end

@ Egg roll won. Party-full check first, Mart style. If the party is
@ full the egg is lost for this win - the boss is still beaten and
@ the stairs still open, so make room before the next floor.
TidalCovesFloor_EventScript_GyaradosBossEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, TidalCovesFloor_EventScript_GyaradosBossEggNoRoom
	playfanfare MUS_OBTAIN_ITEM
	message TidalCovesFloor_Text_ReceivedFeebasEgg
	waitfanfare
	giveegg SPECIES_FEEBAS
	goto TidalCovesFloor_EventScript_GyaradosBossBeaten
	end

TidalCovesFloor_EventScript_GyaradosBossEggNoRoom::
	msgbox TidalCovesFloor_Text_GyaradosBossEggNoRoom, MSGBOX_DEFAULT
	goto TidalCovesFloor_EventScript_GyaradosBossBeaten
	end

TidalCovesFloor_EventScript_GyaradosBossBeaten::
	setvar VAR_COVES_FLOOR_BOSS, 1
	msgbox TidalCovesFloor_Text_StairsOpen, MSGBOX_DEFAULT
	release
	end

@ Stairs gate (coord trigger at (10,3), in front of the stairs at
@ (10,2)). Floor 25: dungeon complete, back to the lobby. Boss not
@ beaten: blocked, walk the player one step back down (lab door
@ pattern: LittlerootTown_ProfessorBirchsLab). Else: climb one floor
@ and re-enter this map - OnLoad resets count/boss and clears the
@ next band's trainer flags.
TidalCovesFloor_EventScript_Stairs::
	lockall
	goto_if_eq VAR_COVES_FLOOR, 25, TidalCovesFloor_EventScript_StairsTop
	goto_if_eq VAR_COVES_FLOOR_BOSS, 0, TidalCovesFloor_EventScript_StairsBlocked
	addvar VAR_COVES_FLOOR, 1
	setvar VAR_COVES_FLOOR_COUNT, 0
	setvar VAR_COVES_FLOOR_BOSS, 0
	warp MAP_TIDAL_COVES_FLOOR, 0
	waitstate

TidalCovesFloor_EventScript_StairsTop::
	msgbox TidalCovesFloor_Text_Top, MSGBOX_DEFAULT
	setvar VAR_COVES_FLOOR, 0
	setvar VAR_COVES_FLOOR_COUNT, 0
	setvar VAR_COVES_FLOOR_BOSS, 0
	warp MAP_TIDAL_COVES, 2
	waitstate

TidalCovesFloor_EventScript_StairsBlocked::
	msgbox TidalCovesFloor_Text_StairsBlocked, MSGBOX_DEFAULT
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkDown
	waitmovement 0
	releaseall
	end

TidalCovesFloor_EventScript_Sign::
	buffernumberstring STR_VAR_1, VAR_COVES_FLOOR
	@ Immersion: the sign reads differently as the
	@ player descends - one short flavour page per
	@ trainer band (1-5, 6-10, 11-15, 16-20, 21-25).
	@ The floor number stays on the first page.
	@ No mechanic change: same sign, same script slot.
	goto_if_lt VAR_COVES_FLOOR, 6, TidalCovesFloor_EventScript_SignBand1
	goto_if_lt VAR_COVES_FLOOR, 11, TidalCovesFloor_EventScript_SignBand2
	goto_if_lt VAR_COVES_FLOOR, 16, TidalCovesFloor_EventScript_SignBand3
	goto_if_lt VAR_COVES_FLOOR, 21, TidalCovesFloor_EventScript_SignBand4
	msgbox TidalCovesFloor_Text_SignBand5, MSGBOX_SIGN
	end

TidalCovesFloor_EventScript_SignBand1::
	msgbox TidalCovesFloor_Text_Sign, MSGBOX_SIGN
	end

TidalCovesFloor_EventScript_SignBand2::
	msgbox TidalCovesFloor_Text_SignBand2, MSGBOX_SIGN
	end

TidalCovesFloor_EventScript_SignBand3::
	msgbox TidalCovesFloor_Text_SignBand3, MSGBOX_SIGN
	end

TidalCovesFloor_EventScript_SignBand4::
	msgbox TidalCovesFloor_Text_SignBand4, MSGBOX_SIGN
	end

TidalCovesFloor_Text_HealOffer:
	.string "Take a breather?\n"
	.string "I'll heal your team.$"
TidalCovesFloor_Text_Healed:
	.string "Your team is healed.\n"
	.string "Good luck up ahead.$"
TidalCovesFloor_Text_AlreadyBeaten:
	.string "We already battled.\n"
	.string "The GYARADOS waits.$"
TidalCovesFloor_Text_BossReady:
	.string "That's all 9!\n"
	.string "The GYARADOS is ready.$"
TidalCovesFloor_Text_PartyFull:
	.string "Your party is full!\n"
	.string "The egg is lost.$"
TidalCovesFloor_Text_ReceivedEgg:
	.string "{PLAYER} received the {STR_VAR_1} EGG!$"
TidalCovesFloor_Text_BossLocked:
	.string "Beat all 9 trainers\n"
	.string "on this floor first.$"
TidalCovesFloor_Text_BossDone:
	.string "The stairs are open.\n"
	.string "Climb when ready.$"
TidalCovesFloor_Text_GyaradosBoss:
	.string "The GYARADOS blocks\n"
	.string "the stairs. It glares!$"
TidalCovesFloor_Text_GyaradosBossNoRoom:
	.string "Your BAG is full.\n"
	.string "Make room, then come back.$"
TidalCovesFloor_Text_ReceivedFeebasEgg:
	.string "{PLAYER} received the FEEBAS EGG!$"
TidalCovesFloor_Text_GyaradosBossEggNoRoom:
	.string "Your party is full!\n"
	.string "The FEEBAS EGG is lost.$"
TidalCovesFloor_Text_StairsOpen:
	.string "The stairs are open!\n"
	.string "Climb to the next floor.$"
TidalCovesFloor_Text_StairsBlocked:
	.string "The stairs are blocked.\n"
	.string "Beat the GYARADOS first.$"
TidalCovesFloor_Text_Top:
	.string "You reached the top\n"
	.string "of the cove dungeon!$"
TidalCovesFloor_Text_Sign:
	.string "TIDAL COVES - FLOOR {STR_VAR_1} / 25\p"
	.string "Water drips somewhere below.$"

@ --- Immersion: deeper-floor sign pages ---
TidalCovesFloor_Text_SignBand2:
	.string "TIDAL COVES - FLOOR {STR_VAR_1} / 25\p"
	.string "The walls weep salt.$"

TidalCovesFloor_Text_SignBand3:
	.string "TIDAL COVES - FLOOR {STR_VAR_1} / 25\p"
	.string "You hear the sea,\n"
	.string "though the sea is far away.$"

TidalCovesFloor_Text_SignBand4:
	.string "TIDAL COVES - FLOOR {STR_VAR_1} / 25\p"
	.string "Pools ripple with no wind.$"

TidalCovesFloor_Text_SignBand5:
	.string "TIDAL COVES - FLOOR {STR_VAR_1} / 25\p"
	.string "The dark water is still.\n"
	.string "Something watches from it.$"
TidalCovesFloor_Text_Trainer01Intro:
	.string "The tide is rising!\n"
	.string "Let's battle!$"
TidalCovesFloor_Text_Trainer01Defeated:
	.string "Swept away...\n"
	.string "The sea wins today...$"
TidalCovesFloor_Text_Trainer02Intro:
	.string "I swim these coves\n"
	.string "every day. Every day!$"
TidalCovesFloor_Text_Trainer02Defeated:
	.string "Hmph. Strong strokes,\n"
	.string "stronger trainer...$"
TidalCovesFloor_Text_Trainer03Intro:
	.string "I sail the seven seas!\n"
	.string "Well, one cove.$"
TidalCovesFloor_Text_Trainer03Defeated:
	.string "Blast! The wind\n"
	.string "turned on me...$"
TidalCovesFloor_Text_Trainer04Intro:
	.string "Come on in!\n"
	.string "The water's fine!$"
TidalCovesFloor_Text_Trainer04Defeated:
	.string "Brrr... too cold\n"
	.string "for me...$"
TidalCovesFloor_Text_Trainer05Intro:
	.string "I fish here daily.\n"
	.string "The fish fear me!$"
TidalCovesFloor_Text_Trainer05Defeated:
	.string "The big one\n"
	.string "got away...$"
TidalCovesFloor_Text_Trainer06Intro:
	.string "Race you across\n"
	.string "the cove! Loser battles!$"
TidalCovesFloor_Text_Trainer06Defeated:
	.string "You swim faster\n"
	.string "than me...$"
TidalCovesFloor_Text_Trainer07Intro:
	.string "A sailor never backs\n"
	.string "down from a battle!$"
TidalCovesFloor_Text_Trainer07Defeated:
	.string "Fair winds...\n"
	.string "You win this one.$"
TidalCovesFloor_Text_Trainer08Intro:
	.string "The coral here hides\n"
	.string "rare things. Like me!$"
TidalCovesFloor_Text_Trainer08Defeated:
	.string "My coral...\n"
	.string "scattered...$"
TidalCovesFloor_Text_Trainer09Intro:
	.string "This cove is my gym.\n"
	.string "My soggy gym!$"
TidalCovesFloor_Text_Trainer09Defeated:
	.string "Hmph. The tide\n"
	.string "chose you today.$"
