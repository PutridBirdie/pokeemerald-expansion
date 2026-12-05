MauvilleCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, MauvilleCity_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, MauvilleCity_OnFrame
	.byte 0

MauvilleCity_OnTransition:
	setflag FLAG_VISITED_MAUVILLE_CITY
	clearflag FLAG_FORCE_MIRAGE_TOWER_VISIBLE
	clearflag FLAG_HIDE_SLATEPORT_MUSEUM_POPULATION
	setflag FLAG_SYS_TV_START
	clearflag FLAG_MAUVILLE_GYM_BARRIERS_STATE
	setvar VAR_MAUVILLE_GYM_STATE, 0
	call_if_set FLAG_GOT_TM_THUNDERBOLT_FROM_WATTSON, MauvilleCity_EventScript_MoveWattsonBackToGym
	@ Egg Drop hack: quest-marker gate (one-shot per entry) and
	@ race abandon: leaving the map mid-race ends the race, so
	@ the racer is back at his start and the quest re-offers.
	setvar VAR_TEMP_3, 0
	call_if_eq VAR_MAUVILLE_RACE_QUEST, 1, MauvilleCity_EventScript_Race1Abandoned
	call_if_eq VAR_MAUVILLE_RACE_QUEST, 5, MauvilleCity_EventScript_Race2Abandoned
	end

MauvilleCity_OnFrame:
	map_script_2 VAR_TEMP_3, 0, MauvilleCity_EventScript_QuestMarker
	.2byte 0

MauvilleCity_EventScript_Race1Abandoned::
	setvar VAR_MAUVILLE_RACE_QUEST, 0
	return

MauvilleCity_EventScript_Race2Abandoned::
	setvar VAR_MAUVILLE_RACE_QUEST, 4
	return

MauvilleCity_EventScript_MoveWattsonBackToGym::
	clearflag FLAG_HIDE_MAUVILLE_GYM_WATTSON
	setflag FLAG_HIDE_MAUVILLE_CITY_WATTSON
	setflag FLAG_WATTSON_REMATCH_AVAILABLE
	return

MauvilleCity_EventScript_Boy::
	msgbox MauvilleCity_Text_NurseHurtMonBackToHealth, MSGBOX_NPC
	end

MauvilleCity_EventScript_Maniac::
	msgbox MauvilleCity_Text_AllSortsOfPeopleComeThrough, MSGBOX_NPC
	end

MauvilleCity_EventScript_Woman::
	msgbox MauvilleCity_Text_RydelVeryGenerous, MSGBOX_NPC
	end

MauvilleCity_EventScript_RichBoy::
	msgbox MauvilleCity_Text_PokemonCanJumpYouOnBike, MSGBOX_NPC
	end

MauvilleCity_EventScript_CitySign::
	msgbox MauvilleCity_Text_CitySign, MSGBOX_SIGN
	end

MauvilleCity_EventScript_GymSign::
	msgbox MauvilleCity_Text_GymSign, MSGBOX_SIGN
	end

MauvilleCity_EventScript_BikeShopSign::
	msgbox MauvilleCity_Text_BikeShopSign, MSGBOX_SIGN
	end

MauvilleCity_EventScript_GameCornerSign::
	msgbox MauvilleCity_Text_GameCornerSign, MSGBOX_SIGN
	end

MauvilleCity_EventScript_SchoolKidM::
	lock
	faceplayer
	goto_if_set FLAG_TV_EXPLAINED, MauvilleCity_EventScript_TVExplained
	msgbox MauvilleCity_Text_ExplainTV, MSGBOX_DEFAULT
	setflag FLAG_TV_EXPLAINED
	release
	end

MauvilleCity_EventScript_TVExplained::
	msgbox MauvilleCity_Text_BeenCheckingOutTV, MSGBOX_DEFAULT
	release
	end

MauvilleCity_EventScript_WallysUncle::
	lock
	faceplayer
	goto_if_set FLAG_DECLINED_WALLY_BATTLE_MAUVILLE, MauvilleCity_EventScript_UncleAskPlayerToBattleWally
	msgbox MauvilleCity_Text_UncleHesTooPeppy, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_MAUVILLE_WALLYS_UNCLE, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

MauvilleCity_EventScript_UncleAskPlayerToBattleWally::
	msgbox MauvilleCity_Text_UncleCanYouBattleWally, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_MAUVILLE_WALLYS_UNCLE, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

MauvilleCity_EventScript_Wally::
	lockall
	goto_if_set FLAG_DECLINED_WALLY_BATTLE_MAUVILLE, MauvilleCity_EventScript_WallyRequestBattleAgain
	applymovement LOCALID_MAUVILLE_WALLY, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox MauvilleCity_Text_WallyWantToChallengeGym, MSGBOX_DEFAULT
	msgbox MauvilleCity_Text_UncleYourePushingIt, MSGBOX_DEFAULT
	msgbox MauvilleCity_Text_WallyWeCanBeatAnyone, MSGBOX_DEFAULT
	applymovement LOCALID_MAUVILLE_WALLY, Common_Movement_FacePlayer
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_MAUVILLE_WALLY, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_MAUVILLE_WALLY, Common_Movement_Delay48
	waitmovement 0
	msgbox MauvilleCity_Text_WallyWillYouBattleMe, MSGBOX_YESNO
	goto MauvilleCity_EventScript_BattleWallyPrompt
	end

MauvilleCity_EventScript_BattleWallyPrompt::
	call_if_eq VAR_RESULT, YES, MauvilleCity_EventScript_BattleWally
	goto_if_eq VAR_RESULT, NO, MauvilleCity_EventScript_DeclineWallyBattle
	closemessage
	switch VAR_FACING
	case DIR_NORTH, MauvilleCity_EventScript_WallyAndUncleExitNorth
	case DIR_EAST, MauvilleCity_EventScript_WallyAndUncleExitEast
	end

MauvilleCity_EventScript_WallyAndUncleExitNorth::
	applymovement LOCALID_PLAYER, MauvilleCity_Movement_PlayerWatchWallyExitNorth1
	applymovement LOCALID_MAUVILLE_WALLY, MauvilleCity_Movement_WallyExitNorth1
	applymovement LOCALID_MAUVILLE_WALLYS_UNCLE, MauvilleCity_Movement_WallysUncleExitNorth1
	waitmovement 0
	applymovement LOCALID_MAUVILLE_WALLY, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	delay 30
	applymovement LOCALID_PLAYER, MauvilleCity_Movement_PlayerFaceUncleNorth
	applymovement LOCALID_MAUVILLE_WALLYS_UNCLE, MauvilleCity_Movement_WallysUncleApproachPlayerNorth
	waitmovement 0
	msgbox MauvilleCity_Text_UncleVisitUsSometime, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, MauvilleCity_Movement_PlayerWatchWallyExitNorth2
	applymovement LOCALID_MAUVILLE_WALLYS_UNCLE, MauvilleCity_Movement_WallysUncleExitNorth2
	applymovement LOCALID_MAUVILLE_WALLY, MauvilleCity_Movement_WallyExitNorth2
	waitmovement 0
	goto MauvilleCity_EventScript_DefeatedWally
	end

MauvilleCity_EventScript_WallyAndUncleExitEast::
	applymovement LOCALID_PLAYER, MauvilleCity_Movement_PlayerWatchWallyExitEast1
	applymovement LOCALID_MAUVILLE_WALLY, MauvilleCity_Movement_WallyExitEast1
	applymovement LOCALID_MAUVILLE_WALLYS_UNCLE, MauvilleCity_Movement_WallysUncleExitEast1
	waitmovement 0
	applymovement LOCALID_MAUVILLE_WALLY, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	delay 30
	applymovement LOCALID_MAUVILLE_WALLYS_UNCLE, MauvilleCity_Movement_WallysUncleApproachPlayerEast
	waitmovement 0
	msgbox MauvilleCity_Text_UncleVisitUsSometime, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PLAYER, MauvilleCity_Movement_PlayerWatchWallyExitEast2
	applymovement LOCALID_MAUVILLE_WALLYS_UNCLE, MauvilleCity_Movement_WallysUncleExitEast2
	applymovement LOCALID_MAUVILLE_WALLY, MauvilleCity_Movement_WallyExitEast2
	waitmovement 0
	goto MauvilleCity_EventScript_DefeatedWally
	end

MauvilleCity_EventScript_DefeatedWally::
	removeobject LOCALID_MAUVILLE_WALLY
	removeobject LOCALID_MAUVILLE_WALLYS_UNCLE
	clearflag FLAG_HIDE_VERDANTURF_TOWN_WANDAS_HOUSE_WALLY
	clearflag FLAG_HIDE_VERDANTURF_TOWN_WANDAS_HOUSE_WALLYS_UNCLE
	setflag FLAG_DEFEATED_WALLY_MAUVILLE
	setvar VAR_WALLY_CALL_STEP_COUNTER, 0
	setflag FLAG_ENABLE_FIRST_WALLY_POKENAV_CALL
	call_if_eq VAR_FACING, DIR_NORTH, MauvilleCity_EventScript_ScottApproachPlayerNorth
	call_if_eq VAR_FACING, DIR_EAST, MauvilleCity_EventScript_ScottApproachPlayerEast
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox MauvilleCity_Text_ScottYouDidntHoldBack, MSGBOX_DEFAULT
	closemessage
	addvar VAR_SCOTT_STATE, 1
	call_if_eq VAR_FACING, DIR_NORTH, MauvilleCity_EventScript_ScottExitNorth
	call_if_eq VAR_FACING, DIR_EAST, MauvilleCity_EventScript_ScottExitEast
	removeobject LOCALID_MAUVILLE_SCOTT
	releaseall
	end

MauvilleCity_EventScript_ScottApproachPlayerNorth::
	addobject LOCALID_MAUVILLE_SCOTT
	applymovement LOCALID_MAUVILLE_SCOTT, MauvilleCity_Movement_ScottApproachPlayerNorth
	waitmovement 0
	return

