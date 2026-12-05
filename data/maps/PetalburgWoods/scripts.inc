PetalburgWoods_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, PetalburgWoods_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, PetalburgWoods_OnFrame
	.byte 0

@ Reset the quest-marker gate on map entry. VAR_TEMP_3 is the
@ one-shot gate for the woods quest-marker script (same pattern
@ as OldaleTown). No other Woods script uses VAR_TEMP_3.
PetalburgWoods_OnTransition:
	setvar VAR_TEMP_3, 0
	end

PetalburgWoods_OnFrame:
	map_script_2 VAR_TEMP_3, 0, PetalburgWoods_EventScript_QuestMarker
	.2byte 0

PetalburgWoods_EventScript_DevonResearcherLeft::
	lockall
	call PetalburgWoods_EventScript_DevonResearcherIntro
	applymovement LOCALID_PETALBURG_WOODS_DEVON_EMPLOYEE, PetalburgWoods_Movement_DevonResearcherApproachPlayerLeft
	waitmovement 0
	msgbox PetalburgWoods_Text_HaveYouSeenShroomish, MSGBOX_DEFAULT
	closemessage
	playbgm MUS_ENCOUNTER_AQUA, FALSE
	applymovement LOCALID_PETALBURG_WOODS_GRUNT, PetalburgWoods_Movement_AquaEntrance
	waitmovement 0
	msgbox PetalburgWoods_Text_IWasGoingToAmbushYou, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PETALBURG_WOODS_GRUNT, PetalburgWoods_Movement_AquaApproachResearcherLeft
	waitmovement 0
	applymovement LOCALID_PETALBURG_WOODS_DEVON_EMPLOYEE, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox PetalburgWoods_Text_HandOverThosePapers, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PETALBURG_WOODS_DEVON_EMPLOYEE, PetalburgWoods_Movement_DevonResearcherFleeToPlayerLeft
	waitmovement 0
	msgbox PetalburgWoods_Text_YouHaveToHelpMe, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PETALBURG_WOODS_GRUNT, PetalburgWoods_Movement_AquaApproachPlayer
	waitmovement 0
	msgbox PetalburgWoods_Text_NoOneCrossesTeamAqua, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_GRUNT_PETALBURG_WOODS, PetalburgWoods_Text_YoureKiddingMe
	applymovement LOCALID_PETALBURG_WOODS_GRUNT, PetalburgWoods_Movement_AquaBackOff
	waitmovement 0
	call PetalburgWoods_EventScript_DevonResearcherPostBattle
	applymovement LOCALID_PLAYER, PetalburgWoods_Movement_WatchResearcherLeave
	applymovement LOCALID_PETALBURG_WOODS_DEVON_EMPLOYEE, PetalburgWoods_Movement_DevonResearcherExitLeft
	waitmovement 0
	goto PetalburgWoods_EventScript_RemoveDevonResearcher
	end

PetalburgWoods_EventScript_DevonResearcherRight::
	lockall
	call PetalburgWoods_EventScript_DevonResearcherIntro
	applymovement LOCALID_PETALBURG_WOODS_DEVON_EMPLOYEE, PetalburgWoods_Movement_DevonResearcherApproachPlayerRight
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox PetalburgWoods_Text_HaveYouSeenShroomish, MSGBOX_DEFAULT
	closemessage
	playbgm MUS_ENCOUNTER_AQUA, FALSE
	applymovement LOCALID_PETALBURG_WOODS_GRUNT, PetalburgWoods_Movement_AquaEntrance
	waitmovement 0
	msgbox PetalburgWoods_Text_IWasGoingToAmbushYou, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PETALBURG_WOODS_GRUNT, PetalburgWoods_Movement_AquaApproachResearcherRight
	waitmovement 0
	applymovement LOCALID_PETALBURG_WOODS_DEVON_EMPLOYEE, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox PetalburgWoods_Text_HandOverThosePapers, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PETALBURG_WOODS_DEVON_EMPLOYEE, PetalburgWoods_Movement_DevonResearcherFleeToPlayerRight
	waitmovement 0
	msgbox PetalburgWoods_Text_YouHaveToHelpMe, MSGBOX_DEFAULT
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox PetalburgWoods_Text_NoOneCrossesTeamAqua, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_GRUNT_PETALBURG_WOODS, PetalburgWoods_Text_YoureKiddingMe
	applymovement LOCALID_PETALBURG_WOODS_GRUNT, PetalburgWoods_Movement_AquaBackOff
	waitmovement 0
	call PetalburgWoods_EventScript_DevonResearcherPostBattle
	applymovement LOCALID_PLAYER, PetalburgWoods_Movement_WatchResearcherLeave
	applymovement LOCALID_PETALBURG_WOODS_DEVON_EMPLOYEE, PetalburgWoods_Movement_DevonResearcherExitRight
	waitmovement 0
	goto PetalburgWoods_EventScript_RemoveDevonResearcher
	end

