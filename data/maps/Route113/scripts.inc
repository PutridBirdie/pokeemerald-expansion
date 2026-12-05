Route113_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, Route113_OnResume
	map_script MAP_SCRIPT_ON_TRANSITION, Route113_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, Route113_OnFrame
	map_script MAP_SCRIPT_ON_LOAD, Route113_OnLoad
	.byte 0

@ Reset the quest-marker gate on map entry. VAR_TEMP_3 is the
@ one-shot gate (see OldaleTown): it must be 0 for the OnFrame
@ marker script to run, and the marker sets it to 1 on its first
@ run so the entry stops matching. An OnFrame entry that matches
@ every frame eats ALL player input, so the marker must be
@ one-shot per map entry. VAR_TEMP_0/1 are the ash-weather check
@ above; VAR_TEMP_3 is free here.
Route113_OnLoad::
	setvar VAR_TEMP_3, 0
	end

Route113_OnFrame:
	map_script_2 VAR_TEMP_3, 0, Route113_EventScript_QuestMarker
	.2byte 0

Route113_OnResume:
	setstepcallback STEP_CB_ASH
	end

Route113_OnTransition:
	clearflag FLAG_FORCE_MIRAGE_TOWER_VISIBLE
	call Route113_EventScript_CheckSetAshWeather
	end

Route113_EventScript_CheckSetAshWeather::
	getplayerxy VAR_TEMP_0, VAR_TEMP_1
	goto_if_notbetween VAR_TEMP_0, 19, 84, Route113_EventScript_DontSetAshWeather
	setweather WEATHER_VOLCANIC_ASH
	return

Route113_EventScript_DontSetAshWeather::
	return

Route113_EventScript_Gentleman::
	msgbox Route113_Text_AshCanBeFashionedIntoGlass, MSGBOX_NPC
	end

Route113_EventScript_NinjaBoy::
	msgbox Route113_Text_FunWalkingThroughAsh, MSGBOX_NPC
	end

Route113_EventScript_RouteSign111::
	msgbox Route113_Text_RouteSign111, MSGBOX_SIGN
	end

Route113_EventScript_RouteSignFallarbor::
	msgbox Route113_Text_RouteSignFallarbor, MSGBOX_SIGN
	end

Route113_EventScript_GlassWorkshopSign::
	msgbox Route113_Text_GlassWorkshopSign, MSGBOX_SIGN
	end

Route113_EventScript_TrainerTipsRegisterKeyItems::
	msgbox Route113_Text_TrainerTipsRegisterKeyItems, MSGBOX_SIGN
	end

Route113_EventScript_Jaylen::
	trainerbattle_single TRAINER_JAYLEN, Route113_Text_JaylenIntro, Route113_Text_JaylenDefeat
	msgbox Route113_Text_JaylenPostBattle, MSGBOX_AUTOCLOSE
	end

Route113_EventScript_Dillon::
	trainerbattle_single TRAINER_DILLON, Route113_Text_DillonIntro, Route113_Text_DillonDefeat
	msgbox Route113_Text_DillonPostBattle, MSGBOX_AUTOCLOSE
	end

Route113_EventScript_Madeline::
	trainerbattle_single TRAINER_MADELINE_1, Route113_Text_MadelineIntro, Route113_Text_MadelineDefeat, Route113_EventScript_RegisterMadeline
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route113_EventScript_RematchMadeline
	msgbox Route113_Text_MadelinePostBattle, MSGBOX_DEFAULT
	release
	end

Route113_EventScript_RegisterMadeline::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox Route113_Text_MadelineRegister, MSGBOX_DEFAULT
	register_matchcall TRAINER_MADELINE_1
	release
	end

Route113_EventScript_RematchMadeline::
	trainerbattle_rematch TRAINER_MADELINE_1, Route113_Text_MadelineRematchIntro, Route113_Text_MadelineRematchDefeat
	msgbox Route113_Text_MadelinePostRematch, MSGBOX_AUTOCLOSE
	end

Route113_EventScript_Lao::
	trainerbattle_single TRAINER_LAO_1, Route113_Text_LaoIntro, Route113_Text_LaoDefeat, Route113_EventScript_RegisterLao
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route113_EventScript_RematchLao
	msgbox Route113_Text_LaoPostBattle, MSGBOX_DEFAULT
	release
	end

