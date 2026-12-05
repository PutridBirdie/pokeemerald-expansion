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
	goto_if_set FLAG_MAY_BREAKIN_DONE, Route102_EventScript_HubGuideBreakin
	msgbox Route102_Text_HubGuideAgain, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Route102_EventScript_HubGuideDecline
	closemessage
	warp MAP_CENTRAL_HUB, 10, 16
	release
	end

@ Post-break-in variant: the news rides in the warp
@ question itself, so the offer is unchanged.
Route102_EventScript_HubGuideBreakin::
	msgbox Route102_Text_HubGuideBreakin, MSGBOX_YESNO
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
	goto_if_set FLAG_MAY_BREAKIN_DONE, Route102_EventScript_LittleBoyBreakin
	goto_if_set FLAG_ROUTE102_GRUNTS_DONE, Route102_EventScript_LittleBoyAfterGrunts
	msgbox Route102_Text_ImNotVeryTall, MSGBOX_NPC
	end

Route102_EventScript_LittleBoyAfterGrunts::
	msgbox Route102_Text_LittleBoyAfterGrunts, MSGBOX_NPC
	end

Route102_EventScript_LittleBoyBreakin::
	msgbox Route102_Text_LittleBoyBreakin, MSGBOX_NPC
	end

Route102_EventScript_RouteSignOldale::
	msgbox Route102_Text_RouteSignOldale, MSGBOX_SIGN
	end

Route102_EventScript_RouteSignPetalburg::
	msgbox Route102_Text_RouteSignPetalburg, MSGBOX_SIGN
	end

Route102_EventScript_HubPortalSign::
	msgbox Route102_Text_HubPortalSign, MSGBOX_SIGN
	end

@ A torn note by the grunt spot (bg sign at (39,10)).
@ Pure flavour text, readable from the start: the buyer
@ thread as a physical trace, dropped where the grunts
@ stood. Smoke for MAGMA, salt for AQUA.
Route102_EventScript_DroppedNote::
	msgbox Route102_Text_DroppedNote, MSGBOX_SIGN
	end

Route102_EventScript_Boy::
	goto_if_set FLAG_MAY_BREAKIN_DONE, Route102_EventScript_BoyBreakin
	goto_if_set FLAG_BADGE01_GET, Route102_EventScript_BoyBadge
	goto_if_set FLAG_ROUTE102_GRUNTS_DONE, Route102_EventScript_BoyAfterGrunts
	msgbox Route102_Text_CatchWholeBunchOfPokemon, MSGBOX_NPC
	end

Route102_EventScript_BoyAfterGrunts::
	msgbox Route102_Text_BoyAfterGrunts, MSGBOX_NPC
	end

Route102_EventScript_BoyBadge::
	msgbox Route102_Text_BoyBadge, MSGBOX_NPC
	end

Route102_EventScript_BoyBreakin::
	msgbox Route102_Text_BoyBreakin, MSGBOX_NPC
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

Route102_Text_ImNotVeryTall:
	.string "I'm…not very tall, so I sink right\n"
	.string "into tall grass.\p"
	.string "The grass goes up my nose and…\n"
	.string "Fwafwafwafwafwa…\p"
	.string "Fwatchoo!$"

Route102_Text_LittleBoyAfterGrunts:
	.string "I saw the fight on the road!\n"
	.string "Those grunts were SO loud!$"

Route102_Text_LittleBoyBreakin:
	.string "Did you hear? The PROF's lab\n"
	.string "was broken into! Scary!$"

Route102_Text_CatchWholeBunchOfPokemon:
	.string "I'm going to beat loads of\n"
	.string "POKéMON and get their EGGS!$"

Route102_Text_BoyAfterGrunts:
	.string "I saw those grunts get beat!\n"
	.string "I want to battle like that!$"

Route102_Text_BoyBadge:
	.string "You beat the RUSTBORO GYM?\n"
	.string "Teach me to battle like that!$"

Route102_Text_BoyBreakin:
	.string "The PROF's lab was broken into?\n"
	.string "Scary... Stay safe out there!$"

Route102_Text_RouteSignOldale:
	.string "ROUTE 102\n"
	.string "{RIGHT_ARROW} OLDALE TOWN$"

Route102_Text_RouteSignPetalburg:
	.string "ROUTE 102\n"
	.string "{LEFT_ARROW} PETALBURG CITY$"

Route102_Text_HubPortalSign:
	.string "Something hums in the air here.\n"
	.string "A way back to the CENTRAL HUB.$"

Route102_Text_DroppedNote:
	.string "A torn note, trampled flat.\n"
	.string "It smells of smoke and salt.\p"
	.string "RARE EGGS ONLY. PAY IN TOKENS.\n"
	.string "NO QUESTIONS. - THE BUYER$"

