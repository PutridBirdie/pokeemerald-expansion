SlateportCity_OceanicMuseum_1F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, SlateportCity_OceanicMuseum_1F_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, SlateportCity_OceanicMuseum_1F_OnFrame
	.byte 0

SlateportCity_OceanicMuseum_1F_OnTransition:
	setvar VAR_TEMP_3, 0
	@ The curator only returns to his post once the Devon goods
	@ are delivered and TEAM AQUA is gone. Same May-hide pattern:
	@ the flag is also set at New Game (finisher), this is the
	@ safety net for existing saves.
	goto_if_set FLAG_DELIVERED_DEVON_GOODS, SlateportCity_OceanicMuseum_1F_OnTransition_CuratorBack
	setflag FLAG_HIDE_SLATEPORT_MUSEUM_CURATOR
	goto SlateportCity_OceanicMuseum_1F_OnTransition_Feather
	end

SlateportCity_OceanicMuseum_1F_OnTransition_CuratorBack:
	clearflag FLAG_HIDE_SLATEPORT_MUSEUM_CURATOR

SlateportCity_OceanicMuseum_1F_OnTransition_Feather:
	@ The feather is only on the floor while the watch is done
	@ and not yet reported (var 3 or 4). Before that it is hidden;
	@ after the hand-in the curator keeps it in his drawer.
	goto_if_eq VAR_SLATEPORT_WATCH_QUEST, 3, SlateportCity_OceanicMuseum_1F_OnTransition_FeatherShown
	goto_if_eq VAR_SLATEPORT_WATCH_QUEST, 4, SlateportCity_OceanicMuseum_1F_OnTransition_FeatherShown
	setflag FLAG_HIDE_SLATEPORT_MUSEUM_FEATHER
	end

SlateportCity_OceanicMuseum_1F_OnTransition_FeatherShown:
	clearflag FLAG_HIDE_SLATEPORT_MUSEUM_FEATHER
	end

SlateportCity_OceanicMuseum_1F_OnFrame:
	map_script_2 VAR_TEMP_3, 0, SlateportCity_OceanicMuseum_1F_EventScript_WatchQuestMarker
	.2byte 0

SlateportCity_OceanicMuseum_1F_EventScript_EntranceAttendant::
	msgbox SlateportCity_OceanicMuseum_1F_Text_PleaseEnjoyYourself, MSGBOX_NPC
	end

SlateportCity_OceanicMuseum_1F_EventScript_PayEntranceFeeLeft::
	lockall
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	goto SlateportCity_OceanicMuseum_1F_EventScript_PayEntranceFee
	end

SlateportCity_OceanicMuseum_1F_EventScript_PayEntranceFeeRight::
	lockall
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	goto SlateportCity_OceanicMuseum_1F_EventScript_PayEntranceFee
	end

SlateportCity_OceanicMuseum_1F_EventScript_PayEntranceFee::
	showmoneybox 0, 0
	msgbox SlateportCity_OceanicMuseum_1F_Text_WouldYouLikeToEnter, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, SlateportCity_OceanicMuseum_1F_EventScript_CheckMoneyForFee
	closemessage
	hidemoneybox
	applymovement LOCALID_PLAYER, SlateportCity_OceanicMuseum_1F_Movement_PushPlayerBackFromCounter
	waitmovement 0
	releaseall
	end

SlateportCity_OceanicMuseum_1F_EventScript_CheckMoneyForFee::
	checkmoney 50
	goto_if_eq VAR_RESULT, FALSE, SlateportCity_OceanicMuseum_1F_EventScript_NotEnoughMoney
	playse SE_SHOP
	removemoney 50
	updatemoneybox
	msgbox SlateportCity_OceanicMuseum_1F_Text_PleaseEnjoyYourself, MSGBOX_DEFAULT
	setvar VAR_SLATEPORT_MUSEUM_1F_STATE, 1
	hidemoneybox
	releaseall
	end

SlateportCity_OceanicMuseum_1F_EventScript_NotEnoughMoney::
	goto_if_unset FLAG_DELIVERED_DEVON_GOODS, SlateportCity_OceanicMuseum_1F_EventScript_AllowEntranceAnyway
	msgbox SlateportCity_OceanicMuseum_1F_Text_NotEnoughMoney, MSGBOX_DEFAULT
	closemessage
	hidemoneybox
	applymovement LOCALID_PLAYER, SlateportCity_OceanicMuseum_1F_Movement_PushPlayerBackFromCounter
	waitmovement 0
	releaseall
	end

