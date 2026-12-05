CentralHub_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, CentralHub_OnFrame
	map_script MAP_SCRIPT_ON_LOAD, CentralHub_OnLoad
	.byte 0

@ Reset the quest-marker timer on map entry. VAR_TEMP_3 is the
@ frame-table gate (it must stay 0 for the OnFrame script to run
@ every frame) and VAR_TEMP_4 is the frame counter. Both are
@ scratch — no other hub script uses them.
CentralHub_OnLoad::
	setvar VAR_TEMP_3, 0
	setvar VAR_TEMP_4, 0
	end

CentralHub_OnFrame:
	map_script_2 VAR_TEMP_3, 0, CentralHub_EventScript_SlayerMarker
	.2byte 0

@ Quest marker — a "!" bubble over the slayer when a new task can
@ be taken, a "?" when the current task's target count is reached
@ and it is ready to hand in, nothing while a task is in progress.
@ Same pulsing mechanism as Oldale (see there): the engine's icon
@ bubble lasts about 1 second, so this OnFrame script re-shows it
@ every 120 frames. The tier target is worked out the same way as
@ the slayer talk script (25 / 40 / 50 by tasks completed), but in
@ VAR_TEMP_5 so the talk script's VAR_TEMP_0 is never touched.
@ NOTE (5 Dec 2026): this marker used to pulse every 120 frames, but an
@ OnFrame entry that matches every frame eats ALL player input (the engine
@ checks TryRunOnFrameMapScript before Start/movement), soft-locking the
@ game on map entry. It is now one-shot per entry: it sets VAR_TEMP_3 to 1
@ on its first run so the entry stops matching. The bubble shows once when
@ the player walks in; the quest log is the persistent record.
CentralHub_EventScript_SlayerMarker::
	setvar VAR_TEMP_3, 1
	@ Blue-screen fix (same as the lab Birch crash): the slayer
	@ can sit outside the engine's object-spawn view on entry,
	@ so force-spawn him before any bubble. addobject is a
	@ no-op if he is already there.
	addobject LOCALID_CENTRAL_HUB_SLAYER
	goto_if_eq VAR_SLAYER_TASK, 0, CentralHub_EventScript_SlayerMarkerExclaim
	goto_if_ge VAR_SLAYER_TASK_COMPLETED, 7, CentralHub_EventScript_SlayerMarkerTier3
	goto_if_ge VAR_SLAYER_TASK_COMPLETED, 3, CentralHub_EventScript_SlayerMarkerTier2
	setvar VAR_TEMP_5, 25
	goto CentralHub_EventScript_SlayerMarkerCheck
	end

CentralHub_EventScript_SlayerMarkerTier3::
	setvar VAR_TEMP_5, 50
	goto CentralHub_EventScript_SlayerMarkerCheck
	end

CentralHub_EventScript_SlayerMarkerTier2::
	setvar VAR_TEMP_5, 40
	goto CentralHub_EventScript_SlayerMarkerCheck
	end

CentralHub_EventScript_SlayerMarkerCheck::
	goto_if_ge VAR_SLAYER_TASK_COUNT, VAR_TEMP_5, CentralHub_EventScript_SlayerMarkerQuestion
	end

CentralHub_EventScript_SlayerMarkerExclaim::
	applymovement LOCALID_CENTRAL_HUB_SLAYER, Common_Movement_ExclamationMark
	end

CentralHub_EventScript_SlayerMarkerQuestion::
	applymovement LOCALID_CENTRAL_HUB_SLAYER, Common_Movement_QuestionMark
	end

CentralHub_EventScript_SlayerMarkerEnd::
	end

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
	msgbox CentralHub_Text_CrafterSpecial, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, CentralHub_EventScript_CrafterSpecialList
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

@ Special evolution items — every non-six-stone EVO_ITEM param in the
@ converted evolution data, craftable from shards. One item per talk;
@ No at a confirm goes back to the list; CANCEL or B ends the talk.
@ List is a scrolling dynmultichoice (same pattern as the Mart egg list).
CentralHub_EventScript_CrafterSpecialList::
	dynmultipush CentralHub_Text_CrafterListIceStone, 0
	dynmultipush CentralHub_Text_CrafterListDawnStone, 1
	dynmultipush CentralHub_Text_CrafterListDuskStone, 2
	dynmultipush CentralHub_Text_CrafterListShinyStone, 3
	dynmultipush CentralHub_Text_CrafterListOvalStone, 4
	dynmultipush CentralHub_Text_CrafterListLinkingCord, 5
	dynmultipush CentralHub_Text_CrafterListKingsRock, 6
	dynmultipush CentralHub_Text_CrafterListMetalCoat, 7
	dynmultipush CentralHub_Text_CrafterListDragonScale, 8
	dynmultipush CentralHub_Text_CrafterListUpgrade, 9
	dynmultipush CentralHub_Text_CrafterListDubiousDisc, 10
	dynmultipush CentralHub_Text_CrafterListElectirizer, 11
	dynmultipush CentralHub_Text_CrafterListMagmarizer, 12
	dynmultipush CentralHub_Text_CrafterListProtector, 13
	dynmultipush CentralHub_Text_CrafterListReaperCloth, 14
	dynmultipush CentralHub_Text_CrafterListSachet, 15
	dynmultipush CentralHub_Text_CrafterListWhippedDream, 16
	dynmultipush CentralHub_Text_CrafterListPrismScale, 17
	dynmultipush CentralHub_Text_CrafterListDeepSeaTooth, 18
	dynmultipush CentralHub_Text_CrafterListDeepSeaScale, 19
	dynmultipush CentralHub_Text_CrafterListGalaricaCuff, 20
	dynmultipush CentralHub_Text_CrafterListGalaricaWreath, 21
	dynmultipush CentralHub_Text_CrafterListPeatBlock, 22
	dynmultipush CentralHub_Text_CrafterListTartApple, 23
	dynmultipush CentralHub_Text_CrafterListSweetApple, 24
	dynmultipush CentralHub_Text_CrafterListSyrupyApple, 25
	dynmultipush CentralHub_Text_CrafterListCrackedPot, 26
	dynmultipush CentralHub_Text_CrafterListChippedPot, 27
	dynmultipush CentralHub_Text_CrafterListAuspiciousArmor, 28
	dynmultipush CentralHub_Text_CrafterListMaliciousArmor, 29
	dynmultipush CentralHub_Text_CrafterListScrollOfDarkness, 30
	dynmultipush CentralHub_Text_CrafterListScrollOfWaters, 31
	dynmultipush CentralHub_Text_CrafterListMetalAlloy, 32
	dynmultipush CentralHub_Text_CrafterListBlackAugurite, 33
	dynmultipush CentralHub_Text_CrafterListRazorClaw, 34
	dynmultipush CentralHub_Text_CrafterListRazorFang, 35
	dynmultipush CentralHub_Text_CrafterListUnremarkableTeacup, 36
	dynmultipush CentralHub_Text_CrafterListMasterpieceTeacup, 37
	dynmultipush CentralHub_Text_CrafterListCancel, 38
	dynmultistack 0, 3, FALSE, 3, 0, 0, DYN_MULTICHOICE_CB_NONE
	switch VAR_RESULT
	case 0, CentralHub_EventScript_CrafterSpecialIceStone
	case 1, CentralHub_EventScript_CrafterSpecialDawnStone
	case 2, CentralHub_EventScript_CrafterSpecialDuskStone
	case 3, CentralHub_EventScript_CrafterSpecialShinyStone
	case 4, CentralHub_EventScript_CrafterSpecialOvalStone
	case 5, CentralHub_EventScript_CrafterSpecialLinkingCord
	case 6, CentralHub_EventScript_CrafterSpecialKingsRock
	case 7, CentralHub_EventScript_CrafterSpecialMetalCoat
	case 8, CentralHub_EventScript_CrafterSpecialDragonScale
	case 9, CentralHub_EventScript_CrafterSpecialUpgrade
	case 10, CentralHub_EventScript_CrafterSpecialDubiousDisc
	case 11, CentralHub_EventScript_CrafterSpecialElectirizer
	case 12, CentralHub_EventScript_CrafterSpecialMagmarizer
	case 13, CentralHub_EventScript_CrafterSpecialProtector
	case 14, CentralHub_EventScript_CrafterSpecialReaperCloth
	case 15, CentralHub_EventScript_CrafterSpecialSachet
	case 16, CentralHub_EventScript_CrafterSpecialWhippedDream
	case 17, CentralHub_EventScript_CrafterSpecialPrismScale
	case 18, CentralHub_EventScript_CrafterSpecialDeepSeaTooth
	case 19, CentralHub_EventScript_CrafterSpecialDeepSeaScale
	case 20, CentralHub_EventScript_CrafterSpecialGalaricaCuff
	case 21, CentralHub_EventScript_CrafterSpecialGalaricaWreath
	case 22, CentralHub_EventScript_CrafterSpecialPeatBlock
	case 23, CentralHub_EventScript_CrafterSpecialTartApple
	case 24, CentralHub_EventScript_CrafterSpecialSweetApple
	case 25, CentralHub_EventScript_CrafterSpecialSyrupyApple
	case 26, CentralHub_EventScript_CrafterSpecialCrackedPot
	case 27, CentralHub_EventScript_CrafterSpecialChippedPot
	case 28, CentralHub_EventScript_CrafterSpecialAuspiciousArmor
	case 29, CentralHub_EventScript_CrafterSpecialMaliciousArmor
	case 30, CentralHub_EventScript_CrafterSpecialScrollOfDarkness
	case 31, CentralHub_EventScript_CrafterSpecialScrollOfWaters
	case 32, CentralHub_EventScript_CrafterSpecialMetalAlloy
	case 33, CentralHub_EventScript_CrafterSpecialBlackAugurite
	case 34, CentralHub_EventScript_CrafterSpecialRazorClaw
	case 35, CentralHub_EventScript_CrafterSpecialRazorFang
	case 36, CentralHub_EventScript_CrafterSpecialUnremarkableTeacup
	case 37, CentralHub_EventScript_CrafterSpecialMasterpieceTeacup
	case 38, CentralHub_EventScript_CrafterSpecialCancel
	case MULTI_B_PRESSED, CentralHub_EventScript_CrafterSpecialCancel
	end

