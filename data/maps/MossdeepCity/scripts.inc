MossdeepCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, MossdeepCity_OnTransition
	map_script MAP_SCRIPT_ON_LOAD, MossdeepCity_OnLoad
	map_script MAP_SCRIPT_ON_FRAME_TABLE, MossdeepCity_OnFrame
	.byte 0

MossdeepCity_OnLoad:
	setvar VAR_TEMP_3, 0
	end

MossdeepCity_OnFrame:
	map_script_2 VAR_TEMP_3, 0, MossdeepCity_EventScript_QuestMarker
	.2byte 0

@ Quest marker - one OnFrame script for the two Mossdeep City
@ givers (psychic on the pier, elder by the white rock).
@ One-shot per entry: sets VAR_TEMP_3 to 1 on its first run so
@ the entry stops matching (an OnFrame entry matching every
@ frame eats ALL player input). "!" when a quest is available,
@ "?" when a quest is ready to hand in, nothing otherwise - in
@ particular nothing for the locked rock quest before the
@ Tate and Liza badge (FLAG_BADGE07_GET).
MossdeepCity_EventScript_QuestMarker::
	setvar VAR_TEMP_3, 1
	addobject LOCALID_MOSSDEEP_PSYCHIC
	addobject LOCALID_MOSSDEEP_ROCK_ELDER
	goto_if_eq VAR_MOSSDEEP_MIND_QUEST, 0, MossdeepCity_EventScript_QuestMarkerMindExclaim
	goto_if_eq VAR_MOSSDEEP_MIND_QUEST, 2, MossdeepCity_EventScript_QuestMarkerMindExclaim
	goto MossdeepCity_EventScript_QuestMarkerRock

MossdeepCity_EventScript_QuestMarkerMindExclaim::
	applymovement LOCALID_MOSSDEEP_PSYCHIC, Common_Movement_ExclamationMark
	goto MossdeepCity_EventScript_QuestMarkerRock

MossdeepCity_EventScript_QuestMarkerRock::
	goto_if_eq VAR_MOSSDEEP_ROCK_QUEST, 3, MossdeepCity_EventScript_QuestMarkerRockQuestion
	goto_if_eq VAR_MOSSDEEP_ROCK_QUEST, 0, MossdeepCity_EventScript_QuestMarkerRockCheckBadge
	goto MossdeepCity_EventScript_QuestMarkerEnd

MossdeepCity_EventScript_QuestMarkerRockCheckBadge::
	goto_if_unset FLAG_BADGE07_GET, MossdeepCity_EventScript_QuestMarkerEnd
	applymovement LOCALID_MOSSDEEP_ROCK_ELDER, Common_Movement_ExclamationMark
	end

MossdeepCity_EventScript_QuestMarkerRockQuestion::
	applymovement LOCALID_MOSSDEEP_ROCK_ELDER, Common_Movement_QuestionMark
	end

MossdeepCity_EventScript_QuestMarkerEnd::
	end

MossdeepCity_OnTransition:
	clearflag FLAG_MOSSDEEP_GYM_SWITCH_1
	clearflag FLAG_MOSSDEEP_GYM_SWITCH_2
	clearflag FLAG_MOSSDEEP_GYM_SWITCH_3
	clearflag FLAG_MOSSDEEP_GYM_SWITCH_4
	call_if_set FLAG_SYS_WEATHER_CTRL, Common_EventScript_SetAbnormalWeather
	end

MossdeepCity_EventScript_PokefanF::
	lock
	faceplayer
	goto_if_eq VAR_MOSSDEEP_ROCK_QUEST, 2, MossdeepCity_EventScript_PokefanFWitness
	goto_if_set FLAG_RECEIVED_HM_DIVE, MossdeepCity_EventScript_PokefanFMagmaGone
	msgbox MossdeepCity_Text_SpaceCenterReceivedLetter, MSGBOX_DEFAULT
	release
	end

@ Quest 3 witness 2 - the woman by the MART knows the old
@ stories. First ask sets her flag; when both witness flags
@ are set the quest moves to stage 3 (ready to report).
MossdeepCity_EventScript_PokefanFWitness::
	goto_if_set FLAG_MOSSDEEP_ROCK_ASKED_POKEFAN, MossdeepCity_EventScript_PokefanFWitnessAlready
	msgbox MossdeepCity_Text_PokefanWitness, MSGBOX_DEFAULT
	setflag FLAG_MOSSDEEP_ROCK_ASKED_POKEFAN
	goto_if_set FLAG_MOSSDEEP_ROCK_ASKED_SAILOR, MossdeepCity_EventScript_PokefanFWitnessBoth
	release
	end

MossdeepCity_EventScript_PokefanFWitnessAlready::
	msgbox MossdeepCity_Text_PokefanWitnessAlready, MSGBOX_DEFAULT
	release
	end

MossdeepCity_EventScript_PokefanFWitnessBoth::
	setvar VAR_MOSSDEEP_ROCK_QUEST, 3
	release
	end

MossdeepCity_EventScript_PokefanFMagmaGone::
	msgbox MossdeepCity_Text_SpaceCenterLaunchingRockets, MSGBOX_DEFAULT
	release
	end

MossdeepCity_EventScript_Sailor::
	lock
	faceplayer
	goto_if_eq VAR_MOSSDEEP_ROCK_QUEST, 2, MossdeepCity_EventScript_SailorWitness
	goto_if_set FLAG_RECEIVED_HM_DIVE, MossdeepCity_EventScript_SailorMagmaGone
	msgbox MossdeepCity_Text_MossdeepTargetedByMagma, MSGBOX_DEFAULT
	release
	end

@ Quest 3 witness 1 - the sailor was out the night the
@ offering was made. He saw the rival at the rock (gender
@ branched, same pattern as the Oldale gossip lines).
MossdeepCity_EventScript_SailorWitness::
	goto_if_set FLAG_MOSSDEEP_ROCK_ASKED_SAILOR, MossdeepCity_EventScript_SailorWitnessAlready
	msgbox MossdeepCity_Text_SailorWitness, MSGBOX_DEFAULT
	checkplayergender
	call_if_eq VAR_RESULT, MALE, MossdeepCity_EventScript_SailorWitnessMay
	call_if_eq VAR_RESULT, FEMALE, MossdeepCity_EventScript_SailorWitnessBrendan
	setflag FLAG_MOSSDEEP_ROCK_ASKED_SAILOR
	goto_if_set FLAG_MOSSDEEP_ROCK_ASKED_POKEFAN, MossdeepCity_EventScript_SailorWitnessBoth
	release
	end

MossdeepCity_EventScript_SailorWitnessMay::
	msgbox MossdeepCity_Text_SailorWitnessMay, MSGBOX_DEFAULT
	return

MossdeepCity_EventScript_SailorWitnessBrendan::
	msgbox MossdeepCity_Text_SailorWitnessBrendan, MSGBOX_DEFAULT
	return

MossdeepCity_EventScript_SailorWitnessAlready::
	msgbox MossdeepCity_Text_SailorWitnessAlready, MSGBOX_DEFAULT
	release
	end

MossdeepCity_EventScript_SailorWitnessBoth::
	setvar VAR_MOSSDEEP_ROCK_QUEST, 3
	release
	end

MossdeepCity_EventScript_SailorMagmaGone::
	msgbox MossdeepCity_Text_FeelReliefOnLand, MSGBOX_DEFAULT
	release
	end

MossdeepCity_EventScript_NinjaBoy::
	msgbox MossdeepCity_Text_WailmerWatching, MSGBOX_NPC
	end

