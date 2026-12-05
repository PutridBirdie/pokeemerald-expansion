@ Canopy Mire - Grass grind area (Leaf Shard home).
@ Donor layout: Route101 (20x20, gTileset_General + gTileset_Petalburg).
@ No catching anywhere (global). Wild egg/shard drops and the drop
@ feedback message are global - nothing re-implemented here.
@ The old roaming Breloom boss is gone: the Mire is now a dungeon
@ (data/maps/CanopyMireFloor). Warp [2] at (13,12), where the boss
@ stood, is the dungeon entrance. The lobby has no wild encounters
@ any more (no MAP_CANOPY_MIRE entry in wild_encounters.json).

CanopyMire_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, CanopyMire_OnFrame
	map_script MAP_SCRIPT_ON_LOAD, CanopyMire_OnLoad
	.byte 0

@ Reset the quest-marker timer on map entry. VAR_TEMP_3 is the
@ frame-table gate (it must stay 0 for the OnFrame script to run
@ every frame) and VAR_TEMP_4 is the frame counter. Both are
@ scratch — no other CanopyMire script uses them.
CanopyMire_OnLoad::
	setvar VAR_TEMP_3, 0
	setvar VAR_TEMP_4, 0
	@ Immersion scratch: VAR_TEMP_1 tracks whether the
	@ woodcutter has been talked to once this visit
	@ (second talk shows his follow-up line). Temp
	@ vars are cleared on map load anyway; reset here
	@ to match the marker vars above.
	setvar VAR_TEMP_1, 0
	end

CanopyMire_OnFrame:
	map_script_2 VAR_TEMP_3, 0, CanopyMire_EventScript_QuestMarker
	.2byte 0

@ Quest marker - a "?" bubble over the herbalist when the player
@ can hand something in, a "!" otherwise. Same pulsing pattern
@ as Oldale (a6a700cc): the bubble only lasts ~1 second, so this
@ OnFrame script re-shows it every 120 frames. "?" when the
@ player holds 3+ LEAF SHARDS (fetch quest ready) OR when the
@ one-time hatch quest is active (VAR_MIRE_HATCH_QUEST == 1)
@ and a hatched LOTAD is in the party. "!" otherwise, including
@ after the hatch quest is done (VAR_MIRE_HATCH_QUEST == 2),
@ when only the repeatable fetch quest remains.
@ NOTE (5 Dec 2026): this marker used to pulse every 120 frames, but an
@ OnFrame entry that matches every frame eats ALL player input (the engine
@ checks TryRunOnFrameMapScript before Start/movement), soft-locking the
@ game on map entry. It is now one-shot per entry: it sets VAR_TEMP_3 to 1
@ on its first run so the entry stops matching. The bubble shows once when
@ the player walks in; the quest log is the persistent record.
CanopyMire_EventScript_QuestMarker::
	setvar VAR_TEMP_3, 1
	@ Blue-screen fix (same as the lab Birch crash): the
	@ herbalist can sit outside the engine's object-spawn view
	@ on entry, so force-spawn her before any bubble. addobject
	@ is a no-op if she is already there.
	addobject LOCALID_CANOPY_MIRE_HERBALIST
	checkitem ITEM_LEAF_SHARD, 3
	goto_if_eq VAR_RESULT, TRUE, CanopyMire_EventScript_QuestMarkerQuestion
	goto_if_eq VAR_MIRE_HATCH_QUEST, 1, CanopyMire_EventScript_QuestMarkerHatchCheck
	goto CanopyMire_EventScript_QuestMarkerExclaim
	end

CanopyMire_EventScript_QuestMarkerHatchCheck::
	setvar VAR_0x8004, SPECIES_LOTAD
	specialvar VAR_RESULT, CheckPartyHasSpeciesMon
	goto_if_eq VAR_RESULT, TRUE, CanopyMire_EventScript_QuestMarkerQuestion
	goto CanopyMire_EventScript_QuestMarkerExclaim
	end

CanopyMire_EventScript_QuestMarkerExclaim::
	applymovement LOCALID_CANOPY_MIRE_HERBALIST, Common_Movement_ExclamationMark
	end

CanopyMire_EventScript_QuestMarkerQuestion::
	applymovement LOCALID_CANOPY_MIRE_HERBALIST, Common_Movement_QuestionMark
	end

CanopyMire_EventScript_QuestMarkerEnd::
	end

@ Dungeon entrance sign, next to the entrance warp.
CanopyMire_EventScript_DungeonSign::
	msgbox CanopyMire_Text_DungeonSign, MSGBOX_SIGN
	end

