MossdeepCity_SpaceCenter_1F_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, MossdeepCity_SpaceCenter_1F_OnLoad
	map_script MAP_SCRIPT_ON_TRANSITION, MossdeepCity_SpaceCenter_1F_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, MossdeepCity_SpaceCenter_1F_OnFrame
	.byte 0

MossdeepCity_SpaceCenter_1F_OnFrame:
	map_script_2 VAR_TEMP_3, 0, MossdeepCity_SpaceCenter_1F_EventScript_QuestMarker
	.2byte 0

@ Quest marker - one OnFrame script for the two Space Centre
@ 1F givers (tour guide, stair guard). One-shot per entry:
@ sets VAR_TEMP_3 to 1 on its first run so the entry stops
@ matching (an OnFrame entry matching every frame eats ALL
@ player input). "!" when a quest is available, "?" when a
@ quest is ready to hand in, nothing otherwise - in
@ particular nothing for the locked floor quest before the
@ Tate and Liza badge (FLAG_BADGE07_GET).
MossdeepCity_SpaceCenter_1F_EventScript_QuestMarker::
	setvar VAR_TEMP_3, 1
	addobject LOCALID_SPACE_CENTER_1F_TOUR_GUIDE
	addobject LOCALID_SPACE_CENTER_1F_GUARD
	goto_if_eq VAR_MOSSDEEP_TOUR_QUEST, 0, MossdeepCity_SpaceCenter_1F_EventScript_QuestMarkerTourExclaim
	goto_if_eq VAR_MOSSDEEP_TOUR_QUEST, 6, MossdeepCity_SpaceCenter_1F_EventScript_QuestMarkerTourQuestion
	goto MossdeepCity_SpaceCenter_1F_EventScript_QuestMarkerGuard

MossdeepCity_SpaceCenter_1F_EventScript_QuestMarkerTourExclaim::
	applymovement LOCALID_SPACE_CENTER_1F_TOUR_GUIDE, Common_Movement_ExclamationMark
	goto MossdeepCity_SpaceCenter_1F_EventScript_QuestMarkerGuard

MossdeepCity_SpaceCenter_1F_EventScript_QuestMarkerTourQuestion::
	applymovement LOCALID_SPACE_CENTER_1F_TOUR_GUIDE, Common_Movement_QuestionMark
	goto MossdeepCity_SpaceCenter_1F_EventScript_QuestMarkerGuard

MossdeepCity_SpaceCenter_1F_EventScript_QuestMarkerGuard::
	goto_if_eq VAR_MOSSDEEP_FLOOR_QUEST, 4, MossdeepCity_SpaceCenter_1F_EventScript_QuestMarkerGuardQuestion
	goto_if_eq VAR_MOSSDEEP_FLOOR_QUEST, 0, MossdeepCity_SpaceCenter_1F_EventScript_QuestMarkerGuardCheckBadge
	goto MossdeepCity_SpaceCenter_1F_EventScript_QuestMarkerEnd

MossdeepCity_SpaceCenter_1F_EventScript_QuestMarkerGuardCheckBadge::
	goto_if_unset FLAG_BADGE07_GET, MossdeepCity_SpaceCenter_1F_EventScript_QuestMarkerEnd
	applymovement LOCALID_SPACE_CENTER_1F_GUARD, Common_Movement_ExclamationMark
	end

MossdeepCity_SpaceCenter_1F_EventScript_QuestMarkerGuardQuestion::
	applymovement LOCALID_SPACE_CENTER_1F_GUARD, Common_Movement_QuestionMark
	end

MossdeepCity_SpaceCenter_1F_EventScript_QuestMarkerEnd::
	end

MossdeepCity_SpaceCenter_1F_OnTransition:
	goto_if_eq VAR_MOSSDEEP_CITY_STATE, 2, MossdeepCity_SpaceCenter_1F_EventScript_MoveObjectsForTeamMagma
	end

MossdeepCity_SpaceCenter_1F_EventScript_MoveObjectsForTeamMagma::
	setobjectxyperm LOCALID_SPACE_CENTER_1F_SAILOR, 1, 9
	setobjectmovementtype LOCALID_SPACE_CENTER_1F_SAILOR, MOVEMENT_TYPE_FACE_RIGHT
	setobjectxyperm LOCALID_SPACE_CENTER_1F_WOMAN, 0, 8
	setobjectmovementtype LOCALID_SPACE_CENTER_1F_WOMAN, MOVEMENT_TYPE_FACE_RIGHT
	setobjectxyperm LOCALID_SPACE_CENTER_1F_OLD_MAN, 1, 6
	setobjectmovementtype LOCALID_SPACE_CENTER_1F_OLD_MAN, MOVEMENT_TYPE_FACE_RIGHT
	setobjectxyperm LOCALID_SPACE_CENTER_1F_SCIENTIST_1, 3, 4
	setobjectmovementtype LOCALID_SPACE_CENTER_1F_SCIENTIST_1, MOVEMENT_TYPE_FACE_RIGHT
	setobjectmovementtype LOCALID_SPACE_CENTER_1F_SCIENTIST_2, MOVEMENT_TYPE_FACE_RIGHT
	goto_if_eq VAR_MOSSDEEP_SPACE_CENTER_STAIR_GUARD_STATE, 1, MossdeepCity_SpaceCenter_1F_EventScript_MoveStairGuardLeft
	goto_if_eq VAR_MOSSDEEP_SPACE_CENTER_STAIR_GUARD_STATE, 2, MossdeepCity_SpaceCenter_1F_EventScript_MoveStairGuardDown
	goto_if_eq VAR_MOSSDEEP_SPACE_CENTER_STAIR_GUARD_STATE, 3, MossdeepCity_SpaceCenter_1F_EventScript_MoveStairGuardRight
	end

