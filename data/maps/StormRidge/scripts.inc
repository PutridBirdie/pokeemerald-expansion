@ Storm Ridge - Electric grind area (Thunder Shard home).
@ Donor layout: Route101 (20x20, gTileset_General + gTileset_Petalburg).
@ Route111 was checked and rejected as donor: its layout is 40x140,
@ not 20x20, so its map.bin cannot back this map. Brodie re-tiles
@ in Porymap later, same as CentralHub (which copied Oldale).
@ The old roaming Electivire boss is gone: the Ridge is now a dungeon
@ (data/maps/StormRidgeFloor). Warp [2] at (10,10), where the boss
@ stood, is the dungeon entrance.
@ NOTE: the MAP_STORM_RIDGE land_mons entry in wild_encounters.json
@ still exists (Pikachu/Mareep/Magnemite/Wingull/Drifloon, Lv 20-28).
@ Removing it is a shared-file edit for the parent merge, same as
@ the Mire lobby (which has no wild_encounters.json entry).
@ No catching anywhere (global). Wild egg / shard drops and the drop
@ feedback message are global - nothing re-implemented here.

StormRidge_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, StormRidge_OnFrame
	map_script MAP_SCRIPT_ON_LOAD, StormRidge_OnLoad
	.byte 0

@ Reset the quest-marker timer on map entry. VAR_TEMP_3 is the
@ frame-table gate (it must stay 0 for the OnFrame script to run
@ every frame) and VAR_TEMP_4 is the frame counter. Both are
@ scratch — no other StormRidge script uses them.
StormRidge_OnLoad::
	setvar VAR_TEMP_3, 0
	setvar VAR_TEMP_4, 0
	@ Immersion scratch: VAR_TEMP_1 tracks whether the
	@ hiker has been talked to once this visit
	@ (second talk shows his follow-up line). Temp
	@ vars are cleared on map load anyway; reset here
	@ to match the marker vars above.
	setvar VAR_TEMP_1, 0
	end

StormRidge_OnFrame:
	map_script_2 VAR_TEMP_3, 0, StormRidge_EventScript_QuestMarker
	.2byte 0

@ Quest marker — one OnFrame script handles BOTH NPCs, on the same
@ 120-frame pulse (VAR_TEMP_4 timer, unchanged). Lamp-keeper logic
@ is unchanged: a "!" bubble while FLAG_RIDGE_QUEST_ACCEPTED is
@ unset (quest not yet taken) or the player holds fewer than
@ 3 THUNDER SHARDS, a "?" when the flag is set and the player holds
@ 3+ (ready to hand in). The quest repeats, so there is no "done"
@ state. After the lamp-keeper bubble, the kid is checked: "!"
@ when the rematch quest is not yet taken (VAR_RIDGE_REMATCH_QUEST
@ == 0) and the boss has been beaten at least once
@ (FLAG_RIDGE_BOSS_BEATEN set); "?" when the quest is active
@ (var == 1) and the rematch is won (FLAG_RIDGE_REMATCH_WON set);
@ nothing otherwise — before the first boss win, while the quest
@ is active but unwon, and after it is done (var == 2). Same
@ pulsing pattern as Oldale (a6a700cc): the bubble only lasts
@ ~1 second, so this OnFrame script re-shows it every 120 frames.
@ NOTE (5 Dec 2026): this marker used to pulse every 120 frames, but an
@ OnFrame entry that matches every frame eats ALL player input (the engine
@ checks TryRunOnFrameMapScript before Start/movement), soft-locking the
@ game on map entry. It is now one-shot per entry: it sets VAR_TEMP_3 to 1
@ on its first run so the entry stops matching. The bubble shows once when
@ the player walks in; the quest log is the persistent record.
StormRidge_EventScript_QuestMarker::
	setvar VAR_TEMP_3, 1
	@ Blue-screen fix (same as the lab Birch crash): the
	@ lamp-keeper and the kid can sit outside the engine's
	@ object-spawn view on entry, so force-spawn them before
	@ any bubble. addobject is a no-op if they are already there.
	addobject LOCALID_STORM_RIDGE_LAMP_KEEPER
	addobject LOCALID_STORM_RIDGE_STORM_WATCHER
	goto_if_set FLAG_RIDGE_QUEST_ACCEPTED, StormRidge_EventScript_QuestMarkerCheck

