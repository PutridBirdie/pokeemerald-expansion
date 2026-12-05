VerdanturfTown_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, VerdanturfTown_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, VerdanturfTown_OnFrame
	map_script MAP_SCRIPT_ON_LOAD, VerdanturfTown_OnLoad
	.byte 0

VerdanturfTown_OnTransition:
	setflag FLAG_VISITED_VERDANTURF_TOWN
	setvar VAR_CONTEST_HALL_STATE, 0
	end

@ Reset the quest-marker gate on map entry. VAR_TEMP_3 is the
@ one-shot gate: it must be 0 for the OnFrame marker script to
@ run, and the marker sets it to 1 on its first run so the entry
@ stops matching. (An OnFrame entry that matches every frame eats
@ ALL player input, soft-locking the game on map entry.)
VerdanturfTown_OnLoad::
	setvar VAR_TEMP_3, 0
	end

VerdanturfTown_OnFrame::
	map_script_2 VAR_TEMP_3, 0, VerdanturfTown_EventScript_QuestMarker
	.2byte 0

VerdanturfTown_EventScript_Twin::
	lock
	faceplayer
	goto_if_set FLAG_RUSTURF_TUNNEL_OPENED, VerdanturfTown_EventScript_TwinTunnelOpen
	msgbox VerdanturfTown_Text_ManTryingToDigTunnel, MSGBOX_DEFAULT
	applymovement LOCALID_VERDANTURF_TWIN, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

VerdanturfTown_EventScript_TwinTunnelOpen::
	msgbox VerdanturfTown_Text_ManDugTunnelForLove, MSGBOX_DEFAULT
	applymovement LOCALID_VERDANTURF_TWIN, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

VerdanturfTown_EventScript_Man::
	msgbox VerdanturfTown_Text_AirCleanHere, MSGBOX_NPC
	end

VerdanturfTown_EventScript_Camper::
	msgbox VerdanturfTown_Text_MakeBattleTentDebut, MSGBOX_NPC
	end

VerdanturfTown_EventScript_Boy::
	lock
	faceplayer
	goto_if_set FLAG_RUSTURF_TUNNEL_OPENED, VerdanturfTown_EventScript_BoyTunnelOpen
	msgbox VerdanturfTown_Text_GuyTryingToBustThroughCave, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_EventScript_BoyTunnelOpen::
	msgbox VerdanturfTown_Text_EasyToGetToRustboroNow, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_EventScript_TownSign::
	msgbox VerdanturfTown_Text_TownSign, MSGBOX_SIGN
	end

VerdanturfTown_EventScript_WandasHouseSign::
	msgbox VerdanturfTown_Text_WandasHouse, MSGBOX_SIGN
	end

VerdanturfTown_EventScript_BattleTentSign::
	msgbox VerdanturfTown_Text_BattleTentSign, MSGBOX_SIGN
	end

VerdanturfTown_EventScript_RusturfTunnelSign::
	msgbox VerdanturfTown_Text_RusturfTunnelSign, MSGBOX_SIGN
	end

VerdanturfTown_Text_ManTryingToDigTunnel:
	.string "My papa told me.\p"
	.string "He says this tunnel is full of\n"
	.string "timid POKéMON.\p"
	.string "They get all scared of loud noise and\n"
	.string "make a big uproar.\p"
	.string "So they had to stop the big tunnel\n"
	.string "project.\p"
	.string "But there's one man. He's trying to dig\n"
	.string "the tunnel by himself!$"

VerdanturfTown_Text_ManDugTunnelForLove:
	.string "There was a man who dug a tunnel for\n"
	.string "a lady he loved.\p"
	.string "I don't really get it, but hey!$"

VerdanturfTown_Text_AirCleanHere:
	.string "The way the winds blow, volcanic ash\n"
	.string "is never blown in this direction.\p"
	.string "The air is clean and delicious here.\n"
	.string "Living here should do wonders for even\l"
	.string "frail and sickly people.$"

VerdanturfTown_Text_MakeBattleTentDebut:
	.string "My POKéMON and I, we've been riding\n"
	.string "a hot winning streak.\p"
	.string "So I decided to make my BATTLE TENT\n"
	.string "debut in this town.$"

VerdanturfTown_Text_GuyTryingToBustThroughCave:
	.string "Did you see the cave next to the\n"
	.string "POKéMON MART?\p"
	.string "There's a guy in there who's trying to\n"
	.string "bust up boulders so he can bust out\l"
	.string "through to the other side.\p"
	.string "It'd be great if we could go through…\n"
	.string "It'll make it easy to visit RUSTBORO.$"

VerdanturfTown_Text_EasyToGetToRustboroNow:
	.string "That cave next to the POKéMON MART\n"
	.string "is now a tunnel to the other side.\p"
	.string "It's great--it's easy to go shop for\n"
	.string "new DEVON products in RUSTBORO now.$"

VerdanturfTown_Text_TownSign:
	.string "VERDANTURF TOWN\p"
	.string "“The windswept highlands with the\n"
	.string "sweet fragrance of grass.”$"

VerdanturfTown_Text_WandasHouse:
	.string "WANDA'S HOUSE$"

VerdanturfTown_Text_BattleTentSign:
	.string "BATTLE TENT VERDANTURF SITE\n"
	.string "“Feast Your Eyes on Battles!”$"

VerdanturfTown_Text_RusturfTunnelSign:
	.string "RUSTURF TUNNEL\n"
	.string "“Linking RUSTBORO and VERDANTURF\p"
	.string "“The tunnel project has been\n"
	.string "canceled.”$"