@ Cutscene version: plays automatically when the player walks into the
@ grunts from Oldale (coord triggers in map.json), or when the player
@ talks to either grunt first. Magma brags about his MASTER BALL,
@ Aqua doubts him, he throws it, it bounces off, Aqua laughs — then
@ they catch the player laughing and turn on them. Nobody explains
@ why BALLS don't work; the player just sees it happen.
@ VAR_ROUTE102_STATE is only set to 1 at the very end, after the
@ grunts are beaten — so if the player loses either battle and
@ whites out, the coord triggers still fire and the scene replays.
Route102_EventScript_GruntScene::
	lockall
	goto_if_set FLAG_ROUTE102_GRUNTS_DONE, Route102_EventScript_GruntSceneEnd
	@ Magma turns to Aqua to brag; Aqua turns up to doubt him.
	applymovement LOCALID_ROUTE102_GRUNT_MAGMA, Common_Movement_WalkInPlaceFasterDown
	applymovement LOCALID_ROUTE102_GRUNT_AQUA, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox Route102_Text_GruntSceneMagmaBrag, MSGBOX_DEFAULT
	@ Aqua doubts him — question bubble over her first.
	applymovement LOCALID_ROUTE102_GRUNT_AQUA, Common_Movement_QuestionMark
	waitmovement 0
	msgbox Route102_Text_GruntSceneAquaDoubt, MSGBOX_DEFAULT
	@ Magma steps forward and throws the MASTER BALL east, into the grass.
	applymovement LOCALID_ROUTE102_GRUNT_MAGMA, Route102_Movement_GruntMagmaStepEast
	waitmovement 0
	msgbox Route102_Text_GruntSceneMagmaThrow, MSGBOX_DEFAULT
	playse SE_BALL_THROW
	delay 30
	@ The ball bounces off something unseen — both grunts react.
	@ (Shown by the throw SE, the bounce SE and the "!" bubbles —
	@ no narrator box here.)
	applymovement LOCALID_ROUTE102_GRUNT_MAGMA, Common_Movement_ExclamationMark
	applymovement LOCALID_ROUTE102_GRUNT_AQUA, Common_Movement_ExclamationMark
	playse SE_BALL_BOUNCE_1
	waitmovement 0
	delay 20
	@ Aqua doubles over laughing and steps back from him.
	applymovement LOCALID_ROUTE102_GRUNT_AQUA, Route102_Movement_GruntAquaStepWest
	waitmovement 0
	delay 10
	msgbox Route102_Text_GruntSceneAquaLaugh, MSGBOX_DEFAULT
	@ Both turn on the player — caught laughing at them.
	@ Magma can't step further east ((40,9) is impassable), so both
	@ grunts turn to face the player instead.
	applymovement LOCALID_ROUTE102_GRUNT_MAGMA, Common_Movement_ExclamationMark
	applymovement LOCALID_ROUTE102_GRUNT_AQUA, Common_Movement_ExclamationMark
	waitmovement 0
	delay 20
	applymovement LOCALID_ROUTE102_GRUNT_MAGMA, Common_Movement_FacePlayer
	applymovement LOCALID_ROUTE102_GRUNT_AQUA, Common_Movement_FacePlayer
	waitmovement 0
	msgbox Route102_Text_GruntSceneMagmaChallenge, MSGBOX_DEFAULT
	setvar VAR_LAST_TALKED, LOCALID_ROUTE102_GRUNT_MAGMA
	trainerbattle_object LOCALID_ROUTE102_GRUNT_MAGMA, TRAINER_GRUNT_ROUTE102_MAGMA, Route102_Text_GruntMagmaIntro, Route102_Text_GruntMagmaDefeated
	msgbox Route102_Text_GruntSceneAquaStepsIn, MSGBOX_DEFAULT
	setvar VAR_LAST_TALKED, LOCALID_ROUTE102_GRUNT_AQUA
	trainerbattle_object LOCALID_ROUTE102_GRUNT_AQUA, TRAINER_GRUNT_ROUTE102_AQUA, Route102_Text_GruntAquaIntro, Route102_Text_GruntAquaDefeated
	setflag FLAG_ROUTE102_GRUNTS_DONE
	setvar VAR_ROUTE102_STATE, 1
	@ The hub guide appears now that the grunts are beaten — he comes to
	@ take the player to the central hub. OnTransition handles later visits.
	clearflag FLAG_HIDE_ROUTE102_HUB_GUIDE
	addobject LOCALID_ROUTE102_HUB_GUIDE
	@ The hub guide arrives with a "!" and steps toward the player.
	applymovement LOCALID_ROUTE102_HUB_GUIDE, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_ROUTE102_HUB_GUIDE, Route102_Movement_HubGuideStepEast
	waitmovement 0
	msgbox Route102_Text_GruntSceneAfterBattle, MSGBOX_DEFAULT
	releaseall
	end

Route102_EventScript_GruntSceneEnd::
	releaseall
	end

Route102_Movement_GruntMagmaStepEast:
	walk_right
	step_end

Route102_Movement_GruntAquaStepWest:
	walk_left
	step_end

Route102_Movement_HubGuideStepEast:
	walk_right
	step_end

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

Route102_Text_HubGuideBreakin:
	.string "Word is the PROF's lab was\n"
	.string "broken into! Still want the HUB?$"

Route102_Text_HubGuideDecline:
	.string "No worries! I'll be right\n"
	.string "here when you're ready.$"

Route102_Text_GruntSceneMagmaBrag:
	.string "TEAM MAGMA GRUNT: Look at this.\n"
	.string "A real MASTER BALL!$"

Route102_Text_GruntSceneAquaDoubt:
	.string "TEAM AQUA GRUNT: Sure it does.\n"
	.string "Prove it. Catch something!$"

Route102_Text_GruntSceneMagmaThrow:
	.string "TEAM MAGMA GRUNT: Fine! Watch.\n"
	.string "One throw, and it's mine!$"

Route102_Text_GruntSceneAquaLaugh:
	.string "TEAM AQUA GRUNT: Hah! Nice throw!\n"
	.string "Some MASTER BALL, huh?$"

Route102_Text_GruntSceneMagmaChallenge:
	.string "TEAM MAGMA GRUNT: What are YOU\n"
	.string "laughing at? Let's battle!$"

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
