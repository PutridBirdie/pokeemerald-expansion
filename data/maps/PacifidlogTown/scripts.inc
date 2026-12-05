PacifidlogTown_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, PacifidlogTown_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, PacifidlogTown_OnResume
	map_script MAP_SCRIPT_ON_LOAD, PacifidlogTown_OnLoad
	map_script MAP_SCRIPT_ON_FRAME_TABLE, PacifidlogTown_OnFrame
	.byte 0

@ Reset the quest-marker gate on map entry. VAR_TEMP_3 is the
@ one-shot gate: it must be 0 for the OnFrame marker script to
@ run, and the marker sets it to 1 on its first run so the entry
@ stops matching. (An OnFrame entry that matches every frame eats
@ ALL player input, soft-locking the game on map entry.)
PacifidlogTown_OnLoad::
	setvar VAR_TEMP_3, 0
	end

PacifidlogTown_OnFrame:
	map_script_2 VAR_TEMP_3, 0, PacifidlogTown_EventScript_QuestMarker
	.2byte 0

PacifidlogTown_OnTransition:
	setflag FLAG_VISITED_PACIFIDLOG_TOWN
	end

PacifidlogTown_OnResume:
	setstepcallback STEP_CB_PACIFIDLOG_BRIDGE
	end

PacifidlogTown_EventScript_NinjaBoy::
	msgbox PacifidlogTown_Text_NeatHousesOnWater, MSGBOX_NPC
	end

PacifidlogTown_EventScript_Girl::
	msgbox PacifidlogTown_Text_FastRunningCurrent, MSGBOX_NPC
	end

PacifidlogTown_EventScript_Fisherman::
	msgbox PacifidlogTown_Text_SkyPillarTooScary, MSGBOX_NPC
	end

PacifidlogTown_EventScript_TownSign::
	msgbox PacifidlogTown_Text_TownSign, MSGBOX_SIGN
	end

PacifidlogTown_Text_FastRunningCurrent:
	.string "The sea between PACIFIDLOG and\n"
	.string "SLATEPORT has a fast-running tide.\p"
	.string "If you decide to SURF, you could end\n"
	.string "up swept away somewhere else.$"

PacifidlogTown_Text_NeatHousesOnWater:
	.string "See, isn't it neat?\n"
	.string "These houses are on water!\p"
	.string "I was born here!$"

PacifidlogTown_Text_SkyPillarTooScary:
	.string "The SKY PILLAR?\p"
	.string "…Oh, you must mean that tall, tall\n"
	.string "tower a little further out.\p"
	.string "If you asked me, I wouldn't climb it.\n"
	.string "It's too scary to get up that high.\p"
	.string "Life at sea level in PACIFIDLOG,\n"
	.string "that suits me fine.$"

PacifidlogTown_Text_TownSign:
	.string "PACIFIDLOG TOWN\p"
	.string "“Where the morning sun smiles upon\n"
	.string "the waters.”$"

@ =====================================================================
@ PACIFIDLOG STORY QUESTS (2, no gym, no badge gate)
@ Quest 1 - THE DRIFTING BOTTLE (VAR_PACIFIDLOG_BOTTLE_QUEST:
@   0 bottle waiting, 1 reply written, 2 reply left, done).
@   Giver: the note itself, in a bottle at (14,19). The player
@   reads it, writes a reply, and leaves the bottle at the old
@   mooring post on the west raft (2,29). Eclipse: none.
@ Quest 2 - THE BEACHED WAILMER (VAR_PACIFIDLOG_WAILMER_QUEST:
@   0 not offered, 1 active, 2 Wailmer back in the sea, 3 done).
@   Giver: OLD TOM the sailor at (12,14). Coax the beached
@   young Wailmer at (6,23) back into the water: pick the right
@   approach from a 3-way choice. Wrong choices scare it and
@   can be retried. Eclipse: none.
@ Dialogue rule: max 2 lines per page, \p after every 2 lines,
@ no em dashes inside .string blocks. Reward order everywhere:
@ bag checks first, closing msgbox, closemessage, giveitem(s),
@ setvar last.
@ Quest markers: one OnFrame script for both quests. One-shot
@ per map entry (VAR_TEMP_3 set to 1 on the first line).
@ "!" when a quest can be offered, "?" when it is ready to
@ hand in. addobject each bubbled object first (spawn-rect
@ rule). The bottle is only addobjected while its state is 0:
@ once read it is hidden by FLAG_HIDE_PACIFIDLOG_BOTTLE, and
@ addobject would wrongly reveal it. The Wailmer is never
@ bubbled, so it needs no addobject in the marker.
@ =====================================================================