Route113_EventScript_RegisterLao::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	msgbox Route113_Text_LaoRegister, MSGBOX_DEFAULT
	register_matchcall TRAINER_LAO_1
	release
	end

Route113_EventScript_RematchLao::
	trainerbattle_rematch TRAINER_LAO_1, Route113_Text_LaoRematchIntro, Route113_Text_LaoRematchDefeat
	msgbox Route113_Text_LaoPostRematch, MSGBOX_AUTOCLOSE
	end

Route113_EventScript_Lung::
	trainerbattle_single TRAINER_LUNG, Route113_Text_LungIntro, Route113_Text_LungDefeat
	msgbox Route113_Text_LungPostBattle, MSGBOX_AUTOCLOSE
	end

Route113_EventScript_Tori::
	trainerbattle_double TRAINER_TORI_AND_TIA, Route113_Text_ToriIntro, Route113_Text_ToriDefeat, Route113_Text_ToriNotEnoughMons
	msgbox Route113_Text_ToriPostBattle, MSGBOX_AUTOCLOSE
	end

Route113_EventScript_Tia::
	trainerbattle_double TRAINER_TORI_AND_TIA, Route113_Text_TiaIntro, Route113_Text_TiaDefeat, Route113_Text_TiaNotEnoughMons
	msgbox Route113_Text_TiaPostBattle, MSGBOX_AUTOCLOSE
	end

Route113_EventScript_Sophie::
	trainerbattle_single TRAINER_SOPHIE, Route113_Text_SophieIntro, Route113_Text_SophieDefeat
	msgbox Route113_Text_SophiePostBattle, MSGBOX_AUTOCLOSE
	end

Route113_EventScript_Coby::
	trainerbattle_single TRAINER_COBY, Route113_Text_CobyIntro, Route113_Text_CobyDefeat
	msgbox Route113_Text_CobyPostBattle, MSGBOX_AUTOCLOSE
	end

Route113_EventScript_Lawrence::
	trainerbattle_single TRAINER_LAWRENCE, Route113_Text_LawrenceIntro, Route113_Text_LawrenceDefeat
	msgbox Route113_Text_LawrencePostBattle, MSGBOX_AUTOCLOSE
	end

Route113_EventScript_Wyatt::
	trainerbattle_single TRAINER_WYATT, Route113_Text_WyattIntro, Route113_Text_WyattDefeat
	msgbox Route113_Text_WyattPostBattle, MSGBOX_AUTOCLOSE
	end

Route113_Text_AshCanBeFashionedIntoGlass:
	.string "Wahahaha! Today's technology is a\n"
	.string "wondrous thing!\p"
	.string "Take this volcanic ash here.\n"
	.string "It can be fashioned into glass.$"

Route113_Text_FunWalkingThroughAsh:
	.string "It's fun walking through the volcano's\n"
	.string "ashes on the ground and grass.\p"
	.string "You can see where you walked--it's\n"
	.string "really neat!$"

Route113_Text_RouteSign111:
	.string "ROUTE 113\n"
	.string "{RIGHT_ARROW} ROUTE 111$"

Route113_Text_RouteSignFallarbor:
	.string "ROUTE 113\n"
	.string "{LEFT_ARROW} FALLARBOR TOWN$"

Route113_Text_TrainerTipsRegisterKeyItems:
	.string "TRAINER TIPS\p"
	.string "You may register one of the KEY ITEMS\n"
	.string "in your BAG as SELECT.\p"
	.string "Simply press SELECT to use\n"
	.string "the registered item conveniently.$"

Route113_Text_GlassWorkshopSign:
	.string "GLASS WORKSHOP\n"
	.string "“Turning Volcanic Ash into Glass Items”$"

