EverGrandeCity_PokemonLeague_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, EverGrandeCity_PokemonLeague_1F_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, EverGrandeCity_PokemonLeague_1F_OnFrame
	map_script MAP_SCRIPT_ON_RESUME, CableClub_OnResume
	.byte 0

EverGrandeCity_PokemonLeague_1F_OnTransition:
	setrespawn HEAL_LOCATION_EVER_GRANDE_CITY_POKEMON_LEAGUE
	setflag FLAG_LANDMARK_POKEMON_LEAGUE
	@ Egg Drop hack: reset the one-shot quest-marker gate on entry
	@ (same pattern as RustboroCity). VAR_TEMP_3 must stay 0 for
	@ the OnFrame entry to run; the marker sets it to 1 first.
	setvar VAR_TEMP_3, 0
	call_if_unset FLAG_ENTERED_ELITE_FOUR, EverGrandeCity_PokemonLeague_1F_EventScript_GuardsBlockDoor
	end

EverGrandeCity_PokemonLeague_1F_OnFrame:
	map_script_2 VAR_TEMP_3, 0, EverGrandeCity_PokemonLeague_1F_EventScript_QuestMarkers
	.2byte 0

EverGrandeCity_PokemonLeague_1F_EventScript_GuardsBlockDoor::
	setobjectxyperm LOCALID_LEAGUE_GUARD_1, 9, 2
	setobjectxyperm LOCALID_LEAGUE_GUARD_2, 10, 2
	return

EverGrandeCity_PokemonLeague_1F_EventScript_Nurse::
	setvar VAR_0x800B, LOCALID_LEAGUE_NURSE
	call Common_EventScript_PkmnCenterNurse
	waitmessage
	waitbuttonpress
	release
	end

EverGrandeCity_PokemonLeague_1F_EventScript_Clerk::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	pokemart EverGrandeCity_PokemonLeague_1F_Pokemart
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
EverGrandeCity_PokemonLeague_1F_Pokemart:
	.2byte ITEM_ULTRA_BALL
	.2byte ITEM_HYPER_POTION
	.2byte ITEM_MAX_POTION
	.2byte ITEM_FULL_RESTORE
	.2byte ITEM_FULL_HEAL
	.2byte ITEM_REVIVE
	.2byte ITEM_MAX_REPEL
	pokemartlistend

@ The door guards only check for FLAG_BADGE06_GET because Winonas badge is the only one that can be skipped
@ Its assumed the player has the remaining badges
EverGrandeCity_PokemonLeague_1F_EventScript_DoorGuard::
	lockall
	goto_if_set FLAG_ENTERED_ELITE_FOUR, EverGrandeCity_PokemonLeague_1F_EventScript_GoForth
	getplayerxy VAR_TEMP_0, VAR_TEMP_1
	call_if_ge VAR_TEMP_0, 11, EverGrandeCity_PokemonLeague_1F_EventScript_PlayerMoveToFrontFromRight
	call_if_le VAR_TEMP_0, 8, EverGrandeCity_PokemonLeague_1F_EventScript_PlayerMoveToFrontFromLeft
	message EverGrandeCity_PokemonLeague_1F_Text_MustHaveAllGymBadges
	waitmessage
	delay 120
	goto_if_unset FLAG_BADGE06_GET, EverGrandeCity_PokemonLeague_1F_EventScript_NotAllBadges
	closemessage
	applymovement LOCALID_LEAGUE_GUARD_1, EverGrandeCity_PokemonLeague_1F_Movement_LeftGuardOutOfWay
	applymovement LOCALID_LEAGUE_GUARD_2, EverGrandeCity_PokemonLeague_1F_Movement_RightGuardOutOfWay
	waitmovement 0
	delay 10
	playfanfare MUS_OBTAIN_BADGE
	message EverGrandeCity_PokemonLeague_1F_Text_GoForth
	waitmessage
	waitfanfare
	closemessage
	copyobjectxytoperm LOCALID_LEAGUE_GUARD_1
	copyobjectxytoperm LOCALID_LEAGUE_GUARD_2
	setflag FLAG_ENTERED_ELITE_FOUR
	releaseall
	end