PacifidlogTown_EventScript_QuestMarker::
	setvar VAR_TEMP_3, 1
	addobject LOCALID_PACIFIDLOG_SAILOR
	goto_if_eq VAR_PACIFIDLOG_WAILMER_QUEST, 0, PacifidlogTown_EventScript_QuestMarkerSailorExclaim
	goto_if_eq VAR_PACIFIDLOG_WAILMER_QUEST, 2, PacifidlogTown_EventScript_QuestMarkerSailorQuestion
	goto PacifidlogTown_EventScript_QuestMarkerBottle

PacifidlogTown_EventScript_QuestMarkerSailorExclaim::
	applymovement LOCALID_PACIFIDLOG_SAILOR, Common_Movement_ExclamationMark
	goto PacifidlogTown_EventScript_QuestMarkerBottle

PacifidlogTown_EventScript_QuestMarkerSailorQuestion::
	applymovement LOCALID_PACIFIDLOG_SAILOR, Common_Movement_QuestionMark
	goto PacifidlogTown_EventScript_QuestMarkerBottle

PacifidlogTown_EventScript_QuestMarkerBottle::
	goto_if_eq VAR_PACIFIDLOG_BOTTLE_QUEST, 0, PacifidlogTown_EventScript_QuestMarkerBottleExclaim
	goto PacifidlogTown_EventScript_QuestMarkerEnd

PacifidlogTown_EventScript_QuestMarkerBottleExclaim::
	addobject LOCALID_PACIFIDLOG_BOTTLE
	applymovement LOCALID_PACIFIDLOG_BOTTLE, Common_Movement_ExclamationMark
	goto PacifidlogTown_EventScript_QuestMarkerEnd

PacifidlogTown_EventScript_QuestMarkerEnd::
	end

@ ---------------------------------------------------------------------
@ QUEST 2 - THE BEACHED WAILMER
@ Giver: OLD TOM the sailor at (12,14), beside the fisherman.
@ ---------------------------------------------------------------------
PacifidlogTown_EventScript_Sailor::
	lock
	faceplayer
	goto_if_eq VAR_PACIFIDLOG_WAILMER_QUEST, 3, PacifidlogTown_EventScript_SailorDone
	goto_if_eq VAR_PACIFIDLOG_WAILMER_QUEST, 2, PacifidlogTown_EventScript_SailorHandIn
	goto_if_eq VAR_PACIFIDLOG_WAILMER_QUEST, 1, PacifidlogTown_EventScript_SailorRemind
	goto PacifidlogTown_EventScript_SailorOffer

PacifidlogTown_EventScript_SailorOffer::
	msgbox PacifidlogTown_Text_SailorOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, PacifidlogTown_EventScript_SailorAccept
	goto_if_eq VAR_RESULT, NO, PacifidlogTown_EventScript_SailorDecline
	end

PacifidlogTown_EventScript_SailorAccept::
	setvar VAR_PACIFIDLOG_WAILMER_QUEST, 1
	msgbox PacifidlogTown_Text_SailorAccept, MSGBOX_DEFAULT
	release
	end

PacifidlogTown_EventScript_SailorDecline::
	msgbox PacifidlogTown_Text_SailorDecline, MSGBOX_DEFAULT
	release
	end

PacifidlogTown_EventScript_SailorRemind::
	msgbox PacifidlogTown_Text_SailorRemind, MSGBOX_DEFAULT
	release
	end

