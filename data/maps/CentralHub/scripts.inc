CentralHub_MapScripts::
	.byte 0

@ Slayer tasks — exact-species hunts, scaling tiers by tasks completed:
@ Tier 1 (0-2 completed): hunt 25, reward 2 Common Tokens + 1 random shard.
@ Tier 2 (3-6 completed): hunt 40, reward 3 Common Tokens + 1 random shard.
@ Tier 3 (7+ completed): hunt 50, reward 5 Common Tokens + 1 random shard.
@ VAR_SLAYER_TASK = target species (0 = no task), VAR_SLAYER_TASK_COUNT
@ = defeats so far, VAR_SLAYER_TASK_COMPLETED = tasks finished.
@ VAR_TEMP_0 = target count for the current tier, VAR_TEMP_1 = shard
@ item id rolled for the reward. Counting happens in C, in
@ CountSlayerTaskProgress (src/battle_script_commands.c), hooked into
@ Cmd_getexp case 6 — one count per defeated wild Pokemon of the
@ exact target species.
CentralHub_EventScript_Slayer::
	lock
	faceplayer
	goto_if_eq VAR_SLAYER_TASK, 0, CentralHub_EventScript_SlayerNewTask
	@ Has a task — work out this tier's target count.
	goto_if_ge VAR_SLAYER_TASK_COMPLETED, 7, CentralHub_EventScript_SlayerCheckTier3
	goto_if_ge VAR_SLAYER_TASK_COMPLETED, 3, CentralHub_EventScript_SlayerCheckTier2
	setvar VAR_TEMP_0, 25
	goto CentralHub_EventScript_SlayerCheckProgress
	end

CentralHub_EventScript_SlayerCheckTier3::
	setvar VAR_TEMP_0, 50
	goto CentralHub_EventScript_SlayerCheckProgress
	end

CentralHub_EventScript_SlayerCheckTier2::
	setvar VAR_TEMP_0, 40
	goto CentralHub_EventScript_SlayerCheckProgress
	end

CentralHub_EventScript_SlayerCheckProgress::
	goto_if_ge VAR_SLAYER_TASK_COUNT, VAR_TEMP_0, CentralHub_EventScript_SlayerComplete
	buffernumberstring STR_VAR_1, VAR_SLAYER_TASK_COUNT
	buffernumberstring STR_VAR_2, VAR_TEMP_0
	bufferspeciesname STR_VAR_3, VAR_SLAYER_TASK
	msgbox CentralHub_Text_SlayerProgress, MSGBOX_DEFAULT
	msgbox CentralHub_Text_SlayerAbandonAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, CentralHub_EventScript_SlayerAbandon
	msgbox CentralHub_Text_SlayerKeepHunting, MSGBOX_DEFAULT
	release
	end

CentralHub_EventScript_SlayerAbandon::
	setvar VAR_SLAYER_TASK, 0
	setvar VAR_SLAYER_TASK_COUNT, 0
	msgbox CentralHub_Text_SlayerAbandoned, MSGBOX_DEFAULT
	release
	end

CentralHub_EventScript_SlayerNewTask::
	msgbox CentralHub_Text_SlayerIntro, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CentralHub_EventScript_SlayerDecline
	goto_if_ge VAR_SLAYER_TASK_COMPLETED, 7, CentralHub_EventScript_SlayerAssignTier3
	goto_if_ge VAR_SLAYER_TASK_COMPLETED, 3, CentralHub_EventScript_SlayerAssignTier2
	setvar VAR_TEMP_0, 25
	goto CentralHub_EventScript_SlayerPickSpecies
	end

CentralHub_EventScript_SlayerAssignTier3::
	setvar VAR_TEMP_0, 50
	goto CentralHub_EventScript_SlayerPickSpecies
	end

CentralHub_EventScript_SlayerAssignTier2::
	setvar VAR_TEMP_0, 40
	goto CentralHub_EventScript_SlayerPickSpecies
	end