EverGrandeCity_PokemonLeague_1F_EventScript_PlayerMoveToFrontFromRight::
	applymovement LOCALID_PLAYER, EverGrandeCity_PokemonLeague_1F_Movement_MoveToFrontFromRight
	waitmovement 0
	return

EverGrandeCity_PokemonLeague_1F_EventScript_PlayerMoveToFrontFromLeft::
	applymovement LOCALID_PLAYER, EverGrandeCity_PokemonLeague_1F_Movement_MoveToFrontFromLeft
	waitmovement 0
	return

EverGrandeCity_PokemonLeague_1F_EventScript_NotAllBadges::
	playse SE_FAILURE
	msgbox EverGrandeCity_PokemonLeague_1F_Text_HaventObtainedAllBadges, MSGBOX_DEFAULT
	releaseall
	end

EverGrandeCity_PokemonLeague_1F_EventScript_GoForth::
	applymovement VAR_LAST_TALKED, Common_Movement_FacePlayer
	waitmovement 0
	msgbox EverGrandeCity_PokemonLeague_1F_Text_GoForth, MSGBOX_DEFAULT
	closemessage
	applymovement VAR_LAST_TALKED, Common_Movement_FaceOriginalDirection
	waitmovement 0
	releaseall
	end

EverGrandeCity_PokemonLeague_1F_Movement_MoveToFrontFromRight:
	walk_down
	walk_left
	walk_in_place_faster_up
	step_end

EverGrandeCity_PokemonLeague_1F_Movement_MoveToFrontFromLeft:
	walk_down
	walk_right
	walk_in_place_faster_up
	step_end

EverGrandeCity_PokemonLeague_1F_Movement_LeftGuardOutOfWay:
	walk_left
	walk_in_place_faster_down
	step_end

EverGrandeCity_PokemonLeague_1F_Movement_RightGuardOutOfWay:
	walk_right
	walk_in_place_faster_down
	step_end

EverGrandeCity_PokemonLeague_1F_Text_MustHaveAllGymBadges:
	.string "Beyond this point, only those TRAINERS\n"
	.string "who have collected all the GYM BADGES\l"
	.string "are permitted to enter.\p"
	.string "TRAINER, let us confirm that you have\n"
	.string "all the GYM BADGES.$"

EverGrandeCity_PokemonLeague_1F_Text_HaventObtainedAllBadges:
	.string "You haven't obtained all the BADGES.\p"
	.string "If you're bound for the POKéMON\n"
	.string "LEAGUE, you must return with them.$"

EverGrandeCity_PokemonLeague_1F_Text_GoForth:
	.string "TRAINER! Believe in yourself and your\n"
	.string "POKéMON, and go forth!$"

@ ---------------------------------------------------------------------------
@ Egg Drop hack: Ever Grande quests. Both live in the League lobby,
@ where challengers prepare - no Elite Four or Champion content is
@ touched, and there is no Eclipse thread here. Both quests are
@ gated on all eight badges (FLAG_BADGE08_GET).
@
@ Quest 1 - The Veteran's Trial (VAR_EVERGRANDE_TRIAL_QUEST:
@ 0 not offered, 1 active, 2 done).
@ HALE, a retired challenger, lost at the League twenty years ago
@ because his whole team shared one weakness. His test is a
@ team-composition trial, not a battle: show a party with five
@ different first types. Eggs don't count. The count comes from the
@ new special CountPartyDistinctTypes (finisher: see spec).
@
@ Quest 2 - The Guest Book (VAR_EVERGRANDE_GUESTBOOK_QUEST:
@ 0 not offered, 1 active - line not yet written, 2 done).
@ The League registrar keeps a guest book. Every challenger writes
@ one line for the next trainer who walks in. The player's line is
@ picked from three options (dynmultichoice) and kept in
@ VAR_EVERGRANDE_ADVICE (0 none, 1 Trust, 2 Lose, 3 Walk), so the
@ book can be re-read after the quest. The last line in the book is
@ the rival's - gender-branched May / Brendan, a trace of the
@ rival passing through, never just a name.
@
@ One-shot quest markers (VAR_TEMP_3 gate, reset in OnTransition):
@ "!" when a quest is new and the player has 8 badges, "?" when
@ the guest book is waiting for a line. Both givers are addobjected
@ first (spawn-rect rule) and both have hide flag 0.
@ ---------------------------------------------------------------------------
EverGrandeCity_PokemonLeague_1F_EventScript_QuestMarkers::
	setvar VAR_TEMP_3, 1
	addobject LOCALID_EVERGRANDE_VETERAN
	addobject LOCALID_EVERGRANDE_ATTENDANT
	goto_if_unset FLAG_BADGE08_GET, EverGrandeCity_PokemonLeague_1F_EventScript_QuestMarkersEnd
	goto_if_eq VAR_EVERGRANDE_TRIAL_QUEST, 0, EverGrandeCity_PokemonLeague_1F_EventScript_QuestMarkerTrialNew
	goto_if_eq VAR_EVERGRANDE_GUESTBOOK_QUEST, 0, EverGrandeCity_PokemonLeague_1F_EventScript_QuestMarkerGuestNew
	goto_if_eq VAR_EVERGRANDE_GUESTBOOK_QUEST, 1, EverGrandeCity_PokemonLeague_1F_EventScript_QuestMarkerGuestWaiting
	goto EverGrandeCity_PokemonLeague_1F_EventScript_QuestMarkersEnd