MossdeepCity_SpaceCenter_1F_EventScript_MoveStairGuardLeft::
	setobjectxyperm LOCALID_SPACE_CENTER_1F_STAIR_GRUNT, 12, 2
	end

MossdeepCity_SpaceCenter_1F_EventScript_MoveStairGuardDown::
	setobjectxyperm LOCALID_SPACE_CENTER_1F_STAIR_GRUNT, 13, 3
	end

@ Functionally unused. See comment on MossdeepCity_SpaceCenter_1F_EventScript_MoveGruntFromStairsEast
MossdeepCity_SpaceCenter_1F_EventScript_MoveStairGuardRight::
	setobjectxyperm LOCALID_SPACE_CENTER_1F_STAIR_GRUNT, 14, 2
	end

MossdeepCity_SpaceCenter_1F_OnLoad:
	setvar VAR_TEMP_3, 0
	goto_if_le VAR_MOSSDEEP_CITY_STATE, 2, MossdeepCity_SpaceCenter_1F_EventScript_SetMagmaNote
	end

MossdeepCity_SpaceCenter_1F_EventScript_SetMagmaNote::
	setmetatile 2, 5, METATILE_Facility_DataPad, TRUE
	return

MossdeepCity_SpaceCenter_1F_EventScript_RocketLaunchCounter::
	lock
	faceplayer
	goto_if_eq VAR_MOSSDEEP_CITY_STATE, 2, MossdeepCity_SpaceCenter_1F_EventScript_RocketLaunchCounterMagma
	dotimebasedevents
	specialvar VAR_RESULT, GetWeekCount
	buffernumberstring STR_VAR_1, VAR_RESULT
	call_if_eq VAR_RESULT, 0, MossdeepCity_SpaceCenter_1F_EventScript_NoLaunchesYet
	call_if_ge VAR_RESULT, 1, MossdeepCity_SpaceCenter_1F_EventScript_ShowLaunchNumber
	closemessage
	applymovement VAR_LAST_TALKED, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

MossdeepCity_SpaceCenter_1F_EventScript_NoLaunchesYet::
	msgbox MossdeepCity_SpaceCenter_1F_Text_RocketLaunchImminent, MSGBOX_DEFAULT
	return

MossdeepCity_SpaceCenter_1F_EventScript_ShowLaunchNumber::
	msgbox MossdeepCity_SpaceCenter_1F_Text_SuccessfulLaunchNumber, MSGBOX_DEFAULT
	return

MossdeepCity_SpaceCenter_1F_EventScript_RocketLaunchCounterMagma::
	dotimebasedevents
	specialvar VAR_RESULT, GetWeekCount
	buffernumberstring STR_VAR_1, VAR_RESULT
	call_if_eq VAR_RESULT, 0, MossdeepCity_SpaceCenter_1F_EventScript_NoLaunchesYetMagma
	call_if_ge VAR_RESULT, 1, MossdeepCity_SpaceCenter_1F_EventScript_ShowLaunchNumberMagma
	closemessage
	applymovement VAR_LAST_TALKED, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	release
	end

MossdeepCity_SpaceCenter_1F_EventScript_NoLaunchesYetMagma::
	msgbox MossdeepCity_SpaceCenter_1F_Text_HaywireButRocketLaunchImminent, MSGBOX_DEFAULT
	return

MossdeepCity_SpaceCenter_1F_EventScript_ShowLaunchNumberMagma::
	msgbox MossdeepCity_SpaceCenter_1F_Text_HaywireButSuccessfulLaunchNumber, MSGBOX_DEFAULT
	return

MossdeepCity_SpaceCenter_1F_EventScript_Scientist::
	lock
	faceplayer
	goto_if_eq VAR_MOSSDEEP_CITY_STATE, 2, MossdeepCity_SpaceCenter_1F_EventScript_ScientistMagma
	msgbox MossdeepCity_SpaceCenter_1F_Text_RocketLaunchDemandsPerfection, MSGBOX_DEFAULT
	release
	end

MossdeepCity_SpaceCenter_1F_EventScript_ScientistMagma::
	msgbox MossdeepCity_SpaceCenter_1F_Text_MagmaHaveSightsOnSpaceCenter, MSGBOX_DEFAULT
	applymovement VAR_LAST_TALKED, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	release
	end