CentralHub_EventScript_SlayerPickSpecies::
	random 9
	goto_if_eq VAR_RESULT, 0, CentralHub_EventScript_SlayerPickEevee
	goto_if_eq VAR_RESULT, 1, CentralHub_EventScript_SlayerPickPhanpy
	goto_if_eq VAR_RESULT, 2, CentralHub_EventScript_SlayerPickGible
	goto_if_eq VAR_RESULT, 3, CentralHub_EventScript_SlayerPickZigzagoon
	goto_if_eq VAR_RESULT, 4, CentralHub_EventScript_SlayerPickWurmple
	goto_if_eq VAR_RESULT, 5, CentralHub_EventScript_SlayerPickPoochyena
	goto_if_eq VAR_RESULT, 6, CentralHub_EventScript_SlayerPickTaillow
	goto_if_eq VAR_RESULT, 7, CentralHub_EventScript_SlayerPickWingull
	goto_if_eq VAR_RESULT, 8, CentralHub_EventScript_SlayerPickLotad
	end

CentralHub_EventScript_SlayerPickEevee::
	setvar VAR_SLAYER_TASK, SPECIES_EEVEE
	goto CentralHub_EventScript_SlayerAssigned
	end

CentralHub_EventScript_SlayerPickPhanpy::
	setvar VAR_SLAYER_TASK, SPECIES_PHANPY
	goto CentralHub_EventScript_SlayerAssigned
	end

CentralHub_EventScript_SlayerPickGible::
	setvar VAR_SLAYER_TASK, SPECIES_GIBLE
	goto CentralHub_EventScript_SlayerAssigned
	end

CentralHub_EventScript_SlayerPickZigzagoon::
	setvar VAR_SLAYER_TASK, SPECIES_ZIGZAGOON
	goto CentralHub_EventScript_SlayerAssigned
	end

CentralHub_EventScript_SlayerPickWurmple::
	setvar VAR_SLAYER_TASK, SPECIES_WURMPLE
	goto CentralHub_EventScript_SlayerAssigned
	end

CentralHub_EventScript_SlayerPickPoochyena::
	setvar VAR_SLAYER_TASK, SPECIES_POOCHYENA
	goto CentralHub_EventScript_SlayerAssigned
	end

CentralHub_EventScript_SlayerPickTaillow::
	setvar VAR_SLAYER_TASK, SPECIES_TAILLOW
	goto CentralHub_EventScript_SlayerAssigned
	end

CentralHub_EventScript_SlayerPickWingull::
	setvar VAR_SLAYER_TASK, SPECIES_WINGULL
	goto CentralHub_EventScript_SlayerAssigned
	end

CentralHub_EventScript_SlayerPickLotad::
	setvar VAR_SLAYER_TASK, SPECIES_LOTAD
	goto CentralHub_EventScript_SlayerAssigned
	end

CentralHub_EventScript_SlayerAssigned::
	setvar VAR_SLAYER_TASK_COUNT, 0
	buffernumberstring STR_VAR_1, VAR_TEMP_0
	bufferspeciesname STR_VAR_2, VAR_SLAYER_TASK
	msgbox CentralHub_Text_SlayerAssigned, MSGBOX_DEFAULT
	release
	end

CentralHub_EventScript_SlayerDecline::
	msgbox CentralHub_Text_SlayerDecline, MSGBOX_DEFAULT
	release
	end

CentralHub_EventScript_SlayerComplete::
	msgbox CentralHub_Text_SlayerComplete, MSGBOX_DEFAULT
	@ Roll the reward shard first, so bag space can be checked
	@ for both rewards before anything is given.
	random 6
	goto_if_eq VAR_RESULT, 0, CentralHub_EventScript_SlayerShardFire
	goto_if_eq VAR_RESULT, 1, CentralHub_EventScript_SlayerShardWater
	goto_if_eq VAR_RESULT, 2, CentralHub_EventScript_SlayerShardThunder
	goto_if_eq VAR_RESULT, 3, CentralHub_EventScript_SlayerShardLeaf
	goto_if_eq VAR_RESULT, 4, CentralHub_EventScript_SlayerShardMoon
	goto_if_eq VAR_RESULT, 5, CentralHub_EventScript_SlayerShardSun
	end

CentralHub_EventScript_SlayerShardFire::
	setvar VAR_TEMP_1, ITEM_FIRE_SHARD
	goto CentralHub_EventScript_SlayerReward
	end

CentralHub_EventScript_SlayerShardWater::
	setvar VAR_TEMP_1, ITEM_WATER_SHARD
	goto CentralHub_EventScript_SlayerReward
	end

