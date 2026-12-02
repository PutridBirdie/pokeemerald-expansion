Route102_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route102_OnTransition
	.byte 0

@ Show the hub guide once the grunt fight is done. He stays on Route 102
@ afterwards as the way back to the hub (talk to him, Yes/No each time —
@ he never auto-triggers). A "No" leaves him there to talk to again.
@ FLAG_HUB_GUIDE_DONE only switches his dialogue to the short version.
Route102_OnTransition::
	goto_if_unset FLAG_ROUTE102_GRUNTS_DONE, Route102_EventScript_HideHubGuide
	clearflag FLAG_HIDE_ROUTE102_HUB_GUIDE
	end

Route102_EventScript_HideHubGuide::
	setflag FLAG_HIDE_ROUTE102_HUB_GUIDE
	end

Route102_EventScript_HubGuide::
	lock
	faceplayer
	goto_if_set FLAG_HUB_GUIDE_DONE, Route102_EventScript_HubGuideAgain
	msgbox Route102_Text_HubGuideIntro, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Route102_EventScript_HubGuideDecline
	closemessage
	setflag FLAG_HUB_GUIDE_DONE
	warp MAP_CENTRAL_HUB, 10, 16
	release
	end

Route102_EventScript_HubGuideAgain::
	msgbox Route102_Text_HubGuideAgain, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Route102_EventScript_HubGuideDecline
	closemessage
	warp MAP_CENTRAL_HUB, 10, 16
	release
	end

Route102_EventScript_HubGuideDecline::
	msgbox Route102_Text_HubGuideDecline, MSGBOX_DEFAULT
	release
	end

Route102_EventScript_LittleBoy::
	msgbox Route102_Text_ImNotVeryTall, MSGBOX_NPC
	end

Route102_EventScript_RouteSignOldale::
	msgbox Route102_Text_RouteSignOldale, MSGBOX_SIGN
	end

Route102_EventScript_RouteSignPetalburg::
	msgbox Route102_Text_RouteSignPetalburg, MSGBOX_SIGN
	end

Route102_EventScript_Boy::
	msgbox Route102_Text_CatchWholeBunchOfPokemon, MSGBOX_NPC
	end

Route102_EventScript_Calvin::
	trainerbattle_single TRAINER_CALVIN_1, Route102_Text_CalvinIntro, Route102_Text_CalvinDefeated, Route102_EventScript_CalvinRegisterMatchCallAfterBattle
	specialvar VAR_RESULT, ShouldTryRematchBattle
	goto_if_eq VAR_RESULT, TRUE, Route102_EventScript_CalvinRematch
	setvar VAR_0x8004, TRAINER_CALVIN_1
	specialvar VAR_RESULT, IsTrainerRegistered
	goto_if_eq VAR_RESULT, FALSE, Route102_EventScript_CalvinTryRegister
	msgbox Route102_Text_CalvinPostBattle, MSGBOX_DEFAULT
	release
	end

Route102_EventScript_CalvinRegisterMatchCallAfterBattle::
	special PlayerFaceTrainerAfterBattle
	waitmovement 0
	goto_if_set FLAG_HAS_MATCH_CALL, Route102_EventScript_CalvinRegisterMatchCall
	release
	end

Route102_EventScript_CalvinRegisterMatchCall::
	msgbox Route102_Text_CalvinRegisterShort, MSGBOX_DEFAULT
	register_matchcall TRAINER_CALVIN_1
	release
	end

Route102_EventScript_CalvinTryRegister::
	goto_if_set FLAG_HAS_MATCH_CALL, Route102_EventScript_CalvinRegister
	msgbox Route102_Text_CalvinPostBattle, MSGBOX_DEFAULT
	release
	end

Route102_EventScript_CalvinRegister::
	msgbox Route102_Text_CalvinRegister, MSGBOX_DEFAULT
	register_matchcall TRAINER_CALVIN_1
	release
	end

Route102_EventScript_CalvinRematch::
	trainerbattle_rematch TRAINER_CALVIN_1, Route102_Text_CalvinRematchIntro, Route102_Text_CalvinRematchDefeated
	msgbox Route102_Text_CalvinRematchPostBattle, MSGBOX_AUTOCLOSE
	end

Route102_EventScript_Rick::
	trainerbattle_single TRAINER_RICK, Route102_Text_RickIntro, Route102_Text_RickDefeated
	msgbox Route102_Text_RickPostBattle, MSGBOX_AUTOCLOSE
	end

Route102_EventScript_Tiana::
	trainerbattle_single TRAINER_TIANA, Route102_Text_TianaIntro, Route102_Text_TianaDefeated
	msgbox Route102_Text_TianaPostBattle, MSGBOX_AUTOCLOSE
	end

Route102_EventScript_Allen::
	trainerbattle_single TRAINER_ALLEN, Route102_Text_AllenIntro, Route102_Text_AllenDefeated
	msgbox Route102_Text_AllenPostBattle, MSGBOX_AUTOCLOSE
	end