SlateportCity_OceanicMuseum_1F_EventScript_AllowEntranceAnyway::
	msgbox SlateportCity_OceanicMuseum_1F_Text_CatchUpWithYourGroup, MSGBOX_DEFAULT
	setvar VAR_SLATEPORT_MUSEUM_1F_STATE, 1
	hidemoneybox
	releaseall
	end

SlateportCity_OceanicMuseum_1F_Movement_PushPlayerBackFromCounter:
	walk_down
	step_end

SlateportCity_OceanicMuseum_1F_EventScript_MuseumGrunt1::
	msgbox SlateportCity_OceanicMuseum_1F_Text_AquaExistForGoodOfAll, MSGBOX_NPC
	end

SlateportCity_OceanicMuseum_1F_EventScript_MuseumGrunt2::
	msgbox SlateportCity_OceanicMuseum_1F_Text_OurBossIsntHere, MSGBOX_NPC
	end

SlateportCity_OceanicMuseum_1F_EventScript_MuseumGrunt3::
	msgbox SlateportCity_OceanicMuseum_1F_Text_WouldStuffHereMakeMeRich, MSGBOX_NPC
	end

SlateportCity_OceanicMuseum_1F_EventScript_MuseumGrunt4::
	msgbox SlateportCity_OceanicMuseum_1F_Text_CanLearnForNefariousDeeds, MSGBOX_SIGN
	end

SlateportCity_OceanicMuseum_1F_EventScript_MuseumGrunt5::
	msgbox SlateportCity_OceanicMuseum_1F_Text_RustboroBungled, MSGBOX_NPC
	end

SlateportCity_OceanicMuseum_1F_EventScript_MuseumGrunt6::
	msgbox SlateportCity_OceanicMuseum_1F_Text_DidntHaveMoney, MSGBOX_NPC
	end

SlateportCity_OceanicMuseum_1F_EventScript_WhirlpoolExperiment::
	msgbox SlateportCity_OceanicMuseum_1F_Text_WhirlpoolExperiment, MSGBOX_SIGN
	end

SlateportCity_OceanicMuseum_1F_EventScript_WaterfallExperiment::
	msgbox SlateportCity_OceanicMuseum_1F_Text_WaterfallExperiment, MSGBOX_SIGN
	end

SlateportCity_OceanicMuseum_1F_EventScript_OceanSoilDisplay::
	msgbox SlateportCity_OceanicMuseum_1F_Text_OceanSoilDisplay, MSGBOX_SIGN
	end

SlateportCity_OceanicMuseum_1F_EventScript_BeachSandDisplay::
	msgbox SlateportCity_OceanicMuseum_1F_Text_BeachSandDisplay, MSGBOX_SIGN
	end

SlateportCity_OceanicMuseum_1F_EventScript_OceanicMinifact1::
	msgbox SlateportCity_OceanicMuseum_1F_Text_OceanicMinifact1, MSGBOX_SIGN
	end

SlateportCity_OceanicMuseum_1F_EventScript_OceanicMinifact2::
	msgbox SlateportCity_OceanicMuseum_1F_Text_OceanicMinifact2, MSGBOX_SIGN
	end

SlateportCity_OceanicMuseum_1F_EventScript_OceanicMinifact3::
	msgbox SlateportCity_OceanicMuseum_1F_Text_OceanicMinifact3, MSGBOX_SIGN
	end

SlateportCity_OceanicMuseum_1F_EventScript_FossilDisplay::
	msgbox SlateportCity_OceanicMuseum_1F_Text_FossilDisplay, MSGBOX_SIGN
	end

SlateportCity_OceanicMuseum_1F_EventScript_DepthMeasuringMachine::
	msgbox SlateportCity_OceanicMuseum_1F_Text_DepthMeasuringMachine, MSGBOX_SIGN
	end

SlateportCity_OceanicMuseum_1F_EventScript_MuseumPatron1::
	msgbox SlateportCity_OceanicMuseum_1F_Text_LearnAboutSeaForBattling, MSGBOX_NPC
	end

SlateportCity_OceanicMuseum_1F_EventScript_MuseumPatron2::
	msgbox SlateportCity_OceanicMuseum_1F_Text_SternIsRoleModel, MSGBOX_NPC
	end

