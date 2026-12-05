DewfordTown_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, DewfordTown_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, DewfordTown_OnFrame
	map_script MAP_SCRIPT_ON_LOAD, DewfordTown_OnLoad
	.byte 0

@ Reset the quest-marker gate on map entry. VAR_TEMP_3 is the
@ one-shot gate: it must be 0 for the OnFrame marker script to
@ run, and the marker sets it to 1 on its first run so the entry
@ stops matching. (An OnFrame entry that matches every frame eats
@ ALL player input, soft-locking the game on map entry.)
DewfordTown_OnLoad::
	setvar VAR_TEMP_3, 0
	@ Immersion: VAR_TEMP_4 is the fisherman's per-visit
	@ "talked once" flag (second talk shows gossip).
	setvar VAR_TEMP_4, 0
	end

DewfordTown_OnFrame:
	map_script_2 VAR_TEMP_3, 0, DewfordTown_EventScript_QuestMarker
	.2byte 0

DewfordTown_OnTransition:
	setflag FLAG_VISITED_DEWFORD_TOWN
	end

DewfordTown_EventScript_Briney::
	lock
	faceplayer
	goto_if_unset FLAG_DELIVERED_STEVEN_LETTER, DewfordTown_EventScript_ReturnToPetalburgPrompt
	message DewfordTown_Text_WhereAreWeBound
	waitmessage
	multichoicedefault 21, 6, MULTI_BRINEY_ON_DEWFORD, 2, FALSE
	switch VAR_RESULT
	case 0, DewfordTown_EventScript_ChoosePetalburg
	case 1, DewfordTown_EventScript_ChooseSlateport
	case 2, DewfordTown_EventScript_CancelSailSelect
	case MULTI_B_PRESSED, DewfordTown_EventScript_CancelSailSelect
	end

DewfordTown_EventScript_ChoosePetalburg::
	msgbox DewfordTown_Text_PetalburgWereSettingSail, MSGBOX_DEFAULT
	closemessage
	goto DewfordTown_EventScript_SailToPetalburg
	release
	end

DewfordTown_EventScript_ChooseSlateport::
	msgbox DewfordTown_Text_SlateportWereSettingSail, MSGBOX_DEFAULT
	closemessage
	goto DewfordTown_EventScript_SailToSlateport
	release
	end

DewfordTown_EventScript_CancelSailSelect::
	msgbox DewfordTown_Text_JustTellMeWhenYouNeedToSetSail, MSGBOX_DEFAULT
	closemessage
	release
	end

DewfordTown_EventScript_ReturnToPetalburgPrompt::
	msgbox DewfordTown_Text_SetSailBackToPetalburg, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, DewfordTown_EventScript_SailBackToPetalburg
	msgbox DewfordTown_Text_GoDeliverIllBeWaiting, MSGBOX_DEFAULT
	release
	end

DewfordTown_EventScript_SailBackToPetalburg::
	msgbox DewfordTown_Text_PetalburgWereSettingSail2, MSGBOX_DEFAULT
	closemessage
	goto DewfordTown_EventScript_SailToPetalburg
	end

DewfordTown_EventScript_Woman::
	@ Immersion: the town talks about what happened.
	@ Break-in news outranks the badge news.
	goto_if_set FLAG_MAY_BREAKIN_DONE, DewfordTown_EventScript_WomanBreakIn
	goto_if_set FLAG_BADGE02_GET, DewfordTown_EventScript_WomanBadge
	msgbox DewfordTown_Text_TinyIslandCommunity, MSGBOX_NPC
	end

DewfordTown_EventScript_TownSign::
	msgbox DewfordTown_Text_TownSign, MSGBOX_SIGN
	end

DewfordTown_EventScript_GymSign::
	msgbox DewfordTown_Text_GymSign, MSGBOX_SIGN
	end

DewfordTown_EventScript_HallSign::
	msgbox DewfordTown_Text_HallSign, MSGBOX_SIGN
	end

DewfordTown_EventScript_OldRodFisherman::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_OLD_ROD, DewfordTown_EventScript_FishermanPostRod
	msgbox DewfordTown_Text_GettingItchToFish, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, DewfordTown_EventScript_GiveOldRod
	goto_if_eq VAR_RESULT, NO, DewfordTown_EventScript_NotGettingItchToFish
	end

DewfordTown_EventScript_GiveOldRod::
	msgbox DewfordTown_Text_GiveYouOneOfMyRods, MSGBOX_DEFAULT
	giveitem ITEM_OLD_ROD
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_RECEIVED_OLD_ROD
	msgbox DewfordTown_Text_ThrowInFishingAdvice, MSGBOX_DEFAULT
	release
	end

DewfordTown_EventScript_NotGettingItchToFish::
	msgbox DewfordTown_Text_ThatsTooBadThen, MSGBOX_DEFAULT
	release
	end

DewfordTown_EventScript_HowsFishing::
	message DewfordTown_Text_HowsYourFishing
	waitmessage
	multichoice 20, 8, MULTI_HOWS_FISHING, TRUE
	goto_if_eq VAR_RESULT, 0, DewfordTown_EventScript_FishingExcellent
	goto_if_eq VAR_RESULT, 1, DewfordTown_EventScript_FishingNotSoGood
	end

DewfordTown_EventScript_FishingExcellent::
	msgbox DewfordTown_Text_GreatHaulInSomeBigOnes, MSGBOX_DEFAULT
	release
	end

DewfordTown_EventScript_FishingNotSoGood::
	msgbox DewfordTown_Text_FishingAdvice, MSGBOX_DEFAULT
	release
	end

DewfordTown_EventScript_SailToPetalburg::
	call EventScript_BackupMrBrineyLocation
	setobjectsubpriority LOCALID_DEWFORD_BRINEY, MAP_DEWFORD_TOWN, 0
	setobjectsubpriority LOCALID_PLAYER, MAP_DEWFORD_TOWN, 0
	applymovement LOCALID_DEWFORD_BRINEY, DewfordTown_Movement_BrineyBoardBoat
	waitmovement 0
	removeobject LOCALID_DEWFORD_BRINEY
	applymovement LOCALID_PLAYER, DewfordTown_Movement_PlayerBoardBoat
	waitmovement 0
	hideobjectat LOCALID_PLAYER, MAP_DEWFORD_TOWN
	call Common_EventScript_PlayBrineysBoatMusic
	applymovement LOCALID_DEWFORD_BOAT, DewfordTown_Movement_SailToPetalburg
	applymovement LOCALID_PLAYER, DewfordTown_Movement_SailToPetalburg
	waitmovement 0
	showobjectat LOCALID_PLAYER, MAP_ROUTE104
	call Common_EventScript_StopBrineysBoatMusic
	applymovement LOCALID_PLAYER, DewfordTown_Movement_ExitBoatPetalburg
	waitmovement 0
	showobjectat LOCALID_PLAYER, MAP_ROUTE104
	clearflag FLAG_HIDE_BRINEYS_HOUSE_MR_BRINEY
	clearflag FLAG_HIDE_BRINEYS_HOUSE_PEEKO
	clearflag FLAG_HIDE_ROUTE_104_MR_BRINEY_BOAT
	setflag FLAG_HIDE_MR_BRINEY_BOAT_DEWFORD_TOWN
	hideobjectat LOCALID_DEWFORD_BOAT, MAP_DEWFORD_TOWN
	setvar VAR_BOARD_BRINEY_BOAT_STATE, 2
	resetobjectsubpriority LOCALID_PLAYER, MAP_DEWFORD_TOWN
	warp MAP_ROUTE104_MR_BRINEYS_HOUSE, 5, 4
	copyvar VAR_BRINEY_LOCATION, VAR_0x8008
	waitstate
	release
	end