EverGrandeCity_PokemonLeague_1F_EventScript_QuestMarkerTrialNew::
	applymovement LOCALID_EVERGRANDE_VETERAN, Common_Movement_ExclamationMark
	goto_if_eq VAR_EVERGRANDE_GUESTBOOK_QUEST, 0, EverGrandeCity_PokemonLeague_1F_EventScript_QuestMarkerGuestNew
	goto_if_eq VAR_EVERGRANDE_GUESTBOOK_QUEST, 1, EverGrandeCity_PokemonLeague_1F_EventScript_QuestMarkerGuestWaiting
	goto EverGrandeCity_PokemonLeague_1F_EventScript_QuestMarkersEnd

EverGrandeCity_PokemonLeague_1F_EventScript_QuestMarkerGuestNew::
	applymovement LOCALID_EVERGRANDE_ATTENDANT, Common_Movement_ExclamationMark
	goto EverGrandeCity_PokemonLeague_1F_EventScript_QuestMarkersEnd

EverGrandeCity_PokemonLeague_1F_EventScript_QuestMarkerGuestWaiting::
	applymovement LOCALID_EVERGRANDE_ATTENDANT, Common_Movement_QuestionMark
	goto EverGrandeCity_PokemonLeague_1F_EventScript_QuestMarkersEnd

EverGrandeCity_PokemonLeague_1F_EventScript_QuestMarkersEnd::
	end

@ --- Quest 1: The Veteran's Trial ---
EverGrandeCity_PokemonLeague_1F_EventScript_Veteran::
	lock
	faceplayer
	goto_if_eq VAR_EVERGRANDE_TRIAL_QUEST, 2, EverGrandeCity_PokemonLeague_1F_EventScript_VeteranDone
	goto_if_eq VAR_EVERGRANDE_TRIAL_QUEST, 1, EverGrandeCity_PokemonLeague_1F_EventScript_VeteranCheck
	goto_if_unset FLAG_BADGE08_GET, EverGrandeCity_PokemonLeague_1F_EventScript_VeteranNotYet
	msgbox EverGrandeCity_PokemonLeague_1F_Text_VeteranOffer, MSGBOX_DEFAULT
	closemessage
	msgbox EverGrandeCity_PokemonLeague_1F_Text_VeteranOfferAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, EverGrandeCity_PokemonLeague_1F_EventScript_VeteranDecline
	setvar VAR_EVERGRANDE_TRIAL_QUEST, 1
	msgbox EverGrandeCity_PokemonLeague_1F_Text_VeteranAccepted, MSGBOX_DEFAULT
	release
	end

EverGrandeCity_PokemonLeague_1F_EventScript_VeteranNotYet::
	msgbox EverGrandeCity_PokemonLeague_1F_Text_VeteranNotYet, MSGBOX_DEFAULT
	release
	end

EverGrandeCity_PokemonLeague_1F_EventScript_VeteranDecline::
	msgbox EverGrandeCity_PokemonLeague_1F_Text_VeteranDecline, MSGBOX_DEFAULT
	release
	end