@ Quest marker for the fossil hunter. One-shot per map entry
@ (VAR_TEMP_3 gate, reset in OnLoad above). "!" while the dig
@ quest is unoffered (VAR_FALLARBOR_DIG_QUEST == 0), "?" when a
@ fossil is ready to hand in (== 2 or == 4).
@ addobject first: the hunter stands at (30,11), outside the
@ spawn rect when the player enters from Fallarbor, Route 111
@ or Route 112.
Route113_EventScript_QuestMarker::
	setvar VAR_TEMP_3, 1
	addobject LOCALID_ROUTE113_FOSSIL_HUNTER
	goto_if_eq VAR_FALLARBOR_DIG_QUEST, 0, Route113_EventScript_QuestMarkerExclaim
	goto_if_eq VAR_FALLARBOR_DIG_QUEST, 2, Route113_EventScript_QuestMarkerQuestion
	goto_if_eq VAR_FALLARBOR_DIG_QUEST, 4, Route113_EventScript_QuestMarkerQuestion
	end

Route113_EventScript_QuestMarkerExclaim::
	applymovement LOCALID_ROUTE113_FOSSIL_HUNTER, Common_Movement_ExclamationMark
	end

Route113_EventScript_QuestMarkerQuestion::
	applymovement LOCALID_ROUTE113_FOSSIL_HUNTER, Common_Movement_QuestionMark
	end

@ The Ash Dig - a fossil hunter on Route 113 has marked spots
@ in the ash where things are buried and wants the player to
@ dig them up. Two beats, not one: the first dig finds a ROOT
@ FOSSIL, and the hunter realises it is one of a pair, which
@ sends the player to a deep spot at the east end of the road
@ where digging disturbs a wild NUMEL. The hunter lends his
@ spare shovel (text only, no item) and takes it back at the
@ end. No Eclipse thread.
@ VAR_FALLARBOR_DIG_QUEST: 0 not offered, 1 active (dig spot
@ A), 2 fossil A dug (return), 3 sent east (dig spot B),
@ 4 fossil B dug (return), 5 done.
@ Reward: 2 UNCOMMON TOKENS + 2 COMMON TOKENS.
Route113_EventScript_FossilHunter::
	lock
	faceplayer
	goto_if_eq VAR_FALLARBOR_DIG_QUEST, 0, Route113_EventScript_DigOffer
	goto_if_eq VAR_FALLARBOR_DIG_QUEST, 1, Route113_EventScript_DigReminderA
	goto_if_eq VAR_FALLARBOR_DIG_QUEST, 2, Route113_EventScript_DigMidHandIn
	goto_if_eq VAR_FALLARBOR_DIG_QUEST, 3, Route113_EventScript_DigReminderB
	goto_if_eq VAR_FALLARBOR_DIG_QUEST, 4, Route113_EventScript_DigFinalHandIn
	msgbox Route113_Text_DigDone, MSGBOX_DEFAULT
	release
	end

Route113_EventScript_DigOffer::
	msgbox Route113_Text_DigOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Route113_EventScript_DigDecline
	setvar VAR_FALLARBOR_DIG_QUEST, 1
	msgbox Route113_Text_DigAccepted, MSGBOX_DEFAULT
	closemessage
	@ Cutscene beat: the hunter turns east toward his mark,
	@ two steps away, and points it out.
	applymovement LOCALID_ROUTE113_FOSSIL_HUNTER, Common_Movement_FaceRight
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_ROUTE113_FOSSIL_HUNTER, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_ROUTE113_FOSSIL_HUNTER, Common_Movement_Delay48
	waitmovement 0
	msgbox Route113_Text_DigPoint, MSGBOX_DEFAULT
	release
	end

Route113_EventScript_DigDecline::
	msgbox Route113_Text_DigDecline, MSGBOX_DEFAULT
	release
	end

Route113_EventScript_DigReminderA::
	msgbox Route113_Text_DigReminderA, MSGBOX_DEFAULT
	release
	end

@ Mid-quest cutscene: the hunter takes the ROOT FOSSIL, looks
@ it over, and realises it is one of a pair. Take-away before
@ the dialogue, per the reward-order rule.
Route113_EventScript_DigMidHandIn::
	checkitem ITEM_ROOT_FOSSIL
	goto_if_eq VAR_RESULT, FALSE, Route113_EventScript_DigNoFossil
	removeitem ITEM_ROOT_FOSSIL
	msgbox Route113_Text_DigMidFossil, MSGBOX_DEFAULT
	closemessage
	playse SE_PIN
	applymovement LOCALID_ROUTE113_FOSSIL_HUNTER, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_ROUTE113_FOSSIL_HUNTER, Common_Movement_Delay48
	waitmovement 0
	msgbox Route113_Text_DigMidPair, MSGBOX_DEFAULT
	closemessage
	msgbox Route113_Text_DigMidEast, MSGBOX_DEFAULT
	setvar VAR_FALLARBOR_DIG_QUEST, 3
	release
	end