PetalburgWoods_EventScript_DevonResearcherIntro::
	applymovement LOCALID_PETALBURG_WOODS_DEVON_EMPLOYEE, PetalburgWoods_Movement_DevonResearcherLookAround
	waitmovement 0
	msgbox PetalburgWoods_Text_NotAOneToBeFound, MSGBOX_DEFAULT
	closemessage
	return

PetalburgWoods_EventScript_DevonResearcherPostBattle::
	msgbox PetalburgWoods_Text_YouveGotSomeNerve, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PETALBURG_WOODS_GRUNT, PetalburgWoods_Movement_AquaRunAway
	waitmovement 0
	removeobject LOCALID_PETALBURG_WOODS_GRUNT
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox PetalburgWoods_Text_ThatWasAwfullyClose, MSGBOX_DEFAULT
	giveitem ITEM_GREAT_BALL
	goto_if_eq VAR_RESULT, FALSE, PetalburgWoods_EventScript_BagFull
	goto PetalburgWoods_EventScript_DevonResearcherFinish
	end

PetalburgWoods_EventScript_BagFull::
	msgbox PetalburgWoods_Text_YoureLoadedWithItems, MSGBOX_DEFAULT
	goto PetalburgWoods_EventScript_DevonResearcherFinish
	end

PetalburgWoods_EventScript_DevonResearcherFinish::
	msgbox PetalburgWoods_Text_TeamAquaAfterSomethingInRustboro, MSGBOX_DEFAULT
	applymovement LOCALID_PETALBURG_WOODS_DEVON_EMPLOYEE, PetalburgWoods_Movement_DevonResearcherStartExit
	waitmovement 0
	msgbox PetalburgWoods_Text_ICantBeWastingTime, MSGBOX_DEFAULT
	closemessage
	return

PetalburgWoods_EventScript_RemoveDevonResearcher::
	removeobject LOCALID_PETALBURG_WOODS_DEVON_EMPLOYEE
	setvar VAR_PETALBURG_WOODS_STATE, 1
	releaseall
	end

PetalburgWoods_Movement_DevonResearcherLookAround:
	face_up
	delay_16
	delay_4
	face_right
	delay_16
	delay_8
	face_left
	delay_16
	delay_8
	face_down
	delay_16
	face_right
	delay_16
	delay_8
	face_up
	delay_16
	step_end

PetalburgWoods_Movement_DevonResearcherExitLeft:
	walk_fast_right
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	step_end

PetalburgWoods_Movement_DevonResearcherApproachPlayerLeft:
	delay_16
	face_player
	walk_down
	walk_down
	step_end

PetalburgWoods_Movement_DevonResearcherApproachPlayerRight:
	delay_16
	face_player
	walk_down
	walk_down
	walk_down
	walk_in_place_faster_right
	step_end

PetalburgWoods_Movement_DevonResearcherExitRight:
	walk_fast_left
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	step_end

PetalburgWoods_Movement_WatchResearcherLeave:
	delay_16
	delay_16
	walk_in_place_faster_up
	step_end

PetalburgWoods_Movement_DevonResearcherFleeToPlayerLeft:
	walk_fast_right
	walk_fast_down
	walk_fast_down
	walk_fast_left
	walk_in_place_faster_up
	step_end

PetalburgWoods_Movement_DevonResearcherFleeToPlayerRight:
	walk_fast_down
	walk_fast_right
	walk_in_place_faster_up
	step_end

PetalburgWoods_Movement_DevonResearcherStartExit:
	walk_in_place_faster_down
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	face_up
	step_end

PetalburgWoods_Movement_AquaApproachResearcherLeft:
	walk_fast_down
	walk_fast_down
	step_end

PetalburgWoods_Movement_AquaBackOff:
	lock_facing_direction
	walk_up
	unlock_facing_direction
	step_end

PetalburgWoods_Movement_AquaRunAway:
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	delay_16
	delay_16
	step_end

PetalburgWoods_Movement_AquaApproachResearcherRight:
	walk_fast_down
	walk_fast_down
	walk_fast_down
	step_end

PetalburgWoods_Movement_AquaEntrance:
	walk_down
	walk_down
	delay_16
	delay_16
	step_end

PetalburgWoods_Movement_AquaApproachPlayer:
	walk_down
	step_end

PetalburgWoods_EventScript_Boy1::
	msgbox PetalburgWoods_Text_StayOutOfTallGrass, MSGBOX_NPC
	end

PetalburgWoods_EventScript_Boy2::
	msgbox PetalburgWoods_Text_HiddenItemsExplanation, MSGBOX_NPC
	end