MossdeepCity_EventScript_ExpertM::
	msgbox MossdeepCity_Text_LifeNeedsSeaToLive, MSGBOX_NPC
	end

MossdeepCity_EventScript_Girl::
	msgbox MossdeepCity_Text_NiceIfWorldCoveredByFlowers, MSGBOX_NPC
	end

@ Quest 3 - The White Rock (VAR_MOSSDEEP_ROCK_QUEST: 0 not
@ offered/locked before the Tate and Liza badge, 1 active,
@ 2 offering made (carving seen, needs witnesses asked),
@ 3 witnesses asked (ready to report), 4 done).
@ The elder is the woman already standing by the rock.
MossdeepCity_EventScript_Woman::
	lock
	faceplayer
	goto_if_eq VAR_MOSSDEEP_ROCK_QUEST, 4, MossdeepCity_EventScript_WomanDone
	goto_if_eq VAR_MOSSDEEP_ROCK_QUEST, 3, MossdeepCity_EventScript_WomanReport
	goto_if_eq VAR_MOSSDEEP_ROCK_QUEST, 2, MossdeepCity_EventScript_WomanWitnessHint
	goto_if_eq VAR_MOSSDEEP_ROCK_QUEST, 1, MossdeepCity_EventScript_WomanReminder
	goto MossdeepCity_EventScript_WomanOfferCheck
	end

MossdeepCity_EventScript_WomanOfferCheck::
	goto_if_unset FLAG_BADGE07_GET, MossdeepCity_EventScript_WomanLocked
	msgbox MossdeepCity_Text_RockOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MossdeepCity_EventScript_WomanDecline
	setvar VAR_MOSSDEEP_ROCK_QUEST, 1
	msgbox MossdeepCity_Text_RockAccepted, MSGBOX_DEFAULT
	release
	end

MossdeepCity_EventScript_WomanLocked::
	msgbox MossdeepCity_Text_RockLocked, MSGBOX_DEFAULT
	release
	end

MossdeepCity_EventScript_WomanDecline::
	msgbox MossdeepCity_Text_RockDecline, MSGBOX_DEFAULT
	release
	end

MossdeepCity_EventScript_WomanReminder::
	msgbox MossdeepCity_Text_RockReminder, MSGBOX_DEFAULT
	release
	end

MossdeepCity_EventScript_WomanWitnessHint::
	msgbox MossdeepCity_Text_RockWitnessHint, MSGBOX_DEFAULT
	release
	end

@ The elder changes the subject: the carving is never explained.
MossdeepCity_EventScript_WomanReport::
	msgbox MossdeepCity_Text_RockReport, MSGBOX_DEFAULT
	closemessage
	checkitemspace ITEM_UNCOMMON_TOKEN, 2
	goto_if_eq VAR_RESULT, FALSE, MossdeepCity_EventScript_WomanNoRoom
	msgbox MossdeepCity_Text_RockReward, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_UNCOMMON_TOKEN, 2
	setvar VAR_MOSSDEEP_ROCK_QUEST, 4
	release
	end

MossdeepCity_EventScript_WomanNoRoom::
	msgbox MossdeepCity_Text_RockNoRoom, MSGBOX_DEFAULT
	release
	end

MossdeepCity_EventScript_WomanDone::
	msgbox MossdeepCity_Text_SpecialSpaceCenterRock, MSGBOX_DEFAULT
	release
	end

MossdeepCity_EventScript_WhiteRock::
	goto_if_eq VAR_MOSSDEEP_ROCK_QUEST, 1, MossdeepCity_EventScript_WhiteRockTribute
	goto_if_eq VAR_MOSSDEEP_ROCK_QUEST, 2, MossdeepCity_EventScript_WhiteRockCarving
	goto_if_eq VAR_MOSSDEEP_ROCK_QUEST, 3, MossdeepCity_EventScript_WhiteRockCarving
	goto_if_eq VAR_MOSSDEEP_ROCK_QUEST, 4, MossdeepCity_EventScript_WhiteRockCarving
	goto_if_eq VAR_MOSSDEEP_TOUR_QUEST, 1, MossdeepCity_EventScript_WhiteRockTour
	goto_if_eq VAR_MOSSDEEP_TOUR_QUEST, 2, MossdeepCity_EventScript_WhiteRockTour
	goto_if_eq VAR_MOSSDEEP_TOUR_QUEST, 3, MossdeepCity_EventScript_WhiteRockTour
	goto_if_eq VAR_MOSSDEEP_TOUR_QUEST, 4, MossdeepCity_EventScript_WhiteRockTour
	goto_if_eq VAR_MOSSDEEP_TOUR_QUEST, 5, MossdeepCity_EventScript_WhiteRockTour
	msgbox MossdeepCity_Text_ItsAWhiteRock, MSGBOX_SIGN
	end

MossdeepCity_EventScript_WhiteRockTour::
	goto_if_set FLAG_MOSSDEEP_TOUR_ROCK, MossdeepCity_EventScript_WhiteRockSign
	setflag FLAG_MOSSDEEP_TOUR_ROCK
	addvar VAR_MOSSDEEP_TOUR_QUEST, 1
	goto_if_eq VAR_MOSSDEEP_TOUR_QUEST, 6, MossdeepCity_EventScript_WhiteRockTourLast
	msgbox MossdeepCity_Text_TourRockNoted, MSGBOX_SIGN
	end

MossdeepCity_EventScript_WhiteRockTourLast::
	msgbox MossdeepCity_Text_TourAllNoted, MSGBOX_SIGN
	end

MossdeepCity_EventScript_WhiteRockSign::
	msgbox MossdeepCity_Text_ItsAWhiteRock, MSGBOX_SIGN
	end

MossdeepCity_EventScript_WhiteRockCarving::
	msgbox MossdeepCity_Text_RockCarving, MSGBOX_SIGN
	end

@ Quest 3 tribute: one egg, one shard, one token, offered at
@ the rock. Bag checks and take-aways happen before the
@ reveal dialogue. The egg is picked with the Oldale buyer
@ pattern (ChoosePartyMon / IsSelectedMonEgg /
@ RemoveSelectedPartyMon); the shard may be any of the six
@ types and is stashed in VAR_TEMP_1.
MossdeepCity_EventScript_WhiteRockTribute::
	lockall
	specialvar VAR_RESULT, CountPartyEggs
	goto_if_eq VAR_RESULT, 0, MossdeepCity_EventScript_WhiteRockNoEgg
	checkitem ITEM_COMMON_TOKEN
	goto_if_eq VAR_RESULT, FALSE, MossdeepCity_EventScript_WhiteRockNoToken
	checkitem ITEM_FIRE_SHARD
	goto_if_eq VAR_RESULT, TRUE, MossdeepCity_EventScript_WhiteRockShardFire
	checkitem ITEM_WATER_SHARD
	goto_if_eq VAR_RESULT, TRUE, MossdeepCity_EventScript_WhiteRockShardWater
	checkitem ITEM_THUNDER_SHARD
	goto_if_eq VAR_RESULT, TRUE, MossdeepCity_EventScript_WhiteRockShardThunder
	checkitem ITEM_LEAF_SHARD
	goto_if_eq VAR_RESULT, TRUE, MossdeepCity_EventScript_WhiteRockShardLeaf
	checkitem ITEM_MOON_SHARD
	goto_if_eq VAR_RESULT, TRUE, MossdeepCity_EventScript_WhiteRockShardMoon
	checkitem ITEM_SUN_SHARD
	goto_if_eq VAR_RESULT, TRUE, MossdeepCity_EventScript_WhiteRockShardSun
	goto MossdeepCity_EventScript_WhiteRockNoShard