Route102_Text_WatchMeCatchPokemon:
	.string "WALLY: {PLAYER}…\n"
	.string "POKéMON hide in tall grass like this,\l"
	.string "don't they?\p"
	.string "Please watch me and see if I can\n"
	.string "catch one properly.\p"
	.string "…Whoa!$"

Route102_Text_WallyIDidIt:
	.string "WALLY: I did it… It's my…\n"
	.string "My POKéMON!$"

Route102_Text_LetsGoBack:
	.string "{PLAYER}, thank you!\n"
	.string "Let's go back to the GYM!$"

Route102_Text_ImNotVeryTall:
	.string "I'm…not very tall, so I sink right\n"
	.string "into tall grass.\p"
	.string "The grass goes up my nose and…\n"
	.string "Fwafwafwafwafwa…\p"
	.string "Fwatchoo!$"

Route102_Text_CatchWholeBunchOfPokemon:
	.string "I'm going to catch a whole bunch of\n"
	.string "POKéMON!$"

Route102_Text_RouteSignOldale:
	.string "ROUTE 102\n"
	.string "{RIGHT_ARROW} OLDALE TOWN$"

Route102_Text_RouteSignPetalburg:
	.string "ROUTE 102\n"
	.string "{LEFT_ARROW} PETALBURG CITY$"

Route102_EventScript_GruntScene::
	lock
	faceplayer
	msgbox Route102_Text_GruntSceneMagmaBrag, MSGBOX_DEFAULT
	msgbox Route102_Text_GruntSceneMagmaThrow, MSGBOX_DEFAULT
	msgbox Route102_Text_GruntSceneAquaLaugh, MSGBOX_DEFAULT
	trainerbattle_single TRAINER_GRUNT_ROUTE102_MAGMA, Route102_Text_GruntMagmaIntro, Route102_Text_GruntMagmaDefeated
	msgbox Route102_Text_GruntSceneAquaStepsIn, MSGBOX_DEFAULT
	trainerbattle_single TRAINER_GRUNT_ROUTE102_AQUA, Route102_Text_GruntAquaIntro, Route102_Text_GruntAquaDefeated
	setflag FLAG_ROUTE102_GRUNTS_DONE
	@ The hub guide appears now that the grunts are beaten — he comes to
	@ take the player to the central hub. OnTransition handles later visits.
	clearflag FLAG_HIDE_ROUTE102_HUB_GUIDE
	addobject LOCALID_ROUTE102_HUB_GUIDE
	msgbox Route102_Text_GruntSceneAfterBattle, MSGBOX_DEFAULT
	release
	end

Route102_Text_HubGuideIntro:
	.string "You beat those grunts!\n"
	.string "That was amazing!\p"
	.string "There's a place you should see.\n"
	.string "It's called the CENTRAL HUB.\p"
	.string "Come with me - I'll take\n"
	.string "you there right now?$"

Route102_Text_HubGuideAgain:
	.string "Want to head back to\n"
	.string "the CENTRAL HUB?$"

Route102_Text_HubGuideDecline:
	.string "No worries! I'll be right\n"
	.string "here when you're ready.$"

Route102_Text_GruntSceneMagmaBrag:
	.string "TEAM MAGMA GRUNT: Look!\n"
	.string "I got a MASTER BALL!\p"
	.string "It can catch any POKéMON,\n"
	.string "no matter how strong!$"

Route102_Text_GruntSceneMagmaThrow:
	.string "He throws the MASTER BALL\n"
	.string "at a wild POKéMON!\p"
	.string "It bounces off and rolls\n"
	.string "away across the grass!$"

Route102_Text_GruntSceneAquaLaugh:
	.string "TEAM AQUA GRUNT: Hah!\n"
	.string "Nice try, MAGMA!\p"
	.string "No BALL works any more.\n"
	.string "Not even a MASTER BALL!$"

Route102_Text_GruntMagmaIntro:
	.string "TEAM MAGMA GRUNT: Don't laugh!\n"
	.string "I'll show you what TEAM MAGMA\p"
	.string "can do!$"

Route102_Text_GruntMagmaDefeated:
	.string "TEAM MAGMA GRUNT: Ugh…\n"
	.string "My perfect MASTER BALL…$"

Route102_Text_GruntSceneAquaStepsIn:
	.string "TEAM AQUA GRUNT: Heh, my turn.\n"
	.string "Watch and learn, MAGMA!$"

Route102_Text_GruntAquaIntro:
	.string "TEAM AQUA GRUNT: My POKéMON\n"
	.string "will crush you, kid!$"

Route102_Text_GruntAquaDefeated:
	.string "TEAM AQUA GRUNT: Argh!\n"
	.string "Even without BALLS, you win…$"

Route102_Text_GruntSceneAfterBattle:
	.string "TEAM MAGMA GRUNT: Fine…\n"
	.string "We'll go. But we'll be back!\p"
	.string "TEAM AQUA GRUNT: Yeah…\n"
	.string "No BALLS work. Weird, huh?$"