@ Woodcutter NPC: one hearsay line only. No mechanics, no Eclipse.
@ Immersion: talk to him twice in one visit and he adds
@ a detail - boot prints by the old nest. A trace of
@ whoever takes the eggs, not a name.
CanopyMire_EventScript_Woodcutter::
	lock
	faceplayer
	goto_if_eq VAR_TEMP_1, 1, CanopyMire_EventScript_WoodcutterSecond
	setvar VAR_TEMP_1, 1
	msgbox CanopyMire_Text_Woodcutter, MSGBOX_DEFAULT
	release
	end

CanopyMire_EventScript_WoodcutterSecond::
	msgbox CanopyMire_Text_WoodcutterSecond, MSGBOX_DEFAULT
	release
	end

@ Immersion: a waterlogged notebook left in the mire.
@ Someone was counting eggs, page after page - and the
@ last page is torn out. Lore through exploration: the
@ egg trade and the missing eggs, for players who look.
CanopyMire_EventScript_Notebook::
	msgbox CanopyMire_Text_Notebook, MSGBOX_SIGN
	end

@ Herbalist NPC: two quests. (1) One-time hatch quest, tracked by
@ VAR_MIRE_HATCH_QUEST (0 not offered, 1 active, 2 done): she has
@ an old LOTAD egg that will not hatch and asks the player to
@ walk it out. Accept gives the egg (party-full check first,
@ Mart/dungeon boss-egg pattern); returning with a hatched
@ LOTAD takes it and pays 1 UNCOMMON TOKEN + 2 LEAF SHARDS
@ (bag-space check first). (2) The original repeatable fetch
@ quest, unchanged: 3 LEAF SHARDS -> 2 COMMON TOKENS. She brews
@ a tea from LEAF SHARDS for her old knees - a personal want,
@ nothing to do with the region. No new flags or vars.
CanopyMire_EventScript_Herbalist::
	lock
	faceplayer
	goto_if_eq VAR_MIRE_HATCH_QUEST, 1, CanopyMire_EventScript_HerbalistHatchCheck
	goto_if_eq VAR_MIRE_HATCH_QUEST, 2, CanopyMire_EventScript_HerbalistFetch
	@ State 0: offer the hatch quest first.
	msgbox CanopyMire_Text_HerbalistHatchOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CanopyMire_EventScript_HerbalistFetch
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, CanopyMire_EventScript_HerbalistHatchNoRoom
	playfanfare MUS_OBTAIN_ITEM
	message CanopyMire_Text_HerbalistHatchReceived
	waitfanfare
	giveegg SPECIES_LOTAD
	setvar VAR_MIRE_HATCH_QUEST, 1
	msgbox CanopyMire_Text_HerbalistHatchAccepted, MSGBOX_DEFAULT
	release
	end

@ State 1: hatched LOTAD in the party?
CanopyMire_EventScript_HerbalistHatchCheck::
	setvar VAR_0x8004, SPECIES_LOTAD
	specialvar VAR_RESULT, CheckPartyHasSpeciesMon
	goto_if_eq VAR_RESULT, FALSE, CanopyMire_EventScript_HerbalistHatchReminder
	@ Bag space for the whole reward FIRST, before taking the LOTAD.
	checkitemspace ITEM_UNCOMMON_TOKEN
	goto_if_eq VAR_RESULT, FALSE, CanopyMire_EventScript_HerbalistHatchBagFull
	checkitemspace ITEM_LEAF_SHARD, 2
	goto_if_eq VAR_RESULT, FALSE, CanopyMire_EventScript_HerbalistHatchBagFull
	setvar VAR_0x8004, SPECIES_LOTAD
	special RemovePartyMonBySpecies
	msgbox CanopyMire_Text_HerbalistHatchDone, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_UNCOMMON_TOKEN
	giveitem ITEM_LEAF_SHARD, 2
	setvar VAR_MIRE_HATCH_QUEST, 2
	release
	end

CanopyMire_EventScript_HerbalistHatchReminder::
	msgbox CanopyMire_Text_HerbalistHatchReminder, MSGBOX_DEFAULT
	goto CanopyMire_EventScript_HerbalistFetch
	end

CanopyMire_EventScript_HerbalistHatchNoRoom::
	msgbox CanopyMire_Text_HerbalistHatchNoRoom, MSGBOX_DEFAULT
	release
	end

CanopyMire_EventScript_HerbalistHatchBagFull::
	msgbox CanopyMire_Text_HerbalistHatchBagFull, MSGBOX_DEFAULT
	release
	end