MossdeepCity_EventScript_WhiteRockShardFire::
	setvar VAR_TEMP_1, ITEM_FIRE_SHARD
	goto MossdeepCity_EventScript_WhiteRockShardChosen

MossdeepCity_EventScript_WhiteRockShardWater::
	setvar VAR_TEMP_1, ITEM_WATER_SHARD
	goto MossdeepCity_EventScript_WhiteRockShardChosen

MossdeepCity_EventScript_WhiteRockShardThunder::
	setvar VAR_TEMP_1, ITEM_THUNDER_SHARD
	goto MossdeepCity_EventScript_WhiteRockShardChosen

MossdeepCity_EventScript_WhiteRockShardLeaf::
	setvar VAR_TEMP_1, ITEM_LEAF_SHARD
	goto MossdeepCity_EventScript_WhiteRockShardChosen

MossdeepCity_EventScript_WhiteRockShardMoon::
	setvar VAR_TEMP_1, ITEM_MOON_SHARD
	goto MossdeepCity_EventScript_WhiteRockShardChosen

MossdeepCity_EventScript_WhiteRockShardSun::
	setvar VAR_TEMP_1, ITEM_SUN_SHARD
	goto MossdeepCity_EventScript_WhiteRockShardChosen

MossdeepCity_EventScript_WhiteRockShardChosen::
	checkitemspace ITEM_UNCOMMON_TOKEN, 2
	goto_if_eq VAR_RESULT, FALSE, MossdeepCity_EventScript_WhiteRockNoRoom
	msgbox MossdeepCity_Text_RockChooseEgg, MSGBOX_DEFAULT
	special ChoosePartyMon
	goto_if_ge VAR_0x8004, PARTY_SIZE, MossdeepCity_EventScript_WhiteRockCancelled
	copyvar VAR_TEMP_2, VAR_0x8004
	special IsSelectedMonEgg
	goto_if_eq VAR_RESULT, FALSE, MossdeepCity_EventScript_WhiteRockNotEgg
	getpartysize
	goto_if_eq VAR_RESULT, 1, MossdeepCity_EventScript_WhiteRockOnlyMon
	copyvar VAR_0x8004, VAR_TEMP_2
	special RemoveSelectedPartyMon
	removeitem VAR_TEMP_1
	removeitem ITEM_COMMON_TOKEN
	playse SE_PIN
	applymovement LOCALID_PLAYER, Common_Movement_ExclamationMark
	waitmovement 0
	delay 20
	msgbox MossdeepCity_Text_RockCarvingReveal, MSGBOX_DEFAULT
	setvar VAR_MOSSDEEP_ROCK_QUEST, 2
	releaseall
	end

MossdeepCity_EventScript_WhiteRockNoEgg::
	msgbox MossdeepCity_Text_RockNoEgg, MSGBOX_DEFAULT
	releaseall
	end

MossdeepCity_EventScript_WhiteRockNoToken::
	msgbox MossdeepCity_Text_RockNoToken, MSGBOX_DEFAULT
	releaseall
	end

MossdeepCity_EventScript_WhiteRockNoShard::
	msgbox MossdeepCity_Text_RockNoShard, MSGBOX_DEFAULT
	releaseall
	end

MossdeepCity_EventScript_WhiteRockNoRoom::
	msgbox MossdeepCity_Text_RockNoRoom, MSGBOX_DEFAULT
	releaseall
	end

MossdeepCity_EventScript_WhiteRockCancelled::
	msgbox MossdeepCity_Text_RockCancelled, MSGBOX_DEFAULT
	releaseall
	end

MossdeepCity_EventScript_WhiteRockNotEgg::
	msgbox MossdeepCity_Text_RockNotEgg, MSGBOX_DEFAULT
	releaseall
	end

MossdeepCity_EventScript_WhiteRockOnlyMon::
	msgbox MossdeepCity_Text_RockOnlyMon, MSGBOX_DEFAULT
	releaseall
	end

MossdeepCity_EventScript_GymSign::
	goto_if_eq VAR_MOSSDEEP_TOUR_QUEST, 1, MossdeepCity_EventScript_GymSignTour
	goto_if_eq VAR_MOSSDEEP_TOUR_QUEST, 2, MossdeepCity_EventScript_GymSignTour
	goto_if_eq VAR_MOSSDEEP_TOUR_QUEST, 3, MossdeepCity_EventScript_GymSignTour
	goto_if_eq VAR_MOSSDEEP_TOUR_QUEST, 4, MossdeepCity_EventScript_GymSignTour
	goto_if_eq VAR_MOSSDEEP_TOUR_QUEST, 5, MossdeepCity_EventScript_GymSignTour
	msgbox MossdeepCity_Text_GymSign, MSGBOX_SIGN
	end

MossdeepCity_EventScript_GymSignTour::
	goto_if_set FLAG_MOSSDEEP_TOUR_GYM, MossdeepCity_EventScript_GymSignNormal
	setflag FLAG_MOSSDEEP_TOUR_GYM
	addvar VAR_MOSSDEEP_TOUR_QUEST, 1
	goto_if_eq VAR_MOSSDEEP_TOUR_QUEST, 6, MossdeepCity_EventScript_GymSignTourLast
	msgbox MossdeepCity_Text_TourGymNoted, MSGBOX_SIGN
	end

MossdeepCity_EventScript_GymSignTourLast::
	msgbox MossdeepCity_Text_TourAllNoted, MSGBOX_SIGN
	end

MossdeepCity_EventScript_GymSignNormal::
	msgbox MossdeepCity_Text_GymSign, MSGBOX_SIGN
	end

MossdeepCity_EventScript_CitySign::
	goto_if_eq VAR_MOSSDEEP_TOUR_QUEST, 1, MossdeepCity_EventScript_CitySignTour
	goto_if_eq VAR_MOSSDEEP_TOUR_QUEST, 2, MossdeepCity_EventScript_CitySignTour
	goto_if_eq VAR_MOSSDEEP_TOUR_QUEST, 3, MossdeepCity_EventScript_CitySignTour
	goto_if_eq VAR_MOSSDEEP_TOUR_QUEST, 4, MossdeepCity_EventScript_CitySignTour
	goto_if_eq VAR_MOSSDEEP_TOUR_QUEST, 5, MossdeepCity_EventScript_CitySignTour
	msgbox MossdeepCity_Text_CitySign, MSGBOX_SIGN
	end

MossdeepCity_EventScript_CitySignTour::
	goto_if_set FLAG_MOSSDEEP_TOUR_CITY, MossdeepCity_EventScript_CitySignNormal
	setflag FLAG_MOSSDEEP_TOUR_CITY
	addvar VAR_MOSSDEEP_TOUR_QUEST, 1
	goto_if_eq VAR_MOSSDEEP_TOUR_QUEST, 6, MossdeepCity_EventScript_CitySignTourLast
	msgbox MossdeepCity_Text_TourCityNoted, MSGBOX_SIGN
	end

MossdeepCity_EventScript_CitySignTourLast::
	msgbox MossdeepCity_Text_TourAllNoted, MSGBOX_SIGN
	end

MossdeepCity_EventScript_CitySignNormal::
	msgbox MossdeepCity_Text_CitySign, MSGBOX_SIGN
	end