StormRidge_EventScript_QuestMarkerExclaim::
	applymovement LOCALID_STORM_RIDGE_LAMP_KEEPER, Common_Movement_ExclamationMark
	goto StormRidge_EventScript_QuestMarkerKid
	end

StormRidge_EventScript_QuestMarkerCheck::
	checkitem ITEM_THUNDER_SHARD, 3
	goto_if_eq VAR_RESULT, TRUE, StormRidge_EventScript_QuestMarkerQuestion
	goto StormRidge_EventScript_QuestMarkerExclaim
	end

StormRidge_EventScript_QuestMarkerQuestion::
	applymovement LOCALID_STORM_RIDGE_LAMP_KEEPER, Common_Movement_QuestionMark
	goto StormRidge_EventScript_QuestMarkerKid
	end

StormRidge_EventScript_QuestMarkerKid::
	goto_if_eq VAR_RIDGE_REMATCH_QUEST, 2, StormRidge_EventScript_QuestMarkerEnd
	goto_if_eq VAR_RIDGE_REMATCH_QUEST, 1, StormRidge_EventScript_QuestMarkerKidActive
	goto_if_unset FLAG_RIDGE_BOSS_BEATEN, StormRidge_EventScript_QuestMarkerEnd
	applymovement LOCALID_STORM_RIDGE_STORM_WATCHER, Common_Movement_ExclamationMark
	end

StormRidge_EventScript_QuestMarkerKidActive::
	goto_if_unset FLAG_RIDGE_REMATCH_WON, StormRidge_EventScript_QuestMarkerEnd
	applymovement LOCALID_STORM_RIDGE_STORM_WATCHER, Common_Movement_QuestionMark
	end

StormRidge_EventScript_QuestMarkerEnd::
	end

@ Dungeon entrance sign, next to the entrance warp.
StormRidge_EventScript_DungeonSign::
	msgbox StormRidge_Text_DungeonSign, MSGBOX_SIGN
	end

@ Hiker NPC: one hearsay line only. No mechanics, no Eclipse.
@ Immersion: talk to him twice in one visit and he adds
@ a detail - lights on the ridge with no storm. A
@ trace of something moving at night, not a name.
StormRidge_EventScript_Hiker::
	lock
	faceplayer
	goto_if_eq VAR_TEMP_1, 1, StormRidge_EventScript_HikerSecond
	setvar VAR_TEMP_1, 1
	msgbox StormRidge_Text_Hiker, MSGBOX_DEFAULT
	release
	end

StormRidge_EventScript_HikerSecond::
	msgbox StormRidge_Text_HikerSecond, MSGBOX_DEFAULT
	release
	end

@ Immersion: a scorched plaque at the lightning rod's
@ base. It says what the ridge is for in-world: rods
@ pull lightning down, and shards grow where it lands.
@ Lore through exploration, for players who look.
StormRidge_EventScript_Plaque::
	msgbox StormRidge_Text_Plaque, MSGBOX_SIGN
	end

@ Quest-giver: a woman who keeps the old storm lamp burning with
@ THUNDER SHARDS, so climbers can find their way home in the rain.
@ One repeatable fetch quest (Oldale delivery-quest pattern):
@ 3 THUNDER SHARDS -> 2 COMMON TOKENS. Tracked by a single flag,
@ FLAG_RIDGE_QUEST_ACCEPTED: unset = offer, set = check and reward.
@ No new var needed; the quest repeats every time the player
@ comes back with 3 shards.
StormRidge_EventScript_QuestGiver::
	lock
	faceplayer
	goto_if_set FLAG_RIDGE_QUEST_ACCEPTED, StormRidge_EventScript_QuestCheck
	msgbox StormRidge_Text_QuestOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, StormRidge_EventScript_QuestDecline
	setflag FLAG_RIDGE_QUEST_ACCEPTED
	msgbox StormRidge_Text_QuestAccepted, MSGBOX_DEFAULT
	release
	end

