PetalburgCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, PetalburgCity_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, PetalburgCity_OnFrame
	.byte 0

PetalburgCity_OnTransition:
	setflag FLAG_VISITED_PETALBURG_CITY
	@ Reset the quest-marker gate on map entry. VAR_TEMP_3 is the
	@ one-shot gate for the combined quest-marker script below
	@ (same pattern as OldaleTown).
	setvar VAR_TEMP_3, 0
	call_if_eq VAR_PETALBURG_CITY_STATE, 0, PetalburgCity_EventScript_MoveGymBoyToWestEntrance
	call_if_eq VAR_PETALBURG_CITY_STATE, 4, PetalburgCity_EventScript_DisableMapNameAndMusic
	call_if_eq VAR_PETALBURG_GYM_STATE, 8, PetalburgCity_EventScript_SetGymDoorsUnlocked
	end

PetalburgCity_EventScript_MoveGymBoyToWestEntrance::
	setobjectxyperm LOCALID_GYM_BOY, 5, 11
	return

PetalburgCity_EventScript_DisableMapNameAndMusic::
	setflag FLAG_HIDE_MAP_NAME_POPUP
	savebgm MUS_FOLLOW_ME
	return

PetalburgCity_EventScript_SetGymDoorsUnlocked::
	setvar VAR_PETALBURG_GYM_STATE, 7
	return

PetalburgCity_OnFrame:
	map_script_2 VAR_PETALBURG_CITY_STATE, 4, PetalburgCity_EventScript_WalkToWallyHouse
	map_script_2 VAR_TEMP_3, 0, PetalburgCity_EventScript_QuestMarker
	.2byte 0

PetalburgCity_EventScript_WalkToWallyHouse::
	lockall
	setflag FLAG_HIDE_MAP_NAME_POPUP
	applymovement LOCALID_PETALBURG_WALLYS_DAD, PetalburgCity_Movement_WalkToWallyHouseWallysDad
	applymovement LOCALID_PLAYER, PetalburgCity_Movement_WalkToWallyHousePlayer
	waitmovement 0
	setvar VAR_0x8004, 7
	setvar VAR_0x8005, 5
	opendoor VAR_0x8004, VAR_0x8005
	waitdooranim
	applymovement LOCALID_PETALBURG_WALLYS_DAD, PetalburgCity_Movement_WalkInsideHouseWallysDad
	applymovement LOCALID_PLAYER, PetalburgCity_Movement_WalkInsideHousePlayer
	waitmovement 0
	setflag FLAG_HIDE_PETALBURG_CITY_WALLYS_DAD
	hideobjectat LOCALID_PLAYER, MAP_PETALBURG_CITY
	closedoor VAR_0x8004, VAR_0x8005
	waitdooranim
	clearflag FLAG_HIDE_MAP_NAME_POPUP
	fadedefaultbgm
	clearflag FLAG_DONT_TRANSITION_MUSIC
	warp MAP_PETALBURG_CITY_WALLYS_HOUSE, 2, 4
	waitstate
	releaseall
	end

PetalburgCity_EventScript_Boy::
	lock
	faceplayer
	goto_if_set FLAG_TEMP_1, PetalburgCity_EventScript_BoyAgain
	msgbox PetalburgCity_Text_WaterReflection, MSGBOX_DEFAULT
	setflag FLAG_TEMP_1
	closemessage
	applymovement LOCALID_PETALBURG_BOY, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

@ Immersion: second talk in the same visit. Same pond, same
@ boy, shorter line. FLAG_TEMP_1 resets on leaving the map.
PetalburgCity_EventScript_BoyAgain::
	msgbox PetalburgCity_Text_WaterReflectionAgain, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PETALBURG_BOY, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

PetalburgCity_EventScript_WallysMom::
	msgbox PetalburgCity_Text_WhereIsWally, MSGBOX_NPC
	end

PetalburgCity_Movement_WalkToWallyHousePlayer:
	delay_8
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

PetalburgCity_Movement_WalkInsideHousePlayer:
	walk_up
	walk_up
	step_end

PetalburgCity_Movement_WalkToWallyHouseWallysDad:
	delay_8
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

PetalburgCity_Movement_WalkInsideHouseWallysDad:
	walk_up
	set_invisible
	step_end

PetalburgCity_EventScript_GymSign::
	msgbox PetalburgCity_Text_GymSign, MSGBOX_SIGN
	end

PetalburgCity_EventScript_CitySign::
	msgbox PetalburgCity_Text_CitySign, MSGBOX_SIGN
	end

PetalburgCity_EventScript_Gentleman::
	goto_if_set FLAG_DEFEATED_PETALBURG_GYM, PetalburgCity_EventScript_GentlemanPostBadge
	msgbox PetalburgCity_Text_FullPartyExplanation, MSGBOX_NPC
	end

@ Immersion: the town notices when NORMAN loses at home.
PetalburgCity_EventScript_GentlemanPostBadge::
	msgbox PetalburgCity_Text_GentlemanPostBadge, MSGBOX_NPC
	end

PetalburgCity_EventScript_WallyHouseSign::
	msgbox PetalburgCity_Text_WallyHouseSign, MSGBOX_SIGN
	end

@ Immersion: readable lore object on the GYM wall (bg sign at
@ 16,8). Gym-family identity first, then a pinned note that
@ plants the buyer thread. Optional, never quest-gated.
PetalburgCity_EventScript_GymNoticeBoard::
	msgbox PetalburgCity_Text_GymNoticeBoard, MSGBOX_SIGN
	end

PetalburgCity_EventScript_ShowGymToPlayer0::
	lockall
	setvar VAR_0x8008, 0
	goto PetalburgCity_EventScript_ShowGymToPlayer
	end

PetalburgCity_EventScript_ShowGymToPlayer1::
	lockall
	setvar VAR_0x8008, 1
	goto PetalburgCity_EventScript_ShowGymToPlayer
	end

PetalburgCity_EventScript_ShowGymToPlayer2::
	lockall
	setvar VAR_0x8008, 2
	goto PetalburgCity_EventScript_ShowGymToPlayer
	end

PetalburgCity_EventScript_ShowGymToPlayer3::
	lockall
	setvar VAR_0x8008, 3
	goto PetalburgCity_EventScript_ShowGymToPlayer
	end