MossdeepCity_EventScript_RocketSign::
	goto_if_eq VAR_MOSSDEEP_TOUR_QUEST, 1, MossdeepCity_EventScript_RocketSignTour
	goto_if_eq VAR_MOSSDEEP_TOUR_QUEST, 2, MossdeepCity_EventScript_RocketSignTour
	goto_if_eq VAR_MOSSDEEP_TOUR_QUEST, 3, MossdeepCity_EventScript_RocketSignTour
	goto_if_eq VAR_MOSSDEEP_TOUR_QUEST, 4, MossdeepCity_EventScript_RocketSignTour
	goto_if_eq VAR_MOSSDEEP_TOUR_QUEST, 5, MossdeepCity_EventScript_RocketSignTour
	msgbox MossdeepCity_Text_RocketSign, MSGBOX_SIGN
	end

MossdeepCity_EventScript_RocketSignTour::
	goto_if_set FLAG_MOSSDEEP_TOUR_ROCKET, MossdeepCity_EventScript_RocketSignNormal
	setflag FLAG_MOSSDEEP_TOUR_ROCKET
	addvar VAR_MOSSDEEP_TOUR_QUEST, 1
	goto_if_eq VAR_MOSSDEEP_TOUR_QUEST, 6, MossdeepCity_EventScript_RocketSignTourLast
	msgbox MossdeepCity_Text_TourRocketNoted, MSGBOX_SIGN
	end

MossdeepCity_EventScript_RocketSignTourLast::
	msgbox MossdeepCity_Text_TourAllNoted, MSGBOX_SIGN
	end

MossdeepCity_EventScript_RocketSignNormal::
	msgbox MossdeepCity_Text_RocketSign, MSGBOX_SIGN
	end

MossdeepCity_EventScript_SpaceCenterSign::
	goto_if_eq VAR_MOSSDEEP_TOUR_QUEST, 1, MossdeepCity_EventScript_SpaceCenterSignTour
	goto_if_eq VAR_MOSSDEEP_TOUR_QUEST, 2, MossdeepCity_EventScript_SpaceCenterSignTour
	goto_if_eq VAR_MOSSDEEP_TOUR_QUEST, 3, MossdeepCity_EventScript_SpaceCenterSignTour
	goto_if_eq VAR_MOSSDEEP_TOUR_QUEST, 4, MossdeepCity_EventScript_SpaceCenterSignTour
	goto_if_eq VAR_MOSSDEEP_TOUR_QUEST, 5, MossdeepCity_EventScript_SpaceCenterSignTour
	msgbox MossdeepCity_Text_SpaceCenterSign, MSGBOX_SIGN
	end

MossdeepCity_EventScript_SpaceCenterSignTour::
	goto_if_set FLAG_MOSSDEEP_TOUR_CENTER, MossdeepCity_EventScript_SpaceCenterSignNormal
	setflag FLAG_MOSSDEEP_TOUR_CENTER
	addvar VAR_MOSSDEEP_TOUR_QUEST, 1
	goto_if_eq VAR_MOSSDEEP_TOUR_QUEST, 6, MossdeepCity_EventScript_SpaceCenterSignTourLast
	msgbox MossdeepCity_Text_TourCenterNoted, MSGBOX_SIGN
	end

MossdeepCity_EventScript_SpaceCenterSignTourLast::
	msgbox MossdeepCity_Text_TourAllNoted, MSGBOX_SIGN
	end

MossdeepCity_EventScript_SpaceCenterSignNormal::
	msgbox MossdeepCity_Text_SpaceCenterSign, MSGBOX_SIGN
	end

MossdeepCity_EventScript_VisitedMossdeep::
	setflag FLAG_VISITED_MOSSDEEP_CITY
	setvar VAR_TEMP_1, 1
	end

MossdeepCity_EventScript_TeamMagmaEnterSpaceCenter::
	lockall
	applymovement LOCALID_MOSSDEEP_MAXIE, MossdeepCity_Movement_MaxieGestureToSpaceCenter
	waitmovement 0
	applymovement LOCALID_MOSSDEEP_GRUNT_1, MossdeepCity_Movement_GruntFaceSpaceCenter
	applymovement LOCALID_MOSSDEEP_GRUNT_2, MossdeepCity_Movement_GruntFaceSpaceCenter
	applymovement LOCALID_MOSSDEEP_GRUNT_3, MossdeepCity_Movement_GruntFaceSpaceCenter
	applymovement LOCALID_MOSSDEEP_GRUNT_4, MossdeepCity_Movement_GruntFaceSpaceCenter
	waitmovement 0
	applymovement LOCALID_MOSSDEEP_MAXIE, MossdeepCity_Movement_MaxieEnterSpaceCenter
	applymovement LOCALID_MOSSDEEP_GRUNT_1, MossdeepCity_Movement_Grunt1EnterSpaceCenter
	applymovement LOCALID_MOSSDEEP_GRUNT_2, MossdeepCity_Movement_Grunt2EnterSpaceCenter
	applymovement LOCALID_MOSSDEEP_GRUNT_3, MossdeepCity_Movement_Grunt3EnterSpaceCenter
	applymovement LOCALID_MOSSDEEP_GRUNT_4, MossdeepCity_Movement_Grunt4EnterSpaceCenter
	waitmovement 0
	removeobject LOCALID_MOSSDEEP_MAXIE
	removeobject LOCALID_MOSSDEEP_GRUNT_1
	removeobject LOCALID_MOSSDEEP_GRUNT_2
	removeobject LOCALID_MOSSDEEP_GRUNT_3
	removeobject LOCALID_MOSSDEEP_GRUNT_4
	delay 30
	setvar VAR_MOSSDEEP_CITY_STATE, 2
	setflag FLAG_HIDE_MOSSDEEP_CITY_TEAM_MAGMA
	releaseall
	end

MossdeepCity_Movement_MaxieGestureToSpaceCenter:
	delay_16
	face_right
	delay_16
	delay_16
	delay_16
	delay_16
	face_left
	delay_16
	delay_16
	step_end

MossdeepCity_Movement_GruntFaceSpaceCenter:
	face_right
	delay_16
	delay_16
	delay_16
	step_end

MossdeepCity_Movement_MaxieEnterSpaceCenter:
	walk_down
	walk_right
	walk_right
	walk_down
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

MossdeepCity_Movement_Grunt1EnterSpaceCenter:
	delay_16
	delay_8
	walk_down
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_down
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

MossdeepCity_Movement_Grunt2EnterSpaceCenter:
	delay_16
	delay_8
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_down
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

MossdeepCity_Movement_Grunt3EnterSpaceCenter:
	delay_16
	delay_8
	walk_down
	walk_right
	walk_right
	walk_right
	walk_down
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

MossdeepCity_Movement_Grunt4EnterSpaceCenter:
	delay_16
	delay_8
	walk_right
	walk_right
	walk_right
	walk_down
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

MossdeepCity_EventScript_Man::
	lock
	faceplayer
	msgbox MossdeepCity_Text_SurfExhilarating, MSGBOX_DEFAULT
	applymovement VAR_LAST_TALKED, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

MossdeepCity_EventScript_KingsRockBoy::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_KINGS_ROCK, MossdeepCity_EventScript_ReceivedKingsRock
	msgbox MossdeepCity_Text_WantKingsRockStevenGaveMe, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MossdeepCity_EventScript_DeclineKingsRock
	msgbox MossdeepCity_Text_YouCanKeepIt, MSGBOX_DEFAULT
	giveitem ITEM_KINGS_ROCK
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_KINGS_ROCK
	release
	end