StormRidge_EventScript_QuestDecline::
	msgbox StormRidge_Text_QuestDecline, MSGBOX_DEFAULT
	release
	end

StormRidge_EventScript_QuestCheck::
	checkitem ITEM_THUNDER_SHARD, 3
	goto_if_eq VAR_RESULT, FALSE, StormRidge_EventScript_QuestReminder
	checkitemspace ITEM_COMMON_TOKEN, 2
	goto_if_eq VAR_RESULT, FALSE, StormRidge_EventScript_QuestNoRoom
	removeitem ITEM_THUNDER_SHARD, 3
	msgbox StormRidge_Text_QuestDone, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_COMMON_TOKEN, 2
	release
	end

StormRidge_EventScript_QuestReminder::
	msgbox StormRidge_Text_QuestReminder, MSGBOX_DEFAULT
	release
	end

StormRidge_EventScript_QuestNoRoom::
	msgbox StormRidge_Text_QuestNoRoom, MSGBOX_DEFAULT
	release
	end

@ Flavour NPC: a kid who climbs up to watch the storms. His line
@ changes after the boss is beaten for the first time
@ (FLAG_RIDGE_BOSS_BEATEN, set in the dungeon boss-win script and never
@ cleared). Hearsay only: he noticed the big ELECTIVIRE is gone
@ and the ridge feels different. He did not see it clearly, names
@ nobody, explains nothing.
@ (Pattern: OldaleTown_EventScript_WestWatcher.)
@ Rematch quest (one-time, offered ONLY in his after branch): he
@ dares the player to beat the ELECTIVIRE again with only two
@ POKéMON in the party. State in VAR_RIDGE_REMATCH_QUEST: 0 not
@ offered, 1 active, 2 done. FLAG_RIDGE_REMATCH_WON is set by the
@ floor boss-win script when the quest is active. Reward, paid
@ here: 1 RARE TOKEN + 2 THUNDER SHARDS, bag space checked first.
StormRidge_EventScript_RidgeKid::
	lock
	faceplayer
	goto_if_set FLAG_RIDGE_BOSS_BEATEN, StormRidge_EventScript_RidgeKidAfter
	msgbox StormRidge_Text_RidgeKidBefore, MSGBOX_DEFAULT
	release
	end

StormRidge_EventScript_RidgeKidAfter::
	goto_if_eq VAR_RIDGE_REMATCH_QUEST, 2, StormRidge_EventScript_RidgeKidDone
	goto_if_eq VAR_RIDGE_REMATCH_QUEST, 1, StormRidge_EventScript_RidgeKidActive
	msgbox StormRidge_Text_RidgeKidRematchOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, StormRidge_EventScript_RidgeKidDone
	setvar VAR_RIDGE_REMATCH_QUEST, 1
	msgbox StormRidge_Text_RidgeKidRematchAccepted, MSGBOX_DEFAULT
	release
	end

StormRidge_EventScript_RidgeKidDone::
	@ Immersion: once the rematch quest is done, and
	@ only then, he reacts to the May break-in too.
	@ The flip lives ONLY in this Done branch so the
	@ rematch offer (After) and reminder (Active)
	@ paths above are untouched - no quest change.
	goto_if_set FLAG_MAY_BREAKIN_DONE, StormRidge_EventScript_RidgeKidDoneBreakin
	msgbox StormRidge_Text_RidgeKidAfter, MSGBOX_DEFAULT
	release
	end

StormRidge_EventScript_RidgeKidDoneBreakin::
	msgbox StormRidge_Text_RidgeKidAfterBreakin, MSGBOX_DEFAULT
	release
	end