CentralHub_EventScript_CrafterSpecialCancel::
	release
	end

CentralHub_EventScript_CrafterSpecialIceStone::
	bufferitemname STR_VAR_1, ITEM_ICE_STONE
	bufferitemname STR_VAR_2, ITEM_WATER_SHARD
	msgbox CentralHub_Text_CrafterSpecialConfirm, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CentralHub_EventScript_CrafterSpecialList
	checkitem ITEM_WATER_SHARD, 10
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNotEnough
	checkitemspace ITEM_ICE_STONE
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNoRoom
	removeitem ITEM_WATER_SHARD, 10
	giveitem ITEM_ICE_STONE
	release
	end

CentralHub_EventScript_CrafterSpecialDawnStone::
	bufferitemname STR_VAR_1, ITEM_DAWN_STONE
	bufferitemname STR_VAR_2, ITEM_SUN_SHARD
	msgbox CentralHub_Text_CrafterSpecialConfirm, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CentralHub_EventScript_CrafterSpecialList
	checkitem ITEM_SUN_SHARD, 10
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNotEnough
	checkitemspace ITEM_DAWN_STONE
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNoRoom
	removeitem ITEM_SUN_SHARD, 10
	giveitem ITEM_DAWN_STONE
	release
	end

CentralHub_EventScript_CrafterSpecialDuskStone::
	bufferitemname STR_VAR_1, ITEM_DUSK_STONE
	bufferitemname STR_VAR_2, ITEM_MOON_SHARD
	msgbox CentralHub_Text_CrafterSpecialConfirm, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CentralHub_EventScript_CrafterSpecialList
	checkitem ITEM_MOON_SHARD, 10
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNotEnough
	checkitemspace ITEM_DUSK_STONE
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNoRoom
	removeitem ITEM_MOON_SHARD, 10
	giveitem ITEM_DUSK_STONE
	release
	end

CentralHub_EventScript_CrafterSpecialShinyStone::
	bufferitemname STR_VAR_1, ITEM_SHINY_STONE
	bufferitemname STR_VAR_2, ITEM_SUN_SHARD
	msgbox CentralHub_Text_CrafterSpecialConfirm, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CentralHub_EventScript_CrafterSpecialList
	checkitem ITEM_SUN_SHARD, 10
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNotEnough
	checkitemspace ITEM_SHINY_STONE
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNoRoom
	removeitem ITEM_SUN_SHARD, 10
	giveitem ITEM_SHINY_STONE
	release
	end

CentralHub_EventScript_CrafterSpecialOvalStone::
	bufferitemname STR_VAR_1, ITEM_OVAL_STONE
	bufferitemname STR_VAR_2, ITEM_MOON_SHARD
	msgbox CentralHub_Text_CrafterSpecialConfirm, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CentralHub_EventScript_CrafterSpecialList
	checkitem ITEM_MOON_SHARD, 10
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNotEnough
	checkitemspace ITEM_OVAL_STONE
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNoRoom
	removeitem ITEM_MOON_SHARD, 10
	giveitem ITEM_OVAL_STONE
	release
	end

CentralHub_EventScript_CrafterSpecialLinkingCord::
	bufferitemname STR_VAR_1, ITEM_LINKING_CORD
	bufferitemname STR_VAR_2, ITEM_MOON_SHARD
	msgbox CentralHub_Text_CrafterSpecialConfirm, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CentralHub_EventScript_CrafterSpecialList
	checkitem ITEM_MOON_SHARD, 10
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNotEnough
	checkitemspace ITEM_LINKING_CORD
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNoRoom
	removeitem ITEM_MOON_SHARD, 10
	giveitem ITEM_LINKING_CORD
	release
	end

CentralHub_EventScript_CrafterSpecialKingsRock::
	bufferitemname STR_VAR_1, ITEM_KINGS_ROCK
	bufferitemname STR_VAR_2, ITEM_MOON_SHARD
	msgbox CentralHub_Text_CrafterSpecialConfirm, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CentralHub_EventScript_CrafterSpecialList
	checkitem ITEM_MOON_SHARD, 10
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNotEnough
	checkitemspace ITEM_KINGS_ROCK
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNoRoom
	removeitem ITEM_MOON_SHARD, 10
	giveitem ITEM_KINGS_ROCK
	release
	end

CentralHub_EventScript_CrafterSpecialMetalCoat::
	bufferitemname STR_VAR_1, ITEM_METAL_COAT
	bufferitemname STR_VAR_2, ITEM_THUNDER_SHARD
	bufferitemname STR_VAR_3, ITEM_LEAF_SHARD
	msgbox CentralHub_Text_CrafterSpecialConfirmMixed, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CentralHub_EventScript_CrafterSpecialList
	checkitem ITEM_THUNDER_SHARD, 5
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNotEnoughMixed
	checkitem ITEM_LEAF_SHARD, 5
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNotEnoughMixed
	checkitemspace ITEM_METAL_COAT
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNoRoom
	removeitem ITEM_THUNDER_SHARD, 5
	removeitem ITEM_LEAF_SHARD, 5
	giveitem ITEM_METAL_COAT
	release
	end

CentralHub_EventScript_CrafterSpecialDragonScale::
	bufferitemname STR_VAR_1, ITEM_DRAGON_SCALE
	bufferitemname STR_VAR_2, ITEM_WATER_SHARD
	msgbox CentralHub_Text_CrafterSpecialConfirm, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CentralHub_EventScript_CrafterSpecialList
	checkitem ITEM_WATER_SHARD, 10
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNotEnough
	checkitemspace ITEM_DRAGON_SCALE
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNoRoom
	removeitem ITEM_WATER_SHARD, 10
	giveitem ITEM_DRAGON_SCALE
	release
	end