MossdeepCity_SpaceCenter_1F_EventScript_SunStoneMan::
	lock
	faceplayer
	goto_if_eq VAR_MOSSDEEP_CITY_STATE, 2, MossdeepCity_SpaceCenter_1F_EventScript_SunStoneManMagma
	goto_if_set FLAG_RECEIVED_SUN_STONE_MOSSDEEP, MossdeepCity_SpaceCenter_1F_EventScript_GaveSunStone
	msgbox MossdeepCity_SpaceCenter_1F_Text_FoundThisYouCanHaveIt, MSGBOX_DEFAULT
	giveitem ITEM_SUN_STONE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_SUN_STONE_MOSSDEEP
	msgbox MossdeepCity_SpaceCenter_1F_Text_HoennFamousForMeteorShowers, MSGBOX_DEFAULT
	release
	end

MossdeepCity_SpaceCenter_1F_EventScript_GaveSunStone::
	msgbox MossdeepCity_SpaceCenter_1F_Text_HoennFamousForMeteorShowers, MSGBOX_DEFAULT
	release
	end

MossdeepCity_SpaceCenter_1F_EventScript_SunStoneManMagma::
	goto_if_set FLAG_RECEIVED_SUN_STONE_MOSSDEEP, MossdeepCity_SpaceCenter_1F_EventScript_GaveSunStoneMagma
	msgbox MossdeepCity_SpaceCenter_1F_Text_MagmaCantStealFuelTakeThis, MSGBOX_DEFAULT
	giveitem ITEM_SUN_STONE
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_SUN_STONE_MOSSDEEP
	msgbox MossdeepCity_SpaceCenter_1F_Text_CantStrollOnBeachWithMagma, MSGBOX_DEFAULT
	applymovement VAR_LAST_TALKED, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	release
	end

MossdeepCity_SpaceCenter_1F_EventScript_GaveSunStoneMagma::
	msgbox MossdeepCity_SpaceCenter_1F_Text_CantStrollOnBeachWithMagma, MSGBOX_DEFAULT
	applymovement VAR_LAST_TALKED, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	release
	end

MossdeepCity_SpaceCenter_1F_EventScript_Woman::
	lock
	faceplayer
	goto_if_set FLAG_SYS_GAME_CLEAR, MossdeepCity_SpaceCenter_1F_EventScript_WomanNormal
	goto_if_eq VAR_MOSSDEEP_CITY_STATE, 2, MossdeepCity_SpaceCenter_1F_EventScript_WomanMagma
	goto_if_lt VAR_MOSSDEEP_CITY_STATE, 2, MossdeepCity_SpaceCenter_1F_EventScript_WomanNormal
	goto MossdeepCity_SpaceCenter_1F_EventScript_WomanMagma
	end

MossdeepCity_SpaceCenter_1F_EventScript_WomanNormal::
	msgbox MossdeepCity_SpaceCenter_1F_Text_DidPokemonComeFromSpace, MSGBOX_DEFAULT
	release
	end

MossdeepCity_SpaceCenter_1F_EventScript_WomanMagma::
	msgbox MossdeepCity_SpaceCenter_1F_Text_AquaShouldBeatMagma, MSGBOX_DEFAULT
	release
	end

MossdeepCity_SpaceCenter_1F_EventScript_OldMan::
	lock
	faceplayer
	goto_if_set FLAG_SYS_GAME_CLEAR, MossdeepCity_SpaceCenter_1F_EventScript_OldManNormal
	goto_if_eq VAR_MOSSDEEP_CITY_STATE, 2, MossdeepCity_SpaceCenter_1F_EventScript_OldManMagma
	goto_if_lt VAR_MOSSDEEP_CITY_STATE, 2, MossdeepCity_SpaceCenter_1F_EventScript_OldManNormal
	goto MossdeepCity_SpaceCenter_1F_EventScript_OldManMagma
	end

MossdeepCity_SpaceCenter_1F_EventScript_OldManNormal::
	msgbox MossdeepCity_SpaceCenter_1F_Text_RocketsBoggleMyMind, MSGBOX_DEFAULT
	closemessage
	applymovement VAR_LAST_TALKED, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

MossdeepCity_SpaceCenter_1F_EventScript_OldManMagma::
	msgbox MossdeepCity_SpaceCenter_1F_Text_MagmaWantsToSpoilMyDream, MSGBOX_DEFAULT
	closemessage
	applymovement VAR_LAST_TALKED, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

MossdeepCity_SpaceCenter_1F_EventScript_Steven::
	lock
	faceplayer
	msgbox MossdeepCity_SpaceCenter_1F_Text_StevenMagmaCantBeAllowedToTakeFuel, MSGBOX_DEFAULT
	applymovement VAR_LAST_TALKED, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

MossdeepCity_SpaceCenter_1F_EventScript_MagmaNote::
	lockall
	msgbox MossdeepCity_SpaceCenter_1F_Text_MagmaIntentToStealNotice, MSGBOX_DEFAULT
	releaseall
	end

MossdeepCity_SpaceCenter_1F_EventScript_Grunt3::
	trainerbattle_single TRAINER_GRUNT_SPACE_CENTER_3, MossdeepCity_SpaceCenter_1F_Text_Grunt3Intro, MossdeepCity_SpaceCenter_1F_Text_Grunt3Defeat
	msgbox MossdeepCity_SpaceCenter_1F_Text_Grunt3PostBattle, MSGBOX_AUTOCLOSE
	end

