OldaleTown_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, OldaleTown_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, OldaleTown_OnFrame
	map_script MAP_SCRIPT_ON_LOAD, OldaleTown_OnLoad
	.byte 0

@ Reset the quest-marker timer on map entry. VAR_TEMP_3 is the
@ frame-table gate (it must stay 0 for the OnFrame script to run
@ every frame) and VAR_TEMP_4 is the frame counter. Both are
@ scratch — no other Oldale script uses them.
OldaleTown_OnLoad::
	setvar VAR_TEMP_3, 0
	setvar VAR_TEMP_4, 0
	end

OldaleTown_OnFrame:
	map_script_2 VAR_TEMP_3, 0, OldaleTown_EventScript_QuestMarker
	.2byte 0

OldaleTown_OnTransition:
	call Common_EventScript_SetupRivalGfxId
	setflag FLAG_VISITED_OLDALE_TOWN
	call_if_unset FLAG_ADVENTURE_STARTED, OldaleTown_EventScript_BlockWestEntrance
	call_if_unset FLAG_RECEIVED_POTION_OLDALE, OldaleTown_EventScript_MoveMartEmployee
	call_if_set FLAG_ADVENTURE_STARTED, OldaleTown_EventScript_SetOldaleState
	end

@ This script seems pointless because nothing uses VAR_OLDALE_TOWN_STATE
OldaleTown_EventScript_SetOldaleState::
	setvar VAR_OLDALE_TOWN_STATE, 1
	return

OldaleTown_EventScript_BlockWestEntrance::
	setobjectxyperm LOCALID_FOOTPRINTS_MAN, 1, 11
	setobjectmovementtype LOCALID_FOOTPRINTS_MAN, MOVEMENT_TYPE_FACE_LEFT
	return

OldaleTown_EventScript_MoveMartEmployee::
	setobjectxyperm LOCALID_OLDALE_MART_EMPLOYEE, 13, 14
	setobjectmovementtype LOCALID_OLDALE_MART_EMPLOYEE, MOVEMENT_TYPE_FACE_DOWN
	return

OldaleTown_EventScript_TownSign::
	msgbox OldaleTown_Text_TownSign, MSGBOX_SIGN
	end

OldaleTown_EventScript_Girl::
	goto_if_eq VAR_VANISHED_EGG_QUEST, 2, OldaleTown_EventScript_GirlWitness
	msgbox OldaleTown_Text_MayGossip1, MSGBOX_NPC
	end

@ Gossip girl as a witness for the vanished-egg quest. While the
@ quest is at stage 2 (clue found), talking to her asks what she
@ heard last night. Each witness is tracked by its own flag, so
@ talking to the same witness twice never advances the quest;
@ when both witness flags are set the quest moves to stage 3
@ (ready to report back). Any other stage: her normal gossip line.
OldaleTown_EventScript_GirlWitness::
	lock
	faceplayer
	goto_if_set FLAG_VANISHED_EGG_ASKED_GIRL, OldaleTown_EventScript_GirlWitnessAlready
	msgbox OldaleTown_Text_GirlWitness, MSGBOX_DEFAULT
	setflag FLAG_VANISHED_EGG_ASKED_GIRL
	goto_if_set FLAG_VANISHED_EGG_ASKED_WATCHER, OldaleTown_EventScript_GirlWitnessBoth
	release
	end

OldaleTown_EventScript_GirlWitnessAlready::
	msgbox OldaleTown_Text_GirlWitnessAlready, MSGBOX_DEFAULT
	release
	end

OldaleTown_EventScript_GirlWitnessBoth::
	setvar VAR_VANISHED_EGG_QUEST, 3
	release
	end

@ Flavour NPC by the west (ROUTE 102) entrance. His line changes
@ after the first big story event — the ROUTE 102 grunt fight
@ (FLAG_ROUTE102_GRUNTS_DONE). He only knows hearsay.
@ He is also the second witness for the vanished-egg quest: he
@ watches the road all night, so he is the one person who could
@ have seen something. Same flag pattern as the gossip girl.
OldaleTown_EventScript_WestWatcher::
	lock
	faceplayer
	goto_if_eq VAR_VANISHED_EGG_QUEST, 2, OldaleTown_EventScript_WestWatcherWitness
	goto_if_set FLAG_ROUTE102_GRUNTS_DONE, OldaleTown_EventScript_WestWatcherAfter
	msgbox OldaleTown_Text_WestWatcherBefore, MSGBOX_DEFAULT
	release
	end

OldaleTown_EventScript_WestWatcherAfter::
	msgbox OldaleTown_Text_WestWatcherAfter, MSGBOX_DEFAULT
	release
	end

OldaleTown_EventScript_WestWatcherWitness::
	goto_if_set FLAG_VANISHED_EGG_ASKED_WATCHER, OldaleTown_EventScript_WestWatcherWitnessAlready
	msgbox OldaleTown_Text_WestWatcherWitness, MSGBOX_DEFAULT
	setflag FLAG_VANISHED_EGG_ASKED_WATCHER
	goto_if_set FLAG_VANISHED_EGG_ASKED_GIRL, OldaleTown_EventScript_WestWatcherWitnessBoth
	release
	end

OldaleTown_EventScript_WestWatcherWitnessAlready::
	msgbox OldaleTown_Text_WestWatcherWitnessAlready, MSGBOX_DEFAULT
	release
	end

OldaleTown_EventScript_WestWatcherWitnessBoth::
	setvar VAR_VANISHED_EGG_QUEST, 3
	release
	end

OldaleTown_EventScript_MartEmployee::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_POTION_OLDALE, OldaleTown_EventScript_ExplainPotion
	goto_if_set FLAG_TEMP_1, OldaleTown_EventScript_ExplainPotion
	setflag FLAG_TEMP_1
	playbgm MUS_FOLLOW_ME, FALSE
	msgbox OldaleTown_Text_IWorkAtPokemonMart, MSGBOX_DEFAULT
	closemessage
	switch VAR_FACING
	case DIR_SOUTH, OldaleTown_EventScript_GoToMartSouth
	case DIR_NORTH, OldaleTown_EventScript_GoToMartNorth
	case DIR_EAST, OldaleTown_EventScript_GoToMartEast
	end

OldaleTown_EventScript_GoToMartSouth::
	applymovement LOCALID_OLDALE_MART_EMPLOYEE, OldaleTown_Movement_EmployeeSouth
	applymovement LOCALID_PLAYER, OldaleTown_Movement_PlayerSouth
	waitmovement 0
	goto OldaleTown_EventScript_ExplainPokemonMart
	end

OldaleTown_EventScript_GoToMartNorth::
	applymovement LOCALID_OLDALE_MART_EMPLOYEE, OldaleTown_Movement_EmployeeNorth
	applymovement LOCALID_PLAYER, OldaleTown_Movement_PlayerNorth
	waitmovement 0
	goto OldaleTown_EventScript_ExplainPokemonMart
	end

OldaleTown_EventScript_GoToMartEast::
	applymovement LOCALID_PLAYER, OldaleTown_Movement_PlayerEast
	applymovement LOCALID_OLDALE_MART_EMPLOYEE, OldaleTown_Movement_EmployeeEast
	waitmovement 0
	goto OldaleTown_EventScript_ExplainPokemonMart
	end

OldaleTown_EventScript_ExplainPokemonMart::
	msgbox OldaleTown_Text_ThisIsAPokemonMart, MSGBOX_DEFAULT
	giveitem ITEM_POTION
	goto_if_eq VAR_RESULT, FALSE, OldaleTown_EventScript_BagIsFull
	msgbox OldaleTown_Text_PotionExplanation, MSGBOX_DEFAULT
	setflag FLAG_RECEIVED_POTION_OLDALE
	fadedefaultbgm
	release
	end

OldaleTown_EventScript_ExplainPotion::
	msgbox OldaleTown_Text_PotionExplanation, MSGBOX_DEFAULT
	release
	end

OldaleTown_EventScript_BagIsFull::
	msgbox gText_TooBadBagIsFull, MSGBOX_DEFAULT
	fadedefaultbgm
	release
	end

OldaleTown_Movement_EmployeeEast:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_in_place_faster_down
	step_end

OldaleTown_Movement_EmployeeSouth:
	walk_left
	walk_up
	walk_up
	walk_right
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_in_place_faster_down
	step_end

OldaleTown_Movement_EmployeeNorth:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_in_place_faster_down
	step_end

OldaleTown_Movement_Unknown1:
	walk_up
	walk_up
	walk_right
	walk_right
	walk_right
	walk_right
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	delay_8
	walk_in_place_faster_down
	step_end

OldaleTown_Movement_PlayerEast:
	walk_right
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

OldaleTown_Movement_PlayerSouth:
	delay_16
	delay_16
	delay_16
	delay_16
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

OldaleTown_Movement_PlayerNorth:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

OldaleTown_Movement_Unknown2:
	walk_left
	walk_up
	walk_up
	walk_right
	walk_right
	walk_right
	walk_right
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