MauvilleCity_EventScript_ScottApproachPlayerEast::
	setobjectxyperm LOCALID_MAUVILLE_SCOTT, 12, 13
	addobject LOCALID_MAUVILLE_SCOTT
	applymovement LOCALID_MAUVILLE_SCOTT, MauvilleCity_Movement_ScottApproachPlayerEast
	waitmovement 0
	return

MauvilleCity_EventScript_ScottExitNorth::
	applymovement LOCALID_PLAYER, MauvilleCity_Movement_PlayerWatchScottExitNorth
	applymovement LOCALID_MAUVILLE_SCOTT, MauvilleCity_Movement_ScottExitNorth
	waitmovement 0
	return

MauvilleCity_EventScript_ScottExitEast::
	applymovement LOCALID_PLAYER, MauvilleCity_Movement_PlayerWatchScottExitEast
	applymovement LOCALID_MAUVILLE_SCOTT, MauvilleCity_Movement_ScottExitEast
	waitmovement 0
	return

MauvilleCity_EventScript_BattleWally::
	msgbox MauvilleCity_Text_WallyHereICome, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_WALLY_MAUVILLE, MauvilleCity_Text_WallyDefeat
	applymovement LOCALID_MAUVILLE_WALLY, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox MauvilleCity_Text_WallyIllGoBackToVerdanturf, MSGBOX_DEFAULT
	applymovement LOCALID_MAUVILLE_WALLY, Common_Movement_FacePlayer
	waitmovement 0
	msgbox MauvilleCity_Text_ThankYouNotEnoughToBattle, MSGBOX_DEFAULT
	applymovement LOCALID_MAUVILLE_WALLY, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox MauvilleCity_Text_UncleNoNeedToBeDown, MSGBOX_DEFAULT
	return

MauvilleCity_EventScript_DeclineWallyBattle::
	setflag FLAG_DECLINED_WALLY_BATTLE_MAUVILLE
	msgbox MauvilleCity_Text_WallyMyUncleWontKnowImStrong, MSGBOX_DEFAULT
	release
	end

MauvilleCity_EventScript_WallyRequestBattleAgain::
	applymovement LOCALID_MAUVILLE_WALLY, Common_Movement_FacePlayer
	waitmovement 0
	msgbox MauvilleCity_Text_WallyPleaseBattleMe, MSGBOX_YESNO
	goto MauvilleCity_EventScript_BattleWallyPrompt
	end

MauvilleCity_Movement_WallyExitNorth1:
	walk_left
	walk_left
	walk_down
	walk_down
	walk_left
	step_end

MauvilleCity_Movement_WallyExitEast1:
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	step_end

MauvilleCity_Movement_WallyExitNorth2:
	delay_16
	delay_16
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	delay_8
	step_end

MauvilleCity_Movement_WallyExitEast2:
	delay_16
	delay_16
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	delay_8
	step_end

MauvilleCity_Movement_PlayerWatchWallyExitNorth2:
	delay_16
	delay_8
	walk_in_place_faster_left
	step_end

MauvilleCity_Movement_PlayerWatchWallyExitEast2:
	delay_16
	delay_16
	delay_16
	walk_in_place_faster_left
	step_end

MauvilleCity_Movement_PlayerWatchScottExitNorth:
	delay_16
	walk_in_place_faster_left
	step_end

MauvilleCity_Movement_PlayerWatchScottExitEast:
	delay_16
	delay_16
	walk_in_place_faster_left
	step_end

MauvilleCity_Movement_PlayerWatchWallyExitEast1:
	delay_16
	walk_in_place_faster_down
	step_end

MauvilleCity_Movement_PlayerWatchWallyExitNorth1:
	delay_16
	walk_in_place_faster_left
	step_end

MauvilleCity_Movement_WallysUncleExitNorth1:
	walk_left
	walk_left
	walk_left
	walk_down
	walk_down
	step_end

MauvilleCity_Movement_WallysUncleExitEast1:
	walk_left
	walk_down
	walk_down
	walk_left
	walk_left
	step_end

MauvilleCity_Movement_PlayerFaceUncleNorth:
	delay_16
	delay_8
	delay_4
	walk_in_place_faster_down
	step_end

MauvilleCity_Movement_WallysUncleApproachPlayerNorth:
	walk_right
	walk_right
	walk_in_place_faster_up
	step_end

MauvilleCity_Movement_WallysUncleApproachPlayerEast:
	walk_right
	walk_up
	step_end

MauvilleCity_Movement_WallysUncleExitNorth2:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

MauvilleCity_Movement_WallysUncleExitEast2:
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

MauvilleCity_Movement_ScottApproachPlayerNorth:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_left
	walk_left
	walk_left
	walk_left
	walk_in_place_faster_up
	step_end

MauvilleCity_Movement_ScottApproachPlayerEast:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_up
	step_end

MauvilleCity_Movement_ScottExitNorth:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

MauvilleCity_Movement_ScottExitEast:
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

MauvilleCity_EventScript_Wattson::
	lock
	faceplayer
	goto_if_set FLAG_GOT_TM_THUNDERBOLT_FROM_WATTSON, MauvilleCity_EventScript_ReceivedThunderbolt
	goto_if_eq VAR_NEW_MAUVILLE_STATE, 2, MauvilleCity_EventScript_CompletedNewMauville
	goto_if_set FLAG_GOT_BASEMENT_KEY_FROM_WATTSON, MauvilleCity_EventScript_BegunNewMauville
	msgbox MauvilleCity_Text_WattsonNeedFavorTakeKey, MSGBOX_DEFAULT
	giveitem ITEM_BASEMENT_KEY
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_GOT_BASEMENT_KEY_FROM_WATTSON
	msgbox MauvilleCity_Text_WattsonWontBeChallenge, MSGBOX_DEFAULT
	release
	end

MauvilleCity_EventScript_BegunNewMauville::
	msgbox MauvilleCity_Text_WattsonWontBeChallenge, MSGBOX_DEFAULT
	release
	end

MauvilleCity_EventScript_CompletedNewMauville::
	msgbox MauvilleCity_Text_WattsonThanksTakeTM, MSGBOX_DEFAULT
	giveitem ITEM_TM_THUNDERBOLT
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_GOT_TM_THUNDERBOLT_FROM_WATTSON
	msgbox MauvilleCity_Text_WattsonYoungTakeCharge, MSGBOX_DEFAULT
	release
	end

MauvilleCity_EventScript_ReceivedThunderbolt::
	msgbox MauvilleCity_Text_WattsonYoungTakeCharge, MSGBOX_DEFAULT
	release
	end

MauvilleCity_EventScript_RegisterWallyCall::
	lockall
	pokenavcall MauvilleCity_Text_WallyPokenavCall
	waitmessage
	delay 30
	playfanfare MUS_REGISTER_MATCH_CALL
	msgbox MauvilleCity_Text_RegisteredWally, MSGBOX_DEFAULT
	waitfanfare
	closemessage
	delay 30
	setflag FLAG_ENABLE_WALLY_MATCH_CALL
	clearflag FLAG_ENABLE_FIRST_WALLY_POKENAV_CALL
	releaseall
	end

MauvilleCity_Text_UncleHesTooPeppy:
	.string "UNCLE: It's because of POKéMON that\n"
	.string "this boy's got more pep, I suppose…\l"
	.string "But he's become a bit too peppy…$"

MauvilleCity_Text_WallyWantToChallengeGym:
	.string "WALLY: Aww, UNCLE, please?\p"
	.string "I want to challenge this GYM and see\n"
	.string "how much better I've become.\p"
	.string "Please? May I, please?$"

MauvilleCity_Text_UncleYourePushingIt:
	.string "UNCLE: Now hold on, WALLY.\p"
	.string "Since you started living with POKéMON,\n"
	.string "you have grown quite a lot stronger.\p"
	.string "But don't you think you're pushing it\n"
	.string "to suddenly challenge a GYM?$"

MauvilleCity_Text_WallyWeCanBeatAnyone:
	.string "WALLY: I'm not pushing it.\p"
	.string "If I combine forces with RALTS,\n"
	.string "we can beat anyone!$"

MauvilleCity_Text_WallyWillYouBattleMe:
	.string "WALLY: Oh! Hi, {PLAYER}!\p"
	.string "I've gotten a lot stronger since\n"
	.string "we met.\p"
	.string "{PLAYER}, I want you and my UNCLE to\n"
	.string "understand that.\p"
	.string "{PLAYER}, please, will you have\n"
	.string "a battle with me?$"

MauvilleCity_Text_WallyMyUncleWontKnowImStrong:
	.string "WALLY: Oh… If you won't battle me,\n"
	.string "{PLAYER}, my UNCLE won't know that I've\l"
	.string "become really strong.$"

MauvilleCity_Text_UncleCanYouBattleWally:
	.string "UNCLE: {PLAYER}{KUN}, was it?\n"
	.string "On WALLY's behalf, can I ask you to\l"
	.string "battle with him just this once?\p"
	.string "I don't think he's going to listen to\n"
	.string "any reason the way he is now.$"

MauvilleCity_Text_WallyPleaseBattleMe:
	.string "WALLY: {PLAYER}, please!\n"
	.string "Battle with me, please.$"

MauvilleCity_Text_WallyHereICome:
	.string "WALLY: {PLAYER}, thank you.\p"
	.string "Okay… Here I come!$"

MauvilleCity_Text_WallyDefeat:
	.string "WALLY: … … … … … … …\p"
	.string "… … … … … … … …\p"
	.string "I lost…$"

MauvilleCity_Text_WallyIllGoBackToVerdanturf:
	.string "WALLY: UNCLE…\n"
	.string "I'll go back to VERDANTURF…$"

