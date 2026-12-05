@ Sunbaked Quarry - Fire grind area (Badge 1, first wild Sun Shard source).
@ Donor layout: Terra Cave Entrance (20x20, General + Cave tilesets).
@ The old roaming Tyranitar boss is gone: the Quarry is now a dungeon
@ (data/maps/SunbakedQuarryFloor). Warp [2] at (10,7), where the boss
@ stood, is the dungeon entrance. The lobby has no wild encounters
@ any more (no MAP_SUNBAKED_QUARRY entry in wild_encounters.json).

SunbakedQuarry_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, SunbakedQuarry_OnFrame
	map_script MAP_SCRIPT_ON_LOAD, SunbakedQuarry_OnLoad
	.byte 0

@ Reset the quest-marker timer on map entry. VAR_TEMP_3 is the
@ frame-table gate (it must stay 0 for the OnFrame script to run
@ every frame) and VAR_TEMP_4 is the frame counter. Both are
@ scratch — no other SunbakedQuarry script uses them.
SunbakedQuarry_OnLoad::
	setvar VAR_TEMP_3, 0
	setvar VAR_TEMP_4, 0
	@ Immersion scratch: VAR_TEMP_1 tracks whether the
	@ quarry worker has been talked to once this visit
	@ (second talk shows his follow-up line). Temp
	@ vars are cleared on map load anyway; reset here
	@ to match the marker vars above.
	setvar VAR_TEMP_1, 0
	end

SunbakedQuarry_OnFrame:
	map_script_2 VAR_TEMP_3, 0, SunbakedQuarry_EventScript_QuestMarker
	.2byte 0

@ Quest marker — a "!" bubble over the potter when the
@ player holds fewer than 2 SUN SHARDS, a "?" when holding
@ 2+ (ready to hand in). Same pulsing pattern as Oldale
@ (a6a700cc): the bubble only lasts ~1 second, so this OnFrame
@ script re-shows it every 120 frames. The quest is repeatable
@ and stateless, so there is no "done" state — it re-offers
@ after every hand-in.
@ NOTE (5 Dec 2026): this marker used to pulse every 120 frames, but an
@ OnFrame entry that matches every frame eats ALL player input (the engine
@ checks TryRunOnFrameMapScript before Start/movement), soft-locking the
@ game on map entry. It is now one-shot per entry: it sets VAR_TEMP_3 to 1
@ on its first run so the entry stops matching. The bubble shows once when
@ the player walks in; the quest log is the persistent record.
SunbakedQuarry_EventScript_QuestMarker::
	setvar VAR_TEMP_3, 1
	@ Blue-screen fix (same as the lab Birch crash): the potter
	@ can sit outside the engine's object-spawn view on entry,
	@ so force-spawn her before any bubble. addobject is a
	@ no-op if she is already there.
	addobject LOCALID_SUNBAKED_QUARRY_POTTER
	checkitem ITEM_SUN_SHARD, 2
	goto_if_eq VAR_RESULT, TRUE, SunbakedQuarry_EventScript_QuestMarkerQuestion

SunbakedQuarry_EventScript_QuestMarkerExclaim::
	applymovement LOCALID_SUNBAKED_QUARRY_POTTER, Common_Movement_ExclamationMark
	end

SunbakedQuarry_EventScript_QuestMarkerQuestion::
	applymovement LOCALID_SUNBAKED_QUARRY_POTTER, Common_Movement_QuestionMark
	end

SunbakedQuarry_EventScript_QuestMarkerEnd::
	end

@ Dungeon entrance sign, next to the entrance warp.
SunbakedQuarry_EventScript_DungeonSign::
	msgbox SunbakedQuarry_Text_DungeonSign, MSGBOX_SIGN
	end

@ One quarry worker, hearsay only. No mechanics, no Eclipse talk.
@ Immersion: talk to him twice in one visit and he adds
@ a detail - the buyer leaves the tokens in a tin by
@ the kiln, always exact change. The buyer, shown in
@ the world, never named.
SunbakedQuarry_EventScript_Worker::
	lock
	faceplayer
	goto_if_eq VAR_TEMP_1, 1, SunbakedQuarry_EventScript_WorkerSecond
	setvar VAR_TEMP_1, 1
	msgbox SunbakedQuarry_Text_Worker, MSGBOX_DEFAULT
	release
	end

SunbakedQuarry_EventScript_WorkerSecond::
	msgbox SunbakedQuarry_Text_WorkerSecond, MSGBOX_DEFAULT
	release
	end

@ Immersion: a scratched warning sign by the kiln path.
@ Someone dug after dark, and someone else left a note
@ about what they were really after. Lore through
@ exploration: the egg trade, for players who look.
SunbakedQuarry_EventScript_WarningSign::
	msgbox SunbakedQuarry_Text_WarningSign, MSGBOX_SIGN
	end