CentralHub_EventScript_CrafterSpecialUpgrade::
	bufferitemname STR_VAR_1, ITEM_UPGRADE
	bufferitemname STR_VAR_2, ITEM_THUNDER_SHARD
	msgbox CentralHub_Text_CrafterSpecialConfirm, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CentralHub_EventScript_CrafterSpecialList
	checkitem ITEM_THUNDER_SHARD, 10
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNotEnough
	checkitemspace ITEM_UPGRADE
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNoRoom
	removeitem ITEM_THUNDER_SHARD, 10
	giveitem ITEM_UPGRADE
	release
	end

CentralHub_EventScript_CrafterSpecialDubiousDisc::
	bufferitemname STR_VAR_1, ITEM_DUBIOUS_DISC
	bufferitemname STR_VAR_2, ITEM_MOON_SHARD
	msgbox CentralHub_Text_CrafterSpecialConfirm, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CentralHub_EventScript_CrafterSpecialList
	checkitem ITEM_MOON_SHARD, 10
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNotEnough
	checkitemspace ITEM_DUBIOUS_DISC
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNoRoom
	removeitem ITEM_MOON_SHARD, 10
	giveitem ITEM_DUBIOUS_DISC
	release
	end

CentralHub_EventScript_CrafterSpecialElectirizer::
	bufferitemname STR_VAR_1, ITEM_ELECTIRIZER
	bufferitemname STR_VAR_2, ITEM_THUNDER_SHARD
	msgbox CentralHub_Text_CrafterSpecialConfirm, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CentralHub_EventScript_CrafterSpecialList
	checkitem ITEM_THUNDER_SHARD, 10
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNotEnough
	checkitemspace ITEM_ELECTIRIZER
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNoRoom
	removeitem ITEM_THUNDER_SHARD, 10
	giveitem ITEM_ELECTIRIZER
	release
	end

CentralHub_EventScript_CrafterSpecialMagmarizer::
	bufferitemname STR_VAR_1, ITEM_MAGMARIZER
	bufferitemname STR_VAR_2, ITEM_FIRE_SHARD
	msgbox CentralHub_Text_CrafterSpecialConfirm, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CentralHub_EventScript_CrafterSpecialList
	checkitem ITEM_FIRE_SHARD, 10
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNotEnough
	checkitemspace ITEM_MAGMARIZER
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNoRoom
	removeitem ITEM_FIRE_SHARD, 10
	giveitem ITEM_MAGMARIZER
	release
	end

CentralHub_EventScript_CrafterSpecialProtector::
	bufferitemname STR_VAR_1, ITEM_PROTECTOR
	bufferitemname STR_VAR_2, ITEM_SUN_SHARD
	msgbox CentralHub_Text_CrafterSpecialConfirm, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CentralHub_EventScript_CrafterSpecialList
	checkitem ITEM_SUN_SHARD, 10
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNotEnough
	checkitemspace ITEM_PROTECTOR
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNoRoom
	removeitem ITEM_SUN_SHARD, 10
	giveitem ITEM_PROTECTOR
	release
	end

CentralHub_EventScript_CrafterSpecialReaperCloth::
	bufferitemname STR_VAR_1, ITEM_REAPER_CLOTH
	bufferitemname STR_VAR_2, ITEM_MOON_SHARD
	msgbox CentralHub_Text_CrafterSpecialConfirm, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CentralHub_EventScript_CrafterSpecialList
	checkitem ITEM_MOON_SHARD, 10
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNotEnough
	checkitemspace ITEM_REAPER_CLOTH
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNoRoom
	removeitem ITEM_MOON_SHARD, 10
	giveitem ITEM_REAPER_CLOTH
	release
	end

CentralHub_EventScript_CrafterSpecialSachet::
	bufferitemname STR_VAR_1, ITEM_SACHET
	bufferitemname STR_VAR_2, ITEM_LEAF_SHARD
	msgbox CentralHub_Text_CrafterSpecialConfirm, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CentralHub_EventScript_CrafterSpecialList
	checkitem ITEM_LEAF_SHARD, 10
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNotEnough
	checkitemspace ITEM_SACHET
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNoRoom
	removeitem ITEM_LEAF_SHARD, 10
	giveitem ITEM_SACHET
	release
	end

CentralHub_EventScript_CrafterSpecialWhippedDream::
	bufferitemname STR_VAR_1, ITEM_WHIPPED_DREAM
	bufferitemname STR_VAR_2, ITEM_MOON_SHARD
	msgbox CentralHub_Text_CrafterSpecialConfirm, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CentralHub_EventScript_CrafterSpecialList
	checkitem ITEM_MOON_SHARD, 10
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNotEnough
	checkitemspace ITEM_WHIPPED_DREAM
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNoRoom
	removeitem ITEM_MOON_SHARD, 10
	giveitem ITEM_WHIPPED_DREAM
	release
	end

CentralHub_EventScript_CrafterSpecialPrismScale::
	bufferitemname STR_VAR_1, ITEM_PRISM_SCALE
	bufferitemname STR_VAR_2, ITEM_WATER_SHARD
	msgbox CentralHub_Text_CrafterSpecialConfirm, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CentralHub_EventScript_CrafterSpecialList
	checkitem ITEM_WATER_SHARD, 10
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNotEnough
	checkitemspace ITEM_PRISM_SCALE
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNoRoom
	removeitem ITEM_WATER_SHARD, 10
	giveitem ITEM_PRISM_SCALE
	release
	end

CentralHub_EventScript_CrafterSpecialDeepSeaTooth::
	bufferitemname STR_VAR_1, ITEM_DEEP_SEA_TOOTH
	bufferitemname STR_VAR_2, ITEM_WATER_SHARD
	msgbox CentralHub_Text_CrafterSpecialConfirm, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CentralHub_EventScript_CrafterSpecialList
	checkitem ITEM_WATER_SHARD, 10
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNotEnough
	checkitemspace ITEM_DEEP_SEA_TOOTH
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNoRoom
	removeitem ITEM_WATER_SHARD, 10
	giveitem ITEM_DEEP_SEA_TOOTH
	release
	end

CentralHub_EventScript_CrafterSpecialDeepSeaScale::
	bufferitemname STR_VAR_1, ITEM_DEEP_SEA_SCALE
	bufferitemname STR_VAR_2, ITEM_WATER_SHARD
	msgbox CentralHub_Text_CrafterSpecialConfirm, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CentralHub_EventScript_CrafterSpecialList
	checkitem ITEM_WATER_SHARD, 10
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNotEnough
	checkitemspace ITEM_DEEP_SEA_SCALE
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNoRoom
	removeitem ITEM_WATER_SHARD, 10
	giveitem ITEM_DEEP_SEA_SCALE
	release
	end

CentralHub_EventScript_CrafterSpecialGalaricaCuff::
	bufferitemname STR_VAR_1, ITEM_GALARICA_CUFF
	bufferitemname STR_VAR_2, ITEM_LEAF_SHARD
	msgbox CentralHub_Text_CrafterSpecialConfirm, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CentralHub_EventScript_CrafterSpecialList
	checkitem ITEM_LEAF_SHARD, 10
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNotEnough
	checkitemspace ITEM_GALARICA_CUFF
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNoRoom
	removeitem ITEM_LEAF_SHARD, 10
	giveitem ITEM_GALARICA_CUFF
	release
	end

CentralHub_EventScript_CrafterSpecialGalaricaWreath::
	bufferitemname STR_VAR_1, ITEM_GALARICA_WREATH
	bufferitemname STR_VAR_2, ITEM_MOON_SHARD
	msgbox CentralHub_Text_CrafterSpecialConfirm, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CentralHub_EventScript_CrafterSpecialList
	checkitem ITEM_MOON_SHARD, 10
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNotEnough
	checkitemspace ITEM_GALARICA_WREATH
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNoRoom
	removeitem ITEM_MOON_SHARD, 10
	giveitem ITEM_GALARICA_WREATH
	release
	end

CentralHub_EventScript_CrafterSpecialPeatBlock::
	bufferitemname STR_VAR_1, ITEM_PEAT_BLOCK
	bufferitemname STR_VAR_2, ITEM_LEAF_SHARD
	msgbox CentralHub_Text_CrafterSpecialConfirm, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CentralHub_EventScript_CrafterSpecialList
	checkitem ITEM_LEAF_SHARD, 10
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNotEnough
	checkitemspace ITEM_PEAT_BLOCK
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNoRoom
	removeitem ITEM_LEAF_SHARD, 10
	giveitem ITEM_PEAT_BLOCK
	release
	end

