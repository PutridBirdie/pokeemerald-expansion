RustboroCity_DevonCorp_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, RustboroCity_DevonCorp_1F_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, RustboroCity_DevonCorp_1F_OnFrame
	map_script MAP_SCRIPT_ON_LOAD, RustboroCity_DevonCorp_1F_OnLoad
	.byte 0

@ Reset the quest-marker timer on map entry. VAR_TEMP_3 is the
@ frame-table gate (it must stay 0 for the OnFrame script to run
@ every frame) and VAR_TEMP_4 is the frame counter. Both are
@ scratch - no other DevonCorp 1F script uses them (verified by
@ grep: no VAR_TEMP_3/4 anywhere else in this file).
RustboroCity_DevonCorp_1F_OnLoad::
	setvar VAR_TEMP_3, 0
	setvar VAR_TEMP_4, 0
	end

RustboroCity_DevonCorp_1F_OnFrame:
	map_script_2 VAR_TEMP_3, 0, RustboroCity_DevonCorp_1F_EventScript_QuestMarker
	.2byte 0

RustboroCity_DevonCorp_1F_OnTransition:
	call_if_unset FLAG_RETURNED_DEVON_GOODS, RustboroCity_DevonCorp_1F_EventScript_BlockStairs
	end

RustboroCity_DevonCorp_1F_EventScript_BlockStairs::
	setobjectxyperm LOCALID_DEVON_CORP_STAIR_GUARD, 14, 2
	setobjectmovementtype LOCALID_DEVON_CORP_STAIR_GUARD, MOVEMENT_TYPE_FACE_DOWN
	return

@ Rustboro quest 2 - DEVON'S BROKEN MACHINE (repair). One-time quest,
@ open straight away, no gym lock. State var VAR_RUSTBORO_MACHINE_QUEST
@ (coordinator to define at 0x411C - verified free in vars.h, VARS_END
@ is 0x411A; 0x411B is free too): 0 not offered, 1 active (gear not
@ found), 2 gear found (ready to hand in), 3 done.
@ The researcher is the existing employee object (local id 1 - the
@ first object event in map.json, no LOCALID define exists for him;
@ LOCALID_DEVON_CORP_STAIR_GUARD is 2, the second object). He is
@ frozen at (2,6) facing down in map.json (was WANDER_AROUND) so the
@ hand-in staging is deterministic - see the hand-in below.
@ Vanilla flow is preserved: the quest-active states (1/2) are
@ checked first so the quest can always be reminded / handed in,
@ even during the stolen-goods window; the done state (3) is
@ checked next, so the done text is reachable even after the
@ robbery flags are set; the vanilla robbery lines still show
@ at var 0; the vanilla RUNNING SHOES line still shows first
@ at var 0 with no robbery flags, and the quest offer follows
@ it. Declining leaves the var at 0, so the "!" marker stays
@ and the offer repeats.
RustboroCity_DevonCorp_1F_EventScript_Employee::
	lock
	faceplayer
	goto_if_eq VAR_RUSTBORO_MACHINE_QUEST, 2, RustboroCity_DevonCorp_1F_EventScript_MachineHandIn
	goto_if_eq VAR_RUSTBORO_MACHINE_QUEST, 1, RustboroCity_DevonCorp_1F_EventScript_MachineReminder
	goto_if_eq VAR_RUSTBORO_MACHINE_QUEST, 3, RustboroCity_DevonCorp_1F_EventScript_MachineDone
	goto_if_set FLAG_RETURNED_DEVON_GOODS, RustboroCity_DevonCorp_1F_EventScript_GoodsRecovered
	goto_if_set FLAG_DEVON_GOODS_STOLEN, RustboroCity_DevonCorp_1F_EventScript_RobberWasntBright
	msgbox RustboroCity_DevonCorp_1F_Text_ThoseShoesAreOurProduct, MSGBOX_DEFAULT
RustboroCity_DevonCorp_1F_EventScript_MachineOffer::
	msgbox RustboroCity_DevonCorp_1F_Text_MachineOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, RustboroCity_DevonCorp_1F_EventScript_MachineDeclined
	setvar VAR_RUSTBORO_MACHINE_QUEST, 1
	clearflag FLAG_HIDE_DEVON_CORP_MISSING_GEAR
	addobject LOCALID_DEVON_CORP_1F_MISSING_GEAR
	msgbox RustboroCity_DevonCorp_1F_Text_MachineAccepted, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_1F_EventScript_MachineDeclined::
	msgbox RustboroCity_DevonCorp_1F_Text_MachineDeclined, MSGBOX_DEFAULT
	release
	end