SlateportCity_OceanicMuseum_1F_EventScript_MuseumPatron3::
	msgbox SlateportCity_OceanicMuseum_1F_Text_MustBePokemonWeDontKnow, MSGBOX_NPC
	end

SlateportCity_OceanicMuseum_1F_EventScript_MuseumPatron4::
	msgbox SlateportCity_OceanicMuseum_1F_Text_WantSeaPokemon, MSGBOX_NPC
	end

SlateportCity_OceanicMuseum_1F_EventScript_FamiliarGrunt::
	lock
	faceplayer
	delay 8
	playse SE_PIN
	applymovement LOCALID_OCEANIC_MUSEUM_FAMILIAR_GRUNT, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_OCEANIC_MUSEUM_FAMILIAR_GRUNT, Common_Movement_Delay48
	waitmovement 0
	msgbox SlateportCity_OceanicMuseum_1F_Text_RememberMeTakeThis, MSGBOX_DEFAULT
	giveitem ITEM_TM_THIEF
	goto_if_eq VAR_RESULT, 0, SlateportCity_OceanicMuseum_1F_EventScript_NoRoomForThief
	setflag FLAG_RECEIVED_TM_THIEF
	msgbox SlateportCity_OceanicMuseum_1F_Text_HopeINeverSeeYouAgain, MSGBOX_DEFAULT
	closemessage
	goto_if_eq VAR_FACING, DIR_NORTH, SlateportCity_OceanicMuseum_1F_EventScript_FamiliarGruntExitNorth
	goto_if_eq VAR_FACING, DIR_SOUTH, SlateportCity_OceanicMuseum_1F_EventScript_FamiliarGruntExitSouth
	goto_if_eq VAR_FACING, DIR_WEST, SlateportCity_OceanicMuseum_1F_EventScript_FamiliarGruntExitWestEast
	goto_if_eq VAR_FACING, DIR_EAST, SlateportCity_OceanicMuseum_1F_EventScript_FamiliarGruntExitWestEast
	end

SlateportCity_OceanicMuseum_1F_EventScript_FamiliarGruntExitNorth::
	applymovement LOCALID_PLAYER, SlateportCity_OceanicMuseum_1F_Movement_PlayerWatchGruntExitNorth
	applymovement LOCALID_OCEANIC_MUSEUM_FAMILIAR_GRUNT, SlateportCity_OceanicMuseum_1F_Movement_FamiliarGruntExitNorth
	waitmovement 0
	goto SlateportCity_OceanicMuseum_1F_EventScript_FamiliarGruntExited
	end

SlateportCity_OceanicMuseum_1F_EventScript_FamiliarGruntExitSouth::
	applymovement LOCALID_OCEANIC_MUSEUM_FAMILIAR_GRUNT, SlateportCity_OceanicMuseum_1F_Movement_FamiliarGruntExit
	waitmovement 0
	goto SlateportCity_OceanicMuseum_1F_EventScript_FamiliarGruntExited
	end

SlateportCity_OceanicMuseum_1F_EventScript_FamiliarGruntExitWestEast::
	applymovement LOCALID_PLAYER, SlateportCity_OceanicMuseum_1F_Movement_PlayerWatchGruntExitWestEast
	applymovement LOCALID_OCEANIC_MUSEUM_FAMILIAR_GRUNT, SlateportCity_OceanicMuseum_1F_Movement_FamiliarGruntExit
	waitmovement 0
	goto SlateportCity_OceanicMuseum_1F_EventScript_FamiliarGruntExited
	end

SlateportCity_OceanicMuseum_1F_EventScript_FamiliarGruntExited::
	setflag FLAG_HIDE_SLATEPORT_CITY_OCEANIC_MUSEUM_FAMILIAR_AQUA_GRUNT
	playse SE_EXIT
	removeobject LOCALID_OCEANIC_MUSEUM_FAMILIAR_GRUNT
	release
	end

SlateportCity_OceanicMuseum_1F_EventScript_NoRoomForThief::
	msgbox SlateportCity_OceanicMuseum_1F_Text_YouHaveToTakeThis, MSGBOX_DEFAULT
	release
	end

SlateportCity_OceanicMuseum_1F_Movement_PlayerWatchGruntExitNorth:
	delay_16
	delay_8
	delay_4
	walk_in_place_faster_down
	step_end

SlateportCity_OceanicMuseum_1F_Movement_PlayerWatchGruntExitWestEast:
	delay_16
	walk_in_place_faster_down
	step_end

