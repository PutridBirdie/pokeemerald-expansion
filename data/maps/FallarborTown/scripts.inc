FallarborTown_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FallarborTown_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, FallarborTown_OnFrame
	map_script MAP_SCRIPT_ON_LOAD, FallarborTown_OnLoad
	.byte 0

@ Reset the quest-marker gate on map entry. VAR_TEMP_3 is the
@ one-shot gate (see OldaleTown): it must be 0 for the OnFrame
@ marker script to run, and the marker sets it to 1 on its first
@ run so the entry stops matching. An OnFrame entry that matches
@ every frame eats ALL player input, so the marker must be
@ one-shot per map entry.
FallarborTown_OnLoad::
	setvar VAR_TEMP_3, 0
	end

FallarborTown_OnFrame:
	map_script_2 VAR_TEMP_3, 0, FallarborTown_EventScript_QuestMarker
	.2byte 0

FallarborTown_OnTransition:
	setflag FLAG_VISITED_FALLARBOR_TOWN
	setvar VAR_CONTEST_HALL_STATE, 0
	clearflag FLAG_CONTEST_SKETCH_CREATED
	end

FallarborTown_EventScript_ExpertM::
	lock
	faceplayer
	goto_if_set FLAG_DEFEATED_EVIL_TEAM_MT_CHIMNEY, FallarborTown_EventScript_ExpertMNormal
	msgbox FallarborTown_Text_ShadyCharactersCozmosHome, MSGBOX_DEFAULT
	release
	end

FallarborTown_EventScript_ExpertMNormal::
	msgbox FallarborTown_Text_RegionKnownForMeteors, MSGBOX_DEFAULT
	release
	end

FallarborTown_EventScript_Girl::
	msgbox FallarborTown_Text_MyPreciousAzurill, MSGBOX_NPC
	end

FallarborTown_EventScript_Gentleman::
	msgbox FallarborTown_Text_HaveYouChallengedFlannery, MSGBOX_NPC
	end

FallarborTown_EventScript_Azurill::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_AZURILL, CRY_MODE_NORMAL
	msgbox FallarborTown_Text_Azurill, MSGBOX_DEFAULT
	waitmoncry
	release
	end

FallarborTown_EventScript_BattleTentSign::
	msgbox FallarborTown_Text_BattleTentSign, MSGBOX_SIGN
	end

FallarborTown_EventScript_TownSign::
	msgbox FallarborTown_Text_TownSign, MSGBOX_SIGN
	end

FallarborTown_EventScript_MoveTutorSign::
	msgbox FallarborTown_Text_MoveTutorSign, MSGBOX_SIGN
	end

FallarborTown_Text_ShadyCharactersCozmosHome:
	.string "Something's happening,\n"
	.string "and I don't like it!\p"
	.string "I've seen shady characters wandering\n"
	.string "in and out of PROF. COZMO's home…$"

FallarborTown_Text_RegionKnownForMeteors:
	.string "This region's been known for meteors\n"
	.string "since the olden days.\p"
	.string "They say METEOR FALLS was gouged out\n"
	.string "by a falling meteorite long ago.$"

FallarborTown_Text_MyPreciousAzurill:
	.string "See! Take a look!\n"
	.string "This is my precious AZURILL!\p"
	.string "It's slick and smooth and plushy, too!$"

FallarborTown_Text_Azurill:
	.string "AZURILL: Rooreelooo.$"

FallarborTown_Text_HaveYouChallengedFlannery:
	.string "Have you already challenged FLANNERY,\n"
	.string "the LEADER of LAVARIDGE GYM?\p"
	.string "The girl's grandfather was famous.\n"
	.string "He was one of the ELITE FOUR in the\l"
	.string "POKéMON LEAGUE at one point.\p"
	.string "It wouldn't surprise me to see FLANNERY\n"
	.string "become a great TRAINER in her own\l"
	.string "right.$"

FallarborTown_Text_BattleTentSign:
	.string "BATTLE TENT FALLARBOR SITE\n"
	.string "“May the Greatest Teams Gather!”$"

FallarborTown_Text_TownSign:
	.string "FALLARBOR TOWN\n"
	.string "“A farm community with small gardens.”$"

