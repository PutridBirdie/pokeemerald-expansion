@ Tidal Coves - Water grind area (Water Shard home).
@ Donor layout: DewfordTown (20x20, gTileset_General + gTileset_Dewford).
@ The donor tilemap is beach sand with a surfable pool in the north-east
@ (verified in data/layouts/DewfordTown/map.bin: MB_OCEAN_WATER at
@ x=11-12, y=0-8 and x=11-19, y=7-10). It has NO tall-grass / encounter
@ tiles, so the land_mons table in wild_encounters.json stays dormant
@ until rock-pool encounter tiles are painted in Porymap. Surf and
@ fishing work on the donor tiles as-is.
@ The boss is a roaming Gyarados (OWE_MANUAL: the engine runs this
@ template script on talk). No catching anywhere (global). Wild egg /
@ shard drops and the drop feedback message are global - nothing
@ re-implemented here. NOTE: the global wild drop roll also fires on
@ the boss battle (egg / shard / nothing message) - that is expected,
@ do not try to suppress it.
@ Boss rematch: daily, by RTC day count (Mart pattern, OldaleTown_Mart).

TidalCoves_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, TidalCoves_OnLoad
	.byte 0

@ If the boss was beaten today, the hide flag is set. On a new RTC day
@ the stored day no longer matches today, so the flag is cleared and
@ the boss is back. (ON_LOAD pattern: data/maps/AncientTomb/scripts.inc)
TidalCoves_OnLoad:
	call_if_set FLAG_HIDE_TIDAL_COVES_GYARADOS, TidalCoves_OnLoadCheckBossDay
	end

TidalCoves_OnLoadCheckBossDay:
	specialvar VAR_RESULT, GetLocalDayCount
	goto_if_eq VAR_RESULT, VAR_TIDAL_COVES_BOSS_DAY, TidalCoves_OnLoadKeepHidden
	clearflag FLAG_HIDE_TIDAL_COVES_GYARADOS
TidalCoves_OnLoadKeepHidden:
	return

@ Boss talk: one short line, then the battle. Lose or run and the boss
@ stays - retry any time. (Battle/outcome pattern: Route120 Kecleon,
@ data/maps/Route120/scripts.inc:189-198. No FLAG_SYS_CTRL_OBJ_DELETE /
@ VAR_0x8009 lines: those are Kecleon's catch-and-remove flow, and
@ catching does not exist in this hack - hiding is done below instead.)
@ Boss roams the south shore of the pool: anchor (13, 11), range x=2,
@ y=1, so it paces x=11-15, y=11-12 on walkable sand right against the
@ water (verified walkable in the donor map.bin; the water tiles in
@ that box block it, so it never ends up in the pool or a wall).
TidalCoves_EventScript_GyaradosBoss::
	lock
	faceplayer
	msgbox TidalCoves_Text_GyaradosBoss, MSGBOX_DEFAULT
	setwildbattle SPECIES_GYARADOS, 26
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, TidalCoves_EventScript_GyaradosBossWin
	release
	end

@ Win: guaranteed loot first, then the 15% egg roll.
@ (randompercentage macro: asm/macros/event.inc - random 100, TRUE if
@ VAR_RESULT < percent.)
TidalCoves_EventScript_GyaradosBossWin::
	checkitemspace ITEM_RARE_TOKEN
	goto_if_eq VAR_RESULT, FALSE, TidalCoves_EventScript_GyaradosBossNoRoom
	checkitemspace ITEM_WATER_SHARD, 2
	goto_if_eq VAR_RESULT, FALSE, TidalCoves_EventScript_GyaradosBossNoRoom
	checkitemspace ITEM_HYPER_POTION
	goto_if_eq VAR_RESULT, FALSE, TidalCoves_EventScript_GyaradosBossNoRoom
	giveitem ITEM_RARE_TOKEN
	giveitem ITEM_WATER_SHARD, 2
	giveitem ITEM_HYPER_POTION
	randompercentage 15
	goto_if_eq VAR_RESULT, TRUE, TidalCoves_EventScript_GyaradosBossEgg
	goto TidalCoves_EventScript_GyaradosBossHide
	end

TidalCoves_EventScript_GyaradosBossNoRoom::
	msgbox TidalCoves_Text_GyaradosBossNoRoom, MSGBOX_DEFAULT
	release
	end

@ Egg roll won. Party-full check first, Mart style
@ (getpartysize / PARTY_SIZE, data/maps/MauvilleCity_Mart/scripts.inc).
@ If the party is full the egg is lost for today: the boss still hides
@ below, so make room before challenging it again tomorrow.
TidalCoves_EventScript_GyaradosBossEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, TidalCoves_EventScript_GyaradosBossEggNoRoom
	playfanfare MUS_OBTAIN_ITEM
	message TidalCoves_Text_ReceivedFeebasEgg
	waitfanfare
	giveegg SPECIES_FEEBAS
	goto TidalCoves_EventScript_GyaradosBossHide
	end