OldaleTown_EventScript_FootprintsMan::
	lock
	faceplayer
	goto_if_set FLAG_ADVENTURE_STARTED, OldaleTown_EventScript_NotBlockingPath
	msgbox OldaleTown_Text_DiscoveredFootprints, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_FOOTPRINTS_MAN, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

OldaleTown_EventScript_BlockedPath::
	lockall
	applymovement LOCALID_PLAYER, OldaleTown_Movement_PlayerStepBack
	applymovement LOCALID_FOOTPRINTS_MAN, OldaleTown_Movement_BackUp
	waitmovement 0
	msgbox OldaleTown_Text_WaitDontComeInHere, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_FOOTPRINTS_MAN, OldaleTown_Movement_ReturnToOriginalPosition
	waitmovement 0
	releaseall
	end

OldaleTown_EventScript_NotBlockingPath::
	msgbox OldaleTown_Text_FinishedSketchingFootprints, MSGBOX_DEFAULT
	release
	end

OldaleTown_EventScript_Rival::
	lockall
	applymovement LOCALID_OLDALE_RIVAL, Common_Movement_FacePlayer
	waitmovement 0
	setvar VAR_0x8009, 0
	goto OldaleTown_EventScript_ShowRivalMessage
	end

OldaleTown_EventScript_RivalTrigger1::
	lockall
	applymovement LOCALID_OLDALE_RIVAL, OldaleTown_Movement_RivalApproachPlayer1
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	setvar VAR_0x8009, 1
	goto OldaleTown_EventScript_ShowRivalMessage
	end

OldaleTown_EventScript_RivalTrigger2::
	lockall
	applymovement LOCALID_OLDALE_RIVAL, OldaleTown_Movement_RivalApproachPlayer2
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	setvar VAR_0x8009, 1
	goto OldaleTown_EventScript_ShowRivalMessage
	end

OldaleTown_EventScript_RivalTrigger3::
	lockall
	applymovement LOCALID_OLDALE_RIVAL, OldaleTown_Movement_RivalApproachPlayer3
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	setvar VAR_0x8009, 1
	goto OldaleTown_EventScript_ShowRivalMessage
	end

OldaleTown_EventScript_ShowRivalMessage::
	checkplayergender
	goto_if_eq VAR_RESULT, MALE, OldaleTown_EventScript_ShowMayMessage
	goto_if_eq VAR_RESULT, FEMALE, OldaleTown_EventScript_ShowBrendanMessage
	end

OldaleTown_EventScript_ShowMayMessage::
	msgbox OldaleTown_Text_MayLetsGoBack, MSGBOX_DEFAULT
	goto OldaleTown_EventScript_RivalFinish
	end

OldaleTown_EventScript_ShowBrendanMessage::
	msgbox OldaleTown_Text_BrendanLetsGoBack, MSGBOX_DEFAULT
	goto OldaleTown_EventScript_RivalFinish
	end

OldaleTown_EventScript_RivalFinish::
	closemessage
	call_if_eq VAR_0x8009, 0, OldaleTown_EventScript_DoExitMovement1
	call_if_eq VAR_0x8009, 1, OldaleTown_EventScript_DoExitMovement2
	applymovement LOCALID_OLDALE_RIVAL, OldaleTown_Movement_RivalExit
	waitmovement 0
	removeobject LOCALID_OLDALE_RIVAL
	setvar VAR_OLDALE_RIVAL_STATE, 2
	setflag FLAG_HIDE_OLDALE_TOWN_RIVAL
	releaseall
	end

OldaleTown_EventScript_DoExitMovement1::
	goto_if_ne VAR_FACING, DIR_SOUTH, OldaleTown_EventScript_DoExitMovement2
	applymovement LOCALID_OLDALE_RIVAL, OldaleTown_Movement_RivalExit
	waitmovement 0
	return

OldaleTown_EventScript_DoExitMovement2::
	applymovement LOCALID_PLAYER, OldaleTown_Movement_WatchRivalExit
	applymovement LOCALID_OLDALE_RIVAL, OldaleTown_Movement_RivalExit
	waitmovement 0
	return

OldaleTown_Movement_RivalApproachPlayer1:
	walk_left
	walk_left
	step_end

OldaleTown_Movement_RivalApproachPlayer2:
	walk_left
	step_end

OldaleTown_Movement_RivalApproachPlayer3:
	face_left
	step_end

OldaleTown_Movement_RivalExit:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

OldaleTown_Movement_WatchRivalExit:
	delay_8
	delay_4
	walk_in_place_faster_down
	step_end

OldaleTown_Movement_PlayerStepBack:
	delay_8
	walk_right
	step_end

OldaleTown_Movement_BackUp:
	walk_fast_up
	walk_in_place_faster_left
	lock_facing_direction
	walk_right
	unlock_facing_direction
	step_end

OldaleTown_Movement_ReturnToOriginalPosition:
	walk_down
	walk_left
	step_end

OldaleTown_Text_SavingMyProgress:
	.string "I want to take a rest, so I'm saving my\n"
	.string "progress.$"

OldaleTown_Text_IWorkAtPokemonMart:
	.string "Hi!\n"
	.string "I work at a POKéMON MART.\p"
	.string "Can I get you to come with me?$"

OldaleTown_Text_ThisIsAPokemonMart:
	.string "This is a POKéMON MART.\n"
	.string "Just look for our blue roof.\p"
	.string "We sell a variety of goods including\n"
	.string "POKé BALLS for catching POKéMON.\p"
	.string "Here, I'd like you to have this as\n"
	.string "a promotional item.$"

OldaleTown_Text_PotionExplanation:
	.string "A POTION can be used anytime, so it's\n"
	.string "even more useful than a POKéMON CENTER\l"
	.string "in certain situations.$"

OldaleTown_Text_WaitDontComeInHere:
	.string "Aaaaah! Wait!\n"
	.string "Please don't come in here.\p"
	.string "I just discovered the footprints of\n"
	.string "a rare POKéMON!\p"
	.string "Wait until I finish sketching\n"
	.string "them, okay?$"

OldaleTown_Text_DiscoveredFootprints:
	.string "I just discovered the footprints of\n"
	.string "a rare POKéMON!\p"
	.string "Wait until I finish sketching\n"
	.string "them, okay?$"

OldaleTown_Text_FinishedSketchingFootprints:
	.string "I finished sketching the footprints of\n"
	.string "a rare POKéMON.\p"
	.string "But it turns out they were only my\n"
	.string "own footprints…$"

OldaleTown_Text_MayLetsGoBack:
	.string "MAY: {PLAYER}{KUN}!\n"
	.string "Over here!\l"
	.string "Let's hurry home!$"

OldaleTown_Text_BrendanLetsGoBack:
	.string "BRENDAN: I'm heading back to my dad's\n"
	.string "LAB now.\l"
	.string "{PLAYER}, you should hustle back, too.$"

OldaleTown_Text_TownSign:
	.string "OLDALE TOWN\n"
	.string "“Where things start off scarce.”$"

@ Common Gacha — 1 COMMON TOKEN per pull,
@ 24 level-5 hatched Pokemon (givemon, hatches straight away).
@ Same gacha sprite as the Common machine for now — recoloured
@ sprites per rarity are a later job.
OldaleTown_EventScript_GachaCommon::
	lock
	faceplayer
	msgbox OldaleTown_Text_GachaCommonIntro, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OldaleTown_EventScript_GachaCommonDecline
	checkitem ITEM_COMMON_TOKEN
	goto_if_eq VAR_RESULT, FALSE, OldaleTown_EventScript_GachaCommonNoToken
	random 24
	goto_if_eq VAR_RESULT, 0, OldaleTown_EventScript_GachaCommonZigzagoon
	goto_if_eq VAR_RESULT, 1, OldaleTown_EventScript_GachaCommonWurmple
	goto_if_eq VAR_RESULT, 2, OldaleTown_EventScript_GachaCommonPoochyena
	goto_if_eq VAR_RESULT, 3, OldaleTown_EventScript_GachaCommonTaillow
	goto_if_eq VAR_RESULT, 4, OldaleTown_EventScript_GachaCommonWingull
	goto_if_eq VAR_RESULT, 5, OldaleTown_EventScript_GachaCommonLotad
	goto_if_eq VAR_RESULT, 6, OldaleTown_EventScript_GachaCommonRattata
	goto_if_eq VAR_RESULT, 7, OldaleTown_EventScript_GachaCommonPidgey
	goto_if_eq VAR_RESULT, 8, OldaleTown_EventScript_GachaCommonCaterpie
	goto_if_eq VAR_RESULT, 9, OldaleTown_EventScript_GachaCommonWeedle
	goto_if_eq VAR_RESULT, 10, OldaleTown_EventScript_GachaCommonSpearow
	goto_if_eq VAR_RESULT, 11, OldaleTown_EventScript_GachaCommonSentret
	goto_if_eq VAR_RESULT, 12, OldaleTown_EventScript_GachaCommonHoothoot
	goto_if_eq VAR_RESULT, 13, OldaleTown_EventScript_GachaCommonLedyba
	goto_if_eq VAR_RESULT, 14, OldaleTown_EventScript_GachaCommonSpinarak
	goto_if_eq VAR_RESULT, 15, OldaleTown_EventScript_GachaCommonMarill
	goto_if_eq VAR_RESULT, 16, OldaleTown_EventScript_GachaCommonWooper
	goto_if_eq VAR_RESULT, 17, OldaleTown_EventScript_GachaCommonBidoof
	goto_if_eq VAR_RESULT, 18, OldaleTown_EventScript_GachaCommonStarly
	goto_if_eq VAR_RESULT, 19, OldaleTown_EventScript_GachaCommonShinx
	goto_if_eq VAR_RESULT, 20, OldaleTown_EventScript_GachaCommonKricketot
	goto_if_eq VAR_RESULT, 21, OldaleTown_EventScript_GachaCommonBunnelby
	goto_if_eq VAR_RESULT, 22, OldaleTown_EventScript_GachaCommonSkwovet
	goto_if_eq VAR_RESULT, 23, OldaleTown_EventScript_GachaCommonRookidee
	end