PacifidlogTown_EventScript_SailorHandIn::
	@ Bag space is checked before anything is given, so a full
	@ bag keeps the quest ready (var stays 2).
	checkitemspace ITEM_UNCOMMON_TOKEN, 2
	goto_if_eq VAR_RESULT, FALSE, PacifidlogTown_EventScript_SailorNoRoom
	msgbox PacifidlogTown_Text_SailorHandIn, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_UNCOMMON_TOKEN, 2
	setvar VAR_PACIFIDLOG_WAILMER_QUEST, 3
	release
	end

PacifidlogTown_EventScript_SailorNoRoom::
	msgbox PacifidlogTown_Text_NoRoom, MSGBOX_DEFAULT
	release
	end

PacifidlogTown_EventScript_SailorDone::
	msgbox PacifidlogTown_Text_SailorDone, MSGBOX_DEFAULT
	release
	end

@ ---------------------------------------------------------------------
@ QUEST 2 - the Wailmer itself, beached at (6,23).
@ State 0: it flinches and points the player at the sailor.
@ State 1: the coax choice (MULTI_PACIFIDLOG_COAX: 0 Speak
@ softly = right, 1 Splash water = wrong, 2 Push it along =
@ wrong). Wrong choices scare it; the quest stays active and
@ can be retried. The right choice plays the cutscene below.
@ ---------------------------------------------------------------------
PacifidlogTown_EventScript_Wailmer::
	lock
	faceplayer
	goto_if_eq VAR_PACIFIDLOG_WAILMER_QUEST, 1, PacifidlogTown_EventScript_WailmerCoax
	goto PacifidlogTown_EventScript_WailmerScared

PacifidlogTown_EventScript_WailmerScared::
	msgbox PacifidlogTown_Text_WailmerScared, MSGBOX_DEFAULT
	release
	end

PacifidlogTown_EventScript_WailmerCoax::
	msgbox PacifidlogTown_Text_WailmerCoaxAsk, MSGBOX_DEFAULT
	multichoice 19, 8, MULTI_PACIFIDLOG_COAX, FALSE
	goto_if_eq VAR_RESULT, MULTI_B_PRESSED, PacifidlogTown_EventScript_WailmerCoaxBackOut
	goto_if_eq VAR_RESULT, 0, PacifidlogTown_EventScript_WailmerCoaxSoft
	goto_if_eq VAR_RESULT, 1, PacifidlogTown_EventScript_WailmerCoaxSplash
	goto PacifidlogTown_EventScript_WailmerCoaxPush

PacifidlogTown_EventScript_WailmerCoaxBackOut::
	release
	end

PacifidlogTown_EventScript_WailmerCoaxSplash::
	playse SE_PIN
	applymovement LOCALID_PACIFIDLOG_WAILMER, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox PacifidlogTown_Text_WailmerSplash, MSGBOX_DEFAULT
	release
	end

PacifidlogTown_EventScript_WailmerCoaxPush::
	playse SE_PIN
	applymovement LOCALID_PACIFIDLOG_WAILMER, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox PacifidlogTown_Text_WailmerPush, MSGBOX_DEFAULT
	release
	end

@ CUTSCENE - "The gentle voice": the Wailmer stops trembling,
@ looks up ("?" with SE_PIN), turns toward the sea, hops once
@ in place, and slips away (SE_FALL as it goes; no splash SE
@ exists in songs.h). Short and skippable by design: no walking,
@ no long speech. The Wailmer is hidden by flag so it stays
@ gone on re-entry.
PacifidlogTown_EventScript_WailmerCoaxSoft::
	msgbox PacifidlogTown_Text_WailmerSoft, MSGBOX_DEFAULT
	closemessage
	playse SE_PIN
	applymovement LOCALID_PACIFIDLOG_WAILMER, Common_Movement_QuestionMark
	waitmovement 0
	delay 40
	applymovement LOCALID_PACIFIDLOG_WAILMER, Common_Movement_FaceDown
	waitmovement 0
	applymovement LOCALID_PACIFIDLOG_WAILMER, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	delay 20
	playse SE_FALL
	removeobject LOCALID_PACIFIDLOG_WAILMER
	setflag FLAG_HIDE_PACIFIDLOG_WAILMER
	setvar VAR_PACIFIDLOG_WAILMER_QUEST, 2
	msgbox PacifidlogTown_Text_WailmerGone, MSGBOX_DEFAULT
	release
	end