MossdeepCity_SpaceCenter_1F_EventScript_Grunt1::
	trainerbattle_single TRAINER_GRUNT_SPACE_CENTER_1, MossdeepCity_SpaceCenter_1F_Text_Grunt1Intro, MossdeepCity_SpaceCenter_1F_Text_Grunt1Defeat
	msgbox MossdeepCity_SpaceCenter_1F_Text_Grunt1PostBattle, MSGBOX_AUTOCLOSE
	end

MossdeepCity_SpaceCenter_1F_EventScript_Grunt4::
	trainerbattle_single TRAINER_GRUNT_SPACE_CENTER_4, MossdeepCity_SpaceCenter_1F_Text_Grunt4Intro, MossdeepCity_SpaceCenter_1F_Text_Grunt4Defeat
	msgbox MossdeepCity_SpaceCenter_1F_Text_Grunt4PostBattle, MSGBOX_AUTOCLOSE
	end

MossdeepCity_SpaceCenter_1F_EventScript_Grunt2::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_GRUNT_SPACE_CENTER_1F, MossdeepCity_SpaceCenter_1F_EventScript_Grunt2Defeated
	msgbox MossdeepCity_SpaceCenter_1F_Text_Grunt2Intro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_GRUNT_SPACE_CENTER_2, MossdeepCity_SpaceCenter_1F_Text_Grunt2Defeat
	setflag FLAG_DEFEATED_GRUNT_SPACE_CENTER_1F
	copyobjectxytoperm LOCALID_SPACE_CENTER_1F_STAIR_GRUNT
	switch VAR_FACING
	case DIR_WEST, MossdeepCity_SpaceCenter_1F_EventScript_MoveGruntFromStairsWest
#ifdef BUGFIX
	case DIR_EAST, MossdeepCity_SpaceCenter_1F_EventScript_MoveGruntFromStairsEast
#else
	case DIR_WEST, MossdeepCity_SpaceCenter_1F_EventScript_MoveGruntFromStairsEast
#endif
	applymovement LOCALID_SPACE_CENTER_1F_STAIR_GRUNT, MossdeepCity_SpaceCenter_1F_Movement_MoveGruntFromStairs
	waitmovement 0
	setvar VAR_MOSSDEEP_SPACE_CENTER_STAIR_GUARD_STATE, 2
	release
	end

MossdeepCity_SpaceCenter_1F_EventScript_Grunt2Defeated::
	msgbox MossdeepCity_SpaceCenter_1F_Text_Grunt2PostBattle, MSGBOX_DEFAULT
	release
	end

MossdeepCity_SpaceCenter_1F_EventScript_MoveGruntFromStairsWest::
	applymovement LOCALID_SPACE_CENTER_1F_STAIR_GRUNT, MossdeepCity_SpaceCenter_1F_Movement_MoveGruntFromStairsWest
	waitmovement 0
	setvar VAR_MOSSDEEP_SPACE_CENTER_STAIR_GUARD_STATE, 1
	release
	end

@ Functionally unused by mistake. The movement is handled anyway after the switch (see above)
@ This also means VAR_MOSSDEEP_SPACE_CENTER_STAIR_GUARD_STATE can never be 3
MossdeepCity_SpaceCenter_1F_EventScript_MoveGruntFromStairsEast::
	applymovement LOCALID_SPACE_CENTER_1F_STAIR_GRUNT, MossdeepCity_SpaceCenter_1F_Movement_MoveGruntFromStairsEast
	waitmovement 0
	setvar VAR_MOSSDEEP_SPACE_CENTER_STAIR_GUARD_STATE, 3
	release
	end

MossdeepCity_SpaceCenter_1F_Movement_MoveGruntFromStairsWest:
	lock_facing_direction
	walk_left
	unlock_facing_direction
	step_end

@ Functionally unused. See above
MossdeepCity_SpaceCenter_1F_Movement_MoveGruntFromStairsEast:
	lock_facing_direction
	walk_right
	unlock_facing_direction
	step_end

@ This was meant to only handle the player facing North, but by mistake(?) it also handles the player facing East
MossdeepCity_SpaceCenter_1F_Movement_MoveGruntFromStairs:
	face_left
	lock_facing_direction
	walk_right
	unlock_facing_direction
	step_end

MossdeepCity_SpaceCenter_1F_Text_RocketLaunchImminent:
	.string "The rocket's launch is imminent!$"

MossdeepCity_SpaceCenter_1F_Text_SuccessfulLaunchNumber:
	.string "The rocket launched safely!\n"
	.string "That's successful launch no. {STR_VAR_1}!$"

MossdeepCity_SpaceCenter_1F_Text_HaywireButRocketLaunchImminent:
	.string "I know that things are a little\n"
	.string "haywire right now, but…\p"
	.string "The rocket's launch is imminent!$"

MossdeepCity_SpaceCenter_1F_Text_HaywireButSuccessfulLaunchNumber:
	.string "I know that things are a little\n"
	.string "haywire right now, but…\p"
	.string "The rocket launched safely!\n"
	.string "That's successful launch no. {STR_VAR_1}!$"