MauvilleCity_Text_ThankYouNotEnoughToBattle:
	.string "{PLAYER}, thank you.\n"
	.string "Being a TRAINER is tough, isn't it?\p"
	.string "It's not enough just to have POKéMON\n"
	.string "and make them battle. That isn't what\l"
	.string "being a real TRAINER is about.$"

MauvilleCity_Text_UncleNoNeedToBeDown:
	.string "UNCLE: WALLY, there's no need to be so\n"
	.string "down on yourself.\p"
	.string "Why, what's keeping you from becoming\n"
	.string "stronger and stronger?\p"
	.string "Come on, let's go home.\n"
	.string "Everyone's waiting for you.$"

MauvilleCity_Text_UncleVisitUsSometime:
	.string "UNCLE: {PLAYER}{KUN}, it just dawned on me\n"
	.string "that you must be the TRAINER who kept\l"
	.string "an eye out for WALLY when he caught\l"
	.string "his POKéMON.\p"
	.string "Why don't you visit us in VERDANTURF\n"
	.string "sometime?\l"
	.string "I'm sure WALLY would enjoy it.$"


MauvilleCity_Text_WallyPokenavCall:
	.string "… … … … … …\n"
	.string "… … … … … Beep!\p"
	.string "WALLY: Oh, hello, {PLAYER}!\p"
	.string "I just wanted to tell you that\n"
	.string "my uncle bought me a POKéNAV!\p"
	.string "Now I can get in touch with you\n"
	.string "anytime, {PLAYER}!\p"
	.string "… … … … … …\n"
	.string "… … … … … Click!$"

MauvilleCity_Text_RegisteredWally:
	.string "Registered WALLY\n"
	.string "in the POKéNAV.$"

MauvilleCity_Text_ScottYouDidntHoldBack:
	.string "SCOTT: Hehe…\n"
	.string "I was watching that match!\p"
	.string "You're friends with that boy WALLY,\n"
	.string "aren't you?\p"
	.string "But you didn't hold anything back\n"
	.string "and beat him impressively.\p"
	.string "Yeah! That's what a real POKéMON\n"
	.string "battle is all about!\p"
	.string "I idolize TRAINERS like that!\p"
	.string "… … … … … …\n"
	.string "I'll be cheering for you!$"

MauvilleCity_Text_WattsonNeedFavorTakeKey:
	.string "WATTSON: Oh, {PLAYER}{KUN}!\n"
	.string "You look like you have a lot of zip!\l"
	.string "That's a good thing, wahahahaha!\p"
	.string "Fine! I've decided!\n"
	.string "I need a favor, {PLAYER}{KUN}!\p"
	.string "MAUVILLE CITY has an underground\n"
	.string "sector called NEW MAUVILLE.\p"
	.string "{PLAYER}{KUN}, I'd like you to go there and\n"
	.string "switch off the GENERATOR.\p"
	.string "The GENERATOR has been running a bit\n"
	.string "haywire. It's getting unsafe.\p"
	.string "Here, this is the KEY to get into\n"
	.string "NEW MAUVILLE.$"

MauvilleCity_Text_WattsonWontBeChallenge:
	.string "WATTSON: Don't you worry about it.\n"
	.string "It won't be a challenge to you.\p"
	.string "The entrance to NEW MAUVILLE is just\n"
	.string "a short SURF away from ROUTE 110.\p"
	.string "That's it, then, you have my trust!\n"
	.string "Wahahahaha!$"

MauvilleCity_Text_WattsonThanksTakeTM:
	.string "WATTSON: Wahahahaha!\p"
	.string "I knew it, {PLAYER}{KUN}! I knew I'd made\n"
	.string "the right choice asking you!\p"
	.string "This is my thanks--a TM containing\n"
	.string "THUNDERBOLT!\p"
	.string "Go on, you've earned it!$"

MauvilleCity_Text_WattsonYoungTakeCharge:
	.string "WATTSON: Wahahahaha!\p"
	.string "It pleases me to no end to see\n"
	.string "the young step up and take charge!$"

MauvilleCity_Text_NurseHurtMonBackToHealth:
	.string "You know, it's cool to have POKéMON\n"
	.string "battles and stuff…\p"
	.string "But if your POKéMON gets hurt,\n"
	.string "you have to nurse it back to health.$"

MauvilleCity_Text_AllSortsOfPeopleComeThrough:
	.string "The roads of this town stretch north\n"
	.string "and south, and east and west.\p"
	.string "Because of that, we get all sorts of\n"
	.string "people coming through.$"

MauvilleCity_Text_RydelVeryGenerous:
	.string "Have you been to RYDEL'S CYCLES yet?\p"
	.string "RYDEL, the owner, is a very generous\n"
	.string "man.$"

MauvilleCity_Text_PokemonCanJumpYouOnBike:
	.string "Even if you're riding a BIKE,\n"
	.string "wild POKéMON could jump you.$"

MauvilleCity_Text_CitySign:
	.string "MAUVILLE CITY\n"
	.string "“The bright and shiny city of fun!”$"

MauvilleCity_Text_GymSign:
	.string "MAUVILLE CITY POKéMON GYM\n"
	.string "LEADER: WATTSON\l"
	.string "“The cheerfully electrifying man!”$"

MauvilleCity_Text_BikeShopSign:
	.string "“Ride in gravel and shake up your\n"
	.string "soul!”\l"
	.string "RYDEL'S CYCLES$"

MauvilleCity_Text_GameCornerSign:
	.string "“The play spot for all!”\n"
	.string "MAUVILLE GAME CORNER$"

MauvilleCity_Text_ExplainTV:
	.string "Hi, do you check out TV at all?\p"
	.string "They've added a bunch of cool new\n"
	.string "shows recently.\p"
	.string "TV is so cool. I've seen my friends on\n"
	.string "TV just out of the blue.\p"
	.string "And, sometimes, they even put you on TV\n"
	.string "without telling you.\p"
	.string "I wish I would be on TV sometime.\p"
	.string "That's why I think you should check\n"
	.string "out TVs whenever you can.$"

MauvilleCity_Text_BeenCheckingOutTV:
	.string "Hi, have you been checking out TVs?$"

@ ===========================================================================
@ EGG DROP HACK - MAUVILLE STORY QUESTS
@ Quest 2 (open): The Bike Shop Rush (VAR_MAUVILLE_RACE_QUEST)
@   0 not offered, 1 race 1 in progress, 2 race 1 won, 3 race 1 lost,
@   4 race 2 pending (find DASH), 5 race 2 in progress, 6 race 2 won,
@   7 race 2 lost, 8 done.
@ Quest 3 (locked, after Wattson): The New Machine
@   (VAR_MAUVILLE_MACHINE_QUEST) - the giver (KIP) lives here; the
@   eavesdrop, the fitters and the docket are in the Game Corner.
@   0 not offered, 1 active, 2 overheard, 3 watch them leave,
@   4 docket stage, 5 report, 6 done.
@ Quest 4 (locked, after Wattson): The Power Drain
@   (VAR_MAUVILLE_POWER_QUEST) - 0 not offered, 1 active (0 checked),
@   2 one checked, 3 two, 4 three, 5 all four (report), 6 sent to
@   the door, 7 door checked (report), 8 done. One flag per
@   substation so stepping on the same box twice never counts twice.
@ Quest 1 (The Game Corner Bet) lives in MauvilleCity_GameCorner.
@ Markers: one OnFrame script for all FOUR quest NPCs in this map.
@ One-shot per entry (sets VAR_TEMP_3 to 1 on its first run).
@ ===========================================================================

MauvilleCity_EventScript_QuestMarker::
	setvar VAR_TEMP_3, 1
	@ Blue-screen fix (same as the lab Birch crash): these four
	@ can sit outside the engine's object-spawn view when the
	@ player exits a building, so force-spawn them before any
	@ bubble. addobject is a no-op if they are already there.
	addobject LOCALID_MAUVILLE_CYCLIST
	addobject LOCALID_MAUVILLE_DASH
	addobject LOCALID_MAUVILLE_APPRENTICE
	addobject LOCALID_MAUVILLE_ELECTRICIAN
	@ Cyclist AXEL: "!" when the race is offered (0); "?" when a
	@ race was won or lost and the prize/rematch is waiting
	@ (2, 3, 6, 7). Nothing while racing (1, 5), while DASH
	@ holds the race (4), or when done (8).
	goto_if_eq VAR_MAUVILLE_RACE_QUEST, 0, MauvilleCity_EventScript_QuestMarkerCyclistExclaim
	goto_if_eq VAR_MAUVILLE_RACE_QUEST, 2, MauvilleCity_EventScript_QuestMarkerCyclistQuestion
	goto_if_eq VAR_MAUVILLE_RACE_QUEST, 3, MauvilleCity_EventScript_QuestMarkerCyclistQuestion
	goto_if_eq VAR_MAUVILLE_RACE_QUEST, 6, MauvilleCity_EventScript_QuestMarkerCyclistQuestion
	goto_if_eq VAR_MAUVILLE_RACE_QUEST, 7, MauvilleCity_EventScript_QuestMarkerCyclistQuestion
	goto MauvilleCity_EventScript_QuestMarkerDash

MauvilleCity_EventScript_QuestMarkerCyclistExclaim::
	applymovement LOCALID_MAUVILLE_CYCLIST, Common_Movement_ExclamationMark
	goto MauvilleCity_EventScript_QuestMarkerDash

MauvilleCity_EventScript_QuestMarkerCyclistQuestion::
	applymovement LOCALID_MAUVILLE_CYCLIST, Common_Movement_QuestionMark
	goto MauvilleCity_EventScript_QuestMarkerDash

