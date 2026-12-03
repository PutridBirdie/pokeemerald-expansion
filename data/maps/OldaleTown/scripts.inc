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
	msgbox OldaleTown_Text_MayGossip1, MSGBOX_NPC
	end

@ Flavour NPC by the west (ROUTE 102) entrance. His line changes
@ after the first big story event — the ROUTE 102 grunt fight
@ (FLAG_ROUTE102_GRUNTS_DONE). He only knows hearsay.
OldaleTown_EventScript_WestWatcher::
	lock
	faceplayer
	goto_if_set FLAG_ROUTE102_GRUNTS_DONE, OldaleTown_EventScript_WestWatcherAfter
	msgbox OldaleTown_Text_WestWatcherBefore, MSGBOX_DEFAULT
	release
	end

OldaleTown_EventScript_WestWatcherAfter::
	msgbox OldaleTown_Text_WestWatcherAfter, MSGBOX_DEFAULT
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

@ Quest marker — a "!" bubble over the old man when a new delivery
@ quest is available, a "?" when the current quest is ready to hand
@ in, nothing otherwise. The engine's icon bubble only lasts about
@ 1 second (its animation is 60 frames), so this OnFrame script
@ re-shows it every 120 frames while the quest state warrants it:
@ the bubble pulses above him. It re-checks the state every tick,
@ so taking or handing in a quest updates the marker without a
@ map reload. Uses the existing Common_Movement_ExclamationMark /
@ Common_Movement_QuestionMark movements (the same bubble trainers
@ show when they spot you).
@ States: 0/2/4 = a quest is waiting to be offered ("!").
@ 1 = Q1 accepted, 3 = Q2 accepted, 5 = Q3 accepted — "?" only
@ when the player already holds what the quest needs. 6 = all done.
OldaleTown_EventScript_QuestMarker::
	addvar VAR_TEMP_4, 1
	goto_if_lt VAR_TEMP_4, 120, OldaleTown_EventScript_QuestMarkerEnd
	setvar VAR_TEMP_4, 0
	goto_if_eq VAR_DELIVERY_QUEST_STATE, 0, OldaleTown_EventScript_QuestMarkerExclaim
	goto_if_eq VAR_DELIVERY_QUEST_STATE, 2, OldaleTown_EventScript_QuestMarkerExclaim
	goto_if_eq VAR_DELIVERY_QUEST_STATE, 4, OldaleTown_EventScript_QuestMarkerExclaim
	goto_if_eq VAR_DELIVERY_QUEST_STATE, 1, OldaleTown_EventScript_QuestMarkerCheckQ1
	goto_if_eq VAR_DELIVERY_QUEST_STATE, 3, OldaleTown_EventScript_QuestMarkerCheckQ2
	goto_if_eq VAR_DELIVERY_QUEST_STATE, 5, OldaleTown_EventScript_QuestMarkerCheckQ3
	end

OldaleTown_EventScript_QuestMarkerCheckQ1::
	checkitem ITEM_FIRE_SHARD, 5
	goto_if_eq VAR_RESULT, TRUE, OldaleTown_EventScript_QuestMarkerQuestion
	end

OldaleTown_EventScript_QuestMarkerCheckQ2::
	setvar VAR_0x8004, SPECIES_LOTAD
	specialvar VAR_RESULT, CheckPartyHasSpeciesEgg
	goto_if_eq VAR_RESULT, TRUE, OldaleTown_EventScript_QuestMarkerQuestion
	end

OldaleTown_EventScript_QuestMarkerCheckQ3::
	checkitem ITEM_LEAF_SHARD, 10
	goto_if_eq VAR_RESULT, TRUE, OldaleTown_EventScript_QuestMarkerQuestion
	end

OldaleTown_EventScript_QuestMarkerExclaim::
	applymovement LOCALID_OLDALE_QUEST_GIVER, Common_Movement_ExclamationMark
	end

OldaleTown_EventScript_QuestMarkerQuestion::
	applymovement LOCALID_OLDALE_QUEST_GIVER, Common_Movement_QuestionMark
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
	giveitem ITEM_COMMON_TOKEN, 2
	setvar VAR_DELIVERY_QUEST_STATE, 2
	msgbox OldaleTown_Text_Quest1Done, MSGBOX_DEFAULT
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
	giveitem ITEM_COMMON_TOKEN, 3
	giveitem VAR_TEMP_1
	setvar VAR_DELIVERY_QUEST_STATE, 4
	msgbox OldaleTown_Text_Quest2Done, MSGBOX_DEFAULT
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
	giveitem ITEM_UNCOMMON_TOKEN
	setvar VAR_DELIVERY_QUEST_STATE, 6
	msgbox OldaleTown_Text_Quest3Done, MSGBOX_DEFAULT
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

@ An old woman whose rare egg vanished from its nest overnight.
@ Hearsay only: no Eclipse mention, no quest, just a small
@ strange thing for the player to notice.
OldaleTown_EventScript_EmptyNest::
	msgbox OldaleTown_Text_EmptyNest, MSGBOX_NPC
	end

OldaleTown_Text_EmptyNest:
	.string "My rare egg is gone!\n"
	.string "It was here last night...\p"
	.string "I kept it safe in its nest,\n"
	.string "and this morning it was gone.\p"
	.string "Gone. Just gone.\n"
	.string "Not a crack, not a shell.$"