MossdeepCity_SpaceCenter_1F_Text_RocketLaunchDemandsPerfection:
	.string "A rocket launch demands perfection.\n"
	.string "Not even a 1% margin of error is allowed.\p"
	.string "Even if it's 99% okay, the whole thing\n"
	.string "is useless if 1% happens to be no good.\p"
	.string "Despite that, we never stop trying.\n"
	.string "Why? It's a dream that never ends.$"

MossdeepCity_SpaceCenter_1F_Text_MagmaHaveSightsOnSpaceCenter:
	.string "Those MAGMA thugs have their sights\n"
	.string "set on our SPACE CENTER.\p"
	.string "But we can't allow anything that minor\n"
	.string "to interfere with our rocket launch!$"

MossdeepCity_SpaceCenter_1F_Text_FoundThisYouCanHaveIt:
	.string "I was taking a stroll down the beach\n"
	.string "when I found this.\p"
	.string "It's not anything I need, so you can\n"
	.string "have it.$"

MossdeepCity_SpaceCenter_1F_Text_HoennFamousForMeteorShowers:
	.string "The HOENN region has been famous for \n"
	.string "its meteor showers for a long time.$"

MossdeepCity_SpaceCenter_1F_Text_MagmaCantStealFuelTakeThis:
	.string "TEAM MAGMA can't be allowed to steal\n"
	.string "the rocket fuel.\p"
	.string "Oh, by the way, you can have this stone\n"
	.string "I found on the beach.$"

MossdeepCity_SpaceCenter_1F_Text_CantStrollOnBeachWithMagma:
	.string "With TEAM MAGMA around, I guess\n"
	.string "strolls on the beach aren't safe.$"

MossdeepCity_SpaceCenter_1F_Text_DidPokemonComeFromSpace:
	.string "Some people claim that POKéMON came\n"
	.string "from space. Could it be true?$"

MossdeepCity_SpaceCenter_1F_Text_AquaShouldBeatMagma:
	.string "TEAM AQUA should take care of\n"
	.string "TEAM MAGMA!\p"
	.string "But if they did that, TEAM AQUA will\n"
	.string "become bold and brazen, won't they?$"

MossdeepCity_SpaceCenter_1F_Text_RocketsBoggleMyMind:
	.string "A giant chunk of metal bursts through\n"
	.string "the skies and flies into space…\p"
	.string "It boggles my mind!$"

MossdeepCity_SpaceCenter_1F_Text_MagmaWantsToSpoilMyDream:
	.string "A giant chunk of metal bursts through\n"
	.string "the skies and flies into space…\p"
	.string "But TEAM MAGMA wants to spoil\n"
	.string "that dream of mine!\p"
	.string "I'm not having any of that!$"

MossdeepCity_SpaceCenter_1F_Text_StevenMagmaCantBeAllowedToTakeFuel:
	.string "STEVEN: {PLAYER}{KUN}, have you read that\n"
	.string "proclamation already?\p"
	.string "TEAM MAGMA is coming after the rocket\n"
	.string "fuel on this island.\p"
	.string "I don't know what they'd need it for,\n"
	.string "but they can't be allowed to take it.\p"
	.string "I'll keep an eye on things for\n"
	.string "a while longer.\p"
	.string "In the meantime, why don't you go\n"
	.string "check out the town?$"

MossdeepCity_SpaceCenter_1F_Text_Grunt3Intro:
	.string "As promised, we've come for\n"
	.string "the rocket fuel!$"

MossdeepCity_SpaceCenter_1F_Text_Grunt3Defeat:
	.string "Ran out of fuel…$"

MossdeepCity_SpaceCenter_1F_Text_Grunt3PostBattle:
	.string "Don't think you're on a roll just\n"
	.string "because you've beaten me!$"

MossdeepCity_SpaceCenter_1F_Text_Grunt1Intro:
	.string "We gave you fair warning!\n"
	.string "There's nothing sneaky about us!$"

MossdeepCity_SpaceCenter_1F_Text_Grunt1Defeat:
	.string "Grrr…\n"
	.string "We should've used sneaky treachery…$"

MossdeepCity_SpaceCenter_1F_Text_Grunt1PostBattle:
	.string "Okay, I get it already! The next time,\n"
	.string "we'll come unannounced.$"

MossdeepCity_SpaceCenter_1F_Text_Grunt4Intro:
	.string "The rocket fuel the SPACE CENTER has\n"
	.string "in storage--that's what we're after.\p"
	.string "We mean to take every last bit of it!$"

MossdeepCity_SpaceCenter_1F_Text_Grunt4Defeat:
	.string "Please, can you spare some fuel?\n"
	.string "Even a chintzy cup will do!$"

MossdeepCity_SpaceCenter_1F_Text_Grunt4PostBattle:
	.string "What are we going to do with\n"
	.string "the rocket fuel?\p"
	.string "How would I know?\n"
	.string "Ask our leader upstairs!$"

MossdeepCity_SpaceCenter_1F_Text_Grunt2Intro:
	.string "Our leader said no one, but no one,\n"
	.string "gets past me!$"