MossdeepCity_EventScript_ReceivedKingsRock::
	msgbox MossdeepCity_Text_StevensHouseOverThere, MSGBOX_DEFAULT
	release
	end

MossdeepCity_EventScript_DeclineKingsRock::
	msgbox MossdeepCity_Text_WhatToDoWithWeirdRock, MSGBOX_DEFAULT
	release
	end

MossdeepCity_EventScript_BlackBelt::
	msgbox MossdeepCity_Text_SootopolisNewGymLeader, MSGBOX_NPC
	end

MossdeepCity_EventScript_Scott::
	lock
	faceplayer
	msgbox MossdeepCity_Text_ScottSomethingWrongWithTown, MSGBOX_DEFAULT
	closemessage
	call_if_eq VAR_FACING, DIR_NORTH, MossdeepCity_EventScript_ScottExitNorth
	call_if_eq VAR_FACING, DIR_EAST, MossdeepCity_EventScript_ScottExitEast
	addvar VAR_SCOTT_STATE, 1
	removeobject LOCALID_MOSSDEEP_SCOTT
	release
	end

MossdeepCity_EventScript_ScottExitNorth::
	applymovement LOCALID_PLAYER, MossdeepCity_Movement_PlayerWatchScottExit
	applymovement LOCALID_MOSSDEEP_SCOTT, MossdeepCity_Movement_ScottExitNorth
	waitmovement 0
	return

MossdeepCity_EventScript_ScottExitEast::
	applymovement LOCALID_PLAYER, MossdeepCity_Movement_PlayerWatchScottExit
	applymovement LOCALID_MOSSDEEP_SCOTT, MossdeepCity_Movement_ScottExitEast
	waitmovement 0
	return

MossdeepCity_Movement_PlayerWatchScottExit:
	delay_16
	delay_16
	walk_in_place_faster_left
	step_end

MossdeepCity_Movement_ScottExitNorth:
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

MossdeepCity_Movement_ScottExitEast:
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

MossdeepCity_Text_WantKingsRockStevenGaveMe:
	.string "I got this from STEVEN, but I don't\n"
	.string "know what it's good for.\p"
	.string "I think it's called KING'S ROCK.\n"
	.string "Do you want it?$"

MossdeepCity_Text_YouCanKeepIt:
	.string "Why would you want it?\n"
	.string "You're weird.\p"
	.string "You can keep it, but keep it a secret\n"
	.string "from STEVEN.$"

MossdeepCity_Text_StevensHouseOverThere:
	.string "STEVEN's house is right over there!$"

MossdeepCity_Text_WhatToDoWithWeirdRock:
	.string "Yeah, you think so, too! What are you\n"
	.string "supposed to do with some weird rock?$"

MossdeepCity_Text_WailmerWatching:
	.string "Around MOSSDEEP, you can see wild\n"
	.string "WAILMER.\p"
	.string "It's called, uh…\n"
	.string "What was it now…\p"
	.string "WAI, WAI, WAI…\p"
	.string "WAILMER watching!$"

MossdeepCity_Text_SpaceCenterReceivedLetter:
	.string "The island's SPACE CENTER has been\n"
	.string "launching huge rockets.\p"
	.string "There's been some kind of an uproar\n"
	.string "over a letter they received recently.$"

MossdeepCity_Text_SpaceCenterLaunchingRockets:
	.string "The island's SPACE CENTER has been\n"
	.string "launching huge rockets.$"

MossdeepCity_Text_MossdeepTargetedByMagma:
	.string "I heard from a SAILOR buddy that\n"
	.string "TEAM AQUA set up shop in LILYCOVE.\p"
	.string "I also heard that someone came along\n"
	.string "and wiped the floor with them!\p"
	.string "But MOSSDEEP here's been targeted\n"
	.string "by that TEAM MAGMA.\p"
	.string "If you want to know what they're up to,\n"
	.string "go visit the SPACE CENTER.$"

MossdeepCity_Text_FeelReliefOnLand:
	.string "I'm a SAILOR, so the sea's obviously\n"
	.string "more important to me.\p"
	.string "But you know? When I get back on land\n"
	.string "after a long voyage, I do feel relief!$"

MossdeepCity_Text_NiceIfWorldCoveredByFlowers:
	.string "Wouldn't it be nice?\p"
	.string "If the whole world was covered in\n"
	.string "plants and flowers like this island?$"

MossdeepCity_Text_LifeNeedsSeaToLive:
	.string "All life needs the sea to live, even\n"
	.string "though it makes its home on the land.\p"
	.string "Life, having run its course, becomes\n"
	.string "soil and returns to the land.\p"
	.string "And the sea is always connected to\n"
	.string "the land.\p"
	.string "Yes, like the very shoreline here.$"

MossdeepCity_Text_SurfExhilarating:
	.string "A voyage on a ship is fine.\p"
	.string "But crossing the sea with POKéMON\n"
	.string "using SURF…\p"
	.string "Now that's an exhilarating trip!\n"
	.string "Wouldn't you agree, youngster?$"

MossdeepCity_Text_SpecialSpaceCenterRock:
	.string "This rock has a special meaning to\n"
	.string "the people at the SPACE CENTER.\p"
	.string "They put it here as their wish for\n"
	.string "their rockets to fly safely.\p"
	.string "When you make a wish, what do you use?\n"
	.string "Do you wish upon a star?\p"
	.string "I use a wish tag to make it happen.\n"
	.string "That's what I do.$"

MossdeepCity_Text_ItsAWhiteRock:
	.string "It's a white rock.$"

MossdeepCity_Text_GymSign:
	.string "MOSSDEEP CITY POKéMON GYM\n"
	.string "LEADERS: LIZA & TATE\p"
	.string "“The mystic combination!”$"

MossdeepCity_Text_CitySign:
	.string "MOSSDEEP CITY\n"
	.string "“Our slogan: Cherish POKéMON!”$"

MossdeepCity_Text_SpaceCenterSign:
	.string "MOSSDEEP SPACE CENTER\n"
	.string "“The closest place to space.”$"

MossdeepCity_Text_ScottSomethingWrongWithTown:
	.string "SCOTT: {PLAYER}{KUN}, feeling good?\n"
	.string "I'm doing great!\p"
	.string "I'd heard MOSSDEEP's GYM LEADER is\n"
	.string "pretty strong, so I decided to come\l"
	.string "take a look-see for myself.\p"
	.string "But there's something wrong about\n"
	.string "this town.\p"
	.string "People are going on about a warning\n"
	.string "letter and the SPACE CENTER…\p"
	.string "I don't think it concerns me in any\n"
	.string "way, though.$"

MossdeepCity_Text_SootopolisNewGymLeader:
	.string "Ahh… It feels great letting the waves\n"
	.string "wash over my feet…\p"
	.string "Speaking of the waves, you know that\n"
	.string "island city SOOTOPOLIS?\p"
	.string "I think the GYM there had a new\n"
	.string "LEADER come in.\p"
	.string "People tell me the new LEADER once\n"
	.string "mentored WALLACE.$"