StormRidge_EventScript_RidgeKidActive::
	goto_if_set FLAG_RIDGE_REMATCH_WON, StormRidge_EventScript_RidgeKidReward
	msgbox StormRidge_Text_RidgeKidRematchReminder, MSGBOX_DEFAULT
	release
	end

StormRidge_EventScript_RidgeKidReward::
	checkitemspace ITEM_RARE_TOKEN
	goto_if_eq VAR_RESULT, FALSE, StormRidge_EventScript_RidgeKidNoRoom
	checkitemspace ITEM_THUNDER_SHARD, 2
	goto_if_eq VAR_RESULT, FALSE, StormRidge_EventScript_RidgeKidNoRoom
	msgbox StormRidge_Text_RidgeKidRematchThanks, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_RARE_TOKEN
	giveitem ITEM_THUNDER_SHARD, 2
	setvar VAR_RIDGE_REMATCH_QUEST, 2
	release
	end

StormRidge_EventScript_RidgeKidNoRoom::
	msgbox StormRidge_Text_RidgeKidRematchNoRoom, MSGBOX_DEFAULT
	release
	end

@ Aqua/Magma first-entry cutscene: plays automatically when the player
@ steps onto (10,18) or (11,18) just inside either entrance warp, or
@ when the player talks to either grunt first. The two grunts are
@ arguing in the rain over the lightning rod and its THUNDER SHARDS.
@ One vague hint each that someone else is buying up shards and rare
@ eggs - nobody names anyone, nobody explains anything, and the
@ grunts are as confused as the player. Magma mistakes the player
@ for the bulk buyer and turns on them; Magma battle, then Aqua.
@ VAR_RIDGE_GRUNT_STATE is only set to 1 at the very end, after both
@ grunts are beaten - so if the player loses either battle and
@ whites out, the coord triggers still fire and the scene replays.
@ (Pattern: Route102_EventScript_GruntScene.)
StormRidge_EventScript_GruntScene::
	lockall
	goto_if_set FLAG_RIDGE_GRUNTS_DONE, StormRidge_EventScript_GruntSceneEnd
	delay 10
	@ The grunts face each other, mid-argument.
	applymovement LOCALID_STORM_RIDGE_GRUNT_MAGMA, Common_Movement_WalkInPlaceFasterRight
	applymovement LOCALID_STORM_RIDGE_GRUNT_AQUA, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox StormRidge_Text_GruntSceneMagmaClaim, MSGBOX_DEFAULT
	msgbox StormRidge_Text_GruntSceneAquaRetort, MSGBOX_DEFAULT
	@ Magma steps down toward the player as he asks where the shards went.
	applymovement LOCALID_STORM_RIDGE_GRUNT_MAGMA, Common_Movement_WalkDown
	waitmovement 0
	msgbox StormRidge_Text_GruntSceneMagmaShard, MSGBOX_DEFAULT
	@ Aqua steps down beside him to answer.
	applymovement LOCALID_STORM_RIDGE_GRUNT_AQUA, Common_Movement_WalkDown
	waitmovement 0
	msgbox StormRidge_Text_GruntSceneAquaHint, MSGBOX_DEFAULT
	@ Beat: thunder cracks as both spot the player standing in the rain.
	delay 30
	applymovement LOCALID_STORM_RIDGE_GRUNT_MAGMA, Common_Movement_ExclamationMark
	applymovement LOCALID_STORM_RIDGE_GRUNT_AQUA, Common_Movement_ExclamationMark
	playse SE_THUNDER
	waitmovement 0
	delay 20
	@ Both turn on the player, standing in the rain behind them.
	applymovement LOCALID_STORM_RIDGE_GRUNT_MAGMA, Common_Movement_WalkInPlaceFasterDown
	applymovement LOCALID_STORM_RIDGE_GRUNT_AQUA, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox StormRidge_Text_GruntSceneMagmaAccuse, MSGBOX_DEFAULT
	msgbox StormRidge_Text_GruntSceneAquaDismiss, MSGBOX_DEFAULT
	msgbox StormRidge_Text_GruntSceneMagmaChallenge, MSGBOX_DEFAULT
	delay 20
	setvar VAR_LAST_TALKED, LOCALID_STORM_RIDGE_GRUNT_MAGMA
	trainerbattle_object LOCALID_STORM_RIDGE_GRUNT_MAGMA, TRAINER_GRUNT_RIDGE_MAGMA, StormRidge_Text_GruntMagmaIntro, StormRidge_Text_GruntMagmaDefeated
	@ Aqua stamps in place as the storm backs him up.
	applymovement LOCALID_STORM_RIDGE_GRUNT_AQUA, Common_Movement_WalkInPlaceFasterDown
	playse SE_THUNDER2
	waitmovement 0
	msgbox StormRidge_Text_GruntSceneAquaStepsIn, MSGBOX_DEFAULT
	delay 20
	setvar VAR_LAST_TALKED, LOCALID_STORM_RIDGE_GRUNT_AQUA
	trainerbattle_object LOCALID_STORM_RIDGE_GRUNT_AQUA, TRAINER_GRUNT_RIDGE_AQUA, StormRidge_Text_GruntAquaIntro, StormRidge_Text_GruntAquaDefeated
	setflag FLAG_RIDGE_GRUNTS_DONE
	setvar VAR_RIDGE_GRUNT_STATE, 1
	setflag FLAG_HIDE_RIDGE_GRUNT_MAGMA
	setflag FLAG_HIDE_RIDGE_GRUNT_AQUA
	@ Hide them right away (boss pattern in this file) as well as on
	@ later visits via their object flags in map.json. Route 102
	@ relies on the flag alone; the grunts here are gone at once.
	removeobject LOCALID_STORM_RIDGE_GRUNT_MAGMA
	removeobject LOCALID_STORM_RIDGE_GRUNT_AQUA
	msgbox StormRidge_Text_GruntSceneAfterBattle, MSGBOX_DEFAULT
	releaseall
	end

