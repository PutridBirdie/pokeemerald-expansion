@ Canopy Mire - Grass grind area (Leaf Shard home).
@ Donor layout: Route101 (20x20, gTileset_General + gTileset_Petalburg).
@ The boss is a roaming Breloom (OWE_MANUAL: the engine runs this template
@ script on talk). No catching anywhere (global). Wild egg/shard drops and
@ the drop feedback message are global - nothing re-implemented here.
@ Boss rematch: daily, by RTC day count (Mart pattern, OldaleTown_Mart).

CanopyMire_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, CanopyMire_OnLoad
	.byte 0

@ If the boss was beaten today, the hide flag is set. On a new RTC day
@ the stored day no longer matches today, so the flag is cleared and
@ the boss is back. (ON_LOAD pattern: data/maps/AncientTomb/scripts.inc)
CanopyMire_OnLoad:
	call_if_set FLAG_HIDE_CANOPY_MIRE_BRELOOM, CanopyMire_OnLoadCheckBossDay
	end

CanopyMire_OnLoadCheckBossDay:
	specialvar VAR_RESULT, GetLocalDayCount
	goto_if_eq VAR_RESULT, VAR_CANOPY_MIRE_BOSS_DAY, CanopyMire_OnLoadKeepHidden
	clearflag FLAG_HIDE_CANOPY_MIRE_BRELOOM
CanopyMire_OnLoadKeepHidden:
	return

@ Boss talk: one short line, then the battle. Lose or run and the boss
@ stays - retry any time. (Battle/outcome pattern: Route120 Kecleon,
@ data/maps/Route120/scripts.inc:189-198. No FLAG_SYS_CTRL_OBJ_DELETE /
@ VAR_0x8009 lines: those are Kecleon's catch-and-remove flow, and
@ catching does not exist in this hack - hiding is done below instead.)
CanopyMire_EventScript_BreloomBoss::
	lock
	faceplayer
	msgbox CanopyMire_Text_BreloomBoss, MSGBOX_DEFAULT
	setwildbattle SPECIES_BRELOOM, 18
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, CanopyMire_EventScript_BreloomBossWin
	release
	end

@ Win: guaranteed loot first, then the 15% egg roll.
@ (randompercentage macro: asm/macros/event.inc - random 100, TRUE if
@ VAR_RESULT < percent.)
CanopyMire_EventScript_BreloomBossWin::
	checkitemspace ITEM_RARE_TOKEN
	goto_if_eq VAR_RESULT, FALSE, CanopyMire_EventScript_BreloomBossNoRoom
	checkitemspace ITEM_LEAF_SHARD, 2
	goto_if_eq VAR_RESULT, FALSE, CanopyMire_EventScript_BreloomBossNoRoom
	checkitemspace ITEM_HYPER_POTION
	goto_if_eq VAR_RESULT, FALSE, CanopyMire_EventScript_BreloomBossNoRoom
	giveitem ITEM_RARE_TOKEN
	giveitem ITEM_LEAF_SHARD, 2
	giveitem ITEM_HYPER_POTION
	randompercentage 15
	goto_if_eq VAR_RESULT, TRUE, CanopyMire_EventScript_BreloomBossEgg
	goto CanopyMire_EventScript_BreloomBossHide
	end

CanopyMire_EventScript_BreloomBossNoRoom::
	msgbox CanopyMire_Text_BreloomBossNoRoom, MSGBOX_DEFAULT
	release
	end

@ Egg roll won. Party-full check first, Mart style
@ (getpartysize / PARTY_SIZE, data/maps/MauvilleCity_Mart/scripts.inc).
@ If the party is full the egg is lost for today: the boss still hides
@ below, so make room before challenging it again tomorrow.
CanopyMire_EventScript_BreloomBossEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, CanopyMire_EventScript_BreloomBossEggNoRoom
	playfanfare MUS_OBTAIN_ITEM
	message CanopyMire_Text_ReceivedShroomishEgg
	waitfanfare
	giveegg SPECIES_SHROOMISH
	goto CanopyMire_EventScript_BreloomBossHide
	end

CanopyMire_EventScript_BreloomBossEggNoRoom::
	msgbox CanopyMire_Text_BreloomBossEggNoRoom, MSGBOX_DEFAULT
	goto CanopyMire_EventScript_BreloomBossHide
	end

@ Hide the boss until tomorrow: set the hide flag, store today's RTC
@ day count (copyvar pattern: OldaleTown_Mart/scripts.inc), and take
@ the sprite off the map right away.
CanopyMire_EventScript_BreloomBossHide::
	setflag FLAG_HIDE_CANOPY_MIRE_BRELOOM
	specialvar VAR_RESULT, GetLocalDayCount
	copyvar VAR_CANOPY_MIRE_BOSS_DAY, VAR_RESULT
	removeobject LOCALID_CANOPY_MIRE_BRELOOM
	release
	end

@ Woodcutter NPC: one hearsay line only. No mechanics, no Eclipse.
CanopyMire_EventScript_Woodcutter::
	lock
	faceplayer
	msgbox CanopyMire_Text_Woodcutter, MSGBOX_DEFAULT
	release
	end

CanopyMire_Text_BreloomBoss::
	.string "A Breloom blocks the path.\n"
	.string "It looks ready to fight!$"

CanopyMire_Text_ReceivedShroomishEgg::
	.string "{PLAYER} received the SHROOMISH EGG!$"

CanopyMire_Text_BreloomBossEggNoRoom::
	.string "Your party is full!\n"
	.string "Make room and come back tomorrow.$"

CanopyMire_Text_BreloomBossNoRoom::
	.string "Your BAG is full.\n"
	.string "Make room, then come back.$"

CanopyMire_Text_Woodcutter::
	.string "I stopped cutting here.\n"
	.string "Eggs keep vanishing in the mire.$"