@ Quest reminder while the gear is still missing (var 1). Repeats
@ the hint: the gear rolled off near the stairs.
RustboroCity_DevonCorp_1F_EventScript_MachineReminder::
	msgbox RustboroCity_DevonCorp_1F_Text_MachineReminder, MSGBOX_DEFAULT
	release
	end

@ Quest done (var 3, no robbery flags set). Short thank-you line.
RustboroCity_DevonCorp_1F_EventScript_MachineDone::
	msgbox RustboroCity_DevonCorp_1F_Text_MachineDone, MSGBOX_DEFAULT
	release
	end

@ Hand-in CUTSCENE (var 2). Bag space is checked BEFORE the scene
@ plays, so a full bag never eats the fitting scene - the var stays
@ 2 and the scene replays on the next talk. Beats:
@   1. He takes the gear ("That's it!").
@   2. He turns to the machine on his west side at (1,6) -
@      WalkInPlaceFasterLeft, in place at (2,6), no tile changes.
@   3. Two clicks as the gear slots in (SE_CLICK, verified in
@      include/constants/songs.h), short pauses between them.
@   4. The machine whirs back to life: "!" bubble over him plus
@      SE_PIN, then a beat.
@   5. He turns back to the player (FacePlayer) and pays out.
@ The quest state only advances to 3 after the reward, so talking
@ to him again replays the scene if anything ever interrupts it.
@ lockall/releaseall throughout - the player can never get stuck.
RustboroCity_DevonCorp_1F_EventScript_MachineHandIn::
	checkitemspace ITEM_COMMON_TOKEN, 2
	goto_if_eq VAR_RESULT, FALSE, RustboroCity_DevonCorp_1F_EventScript_MachineNoRoom
	lockall
	msgbox RustboroCity_DevonCorp_1F_Text_MachineGearBack, MSGBOX_DEFAULT
	closemessage
	applymovement 1, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 1
	delay 30
	playse SE_CLICK
	delay 30
	playse SE_CLICK
	delay 40
	applymovement 1, Common_Movement_ExclamationMark
	waitmovement 1
	playse SE_PIN
	delay 30
	applymovement 1, Common_Movement_FacePlayer
	waitmovement 1
	msgbox RustboroCity_DevonCorp_1F_Text_MachineReward, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_COMMON_TOKEN, 2
	addmoney 500
	playse SE_SHOP
	setvar VAR_RUSTBORO_MACHINE_QUEST, 3
	releaseall
	end

RustboroCity_DevonCorp_1F_EventScript_MachineNoRoom::
	msgbox RustboroCity_DevonCorp_1F_Text_MachineNoRoom, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_1F_EventScript_RobberWasntBright::
	msgbox RustboroCity_DevonCorp_1F_Text_RobberWasntVeryBright, MSGBOX_DEFAULT
	goto_if_eq VAR_RUSTBORO_MACHINE_QUEST, 0, RustboroCity_DevonCorp_1F_EventScript_MachineOffer
	release
	end

RustboroCity_DevonCorp_1F_EventScript_GoodsRecovered::
	msgbox RustboroCity_DevonCorp_1F_Text_SoundsLikeStolenGoodsRecovered, MSGBOX_DEFAULT
	goto_if_eq VAR_RUSTBORO_MACHINE_QUEST, 0, RustboroCity_DevonCorp_1F_EventScript_MachineOffer
	release
	end

RustboroCity_DevonCorp_1F_EventScript_StairGuard::
	lock
	faceplayer
	goto_if_set FLAG_RETURNED_DEVON_GOODS, RustboroCity_DevonCorp_1F_EventScript_AlwaysWelcome
	goto_if_set FLAG_RECOVERED_DEVON_GOODS, RustboroCity_DevonCorp_1F_EventScript_GotRobbed
	goto_if_set FLAG_DEVON_GOODS_STOLEN, RustboroCity_DevonCorp_1F_EventScript_GotRobbed
	msgbox RustboroCity_DevonCorp_1F_Text_OnlyAuthorizedPeopleEnter, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_1F_EventScript_AlwaysWelcome::
	msgbox RustboroCity_DevonCorp_1F_Text_YoureAlwaysWelcomeHere, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_1F_EventScript_GotRobbed::
	msgbox RustboroCity_DevonCorp_1F_Text_HowCouldWeGetRobbed, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_1F_EventScript_Greeter::
	lock
	faceplayer
	goto_if_set FLAG_MAY_BREAKIN_DONE, RustboroCity_DevonCorp_1F_EventScript_GreeterBreakIn
	goto_if_set FLAG_RETURNED_DEVON_GOODS, RustboroCity_DevonCorp_1F_EventScript_WelcomeToDevonCorp
	goto_if_set FLAG_RECOVERED_DEVON_GOODS, RustboroCity_DevonCorp_1F_EventScript_StaffGotRobbed
	goto_if_set FLAG_DEVON_GOODS_STOLEN, RustboroCity_DevonCorp_1F_EventScript_StaffGotRobbed
	msgbox RustboroCity_DevonCorp_1F_Text_WelcomeToDevonCorp, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_1F_EventScript_GreeterBreakIn::
	msgbox RustboroCity_DevonCorp_1F_Text_GreeterBreakIn, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_1F_EventScript_WelcomeToDevonCorp::
	msgbox RustboroCity_DevonCorp_1F_Text_WelcomeToDevonCorp, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_1F_EventScript_StaffGotRobbed::
	msgbox RustboroCity_DevonCorp_1F_Text_StaffGotRobbed, MSGBOX_DEFAULT
	release
	end