StormRidge_EventScript_GruntSceneEnd::
	releaseall
	end

StormRidge_Text_DungeonSign:
	.string "STORM RIDGE DUNGEON\n"
	.string "25 floors deep.\p"
	.string "Beat 9 trainers, then the\n"
	.string "ELECTIVIRE, to climb higher.$"

StormRidge_Text_Hiker::
	.string "The rain never stops up here.\n"
	.string "Something big crackles, though.$"

StormRidge_Text_GruntSceneMagmaClaim:
	.string "TEAM MAGMA GRUNT: That rod\n"
	.string "pulls lightning down.\p"
	.string "Its THUNDER SHARDS are\n"
	.string "TEAM MAGMA's by right!$"

StormRidge_Text_GruntSceneAquaRetort:
	.string "TEAM AQUA GRUNT: Your right?\n"
	.string "The storm is ours.\p"
	.string "Rain is AQUA's sea\n"
	.string "in the sky!$"

StormRidge_Text_GruntSceneMagmaShard:
	.string "TEAM MAGMA GRUNT: Then why\n"
	.string "are the shards gone?\p"
	.string "Someone buys them up\n"
	.string "before we get here!$"

StormRidge_Text_GruntSceneAquaHint:
	.string "TEAM AQUA GRUNT: Same with\n"
	.string "the rare eggs.\p"
	.string "Gone overnight.\n"
	.string "Every single time!$"

StormRidge_Text_GruntSceneMagmaAccuse:
	.string "TEAM MAGMA GRUNT: Hey!\n"
	.string "You, standing there.\p"
	.string "Are you the one\n"
	.string "buying them all up?$"

StormRidge_Text_GruntSceneAquaDismiss:
	.string "TEAM AQUA GRUNT: Don't be\n"
	.string "dumb. It's just a kid.\p"
	.string "But what is a kid doing\n"
	.string "up here in our storm?$"