CentralHub_EventScript_CrafterSpecialTartApple::
	bufferitemname STR_VAR_1, ITEM_TART_APPLE
	bufferitemname STR_VAR_2, ITEM_LEAF_SHARD
	msgbox CentralHub_Text_CrafterSpecialConfirm, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CentralHub_EventScript_CrafterSpecialList
	checkitem ITEM_LEAF_SHARD, 10
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNotEnough
	checkitemspace ITEM_TART_APPLE
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNoRoom
	removeitem ITEM_LEAF_SHARD, 10
	giveitem ITEM_TART_APPLE
	release
	end

CentralHub_EventScript_CrafterSpecialSweetApple::
	bufferitemname STR_VAR_1, ITEM_SWEET_APPLE
	bufferitemname STR_VAR_2, ITEM_SUN_SHARD
	msgbox CentralHub_Text_CrafterSpecialConfirm, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CentralHub_EventScript_CrafterSpecialList
	checkitem ITEM_SUN_SHARD, 10
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNotEnough
	checkitemspace ITEM_SWEET_APPLE
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNoRoom
	removeitem ITEM_SUN_SHARD, 10
	giveitem ITEM_SWEET_APPLE
	release
	end

CentralHub_EventScript_CrafterSpecialSyrupyApple::
	bufferitemname STR_VAR_1, ITEM_SYRUPY_APPLE
	bufferitemname STR_VAR_2, ITEM_MOON_SHARD
	msgbox CentralHub_Text_CrafterSpecialConfirm, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CentralHub_EventScript_CrafterSpecialList
	checkitem ITEM_MOON_SHARD, 10
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNotEnough
	checkitemspace ITEM_SYRUPY_APPLE
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNoRoom
	removeitem ITEM_MOON_SHARD, 10
	giveitem ITEM_SYRUPY_APPLE
	release
	end

CentralHub_EventScript_CrafterSpecialCrackedPot::
	bufferitemname STR_VAR_1, ITEM_CRACKED_POT
	bufferitemname STR_VAR_2, ITEM_MOON_SHARD
	msgbox CentralHub_Text_CrafterSpecialConfirm, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CentralHub_EventScript_CrafterSpecialList
	checkitem ITEM_MOON_SHARD, 10
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNotEnough
	checkitemspace ITEM_CRACKED_POT
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNoRoom
	removeitem ITEM_MOON_SHARD, 10
	giveitem ITEM_CRACKED_POT
	release
	end

CentralHub_EventScript_CrafterSpecialChippedPot::
	bufferitemname STR_VAR_1, ITEM_CHIPPED_POT
	bufferitemname STR_VAR_2, ITEM_SUN_SHARD
	msgbox CentralHub_Text_CrafterSpecialConfirm, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CentralHub_EventScript_CrafterSpecialList
	checkitem ITEM_SUN_SHARD, 10
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNotEnough
	checkitemspace ITEM_CHIPPED_POT
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNoRoom
	removeitem ITEM_SUN_SHARD, 10
	giveitem ITEM_CHIPPED_POT
	release
	end

CentralHub_EventScript_CrafterSpecialAuspiciousArmor::
	bufferitemname STR_VAR_1, ITEM_AUSPICIOUS_ARMOR
	bufferitemname STR_VAR_2, ITEM_SUN_SHARD
	msgbox CentralHub_Text_CrafterSpecialConfirm, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CentralHub_EventScript_CrafterSpecialList
	checkitem ITEM_SUN_SHARD, 10
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNotEnough
	checkitemspace ITEM_AUSPICIOUS_ARMOR
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNoRoom
	removeitem ITEM_SUN_SHARD, 10
	giveitem ITEM_AUSPICIOUS_ARMOR
	release
	end

CentralHub_EventScript_CrafterSpecialMaliciousArmor::
	bufferitemname STR_VAR_1, ITEM_MALICIOUS_ARMOR
	bufferitemname STR_VAR_2, ITEM_MOON_SHARD
	msgbox CentralHub_Text_CrafterSpecialConfirm, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CentralHub_EventScript_CrafterSpecialList
	checkitem ITEM_MOON_SHARD, 10
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNotEnough
	checkitemspace ITEM_MALICIOUS_ARMOR
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNoRoom
	removeitem ITEM_MOON_SHARD, 10
	giveitem ITEM_MALICIOUS_ARMOR
	release
	end

CentralHub_EventScript_CrafterSpecialScrollOfDarkness::
	bufferitemname STR_VAR_1, ITEM_SCROLL_OF_DARKNESS
	bufferitemname STR_VAR_2, ITEM_MOON_SHARD
	msgbox CentralHub_Text_CrafterSpecialConfirm, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CentralHub_EventScript_CrafterSpecialList
	checkitem ITEM_MOON_SHARD, 10
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNotEnough
	checkitemspace ITEM_SCROLL_OF_DARKNESS
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNoRoom
	removeitem ITEM_MOON_SHARD, 10
	giveitem ITEM_SCROLL_OF_DARKNESS
	release
	end

CentralHub_EventScript_CrafterSpecialScrollOfWaters::
	bufferitemname STR_VAR_1, ITEM_SCROLL_OF_WATERS
	bufferitemname STR_VAR_2, ITEM_WATER_SHARD
	msgbox CentralHub_Text_CrafterSpecialConfirm, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CentralHub_EventScript_CrafterSpecialList
	checkitem ITEM_WATER_SHARD, 10
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNotEnough
	checkitemspace ITEM_SCROLL_OF_WATERS
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNoRoom
	removeitem ITEM_WATER_SHARD, 10
	giveitem ITEM_SCROLL_OF_WATERS
	release
	end

CentralHub_EventScript_CrafterSpecialMetalAlloy::
	bufferitemname STR_VAR_1, ITEM_METAL_ALLOY
	bufferitemname STR_VAR_2, ITEM_THUNDER_SHARD
	bufferitemname STR_VAR_3, ITEM_SUN_SHARD
	msgbox CentralHub_Text_CrafterSpecialConfirmMixed, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CentralHub_EventScript_CrafterSpecialList
	checkitem ITEM_THUNDER_SHARD, 5
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNotEnoughMixed
	checkitem ITEM_SUN_SHARD, 5
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNotEnoughMixed
	checkitemspace ITEM_METAL_ALLOY
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNoRoom
	removeitem ITEM_THUNDER_SHARD, 5
	removeitem ITEM_SUN_SHARD, 5
	giveitem ITEM_METAL_ALLOY
	release
	end

CentralHub_EventScript_CrafterSpecialBlackAugurite::
	bufferitemname STR_VAR_1, ITEM_BLACK_AUGURITE
	bufferitemname STR_VAR_2, ITEM_SUN_SHARD
	msgbox CentralHub_Text_CrafterSpecialConfirm, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CentralHub_EventScript_CrafterSpecialList
	checkitem ITEM_SUN_SHARD, 10
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNotEnough
	checkitemspace ITEM_BLACK_AUGURITE
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNoRoom
	removeitem ITEM_SUN_SHARD, 10
	giveitem ITEM_BLACK_AUGURITE
	release
	end

CentralHub_EventScript_CrafterSpecialRazorClaw::
	bufferitemname STR_VAR_1, ITEM_RAZOR_CLAW
	bufferitemname STR_VAR_2, ITEM_MOON_SHARD
	msgbox CentralHub_Text_CrafterSpecialConfirm, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CentralHub_EventScript_CrafterSpecialList
	checkitem ITEM_MOON_SHARD, 10
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNotEnough
	checkitemspace ITEM_RAZOR_CLAW
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNoRoom
	removeitem ITEM_MOON_SHARD, 10
	giveitem ITEM_RAZOR_CLAW
	release
	end