@ Quest marker - the established 120-frame pulse, same pattern as
@ OldaleTown / LittlerootTown_ProfessorBirchsLab. VAR_TEMP_3 is the
@ frame-table gate, VAR_TEMP_4 the frame counter. The "!" pulses
@ over the researcher (object 1) while the quest is available
@ (var 0), "?" when the gear is found and ready to hand in (var 2),
@ nothing otherwise (1 in progress, 3 done). Re-checks the state
@ every tick, so taking or handing in the quest updates the marker
@ without a map reload. OnFrame scripts only run when no other
@ script is active, so the marker can never interrupt a talk.
@ NOTE (5 Dec 2026): this marker used to pulse every 120 frames, but an
@ OnFrame entry that matches every frame eats ALL player input (the engine
@ checks TryRunOnFrameMapScript before Start/movement), soft-locking the
@ game on map entry. It is now one-shot per entry: it sets VAR_TEMP_3 to 1
@ on its first run so the entry stops matching. The bubble shows once when
@ the player walks in; the quest log is the persistent record.
RustboroCity_DevonCorp_1F_EventScript_QuestMarker::
	setvar VAR_TEMP_3, 1
	@ Blue-screen fix (same as the lab Birch crash): the
	@ researcher (local id 1) can sit outside the engine's
	@ object-spawn view on entry, so force-spawn him before
	@ any bubble. addobject is a no-op if he is already there.
	addobject 1
	goto_if_eq VAR_RUSTBORO_MACHINE_QUEST, 0, RustboroCity_DevonCorp_1F_EventScript_QuestMarkerExclaim
	goto_if_eq VAR_RUSTBORO_MACHINE_QUEST, 2, RustboroCity_DevonCorp_1F_EventScript_QuestMarkerQuestion
	end

RustboroCity_DevonCorp_1F_EventScript_QuestMarkerExclaim::
	applymovement 1, Common_Movement_ExclamationMark
	end

RustboroCity_DevonCorp_1F_EventScript_QuestMarkerQuestion::
	applymovement 1, Common_Movement_QuestionMark
	end

RustboroCity_DevonCorp_1F_EventScript_QuestMarkerEnd::
	end

@ The machine - a sign bg event at (1,6), directly west of the
@ researcher at (2,6). Tile verified against the layout
@ (data/layouts/RustboroCity_DevonCorp_1F/map.bin, 19x9): (1,6) is
@ metatile 0x380, collision bit clear (walkable floor), no object
@ or warp on it; examined from (1,5), (1,7) or (0,6). No machine
@ object gfx exists in the fork (OBJ_EVENT_GFX_GACHA_MACHINE is
@ the gacha - not reused), so the machine is a sign spot like the
@ Route 101 notes spot. Plain line before the quest, dead-machine
@ line while searching, nudge back to the researcher once the gear
@ is found, fixed line when done.
RustboroCity_DevonCorp_1F_EventScript_Machine::
	goto_if_eq VAR_RUSTBORO_MACHINE_QUEST, 3, RustboroCity_DevonCorp_1F_EventScript_MachineFixed
	goto_if_eq VAR_RUSTBORO_MACHINE_QUEST, 2, RustboroCity_DevonCorp_1F_EventScript_MachineGearReady
	goto_if_eq VAR_RUSTBORO_MACHINE_QUEST, 1, RustboroCity_DevonCorp_1F_EventScript_MachineDead
	msgbox RustboroCity_DevonCorp_1F_Text_MachineIdle, MSGBOX_SIGN
	end