OldaleTown_EventScript_GachaCommonZigzagoon::
	givemon SPECIES_ZIGZAGOON, 5, ITEM_NONE
	goto OldaleTown_EventScript_GachaCommonGiven
	end

OldaleTown_EventScript_GachaCommonWurmple::
	givemon SPECIES_WURMPLE, 5, ITEM_NONE
	goto OldaleTown_EventScript_GachaCommonGiven
	end

OldaleTown_EventScript_GachaCommonPoochyena::
	givemon SPECIES_POOCHYENA, 5, ITEM_NONE
	goto OldaleTown_EventScript_GachaCommonGiven
	end

OldaleTown_EventScript_GachaCommonTaillow::
	givemon SPECIES_TAILLOW, 5, ITEM_NONE
	goto OldaleTown_EventScript_GachaCommonGiven
	end

OldaleTown_EventScript_GachaCommonWingull::
	givemon SPECIES_WINGULL, 5, ITEM_NONE
	goto OldaleTown_EventScript_GachaCommonGiven
	end

OldaleTown_EventScript_GachaCommonLotad::
	givemon SPECIES_LOTAD, 5, ITEM_NONE
	goto OldaleTown_EventScript_GachaCommonGiven
	end

OldaleTown_EventScript_GachaCommonRattata::
	givemon SPECIES_RATTATA, 5, ITEM_NONE
	goto OldaleTown_EventScript_GachaCommonGiven
	end

OldaleTown_EventScript_GachaCommonPidgey::
	givemon SPECIES_PIDGEY, 5, ITEM_NONE
	goto OldaleTown_EventScript_GachaCommonGiven
	end

OldaleTown_EventScript_GachaCommonCaterpie::
	givemon SPECIES_CATERPIE, 5, ITEM_NONE
	goto OldaleTown_EventScript_GachaCommonGiven
	end

OldaleTown_EventScript_GachaCommonWeedle::
	givemon SPECIES_WEEDLE, 5, ITEM_NONE
	goto OldaleTown_EventScript_GachaCommonGiven
	end

OldaleTown_EventScript_GachaCommonSpearow::
	givemon SPECIES_SPEAROW, 5, ITEM_NONE
	goto OldaleTown_EventScript_GachaCommonGiven
	end

OldaleTown_EventScript_GachaCommonSentret::
	givemon SPECIES_SENTRET, 5, ITEM_NONE
	goto OldaleTown_EventScript_GachaCommonGiven
	end

OldaleTown_EventScript_GachaCommonHoothoot::
	givemon SPECIES_HOOTHOOT, 5, ITEM_NONE
	goto OldaleTown_EventScript_GachaCommonGiven
	end

OldaleTown_EventScript_GachaCommonLedyba::
	givemon SPECIES_LEDYBA, 5, ITEM_NONE
	goto OldaleTown_EventScript_GachaCommonGiven
	end

OldaleTown_EventScript_GachaCommonSpinarak::
	givemon SPECIES_SPINARAK, 5, ITEM_NONE
	goto OldaleTown_EventScript_GachaCommonGiven
	end

OldaleTown_EventScript_GachaCommonMarill::
	givemon SPECIES_MARILL, 5, ITEM_NONE
	goto OldaleTown_EventScript_GachaCommonGiven
	end

OldaleTown_EventScript_GachaCommonWooper::
	givemon SPECIES_WOOPER, 5, ITEM_NONE
	goto OldaleTown_EventScript_GachaCommonGiven
	end

OldaleTown_EventScript_GachaCommonBidoof::
	givemon SPECIES_BIDOOF, 5, ITEM_NONE
	goto OldaleTown_EventScript_GachaCommonGiven
	end

OldaleTown_EventScript_GachaCommonStarly::
	givemon SPECIES_STARLY, 5, ITEM_NONE
	goto OldaleTown_EventScript_GachaCommonGiven
	end

OldaleTown_EventScript_GachaCommonShinx::
	givemon SPECIES_SHINX, 5, ITEM_NONE
	goto OldaleTown_EventScript_GachaCommonGiven
	end

OldaleTown_EventScript_GachaCommonKricketot::
	givemon SPECIES_KRICKETOT, 5, ITEM_NONE
	goto OldaleTown_EventScript_GachaCommonGiven
	end

OldaleTown_EventScript_GachaCommonBunnelby::
	givemon SPECIES_BUNNELBY, 5, ITEM_NONE
	goto OldaleTown_EventScript_GachaCommonGiven
	end

OldaleTown_EventScript_GachaCommonSkwovet::
	givemon SPECIES_SKWOVET, 5, ITEM_NONE
	goto OldaleTown_EventScript_GachaCommonGiven
	end

OldaleTown_EventScript_GachaCommonRookidee::
	givemon SPECIES_ROOKIDEE, 5, ITEM_NONE
	goto OldaleTown_EventScript_GachaCommonGiven
	end

OldaleTown_EventScript_GachaCommonGiven::
	goto_if_eq VAR_RESULT, 2, OldaleTown_EventScript_GachaCommonNoRoom
	removeitem ITEM_COMMON_TOKEN
	playse SE_SHOP
	msgbox OldaleTown_Text_GachaCommonGotMon, MSGBOX_DEFAULT
	release
	end

OldaleTown_EventScript_GachaCommonDecline::
	msgbox OldaleTown_Text_GachaCommonDecline, MSGBOX_DEFAULT
	release
	end

OldaleTown_EventScript_GachaCommonNoToken::
	msgbox OldaleTown_Text_GachaCommonNoToken, MSGBOX_DEFAULT
	release
	end

OldaleTown_EventScript_GachaCommonNoRoom::
	msgbox OldaleTown_Text_GachaCommonNoRoom, MSGBOX_DEFAULT
	release
	end
OldaleTown_Text_MayGossip1:
	.string "My cousin said May battled him\n"
	.string "and took all his money to buy eggs.$"

OldaleTown_Text_WestWatcherBefore:
	.string "I keep an eye on the road\n"
	.string "west, out to ROUTE 102.\p"
	.string "Strange folk have been\n"
	.string "wandering through lately.$"

OldaleTown_Text_WestWatcherAfter:
	.string "So you heard it too? That\n"
	.string "racket out on ROUTE 102?\p"
	.string "Someone said a ball bounced\n"
	.string "right off a POKéMON!\p"
	.string "Ha! Can you believe it?$"

OldaleTown_Text_GachaCommonIntro:
	.string "This GACHA MACHINE is full of\n"
	.string "bright, colourful eggs!\p"
	.string "It costs 1 COMMON TOKEN\n"
	.string "for one pull. Want a go?$"

OldaleTown_Text_GachaCommonDecline:
	.string "Maybe next time, then!$"

OldaleTown_Text_GachaCommonNoToken:
	.string "You don't have a COMMON TOKEN.\n"
	.string "Trainers drop them when you beat them.$"

OldaleTown_Text_GachaCommonNoRoom:
	.string "Your party and PC are both full!\n"
	.string "Make room and come back.$"

OldaleTown_Text_GachaCommonGotMon:
	.string "The machine whirs and clicks!\n"
	.string "A POKéMON hatched straight away!$"