SlateportCity_OceanicMuseum_1F_Movement_FamiliarGruntExit:
	face_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	delay_8
	step_end

SlateportCity_OceanicMuseum_1F_Movement_FamiliarGruntExitNorth:
	walk_fast_right
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	delay_8
	step_end

SlateportCity_OceanicMuseum_1F_Text_WouldYouLikeToEnter:
	.string "Welcome to the OCEANIC MUSEUM.\p"
	.string "The entrance fee is ¥50.\n"
	.string "Would you like to enter?$"

SlateportCity_OceanicMuseum_1F_Text_PleaseEnjoyYourself:
	.string "Please enjoy yourself.$"

SlateportCity_OceanicMuseum_1F_Text_NotEnoughMoney:
	.string "Oh? I'm sorry, but you don't seem to\n"
	.string "have enough money.$"

SlateportCity_OceanicMuseum_1F_Text_CatchUpWithYourGroup:
	.string "Oh? You're with that group that\n"
	.string "went in earlier?\p"
	.string "You're the only one who's late.\n"
	.string "You'd better go catch up to them!$"

SlateportCity_OceanicMuseum_1F_Text_AquaExistForGoodOfAll:
	.string "We, TEAM AQUA, exist for the good\n"
	.string "of all!$"

SlateportCity_OceanicMuseum_1F_Text_OurBossIsntHere:
	.string "We were told to assemble here,\n"
	.string "so we did, but…\p"
	.string "Our BOSS, the linchpin, isn't here.$"

SlateportCity_OceanicMuseum_1F_Text_WouldStuffHereMakeMeRich:
	.string "If I ripped off the stuff here,\n"
	.string "would it make me rich?$"

SlateportCity_OceanicMuseum_1F_Text_CanLearnForNefariousDeeds:
	.string "What I learn here, I can put to use on\n"
	.string "nefarious deeds…$"

SlateportCity_OceanicMuseum_1F_Text_RustboroBungled:
	.string "If our goons didn't bungle things\n"
	.string "in RUSTBORO, we wouldn't be here!$"

SlateportCity_OceanicMuseum_1F_Text_DidntHaveMoney:
	.string "I didn't have ¥50, so it took a long\n"
	.string "time getting by the receptionist.$"

SlateportCity_OceanicMuseum_1F_Text_LearnAboutSeaForBattling:
	.string "I want to learn about the sea and\n"
	.string "use that knowledge for battling.$"

SlateportCity_OceanicMuseum_1F_Text_SternIsRoleModel:
	.string "I get all giddy and gooey when\n"
	.string "I see the sea!\p"
	.string "For me, CAPT. STERN is the number\n"
	.string "one role model!$"

SlateportCity_OceanicMuseum_1F_Text_MustBePokemonWeDontKnow:
	.string "The sea is vast without end, and\n"
	.string "infinitely deep…\p"
	.string "There must be many POKéMON that\n"
	.string "we don't know about.$"

SlateportCity_OceanicMuseum_1F_Text_WantSeaPokemon:
	.string "I want a sea POKéMON.\p"
	.string "I think it would feel cool and nice\n"
	.string "to hug.$"

SlateportCity_OceanicMuseum_1F_Text_RememberMeTakeThis:
	.string "Aiyeeeh!\n"
	.string "What are you doing here?\p"
	.string "Me? I'm the TEAM AQUA member\n"
	.string "you thumped before, remember?\l"
	.string "Back in RUSTURF TUNNEL?\p"
	.string "Here, take this!\n"
	.string "You have to forgive me!$"

SlateportCity_OceanicMuseum_1F_Text_HopeINeverSeeYouAgain:
	.string "That TM, it suits you more than it\n"
	.string "does me.\p"
	.string "Hope I never see you again!\n"
	.string "Wahahaha!$"

SlateportCity_OceanicMuseum_1F_Text_YouHaveToTakeThis:
	.string "Awww, come on!\n"
	.string "You have to take this and let me go!$"

SlateportCity_OceanicMuseum_1F_Text_WhirlpoolExperiment:
	.string "A blue fluid is spiraling inside\n"
	.string "a glass vessel.\p"
	.string "“This is an experiment to create a\n"
	.string "WHIRLPOOL artificially using wind.”$"

SlateportCity_OceanicMuseum_1F_Text_WaterfallExperiment:
	.string "A red ball is bobbing up and down\n"
	.string "inside a glass vessel.\p"
	.string "“This is an experiment simulating a\n"
	.string "WATERFALL using the ball's buoyancy.”$"