Route113_EventScript_DigReminderB::
	msgbox Route113_Text_DigReminderB, MSGBOX_DEFAULT
	release
	end

Route113_EventScript_DigFinalHandIn::
	@ Take-away and bag checks before the closing dialogue.
	checkitem ITEM_CLAW_FOSSIL
	goto_if_eq VAR_RESULT, FALSE, Route113_EventScript_DigNoFossil
	checkitemspace ITEM_UNCOMMON_TOKEN, 2
	goto_if_eq VAR_RESULT, FALSE, Route113_EventScript_DigNoRoom
	checkitemspace ITEM_COMMON_TOKEN, 2
	goto_if_eq VAR_RESULT, FALSE, Route113_EventScript_DigNoRoom
	removeitem ITEM_CLAW_FOSSIL
	msgbox Route113_Text_DigHandIn, MSGBOX_DEFAULT
	closemessage
	msgbox Route113_Text_DigReward, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_UNCOMMON_TOKEN, 2
	giveitem ITEM_COMMON_TOKEN, 2
	setvar VAR_FALLARBOR_DIG_QUEST, 5
	release
	end

Route113_EventScript_DigNoFossil::
	msgbox Route113_Text_DigNoFossil, MSGBOX_DEFAULT
	release
	end

Route113_EventScript_DigNoRoom::
	msgbox Route113_Text_DigNoRoom, MSGBOX_DEFAULT
	release
	end

@ The first marked dig spot (ITEM_BALL at (32,11), two steps
@ east of the fossil hunter). Visible from the first visit so
@ the player can find it before the quest: the pre-quest line
@ plants it as someone's marked claim. Once dug, the ball is
@ removed and FLAG_FALLARBOR_DIG_SPOT hides it for good.
Route113_EventScript_DigSpot::
	lock
	goto_if_eq VAR_FALLARBOR_DIG_QUEST, 1, Route113_EventScript_DigSpotDig
	msgbox Route113_Text_DigSpotMarked, MSGBOX_SIGN
	release
	end

Route113_EventScript_DigSpotDig::
	checkitemspace ITEM_ROOT_FOSSIL
	goto_if_eq VAR_RESULT, FALSE, Route113_EventScript_DigSpotNoRoom
	msgbox Route113_Text_DigSpotDig, MSGBOX_DEFAULT
	closemessage
	@ Digging beat: thuds in the ash, then something hard.
	playse SE_BALL_BOUNCE_1
	delay 40
	playse SE_BALL_BOUNCE_1
	delay 40
	msgbox Route113_Text_DigSpotFound, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_ROOT_FOSSIL
	setvar VAR_FALLARBOR_DIG_QUEST, 2
	removeobject LOCALID_ROUTE113_DIG_SPOT
	setflag FLAG_FALLARBOR_DIG_SPOT
	release
	end

Route113_EventScript_DigSpotNoRoom::
	msgbox Route113_Text_DigSpotNoRoom, MSGBOX_DEFAULT
	release
	end

@ The deep dig spot (ITEM_BALL at (70,11), east end of the
@ road past the cave mouth). Digging here disturbs a wild
@ NUMEL living in the ash: a scripted wild battle
@ (setwildbattle + dowildbattle, AquaHideout Electrode
@ pattern). Only a win advances the quest; running leaves
@ the NUMEL guarding the hole and the player can retry.
@ A loss white-outs as normal and the quest stays at 3.
Route113_EventScript_DigSpotDeep::
	lock
	goto_if_eq VAR_FALLARBOR_DIG_QUEST, 3, Route113_EventScript_DigSpotDeepDig
	msgbox Route113_Text_DigSpotMarked, MSGBOX_SIGN
	release
	end