@ Quest markers — one OnFrame script for all THREE quest NPCs, on
@ the same 120-frame pulse (timer untouched: VAR_TEMP_3 is the
@ frame-table gate, VAR_TEMP_4 the frame counter). The engine's
@ icon bubble only lasts about 1 second (its animation is 60
@ frames), so this re-shows it every 120 frames while the quest
@ state warrants it: the bubble pulses above the NPC. It re-checks
@ the state every tick, so taking or handing in a quest updates
@ the marker without a map reload. Uses the existing
@ Common_Movement_ExclamationMark / Common_Movement_QuestionMark
@ movements (the same bubble trainers show when they spot you).
@ Delivery giver (old man): "!" when a quest is waiting to be
@ offered (states 0/2/4), "?" when the current quest is ready
@ to hand in (1/3/5 and the player already holds what it needs).
@ Old woman (vanished egg): "!" when the quest is unoffered
@ (VAR_VANISHED_EGG_QUEST == 0), "?" when both witnesses have
@ been asked and she is ready for the report (== 3), nothing
@ otherwise (1/2 in progress, 4 done).
@ Egg merchant: "!" only while the quest is unoffered (== 0)
@ AND the player holds an egg; nothing otherwise — no "?" state,
@ the quest completes inside one conversation once it is taken.
@ Each NPC's section falls through to the next, so all three
@ bubbles can pulse on the same tick.
@ NOTE (5 Dec 2026): this marker used to pulse every 120 frames, but an
@ OnFrame entry that matches every frame eats ALL player input (the engine
@ checks TryRunOnFrameMapScript before Start/movement), soft-locking the
@ game on map entry. It is now one-shot per entry: it sets VAR_TEMP_3 to 1
@ on its first run so the entry stops matching. The bubble shows once when
@ the player walks in; the quest log is the persistent record.
OldaleTown_EventScript_QuestMarker::
	setvar VAR_TEMP_3, 1
	@ Blue-screen fix (same as the lab Birch crash): these three
	@ can sit outside the engine's object-spawn view when the
	@ player exits a building, so force-spawn them before any
	@ bubble. addobject is a no-op if they are already there.
	addobject LOCALID_OLDALE_QUEST_GIVER
	addobject LOCALID_OLDALE_OLD_WOMAN
	addobject LOCALID_OLDALE_EGG_MERCHANT
	goto_if_eq VAR_DELIVERY_QUEST_STATE, 0, OldaleTown_EventScript_QuestMarkerDeliveryExclaim
	goto_if_eq VAR_DELIVERY_QUEST_STATE, 2, OldaleTown_EventScript_QuestMarkerDeliveryExclaim
	goto_if_eq VAR_DELIVERY_QUEST_STATE, 4, OldaleTown_EventScript_QuestMarkerDeliveryExclaim
	goto_if_eq VAR_DELIVERY_QUEST_STATE, 1, OldaleTown_EventScript_QuestMarkerCheckQ1
	goto_if_eq VAR_DELIVERY_QUEST_STATE, 3, OldaleTown_EventScript_QuestMarkerCheckQ2
	goto_if_eq VAR_DELIVERY_QUEST_STATE, 5, OldaleTown_EventScript_QuestMarkerCheckQ3
	goto OldaleTown_EventScript_QuestMarkerOldWoman

OldaleTown_EventScript_QuestMarkerCheckQ1::
	checkitem ITEM_FIRE_SHARD, 5
	goto_if_eq VAR_RESULT, TRUE, OldaleTown_EventScript_QuestMarkerDeliveryQuestion
	goto OldaleTown_EventScript_QuestMarkerOldWoman

OldaleTown_EventScript_QuestMarkerCheckQ2::
	setvar VAR_0x8004, SPECIES_LOTAD
	specialvar VAR_RESULT, CheckPartyHasSpeciesEgg
	goto_if_eq VAR_RESULT, TRUE, OldaleTown_EventScript_QuestMarkerDeliveryQuestion
	goto OldaleTown_EventScript_QuestMarkerOldWoman

OldaleTown_EventScript_QuestMarkerCheckQ3::
	checkitem ITEM_LEAF_SHARD, 10
	goto_if_eq VAR_RESULT, TRUE, OldaleTown_EventScript_QuestMarkerDeliveryQuestion
	goto OldaleTown_EventScript_QuestMarkerOldWoman

OldaleTown_EventScript_QuestMarkerDeliveryExclaim::
	applymovement LOCALID_OLDALE_QUEST_GIVER, Common_Movement_ExclamationMark
	goto OldaleTown_EventScript_QuestMarkerOldWoman

OldaleTown_EventScript_QuestMarkerDeliveryQuestion::
	applymovement LOCALID_OLDALE_QUEST_GIVER, Common_Movement_QuestionMark
	goto OldaleTown_EventScript_QuestMarkerOldWoman

OldaleTown_EventScript_QuestMarkerOldWoman::
	goto_if_eq VAR_VANISHED_EGG_QUEST, 0, OldaleTown_EventScript_QuestMarkerOldWomanExclaim
	goto_if_eq VAR_VANISHED_EGG_QUEST, 3, OldaleTown_EventScript_QuestMarkerOldWomanQuestion
	goto OldaleTown_EventScript_QuestMarkerMerchant

OldaleTown_EventScript_QuestMarkerOldWomanExclaim::
	applymovement LOCALID_OLDALE_OLD_WOMAN, Common_Movement_ExclamationMark
	goto OldaleTown_EventScript_QuestMarkerMerchant

OldaleTown_EventScript_QuestMarkerOldWomanQuestion::
	applymovement LOCALID_OLDALE_OLD_WOMAN, Common_Movement_QuestionMark
	goto OldaleTown_EventScript_QuestMarkerMerchant

OldaleTown_EventScript_QuestMarkerMerchant::
	goto_if_ne VAR_EGG_MERCHANT_QUEST, 0, OldaleTown_EventScript_QuestMarkerEnd
	specialvar VAR_RESULT, CountPartyEggs
	goto_if_eq VAR_RESULT, 0, OldaleTown_EventScript_QuestMarkerEnd
	applymovement LOCALID_OLDALE_EGG_MERCHANT, Common_Movement_ExclamationMark
	end

OldaleTown_EventScript_QuestMarkerEnd::
	end

@ Delivery quests — an old man in Oldale asks for items/eggs, one quest
@ at a time, in order. Tracked by VAR_DELIVERY_QUEST_STATE:
@ 0 = Q1 not offered, 1 = Q1 accepted, 2 = Q1 done,
@ 3 = Q2 accepted, 4 = Q2 done, 5 = Q3 accepted, 6 = all done.
@ Q1: 5 Fire Shards -> 2 Common Tokens.
@ Q2: a Lotad egg -> 3 Common Tokens + 1 random shard.
@ Q3: 10 Leaf Shards -> 1 Uncommon Token.
@ The egg quest reuses the buyer NPC's ChoosePartyMon pattern
@ (CountPartyEggs / IsSelectedMonEgg / GetSelectedMonNicknameAndSpecies /
@ RemoveSelectedPartyMon); the chosen slot is stashed in VAR_TEMP_2
@ while the reward shard is rolled and bag space is checked.
OldaleTown_EventScript_QuestGiver::
	lock
	faceplayer
	goto_if_eq VAR_DELIVERY_QUEST_STATE, 0, OldaleTown_EventScript_QuestOffer1
	goto_if_eq VAR_DELIVERY_QUEST_STATE, 1, OldaleTown_EventScript_QuestCheck1
	goto_if_eq VAR_DELIVERY_QUEST_STATE, 2, OldaleTown_EventScript_QuestOffer2
	goto_if_eq VAR_DELIVERY_QUEST_STATE, 3, OldaleTown_EventScript_QuestCheck2
	goto_if_eq VAR_DELIVERY_QUEST_STATE, 4, OldaleTown_EventScript_QuestOffer3
	goto_if_eq VAR_DELIVERY_QUEST_STATE, 5, OldaleTown_EventScript_QuestCheck3
	msgbox OldaleTown_Text_QuestAllDone, MSGBOX_DEFAULT
	release
	end

OldaleTown_EventScript_QuestDecline::
	msgbox OldaleTown_Text_QuestDecline, MSGBOX_DEFAULT
	release
	end

OldaleTown_EventScript_QuestCancelled::
	msgbox OldaleTown_Text_QuestCancelled, MSGBOX_DEFAULT
	release
	end

OldaleTown_EventScript_QuestNoRoom::
	msgbox OldaleTown_Text_QuestNoRoom, MSGBOX_DEFAULT
	release
	end

OldaleTown_EventScript_QuestOffer1::
	msgbox OldaleTown_Text_Quest1Offer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OldaleTown_EventScript_QuestDecline
	setvar VAR_DELIVERY_QUEST_STATE, 1
	msgbox OldaleTown_Text_Quest1Accepted, MSGBOX_DEFAULT
	release
	end

OldaleTown_EventScript_QuestCheck1::
	checkitem ITEM_FIRE_SHARD, 5
	goto_if_eq VAR_RESULT, FALSE, OldaleTown_EventScript_Quest1Reminder
	checkitemspace ITEM_COMMON_TOKEN, 2
	goto_if_eq VAR_RESULT, FALSE, OldaleTown_EventScript_QuestNoRoom
	removeitem ITEM_FIRE_SHARD, 5
	msgbox OldaleTown_Text_Quest1Done, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_COMMON_TOKEN, 2
	setvar VAR_DELIVERY_QUEST_STATE, 2
	release
	end