PetalburgCity_EventScript_ShowGymToPlayer::
	applymovement LOCALID_GYM_BOY, Common_Movement_FacePlayer
	waitmovement 0
	playbgm MUS_FOLLOW_ME, FALSE
	playse SE_PIN
	applymovement LOCALID_GYM_BOY, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_GYM_BOY, Common_Movement_Delay48
	waitmovement 0
	call_if_eq VAR_0x8008, 0, PetalburgCity_EventScript_BoyApproachPlayer0
	call_if_eq VAR_0x8008, 1, PetalburgCity_EventScript_BoyApproachPlayer1
	call_if_eq VAR_0x8008, 2, PetalburgCity_EventScript_BoyApproachPlayer2
	call_if_eq VAR_0x8008, 3, PetalburgCity_EventScript_BoyApproachPlayer3
	msgbox PetalburgCity_Text_AreYouRookieTrainer, MSGBOX_DEFAULT
	closemessage
	call_if_eq VAR_0x8008, 0, PetalburgCity_EventScript_LeadPlayerToGym0
	call_if_eq VAR_0x8008, 1, PetalburgCity_EventScript_LeadPlayerToGym1
	call_if_eq VAR_0x8008, 2, PetalburgCity_EventScript_LeadPlayerToGym2
	call_if_eq VAR_0x8008, 3, PetalburgCity_EventScript_LeadPlayerToGym3
	msgbox PetalburgCity_Text_ThisIsPetalburgGym, MSGBOX_DEFAULT
	applymovement LOCALID_GYM_BOY, Common_Movement_WalkInPlaceFasterRight
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox PetalburgCity_Text_ThisIsGymSign, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_GYM_BOY, PetalburgCity_Movement_BoyWalkAway
	waitmovement 0
	@ Egg Drop hack: mark the escort done so it doesn't re-fire on
	@ every crossing (the var was never set to 1 anywhere).
	setvar VAR_PETALBURG_CITY_STATE, 1
	fadedefaultbgm
	releaseall
	end

PetalburgCity_EventScript_BoyApproachPlayer0::
	applymovement LOCALID_GYM_BOY, PetalburgCity_Movement_BoyApproachPlayer0
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	return

PetalburgCity_EventScript_BoyApproachPlayer1::
	applymovement LOCALID_GYM_BOY, PetalburgCity_Movement_BoyApproachPlayer1
	waitmovement 0
	return

PetalburgCity_EventScript_BoyApproachPlayer2::
	applymovement LOCALID_GYM_BOY, PetalburgCity_Movement_BoyApproachPlayer2
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	return

PetalburgCity_EventScript_BoyApproachPlayer3::
	applymovement LOCALID_GYM_BOY, PetalburgCity_Movement_BoyApproachPlayer3
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	return

PetalburgCity_EventScript_LeadPlayerToGym0::
	applymovement LOCALID_GYM_BOY, PetalburgCity_Movement_BoyWalkToGym0
	applymovement LOCALID_PLAYER, PetalburgCity_Movement_PlayerWalkToGym0
	waitmovement 0
	return

PetalburgCity_EventScript_LeadPlayerToGym1::
	applymovement LOCALID_GYM_BOY, PetalburgCity_Movement_BoyWalkToGym1
	applymovement LOCALID_PLAYER, PetalburgCity_Movement_PlayerWalkToGym1
	waitmovement 0
	return

PetalburgCity_EventScript_LeadPlayerToGym2::
	applymovement LOCALID_GYM_BOY, PetalburgCity_Movement_BoyWalkToGym2
	applymovement LOCALID_PLAYER, PetalburgCity_Movement_PlayerWalkToGym2
	waitmovement 0
	return

PetalburgCity_EventScript_LeadPlayerToGym3::
	applymovement LOCALID_GYM_BOY, PetalburgCity_Movement_BoyWalkToGym3
	applymovement LOCALID_PLAYER, PetalburgCity_Movement_PlayerWalkToGym3
	waitmovement 0
	return

@ Unused
PetalburgCity_Movement_Delay48::
	delay_16
	delay_16
	delay_16
	step_end

PetalburgCity_Movement_BoyApproachPlayer0:
	walk_right
	walk_right
	walk_right
	walk_in_place_faster_up
	step_end

PetalburgCity_Movement_BoyApproachPlayer1:
	walk_right
	walk_right
	step_end

PetalburgCity_Movement_BoyApproachPlayer2:
	walk_right
	walk_right
	walk_right
	walk_in_place_faster_down
	step_end

PetalburgCity_Movement_BoyApproachPlayer3:
	walk_down
	walk_right
	walk_right
	walk_right
	walk_in_place_faster_down
	step_end

PetalburgCity_Movement_BoyWalkToGym0:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_up
	walk_right
	walk_in_place_faster_up
	step_end

PetalburgCity_Movement_BoyWalkToGym1:
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_up
	walk_up
	walk_right
	walk_in_place_faster_up
	step_end

PetalburgCity_Movement_BoyWalkToGym2:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_up
	walk_right
	walk_in_place_faster_up
	step_end

PetalburgCity_Movement_BoyWalkToGym3:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_up
	walk_up
	walk_right
	walk_in_place_faster_up
	step_end

PetalburgCity_Movement_BoyWalkAway:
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
	walk_left
	walk_left
	step_end

PetalburgCity_Movement_PlayerWalkToGym0:
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_up
	step_end

PetalburgCity_Movement_PlayerWalkToGym1:
	delay_16
	delay_16
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_up
	walk_up
	step_end

PetalburgCity_Movement_PlayerWalkToGym2:
	walk_up
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_up
	step_end

PetalburgCity_Movement_PlayerWalkToGym3:
	walk_up
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_up
	walk_up
	step_end

PetalburgCity_EventScript_Scott0::
	lockall
	addobject LOCALID_PETALBURG_SCOTT
	setvar VAR_0x8008, 0
	setobjectxy LOCALID_PETALBURG_SCOTT, 13, 10
	goto PetalburgCity_EventScript_Scott
	end

PetalburgCity_EventScript_Scott1::
	lockall
	addobject LOCALID_PETALBURG_SCOTT
	setvar VAR_0x8008, 1
	setobjectxy LOCALID_PETALBURG_SCOTT, 13, 11
	goto PetalburgCity_EventScript_Scott
	end

PetalburgCity_EventScript_Scott2::
	lockall
	addobject LOCALID_PETALBURG_SCOTT
	setvar VAR_0x8008, 2
	setobjectxy LOCALID_PETALBURG_SCOTT, 13, 12
	goto PetalburgCity_EventScript_Scott
	end

PetalburgCity_EventScript_Scott3::
	lockall
	addobject LOCALID_PETALBURG_SCOTT
	setvar VAR_0x8008, 3
	setobjectxy LOCALID_PETALBURG_SCOTT, 13, 13
	goto PetalburgCity_EventScript_Scott
	end

PetalburgCity_EventScript_Scott::
	applymovement LOCALID_PETALBURG_SCOTT, PetalburgCity_Movement_ScottStartWalkLeft
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_PETALBURG_SCOTT, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_PETALBURG_SCOTT, Common_Movement_Delay48
	waitmovement 0
	applymovement LOCALID_PETALBURG_SCOTT, PetalburgCity_Movement_ScottApproachPlayer
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	setvar VAR_SCOTT_STATE, 1
	msgbox PetalburgCity_Text_AreYouATrainer, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PETALBURG_SCOTT, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	delay 30
	msgbox PetalburgCity_Text_ImLookingForTalentedTrainers, MSGBOX_DEFAULT
	closemessage
	call_if_eq VAR_0x8008, 0, PetalburgCity_EventScript_ScottExit0
	call_if_eq VAR_0x8008, 1, PetalburgCity_EventScript_ScottExit1
	call_if_eq VAR_0x8008, 2, PetalburgCity_EventScript_ScottExit2
	call_if_eq VAR_0x8008, 3, PetalburgCity_EventScript_ScottExit3
	setvar VAR_SCOTT_PETALBURG_ENCOUNTER, 1
	removeobject LOCALID_PETALBURG_SCOTT
	releaseall
	end