@ ---------------------------------------------------------------------
@ QUEST 1 - THE DRIFTING BOTTLE
@ Giver: the note itself, in a bottle at (14,19). Reading it
@ and saying yes takes the bottle (flag + removeobject) and sets
@ state 1. The reply is left at the mooring post (2,29).
@ The rival line in the note is gender-branched: MAY for a
@ boy player, BRENDAN for a girl player. The rival is a trace
@ here only: they sailed past asking after the big Wailmer.
@ Eclipse: none.
@ ---------------------------------------------------------------------
PacifidlogTown_EventScript_Bottle::
	lock
	goto_if_eq VAR_PACIFIDLOG_BOTTLE_QUEST, 1, PacifidlogTown_EventScript_BottleAlreadyRead
	goto_if_eq VAR_PACIFIDLOG_BOTTLE_QUEST, 2, PacifidlogTown_EventScript_BottleAlreadyRead
	msgbox PacifidlogTown_Text_BottleNote, MSGBOX_DEFAULT
	checkplayergender
	goto_if_eq VAR_RESULT, FEMALE, PacifidlogTown_EventScript_BottleNoteBrendan
	msgbox PacifidlogTown_Text_BottleNoteMay, MSGBOX_DEFAULT
	goto PacifidlogTown_EventScript_BottleNoteAsk

PacifidlogTown_EventScript_BottleNoteBrendan::
	msgbox PacifidlogTown_Text_BottleNoteBrendan, MSGBOX_DEFAULT
	goto PacifidlogTown_EventScript_BottleNoteAsk

PacifidlogTown_EventScript_BottleNoteAsk::
	msgbox PacifidlogTown_Text_BottleReplyAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, PacifidlogTown_EventScript_BottleReplyYes
	goto_if_eq VAR_RESULT, NO, PacifidlogTown_EventScript_BottleReplyNo
	end

PacifidlogTown_EventScript_BottleReplyYes::
	msgbox PacifidlogTown_Text_BottleReplyYes, MSGBOX_DEFAULT
	setvar VAR_PACIFIDLOG_BOTTLE_QUEST, 1
	setflag FLAG_HIDE_PACIFIDLOG_BOTTLE
	removeobject LOCALID_PACIFIDLOG_BOTTLE
	release
	end

PacifidlogTown_EventScript_BottleReplyNo::
	msgbox PacifidlogTown_Text_BottleReplyNo, MSGBOX_DEFAULT
	release
	end

PacifidlogTown_EventScript_BottleAlreadyRead::
	release
	end

@ ---------------------------------------------------------------------
@ QUEST 1 - the mooring post, the marked spot (bg sign, (2,29)).
@ State 1: leave the reply bottle. The tokens were left in
@ the bottle by LENA for whoever wrote back.
@ ---------------------------------------------------------------------
PacifidlogTown_EventScript_MooringPost::
	lock
	goto_if_eq VAR_PACIFIDLOG_BOTTLE_QUEST, 1, PacifidlogTown_EventScript_MooringPostHandIn
	msgbox PacifidlogTown_Text_MooringPost, MSGBOX_SIGN
	release
	end

PacifidlogTown_EventScript_MooringPostHandIn::
	@ Bag space is checked before anything is given, so a full
	@ bag keeps the quest ready (var stays 1).
	checkitemspace ITEM_COMMON_TOKEN, 3
	goto_if_eq VAR_RESULT, FALSE, PacifidlogTown_EventScript_MooringPostNoRoom
	msgbox PacifidlogTown_Text_PostHandIn, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_COMMON_TOKEN, 3
	setvar VAR_PACIFIDLOG_BOTTLE_QUEST, 2
	release
	end