MauvilleCity_EventScript_QuestMarkerDash::
	@ DASH: "!" when race 2 is pending (4, go and find her);
	@ "?" when race 2 was won or lost (6, 7). Nothing otherwise.
	goto_if_eq VAR_MAUVILLE_RACE_QUEST, 4, MauvilleCity_EventScript_QuestMarkerDashExclaim
	goto_if_eq VAR_MAUVILLE_RACE_QUEST, 6, MauvilleCity_EventScript_QuestMarkerDashQuestion
	goto_if_eq VAR_MAUVILLE_RACE_QUEST, 7, MauvilleCity_EventScript_QuestMarkerDashQuestion
	goto MauvilleCity_EventScript_QuestMarkerApprentice

MauvilleCity_EventScript_QuestMarkerDashExclaim::
	applymovement LOCALID_MAUVILLE_DASH, Common_Movement_ExclamationMark
	goto MauvilleCity_EventScript_QuestMarkerApprentice

MauvilleCity_EventScript_QuestMarkerDashQuestion::
	applymovement LOCALID_MAUVILLE_DASH, Common_Movement_QuestionMark
	goto MauvilleCity_EventScript_QuestMarkerApprentice

MauvilleCity_EventScript_QuestMarkerApprentice::
	@ Apprentice KIP: "!" only when the quest is offered (0 AND
	@ the Wattson badge is held); "?" when he is ready for a
	@ report (2 overheard, 5 docket read). Nothing while the
	@ player is out listening (1), watching them leave (3),
	@ reading the docket (4), or when done (6).
	goto_if_eq VAR_MAUVILLE_MACHINE_QUEST, 0, MauvilleCity_EventScript_QuestMarkerApprenticeCheckBadge
	goto_if_eq VAR_MAUVILLE_MACHINE_QUEST, 2, MauvilleCity_EventScript_QuestMarkerApprenticeQuestion
	goto_if_eq VAR_MAUVILLE_MACHINE_QUEST, 5, MauvilleCity_EventScript_QuestMarkerApprenticeQuestion
	goto MauvilleCity_EventScript_QuestMarkerElectrician

MauvilleCity_EventScript_QuestMarkerApprenticeCheckBadge::
	goto_if_unset FLAG_BADGE03_GET, MauvilleCity_EventScript_QuestMarkerElectrician
	applymovement LOCALID_MAUVILLE_APPRENTICE, Common_Movement_ExclamationMark
	goto MauvilleCity_EventScript_QuestMarkerElectrician

MauvilleCity_EventScript_QuestMarkerApprenticeQuestion::
	applymovement LOCALID_MAUVILLE_APPRENTICE, Common_Movement_QuestionMark
	goto MauvilleCity_EventScript_QuestMarkerElectrician

MauvilleCity_EventScript_QuestMarkerElectrician::
	@ Electrician JUNE: "!" only when the quest is offered (0 AND
	@ the Wattson badge is held); "?" when she is ready for a
	@ report (5 survey done, 7 door checked). Nothing while
	@ surveying (1-4), at the door (6), or when done (8).
	goto_if_eq VAR_MAUVILLE_POWER_QUEST, 0, MauvilleCity_EventScript_QuestMarkerElectricianCheckBadge
	goto_if_eq VAR_MAUVILLE_POWER_QUEST, 5, MauvilleCity_EventScript_QuestMarkerElectricianQuestion
	goto_if_eq VAR_MAUVILLE_POWER_QUEST, 7, MauvilleCity_EventScript_QuestMarkerElectricianQuestion
	goto MauvilleCity_EventScript_QuestMarkerEnd

MauvilleCity_EventScript_QuestMarkerElectricianCheckBadge::
	goto_if_unset FLAG_BADGE03_GET, MauvilleCity_EventScript_QuestMarkerEnd
	applymovement LOCALID_MAUVILLE_ELECTRICIAN, Common_Movement_ExclamationMark
	goto MauvilleCity_EventScript_QuestMarkerEnd

MauvilleCity_EventScript_QuestMarkerElectricianQuestion::
	applymovement LOCALID_MAUVILLE_ELECTRICIAN, Common_Movement_QuestionMark
	goto MauvilleCity_EventScript_QuestMarkerEnd

MauvilleCity_EventScript_QuestMarkerEnd::
	end

@ ---------------------------------------------------------------------
@ QUEST 2 - THE BIKE SHOP RUSH (open, no badge gate)
@ Giver: AXEL the cyclist at (34,7), outside the bike shop.
@ Beat 1: race AXEL to the south gate (15,18). Beat 2: his rival
@ DASH at the north gate (18,1) races you back south. Both races
@ are decided at the finish tile: the racer runs a fixed path
@ (walk_fast, same speed as the player running) with pauses, so
@ the player wins by running straight and loses by walking or
@ dawdling. The finish coord trigger reads the racer's current
@ position: if he is already at his finish tile (16,18), he won.
@ The race is only scored when the player reaches the gate, so
@ talking to the racer mid-race just says RUN. Leaving the map
@ mid-race abandons it (OnTransition resets 1 to 0, 5 to 4).
@ Rewards: race 1 win 2 COMMON TOKENS, race 2 win 2 UNCOMMON.
@ ---------------------------------------------------------------------
MauvilleCity_EventScript_Cyclist::
	lock
	faceplayer
	goto_if_eq VAR_MAUVILLE_RACE_QUEST, 8, MauvilleCity_EventScript_CyclistDone
	goto_if_eq VAR_MAUVILLE_RACE_QUEST, 6, MauvilleCity_EventScript_CyclistRace2Won
	goto_if_eq VAR_MAUVILLE_RACE_QUEST, 7, MauvilleCity_EventScript_CyclistRace2Lost
	goto_if_eq VAR_MAUVILLE_RACE_QUEST, 4, MauvilleCity_EventScript_CyclistRace2Pending
	goto_if_eq VAR_MAUVILLE_RACE_QUEST, 2, MauvilleCity_EventScript_CyclistRace1Won
	goto_if_eq VAR_MAUVILLE_RACE_QUEST, 3, MauvilleCity_EventScript_CyclistRace1Lost
	goto_if_eq VAR_MAUVILLE_RACE_QUEST, 1, MauvilleCity_EventScript_CyclistRacing
	goto_if_eq VAR_MAUVILLE_RACE_QUEST, 5, MauvilleCity_EventScript_CyclistRacing
	goto MauvilleCity_EventScript_CyclistOffer
	end

MauvilleCity_EventScript_CyclistOffer::
	msgbox MauvilleCity_Text_CyclistOffer, MSGBOX_DEFAULT
	msgbox MauvilleCity_Text_CyclistOfferAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, MauvilleCity_EventScript_CyclistAcceptRace1
	goto_if_eq VAR_RESULT, NO, MauvilleCity_EventScript_CyclistDecline
	end

MauvilleCity_EventScript_CyclistAcceptRace1::
	@ CUTSCENE - "On your marks": AXEL "!" (SE_PIN), the GO
	@ box, then he runs west along the north road while the
	@ player is released to run. He runs walk_fast (the same
	@ speed as the player running) with three pauses, so the
	@ player wins by running straight and loses by walking.
	@ If the player talked to AXEL from the west (33,7) they
	@ stand in his path, so step them south out of the way
	@ first (getplayerxy stores X in VAR_TEMP_1, Y in
	@ VAR_TEMP_2).
	lockall
	playse SE_PIN
	applymovement LOCALID_MAUVILLE_CYCLIST, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_MAUVILLE_CYCLIST, Common_Movement_FaceLeft
	waitmovement 0
	msgbox MauvilleCity_Text_CyclistGo, MSGBOX_DEFAULT
	closemessage
	getplayerxy VAR_TEMP_1, VAR_TEMP_2
	goto_if_ne VAR_TEMP_2, 7, MauvilleCity_EventScript_CyclistAcceptRace1Start
	applymovement LOCALID_PLAYER, Common_Movement_WalkDown
	waitmovement 0
MauvilleCity_EventScript_CyclistAcceptRace1Start::
	setvar VAR_MAUVILLE_RACE_QUEST, 1
	applymovement LOCALID_MAUVILLE_CYCLIST, MauvilleCity_Movement_CyclistRace1
	releaseall
	end

MauvilleCity_EventScript_CyclistDecline::
	msgbox MauvilleCity_Text_CyclistDecline, MSGBOX_DEFAULT
	release
	end

MauvilleCity_EventScript_CyclistRacing::
	msgbox MauvilleCity_Text_CyclistRacing, MSGBOX_DEFAULT
	release
	end

MauvilleCity_EventScript_CyclistRace1Won::
	@ Bag space is checked before anything is given, so a full
	@ bag keeps the quest ready (var stays 2).
	checkitemspace ITEM_COMMON_TOKEN, 2
	goto_if_eq VAR_RESULT, FALSE, MauvilleCity_EventScript_CyclistNoRoom
	msgbox MauvilleCity_Text_CyclistRace1Won, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_COMMON_TOKEN, 2
	msgbox MauvilleCity_Text_CyclistRace2Ask, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, MauvilleCity_EventScript_CyclistRace2Accepted
	goto_if_eq VAR_RESULT, NO, MauvilleCity_EventScript_CyclistRace2Declined
	end

MauvilleCity_EventScript_CyclistRace2Accepted::
	msgbox MauvilleCity_Text_CyclistRace2Accepted, MSGBOX_DEFAULT
	setvar VAR_MAUVILLE_RACE_QUEST, 4
	release
	end

MauvilleCity_EventScript_CyclistRace2Declined::
	msgbox MauvilleCity_Text_CyclistRace2Declined, MSGBOX_DEFAULT
	setvar VAR_MAUVILLE_RACE_QUEST, 8
	release
	end

MauvilleCity_EventScript_CyclistNoRoom::
	msgbox MauvilleCity_Text_CyclistNoRoom, MSGBOX_DEFAULT
	release
	end