PetalburgCity_EventScript_ScottExit0::
	applymovement LOCALID_PLAYER, PetalburgCity_Movement_PlayerWatchScottExit0
	applymovement LOCALID_PETALBURG_SCOTT, PetalburgCity_Movement_ScottExit0
	waitmovement 0
	return

PetalburgCity_EventScript_ScottExit1::
	applymovement LOCALID_PLAYER, PetalburgCity_Movement_PlayerWatchScottExit1
	applymovement LOCALID_PETALBURG_SCOTT, PetalburgCity_Movement_ScottExit1
	waitmovement 0
	return

PetalburgCity_EventScript_ScottExit2::
	applymovement LOCALID_PLAYER, PetalburgCity_Movement_PlayerWatchScottExit2
	applymovement LOCALID_PETALBURG_SCOTT, PetalburgCity_Movement_ScottExit2
	waitmovement 0
	return

PetalburgCity_EventScript_ScottExit3::
	applymovement LOCALID_PLAYER, PetalburgCity_Movement_PlayerWatchScottExit3
	applymovement LOCALID_PETALBURG_SCOTT, PetalburgCity_Movement_ScottExit3
	waitmovement 0
	return

PetalburgCity_Movement_ScottStartWalkLeft:
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

PetalburgCity_Movement_ScottApproachPlayer:
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

PetalburgCity_Movement_ScottExit0:
	walk_down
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
	walk_left
	walk_left
	step_end

PetalburgCity_Movement_PlayerWatchScottExit0:
	delay_16
	walk_in_place_faster_down
	delay_16
	delay_16
	delay_8
	walk_in_place_faster_left
	step_end

PetalburgCity_Movement_ScottExit1:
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
	walk_left
	walk_left
	step_end

PetalburgCity_Movement_PlayerWatchScottExit1:
	delay_16
	walk_in_place_faster_down
	delay_16
	delay_8
	walk_in_place_faster_left
	step_end

PetalburgCity_Movement_ScottExit2:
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
	walk_left
	walk_left
	step_end

PetalburgCity_Movement_PlayerWatchScottExit2:
	delay_16
	walk_in_place_faster_down
	delay_16
	delay_8
	walk_in_place_faster_left
	step_end

PetalburgCity_Movement_ScottExit3:
	walk_up
	walk_left
	walk_left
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

PetalburgCity_Movement_PlayerWatchScottExit3:
	delay_16
	walk_in_place_faster_up
	delay_16
	delay_8
	walk_in_place_faster_left
	step_end

PetalburgCity_EventScript_GymBoy::
	goto_if_set FLAG_DEFEATED_PETALBURG_GYM, PetalburgCity_EventScript_GymBoyPostBadge
	msgbox PetalburgCity_Text_AreYouRookieTrainer, MSGBOX_NPC
	end

@ Immersion: the escort boy stops treating the player as a
@ rookie once they have beaten his dad's GYM.
PetalburgCity_EventScript_GymBoyPostBadge::
	msgbox PetalburgCity_Text_GymBoyPostBadge, MSGBOX_NPC
	end

@ The Oldale gossip girl, met again in PETALBURG CITY — she has
@ travelled on and has a NEW May rumour. Same hearsay style as her
@ Oldale line; nobody suspects May, she's PROF. BIRCH's kid.
@ Immersion: after the lab break-in she has a new rumour about
@ it, still wrong in the details, still trusting BIRCH's kid.
PetalburgCity_EventScript_GossipGirl::
	goto_if_set FLAG_MAY_BREAKIN_DONE, PetalburgCity_EventScript_GossipGirlBreakin
	checkplayergender
	call_if_eq VAR_RESULT, MALE, PetalburgCity_EventScript_GossipGirlMay
	call_if_eq VAR_RESULT, FEMALE, PetalburgCity_EventScript_GossipGirlBrendan
	end

PetalburgCity_EventScript_GossipGirlBreakin::
	checkplayergender
	call_if_eq VAR_RESULT, MALE, PetalburgCity_EventScript_GossipGirlBreakinMay
	call_if_eq VAR_RESULT, FEMALE, PetalburgCity_EventScript_GossipGirlBreakinBrendan
	end

PetalburgCity_EventScript_GossipGirlBreakinMay::
	msgbox PetalburgCity_Text_MayGossipBreakin, MSGBOX_NPC
	return

PetalburgCity_EventScript_GossipGirlBreakinBrendan::
	msgbox PetalburgCity_Text_BrendanGossipBreakin, MSGBOX_NPC
	return

PetalburgCity_EventScript_GossipGirlMay::
	msgbox PetalburgCity_Text_MayGossip2, MSGBOX_NPC
	return

PetalburgCity_EventScript_GossipGirlBrendan::
	msgbox PetalburgCity_Text_BrendanGossip2, MSGBOX_NPC
	return

PetalburgCity_Text_WhereIsWally:
	.string "Where has our WALLY gone?\p"
	.string "We have to leave for VERDANTURF TOWN\n"
	.string "very soon…$"

PetalburgCity_Text_MayGossip2:
	.string "My cousin said May was here\n"
	.string "in PETALBURG last week!\p"
	.string "She bought the DRAGONITE EGG\n"
	.string "in the shop, he reckons.\p"
	.string "Still, she's PROF. BIRCH's kid,\n"
	.string "so it's for research, right?$"

PetalburgCity_Text_BrendanGossip2:
	.string "My cousin said Brendan was here\n"
	.string "in PETALBURG last week!\p"
	.string "He bought the DRAGONITE EGG\n"
	.string "in the shop, he reckons.\p"
	.string "Still, he's PROF. BIRCH's kid,\n"
	.string "so it's for research, right?$"

PetalburgCity_Text_AreYouRookieTrainer:
	.string "Hiya! Are you maybe…\n"
	.string "A rookie TRAINER?\p"
	.string "Do you know what POKéMON TRAINERS\n"
	.string "do when they reach a new town?\p"
	.string "They first check what kind of GYM\n"
	.string "is in the town.$"

PetalburgCity_Text_ThisIsPetalburgGym:
	.string "See? This is PETALBURG CITY's GYM.$"

PetalburgCity_Text_ThisIsGymSign:
	.string "This is the GYM's sign. Look for it\n"
	.string "whenever you're looking for a GYM.$"

PetalburgCity_Text_WaterReflection:
	.string "My face is reflected in the water.\p"
	.string "It's a shining grin full of hope…\p"
	.string "Or it could be a look of somber silence\n"
	.string "struggling with fear…\p"
	.string "What do you see reflected in your face?$"

PetalburgCity_Text_WaterReflectionAgain:
	.string "Still here, staring at\n"
	.string "the water.\p"
	.string "Some days the pond shows\n"
	.string "a TRAINER. Some days, just me.$"

