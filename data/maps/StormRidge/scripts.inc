@ Storm Ridge - Electric grind area (Thunder Shard home).
@ Donor layout: Route101 (20x20, gTileset_General + gTileset_Petalburg).
@ Route111 was checked and rejected as donor: its layout is 40x140,
@ not 20x20, so its map.bin cannot back this map. Brodie re-tiles
@ in Porymap later, same as CentralHub (which copied Oldale).
@ The boss is a roaming Electivire (OWE_MANUAL: the engine runs this
@ template script on talk). No catching anywhere (global). Wild egg /
@ shard drops and the drop feedback message are global - nothing
@ re-implemented here. Boss rematch: daily, by RTC day count
@ (Mart pattern, OldaleTown_Mart).
@ Movement: MOVEMENT_TYPE_WANDER_AROUND_OWE is the OW-mon wander
@ (src/data/pokemon/wild_encounter_ow_behavior.h). A bare
@ MOVEMENT_TYPE_WANDER does not exist in this fork - do not use it.

StormRidge_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, StormRidge_OnLoad
	.byte 0

@ If the boss was beaten today, the hide flag is set. On a new RTC day
@ the stored day no longer matches today, so the flag is cleared and
@ the boss is back. (ON_LOAD pattern: data/maps/AncientTomb/scripts.inc)
StormRidge_OnLoad:
	call_if_set FLAG_HIDE_STORM_RIDGE_ELECTIVIRE, StormRidge_OnLoadCheckBossDay
	end

StormRidge_OnLoadCheckBossDay:
	specialvar VAR_RESULT, GetLocalDayCount
	goto_if_eq VAR_RESULT, VAR_STORM_RIDGE_BOSS_DAY, StormRidge_OnLoadKeepHidden
	clearflag FLAG_HIDE_STORM_RIDGE_ELECTIVIRE
StormRidge_OnLoadKeepHidden:
	return

@ Boss talk: one short line, then the battle. Lose or run and the boss
@ stays - retry any time. (Battle/outcome pattern: Route120 Kecleon,
@ data/maps/Route120/scripts.inc:189-198. No FLAG_SYS_CTRL_OBJ_DELETE /
@ VAR_0x8009 lines: those are Kecleon's catch-and-remove flow, and
@ catching does not exist in this hack - hiding is done below instead.)
StormRidge_EventScript_Boss::
	lock
	faceplayer
	msgbox StormRidge_Text_BossChallenge, MSGBOX_DEFAULT
	setwildbattle SPECIES_ELECTIVIRE, 30
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, StormRidge_EventScript_BossWin
	release
	end

@ Win: guaranteed loot first, then the 15% egg roll.
@ (randompercentage macro: asm/macros/event.inc - random 100, TRUE if
@ VAR_RESULT < percent.)
@ Bag space is checked first (checkitemspace pattern:
@ CentralHub slayer rewards). If the bag is full the boss is NOT
@ hidden, so the player can make room and fight it again.
StormRidge_EventScript_BossWin::
	checkitemspace ITEM_RARE_TOKEN
	goto_if_eq VAR_RESULT, FALSE, StormRidge_EventScript_BossNoRoom
	checkitemspace ITEM_THUNDER_SHARD, 2
	goto_if_eq VAR_RESULT, FALSE, StormRidge_EventScript_BossNoRoom
	checkitemspace ITEM_HYPER_POTION
	goto_if_eq VAR_RESULT, FALSE, StormRidge_EventScript_BossNoRoom
	giveitem ITEM_RARE_TOKEN
	giveitem ITEM_THUNDER_SHARD, 2
	giveitem ITEM_HYPER_POTION
	randompercentage 15
	goto_if_eq VAR_RESULT, TRUE, StormRidge_EventScript_BossEgg
	goto StormRidge_EventScript_BossHide
	end

StormRidge_EventScript_BossNoRoom::
	msgbox StormRidge_Text_BossNoRoom, MSGBOX_DEFAULT
	release
	end

@ Egg roll won. Party-full check first, Mart style
@ (getpartysize / PARTY_SIZE, data/maps/OldaleTown_Mart/scripts.inc).
@ If the party is full the egg is lost for today: the boss still hides
@ below, so make room before challenging it again tomorrow.
StormRidge_EventScript_BossEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, StormRidge_EventScript_BossEggNoRoom
	playfanfare MUS_OBTAIN_ITEM
	message StormRidge_Text_ReceivedBeldumEgg
	waitfanfare
	giveegg SPECIES_BELDUM
	goto StormRidge_EventScript_BossHide
	end