CentralHub_EventScript_CrafterSpecialRazorFang::
	bufferitemname STR_VAR_1, ITEM_RAZOR_FANG
	bufferitemname STR_VAR_2, ITEM_MOON_SHARD
	msgbox CentralHub_Text_CrafterSpecialConfirm, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CentralHub_EventScript_CrafterSpecialList
	checkitem ITEM_MOON_SHARD, 10
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNotEnough
	checkitemspace ITEM_RAZOR_FANG
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNoRoom
	removeitem ITEM_MOON_SHARD, 10
	giveitem ITEM_RAZOR_FANG
	release
	end

CentralHub_EventScript_CrafterSpecialUnremarkableTeacup::
	bufferitemname STR_VAR_1, ITEM_UNREMARKABLE_TEACUP
	bufferitemname STR_VAR_2, ITEM_LEAF_SHARD
	msgbox CentralHub_Text_CrafterSpecialConfirm, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CentralHub_EventScript_CrafterSpecialList
	checkitem ITEM_LEAF_SHARD, 10
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNotEnough
	checkitemspace ITEM_UNREMARKABLE_TEACUP
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNoRoom
	removeitem ITEM_LEAF_SHARD, 10
	giveitem ITEM_UNREMARKABLE_TEACUP
	release
	end

CentralHub_EventScript_CrafterSpecialMasterpieceTeacup::
	bufferitemname STR_VAR_1, ITEM_MASTERPIECE_TEACUP
	bufferitemname STR_VAR_2, ITEM_SUN_SHARD
	msgbox CentralHub_Text_CrafterSpecialConfirm, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CentralHub_EventScript_CrafterSpecialList
	checkitem ITEM_SUN_SHARD, 10
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNotEnough
	checkitemspace ITEM_MASTERPIECE_TEACUP
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_CrafterNoRoom
	removeitem ITEM_SUN_SHARD, 10
	giveitem ITEM_MASTERPIECE_TEACUP
	release
	end

CentralHub_EventScript_CrafterNotEnoughMixed::
	msgbox CentralHub_Text_CrafterNotEnoughMixed, MSGBOX_DEFAULT
	release
	end

CentralHub_EventScript_HubSign::
	msgbox CentralHub_Text_HubSign, MSGBOX_SIGN
	end

@ Fountain — press A on the fountain in the middle of the hub.
@ +30 friendship for every hatched Pokemon in the party, once per RTC day
@ (VAR_FOUNTAIN_LAST_DAY). Friendship evolutions stay as friendship
@ evolutions: the fountain raises friendship, and the Pokemon evolves on
@ its next level-up once friendship is 160 or higher.
CentralHub_EventScript_Fountain::
	lock
	specialvar VAR_RESULT, GetLocalDayCount
	goto_if_eq VAR_RESULT, VAR_FOUNTAIN_LAST_DAY, CentralHub_EventScript_FountainDone
	copyvar VAR_TEMP_0, VAR_RESULT
	specialvar VAR_RESULT, AddFountainFriendship
	goto_if_eq VAR_RESULT, 0, CentralHub_EventScript_FountainNoMons
	copyvar VAR_FOUNTAIN_LAST_DAY, VAR_TEMP_0
	msgbox CentralHub_Text_FountainBoost, MSGBOX_SIGN
	release
	end

CentralHub_EventScript_FountainDone::
	msgbox CentralHub_Text_FountainDone, MSGBOX_SIGN
	release
	end

CentralHub_EventScript_FountainNoMons::
	msgbox CentralHub_Text_FountainNoMons, MSGBOX_SIGN
	release
	end


@ Common Gacha — 1 COMMON TOKEN per pull,
@ 24 level-5 hatched Pokemon (givemon, hatches straight away).
@ Same gacha sprite as the Common machine for now — recoloured
@ sprites per rarity are a later job.
CentralHub_EventScript_GachaCommon::
	lock
	faceplayer
	msgbox CentralHub_Text_GachaCommonIntro, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CentralHub_EventScript_GachaCommonDecline
	checkitem ITEM_COMMON_TOKEN
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_GachaCommonNoToken
	random 24
	goto_if_eq VAR_RESULT, 0, CentralHub_EventScript_GachaCommonZigzagoon
	goto_if_eq VAR_RESULT, 1, CentralHub_EventScript_GachaCommonWurmple
	goto_if_eq VAR_RESULT, 2, CentralHub_EventScript_GachaCommonPoochyena
	goto_if_eq VAR_RESULT, 3, CentralHub_EventScript_GachaCommonTaillow
	goto_if_eq VAR_RESULT, 4, CentralHub_EventScript_GachaCommonWingull
	goto_if_eq VAR_RESULT, 5, CentralHub_EventScript_GachaCommonLotad
	goto_if_eq VAR_RESULT, 6, CentralHub_EventScript_GachaCommonRattata
	goto_if_eq VAR_RESULT, 7, CentralHub_EventScript_GachaCommonPidgey
	goto_if_eq VAR_RESULT, 8, CentralHub_EventScript_GachaCommonCaterpie
	goto_if_eq VAR_RESULT, 9, CentralHub_EventScript_GachaCommonWeedle
	goto_if_eq VAR_RESULT, 10, CentralHub_EventScript_GachaCommonSpearow
	goto_if_eq VAR_RESULT, 11, CentralHub_EventScript_GachaCommonSentret
	goto_if_eq VAR_RESULT, 12, CentralHub_EventScript_GachaCommonHoothoot
	goto_if_eq VAR_RESULT, 13, CentralHub_EventScript_GachaCommonLedyba
	goto_if_eq VAR_RESULT, 14, CentralHub_EventScript_GachaCommonSpinarak
	goto_if_eq VAR_RESULT, 15, CentralHub_EventScript_GachaCommonMarill
	goto_if_eq VAR_RESULT, 16, CentralHub_EventScript_GachaCommonWooper
	goto_if_eq VAR_RESULT, 17, CentralHub_EventScript_GachaCommonBidoof
	goto_if_eq VAR_RESULT, 18, CentralHub_EventScript_GachaCommonStarly
	goto_if_eq VAR_RESULT, 19, CentralHub_EventScript_GachaCommonShinx
	goto_if_eq VAR_RESULT, 20, CentralHub_EventScript_GachaCommonKricketot
	goto_if_eq VAR_RESULT, 21, CentralHub_EventScript_GachaCommonBunnelby
	goto_if_eq VAR_RESULT, 22, CentralHub_EventScript_GachaCommonSkwovet
	goto_if_eq VAR_RESULT, 23, CentralHub_EventScript_GachaCommonRookidee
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

CentralHub_EventScript_GachaCommonRattata::
	givemon SPECIES_RATTATA, 5, ITEM_NONE
	goto CentralHub_EventScript_GachaCommonGiven
	end

CentralHub_EventScript_GachaCommonPidgey::
	givemon SPECIES_PIDGEY, 5, ITEM_NONE
	goto CentralHub_EventScript_GachaCommonGiven
	end

CentralHub_EventScript_GachaCommonCaterpie::
	givemon SPECIES_CATERPIE, 5, ITEM_NONE
	goto CentralHub_EventScript_GachaCommonGiven
	end

CentralHub_EventScript_GachaCommonWeedle::
	givemon SPECIES_WEEDLE, 5, ITEM_NONE
	goto CentralHub_EventScript_GachaCommonGiven
	end

CentralHub_EventScript_GachaCommonSpearow::
	givemon SPECIES_SPEAROW, 5, ITEM_NONE
	goto CentralHub_EventScript_GachaCommonGiven
	end

CentralHub_EventScript_GachaCommonSentret::
	givemon SPECIES_SENTRET, 5, ITEM_NONE
	goto CentralHub_EventScript_GachaCommonGiven
	end

CentralHub_EventScript_GachaCommonHoothoot::
	givemon SPECIES_HOOTHOOT, 5, ITEM_NONE
	goto CentralHub_EventScript_GachaCommonGiven
	end

CentralHub_EventScript_GachaCommonLedyba::
	givemon SPECIES_LEDYBA, 5, ITEM_NONE
	goto CentralHub_EventScript_GachaCommonGiven
	end

CentralHub_EventScript_GachaCommonSpinarak::
	givemon SPECIES_SPINARAK, 5, ITEM_NONE
	goto CentralHub_EventScript_GachaCommonGiven
	end