PetalburgWoods_EventScript_Girl::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_MIRACLE_SEED, PetalburgWoods_EventScript_ExplainMiracleSeed
	msgbox PetalburgWoods_Text_TryUsingThisItem, MSGBOX_DEFAULT
	giveitem ITEM_MIRACLE_SEED
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_MIRACLE_SEED
	release
	end

PetalburgWoods_EventScript_ExplainMiracleSeed::
	msgbox PetalburgWoods_Text_MiracleSeedExplanation, MSGBOX_DEFAULT
	release
	end

PetalburgWoods_EventScript_Sign1::
	msgbox PetalburgWoods_Text_TrainerTipsExperience, MSGBOX_SIGN
	end

PetalburgWoods_EventScript_Sign2::
	msgbox PetalburgWoods_Text_TrainerTipsPP, MSGBOX_SIGN
	end

PetalburgWoods_EventScript_Lyle::
	trainerbattle_single TRAINER_LYLE, PetalburgWoods_Text_GoBugPokemonTeam, PetalburgWoods_Text_ICouldntWin
	msgbox PetalburgWoods_Text_ImOutOfPokeBalls, MSGBOX_AUTOCLOSE
	end

PetalburgWoods_EventScript_James::
	trainerbattle_single TRAINER_JAMES_1, PetalburgWoods_Text_InstantlyPopularWithBugPokemon, PetalburgWoods_Text_CantBePopularIfILose, PetalburgWoods_EventScript_TryRegisterJames
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, PetalburgWoods_EventScript_JamesRematch
	setvar VAR_0x8004, TRAINER_JAMES_1
	specialvar VAR_RESULT, IsTrainerRegistered
	goto_if_eq VAR_RESULT, FALSE, PetalburgWoods_EventScript_TryRegisterJames2
	msgbox PetalburgWoods_Text_PeopleRespectYou, MSGBOX_DEFAULT
	release
	end

PetalburgWoods_EventScript_TryRegisterJames::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	goto_if_set FLAG_HAS_MATCH_CALL, PetalburgWoods_EventScript_RegisterJames
	release
	end

PetalburgWoods_EventScript_RegisterJames::
	msgbox PetalburgWoods_Text_IWantRematch1, MSGBOX_DEFAULT
	register_matchcall TRAINER_JAMES_1
	release
	end

PetalburgWoods_EventScript_TryRegisterJames2::
	goto_if_set FLAG_HAS_MATCH_CALL, PetalburgWoods_EventScript_RegisterJames2
	msgbox PetalburgWoods_Text_PeopleRespectYou, MSGBOX_DEFAULT
	release
	end

PetalburgWoods_EventScript_RegisterJames2::
	msgbox PetalburgWoods_Text_IWantRematch2, MSGBOX_DEFAULT
	register_matchcall TRAINER_JAMES_1
	release
	end

PetalburgWoods_EventScript_JamesRematch::
	trainerbattle_rematch TRAINER_JAMES_1, PetalburgWoods_Text_MyPokemonHaveGrown, PetalburgWoods_Text_CantBePopularIfLose
	msgbox PetalburgWoods_Text_IveBeenTrainingHard, MSGBOX_AUTOCLOSE
	end

PetalburgWoods_Text_NotAOneToBeFound:
	.string "Hmmm…\n"
	.string "Not a one to be found…$"

PetalburgWoods_Text_HaveYouSeenShroomish:
	.string "Hello, have you seen any POKéMON\n"
	.string "called SHROOMISH around here?\p"
	.string "I really love that POKéMON.$"

PetalburgWoods_Text_IWasGoingToAmbushYou:
	.string "I was going to ambush you, but you\n"
	.string "had to dawdle in PETALBURG WOODS\l"
	.string "forever, didn't you?\p"
	.string "I got sick of waiting, so here I am!$"

PetalburgWoods_Text_HandOverThosePapers:
	.string "You! DEVON RESEARCHER!\p"
	.string "Hand over those papers!$"

PetalburgWoods_Text_YouHaveToHelpMe:
	.string "Aiyeeeh!\p"
	.string "You're a POKéMON TRAINER, aren't you?\n"
	.string "You've got to help me, please!$"

PetalburgWoods_Text_NoOneCrossesTeamAqua:
	.string "Hunh? What do you think you're doing?\n"
	.string "What, you're going to protect him?\p"
	.string "No one who crosses TEAM AQUA\n"
	.string "gets any mercy, not even a kid!\p"
	.string "Come on and battle me!$"

PetalburgWoods_Text_YoureKiddingMe:
	.string "You're kidding me! You're tough!$"