DewfordTown_EventScript_SailToSlateport::
	call EventScript_BackupMrBrineyLocation
	setobjectsubpriority LOCALID_DEWFORD_BRINEY, MAP_DEWFORD_TOWN, 0
	setobjectsubpriority LOCALID_PLAYER, MAP_DEWFORD_TOWN, 1
	applymovement LOCALID_DEWFORD_BRINEY, DewfordTown_Movement_BrineyBoardBoat
	waitmovement 0
	removeobject LOCALID_DEWFORD_BRINEY
	applymovement LOCALID_PLAYER, DewfordTown_Movement_PlayerBoardBoat
	waitmovement 0
	hideobjectat LOCALID_PLAYER, MAP_DEWFORD_TOWN
	call Common_EventScript_PlayBrineysBoatMusic
	applymovement LOCALID_DEWFORD_BOAT, DewfordTown_Movement_SailToSlateport
	applymovement LOCALID_PLAYER, DewfordTown_Movement_SailToSlateport
	waitmovement 0
	call Common_EventScript_StopBrineysBoatMusic
	showobjectat LOCALID_PLAYER, MAP_ROUTE109
	applymovement LOCALID_PLAYER, DewfordTown_Movement_ExitBoatSlateport
	waitmovement 0
	setobjectxyperm LOCALID_ROUTE109_BRINEY, 21, 26
	addobject LOCALID_ROUTE109_BRINEY
	setobjectsubpriority LOCALID_ROUTE109_BRINEY, MAP_ROUTE109, 0
	applymovement LOCALID_ROUTE109_BRINEY, DewfordTown_Movement_BrineyExitBoat
	waitmovement 0
	clearflag FLAG_HIDE_ROUTE_109_MR_BRINEY
	addobject LOCALID_ROUTE109_BOAT
	clearflag FLAG_HIDE_ROUTE_109_MR_BRINEY_BOAT
	setflag FLAG_HIDE_MR_BRINEY_BOAT_DEWFORD_TOWN
	hideobjectat LOCALID_DEWFORD_BOAT, MAP_DEWFORD_TOWN
	call_if_unset FLAG_DELIVERED_DEVON_GOODS, DewfordTown_EventScript_LandedSlateportDeliverGoods
	call_if_set FLAG_DELIVERED_DEVON_GOODS, DewfordTown_EventScript_LandedSlateport
	closemessage
	copyvar VAR_BRINEY_LOCATION, VAR_0x8008
	resetobjectsubpriority LOCALID_PLAYER, MAP_DEWFORD_TOWN
	resetobjectsubpriority LOCALID_ROUTE109_BRINEY, MAP_ROUTE109
	copyobjectxytoperm LOCALID_ROUTE109_BRINEY
	release
	end

DewfordTown_EventScript_LandedSlateportDeliverGoods::
	msgbox DewfordTown_Text_BrineyLandedInSlateportDeliverGoods, MSGBOX_DEFAULT
	return

DewfordTown_EventScript_LandedSlateport::
	msgbox DewfordTown_Text_BrineyLandedInSlateport, MSGBOX_DEFAULT
	return

DewfordTown_Movement_SailToPetalburg:
	walk_up
	walk_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_up
	walk_up
	walk_left
	walk_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_left
	walk_fast_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_faster_left
	walk_fast_left
	walk_fast_left
	walk_fast_up
	walk_fast_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

DewfordTown_Movement_SailToSlateport:
	walk_right
	walk_fast_right
	walk_fast_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_faster_right
	walk_fast_right
	walk_fast_right
	walk_fast_up
	walk_fast_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	step_end

DewfordTown_Movement_PlayerBoardBoat:
	walk_right
	walk_up
	step_end

DewfordTown_Movement_ExitBoatPetalburg:
	walk_up
	walk_up
	walk_up
	step_end

DewfordTown_Movement_ExitBoatSlateport:
	walk_up
	walk_up
	walk_up
	walk_in_place_faster_down
	step_end

DewfordTown_Movement_BrineyBoardBoat:
	walk_up
	step_end

DewfordTown_Movement_BrineyExitBoat:
	walk_up
	walk_up
	step_end

DewfordTown_EventScript_TrendyPhraseBoy::
	lock
	faceplayer
	call Common_EventScript_BufferTrendyPhrase
	msgbox DewfordTown_Text_XIsTheBiggestHappeningThingRight, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, DewfordTown_EventScript_ConfirmTrendyPhrase
	goto_if_eq VAR_RESULT, NO, DewfordTown_EventScript_RejectTrendyPhrase
	end

DewfordTown_EventScript_ConfirmTrendyPhrase::
	msgbox DewfordTown_Text_YeahDefinitionOfInRightNow, MSGBOX_DEFAULT
	release
	end

DewfordTown_EventScript_RejectTrendyPhrase::
	msgbox DewfordTown_Text_TellMeWhatsNewAndIn, MSGBOX_DEFAULT
	setvar VAR_0x8004, EASY_CHAT_TYPE_TRENDY_PHRASE
	call Common_ShowEasyChatScreen
	lock
	faceplayer
	goto_if_eq VAR_RESULT, TRUE, DewfordTown_EventScript_GiveNewTrendyPhrase
	goto_if_eq VAR_RESULT, FALSE, DewfordTown_EventScript_CancelNewTrendyPhrase
	end

DewfordTown_EventScript_GiveNewTrendyPhrase::
	incrementgamestat GAME_STAT_STARTED_TRENDS
	goto_if_eq VAR_0x8004, FALSE, DewfordTown_EventScript_PhraseNotTrendyEnough
	msgbox DewfordTown_Text_OfCourseIKnowAboutThat, MSGBOX_DEFAULT
	release
	end

DewfordTown_EventScript_CancelNewTrendyPhrase::
	msgbox DewfordTown_Text_HearOfAnyTrendsComeShareWithMe, MSGBOX_DEFAULT
	release
	end

DewfordTown_EventScript_PhraseNotTrendyEnough::
	msgbox DewfordTown_Text_XHuhIThinkYIsCool, MSGBOX_DEFAULT
	release
	end

DewfordTown_Text_TinyIslandCommunity:
	.string "DEWFORD is a tiny island community.\n"
	.string "If something gets trendy here,\l"
	.string "everyone picks up on it right away.$"

DewfordTown_Text_TownSign:
	.string "DEWFORD TOWN\n"
	.string "“A tiny island in the blue sea.”$"

DewfordTown_Text_GymSign:
	.string "DEWFORD TOWN POKéMON GYM\n"
	.string "LEADER: BRAWLY\l"
	.string "“A big wave in fighting!”$"

DewfordTown_Text_HallSign:
	.string "DEWFORD HALL\n"
	.string "“Everyone's information exchange!”$"

Route104_Text_LandedInDewfordDeliverLetter:
	.string "MR. BRINEY: Ahoy!\n"
	.string "We've hit land in DEWFORD.\p"
	.string "I suppose you're off to deliver that\n"
	.string "LETTER to, who was it now, STEVEN!$"

DewfordTown_Text_SetSailBackToPetalburg:
	.string "MR. BRINEY: Have you delivered your\n"
	.string "LETTER?\p"
	.string "Or were you meaning to sail back to\n"
	.string "PETALBURG?$"

DewfordTown_Text_PetalburgWereSettingSail2:
	.string "MR. BRINEY: PETALBURG it is, then!\p"
	.string "Anchors aweigh!\n"
	.string "PEEKO, we're setting sail, my darling!$"