OldaleTown_EventScript_Quest1Reminder::
	msgbox OldaleTown_Text_Quest1Reminder, MSGBOX_DEFAULT
	release
	end

OldaleTown_EventScript_QuestOffer2::
	msgbox OldaleTown_Text_Quest2Offer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OldaleTown_EventScript_QuestDecline
	setvar VAR_DELIVERY_QUEST_STATE, 3
	msgbox OldaleTown_Text_Quest2Accepted, MSGBOX_DEFAULT
	release
	end

OldaleTown_EventScript_QuestCheck2::
	specialvar VAR_RESULT, CountPartyEggs
	goto_if_eq VAR_RESULT, 0, OldaleTown_EventScript_Quest2NoEggs
	msgbox OldaleTown_Text_Quest2ChooseEgg, MSGBOX_DEFAULT
	special ChoosePartyMon
	goto_if_ge VAR_0x8004, PARTY_SIZE, OldaleTown_EventScript_QuestCancelled
	copyvar VAR_TEMP_2, VAR_0x8004
	special IsSelectedMonEgg
	goto_if_eq VAR_RESULT, FALSE, OldaleTown_EventScript_Quest2NotEgg
	getpartysize
	goto_if_eq VAR_RESULT, 1, OldaleTown_EventScript_Quest2OnlyMon
	specialvar VAR_RESULT, GetSelectedMonNicknameAndSpecies
	switch VAR_RESULT
	case SPECIES_LOTAD, OldaleTown_EventScript_Quest2Reward
	msgbox OldaleTown_Text_Quest2WrongEgg, MSGBOX_DEFAULT
	release
	end

OldaleTown_EventScript_Quest2NoEggs::
	msgbox OldaleTown_Text_Quest2NoEggs, MSGBOX_DEFAULT
	release
	end

OldaleTown_EventScript_Quest2NotEgg::
	msgbox OldaleTown_Text_Quest2NotEgg, MSGBOX_DEFAULT
	release
	end

OldaleTown_EventScript_Quest2OnlyMon::
	msgbox OldaleTown_Text_Quest2OnlyMon, MSGBOX_DEFAULT
	release
	end

OldaleTown_EventScript_Quest2Reward::
	@ Roll the reward shard first, so bag space can be checked
	@ for both rewards before the egg is taken.
	random 6
	goto_if_eq VAR_RESULT, 0, OldaleTown_EventScript_Quest2ShardFire
	goto_if_eq VAR_RESULT, 1, OldaleTown_EventScript_Quest2ShardWater
	goto_if_eq VAR_RESULT, 2, OldaleTown_EventScript_Quest2ShardThunder
	goto_if_eq VAR_RESULT, 3, OldaleTown_EventScript_Quest2ShardLeaf
	goto_if_eq VAR_RESULT, 4, OldaleTown_EventScript_Quest2ShardMoon
	goto_if_eq VAR_RESULT, 5, OldaleTown_EventScript_Quest2ShardSun
	end

OldaleTown_EventScript_Quest2ShardFire::
	setvar VAR_TEMP_1, ITEM_FIRE_SHARD
	goto OldaleTown_EventScript_Quest2Give
	end

OldaleTown_EventScript_Quest2ShardWater::
	setvar VAR_TEMP_1, ITEM_WATER_SHARD
	goto OldaleTown_EventScript_Quest2Give
	end

OldaleTown_EventScript_Quest2ShardThunder::
	setvar VAR_TEMP_1, ITEM_THUNDER_SHARD
	goto OldaleTown_EventScript_Quest2Give
	end

OldaleTown_EventScript_Quest2ShardLeaf::
	setvar VAR_TEMP_1, ITEM_LEAF_SHARD
	goto OldaleTown_EventScript_Quest2Give
	end

OldaleTown_EventScript_Quest2ShardMoon::
	setvar VAR_TEMP_1, ITEM_MOON_SHARD
	goto OldaleTown_EventScript_Quest2Give
	end

OldaleTown_EventScript_Quest2ShardSun::
	setvar VAR_TEMP_1, ITEM_SUN_SHARD
	goto OldaleTown_EventScript_Quest2Give
	end

OldaleTown_EventScript_Quest2Give::
	bufferitemname STR_VAR_1, VAR_TEMP_1
	checkitemspace ITEM_COMMON_TOKEN, 3
	goto_if_eq VAR_RESULT, FALSE, OldaleTown_EventScript_QuestNoRoom
	checkitemspace VAR_TEMP_1
	goto_if_eq VAR_RESULT, FALSE, OldaleTown_EventScript_QuestNoRoom
	copyvar VAR_0x8004, VAR_TEMP_2
	special RemoveSelectedPartyMon
	msgbox OldaleTown_Text_Quest2Done, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_COMMON_TOKEN, 3
	giveitem VAR_TEMP_1
	setvar VAR_DELIVERY_QUEST_STATE, 4
	release
	end

OldaleTown_EventScript_QuestOffer3::
	msgbox OldaleTown_Text_Quest3Offer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OldaleTown_EventScript_QuestDecline
	setvar VAR_DELIVERY_QUEST_STATE, 5
	msgbox OldaleTown_Text_Quest3Accepted, MSGBOX_DEFAULT
	release
	end

OldaleTown_EventScript_QuestCheck3::
	checkitem ITEM_LEAF_SHARD, 10
	goto_if_eq VAR_RESULT, FALSE, OldaleTown_EventScript_Quest3Reminder
	checkitemspace ITEM_UNCOMMON_TOKEN
	goto_if_eq VAR_RESULT, FALSE, OldaleTown_EventScript_QuestNoRoom
	removeitem ITEM_LEAF_SHARD, 10
	msgbox OldaleTown_Text_Quest3Done, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_UNCOMMON_TOKEN
	setvar VAR_DELIVERY_QUEST_STATE, 6
	release
	end

OldaleTown_EventScript_Quest3Reminder::
	msgbox OldaleTown_Text_Quest3Reminder, MSGBOX_DEFAULT
	release
	end

OldaleTown_Text_QuestDecline:
	.string "No worries, lad.\n"
	.string "Come back if you change your mind.$"

OldaleTown_Text_QuestCancelled:
	.string "Changed your mind?\n"
	.string "Come back any time.$"

OldaleTown_Text_QuestNoRoom:
	.string "Your Bag is full!\n"
	.string "Make some room first.$"

OldaleTown_Text_Quest1Offer:
	.string "I'm collecting FIRE SHARDS\n"
	.string "for my grandson's stove.\p"
	.string "Bring me 5 FIRE SHARDS and\n"
	.string "I'll give you 2 COMMON TOKENS.\p"
	.string "Sound fair?$"

OldaleTown_Text_Quest1Accepted:
	.string "Grand, thank you!\n"
	.string "Bring me 5 FIRE SHARDS.$"

OldaleTown_Text_Quest1Reminder:
	.string "Still waiting on those\n"
	.string "5 FIRE SHARDS, lad.$"

OldaleTown_Text_Quest1Done:
	.string "These will keep the stove\n"
	.string "burning all winter!\p"
	.string "Here - 2 COMMON TOKENS,\n"
	.string "as promised. Thank you!$"

OldaleTown_Text_Quest2Offer:
	.string "My grandson wants a LOTAD EGG\n"
	.string "for his birthday.\p"
	.string "Bring me one and I'll give you\n"
	.string "3 COMMON TOKENS and a SHARD.\p"
	.string "How about it?$"

OldaleTown_Text_Quest2Accepted:
	.string "A LOTAD EGG, mind -\n"
	.string "not a hatched one!$"

OldaleTown_Text_Quest2NoEggs:
	.string "You haven't got any EGGS\n"
	.string "in your party at all!$"

OldaleTown_Text_Quest2ChooseEgg:
	.string "Pick the LOTAD EGG\n"
	.string "from your party.$"

OldaleTown_Text_Quest2NotEgg:
	.string "That's not an EGG at all!\n"
	.string "Pick an EGG, lad.$"

OldaleTown_Text_Quest2OnlyMon:
	.string "That's your only POKéMON!\n"
	.string "I can't take that one.$"

OldaleTown_Text_Quest2WrongEgg:
	.string "That's not a LOTAD EGG.\n"
	.string "Bring me a LOTAD EGG.$"

OldaleTown_Text_Quest2Done:
	.string "He'll love this!\n"
	.string "Here - 3 COMMON TOKENS\p"
	.string "and a {STR_VAR_1} for you.\n"
	.string "Thank you, lad!$"

OldaleTown_Text_Quest3Offer:
	.string "One last favour, lad.\n"
	.string "I need 10 LEAF SHARDS\p"
	.string "for my garden beds. In return,\n"
	.string "I'll give you 1 UNCOMMON TOKEN.\p"
	.string "What do you say?$"