PetalburgWoods_Text_YouveGotSomeNerve:
	.string "Grrr… You've got some nerve\n"
	.string "meddling with TEAM AQUA!\l"
	.string "Come on and battle me again!\p"
	.string "I wish I could say that, but I'm out of\n"
	.string "POKéMON…\p"
	.string "And, hey, we of TEAM AQUA are also\n"
	.string "after something in RUSTBORO.\p"
	.string "I'll let you go today!$"

PetalburgWoods_Text_ThatWasAwfullyClose:
	.string "Whew…\n"
	.string "That was awfully close!\p"
	.string "Thanks to you, he didn't rob me of\n"
	.string "these important papers.\p"
	.string "I know, I'll give you a GREAT BALL as\n"
	.string "my thanks!$"

PetalburgWoods_Text_TeamAquaAfterSomethingInRustboro:
	.string "Didn't that TEAM AQUA thug say\n"
	.string "they were after something in\l"
	.string "RUSTBORO, too?$"

PetalburgWoods_Text_ICantBeWastingTime:
	.string "Uh-oh! It's a crisis!\n"
	.string "I can't be wasting time!$"

PetalburgWoods_Text_YoureLoadedWithItems:
	.string "You're loaded with items.\n"
	.string "I can't give you this GREAT BALL.$"

PetalburgWoods_Text_GoBugPokemonTeam:
	.string "I caught a whole bunch of POKéMON!\p"
	.string "Go, go, go!\n"
	.string "My BUG POKéMON team!$"

PetalburgWoods_Text_ICouldntWin:
	.string "I have all these POKéMON,\n"
	.string "but I couldn't win…$"

PetalburgWoods_Text_ImOutOfPokeBalls:
	.string "I caught a bunch of POKéMON.\n"
	.string "Now I'm out of POKé BALLS.$"

PetalburgWoods_Text_InstantlyPopularWithBugPokemon:
	.string "If you take BUG POKéMON to school,\n"
	.string "you get to be instantly popular!$"

PetalburgWoods_Text_CantBePopularIfILose:
	.string "I can't be popular if I lose.$"

PetalburgWoods_Text_PeopleRespectYou:
	.string "If you have a big BUG POKéMON,\n"
	.string "people respect you for it.$"

PetalburgWoods_Text_IWantRematch1:
	.string "I want a rematch when my BUG\n"
	.string "POKéMON grow up!\p"
	.string "I'm registering you in my POKéNAV!$"

PetalburgWoods_Text_IWantRematch2:
	.string "I want a rematch when my BUG \n"
	.string "POKéMON grow up!\p"
	.string "I'm registering you in my POKéNAV!$"

PetalburgWoods_Text_MyPokemonHaveGrown:
	.string "My BUG POKéMON have grown.\n"
	.string "I'll be popular again.$"

PetalburgWoods_Text_CantBePopularIfLose:
	.string "I can't be popular if I lose.$"

PetalburgWoods_Text_IveBeenTrainingHard:
	.string "You get to be popular if you have\n"
	.string "strong POKéMON, right?\l"
	.string "So, I've been training hard.$"

PetalburgWoods_Text_StayOutOfTallGrass:
	.string "Yo, there!\n"
	.string "Your POKéMON doing okay?\p"
	.string "If your POKéMON are weak and you want\n"
	.string "to avoid battles, you should stay out\l"
	.string "of tall grass.$"

PetalburgWoods_Text_HiddenItemsExplanation:
	.string "Sometimes, there are things on the\n"
	.string "ground even if you can't see them.\p"
	.string "That's why I always check where I'm\n"
	.string "walking.$"

PetalburgWoods_Text_TryUsingThisItem:
	.string "Oh, neat!\n"
	.string "That's the BADGE from RUSTBORO GYM!\p"
	.string "You must be a TRAINER.\n"
	.string "You should try using this item.$"

PetalburgWoods_Text_MiracleSeedExplanation:
	.string "It's a MIRACLE SEED.\n"
	.string "If a POKéMON holds that item, its\l"
	.string "GRASS-type moves become stronger.\p"
	.string "Besides MIRACLE SEED, I think there are\n"
	.string "other convenient items for POKéMON\l"
	.string "to hold.$"

PetalburgWoods_Text_TrainerTipsExperience:
	.string "TRAINER TIPS\p"
	.string "Any POKéMON that appears even once\n"
	.string "in a battle is awarded EXP Points.\p"
	.string "To raise a weak POKéMON, put it at the\n"
	.string "left of the team list.\p"
	.string "As soon as a battle starts, switch it\n"
	.string "out. It will earn EXP Points without\l"
	.string "being exposed to any harm.$"

PetalburgWoods_Text_TrainerTipsPP:
	.string "TRAINER TIPS\p"
	.string "In addition to Hit Points (HP), POKéMON\n"
	.string "have Power Points (PP) that are used to\l"
	.string "make moves during battle.\p"
	.string "If a POKéMON runs out of PP, it must be\n"
	.string "taken to a POKéMON CENTER.$"