DewfordTown_Text_GoDeliverIllBeWaiting:
	.string "MR. BRINEY: Then you go on and deliver\n"
	.string "the LETTER. I'll be waiting.$"

DewfordTown_Text_BrineyLandedInDewford:
	.string "MR. BRINEY: Ahoy!\n"
	.string "We've hit land in DEWFORD!\p"
	.string "You just go on and tell me whenever\n"
	.string "you want to set sail again!$"

DewfordTown_Text_WhereAreWeBound:
	.string "MR. BRINEY: Ahoy!\n"
	.string "For you, I'll go out to sea anytime!\p"
	.string "Now, my friend, where are we bound?$"

DewfordTown_Text_PetalburgWereSettingSail:
	.string "MR. BRINEY: PETALBURG, is it?\p"
	.string "Anchors aweigh!\n"
	.string "PEEKO, we're setting sail, my darling!$"

DewfordTown_Text_SlateportWereSettingSail:
	.string "MR. BRINEY: SLATEPORT, is it?\p"
	.string "Anchors aweigh!\n"
	.string "PEEKO, we're setting sail, my darling!$"

DewfordTown_Text_JustTellMeWhenYouNeedToSetSail:
	.string "MR. BRINEY: You just tell me whenever\n"
	.string "you need to set sail again!$"

DewfordTown_Text_GettingItchToFish:
	.string "This is a renowned fishing spot.\n"
	.string "Are you getting the itch to fish?$"

DewfordTown_Text_GiveYouOneOfMyRods:
	.string "I hear you, and I like what\n"
	.string "you're saying!\p"
	.string "I'll give you one of my fishing RODS.$"

DewfordTown_Text_ThrowInFishingAdvice:
	.string "And, as an added bonus, I'll even throw\n"
	.string "in a little fishing advice!\p"
	.string "First, you want to face the water,\n"
	.string "then use the ROD.\p"
	.string "Focus your mind…\n"
	.string "If you get a bite, pull on the ROD.\p"
	.string "Sometimes you can snag something\n"
	.string "immediately, but with bigger catches,\l"
	.string "you need to time the pulls on your ROD\l"
	.string "to haul them in.$"

DewfordTown_Text_ThatsTooBadThen:
	.string "Oh, is that so?\n"
	.string "That's too bad, then.$"

DewfordTown_Text_HowsYourFishing:
	.string "Yo!\n"
	.string "How's your fishing?$"

DewfordTown_Text_GreatHaulInSomeBigOnes:
	.string "Is that right! That's great!\n"
	.string "Haul in some big ones!$"

DewfordTown_Text_FishingAdvice:
	.string "Oh, hey, don't get down on yourself!\n"
	.string "I'll give you a little fishing advice.\p"
	.string "First, you want to face the water,\n"
	.string "then use the ROD.\p"
	.string "Focus your mind…\n"
	.string "If you get a bite, pull the ROD.\p"
	.string "Sometimes you can snag something\n"
	.string "immediately, but with bigger catches,\l"
	.string "you need to time the pulls on your ROD\l"
	.string "to haul them in.$"

DewfordTown_Text_XIsTheBiggestHappeningThingRight:
	.string "I like what's hip, happening, and trendy.\n"
	.string "I'm always checking it out.\p"
	.string "Listen, have you heard about this new\n"
	.string "“{STR_VAR_1}”?\p"
	.string "That's right!\n"
	.string "Of course you know!\p"
	.string "I mean, sheesh,\n"
	.string "“{STR_VAR_1}”…\l"
	.string "It's the hottest thing in cool!\p"
	.string "Wherever you're from,\n"
	.string "“{STR_VAR_1}”\l"
	.string "is the biggest happening thing, right?$"

DewfordTown_Text_TellMeWhatsNewAndIn:
	.string "Hunh?\n"
	.string "It's not the hip and happening thing?\p"
	.string "Well, hey, you have to tell me,\n"
	.string "what's new and what's “in”?$"

DewfordTown_Text_OfCourseIKnowAboutThat:
	.string "Hunh?\n"
	.string "“{STR_VAR_2}”?\p"
	.string "… …\p"
	.string "…Uh… Yeah! That's right!\n"
	.string "Yeah, I knew that! Knew it all along!\p"
	.string "Of course I know about that!\n"
	.string "“{STR_VAR_2},” right?\p"
	.string "Yeah, that's it, it's there!\n"
	.string "Isn't “{STR_VAR_2}”\l"
	.string "the coolest, or what?\p"
	.string "It's the hippest thing in hip.\n"
	.string "You think I'd not know about it?\p"
	.string "“{STR_VAR_1}”…\n"
	.string "It's, like, so five minutes ago.\p"
	.string "Now, “{STR_VAR_2}” is\n"
	.string "what's vital and in tune with the times!$"

DewfordTown_Text_XHuhIThinkYIsCool:
	.string "Hmm…\n"
	.string "“{STR_VAR_2},” huh?\p"
	.string "But personally, I think\n"
	.string "“{STR_VAR_1}”\l"
	.string "is what's real in cool.$"

DewfordTown_Text_HearOfAnyTrendsComeShareWithMe:
	.string "Well, if you hear of any happening new\n"
	.string "trends, come share them with me, okay?$"

DewfordTown_Text_YeahDefinitionOfInRightNow:
	.string "Yeah, absolutely right!\p"
	.string "“{STR_VAR_1}” is the\n"
	.string "definition of “in” right now.$"

@ =====================================================================
@ DEWFORD STORY QUESTS 1, 3 and 4
@
@ Quest vars (defined by the finisher; do NOT define here):
@   VAR_DEWFORD_GAUNTLET_QUEST 0x4120 (Q1 Granite Gauntlet)
@   VAR_DEWFORD_LEDGER_QUEST   0x4122 (Q3 Ferry Ledger)
@   VAR_DEWFORD_LOAD_QUEST     0x4123 (Q4 Heavy Load)
@ Q1 states: 0 not offered, 1 active (0 won), 2 one won, 3 two won,
@   4 ready to hand in, 5 done.
@ Q3 states: 0 not offered, 1 active, 2 sailor lead, 3 dockworker
@   lead, 4 night boat found, 5 done. Gated on FLAG_BADGE02_GET.
@ Q4 states: 0 not offered, 1 active, 2 done. Gated on
@   FLAG_BADGE02_GET. Weigh-in threshold 50 kg (500 hectograms).
@ New map objects are clustered on tiles next to existing objects
@ (Woman at (7,12), Briney (12,9), boat (12,8)). Walkability was
@ checked against data/layouts/DewfordTown/map.bin (finisher audit):
@ MARINA (7,13), gauntlet trio (8,13)/(9,13)/(8,14), JOE (11,9)
@ and the hermit (16,7) are all on walkable land; HAL and SAM were
@ on ocean-water tiles and were moved onto land (see quest 3 note).
@ Brodie should still eyeball the placements in Porymap.
@ Dialogue rule: max 2 lines per page, \p after every 2 lines,
@ no em dashes inside .string blocks. Reward order everywhere:
@ bag checks first, closing msgbox, closemessage, giveitem(s),
@ setvar last.
@ =====================================================================