PetalburgCity_Text_GymBoyPostBadge:
	.string "You beat my dad's GYM?!\p"
	.string "When I grow up, I'm going\n"
	.string "to be a GYM LEADER too!$"

PetalburgCity_Text_GentlemanPostBadge:
	.string "You beat NORMAN, did you?\p"
	.string "This town raised that man.\n"
	.string "He trained here every dawn.$"

PetalburgCity_Text_MayGossipBreakin:
	.string "Did you hear? Someone broke\n"
	.string "into PROF. BIRCH's lab!\p"
	.string "My cousin swears he saw May\n"
	.string "near LITTLEROOT that night.\p"
	.string "But she's BIRCH's kid, so she\n"
	.string "was just helping, right?$"

PetalburgCity_Text_BrendanGossipBreakin:
	.string "Did you hear? Someone broke\n"
	.string "into PROF. BIRCH's lab!\p"
	.string "My cousin swears he saw Brendan\n"
	.string "near LITTLEROOT that night.\p"
	.string "But he's BIRCH's kid, so he\n"
	.string "was just helping, right?$"

PetalburgCity_Text_GymNoticeBoard:
	.string "GYM NOTICE BOARD\p"
	.string "NORMAN trains here dawn to dusk.\p"
	.string "Beat four GYMS, then face him.\p"
	.string "Pinned note: “Buying rare EGGS.\n"
	.string "Top price paid. Ask at the MART.”$"

PetalburgCity_Text_FullPartyExplanation:
	.string "Let's say you have six POKéMON.\n"
	.string "If you hatch another one…\p"
	.string "It is sent to a STORAGE BOX\n"
	.string "over a PC connection.$"

PetalburgCity_Text_GymSign:
	.string "PETALBURG CITY POKéMON GYM\n"
	.string "LEADER: NORMAN\p"
	.string "“A man in pursuit of power!”$"

PetalburgCity_Text_CitySign:
	.string "PETALBURG CITY\n"
	.string "“Where people mingle with nature.”$"

PetalburgCity_Text_WallyHouseSign:
	.string "WALLY'S HOUSE$"

PetalburgCity_Text_AreYouATrainer:
	.string "Excuse me! Are you a\n"
	.string "POKéMON TRAINER?$"

PetalburgCity_Text_ImLookingForTalentedTrainers:
	.string "I'm looking for talented TRAINERS.\n"
	.string "Find me once you've got BADGES!$"

@ ===========================================================================
@ PETALBURG MAIN STORY QUESTS (4)
@
@ State vars (coordinator: define in vars.h - next free after 0x4123,
@ verified 5 Dec 2026: VARS_END is 0x411A, Rustboro 0x411B-0x411E,
@ Dewford 0x4120-0x4123 are taken):
@   VAR_PETALBURG_ESCORT_QUEST   - Quest 1, The Gym Kid
@   VAR_PETALBURG_FISHING_QUEST  - Quest 2, The Fisherman's Catch
@   VAR_PETALBURG_SCHOOL_QUEST   - Quest 3, The School Visit
@   VAR_PETALBURG_WOODS_QUEST    - Quest 4, The Woods Path (scripts in
@                                  PetalburgWoods/scripts.inc)
@
@ NPCs (coordinator: add these defines to map_event_ids.h - Petalburg
@ objects are numbered 1-based by map.json order; the immersion build
@ appended a REVIVE ball as object 11, so the five appended quest
@ objects are 12-16):
@   LOCALID_PETALBURG_ESCORT_KID    12 - Little boy at (13,11), south
@     of the GYM. Always present until the quest is done (hidden
@     afterwards by FLAG_HIDE_PETALBURG_ESCORT_KID, set in the
@     hand-in). His saved position moves with setobjectxyperm:
@     (16,13) while escorting, (19,15) at the CENTER door.
@   LOCALID_PETALBURG_FISHERMAN     13 - PETE, fisherman at (7,20),
@     facing the small pond. Always present.
@   LOCALID_PETALBURG_FISHERMAN_GUS 14 - GUS, rival angler at (10,22),
@     facing the big pond. Always present.
@   LOCALID_PETALBURG_SCHOOL_TEACHER 15 - MRS. HALE, teacher at
@     (13,20), facing south. Always present.
@   LOCALID_PETALBURG_SCHOOL_KID    16 - MILO, school kid at (14,20),
@     facing the teacher. Always present.
@ (Coordinator: add FLAG_HIDE_PETALBURG_ESCORT_KID to flags.h,
@ replacing a FLAG_UNUSED_* - verified unused by grep. It must NOT
@ be set at New Game: it is only set in the escort hand-in.)
@
@ Marker: one OnFrame script for all FIVE quest NPCs (Oldale pattern).
@ One-shot per map entry (VAR_TEMP_3 gate, reset in OnTransition
@ above). Each section addobjects its own NPC right before the
@ bubble, so the spawn-rect rule holds and the escort kid is never
@ force-spawned after his hide flag is set (his section only runs
@ while the quest is unoffered).
@   Escort kid: "!" while unoffered (var 0).
@   Fisherman: "!" while unoffered (var 0), "?" when the GUS beat
@     is done and the quest is ready to hand in (var 3).
@   GUS: "?" when the GOLDEEN is caught and he is the next step
@     (fishing var 2).
@   Teacher: "!" while unoffered AND FLAG_BADGE05_GET is set,
@     "?" when the demo is won and the quest is ready to hand in
@     (var 3). Nothing before the NORMAN badge.
@   MILO: "?" when the showcase is done and he is the next step
@     (school var 2).
@ Each NPC's section falls through to the next, so several bubbles
@ can show on the same entry.
@ ===========================================================================

PetalburgCity_EventScript_QuestMarker::
	setvar VAR_TEMP_3, 1
	goto_if_eq VAR_PETALBURG_ESCORT_QUEST, 0, PetalburgCity_EventScript_QuestMarkerEscortExclaim
	goto PetalburgCity_EventScript_QuestMarkerFisherman

PetalburgCity_EventScript_QuestMarkerEscortExclaim::
	addobject LOCALID_PETALBURG_ESCORT_KID
	applymovement LOCALID_PETALBURG_ESCORT_KID, Common_Movement_ExclamationMark
	goto PetalburgCity_EventScript_QuestMarkerFisherman

PetalburgCity_EventScript_QuestMarkerFisherman::
	goto_if_eq VAR_PETALBURG_FISHING_QUEST, 0, PetalburgCity_EventScript_QuestMarkerFishermanExclaim
	goto_if_eq VAR_PETALBURG_FISHING_QUEST, 3, PetalburgCity_EventScript_QuestMarkerFishermanQuestion
	goto PetalburgCity_EventScript_QuestMarkerGus

PetalburgCity_EventScript_QuestMarkerFishermanExclaim::
	addobject LOCALID_PETALBURG_FISHERMAN
	applymovement LOCALID_PETALBURG_FISHERMAN, Common_Movement_ExclamationMark
	goto PetalburgCity_EventScript_QuestMarkerGus