Route113_EventScript_DigSpotDeepDig::
	checkitemspace ITEM_CLAW_FOSSIL
	goto_if_eq VAR_RESULT, FALSE, Route113_EventScript_DigSpotNoRoom
	msgbox Route113_Text_DigSpotDeepDig, MSGBOX_DEFAULT
	closemessage
	playse SE_BALL_BOUNCE_1
	delay 40
	playse SE_BALL_BOUNCE_1
	delay 40
	msgbox Route113_Text_DigSpotDeepStirs, MSGBOX_DEFAULT
	closemessage
	waitse
	playmoncry SPECIES_NUMEL, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	setwildbattle SPECIES_NUMEL, 26
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, Route113_EventScript_DigSpotDeepWon
	goto_if_eq VAR_RESULT, B_OUTCOME_RAN, Route113_EventScript_DigSpotDeepRan
	release
	end

Route113_EventScript_DigSpotDeepWon::
	msgbox Route113_Text_DigSpotDeepWon, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_CLAW_FOSSIL
	setvar VAR_FALLARBOR_DIG_QUEST, 4
	removeobject LOCALID_ROUTE113_DIG_SPOT_DEEP
	setflag FLAG_FALLARBOR_DIG_SPOT_DEEP
	release
	end

Route113_EventScript_DigSpotDeepRan::
	msgbox Route113_Text_DigSpotDeepRan, MSGBOX_DEFAULT
	release
	end

@ Meteor bits on the Route 113 road. Each is a chunk of dark
@ rock (BREAKABLE_ROCK). Before the quest it is scenery with a
@ flavour line; once the kid's quest is active, talking to it
@ counts it (flag + counter, then the rock vanishes, so the
@ road empties as the player counts and a bit can never be
@ counted twice). The count is shown in the line itself via
@ buffernumberstring, and in the quest log as x/5.
Route113_EventScript_MeteorFragment1::
	lock
	goto_if_eq VAR_FALLARBOR_METEOR_QUEST, 1, Route113_EventScript_MeteorFragment1Count
	msgbox Route113_Text_MeteorFragment, MSGBOX_SIGN
	release
	end

Route113_EventScript_MeteorFragment1Count::
	setflag FLAG_FALLARBOR_METEOR_1
	addvar VAR_FALLARBOR_METEOR_COUNT, 1
	buffernumberstring STR_VAR_1, VAR_FALLARBOR_METEOR_COUNT
	msgbox Route113_Text_MeteorFragmentCount, MSGBOX_DEFAULT
	removeobject LOCALID_ROUTE113_METEOR_FRAGMENT_1
	release
	end

Route113_EventScript_MeteorFragment2::
	lock
	goto_if_eq VAR_FALLARBOR_METEOR_QUEST, 1, Route113_EventScript_MeteorFragment2Count
	msgbox Route113_Text_MeteorFragment, MSGBOX_SIGN
	release
	end

Route113_EventScript_MeteorFragment2Count::
	setflag FLAG_FALLARBOR_METEOR_2
	addvar VAR_FALLARBOR_METEOR_COUNT, 1
	buffernumberstring STR_VAR_1, VAR_FALLARBOR_METEOR_COUNT
	msgbox Route113_Text_MeteorFragmentCount, MSGBOX_DEFAULT
	removeobject LOCALID_ROUTE113_METEOR_FRAGMENT_2
	release
	end

Route113_EventScript_MeteorFragment3::
	lock
	goto_if_eq VAR_FALLARBOR_METEOR_QUEST, 1, Route113_EventScript_MeteorFragment3Count
	msgbox Route113_Text_MeteorFragment, MSGBOX_SIGN
	release
	end

Route113_EventScript_MeteorFragment3Count::
	setflag FLAG_FALLARBOR_METEOR_3
	addvar VAR_FALLARBOR_METEOR_COUNT, 1
	buffernumberstring STR_VAR_1, VAR_FALLARBOR_METEOR_COUNT
	msgbox Route113_Text_MeteorFragmentCount, MSGBOX_DEFAULT
	removeobject LOCALID_ROUTE113_METEOR_FRAGMENT_3
	release
	end

Route113_EventScript_MeteorFragment4::
	lock
	goto_if_eq VAR_FALLARBOR_METEOR_QUEST, 1, Route113_EventScript_MeteorFragment4Count
	msgbox Route113_Text_MeteorFragment, MSGBOX_SIGN
	release
	end