@ ===========================================================================
@ VERDANTURF STORY QUESTS 1 and 2
@
@ Quest vars (defined by the finisher; do NOT define here):
@   VAR_VERDANTURF_WINDMILL_QUEST (Q1 The Windmill Dispute)
@   VAR_VERDANTURF_JUDGE_QUEST    (Q2 The Contest Judge)
@ Q1 states: 0 not offered, 1 active (heard neither side),
@   2 heard HARRY only, 3 heard PETE only, 4 heard both
@   (brake-lever hunt open), 5 lever won (verdict ready),
@   6 done (compromise: mornings only), 7 done (mill keeps
@   turning), 8 done (mill rests). One trainer battle
@   (RUSTY, talk-initiated trainerbattle_single). No badge
@   gate, no flags, no specials.
@ Q2 states: 0 not offered, 1 active (meet BART), 2 meet
@   ROSA, 3 meet PIP, 4 battles ready (0 won), 5 one won,
@   6 two won, 7 all three won (pick ready), 8 done (right
@   pick: PIP and MARILL), 9 done (wrong pick). Three
@   trainer battles, chained from the organiser in one
@   cutscene (Dewford gauntlet pattern: setvar VAR_LAST_TALKED
@   + trainerbattle_object each, cleartrainerflag all three
@   on accept/retry; a loss whites out and the var stays, so
@   re-talking to the organiser resets a broken streak to 4).
@   No badge gate, no flags, no specials.
@ New map objects are appended to map.json after the 4 vanilla
@ objects, so they take local ids 5-12 in map.json order:
@   5  LOCALID_VERDANTURF_MILLER_WIFE        (3,9)  WOMAN_5
@   6  LOCALID_VERDANTURF_NEIGHBOUR_A        (2,8)  OLD_MAN (HARRY, baker)
@   7  LOCALID_VERDANTURF_NEIGHBOUR_B        (4,8)  CAMPER (PETE, shepherd)
@   8  LOCALID_VERDANTURF_CONTEST_ORGANISER  (8,10) WOMAN_3
@   9  LOCALID_VERDANTURF_CONTESTANT_A       (6,10) YOUNGSTER (BART, SLUGMA)
@   10 LOCALID_VERDANTURF_CONTESTANT_B       (10,10) LASS (ROSA, GEODUDE)
@   11 LOCALID_VERDANTURF_CONTESTANT_C       (12,10) BOY_2 (PIP, MARILL)
@   12 LOCALID_VERDANTURF_RUSTY              (11,15) BUG_CATCHER (scrap kid)
@ Trainers (finisher: add to include/constants/opponents.h and
@ src/data/trainers.party; explicit moves verified against the
@ gen_9 level-up learnsets, so no mon ends up status-only):
@   TRAINER_VERDANTURF_RUSTY - WHISMUR Lv 15, moves Pound,
@     Astonish (gen_9: Astonish Lv 1, Pound Lv 1).
@   TRAINER_VERDANTURF_BART  - SLUGMA Lv 16, moves Ember,
@     Smog (gen_9: Smog Lv 1, Ember Lv 6).
@   TRAINER_VERDANTURF_ROSA  - GEODUDE Lv 16, moves Tackle,
@     Rock Throw (gen_9: Tackle Lv 1, Rock Throw Lv 16).
@   TRAINER_VERDANTURF_PIP   - MARILL Lv 16, moves Tackle,
@     Water Gun (gen_9: both Lv 1).
@ Walkability was checked against data/layouts/VerdanturfTown/
@ map.bin: all eight stand on open path/grass tiles (0x3204 /
@ 0x3205 / 0x3001) in the west path, the central plaza, and the
@ south grass; none sits on a warp, a fence (0x3388-0x338a), a
@ building tile, or another NPC's wander range. The wandering
@ Boy (7,11) ranges x=7, y=10-12, so he can stand next to the
@ contest line but never on a contest tile. RUSTY at (11,15)
@ is 0x3001 grass at the south edge, matching PETE's "south
@ grass" pointer. Brodie should still eyeball the placements
@ in Porymap.
@ The mill itself has no tile on this map: there is no windmill
@ structure in the Verdanturf layout (the town's buildings are
@ the MART, the POKéMON CENTER, WANDA's house, the FRIENDSHIP
@ rater's house, a house, and the BATTLE TENT). Dialogue keeps
@ the mill off-screen on the rise east of town, on ROUTE 117.
@ The contest is staged outdoors on the plaza, not in a hall:
@ this Emerald base has no Contest Hall in Verdanturf (the
@ BATTLE TENT stands where the RS Contest Hall was) and the
@ generic MAP_CONTEST_HALL has no warp leading to it, so the
@ organiser runs a small travelling showcase in the open.
@ Dialogue rule: max 2 lines per page, \p after every 2 lines,
@ no em dashes inside .string blocks, lines at most 34 chars.
@ Reward order everywhere: bag checks first (at accept, before
@ the cutscene, so a full bag can never strand a verdict),
@ closing msgbox, closemessage, giveitem(s), setvar last.
@ Multichoice ids are for the finisher (new enum entries in
@ include/constants/script_menu.h plus lists in
@ src/data/script_menu.h - see the spec in the report):
@   MULTI_VERDANTURF_VERDICT ("Mornings only" / "Keep it
@     turning" / "Keep it still")
@   MULTI_VERDANTURF_WINNER ("BART and SLUGMA" / "ROSA and
@     GEODUDE" / "PIP and MARILL")
@ ===========================================================================

@ ---------------------------------------------------------------------
@ Quest markers: one OnFrame script for both givers, Dewford pattern.
@ One-shot per map entry (VAR_TEMP_3 set to 1 on the first line).
@ "!" when a quest can be offered (var 0), "?" when a verdict
@ (Q1 var 5) or a pick (Q2 var 7) is pending. addobject each
@ giver first (spawn-rect rule); both have hide flag 0, so
@ addobject cannot wrongly reveal anyone.
@ ---------------------------------------------------------------------
VerdanturfTown_EventScript_QuestMarker::
	setvar VAR_TEMP_3, 1
	addobject LOCALID_VERDANTURF_MILLER_WIFE
	addobject LOCALID_VERDANTURF_CONTEST_ORGANISER
	goto_if_eq VAR_VERDANTURF_WINDMILL_QUEST, 0, VerdanturfTown_EventScript_QuestMarkerWifeExclaim
	goto_if_eq VAR_VERDANTURF_WINDMILL_QUEST, 5, VerdanturfTown_EventScript_QuestMarkerWifeQuestion
	goto VerdanturfTown_EventScript_QuestMarkerOrganiser

VerdanturfTown_EventScript_QuestMarkerWifeExclaim::
	applymovement LOCALID_VERDANTURF_MILLER_WIFE, Common_Movement_ExclamationMark
	goto VerdanturfTown_EventScript_QuestMarkerOrganiser

VerdanturfTown_EventScript_QuestMarkerWifeQuestion::
	applymovement LOCALID_VERDANTURF_MILLER_WIFE, Common_Movement_QuestionMark
	goto VerdanturfTown_EventScript_QuestMarkerOrganiser

VerdanturfTown_EventScript_QuestMarkerOrganiser::
	goto_if_eq VAR_VERDANTURF_JUDGE_QUEST, 0, VerdanturfTown_EventScript_QuestMarkerOrganiserExclaim
	goto_if_eq VAR_VERDANTURF_JUDGE_QUEST, 7, VerdanturfTown_EventScript_QuestMarkerOrganiserQuestion
	goto VerdanturfTown_EventScript_QuestMarkerEnd

VerdanturfTown_EventScript_QuestMarkerOrganiserExclaim::
	applymovement LOCALID_VERDANTURF_CONTEST_ORGANISER, Common_Movement_ExclamationMark
	goto VerdanturfTown_EventScript_QuestMarkerEnd

VerdanturfTown_EventScript_QuestMarkerOrganiserQuestion::
	applymovement LOCALID_VERDANTURF_CONTEST_ORGANISER, Common_Movement_QuestionMark
	goto VerdanturfTown_EventScript_QuestMarkerEnd

VerdanturfTown_EventScript_QuestMarkerEnd::
	end

@ Shared no-room line: both quests check bag space at accept,
@ before their cutscene, so this only ever fires on offer.
VerdanturfTown_EventScript_BagFull::
	msgbox VerdanturfTown_Text_BagFull, MSGBOX_DEFAULT
	release
	end

@ =====================================================================
@ QUEST 1 - THE WINDMILL DISPUTE
@ Giver: the miller's wife at (3,9). Her one want: quiet
@ afternoons so her little one can nap. HARRY the baker at
@ (2,8) wants the mill turning (no turning, no flour, no
@ bread). PETE the shepherd at (4,8) wants it still (the
@ sails scare his MAREEP off grazing). Chain: offer and the
@ argument cutscene, then hear both sides out (order-free,
@ each man adds a fact: HARRY, the brake is broken, so the
@ mill cannot stop at all; PETE, the scrap kid RUSTY pockets
@ everything metal down in the south grass), then find RUSTY
@ at (11,15) and battle him for the brake lever, then the
@ verdict cutscene and a 3-way multichoice. The compromise
@ pays best (2 UNCOMMON TOKENS); a one-sided verdict pays
@ 1 UNCOMMON + 2 COMMON. Eclipse: none. May trace: none
@ here (PIP carries it, Q2).
@ =====================================================================
VerdanturfTown_EventScript_MillerWife::
	lock
	faceplayer
	goto_if_eq VAR_VERDANTURF_WINDMILL_QUEST, 5, VerdanturfTown_EventScript_WindmillVerdictCall
	goto_if_eq VAR_VERDANTURF_WINDMILL_QUEST, 4, VerdanturfTown_EventScript_WindmillLeverPointer
	goto_if_eq VAR_VERDANTURF_WINDMILL_QUEST, 6, VerdanturfTown_EventScript_WindmillDoneMornings
	goto_if_eq VAR_VERDANTURF_WINDMILL_QUEST, 7, VerdanturfTown_EventScript_WindmillDoneTurning
	goto_if_eq VAR_VERDANTURF_WINDMILL_QUEST, 8, VerdanturfTown_EventScript_WindmillDoneStill
	goto_if_eq VAR_VERDANTURF_WINDMILL_QUEST, 1, VerdanturfTown_EventScript_WindmillHearReminder
	goto_if_eq VAR_VERDANTURF_WINDMILL_QUEST, 2, VerdanturfTown_EventScript_WindmillHearReminder
	goto_if_eq VAR_VERDANTURF_WINDMILL_QUEST, 3, VerdanturfTown_EventScript_WindmillHearReminder
	msgbox VerdanturfTown_Text_WindmillOffer, MSGBOX_DEFAULT
	closemessage
	msgbox VerdanturfTown_Text_WindmillOfferAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, VerdanturfTown_EventScript_WindmillDecline
	@ Bag space for the biggest possible reward is checked
	@ before the cutscene, so the verdict can never strand.
	checkitemspace ITEM_UNCOMMON_TOKEN, 2
	goto_if_eq VAR_RESULT, FALSE, VerdanturfTown_EventScript_BagFull
	checkitemspace ITEM_COMMON_TOKEN, 2
	goto_if_eq VAR_RESULT, FALSE, VerdanturfTown_EventScript_BagFull
	setvar VAR_VERDANTURF_WINDMILL_QUEST, 1
	@ Cutscene: each neighbour steps into the middle, makes
	@ his case with a "!" bubble, and steps back. The wife
	@ stays put; the player stays locked throughout.
	addobject LOCALID_VERDANTURF_NEIGHBOUR_A
	addobject LOCALID_VERDANTURF_NEIGHBOUR_B
	applymovement LOCALID_VERDANTURF_NEIGHBOUR_A, VerdanturfTown_Movement_NeighbourAStepIn
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_VERDANTURF_NEIGHBOUR_A, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_VERDANTURF_NEIGHBOUR_A, Common_Movement_Delay48
	waitmovement 0
	msgbox VerdanturfTown_Text_NeighbourACutscene, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_VERDANTURF_NEIGHBOUR_A, VerdanturfTown_Movement_NeighbourAStepBack
	waitmovement 0
	applymovement LOCALID_VERDANTURF_NEIGHBOUR_B, VerdanturfTown_Movement_NeighbourBStepIn
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_VERDANTURF_NEIGHBOUR_B, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_VERDANTURF_NEIGHBOUR_B, Common_Movement_Delay48
	waitmovement 0
	msgbox VerdanturfTown_Text_NeighbourBCutscene, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_VERDANTURF_NEIGHBOUR_B, VerdanturfTown_Movement_NeighbourBStepBack
	waitmovement 0
	@ The argument is heard, not settled: the player must now
	@ hear each man out properly (var 1), then find the lever.
	release
	end

VerdanturfTown_EventScript_WindmillDecline::
	msgbox VerdanturfTown_Text_WindmillDecline, MSGBOX_DEFAULT
	release
	end

@ States 1-3: the player has not heard both men out yet.
VerdanturfTown_EventScript_WindmillHearReminder::
	msgbox VerdanturfTown_Text_WindmillHearReminder, MSGBOX_DEFAULT
	release
	end

@ State 4: both sides heard, the brake lever is still missing.
VerdanturfTown_EventScript_WindmillLeverPointer::
	msgbox VerdanturfTown_Text_WindmillLeverPointer, MSGBOX_DEFAULT
	release
	end

@ State 5: the lever is won. Second cutscene: the wife calls
@ both men over, they step in again, and the player gives the
@ verdict. (A B-press out of the verdict choice leaves the
@ var at 5, so re-talking replays this call, not the argument.)
VerdanturfTown_EventScript_WindmillVerdictCall::
	msgbox VerdanturfTown_Text_WindmillVerdictCall, MSGBOX_DEFAULT
	closemessage
	addobject LOCALID_VERDANTURF_NEIGHBOUR_A
	addobject LOCALID_VERDANTURF_NEIGHBOUR_B
	@ Sequential, as in the argument cutscene: each man steps
	@ into the middle, then steps back before the other moves,
	@ so the shared (3,8) tile is never double-occupied.
	applymovement LOCALID_VERDANTURF_NEIGHBOUR_A, VerdanturfTown_Movement_NeighbourAStepIn
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_VERDANTURF_NEIGHBOUR_A, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_VERDANTURF_NEIGHBOUR_A, Common_Movement_Delay48
	waitmovement 0
	applymovement LOCALID_VERDANTURF_NEIGHBOUR_A, VerdanturfTown_Movement_NeighbourAStepBack
	waitmovement 0
	applymovement LOCALID_VERDANTURF_NEIGHBOUR_B, VerdanturfTown_Movement_NeighbourBStepIn
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_VERDANTURF_NEIGHBOUR_B, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_VERDANTURF_NEIGHBOUR_B, Common_Movement_Delay48
	waitmovement 0
	applymovement LOCALID_VERDANTURF_NEIGHBOUR_B, VerdanturfTown_Movement_NeighbourBStepBack
	waitmovement 0
	goto VerdanturfTown_EventScript_WindmillVerdict

VerdanturfTown_EventScript_WindmillDoneMornings::
	msgbox VerdanturfTown_Text_WindmillDoneMornings, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_EventScript_WindmillDoneTurning::
	msgbox VerdanturfTown_Text_WindmillDoneTurning, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_EventScript_WindmillDoneStill::
	msgbox VerdanturfTown_Text_WindmillDoneStill, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_EventScript_WindmillVerdict::
	message VerdanturfTown_Text_VerdictAsk
	waitmessage
	multichoice 17, 6, MULTI_VERDANTURF_VERDICT, FALSE
	switch VAR_RESULT
	case 0, VerdanturfTown_EventScript_VerdictMornings
	case 1, VerdanturfTown_EventScript_VerdictTurning
	case 2, VerdanturfTown_EventScript_VerdictStill
	case MULTI_B_PRESSED, VerdanturfTown_EventScript_VerdictThink
	end

VerdanturfTown_EventScript_VerdictThink::
	msgbox VerdanturfTown_Text_VerdictThink, MSGBOX_DEFAULT
	release
	end

@ Verdict: mornings only. The compromise. Both men grumble,
@ both can live with it, and the wife pays best.
VerdanturfTown_EventScript_VerdictMornings::
	msgbox VerdanturfTown_Text_VerdictMornings, MSGBOX_DEFAULT
	closemessage
	msgbox VerdanturfTown_Text_VerdictMorningsA, MSGBOX_DEFAULT
	closemessage
	msgbox VerdanturfTown_Text_VerdictMorningsB, MSGBOX_DEFAULT
	closemessage
	msgbox VerdanturfTown_Text_WindmillDoneMorningsLong, MSGBOX_DEFAULT
	closemessage
	msgbox VerdanturfTown_Text_WindmillRewardBest, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_UNCOMMON_TOKEN, 2
	setvar VAR_VERDANTURF_WINDMILL_QUEST, 6
	release
	end

@ Verdict: keep it turning. HARRY wins, PETE and the wife lose.
VerdanturfTown_EventScript_VerdictTurning::
	msgbox VerdanturfTown_Text_VerdictTurning, MSGBOX_DEFAULT
	closemessage
	msgbox VerdanturfTown_Text_VerdictTurningA, MSGBOX_DEFAULT
	closemessage
	msgbox VerdanturfTown_Text_VerdictTurningB, MSGBOX_DEFAULT
	closemessage
	msgbox VerdanturfTown_Text_WindmillDoneTurningLong, MSGBOX_DEFAULT
	closemessage
	msgbox VerdanturfTown_Text_WindmillRewardOther, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_UNCOMMON_TOKEN
	giveitem ITEM_COMMON_TOKEN, 2
	setvar VAR_VERDANTURF_WINDMILL_QUEST, 7
	release
	end

@ Verdict: keep it still. PETE and the wife win, HARRY loses.
VerdanturfTown_EventScript_VerdictStill::
	msgbox VerdanturfTown_Text_VerdictStill, MSGBOX_DEFAULT
	closemessage
	msgbox VerdanturfTown_Text_VerdictStillB, MSGBOX_DEFAULT
	closemessage
	msgbox VerdanturfTown_Text_VerdictStillA, MSGBOX_DEFAULT
	closemessage
	msgbox VerdanturfTown_Text_WindmillDoneStillLong, MSGBOX_DEFAULT
	closemessage
	msgbox VerdanturfTown_Text_WindmillRewardOther, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_UNCOMMON_TOKEN
	giveitem ITEM_COMMON_TOKEN, 2
	setvar VAR_VERDANTURF_WINDMILL_QUEST, 8
	release
	end

VerdanturfTown_Movement_NeighbourAStepIn:
	walk_right
	walk_in_place_faster_down
	step_end

VerdanturfTown_Movement_NeighbourAStepBack:
	walk_left
	walk_in_place_faster_right
	step_end

VerdanturfTown_Movement_NeighbourBStepIn:
	walk_left
	walk_in_place_faster_down
	step_end

VerdanturfTown_Movement_NeighbourBStepBack:
	walk_right
	walk_in_place_faster_left
	step_end

@ The neighbours, talked to directly. Hearing them out is the
@ quest's second beat and it is order-free: HARRY's fuller
@ case (the brake is broken, so the mill cannot stop at all)
@ and PETE's (RUSTY pockets scrap down in the south grass)
@ each advance the var toward 4 (both heard). Before the
@ quest they just state their one-line case; after it they
@ live with the verdict.
VerdanturfTown_EventScript_NeighbourA::
	lock
	faceplayer
	goto_if_eq VAR_VERDANTURF_WINDMILL_QUEST, 6, VerdanturfTown_EventScript_NeighbourADoneMornings
	goto_if_eq VAR_VERDANTURF_WINDMILL_QUEST, 7, VerdanturfTown_EventScript_NeighbourADoneTurning
	goto_if_eq VAR_VERDANTURF_WINDMILL_QUEST, 8, VerdanturfTown_EventScript_NeighbourADoneStill
	goto_if_eq VAR_VERDANTURF_WINDMILL_QUEST, 2, VerdanturfTown_EventScript_NeighbourAHeard
	goto_if_eq VAR_VERDANTURF_WINDMILL_QUEST, 4, VerdanturfTown_EventScript_NeighbourAHeard
	goto_if_eq VAR_VERDANTURF_WINDMILL_QUEST, 5, VerdanturfTown_EventScript_NeighbourAHeard
	goto_if_eq VAR_VERDANTURF_WINDMILL_QUEST, 3, VerdanturfTown_EventScript_NeighbourAHeardPete
	goto_if_eq VAR_VERDANTURF_WINDMILL_QUEST, 1, VerdanturfTown_EventScript_NeighbourAHeardNone
	msgbox VerdanturfTown_Text_NeighbourATalk, MSGBOX_DEFAULT
	release
	end

@ HARRY heard (var 1 -> 2, var 3 -> 4): his fuller case.
VerdanturfTown_EventScript_NeighbourAHeardNone::
	msgbox VerdanturfTown_Text_NeighbourACase, MSGBOX_DEFAULT
	closemessage
	setvar VAR_VERDANTURF_WINDMILL_QUEST, 2
	release
	end

VerdanturfTown_EventScript_NeighbourAHeardPete::
	msgbox VerdanturfTown_Text_NeighbourACase, MSGBOX_DEFAULT
	closemessage
	setvar VAR_VERDANTURF_WINDMILL_QUEST, 4
	release
	end

VerdanturfTown_EventScript_NeighbourAHeard::
	msgbox VerdanturfTown_Text_NeighbourAHeard, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_EventScript_NeighbourADoneMornings::
	msgbox VerdanturfTown_Text_NeighbourADoneMornings, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_EventScript_NeighbourADoneTurning::
	msgbox VerdanturfTown_Text_NeighbourADoneTurning, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_EventScript_NeighbourADoneStill::
	msgbox VerdanturfTown_Text_NeighbourADoneStill, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_EventScript_NeighbourB::
	lock
	faceplayer
	goto_if_eq VAR_VERDANTURF_WINDMILL_QUEST, 6, VerdanturfTown_EventScript_NeighbourBDoneMornings
	goto_if_eq VAR_VERDANTURF_WINDMILL_QUEST, 7, VerdanturfTown_EventScript_NeighbourBDoneTurning
	goto_if_eq VAR_VERDANTURF_WINDMILL_QUEST, 8, VerdanturfTown_EventScript_NeighbourBDoneStill
	goto_if_eq VAR_VERDANTURF_WINDMILL_QUEST, 3, VerdanturfTown_EventScript_NeighbourBHeard
	goto_if_eq VAR_VERDANTURF_WINDMILL_QUEST, 4, VerdanturfTown_EventScript_NeighbourBHeard
	goto_if_eq VAR_VERDANTURF_WINDMILL_QUEST, 5, VerdanturfTown_EventScript_NeighbourBHeard
	goto_if_eq VAR_VERDANTURF_WINDMILL_QUEST, 2, VerdanturfTown_EventScript_NeighbourBHeardHarry
	goto_if_eq VAR_VERDANTURF_WINDMILL_QUEST, 1, VerdanturfTown_EventScript_NeighbourBHeardNone
	msgbox VerdanturfTown_Text_NeighbourBTalk, MSGBOX_DEFAULT
	release
	end

@ PETE heard (var 1 -> 3, var 2 -> 4): his fuller case.
VerdanturfTown_EventScript_NeighbourBHeardNone::
	msgbox VerdanturfTown_Text_NeighbourBCase, MSGBOX_DEFAULT
	closemessage
	setvar VAR_VERDANTURF_WINDMILL_QUEST, 3
	release
	end

VerdanturfTown_EventScript_NeighbourBHeardHarry::
	msgbox VerdanturfTown_Text_NeighbourBCase, MSGBOX_DEFAULT
	closemessage
	setvar VAR_VERDANTURF_WINDMILL_QUEST, 4
	release
	end

VerdanturfTown_EventScript_NeighbourBHeard::
	msgbox VerdanturfTown_Text_NeighbourBHeard, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_EventScript_NeighbourBDoneMornings::
	msgbox VerdanturfTown_Text_NeighbourBDoneMornings, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_EventScript_NeighbourBDoneTurning::
	msgbox VerdanturfTown_Text_NeighbourBDoneTurning, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_EventScript_NeighbourBDoneStill::
	msgbox VerdanturfTown_Text_NeighbourBDoneStill, MSGBOX_DEFAULT
	release
	end

@ ---------------------------------------------------------------------
@ RUSTY, the scrap kid in the south grass at (11,15). He found
@ the mill's brake lever and pockets everything metal. Before
@ the lever hunt opens (var < 4) he just brags about scrap.
@ At var 4 he challenges the player: a talk-initiated battle
@ (trainerbattle_single, vanilla pattern). The script after
@ the battle only runs on a win; a loss whites out as normal
@ and the var stays 4, so the player can heal and retry.
@ At var 5+ he knows the lever is gone.
@ ---------------------------------------------------------------------
VerdanturfTown_EventScript_Rusty::
	lock
	faceplayer
	goto_if_eq VAR_VERDANTURF_WINDMILL_QUEST, 5, VerdanturfTown_EventScript_RustyLeverWon
	goto_if_eq VAR_VERDANTURF_WINDMILL_QUEST, 6, VerdanturfTown_EventScript_RustyMillFixed
	goto_if_eq VAR_VERDANTURF_WINDMILL_QUEST, 7, VerdanturfTown_EventScript_RustyMillFixed
	goto_if_eq VAR_VERDANTURF_WINDMILL_QUEST, 8, VerdanturfTown_EventScript_RustyMillFixed
	goto_if_eq VAR_VERDANTURF_WINDMILL_QUEST, 4, VerdanturfTown_EventScript_RustyChallenge
	msgbox VerdanturfTown_Text_RustyScrap, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_EventScript_RustyChallenge::
	msgbox VerdanturfTown_Text_RustyChallenge, MSGBOX_DEFAULT
	closemessage
	msgbox VerdanturfTown_Text_RustyChallengeAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, VerdanturfTown_EventScript_RustyDecline
	trainerbattle_single TRAINER_VERDANTURF_RUSTY, VerdanturfTown_Text_RustyIntro, VerdanturfTown_Text_RustyDefeat
	msgbox VerdanturfTown_Text_RustyLever, MSGBOX_DEFAULT
	closemessage
	setvar VAR_VERDANTURF_WINDMILL_QUEST, 5
	release
	end

VerdanturfTown_EventScript_RustyDecline::
	msgbox VerdanturfTown_Text_RustyDecline, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_EventScript_RustyLeverWon::
	msgbox VerdanturfTown_Text_RustyLeverWon, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_EventScript_RustyMillFixed::
	msgbox VerdanturfTown_Text_RustyMillFixed, MSGBOX_DEFAULT
	release
	end

@ =====================================================================
@ QUEST 2 - THE CONTEST JUDGE
@ Giver: the Contest Hall organiser at (8,10), running a small
@ travelling showcase on the plaza (see the header note: this
@ Emerald base has no Contest Hall in Verdanturf). Her one want:
@ a stand-in judge, because hers fell ill. Chain: meet all
@ three entrants in order (BART, then ROSA, then PIP), come
@ back, watch the presentations, then judge them properly by
@ battling each one in a single show round (three chained
@ trainer battles, Dewford gauntlet pattern, no breaks), and
@ only then pick the winner. The mechanic is type matchups,
@ not volume: BART shouts loudest for his SLUGMA (Fire),
@ ROSA is sure her GEODUDE (Rock) beats all, and quiet PIP's
@ MARILL (Water) is the right pick, since Water beats Fire
@ and Rock. The right pick pays 2 UNCOMMON TOKENS with
@ applause; a wrong pick still ends the show (the call is
@ final) and pays 2 COMMON TOKENS while the crowd argues.
@ Eclipse: none, except a light echo in the organiser's
@ done lines (a kid in a hurry bought every ribbon and paid
@ in tokens, the same buyer motif as Dewford). May trace:
@ PIP, talked to before the quest or at his meet, saw the
@ rival pass through yesterday, watching, and saying eggs
@ are getting rarer. Gender-branched (May / Brendan) on
@ checkplayergender, Oldale gossip pattern.
@ =====================================================================
VerdanturfTown_EventScript_ContestOrganiser::
	lock
	faceplayer
	goto_if_eq VAR_VERDANTURF_JUDGE_QUEST, 7, VerdanturfTown_EventScript_JudgePending
	goto_if_eq VAR_VERDANTURF_JUDGE_QUEST, 8, VerdanturfTown_EventScript_JudgeDoneRight
	goto_if_eq VAR_VERDANTURF_JUDGE_QUEST, 9, VerdanturfTown_EventScript_JudgeDoneWrong
	goto_if_eq VAR_VERDANTURF_JUDGE_QUEST, 5, VerdanturfTown_EventScript_JudgeStreakBroken
	goto_if_eq VAR_VERDANTURF_JUDGE_QUEST, 6, VerdanturfTown_EventScript_JudgeStreakBroken
	goto_if_eq VAR_VERDANTURF_JUDGE_QUEST, 4, VerdanturfTown_EventScript_JudgeReady
	goto_if_eq VAR_VERDANTURF_JUDGE_QUEST, 1, VerdanturfTown_EventScript_JudgeMeetReminder
	goto_if_eq VAR_VERDANTURF_JUDGE_QUEST, 2, VerdanturfTown_EventScript_JudgeMeetReminder
	goto_if_eq VAR_VERDANTURF_JUDGE_QUEST, 3, VerdanturfTown_EventScript_JudgeMeetReminder
	msgbox VerdanturfTown_Text_JudgeOffer, MSGBOX_DEFAULT
	closemessage
	msgbox VerdanturfTown_Text_JudgeOfferAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, VerdanturfTown_EventScript_JudgeDecline
	setvar VAR_VERDANTURF_JUDGE_QUEST, 1
	msgbox VerdanturfTown_Text_JudgeMeetFirst, MSGBOX_DEFAULT
	closemessage
	release
	end

VerdanturfTown_EventScript_JudgeDecline::
	msgbox VerdanturfTown_Text_JudgeDecline, MSGBOX_DEFAULT
	release
	end

@ States 1-3: the player has not met all three entrants yet.
VerdanturfTown_EventScript_JudgeMeetReminder::
	msgbox VerdanturfTown_Text_JudgeMeetReminder, MSGBOX_DEFAULT
	release
	end

@ State 4: all three met. The show can start.
VerdanturfTown_EventScript_JudgeReady::
	msgbox VerdanturfTown_Text_JudgeReadyAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, VerdanturfTown_EventScript_JudgeNotReady
	goto VerdanturfTown_EventScript_JudgeBattles

VerdanturfTown_EventScript_JudgeNotReady::
	msgbox VerdanturfTown_Text_JudgeNotReady, MSGBOX_DEFAULT
	release
	end

@ States 5-6: the show round broke (a loss whites out and the
@ var stays). Reset to 4 and re-offer, Dewford gauntlet pattern.
@ The meets stay done; only the battles restart.
VerdanturfTown_EventScript_JudgeStreakBroken::
	msgbox VerdanturfTown_Text_JudgeStreakBroken, MSGBOX_DEFAULT
	closemessage
	setvar VAR_VERDANTURF_JUDGE_QUEST, 4
	goto VerdanturfTown_EventScript_JudgeReady

@ The show round: presentations first, then the three practice
@ battles chained with no breaks, then the pick. Trainer flags
@ are cleared on entry so a retry re-fights all three. Each
@ battle uses setvar VAR_LAST_TALKED + trainerbattle_object,
@ the cutscene-battle rule. A loss whites out mid-chain and
@ the var stays 5/6, so re-talking to the organiser resets
@ the streak (see JudgeStreakBroken above).
VerdanturfTown_EventScript_JudgeBattles::
	cleartrainerflag TRAINER_VERDANTURF_BART
	cleartrainerflag TRAINER_VERDANTURF_ROSA
	cleartrainerflag TRAINER_VERDANTURF_PIP
	@ Cutscene: the organiser turns to each contestant in
	@ turn; each one presents with a "!" bubble. No one
	@ walks anywhere: the plaza row is the stage.
	addobject LOCALID_VERDANTURF_CONTESTANT_A
	addobject LOCALID_VERDANTURF_CONTESTANT_B
	addobject LOCALID_VERDANTURF_CONTESTANT_C
	applymovement LOCALID_VERDANTURF_CONTEST_ORGANISER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_VERDANTURF_CONTESTANT_A, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_VERDANTURF_CONTESTANT_A, Common_Movement_Delay48
	waitmovement 0
	msgbox VerdanturfTown_Text_ContestantAPresent, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_VERDANTURF_CONTEST_ORGANISER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_VERDANTURF_CONTESTANT_B, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_VERDANTURF_CONTESTANT_B, Common_Movement_Delay48
	waitmovement 0
	msgbox VerdanturfTown_Text_ContestantBPresent, MSGBOX_DEFAULT
	closemessage
	playse SE_PIN
	applymovement LOCALID_VERDANTURF_CONTESTANT_C, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_VERDANTURF_CONTESTANT_C, Common_Movement_Delay48
	waitmovement 0
	msgbox VerdanturfTown_Text_ContestantCPresent, MSGBOX_DEFAULT
	closemessage
	msgbox VerdanturfTown_Text_JudgeOneRound, MSGBOX_DEFAULT
	closemessage
	@ Battle 1: BART and SLUGMA.
	setvar VAR_LAST_TALKED, LOCALID_VERDANTURF_CONTESTANT_A
	trainerbattle_object LOCALID_VERDANTURF_CONTESTANT_A, TRAINER_VERDANTURF_BART, VerdanturfTown_Text_ContestantABattleIntro, VerdanturfTown_Text_ContestantABattleDefeat
	setvar VAR_VERDANTURF_JUDGE_QUEST, 5
	@ Battle 2: ROSA and GEODUDE.
	setvar VAR_LAST_TALKED, LOCALID_VERDANTURF_CONTESTANT_B
	trainerbattle_object LOCALID_VERDANTURF_CONTESTANT_B, TRAINER_VERDANTURF_ROSA, VerdanturfTown_Text_ContestantBBattleIntro, VerdanturfTown_Text_ContestantBBattleDefeat
	setvar VAR_VERDANTURF_JUDGE_QUEST, 6
	@ Battle 3: PIP and MARILL.
	setvar VAR_LAST_TALKED, LOCALID_VERDANTURF_CONTESTANT_C
	trainerbattle_object LOCALID_VERDANTURF_CONTESTANT_C, TRAINER_VERDANTURF_PIP, VerdanturfTown_Text_ContestantCBattleIntro, VerdanturfTown_Text_ContestantCBattleDefeat
	setvar VAR_VERDANTURF_JUDGE_QUEST, 7
	msgbox VerdanturfTown_Text_JudgeAllBattled, MSGBOX_DEFAULT
	closemessage
	goto VerdanturfTown_EventScript_JudgePick

@ State 7: all three bouts won, the pick is pending. A B-press
@ out of the winner choice leaves the var at 7, so re-talking
@ comes straight back here with no cutscene or battle replay.
VerdanturfTown_EventScript_JudgePending::
	msgbox VerdanturfTown_Text_JudgePending, MSGBOX_DEFAULT
	closemessage
	goto VerdanturfTown_EventScript_JudgePick

VerdanturfTown_EventScript_JudgeDoneRight::
	msgbox VerdanturfTown_Text_JudgeDoneRight, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_EventScript_JudgeDoneWrong::
	msgbox VerdanturfTown_Text_JudgeDoneWrong, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_EventScript_JudgePick::
	message VerdanturfTown_Text_JudgePickAsk
	waitmessage
	multichoice 17, 6, MULTI_VERDANTURF_WINNER, FALSE
	switch VAR_RESULT
	case 0, VerdanturfTown_EventScript_JudgePickBart
	case 1, VerdanturfTown_EventScript_JudgePickRosa
	case 2, VerdanturfTown_EventScript_JudgePickPip
	case MULTI_B_PRESSED, VerdanturfTown_EventScript_JudgePickThink
	end

VerdanturfTown_EventScript_JudgePickThink::
	msgbox VerdanturfTown_Text_JudgePickThink, MSGBOX_DEFAULT
	release
	end

@ Wrong pick: BART and SLUGMA. Fire loses to Water, but the
@ call is final and the show goes on. Bag space is checked
@ before any outcome dialogue, so a full bag keeps the pick
@ pending (var stays 7).
VerdanturfTown_EventScript_JudgePickBart::
	checkitemspace ITEM_COMMON_TOKEN, 2
	goto_if_eq VAR_RESULT, FALSE, VerdanturfTown_EventScript_BagFull
	msgbox VerdanturfTown_Text_JudgeWrong, MSGBOX_DEFAULT
	closemessage
	msgbox VerdanturfTown_Text_ContestantAWrongWin, MSGBOX_DEFAULT
	closemessage
	msgbox VerdanturfTown_Text_ContestantCWrongLose, MSGBOX_DEFAULT
	closemessage
	msgbox VerdanturfTown_Text_JudgeRewardWrong, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_COMMON_TOKEN, 2
	setvar VAR_VERDANTURF_JUDGE_QUEST, 9
	release
	end

@ Wrong pick: ROSA and GEODUDE. Rock loses to Water, but the
@ call is final and the show goes on.
VerdanturfTown_EventScript_JudgePickRosa::
	checkitemspace ITEM_COMMON_TOKEN, 2
	goto_if_eq VAR_RESULT, FALSE, VerdanturfTown_EventScript_BagFull
	msgbox VerdanturfTown_Text_JudgeWrong, MSGBOX_DEFAULT
	closemessage
	msgbox VerdanturfTown_Text_ContestantBWrongWin, MSGBOX_DEFAULT
	closemessage
	msgbox VerdanturfTown_Text_ContestantCWrongLose, MSGBOX_DEFAULT
	closemessage
	msgbox VerdanturfTown_Text_JudgeRewardWrong, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_COMMON_TOKEN, 2
	setvar VAR_VERDANTURF_JUDGE_QUEST, 9
	release
	end

@ Right pick: PIP and MARILL. Water beats Fire and Rock.
VerdanturfTown_EventScript_JudgePickPip::
	checkitemspace ITEM_UNCOMMON_TOKEN, 2
	goto_if_eq VAR_RESULT, FALSE, VerdanturfTown_EventScript_BagFull
	msgbox VerdanturfTown_Text_JudgeRight, MSGBOX_DEFAULT
	closemessage
	playse SE_APPLAUSE
	delay 30
	msgbox VerdanturfTown_Text_ContestantCRightWin, MSGBOX_DEFAULT
	closemessage
	msgbox VerdanturfTown_Text_ContestantAWrongLose, MSGBOX_DEFAULT
	closemessage
	msgbox VerdanturfTown_Text_JudgeRewardRight, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_UNCOMMON_TOKEN, 2
	setvar VAR_VERDANTURF_JUDGE_QUEST, 8
	release
	end

@ The contestants, talked to directly. The meet chain runs in
@ order (BART, then ROSA, then PIP): talking to one out of
@ order just points at the next. After the meets they wait
@ for the show (var 4); after their bout in the chained
@ round they know they lost (var 5/6/7 by chain order); after
@ the pick they live with the result (var 8/9).
VerdanturfTown_EventScript_ContestantA::
	lock
	faceplayer
	goto_if_eq VAR_VERDANTURF_JUDGE_QUEST, 8, VerdanturfTown_EventScript_ContestantADoneRight
	goto_if_eq VAR_VERDANTURF_JUDGE_QUEST, 9, VerdanturfTown_EventScript_ContestantADoneWrong
	goto_if_eq VAR_VERDANTURF_JUDGE_QUEST, 5, VerdanturfTown_EventScript_ContestantABeaten
	goto_if_eq VAR_VERDANTURF_JUDGE_QUEST, 6, VerdanturfTown_EventScript_ContestantABeaten
	goto_if_eq VAR_VERDANTURF_JUDGE_QUEST, 7, VerdanturfTown_EventScript_ContestantABeaten
	goto_if_eq VAR_VERDANTURF_JUDGE_QUEST, 4, VerdanturfTown_EventScript_ContestantAReady
	goto_if_eq VAR_VERDANTURF_JUDGE_QUEST, 2, VerdanturfTown_EventScript_ContestantAWait
	goto_if_eq VAR_VERDANTURF_JUDGE_QUEST, 3, VerdanturfTown_EventScript_ContestantAWait
	goto_if_eq VAR_VERDANTURF_JUDGE_QUEST, 1, VerdanturfTown_EventScript_ContestantAMeet
	msgbox VerdanturfTown_Text_ContestantAPre, MSGBOX_DEFAULT
	release
	end

@ BART met (var 1 -> 2): his boast, then the chain moves on.
VerdanturfTown_EventScript_ContestantAMeet::
	msgbox VerdanturfTown_Text_ContestantAPre, MSGBOX_DEFAULT
	closemessage
	setvar VAR_VERDANTURF_JUDGE_QUEST, 2
	release
	end

VerdanturfTown_EventScript_ContestantAWait::
	msgbox VerdanturfTown_Text_ContestantAWait, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_EventScript_ContestantAReady::
	msgbox VerdanturfTown_Text_ContestantAReady, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_EventScript_ContestantABeaten::
	msgbox VerdanturfTown_Text_ContestantABeaten, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_EventScript_ContestantADoneRight::
	msgbox VerdanturfTown_Text_ContestantAWrongLose, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_EventScript_ContestantADoneWrong::
	msgbox VerdanturfTown_Text_ContestantAWrongWin, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_EventScript_ContestantB::
	lock
	faceplayer
	goto_if_eq VAR_VERDANTURF_JUDGE_QUEST, 8, VerdanturfTown_EventScript_ContestantBDoneRight
	goto_if_eq VAR_VERDANTURF_JUDGE_QUEST, 9, VerdanturfTown_EventScript_ContestantBDoneWrong
	goto_if_eq VAR_VERDANTURF_JUDGE_QUEST, 6, VerdanturfTown_EventScript_ContestantBBeaten
	goto_if_eq VAR_VERDANTURF_JUDGE_QUEST, 7, VerdanturfTown_EventScript_ContestantBBeaten
	goto_if_eq VAR_VERDANTURF_JUDGE_QUEST, 4, VerdanturfTown_EventScript_ContestantBReady
	goto_if_eq VAR_VERDANTURF_JUDGE_QUEST, 5, VerdanturfTown_EventScript_ContestantBReady
	goto_if_eq VAR_VERDANTURF_JUDGE_QUEST, 3, VerdanturfTown_EventScript_ContestantBWait
	goto_if_eq VAR_VERDANTURF_JUDGE_QUEST, 1, VerdanturfTown_EventScript_ContestantBPointer
	goto_if_eq VAR_VERDANTURF_JUDGE_QUEST, 2, VerdanturfTown_EventScript_ContestantBMeet
	msgbox VerdanturfTown_Text_ContestantBPre, MSGBOX_DEFAULT
	release
	end

@ ROSA met (var 2 -> 3): her boast, then the chain moves on.
VerdanturfTown_EventScript_ContestantBMeet::
	msgbox VerdanturfTown_Text_ContestantBPre, MSGBOX_DEFAULT
	closemessage
	setvar VAR_VERDANTURF_JUDGE_QUEST, 3
	release
	end

VerdanturfTown_EventScript_ContestantBPointer::
	msgbox VerdanturfTown_Text_ContestantBPointer, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_EventScript_ContestantBWait::
	msgbox VerdanturfTown_Text_ContestantBWait, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_EventScript_ContestantBReady::
	msgbox VerdanturfTown_Text_ContestantBReady, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_EventScript_ContestantBBeaten::
	msgbox VerdanturfTown_Text_ContestantBBeaten, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_EventScript_ContestantBDoneRight::
	msgbox VerdanturfTown_Text_ContestantBRightLose, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_EventScript_ContestantBDoneWrong::
	msgbox VerdanturfTown_Text_ContestantBWrongWin, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_EventScript_ContestantC::
	lock
	faceplayer
	goto_if_eq VAR_VERDANTURF_JUDGE_QUEST, 8, VerdanturfTown_EventScript_ContestantCDoneRight
	goto_if_eq VAR_VERDANTURF_JUDGE_QUEST, 9, VerdanturfTown_EventScript_ContestantCDoneWrong
	goto_if_eq VAR_VERDANTURF_JUDGE_QUEST, 7, VerdanturfTown_EventScript_ContestantCBeaten
	goto_if_eq VAR_VERDANTURF_JUDGE_QUEST, 4, VerdanturfTown_EventScript_ContestantCReady
	goto_if_eq VAR_VERDANTURF_JUDGE_QUEST, 5, VerdanturfTown_EventScript_ContestantCWait
	goto_if_eq VAR_VERDANTURF_JUDGE_QUEST, 6, VerdanturfTown_EventScript_ContestantCWait
	goto_if_eq VAR_VERDANTURF_JUDGE_QUEST, 1, VerdanturfTown_EventScript_ContestantCPointer
	goto_if_eq VAR_VERDANTURF_JUDGE_QUEST, 2, VerdanturfTown_EventScript_ContestantCPointer
	goto_if_eq VAR_VERDANTURF_JUDGE_QUEST, 3, VerdanturfTown_EventScript_ContestantCMeet
	goto VerdanturfTown_EventScript_ContestantCTrace

@ PIP met (var 3 -> 4): the rival trace, then the chain ends.
VerdanturfTown_EventScript_ContestantCMeet::
	checkplayergender
	call_if_eq VAR_RESULT, MALE, VerdanturfTown_EventScript_ContestantCMay
	call_if_eq VAR_RESULT, FEMALE, VerdanturfTown_EventScript_ContestantCBrendan
	setvar VAR_VERDANTURF_JUDGE_QUEST, 4
	release
	end

@ Before the quest (var 0): the same trace, no advance.
VerdanturfTown_EventScript_ContestantCTrace::
	checkplayergender
	call_if_eq VAR_RESULT, MALE, VerdanturfTown_EventScript_ContestantCMay
	call_if_eq VAR_RESULT, FEMALE, VerdanturfTown_EventScript_ContestantCBrendan
	release
	end

VerdanturfTown_EventScript_ContestantCPointer::
	msgbox VerdanturfTown_Text_ContestantCPointer, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_EventScript_ContestantCWait::
	msgbox VerdanturfTown_Text_ContestantCWait, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_EventScript_ContestantCReady::
	msgbox VerdanturfTown_Text_ContestantCReady, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_EventScript_ContestantCBeaten::
	msgbox VerdanturfTown_Text_ContestantCBeaten, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_EventScript_ContestantCMay::
	msgbox VerdanturfTown_Text_ContestantCMay, MSGBOX_DEFAULT
	return

VerdanturfTown_EventScript_ContestantCBrendan::
	msgbox VerdanturfTown_Text_ContestantCBrendan, MSGBOX_DEFAULT
	return

VerdanturfTown_EventScript_ContestantCDoneRight::
	msgbox VerdanturfTown_Text_ContestantCRightWin, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_EventScript_ContestantCDoneWrong::
	msgbox VerdanturfTown_Text_ContestantCWrongLose, MSGBOX_DEFAULT
	release
	end

@ ---------------------------------------------------------------------
@ Quest texts. Every box is 1 idea, 1-2 sentences, at most 2 lines
@ per page (\p after every 2 lines), no em dashes, lines at most
@ 34 characters. Checked by script after writing (see report).
@ ---------------------------------------------------------------------
VerdanturfTown_Text_BagFull:
	.string "Your bag is full. Come back\n"
	.string "when you can carry tokens.$"

@ --- Q1: The Windmill Dispute ---
VerdanturfTown_Text_WindmillOffer:
	.string "That mill never stops.\n"
	.string "My little one can't nap\p"
	.string "The baker wants it turning.\n"
	.string "The shepherd wants it still.$"

VerdanturfTown_Text_WindmillOfferAsk:
	.string "Settle it for us, please.\n"
	.string "I'll pay you in tokens.$"

VerdanturfTown_Text_WindmillDecline:
	.string "I see. Then the mill\n"
	.string "creaks on without us.$"

VerdanturfTown_Text_WindmillHearReminder:
	.string "Hear them both out first.\n"
	.string "Then come back to me.$"

VerdanturfTown_Text_WindmillLeverPointer:
	.string "The brake lever, then.\n"
	.string "RUSTY has it, down south.$"

VerdanturfTown_Text_WindmillVerdictCall:
	.string "HARRY! PETE! Come here!\n"
	.string "We have a verdict at last.$"

VerdanturfTown_Text_NeighbourATalk:
	.string "HARRY: No turning, no flour.\n"
	.string "No flour, no bread, see?$"

VerdanturfTown_Text_NeighbourACase:
	.string "HARRY: The brake's broken.\n"
	.string "That mill can't stop at all!\p"
	.string "HARRY: Find the brake lever.\n"
	.string "No lever, no verdict.$"

VerdanturfTown_Text_NeighbourAHeard:
	.string "HARRY: You heard me. Go hear\n"
	.string "PETE, then. He's over there.$"

VerdanturfTown_Text_NeighbourACutscene:
	.string "HARRY: I need that mill\n"
	.string "turning, morning to night!$"

VerdanturfTown_Text_NeighbourBTalk:
	.string "PETE: The sails scare my\n"
	.string "MAREEP. They won't graze.$"

VerdanturfTown_Text_NeighbourBCase:
	.string "PETE: My MAREEP won't graze\n"
	.string "near those turning sails.\p"
	.string "PETE: Ask RUSTY, down in the\n"
	.string "south grass. He pockets scrap.$"

VerdanturfTown_Text_NeighbourBHeard:
	.string "PETE: You heard me. Go hear\n"
	.string "HARRY, then. He's the baker.$"

VerdanturfTown_Text_RustyScrap:
	.string "RUSTY: Scrap's mine. Finders\n"
	.string "keepers, that's the rule.$"

VerdanturfTown_Text_RustyChallenge:
	.string "RUSTY: The brake lever? Yeah,\n"
	.string "I found it. Want it? Battle me!$"

VerdanturfTown_Text_RustyChallengeAsk:
	.string "One battle, winner takes\n"
	.string "the lever. Deal?$"

VerdanturfTown_Text_RustyIntro:
	.string "RUSTY: My WHISMUR's loud!\n"
	.string "Louder than your lot!$"

VerdanturfTown_Text_RustyDefeat:
	.string "RUSTY: Fine, fine! Take the\n"
	.string "lever. It's just scrap.$"

VerdanturfTown_Text_RustyLever:
	.string "RUSTY: Here. The brake lever.\n"
	.string "Don't tell anyone I had it.$"

VerdanturfTown_Text_RustyDecline:
	.string "RUSTY: Then the lever stays\n"
	.string "mine. Finders keepers.$"

VerdanturfTown_Text_RustyLeverWon:
	.string "RUSTY: You beat me fair.\n"
	.string "The lever's yours, remember?$"

VerdanturfTown_Text_RustyMillFixed:
	.string "RUSTY: The mill's fixed now.\n"
	.string "No more scrap from that thing.$"

VerdanturfTown_Text_NeighbourBCutscene:
	.string "PETE: Still it! My MAREEP\n"
	.string "won't graze for the noise!$"

VerdanturfTown_Text_VerdictAsk:
	.string "The mill turns or rests.\n"
	.string "What is your verdict?$"

VerdanturfTown_Text_VerdictThink:
	.string "Take your time. The mill\n"
	.string "isn't going anywhere.$"

VerdanturfTown_Text_VerdictMornings:
	.string "Mornings only, then.\n"
	.string "The mill rests after noon.$"

VerdanturfTown_Text_VerdictMorningsA:
	.string "HARRY: Mornings, then.\n"
	.string "Flour before noon. Hmph.$"

VerdanturfTown_Text_VerdictMorningsB:
	.string "PETE: Afternoons quiet.\n"
	.string "My MAREEP can cope with that.$"

VerdanturfTown_Text_WindmillDoneMorningsLong:
	.string "Mornings for flour, quiet\n"
	.string "afternoons for naps. Thank you!$"

VerdanturfTown_Text_WindmillDoneMornings:
	.string "Mornings for flour, quiet\n"
	.string "afternoons. It works, mostly.$"

VerdanturfTown_Text_VerdictTurning:
	.string "The mill keeps turning.\n"
	.string "Flour comes first, then.$"

VerdanturfTown_Text_VerdictTurningA:
	.string "HARRY: Ha! Bread for all!\n"
	.string "The mill turns, the town eats!$"

VerdanturfTown_Text_VerdictTurningB:
	.string "PETE: My MAREEP, then.\n"
	.string "They'll just have to cope.$"

VerdanturfTown_Text_WindmillDoneTurningLong:
	.string "All day, then. I'll stuff\n"
	.string "cotton in my ears. Hmph.$"

VerdanturfTown_Text_WindmillDoneTurning:
	.string "The mill turns all day.\n"
	.string "My ears may never forgive you.$"

VerdanturfTown_Text_VerdictStill:
	.string "The mill rests. Quiet\n"
	.string "at last for the town.$"

VerdanturfTown_Text_VerdictStillB:
	.string "PETE: Quiet at last. My\n"
	.string "MAREEP can graze in peace.$"

VerdanturfTown_Text_VerdictStillA:
	.string "HARRY: No flour, no bread.\n"
	.string "The town will miss my loaves.$"

VerdanturfTown_Text_WindmillDoneStillLong:
	.string "Quiet at last. My little\n"
	.string "one can finally nap. Thank you!$"

VerdanturfTown_Text_WindmillDoneStill:
	.string "Quiet at last. The baby\n"
	.string "naps. The baker pouts.$"

VerdanturfTown_Text_WindmillRewardBest:
	.string "Here. Two UNCOMMON TOKENS,\n"
	.string "for a fair verdict.$"

VerdanturfTown_Text_WindmillRewardOther:
	.string "Here. Tokens for your\n"
	.string "trouble, such as it is.$"

VerdanturfTown_Text_NeighbourADoneMornings:
	.string "HARRY: Flour before noon.\n"
	.string "It'll have to do.$"

VerdanturfTown_Text_NeighbourADoneTurning:
	.string "HARRY: The mill turns!\n"
	.string "Bread for the whole town!$"

VerdanturfTown_Text_NeighbourADoneStill:
	.string "HARRY: No flour. No bread.\n"
	.string "I hope you're happy.$"

VerdanturfTown_Text_NeighbourBDoneMornings:
	.string "PETE: Quiet afternoons.\n"
	.string "My MAREEP approve.$"

VerdanturfTown_Text_NeighbourBDoneTurning:
	.string "PETE: All that creaking.\n"
	.string "My MAREEP hate you now.$"

VerdanturfTown_Text_NeighbourBDoneStill:
	.string "PETE: Quiet at last. My\n"
	.string "MAREEP graze in peace.$"

@ --- Q2: The Contest Judge ---
VerdanturfTown_Text_JudgeOffer:
	.string "Our judge fell ill. The\n"
	.string "show starts without one!\p"
	.string "Three trainers, three\n"
	.string "POKéMON, one winner. You pick.$"

VerdanturfTown_Text_JudgeOfferAsk:
	.string "Judge on type matchups,\n"
	.string "not on who shouts loudest.\p"
	.string "Will you judge the\n"
	.string "contest for us?$"

VerdanturfTown_Text_JudgeDecline:
	.string "Pity. The crowd will just\n"
	.string "have to shout, then.$"

VerdanturfTown_Text_JudgeMeetFirst:
	.string "Go meet them. BART first.\n"
	.string "He's the loud one. Then come back.$"

VerdanturfTown_Text_JudgeMeetReminder:
	.string "Meet them all first.\n"
	.string "BART, ROSA, then PIP.$"

VerdanturfTown_Text_JudgeReadyAsk:
	.string "The entrants are ready.\n"
	.string "Shall we start the show?$"

VerdanturfTown_Text_JudgeNotReady:
	.string "Take your time. The crowd\n"
	.string "can wait. A little.$"

VerdanturfTown_Text_JudgeOneRound:
	.string "One round, three bouts,\n"
	.string "no breaks. That's the show.$"

VerdanturfTown_Text_JudgeStreakBroken:
	.string "The round's broken. Back to\n"
	.string "the start, when you're ready.$"

VerdanturfTown_Text_JudgeAllBattled:
	.string "Three bouts done. Now:\n"
	.string "who takes the ribbon?$"

VerdanturfTown_Text_ContestantABattleIntro:
	.string "BART: Watch my SLUGMA burn!\n"
	.string "Come on, show me something!$"

VerdanturfTown_Text_ContestantABattleDefeat:
	.string "BART: Burned out? My SLUGMA\n"
	.string "never burns out! ... Fine.$"

VerdanturfTown_Text_ContestantBBattleIntro:
	.string "ROSA: My GEODUDE is rock\n"
	.string "solid. Try and break it.$"

VerdanturfTown_Text_ContestantBBattleDefeat:
	.string "ROSA: Rock can break? Nobody\n"
	.string "told me that. Hmph.$"

VerdanturfTown_Text_ContestantCBattleIntro:
	.string "PIP: Um. Go, MARILL. Do\n"
	.string "your best. Please.$"

VerdanturfTown_Text_ContestantCBattleDefeat:
	.string "PIP: Wow. You're strong.\n"
	.string "My MARILL tried, though.$"

VerdanturfTown_Text_ContestantAWait:
	.string "BART: You met me. Go see\n"
	.string "ROSA next. She's over there.$"

VerdanturfTown_Text_ContestantAReady:
	.string "BART: Ready? My SLUGMA's\n"
	.string "burning to go!$"

VerdanturfTown_Text_ContestantABeaten:
	.string "BART: My SLUGMA lost? It\n"
	.string "never loses! ... Until now.$"

VerdanturfTown_Text_ContestantBPointer:
	.string "ROSA: BART first. He's the\n"
	.string "loud one. You'll hear him.$"

VerdanturfTown_Text_ContestantBWait:
	.string "ROSA: You met me. PIP's last.\n"
	.string "He's the quiet one.$"

VerdanturfTown_Text_ContestantBReady:
	.string "ROSA: Ready? My GEODUDE\n"
	.string "never loses. Never.$"

VerdanturfTown_Text_ContestantBBeaten:
	.string "ROSA: My GEODUDE lost.\n"
	.string "Rock isn't everything, then.$"

VerdanturfTown_Text_ContestantCPointer:
	.string "PIP: Um. The organiser said\n"
	.string "BART first. Sorry.$"

VerdanturfTown_Text_ContestantCWait:
	.string "PIP: Um. The round broke?\n"
	.string "We'll start over, then.$"

VerdanturfTown_Text_ContestantCReady:
	.string "PIP: Um. Ready? My MARILL\n"
	.string "is ready. I think.$"

VerdanturfTown_Text_ContestantCBeaten:
	.string "PIP: My MARILL lost, but\n"
	.string "it tried its best. Really.$"

VerdanturfTown_Text_JudgePending:
	.string "The crowd waits. Who\n"
	.string "takes the ribbon?$"

VerdanturfTown_Text_ContestantAPre:
	.string "BART: My SLUGMA burns the\n"
	.string "brightest! Just wait!$"

VerdanturfTown_Text_ContestantAPresent:
	.string "BART: My SLUGMA burns the\n"
	.string "brightest! Pick the fire!$"

VerdanturfTown_Text_ContestantBPre:
	.string "ROSA: My GEODUDE has never\n"
	.string "lost a contest. Never.$"

VerdanturfTown_Text_ContestantBPresent:
	.string "ROSA: My GEODUDE has never\n"
	.string "lost. Rock beats all, they say.$"

VerdanturfTown_Text_ContestantCPresent:
	.string "PIP: Um. My MARILL likes\n"
	.string "water. That's all.$"

VerdanturfTown_Text_ContestantCMay:
	.string "PIP: A girl called MAY was\n"
	.string "here yesterday. Watching.\p"
	.string "PIP: She said eggs are getting\n"
	.string "rarer. Then she left.$"

VerdanturfTown_Text_ContestantCBrendan:
	.string "PIP: A boy called BRENDAN was\n"
	.string "here yesterday. Watching.\p"
	.string "PIP: He said eggs are getting\n"
	.string "rarer. Then he left.$"

VerdanturfTown_Text_JudgePickAsk:
	.string "Three POKéMON, one winner.\n"
	.string "Who takes the ribbon?$"

VerdanturfTown_Text_JudgePickThink:
	.string "The crowd holds its breath.\n"
	.string "Take your time, judge.$"

VerdanturfTown_Text_JudgeRight:
	.string "Water beats fire and rock.\n"
	.string "The quiet one takes it!$"

VerdanturfTown_Text_ContestantCRightWin:
	.string "PIP: Really? Me? My MARILL\n"
	.string "won? Thank you!$"

VerdanturfTown_Text_ContestantAWrongLose:
	.string "BART: Fire burns brightest!\n"
	.string "This contest is rigged!$"

VerdanturfTown_Text_JudgeRewardRight:
	.string "Here. Two UNCOMMON TOKENS.\n"
	.string "The crowd loved the call.$"

VerdanturfTown_Text_JudgeWrong:
	.string "The crowd murmurs. A bold\n"
	.string "call, but the show goes on.$"

VerdanturfTown_Text_ContestantAWrongWin:
	.string "BART: Ha! I told you! Fire\n"
	.string "wins! Fire always wins!$"

VerdanturfTown_Text_ContestantBWrongWin:
	.string "ROSA: See? Rock beats all.\n"
	.string "I told you it would.$"

VerdanturfTown_Text_ContestantCWrongLose:
	.string "PIP: Oh. My MARILL tried\n"
	.string "its best. That's all.$"

VerdanturfTown_Text_JudgeRewardWrong:
	.string "Here. Two COMMON TOKENS.\n"
	.string "The crowd will argue for days.$"

VerdanturfTown_Text_JudgeDoneRight:
	.string "The crowd still talks\n"
	.string "about your call. Fine judging.\p"
	.string "A kid in a hurry bought every\n"
	.string "ribbon we had. Paid in tokens.$"

VerdanturfTown_Text_JudgeDoneWrong:
	.string "The crowd still argues\n"
	.string "about your call. Ah, well.\p"
	.string "A kid in a hurry bought every\n"
	.string "ribbon we had. Paid in tokens.$"

VerdanturfTown_Text_ContestantBRightLose:
	.string "ROSA: Water beats rock?\n"
	.string "Nobody told me that.$"