TidalCoves_EventScript_GyaradosBossEggNoRoom::
	msgbox TidalCoves_Text_GyaradosBossEggNoRoom, MSGBOX_DEFAULT
	goto TidalCoves_EventScript_GyaradosBossHide
	end

@ Hide the boss until tomorrow: set the hide flag, store today's RTC
@ day count (copyvar pattern: OldaleTown_Mart/scripts.inc), and take
@ the sprite off the map right away.
TidalCoves_EventScript_GyaradosBossHide::
	setflag FLAG_HIDE_TIDAL_COVES_GYARADOS
	setflag FLAG_COVES_BOSS_BEATEN
	specialvar VAR_RESULT, GetLocalDayCount
	copyvar VAR_TIDAL_COVES_BOSS_DAY, VAR_RESULT
	removeobject LOCALID_TIDAL_COVES_GYARADOS
	release
	end

@ Fisher NPC: one hearsay line only. No mechanics, no Eclipse.
@ Stands at (18, 10) on the sand, facing up at the pool.
TidalCoves_EventScript_Fisher::
	lock
	faceplayer
	msgbox TidalCoves_Text_Fisher, MSGBOX_DEFAULT
	release
	end

TidalCoves_Text_GyaradosBoss::
	.string "A huge GYARADOS rears up!\n"
	.string "It is guarding the cove.$"

TidalCoves_Text_ReceivedFeebasEgg::
	.string "{PLAYER} received the FEEBAS EGG!$"

TidalCoves_Text_GyaradosBossEggNoRoom::
	.string "Your party is full!\n"
	.string "Make room and come back tomorrow.$"

TidalCoves_Text_GyaradosBossNoRoom::
	.string "Your BAG is full.\n"
	.string "Make room, then come back.$"

TidalCoves_Text_Fisher::
	.string "They say a FEEBAS hides in\n"
	.string "one pool here. Just one.$"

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
	giveitem ITEM_COMMON_TOKEN, 2
	msgbox TidalCoves_Text_QuestDone, MSGBOX_DEFAULT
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
@ boss-win script and never cleared). Hearsay only: she noticed
@ the big GYARADOS is gone and the cove feels calm, nothing more.
@ No Eclipse, no villain talk, no mechanics.
@ Stands at (3, 17) on open sand at the west end of the south shore,
@ facing right toward the entrance and the grunts' old spot.
@ Tile verified the same way as the sailor: raw 0x3124, collision 0,
@ MB_SAND; all 4 neighbours walkable.
TidalCoves_EventScript_Beachgoer::
	lock
	faceplayer
	goto_if_set FLAG_COVES_BOSS_BEATEN, TidalCoves_EventScript_BeachgoerAfter
	msgbox TidalCoves_Text_BeachgoerBefore, MSGBOX_DEFAULT
	release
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
	@ Magma faces Aqua to claim the pool; Aqua faces Magma to answer.
	applymovement LOCALID_TIDAL_COVES_GRUNT_MAGMA, Common_Movement_WalkInPlaceFasterRight
	applymovement LOCALID_TIDAL_COVES_GRUNT_AQUA, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox TidalCoves_Text_GruntSceneMagmaClaim, MSGBOX_DEFAULT
	msgbox TidalCoves_Text_GruntSceneAquaClaim, MSGBOX_DEFAULT
	msgbox TidalCoves_Text_GruntSceneMagmaHint, MSGBOX_DEFAULT
	msgbox TidalCoves_Text_GruntSceneAquaHint, MSGBOX_DEFAULT
	@ Both turn on the player, caught staring at the pool.
	applymovement LOCALID_TIDAL_COVES_GRUNT_MAGMA, Common_Movement_WalkInPlaceFasterDown
	applymovement LOCALID_TIDAL_COVES_GRUNT_AQUA, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox TidalCoves_Text_GruntSceneCaughtStaring, MSGBOX_DEFAULT
	msgbox TidalCoves_Text_GruntSceneMagmaChallenge, MSGBOX_DEFAULT
	setvar VAR_LAST_TALKED, LOCALID_TIDAL_COVES_GRUNT_MAGMA
	trainerbattle_single TRAINER_GRUNT_COVES_MAGMA, TidalCoves_Text_GruntMagmaIntro, TidalCoves_Text_GruntMagmaDefeated
	msgbox TidalCoves_Text_GruntSceneAquaStepsIn, MSGBOX_DEFAULT
	setvar VAR_LAST_TALKED, LOCALID_TIDAL_COVES_GRUNT_AQUA
	trainerbattle_single TRAINER_GRUNT_COVES_AQUA, TidalCoves_Text_GruntAquaIntro, TidalCoves_Text_GruntAquaDefeated
	setflag FLAG_COVES_GRUNTS_DONE
	setvar VAR_COVES_GRUNT_STATE, 1
	setflag FLAG_HIDE_COVES_GRUNT_MAGMA
	setflag FLAG_HIDE_COVES_GRUNT_AQUA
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
