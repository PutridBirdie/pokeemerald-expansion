GraniteCave_1F_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, GraniteCave_1F_OnLoad
	map_script MAP_SCRIPT_ON_FRAME_TABLE, GraniteCave_1F_OnFrame
	.byte 0

@ Reset the quest-marker gate on map entry. VAR_TEMP_3 is the
@ one-shot gate: it must be 0 for the OnFrame marker script to
@ run, and the marker sets it to 1 on its first run so the entry
@ stops matching. Same pattern as OldaleTown / RustboroCity.
GraniteCave_1F_OnLoad::
	setvar VAR_TEMP_3, 0
	end

GraniteCave_1F_OnFrame:
	map_script_2 VAR_TEMP_3, 0, GraniteCave_1F_EventScript_QuestMarker
	.2byte 0

@ Quest marker - one-shot per entry (see the 5 Dec 2026 OnFrame
@ soft-lock lesson: an entry that matches every frame eats all
@ player input). "!" when the riddle is offerable (var 0),
@ "?" when the riddle is active and the player can answer
@ again (var 1), nothing once it is done (var 2). The bubble
@ shows once when the player walks in; the quest log is the
@ persistent record.
GraniteCave_1F_EventScript_QuestMarker::
	setvar VAR_TEMP_3, 1
	@ Spawn-rect rule: the hermit can sit outside the engine's
	@ object-spawn view on entry, so force-spawn him before
	@ any bubble. addobject is a no-op if he is already there.
	addobject LOCALID_GRANITE_CAVE_HERMIT
	goto_if_eq VAR_DEWFORD_RIDDLE_QUEST, 1, GraniteCave_1F_EventScript_QuestMarkerQuestion
	goto_if_eq VAR_DEWFORD_RIDDLE_QUEST, 0, GraniteCave_1F_EventScript_QuestMarkerExclaim
	goto GraniteCave_1F_EventScript_QuestMarkerEnd

GraniteCave_1F_EventScript_QuestMarkerExclaim::
	applymovement LOCALID_GRANITE_CAVE_HERMIT, Common_Movement_ExclamationMark
	end

GraniteCave_1F_EventScript_QuestMarkerQuestion::
	applymovement LOCALID_GRANITE_CAVE_HERMIT, Common_Movement_QuestionMark
	end

GraniteCave_1F_EventScript_QuestMarkerEnd::
	end

GraniteCave_1F_EventScript_Hiker::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_HM_FLASH, GraniteCave_1F_EventScript_ReceivedFlash
	msgbox GraniteCave_1F_Text_GetsDarkAheadHereYouGo, MSGBOX_DEFAULT
	giveitem ITEM_HM_FLASH
	setflag FLAG_RECEIVED_HM_FLASH
	msgbox GraniteCave_1F_Text_ExplainFlash, MSGBOX_DEFAULT
	release
	end

GraniteCave_1F_EventScript_ReceivedFlash::
	@ Immersion: after the break-in, the hiker hears things.
	goto_if_set FLAG_MAY_BREAKIN_DONE, GraniteCave_1F_EventScript_HikerBreakIn
	msgbox GraniteCave_1F_Text_ExplainFlash, MSGBOX_DEFAULT
	release
	end

@ Dewford quest 2 - The Cave Echo (VAR_DEWFORD_RIDDLE_QUEST 0x4121:
@ 0 not offered, 1 active, 2 done). Open quest, no badge gate.
@ A hermit who has listened to the cave so long he answers in
@ echoes. Mechanic: a riddle, answered with a YESNO chain -
@ one correct answer among three distinct guesses, retryable
@ forever (var stays 1 on a wrong answer). No Eclipse thread.
GraniteCave_1F_EventScript_Hermit::
	lock
	faceplayer
	goto_if_eq VAR_DEWFORD_RIDDLE_QUEST, 2, GraniteCave_1F_EventScript_HermitDone
	goto_if_eq VAR_DEWFORD_RIDDLE_QUEST, 1, GraniteCave_1F_EventScript_HermitRiddle
	@ First talk: the echo beat, then the offer.
	msgbox GraniteCave_1F_Text_HermitIntro, MSGBOX_DEFAULT
	playse SE_DING_DONG
	delay 40
	playse SE_DING_DONG
	msgbox GraniteCave_1F_Text_HermitOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, GraniteCave_1F_EventScript_HermitDecline
	setvar VAR_DEWFORD_RIDDLE_QUEST, 1
	goto GraniteCave_1F_EventScript_HermitRiddle