PetalburgCity_EventScript_QuestMarkerFishermanQuestion::
	addobject LOCALID_PETALBURG_FISHERMAN
	applymovement LOCALID_PETALBURG_FISHERMAN, Common_Movement_QuestionMark
	goto PetalburgCity_EventScript_QuestMarkerGus

PetalburgCity_EventScript_QuestMarkerGus::
	goto_if_eq VAR_PETALBURG_FISHING_QUEST, 2, PetalburgCity_EventScript_QuestMarkerGusQuestion
	goto PetalburgCity_EventScript_QuestMarkerTeacher

PetalburgCity_EventScript_QuestMarkerGusQuestion::
	addobject LOCALID_PETALBURG_FISHERMAN_GUS
	applymovement LOCALID_PETALBURG_FISHERMAN_GUS, Common_Movement_QuestionMark
	goto PetalburgCity_EventScript_QuestMarkerTeacher

PetalburgCity_EventScript_QuestMarkerTeacher::
	goto_if_eq VAR_PETALBURG_SCHOOL_QUEST, 3, PetalburgCity_EventScript_QuestMarkerTeacherQuestion
	goto_if_eq VAR_PETALBURG_SCHOOL_QUEST, 0, PetalburgCity_EventScript_QuestMarkerTeacherCheckBadge
	goto PetalburgCity_EventScript_QuestMarkerMilo

PetalburgCity_EventScript_QuestMarkerTeacherCheckBadge::
	goto_if_unset FLAG_BADGE05_GET, PetalburgCity_EventScript_QuestMarkerMilo
	addobject LOCALID_PETALBURG_SCHOOL_TEACHER
	applymovement LOCALID_PETALBURG_SCHOOL_TEACHER, Common_Movement_ExclamationMark
	goto PetalburgCity_EventScript_QuestMarkerMilo

PetalburgCity_EventScript_QuestMarkerTeacherQuestion::
	addobject LOCALID_PETALBURG_SCHOOL_TEACHER
	applymovement LOCALID_PETALBURG_SCHOOL_TEACHER, Common_Movement_QuestionMark
	goto PetalburgCity_EventScript_QuestMarkerMilo

PetalburgCity_EventScript_QuestMarkerMilo::
	goto_if_eq VAR_PETALBURG_SCHOOL_QUEST, 2, PetalburgCity_EventScript_QuestMarkerMiloQuestion
	goto PetalburgCity_EventScript_QuestMarkerEnd

PetalburgCity_EventScript_QuestMarkerMiloQuestion::
	addobject LOCALID_PETALBURG_SCHOOL_KID
	applymovement LOCALID_PETALBURG_SCHOOL_KID, Common_Movement_QuestionMark
	goto PetalburgCity_EventScript_QuestMarkerEnd

PetalburgCity_EventScript_QuestMarkerEnd::
	end

@ ===========================================================================
@ QUEST 1 - THE GYM KID (OPEN, escort)
@ Giver: TIMMY, a little boy outside the GYM (13,11).
@ Hook: he is scared to walk to the POKéMON CENTER alone.
@ Beats: (1) he tests you first - battle him to prove you are strong
@ enough to protect him; (2) escort him across town - he walks to a
@ waypoint (16,13) on accept, then to the CENTER door (19,15) when
@ you cross a midway trigger; (3) hand in at the CENTER door, and he
@ walks inside. Eclipse: none.
@ States: 0 not offered, 1 escorting (kid at (16,13)), 2 arrived at
@ the CENTER door (kid at (19,15)), 3 done.
@ Reward: 3 COMMON TOKENS.
@ The kid's battle is player-initiated (talk -> battle), so a plain
@ trainerbattle_single is correct here.
@ ===========================================================================

PetalburgCity_EventScript_EscortKid::
	lock
	faceplayer
	goto_if_eq VAR_PETALBURG_ESCORT_QUEST, 3, PetalburgCity_EventScript_EscortKidDone
	goto_if_eq VAR_PETALBURG_ESCORT_QUEST, 2, PetalburgCity_EventScript_EscortKidHandIn
	goto_if_eq VAR_PETALBURG_ESCORT_QUEST, 1, PetalburgCity_EventScript_EscortKidWaiting
	msgbox PetalburgCity_Text_EscortKidOffer, MSGBOX_DEFAULT
	closemessage
	msgbox PetalburgCity_Text_EscortKidOfferAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, PetalburgCity_EventScript_EscortKidDecline
	msgbox PetalburgCity_Text_EscortKidBattleFirst, MSGBOX_DEFAULT
	closemessage
	trainerbattle_single TRAINER_PETALBURG_KID, PetalburgCity_Text_EscortKidBattleIntro, PetalburgCity_Text_EscortKidBattleDefeat
	msgbox PetalburgCity_Text_EscortKidAccepted, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PETALBURG_ESCORT_KID, PetalburgCity_Movement_EscortKidToWaypoint
	waitmovement 0
	setobjectxyperm LOCALID_PETALBURG_ESCORT_KID, 16, 13
	setvar VAR_PETALBURG_ESCORT_QUEST, 1
	release
	end

PetalburgCity_EventScript_EscortKidDecline::
	msgbox PetalburgCity_Text_EscortKidDecline, MSGBOX_DEFAULT
	release
	end

PetalburgCity_EventScript_EscortKidWaiting::
	msgbox PetalburgCity_Text_EscortKidWaiting, MSGBOX_DEFAULT
	release
	end

PetalburgCity_EventScript_EscortKidDone::
	msgbox PetalburgCity_Text_EscortKidDone, MSGBOX_DEFAULT
	release
	end

@ Midway trigger: the kid catches up and points out the CENTER.
@ Fires on (17,15) and (20,15) while the quest is active. The kid
@ walks from the waypoint (16,13) to the CENTER door (19,15) and
@ the quest advances to 2. If the player never crosses a trigger,
@ the hand-in still works: the kid's var-1 line sends the player
@ back across town, and the trigger fires on the way.
PetalburgCity_EventScript_EscortKidMidway::
	lockall
	addobject LOCALID_PETALBURG_ESCORT_KID
	applymovement LOCALID_PETALBURG_ESCORT_KID, PetalburgCity_Movement_EscortKidToPlayer
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_PETALBURG_ESCORT_KID, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_PETALBURG_ESCORT_KID, Common_Movement_Delay48
	waitmovement 0
	msgbox PetalburgCity_Text_EscortKidMidway, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PETALBURG_ESCORT_KID, PetalburgCity_Movement_EscortKidToCenterDoor
	waitmovement 0
	setobjectxyperm LOCALID_PETALBURG_ESCORT_KID, 19, 15
	setvar VAR_PETALBURG_ESCORT_QUEST, 2
	releaseall
	end

PetalburgCity_EventScript_EscortKidHandIn::
	msgbox PetalburgCity_Text_EscortKidHandIn, MSGBOX_DEFAULT
	closemessage
	checkitemspace ITEM_COMMON_TOKEN, 3
	goto_if_eq VAR_RESULT, FALSE, PetalburgCity_EventScript_EscortKidNoRoom
	msgbox PetalburgCity_Text_EscortKidReward, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_COMMON_TOKEN, 3
	applymovement LOCALID_PETALBURG_ESCORT_KID, PetalburgCity_Movement_EscortKidIntoCenter
	waitmovement 0
	removeobject LOCALID_PETALBURG_ESCORT_KID
	setflag FLAG_HIDE_PETALBURG_ESCORT_KID
	setvar VAR_PETALBURG_ESCORT_QUEST, 3
	release
	end

