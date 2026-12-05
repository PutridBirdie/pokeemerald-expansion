@ Tidal Coves - Water grind area (Water Shard home).
@ Donor layout: DewfordTown (20x20, gTileset_General + gTileset_Dewford).
@ The donor tilemap is beach sand with a surfable pool in the north-east
@ (verified in data/layouts/DewfordTown/map.bin: MB_OCEAN_WATER at
@ x=11-12, y=0-8 and x=11-19, y=7-10). It has NO tall-grass / encounter
@ tiles, so the land_mons table in wild_encounters.json stays dormant
@ until rock-pool encounter tiles are painted in Porymap. Surf and
@ fishing work on the donor tiles as-is.
@ The old roaming Gyarados boss is gone: the Coves are now a dungeon
@ (data/maps/TidalCovesFloor). Warp [2] at (13,11), where the boss
@ stood, is the dungeon entrance. The lobby keeps its surf/fishing
@ encounters (wild_encounters.json entry untouched); the land table
@ stays dormant until rock-pool encounter tiles are painted in Porymap.
@ No catching anywhere (global). Wild egg/shard drops and the drop
@ feedback message are global - nothing re-implemented here.

TidalCoves_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, TidalCoves_OnFrame
	map_script MAP_SCRIPT_ON_LOAD, TidalCoves_OnLoad
	.byte 0