@ ---------------------------------------------------------------------------
@ MOSSDEEP STORY QUEST 2 - The Mind Reader
@ (VAR_MOSSDEEP_MIND_QUEST: 0 not offered, 1 active (round
@ 1), 2 round 1 passed (round 2 offered), 3 done).
@ Giver: a psychic on the pier (south boardwalk, 37,28).
@ She states three facts about the player's own party; the
@ player answers YES/NO, and the game checks the answer
@ against the truth (CountPartyEggs / ScriptGetPartyMonSpecies
@ on the lead slot / getpartysize). Score lives in VAR_TEMP_2
@ for the one sitting; 3 out of 3 completes the quest.
@ ---------------------------------------------------------------------------
MossdeepCity_EventScript_Psychic::
	lock
	faceplayer
	goto_if_eq VAR_MOSSDEEP_MIND_QUEST, 3, MossdeepCity_EventScript_PsychicDone
	goto_if_eq VAR_MOSSDEEP_MIND_QUEST, 2, MossdeepCity_EventScript_PsychicRound2Offer
	goto_if_eq VAR_MOSSDEEP_MIND_QUEST, 1, MossdeepCity_EventScript_PsychicReading
	goto MossdeepCity_EventScript_PsychicOffer
	end

MossdeepCity_EventScript_PsychicOffer::
	msgbox MossdeepCity_Text_PsychicOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MossdeepCity_EventScript_PsychicDecline
	setvar VAR_MOSSDEEP_MIND_QUEST, 1
	goto MossdeepCity_EventScript_PsychicReading
	end

MossdeepCity_EventScript_PsychicDecline::
	msgbox MossdeepCity_Text_PsychicDecline, MSGBOX_DEFAULT
	release
	end

MossdeepCity_EventScript_PsychicDone::
	msgbox MossdeepCity_Text_PsychicDone, MSGBOX_DEFAULT
	release
	end

MossdeepCity_EventScript_PsychicReading::
	setvar VAR_TEMP_2, 0
	applymovement LOCALID_MOSSDEEP_PSYCHIC, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	playse SE_SELECT
	delay 30
	bufferpartymonnick STR_VAR_1, 0
	setvar VAR_0x8004, 0
	specialvar VAR_RESULT, ScriptGetPartyMonSpecies
	goto_if_eq VAR_RESULT, SPECIES_EGG, MossdeepCity_EventScript_PsychicLeadEgg
	msgbox MossdeepCity_Text_PsychicLeadMon, MSGBOX_DEFAULT
	goto MossdeepCity_EventScript_PsychicQuestion1

MossdeepCity_EventScript_PsychicLeadEgg::
	msgbox MossdeepCity_Text_PsychicLeadEgg, MSGBOX_DEFAULT
	goto MossdeepCity_EventScript_PsychicQuestion1

@ Q1: truth = party holds an egg.
MossdeepCity_EventScript_PsychicQuestion1::
	specialvar VAR_RESULT, CountPartyEggs
	goto_if_eq VAR_RESULT, 0, MossdeepCity_EventScript_PsychicQ1False
	setvar VAR_TEMP_1, 1
	goto MossdeepCity_EventScript_PsychicQ1Ask

MossdeepCity_EventScript_PsychicQ1False::
	setvar VAR_TEMP_1, 0

MossdeepCity_EventScript_PsychicQ1Ask::
	msgbox MossdeepCity_Text_PsychicQ1, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, MossdeepCity_EventScript_PsychicQ1Yes
	goto_if_eq VAR_TEMP_1, 0, MossdeepCity_EventScript_PsychicQ1Right
	goto MossdeepCity_EventScript_PsychicQ1Wrong

MossdeepCity_EventScript_PsychicQ1Yes::
	goto_if_eq VAR_TEMP_1, 1, MossdeepCity_EventScript_PsychicQ1Right
	goto MossdeepCity_EventScript_PsychicQ1Wrong

MossdeepCity_EventScript_PsychicQ1Right::
	addvar VAR_TEMP_2, 1

MossdeepCity_EventScript_PsychicQ1Wrong::
	goto MossdeepCity_EventScript_PsychicQuestion2

@ Q2: truth = lead mon has hatched (lead species is not an egg).
MossdeepCity_EventScript_PsychicQuestion2::
	setvar VAR_0x8004, 0
	specialvar VAR_RESULT, ScriptGetPartyMonSpecies
	goto_if_eq VAR_RESULT, SPECIES_EGG, MossdeepCity_EventScript_PsychicQ2False
	setvar VAR_TEMP_1, 1
	goto MossdeepCity_EventScript_PsychicQ2Ask

MossdeepCity_EventScript_PsychicQ2False::
	setvar VAR_TEMP_1, 0

MossdeepCity_EventScript_PsychicQ2Ask::
	msgbox MossdeepCity_Text_PsychicQ2, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, MossdeepCity_EventScript_PsychicQ2Yes
	goto_if_eq VAR_TEMP_1, 0, MossdeepCity_EventScript_PsychicQ2Right
	goto MossdeepCity_EventScript_PsychicQ2Wrong

MossdeepCity_EventScript_PsychicQ2Yes::
	goto_if_eq VAR_TEMP_1, 1, MossdeepCity_EventScript_PsychicQ2Right
	goto MossdeepCity_EventScript_PsychicQ2Wrong

MossdeepCity_EventScript_PsychicQ2Right::
	addvar VAR_TEMP_2, 1

MossdeepCity_EventScript_PsychicQ2Wrong::
	goto MossdeepCity_EventScript_PsychicQuestion3

@ Q3: truth = party holds three or more Pokemon.
MossdeepCity_EventScript_PsychicQuestion3::
	getpartysize
	goto_if_ge VAR_RESULT, 3, MossdeepCity_EventScript_PsychicQ3True
	setvar VAR_TEMP_1, 0
	goto MossdeepCity_EventScript_PsychicQ3Ask

MossdeepCity_EventScript_PsychicQ3True::
	setvar VAR_TEMP_1, 1

MossdeepCity_EventScript_PsychicQ3Ask::
	msgbox MossdeepCity_Text_PsychicQ3, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, MossdeepCity_EventScript_PsychicQ3Yes
	goto_if_eq VAR_TEMP_1, 0, MossdeepCity_EventScript_PsychicQ3Right
	goto MossdeepCity_EventScript_PsychicQ3Wrong

MossdeepCity_EventScript_PsychicQ3Yes::
	goto_if_eq VAR_TEMP_1, 1, MossdeepCity_EventScript_PsychicQ3Right
	goto MossdeepCity_EventScript_PsychicQ3Wrong

MossdeepCity_EventScript_PsychicQ3Right::
	addvar VAR_TEMP_2, 1

MossdeepCity_EventScript_PsychicQ3Wrong::
	goto MossdeepCity_EventScript_PsychicFinish

MossdeepCity_EventScript_PsychicFinish::
	applymovement LOCALID_MOSSDEEP_PSYCHIC, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	goto_if_eq VAR_TEMP_2, 3, MossdeepCity_EventScript_PsychicReward
	msgbox MossdeepCity_Text_PsychicFail, MSGBOX_DEFAULT
	release
	end

MossdeepCity_EventScript_PsychicReward::
	msgbox MossdeepCity_Text_PsychicAllThree, MSGBOX_DEFAULT
	closemessage
	checkitemspace ITEM_UNCOMMON_TOKEN
	goto_if_eq VAR_RESULT, FALSE, MossdeepCity_EventScript_PsychicNoRoom
	msgbox MossdeepCity_Text_PsychicReward, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_UNCOMMON_TOKEN
	setvar VAR_MOSSDEEP_MIND_QUEST, 2
	msgbox MossdeepCity_Text_PsychicRound2Offer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MossdeepCity_EventScript_PsychicRound2Decline
	goto MossdeepCity_EventScript_PsychicRound2
	end