PetalburgCity_EventScript_EscortKidNoRoom::
	msgbox PetalburgCity_Text_EscortKidNoRoom, MSGBOX_DEFAULT
	release
	end

PetalburgCity_Movement_EscortKidToWaypoint:
	walk_right
	walk_right
	walk_right
	walk_down
	walk_down
	step_end

PetalburgCity_Movement_EscortKidToPlayer:
	walk_right
	walk_down
	step_end

PetalburgCity_Movement_EscortKidToCenterDoor:
	walk_right
	walk_right
	walk_down
	step_end

PetalburgCity_Movement_EscortKidIntoCenter:
	walk_right
	walk_down
	step_end

PetalburgCity_Text_EscortKidOffer:
	.string "I'm TIMMY. I have to walk\n"
	.string "to the POKéMON CENTER.\p"
	.string "But I'm scared to go alone.\n"
	.string "Walk with me, please?$"

PetalburgCity_Text_EscortKidOfferAsk:
	.string "Will you walk me there?$"

PetalburgCity_Text_EscortKidDecline:
	.string "Oh… Okay. I'll wait here.\n"
	.string "Maybe someone else will come.$"

PetalburgCity_Text_EscortKidBattleFirst:
	.string "Battle me first! If you're\n"
	.string "strong, I'll feel safe!$"

PetalburgCity_Text_EscortKidBattleIntro:
	.string "Here I go!\n"
	.string "I'll show you I'm brave!$"

PetalburgCity_Text_EscortKidBattleDefeat:
	.string "You're really strong…\n"
	.string "Okay. I feel safe now.$"

PetalburgCity_Text_EscortKidAccepted:
	.string "You're strong! Okay, I'll walk\n"
	.string "with you. Right behind you!$"

PetalburgCity_Text_EscortKidWaiting:
	.string "I'm right behind you!\n"
	.string "Well… beside you. Let's go!$"

PetalburgCity_Text_EscortKidMidway:
	.string "Look! There's the CENTER!\n"
	.string "We're almost there!\p"
	.string "I wasn't scared at all.\n"
	.string "Well… only a little.$"

PetalburgCity_Text_EscortKidHandIn:
	.string "Mom says I have to thank you\n"
	.string "properly. So… thank you!$"

PetalburgCity_Text_EscortKidReward:
	.string "I saved these for a hero.\n"
	.string "They're yours now!$"

PetalburgCity_Text_EscortKidNoRoom:
	.string "Your bag's full! Hold on,\n"
	.string "I'll keep them for now.$"

PetalburgCity_Text_EscortKidDone:
	.string "I walk to the CENTER by\n"
	.string "myself now. I'm brave!$"