MauvilleCity_EventScript_CyclistRace1Lost::
	msgbox MauvilleCity_Text_CyclistRace1Lost, MSGBOX_DEFAULT
	msgbox MauvilleCity_Text_CyclistRematchAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, MauvilleCity_EventScript_CyclistAcceptRace1
	goto_if_eq VAR_RESULT, NO, MauvilleCity_EventScript_CyclistRematchDeclined
	end

MauvilleCity_EventScript_CyclistRematchDeclined::
	msgbox MauvilleCity_Text_CyclistRematchDeclined, MSGBOX_DEFAULT
	setvar VAR_MAUVILLE_RACE_QUEST, 8
	release
	end

MauvilleCity_EventScript_CyclistRace2Pending::
	msgbox MauvilleCity_Text_CyclistRace2Pending, MSGBOX_DEFAULT
	release
	end

MauvilleCity_EventScript_CyclistRace2Won::
	@ AXEL only ever holds race 2's result if the player talks
	@ to him instead of DASH after winning it. Same prize.
	checkitemspace ITEM_UNCOMMON_TOKEN, 2
	goto_if_eq VAR_RESULT, FALSE, MauvilleCity_EventScript_CyclistNoRoom
	msgbox MauvilleCity_Text_CyclistRace2Won, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_UNCOMMON_TOKEN, 2
	setvar VAR_MAUVILLE_RACE_QUEST, 8
	release
	end

MauvilleCity_EventScript_CyclistRace2Lost::
	msgbox MauvilleCity_Text_CyclistRace2Lost, MSGBOX_DEFAULT
	release
	end

MauvilleCity_EventScript_CyclistDone::
	msgbox MauvilleCity_Text_CyclistDone, MSGBOX_DEFAULT
	release
	end

@ DASH, AXEL's rival, at the north gate (18,1). Beat 2 of the
@ race quest: she races the player from the north gate back to
@ the south gate. The rival is present here as gossip only, and
@ the line is gender-branched: MAY for a boy player, BRENDAN
@ for a girl player (checkplayergender, MALE = 0, FEMALE = 1).
MauvilleCity_EventScript_Dash::
	lock
	faceplayer
	goto_if_eq VAR_MAUVILLE_RACE_QUEST, 8, MauvilleCity_EventScript_DashDone
	goto_if_eq VAR_MAUVILLE_RACE_QUEST, 6, MauvilleCity_EventScript_DashRace2Won
	goto_if_eq VAR_MAUVILLE_RACE_QUEST, 7, MauvilleCity_EventScript_DashRace2Lost
	goto_if_eq VAR_MAUVILLE_RACE_QUEST, 5, MauvilleCity_EventScript_DashRacing
	goto_if_eq VAR_MAUVILLE_RACE_QUEST, 4, MauvilleCity_EventScript_DashOffer
	msgbox MauvilleCity_Text_DashWaiting, MSGBOX_DEFAULT
	release
	end

MauvilleCity_EventScript_DashOffer::
	checkplayergender
	goto_if_eq VAR_RESULT, FEMALE, MauvilleCity_EventScript_DashOfferBrendan
	msgbox MauvilleCity_Text_DashOfferMay, MSGBOX_DEFAULT
	goto MauvilleCity_EventScript_DashOfferRace
	end

MauvilleCity_EventScript_DashOfferBrendan::
	msgbox MauvilleCity_Text_DashOfferBrendan, MSGBOX_DEFAULT
	goto MauvilleCity_EventScript_DashOfferRace
	end

MauvilleCity_EventScript_DashOfferRace::
	msgbox MauvilleCity_Text_DashRace, MSGBOX_DEFAULT
	msgbox MauvilleCity_Text_DashAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, MauvilleCity_EventScript_DashAcceptRace2
	goto_if_eq VAR_RESULT, NO, MauvilleCity_EventScript_DashDecline
	end

MauvilleCity_EventScript_DashAcceptRace2::
	@ CUTSCENE - "On your marks": DASH "!" (SE_PIN), the GO
	@ box, then she runs west and south while the player is
	@ released to run. Same speed as the player running, two
	@ pauses, a tighter race than AXEL's. The player steps
	@ one tile west first, into the clear southbound lane
	@ (x = 17) -- the WOMAN at (18,6) stands in the x = 18
	@ lane, so the player would otherwise run straight
	@ into her.
	lockall
	playse SE_PIN
	applymovement LOCALID_MAUVILLE_DASH, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_MAUVILLE_DASH, Common_Movement_FaceDown
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkLeft
	waitmovement 0
	msgbox MauvilleCity_Text_DashGo, MSGBOX_DEFAULT
	closemessage
	setvar VAR_MAUVILLE_RACE_QUEST, 5
	applymovement LOCALID_MAUVILLE_DASH, MauvilleCity_Movement_DashRace2
	releaseall
	end

MauvilleCity_EventScript_DashDecline::
	msgbox MauvilleCity_Text_DashDecline, MSGBOX_DEFAULT
	release
	end

MauvilleCity_EventScript_DashRacing::
	msgbox MauvilleCity_Text_DashRacing, MSGBOX_DEFAULT
	release
	end

MauvilleCity_EventScript_DashRace2Won::
	checkitemspace ITEM_UNCOMMON_TOKEN, 2
	goto_if_eq VAR_RESULT, FALSE, MauvilleCity_EventScript_DashNoRoom
	msgbox MauvilleCity_Text_DashRace2Won, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_UNCOMMON_TOKEN, 2
	setvar VAR_MAUVILLE_RACE_QUEST, 8
	release
	end

MauvilleCity_EventScript_DashNoRoom::
	msgbox MauvilleCity_Text_DashNoRoom, MSGBOX_DEFAULT
	release
	end

MauvilleCity_EventScript_DashRace2Lost::
	msgbox MauvilleCity_Text_DashRace2Lost, MSGBOX_DEFAULT
	msgbox MauvilleCity_Text_DashRematchAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, MauvilleCity_EventScript_DashAcceptRace2
	goto_if_eq VAR_RESULT, NO, MauvilleCity_EventScript_DashRematchDeclined
	end

MauvilleCity_EventScript_DashRematchDeclined::
	msgbox MauvilleCity_Text_DashDecline, MSGBOX_DEFAULT
	setvar VAR_MAUVILLE_RACE_QUEST, 8
	release
	end

MauvilleCity_EventScript_DashDone::
	msgbox MauvilleCity_Text_DashDone, MSGBOX_DEFAULT
	release
	end

@ Race finish: the south-gate tile (15,18). The trigger fires
@ whenever the player steps on it; the script only acts while a
@ race is running (1 or 5). It reads the racer's CURRENT
@ position: if he is already standing on his finish tile
@ (16,18), he won; otherwise the player won. The race is only
@ scored when the player arrives, so a player who walks away
@ mid-race can always come back and step on the gate to settle it.
MauvilleCity_EventScript_RaceFinish::
	goto_if_eq VAR_MAUVILLE_RACE_QUEST, 1, MauvilleCity_EventScript_RaceFinish1
	goto_if_eq VAR_MAUVILLE_RACE_QUEST, 5, MauvilleCity_EventScript_RaceFinish2
	end

MauvilleCity_EventScript_RaceFinish1::
	getobjectcurrentxy LOCALID_MAUVILLE_CYCLIST, CURRENT_POSITION, VAR_TEMP_0, VAR_TEMP_1
	goto_if_eq VAR_TEMP_0, 16, MauvilleCity_EventScript_RaceFinish1CheckY
	goto MauvilleCity_EventScript_RaceFinish1Won
	end

MauvilleCity_EventScript_RaceFinish1CheckY::
	goto_if_eq VAR_TEMP_1, 18, MauvilleCity_EventScript_RaceFinish1Lost
	goto MauvilleCity_EventScript_RaceFinish1Won
	end

MauvilleCity_EventScript_RaceFinish1Won::
	lock
	msgbox MauvilleCity_Text_RaceFinish1Won, MSGBOX_DEFAULT
	setvar VAR_MAUVILLE_RACE_QUEST, 2
	release
	end

MauvilleCity_EventScript_RaceFinish1Lost::
	lock
	msgbox MauvilleCity_Text_RaceFinish1Lost, MSGBOX_DEFAULT
	setvar VAR_MAUVILLE_RACE_QUEST, 3
	release
	end

MauvilleCity_EventScript_RaceFinish2::
	getobjectcurrentxy LOCALID_MAUVILLE_DASH, CURRENT_POSITION, VAR_TEMP_0, VAR_TEMP_1
	goto_if_eq VAR_TEMP_0, 16, MauvilleCity_EventScript_RaceFinish2CheckY
	goto MauvilleCity_EventScript_RaceFinish2Won
	end

MauvilleCity_EventScript_RaceFinish2CheckY::
	goto_if_eq VAR_TEMP_1, 18, MauvilleCity_EventScript_RaceFinish2Lost
	goto MauvilleCity_EventScript_RaceFinish2Won
	end

MauvilleCity_EventScript_RaceFinish2Won::
	lock
	msgbox MauvilleCity_Text_RaceFinish2Won, MSGBOX_DEFAULT
	setvar VAR_MAUVILLE_RACE_QUEST, 6
	release
	end

MauvilleCity_EventScript_RaceFinish2Lost::
	lock
	msgbox MauvilleCity_Text_RaceFinish2Lost, MSGBOX_DEFAULT
	setvar VAR_MAUVILLE_RACE_QUEST, 7
	release
	end