@ ---------------------------------------------------------------------
@ Quest markers: one OnFrame script for the three givers.
@ One-shot per map entry (VAR_TEMP_3 set to 1 on the first line).
@ "!" when a quest can be offered, "?" when it is ready to hand in.
@ The badge-locked quests show NO marker before the badge.
@ addobject each bubbled NPC first (spawn-rect rule).
@ ---------------------------------------------------------------------
DewfordTown_EventScript_QuestMarker::
	setvar VAR_TEMP_3, 1
	addobject LOCALID_DEWFORD_SWIMMER
	addobject LOCALID_DEWFORD_CAPTAIN
	addobject LOCALID_DEWFORD_DOCKWORKER
	goto_if_eq VAR_DEWFORD_GAUNTLET_QUEST, 0, DewfordTown_EventScript_QuestMarkerSwimmerExclaim
	goto_if_eq VAR_DEWFORD_GAUNTLET_QUEST, 4, DewfordTown_EventScript_QuestMarkerSwimmerQuestion
	goto DewfordTown_EventScript_QuestMarkerCaptain

DewfordTown_EventScript_QuestMarkerSwimmerExclaim::
	applymovement LOCALID_DEWFORD_SWIMMER, Common_Movement_ExclamationMark
	goto DewfordTown_EventScript_QuestMarkerCaptain

DewfordTown_EventScript_QuestMarkerSwimmerQuestion::
	applymovement LOCALID_DEWFORD_SWIMMER, Common_Movement_QuestionMark
	goto DewfordTown_EventScript_QuestMarkerCaptain

DewfordTown_EventScript_QuestMarkerCaptain::
	goto_if_unset FLAG_BADGE02_GET, DewfordTown_EventScript_QuestMarkerDockworker
	goto_if_eq VAR_DEWFORD_LEDGER_QUEST, 0, DewfordTown_EventScript_QuestMarkerCaptainExclaim
	goto_if_eq VAR_DEWFORD_LEDGER_QUEST, 4, DewfordTown_EventScript_QuestMarkerCaptainQuestion
	goto DewfordTown_EventScript_QuestMarkerDockworker

DewfordTown_EventScript_QuestMarkerCaptainExclaim::
	applymovement LOCALID_DEWFORD_CAPTAIN, Common_Movement_ExclamationMark
	goto DewfordTown_EventScript_QuestMarkerDockworker

DewfordTown_EventScript_QuestMarkerCaptainQuestion::
	applymovement LOCALID_DEWFORD_CAPTAIN, Common_Movement_QuestionMark
	goto DewfordTown_EventScript_QuestMarkerDockworker

DewfordTown_EventScript_QuestMarkerDockworker::
	goto_if_unset FLAG_BADGE02_GET, DewfordTown_EventScript_QuestMarkerEnd
	goto_if_eq VAR_DEWFORD_LOAD_QUEST, 0, DewfordTown_EventScript_QuestMarkerDockworkerExclaim
	goto_if_eq VAR_DEWFORD_LOAD_QUEST, 1, DewfordTown_EventScript_QuestMarkerDockworkerCheckHeavy
	goto DewfordTown_EventScript_QuestMarkerEnd

DewfordTown_EventScript_QuestMarkerDockworkerExclaim::
	applymovement LOCALID_DEWFORD_DOCKWORKER, Common_Movement_ExclamationMark
	goto DewfordTown_EventScript_QuestMarkerEnd

DewfordTown_EventScript_QuestMarkerDockworkerCheckHeavy::
	special GetHeaviestPartyMonWeight
	goto_if_ge VAR_0x8005, 500, DewfordTown_EventScript_QuestMarkerDockworkerQuestion
	goto DewfordTown_EventScript_QuestMarkerEnd

DewfordTown_EventScript_QuestMarkerDockworkerQuestion::
	applymovement LOCALID_DEWFORD_DOCKWORKER, Common_Movement_QuestionMark
	goto DewfordTown_EventScript_QuestMarkerEnd

DewfordTown_EventScript_QuestMarkerEnd::
	end

@ ---------------------------------------------------------------------
@ QUEST 1 - THE GRANITE GAUNTLET (open, no badge gate)
@ Giver: MARINA the swimmer at (7,13). Three trainer battles back
@ to back with NO heal between them, chained inline in this one
@ script: after each win the next battle starts at once. A loss
@ whites out as normal and the var stays at 1/2/3; talking to
@ MARINA again resets a broken streak (2/3) to 1 and re-offers.
@ Trainer flags are cleared on accept so a retry re-fights all
@ three (trainerbattle would otherwise skip already-beaten
@ trainers). Cutscene battles use trainerbattle_object with
@ VAR_LAST_TALKED set first, per the cutscene-battle rule.
@ ---------------------------------------------------------------------
DewfordTown_EventScript_Swimmer::
	lock
	faceplayer
	goto_if_eq VAR_DEWFORD_GAUNTLET_QUEST, 5, DewfordTown_EventScript_GauntletDone
	goto_if_eq VAR_DEWFORD_GAUNTLET_QUEST, 4, DewfordTown_EventScript_GauntletHandIn
	goto_if_eq VAR_DEWFORD_GAUNTLET_QUEST, 2, DewfordTown_EventScript_GauntletStreakBroken
	goto_if_eq VAR_DEWFORD_GAUNTLET_QUEST, 3, DewfordTown_EventScript_GauntletStreakBroken
	goto DewfordTown_EventScript_GauntletOffer

DewfordTown_EventScript_GauntletStreakBroken::
	msgbox DewfordTown_Text_GauntletStreakBroken, MSGBOX_DEFAULT
	setvar VAR_DEWFORD_GAUNTLET_QUEST, 1
	goto DewfordTown_EventScript_GauntletOffer

DewfordTown_EventScript_GauntletOffer::
	msgbox DewfordTown_Text_GauntletOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, DewfordTown_EventScript_GauntletAccept
	goto_if_eq VAR_RESULT, NO, DewfordTown_EventScript_GauntletDecline
	end

DewfordTown_EventScript_GauntletDecline::
	msgbox DewfordTown_Text_GauntletDecline, MSGBOX_DEFAULT
	release
	end

DewfordTown_EventScript_GauntletAccept::
	cleartrainerflag TRAINER_GAUNTLET_SWIMMER
	cleartrainerflag TRAINER_GAUNTLET_SAILOR
	cleartrainerflag TRAINER_GAUNTLET_FISHER
	setvar VAR_DEWFORD_GAUNTLET_QUEST, 1
	@ CUTSCENE - "The gauntlet call": MARINA hypes the player,
	@ then the three trainers step forward one by one ("!" with
	@ SE_PIN, then a step in place toward the player). Short
	@ and skippable by design: no walking, no long speech.
	addobject LOCALID_DEWFORD_GAUNTLET_SWIMMER
	playse SE_PIN
	applymovement LOCALID_DEWFORD_GAUNTLET_SWIMMER, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_DEWFORD_GAUNTLET_SWIMMER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	delay 10
	addobject LOCALID_DEWFORD_GAUNTLET_SAILOR
	playse SE_PIN
	applymovement LOCALID_DEWFORD_GAUNTLET_SAILOR, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_DEWFORD_GAUNTLET_SAILOR, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	delay 10
	addobject LOCALID_DEWFORD_GAUNTLET_FISHER
	playse SE_PIN
	applymovement LOCALID_DEWFORD_GAUNTLET_FISHER, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_DEWFORD_GAUNTLET_FISHER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	delay 10
	msgbox DewfordTown_Text_GauntletHype, MSGBOX_DEFAULT
	closemessage
	@ Battle 1: KAI the swimmer. A loss whites out here and the
	@ script stops; the var stays 1 and MARINA re-offers.
	setvar VAR_LAST_TALKED, LOCALID_DEWFORD_GAUNTLET_SWIMMER
	trainerbattle_object LOCALID_DEWFORD_GAUNTLET_SWIMMER, TRAINER_GAUNTLET_SWIMMER, DewfordTown_Text_GauntletSwimmerIntro, DewfordTown_Text_GauntletSwimmerDefeat
	setvar VAR_DEWFORD_GAUNTLET_QUEST, 2
	playse SE_PIN
	applymovement LOCALID_DEWFORD_GAUNTLET_SAILOR, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox DewfordTown_Text_GauntletSecond, MSGBOX_DEFAULT
	closemessage
	@ Battle 2: PETE the sailor.
	setvar VAR_LAST_TALKED, LOCALID_DEWFORD_GAUNTLET_SAILOR
	trainerbattle_object LOCALID_DEWFORD_GAUNTLET_SAILOR, TRAINER_GAUNTLET_SAILOR, DewfordTown_Text_GauntletSailorIntro, DewfordTown_Text_GauntletSailorDefeat
	setvar VAR_DEWFORD_GAUNTLET_QUEST, 3
	playse SE_PIN
	applymovement LOCALID_DEWFORD_GAUNTLET_FISHER, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox DewfordTown_Text_GauntletThird, MSGBOX_DEFAULT
	closemessage
	@ Battle 3: NED the fisher.
	setvar VAR_LAST_TALKED, LOCALID_DEWFORD_GAUNTLET_FISHER
	trainerbattle_object LOCALID_DEWFORD_GAUNTLET_FISHER, TRAINER_GAUNTLET_FISHER, DewfordTown_Text_GauntletFisherIntro, DewfordTown_Text_GauntletFisherDefeat
	setvar VAR_DEWFORD_GAUNTLET_QUEST, 4
	msgbox DewfordTown_Text_GauntletWon, MSGBOX_DEFAULT
	release
	end