@ Quest-giver (a): an old potter glazing pots with SUN SHARD dust.
@ Two quests share her talk script, branched on
@ VAR_QUARRY_DELIVERY_QUEST (0x4114, defined in vars.h):
@  0 = delivery not yet offered: offer it FIRST (YESNO). Accept
@      sets the var to 1; decline falls through to the fetch quest.
@  1 = delivery active: short reminder, then the fetch quest.
@  2 = delivery done: straight to the fetch quest.
@ The fetch quest below (SunbakedQuarry_EventScript_PotterFetch)
@ is the original repeatable trade, unchanged: 2 SUN SHARDS for
@ 1 COMMON TOKEN. The delivery itself is handed in to the buyer
@ in LAVARIDGE TOWN, not to the potter.
SunbakedQuarry_EventScript_Potter::
	lock
	faceplayer
	goto_if_eq VAR_QUARRY_DELIVERY_QUEST, 0, SunbakedQuarry_EventScript_PotterDeliveryOffer
	goto_if_eq VAR_QUARRY_DELIVERY_QUEST, 1, SunbakedQuarry_EventScript_PotterDeliveryReminder
	goto SunbakedQuarry_EventScript_PotterFetch

SunbakedQuarry_EventScript_PotterDeliveryOffer::
	msgbox SunbakedQuarry_Text_PotterDeliveryOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SunbakedQuarry_EventScript_PotterFetch
	setvar VAR_QUARRY_DELIVERY_QUEST, 1
	msgbox SunbakedQuarry_Text_PotterDeliveryAccepted, MSGBOX_DEFAULT
	release
	end

SunbakedQuarry_EventScript_PotterDeliveryReminder::
	msgbox SunbakedQuarry_Text_PotterDeliveryReminder, MSGBOX_DEFAULT
	goto SunbakedQuarry_EventScript_PotterFetch

SunbakedQuarry_EventScript_PotterFetch::
	checkitem ITEM_SUN_SHARD, 2
	goto_if_eq VAR_RESULT, FALSE, SunbakedQuarry_EventScript_PotterWant
	msgbox SunbakedQuarry_Text_PotterTrade, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SunbakedQuarry_EventScript_PotterDecline
	checkitemspace ITEM_COMMON_TOKEN
	goto_if_eq VAR_RESULT, FALSE, SunbakedQuarry_EventScript_PotterNoRoom
	removeitem ITEM_SUN_SHARD, 2
	msgbox SunbakedQuarry_Text_PotterThanks, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_COMMON_TOKEN
	release
	end

SunbakedQuarry_EventScript_PotterWant::
	msgbox SunbakedQuarry_Text_PotterWant, MSGBOX_DEFAULT
	release
	end

SunbakedQuarry_EventScript_PotterDecline::
	msgbox SunbakedQuarry_Text_PotterDecline, MSGBOX_DEFAULT
	release
	end

SunbakedQuarry_EventScript_PotterNoRoom::
	msgbox SunbakedQuarry_Text_PotterNoRoom, MSGBOX_DEFAULT
	release
	end

@ Flavour NPC (c): a boy hanging around the quarry. His line
@ changes after the boss is beaten for the first time
@ (FLAG_QUARRY_BOSS_BEATEN, set in the dungeon boss-win script and never
@ cleared). Before: an ordinary line about the warm rocks. After:
@ hearsay only, he noticed the big TYRANITAR is gone and the
@ quarry is quiet. No Eclipse talk, no mechanics.
SunbakedQuarry_EventScript_Boy::
	lock
	faceplayer
	@ Immersion: after the May break-in he has heard
	@ the lab news too. Break-in first (newest event),
	@ then the boss flip, then the default.
	goto_if_set FLAG_MAY_BREAKIN_DONE, SunbakedQuarry_EventScript_BoyAfterBreakin
	goto_if_set FLAG_QUARRY_BOSS_BEATEN, SunbakedQuarry_EventScript_BoyAfter
	msgbox SunbakedQuarry_Text_BoyBefore, MSGBOX_DEFAULT
	release
	end

SunbakedQuarry_EventScript_BoyAfterBreakin::
	msgbox SunbakedQuarry_Text_BoyAfterBreakin, MSGBOX_DEFAULT
	release
	end

SunbakedQuarry_EventScript_BoyAfter::
	msgbox SunbakedQuarry_Text_BoyAfter, MSGBOX_DEFAULT
	release
	end

SunbakedQuarry_Text_DungeonSign:
	.string "SUNBAKED QUARRY DUNGEON\n"
	.string "25 floors deep.\p"
	.string "Beat 9 trainers, then the\n"
	.string "TYRANITAR, to climb higher.$"

SunbakedQuarry_Text_Worker:
	.string "Some buyer pays us in tokens.\pNever once seen their face.$"