@ The riddle itself, then three YESNO guesses in turn. Only
@ the EGG is right; STONE and POKé BALL are wrong; answering
@ No to all three is no guess at all.
GraniteCave_1F_EventScript_HermitRiddle::
	msgbox GraniteCave_1F_Text_HermitRiddle, MSGBOX_DEFAULT
	msgbox GraniteCave_1F_Text_HermitGuessEgg, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, GraniteCave_1F_EventScript_HermitCorrect
	msgbox GraniteCave_1F_Text_HermitGuessStone, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, GraniteCave_1F_EventScript_HermitWrong
	msgbox GraniteCave_1F_Text_HermitGuessBall, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, GraniteCave_1F_EventScript_HermitWrong
	goto GraniteCave_1F_EventScript_HermitNoGuess

@ Correct answer. Bag checks stay before the dialogue; closing
@ msgbox first, then closemessage, then the reward, then setvar.
GraniteCave_1F_EventScript_HermitCorrect::
	checkitemspace ITEM_COMMON_TOKEN, 2
	goto_if_eq VAR_RESULT, FALSE, GraniteCave_1F_EventScript_HermitBagFull
	checkitemspace ITEM_WATER_SHARD, 1
	goto_if_eq VAR_RESULT, FALSE, GraniteCave_1F_EventScript_HermitBagFull
	msgbox GraniteCave_1F_Text_HermitCorrect, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_COMMON_TOKEN, 2
	giveitem ITEM_WATER_SHARD, 1
	setvar VAR_DEWFORD_RIDDLE_QUEST, 2
	release
	end

GraniteCave_1F_EventScript_HermitWrong::
	msgbox GraniteCave_1F_Text_HermitWrong, MSGBOX_DEFAULT
	release
	end

GraniteCave_1F_EventScript_HermitNoGuess::
	msgbox GraniteCave_1F_Text_HermitNoGuess, MSGBOX_DEFAULT
	release
	end

GraniteCave_1F_EventScript_HermitDecline::
	msgbox GraniteCave_1F_Text_HermitDecline, MSGBOX_DEFAULT
	release
	end

GraniteCave_1F_EventScript_HermitDone::
	@ Immersion: after the break-in, the cave echoes it back.
	goto_if_set FLAG_MAY_BREAKIN_DONE, GraniteCave_1F_EventScript_HermitDoneBreakIn
	msgbox GraniteCave_1F_Text_HermitDone, MSGBOX_DEFAULT
	release
	end

GraniteCave_1F_EventScript_HermitBagFull::
	msgbox GraniteCave_1F_Text_HermitBagFull, MSGBOX_DEFAULT
	release
	end

GraniteCave_1F_Text_GetsDarkAheadHereYouGo:
	.string "Hey, you.\n"
	.string "It gets awfully dark ahead.\l"
	.string "It'll be tough trying to explore.\p"
	.string "That guy who came by earlier…\n"
	.string "STEVEN, I think it was.\p"
	.string "He knew how to use FLASH, so he ought\n"
	.string "to be all right, but…\p"
	.string "Well, for us HIKERS, helping out those\n"
	.string "that we meet is our motto.\p"
	.string "Here you go, I'll pass this on to you.$"

GraniteCave_1F_Text_ExplainFlash:
	.string "Teach that hidden move FLASH to\n"
	.string "a POKéMON and use it.\p"
	.string "It lights up even the inky darkness\n"
	.string "of caves.\p"
	.string "But, to use it, you need the GYM BADGE\n"
	.string "from DEWFORD's POKéMON GYM.$"