DewfordTown_EventScript_GauntletHandIn::
	@ Bag space for BOTH rewards is checked before anything is
	@ given, so a full bag keeps the quest ready (var stays 4).
	checkitemspace ITEM_UNCOMMON_TOKEN
	goto_if_eq VAR_RESULT, FALSE, DewfordTown_EventScript_GauntletNoRoom
	checkitemspace ITEM_WATER_SHARD, 2
	goto_if_eq VAR_RESULT, FALSE, DewfordTown_EventScript_GauntletNoRoom
	msgbox DewfordTown_Text_GauntletHandIn, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_UNCOMMON_TOKEN
	giveitem ITEM_WATER_SHARD, 2
	setvar VAR_DEWFORD_GAUNTLET_QUEST, 5
	release
	end

DewfordTown_EventScript_GauntletNoRoom::
	msgbox DewfordTown_Text_GauntletNoRoom, MSGBOX_DEFAULT
	release
	end

DewfordTown_EventScript_GauntletDone::
	@ Immersion: after the break-in, MARINA talks about it.
	goto_if_set FLAG_MAY_BREAKIN_DONE, DewfordTown_EventScript_GauntletDoneBreakIn
	msgbox DewfordTown_Text_GauntletDone, MSGBOX_DEFAULT
	release
	end

@ Gauntlet trainers, talked to directly. They never start a battle
@ on their own: the gauntlet only runs from MARINA's cutscene, so
@ there is no way to fight one out of order or mid-chain.
DewfordTown_EventScript_GauntletSwimmer::
	lock
	faceplayer
	goto_if_eq VAR_DEWFORD_GAUNTLET_QUEST, 2, DewfordTown_EventScript_GauntletSwimmerBeaten
	goto_if_eq VAR_DEWFORD_GAUNTLET_QUEST, 3, DewfordTown_EventScript_GauntletSwimmerBeaten
	goto_if_eq VAR_DEWFORD_GAUNTLET_QUEST, 4, DewfordTown_EventScript_GauntletSwimmerBeaten
	goto_if_eq VAR_DEWFORD_GAUNTLET_QUEST, 5, DewfordTown_EventScript_GauntletSwimmerBeaten
	msgbox DewfordTown_Text_GauntletSwimmerChallenge, MSGBOX_DEFAULT
	release
	end

DewfordTown_EventScript_GauntletSwimmerBeaten::
	msgbox DewfordTown_Text_GauntletSwimmerBeaten, MSGBOX_DEFAULT
	release
	end

DewfordTown_EventScript_GauntletSailor::
	lock
	faceplayer
	goto_if_eq VAR_DEWFORD_GAUNTLET_QUEST, 3, DewfordTown_EventScript_GauntletSailorBeaten
	goto_if_eq VAR_DEWFORD_GAUNTLET_QUEST, 4, DewfordTown_EventScript_GauntletSailorBeaten
	goto_if_eq VAR_DEWFORD_GAUNTLET_QUEST, 5, DewfordTown_EventScript_GauntletSailorBeaten
	msgbox DewfordTown_Text_GauntletSailorChallenge, MSGBOX_DEFAULT
	release
	end

DewfordTown_EventScript_GauntletSailorBeaten::
	msgbox DewfordTown_Text_GauntletSailorBeaten, MSGBOX_DEFAULT
	release
	end

DewfordTown_EventScript_GauntletFisher::
	lock
	faceplayer
	goto_if_eq VAR_DEWFORD_GAUNTLET_QUEST, 4, DewfordTown_EventScript_GauntletFisherBeaten
	goto_if_eq VAR_DEWFORD_GAUNTLET_QUEST, 5, DewfordTown_EventScript_GauntletFisherBeaten
	msgbox DewfordTown_Text_GauntletFisherChallenge, MSGBOX_DEFAULT
	release
	end

DewfordTown_EventScript_GauntletFisherBeaten::
	msgbox DewfordTown_Text_GauntletFisherBeaten, MSGBOX_DEFAULT
	release
	end

@ ---------------------------------------------------------------------
@ QUEST 3 - THE FERRY LEDGER (locked until BRAWLY is beaten)
@ Giver: CAPT. HAL at (10,9), at the foot of the pier by the boat.
@ Rumour chain: captain -> sailor JOE (11,9) -> dockworker SAM
@ (12,11) -> night boat. (Audit fix: HAL was on a water tile at
@ (13,8) and SAM was in the water at (12,10); both moved one tile
@ onto land. HAL talks from (9,9), SAM from (11,11)/(13,11)/(12,12).)
@ The trail ends at a boat chartered at night by "a buyer".
@ Nobody names Eclipse. The rival is present only as a trace: the
@ TOKENS in the ledger.
@ ---------------------------------------------------------------------
DewfordTown_EventScript_Captain::
	lock
	faceplayer
	goto_if_unset FLAG_BADGE02_GET, DewfordTown_EventScript_CaptainLocked
	goto_if_eq VAR_DEWFORD_LEDGER_QUEST, 0, DewfordTown_EventScript_LedgerOffer
	goto_if_eq VAR_DEWFORD_LEDGER_QUEST, 1, DewfordTown_EventScript_LedgerRemindSailor
	goto_if_eq VAR_DEWFORD_LEDGER_QUEST, 2, DewfordTown_EventScript_LedgerRemindDockworker
	goto_if_eq VAR_DEWFORD_LEDGER_QUEST, 3, DewfordTown_EventScript_LedgerRemindNightBoat
	goto_if_eq VAR_DEWFORD_LEDGER_QUEST, 4, DewfordTown_EventScript_LedgerHandIn
	goto_if_eq VAR_DEWFORD_LEDGER_QUEST, 5, DewfordTown_EventScript_LedgerDone
	release
	end

DewfordTown_EventScript_CaptainLocked::
	msgbox DewfordTown_Text_CaptainLocked, MSGBOX_DEFAULT
	release
	end