EverGrandeCity_PokemonLeague_1F_EventScript_VeteranDone::
	msgbox EverGrandeCity_PokemonLeague_1F_Text_VeteranDone, MSGBOX_DEFAULT
	release
	end

EverGrandeCity_PokemonLeague_1F_EventScript_VeteranCheck::
	specialvar VAR_RESULT, CountPartyDistinctTypes
	buffernumberstring STR_VAR_1, VAR_RESULT
	goto_if_ge VAR_RESULT, 5, EverGrandeCity_PokemonLeague_1F_EventScript_VeteranPass
	msgbox EverGrandeCity_PokemonLeague_1F_Text_VeteranFail, MSGBOX_DEFAULT
	release
	end

@ Pass cutscene: HALE spots the spread ("!"), turns to face the
@ League doors, speaks, then turns back. In-place facing only, so
@ it is safe whichever side the player talked to him from.
EverGrandeCity_PokemonLeague_1F_EventScript_VeteranPass::
	playse SE_PIN
	applymovement LOCALID_EVERGRANDE_VETERAN, Common_Movement_ExclamationMark
	waitmovement 0
	delay 20
	applymovement LOCALID_EVERGRANDE_VETERAN, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	delay 30
	msgbox EverGrandeCity_PokemonLeague_1F_Text_VeteranPass, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_EVERGRANDE_VETERAN, Common_Movement_FacePlayer
	waitmovement 0
	checkitemspace ITEM_RARE_TOKEN
	goto_if_eq VAR_RESULT, FALSE, EverGrandeCity_PokemonLeague_1F_EventScript_VeteranNoRoom
	msgbox EverGrandeCity_PokemonLeague_1F_Text_VeteranReward, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_RARE_TOKEN
	setvar VAR_EVERGRANDE_TRIAL_QUEST, 2
	release
	end

EverGrandeCity_PokemonLeague_1F_EventScript_VeteranNoRoom::
	msgbox EverGrandeCity_PokemonLeague_1F_Text_VeteranNoRoom, MSGBOX_DEFAULT
	release
	end

@ --- Quest 2: The Guest Book ---
EverGrandeCity_PokemonLeague_1F_EventScript_Attendant::
	lock
	faceplayer
	goto_if_eq VAR_EVERGRANDE_GUESTBOOK_QUEST, 2, EverGrandeCity_PokemonLeague_1F_EventScript_AttendantShowBook
	goto_if_eq VAR_EVERGRANDE_GUESTBOOK_QUEST, 1, EverGrandeCity_PokemonLeague_1F_EventScript_AttendantChooseLine
	goto_if_unset FLAG_BADGE08_GET, EverGrandeCity_PokemonLeague_1F_EventScript_AttendantNotYet
	msgbox EverGrandeCity_PokemonLeague_1F_Text_AttendantOffer, MSGBOX_DEFAULT
	closemessage
	msgbox EverGrandeCity_PokemonLeague_1F_Text_AttendantOfferAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, EverGrandeCity_PokemonLeague_1F_EventScript_AttendantDecline
	setvar VAR_EVERGRANDE_GUESTBOOK_QUEST, 1
	msgbox EverGrandeCity_PokemonLeague_1F_Text_AttendantAccepted, MSGBOX_DEFAULT
	closemessage
	checkplayergender
	call_if_eq VAR_RESULT, MALE, EverGrandeCity_PokemonLeague_1F_EventScript_AttendantRivalLineMay
	call_if_eq VAR_RESULT, FEMALE, EverGrandeCity_PokemonLeague_1F_EventScript_AttendantRivalLineBrendan
	goto EverGrandeCity_PokemonLeague_1F_EventScript_AttendantChooseLinePick

EverGrandeCity_PokemonLeague_1F_EventScript_AttendantNotYet::
	msgbox EverGrandeCity_PokemonLeague_1F_Text_AttendantNotYet, MSGBOX_DEFAULT
	release
	end

EverGrandeCity_PokemonLeague_1F_EventScript_AttendantDecline::
	msgbox EverGrandeCity_PokemonLeague_1F_Text_AttendantDecline, MSGBOX_DEFAULT
	release
	end