CentralHub_EventScript_SlayerShardThunder::
	setvar VAR_TEMP_1, ITEM_THUNDER_SHARD
	goto CentralHub_EventScript_SlayerReward
	end

CentralHub_EventScript_SlayerShardLeaf::
	setvar VAR_TEMP_1, ITEM_LEAF_SHARD
	goto CentralHub_EventScript_SlayerReward
	end

CentralHub_EventScript_SlayerShardMoon::
	setvar VAR_TEMP_1, ITEM_MOON_SHARD
	goto CentralHub_EventScript_SlayerReward
	end

CentralHub_EventScript_SlayerShardSun::
	setvar VAR_TEMP_1, ITEM_SUN_SHARD
	goto CentralHub_EventScript_SlayerReward
	end

CentralHub_EventScript_SlayerReward::
	goto_if_ge VAR_SLAYER_TASK_COMPLETED, 7, CentralHub_EventScript_SlayerRewardTier3
	goto_if_ge VAR_SLAYER_TASK_COMPLETED, 3, CentralHub_EventScript_SlayerRewardTier2
	checkitemspace ITEM_COMMON_TOKEN, 2
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_SlayerNoRoom
	checkitemspace VAR_TEMP_1
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_SlayerNoRoom
	giveitem ITEM_COMMON_TOKEN, 2
	giveitem VAR_TEMP_1
	goto CentralHub_EventScript_SlayerRewardDone
	end

CentralHub_EventScript_SlayerRewardTier3::
	checkitemspace ITEM_COMMON_TOKEN, 5
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_SlayerNoRoom
	checkitemspace VAR_TEMP_1
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_SlayerNoRoom
	giveitem ITEM_COMMON_TOKEN, 5
	giveitem VAR_TEMP_1
	goto CentralHub_EventScript_SlayerRewardDone
	end

CentralHub_EventScript_SlayerRewardTier2::
	checkitemspace ITEM_COMMON_TOKEN, 3
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_SlayerNoRoom
	checkitemspace VAR_TEMP_1
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_SlayerNoRoom
	giveitem ITEM_COMMON_TOKEN, 3
	giveitem VAR_TEMP_1
	goto CentralHub_EventScript_SlayerRewardDone
	end

CentralHub_EventScript_SlayerRewardDone::
	setvar VAR_SLAYER_TASK, 0
	setvar VAR_SLAYER_TASK_COUNT, 0
	addvar VAR_SLAYER_TASK_COMPLETED, 1
	msgbox CentralHub_Text_SlayerReward, MSGBOX_DEFAULT
	release
	end

CentralHub_EventScript_SlayerNoRoom::
	msgbox CentralHub_Text_SlayerNoRoom, MSGBOX_DEFAULT
	release
	end

CentralHub_EventScript_Crafter::
	lock
	faceplayer
	msgbox CentralHub_Text_CrafterIntro, MSGBOX_DEFAULT
	msgbox CentralHub_Text_CrafterFire, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, CentralHub_EventScript_CrafterFire
	msgbox CentralHub_Text_CrafterWater, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, CentralHub_EventScript_CrafterWater
	msgbox CentralHub_Text_CrafterThunder, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, CentralHub_EventScript_CrafterThunder
	msgbox CentralHub_Text_CrafterLeaf, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, CentralHub_EventScript_CrafterLeaf
	msgbox CentralHub_Text_CrafterMoon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, CentralHub_EventScript_CrafterMoon
	msgbox CentralHub_Text_CrafterSun, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, CentralHub_EventScript_CrafterSun
	msgbox CentralHub_Text_CrafterGoodbye, MSGBOX_DEFAULT
	release
	end

@ One stone per talk. Each block: check 10 shards, check bag space,
@ remove the shards, then give the stone.
CentralHub_EventScript_CrafterFire::
	checkitem ITEM_FIRE_SHARD, 10
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNotEnough
	checkitemspace ITEM_FIRE_STONE
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNoRoom
	removeitem ITEM_FIRE_SHARD, 10
	giveitem ITEM_FIRE_STONE
	release
	end

CentralHub_EventScript_CrafterWater::
	checkitem ITEM_WATER_SHARD, 10
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNotEnough
	checkitemspace ITEM_WATER_STONE
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNoRoom
	removeitem ITEM_WATER_SHARD, 10
	giveitem ITEM_WATER_STONE
	release
	end