OldaleTown_Text_Quest3Accepted:
	.string "10 LEAF SHARDS, remember.\n"
	.string "I'll be waiting here.$"

OldaleTown_Text_Quest3Reminder:
	.string "Still need those\n"
	.string "10 LEAF SHARDS, lad.$"

OldaleTown_Text_Quest3Done:
	.string "My garden will bloom\n"
	.string "like never before!\p"
	.string "Here's your UNCOMMON TOKEN.\n"
	.string "You're a good lad.$"

OldaleTown_Text_QuestAllDone:
	.string "Thanks again for everything,\n"
	.string "lad. That's all I need for now.$"

@ QUEST 3 — "The vanished egg" (main story, one-time).
@ Giver: the old woman at (3,14). She asks the player to look
@ into her rare egg vanishing from its nest overnight.
@ Tracked by VAR_VANISHED_EGG_QUEST (0x4119, defined in vars.h):
@ 0 = not offered, 1 = accepted (nest not yet examined),
@ 2 = clue found (black feather), 3 = both witnesses asked
@ (ready to report back), 4 = done.
@ Witnesses are tracked separately by FLAG_VANISHED_EGG_ASKED_GIRL
@ and FLAG_VANISHED_EGG_ASKED_WATCHER (0x3A/0x3B, defined in
@ flags.h), so either witness can be asked first and talking to
@ the same witness twice never advances the quest.
@ Reward: 1 UNCOMMON TOKEN + 2 COMMON TOKENS. No new key item:
@ the black feather is text only, conveyed by the nest scene.
@ No Eclipse naming anywhere — the feather is just an odd thing
@ no bird here would leave.
OldaleTown_EventScript_OldWoman::
	lock
	faceplayer
	goto_if_eq VAR_VANISHED_EGG_QUEST, 0, OldaleTown_EventScript_VanishedEggOffer
	goto_if_eq VAR_VANISHED_EGG_QUEST, 1, OldaleTown_EventScript_VanishedEggReminderNest
	goto_if_eq VAR_VANISHED_EGG_QUEST, 2, OldaleTown_EventScript_VanishedEggReminderAsk
	goto_if_eq VAR_VANISHED_EGG_QUEST, 3, OldaleTown_EventScript_VanishedEggHandIn
	msgbox OldaleTown_Text_VanishedEggDone, MSGBOX_DEFAULT
	release
	end

OldaleTown_EventScript_VanishedEggOffer::
	msgbox OldaleTown_Text_VanishedEggOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OldaleTown_EventScript_VanishedEggDecline
	setvar VAR_VANISHED_EGG_QUEST, 1
	clearflag FLAG_HIDE_OLDALE_NEST
	addobject LOCALID_OLDALE_NEST
	msgbox OldaleTown_Text_VanishedEggAccepted, MSGBOX_DEFAULT
	release
	end

OldaleTown_EventScript_VanishedEggDecline::
	msgbox OldaleTown_Text_VanishedEggDecline, MSGBOX_DEFAULT
	release
	end

OldaleTown_EventScript_VanishedEggReminderNest::
	msgbox OldaleTown_Text_VanishedEggReminderNest, MSGBOX_DEFAULT
	release
	end

OldaleTown_EventScript_VanishedEggReminderAsk::
	msgbox OldaleTown_Text_VanishedEggReminderAsk, MSGBOX_DEFAULT
	release
	end

OldaleTown_EventScript_VanishedEggHandIn::
	@ Bag space for BOTH rewards is checked before anything is
	@ given, so a full bag keeps the quest ready (var stays 3).
	@ The reward is given AFTER she finishes talking — the
	@ tokens used to appear before her closing lines.
	checkitemspace ITEM_UNCOMMON_TOKEN
	goto_if_eq VAR_RESULT, FALSE, OldaleTown_EventScript_VanishedEggNoRoom
	checkitemspace ITEM_COMMON_TOKEN, 2
	goto_if_eq VAR_RESULT, FALSE, OldaleTown_EventScript_VanishedEggNoRoom
	msgbox OldaleTown_Text_VanishedEggHandIn, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_UNCOMMON_TOKEN
	giveitem ITEM_COMMON_TOKEN, 2
	setvar VAR_VANISHED_EGG_QUEST, 4
	release
	end

OldaleTown_EventScript_VanishedEggNoRoom::
	msgbox OldaleTown_Text_QuestNoRoom, MSGBOX_DEFAULT
	release
	end

@ The nest — a visible ITEM_BALL object at (2,14), on the open
@ ground just west of the old woman. Metatile 0x3001, the same
@ open ground she stands on; reachable from (2,13). No warp,
@ trigger or other bg event on the tile. Hidden by
@ FLAG_HIDE_OLDALE_NEST until the quest is accepted, hidden again
@ once the feather is found. NOTE: the scene below steps the
@ player onto the nest tile, but the ball object now occupies it,
@ so that step fails silently and the player stays adjacent — the
@ scene still plays exactly the same.
@ First examine while the quest is at stage 1 plays the scene
@ once (below): the player finds the black feather and the old
@ woman turns to react. The quest state is set to 2 right after
@ the feather is found, so the scene can never strand the quest
@ — later examines just show a short line.
OldaleTown_EventScript_EmptyNestExamine::
	goto_if_eq VAR_VANISHED_EGG_QUEST, 1, OldaleTown_EventScript_NestScene
	goto_if_eq VAR_VANISHED_EGG_QUEST, 0, OldaleTown_EventScript_NestBefore
	goto_if_eq VAR_VANISHED_EGG_QUEST, 4, OldaleTown_EventScript_NestDone
	msgbox OldaleTown_Text_NestClueFound, MSGBOX_SIGN
	end

OldaleTown_EventScript_NestBefore::
	msgbox OldaleTown_Text_NestBefore, MSGBOX_SIGN
	end

OldaleTown_EventScript_NestDone::
	msgbox OldaleTown_Text_NestDone, MSGBOX_SIGN
	end

@ CUTSCENE — "The vanished egg": the nest examination.
@ Trigger: examining the nest bg event at (2,14) while the quest
@ is at stage 1 (accepted, nest not yet examined). Plays once.
@ Beats: (1) the player steps up to the nest and crouches by
@ it; (2) they spot something dark in the lining — "!" and a
@ beat; (3) the old woman turns to face the player; (4) she
@ asks what was found; (5) the player lifts out a single black
@ feather — long, glossy, no bird here leaves one; (6) she
@ reacts — "?" and a beat, then her birds are all brown and
@ white; (7) she asks the player to ask around town. She then
@ turns back to face down. lock/release wraps the scene because
@ the script moves the player (the step onto the nest tile);
@ the player cannot move on their own during the msgbox chain
@ and both NPCs here are static, so no other movement can
@ interrupt the beats. The state is set to 2 the moment the
@ feather is found, before her reaction lines, so the quest is
@ never gated on the scene finishing.
@ The step: the player walks one tile onto the nest (2,14) in
@ the direction they face. The nest tile and both approach
@ tiles (2,13)/(2,15) are open ground (MB_NORMAL, no collision
@ override, elevation 3); (1,14) is a tree row (collision 1)
@ and (3,14) is the old woman, so those approaches can never
@ happen — the east case is kept only as a safety net.
OldaleTown_EventScript_NestScene::
	lock
	goto_if_eq VAR_FACING, DIR_SOUTH, OldaleTown_EventScript_NestStepSouth
	goto_if_eq VAR_FACING, DIR_NORTH, OldaleTown_EventScript_NestStepNorth
	goto_if_eq VAR_FACING, DIR_EAST, OldaleTown_EventScript_NestStepEast
	goto OldaleTown_EventScript_NestStepDone

OldaleTown_EventScript_NestStepSouth::
	applymovement LOCALID_PLAYER, Common_Movement_WalkDown
	waitmovement 0
	goto OldaleTown_EventScript_NestStepDone

OldaleTown_EventScript_NestStepNorth::
	applymovement LOCALID_PLAYER, Common_Movement_WalkUp
	waitmovement 0
	goto OldaleTown_EventScript_NestStepDone

OldaleTown_EventScript_NestStepEast::
	applymovement LOCALID_PLAYER, Common_Movement_WalkRight
	waitmovement 0
	goto OldaleTown_EventScript_NestStepDone

OldaleTown_EventScript_NestStepDone::
	delay 20
	msgbox OldaleTown_Text_NestExamine1, MSGBOX_DEFAULT
	@ Staging: the player spots the dark thing in the lining —
	@ "!" and a beat before the old woman turns.
	playse SE_PIN
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	delay 20
	applymovement LOCALID_OLDALE_OLD_WOMAN, Common_Movement_FacePlayer
	waitmovement 0
	msgbox OldaleTown_Text_NestExamine2, MSGBOX_DEFAULT
	msgbox OldaleTown_Text_NestFeather, MSGBOX_DEFAULT
	setvar VAR_VANISHED_EGG_QUEST, 2
	removeobject LOCALID_OLDALE_NEST
	setflag FLAG_HIDE_OLDALE_NEST
	@ Staging: she does not believe it at first — "?" and a
	@ beat before her reaction lines.
	playse SE_PIN
	applymovement LOCALID_OLDALE_OLD_WOMAN, Common_Movement_QuestionMark
	waitmovement 0
	delay 20
	msgbox OldaleTown_Text_NestOldWomanReact, MSGBOX_DEFAULT
	msgbox OldaleTown_Text_NestOldWomanAsk, MSGBOX_DEFAULT
	applymovement LOCALID_OLDALE_OLD_WOMAN, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