Route113_EventScript_MeteorFragment4Count::
	setflag FLAG_FALLARBOR_METEOR_4
	addvar VAR_FALLARBOR_METEOR_COUNT, 1
	buffernumberstring STR_VAR_1, VAR_FALLARBOR_METEOR_COUNT
	msgbox Route113_Text_MeteorFragmentCount, MSGBOX_DEFAULT
	removeobject LOCALID_ROUTE113_METEOR_FRAGMENT_4
	release
	end

Route113_EventScript_MeteorFragment5::
	lock
	goto_if_eq VAR_FALLARBOR_METEOR_QUEST, 1, Route113_EventScript_MeteorFragment5Count
	msgbox Route113_Text_MeteorFragment, MSGBOX_SIGN
	release
	end

Route113_EventScript_MeteorFragment5Count::
	setflag FLAG_FALLARBOR_METEOR_5
	addvar VAR_FALLARBOR_METEOR_COUNT, 1
	buffernumberstring STR_VAR_1, VAR_FALLARBOR_METEOR_COUNT
	msgbox Route113_Text_MeteorFragmentCount, MSGBOX_DEFAULT
	removeobject LOCALID_ROUTE113_METEOR_FRAGMENT_5
	release
	end

Route113_Text_DigOffer:
	.string "I hunt fossils in this ash.\n"
	.string "It's honest work.\p"
	.string "I marked a spot up the road.\n"
	.string "Something's buried there.\p"
	.string "Dig it up for me, would you?\n"
	.string "I'll pay you in tokens.$"

Route113_Text_DigAccepted:
	.string "Good! Take my spare shovel.\n"
	.string "The spot's just up the road.$"

Route113_Text_DigPoint:
	.string "There! See it? Two steps east.\n"
	.string "That's my mark.$"

Route113_Text_DigDecline:
	.string "Suit yourself. The ash keeps\n"
	.string "its secrets, then.$"

Route113_Text_DigReminderA:
	.string "You've got the shovel.\n"
	.string "The spot's up the road, east.$"

Route113_Text_DigMidFossil:
	.string "A ROOT FOSSIL! Look at the ridges.\n"
	.string "This one's a beauty.$"

Route113_Text_DigMidPair:
	.string "It's one of a pair, I'd swear it.\n"
	.string "Same layer, same ash.$"

Route113_Text_DigMidEast:
	.string "There's another one east,\n"
	.string "in the deep ash. Dig there.$"

Route113_Text_DigReminderB:
	.string "The deep spot's east, past\n"
	.string "the cave mouth. Dig there.$"

Route113_Text_DigHandIn:
	.string "A CLAW FOSSIL! The pair, complete.\n"
	.string "You did good work out there.$"

Route113_Text_DigReward:
	.string "Here's your pay. And my shovel,\n"
	.string "if you please.$"

Route113_Text_DigNoFossil:
	.string "The fossil isn't in your BAG.\n"
	.string "Did you leave it in the ash?$"

Route113_Text_DigNoRoom:
	.string "Your BAG is full.\n"
	.string "Make some room first.$"

Route113_Text_DigDone:
	.string "That fossil's the pride of my\n"
	.string "collection now. Thanks again.$"

Route113_Text_DigSpotMarked:
	.string "A patch of ash, churned up.\n"
	.string "Someone marked this spot.$"

Route113_Text_DigSpotDig:
	.string "You dig with the shovel.\n"
	.string "The ash shifts under your hands.$"

Route113_Text_DigSpotFound:
	.string "Something hard!\n"
	.string "You brush the ash away...$"

Route113_Text_DigSpotNoRoom:
	.string "Your BAG is full.\n"
	.string "Make room, then dig.$"

Route113_Text_DigSpotDeepDig:
	.string "You dig with the shovel.\n"
	.string "The ash here is deep and heavy.$"

Route113_Text_DigSpotDeepStirs:
	.string "Something moves under the ash!$"

Route113_Text_DigSpotDeepWon:
	.string "The NUMEL is gone. Something\n"
	.string "glints in the hole.$"

Route113_Text_DigSpotDeepRan:
	.string "The NUMEL glares at you.\n"
	.string "It's still guarding the hole.$"

Route113_Text_MeteorFragment:
	.string "A dark chunk of rock, half\n"
	.string "buried in the ash.$"

Route113_Text_MeteorFragmentCount:
	.string "A dark chunk of rock, cold\n"
	.string "to the touch. That's {STR_VAR_1}.$"