CentralHub_EventScript_CrafterThunder::
	checkitem ITEM_THUNDER_SHARD, 10
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNotEnough
	checkitemspace ITEM_THUNDER_STONE
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNoRoom
	removeitem ITEM_THUNDER_SHARD, 10
	giveitem ITEM_THUNDER_STONE
	release
	end

CentralHub_EventScript_CrafterLeaf::
	checkitem ITEM_LEAF_SHARD, 10
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNotEnough
	checkitemspace ITEM_LEAF_STONE
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNoRoom
	removeitem ITEM_LEAF_SHARD, 10
	giveitem ITEM_LEAF_STONE
	release
	end

CentralHub_EventScript_CrafterMoon::
	checkitem ITEM_MOON_SHARD, 10
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNotEnough
	checkitemspace ITEM_MOON_STONE
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNoRoom
	removeitem ITEM_MOON_SHARD, 10
	giveitem ITEM_MOON_STONE
	release
	end

CentralHub_EventScript_CrafterSun::
	checkitem ITEM_SUN_SHARD, 10
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNotEnough
	checkitemspace ITEM_SUN_STONE
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNoRoom
	removeitem ITEM_SUN_SHARD, 10
	giveitem ITEM_SUN_STONE
	release
	end

CentralHub_EventScript_CrafterNotEnough::
	msgbox CentralHub_Text_CrafterNotEnough, MSGBOX_DEFAULT
	release
	end

CentralHub_EventScript_CrafterNoRoom::
	msgbox CentralHub_Text_CrafterNoRoom, MSGBOX_DEFAULT
	release
	end

CentralHub_EventScript_HubSign::
	msgbox CentralHub_Text_HubSign, MSGBOX_SIGN
	end

@ Common gacha — same pattern as the Oldale one: 1 COMMON TOKEN per pull,
@ six level-5 hatched Pokemon. Tokens for gacha, money for Mart eggs.
CentralHub_EventScript_GachaCommon::
	lock
	faceplayer
	msgbox CentralHub_Text_GachaCommonIntro, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CentralHub_EventScript_GachaCommonDecline
	checkitem ITEM_COMMON_TOKEN
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_GachaCommonNoToken
	random 6
	goto_if_eq VAR_RESULT, 0, CentralHub_EventScript_GachaCommonZigzagoon
	goto_if_eq VAR_RESULT, 1, CentralHub_EventScript_GachaCommonWurmple
	goto_if_eq VAR_RESULT, 2, CentralHub_EventScript_GachaCommonPoochyena
	goto_if_eq VAR_RESULT, 3, CentralHub_EventScript_GachaCommonTaillow
	goto_if_eq VAR_RESULT, 4, CentralHub_EventScript_GachaCommonWingull
	goto_if_eq VAR_RESULT, 5, CentralHub_EventScript_GachaCommonLotad
	end

CentralHub_EventScript_GachaCommonZigzagoon::
	givemon SPECIES_ZIGZAGOON, 5, ITEM_NONE
	goto CentralHub_EventScript_GachaCommonGiven
	end

CentralHub_EventScript_GachaCommonWurmple::
	givemon SPECIES_WURMPLE, 5, ITEM_NONE
	goto CentralHub_EventScript_GachaCommonGiven
	end

CentralHub_EventScript_GachaCommonPoochyena::
	givemon SPECIES_POOCHYENA, 5, ITEM_NONE
	goto CentralHub_EventScript_GachaCommonGiven
	end

CentralHub_EventScript_GachaCommonTaillow::
	givemon SPECIES_TAILLOW, 5, ITEM_NONE
	goto CentralHub_EventScript_GachaCommonGiven
	end

CentralHub_EventScript_GachaCommonWingull::
	givemon SPECIES_WINGULL, 5, ITEM_NONE
	goto CentralHub_EventScript_GachaCommonGiven
	end

CentralHub_EventScript_GachaCommonLotad::
	givemon SPECIES_LOTAD, 5, ITEM_NONE
	goto CentralHub_EventScript_GachaCommonGiven
	end

CentralHub_EventScript_GachaCommonGiven::
	goto_if_eq VAR_RESULT, 2, CentralHub_EventScript_GachaCommonNoRoom
	removeitem ITEM_COMMON_TOKEN
	playse SE_SHOP
	msgbox CentralHub_Text_GachaCommonGotMon, MSGBOX_DEFAULT
	release
	end