OldaleTown_Text_VanishedEggOffer:
	.string "My rare egg is gone!\n"
	.string "It was here last night...\p"
	.string "I kept it safe in its nest,\n"
	.string "and this morning it was gone.\p"
	.string "Please, dear. Look into it\n"
	.string "for me. Will you?$"

OldaleTown_Text_VanishedEggAccepted:
	.string "Oh, thank you, dear!\n"
	.string "Start with the nest.$"

OldaleTown_Text_VanishedEggDecline:
	.string "Oh... never mind, dear.\n"
	.string "I'll manage on my own.$"

OldaleTown_Text_VanishedEggReminderNest:
	.string "The nest is just over\n"
	.string "there, dear. Have a look.$"

OldaleTown_Text_VanishedEggReminderAsk:
	.string "Ask around, dear.\n"
	.string "Someone must have seen something.$"

OldaleTown_Text_VanishedEggHandIn:
	.string "So someone saw it too...\n"
	.string "Thank you, dear.\p"
	.string "Here - take these.\n"
	.string "You earned them.$"

OldaleTown_Text_VanishedEggDone:
	.string "Thank you, dear.\n"
	.string "I sleep easier now.$"

OldaleTown_Text_NestBefore:
	.string "An empty nest, lined\n"
	.string "with soft down. Nothing in it.$"

OldaleTown_Text_NestExamine1:
	.string "You crouch by the nest.\n"
	.string "It is empty, just as she said.\p"
	.string "Wait. Something dark is\n"
	.string "caught in the lining...$"

OldaleTown_Text_NestExamine2:
	.string "Well? Did you find\n"
	.string "something, dear?$"

OldaleTown_Text_NestFeather:
	.string "You lift out a single\n"
	.string "black feather.\p"
	.string "It is long and glossy.\n"
	.string "No bird here leaves one.$"

OldaleTown_Text_NestOldWomanReact:
	.string "A black feather...?\n"
	.string "How strange.\p"
	.string "My birds are all brown\n"
	.string "and white, dear.$"

OldaleTown_Text_NestOldWomanAsk:
	.string "Ask around, dear.\n"
	.string "Someone must have seen something.$"

OldaleTown_Text_NestClueFound:
	.string "The nest is empty now.\n"
	.string "Only a little down is left.$"

OldaleTown_Text_NestDone:
	.string "The nest sits quiet.\n"
	.string "It feels peaceful again.$"

OldaleTown_Text_GirlWitness:
	.string "Ooh, a mystery? I love\n"
	.string "a mystery!\p"
	.string "I heard wings last night.\n"
	.string "Big wings, over the rooftops.$"

OldaleTown_Text_GirlWitnessAlready:
	.string "That's all I heard, sorry!\n"
	.string "Just the wings.$"

OldaleTown_Text_WestWatcherWitness:
	.string "Aye, I was on the road\n"
	.string "all night. I watch it.\p"
	.string "Something big and dark\n"
	.string "crossed the moon, low and fast.$"

OldaleTown_Text_WestWatcherWitnessAlready:
	.string "That's all I saw.\n"
	.string "A dark shape, nothing more.$"