StormRidge_EventScript_BossEggNoRoom::
	msgbox StormRidge_Text_BossEggNoRoom, MSGBOX_DEFAULT
	goto StormRidge_EventScript_BossHide
	end

@ Hide the boss until tomorrow: set the hide flag, store today's RTC
@ day count (copyvar pattern: OldaleTown_Mart/scripts.inc), and take
@ the sprite off the map right away.
StormRidge_EventScript_BossHide::
	setflag FLAG_HIDE_STORM_RIDGE_ELECTIVIRE
	setflag FLAG_RIDGE_BOSS_BEATEN
	specialvar VAR_RESULT, GetLocalDayCount
	copyvar VAR_STORM_RIDGE_BOSS_DAY, VAR_RESULT
	removeobject LOCALID_STORM_RIDGE_BOSS
	release
	end

@ Hiker NPC: one hearsay line only. No mechanics, no Eclipse.
StormRidge_EventScript_Hiker::
	lock
	faceplayer
	msgbox StormRidge_Text_Hiker, MSGBOX_DEFAULT
	release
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
	giveitem ITEM_COMMON_TOKEN, 2
	msgbox StormRidge_Text_QuestDone, MSGBOX_DEFAULT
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
@ (FLAG_RIDGE_BOSS_BEATEN, set in the boss-win script and never
@ cleared). Hearsay only: he noticed the big ELECTIVIRE is gone
@ and the ridge feels different. He did not see it clearly, names
@ nobody, explains nothing.
@ (Pattern: OldaleTown_EventScript_WestWatcher.)
StormRidge_EventScript_RidgeKid::
	lock
	faceplayer
	goto_if_set FLAG_RIDGE_BOSS_BEATEN, StormRidge_EventScript_RidgeKidAfter
	msgbox StormRidge_Text_RidgeKidBefore, MSGBOX_DEFAULT
	release
	end

StormRidge_EventScript_RidgeKidAfter::
	msgbox StormRidge_Text_RidgeKidAfter, MSGBOX_DEFAULT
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
	@ The grunts face each other, mid-argument.
	applymovement LOCALID_STORM_RIDGE_GRUNT_MAGMA, Common_Movement_WalkInPlaceFasterRight
	applymovement LOCALID_STORM_RIDGE_GRUNT_AQUA, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox StormRidge_Text_GruntSceneMagmaClaim, MSGBOX_DEFAULT
	msgbox StormRidge_Text_GruntSceneAquaRetort, MSGBOX_DEFAULT
	msgbox StormRidge_Text_GruntSceneMagmaShard, MSGBOX_DEFAULT
	msgbox StormRidge_Text_GruntSceneAquaHint, MSGBOX_DEFAULT
	@ Both turn on the player, standing in the rain behind them.
	applymovement LOCALID_STORM_RIDGE_GRUNT_MAGMA, Common_Movement_WalkInPlaceFasterDown
	applymovement LOCALID_STORM_RIDGE_GRUNT_AQUA, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox StormRidge_Text_GruntSceneMagmaAccuse, MSGBOX_DEFAULT
	msgbox StormRidge_Text_GruntSceneAquaDismiss, MSGBOX_DEFAULT
	msgbox StormRidge_Text_GruntSceneMagmaChallenge, MSGBOX_DEFAULT
	trainerbattle_single TRAINER_GRUNT_RIDGE_MAGMA, StormRidge_Text_GruntMagmaIntro, StormRidge_Text_GruntMagmaDefeated
	msgbox StormRidge_Text_GruntSceneAquaStepsIn, MSGBOX_DEFAULT
	trainerbattle_single TRAINER_GRUNT_RIDGE_AQUA, StormRidge_Text_GruntAquaIntro, StormRidge_Text_GruntAquaDefeated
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

StormRidge_Text_BossChallenge::
	.string "Bzzzzt! The ridge is mine.\n"
	.string "Come on, then!$"

StormRidge_Text_ReceivedBeldumEgg::
	.string "{PLAYER} received the BELDUM EGG!$"

StormRidge_Text_BossEggNoRoom::
	.string "Your party is full!\n"
	.string "Make room and come back tomorrow.$"

StormRidge_Text_BossNoRoom::
	.string "Your BAG is full.\n"
	.string "Make room, then come back.$"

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