SlateportCity_OceanicMuseum_1F_Text_OceanSoilDisplay:
	.string "It's a sample of soil from the ocean\n"
	.string "floor.\p"
	.string "“Over many years, the remains of\n"
	.string "life-forms settle at the bottom of\l"
	.string "the sea, making sedimentary layers.\p"
	.string "“By analyzing these layers, the\n"
	.string "ancient past is revealed.”$"

SlateportCity_OceanicMuseum_1F_Text_BeachSandDisplay:
	.string "It's a sample of beach sand.\p"
	.string "“Stones from mountains are washed\n"
	.string "down by rivers where they are\l"
	.string "chipped and ground down.\p"
	.string "“They are reduced to grains and end\n"
	.string "up as sand on beaches.”$"

SlateportCity_OceanicMuseum_1F_Text_OceanicMinifact1:
	.string "“OCEANIC MINIFACT 1\n"
	.string "Why is seawater blue?\p"
	.string "“Light is composed of many colors.\p"
	.string "“When light passes through water,\n"
	.string "most kinds of light lose color.\p"
	.string "“However, blue light retains its\n"
	.string "color, making the sea appear blue.”$"

SlateportCity_OceanicMuseum_1F_Text_OceanicMinifact2:
	.string "“OCEANIC MINIFACT 2\n"
	.string "Why is the sea salty?\p"
	.string "“Seawater contains dissolved salt in\n"
	.string "the form of sodium and chlorine ions.\p"
	.string "“These ions leech out of rocks\n"
	.string "and are carried out to sea by rain.\p"
	.string "“The concentration of dissolved salt\n"
	.string "makes the sea salty.”$"

SlateportCity_OceanicMuseum_1F_Text_OceanicMinifact3:
	.string "“OCEANIC MINIFACT 3\n"
	.string "Which is bigger? The sea or land?\p"
	.string "“The sea covers about 70% of\n"
	.string "the planet, and the rest is land.\p"
	.string "“The sea is therefore more than twice\n"
	.string "the size of land.”$"

SlateportCity_OceanicMuseum_1F_Text_FossilDisplay:
	.string "It's a fossil with wavy ridges on it.\p"
	.string "“Soil on the ocean floor gets scoured\n"
	.string "by the tide.\p"
	.string "“The flowing seawater marks the soil\n"
	.string "with small ridges and valleys.\p"
	.string "“If this soil becomes fossilized, it is\n"
	.string "called a ripple mark.”$"

SlateportCity_OceanicMuseum_1F_Text_DepthMeasuringMachine:
	.string "A strange machine is rotating under\n"
	.string "a glass dome.\p"
	.string "Maybe it's for measuring the depth\n"
	.string "of something…$"


@ ===========================================================================
@ QUEST 2 - THE MUSEUM NIGHT WATCH (Slateport, gated on the Devon delivery)
@ ===========================================================================
@ The museum curator asks the player to stand watch one night: something
@ is checking the fossil display. Three beats: the stakeout (stand on
@ the tile by the case, a short night scene plays, a single black
@ feather lies on the floor), the identification (describe the feather
@ to the old sailor by the harbor - he has seen one before, on the
@ deck of a night boat with no lights and no flag), and the report
@ back to the curator for the reward.
@
@ State var: VAR_SLATEPORT_WATCH_QUEST (finisher: define as 0x4125 in
@ vars.h). Stages: 0 not offered, 1 active, 2 watch armed, 3 feather
@ found, 4 feather identified (ready to hand in), 5 done.
@
@ NPCs (finisher: add these two defines to map_event_ids.h - the
@ museum 1F objects are numbered 1-based by map.json order, the two
@ appended objects are 15/16):
@   LOCALID_OCEANIC_MUSEUM_CURATOR 15 - old man at (5,2), in front
@     of the north wall between the fossil case and the stairs,
@     facing down. Hidden by FLAG_HIDE_SLATEPORT_MUSEUM_CURATOR
@     (finisher: 0x26D, replacing FLAG_UNUSED_0x26D; also set at
@     New Game) until FLAG_DELIVERED_DEVON_GOODS is set. Tile
@     (5,2) verified walkable from map.bin; (6,2) is the approach
@     to the 2F stairs, so the curator stands one tile west of it
@     and never blocks the stairs.
@   LOCALID_OCEANIC_MUSEUM_FEATHER 16 - item ball at (2,2), on the
@     floor by the fossil case. Hidden by
@     FLAG_HIDE_SLATEPORT_MUSEUM_FEATHER (finisher: 0x26E,
@     replacing FLAG_UNUSED_0x26E; also set at New Game) except
@     while var == 3 or 4. The fossil sign is still readable from
@     (3,2) while the feather sits at (2,2).
@ The harbor sailor is a Slateport object (LOCALID_SLATEPORT_WATCH_
@ SAILOR 41 at (35,13)); his script lives in SlateportCity's file.
@
@ Watch tile: coord trigger at (3,2), in front of the fossil case,
@ fires only while var == 2 (armed). Arming is explicit - the player
@ tells the curator they are ready - so the trigger never hijacks
@ a player who only wants to read the fossil sign.
@
@ Marker: one-shot "!" on the curator while var == 0 (and the
@ delivery is done), "?" while var == 4.
@
@ Eclipse whisper only: nothing is taken, one black feather, a night
@ boat with no lights, and a rival-shaped visitor who was asking
@ after the oldest fossil. The visitor is named by gender branch
@ (May for boy players, Brendan for girl players) - never hardcoded.
@
@ Reward: 2 UNCOMMON TOKENS (bag checked first, talk first, reward
@ after, same pattern as the Rustboro fossil hand-in).
@ No trainer battles.
@ ===========================================================================