@ ===========================================================================
@ QUEST 2 - THE FISHERMAN'S CATCH (OPEN, fishing contest)
@ Giver: PETE, a fisherman on the pond bank (7,20).
@ Hook: he bets you can't reel in the big GOLDEEN he has been
@ chasing all week.
@ Beats: (1) the cast - he lends you his lucky rod, the GOLDEEN
@ bites his line, and you reel it in as a scripted wild battle
@ (setwildbattle + dowildbattle, the Regi-tomb pattern - no rod
@ item is needed, the rod is his, in-fiction); (2) his rival
@ angler GUS (10,22) says it was luck, and you settle it with a
@ trainer battle. Eclipse: none.
@ States: 0 not offered, 1 active (GOLDEEN not yet caught),
@ 2 GOLDEEN caught (GUS is the next step), 3 GUS beaten (ready to
@ hand in), 4 done.
@ Reward: 2 UNCOMMON TOKENS.
@ The GOLDEEN is Lv 10 (the pond's Old Rod GOLDEEN are Lv 5-10).
@ Both battles are player-initiated (talk -> battle), so plain
@ trainerbattle_single is correct for GUS. Losing the wild battle
@ white-outs as normal; the quest stays active and the cast can
@ be retried.
@ ===========================================================================

PetalburgCity_EventScript_Fisherman::
	lock
	faceplayer
	goto_if_eq VAR_PETALBURG_FISHING_QUEST, 4, PetalburgCity_EventScript_FishermanDone
	goto_if_eq VAR_PETALBURG_FISHING_QUEST, 3, PetalburgCity_EventScript_FishermanHandIn
	goto_if_eq VAR_PETALBURG_FISHING_QUEST, 2, PetalburgCity_EventScript_FishermanToGus
	goto_if_eq VAR_PETALBURG_FISHING_QUEST, 1, PetalburgCity_EventScript_FishermanRetry
	msgbox PetalburgCity_Text_FishermanOffer, MSGBOX_DEFAULT
	closemessage
	msgbox PetalburgCity_Text_FishermanOfferAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, PetalburgCity_EventScript_FishermanDecline
	setvar VAR_PETALBURG_FISHING_QUEST, 1
	call PetalburgCity_EventScript_FishermanCast
	release
	end

PetalburgCity_EventScript_FishermanDecline::
	msgbox PetalburgCity_Text_FishermanDecline, MSGBOX_DEFAULT
	release
	end

PetalburgCity_EventScript_FishermanRetry::
	msgbox PetalburgCity_Text_FishermanRetry, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, PetalburgCity_EventScript_FishermanDecline
	call PetalburgCity_EventScript_FishermanCast
	release
	end

@ The cast: PETE faces the water, the line bites ("!"), and the
@ GOLDEEN battle starts. On a win the quest advances to 2.
PetalburgCity_EventScript_FishermanCast::
	msgbox PetalburgCity_Text_FishermanCast, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PETALBURG_FISHERMAN, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	delay 40
	playse SE_PIN
	applymovement LOCALID_PETALBURG_FISHERMAN, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_PETALBURG_FISHERMAN, Common_Movement_Delay48
	waitmovement 0
	msgbox PetalburgCity_Text_FishermanBite, MSGBOX_DEFAULT
	closemessage
	setwildbattle SPECIES_GOLDEEN, 10
	dowildbattle
	applymovement LOCALID_PETALBURG_FISHERMAN, Common_Movement_FacePlayer
	waitmovement 0
	msgbox PetalburgCity_Text_FishermanCaught, MSGBOX_DEFAULT
	closemessage
	setvar VAR_PETALBURG_FISHING_QUEST, 2
	return

PetalburgCity_EventScript_FishermanToGus::
	msgbox PetalburgCity_Text_FishermanGus, MSGBOX_DEFAULT
	release
	end

PetalburgCity_EventScript_FishermanHandIn::
	msgbox PetalburgCity_Text_FishermanHandIn, MSGBOX_DEFAULT
	closemessage
	checkitemspace ITEM_UNCOMMON_TOKEN, 2
	goto_if_eq VAR_RESULT, FALSE, PetalburgCity_EventScript_FishermanNoRoom
	msgbox PetalburgCity_Text_FishermanReward, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_UNCOMMON_TOKEN, 2
	setvar VAR_PETALBURG_FISHING_QUEST, 4
	release
	end

PetalburgCity_EventScript_FishermanNoRoom::
	msgbox PetalburgCity_Text_FishermanNoRoom, MSGBOX_DEFAULT
	release
	end

PetalburgCity_EventScript_FishermanDone::
	msgbox PetalburgCity_Text_FishermanDone, MSGBOX_DEFAULT
	release
	end

PetalburgCity_EventScript_FishermanGus::
	lock
	faceplayer
	goto_if_eq VAR_PETALBURG_FISHING_QUEST, 4, PetalburgCity_EventScript_FishermanGusDone
	goto_if_eq VAR_PETALBURG_FISHING_QUEST, 3, PetalburgCity_EventScript_FishermanGusBeaten
	goto_if_eq VAR_PETALBURG_FISHING_QUEST, 2, PetalburgCity_EventScript_FishermanGusBattle
	msgbox PetalburgCity_Text_FishermanGusIdle, MSGBOX_DEFAULT
	release
	end

PetalburgCity_EventScript_FishermanGusBattle::
	msgbox PetalburgCity_Text_FishermanGusTaunt, MSGBOX_DEFAULT
	closemessage
	trainerbattle_single TRAINER_PETALBURG_GUS, PetalburgCity_Text_FishermanGusBattleIntro, PetalburgCity_Text_FishermanGusBattleDefeat
	msgbox PetalburgCity_Text_FishermanGusBeaten, MSGBOX_DEFAULT
	setvar VAR_PETALBURG_FISHING_QUEST, 3
	release
	end

PetalburgCity_EventScript_FishermanGusBeaten::
	msgbox PetalburgCity_Text_FishermanGusBeaten, MSGBOX_DEFAULT
	release
	end

PetalburgCity_EventScript_FishermanGusDone::
	msgbox PetalburgCity_Text_FishermanGusDone, MSGBOX_DEFAULT
	release
	end

PetalburgCity_Text_FishermanOffer:
	.string "I'm PETE. I fish this pond\n"
	.string "every day, rain or shine.\p"
	.string "There's a big GOLDEEN in here.\n"
	.string "Been chasing it all week.$"

PetalburgCity_Text_FishermanOfferAsk:
	.string "Bet you can't reel it in.\n"
	.string "Try it?$"

PetalburgCity_Text_FishermanDecline:
	.string "Ha! Thought so. It'll keep.\n"
	.string "That fish ain't going nowhere.$"

PetalburgCity_Text_FishermanCast:
	.string "Use my rod. It's lucky.\n"
	.string "Cast right over there!$"

PetalburgCity_Text_FishermanBite:
	.string "It's biting my line!\n"
	.string "Quick, take the rod!$"

PetalburgCity_Text_FishermanCaught:
	.string "You got it! The big GOLDEEN!\n"
	.string "Ha! I knew it was in there!$"

PetalburgCity_Text_FishermanRetry:
	.string "The big one got away, eh?\n"
	.string "Cast again?$"

PetalburgCity_Text_FishermanGus:
	.string "That GOLDEEN was something!\n"
	.string "But GUS says it was luck.\p"
	.string "Go shut him up. He's over\n"
	.string "there, by the big pond.$"

PetalburgCity_Text_FishermanHandIn:
	.string "Ha! GUS admits it! You're the\n"
	.string "real deal, kid.$"

PetalburgCity_Text_FishermanReward:
	.string "Take these. You earned them,\n"
	.string "and then some.$"

PetalburgCity_Text_FishermanNoRoom:
	.string "Your bag's full! Come back\n"
	.string "when you've got room.$"

PetalburgCity_Text_FishermanDone:
	.string "Best catch in years, that\n"
	.string "GOLDEEN. Thanks, kid.$"

PetalburgCity_Text_FishermanGusIdle:
	.string "I'm the best angler in\n"
	.string "PETALBURG. Ask the old man.$"

PetalburgCity_Text_FishermanGusTaunt:
	.string "So YOU'RE the one who caught\n"
	.string "the old man's GOLDEEN.\p"
	.string "Luck, that's all. I could do\n"
	.string "better blindfolded. Battle me!$"

PetalburgCity_Text_FishermanGusBattleIntro:
	.string "No luck involved this time!\n"
	.string "Just skill!$"

PetalburgCity_Text_FishermanGusBattleDefeat:
	.string "Fine! You're good.\n"
	.string "Tell the old man I said so.$"

PetalburgCity_Text_FishermanGusBeaten:
	.string "Go on, tell the old man.\n"
	.string "I'll be here, fishing.$"

PetalburgCity_Text_FishermanGusDone:
	.string "PETE's still the best, I guess.\n"
	.string "Don't tell him I said that.$"

@ ===========================================================================
@ QUEST 3 - THE SCHOOL VISIT (LOCKED, after NORMAN)
@ Giver: MRS. HALE, a schoolteacher in the south plaza (13,20).
@ Hook: show your party to the class - three different types,
@ that's the rule.
@ Beats: (1) showcase - a new special counts the distinct types
@ in the party (see the shared-file spec); (2) MILO (14,20), the
@ class show-off, battles you in front of everyone so the kids
@ can see types in action - his team is three types, mirroring
@ the showcase rule; (3) the sponsor line on hand-in.
@ Eclipse (SUBTLE): after the class, the teacher mentions a
@ sponsor who has been donating eggs to the school. "A generous
@ buyer," she calls them. Nothing more - the word "buyer" is the
@ thread, and it recurs in the Woods quest.
@ States: 0 not offered (locked before the NORMAN badge), 1 active
@ (showcase not yet passed), 2 showcased (MILO is the next step),
@ 3 demo won (ready to hand in), 4 done.
@ Reward: 2 UNCOMMON TOKENS.
@ The MILO battle is player-initiated (talk -> battle), so a plain
@ trainerbattle_single is correct.
@ ===========================================================================

PetalburgCity_EventScript_SchoolTeacher::
	lock
	faceplayer
	goto_if_eq VAR_PETALBURG_SCHOOL_QUEST, 4, PetalburgCity_EventScript_SchoolTeacherDone
	goto_if_eq VAR_PETALBURG_SCHOOL_QUEST, 3, PetalburgCity_EventScript_SchoolTeacherHandIn
	goto_if_eq VAR_PETALBURG_SCHOOL_QUEST, 2, PetalburgCity_EventScript_SchoolTeacherMilo
	goto_if_eq VAR_PETALBURG_SCHOOL_QUEST, 1, PetalburgCity_EventScript_SchoolTeacherShowcase
	goto_if_unset FLAG_BADGE05_GET, PetalburgCity_EventScript_SchoolTeacherLocked
	msgbox PetalburgCity_Text_SchoolTeacherOffer, MSGBOX_DEFAULT
	closemessage
	msgbox PetalburgCity_Text_SchoolTeacherOfferAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, PetalburgCity_EventScript_SchoolTeacherDecline
	setvar VAR_PETALBURG_SCHOOL_QUEST, 1
	goto PetalburgCity_EventScript_SchoolTeacherShowcase
	end

PetalburgCity_EventScript_SchoolTeacherLocked::
	msgbox PetalburgCity_Text_SchoolTeacherLocked, MSGBOX_DEFAULT
	release
	end

PetalburgCity_EventScript_SchoolTeacherDecline::
	msgbox PetalburgCity_Text_SchoolTeacherDecline, MSGBOX_DEFAULT
	release
	end

@ The showcase check. The special counts distinct types across
@ non-egg party members (type1 + type2, each type once). Three
@ or more passes; fewer fails and the quest stays active.
PetalburgCity_EventScript_SchoolTeacherShowcase::
	specialvar VAR_RESULT, CountPartyDistinctTypes
	goto_if_lt VAR_RESULT, 3, PetalburgCity_EventScript_SchoolTeacherTooFew
	msgbox PetalburgCity_Text_SchoolTeacherShowcase, MSGBOX_DEFAULT
	closemessage
	msgbox PetalburgCity_Text_SchoolTeacherMiloPrompt, MSGBOX_DEFAULT
	setvar VAR_PETALBURG_SCHOOL_QUEST, 2
	release
	end

PetalburgCity_EventScript_SchoolTeacherTooFew::
	msgbox PetalburgCity_Text_SchoolTeacherTooFew, MSGBOX_DEFAULT
	release
	end

PetalburgCity_EventScript_SchoolTeacherMilo::
	msgbox PetalburgCity_Text_SchoolTeacherMilo, MSGBOX_DEFAULT
	release
	end

PetalburgCity_EventScript_SchoolTeacherHandIn::
	msgbox PetalburgCity_Text_SchoolTeacherHandIn, MSGBOX_DEFAULT
	closemessage
	checkitemspace ITEM_UNCOMMON_TOKEN, 2
	goto_if_eq VAR_RESULT, FALSE, PetalburgCity_EventScript_SchoolTeacherNoRoom
	msgbox PetalburgCity_Text_SchoolTeacherReward, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_UNCOMMON_TOKEN, 2
	setvar VAR_PETALBURG_SCHOOL_QUEST, 4
	release
	end

PetalburgCity_EventScript_SchoolTeacherNoRoom::
	msgbox PetalburgCity_Text_SchoolTeacherNoRoom, MSGBOX_DEFAULT
	release
	end

PetalburgCity_EventScript_SchoolTeacherDone::
	msgbox PetalburgCity_Text_SchoolTeacherDone, MSGBOX_DEFAULT
	release
	end

PetalburgCity_EventScript_SchoolKid::
	lock
	faceplayer
	goto_if_eq VAR_PETALBURG_SCHOOL_QUEST, 4, PetalburgCity_EventScript_SchoolKidDone
	goto_if_eq VAR_PETALBURG_SCHOOL_QUEST, 3, PetalburgCity_EventScript_SchoolKidBeaten
	goto_if_eq VAR_PETALBURG_SCHOOL_QUEST, 2, PetalburgCity_EventScript_SchoolKidBattle
	msgbox PetalburgCity_Text_SchoolKidIdle, MSGBOX_DEFAULT
	release
	end

PetalburgCity_EventScript_SchoolKidBattle::
	msgbox PetalburgCity_Text_SchoolKidTaunt, MSGBOX_DEFAULT
	closemessage
	trainerbattle_single TRAINER_PETALBURG_SCHOOLKID, PetalburgCity_Text_SchoolKidBattleIntro, PetalburgCity_Text_SchoolKidBattleDefeat
	msgbox PetalburgCity_Text_SchoolKidBeaten, MSGBOX_DEFAULT
	setvar VAR_PETALBURG_SCHOOL_QUEST, 3
	release
	end

PetalburgCity_EventScript_SchoolKidBeaten::
	msgbox PetalburgCity_Text_SchoolKidBeaten, MSGBOX_DEFAULT
	release
	end

PetalburgCity_EventScript_SchoolKidDone::
	msgbox PetalburgCity_Text_SchoolKidDone, MSGBOX_DEFAULT
	release
	end

PetalburgCity_Text_SchoolTeacherLocked:
	.string "Class is in session.\n"
	.string "Come back when you've beaten\p"
	.string "the GYM, and the kids can meet\n"
	.string "a real badge-winner!$"

PetalburgCity_Text_SchoolTeacherOffer:
	.string "I'm MRS. HALE. I teach here\n"
	.string "in PETALBURG. My class loves\p"
	.string "POKéMON. Show them your party.\n"
	.string "Three different types, mind!$"

PetalburgCity_Text_SchoolTeacherOfferAsk:
	.string "Will you show the class?$"

PetalburgCity_Text_SchoolTeacherDecline:
	.string "Oh, what a shame. The kids\n"
	.string "were so excited.$"

PetalburgCity_Text_SchoolTeacherShowcase:
	.string "Three different types!\n"
	.string "Class, look! Look!\p"
	.string "See how they all work together?\n"
	.string "Wonderful. Just wonderful!$"

PetalburgCity_Text_SchoolTeacherMiloPrompt:
	.string "Now, MILO here has been dying\n"
	.string "to show off. Battle him!$"

PetalburgCity_Text_SchoolTeacherTooFew:
	.string "Hmm. That's not three types yet.\n"
	.string "Come back with more variety!$"

PetalburgCity_Text_SchoolTeacherMilo:
	.string "MILO's waiting. Go on, the\n"
	.string "class is watching!$"

PetalburgCity_Text_SchoolTeacherHandIn:
	.string "The class loved it. Thank you.\n"
	.string "They'll talk about this for weeks.\p"
	.string "Oh, a sponsor has been donating\n"
	.string "eggs to the school.\p"
	.string "A generous buyer, I call them.\n"
	.string "Strange, but generous.$"

PetalburgCity_Text_SchoolTeacherReward:
	.string "Take these, for the class.\n"
	.string "You earned them.$"

PetalburgCity_Text_SchoolTeacherNoRoom:
	.string "Your bag's full! Come back\n"
	.string "when you've got room.$"

PetalburgCity_Text_SchoolTeacherDone:
	.string "The kids drew pictures of your\n"
	.string "POKéMON. They're on the wall.$"

PetalburgCity_Text_SchoolKidIdle:
	.string "Are you the TRAINER? Show us\n"
	.string "your POKéMON!$"

PetalburgCity_Text_SchoolKidTaunt:
	.string "Finally! Watch and learn, class!\n"
	.string "I'll show you how it's done!$"

PetalburgCity_Text_SchoolKidBattleIntro:
	.string "Three types, one team!\n"
	.string "Here we go!$"

PetalburgCity_Text_SchoolKidBattleDefeat:
	.string "You're really strong…\n"
	.string "Class, did you see that?$"

PetalburgCity_Text_SchoolKidBeaten:
	.string "Go tell the teacher.\n"
	.string "That was amazing!$"

PetalburgCity_Text_SchoolKidDone:
	.string "I'm going to train every day.\n"
	.string "Then I'll beat you!$"
