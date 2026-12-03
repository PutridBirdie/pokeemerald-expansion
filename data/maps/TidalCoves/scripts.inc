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