SlateportCity_OceanicMuseum_1F_EventScript_Curator::
	lock
	faceplayer
	goto_if_eq VAR_SLATEPORT_WATCH_QUEST, 4, SlateportCity_OceanicMuseum_1F_EventScript_WatchHandIn
	goto_if_eq VAR_SLATEPORT_WATCH_QUEST, 3, SlateportCity_OceanicMuseum_1F_EventScript_WatchShowSailor
	goto_if_eq VAR_SLATEPORT_WATCH_QUEST, 2, SlateportCity_OceanicMuseum_1F_EventScript_WatchArmed
	goto_if_eq VAR_SLATEPORT_WATCH_QUEST, 1, SlateportCity_OceanicMuseum_1F_EventScript_WatchReminder
	goto_if_eq VAR_SLATEPORT_WATCH_QUEST, 5, SlateportCity_OceanicMuseum_1F_EventScript_WatchDone
	msgbox SlateportCity_OceanicMuseum_1F_Text_WatchOffer, MSGBOX_DEFAULT
	closemessage
	msgbox SlateportCity_OceanicMuseum_1F_Text_WatchOfferAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SlateportCity_OceanicMuseum_1F_EventScript_WatchDecline
	setvar VAR_SLATEPORT_WATCH_QUEST, 1
	msgbox SlateportCity_OceanicMuseum_1F_Text_WatchAccepted, MSGBOX_DEFAULT
	closemessage
	msgbox SlateportCity_OceanicMuseum_1F_Text_WatchArmAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SlateportCity_OceanicMuseum_1F_EventScript_WatchNotYet
	setvar VAR_SLATEPORT_WATCH_QUEST, 2
	msgbox SlateportCity_OceanicMuseum_1F_Text_WatchArmed, MSGBOX_DEFAULT
	release
	end

SlateportCity_OceanicMuseum_1F_EventScript_WatchDecline::
	msgbox SlateportCity_OceanicMuseum_1F_Text_WatchDecline, MSGBOX_DEFAULT
	release
	end

SlateportCity_OceanicMuseum_1F_EventScript_WatchNotYet::
	msgbox SlateportCity_OceanicMuseum_1F_Text_WatchNotYet, MSGBOX_DEFAULT
	release
	end

SlateportCity_OceanicMuseum_1F_EventScript_WatchReminder::
	msgbox SlateportCity_OceanicMuseum_1F_Text_WatchReminder, MSGBOX_DEFAULT
	closemessage
	msgbox SlateportCity_OceanicMuseum_1F_Text_WatchArmAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SlateportCity_OceanicMuseum_1F_EventScript_WatchNotYet
	setvar VAR_SLATEPORT_WATCH_QUEST, 2
	msgbox SlateportCity_OceanicMuseum_1F_Text_WatchArmed, MSGBOX_DEFAULT
	release
	end

SlateportCity_OceanicMuseum_1F_EventScript_WatchArmed::
	msgbox SlateportCity_OceanicMuseum_1F_Text_WatchArmed, MSGBOX_DEFAULT
	release
	end