@ Race paths. Both verified tile by tile against the map layout
@ (all steps walkable; simulated against map.bin). The south
@ road at (15,12) is blocked by a building and the wall at
@ x = 14 (y 13-17) cannot be crossed, so the only way to the
@ south gate is the east detour: east along y = 11 to x = 26,
@ south to y = 15, west to the gate road, south to (15,18).
@ The racer runs walk_fast, the same speed as the player
@ running; the delay_16 pauses are his edge being given away
@ (he stops to catch his breath / show off). The racer's
@ route is deliberately LONGER than the player's obvious
@ route, so a player who runs clean wins; a player who
@ dawdles or follows the racer's exact lane loses. Race 1:
@ 57 steps + 3 pauses, the player runs 51 steps on the
@ obvious road (29 on the east shortcut). Race 2: 41 steps
@ + 2 pauses, the player runs 36-37 steps. The racer's
@ finish tile is (16,18) so the player can always step on
@ the gate (15,18) to settle the race. Ties go to the player.
MauvilleCity_Movement_CyclistRace1:
	@ (34,7) west along the north road to (20,7), south to
	@ the main road, west to (13,8), south to (13,11), east
	@ along y = 11 to (27,11), south to (27,15), west to
	@ (16,15), south to the finish (16,18). 57 steps.
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	delay_16
	walk_fast_down
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	delay_16
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	delay_16
	walk_fast_down
	walk_fast_down
	walk_fast_down
	step_end

MauvilleCity_Movement_DashRace2:
	@ (18,1) west to (15,1), south down the main road to
	@ (15,11), east along y = 11 to (26,11), south to
	@ (26,15), west to (16,15), south to the finish (16,18).
	@ 41 steps. She goes west first (not south) because the
	@ WOMAN at (18,6) stands in the x = 18 lane.
	walk_fast_left
	walk_fast_left
	walk_fast_left
	delay_16
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	delay_16
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_down
	walk_fast_down
	walk_fast_down
	step_end

@ ---------------------------------------------------------------------
@ QUEST 3 (giver) - THE NEW MACHINE (locked until Wattson is beaten)
@ Giver: KIP, the foreman's apprentice, at (9,14) by the Game
@ Corner door. He tells the player where to stand to listen in.
@ The eavesdrop, the fitters, the foreman and the docket are in
@ the Game Corner (see MauvilleCity_GameCorner/scripts.inc).
@ States: 0 not offered (locked), 1 active (go eavesdrop),
@ 2 overheard (report to KIP), 3 watch them leave, 4 docket stage
@ (read the docket), 5 report to KIP, 6 done.
@ Eclipse thread (SUBTLE): the fitters mention a black and purple
@ machine, "for a buyer", that hatches anything. They don't know
@ what that means either. The docket is signed "B.".
@ ---------------------------------------------------------------------
MauvilleCity_EventScript_Apprentice::
	lock
	faceplayer
	goto_if_eq VAR_MAUVILLE_MACHINE_QUEST, 6, MauvilleCity_EventScript_ApprenticeDone
	goto_if_eq VAR_MAUVILLE_MACHINE_QUEST, 5, MauvilleCity_EventScript_ApprenticeReport
	goto_if_eq VAR_MAUVILLE_MACHINE_QUEST, 4, MauvilleCity_EventScript_ApprenticeDocketHint
	goto_if_eq VAR_MAUVILLE_MACHINE_QUEST, 3, MauvilleCity_EventScript_ApprenticeWatchThem
	goto_if_eq VAR_MAUVILLE_MACHINE_QUEST, 2, MauvilleCity_EventScript_ApprenticeOverheard
	goto_if_eq VAR_MAUVILLE_MACHINE_QUEST, 1, MauvilleCity_EventScript_ApprenticeReminder
	goto_if_unset FLAG_BADGE03_GET, MauvilleCity_EventScript_ApprenticeLocked
	goto MauvilleCity_EventScript_ApprenticeOffer
	end

MauvilleCity_EventScript_ApprenticeLocked::
	msgbox MauvilleCity_Text_ApprenticeLocked, MSGBOX_DEFAULT
	release
	end

MauvilleCity_EventScript_ApprenticeOffer::
	msgbox MauvilleCity_Text_ApprenticeOffer, MSGBOX_DEFAULT
	msgbox MauvilleCity_Text_ApprenticeOffer2, MSGBOX_DEFAULT
	msgbox MauvilleCity_Text_ApprenticeOfferAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, MauvilleCity_EventScript_ApprenticeAccept
	goto_if_eq VAR_RESULT, NO, MauvilleCity_EventScript_ApprenticeDecline
	end

MauvilleCity_EventScript_ApprenticeAccept::
	msgbox MauvilleCity_Text_ApprenticeAccepted, MSGBOX_DEFAULT
	@ Fitter-hide fix: the fitters are hidden at New Game so they
	@ are not standing in the Game Corner before the quest is
	@ offered. Unhide them now so their talk lines (Working at
	@ var 1, Packing at var 2-3) are reachable. The leave
	@ cutscene re-sets both flags, so they stay gone after.
	clearflag FLAG_HIDE_MAUVILLE_GAME_CORNER_FITTER_JO
	clearflag FLAG_HIDE_MAUVILLE_GAME_CORNER_FITTER_PAT
	setvar VAR_MAUVILLE_MACHINE_QUEST, 1
	release
	end

MauvilleCity_EventScript_ApprenticeDecline::
	msgbox MauvilleCity_Text_ApprenticeDecline, MSGBOX_DEFAULT
	release
	end

MauvilleCity_EventScript_ApprenticeReminder::
	msgbox MauvilleCity_Text_ApprenticeReminder, MSGBOX_DEFAULT
	release
	end

MauvilleCity_EventScript_ApprenticeOverheard::
	msgbox MauvilleCity_Text_ApprenticeOverheard, MSGBOX_DEFAULT
	msgbox MauvilleCity_Text_ApprenticeWatchThem, MSGBOX_DEFAULT
	setvar VAR_MAUVILLE_MACHINE_QUEST, 3
	release
	end

MauvilleCity_EventScript_ApprenticeWatchThem::
	msgbox MauvilleCity_Text_ApprenticeWatchThem, MSGBOX_DEFAULT
	release
	end

MauvilleCity_EventScript_ApprenticeDocketHint::
	msgbox MauvilleCity_Text_ApprenticeDocketHint, MSGBOX_DEFAULT
	release
	end

MauvilleCity_EventScript_ApprenticeReport::
	@ Bag space is checked before anything is given, so a full
	@ bag keeps the quest ready (var stays 5).
	checkitemspace ITEM_UNCOMMON_TOKEN, 2
	goto_if_eq VAR_RESULT, FALSE, MauvilleCity_EventScript_ApprenticeNoRoom
	msgbox MauvilleCity_Text_ApprenticeReport, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_UNCOMMON_TOKEN, 2
	setvar VAR_MAUVILLE_MACHINE_QUEST, 6
	release
	end

MauvilleCity_EventScript_ApprenticeNoRoom::
	msgbox MauvilleCity_Text_ApprenticeNoRoom, MSGBOX_DEFAULT
	release
	end

MauvilleCity_EventScript_ApprenticeDone::
	msgbox MauvilleCity_Text_ApprenticeDone, MSGBOX_DEFAULT
	release
	end

@ ---------------------------------------------------------------------
@ QUEST 4 - THE POWER DRAIN (locked until Wattson is beaten)
@ Giver: JUNE the electrician at (12,6), by the gym.
@ Mechanic: survey. Four junction boxes set in the pavement:
@ A (12,8) by the gym, B (30,6) by the bike shop, C (4,15) by
@ the Game Corner, D (17,15) by the south gate. Step on a box to
@ check it. One flag per box so stepping on the same box twice
@ never counts twice. D is the odd one: a cable runs from it to
@ a locked warehouse door (bg event at (19,18)), and its meter
@ is spinning fast. Beat 2: JUNE sends the player to listen at
@ the door. The hum behind it is the same machine the fitters
@ are installing in the Game Corner (quest 3) -- the player can
@ connect the two; neither NPC can.
@ States: 0 not offered (locked), 1 active (0 checked), 2 one,
@ 3 two, 4 three, 5 all four (report), 6 sent to the door,
@ 7 door checked (report), 8 done.
@ Reward: 2 UNCOMMON TOKENS.
@ ---------------------------------------------------------------------
MauvilleCity_EventScript_Electrician::
	lock
	faceplayer
	goto_if_eq VAR_MAUVILLE_POWER_QUEST, 8, MauvilleCity_EventScript_ElectricianDone
	goto_if_eq VAR_MAUVILLE_POWER_QUEST, 7, MauvilleCity_EventScript_ElectricianReport
	goto_if_eq VAR_MAUVILLE_POWER_QUEST, 6, MauvilleCity_EventScript_ElectricianDoorPending
	goto_if_eq VAR_MAUVILLE_POWER_QUEST, 5, MauvilleCity_EventScript_ElectricianSurveyDone
	goto_if_eq VAR_MAUVILLE_POWER_QUEST, 4, MauvilleCity_EventScript_ElectricianReminder3
	goto_if_eq VAR_MAUVILLE_POWER_QUEST, 3, MauvilleCity_EventScript_ElectricianReminder2
	goto_if_eq VAR_MAUVILLE_POWER_QUEST, 2, MauvilleCity_EventScript_ElectricianReminder1
	goto_if_eq VAR_MAUVILLE_POWER_QUEST, 1, MauvilleCity_EventScript_ElectricianReminder0
	goto_if_unset FLAG_BADGE03_GET, MauvilleCity_EventScript_ElectricianLocked
	goto MauvilleCity_EventScript_ElectricianOffer
	end

MauvilleCity_EventScript_ElectricianLocked::
	msgbox MauvilleCity_Text_ElectricianLocked, MSGBOX_DEFAULT
	release
	end

MauvilleCity_EventScript_ElectricianOffer::
	msgbox MauvilleCity_Text_ElectricianOffer, MSGBOX_DEFAULT
	msgbox MauvilleCity_Text_ElectricianOffer2, MSGBOX_DEFAULT
	msgbox MauvilleCity_Text_ElectricianOffer3, MSGBOX_DEFAULT
	msgbox MauvilleCity_Text_ElectricianAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, MauvilleCity_EventScript_ElectricianAccept
	goto_if_eq VAR_RESULT, NO, MauvilleCity_EventScript_ElectricianDecline
	end