DewfordTown_EventScript_LedgerOffer::
	msgbox DewfordTown_Text_LedgerOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, DewfordTown_EventScript_LedgerAccept
	goto_if_eq VAR_RESULT, NO, DewfordTown_EventScript_LedgerDecline
	end

DewfordTown_EventScript_LedgerAccept::
	setvar VAR_DEWFORD_LEDGER_QUEST, 1
	msgbox DewfordTown_Text_LedgerAccept, MSGBOX_DEFAULT
	release
	end

DewfordTown_EventScript_LedgerDecline::
	msgbox DewfordTown_Text_LedgerDecline, MSGBOX_DEFAULT
	release
	end

DewfordTown_EventScript_LedgerRemindSailor::
	msgbox DewfordTown_Text_LedgerRemindSailor, MSGBOX_DEFAULT
	release
	end

DewfordTown_EventScript_LedgerRemindDockworker::
	msgbox DewfordTown_Text_LedgerRemindDockworker, MSGBOX_DEFAULT
	release
	end

DewfordTown_EventScript_LedgerRemindNightBoat::
	msgbox DewfordTown_Text_LedgerRemindNightBoat, MSGBOX_DEFAULT
	release
	end

DewfordTown_EventScript_LedgerHandIn::
	@ Bag space for BOTH rewards is checked before anything is
	@ given, so a full bag keeps the quest ready (var stays 4).
	checkitemspace ITEM_UNCOMMON_TOKEN
	goto_if_eq VAR_RESULT, FALSE, DewfordTown_EventScript_LedgerNoRoom
	checkitemspace ITEM_COMMON_TOKEN, 2
	goto_if_eq VAR_RESULT, FALSE, DewfordTown_EventScript_LedgerNoRoom
	msgbox DewfordTown_Text_LedgerHandIn, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_UNCOMMON_TOKEN
	giveitem ITEM_COMMON_TOKEN, 2
	setvar VAR_DEWFORD_LEDGER_QUEST, 5
	release
	end

DewfordTown_EventScript_LedgerNoRoom::
	msgbox DewfordTown_Text_LedgerNoRoom, MSGBOX_DEFAULT
	release
	end

DewfordTown_EventScript_LedgerDone::
	@ Immersion: after the break-in, HAL connects the dots.
	goto_if_set FLAG_MAY_BREAKIN_DONE, DewfordTown_EventScript_LedgerDoneBreakIn
	msgbox DewfordTown_Text_LedgerDone, MSGBOX_DEFAULT
	release
	end

@ Lead 1: the sailor. Only advances the ledger while it is at
@ state 1; any other time he is a flavour NPC.
DewfordTown_EventScript_Sailor::
	lock
	faceplayer
	goto_if_eq VAR_DEWFORD_LEDGER_QUEST, 1, DewfordTown_EventScript_SailorLead
	@ Immersion: JOE's flavour line changes after the break-in.
	goto_if_set FLAG_MAY_BREAKIN_DONE, DewfordTown_EventScript_SailorBreakIn
	msgbox DewfordTown_Text_SailorFlavour, MSGBOX_DEFAULT
	release
	end

DewfordTown_EventScript_SailorLead::
	msgbox DewfordTown_Text_SailorLead, MSGBOX_DEFAULT
	setvar VAR_DEWFORD_LEDGER_QUEST, 2
	release
	end

@ ---------------------------------------------------------------------
@ QUEST 4 - THE HEAVY LOAD (locked until BRAWLY is beaten)
@ Giver: SAM the dockworker at (12,11). Same NPC the ledger chain
@ points to. Weigh-in: GetHeaviestPartyMonWeight stores the
@ heaviest party weight (hectograms) in VAR_0x8005; 50 kg = 500.
@ ---------------------------------------------------------------------
DewfordTown_EventScript_Dockworker::
	lock
	faceplayer
	@ Ledger leads take priority: the same talk advances the
	@ rumour chain before any weigh-in business.
	goto_if_eq VAR_DEWFORD_LEDGER_QUEST, 2, DewfordTown_EventScript_DockworkerLedgerLead
	goto_if_eq VAR_DEWFORD_LEDGER_QUEST, 3, DewfordTown_EventScript_DockworkerNightBoat
	goto_if_unset FLAG_BADGE02_GET, DewfordTown_EventScript_DockworkerLocked
	goto_if_eq VAR_DEWFORD_LOAD_QUEST, 0, DewfordTown_EventScript_LoadOffer
	goto_if_eq VAR_DEWFORD_LOAD_QUEST, 1, DewfordTown_EventScript_LoadWeighIn
	goto_if_eq VAR_DEWFORD_LOAD_QUEST, 2, DewfordTown_EventScript_LoadDone
	release
	end

DewfordTown_EventScript_DockworkerLocked::
	msgbox DewfordTown_Text_DockworkerLocked, MSGBOX_DEFAULT
	release
	end

@ Lead 2: the dockworker knows about the night boat, but has not
@ shown it yet. State 2 -> 3.
DewfordTown_EventScript_DockworkerLedgerLead::
	msgbox DewfordTown_Text_DockworkerLedgerLead, MSGBOX_DEFAULT
	setvar VAR_DEWFORD_LEDGER_QUEST, 3
	release
	end

@ Lead 3: the night boat, found. CUTSCENE - "Across the water":
@ SAM spots the boat, "?" with SE_PIN, turns to face the water
@ (north, toward the boat), a beat, then the line. The boat is
@ chartered by "a buyer". Nobody names Eclipse. State 3 -> 4.
DewfordTown_EventScript_DockworkerNightBoat::
	playse SE_PIN
	applymovement LOCALID_DEWFORD_DOCKWORKER, Common_Movement_QuestionMark
	waitmovement 0
	delay 20
	applymovement LOCALID_DEWFORD_DOCKWORKER, Common_Movement_FaceUp
	waitmovement 0
	delay 20
	msgbox DewfordTown_Text_DockworkerNightBoat, MSGBOX_DEFAULT
	applymovement LOCALID_DEWFORD_DOCKWORKER, Common_Movement_FacePlayer
	waitmovement 0
	setvar VAR_DEWFORD_LEDGER_QUEST, 4
	release
	end

DewfordTown_EventScript_LoadOffer::
	msgbox DewfordTown_Text_LoadOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, DewfordTown_EventScript_LoadAccept
	goto_if_eq VAR_RESULT, NO, DewfordTown_EventScript_LoadDecline
	end

DewfordTown_EventScript_LoadAccept::
	setvar VAR_DEWFORD_LOAD_QUEST, 1
	goto DewfordTown_EventScript_LoadWeighIn

DewfordTown_EventScript_LoadDecline::
	msgbox DewfordTown_Text_LoadDecline, MSGBOX_DEFAULT
	release
	end

DewfordTown_EventScript_LoadWeighIn::
	special GetHeaviestPartyMonWeight
	goto_if_ge VAR_0x8005, 500, DewfordTown_EventScript_LoadWinch
	msgbox DewfordTown_Text_LoadTooLight, MSGBOX_DEFAULT
	release
	end