CentralHub_EventScript_GachaCommonMarill::
	givemon SPECIES_MARILL, 5, ITEM_NONE
	goto CentralHub_EventScript_GachaCommonGiven
	end

CentralHub_EventScript_GachaCommonWooper::
	givemon SPECIES_WOOPER, 5, ITEM_NONE
	goto CentralHub_EventScript_GachaCommonGiven
	end

CentralHub_EventScript_GachaCommonBidoof::
	givemon SPECIES_BIDOOF, 5, ITEM_NONE
	goto CentralHub_EventScript_GachaCommonGiven
	end

CentralHub_EventScript_GachaCommonStarly::
	givemon SPECIES_STARLY, 5, ITEM_NONE
	goto CentralHub_EventScript_GachaCommonGiven
	end

CentralHub_EventScript_GachaCommonShinx::
	givemon SPECIES_SHINX, 5, ITEM_NONE
	goto CentralHub_EventScript_GachaCommonGiven
	end

CentralHub_EventScript_GachaCommonKricketot::
	givemon SPECIES_KRICKETOT, 5, ITEM_NONE
	goto CentralHub_EventScript_GachaCommonGiven
	end

CentralHub_EventScript_GachaCommonBunnelby::
	givemon SPECIES_BUNNELBY, 5, ITEM_NONE
	goto CentralHub_EventScript_GachaCommonGiven
	end

CentralHub_EventScript_GachaCommonSkwovet::
	givemon SPECIES_SKWOVET, 5, ITEM_NONE
	goto CentralHub_EventScript_GachaCommonGiven
	end

CentralHub_EventScript_GachaCommonRookidee::
	givemon SPECIES_ROOKIDEE, 5, ITEM_NONE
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
	.string "10 shards make one stone.\p"
	.string "Some stranger keeps buying\n"
	.string "shards in bulk. Odd, no?$"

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

CentralHub_Text_CrafterSpecial:
	.string "I can also craft special\n"
	.string "evolution items. See the list?$"

CentralHub_Text_CrafterSpecialConfirm:
	.string "Craft a {STR_VAR_1}?\n"
	.string "It takes 10 {STR_VAR_2}S.$"

CentralHub_Text_CrafterSpecialConfirmMixed:
	.string "Craft a {STR_VAR_1}?\p"
	.string "It takes 5 {STR_VAR_2}S\n"
	.string "and 5 {STR_VAR_3}S.$"

CentralHub_Text_CrafterNotEnoughMixed:
	.string "You don't have 5 of each\n"
	.string "of those shards yet.$"

CentralHub_Text_CrafterListIceStone:
	.string "ICE STONE$"

CentralHub_Text_CrafterListDawnStone:
	.string "DAWN STONE$"

CentralHub_Text_CrafterListDuskStone:
	.string "DUSK STONE$"

CentralHub_Text_CrafterListShinyStone:
	.string "SHINY STONE$"

CentralHub_Text_CrafterListOvalStone:
	.string "OVAL STONE$"

CentralHub_Text_CrafterListLinkingCord:
	.string "LINKING CORD$"

CentralHub_Text_CrafterListKingsRock:
	.string "KING'S ROCK$"

CentralHub_Text_CrafterListMetalCoat:
	.string "METAL COAT$"

CentralHub_Text_CrafterListDragonScale:
	.string "DRAGON SCALE$"

CentralHub_Text_CrafterListUpgrade:
	.string "UP-GRADE$"

CentralHub_Text_CrafterListDubiousDisc:
	.string "DUBIOUS DISC$"

CentralHub_Text_CrafterListElectirizer:
	.string "ELECTIRIZER$"

CentralHub_Text_CrafterListMagmarizer:
	.string "MAGMARIZER$"

CentralHub_Text_CrafterListProtector:
	.string "PROTECTOR$"

CentralHub_Text_CrafterListReaperCloth:
	.string "REAPER CLOTH$"

CentralHub_Text_CrafterListSachet:
	.string "SACHET$"

CentralHub_Text_CrafterListWhippedDream:
	.string "WHIPPED DREAM$"

CentralHub_Text_CrafterListPrismScale:
	.string "PRISM SCALE$"

CentralHub_Text_CrafterListDeepSeaTooth:
	.string "DEEP SEA TOOTH$"

CentralHub_Text_CrafterListDeepSeaScale:
	.string "DEEP SEA SCALE$"

CentralHub_Text_CrafterListGalaricaCuff:
	.string "GALARICA CUFF$"

CentralHub_Text_CrafterListGalaricaWreath:
	.string "GALARICA WREATH$"

CentralHub_Text_CrafterListPeatBlock:
	.string "PEAT BLOCK$"

CentralHub_Text_CrafterListTartApple:
	.string "TART APPLE$"

CentralHub_Text_CrafterListSweetApple:
	.string "SWEET APPLE$"

CentralHub_Text_CrafterListSyrupyApple:
	.string "SYRUPY APPLE$"

CentralHub_Text_CrafterListCrackedPot:
	.string "CRACKED POT$"

CentralHub_Text_CrafterListChippedPot:
	.string "CHIPPED POT$"

CentralHub_Text_CrafterListAuspiciousArmor:
	.string "AUSPICIOUS ARMOR$"

CentralHub_Text_CrafterListMaliciousArmor:
	.string "MALICIOUS ARMOR$"

CentralHub_Text_CrafterListScrollOfDarkness:
	.string "SCROLL OF DARKNESS$"

CentralHub_Text_CrafterListScrollOfWaters:
	.string "SCROLL OF WATERS$"

CentralHub_Text_CrafterListMetalAlloy:
	.string "METAL ALLOY$"

CentralHub_Text_CrafterListBlackAugurite:
	.string "BLACK AUGURITE$"

CentralHub_Text_CrafterListRazorClaw:
	.string "RAZOR CLAW$"

CentralHub_Text_CrafterListRazorFang:
	.string "RAZOR FANG$"

CentralHub_Text_CrafterListUnremarkableTeacup:
	.string "UNREMARKABLE TEACUP$"

CentralHub_Text_CrafterListMasterpieceTeacup:
	.string "MASTERPIECE TEACUP$"

CentralHub_Text_CrafterListCancel:
	.string "CANCEL$"

CentralHub_Text_HubSign:
	.string "CENTRAL HUB\n"
	.string "A hidden meeting place.$"

CentralHub_Text_FountainBoost:
	.string "The fountain sparkles!\n"
	.string "Your POKéMON are happier.$"

CentralHub_Text_FountainDone:
	.string "The fountain is calm.\n"
	.string "Come back tomorrow.$"

CentralHub_Text_FountainNoMons:
	.string "The fountain sparkles...\n"
	.string "but only EGGS are with you.$"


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

@ Uncommon Gacha — 1 UNCOMMON TOKEN per pull,
@ 15 level-5 hatched Pokemon (givemon, hatches straight away).
@ Same gacha sprite as the Common machine for now — recoloured
@ sprites per rarity are a later job.
CentralHub_EventScript_GachaUncommon::
	lock
	faceplayer
	msgbox CentralHub_Text_GachaUncommonIntro, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CentralHub_EventScript_GachaUncommonDecline
	checkitem ITEM_UNCOMMON_TOKEN
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_GachaUncommonNoToken
	random 15
	goto_if_eq VAR_RESULT, 0, CentralHub_EventScript_GachaUncommonRaticate
	goto_if_eq VAR_RESULT, 1, CentralHub_EventScript_GachaUncommonFearow
	goto_if_eq VAR_RESULT, 2, CentralHub_EventScript_GachaUncommonFurret
	goto_if_eq VAR_RESULT, 3, CentralHub_EventScript_GachaUncommonNoctowl
	goto_if_eq VAR_RESULT, 4, CentralHub_EventScript_GachaUncommonQuagsire
	goto_if_eq VAR_RESULT, 5, CentralHub_EventScript_GachaUncommonBibarel
	goto_if_eq VAR_RESULT, 6, CentralHub_EventScript_GachaUncommonStaraptor
	goto_if_eq VAR_RESULT, 7, CentralHub_EventScript_GachaUncommonFloatzel
	goto_if_eq VAR_RESULT, 8, CentralHub_EventScript_GachaUncommonAmbipom
	goto_if_eq VAR_RESULT, 9, CentralHub_EventScript_GachaUncommonMismagius
	goto_if_eq VAR_RESULT, 10, CentralHub_EventScript_GachaUncommonToxicroak
	goto_if_eq VAR_RESULT, 11, CentralHub_EventScript_GachaUncommonScolipede
	goto_if_eq VAR_RESULT, 12, CentralHub_EventScript_GachaUncommonDarmanitan
	goto_if_eq VAR_RESULT, 13, CentralHub_EventScript_GachaUncommonTalonflame
	goto_if_eq VAR_RESULT, 14, CentralHub_EventScript_GachaUncommonLycanroc
	end