PacifidlogTown_EventScript_MooringPostNoRoom::
	msgbox PacifidlogTown_Text_NoRoom, MSGBOX_DEFAULT
	release
	end

PacifidlogTown_Text_NoRoom:
	.string "Your bag is full. Come back\n"
	.string "when you have room.$"

PacifidlogTown_Text_SailorOffer:
	.string "That WAILMER on the west raft?\n"
	.string "Beached itself at dawn.\p"
	.string "It is scared stiff. One wrong\n"
	.string "move and it will not budge.\p"
	.string "Go slow. Talk soft. Will you\n"
	.string "try to coax it back in?$"

PacifidlogTown_Text_SailorAccept:
	.string "Good. Slow and quiet, mind.\n"
	.string "Let it come to you.$"

PacifidlogTown_Text_SailorDecline:
	.string "Fair enough. It is not going\n"
	.string "anywhere. It can wait.$"

PacifidlogTown_Text_SailorRemind:
	.string "Slow and quiet. Talk soft,\n"
	.string "and let it come to you.$"

PacifidlogTown_Text_SailorHandIn:
	.string "It went back in? Ha! I knew\n"
	.string "soft words would do it.\p"
	.string "Here. Two UNCOMMON TOKENS.\n"
	.string "The sea notices gentle folk.$"

PacifidlogTown_Text_SailorDone:
	.string "That WAILMER still swims past\n"
	.string "some mornings. It remembers you.$"

PacifidlogTown_Text_WailmerScared:
	.string "The WAILMER flinches.\n"
	.string "It is too scared to move.\p"
	.string "Someone nearby might know\n"
	.string "what to do.$"

PacifidlogTown_Text_WailmerCoaxAsk:
	.string "The WAILMER watches you.\n"
	.string "It trembles. What do you do?$"

PacifidlogTown_Text_WailmerSplash:
	.string "The WAILMER flinches away.\n"
	.string "Too sudden. Try softer.$"

PacifidlogTown_Text_WailmerPush:
	.string "The WAILMER squeals and\n"
	.string "shrinks back. Too fast.$"

PacifidlogTown_Text_WailmerSoft:
	.string "You speak softly. The WAILMER\n"
	.string "stops trembling.$"

PacifidlogTown_Text_WailmerGone:
	.string "The WAILMER slipped back\n"
	.string "into the sea.$"

PacifidlogTown_Text_BottleNote:
	.string "The note is damp, but the\n"
	.string "ink still holds.\p"
	.string "If you find this, write back.\n"
	.string "I throw one out every week.\p"
	.string "The sea takes them. Someone\n"
	.string "must read them. - LENA$"

PacifidlogTown_Text_BottleNoteMay:
	.string "P.S. A girl called MAY asked\n"
	.string "after the big WAILMER.$"

PacifidlogTown_Text_BottleNoteBrendan:
	.string "P.S. A boy called BRENDAN\n"
	.string "asked after the big WAILMER.$"

PacifidlogTown_Text_BottleReplyAsk:
	.string "Write a reply, and leave it\n"
	.string "at the old post, west raft?$"

PacifidlogTown_Text_BottleReplyYes:
	.string "You write a quick reply and\n"
	.string "tuck it in the bottle.\p"
	.string "The old post on the west raft\n"
	.string "is where bottles go out.$"

PacifidlogTown_Text_BottleReplyNo:
	.string "Fair enough. The bottle can\n"
	.string "wait for another reader.$"

PacifidlogTown_Text_MooringPost:
	.string "An old mooring post.\n"
	.string "Bottles left here drift out.$"

PacifidlogTown_Text_PostHandIn:
	.string "You tie the bottle to the post.\n"
	.string "The tide tugs at it at once.\p"
	.string "Something rattles inside.\n"
	.string "Three COMMON TOKENS, left\p"
	.string "for whoever wrote back.$"