@ The rival's line in the book, read aloud. Gender-branched the
@ same way as the lab break-in lines: May for boy players,
@ Brendan for girl players. Never hardcoded.
EverGrandeCity_PokemonLeague_1F_EventScript_AttendantRivalLineMay::
	msgbox EverGrandeCity_PokemonLeague_1F_Text_RivalLineMay, MSGBOX_DEFAULT
	closemessage
	return

EverGrandeCity_PokemonLeague_1F_EventScript_AttendantRivalLineBrendan::
	msgbox EverGrandeCity_PokemonLeague_1F_Text_RivalLineBrendan, MSGBOX_DEFAULT
	closemessage
	return

EverGrandeCity_PokemonLeague_1F_EventScript_AttendantChooseLine::
	msgbox EverGrandeCity_PokemonLeague_1F_Text_AttendantChooseLine, MSGBOX_DEFAULT
	closemessage
	goto EverGrandeCity_PokemonLeague_1F_EventScript_AttendantChooseLinePick

EverGrandeCity_PokemonLeague_1F_EventScript_AttendantChooseLinePick::
	dynmultipush EverGrandeCity_PokemonLeague_1F_Text_ChoiceTrust, 0
	dynmultipush EverGrandeCity_PokemonLeague_1F_Text_ChoiceLose, 1
	dynmultipush EverGrandeCity_PokemonLeague_1F_Text_ChoiceWalk, 2
	dynmultistack 0, 3, FALSE, 3, 0, 0, DYN_MULTICHOICE_CB_NONE
	switch VAR_RESULT
	case 0, EverGrandeCity_PokemonLeague_1F_EventScript_AttendantWriteTrust
	case 1, EverGrandeCity_PokemonLeague_1F_EventScript_AttendantWriteLose
	case 2, EverGrandeCity_PokemonLeague_1F_EventScript_AttendantWriteWalk
	case MULTI_B_PRESSED, EverGrandeCity_PokemonLeague_1F_EventScript_AttendantDeferred
	end

EverGrandeCity_PokemonLeague_1F_EventScript_AttendantWriteTrust::
	setvar VAR_EVERGRANDE_ADVICE, 1
	goto EverGrandeCity_PokemonLeague_1F_EventScript_AttendantWriteLine

EverGrandeCity_PokemonLeague_1F_EventScript_AttendantWriteLose::
	setvar VAR_EVERGRANDE_ADVICE, 2
	goto EverGrandeCity_PokemonLeague_1F_EventScript_AttendantWriteLine

EverGrandeCity_PokemonLeague_1F_EventScript_AttendantWriteWalk::
	setvar VAR_EVERGRANDE_ADVICE, 3
	goto EverGrandeCity_PokemonLeague_1F_EventScript_AttendantWriteLine

@ Write cutscene: she bends to the book (faces down), the pen
@ scratches (two clicks), then she reads the line back.
EverGrandeCity_PokemonLeague_1F_EventScript_AttendantWriteLine::
	applymovement LOCALID_EVERGRANDE_ATTENDANT, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	playse SE_CLICK
	delay 20
	playse SE_CLICK
	delay 20
	applymovement LOCALID_EVERGRANDE_ATTENDANT, Common_Movement_FacePlayer
	waitmovement 0
	goto_if_eq VAR_EVERGRANDE_ADVICE, 1, EverGrandeCity_PokemonLeague_1F_EventScript_AttendantReadBackTrust
	goto_if_eq VAR_EVERGRANDE_ADVICE, 2, EverGrandeCity_PokemonLeague_1F_EventScript_AttendantReadBackLose
	goto EverGrandeCity_PokemonLeague_1F_EventScript_AttendantReadBackWalk

EverGrandeCity_PokemonLeague_1F_EventScript_AttendantReadBackTrust::
	msgbox EverGrandeCity_PokemonLeague_1F_Text_ReadBackTrust, MSGBOX_DEFAULT
	goto EverGrandeCity_PokemonLeague_1F_EventScript_AttendantReward

EverGrandeCity_PokemonLeague_1F_EventScript_AttendantReadBackLose::
	msgbox EverGrandeCity_PokemonLeague_1F_Text_ReadBackLose, MSGBOX_DEFAULT
	goto EverGrandeCity_PokemonLeague_1F_EventScript_AttendantReward