SlateportCity_OceanicMuseum_1F_EventScript_WatchShowSailor::
	msgbox SlateportCity_OceanicMuseum_1F_Text_WatchShowSailor, MSGBOX_DEFAULT
	release
	end

SlateportCity_OceanicMuseum_1F_EventScript_WatchDone::
	msgbox SlateportCity_OceanicMuseum_1F_Text_WatchDone, MSGBOX_DEFAULT
	release
	end

SlateportCity_OceanicMuseum_1F_EventScript_WatchHandIn::
	msgbox SlateportCity_OceanicMuseum_1F_Text_WatchHandIn, MSGBOX_DEFAULT
	closemessage
	checkitemspace ITEM_UNCOMMON_TOKEN, 2
	goto_if_eq VAR_RESULT, FALSE, SlateportCity_OceanicMuseum_1F_EventScript_WatchNoRoom
	msgbox SlateportCity_OceanicMuseum_1F_Text_WatchReward, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_UNCOMMON_TOKEN, 2
	setvar VAR_SLATEPORT_WATCH_QUEST, 5
	release
	end

SlateportCity_OceanicMuseum_1F_EventScript_WatchNoRoom::
	msgbox gText_TheBagIsFull, MSGBOX_DEFAULT
	release
	end

@ The stakeout. Fires when the player steps on (3,2) with the watch
@ armed (var == 2). The curator does not walk anywhere in this scene:
@ the 1F patrons wander, so a walked path could be blocked and stall
@ the waitmovement. He speaks from his post; the fade, the whoosh
@ and the feather are the staging.
SlateportCity_OceanicMuseum_1F_EventScript_WatchStakeout::
	lockall
	addobject LOCALID_OCEANIC_MUSEUM_CURATOR
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox SlateportCity_OceanicMuseum_1F_Text_WatchBegin, MSGBOX_DEFAULT
	closemessage
	fadescreen FADE_TO_BLACK
	delay 120
	playse SE_FLEE
	delay 60
	fadescreen FADE_FROM_BLACK
	playse SE_PIN
	applymovement LOCALID_OCEANIC_MUSEUM_CURATOR, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_OCEANIC_MUSEUM_CURATOR, Common_Movement_Delay48
	waitmovement 0
	msgbox SlateportCity_OceanicMuseum_1F_Text_WatchHeard, MSGBOX_DEFAULT
	closemessage
	clearflag FLAG_HIDE_SLATEPORT_MUSEUM_FEATHER
	addobject LOCALID_OCEANIC_MUSEUM_FEATHER
	msgbox SlateportCity_OceanicMuseum_1F_Text_WatchFeather, MSGBOX_DEFAULT
	closemessage
	msgbox SlateportCity_OceanicMuseum_1F_Text_WatchNeverSeen, MSGBOX_DEFAULT
	closemessage
	checkplayergender
	goto_if_eq VAR_RESULT, FEMALE, SlateportCity_OceanicMuseum_1F_EventScript_WatchVisitorBrendan
	msgbox SlateportCity_OceanicMuseum_1F_Text_WatchVisitorMay, MSGBOX_DEFAULT
	closemessage
	goto SlateportCity_OceanicMuseum_1F_EventScript_WatchVisitorAfter
	end

SlateportCity_OceanicMuseum_1F_EventScript_WatchVisitorBrendan::
	msgbox SlateportCity_OceanicMuseum_1F_Text_WatchVisitorBrendan, MSGBOX_DEFAULT
	closemessage

SlateportCity_OceanicMuseum_1F_EventScript_WatchVisitorAfter::
	msgbox SlateportCity_OceanicMuseum_1F_Text_WatchVisitorAfter, MSGBOX_DEFAULT
	closemessage
	setvar VAR_SLATEPORT_WATCH_QUEST, 3
	releaseall
	end

SlateportCity_OceanicMuseum_1F_EventScript_Feather::
	msgbox SlateportCity_OceanicMuseum_1F_Text_Feather, MSGBOX_SIGN
	end