DewfordTown_EventScript_LoadWinch::
	@ Bag space for BOTH rewards is checked before the scene
	@ plays, so a full bag keeps the quest ready (var stays 1)
	@ instead of replaying the winch scene for nothing.
	checkitemspace ITEM_UNCOMMON_TOKEN
	goto_if_eq VAR_RESULT, FALSE, DewfordTown_EventScript_LoadNoRoom
	checkitemspace ITEM_COMMON_TOKEN, 2
	goto_if_eq VAR_RESULT, FALSE, DewfordTown_EventScript_LoadNoRoom
	@ CUTSCENE - "The winch strains": SAM "!"s, leans into the
	@ winch (faces the water, steps in place), a beat, then the
	@ crate swings past. SAM does NOT read the label; the
	@ player does: "bound for a buyer". Nobody names Eclipse.
	playse SE_PIN
	applymovement LOCALID_DEWFORD_DOCKWORKER, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_DEWFORD_DOCKWORKER, Common_Movement_FaceUp
	waitmovement 0
	applymovement LOCALID_DEWFORD_DOCKWORKER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	delay 20
	playse SE_SUCCESS
	msgbox DewfordTown_Text_LoadWinchScene, MSGBOX_DEFAULT
	msgbox DewfordTown_Text_LoadHandIn, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_UNCOMMON_TOKEN
	giveitem ITEM_COMMON_TOKEN, 2
	setvar VAR_DEWFORD_LOAD_QUEST, 2
	release
	end

DewfordTown_EventScript_LoadNoRoom::
	msgbox DewfordTown_Text_LoadNoRoom, MSGBOX_DEFAULT
	release
	end

DewfordTown_EventScript_LoadDone::
	@ Immersion: after the break-in, SAM talks about it.
	goto_if_set FLAG_MAY_BREAKIN_DONE, DewfordTown_EventScript_LoadDoneBreakIn
	msgbox DewfordTown_Text_LoadDone, MSGBOX_DEFAULT
	release
	end

@ =====================================================================
@ DEWFORD QUEST TEXTS (1-2 sentences per box, 2 lines max per page)
@ =====================================================================

DewfordTown_Text_GauntletOffer:
	.string "I'm MARINA. I run the beach\n"
	.string "gauntlet.\p"
	.string "Three TRAINERS, one after the\n"
	.string "other. No healing in between.\p"
	.string "Beat all three and I'll make\n"
	.string "it worth your while. In?$"

DewfordTown_Text_GauntletDecline:
	.string "No guts, no glory!\n"
	.string "Come back anytime.$"

DewfordTown_Text_GauntletStreakBroken:
	.string "Your streak broke when you\n"
	.string "went down. That's the rule.\p"
	.string "Talk to me and we'll start\n"
	.string "the gauntlet over.$"

DewfordTown_Text_GauntletHype:
	.string "That's the spirit!\n"
	.string "KAI! You're up first!$"

DewfordTown_Text_GauntletSecond:
	.string "One down! Two to go!\n"
	.string "PETE! You're up next!$"

DewfordTown_Text_GauntletThird:
	.string "Two down! One to go!\n"
	.string "NED! Finish this!$"

DewfordTown_Text_GauntletWon:
	.string "Three in a row! Incredible!\n"
	.string "Come talk to me, champ!$"

DewfordTown_Text_GauntletHandIn:
	.string "Three in a row, no healing.\n"
	.string "That's real beach strength!\p"
	.string "Here. An UNCOMMON TOKEN\n"
	.string "and two WATER SHARDS.$"

DewfordTown_Text_GauntletNoRoom:
	.string "Your bag's too full for the\n"
	.string "TOKEN and SHARDS. Make room!$"

DewfordTown_Text_GauntletDone:
	.string "The beach still talks about\n"
	.string "that gauntlet run of yours!$"

DewfordTown_Text_GauntletSwimmerIntro:
	.string "The sea made me strong!\n"
	.string "Let's see what you've got!$"

DewfordTown_Text_GauntletSwimmerDefeat:
	.string "Soaked... and beaten.\n"
	.string "You're good, kid.$"

DewfordTown_Text_GauntletSwimmerChallenge:
	.string "MARINA runs the show.\n"
	.string "Three of us, no healing!$"

DewfordTown_Text_GauntletSwimmerBeaten:
	.string "You beat me fair and square.\n"
	.string "The sea saw it!$"

DewfordTown_Text_GauntletSailorIntro:
	.string "Ha! I bench-press anchors!\n"
	.string "Come on, then!$"

DewfordTown_Text_GauntletSailorDefeat:
	.string "Ugh... My anchor arms...\n"
	.string "Feel like seaweed.$"

DewfordTown_Text_GauntletSailorChallenge:
	.string "Second in line, that's me.\n"
	.string "MARINA calls the order!$"

DewfordTown_Text_GauntletSailorBeaten:
	.string "Anchors away... I mean,\n"
	.string "you win. Well fought!$"

DewfordTown_Text_GauntletFisherIntro:
	.string "I haul in monsters daily.\n"
	.string "You're just another catch!$"

DewfordTown_Text_GauntletFisherDefeat:
	.string "Reel it in...\n"
	.string "That's a big one, all right.$"

DewfordTown_Text_GauntletFisherChallenge:
	.string "Last in line. The big one.\n"
	.string "Talk to MARINA to start!$"

DewfordTown_Text_GauntletFisherBeaten:
	.string "You reeled me in, kid.\n"
	.string "Fair catch, fair catch.$"

DewfordTown_Text_CaptainLocked:
	.string "Sorry, kid. The ferry's for\n"
	.string "GYM winners. Beat BRAWLY first.$"

DewfordTown_Text_LedgerOffer:
	.string "I'm CAPT. HAL. I run the ferry.\p"
	.string "My ledger shows a passenger\n"
	.string "who paid in TOKENS, not coins.\p"
	.string "Find out who. Start with JOE,\n"
	.string "the sailor by the dock. In?$"

DewfordTown_Text_LedgerDecline:
	.string "Fair enough. The ledger\n"
	.string "isn't going anywhere.$"

DewfordTown_Text_LedgerAccept:
	.string "Good. JOE's by the dock.\n"
	.string "He saw the ledger too.$"

DewfordTown_Text_LedgerRemindSailor:
	.string "JOE's the sailor by the dock.\n"
	.string "Ask him about the TOKENS.$"

DewfordTown_Text_LedgerRemindDockworker:
	.string "JOE sent you on? Talk to SAM,\n"
	.string "the dockworker on the pier.$"

DewfordTown_Text_LedgerRemindNightBoat:
	.string "SAM knows about the night boat.\n"
	.string "Ask him again. He'll point it out.$"

DewfordTown_Text_LedgerHandIn:
	.string "So the night boat's chartered\n"
	.string "by a buyer. Curious...\p"
	.string "Tokens for passage... Someone's\n"
	.string "paying well for silence.\p"
	.string "Here. An UNCOMMON TOKEN\n"
	.string "and two COMMON TOKENS.$"

DewfordTown_Text_LedgerNoRoom:
	.string "Your bag's too full for the\n"
	.string "TOKENS. Make some room!$"

DewfordTown_Text_LedgerDone:
	.string "That ledger page still bugs me.\n"
	.string "Tokens... Who pays in TOKENS?$"

DewfordTown_Text_SailorFlavour:
	.string "The sea's calm today.\n"
	.string "Good day for a ferry ride.$"

DewfordTown_Text_SailorLead:
	.string "TOKENS? Yeah, I saw the ledger.\n"
	.string "Ask SAM, the dockworker.\p"
	.string "He loads every crate on this\n"
	.string "pier. He sees everything.$"

DewfordTown_Text_DockworkerLocked:
	.string "The winch is crew-only, kid.\n"
	.string "Beat BRAWLY first, eh?$"

DewfordTown_Text_DockworkerLedgerLead:
	.string "The TOKENS passenger? Aye.\n"
	.string "Boards a boat at night.\p"
	.string "Nobody sees them come or go.\n"
	.string "Come back and I'll show you.$"

DewfordTown_Text_DockworkerNightBoat:
	.string "There. Across the water.\n"
	.string "That's the night boat.\p"
	.string "Chartered by a buyer.\n"
	.string "Nobody knows for what.$"