MossdeepCity_EventScript_PsychicRound2Decline::
	msgbox MossdeepCity_Text_PsychicRound2Decline, MSGBOX_DEFAULT
	release
	end

MossdeepCity_EventScript_PsychicRound2Offer::
	msgbox MossdeepCity_Text_PsychicRound2Offer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MossdeepCity_EventScript_PsychicRound2Decline
	goto MossdeepCity_EventScript_PsychicRound2
	end

@ Round 2 - a deeper reading. Three harder facts about the
@ player's own party: heaviest mon over 50 kg
@ (GetHeaviestPartyMonWeight stores hectograms in
@ VAR_0x8005), lead friendship score 5+ (GetLeadMonFriendship
@ returns 0-6; 5 means friendship 200+), two or more hatched
@ mons (CountPartyNonEggMons). Score again in VAR_TEMP_2.
MossdeepCity_EventScript_PsychicRound2::
	setvar VAR_TEMP_2, 0
	applymovement LOCALID_MOSSDEEP_PSYCHIC, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	playse SE_SELECT
	delay 30
	goto MossdeepCity_EventScript_PsychicQuestion4

@ Q4: truth = heaviest party mon weighs 50 kg or more.
MossdeepCity_EventScript_PsychicQuestion4::
	special GetHeaviestPartyMonWeight
	goto_if_ge VAR_0x8005, 500, MossdeepCity_EventScript_PsychicQ4True
	setvar VAR_TEMP_1, 0
	goto MossdeepCity_EventScript_PsychicQ4Ask

MossdeepCity_EventScript_PsychicQ4True::
	setvar VAR_TEMP_1, 1

MossdeepCity_EventScript_PsychicQ4Ask::
	msgbox MossdeepCity_Text_PsychicQ4, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, MossdeepCity_EventScript_PsychicQ4Yes
	goto_if_eq VAR_TEMP_1, 0, MossdeepCity_EventScript_PsychicQ4Right
	goto MossdeepCity_EventScript_PsychicQ4Wrong

MossdeepCity_EventScript_PsychicQ4Yes::
	goto_if_eq VAR_TEMP_1, 1, MossdeepCity_EventScript_PsychicQ4Right
	goto MossdeepCity_EventScript_PsychicQ4Wrong

MossdeepCity_EventScript_PsychicQ4Right::
	addvar VAR_TEMP_2, 1

MossdeepCity_EventScript_PsychicQ4Wrong::
	goto MossdeepCity_EventScript_PsychicQuestion5

@ Q5: truth = lead mon trusts the player completely
@ (friendship score 5 or higher, i.e. 200+).
MossdeepCity_EventScript_PsychicQuestion5::
	specialvar VAR_RESULT, GetLeadMonFriendship
	goto_if_ge VAR_RESULT, 5, MossdeepCity_EventScript_PsychicQ5True
	setvar VAR_TEMP_1, 0
	goto MossdeepCity_EventScript_PsychicQ5Ask

MossdeepCity_EventScript_PsychicQ5True::
	setvar VAR_TEMP_1, 1

MossdeepCity_EventScript_PsychicQ5Ask::
	msgbox MossdeepCity_Text_PsychicQ5, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, MossdeepCity_EventScript_PsychicQ5Yes
	goto_if_eq VAR_TEMP_1, 0, MossdeepCity_EventScript_PsychicQ5Right
	goto MossdeepCity_EventScript_PsychicQ5Wrong

MossdeepCity_EventScript_PsychicQ5Yes::
	goto_if_eq VAR_TEMP_1, 1, MossdeepCity_EventScript_PsychicQ5Right
	goto MossdeepCity_EventScript_PsychicQ5Wrong

MossdeepCity_EventScript_PsychicQ5Right::
	addvar VAR_TEMP_2, 1

MossdeepCity_EventScript_PsychicQ5Wrong::
	goto MossdeepCity_EventScript_PsychicQuestion6

@ Q6: truth = party holds two or more hatched Pokemon.
MossdeepCity_EventScript_PsychicQuestion6::
	specialvar VAR_RESULT, CountPartyNonEggMons
	goto_if_ge VAR_RESULT, 2, MossdeepCity_EventScript_PsychicQ6True
	setvar VAR_TEMP_1, 0
	goto MossdeepCity_EventScript_PsychicQ6Ask

MossdeepCity_EventScript_PsychicQ6True::
	setvar VAR_TEMP_1, 1

MossdeepCity_EventScript_PsychicQ6Ask::
	msgbox MossdeepCity_Text_PsychicQ6, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, MossdeepCity_EventScript_PsychicQ6Yes
	goto_if_eq VAR_TEMP_1, 0, MossdeepCity_EventScript_PsychicQ6Right
	goto MossdeepCity_EventScript_PsychicQ6Wrong

MossdeepCity_EventScript_PsychicQ6Yes::
	goto_if_eq VAR_TEMP_1, 1, MossdeepCity_EventScript_PsychicQ6Right
	goto MossdeepCity_EventScript_PsychicQ6Wrong

MossdeepCity_EventScript_PsychicQ6Right::
	addvar VAR_TEMP_2, 1

MossdeepCity_EventScript_PsychicQ6Wrong::
	goto MossdeepCity_EventScript_PsychicFinish2

MossdeepCity_EventScript_PsychicFinish2::
	applymovement LOCALID_MOSSDEEP_PSYCHIC, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	goto_if_eq VAR_TEMP_2, 3, MossdeepCity_EventScript_PsychicReward2
	msgbox MossdeepCity_Text_PsychicFail, MSGBOX_DEFAULT
	release
	end

MossdeepCity_EventScript_PsychicReward2::
	msgbox MossdeepCity_Text_PsychicAllSix, MSGBOX_DEFAULT
	closemessage
	checkitemspace ITEM_UNCOMMON_TOKEN
	goto_if_eq VAR_RESULT, FALSE, MossdeepCity_EventScript_PsychicNoRoom
	msgbox MossdeepCity_Text_PsychicReward2, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_UNCOMMON_TOKEN
	setvar VAR_MOSSDEEP_MIND_QUEST, 3
	bufferpartymonnick STR_VAR_1, 0
	checkplayergender
	call_if_eq VAR_RESULT, MALE, MossdeepCity_EventScript_PsychicMayTrace
	call_if_eq VAR_RESULT, FEMALE, MossdeepCity_EventScript_PsychicBrendanTrace
	release
	end

MossdeepCity_EventScript_PsychicMayTrace::
	msgbox MossdeepCity_Text_PsychicMayTrace, MSGBOX_DEFAULT
	return

MossdeepCity_EventScript_PsychicBrendanTrace::
	msgbox MossdeepCity_Text_PsychicBrendanTrace, MSGBOX_DEFAULT
	return

MossdeepCity_EventScript_PsychicNoRoom::
	msgbox MossdeepCity_Text_PsychicNoRoom, MSGBOX_DEFAULT
	release
	end

MossdeepCity_Text_PsychicOffer:
	.string "You. Yes, you.\n"
	.string "I can read your mind.\p"
	.string "Three questions about your\n"
	.string "own team. Answer true.\p"
	.string "Get all three right, and\n"
	.string "I'll pay you in TOKENS.$"

MossdeepCity_Text_PsychicDecline:
	.string "Suit yourself.\n"
	.string "Your mind is loud, though.$"

MossdeepCity_Text_PsychicDone:
	.string "Your mind is quiet now.\n"
	.string "Come sit by the sea anytime.$"