SunbakedQuarry_Text_PotterWant:
	.string "My pots need SUN SHARD dust.\n"
	.string "My kiln stays too cold alone.$"

SunbakedQuarry_Text_PotterTrade:
	.string "You have SUN SHARDS!\n"
	.string "Trade 2 for a COMMON TOKEN?$"

SunbakedQuarry_Text_PotterDecline:
	.string "Keep them warm for me.\n"
	.string "I will be here glazing.$"

SunbakedQuarry_Text_PotterThanks:
	.string "These will fire my pots gold!\p"
	.string "Come back with more shards.$"

SunbakedQuarry_Text_PotterNoRoom:
	.string "Your BAG is full.\n"
	.string "Make room, then come back.$"

SunbakedQuarry_Text_PotterDeliveryOffer:
	.string "A buyer in LAVARIDGE wants\n"
	.string "3 SUN SHARDS. Carry them?$"

SunbakedQuarry_Text_PotterDeliveryAccepted:
	.string "Thank you! He waits by the\n"
	.string "MART in LAVARIDGE TOWN.$"

SunbakedQuarry_Text_PotterDeliveryReminder:
	.string "The buyer in LAVARIDGE\n"
	.string "still waits for 3 SUN SHARDS.$"

SunbakedQuarry_Text_BoyBefore:
	.string "The rocks here soak up the sun.\n"
	.string "They stay warm all night long.$"

SunbakedQuarry_Text_BoyAfter:
	.string "The TYRANITAR is gone!\n"
	.string "The quarry is quiet now!$"

@ --- Immersion ---
SunbakedQuarry_Text_WorkerSecond:
	.string "He leaves the tokens in a tin\n"
	.string "by the kiln. Always exact change.$"

SunbakedQuarry_Text_BoyAfterBreakin:
	.string "The LAB was broken into!\n"
	.string "Someone stole an egg, they say.$"

SunbakedQuarry_Text_WarningSign:
	.string "WARNING: DO NOT DIG AFTER DARK.\n"
	.string "The ground shifts at night.\p"
	.string "Someone scratched below:\n"
	.string "'eggs first.'$"

@ Aqua/Magma first-entry cutscene. Plays automatically when the player
@ walks north from either entrance warp (coord triggers on y17, gated
@ on VAR_QUARRY_GRUNT_STATE = 0), or when the player talks to either
@ grunt first. The grunts argue over the quarry's SUN SHARDS, the hot
@ vents and the buyer who pays in tokens, then turn on the player
@ for staring. Magma battles first, then Aqua.
@ FLAG_QUARRY_GRUNTS_DONE / VAR_QUARRY_GRUNT_STATE are only set at
@ the very end, after BOTH battles are won, so if the player loses
@ either battle and whites out, the triggers still fire and the
@ scene replays. The grunt objects carry the hide flags in map.json,
@ so they vanish on the next map load after the scene.
SunbakedQuarry_EventScript_GruntScene::
	lockall
	goto_if_set FLAG_QUARRY_GRUNTS_DONE, SunbakedQuarry_EventScript_GruntSceneEnd
	@ Magma steps toward Aqua to argue, Aqua steps up to answer
	@ him. In-place steps only: the grunts stand shoulder to
	@ shoulder (8,15)/(9,15), so a real step sideways would
	@ walk into each other, and the Quarry layout .bin is not
	@ present locally to verify any tile. The argument opens
	@ with a beat of heat haze before the first line.
	applymovement LOCALID_SUNBAKED_QUARRY_GRUNT_MAGMA, Common_Movement_WalkInPlaceFasterRight
	applymovement LOCALID_SUNBAKED_QUARRY_GRUNT_AQUA, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	delay 20
	msgbox SunbakedQuarry_Text_GruntSceneMagmaClaim, MSGBOX_DEFAULT
	msgbox SunbakedQuarry_Text_GruntSceneAquaDoubt, MSGBOX_DEFAULT
	msgbox SunbakedQuarry_Text_GruntSceneMagmaBuyer, MSGBOX_DEFAULT
	@ Aqua is startled by the tokens detail - a "!" over her
	@ head with the pin sound - before she answers.
	applymovement LOCALID_SUNBAKED_QUARRY_GRUNT_AQUA, Common_Movement_ExclamationMark
	playse SE_PIN
	waitmovement 0
	delay 10
	msgbox SunbakedQuarry_Text_GruntSceneAquaHint, MSGBOX_DEFAULT
	@ Magma bristles and steps toward Aqua in place,
	@ hot-tempered, before either notices you.
	applymovement LOCALID_SUNBAKED_QUARRY_GRUNT_MAGMA, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	delay 10
	@ The argument dies. A pause, then both step toward the
	@ player at once - sharp, together - with "!" bubbles
	@ and the pin sound.
	delay 30
	applymovement LOCALID_SUNBAKED_QUARRY_GRUNT_MAGMA, Common_Movement_WalkInPlaceFasterDown
	applymovement LOCALID_SUNBAKED_QUARRY_GRUNT_AQUA, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	applymovement LOCALID_SUNBAKED_QUARRY_GRUNT_MAGMA, Common_Movement_ExclamationMark
	applymovement LOCALID_SUNBAKED_QUARRY_GRUNT_AQUA, Common_Movement_ExclamationMark
	playse SE_PIN
	waitmovement 0
	delay 20
	msgbox SunbakedQuarry_Text_GruntSceneMagmaCaught, MSGBOX_DEFAULT
	msgbox SunbakedQuarry_Text_GruntSceneAquaJoins, MSGBOX_DEFAULT
	@ Magma steps up to the player before the battle.
	applymovement LOCALID_SUNBAKED_QUARRY_GRUNT_MAGMA, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	delay 20
	setvar VAR_LAST_TALKED, LOCALID_SUNBAKED_QUARRY_GRUNT_MAGMA
	trainerbattle_object LOCALID_SUNBAKED_QUARRY_GRUNT_MAGMA, TRAINER_GRUNT_QUARRY_MAGMA, SunbakedQuarry_Text_GruntMagmaIntro, SunbakedQuarry_Text_GruntMagmaDefeated
	msgbox SunbakedQuarry_Text_GruntSceneAquaStepsIn, MSGBOX_DEFAULT
	@ Aqua steps up to the player before her battle.
	applymovement LOCALID_SUNBAKED_QUARRY_GRUNT_AQUA, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	delay 20
	setvar VAR_LAST_TALKED, LOCALID_SUNBAKED_QUARRY_GRUNT_AQUA
	trainerbattle_object LOCALID_SUNBAKED_QUARRY_GRUNT_AQUA, TRAINER_GRUNT_QUARRY_AQUA, SunbakedQuarry_Text_GruntAquaIntro, SunbakedQuarry_Text_GruntAquaDefeated
	setflag FLAG_QUARRY_GRUNTS_DONE
	setvar VAR_QUARRY_GRUNT_STATE, 1
	setflag FLAG_HIDE_QUARRY_GRUNT_MAGMA
	setflag FLAG_HIDE_QUARRY_GRUNT_AQUA
	msgbox SunbakedQuarry_Text_GruntSceneAfterBattle, MSGBOX_DEFAULT
	releaseall
	end