@ The original repeatable fetch quest, unchanged in rewards and
@ text. Entry point relabelled only (lock/faceplayer already
@ done at the top of CanopyMire_EventScript_Herbalist).
CanopyMire_EventScript_HerbalistFetch::
	msgbox CanopyMire_Text_HerbalistOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CanopyMire_EventScript_HerbalistDecline
	checkitem ITEM_LEAF_SHARD, 3
	goto_if_eq VAR_RESULT, FALSE, CanopyMire_EventScript_HerbalistReminder
	checkitemspace ITEM_COMMON_TOKEN, 2
	goto_if_eq VAR_RESULT, FALSE, CanopyMire_EventScript_HerbalistNoRoom
	removeitem ITEM_LEAF_SHARD, 3
	msgbox CanopyMire_Text_HerbalistDone, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_COMMON_TOKEN, 2
	release
	end

CanopyMire_EventScript_HerbalistDecline::
	msgbox CanopyMire_Text_HerbalistDecline, MSGBOX_DEFAULT
	release
	end

CanopyMire_EventScript_HerbalistReminder::
	msgbox CanopyMire_Text_HerbalistReminder, MSGBOX_DEFAULT
	release
	end

CanopyMire_EventScript_HerbalistNoRoom::
	msgbox CanopyMire_Text_HerbalistNoRoom, MSGBOX_DEFAULT
	release
	end

@ Flavour NPC: one ordinary line about the Mire, which changes
@ after the boss is beaten for the first time (FLAG_MIRE_BOSS_BEATEN,
@ set in the dungeon boss-win script and never cleared). She only knows
@ hearsay - the big BRELOOM is gone and the mire feels calm.
@ No Eclipse, no villain talk, no mechanics.
@ (Oldale WestWatcher pattern: data/maps/OldaleTown/scripts.inc)
CanopyMire_EventScript_MireWatcher::
	lock
	faceplayer
	@ Immersion: after the May break-in she has heard
	@ the lab news too - the world reacts to the story,
	@ not just to the boss. Break-in first (newest
	@ event), then the boss flip, then the default.
	goto_if_set FLAG_MAY_BREAKIN_DONE, CanopyMire_EventScript_MireWatcherAfterBreakin
	goto_if_set FLAG_MIRE_BOSS_BEATEN, CanopyMire_EventScript_MireWatcherAfter
	msgbox CanopyMire_Text_MireWatcherBefore, MSGBOX_DEFAULT
	release
	end

CanopyMire_EventScript_MireWatcherAfterBreakin::
	msgbox CanopyMire_Text_MireWatcherAfterBreakin, MSGBOX_DEFAULT
	release
	end

CanopyMire_EventScript_MireWatcherAfter::
	msgbox CanopyMire_Text_MireWatcherAfter, MSGBOX_DEFAULT
	release
	end

CanopyMire_Text_DungeonSign:
	.string "CANOPY MIRE DUNGEON\n"
	.string "25 floors deep.\p"
	.string "Beat 9 trainers, then the\n"
	.string "BRELOOM, to climb higher.$"

CanopyMire_Text_Woodcutter::
	.string "I stopped cutting here.\n"
	.string "Eggs keep vanishing in the mire.$"

CanopyMire_Text_HerbalistOffer:
	.string "My tea needs LEAF SHARDS.\n"
	.string "It soothes my old knees.\p"
	.string "Bring me 3 LEAF SHARDS and\n"
	.string "I'll pay 2 COMMON TOKENS.\p"
	.string "Will you help an old woman?$"

CanopyMire_Text_HerbalistDecline:
	.string "No trouble, dear.\n"
	.string "My knees can wait a little.$"

CanopyMire_Text_HerbalistReminder:
	.string "You don't have 3 LEAF SHARDS\n"
	.string "yet. The mire grows plenty.$"

CanopyMire_Text_HerbalistDone:
	.string "Oh, lovely! These will do\n"
	.string "just fine for my tea.\p"
	.string "Here, 2 COMMON TOKENS,\n"
	.string "as I promised. Thank you!$"

CanopyMire_Text_HerbalistNoRoom:
	.string "Your BAG is full!\n"
	.string "Make some room first.$"

CanopyMire_Text_HerbalistHatchOffer:
	.string "I have an old LOTAD egg.\n"
	.string "It just will not hatch.\p"
	.string "Walk it out for me, dear?\n"
	.string "My legs can't walk far now.$"

