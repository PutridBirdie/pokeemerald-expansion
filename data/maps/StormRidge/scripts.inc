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