@ World entrance to the Canopy Mire grind area.
PetalburgWoods_EventScript_CanopyMireSign::
	msgbox PetalburgWoods_Text_CanopyMireSign, MSGBOX_SIGN
	end

PetalburgWoods_Text_CanopyMireSign:
	.string "CANOPY MIRE$"

@ Entrance NPC: an old local who has noticed the mire going quiet.
PetalburgWoods_EventScript_MireOldMan::
	msgbox PetalburgWoods_Text_MireOldMan, MSGBOX_NPC
	end

PetalburgWoods_Text_MireOldMan::
	.string "The mire's gone quiet\n"
	.string "lately. Too quiet.$"

@ ===========================================================================
@ QUEST 4 - THE WOODS PATH (LOCKED, after NORMAN)
@ Giver: BRAM, a woodcutter at the edge of the woods (12,7), just
@ west of the north entrance.
@ Hook: a wild SHROOMISH is blocking the path through the woods
@ and won't move; lure it away with food.
@ Beats: (1) the lure - an ORAN BERRY (BRAM gives you one if you
@ don't have one); the SHROOMISH hops away and reveals an empty
@ nest behind it; (2) the trail - two track signs lead east to a
@ clearing, where the thief who took the eggs steps out and
@ battles you; (3) report back to BRAM.
@ Eclipse (SUBTLE): the nest is empty - "Someone took the eggs."
@ The thief, beaten, lets slip one word: "the buyer". He never
@ says who the buyer is. The word recurs from the School Visit
@ ("a generous buyer") - the thread, not the answer.
@ States: 0 not offered (locked before the NORMAN badge), 1 active
@ (SHROOMISH not yet lured), 2 lured (nest found, trail pending),
@ 3 thief beaten (ready to hand in), 4 done.
@ Reward: 2 UNCOMMON TOKENS.
@ The thief battle is NOT player-initiated (he steps out of the
@ trees via a coord trigger), so it uses BOTH setvar
@ VAR_LAST_TALKED, LOCALID_PETALBURG_WOODS_THIEF AND
@ trainerbattle_object - never trainerbattle_single.
@ The SHROOMISH uses OBJ_EVENT_GFX_SPECIES(SHROOMISH) (the same
@ species-sprite form the dungeon bosses use). The nest reuses
@ OBJ_EVENT_GFX_QUEST_NEST (the Oldale quest-item sprite).
@
@ NPCs (coordinator: add these defines to map_event_ids.h - Woods
@ objects are numbered 1-based by map.json order, 14 objects at
@ present, so the four appended quest objects are 15-18):
@   LOCALID_PETALBURG_WOODS_WOODCUTTER 15 - BRAM, HIKER gfx,
@     at (12,7), facing east. Always present.
@   LOCALID_PETALBURG_WOODS_SHROOMISH  16 - SHROOMISH at (24,8),
@     on the east-west path. Hidden by
@     FLAG_HIDE_PETALBURG_WOODS_SHROOMISH until the quest is
@     accepted (cleared in the accept script), hidden again in
@     the lure script once it hops away.
@   LOCALID_PETALBURG_WOODS_NEST       17 - empty nest at (24,7),
@     just north of where the SHROOMISH sat. Hidden by
@     FLAG_HIDE_PETALBURG_WOODS_NEST until the lure reveals it.
@   LOCALID_PETALBURG_WOODS_THIEF      18 - shady man (MAN_5 gfx,
@     the same "shady man" sprite the Rustboro fossil suspect
@     uses) at (42,12), facing west. Hidden by
@     FLAG_HIDE_PETALBURG_WOODS_THIEF until the trail trigger
@     fires, hidden again once he flees.
@ (Coordinator: add all three hide flags to flags.h, replacing
@ FLAG_UNUSED_* - verified unused by grep. All three must be SET
@ at New Game in new_game.inc, the same way FLAG_HIDE_LAB_MAY is.)
@
@ Marker: one OnFrame script (VAR_TEMP_3 gate, reset in
@ OnTransition above). "!" while unoffered AND FLAG_BADGE05_GET
@ is set, "?" when the thief is beaten and the quest is ready to
@ hand in (var 3). Nothing before the NORMAN badge. The woodcutter
@ has hide flag 0, so addobject cannot wrongly reveal anyone.
@ ===========================================================================

PetalburgWoods_EventScript_QuestMarker::
	setvar VAR_TEMP_3, 1
	addobject LOCALID_PETALBURG_WOODS_WOODCUTTER
	goto_if_eq VAR_PETALBURG_WOODS_QUEST, 3, PetalburgWoods_EventScript_QuestMarkerQuestion
	goto_if_eq VAR_PETALBURG_WOODS_QUEST, 0, PetalburgWoods_EventScript_QuestMarkerCheckBadge
	goto PetalburgWoods_EventScript_QuestMarkerEnd

PetalburgWoods_EventScript_QuestMarkerCheckBadge::
	goto_if_unset FLAG_BADGE05_GET, PetalburgWoods_EventScript_QuestMarkerEnd
	applymovement LOCALID_PETALBURG_WOODS_WOODCUTTER, Common_Movement_ExclamationMark
	end

PetalburgWoods_EventScript_QuestMarkerQuestion::
	applymovement LOCALID_PETALBURG_WOODS_WOODCUTTER, Common_Movement_QuestionMark
	end

PetalburgWoods_EventScript_QuestMarkerEnd::
	end

PetalburgWoods_EventScript_Woodcutter::
	lock
	faceplayer
	goto_if_eq VAR_PETALBURG_WOODS_QUEST, 4, PetalburgWoods_EventScript_WoodsDone
	goto_if_eq VAR_PETALBURG_WOODS_QUEST, 3, PetalburgWoods_EventScript_WoodsHandIn
	goto_if_eq VAR_PETALBURG_WOODS_QUEST, 2, PetalburgWoods_EventScript_WoodsTrail
	goto_if_eq VAR_PETALBURG_WOODS_QUEST, 1, PetalburgWoods_EventScript_WoodsReminder
	goto_if_unset FLAG_BADGE05_GET, PetalburgWoods_EventScript_WoodsLocked
	msgbox PetalburgWoods_Text_WoodsOffer, MSGBOX_DEFAULT
	closemessage
	msgbox PetalburgWoods_Text_WoodsOfferAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, PetalburgWoods_EventScript_WoodsDecline
	checkitem ITEM_ORAN_BERRY
	goto_if_eq VAR_RESULT, TRUE, PetalburgWoods_EventScript_WoodsHasBerry
	checkitemspace ITEM_ORAN_BERRY
	goto_if_eq VAR_RESULT, FALSE, PetalburgWoods_EventScript_WoodsNoRoom
	msgbox PetalburgWoods_Text_WoodsGiveBerry, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_ORAN_BERRY
	goto PetalburgWoods_EventScript_WoodsAccepted
	end

PetalburgWoods_EventScript_WoodsLocked::
	msgbox PetalburgWoods_Text_WoodsLocked, MSGBOX_DEFAULT
	release
	end

PetalburgWoods_EventScript_WoodsDecline::
	msgbox PetalburgWoods_Text_WoodsDecline, MSGBOX_DEFAULT
	release
	end

PetalburgWoods_EventScript_WoodsHasBerry::
	msgbox PetalburgWoods_Text_WoodsHasBerry, MSGBOX_DEFAULT
	closemessage
	goto PetalburgWoods_EventScript_WoodsAccepted
	end

PetalburgWoods_EventScript_WoodsAccepted::
	setvar VAR_PETALBURG_WOODS_QUEST, 1
	clearflag FLAG_HIDE_PETALBURG_WOODS_SHROOMISH
	addobject LOCALID_PETALBURG_WOODS_SHROOMISH
	release
	end

PetalburgWoods_EventScript_WoodsNoRoom::
	msgbox PetalburgWoods_Text_WoodsNoRoom, MSGBOX_DEFAULT
	release
	end

PetalburgWoods_EventScript_WoodsReminder::
	msgbox PetalburgWoods_Text_WoodsReminder, MSGBOX_DEFAULT
	release
	end

PetalburgWoods_EventScript_WoodsTrail::
	msgbox PetalburgWoods_Text_WoodsTrail, MSGBOX_DEFAULT
	release
	end

PetalburgWoods_EventScript_WoodsHandIn::
	msgbox PetalburgWoods_Text_WoodsHandIn, MSGBOX_DEFAULT
	closemessage
	checkitemspace ITEM_UNCOMMON_TOKEN, 2
	goto_if_eq VAR_RESULT, FALSE, PetalburgWoods_EventScript_WoodsNoRoomReward
	msgbox PetalburgWoods_Text_WoodsReward, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_UNCOMMON_TOKEN, 2
	applymovement LOCALID_PETALBURG_WOODS_WOODCUTTER, Common_Movement_FaceOriginalDirection
	waitmovement 0
	setvar VAR_PETALBURG_WOODS_QUEST, 4
	release
	end

PetalburgWoods_EventScript_WoodsNoRoomReward::
	msgbox PetalburgWoods_Text_WoodsNoRoomReward, MSGBOX_DEFAULT
	release
	end

PetalburgWoods_EventScript_WoodsDone::
	msgbox PetalburgWoods_Text_WoodsDone, MSGBOX_DEFAULT
	release
	end

@ The lure. The berry is taken before the dialogue (take-aways
@ stay before the dialogue). The SHROOMISH hops east, away from
@ the nest tile, and the empty nest is revealed behind it.
PetalburgWoods_EventScript_Shroomish::
	lock
	faceplayer
	goto_if_eq VAR_PETALBURG_WOODS_QUEST, 1, PetalburgWoods_EventScript_ShroomishLure
	msgbox PetalburgWoods_Text_ShroomishIdle, MSGBOX_DEFAULT
	release
	end

PetalburgWoods_EventScript_ShroomishLure::
	checkitem ITEM_ORAN_BERRY
	goto_if_eq VAR_RESULT, FALSE, PetalburgWoods_EventScript_ShroomishNoBerry
	removeitem ITEM_ORAN_BERRY, 1
	msgbox PetalburgWoods_Text_ShroomishOffer, MSGBOX_DEFAULT
	closemessage
	playse SE_PIN
	applymovement LOCALID_PETALBURG_WOODS_SHROOMISH, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_PETALBURG_WOODS_SHROOMISH, Common_Movement_Delay48
	waitmovement 0
	applymovement LOCALID_PETALBURG_WOODS_SHROOMISH, PetalburgWoods_Movement_ShroomishHopAway
	waitmovement 0
	removeobject LOCALID_PETALBURG_WOODS_SHROOMISH
	setflag FLAG_HIDE_PETALBURG_WOODS_SHROOMISH
	clearflag FLAG_HIDE_PETALBURG_WOODS_NEST
	addobject LOCALID_PETALBURG_WOODS_NEST
	msgbox PetalburgWoods_Text_ShroomishGone, MSGBOX_DEFAULT
	setvar VAR_PETALBURG_WOODS_QUEST, 2
	release
	end

PetalburgWoods_EventScript_ShroomishNoBerry::
	msgbox PetalburgWoods_Text_ShroomishNoBerry, MSGBOX_DEFAULT
	release
	end

PetalburgWoods_EventScript_Nest::
	msgbox PetalburgWoods_Text_WoodsNest, MSGBOX_SIGN
	end

PetalburgWoods_EventScript_WoodsTrack1::
	goto_if_eq VAR_PETALBURG_WOODS_QUEST, 2, PetalburgWoods_EventScript_WoodsTrack1Active
	msgbox PetalburgWoods_Text_WoodsTrack1Idle, MSGBOX_SIGN
	end

PetalburgWoods_EventScript_WoodsTrack1Active::
	msgbox PetalburgWoods_Text_WoodsTrack1, MSGBOX_SIGN
	end

PetalburgWoods_EventScript_WoodsTrack2::
	goto_if_eq VAR_PETALBURG_WOODS_QUEST, 2, PetalburgWoods_EventScript_WoodsTrack2Active
	msgbox PetalburgWoods_Text_WoodsTrack2Idle, MSGBOX_SIGN
	end

PetalburgWoods_EventScript_WoodsTrack2Active::
	msgbox PetalburgWoods_Text_WoodsTrack2, MSGBOX_SIGN
	end

@ The thief steps out at the end of the trail. Fires on the
@ (40,12) coord trigger while the quest is at 2. If the player
@ loses, the quest stays at 2 and the trigger re-fires on the
@ next visit (the thief's hide flag was cleared, so he stands at
@ his home tile and can also be talked to directly - his talk
@ script runs the same scene).
PetalburgWoods_EventScript_ThiefAmbush::
	lockall
	clearflag FLAG_HIDE_PETALBURG_WOODS_THIEF
	addobject LOCALID_PETALBURG_WOODS_THIEF
	applymovement LOCALID_PETALBURG_WOODS_THIEF, PetalburgWoods_Movement_ThiefApproach
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_PETALBURG_WOODS_THIEF, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_PETALBURG_WOODS_THIEF, Common_Movement_Delay48
	waitmovement 0
	msgbox PetalburgWoods_Text_ThiefIntro, MSGBOX_DEFAULT
	closemessage
	setvar VAR_LAST_TALKED, LOCALID_PETALBURG_WOODS_THIEF
	trainerbattle_object LOCALID_PETALBURG_WOODS_THIEF, TRAINER_PETALBURG_THIEF, PetalburgWoods_Text_ThiefBattleIntro, PetalburgWoods_Text_ThiefDefeat
	msgbox PetalburgWoods_Text_ThiefFlee, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_PETALBURG_WOODS_THIEF, PetalburgWoods_Movement_ThiefFlee
	waitmovement 0
	removeobject LOCALID_PETALBURG_WOODS_THIEF
	setflag FLAG_HIDE_PETALBURG_WOODS_THIEF
	setvar VAR_PETALBURG_WOODS_QUEST, 3
	releaseall
	end

PetalburgWoods_EventScript_Thief::
	lock
	faceplayer
	goto_if_eq VAR_PETALBURG_WOODS_QUEST, 2, PetalburgWoods_EventScript_ThiefAmbush
	msgbox PetalburgWoods_Text_ThiefIdle, MSGBOX_DEFAULT
	release
	end

PetalburgWoods_Movement_ShroomishHopAway:
	walk_fast_right
	walk_fast_right
	walk_fast_right
	step_end

PetalburgWoods_Movement_ThiefApproach:
	walk_left
	face_player
	step_end

PetalburgWoods_Movement_ThiefFlee:
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	step_end

PetalburgWoods_Text_WoodsLocked:
	.string "A wild POKéMON's blocking my\n"
	.string "path through the woods.\p"
	.string "Come back with a GYM BADGE, and\n"
	.string "I'll know you're up to it.$"

PetalburgWoods_Text_WoodsOffer:
	.string "I'm BRAM. I cut wood in these\n"
	.string "woods. Or I did, until today.\p"
	.string "A SHROOMISH is sitting on my path\n"
	.string "and it won't move.$"

PetalburgWoods_Text_WoodsOfferAsk:
	.string "Lure it off with food, will you?$"

PetalburgWoods_Text_WoodsDecline:
	.string "Suit yourself. The path stays\n"
	.string "blocked, and so does my work.$"

PetalburgWoods_Text_WoodsHasBerry:
	.string "You've got a berry already. Good.\n"
	.string "It likes those.$"

PetalburgWoods_Text_WoodsGiveBerry:
	.string "Take this berry. It's the only\n"
	.string "thing that works on it.$"

PetalburgWoods_Text_WoodsNoRoom:
	.string "Your bag's full. Come back when\n"
	.string "you've got room for a berry.$"

PetalburgWoods_Text_WoodsReminder:
	.string "The SHROOMISH is on the path east\n"
	.string "of here. Give it a berry.$"

PetalburgWoods_Text_WoodsTrail:
	.string "The nest is empty, you say…\n"
	.string "Follow the tracks east.$"

PetalburgWoods_Text_WoodsHandIn:
	.string "You chased him off? Good.\n"
	.string "The woods are safe again.\p"
	.string "Someone took the eggs.\n"
	.string "That's all I know.$"

PetalburgWoods_Text_WoodsReward:
	.string "Take these. The woods owes you.$"

PetalburgWoods_Text_WoodsNoRoomReward:
	.string "Your bag's full! Come back\n"
	.string "when you've got room.$"

PetalburgWoods_Text_WoodsDone:
	.string "Path's clear. Work's good.\n"
	.string "Thanks again.$"

PetalburgWoods_Text_ShroomishIdle:
	.string "The SHROOMISH watches you.\n"
	.string "It isn't moving.$"

PetalburgWoods_Text_ShroomishNoBerry:
	.string "The SHROOMISH sniffs the air.\n"
	.string "It wants food.$"

PetalburgWoods_Text_ShroomishOffer:
	.string "You hold out the berry…$"

PetalburgWoods_Text_ShroomishGone:
	.string "The SHROOMISH hops away!\n"
	.string "Behind it: an empty nest.$"

PetalburgWoods_Text_WoodsNest:
	.string "An empty nest. The eggs are gone.\p"
	.string "Something dragged a crate through\n"
	.string "here. The trail leads east.$"

PetalburgWoods_Text_WoodsTrack1:
	.string "Fresh footprints, heading east.$"

PetalburgWoods_Text_WoodsTrack1Idle:
	.string "Tall grass rustles.\n"
	.string "The woods are quiet.$"

PetalburgWoods_Text_WoodsTrack2:
	.string "Drag marks in the dirt.\n"
	.string "Something heavy went east.$"

PetalburgWoods_Text_WoodsTrack2Idle:
	.string "Mushrooms grow here.\n"
	.string "The woods are quiet.$"

PetalburgWoods_Text_ThiefIntro:
	.string "Hey! You followed the tracks,\n"
	.string "didn't you?\p"
	.string "This crate's mine. All of it.\n"
	.string "Beat it, or battle me!$"

PetalburgWoods_Text_ThiefBattleIntro:
	.string "You want the crate? Come\n"
	.string "and take it!$"

PetalburgWoods_Text_ThiefDefeat:
	.string "Fine! Take the crate.\n"
	.string "It's empty anyway!$"

PetalburgWoods_Text_ThiefFlee:
	.string "Heh. The buyer won't like this.\n"
	.string "But I ain't dying for a crate.$"

PetalburgWoods_Text_ThiefIdle:
	.string "…\n"
	.string "What are you looking at?$"