FallarborTown_Text_MoveTutorSign:
	.string "MOVE TUTOR'S HOUSE\n"
	.string "“New moves taught to POKéMON.”$"

@ Quest marker for the meteor-count kid (FallarborTown_EventScript_MeteorKid).
@ One-shot per map entry (VAR_TEMP_3 gate, reset in OnLoad above).
@ "!" while the quest is unoffered (VAR_FALLARBOR_METEOR_QUEST == 0),
@ "?" when the count is done and the kid is ready for the report
@ (quest == 1 and VAR_FALLARBOR_METEOR_COUNT == 5), and "?" again
@ when the witness has been seen and the quest is ready to hand
@ in (quest == 3). addobject first: the kid stands by the east
@ gate at (17,10), outside the spawn rect when the player enters
@ from Route 114.
FallarborTown_EventScript_QuestMarker::
	setvar VAR_TEMP_3, 1
	addobject LOCALID_FALLARBOR_METEOR_KID
	goto_if_eq VAR_FALLARBOR_METEOR_QUEST, 0, FallarborTown_EventScript_QuestMarkerExclaim
	goto_if_eq VAR_FALLARBOR_METEOR_QUEST, 3, FallarborTown_EventScript_QuestMarkerQuestion
	goto_if_eq VAR_FALLARBOR_METEOR_QUEST, 1, FallarborTown_EventScript_QuestMarkerCheckCount
	end

FallarborTown_EventScript_QuestMarkerCheckCount::
	goto_if_eq VAR_FALLARBOR_METEOR_COUNT, 5, FallarborTown_EventScript_QuestMarkerQuestion
	end

FallarborTown_EventScript_QuestMarkerExclaim::
	applymovement LOCALID_FALLARBOR_METEOR_KID, Common_Movement_ExclamationMark
	end

FallarborTown_EventScript_QuestMarkerQuestion::
	applymovement LOCALID_FALLARBOR_METEOR_KID, Common_Movement_QuestionMark
	end

@ The Meteor Count - a kid in Fallarbor has been counting the
@ fallen meteor bits on the road east (Route 113) and wants the
@ player to count them too, to check his number.
@ VAR_FALLARBOR_METEOR_QUEST: 0 not offered, 1 active (counting),
@ 2 count reported (witness to check), 3 witness seen (ready to
@ hand in), 4 done.
@ VAR_FALLARBOR_METEOR_COUNT: bits counted so far (0-5).
@ The kid counted six yesterday; there are only five bits left
@ on the road. The hand-in chain is the Eclipse whisper, split
@ across two NPCs so neither one lectures: the kid finds the
@ mismatch, the glassworker saw the man take it, the kid draws
@ the conclusion. Reward: 1 UNCOMMON TOKEN + 2 COMMON TOKENS.
FallarborTown_EventScript_MeteorKid::
	lock
	faceplayer
	goto_if_eq VAR_FALLARBOR_METEOR_QUEST, 0, FallarborTown_EventScript_MeteorOffer
	goto_if_eq VAR_FALLARBOR_METEOR_QUEST, 1, FallarborTown_EventScript_MeteorCheck
	goto_if_eq VAR_FALLARBOR_METEOR_QUEST, 2, FallarborTown_EventScript_MeteorWitnessReminder
	goto_if_eq VAR_FALLARBOR_METEOR_QUEST, 3, FallarborTown_EventScript_MeteorHandIn
	msgbox FallarborTown_Text_MeteorDone, MSGBOX_DEFAULT
	release
	end

FallarborTown_EventScript_MeteorOffer::
	msgbox FallarborTown_Text_MeteorOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FallarborTown_EventScript_MeteorDecline
	setvar VAR_FALLARBOR_METEOR_QUEST, 1
	setvar VAR_FALLARBOR_METEOR_COUNT, 0
	msgbox FallarborTown_Text_MeteorAccepted, MSGBOX_DEFAULT
	release
	end

FallarborTown_EventScript_MeteorDecline::
	msgbox FallarborTown_Text_MeteorDecline, MSGBOX_DEFAULT
	release
	end

FallarborTown_EventScript_MeteorCheck::
	goto_if_eq VAR_FALLARBOR_METEOR_COUNT, 5, FallarborTown_EventScript_MeteorMismatch
	msgbox FallarborTown_Text_MeteorReminder, MSGBOX_DEFAULT
	release
	end