MauvilleCity_EventScript_ElectricianAccept::
	msgbox MauvilleCity_Text_ElectricianAccepted, MSGBOX_DEFAULT
	setvar VAR_MAUVILLE_POWER_QUEST, 1
	release
	end

MauvilleCity_EventScript_ElectricianDecline::
	msgbox MauvilleCity_Text_ElectricianDecline, MSGBOX_DEFAULT
	release
	end

MauvilleCity_EventScript_ElectricianReminder0::
	msgbox MauvilleCity_Text_ElectricianReminder0, MSGBOX_DEFAULT
	release
	end

MauvilleCity_EventScript_ElectricianReminder1::
	msgbox MauvilleCity_Text_ElectricianReminder1, MSGBOX_DEFAULT
	release
	end

MauvilleCity_EventScript_ElectricianReminder2::
	msgbox MauvilleCity_Text_ElectricianReminder2, MSGBOX_DEFAULT
	release
	end

MauvilleCity_EventScript_ElectricianReminder3::
	msgbox MauvilleCity_Text_ElectricianReminder3, MSGBOX_DEFAULT
	release
	end

MauvilleCity_EventScript_ElectricianSurveyDone::
	msgbox MauvilleCity_Text_ElectricianSurveyDone, MSGBOX_DEFAULT
	msgbox MauvilleCity_Text_ElectricianDoorSend, MSGBOX_DEFAULT
	setvar VAR_MAUVILLE_POWER_QUEST, 6
	release
	end

MauvilleCity_EventScript_ElectricianDoorPending::
	msgbox MauvilleCity_Text_ElectricianDoorPending, MSGBOX_DEFAULT
	release
	end

MauvilleCity_EventScript_ElectricianReport::
	checkitemspace ITEM_UNCOMMON_TOKEN, 2
	goto_if_eq VAR_RESULT, FALSE, MauvilleCity_EventScript_ElectricianNoRoom
	msgbox MauvilleCity_Text_ElectricianReport, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_UNCOMMON_TOKEN, 2
	setvar VAR_MAUVILLE_POWER_QUEST, 8
	release
	end

MauvilleCity_EventScript_ElectricianNoRoom::
	msgbox MauvilleCity_Text_ElectricianNoRoom, MSGBOX_DEFAULT
	release
	end

MauvilleCity_EventScript_ElectricianDone::
	msgbox MauvilleCity_Text_ElectricianDone, MSGBOX_DEFAULT
	release
	end

@ Substation triggers. Each fires whenever the player steps on
@ its tile; the script only acts while the survey is running
@ (var 1-4) and its flag is unset. The no-op path ends without
@ a lock, so walking over a checked box never interrupts play.
@ A race in progress (var 1 or 5) also skips the check: the
@ race route runs west along y = 15 right over box D, and a
@ msgbox mid-race would stop the player while the racer runs on.
MauvilleCity_EventScript_SubstationA::
	goto_if_eq VAR_MAUVILLE_RACE_QUEST, 1, MauvilleCity_EventScript_SubstationDone
	goto_if_eq VAR_MAUVILLE_RACE_QUEST, 5, MauvilleCity_EventScript_SubstationDone
	goto_if_lt VAR_MAUVILLE_POWER_QUEST, 1, MauvilleCity_EventScript_SubstationDone
	goto_if_gt VAR_MAUVILLE_POWER_QUEST, 4, MauvilleCity_EventScript_SubstationDone
	goto_if_set FLAG_MAUVILLE_SUBSTATION_A, MauvilleCity_EventScript_SubstationDone
	lock
	msgbox MauvilleCity_Text_SubstationA, MSGBOX_DEFAULT
	setflag FLAG_MAUVILLE_SUBSTATION_A
	addvar VAR_MAUVILLE_POWER_QUEST, 1
	release
	end

MauvilleCity_EventScript_SubstationB::
	goto_if_eq VAR_MAUVILLE_RACE_QUEST, 1, MauvilleCity_EventScript_SubstationDone
	goto_if_eq VAR_MAUVILLE_RACE_QUEST, 5, MauvilleCity_EventScript_SubstationDone
	goto_if_lt VAR_MAUVILLE_POWER_QUEST, 1, MauvilleCity_EventScript_SubstationDone
	goto_if_gt VAR_MAUVILLE_POWER_QUEST, 4, MauvilleCity_EventScript_SubstationDone
	goto_if_set FLAG_MAUVILLE_SUBSTATION_B, MauvilleCity_EventScript_SubstationDone
	lock
	msgbox MauvilleCity_Text_SubstationB, MSGBOX_DEFAULT
	setflag FLAG_MAUVILLE_SUBSTATION_B
	addvar VAR_MAUVILLE_POWER_QUEST, 1
	release
	end

MauvilleCity_EventScript_SubstationC::
	goto_if_eq VAR_MAUVILLE_RACE_QUEST, 1, MauvilleCity_EventScript_SubstationDone
	goto_if_eq VAR_MAUVILLE_RACE_QUEST, 5, MauvilleCity_EventScript_SubstationDone
	goto_if_lt VAR_MAUVILLE_POWER_QUEST, 1, MauvilleCity_EventScript_SubstationDone
	goto_if_gt VAR_MAUVILLE_POWER_QUEST, 4, MauvilleCity_EventScript_SubstationDone
	goto_if_set FLAG_MAUVILLE_SUBSTATION_C, MauvilleCity_EventScript_SubstationDone
	lock
	msgbox MauvilleCity_Text_SubstationC, MSGBOX_DEFAULT
	setflag FLAG_MAUVILLE_SUBSTATION_C
	addvar VAR_MAUVILLE_POWER_QUEST, 1
	release
	end

MauvilleCity_EventScript_SubstationD::
	goto_if_eq VAR_MAUVILLE_RACE_QUEST, 1, MauvilleCity_EventScript_SubstationDone
	goto_if_eq VAR_MAUVILLE_RACE_QUEST, 5, MauvilleCity_EventScript_SubstationDone
	goto_if_lt VAR_MAUVILLE_POWER_QUEST, 1, MauvilleCity_EventScript_SubstationDone
	goto_if_gt VAR_MAUVILLE_POWER_QUEST, 4, MauvilleCity_EventScript_SubstationDone
	goto_if_set FLAG_MAUVILLE_SUBSTATION_D, MauvilleCity_EventScript_SubstationDone
	lock
	msgbox MauvilleCity_Text_SubstationD, MSGBOX_DEFAULT
	setflag FLAG_MAUVILLE_SUBSTATION_D
	addvar VAR_MAUVILLE_POWER_QUEST, 1
	release
	end

MauvilleCity_EventScript_SubstationDone::
	end

@ Warehouse door (bg event at (19,18), faced from (18,18)).
@ The cable from substation D runs into it. Examinable at any
@ time; the listen cutscene only plays once JUNE has sent the
@ player here (var 6).
MauvilleCity_EventScript_WarehouseDoor::
	goto_if_eq VAR_MAUVILLE_POWER_QUEST, 6, MauvilleCity_EventScript_WarehouseDoorListen
	goto_if_eq VAR_MAUVILLE_POWER_QUEST, 7, MauvilleCity_EventScript_WarehouseDoorHumming
	goto_if_eq VAR_MAUVILLE_POWER_QUEST, 8, MauvilleCity_EventScript_WarehouseDoorHumming
	msgbox MauvilleCity_Text_WarehouseDoor, MSGBOX_SIGN
	end

MauvilleCity_EventScript_WarehouseDoorListen::
	lock
	applymovement LOCALID_PLAYER, Common_Movement_QuestionMark
	waitmovement 0
	msgbox MauvilleCity_Text_WarehouseDoorListen, MSGBOX_DEFAULT
	setvar VAR_MAUVILLE_POWER_QUEST, 7
	release
	end

MauvilleCity_EventScript_WarehouseDoorHumming::
	msgbox MauvilleCity_Text_WarehouseDoorHumming, MSGBOX_SIGN
	end

@ --- Quest 2 text: The Bike Shop Rush ---
MauvilleCity_Text_CyclistOffer:
	.string "AXEL: Hey! You look quick.\n"
	.string "I race anyone, anywhere.\p"
	.string "First one to the south gate\n"
	.string "wins. On foot. No BIKE.$"

MauvilleCity_Text_CyclistOfferAsk:
	.string "AXEL: South gate. First one\n"
	.string "there wins. You in?$"

MauvilleCity_Text_CyclistGo:
	.string "AXEL: On your marks... GO!$"

MauvilleCity_Text_CyclistDecline:
	.string "AXEL: Ha! Knew it. Come back\n"
	.string "when your legs are ready.$"

MauvilleCity_Text_CyclistRacing:
	.string "AXEL: What are you doing? The\n"
	.string "gate's that way. RUN!$"

MauvilleCity_Text_CyclistRace1Won:
	.string "AXEL: ...You beat me. Fair and\n"
	.string "square.\p"
	.string "Here. Two COMMON TOKENS.\n"
	.string "You earned them.$"

MauvilleCity_Text_CyclistRace2Ask:
	.string "AXEL: My rival DASH is at the\n"
	.string "north gate. Race her?$"

MauvilleCity_Text_CyclistRace2Accepted:
	.string "AXEL: She's quick. Quicker than\n"
	.string "me. Good luck.$"

MauvilleCity_Text_CyclistRace2Declined:
	.string "AXEL: Ha! Smart. She's quick,\n"
	.string "that one.$"

MauvilleCity_Text_CyclistNoRoom:
	.string "AXEL: Your Bag is full! Make\n"
	.string "some room first.$"

MauvilleCity_Text_CyclistRace1Lost:
	.string "AXEL: Ha! Told you. I'm the\n"
	.string "fastest in MAUVILLE.\p"
	.string "Want a rematch? Same race.\n"
	.string "Same gate.$"