MossdeepCity_SpaceCenter_1F_Text_Grunt2Defeat:
	.string "Ack! Ack! Aaack!$"

MossdeepCity_SpaceCenter_1F_Text_Grunt2PostBattle:
	.string "Please, tell our leader that\n"
	.string "I never abandoned my post.\l"
	.string "That I stayed to the bitter end…$"

MossdeepCity_SpaceCenter_1F_Text_MagmaIntentToStealNotice:
	.string "This is…\n"
	.string "An intent-to-steal notice?\p"
	.string "“To the staff of the SPACE CENTER:\n"
	.string "How are you? We are doing fine.\p"
	.string "“We will soon visit you to take your\n"
	.string "rocket fuel.\p"
	.string "“Please don't try to stop us.\n"
	.string "We will take the fuel no matter what.\p"
	.string "“Let there be more land!\n"
	.string "                                          TEAM MAGMA”$"

@ ---------------------------------------------------------------------------
@ MOSSDEEP STORY QUEST 1 - The Space Centre Tour
@ (VAR_MOSSDEEP_TOUR_QUEST: 0 not offered, 1 active (0 stops
@ noted), 2 one stop noted, 3 two stops noted, 4 three stops
@ noted, 5 four stops noted, 6 all five noted (ready to
@ report - the guide battles the player as a final test),
@ 7 done). The five stops are the GYM sign, the SPACE CENTER
@ sign, the white rock, the town sign and the rocket, each
@ hooked into its sign script in MossdeepCity
@ (FLAG_MOSSDEEP_TOUR_GYM / _CENTER / _ROCK / _CITY /
@ _ROCKET).
@ ---------------------------------------------------------------------------
MossdeepCity_SpaceCenter_1F_EventScript_TourGuide::
	lock
	faceplayer
	goto_if_eq VAR_MOSSDEEP_TOUR_QUEST, 7, MossdeepCity_SpaceCenter_1F_EventScript_TourGuideDone
	goto_if_eq VAR_MOSSDEEP_TOUR_QUEST, 6, MossdeepCity_SpaceCenter_1F_EventScript_TourGuideReport
	goto_if_eq VAR_MOSSDEEP_TOUR_QUEST, 1, MossdeepCity_SpaceCenter_1F_EventScript_TourGuideReminder
	goto_if_eq VAR_MOSSDEEP_TOUR_QUEST, 2, MossdeepCity_SpaceCenter_1F_EventScript_TourGuideReminder
	goto_if_eq VAR_MOSSDEEP_TOUR_QUEST, 3, MossdeepCity_SpaceCenter_1F_EventScript_TourGuideReminder
	goto_if_eq VAR_MOSSDEEP_TOUR_QUEST, 4, MossdeepCity_SpaceCenter_1F_EventScript_TourGuideReminder
	goto_if_eq VAR_MOSSDEEP_TOUR_QUEST, 5, MossdeepCity_SpaceCenter_1F_EventScript_TourGuideReminder
	goto MossdeepCity_SpaceCenter_1F_EventScript_TourGuideOffer
	end

MossdeepCity_SpaceCenter_1F_EventScript_TourGuideOffer::
	msgbox MossdeepCity_SpaceCenter_1F_Text_TourOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MossdeepCity_SpaceCenter_1F_EventScript_TourGuideDecline
	playse SE_PIN
	applymovement LOCALID_SPACE_CENTER_1F_TOUR_GUIDE, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox MossdeepCity_SpaceCenter_1F_Text_TourAccepted, MSGBOX_DEFAULT
	setvar VAR_MOSSDEEP_TOUR_QUEST, 1
	release
	end

MossdeepCity_SpaceCenter_1F_EventScript_TourGuideDecline::
	msgbox MossdeepCity_SpaceCenter_1F_Text_TourDecline, MSGBOX_DEFAULT
	release
	end

MossdeepCity_SpaceCenter_1F_EventScript_TourGuideReminder::
	msgbox MossdeepCity_SpaceCenter_1F_Text_TourReminder, MSGBOX_DEFAULT
	release
	end

MossdeepCity_SpaceCenter_1F_EventScript_TourGuideReport::
	msgbox MossdeepCity_SpaceCenter_1F_Text_TourReport, MSGBOX_DEFAULT
	msgbox MossdeepCity_SpaceCenter_1F_Text_TourBattleChallenge, MSGBOX_DEFAULT
	trainerbattle_single TRAINER_MOSSDEEP_TOUR_GUIDE, MossdeepCity_SpaceCenter_1F_Text_TourGuideIntro, MossdeepCity_SpaceCenter_1F_Text_TourGuideDefeat
	msgbox MossdeepCity_SpaceCenter_1F_Text_TourReportDone, MSGBOX_DEFAULT
	closemessage
	checkitemspace ITEM_COMMON_TOKEN, 3
	goto_if_eq VAR_RESULT, FALSE, MossdeepCity_SpaceCenter_1F_EventScript_TourGuideNoRoom
	msgbox MossdeepCity_SpaceCenter_1F_Text_TourReward, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_COMMON_TOKEN, 3
	setvar VAR_MOSSDEEP_TOUR_QUEST, 7
	release
	end