RustboroCity_DevonCorp_1F_EventScript_MachineFixed::
	msgbox RustboroCity_DevonCorp_1F_Text_MachineFixed, MSGBOX_SIGN
	end

RustboroCity_DevonCorp_1F_EventScript_MachineGearReady::
	msgbox RustboroCity_DevonCorp_1F_Text_MachineGearReady, MSGBOX_SIGN
	end

RustboroCity_DevonCorp_1F_EventScript_MachineDead::
	msgbox RustboroCity_DevonCorp_1F_Text_MachineDead, MSGBOX_SIGN
	end

@ The missing gear - a visible ITEM_BALL object at (15,2), beside
@ the stairs (warp to 2F is at (14,1)). Tile verified against the
@ layout (data/layouts/RustboroCity_DevonCorp_1F/map.bin, 19x9):
@ (15,2) is metatile 0x381, collision bit clear (walkable floor),
@ no object or warp on it - the stair guard's pre-goods-return
@ post is (14,2), one tile west; examined from (15,3) facing
@ north (or (14,2) once the guard has moved off). Same pattern as
@ the Route 101 notes spot: hidden by
@ FLAG_HIDE_DEVON_CORP_MISSING_GEAR until the quest is accepted,
@ shown while searching, hidden again once found. Plain line when
@ not on the quest (var 0) or after it is found (var 2/3), gear
@ found when active (var 1).
RustboroCity_DevonCorp_1F_EventScript_MissingGear::
	lock
	goto_if_eq VAR_RUSTBORO_MACHINE_QUEST, 1, RustboroCity_DevonCorp_1F_EventScript_GearFound
	msgbox RustboroCity_DevonCorp_1F_Text_NothingByStairs, MSGBOX_SIGN
	release
	end

RustboroCity_DevonCorp_1F_EventScript_GearFound::
	msgbox RustboroCity_DevonCorp_1F_Text_GearFound, MSGBOX_DEFAULT
	setvar VAR_RUSTBORO_MACHINE_QUEST, 2
	removeobject LOCALID_DEVON_CORP_1F_MISSING_GEAR
	setflag FLAG_HIDE_DEVON_CORP_MISSING_GEAR
	release
	end

RustboroCity_DevonCorp_1F_EventScript_RocksMetalDisplay::
	msgbox RustboroCity_DevonCorp_1F_Text_RocksMetalDisplay, MSGBOX_SIGN
	end

RustboroCity_DevonCorp_1F_EventScript_ProductsDisplay::
	msgbox RustboroCity_DevonCorp_1F_Text_ProductDisplay, MSGBOX_SIGN
	end

@ Immersion: EGG WARMER poster on the east wall (bg event at
@ (16,4), read from (15,4)). DEVON's egg-economy identity -
@ the company that makes the things eggs hatch in.
RustboroCity_DevonCorp_1F_EventScript_EggWarmerPoster::
	msgbox RustboroCity_DevonCorp_1F_Text_EggWarmerPoster, MSGBOX_SIGN
	end

RustboroCity_DevonCorp_1F_Text_WelcomeToDevonCorp:
	.string "Hello and welcome to the DEVON\n"
	.string "CORPORATION.\p"
	.string "We're proud producers of items and\n"
	.string "medicine that enhance your life.$"

RustboroCity_DevonCorp_1F_Text_StaffGotRobbed:
	.string "One of our research staff stupidly\n"
	.string "got robbed of an important parcel.$"

RustboroCity_DevonCorp_1F_Text_ThoseShoesAreOurProduct:
	.string "Hey, those RUNNING SHOES!\n"
	.string "They're one of our products!\p"
	.string "It makes me happy when I see someone\n"
	.string "using something we made.$"

RustboroCity_DevonCorp_1F_Text_RobberWasntVeryBright:
	.string "That stolen parcel…\p"
	.string "Well, sure it's important, but it's not\n"
	.string "anything that anyone can use.\p"
	.string "In my estimation, that robber must not\n"
	.string "have been very bright.$"

RustboroCity_DevonCorp_1F_Text_SoundsLikeStolenGoodsRecovered:
	.string "It sounds like they've recovered\n"
	.string "the ripped-off DEVON GOODS.$"

RustboroCity_DevonCorp_1F_Text_OnlyAuthorizedPeopleEnter:
	.string "I'm sorry, only authorized people\n"
	.string "are allowed to enter here.$"

RustboroCity_DevonCorp_1F_Text_HowCouldWeGetRobbed:
	.string "It's beyond stupid.\n"
	.string "How could we get robbed?$"