CentralHub_EventScript_GachaCommonDecline::
	msgbox CentralHub_Text_GachaCommonDecline, MSGBOX_DEFAULT
	release
	end

CentralHub_EventScript_GachaCommonNoToken::
	msgbox CentralHub_Text_GachaCommonNoToken, MSGBOX_DEFAULT
	release
	end

CentralHub_EventScript_GachaCommonNoRoom::
	msgbox CentralHub_Text_GachaCommonNoRoom, MSGBOX_DEFAULT
	release
	end

CentralHub_Text_SlayerIntro:
	.string "I hand out SLAYER tasks.\n"
	.string "Hunt what I ask, earn rewards.\p"
	.string "Want a task?$"

CentralHub_Text_SlayerAssigned:
	.string "Defeat {STR_VAR_1} {STR_VAR_2}!\n"
	.string "Come back when they're done!$"

CentralHub_Text_SlayerProgress:
	.string "You've beaten {STR_VAR_1} of\n"
	.string "{STR_VAR_2} {STR_VAR_3}.\p"
	.string "Keep hunting!$"

CentralHub_Text_SlayerAbandonAsk:
	.string "Give up this task?\n"
	.string "You'll lose your progress.$"

CentralHub_Text_SlayerKeepHunting:
	.string "Good. Keep hunting!$"

CentralHub_Text_SlayerDecline:
	.string "Come back when you want\n"
	.string "a task!$"

CentralHub_Text_SlayerComplete:
	.string "Task done! Nice hunting!\n"
	.string "Here's your reward!$"

CentralHub_Text_SlayerReward:
	.string "Your reward is in your Bag!\n"
	.string "Take another task any time!$"

CentralHub_Text_SlayerNoRoom:
	.string "Your Bag is full!\n"
	.string "Make room and come back.$"

CentralHub_Text_SlayerAbandoned:
	.string "Task dropped. Come back\n"
	.string "when you want a new one!$"

CentralHub_Text_CrafterIntro:
	.string "I craft EVO STONES from shards.\n"
	.string "10 shards make one stone.$"

CentralHub_Text_CrafterFire:
	.string "A FIRE STONE costs 10\n"
	.string "FIRE SHARDS. Make one?$"

CentralHub_Text_CrafterWater:
	.string "A WATER STONE costs 10\n"
	.string "WATER SHARDS. Make one?$"

CentralHub_Text_CrafterThunder:
	.string "A THUNDER STONE costs 10\n"
	.string "THUNDER SHARDS. Make one?$"

CentralHub_Text_CrafterLeaf:
	.string "A LEAF STONE costs 10\n"
	.string "LEAF SHARDS. Make one?$"

CentralHub_Text_CrafterMoon:
	.string "A MOON STONE costs 10\n"
	.string "MOON SHARDS. Make one?$"

CentralHub_Text_CrafterSun:
	.string "A SUN STONE costs 10\n"
	.string "SUN SHARDS. Make one?$"

CentralHub_Text_CrafterGoodbye:
	.string "Come back when you've got\n"
	.string "10 shards of one kind!$"

CentralHub_Text_CrafterNotEnough:
	.string "You don't have 10 of\n"
	.string "those shards yet.$"

CentralHub_Text_CrafterNoRoom:
	.string "Your Bag is full!\n"
	.string "Make room and come back.$"

CentralHub_Text_HubSign:
	.string "CENTRAL HUB\n"
	.string "A hidden meeting place.$"

CentralHub_Text_GachaCommonIntro:
	.string "This GACHA MACHINE is full of\n"
	.string "bright, colourful eggs!\p"
	.string "It costs 1 COMMON TOKEN\n"
	.string "for one pull. Want a go?$"

CentralHub_Text_GachaCommonDecline:
	.string "Maybe next time, then!$"

CentralHub_Text_GachaCommonNoToken:
	.string "You don't have a COMMON TOKEN.\n"
	.string "Trainers drop them when you beat them.$"

CentralHub_Text_GachaCommonNoRoom:
	.string "Your party and PC are both full!\n"
	.string "Make room and come back.$"

CentralHub_Text_GachaCommonGotMon:
	.string "The machine whirs and clicks!\n"
	.string "A POKéMON hatched straight away!$"