CanopyMire_Text_HerbalistHatchReceived:
	.string "{PLAYER} received the LOTAD EGG!$"

CanopyMire_Text_HerbalistHatchAccepted:
	.string "Thank you, dear!\n"
	.string "Walk with it and it hatches.\p"
	.string "Bring the LOTAD back to me\n"
	.string "when it does, won't you?$"

CanopyMire_Text_HerbalistHatchNoRoom:
	.string "Your party is full, dear!\n"
	.string "Make some room first.$"

CanopyMire_Text_HerbalistHatchReminder:
	.string "That LOTAD egg still needs\n"
	.string "walking, dear. Keep at it!$"

CanopyMire_Text_HerbalistHatchDone:
	.string "Oh! It hatched! Look at it!\p"
	.string "Take 1 UNCOMMON TOKEN and\n"
	.string "2 LEAF SHARDS as thanks.$"

CanopyMire_Text_HerbalistHatchBagFull:
	.string "Your BAG is full, dear!\n"
	.string "Make some room first.$"

CanopyMire_Text_MireWatcherBefore:
	.string "The mire is so quiet today.\n"
	.string "Only the SHROOMISH rustle.$"

CanopyMire_Text_MireWatcherAfter:
	.string "The big BRELOOM is gone!\n"
	.string "You beat it? The mire feels calm.$"

@ --- Immersion ---
CanopyMire_Text_WoodcutterSecond:
	.string "Saw boot prints by the old nest.\n"
	.string "Big ones. Not mine.$"

CanopyMire_Text_MireWatcherAfterBreakin:
	.string "Folks say the LAB was broken into.\n"
	.string "An egg, gone. Just like here.$"

CanopyMire_Text_Notebook:
	.string "A waterlogged notebook.\n"
	.string "Page after page of egg counts.\p"
	.string "The last page is torn out.$"

@ Aqua/Magma first-entry cutscene. Plays automatically when the player
@ steps north from either warp (coord triggers in map.json), or when
@ the player talks to either grunt first. Magma claims the mire's
@ eggs, Aqua says the mire swallows everything, and they argue
@ about someone buying eggs and shards in bulk. Nobody names
@ anyone and nothing is explained; the grunts are just as
@ confused as the player. Then they catch the player staring
@ and turn on them. Magma battles first, then Aqua.
@ VAR_MIRE_GRUNT_STATE is only set to 1 at the very end, after
@ both grunts are beaten, so if the player loses either battle
@ and whites out, the coord triggers still fire and the scene
@ replays. (Route102 pattern: data/maps/Route102/scripts.inc)
CanopyMire_EventScript_GruntScene::
	lockall
	goto_if_set FLAG_MIRE_GRUNTS_DONE, CanopyMire_EventScript_GruntSceneEnd
	@ Magma steps toward Aqua to argue, Aqua steps up to answer
	@ him. In-place steps only: the grunts stand shoulder to
	@ shoulder (10,16)/(11,16), so a real step sideways would
	@ walk into each other, and the Mire layout .bin is not
	@ present locally to verify any tile. The argument opens
	@ with a beat of silence before the first line.
	applymovement LOCALID_CANOPY_MIRE_GRUNT_MAGMA, Common_Movement_WalkInPlaceFasterRight
	applymovement LOCALID_CANOPY_MIRE_GRUNT_AQUA, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	delay 20
	msgbox CanopyMire_Text_GruntSceneMagmaWant, MSGBOX_DEFAULT
	msgbox CanopyMire_Text_GruntSceneAquaDoubt, MSGBOX_DEFAULT
	msgbox CanopyMire_Text_GruntSceneMagmaHint, MSGBOX_DEFAULT
	@ Aqua is caught by the buyer detail - a "?" over her head
	@ before she answers. Question bubbles are silent.
	applymovement LOCALID_CANOPY_MIRE_GRUNT_AQUA, Common_Movement_QuestionMark
	waitmovement 0
	delay 10
	msgbox CanopyMire_Text_GruntSceneAquaHint, MSGBOX_DEFAULT
	@ The argument dies. A pause, then both turn on the player
	@ at once - slow, quiet turns, the mire gone still - with
	@ "!" bubbles and the pin sound.
	delay 30
	applymovement LOCALID_CANOPY_MIRE_GRUNT_MAGMA, Common_Movement_FaceDown
	applymovement LOCALID_CANOPY_MIRE_GRUNT_AQUA, Common_Movement_FaceDown
	waitmovement 0
	applymovement LOCALID_CANOPY_MIRE_GRUNT_MAGMA, Common_Movement_ExclamationMark
	applymovement LOCALID_CANOPY_MIRE_GRUNT_AQUA, Common_Movement_ExclamationMark
	playse SE_PIN
	waitmovement 0
	delay 20
	msgbox CanopyMire_Text_GruntSceneCaughtListening, MSGBOX_DEFAULT
	msgbox CanopyMire_Text_GruntSceneMagmaChallenge, MSGBOX_DEFAULT
	@ Magma steps up to the player before the battle.
	applymovement LOCALID_CANOPY_MIRE_GRUNT_MAGMA, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	delay 20
	setvar VAR_LAST_TALKED, LOCALID_CANOPY_MIRE_GRUNT_MAGMA
	trainerbattle_object LOCALID_CANOPY_MIRE_GRUNT_MAGMA, TRAINER_GRUNT_MIRE_MAGMA, CanopyMire_Text_GruntMagmaIntro, CanopyMire_Text_GruntMagmaDefeated
	msgbox CanopyMire_Text_GruntSceneAquaStepsIn, MSGBOX_DEFAULT
	@ Aqua steps up to the player before her battle.
	applymovement LOCALID_CANOPY_MIRE_GRUNT_AQUA, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	delay 20
	setvar VAR_LAST_TALKED, LOCALID_CANOPY_MIRE_GRUNT_AQUA
	trainerbattle_object LOCALID_CANOPY_MIRE_GRUNT_AQUA, TRAINER_GRUNT_MIRE_AQUA, CanopyMire_Text_GruntAquaIntro, CanopyMire_Text_GruntAquaDefeated
	setflag FLAG_MIRE_GRUNTS_DONE
	setvar VAR_MIRE_GRUNT_STATE, 1
	setflag FLAG_HIDE_MIRE_GRUNT_MAGMA
	setflag FLAG_HIDE_MIRE_GRUNT_AQUA
	msgbox CanopyMire_Text_GruntSceneAfterBattle, MSGBOX_DEFAULT
	releaseall
	end