@ Reset the quest-marker timer on map entry. VAR_TEMP_3 is the
@ frame-table gate (it must stay 0 for the OnFrame script to run
@ every frame) and VAR_TEMP_4 is the frame counter. Both are
@ scratch — no other TidalCoves script uses them.
TidalCoves_OnLoad::
	setvar VAR_TEMP_3, 0
	setvar VAR_TEMP_4, 0
	@ Immersion scratch: VAR_TEMP_1 tracks whether the
	@ beachgoer has been talked to once this visit
	@ (second talk shows her follow-up line). Temp
	@ vars are cleared on map load anyway; reset here
	@ to match the marker vars above. (VAR_TEMP_2 is
	@ the fisher's party slot - do not use it here.)
	setvar VAR_TEMP_1, 0
	end

TidalCoves_OnFrame:
	map_script_2 VAR_TEMP_3, 0, TidalCoves_EventScript_QuestMarker
	.2byte 0

@ Quest marker — one OnFrame script for BOTH quest NPCs, on the
@ same 120-frame pulse (timer untouched). The bubble only lasts
@ ~1 second, so this re-shows it every 120 frames. Same pulsing
@ pattern as Oldale (a6a700cc).
@ Sailor (unchanged): "!" when the player holds fewer than
@ 3 WATER SHARDS, "?" when holding 3+ (ready to hand in).
@ The sailor quest is repeatable and stateless, so there is no
@ "done" state — it re-offers after every hand-in.
@ Fisher: "!" while the Feebas quest is unoffered
@ (VAR_COVES_FEEBAS_QUEST == 0), "?" while it is active
@ (== 1) and the player carries a FEEBAS EGG, nothing once
@ it is done (== 2).
@ NOTE (5 Dec 2026): this marker used to pulse every 120 frames, but an
@ OnFrame entry that matches every frame eats ALL player input (the engine
@ checks TryRunOnFrameMapScript before Start/movement), soft-locking the
@ game on map entry. It is now one-shot per entry: it sets VAR_TEMP_3 to 1
@ on its first run so the entry stops matching. The bubble shows once when
@ the player walks in; the quest log is the persistent record.
TidalCoves_EventScript_QuestMarker::
	setvar VAR_TEMP_3, 1
	@ Blue-screen fix (same as the lab Birch crash): the sailor
	@ and the fisher can sit outside the engine's object-spawn
	@ view on entry, so force-spawn them before any bubble.
	@ addobject is a no-op if they are already there.
	addobject LOCALID_TIDAL_COVES_SAILOR
	addobject LOCALID_TIDAL_COVES_FISHER
	@ --- Sailor ---
	checkitem ITEM_WATER_SHARD, 3
	goto_if_eq VAR_RESULT, TRUE, TidalCoves_EventScript_QuestMarkerSailorQuestion
	applymovement LOCALID_TIDAL_COVES_SAILOR, Common_Movement_ExclamationMark
	goto TidalCoves_EventScript_QuestMarkerFisher

TidalCoves_EventScript_QuestMarkerSailorQuestion::
	applymovement LOCALID_TIDAL_COVES_SAILOR, Common_Movement_QuestionMark

TidalCoves_EventScript_QuestMarkerFisher::
	goto_if_eq VAR_COVES_FEEBAS_QUEST, 0, TidalCoves_EventScript_QuestMarkerFisherExclaim
	goto_if_eq VAR_COVES_FEEBAS_QUEST, 1, TidalCoves_EventScript_QuestMarkerFisherCheck
	end

TidalCoves_EventScript_QuestMarkerFisherExclaim::
	applymovement LOCALID_TIDAL_COVES_FISHER, Common_Movement_ExclamationMark
	end

TidalCoves_EventScript_QuestMarkerFisherCheck::
	setvar VAR_0x8004, SPECIES_FEEBAS
	specialvar VAR_RESULT, CheckPartyHasSpeciesEgg
	goto_if_eq VAR_RESULT, TRUE, TidalCoves_EventScript_QuestMarkerFisherQuestion
	end

TidalCoves_EventScript_QuestMarkerFisherQuestion::
	applymovement LOCALID_TIDAL_COVES_FISHER, Common_Movement_QuestionMark
	end

TidalCoves_EventScript_QuestMarkerEnd::
	end

@ Dungeon entrance sign, next to the entrance warp.
TidalCoves_EventScript_DungeonSign::
	msgbox TidalCoves_Text_DungeonSign, MSGBOX_SIGN
	end

TidalCoves_Text_DungeonSign:
	.string "TIDAL COVES DUNGEON\n"
	.string "25 floors deep.\p"
	.string "Beat 9 trainers, then the\n"
	.string "GYARADOS, to climb higher.$"

@ Fisher NPC (b): the FEEBAS quest, one-time, NOT repeatable.
@ The rarest ask of the four area quests, hence the RARE TOKEN.
@ Tracked by VAR_COVES_FEEBAS_QUEST (0x4115, defined in vars.h):
@ 0 = not offered, 1 = accepted, 2 = done.
@ State 0: offer (YESNO), building on his hearsay line; decline
@ shows the hearsay line. State 1: check for a FEEBAS EGG with
@ CheckPartyHasSpeciesEgg, then the Oldale Q2 egg hand-in pattern
@ (ChoosePartyMon / IsSelectedMonEgg / GetSelectedMonNicknameAndSpecies
@ switch / RemoveSelectedPartyMon) to take exactly that egg.
@ Bag space for BOTH rewards is checked before the egg is taken.
@ State 2: one short done line. No Eclipse, no mechanics lecture.
@ Stands at (18, 10) on the sand, facing up at the pool.
TidalCoves_EventScript_Fisher::
	lock
	faceplayer
	goto_if_eq VAR_COVES_FEEBAS_QUEST, 0, TidalCoves_EventScript_FisherOffer
	goto_if_eq VAR_COVES_FEEBAS_QUEST, 1, TidalCoves_EventScript_FisherCheck
	msgbox TidalCoves_Text_FisherDone, MSGBOX_DEFAULT
	release
	end

TidalCoves_EventScript_FisherOffer::
	msgbox TidalCoves_Text_FisherOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, TidalCoves_EventScript_FisherDecline
	setvar VAR_COVES_FEEBAS_QUEST, 1
	msgbox TidalCoves_Text_FisherAccepted, MSGBOX_DEFAULT
	release
	end

TidalCoves_EventScript_FisherDecline::
	msgbox TidalCoves_Text_Fisher, MSGBOX_DEFAULT
	release
	end

TidalCoves_EventScript_FisherCheck::
	setvar VAR_0x8004, SPECIES_FEEBAS
	specialvar VAR_RESULT, CheckPartyHasSpeciesEgg
	goto_if_eq VAR_RESULT, FALSE, TidalCoves_EventScript_FisherReminder
	specialvar VAR_RESULT, CountPartyEggs
	goto_if_eq VAR_RESULT, 0, TidalCoves_EventScript_FisherReminder
	msgbox TidalCoves_Text_FisherChooseEgg, MSGBOX_DEFAULT
	special ChoosePartyMon
	goto_if_ge VAR_0x8004, PARTY_SIZE, TidalCoves_EventScript_FisherCancelled
	copyvar VAR_TEMP_2, VAR_0x8004
	special IsSelectedMonEgg
	goto_if_eq VAR_RESULT, FALSE, TidalCoves_EventScript_FisherNotEgg
	getpartysize
	goto_if_eq VAR_RESULT, 1, TidalCoves_EventScript_FisherOnlyMon
	specialvar VAR_RESULT, GetSelectedMonNicknameAndSpecies
	switch VAR_RESULT
	case SPECIES_FEEBAS, TidalCoves_EventScript_FisherReward
	msgbox TidalCoves_Text_FisherWrongEgg, MSGBOX_DEFAULT
	release
	end

TidalCoves_EventScript_FisherReminder::
	msgbox TidalCoves_Text_FisherReminder, MSGBOX_DEFAULT
	release
	end

TidalCoves_EventScript_FisherCancelled::
	msgbox TidalCoves_Text_FisherCancelled, MSGBOX_DEFAULT
	release
	end

TidalCoves_EventScript_FisherNotEgg::
	msgbox TidalCoves_Text_FisherNotEgg, MSGBOX_DEFAULT
	release
	end

TidalCoves_EventScript_FisherOnlyMon::
	msgbox TidalCoves_Text_FisherOnlyMon, MSGBOX_DEFAULT
	release
	end

TidalCoves_EventScript_FisherReward::
	@ Bag space for BOTH rewards is checked BEFORE the egg
	@ is taken, so a full bag keeps the egg and the quest
	@ stays active (var stays 1).
	checkitemspace ITEM_RARE_TOKEN
	goto_if_eq VAR_RESULT, FALSE, TidalCoves_EventScript_FisherNoRoom
	checkitemspace ITEM_WATER_SHARD, 3
	goto_if_eq VAR_RESULT, FALSE, TidalCoves_EventScript_FisherNoRoom
	copyvar VAR_0x8004, VAR_TEMP_2
	special RemoveSelectedPartyMon
	msgbox TidalCoves_Text_FisherThanks, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_RARE_TOKEN
	giveitem ITEM_WATER_SHARD, 3
	setvar VAR_COVES_FEEBAS_QUEST, 2
	release
	end

TidalCoves_EventScript_FisherNoRoom::
	msgbox TidalCoves_Text_FisherNoRoom, MSGBOX_DEFAULT
	release
	end

@ NOTE: TidalCoves_Text_Fisher was referenced by the old fisher
@ script but never defined anywhere in the repo — this defines it
@ with his original hearsay line, used as the decline line.
TidalCoves_Text_Fisher:
	.string "They say a FEEBAS hides in\n"
	.string "one pool here. Just one.$"

TidalCoves_Text_FisherOffer:
	.string "They say a FEEBAS hides in\n"
	.string "one pool here. Just one.\p"
	.string "Bring me a FEEBAS EGG to\n"
	.string "prove it's real.\p"
	.string "1 RARE TOKEN and 3 WATER\n"
	.string "SHARDS for it. Deal?$"

TidalCoves_Text_FisherAccepted:
	.string "A FEEBAS EGG, mind.\n"
	.string "Still in its shell!$"

TidalCoves_Text_FisherReminder:
	.string "Still no FEEBAS EGG?\n"
	.string "Keep checking the pools.$"

TidalCoves_Text_FisherChooseEgg:
	.string "Pick the FEEBAS EGG\n"
	.string "from your party.$"

TidalCoves_Text_FisherCancelled:
	.string "Changed your mind?\n"
	.string "Come back any time.$"

TidalCoves_Text_FisherNotEgg:
	.string "That's not an EGG at all!\n"
	.string "Pick an EGG, friend.$"

TidalCoves_Text_FisherOnlyMon:
	.string "That's your only POKéMON!\n"
	.string "I can't take that one.$"

TidalCoves_Text_FisherWrongEgg:
	.string "That's not a FEEBAS EGG.\n"
	.string "Bring me a FEEBAS EGG.$"

TidalCoves_Text_FisherNoRoom:
	.string "Your BAG is full!\n"
	.string "Make some room first.$"

TidalCoves_Text_FisherThanks:
	.string "A FEEBAS EGG! It's real!\n"
	.string "I knew it all along!\p"
	.string "Here - 1 RARE TOKEN\n"
	.string "and 3 WATER SHARDS.$"

TidalCoves_Text_FisherDone:
	.string "Thanks to you, I know now.\n"
	.string "A FEEBAS lives in our cove.$"

@ Quest-giver (a): a sailor who packs WATER SHARDS round his catch
@ to keep it cold. Repeatable fetch, Oldale Q1 pattern: offer (YESNO),
@ check item count, take items, give reward. No new flag/var: every
@ talk re-offers, so it repeats as-is.
@ Stands at (8, 12) on open sand, facing down toward the entrance.
@ Tile verified in the Dewford donor map.bin: raw 0x3124, collision 0,
@ MB_SAND, same signature as the grunt/trigger tiles; all 4 neighbours
@ walkable; clear of the boss roam (x=11-15, y=11-12).
TidalCoves_EventScript_QuestGiver::
	lock
	faceplayer
	msgbox TidalCoves_Text_QuestOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, TidalCoves_EventScript_QuestDecline
	checkitem ITEM_WATER_SHARD, 3
	goto_if_eq VAR_RESULT, FALSE, TidalCoves_EventScript_QuestReminder
	checkitemspace ITEM_COMMON_TOKEN, 2
	goto_if_eq VAR_RESULT, FALSE, TidalCoves_EventScript_QuestNoRoom
	removeitem ITEM_WATER_SHARD, 3
	msgbox TidalCoves_Text_QuestDone, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_COMMON_TOKEN, 2
	release
	end

TidalCoves_EventScript_QuestDecline::
	msgbox TidalCoves_Text_QuestDecline, MSGBOX_DEFAULT
	release
	end

TidalCoves_EventScript_QuestReminder::
	msgbox TidalCoves_Text_QuestReminder, MSGBOX_DEFAULT
	release
	end

TidalCoves_EventScript_QuestNoRoom::
	msgbox TidalCoves_Text_QuestNoRoom, MSGBOX_DEFAULT
	release
	end

TidalCoves_Text_QuestOffer::
	.string "I pack WATER SHARDS round\n"
	.string "my catch to keep it cold.\p"
	.string "Bring me 3 and I'll give\n"
	.string "you 2 COMMON TOKENS. Deal?$"

TidalCoves_Text_QuestDone::
	.string "Cold as the deep sea!\n"
	.string "Here, 2 COMMON TOKENS.\p"
	.string "Find more SHARDS and I'll\n"
	.string "pay you again any time.$"

TidalCoves_Text_QuestReminder::
	.string "I still need 3 WATER SHARDS\n"
	.string "for my fish box.$"

TidalCoves_Text_QuestDecline::
	.string "Fair enough.\n"
	.string "The fish can wait.$"

TidalCoves_Text_QuestNoRoom::
	.string "Your BAG is full!\n"
	.string "Make some room first.$"

@ Flavour NPC (c): a beachgoer whose line changes after the boss
@ is beaten for the first time (FLAG_COVES_BOSS_BEATEN, set in the
@ dungeon floor boss-win script and never cleared). Hearsay only: she noticed
@ the big GYARADOS is gone and the cove feels calm, nothing more.
@ No Eclipse, no villain talk, no mechanics.
@ Stands at (3, 17) on open sand at the west end of the south shore,
@ facing right toward the entrance and the grunts' old spot.
@ Tile verified the same way as the sailor: raw 0x3124, collision 0,
@ MB_SAND; all 4 neighbours walkable.
TidalCoves_EventScript_Beachgoer::
	lock
	faceplayer
	@ Immersion: talk to her twice in one visit and she
	@ adds a detail - the tide brings in an empty
	@ eggshell. A trace of the missing eggs, not a name.
	@ Then the break-in flip (newest event), then the
	@ boss flip, then the default. No quest logic here.
	goto_if_eq VAR_TEMP_1, 1, TidalCoves_EventScript_BeachgoerSecond
	setvar VAR_TEMP_1, 1
	goto_if_set FLAG_MAY_BREAKIN_DONE, TidalCoves_EventScript_BeachgoerAfterBreakin
	goto_if_set FLAG_COVES_BOSS_BEATEN, TidalCoves_EventScript_BeachgoerAfter
	msgbox TidalCoves_Text_BeachgoerBefore, MSGBOX_DEFAULT
	release
	end

TidalCoves_EventScript_BeachgoerSecond::
	msgbox TidalCoves_Text_BeachgoerSecond, MSGBOX_DEFAULT
	release
	end

TidalCoves_EventScript_BeachgoerAfterBreakin::
	msgbox TidalCoves_Text_BeachgoerAfterBreakin, MSGBOX_DEFAULT
	release
	end

@ Immersion: a bottle washed up on the south sand, with
@ a note inside about the FEEBAS. Lore through
@ exploration: the cove's legend, for players who look.
@ No quest change - the fisher's quest is untouched.
TidalCoves_EventScript_Bottle::
	msgbox TidalCoves_Text_Bottle, MSGBOX_SIGN
	end

TidalCoves_EventScript_BeachgoerAfter::
	msgbox TidalCoves_Text_BeachgoerAfter, MSGBOX_DEFAULT
	release
	end

TidalCoves_Text_BeachgoerBefore::
	.string "The rock pools here are\n"
	.string "lovely at low tide.$"

TidalCoves_Text_BeachgoerAfter::
	.string "The big GYARADOS is gone!\n"
	.string "The cove feels calm again.$"

@ --- Immersion ---
TidalCoves_Text_BeachgoerSecond:
	.string "The tide brings in strange things.\n"
	.string "Bottles. Boots. Once, an eggshell.$"

TidalCoves_Text_BeachgoerAfterBreakin:
	.string "They broke into the LAB!\n"
	.string "Took an egg from Littleroot.$"

TidalCoves_Text_Bottle:
	.string "A bottle, washed up on the sand.\n"
	.string "Inside, a note:\p"
	.string "'The FEEBAS is real.\n"
	.string "Tell no one.'$"

@ Aqua/Magma first-entry cutscene (Route102 pattern): plays automatically
@ when the player steps onto (10,18) or (11,18) just inside either
@ arrival warp, or when the player talks to either grunt first.
@ The grunts argue over the cove pool and the rare FEEBAS egg in it.
@ One vague hint each that someone else is buying up the rare eggs;
@ neither grunt knows who, and Eclipse is never named. No MASTER BALL
@ beat here, Route 102 already covers BALLS not working.
@ VAR_COVES_GRUNT_STATE is only set to 1 at the very end, after both
@ grunts are beaten, so if the player loses either battle and whites
@ out, the coord triggers still fire and the scene replays.
@ Grunts stand at (12,17) Magma and (13,17) Aqua: the suggested
@ (10,16)/(11,16) tiles are impassable in the donor map.bin
@ (collision bit set), so these are the nearest walkable sand tiles
@ just inside the entrance, south of the boss roam (y=11-12).
TidalCoves_EventScript_GruntScene::
	lockall
	goto_if_set FLAG_COVES_GRUNTS_DONE, TidalCoves_EventScript_GruntSceneEnd
	delay 10
	@ Magma faces Aqua to claim the pool; Aqua faces Magma to answer.
	applymovement LOCALID_TIDAL_COVES_GRUNT_MAGMA, Common_Movement_WalkInPlaceFasterRight
	applymovement LOCALID_TIDAL_COVES_GRUNT_AQUA, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox TidalCoves_Text_GruntSceneMagmaClaim, MSGBOX_DEFAULT
	@ Aqua steps up toward the pool as he claims the FEEBAS in it.
	applymovement LOCALID_TIDAL_COVES_GRUNT_AQUA, Common_Movement_WalkUp
	waitmovement 0
	msgbox TidalCoves_Text_GruntSceneAquaClaim, MSGBOX_DEFAULT
	msgbox TidalCoves_Text_GruntSceneMagmaHint, MSGBOX_DEFAULT
	@ Aqua steps back down to Magma before answering.
	applymovement LOCALID_TIDAL_COVES_GRUNT_AQUA, Common_Movement_WalkDown
	waitmovement 0
	msgbox TidalCoves_Text_GruntSceneAquaHint, MSGBOX_DEFAULT
	@ Beat: the grunts notice the player standing there.
	delay 20
	applymovement LOCALID_TIDAL_COVES_GRUNT_MAGMA, Common_Movement_ExclamationMark
	applymovement LOCALID_TIDAL_COVES_GRUNT_AQUA, Common_Movement_ExclamationMark
	playse SE_PIN
	waitmovement 0
	delay 10
	@ Magma steps down toward the player; Aqua turns on the player.
	applymovement LOCALID_TIDAL_COVES_GRUNT_MAGMA, Common_Movement_WalkDown
	applymovement LOCALID_TIDAL_COVES_GRUNT_AQUA, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox TidalCoves_Text_GruntSceneCaughtStaring, MSGBOX_DEFAULT
	msgbox TidalCoves_Text_GruntSceneMagmaChallenge, MSGBOX_DEFAULT
	delay 20
	setvar VAR_LAST_TALKED, LOCALID_TIDAL_COVES_GRUNT_MAGMA
	trainerbattle_object LOCALID_TIDAL_COVES_GRUNT_MAGMA, TRAINER_GRUNT_COVES_MAGMA, TidalCoves_Text_GruntMagmaIntro, TidalCoves_Text_GruntMagmaDefeated
	@ Aqua steps into Magma's old spot to take his turn.
	applymovement LOCALID_TIDAL_COVES_GRUNT_AQUA, Common_Movement_WalkLeft
	waitmovement 0
	msgbox TidalCoves_Text_GruntSceneAquaStepsIn, MSGBOX_DEFAULT
	delay 20
	setvar VAR_LAST_TALKED, LOCALID_TIDAL_COVES_GRUNT_AQUA
	trainerbattle_object LOCALID_TIDAL_COVES_GRUNT_AQUA, TRAINER_GRUNT_COVES_AQUA, TidalCoves_Text_GruntAquaIntro, TidalCoves_Text_GruntAquaDefeated
	setflag FLAG_COVES_GRUNTS_DONE
	setvar VAR_COVES_GRUNT_STATE, 1
	setflag FLAG_HIDE_COVES_GRUNT_MAGMA
	setflag FLAG_HIDE_COVES_GRUNT_AQUA
	@ Beaten, both turn their backs on the player and the pool.
	applymovement LOCALID_TIDAL_COVES_GRUNT_MAGMA, Common_Movement_WalkInPlaceFasterUp
	applymovement LOCALID_TIDAL_COVES_GRUNT_AQUA, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox TidalCoves_Text_GruntSceneAfterBattle, MSGBOX_DEFAULT
	removeobject LOCALID_TIDAL_COVES_GRUNT_MAGMA
	removeobject LOCALID_TIDAL_COVES_GRUNT_AQUA
	releaseall
	end

TidalCoves_EventScript_GruntSceneEnd::
	releaseall
	end

TidalCoves_Text_GruntSceneMagmaClaim:
	.string "TEAM MAGMA GRUNT: This pool\n"
	.string "belongs to TEAM MAGMA now.\p"
	.string "That rare egg in the water?\n"
	.string "It's ours. Hands off!$"

TidalCoves_Text_GruntSceneAquaClaim:
	.string "TEAM AQUA GRUNT: Your pool?\n"
	.string "Don't make me laugh.\p"
	.string "The sea belongs to AQUA.\n"
	.string "That FEEBAS is ours!$"

TidalCoves_Text_GruntSceneMagmaHint:
	.string "TEAM MAGMA GRUNT: FEEBAS?\n"
	.string "You can't even find it.\p"
	.string "Someone keeps buying the\n"
	.string "rare eggs before we do!$"

TidalCoves_Text_GruntSceneAquaHint:
	.string "TEAM AQUA GRUNT: Buying them?\n"
	.string "Who would pay for eggs?\p"
	.string "Whatever. The pool is ours.\n"
	.string "Get lost, MAGMA!$"

TidalCoves_Text_GruntSceneCaughtStaring:
	.string "TEAM MAGMA GRUNT: Hey. You.\n"
	.string "Quit staring at our pool.\p"
	.string "TEAM AQUA GRUNT: Yeah!\n"
	.string "You want the FEEBAS too?$"

TidalCoves_Text_GruntSceneMagmaChallenge:
	.string "TEAM MAGMA GRUNT: Think you\n"
	.string "can just walk in here?\p"
	.string "Battle me first.\n"
	.string "Then we'll talk!$"

TidalCoves_Text_GruntMagmaIntro:
	.string "TEAM MAGMA GRUNT: I'll burn\n"
	.string "you out of this cove!$"

TidalCoves_Text_GruntMagmaDefeated:
	.string "TEAM MAGMA GRUNT: Grr…\n"
	.string "My TORKOAL…$"

TidalCoves_Text_GruntSceneAquaStepsIn:
	.string "TEAM AQUA GRUNT: My turn.\n"
	.string "Watch and learn, MAGMA!$"

TidalCoves_Text_GruntAquaIntro:
	.string "TEAM AQUA GRUNT: The sea\n"
	.string "washes MAGMA away!$"

TidalCoves_Text_GruntAquaDefeated:
	.string "TEAM AQUA GRUNT: Ugh…\n"
	.string "Even the sea lost…$"

TidalCoves_Text_GruntSceneAfterBattle:
	.string "TEAM MAGMA GRUNT: Fine.\n"
	.string "Keep your stinking pool.\p"
	.string "TEAM AQUA GRUNT: Hmph.\n"
	.string "We'll be back for it.$"