CentralHub_EventScript_GachaUncommonRaticate::
	givemon SPECIES_RATICATE, 5, ITEM_NONE
	goto CentralHub_EventScript_GachaUncommonGiven
	end

CentralHub_EventScript_GachaUncommonFearow::
	givemon SPECIES_FEAROW, 5, ITEM_NONE
	goto CentralHub_EventScript_GachaUncommonGiven
	end

CentralHub_EventScript_GachaUncommonFurret::
	givemon SPECIES_FURRET, 5, ITEM_NONE
	goto CentralHub_EventScript_GachaUncommonGiven
	end

CentralHub_EventScript_GachaUncommonNoctowl::
	givemon SPECIES_NOCTOWL, 5, ITEM_NONE
	goto CentralHub_EventScript_GachaUncommonGiven
	end

CentralHub_EventScript_GachaUncommonQuagsire::
	givemon SPECIES_QUAGSIRE, 5, ITEM_NONE
	goto CentralHub_EventScript_GachaUncommonGiven
	end

CentralHub_EventScript_GachaUncommonBibarel::
	givemon SPECIES_BIBAREL, 5, ITEM_NONE
	goto CentralHub_EventScript_GachaUncommonGiven
	end

CentralHub_EventScript_GachaUncommonStaraptor::
	givemon SPECIES_STARAPTOR, 5, ITEM_NONE
	goto CentralHub_EventScript_GachaUncommonGiven
	end

CentralHub_EventScript_GachaUncommonFloatzel::
	givemon SPECIES_FLOATZEL, 5, ITEM_NONE
	goto CentralHub_EventScript_GachaUncommonGiven
	end

CentralHub_EventScript_GachaUncommonAmbipom::
	givemon SPECIES_AMBIPOM, 5, ITEM_NONE
	goto CentralHub_EventScript_GachaUncommonGiven
	end

CentralHub_EventScript_GachaUncommonMismagius::
	givemon SPECIES_MISMAGIUS, 5, ITEM_NONE
	goto CentralHub_EventScript_GachaUncommonGiven
	end

CentralHub_EventScript_GachaUncommonToxicroak::
	givemon SPECIES_TOXICROAK, 5, ITEM_NONE
	goto CentralHub_EventScript_GachaUncommonGiven
	end

CentralHub_EventScript_GachaUncommonScolipede::
	givemon SPECIES_SCOLIPEDE, 5, ITEM_NONE
	goto CentralHub_EventScript_GachaUncommonGiven
	end

CentralHub_EventScript_GachaUncommonDarmanitan::
	givemon SPECIES_DARMANITAN, 5, ITEM_NONE
	goto CentralHub_EventScript_GachaUncommonGiven
	end

CentralHub_EventScript_GachaUncommonTalonflame::
	givemon SPECIES_TALONFLAME, 5, ITEM_NONE
	goto CentralHub_EventScript_GachaUncommonGiven
	end

CentralHub_EventScript_GachaUncommonLycanroc::
	givemon SPECIES_LYCANROC, 5, ITEM_NONE
	goto CentralHub_EventScript_GachaUncommonGiven
	end

CentralHub_EventScript_GachaUncommonGiven::
	goto_if_eq VAR_RESULT, 2, CentralHub_EventScript_GachaUncommonNoRoom
	removeitem ITEM_UNCOMMON_TOKEN
	playse SE_SHOP
	msgbox CentralHub_Text_GachaUncommonGotMon, MSGBOX_DEFAULT
	release
	end

CentralHub_EventScript_GachaUncommonDecline::
	msgbox CentralHub_Text_GachaUncommonDecline, MSGBOX_DEFAULT
	release
	end

CentralHub_EventScript_GachaUncommonNoToken::
	msgbox CentralHub_Text_GachaUncommonNoToken, MSGBOX_DEFAULT
	release
	end

CentralHub_EventScript_GachaUncommonNoRoom::
	msgbox CentralHub_Text_GachaUncommonNoRoom, MSGBOX_DEFAULT
	release
	end
CentralHub_Text_GachaUncommonIntro:
	.string "This GACHA MACHINE is full of\n"
	.string "bright, colourful eggs!\p"
	.string "It costs 1 UNCOMMON TOKEN\n"
	.string "for one pull. Want a go?$"

CentralHub_Text_GachaUncommonDecline:
	.string "Maybe next time, then!$"

CentralHub_Text_GachaUncommonNoToken:
	.string "You don't have an UNCOMMON TOKEN.\n"
	.string "Tougher trainers drop them when you beat them.$"

CentralHub_Text_GachaUncommonNoRoom:
	.string "Your party and PC are both full!\n"
	.string "Make room and come back.$"

CentralHub_Text_GachaUncommonGotMon:
	.string "The machine whirs and clicks!\n"
	.string "A POKéMON hatched straight away!$"
@ Rare Gacha — 1 RARE TOKEN per pull,
@ 10 level-5 hatched Pokemon (givemon, hatches straight away).
@ Same gacha sprite as the Common machine for now — recoloured
@ sprites per rarity are a later job.
CentralHub_EventScript_GachaRare::
	lock
	faceplayer
	msgbox CentralHub_Text_GachaRareIntro, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CentralHub_EventScript_GachaRareDecline
	checkitem ITEM_RARE_TOKEN
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_GachaRareNoToken
	random 10
	goto_if_eq VAR_RESULT, 0, CentralHub_EventScript_GachaRareDrapion
	goto_if_eq VAR_RESULT, 1, CentralHub_EventScript_GachaRareLeavanny
	goto_if_eq VAR_RESULT, 2, CentralHub_EventScript_GachaRareKrookodile
	goto_if_eq VAR_RESULT, 3, CentralHub_EventScript_GachaRareRoserade
	goto_if_eq VAR_RESULT, 4, CentralHub_EventScript_GachaRareWeavile
	goto_if_eq VAR_RESULT, 5, CentralHub_EventScript_GachaRareGliscor
	goto_if_eq VAR_RESULT, 6, CentralHub_EventScript_GachaRareTogekiss
	goto_if_eq VAR_RESULT, 7, CentralHub_EventScript_GachaRareElectivire
	goto_if_eq VAR_RESULT, 8, CentralHub_EventScript_GachaRareMagmortar
	goto_if_eq VAR_RESULT, 9, CentralHub_EventScript_GachaRareHaxorus
	end

CentralHub_EventScript_GachaRareDrapion::
	givemon SPECIES_DRAPION, 5, ITEM_NONE
	goto CentralHub_EventScript_GachaRareGiven
	end

CentralHub_EventScript_GachaRareLeavanny::
	givemon SPECIES_LEAVANNY, 5, ITEM_NONE
	goto CentralHub_EventScript_GachaRareGiven
	end

CentralHub_EventScript_GachaRareKrookodile::
	givemon SPECIES_KROOKODILE, 5, ITEM_NONE
	goto CentralHub_EventScript_GachaRareGiven
	end

CentralHub_EventScript_GachaRareRoserade::
	givemon SPECIES_ROSERADE, 5, ITEM_NONE
	goto CentralHub_EventScript_GachaRareGiven
	end

CentralHub_EventScript_GachaRareWeavile::
	givemon SPECIES_WEAVILE, 5, ITEM_NONE
	goto CentralHub_EventScript_GachaRareGiven
	end

