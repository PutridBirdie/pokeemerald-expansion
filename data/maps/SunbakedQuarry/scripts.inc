@ Sunbaked Quarry — Fire grind area (Badge 1, first wild Sun Shard source).
@ Donor layout: Terra Cave Entrance (20x20, General + Cave tilesets).
@ Boss: Tyranitar Lv 22, roaming as its own sprite, daily rematch.
@ Daily rematch: beating the boss sets FLAG_HIDE_SUNBAKED_QUARRY_TYRANITAR
@ and stores today in VAR_QUARRY_BOSS_DAY; OnLoad clears the flag when
@ the stored day is not today, so the boss is back the next RTC day.
@ Note: the global wild drop roll may ALSO fire on the boss battle
@ (egg/shard/nothing message). That is expected, do not suppress it.

SunbakedQuarry_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, SunbakedQuarry_OnLoad
	.byte 0

SunbakedQuarry_OnLoad:
	specialvar VAR_RESULT, GetLocalDayCount
	goto_if_eq VAR_RESULT, VAR_QUARRY_BOSS_DAY, SunbakedQuarry_OnLoad_End
	clearflag FLAG_HIDE_SUNBAKED_QUARRY_TYRANITAR
SunbakedQuarry_OnLoad_End:
	end

@ Boss pattern copied from the Route 120 Kecleon (setwildbattle /
@ dowildbattle / GetBattleOutcome / B_OUTCOME_WON). Lose or run:
@ no rewards, boss stays, retry anytime.
SunbakedQuarry_EventScript_BossTyranitar::
	lock
	faceplayer
	msgbox SunbakedQuarry_Text_BossRoar, MSGBOX_DEFAULT
	closemessage
	waitse
	playmoncry SPECIES_TYRANITAR, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	setwildbattle SPECIES_TYRANITAR, 22
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SunbakedQuarry_EventScript_BossReward
	release
	end

@ Win: guaranteed 1 Rare Token + 2 Sun Shards + 1 Hyper Potion,
@ then a 15% roll for a Larvitar egg (random 100 < 15, same pattern
@ as the Mart 1-in-20 Garchomp roll). Party-full check copied from
@ the Mart egg scripts (getpartysize / PARTY_SIZE).
SunbakedQuarry_EventScript_BossReward::
	checkitemspace ITEM_RARE_TOKEN
	goto_if_eq VAR_RESULT, FALSE, SunbakedQuarry_EventScript_BossNoRoom
	checkitemspace ITEM_SUN_SHARD, 2
	goto_if_eq VAR_RESULT, FALSE, SunbakedQuarry_EventScript_BossNoRoom
	checkitemspace ITEM_HYPER_POTION
	goto_if_eq VAR_RESULT, FALSE, SunbakedQuarry_EventScript_BossNoRoom
	msgbox SunbakedQuarry_Text_BossStash, MSGBOX_DEFAULT
	giveitem ITEM_RARE_TOKEN
	giveitem ITEM_SUN_SHARD, 2
	giveitem ITEM_HYPER_POTION
	setflag FLAG_HIDE_SUNBAKED_QUARRY_TYRANITAR
	specialvar VAR_RESULT, GetLocalDayCount
	copyvar VAR_QUARRY_BOSS_DAY, VAR_RESULT
	random 100
	goto_if_lt VAR_RESULT, 15, SunbakedQuarry_EventScript_BossEgg
	goto SunbakedQuarry_EventScript_BossLeave
	end

SunbakedQuarry_EventScript_BossNoRoom::
	msgbox SunbakedQuarry_Text_BossNoRoom, MSGBOX_DEFAULT
	release
	end

SunbakedQuarry_EventScript_BossEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, SunbakedQuarry_EventScript_BossEggNoRoom
	playfanfare MUS_OBTAIN_ITEM
	message SunbakedQuarry_Text_ReceivedLarvitarEgg
	waitfanfare
	giveegg SPECIES_LARVITAR
	goto SunbakedQuarry_EventScript_BossLeave
	end

SunbakedQuarry_EventScript_BossEggNoRoom::
	msgbox SunbakedQuarry_Text_BossEggNoRoom, MSGBOX_DEFAULT
	goto SunbakedQuarry_EventScript_BossLeave
	end

SunbakedQuarry_EventScript_BossLeave::
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_SUNBAKED_QUARRY_TYRANITAR
	fadescreenswapbuffers FADE_FROM_BLACK
	release
	end

@ One quarry worker, hearsay only. No mechanics, no Eclipse talk.
SunbakedQuarry_EventScript_Worker::
	lock
	faceplayer
	msgbox SunbakedQuarry_Text_Worker, MSGBOX_DEFAULT
	release
	end

SunbakedQuarry_Text_BossRoar:
	.string "The TYRANITAR lets out a huge roar!$"

SunbakedQuarry_Text_BossStash:
	.string "The TYRANITAR drops its stash!$"

SunbakedQuarry_Text_ReceivedLarvitarEgg:
	.string "{PLAYER} received the LARVITAR EGG!$"

SunbakedQuarry_Text_BossEggNoRoom:
	.string "Your party is full!\pNo room for the egg.$"

SunbakedQuarry_Text_BossNoRoom:
	.string "Your BAG is full.\n"
	.string "Make room, then come back.$"

SunbakedQuarry_Text_Worker:
	.string "Some buyer pays us in tokens.\pNever once seen their face.$"