RustboroCity_DevonCorp_1F_Text_YoureAlwaysWelcomeHere:
	.string "Hi, there!\n"
	.string "You're always welcome here!$"

RustboroCity_DevonCorp_1F_Text_RocksMetalDisplay:
	.string "Samples of rocks and metal are\n"
	.string "displayed in the glass case.\p"
	.string "There's a panel with some writing\n"
	.string "on it…\p"
	.string "“DEVON CORPORATION got its start as\n"
	.string "a producer of stones from quarries.\p"
	.string "“The company also produced iron from\n"
	.string "filings in the sand.\p"
	.string "“From that humble start as a producer\n"
	.string "of raw materials, DEVON developed.\p"
	.string "“DEVON is now a manufacturer of a wide\n"
	.string "range of industrial products.”$"

RustboroCity_DevonCorp_1F_Text_ProductDisplay:
	.string "Prototypes and test products fill\n"
	.string "the glass display case.\p"
	.string "There's a panel with a description…\p"
	.string "“In addition to industrial products,\n"
	.string "DEVON now markets sundries and\l"
	.string "pharmaceuticals for better lifestyles.\p"
	.string "“Recently, DEVON has begun marketing\n"
	.string "tools for POKéMON TRAINERS, including\l"
	.string "EGG WARMERS and POKéNAV systems.”$"


@ Rustboro quest 2 - DEVON'S BROKEN MACHINE. Text audit: every new
@ page is at most 2 lines, every line at most 32 chars, \p after
@ every 2 lines, no em dashes in any .string block.
RustboroCity_DevonCorp_1F_Text_MachineOffer:
	.string "My machine just died on me.\n"
	.string "A gear popped out somewhere.\p"
	.string "Could you look around for it?\n"
	.string "It can't have gone far.$"

RustboroCity_DevonCorp_1F_Text_MachineAccepted:
	.string "Thanks! It rolled off near\n"
	.string "the stairs, I think.\p"
	.string "Have a look around the room\n"
	.string "for a loose gear.$"

RustboroCity_DevonCorp_1F_Text_MachineDeclined:
	.string "No worries. I'll keep\n"
	.string "looking myself.$"

RustboroCity_DevonCorp_1F_Text_MachineReminder:
	.string "Any luck with that gear?\n"
	.string "It rolled off near the stairs.$"

RustboroCity_DevonCorp_1F_Text_MachineGearBack:
	.string "That's it! That's the gear!\n"
	.string "Let me fit it back in.$"

RustboroCity_DevonCorp_1F_Text_MachineReward:
	.string "Listen to that hum!\n"
	.string "Good as new!\p"
	.string "Here - 2 COMMON TOKENS and ¥500.$"

RustboroCity_DevonCorp_1F_Text_MachineDone:
	.string "The machine's still humming.\n"
	.string "Thanks again for the help!$"

RustboroCity_DevonCorp_1F_Text_MachineNoRoom:
	.string "Your BAG is full!\n"
	.string "Make some room first.$"

RustboroCity_DevonCorp_1F_Text_MachineIdle:
	.string "A bulky machine sits here.\n"
	.string "Its lights are dark.$"

RustboroCity_DevonCorp_1F_Text_MachineDead:
	.string "The machine sits silent.\n"
	.string "A gear is missing from it.$"

RustboroCity_DevonCorp_1F_Text_MachineGearReady:
	.string "The machine sits silent.\n"
	.string "Take the gear to the researcher.$"

RustboroCity_DevonCorp_1F_Text_MachineFixed:
	.string "The machine hums along nicely.$"

RustboroCity_DevonCorp_1F_Text_GearFound:
	.string "Something glints by the stairs...\p"
	.string "It's the missing gear!\n"
	.string "You picked it up.$"

RustboroCity_DevonCorp_1F_Text_NothingByStairs:
	.string "Just the floor by the stairs.$"

@ Immersion texts (5 Dec 2026). Text audit: every page at most
@ 2 lines, every line at most 34 chars, \p after every 2 lines,
@ no em dashes in any .string block.
RustboroCity_DevonCorp_1F_Text_GreeterBreakIn:
	.string "A break-in at a lab? Everyone's\n"
	.string "talking about it.\p"
	.string "DEVON's doors stay locked at\n"
	.string "night.$"

RustboroCity_DevonCorp_1F_Text_EggWarmerPoster:
	.string "DEVON EGG WARMER!\p"
	.string "Keeps your EGG warm and safe\n"
	.string "while it hatches.$"