GraniteCave_1F_Text_HermitIntro:
	.string "Shh... Listen. This cave\n"
	.string "echoes everything back.\p"
	.string "I have sat here so long, I\n"
	.string "answer in echoes too.$"

GraniteCave_1F_Text_HermitOffer:
	.string "I have one riddle left in me.\n"
	.string "Answer it, and I will pay you.\p"
	.string "Two tokens and a WATER SHARD.\n"
	.string "Shall I ask it?$"

GraniteCave_1F_Text_HermitDecline:
	.string "Then listen a while longer.\n"
	.string "The cave is patient. So am I.$"

GraniteCave_1F_Text_HermitRiddle:
	.string "No mother laid me, yet here I am.\n"
	.string "I sleep inside a shell, quiet.\p"
	.string "Crack me open, and out walks\n"
	.string "someone you have never met.$"

GraniteCave_1F_Text_HermitGuessEgg:
	.string "An EGG, then?$"

GraniteCave_1F_Text_HermitGuessStone:
	.string "A STONE, then?$"

GraniteCave_1F_Text_HermitGuessBall:
	.string "A POKé BALL, then?$"

GraniteCave_1F_Text_HermitWrong:
	.string "Ha! Ha! No, no. The cave\n"
	.string "laughs at that one.\p"
	.string "Come back when the echo\n"
	.string "sounds right to you.$"

GraniteCave_1F_Text_HermitNoGuess:
	.string "Silence, then. The cave\n"
	.string "likes silence.\p"
	.string "Come back when you have a guess.$"

GraniteCave_1F_Text_HermitCorrect:
	.string "An EGG! Yes, yes! The cave\n"
	.string "sings it back to me!\p"
	.string "You listened well. Here, as\n"
	.string "promised, take these.$"

GraniteCave_1F_Text_HermitDone:
	.string "The cave still echoes, but it\n"
	.string "has nothing new to ask you.$"

GraniteCave_1F_Text_HermitBagFull:
	.string "Your Bag is full!\n"
	.string "Make some room first.$"

@ =====================================================================
@ GRANITE CAVE IMMERSION (flavour only - no quest logic touched)
@ New branches above jump here. Every new line follows the
@ Organic Dialogue Guide: 1 idea per box, 1-2 sentences,
@ max 2 lines per page (\p after every 2 lines), no em dashes.
@ =====================================================================

@ --- Hiker: the cave sounds different after the break-in ---
GraniteCave_1F_EventScript_HikerBreakIn::
	msgbox GraniteCave_1F_Text_HikerBreakIn, MSGBOX_DEFAULT
	release
	end

@ --- Hermit: the cave echoed the break-in back to him ---
GraniteCave_1F_EventScript_HermitDoneBreakIn::
	msgbox GraniteCave_1F_Text_HermitDoneBreakIn, MSGBOX_DEFAULT
	release
	end

@ --- Readable object: a carving in the cave wall ---
GraniteCave_1F_EventScript_Carving::
	msgbox GraniteCave_1F_Text_Carving, MSGBOX_SIGN
	end

@ =====================================================================
@ GRANITE CAVE IMMERSION TEXTS
@ =====================================================================

GraniteCave_1F_Text_HikerBreakIn:
	.string "The cave's been echoing strange\n"
	.string "lately. Footsteps. Not mine.$"

GraniteCave_1F_Text_HermitDoneBreakIn:
	.string "The cave echoed a new sound\n"
	.string "last night. A door, breaking.\p"
	.string "Far away. But the cave heard it.$"

GraniteCave_1F_Text_Carving:
	.string "Someone carved into the rock:\n"
	.string "“THE STONE KEEPS WHAT IT TAKES.”\p"
	.string "Below it, smaller:\n"
	.string "“Eggs. Always eggs.”$"