MossdeepCity_SpaceCenter_1F_EventScript_TourGuideNoRoom::
	msgbox MossdeepCity_SpaceCenter_1F_Text_TourNoRoom, MSGBOX_DEFAULT
	release
	end

MossdeepCity_SpaceCenter_1F_EventScript_TourGuideDone::
	msgbox MossdeepCity_SpaceCenter_1F_Text_TourDone, MSGBOX_DEFAULT
	release
	end

@ ---------------------------------------------------------------------------
@ MOSSDEEP STORY QUEST 4 - The Restricted Floor
@ (VAR_MOSSDEEP_FLOOR_QUEST: 0 not offered/locked before the
@ Tate and Liza badge, 1 active (needs a MOON SHARD shown),
@ 2 cleared (needs the manifest read on 2F), 3 manifest read
@ (the buyer's agent is waiting on 2F), 4 agent beaten
@ (ready to report), 5 done). The shard is only SHOWN, never
@ taken. The manifest itself is a coord trigger on 2F.
@ ---------------------------------------------------------------------------
MossdeepCity_SpaceCenter_1F_EventScript_Guard::
	lock
	faceplayer
	goto_if_eq VAR_MOSSDEEP_FLOOR_QUEST, 5, MossdeepCity_SpaceCenter_1F_EventScript_GuardDone
	goto_if_eq VAR_MOSSDEEP_FLOOR_QUEST, 4, MossdeepCity_SpaceCenter_1F_EventScript_GuardReport
	goto_if_eq VAR_MOSSDEEP_FLOOR_QUEST, 3, MossdeepCity_SpaceCenter_1F_EventScript_GuardAgentHint
	goto_if_eq VAR_MOSSDEEP_FLOOR_QUEST, 2, MossdeepCity_SpaceCenter_1F_EventScript_GuardCleared
	goto_if_eq VAR_MOSSDEEP_FLOOR_QUEST, 1, MossdeepCity_SpaceCenter_1F_EventScript_GuardShowShard
	goto MossdeepCity_SpaceCenter_1F_EventScript_GuardOfferCheck
	end

MossdeepCity_SpaceCenter_1F_EventScript_GuardOfferCheck::
	goto_if_unset FLAG_BADGE07_GET, MossdeepCity_SpaceCenter_1F_EventScript_GuardLocked
	msgbox MossdeepCity_SpaceCenter_1F_Text_GuardOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MossdeepCity_SpaceCenter_1F_EventScript_GuardDecline
	setvar VAR_MOSSDEEP_FLOOR_QUEST, 1
	msgbox MossdeepCity_SpaceCenter_1F_Text_GuardAccepted, MSGBOX_DEFAULT
	release
	end

MossdeepCity_SpaceCenter_1F_EventScript_GuardLocked::
	msgbox MossdeepCity_SpaceCenter_1F_Text_GuardLocked, MSGBOX_DEFAULT
	release
	end

MossdeepCity_SpaceCenter_1F_EventScript_GuardDecline::
	msgbox MossdeepCity_SpaceCenter_1F_Text_GuardDecline, MSGBOX_DEFAULT
	release
	end

MossdeepCity_SpaceCenter_1F_EventScript_GuardShowShard::
	checkitem ITEM_MOON_SHARD
	goto_if_eq VAR_RESULT, FALSE, MossdeepCity_SpaceCenter_1F_EventScript_GuardReminder
	msgbox MossdeepCity_SpaceCenter_1F_Text_GuardShardSeen, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SPACE_CENTER_1F_GUARD, MossdeepCity_SpaceCenter_1F_Movement_GuardStepsAside
	waitmovement 0
	msgbox MossdeepCity_SpaceCenter_1F_Text_GuardCleared, MSGBOX_DEFAULT
	setvar VAR_MOSSDEEP_FLOOR_QUEST, 2
	release
	end

MossdeepCity_SpaceCenter_1F_Movement_GuardStepsAside:
	walk_left
	face_right
	step_end

MossdeepCity_SpaceCenter_1F_EventScript_GuardReminder::
	msgbox MossdeepCity_SpaceCenter_1F_Text_GuardReminder, MSGBOX_DEFAULT
	release
	end

MossdeepCity_SpaceCenter_1F_EventScript_GuardCleared::
	msgbox MossdeepCity_SpaceCenter_1F_Text_GuardClearedReminder, MSGBOX_DEFAULT
	release
	end

MossdeepCity_SpaceCenter_1F_EventScript_GuardAgentHint::
	msgbox MossdeepCity_SpaceCenter_1F_Text_GuardAgentHint, MSGBOX_DEFAULT
	release
	end

MossdeepCity_SpaceCenter_1F_EventScript_GuardReport::
	msgbox MossdeepCity_SpaceCenter_1F_Text_GuardReport, MSGBOX_DEFAULT
	closemessage
	checkitemspace ITEM_UNCOMMON_TOKEN, 2
	goto_if_eq VAR_RESULT, FALSE, MossdeepCity_SpaceCenter_1F_EventScript_GuardNoRoom
	msgbox MossdeepCity_SpaceCenter_1F_Text_GuardReward, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_UNCOMMON_TOKEN, 2
	setvar VAR_MOSSDEEP_FLOOR_QUEST, 5
	release
	end

MossdeepCity_SpaceCenter_1F_EventScript_GuardNoRoom::
	msgbox MossdeepCity_SpaceCenter_1F_Text_GuardNoRoom, MSGBOX_DEFAULT
	release
	end

MossdeepCity_SpaceCenter_1F_EventScript_GuardDone::
	msgbox MossdeepCity_SpaceCenter_1F_Text_GuardDone, MSGBOX_DEFAULT
	release
	end

MossdeepCity_SpaceCenter_1F_Text_TourOffer:
	.string "I'm the tour guide here.\n"
	.string "Our route needs fresh eyes.\p"
	.string "Five stops: the GYM, the\n"
	.string "CENTRE sign, the white rock.\p"
	.string "The town sign, and the\n"
	.string "rocket on the roof.\p"
	.string "Walk it, note each one,\n"
	.string "and report back to me.$"

MossdeepCity_SpaceCenter_1F_Text_TourAccepted:
	.string "Good! Start at the GYM sign.\n"
	.string "I'll be here when you're done.$"

MossdeepCity_SpaceCenter_1F_Text_TourDecline:
	.string "No rush. The rockets aren't\n"
	.string "going anywhere. Yet.$"

MossdeepCity_SpaceCenter_1F_Text_TourReminder:
	.string "Five stops: GYM, CENTRE, rock,\n"
	.string "town sign, and the rocket.$"

MossdeepCity_SpaceCenter_1F_Text_TourReport:
	.string "All five? Let me see.\n"
	.string "Yes... that's our route.$"

MossdeepCity_SpaceCenter_1F_Text_TourBattleChallenge:
	.string "One last test, guide.\n"
	.string "Battle me, here and now.$"

MossdeepCity_SpaceCenter_1F_Text_TourGuideIntro:
	.string "Show me what the town\n"
	.string "taught you!$"

MossdeepCity_SpaceCenter_1F_Text_TourGuideDefeat:
	.string "Ha! You know MOSSDEEP\n"
	.string "better than I do.$"

MossdeepCity_SpaceCenter_1F_Text_TourReportDone:
	.string "You know this town.\n"
	.string "Every stop, every story.$"

MossdeepCity_SpaceCenter_1F_Text_TourReward:
	.string "Here - take these TOKENS.\n"
	.string "You earned them, guide.$"

MossdeepCity_SpaceCenter_1F_Text_TourNoRoom:
	.string "Your Bag is full!\n"
	.string "Make some room first.$"

MossdeepCity_SpaceCenter_1F_Text_TourDone:
	.string "The route's in good hands now.\n"
	.string "Thanks to you.$"

MossdeepCity_SpaceCenter_1F_Text_GuardLocked:
	.string "Upstairs is restricted.\n"
	.string "Come back after the GYM.$"

MossdeepCity_SpaceCenter_1F_Text_GuardOffer:
	.string "Upstairs is restricted.\n"
	.string "I need to see one thing.\p"
	.string "A MOON SHARD. Staff carry\n"
	.string "them. Show me one.\p"
	.string "That's the rule. Then\n"
	.string "you're cleared.$"

MossdeepCity_SpaceCenter_1F_Text_GuardAccepted:
	.string "Good. Bring a MOON SHARD\n"
	.string "and I'll wave you through.$"

MossdeepCity_SpaceCenter_1F_Text_GuardDecline:
	.string "Then you stay down here.\n"
	.string "Rules are rules.$"

MossdeepCity_SpaceCenter_1F_Text_GuardReminder:
	.string "No MOON SHARD, no upstairs.\n"
	.string "That's the deal.$"

MossdeepCity_SpaceCenter_1F_Text_GuardShardSeen:
	.string "Let me see... yes.\n"
	.string "That's a real MOON SHARD.$"

MossdeepCity_SpaceCenter_1F_Text_GuardCleared:
	.string "You're cleared. The crates\n"
	.string "are upstairs, roped off.\p"
	.string "Read the manifest. Then\n"
	.string "come straight back to me.$"

MossdeepCity_SpaceCenter_1F_Text_GuardClearedReminder:
	.string "Upstairs. Crates. Read the\n"
	.string "manifest, then come back.$"

MossdeepCity_SpaceCenter_1F_Text_GuardAgentHint:
	.string "You read it? Then you know.\n"
	.string "Go careful up there.$"

MossdeepCity_SpaceCenter_1F_Text_GuardReport:
	.string "Eggs and shards, all going\n"
	.string "to one place? Hm.\p"
	.string "I didn't see anything.\n"
	.string "I never see anything.$"

MossdeepCity_SpaceCenter_1F_Text_GuardReward:
	.string "Here - take these TOKENS.\n"
	.string "For your trouble.$"

MossdeepCity_SpaceCenter_1F_Text_GuardNoRoom:
	.string "Your Bag is full!\n"
	.string "Make some room first.$"

MossdeepCity_SpaceCenter_1F_Text_GuardDone:
	.string "The crates are gone now.\n"
	.string "Moved on, I suppose.$"