EverGrandeCity_PokemonLeague_1F_EventScript_AttendantReadBackWalk::
	msgbox EverGrandeCity_PokemonLeague_1F_Text_ReadBackWalk, MSGBOX_DEFAULT
	goto EverGrandeCity_PokemonLeague_1F_EventScript_AttendantReward

EverGrandeCity_PokemonLeague_1F_EventScript_AttendantReward::
	closemessage
	checkitemspace ITEM_UNCOMMON_TOKEN
	goto_if_eq VAR_RESULT, FALSE, EverGrandeCity_PokemonLeague_1F_EventScript_AttendantNoRoom
	msgbox EverGrandeCity_PokemonLeague_1F_Text_AttendantReward, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_UNCOMMON_TOKEN
	setvar VAR_EVERGRANDE_GUESTBOOK_QUEST, 2
	release
	end

EverGrandeCity_PokemonLeague_1F_EventScript_AttendantDeferred::
	msgbox EverGrandeCity_PokemonLeague_1F_Text_AttendantDeferred, MSGBOX_DEFAULT
	release
	end

EverGrandeCity_PokemonLeague_1F_EventScript_AttendantNoRoom::
	msgbox EverGrandeCity_PokemonLeague_1F_Text_AttendantNoRoom, MSGBOX_DEFAULT
	release
	end

@ After the quest, the book can be re-read: the player's own line,
@ then the rival's line again (gender-branched).
EverGrandeCity_PokemonLeague_1F_EventScript_AttendantShowBook::
	goto_if_eq VAR_EVERGRANDE_ADVICE, 1, EverGrandeCity_PokemonLeague_1F_EventScript_AttendantShowBookTrust
	goto_if_eq VAR_EVERGRANDE_ADVICE, 2, EverGrandeCity_PokemonLeague_1F_EventScript_AttendantShowBookLose
	goto EverGrandeCity_PokemonLeague_1F_EventScript_AttendantShowBookWalk

EverGrandeCity_PokemonLeague_1F_EventScript_AttendantShowBookTrust::
	msgbox EverGrandeCity_PokemonLeague_1F_Text_BookLineTrust, MSGBOX_DEFAULT
	goto EverGrandeCity_PokemonLeague_1F_EventScript_AttendantShowBookRival

EverGrandeCity_PokemonLeague_1F_EventScript_AttendantShowBookLose::
	msgbox EverGrandeCity_PokemonLeague_1F_Text_BookLineLose, MSGBOX_DEFAULT
	goto EverGrandeCity_PokemonLeague_1F_EventScript_AttendantShowBookRival

EverGrandeCity_PokemonLeague_1F_EventScript_AttendantShowBookWalk::
	msgbox EverGrandeCity_PokemonLeague_1F_Text_BookLineWalk, MSGBOX_DEFAULT
	goto EverGrandeCity_PokemonLeague_1F_EventScript_AttendantShowBookRival

EverGrandeCity_PokemonLeague_1F_EventScript_AttendantShowBookRival::
	closemessage
	checkplayergender
	call_if_eq VAR_RESULT, MALE, EverGrandeCity_PokemonLeague_1F_EventScript_AttendantRivalLineMay
	call_if_eq VAR_RESULT, FEMALE, EverGrandeCity_PokemonLeague_1F_EventScript_AttendantRivalLineBrendan
	release
	end

@ --- Quest 1 texts: HALE, the veteran ---
EverGrandeCity_PokemonLeague_1F_Text_VeteranNotYet:
	.string "Eight BADGES, challenger.\n"
	.string "Come back when you have them.$"

EverGrandeCity_PokemonLeague_1F_Text_VeteranOffer:
	.string "Name's HALE. I lost here\n"
	.string "twenty years ago.\p"
	.string "My whole team was WATER.\n"
	.string "One GRASS type ended my run.$"

EverGrandeCity_PokemonLeague_1F_Text_VeteranOfferAsk:
	.string "Five different first types.\n"
	.string "Think your team can do it?$"

EverGrandeCity_PokemonLeague_1F_Text_VeteranAccepted:
	.string "Then let's see them.\n"
	.string "Come back when you're ready.$"