MauvilleCity_Text_CyclistRematchAsk:
	.string "AXEL: Rematch?$"

MauvilleCity_Text_CyclistRematchDeclined:
	.string "AXEL: Ha! Come back when your\n"
	.string "legs are ready.$"

MauvilleCity_Text_CyclistRace2Pending:
	.string "AXEL: DASH is at the north gate.\n"
	.string "She's quicker than me.$"

MauvilleCity_Text_CyclistRace2Won:
	.string "AXEL: You beat DASH? Then you're\n"
	.string "the fastest in MAUVILLE.\p"
	.string "Here. Two UNCOMMON TOKENS.\n"
	.string "DASH owes you these.$"

MauvilleCity_Text_CyclistRace2Lost:
	.string "AXEL: DASH beat you? Ha! Go and\n"
	.string "ask her for a rematch.$"

MauvilleCity_Text_CyclistDone:
	.string "AXEL: You're quick. I'll give\n"
	.string "you that.$"

MauvilleCity_Text_RaceFinish1Won:
	.string "You reach the south gate first!\n"
	.string "AXEL is still running.$"

MauvilleCity_Text_RaceFinish1Lost:
	.string "AXEL is already at the gate,\n"
	.string "waiting for you.$"

MauvilleCity_Text_RaceFinish2Won:
	.string "You reach the south gate first!\n"
	.string "DASH is still running.$"

MauvilleCity_Text_RaceFinish2Lost:
	.string "DASH is already at the gate,\n"
	.string "waiting for you.$"

MauvilleCity_Text_DashWaiting:
	.string "DASH: I'm DASH. AXEL's rival.\n"
	.string "Beat him first, then we'll talk.$"

MauvilleCity_Text_DashOfferMay:
	.string "DASH: So you're the one who beat\n"
	.string "AXEL. I'm DASH.\p"
	.string "I once raced MAY. She beat me\n"
	.string "by a nose.$"

MauvilleCity_Text_DashOfferBrendan:
	.string "DASH: So you're the one who beat\n"
	.string "AXEL. I'm DASH.\p"
	.string "I once raced BRENDAN. He beat\n"
	.string "me by a nose.$"

MauvilleCity_Text_DashRace:
	.string "DASH: I race from here to the\n"
	.string "south gate.\p"
	.string "First one there wins.$"

MauvilleCity_Text_DashAsk:
	.string "DASH: You in?$"

MauvilleCity_Text_DashGo:
	.string "DASH: On your marks... GO!$"

MauvilleCity_Text_DashDecline:
	.string "DASH: Hmph. Come back when\n"
	.string "you're ready.$"

MauvilleCity_Text_DashRacing:
	.string "DASH: RUN! The gate's that way!$"

MauvilleCity_Text_DashRace2Won:
	.string "DASH: ...You beat me. Fair and\n"
	.string "square.\p"
	.string "Here. Two UNCOMMON TOKENS.\n"
	.string "Spend them well.$"

MauvilleCity_Text_DashNoRoom:
	.string "DASH: Your Bag is full! Make\n"
	.string "some room first.$"

MauvilleCity_Text_DashRace2Lost:
	.string "DASH: Ha! I'm the fastest in\n"
	.string "MAUVILLE. AXEL knows it.\p"
	.string "Rematch? Same race. Same\n"
	.string "gates.$"

MauvilleCity_Text_DashRematchAsk:
	.string "DASH: Rematch?$"

MauvilleCity_Text_DashDone:
	.string "DASH: Fastest in MAUVILLE. Don't\n"
	.string "forget it.$"

@ --- Quest 3 text (giver): The New Machine ---
MauvilleCity_Text_ApprenticeLocked:
	.string "KIP: Sorry. The foreman says\n"
	.string "no one near the works.\p"
	.string "Come back once you've beaten\n"
	.string "WATTSON.$"

MauvilleCity_Text_ApprenticeOffer:
	.string "KIP: I'm KIP, the foreman's\n"
	.string "apprentice.\p"
	.string "They've got me standing out\n"
	.string "here.$"

MauvilleCity_Text_ApprenticeOffer2:
	.string "KIP: Fitters are putting a new\n"
	.string "machine in the GAME CORNER.\p"
	.string "The foreman won't let anyone\n"
	.string "near it.$"

MauvilleCity_Text_ApprenticeOfferAsk:
	.string "KIP: Stand by the ROULETTE and\n"
	.string "listen in. Will you?$"

MauvilleCity_Text_ApprenticeAccepted:
	.string "KIP: Thanks! Stand by the\n"
	.string "ROULETTE tables.\p"
	.string "Keep your head down.$"

MauvilleCity_Text_ApprenticeDecline:
	.string "KIP: Oh. All right. The foreman\n"
	.string "will be glad, I suppose.$"

MauvilleCity_Text_ApprenticeReminder:
	.string "KIP: The ROULETTE tables. Stand\n"
	.string "there.\p"
	.string "Listen to the fitters.$"

MauvilleCity_Text_ApprenticeOverheard:
	.string "KIP: You heard them? Black and\n"
	.string "purple? A buyer?\p"
	.string "That doesn't sound like a GAME\n"
	.string "CORNER order to me.$"

MauvilleCity_Text_ApprenticeWatchThem:
	.string "KIP: They're packing up. Go and\n"
	.string "watch them leave.$"

MauvilleCity_Text_ApprenticeDocketHint:
	.string "KIP: They left something by the\n"
	.string "wall. Go and read it.$"

MauvilleCity_Text_ApprenticeReport:
	.string "KIP: A docket? Signed B.? Who's\n"
	.string "B.?\p"
	.string "Well... thanks. Here's what I\n"
	.string "can pay you.$"

MauvilleCity_Text_ApprenticeNoRoom:
	.string "KIP: Your Bag is full! Make\n"
	.string "some room first.$"

MauvilleCity_Text_ApprenticeDone:
	.string "KIP: The machine comes next week.\n"
	.string "I still don't know who B. is.$"

@ --- Quest 4 text: The Power Drain ---
MauvilleCity_Text_ElectricianLocked:
	.string "JUNE: The lights keep flickering.\n"
	.string "But the GYM comes first.\p"
	.string "Beat WATTSON, then come and\n"
	.string "see me.$"

MauvilleCity_Text_ElectricianOffer:
	.string "JUNE: I'm JUNE. I keep MAUVILLE's\n"
	.string "lights on. Or I try to.\p"
	.string "The lights keep flickering.\n"
	.string "Something's drawing power.$"

MauvilleCity_Text_ElectricianOffer2:
	.string "JUNE: Four junction boxes, set in\n"
	.string "the pavement.\p"
	.string "Check them all. Tell me what\n"
	.string "you find.$"

MauvilleCity_Text_ElectricianOffer3:
	.string "JUNE: One by the GYM. One by the\n"
	.string "BIKE SHOP.\p"
	.string "One by the GAME CORNER. One\n"
	.string "by the south gate.$"

MauvilleCity_Text_ElectricianAsk:
	.string "JUNE: Will you check them?$"

MauvilleCity_Text_ElectricianAccepted:
	.string "JUNE: Thanks. Step on a box and\n"
	.string "have a look. Then come back.$"

MauvilleCity_Text_ElectricianDecline:
	.string "JUNE: All right. The lights will\n"
	.string "just have to flicker.$"

MauvilleCity_Text_ElectricianReminder0:
	.string "JUNE: Four boxes. GYM, BIKE SHOP,\n"
	.string "GAME CORNER, south gate.$"

MauvilleCity_Text_ElectricianReminder1:
	.string "JUNE: One down. Three to go.$"

MauvilleCity_Text_ElectricianReminder2:
	.string "JUNE: Two down. Two to go.$"

MauvilleCity_Text_ElectricianReminder3:
	.string "JUNE: Three down. One to go.$"

MauvilleCity_Text_ElectricianSurveyDone:
	.string "JUNE: All four? Tell me what you\n"
	.string "found.$"

MauvilleCity_Text_ElectricianDoorSend:
	.string "JUNE: A cable? To a locked door?\n"
	.string "And the meter spinning?\p"
	.string "Go and have a look at that\n"
	.string "door. Then come back.$"

MauvilleCity_Text_ElectricianDoorPending:
	.string "JUNE: The locked door. Go and\n"
	.string "have a listen.$"

MauvilleCity_Text_ElectricianReport:
	.string "JUNE: Humming? Behind a locked\n"
	.string "door? That's not right.\p"
	.string "Thanks. Here's your pay. Two\n"
	.string "UNCOMMON TOKENS.$"

MauvilleCity_Text_ElectricianNoRoom:
	.string "JUNE: Your Bag is full! Make\n"
	.string "some room first.$"

MauvilleCity_Text_ElectricianDone:
	.string "JUNE: The lights are steady for\n"
	.string "now. I still don't like it.$"

MauvilleCity_Text_SubstationA:
	.string "Junction box by the GYM.\n"
	.string "Humming fine. Nothing wrong.$"

MauvilleCity_Text_SubstationB:
	.string "Junction box by the BIKE SHOP.\n"
	.string "Warm, but that's normal.$"

MauvilleCity_Text_SubstationC:
	.string "Junction box by the GAME\n"
	.string "CORNER. Flickering. Hmm.$"

MauvilleCity_Text_SubstationD:
	.string "Junction box by the south gate.\n"
	.string "A cable runs from it.\p"
	.string "It runs to a locked metal door.\n"
	.string "The meter is spinning fast.$"

MauvilleCity_Text_WarehouseDoor:
	.string "A plain metal door. Padlocked.\n"
	.string "A cable runs into it.$"

MauvilleCity_Text_WarehouseDoorListen:
	.string "You press your ear to the door.\p"
	.string "A low hum. Like a machine\n"
	.string "warming up.$"

MauvilleCity_Text_WarehouseDoorHumming:
	.string "Still locked. Still humming.$"