DewfordTown_Text_LoadOffer:
	.string "I'm SAM. I work the winch.\n"
	.string "It only moves for real weight.\p"
	.string "Got a POKéMON that weighs\n"
	.string "50 kg or more? Let's weigh it.$"

DewfordTown_Text_LoadDecline:
	.string "The winch will wait.\n"
	.string "Heavy POKéMON don't grow on trees.$"

DewfordTown_Text_LoadTooLight:
	.string "Not heavy enough. The winch\n"
	.string "barely noticed.\p"
	.string "Hatch something big. Wild drops,\n"
	.string "the gacha, MART eggs. Come back.$"

DewfordTown_Text_LoadWinchScene:
	.string "The winch strains... The crate\n"
	.string "swings across!\p"
	.string "Sealed tight. The label reads:\n"
	.string "“bound for a buyer.”$"

DewfordTown_Text_LoadHandIn:
	.string "Heavy enough! The winch moved\n"
	.string "for you. Here's your pay.$"

DewfordTown_Text_LoadNoRoom:
	.string "Your bag's too full for the\n"
	.string "TOKENS. Make some room!$"

DewfordTown_Text_LoadDone:
	.string "That winch still remembers\n"
	.string "the weight of your POKéMON!$"

@ =====================================================================
@ DEWFORD IMMERSION (flavour only - no quest logic touched)
@ New branches above jump here. Every new line follows the
@ Organic Dialogue Guide: 1 idea per box, 1-2 sentences,
@ max 2 lines per page (\p after every 2 lines), no em dashes.
@ Rival lines have BOTH gender variants via checkplayergender.
@ =====================================================================

@ --- Woman: reacts to the badge, then to the break-in news ---
DewfordTown_EventScript_WomanBadge::
	msgbox DewfordTown_Text_WomanBadge, MSGBOX_NPC
	end

DewfordTown_EventScript_WomanBreakIn::
	msgbox DewfordTown_Text_WomanBreakIn, MSGBOX_NPC
	end

@ --- Fisherman: second talk in a visit is gossip, not advice ---
@ Talk 1 sets VAR_TEMP_4 to 1 and shows the fishing advice.
@ Talk 2 shows gossip, then sets it to 2. Talk 3+ is advice.
@ (VAR_TEMP_4 is reset on map entry in DewfordTown_OnLoad.)
DewfordTown_EventScript_FishermanPostRod::
	goto_if_eq VAR_TEMP_4, 1, DewfordTown_EventScript_FishermanSecondTalk
	goto_if_eq VAR_TEMP_4, 2, DewfordTown_EventScript_HowsFishing
	setvar VAR_TEMP_4, 1
	goto DewfordTown_EventScript_HowsFishing

DewfordTown_EventScript_FishermanSecondTalk::
	setvar VAR_TEMP_4, 2
	goto_if_set FLAG_MAY_BREAKIN_DONE, DewfordTown_EventScript_FishermanBreakInGossip
	checkplayergender
	call_if_eq VAR_RESULT, MALE, DewfordTown_EventScript_FishermanGossipMay
	call_if_eq VAR_RESULT, FEMALE, DewfordTown_EventScript_FishermanGossipBrendan
	release
	end

DewfordTown_EventScript_FishermanGossipMay::
	msgbox DewfordTown_Text_FishermanGossipMay, MSGBOX_DEFAULT
	return

DewfordTown_EventScript_FishermanGossipBrendan::
	msgbox DewfordTown_Text_FishermanGossipBrendan, MSGBOX_DEFAULT
	return

DewfordTown_EventScript_FishermanBreakInGossip::
	msgbox DewfordTown_Text_FishermanBreakInGossip, MSGBOX_DEFAULT
	release
	end

@ --- Quest-giver done-lines, break-in variants (quest already done) ---
DewfordTown_EventScript_GauntletDoneBreakIn::
	msgbox DewfordTown_Text_GauntletDoneBreakIn, MSGBOX_DEFAULT
	release
	end

DewfordTown_EventScript_LedgerDoneBreakIn::
	msgbox DewfordTown_Text_LedgerDoneBreakIn, MSGBOX_DEFAULT
	release
	end

DewfordTown_EventScript_LoadDoneBreakIn::
	msgbox DewfordTown_Text_LoadDoneBreakIn, MSGBOX_DEFAULT
	release
	end

DewfordTown_EventScript_SailorBreakIn::
	msgbox DewfordTown_Text_SailorBreakIn, MSGBOX_DEFAULT
	release
	end

@ --- Readable objects: ferry timetable board, catch chalkboard ---
DewfordTown_EventScript_FerryBoard::
	msgbox DewfordTown_Text_FerryBoard, MSGBOX_SIGN
	end

DewfordTown_EventScript_CatchBoard::
	msgbox DewfordTown_Text_CatchBoard, MSGBOX_SIGN
	end

@ =====================================================================
@ DEWFORD IMMERSION TEXTS
@ =====================================================================

DewfordTown_Text_WomanBadge:
	.string "You beat BRAWLY? The whole\n"
	.string "island is talking about it!\p"
	.string "We don't get many winners\n"
	.string "out here. Enjoy it!$"

DewfordTown_Text_WomanBreakIn:
	.string "Did you hear? Someone broke\n"
	.string "into PROF. BIRCH's lab!\p"
	.string "The ferry brought the news.\n"
	.string "Nothing feels safe now.$"

DewfordTown_Text_FishermanGossipMay:
	.string "Heard of a kid who hatches\n"
	.string "eggs like I catch fish?\p"
	.string "They say she's the best\n"
	.string "there is. Never seen her.$"

DewfordTown_Text_FishermanGossipBrendan:
	.string "Heard of a kid who hatches\n"
	.string "eggs like I catch fish?\p"
	.string "They say he's the best\n"
	.string "there is. Never seen him.$"

DewfordTown_Text_FishermanBreakInGossip:
	.string "Some kid broke into\n"
	.string "PROF. BIRCH's lab, they say.\p"
	.string "Came in by ferry, left\n"
	.string "by ferry. Nobody saw a thing.$"

DewfordTown_Text_GauntletDoneBreakIn:
	.string "The beach is quiet since\n"
	.string "the lab break-in.\p"
	.string "Even the waves sound\n"
	.string "nervous. Stay sharp, champ.$"

DewfordTown_Text_LedgerDoneBreakIn:
	.string "A break-in at the lab, and\n"
	.string "a night boat that takes no names.\p"
	.string "I don't like it. Not one bit.$"

DewfordTown_Text_LoadDoneBreakIn:
	.string "Heard about the lab?\n"
	.string "Someone broke in at night.\p"
	.string "Night boats, break-ins...\n"
	.string "I don't like where this goes.$"

DewfordTown_Text_SailorBreakIn:
	.string "That night boat? It sailed\n"
	.string "the night the lab got hit.\p"
	.string "Coincidence? I don't\n"
	.string "like coincidences.$"

DewfordTown_Text_FerryBoard:
	.string "FERRY TIMETABLE\n"
	.string "PETALBURG: dawn, noon.\p"
	.string "SLATEPORT: dusk.\n"
	.string "NIGHT SAILINGS: none.\p"
	.string "Scribbled below: “Then whose\n"
	.string "boat was that?”$"

DewfordTown_Text_CatchBoard:
	.string "TODAY'S CATCH:\n"
	.string "WINGULL, WINGULL, WINGULL.\p"
	.string "P.S. If you find an EGG in\n"
	.string "your net, put it back.\p"
	.string "Last one hatched on the boat.\n"
	.string "We still talk about it.$"