EverGrandeCity_PokemonLeague_1F_Text_VeteranDecline:
	.string "Fair enough. The door\n"
	.string "isn't going anywhere.$"

EverGrandeCity_PokemonLeague_1F_Text_VeteranFail:
	.string "That's {STR_VAR_1} different types.\n"
	.string "I need five. Eggs don't count.$"

EverGrandeCity_PokemonLeague_1F_Text_VeteranPass:
	.string "Five strengths. Good.\n"
	.string "The doors won't scare you.$"

EverGrandeCity_PokemonLeague_1F_Text_VeteranReward:
	.string "Take this. I carried it\n"
	.string "for twenty years. Go on.$"

EverGrandeCity_PokemonLeague_1F_Text_VeteranNoRoom:
	.string "Your Bag is full!\n"
	.string "Make some room first.$"

EverGrandeCity_PokemonLeague_1F_Text_VeteranDone:
	.string "Go on, challenger.\n"
	.string "Make it past those doors.$"

@ --- Quest 2 texts: the registrar ---
EverGrandeCity_PokemonLeague_1F_Text_AttendantNotYet:
	.string "The book is for challengers\n"
	.string "with eight BADGES.$"

EverGrandeCity_PokemonLeague_1F_Text_AttendantOffer:
	.string "I'm the registrar. Every\n"
	.string "challenger signs the book.\p"
	.string "One line, for the next\n"
	.string "trainer who walks in.$"

EverGrandeCity_PokemonLeague_1F_Text_AttendantOfferAsk:
	.string "Will you write a line?$"

EverGrandeCity_PokemonLeague_1F_Text_AttendantDecline:
	.string "The pen will wait.\n"
	.string "It always does.$"

EverGrandeCity_PokemonLeague_1F_Text_AttendantAccepted:
	.string "Good. Have a look first.\n"
	.string "The last line is your rival's.$"

EverGrandeCity_PokemonLeague_1F_Text_RivalLineMay:
	.string "'I came to see what the top\n"
	.string "looks like.' - MAY$"

EverGrandeCity_PokemonLeague_1F_Text_RivalLineBrendan:
	.string "'I came to see what the top\n"
	.string "looks like.' - BRENDAN$"

EverGrandeCity_PokemonLeague_1F_Text_AttendantChooseLine:
	.string "Your line's not in yet.\n"
	.string "The pen's waiting.$"

EverGrandeCity_PokemonLeague_1F_Text_ChoiceTrust:
	.string "Trust your team.$"

EverGrandeCity_PokemonLeague_1F_Text_ChoiceLose:
	.string "Lose, and come back.$"

EverGrandeCity_PokemonLeague_1F_Text_ChoiceWalk:
	.string "Enjoy the walk up.$"

EverGrandeCity_PokemonLeague_1F_Text_ReadBackTrust:
	.string "'Trust your team.'\n"
	.string "Short. I like it.$"

EverGrandeCity_PokemonLeague_1F_Text_ReadBackLose:
	.string "'Lose, and come back.'\n"
	.string "Honest. I like it.$"

EverGrandeCity_PokemonLeague_1F_Text_ReadBackWalk:
	.string "'Enjoy the walk up.'\n"
	.string "Ha. Most forget the walk.$"

EverGrandeCity_PokemonLeague_1F_Text_AttendantReward:
	.string "For the book, a TOKEN.\n"
	.string "Spend it well, challenger.$"

EverGrandeCity_PokemonLeague_1F_Text_AttendantDeferred:
	.string "Take your time.\n"
	.string "The pen isn't going anywhere.$"

EverGrandeCity_PokemonLeague_1F_Text_AttendantNoRoom:
	.string "Your Bag is full!\n"
	.string "Make some room first.$"

EverGrandeCity_PokemonLeague_1F_Text_BookLineTrust:
	.string "'Trust your team.'\n"
	.string "- {PLAYER}$"

EverGrandeCity_PokemonLeague_1F_Text_BookLineLose:
	.string "'Lose, and come back.'\n"
	.string "- {PLAYER}$"

EverGrandeCity_PokemonLeague_1F_Text_BookLineWalk:
	.string "'Enjoy the walk up.'\n"
	.string "- {PLAYER}$"