StormRidge_Text_GruntSceneMagmaChallenge:
	.string "TEAM MAGMA GRUNT: Up here\n"
	.string "in the rain, spying?\p"
	.string "We'll teach you to\n"
	.string "snoop on TEAM MAGMA!$"

StormRidge_Text_GruntMagmaIntro:
	.string "TEAM MAGMA GRUNT: The rod\n"
	.string "is ours! Get lost!$"

StormRidge_Text_GruntMagmaDefeated:
	.string "TEAM MAGMA GRUNT: Ugh…\n"
	.string "Soaked to the bone…$"

StormRidge_Text_GruntSceneAquaStepsIn:
	.string "TEAM AQUA GRUNT: My turn.\n"
	.string "The storm backs me up!$"

StormRidge_Text_GruntAquaIntro:
	.string "TEAM AQUA GRUNT: Rain is\n"
	.string "on my side, kid!$"

StormRidge_Text_GruntAquaDefeated:
	.string "TEAM AQUA GRUNT: Argh!\n"
	.string "Even the rain lost…$"

StormRidge_Text_GruntSceneAfterBattle:
	.string "TEAM MAGMA GRUNT: Fine.\n"
	.string "Take your shards.\p"
	.string "TEAM AQUA GRUNT: Yeah…\n"
	.string "But who is buying them?$"

StormRidge_Text_QuestOffer:
	.string "My storm lamp burns\n"
	.string "THUNDER SHARDS to stay lit.\p"
	.string "3 THUNDER SHARDS for\n"
	.string "2 COMMON TOKENS. Deal?$"

StormRidge_Text_QuestAccepted:
	.string "Thank you! The lamp\n"
	.string "will burn bright tonight.$"

StormRidge_Text_QuestDecline:
	.string "No harm in asking.\n"
	.string "The lamp can wait a little.$"

StormRidge_Text_QuestReminder:
	.string "Still need 3 THUNDER SHARDS\n"
	.string "for the lamp, dear.$"

StormRidge_Text_QuestNoRoom:
	.string "Your BAG is full!\n"
	.string "Make some room first.$"

StormRidge_Text_QuestDone:
	.string "These will keep the lamp\n"
	.string "burning through the storm!\p"
	.string "Here - 2 COMMON TOKENS,\n"
	.string "as promised. Thank you!$"

StormRidge_Text_RidgeKidBefore:
	.string "I come up here to watch\n"
	.string "the lightning split the sky!$"

StormRidge_Text_RidgeKidAfter:
	.string "The ELECTIVIRE is gone!\n"
	.string "You beat it? That was amazing!$"

StormRidge_Text_RidgeKidRematchOffer:
	.string "Beat the ELECTIVIRE again\n"
	.string "with only two POKéMON?$"

StormRidge_Text_RidgeKidRematchAccepted:
	.string "Yes! Two POKéMON, no more!\p"
	.string "Show the ELECTIVIRE what\n"
	.string "two friends can do!$"

StormRidge_Text_RidgeKidRematchReminder:
	.string "Remember, only two POKéMON\n"
	.string "against the ELECTIVIRE!$"

StormRidge_Text_RidgeKidRematchThanks:
	.string "Just two POKéMON, and\n"
	.string "you still won! Take these.\p"
	.string "1 RARE TOKEN and\n"
	.string "2 THUNDER SHARDS!$"

StormRidge_Text_RidgeKidRematchNoRoom:
	.string "Your BAG is full!\n"
	.string "Make some room first.$"

@ --- Immersion ---
StormRidge_Text_HikerSecond:
	.string "Saw lights on the ridge at night.\n"
	.string "No storm. Just lights.$"

StormRidge_Text_RidgeKidAfterBreakin:
	.string "Heard about the LAB?\n"
	.string "Someone stole an egg from it!$"

StormRidge_Text_Plaque:
	.string "A scorched plaque by the rod:\n"
	.string "'ROD 3 - STRUCK 41 TIMES.'\p"
	.string "Shards grow where lightning falls.$"