@ The count mismatch, found by the kid, not told to him. The
@ "?" bubble and the turn back toward the road are the scene;
@ the glassworker (Route113_GlassWorkshop) carries the witness
@ half of the whisper, so this scene stays short.
FallarborTown_EventScript_MeteorMismatch::
	msgbox FallarborTown_Text_MeteorCount, MSGBOX_DEFAULT
	closemessage
	playse SE_PIN
	applymovement LOCALID_FALLARBOR_METEOR_KID, Common_Movement_QuestionMark
	waitmovement 0
	applymovement LOCALID_FALLARBOR_METEOR_KID, Common_Movement_Delay48
	waitmovement 0
	applymovement LOCALID_FALLARBOR_METEOR_KID, Common_Movement_FaceRight
	waitmovement 0
	delay 20
	msgbox FallarborTown_Text_MeteorMissing, MSGBOX_DEFAULT
	closemessage
	msgbox FallarborTown_Text_MeteorAskWorker, MSGBOX_DEFAULT
	setvar VAR_FALLARBOR_METEOR_QUEST, 2
	release
	end

FallarborTown_EventScript_MeteorWitnessReminder::
	msgbox FallarborTown_Text_MeteorAskWorker, MSGBOX_DEFAULT
	release
	end

FallarborTown_EventScript_MeteorHandIn::
	@ Bag checks before the scene, so a full bag keeps the quest
	@ ready (var stays 3) and the scene replays.
	checkitemspace ITEM_UNCOMMON_TOKEN
	goto_if_eq VAR_RESULT, FALSE, FallarborTown_EventScript_MeteorNoRoom
	checkitemspace ITEM_COMMON_TOKEN, 2
	goto_if_eq VAR_RESULT, FALSE, FallarborTown_EventScript_MeteorNoRoom
	msgbox FallarborTown_Text_MeteorSawHim, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_FALLARBOR_METEOR_KID, Common_Movement_FaceRight
	waitmovement 0
	delay 20
	msgbox FallarborTown_Text_MeteorKnew, MSGBOX_DEFAULT
	closemessage
	msgbox FallarborTown_Text_MeteorReward, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_UNCOMMON_TOKEN
	giveitem ITEM_COMMON_TOKEN, 2
	setvar VAR_FALLARBOR_METEOR_QUEST, 4
	release
	end

FallarborTown_EventScript_MeteorNoRoom::
	msgbox FallarborTown_Text_MeteorNoRoom, MSGBOX_DEFAULT
	release
	end

FallarborTown_Text_MeteorOffer:
	.string "I've been counting the meteor\n"
	.string "bits on the road.\p"
	.string "Dark chunks of rock. I counted\n"
	.string "six yesterday.\p"
	.string "Count them too, yeah?\n"
	.string "Check my number for me.$"

FallarborTown_Text_MeteorAccepted:
	.string "Yes! Start at the town gate.\n"
	.string "Count every dark chunk you see.$"

FallarborTown_Text_MeteorDecline:
	.string "Aw. Fine. I'll just count\n"
	.string "them again myself.$"

FallarborTown_Text_MeteorReminder:
	.string "Still counting? The bits are\n"
	.string "all along the road, east.$"

FallarborTown_Text_MeteorCount:
	.string "Five? But I counted six.\n"
	.string "I counted twice.$"

FallarborTown_Text_MeteorMissing:
	.string "One's missing.$"

FallarborTown_Text_MeteorAskWorker:
	.string "Ask the man at the glass workshop.\n"
	.string "He watches the road all day.$"

FallarborTown_Text_MeteorSawHim:
	.string "So the glass man saw him too.$"

FallarborTown_Text_MeteorKnew:
	.string "A dark coat, heading east.\n"
	.string "Like he knew which one he wanted.$"

FallarborTown_Text_MeteorReward:
	.string "You counted them right.\n"
	.string "Here. You earned these.$"

FallarborTown_Text_MeteorNoRoom:
	.string "Your BAG is full.\n"
	.string "Make some room first.$"

FallarborTown_Text_MeteorDone:
	.string "Six minus one is five.\n"
	.string "The numbers don't match.$"