@ QUEST 4 — "The egg merchant" (main story, one-time).
@ Giver: a travelling merchant at (15,7), on the path right in
@ front of the Mart. He offers to buy one of the player's eggs.
@ Tracked by VAR_EGG_MERCHANT_QUEST (0x411A, defined in vars.h):
@ 0 = not offered (scene not played), 1 = met (scene played,
@ offer pending), 2 = done. The quest completes inside one
@ conversation either way — sell or refuse — so there is no
@ long-lived "active" state beyond the offer itself.
@ SELL path: egg chooser (Oldale Q2 / Coves Feebas pattern:
@ ChoosePartyMon + IsSelectedMonEgg + only-mon guard +
@ GetSelectedMonNicknameAndSpecies switch), egg taken, paid
@ DOUBLE the Oldale Mart buyer for the same egg (Mart buyer
@ pays 250/750/1500/5000 by tier; the merchant pays
@ 500/1500/3000/10000, 200 for any other egg) in money plus
@ 1 UNCOMMON TOKEN. REFUSE path: he gets pushy and lets the
@ same info slip — his buyer pays in TOKENS — and presses
@ 1 COMMON TOKEN on the player. Both paths end the quest with
@ the same info: someone out there buys eggs and pays in tokens.
@ No egg in the party: his offer line says so and the quest
@ stays unoffered (var stays 0, scene not played).
@ Bag space for the token is checked BEFORE the egg is taken.
@ addmoney takes an immediate only (no "addmoney VAR" anywhere
@ in the repo), so each price tier has its own pay label, the
@ same pattern as the Mart buyer's BuyerPay labels.
OldaleTown_EventScript_EggMerchant::
	lock
	faceplayer
	goto_if_eq VAR_EGG_MERCHANT_QUEST, 2, OldaleTown_EventScript_MerchantDone
	goto_if_eq VAR_EGG_MERCHANT_QUEST, 1, OldaleTown_EventScript_MerchantOffer
	specialvar VAR_RESULT, CountPartyEggs
	goto_if_eq VAR_RESULT, 0, OldaleTown_EventScript_MerchantNoEggs
	@ CUTSCENE — "The egg merchant": first meeting. Plays once.
	@ Trigger: first talk while the quest is unoffered and the
	@ player holds an egg. Beats: (1) he spots the player —
	@ "!" with SE_PIN and a beat; (2) he steps in toward the
	@ player (a step in place in the direction he faces after
	@ faceplayer) and calls over; (3) the pitch as a little
	@ performance — he buys eggs, good money, no questions,
	@ better than the Mart — with a pause after the call-over
	@ so the pitch lands. He never walks a tile: every tile
	@ next to him is either the player (he would bump) or the
	@ Mart wall to the north (15,6, collision 1), so the lean
	@ in place is the step forward. The scene then flows
	@ straight into the offer below. If the player declines
	@ the offer, the quest still completes (refuse path), so
	@ the scene never gates progress; if the player cancels
	@ the egg chooser, the quest sits at stage 1 and the next
	@ talk goes straight to the offer with no scene replay.
	playse SE_PIN
	applymovement LOCALID_OLDALE_EGG_MERCHANT, Common_Movement_ExclamationMark
	waitmovement 0
	delay 20
	@ Staging: he steps in toward the player as he calls them
	@ over — a step in place, in the direction he faces after
	@ faceplayer (VAR_FACING is the player's facing). The
	@ south case can never happen (the Mart wall is north of
	@ him at (15,6)) but is kept so the switch is total.
	goto_if_eq VAR_FACING, DIR_NORTH, OldaleTown_EventScript_MerchantLeanSouth
	goto_if_eq VAR_FACING, DIR_EAST, OldaleTown_EventScript_MerchantLeanWest
	goto_if_eq VAR_FACING, DIR_WEST, OldaleTown_EventScript_MerchantLeanEast
	goto OldaleTown_EventScript_MerchantLeanNorth

OldaleTown_EventScript_MerchantLeanSouth::
	applymovement LOCALID_OLDALE_EGG_MERCHANT, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	goto OldaleTown_EventScript_MerchantLeanDone

OldaleTown_EventScript_MerchantLeanWest::
	applymovement LOCALID_OLDALE_EGG_MERCHANT, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	goto OldaleTown_EventScript_MerchantLeanDone

OldaleTown_EventScript_MerchantLeanEast::
	applymovement LOCALID_OLDALE_EGG_MERCHANT, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	goto OldaleTown_EventScript_MerchantLeanDone

OldaleTown_EventScript_MerchantLeanNorth::
	applymovement LOCALID_OLDALE_EGG_MERCHANT, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	goto OldaleTown_EventScript_MerchantLeanDone

OldaleTown_EventScript_MerchantLeanDone::
	msgbox OldaleTown_Text_MerchantScene1, MSGBOX_DEFAULT
	delay 20
	msgbox OldaleTown_Text_MerchantScene2, MSGBOX_DEFAULT
	msgbox OldaleTown_Text_MerchantScene3, MSGBOX_DEFAULT
	setvar VAR_EGG_MERCHANT_QUEST, 1
	goto OldaleTown_EventScript_MerchantOffer
	end

OldaleTown_EventScript_MerchantOffer::
	specialvar VAR_RESULT, CountPartyEggs
	goto_if_eq VAR_RESULT, 0, OldaleTown_EventScript_MerchantNoEggs
	msgbox OldaleTown_Text_MerchantOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OldaleTown_EventScript_MerchantRefuse
	msgbox OldaleTown_Text_MerchantChooseEgg, MSGBOX_DEFAULT
	special ChoosePartyMon
	goto_if_ge VAR_0x8004, PARTY_SIZE, OldaleTown_EventScript_MerchantCancelled
	copyvar VAR_TEMP_2, VAR_0x8004
	special IsSelectedMonEgg
	goto_if_eq VAR_RESULT, FALSE, OldaleTown_EventScript_MerchantNotEgg
	getpartysize
	goto_if_eq VAR_RESULT, 1, OldaleTown_EventScript_MerchantOnlyMon
	specialvar VAR_RESULT, GetSelectedMonNicknameAndSpecies
	bufferspeciesname STR_VAR_1, VAR_RESULT
	switch VAR_RESULT
	case SPECIES_LOTAD, OldaleTown_EventScript_MerchantPay500
	case SPECIES_MAGIKARP, OldaleTown_EventScript_MerchantPay500
	case SPECIES_MUDKIP, OldaleTown_EventScript_MerchantPay500
	case SPECIES_MARILL, OldaleTown_EventScript_MerchantPay1500
	case SPECIES_SHROOMISH, OldaleTown_EventScript_MerchantPay1500
	case SPECIES_RALTS, OldaleTown_EventScript_MerchantPay1500
	case SPECIES_ARON, OldaleTown_EventScript_MerchantPay3000
	case SPECIES_TRAPINCH, OldaleTown_EventScript_MerchantPay3000
	case SPECIES_BAGON, OldaleTown_EventScript_MerchantPay3000
	case SPECIES_GIBLE, OldaleTown_EventScript_MerchantPay10000
	goto OldaleTown_EventScript_MerchantPay200
	end

OldaleTown_EventScript_MerchantPay500::
	checkitemspace ITEM_UNCOMMON_TOKEN
	goto_if_eq VAR_RESULT, FALSE, OldaleTown_EventScript_MerchantNoRoom
	setvar VAR_0x8005, 500
	buffernumberstring STR_VAR_2, VAR_0x8005
	copyvar VAR_0x8004, VAR_TEMP_2
	special RemoveSelectedPartyMon
	addmoney 500
	giveitem ITEM_UNCOMMON_TOKEN
	setvar VAR_EGG_MERCHANT_QUEST, 2
	playse SE_SHOP
	msgbox OldaleTown_Text_MerchantSold, MSGBOX_DEFAULT
	release
	end

OldaleTown_EventScript_MerchantPay1500::
	checkitemspace ITEM_UNCOMMON_TOKEN
	goto_if_eq VAR_RESULT, FALSE, OldaleTown_EventScript_MerchantNoRoom
	setvar VAR_0x8005, 1500
	buffernumberstring STR_VAR_2, VAR_0x8005
	copyvar VAR_0x8004, VAR_TEMP_2
	special RemoveSelectedPartyMon
	addmoney 1500
	giveitem ITEM_UNCOMMON_TOKEN
	setvar VAR_EGG_MERCHANT_QUEST, 2
	playse SE_SHOP
	msgbox OldaleTown_Text_MerchantSold, MSGBOX_DEFAULT
	release
	end

OldaleTown_EventScript_MerchantPay3000::
	checkitemspace ITEM_UNCOMMON_TOKEN
	goto_if_eq VAR_RESULT, FALSE, OldaleTown_EventScript_MerchantNoRoom
	setvar VAR_0x8005, 3000
	buffernumberstring STR_VAR_2, VAR_0x8005
	copyvar VAR_0x8004, VAR_TEMP_2
	special RemoveSelectedPartyMon
	addmoney 3000
	giveitem ITEM_UNCOMMON_TOKEN
	setvar VAR_EGG_MERCHANT_QUEST, 2
	playse SE_SHOP
	msgbox OldaleTown_Text_MerchantSold, MSGBOX_DEFAULT
	release
	end

OldaleTown_EventScript_MerchantPay10000::
	checkitemspace ITEM_UNCOMMON_TOKEN
	goto_if_eq VAR_RESULT, FALSE, OldaleTown_EventScript_MerchantNoRoom
	setvar VAR_0x8005, 10000
	buffernumberstring STR_VAR_2, VAR_0x8005
	copyvar VAR_0x8004, VAR_TEMP_2
	special RemoveSelectedPartyMon
	addmoney 10000
	giveitem ITEM_UNCOMMON_TOKEN
	setvar VAR_EGG_MERCHANT_QUEST, 2
	playse SE_SHOP
	msgbox OldaleTown_Text_MerchantSold, MSGBOX_DEFAULT
	release
	end

OldaleTown_EventScript_MerchantPay200::
	checkitemspace ITEM_UNCOMMON_TOKEN
	goto_if_eq VAR_RESULT, FALSE, OldaleTown_EventScript_MerchantNoRoom
	setvar VAR_0x8005, 200
	buffernumberstring STR_VAR_2, VAR_0x8005
	copyvar VAR_0x8004, VAR_TEMP_2
	special RemoveSelectedPartyMon
	addmoney 200
	giveitem ITEM_UNCOMMON_TOKEN
	setvar VAR_EGG_MERCHANT_QUEST, 2
	playse SE_SHOP
	msgbox OldaleTown_Text_MerchantSold, MSGBOX_DEFAULT
	release
	end

OldaleTown_EventScript_MerchantRefuse::
	msgbox OldaleTown_Text_MerchantRefuse1, MSGBOX_DEFAULT
	checkitemspace ITEM_COMMON_TOKEN
	goto_if_eq VAR_RESULT, FALSE, OldaleTown_EventScript_MerchantNoRoom
	giveitem ITEM_COMMON_TOKEN
	setvar VAR_EGG_MERCHANT_QUEST, 2
	msgbox OldaleTown_Text_MerchantRefuse2, MSGBOX_DEFAULT
	release
	end

OldaleTown_EventScript_MerchantCancelled::
	msgbox OldaleTown_Text_MerchantCancelled, MSGBOX_DEFAULT
	release
	end

OldaleTown_EventScript_MerchantNotEgg::
	msgbox OldaleTown_Text_MerchantNotEgg, MSGBOX_DEFAULT
	release
	end

OldaleTown_EventScript_MerchantOnlyMon::
	msgbox OldaleTown_Text_MerchantOnlyMon, MSGBOX_DEFAULT
	release
	end

OldaleTown_EventScript_MerchantNoEggs::
	msgbox OldaleTown_Text_MerchantNoEggs, MSGBOX_DEFAULT
	release
	end

OldaleTown_EventScript_MerchantNoRoom::
	msgbox OldaleTown_Text_QuestNoRoom, MSGBOX_DEFAULT
	release
	end

OldaleTown_EventScript_MerchantDone::
	msgbox OldaleTown_Text_MerchantDone, MSGBOX_DEFAULT
	release
	end

OldaleTown_Text_MerchantScene1:
	.string "You there! Yes, you!\n"
	.string "The one with the EGGS!$"

OldaleTown_Text_MerchantScene2:
	.string "I buy EGGS, friend.\n"
	.string "Good money, no questions.$"

OldaleTown_Text_MerchantScene3:
	.string "Better than the MART pays.\n"
	.string "Much better. Trust me.$"

OldaleTown_Text_MerchantOffer:
	.string "So, what do you say?\n"
	.string "Sell me an EGG?$"

OldaleTown_Text_MerchantChooseEgg:
	.string "Pick the EGG\n"
	.string "from your party.$"

OldaleTown_Text_MerchantCancelled:
	.string "Changed your mind?\n"
	.string "Come back any time.$"

OldaleTown_Text_MerchantNotEgg:
	.string "That's not an EGG at all!\n"
	.string "Pick an EGG, friend.$"

OldaleTown_Text_MerchantOnlyMon:
	.string "That's your only POKéMON!\n"
	.string "I can't take that one.$"

OldaleTown_Text_MerchantSold:
	.string "Sold! Here's ¥{STR_VAR_2}\n"
	.string "and a token, friend.\p"
	.string "My buyer pays in TOKENS.\n"
	.string "That's my little secret.$"

OldaleTown_Text_MerchantNoEggs:
	.string "You've got no EGGS in\n"
	.string "your party, friend.\p"
	.string "Come back when you\n"
	.string "have one to sell.$"

OldaleTown_Text_MerchantRefuse1:
	.string "Hold on, hold on!\n"
	.string "Don't be hasty, friend.\p"
	.string "My buyer pays in TOKENS.\n"
	.string "Real TOKENS, not coins!$"

OldaleTown_Text_MerchantRefuse2:
	.string "Here. A token, on the house.\n"
	.string "Come back when you're ready.$"

OldaleTown_Text_MerchantDone:
	.string "Pleasure doing business,\n"
	.string "friend. That's all for now.$"