CentralHub_EventScript_GachaRareGliscor::
	givemon SPECIES_GLISCOR, 5, ITEM_NONE
	goto CentralHub_EventScript_GachaRareGiven
	end

CentralHub_EventScript_GachaRareTogekiss::
	givemon SPECIES_TOGEKISS, 5, ITEM_NONE
	goto CentralHub_EventScript_GachaRareGiven
	end

CentralHub_EventScript_GachaRareElectivire::
	givemon SPECIES_ELECTIVIRE, 5, ITEM_NONE
	goto CentralHub_EventScript_GachaRareGiven
	end

CentralHub_EventScript_GachaRareMagmortar::
	givemon SPECIES_MAGMORTAR, 5, ITEM_NONE
	goto CentralHub_EventScript_GachaRareGiven
	end

CentralHub_EventScript_GachaRareHaxorus::
	givemon SPECIES_HAXORUS, 5, ITEM_NONE
	goto CentralHub_EventScript_GachaRareGiven
	end

CentralHub_EventScript_GachaRareGiven::
	goto_if_eq VAR_RESULT, 2, CentralHub_EventScript_GachaRareNoRoom
	removeitem ITEM_RARE_TOKEN
	playse SE_SHOP
	msgbox CentralHub_Text_GachaRareGotMon, MSGBOX_DEFAULT
	release
	end

CentralHub_EventScript_GachaRareDecline::
	msgbox CentralHub_Text_GachaRareDecline, MSGBOX_DEFAULT
	release
	end

CentralHub_EventScript_GachaRareNoToken::
	msgbox CentralHub_Text_GachaRareNoToken, MSGBOX_DEFAULT
	release
	end

CentralHub_EventScript_GachaRareNoRoom::
	msgbox CentralHub_Text_GachaRareNoRoom, MSGBOX_DEFAULT
	release
	end
CentralHub_Text_GachaRareIntro:
	.string "This GACHA MACHINE is full of\n"
	.string "bright, colourful eggs!\p"
	.string "It costs 1 RARE TOKEN\n"
	.string "for one pull. Want a go?$"

CentralHub_Text_GachaRareDecline:
	.string "Maybe next time, then!$"

CentralHub_Text_GachaRareNoToken:
	.string "You don't have a RARE TOKEN.\n"
	.string "Hard trainers drop them when you beat them.$"

CentralHub_Text_GachaRareNoRoom:
	.string "Your party and PC are both full!\n"
	.string "Make room and come back.$"

CentralHub_Text_GachaRareGotMon:
	.string "The machine whirs and clicks!\n"
	.string "A POKéMON hatched straight away!$"
@ UltraRare Gacha — 1 ULTRA-RARE TOKEN per pull,
@ 8 level-5 hatched Pokemon (givemon, hatches straight away).
@ Same gacha sprite as the Common machine for now — recoloured
@ sprites per rarity are a later job.
CentralHub_EventScript_GachaUltraRare::
	lock
	faceplayer
	msgbox CentralHub_Text_GachaUltraRareIntro, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CentralHub_EventScript_GachaUltraRareDecline
	checkitem ITEM_ULTRA_RARE_TOKEN
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_GachaUltraRareNoToken
	random 8
	goto_if_eq VAR_RESULT, 0, CentralHub_EventScript_GachaUltraRareDragonite
	goto_if_eq VAR_RESULT, 1, CentralHub_EventScript_GachaUltraRareTyranitar
	goto_if_eq VAR_RESULT, 2, CentralHub_EventScript_GachaUltraRareSalamence
	goto_if_eq VAR_RESULT, 3, CentralHub_EventScript_GachaUltraRareMetagross
	goto_if_eq VAR_RESULT, 4, CentralHub_EventScript_GachaUltraRareGarchomp
	goto_if_eq VAR_RESULT, 5, CentralHub_EventScript_GachaUltraRareHydreigon
	goto_if_eq VAR_RESULT, 6, CentralHub_EventScript_GachaUltraRareGoodra
	goto_if_eq VAR_RESULT, 7, CentralHub_EventScript_GachaUltraRareDragapult
	end

CentralHub_EventScript_GachaUltraRareDragonite::
	givemon SPECIES_DRAGONITE, 5, ITEM_NONE
	goto CentralHub_EventScript_GachaUltraRareGiven
	end

CentralHub_EventScript_GachaUltraRareTyranitar::
	givemon SPECIES_TYRANITAR, 5, ITEM_NONE
	goto CentralHub_EventScript_GachaUltraRareGiven
	end

CentralHub_EventScript_GachaUltraRareSalamence::
	givemon SPECIES_SALAMENCE, 5, ITEM_NONE
	goto CentralHub_EventScript_GachaUltraRareGiven
	end

CentralHub_EventScript_GachaUltraRareMetagross::
	givemon SPECIES_METAGROSS, 5, ITEM_NONE
	goto CentralHub_EventScript_GachaUltraRareGiven
	end

CentralHub_EventScript_GachaUltraRareGarchomp::
	givemon SPECIES_GARCHOMP, 5, ITEM_NONE
	goto CentralHub_EventScript_GachaUltraRareGiven
	end

CentralHub_EventScript_GachaUltraRareHydreigon::
	givemon SPECIES_HYDREIGON, 5, ITEM_NONE
	goto CentralHub_EventScript_GachaUltraRareGiven
	end

CentralHub_EventScript_GachaUltraRareGoodra::
	givemon SPECIES_GOODRA, 5, ITEM_NONE
	goto CentralHub_EventScript_GachaUltraRareGiven
	end

CentralHub_EventScript_GachaUltraRareDragapult::
	givemon SPECIES_DRAGAPULT, 5, ITEM_NONE
	goto CentralHub_EventScript_GachaUltraRareGiven
	end

CentralHub_EventScript_GachaUltraRareGiven::
	goto_if_eq VAR_RESULT, 2, CentralHub_EventScript_GachaUltraRareNoRoom
	removeitem ITEM_ULTRA_RARE_TOKEN
	playse SE_SHOP
	msgbox CentralHub_Text_GachaUltraRareGotMon, MSGBOX_DEFAULT
	release
	end

CentralHub_EventScript_GachaUltraRareDecline::
	msgbox CentralHub_Text_GachaUltraRareDecline, MSGBOX_DEFAULT
	release
	end

CentralHub_EventScript_GachaUltraRareNoToken::
	msgbox CentralHub_Text_GachaUltraRareNoToken, MSGBOX_DEFAULT
	release
	end

CentralHub_EventScript_GachaUltraRareNoRoom::
	msgbox CentralHub_Text_GachaUltraRareNoRoom, MSGBOX_DEFAULT
	release
	end
CentralHub_Text_GachaUltraRareIntro:
	.string "This GACHA MACHINE is full of\n"
	.string "bright, colourful eggs!\p"
	.string "It costs 1 ULTRA-RARE TOKEN\n"
	.string "for one pull. Want a go?$"

CentralHub_Text_GachaUltraRareDecline:
	.string "Maybe next time, then!$"

CentralHub_Text_GachaUltraRareNoToken:
	.string "You don't have an ULTRA-RARE TOKEN.\n"
	.string "Gym Leaders drop them when you beat them.$"

CentralHub_Text_GachaUltraRareNoRoom:
	.string "Your party and PC are both full!\n"
	.string "Make room and come back.$"

CentralHub_Text_GachaUltraRareGotMon:
	.string "The machine whirs and clicks!\n"
	.string "A POKéMON hatched straight away!$"

@ DEV teleporter (test tool, not story): warps the player to the
@ dev area, where warps lead to the four grind areas.
@ Warp form copied from the Route 102 hub guide
@ (Route102_EventScript_HubGuide: warp MAP_CENTRAL_HUB, 10, 16).
CentralHub_EventScript_DevTeleporter::
	lock
	faceplayer
	msgbox CentralHub_Text_DevTeleporter, MSGBOX_DEFAULT
	closemessage
	warp MAP_DEV_AREA, 10, 19
	release
	end

CentralHub_Text_DevTeleporter:
	.string "DEV teleporter. Step on in.$"