SunbakedQuarry_EventScript_GruntSceneEnd::
	releaseall
	end

SunbakedQuarry_Text_GruntSceneMagmaClaim:
	.string "These SUN SHARDS are ours.\n"
	.string "The quarry belongs to MAGMA!$"

SunbakedQuarry_Text_GruntSceneAquaDoubt:
	.string "The vents cook everything here.\n"
	.string "These stones are not worth it!$"

SunbakedQuarry_Text_GruntSceneMagmaBuyer:
	.string "The buyer pays in tokens!\n"
	.string "Real tokens, for every shard!$"

SunbakedQuarry_Text_GruntSceneAquaHint:
	.string "And the rare ones vanish first.\n"
	.string "Someone takes them before us!$"

SunbakedQuarry_Text_GruntSceneMagmaCaught:
	.string "What are YOU staring at?\n"
	.string "Think this is funny, kid?$"

@ Merged caught beat (V3 fix): Aqua's jab, then Magma's challenge
@ on the second page — the caught beat is now two boxes, not three.
SunbakedQuarry_Text_GruntSceneAquaJoins:
	.string "Yeah! Got something to say?\n"
	.string "Or just here to watch us melt?\p"
	.string "You want the shards too?\n"
	.string "Come and take them from MAGMA!$"

SunbakedQuarry_Text_GruntMagmaIntro:
	.string "TEAM MAGMA GRUNT: The shards\n"
	.string "are ours! Now face me!$"

SunbakedQuarry_Text_GruntMagmaDefeated:
	.string "TEAM MAGMA GRUNT: Ugh...\n"
	.string "The heat... got to me...$"

SunbakedQuarry_Text_GruntSceneAquaStepsIn:
	.string "TEAM AQUA GRUNT: My turn now.\n"
	.string "I will show you how it is done!$"

SunbakedQuarry_Text_GruntAquaIntro:
	.string "TEAM AQUA GRUNT: My POKéMON\n"
	.string "will soak you, kid!$"

SunbakedQuarry_Text_GruntAquaDefeated:
	.string "TEAM AQUA GRUNT: Argh!\n"
	.string "Beaten... in this heat...$"

SunbakedQuarry_Text_GruntSceneAfterBattle:
	.string "TEAM MAGMA GRUNT: Fine...\n"
	.string "We will go. But we will be back!\p"
	.string "TEAM AQUA GRUNT: Yeah...\n"
	.string "Those rare ones... still gone.$"