CanopyMire_EventScript_GruntSceneEnd::
	releaseall
	end

CanopyMire_Text_GruntSceneMagmaWant:
	.string "TEAM MAGMA GRUNT: The eggs in\n"
	.string "this mire are ours.\p"
	.string "They keep vanishing, and I want\n"
	.string "to know where they go!$"

CanopyMire_Text_GruntSceneAquaDoubt:
	.string "TEAM AQUA GRUNT: Ours? Please.\n"
	.string "This mire swallows all.\p"
	.string "Eggs, shards, boots.\n"
	.string "Nothing comes back out!$"

CanopyMire_Text_GruntSceneMagmaHint:
	.string "TEAM MAGMA GRUNT: Someone is\n"
	.string "buying eggs and shards in bulk.$"

CanopyMire_Text_GruntSceneAquaHint:
	.string "TEAM AQUA GRUNT: And the rare\n"
	.string "ones vanish first.$"

CanopyMire_Text_GruntSceneCaughtListening:
	.string "TEAM MAGMA GRUNT: ...What are\n"
	.string "YOU staring at?\p"
	.string "TEAM AQUA GRUNT: Yeah!\n"
	.string "You heard all that, huh?$"

CanopyMire_Text_GruntSceneMagmaChallenge:
	.string "TEAM MAGMA GRUNT: You think\n"
	.string "you can just listen in?\p"
	.string "Let's see you fight\n"
	.string "after I beat you!$"

CanopyMire_Text_GruntMagmaIntro:
	.string "TEAM MAGMA GRUNT: You want\n"
	.string "the eggs? Beat me first!$"

CanopyMire_Text_GruntMagmaDefeated:
	.string "TEAM MAGMA GRUNT: Ugh...\n"
	.string "Sunk in the mud again...$"

CanopyMire_Text_GruntSceneAquaStepsIn:
	.string "TEAM AQUA GRUNT: My turn now.\n"
	.string "I will finish this!$"

CanopyMire_Text_GruntAquaIntro:
	.string "TEAM AQUA GRUNT: The mire\n"
	.string "does not scare me.\p"
	.string "You do not either!$"

CanopyMire_Text_GruntAquaDefeated:
	.string "TEAM AQUA GRUNT: Argh!\n"
	.string "Even the mud beats me...$"

CanopyMire_Text_GruntSceneAfterBattle:
	.string "TEAM MAGMA GRUNT: Fine...\n"
	.string "We will go. But we will be back!\p"
	.string "TEAM AQUA GRUNT: Yeah...\n"
	.string "Something here is wrong.$"