@ --- Marker: one-shot "!" while unoffered (and the delivery is
@ done, so the curator is actually present), "?" when ready to
@ hand in. The delivery check comes before the addobject, so the
@ bubble never targets a hidden object.
SlateportCity_OceanicMuseum_1F_EventScript_WatchQuestMarker::
	setvar VAR_TEMP_3, 1
	goto_if_unset FLAG_DELIVERED_DEVON_GOODS, SlateportCity_OceanicMuseum_1F_EventScript_WatchQuestMarkerEnd
	addobject LOCALID_OCEANIC_MUSEUM_CURATOR
	goto_if_eq VAR_SLATEPORT_WATCH_QUEST, 4, SlateportCity_OceanicMuseum_1F_EventScript_WatchQuestMarkerQuestion
	goto_if_eq VAR_SLATEPORT_WATCH_QUEST, 0, SlateportCity_OceanicMuseum_1F_EventScript_WatchQuestMarkerExclaim
	goto SlateportCity_OceanicMuseum_1F_EventScript_WatchQuestMarkerEnd
	end

SlateportCity_OceanicMuseum_1F_EventScript_WatchQuestMarkerExclaim::
	applymovement LOCALID_OCEANIC_MUSEUM_CURATOR, Common_Movement_ExclamationMark
	end

SlateportCity_OceanicMuseum_1F_EventScript_WatchQuestMarkerQuestion::
	applymovement LOCALID_OCEANIC_MUSEUM_CURATOR, Common_Movement_QuestionMark
	end

SlateportCity_OceanicMuseum_1F_EventScript_WatchQuestMarkerEnd::
	end

SlateportCity_OceanicMuseum_1F_Text_WatchOffer:
	.string "I'm the curator here.\p"
	.string "At night, something comes to\n"
	.string "look at our fossil.$"

SlateportCity_OceanicMuseum_1F_Text_WatchOfferAsk:
	.string "Stand watch by the case tonight?$"

SlateportCity_OceanicMuseum_1F_Text_WatchAccepted:
	.string "Good. When you're ready, stand\n"
	.string "by the case and I'll lock up.$"

SlateportCity_OceanicMuseum_1F_Text_WatchArmAsk:
	.string "Ready to begin the watch now?$"

SlateportCity_OceanicMuseum_1F_Text_WatchNotYet:
	.string "Come back when night suits you.$"

SlateportCity_OceanicMuseum_1F_Text_WatchReminder:
	.string "Something still visits our fossil\n"
	.string "case at night.$"

SlateportCity_OceanicMuseum_1F_Text_WatchArmed:
	.string "Eyes on the case.\p"
	.string "Don't move till morning.$"

SlateportCity_OceanicMuseum_1F_Text_WatchDecline:
	.string "I understand.\n"
	.string "The case will keep its secrets.$"

SlateportCity_OceanicMuseum_1F_Text_WatchShowSailor:
	.string "Ask the old sailor by the harbor.\p"
	.string "He knows every bird on the sea.$"

SlateportCity_OceanicMuseum_1F_Text_WatchDone:
	.string "The feather's in my drawer now.\p"
	.string "I still don't know what bird.$"

SlateportCity_OceanicMuseum_1F_Text_WatchHandIn:
	.string "The sailor knew the feather?\p"
	.string "Then it came off the sea.$"

SlateportCity_OceanicMuseum_1F_Text_WatchReward:
	.string "Take these. You earned them.\p"
	.string "Keep the night to yourself, eh?$"

SlateportCity_OceanicMuseum_1F_Text_WatchBegin:
	.string "Good. Eyes on the case.\p"
	.string "Don't move a muscle.$"

SlateportCity_OceanicMuseum_1F_Text_WatchHeard:
	.string "Did you hear that?\p"
	.string "Something moved in the dark.$"

SlateportCity_OceanicMuseum_1F_Text_WatchFeather:
	.string "Look. A feather, by the case.\p"
	.string "It wasn't there at closing.$"

SlateportCity_OceanicMuseum_1F_Text_WatchNeverSeen:
	.string "I've worked here twenty years.\p"
	.string "I've never seen a bird like that.$"

SlateportCity_OceanicMuseum_1F_Text_WatchVisitorMay:
	.string "A girl came by last week,\n"
	.string "asking after our oldest fossil.$"

SlateportCity_OceanicMuseum_1F_Text_WatchVisitorBrendan:
	.string "A boy came by last week,\n"
	.string "asking after our oldest fossil.$"

SlateportCity_OceanicMuseum_1F_Text_WatchVisitorAfter:
	.string "Said they collect rare things.\p"
	.string "I never thought twice about it.$"

SlateportCity_OceanicMuseum_1F_Text_Feather:
	.string "A single black feather.\p"
	.string "No bird here could have left it.$"