MossdeepCity_Text_PsychicLeadMon:
	.string "Your lead is {STR_VAR_1}.\n"
	.string "I can see it clearly.$"

MossdeepCity_Text_PsychicLeadEgg:
	.string "Your lead is still an egg.\n"
	.string "Warm. Waiting. I feel it.$"

MossdeepCity_Text_PsychicQ1:
	.string "You carry an egg with you\n"
	.string "right now. Am I right?$"

MossdeepCity_Text_PsychicQ2:
	.string "Your lead has hatched.\n"
	.string "It walks beside you. True?$"

MossdeepCity_Text_PsychicQ3:
	.string "Three or more POKéMON\n"
	.string "travel with you. Yes?$"

MossdeepCity_Text_PsychicFail:
	.string "Something blocks me.\n"
	.string "Come back and try again.$"

MossdeepCity_Text_PsychicAllThree:
	.string "Three for three.\n"
	.string "Your mind is an open book.$"

MossdeepCity_Text_PsychicReward:
	.string "Here - take one TOKEN.\n"
	.string "Round one is yours.$"

MossdeepCity_Text_PsychicRound2Offer:
	.string "A deeper reading, then.\n"
	.string "Three more questions.\p"
	.string "Same deal. Get them all,\n"
	.string "and I'll pay you again.$"

MossdeepCity_Text_PsychicRound2Decline:
	.string "The deep water waits.\n"
	.string "Come back anytime.$"

MossdeepCity_Text_PsychicQ4:
	.string "Your heaviest POKéMON weighs\n"
	.string "over fifty kilos. True?$"

MossdeepCity_Text_PsychicQ5:
	.string "Your lead trusts you\n"
	.string "completely. Am I right?$"

MossdeepCity_Text_PsychicQ6:
	.string "Two or more of your team\n"
	.string "are hatched. Yes?$"

MossdeepCity_Text_PsychicAllSix:
	.string "Three more, all true.\n"
	.string "Your mind holds nothing back.$"

MossdeepCity_Text_PsychicReward2:
	.string "Here - take one TOKEN.\n"
	.string "The deep mind pays well.$"

MossdeepCity_Text_PsychicNoRoom:
	.string "Your Bag is full!\n"
	.string "Make some room first.$"

MossdeepCity_Text_PsychicMayTrace:
	.string "One more thing...\n"
	.string "A girl came through here.\p"
	.string "She asked after a trainer\n"
	.string "with a {STR_VAR_1} of their own.\p"
	.string "She was hunting the rarest\n"
	.string "eggs. She never said why.$"

MossdeepCity_Text_PsychicBrendanTrace:
	.string "One more thing...\n"
	.string "A boy came through here.\p"
	.string "He asked after a trainer\n"
	.string "with a {STR_VAR_1} of their own.\p"
	.string "He was hunting the rarest\n"
	.string "eggs. He never said why.$"

MossdeepCity_Text_RockLocked:
	.string "This rock is older than the town.\n"
	.string "Come back after the GYM, child.$"

MossdeepCity_Text_RockOffer:
	.string "Child. This rock was here\n"
	.string "before MOSSDEEP had a name.\p"
	.string "Someone left an offering\n"
	.string "here once. Long ago.\p"
	.string "An egg, a shard, a token.\n"
	.string "Leave the same, will you?$"

MossdeepCity_Text_RockAccepted:
	.string "Good. The rock will know\n"
	.string "your name now. Go on.$"

MossdeepCity_Text_RockDecline:
	.string "As you like. The rock\n"
	.string "has waited this long.$"

MossdeepCity_Text_RockReminder:
	.string "The rock waits. An egg,\n"
	.string "a shard, and a token.$"

MossdeepCity_Text_RockWitnessHint:
	.string "Ask around. The SAILOR by\n"
	.string "the GYM was out that night.\p"
	.string "The woman by the MART knows\n"
	.string "the old stories. Then come back.$"

MossdeepCity_Text_SailorWitness:
	.string "The rock? Aye. I saw someone\n"
	.string "there, late at night.$"

MossdeepCity_Text_SailorWitnessMay:
	.string "A girl with red hair. She left\n"
	.string "an offering, same as you.\p"
	.string "She was gone before I could\n"
	.string "hail her.$"

MossdeepCity_Text_SailorWitnessBrendan:
	.string "A boy in a white hat. He left\n"
	.string "an offering, same as you.\p"
	.string "He was gone before I could\n"
	.string "hail him.$"

MossdeepCity_Text_SailorWitnessAlready:
	.string "Ask the lass by the MART.\n"
	.string "She knows the old stories.$"

MossdeepCity_Text_PokefanWitness:
	.string "My gran says the carving was\n"
	.string "always there.\p"
	.string "She says the moon eats the sun,\n"
	.string "now and then.\p"
	.string "And the town pretends\n"
	.string "not to see.$"

MossdeepCity_Text_PokefanWitnessAlready:
	.string "Ask the SAILOR by the GYM.\n"
	.string "He was out that night.$"

MossdeepCity_Text_RockNoEgg:
	.string "You carry no egg.\n"
	.string "The rock asks for one.$"

MossdeepCity_Text_RockNoShard:
	.string "You carry no shard.\n"
	.string "The rock asks for one.$"

MossdeepCity_Text_RockNoToken:
	.string "You carry no token.\n"
	.string "The rock asks for one.$"

MossdeepCity_Text_RockChooseEgg:
	.string "Choose the egg to offer.$"

MossdeepCity_Text_RockNotEgg:
	.string "That is no egg.\n"
	.string "Choose an egg.$"

MossdeepCity_Text_RockOnlyMon:
	.string "That is your only POKéMON.\n"
	.string "The rock will not take it.$"

MossdeepCity_Text_RockCancelled:
	.string "You step back from the rock.$"

MossdeepCity_Text_RockNoRoom:
	.string "Your Bag is full!\n"
	.string "Make some room first.$"

MossdeepCity_Text_RockCarvingReveal:
	.string "The offering sinks into\n"
	.string "the rock... and fades.\p"
	.string "A carving shows through:\n"
	.string "a moon swallowing the sun.$"

MossdeepCity_Text_RockCarving:
	.string "The white rock. A carving\n"
	.string "shows a moon eating the sun.$"

MossdeepCity_Text_RockReport:
	.string "A moon eating the sun?\n"
	.string "Hm. The tide did that.\p"
	.string "Old rock, old marks.\n"
	.string "Nothing to stare at.\p"
	.string "Did I tell you? The rockets\n"
	.string "fly safer this year.$"

MossdeepCity_Text_RockReward:
	.string "Here - take these TOKENS.\n"
	.string "The rock thanks you.$"

MossdeepCity_Text_TourGymNoted:
	.string "You note the GYM sign.\n"
	.string "One stop down.$"

MossdeepCity_Text_TourCenterNoted:
	.string "You note the CENTRE sign.\n"
	.string "One stop down.$"

MossdeepCity_Text_TourRockNoted:
	.string "You note the white rock.\n"
	.string "One stop down.$"

MossdeepCity_Text_TourAllNoted:
	.string "You note the last stop.\n"
	.string "That's all five. Report back.$"

MossdeepCity_Text_TourCityNoted:
	.string "You note the town sign.\n"
	.string "One stop down.$"

MossdeepCity_Text_TourRocketNoted:
	.string "You note the rocket.\n"
	.string "One stop down.$"

MossdeepCity_Text_RocketSign:
	.string "A rocket waits on the roof.\n"
	.string "It flies on a clear morning.$"

