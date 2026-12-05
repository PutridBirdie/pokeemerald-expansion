LavaridgeTown_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, LavaridgeTown_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, LavaridgeTown_OnFrame
	map_script MAP_SCRIPT_ON_LOAD, LavaridgeTown_OnLoad
	.byte 0

@ Reset the buyer quest-marker timer on map entry. VAR_TEMP_3 is the
@ frame-table gate (it must stay 0 for the OnFrame script to run
@ every frame) and VAR_TEMP_4 is the frame counter. Both are
@ scratch — no other LavaridgeTown script uses VAR_TEMP (verified
@ by grep). Same pattern as Oldale (a6a700cc) and SunbakedQuarry.
LavaridgeTown_OnLoad::
	setvar VAR_TEMP_3, 0
	setvar VAR_TEMP_4, 0
	end

LavaridgeTown_OnTransition:
	setflag FLAG_VISITED_LAVARIDGE_TOWN
	call_if_set FLAG_WHITEOUT_TO_LAVARIDGE, LavaridgeTown_EventScript_ClearLavaridgeWhiteOut
	call_if_set FLAG_DEFEATED_EVIL_TEAM_MT_CHIMNEY, LavaridgeTown_EventScript_ShowMtChimneyTrainers
	call Common_EventScript_SetupRivalGfxId
	call Common_EventScript_SetupRivalOnBikeGfxId
	call_if_eq VAR_LAVARIDGE_TOWN_STATE, 1, LavaridgeTown_EventScript_CheckSetRivalPos
	call_if_eq VAR_LAVARIDGE_TOWN_STATE, 1, LavaridgeTown_EventScript_HideMapNamePopup
	@ The buyer's figure (Coal Buyer stakeout) must never be
	@ visible outside its one scene: hide it on every entry.
	@ The flag is also set in new_game.inc for fresh saves; this
	@ net fixes existing saves (same pattern as the May-hide fix).
	call LavaridgeTown_EventScript_HideBuyerFigure
	end

LavaridgeTown_EventScript_HideBuyerFigure::
	setflag FLAG_LAVARIDGE_BUYER_FIGURE
	removeobject LOCALID_LAVARIDGE_BUYER_FIGURE
	return

LavaridgeTown_EventScript_ClearLavaridgeWhiteOut::
	clearflag FLAG_WHITEOUT_TO_LAVARIDGE
	return

LavaridgeTown_EventScript_CheckSetRivalPos::
	getplayerxy VAR_0x8004, VAR_0x8005
	goto_if_eq VAR_0x8004, 9, LavaridgeTown_EventScript_SetRivalPos
	return

LavaridgeTown_EventScript_SetRivalPos::
	setobjectxyperm LOCALID_LAVARIDGE_RIVAL, 11, 9
	setobjectxyperm LOCALID_LAVARIDGE_RIVAL_ON_BIKE, 9, 8
	setobjectmovementtype LOCALID_LAVARIDGE_RIVAL_ON_BIKE, MOVEMENT_TYPE_FACE_UP
	clearflag FLAG_HIDE_LAVARIDGE_TOWN_RIVAL
	return

LavaridgeTown_EventScript_ShowMtChimneyTrainers::
	clearflag FLAG_HIDE_MT_CHIMNEY_TRAINERS
	return

LavaridgeTown_EventScript_HideMapNamePopup::
	setflag FLAG_HIDE_MAP_NAME_POPUP
	return

LavaridgeTown_OnFrame:
	map_script_2 VAR_LAVARIDGE_TOWN_STATE, 1, LavaridgeTown_EventScript_RivalGiveGoGoggles
	map_script_2 VAR_TEMP_3, 0, LavaridgeTown_EventScript_SunShardBuyerMarker
	.2byte 0

LavaridgeTown_EventScript_RivalGiveGoGoggles::
	lockall
	getplayerxy VAR_0x8008, VAR_0x8009
	call_if_eq VAR_0x8008, 9, LavaridgeTown_EventScript_RivalNoticePlayer
	call_if_ne VAR_0x8008, 9, LavaridgeTown_EventScript_RivalExitHerbShop
	delay 20
	checkplayergender
	call_if_eq VAR_RESULT, MALE, LavaridgeTown_EventScript_PlayMayMusic
	call_if_eq VAR_RESULT, FEMALE, LavaridgeTown_EventScript_PlayBrendanMusic
	call_if_eq VAR_0x8008, 9, LavaridgeTown_EventScript_RivalApproachPlayer1
	call_if_ne VAR_0x8008, 9, LavaridgeTown_EventScript_RivalApproachPlayer2
	checkplayergender
	goto_if_eq VAR_RESULT, MALE, LavaridgeTown_EventScript_MayGiveGoGoggles
	goto_if_eq VAR_RESULT, FEMALE, LavaridgeTown_EventScript_BrendanGiveGoGoggles
	end

LavaridgeTown_EventScript_MayGiveGoGoggles::
	msgbox LavaridgeTown_Text_MayNiceBadgesTakeThis, MSGBOX_DEFAULT
	giveitem ITEM_GO_GOGGLES
	setflag FLAG_RECEIVED_GO_GOGGLES
	msgbox LavaridgeTown_Text_MayExplainGoGogglesChallengeDad, MSGBOX_DEFAULT
	goto LavaridgeTown_EventScript_RivalExit
	end

LavaridgeTown_EventScript_BrendanGiveGoGoggles::
	msgbox LavaridgeTown_Text_BrendanNiceBadgesTakeThis, MSGBOX_DEFAULT
	giveitem ITEM_GO_GOGGLES
	setflag FLAG_RECEIVED_GO_GOGGLES
	msgbox LavaridgeTown_Text_BrendanExplainGoGogglesChallengeDad, MSGBOX_DEFAULT
	goto LavaridgeTown_EventScript_RivalExit
	end

LavaridgeTown_EventScript_RivalExit::
	closemessage
	removeobject LOCALID_LAVARIDGE_RIVAL
	addobject LOCALID_LAVARIDGE_RIVAL_ON_BIKE
	delay 30
	call_if_eq VAR_0x8008, 9, LavaridgeTown_EventScript_RivalExit1
	call_if_ne VAR_0x8008, 9, LavaridgeTown_EventScript_RivalExit2
	removeobject LOCALID_LAVARIDGE_RIVAL_ON_BIKE
	setvar VAR_LAVARIDGE_TOWN_STATE, 2
	clearflag FLAG_HIDE_MAP_NAME_POPUP
	savebgm MUS_DUMMY
	fadedefaultbgm
	releaseall
	end

LavaridgeTown_EventScript_PlayMayMusic::
	playbgm MUS_ENCOUNTER_MAY, TRUE
	return

LavaridgeTown_EventScript_PlayBrendanMusic::
	playbgm MUS_ENCOUNTER_BRENDAN, TRUE
	return

LavaridgeTown_EventScript_RivalNoticePlayer::
	applymovement LOCALID_LAVARIDGE_RIVAL, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_LAVARIDGE_RIVAL, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_LAVARIDGE_RIVAL, Common_Movement_Delay48
	waitmovement 0
	return

LavaridgeTown_EventScript_RivalExitHerbShop::
	opendoor 12, 15
	waitdooranim
	addobject LOCALID_LAVARIDGE_RIVAL
	applymovement LOCALID_LAVARIDGE_RIVAL, LavaridgeTown_Movement_RivalExitHerbShop
	waitmovement 0
	closedoor 12, 15
	waitdooranim
	applymovement LOCALID_LAVARIDGE_RIVAL, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_LAVARIDGE_RIVAL, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_LAVARIDGE_RIVAL, Common_Movement_Delay48
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	return

LavaridgeTown_EventScript_RivalApproachPlayer1::
	applymovement LOCALID_LAVARIDGE_RIVAL, LavaridgeTown_Movement_RivalApproachPlayer1
	waitmovement 0
	return

LavaridgeTown_EventScript_RivalApproachPlayer2::
	applymovement LOCALID_LAVARIDGE_RIVAL, LavaridgeTown_Movement_RivalApproachPlayer2
	waitmovement 0
	return

LavaridgeTown_EventScript_RivalExit1::
	applymovement LOCALID_PLAYER, LavaridgeTown_Movement_PlayerWatchRivalExit
	applymovement LOCALID_LAVARIDGE_RIVAL_ON_BIKE, LavaridgeTown_Movement_RivalExit1
	waitmovement 0
	return

LavaridgeTown_EventScript_RivalExit2::
	applymovement LOCALID_LAVARIDGE_RIVAL_ON_BIKE, LavaridgeTown_Movement_RivalExit2
	waitmovement 0
	return

LavaridgeTown_Movement_RivalExit2:
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	step_end

LavaridgeTown_Movement_PlayerWatchRivalExit:
	delay_16
	delay_8
	walk_in_place_faster_right
	step_end

LavaridgeTown_Movement_RivalExit1:
	walk_fast_down
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	step_end

LavaridgeTown_Movement_RivalApproachPlayer2:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

LavaridgeTown_Movement_RivalApproachPlayer1:
	walk_left
	walk_left
	walk_up
	step_end

LavaridgeTown_Movement_RivalExitHerbShop:
	walk_down
	step_end

LavaridgeTown_EventScript_HotSpringsTrigger::
	specialvar VAR_RESULT, GetPlayerFacingDirection
	goto_if_eq VAR_RESULT, DIR_SOUTH, LavaridgeTown_EventScript_EnteredHotSprings
	end

LavaridgeTown_EventScript_EnteredHotSprings::
	incrementgamestat GAME_STAT_ENTERED_HOT_SPRINGS
	end

LavaridgeTown_EventScript_ExpertM::
	msgbox LavaridgeTown_Text_HotSpringsNeverRunDry, MSGBOX_NPC
	end

LavaridgeTown_EventScript_OldMan::
	msgbox LavaridgeTown_Text_PokemonNippedBackside, MSGBOX_SIGN
	end

LavaridgeTown_EventScript_Twin::
	msgbox LavaridgeTown_Text_BatheInHotSpringsEveryDay, MSGBOX_NPC
	end

LavaridgeTown_EventScript_HotSpringsOldWoman1::
	msgbox LavaridgeTown_Text_IfPokemonInHotSprings, MSGBOX_NPC
	end

LavaridgeTown_EventScript_HotSpringsOldWoman2::
	msgbox LavaridgeTown_Text_HotSpringsClaims, MSGBOX_NPC
	end

LavaridgeTown_EventScript_ExpertF::
	msgbox LavaridgeTown_Text_OhYouLikeHotSprings, MSGBOX_NPC
	end

LavaridgeTown_EventScript_EggWoman::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_LAVARIDGE_EGG, LavaridgeTown_EventScript_ReceivedEgg
	msgbox LavaridgeTown_Text_HaveEggWillYouTakeIt, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, LavaridgeTown_EventScript_DeclineEgg
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, LavaridgeTown_EventScript_NoRoomForEgg
	msgbox LavaridgeTown_Text_HopeYoullWalkPlentyWithEgg, MSGBOX_DEFAULT
	setflag FLAG_RECEIVED_LAVARIDGE_EGG
	playfanfare MUS_OBTAIN_ITEM
	message LavaridgeTown_Text_ReceivedTheEgg
	waitfanfare
	giveegg SPECIES_WYNAUT
	release
	end

LavaridgeTown_EventScript_ReceivedEgg::
	msgbox LavaridgeTown_Text_EverySoOftenEggFoundAtDayCare, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_EventScript_NoRoomForEgg::
	msgbox LavaridgeTown_Text_NoRoomForThisEgg, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_EventScript_DeclineEgg::
	msgbox LavaridgeTown_Text_AsYouWishThen, MSGBOX_DEFAULT
	release
	end

@ SUN SHARD buyer for the Sunbaked Quarry delivery quest (one-time).
@ LOCALID_LAVARIDGE_BUYER (15,7), just south of the MART door.
@ Tracked by VAR_QUARRY_DELIVERY_QUEST (0x4114, defined in vars.h):
@  0 = not offered yet: he is waiting on a delivery, but does not
@      know the player. 1 = active: hand in 3 SUN SHARDS for
@      3 COMMON TOKEN + 1 FIRE SHARD. 2 = done.
@ Bag space for BOTH rewards is checked before any shards are
@ removed; if the BAG is full the shards stay and the var stays 1.
LavaridgeTown_EventScript_SunShardBuyer::
	lock
	faceplayer
	goto_if_eq VAR_QUARRY_DELIVERY_QUEST, 0, LavaridgeTown_EventScript_SunShardBuyerWaiting
	goto_if_eq VAR_QUARRY_DELIVERY_QUEST, 1, LavaridgeTown_EventScript_SunShardBuyerCheck
	msgbox LavaridgeTown_Text_SunShardBuyerDone, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_EventScript_SunShardBuyerWaiting::
	msgbox LavaridgeTown_Text_SunShardBuyerWaiting, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_EventScript_SunShardBuyerCheck::
	checkitem ITEM_SUN_SHARD, 3
	goto_if_eq VAR_RESULT, FALSE, LavaridgeTown_EventScript_SunShardBuyerReminder
	checkitemspace ITEM_COMMON_TOKEN, 3
	goto_if_eq VAR_RESULT, FALSE, LavaridgeTown_EventScript_SunShardBuyerNoRoom
	checkitemspace ITEM_FIRE_SHARD, 1
	goto_if_eq VAR_RESULT, FALSE, LavaridgeTown_EventScript_SunShardBuyerNoRoom
	removeitem ITEM_SUN_SHARD, 3
	msgbox LavaridgeTown_Text_SunShardBuyerThanks, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_COMMON_TOKEN, 3
	giveitem ITEM_FIRE_SHARD, 1
	setvar VAR_QUARRY_DELIVERY_QUEST, 2
	release
	end

LavaridgeTown_EventScript_SunShardBuyerReminder::
	msgbox LavaridgeTown_Text_SunShardBuyerReminder, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_EventScript_SunShardBuyerNoRoom::
	msgbox LavaridgeTown_Text_SunShardBuyerNoRoom, MSGBOX_DEFAULT
	release
	end

@ Buyer quest marker — same 120-frame pulse as Oldale (a6a700cc)
@ and SunbakedQuarry: "!" over the buyer when the delivery is
@ active (var == 1) and the player holds fewer than 3 SUN SHARDS,
@ "?" when holding 3+ (ready to hand in), nothing when the quest
@ is not offered (0) or done (2).
@ NOTE (5 Dec 2026): this marker used to pulse every 120 frames, but an
@ OnFrame entry that matches every frame eats ALL player input (the engine
@ checks TryRunOnFrameMapScript before Start/movement), soft-locking the
@ game on map entry. It is now one-shot per entry: it sets VAR_TEMP_3 to 1
@ on its first run so the entry stops matching. The bubble shows once when
@ the player walks in; the quest log is the persistent record.
LavaridgeTown_EventScript_SunShardBuyerMarker::
	setvar VAR_TEMP_3, 1
	@ Blue-screen fix (same as the lab Birch crash): the buyer
	@ can sit outside the engine's object-spawn view on entry,
	@ so force-spawn him before any bubble. addobject is a
	@ no-op if he is already there.
	addobject LOCALID_LAVARIDGE_BUYER
	goto_if_eq VAR_QUARRY_DELIVERY_QUEST, 1, LavaridgeTown_EventScript_SunShardBuyerMarkerActive
	goto LavaridgeTown_EventScript_QuestMarkerNurse

LavaridgeTown_EventScript_SunShardBuyerMarkerActive::
	checkitem ITEM_SUN_SHARD, 3
	goto_if_eq VAR_RESULT, TRUE, LavaridgeTown_EventScript_SunShardBuyerMarkerQuestion
	applymovement LOCALID_LAVARIDGE_BUYER, Common_Movement_ExclamationMark
	goto LavaridgeTown_EventScript_QuestMarkerNurse

LavaridgeTown_EventScript_SunShardBuyerMarkerQuestion::
	applymovement LOCALID_LAVARIDGE_BUYER, Common_Movement_QuestionMark
	goto LavaridgeTown_EventScript_QuestMarkerNurse

LavaridgeTown_EventScript_SunShardBuyerMarkerEnd::
	end

@ ---------------------------------------------------------------------
@ Quest markers for the four Lavaridge story quests. Chained off the
@ Sun Shard buyer marker above, so the single OnFrame entry
@ (VAR_TEMP_3, 0) still runs exactly once per map entry: the buyer
@ branches fall through here, and this chain ends at
@ SunShardBuyerMarkerEnd. "!" when a quest can be offered, "?" when
@ it is ready to hand in. Badge-locked quests show NO marker before
@ FLAG_BADGE04_GET (Flannery). addobject each bubbled NPC first
@ (spawn-rect rule); all have hide flag 0 except the Slugma, which
@ is never bubbled and is never addobjected here.
@ ---------------------------------------------------------------------
LavaridgeTown_EventScript_QuestMarkerNurse::
	addobject LOCALID_LAVARIDGE_HOTSPRING_NURSE
	addobject LOCALID_LAVARIDGE_RANGER
	addobject LOCALID_LAVARIDGE_HIKER
	addobject LOCALID_LAVARIDGE_COAL_MERCHANT
	addobject LOCALID_LAVARIDGE_FLINT_TRADER
	addobject LOCALID_LAVARIDGE_CHARM_TRADER
	addobject LOCALID_LAVARIDGE_TOKEN_MAN
	addobject LOCALID_LAVARIDGE_FURNACE_KEEPER
	goto_if_eq VAR_LAVARIDGE_NURSE_QUEST, 0, LavaridgeTown_EventScript_QuestMarkerNurseExclaim
	goto_if_eq VAR_LAVARIDGE_NURSE_QUEST, 1, LavaridgeTown_EventScript_QuestMarkerNurseCheckHeal
	goto_if_eq VAR_LAVARIDGE_NURSE_QUEST, 2, LavaridgeTown_EventScript_QuestMarkerTorkoalQuestion
	goto_if_eq VAR_LAVARIDGE_NURSE_QUEST, 3, LavaridgeTown_EventScript_QuestMarkerNurseQuestion
	goto LavaridgeTown_EventScript_QuestMarkerRanger

LavaridgeTown_EventScript_QuestMarkerNurseExclaim::
	applymovement LOCALID_LAVARIDGE_HOTSPRING_NURSE, Common_Movement_ExclamationMark
	goto LavaridgeTown_EventScript_QuestMarkerRanger

LavaridgeTown_EventScript_QuestMarkerNurseCheckHeal::
	checkitem ITEM_BURN_HEAL
	goto_if_eq VAR_RESULT, TRUE, LavaridgeTown_EventScript_QuestMarkerSlugmaQuestion
	goto LavaridgeTown_EventScript_QuestMarkerRanger

LavaridgeTown_EventScript_QuestMarkerSlugmaQuestion::
	@ The SLUGMA is only addobjected here, when var == 1 and its
	@ hide flag is known unset (it is set at var 2 -> 3), so this
	@ can never wrongly reveal it after it soaks.
	addobject LOCALID_LAVARIDGE_SLUGMA
	applymovement LOCALID_LAVARIDGE_SLUGMA, Common_Movement_QuestionMark
	goto LavaridgeTown_EventScript_QuestMarkerRanger

LavaridgeTown_EventScript_QuestMarkerTorkoalQuestion::
	@ Same guard as the SLUGMA above: the TORKOAL is only
	@ addobjected at var == 2, before it can ever be beaten.
	addobject LOCALID_LAVARIDGE_TORKOAL
	applymovement LOCALID_LAVARIDGE_TORKOAL, Common_Movement_QuestionMark
	goto LavaridgeTown_EventScript_QuestMarkerRanger

LavaridgeTown_EventScript_QuestMarkerNurseQuestion::
	applymovement LOCALID_LAVARIDGE_HOTSPRING_NURSE, Common_Movement_QuestionMark
	goto LavaridgeTown_EventScript_QuestMarkerRanger

LavaridgeTown_EventScript_QuestMarkerRanger::
	goto_if_eq VAR_LAVARIDGE_TRAIL_QUEST, 0, LavaridgeTown_EventScript_QuestMarkerRangerExclaim
	goto LavaridgeTown_EventScript_QuestMarkerHiker

LavaridgeTown_EventScript_QuestMarkerRangerExclaim::
	applymovement LOCALID_LAVARIDGE_RANGER, Common_Movement_ExclamationMark
	goto LavaridgeTown_EventScript_QuestMarkerHiker

LavaridgeTown_EventScript_QuestMarkerHiker::
	goto_if_eq VAR_LAVARIDGE_TRAIL_QUEST, 5, LavaridgeTown_EventScript_QuestMarkerHikerQuestion
	goto_if_eq VAR_LAVARIDGE_TRAIL_QUEST, 7, LavaridgeTown_EventScript_QuestMarkerHikerQuestion
	goto LavaridgeTown_EventScript_QuestMarkerCoalMerchant

LavaridgeTown_EventScript_QuestMarkerHikerQuestion::
	applymovement LOCALID_LAVARIDGE_HIKER, Common_Movement_QuestionMark
	goto LavaridgeTown_EventScript_QuestMarkerCoalMerchant

LavaridgeTown_EventScript_QuestMarkerCoalMerchant::
	goto_if_unset FLAG_BADGE04_GET, LavaridgeTown_EventScript_QuestMarkerFurnaceKeeper
	goto_if_eq VAR_LAVARIDGE_COAL_QUEST, 0, LavaridgeTown_EventScript_QuestMarkerCoalMerchantExclaim
	goto LavaridgeTown_EventScript_QuestMarkerFlintTrader

LavaridgeTown_EventScript_QuestMarkerCoalMerchantExclaim::
	applymovement LOCALID_LAVARIDGE_COAL_MERCHANT, Common_Movement_ExclamationMark
	goto LavaridgeTown_EventScript_QuestMarkerFlintTrader

LavaridgeTown_EventScript_QuestMarkerFlintTrader::
	goto_if_eq VAR_LAVARIDGE_COAL_QUEST, 1, LavaridgeTown_EventScript_QuestMarkerFlintTraderCheckCoal
	goto LavaridgeTown_EventScript_QuestMarkerCharmTrader

LavaridgeTown_EventScript_QuestMarkerFlintTraderCheckCoal::
	checkitem ITEM_COAL
	goto_if_eq VAR_RESULT, TRUE, LavaridgeTown_EventScript_QuestMarkerFlintTraderQuestion
	goto LavaridgeTown_EventScript_QuestMarkerCharmTrader

LavaridgeTown_EventScript_QuestMarkerFlintTraderQuestion::
	applymovement LOCALID_LAVARIDGE_FLINT_TRADER, Common_Movement_QuestionMark
	goto LavaridgeTown_EventScript_QuestMarkerCharmTrader

LavaridgeTown_EventScript_QuestMarkerCharmTrader::
	goto_if_eq VAR_LAVARIDGE_COAL_QUEST, 2, LavaridgeTown_EventScript_QuestMarkerCharmTraderCheckFlint
	goto LavaridgeTown_EventScript_QuestMarkerTokenMan

LavaridgeTown_EventScript_QuestMarkerCharmTraderCheckFlint::
	checkitem ITEM_FLINT
	goto_if_eq VAR_RESULT, TRUE, LavaridgeTown_EventScript_QuestMarkerCharmTraderQuestion
	goto LavaridgeTown_EventScript_QuestMarkerTokenMan

LavaridgeTown_EventScript_QuestMarkerCharmTraderQuestion::
	applymovement LOCALID_LAVARIDGE_CHARM_TRADER, Common_Movement_QuestionMark
	goto LavaridgeTown_EventScript_QuestMarkerTokenMan

LavaridgeTown_EventScript_QuestMarkerTokenMan::
	goto_if_eq VAR_LAVARIDGE_COAL_QUEST, 3, LavaridgeTown_EventScript_QuestMarkerTokenManCheckCharm
	goto LavaridgeTown_EventScript_QuestMarkerFurnaceKeeper

LavaridgeTown_EventScript_QuestMarkerTokenManCheckCharm::
	checkitem ITEM_CHARM
	goto_if_eq VAR_RESULT, TRUE, LavaridgeTown_EventScript_QuestMarkerTokenManQuestion
	goto LavaridgeTown_EventScript_QuestMarkerFurnaceKeeper

LavaridgeTown_EventScript_QuestMarkerTokenManQuestion::
	applymovement LOCALID_LAVARIDGE_TOKEN_MAN, Common_Movement_QuestionMark
	goto LavaridgeTown_EventScript_QuestMarkerFurnaceKeeper

LavaridgeTown_EventScript_QuestMarkerFurnaceKeeper::
	goto_if_unset FLAG_BADGE04_GET, LavaridgeTown_EventScript_SunShardBuyerMarkerEnd
	goto_if_eq VAR_LAVARIDGE_FURNACE_QUEST, 0, LavaridgeTown_EventScript_QuestMarkerFurnaceKeeperExclaim
	goto_if_eq VAR_LAVARIDGE_FURNACE_QUEST, 2, LavaridgeTown_EventScript_QuestMarkerFurnaceKeeperQuestion
	goto_if_eq VAR_LAVARIDGE_FURNACE_QUEST, 4, LavaridgeTown_EventScript_QuestMarkerFurnaceKeeperQuestion
	goto LavaridgeTown_EventScript_SunShardBuyerMarkerEnd

LavaridgeTown_EventScript_QuestMarkerFurnaceKeeperExclaim::
	applymovement LOCALID_LAVARIDGE_FURNACE_KEEPER, Common_Movement_ExclamationMark
	goto LavaridgeTown_EventScript_SunShardBuyerMarkerEnd

LavaridgeTown_EventScript_QuestMarkerFurnaceKeeperQuestion::
	applymovement LOCALID_LAVARIDGE_FURNACE_KEEPER, Common_Movement_QuestionMark
	goto LavaridgeTown_EventScript_SunShardBuyerMarkerEnd

LavaridgeTown_EventScript_TownSign::
	msgbox LavaridgeTown_Text_TownSign, MSGBOX_SIGN
	end

LavaridgeTown_EventScript_GymSign::
	msgbox LavaridgeTown_Text_GymSign, MSGBOX_SIGN
	end

LavaridgeTown_EventScript_HerbShopSign::
	msgbox LavaridgeTown_Text_HerbShopSign, MSGBOX_SIGN
	end

LavaridgeTown_Text_MayNiceBadgesTakeThis:
	.string "MAY: {PLAYER}{KUN}! Long time no see!\p"
	.string "Oh? While I visited the hot springs,\n"
	.string "you got the LAVARIDGE GYM BADGE.\p"
	.string "You must have collected\n"
	.string "good POKéMON…\l"
	.string "No, I believe you raised some.\p"
	.string "I guess it would be okay for you to\n"
	.string "have this.$"

LavaridgeTown_Text_MayExplainGoGogglesChallengeDad:
	.string "MAY: With those GO-GOGGLES, you'll\n"
	.string "have no trouble getting through the\l"
	.string "desert near ROUTE 111.\p"
	.string "But, wow, {PLAYER}{KUN}…\n"
	.string "Challenging GYMS…\p"
	.string "You're trying hard because you don't\n"
	.string "want to lose to me, I bet!\p"
	.string "{PLAYER}{KUN}, I think I should challenge\n"
	.string "your dad in PETALBURG GYM.\p"
	.string "See you again!$"

LavaridgeTown_Text_BrendanNiceBadgesTakeThis:
	.string "BRENDAN: {PLAYER}, hey, it's been a while.\n"
	.string "How's it going?\p"
	.string "Hmm…\n"
	.string "That's a decent collection of BADGES.\p"
	.string "All right, then.\n"
	.string "You may as well have this.$"

LavaridgeTown_Text_BrendanExplainGoGogglesChallengeDad:
	.string "BRENDAN: Keep those with you if you're\n"
	.string "planning on going into that desert near\l"
	.string "ROUTE 111.\p"
	.string "There should be some POKéMON that\n"
	.string "are exclusively desert-dwellers.\l"
	.string "You might look around for those.\p"
	.string "As for me…\n"
	.string "I'm considering challenging NORMAN,\l"
	.string "the GYM LEADER of PETALBURG.\p"
	.string "Unlike you, {PLAYER}, your dad looks like\n"
	.string "he really is tough.\p"
	.string "See you around!$"

LavaridgeTown_Text_HaveEggWillYouTakeIt:
	.string "I have here an EGG.\p"
	.string "I'd hoped to hatch it by covering it in\n"
	.string "hot sand by the hot springs.\l"
	.string "But that doesn't seem to be enough…\p"
	.string "I've heard it would be best if it were\n"
	.string "kept together with POKéMON and\l"
	.string "carried about.\p"
	.string "You are a TRAINER, yes?\n"
	.string "And your POKéMON radiate vitality.\p"
	.string "So, what say you?\n"
	.string "Will you take this EGG to hatch?$"

LavaridgeTown_Text_HopeYoullWalkPlentyWithEgg:
	.string "Good! I hope you'll walk plenty with\n"
	.string "this here EGG!$"

LavaridgeTown_Text_ReceivedTheEgg:
	.string "{PLAYER} received the EGG.$"

LavaridgeTown_Text_NoRoomForThisEgg:
	.string "Oh? You've too many POKéMON.\n"
	.string "There's no room for this EGG…$"

LavaridgeTown_Text_AsYouWishThen:
	.string "As you wish, then…\p"
	.string "If you have a change of heart about\n"
	.string "hatching this EGG, I will be here.$"

LavaridgeTown_Text_EverySoOftenEggFoundAtDayCare:
	.string "Every so often, an EGG will be found at\n"
	.string "the POKéMON DAY CARE.\p"
	.string "Or at least that's how the rumor goes.$"

LavaridgeTown_Text_HotSpringsNeverRunDry:
	.string "We draw as much hot water as we need,\n"
	.string "and yet the hot springs never run dry.\p"
	.string "Isn't it magical?\p"
	.string "These hot springs appear near active\n"
	.string "volcanoes. Veins of water under the\l"
	.string "ground are heated by magma to well up\l"
	.string "as hot springs.$"

LavaridgeTown_Text_PokemonNippedBackside:
	.string "Being buried in this hot sand is…\n"
	.string "Sigh…\p"
	.string "So warm and heavenly…\p"
	.string "Eh? Gyaah! Ouch!\p"
	.string "A POKéMON nipped my backside!$"

LavaridgeTown_Text_OhYouLikeHotSprings:
	.string "Oh, you like hot springs, do you?\p"
	.string "That's surprising for one as young\n"
	.string "as you.$"

LavaridgeTown_Text_BatheInHotSpringsEveryDay:
	.string "I bathe in the hot springs every day.\p"
	.string "I want to become a beautiful and strong\n"
	.string "GYM LEADER like FLANNERY.$"

LavaridgeTown_Text_IfPokemonInHotSprings:
	.string "If people put POKéMON in hot springs,\n"
	.string "it might be seriously strange.\p"
	.string "Why, it might be an electric bath, or\n"
	.string "a bubble bath, or even a lava bath…$"

LavaridgeTown_Text_HotSpringsClaims:
	.string "They're claiming that these hot springs\n"
	.string "are good for calming nervous tension,\l"
	.string "relieving aching muscles, solving\l"
	.string "romantic problems, and attracting\l"
	.string "money…$"

LavaridgeTown_Text_TownSign:
	.string "LAVARIDGE TOWN\p"
	.string "“POKéMON CENTER HOT SPRINGS\n"
	.string "An excellent place for relaxing!”$"

LavaridgeTown_Text_GymSign:
	.string "LAVARIDGE TOWN POKéMON GYM\n"
	.string "LEADER: FLANNERY\l"
	.string "“One with a fiery passion that burns!”$"

LavaridgeTown_Text_HerbShopSign:
	.string "POKéMON HERB SHOP\n"
	.string "“Bitter taste--better cure!”$"

LavaridgeTown_Text_SunShardBuyerWaiting:
	.string "I am waiting for SUN SHARDS\n"
	.string "from the SUNBAKED QUARRY.$"

LavaridgeTown_Text_SunShardBuyerReminder:
	.string "I need 3 SUN SHARDS.\n"
	.string "Bring them and I will pay.$"

LavaridgeTown_Text_SunShardBuyerThanks:
	.string "These shards are just right!\p"
	.string "Take these tokens, and a\n"
	.string "FIRE SHARD for your trouble.$"

LavaridgeTown_Text_SunShardBuyerDone:
	.string "That delivery was worth it.\n"
	.string "The pots will fire so gold!$"

LavaridgeTown_Text_SunShardBuyerNoRoom:
	.string "Your BAG is too full for\n"
	.string "the pay. Make some room.$"


@ =====================================================================
@ QUEST 1 - THE HOT SPRING NURSE (open, no badge gate)
@ Giver: the old woman at the hot spring, LOCALID_LAVARIDGE_HOTSPRING_NURSE
@ (6,5). A burned SLUGMA (7,5) needs a BURN HEAL and a steady
@ hand - then a grumpy TORKOAL (3,4) is blocking the hottest
@ part of the spring, and the SLUGMA cannot soak until it is
@ moved. Two beats: heal the SLUGMA, then battle the TORKOAL
@ (wild battle, Lv 28) so the SLUGMA can soak and recover.
@ Tracked by VAR_LAVARIDGE_NURSE_QUEST (0x412A, define requested
@ from the coordinator): 0 = not offered, 1 = active (need a
@ BURN HEAL), 2 = SLUGMA healed (TORKOAL blocks the spring),
@ 3 = spring cleared (ready to hand in at the nurse), 4 = done
@ (rival gossip not yet told), 5 = done + gossip told. The
@ SLUGMA object is hidden by FLAG_LAVARIDGE_SLUGMA_HEALED once
@ it soaks; the TORKOAL by FLAG_LAVARIDGE_TORKOAL_BEATEN once
@ beaten. Reward: 1 UNCOMMON TOKEN + 2 COMMON TOKEN + 1 FIRE
@ SHARD, at the nurse hand-in. The rival gossip is
@ gender-branched (May for boy players, Brendan for girl
@ players) via checkplayergender, per the lab pattern. Bag
@ checks and the BURN HEAL take-away stay before the closing
@ dialogue; reward giveitems come after closemessage, then setvar.
@ =====================================================================
LavaridgeTown_EventScript_Nurse::
	lock
	faceplayer
	goto_if_eq VAR_LAVARIDGE_NURSE_QUEST, 5, LavaridgeTown_EventScript_NurseDone
	goto_if_eq VAR_LAVARIDGE_NURSE_QUEST, 4, LavaridgeTown_EventScript_NurseGossip
	goto_if_eq VAR_LAVARIDGE_NURSE_QUEST, 3, LavaridgeTown_EventScript_NurseHandIn
	goto_if_eq VAR_LAVARIDGE_NURSE_QUEST, 2, LavaridgeTown_EventScript_NurseSoakReminder
	goto_if_eq VAR_LAVARIDGE_NURSE_QUEST, 1, LavaridgeTown_EventScript_NurseReminder
	msgbox LavaridgeTown_Text_NurseOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, LavaridgeTown_EventScript_NurseDecline
	setvar VAR_LAVARIDGE_NURSE_QUEST, 1
	msgbox LavaridgeTown_Text_NurseAccepted, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_EventScript_NurseDecline::
	msgbox LavaridgeTown_Text_NurseDecline, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_EventScript_NurseReminder::
	msgbox LavaridgeTown_Text_NurseReminder, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_EventScript_NurseSoakReminder::
	msgbox LavaridgeTown_Text_NurseSoakReminder, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_EventScript_NurseDone::
	msgbox LavaridgeTown_Text_NurseDone, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_EventScript_NurseHandIn::
	checkitemspace ITEM_UNCOMMON_TOKEN
	goto_if_eq VAR_RESULT, FALSE, LavaridgeTown_EventScript_NurseNoRoom
	checkitemspace ITEM_COMMON_TOKEN, 2
	goto_if_eq VAR_RESULT, FALSE, LavaridgeTown_EventScript_NurseNoRoom
	checkitemspace ITEM_FIRE_SHARD, 1
	goto_if_eq VAR_RESULT, FALSE, LavaridgeTown_EventScript_NurseNoRoom
	msgbox LavaridgeTown_Text_NurseHandIn, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_UNCOMMON_TOKEN
	giveitem ITEM_COMMON_TOKEN, 2
	giveitem ITEM_FIRE_SHARD, 1
	setvar VAR_LAVARIDGE_NURSE_QUEST, 4
	release
	end

LavaridgeTown_EventScript_NurseNoRoom::
	msgbox LavaridgeTown_Text_NurseNoRoom, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_EventScript_NurseGossip::
	checkplayergender
	goto_if_eq VAR_RESULT, MALE, LavaridgeTown_EventScript_NurseGossipMay
	goto LavaridgeTown_EventScript_NurseGossipBrendan

LavaridgeTown_EventScript_NurseGossipMay::
	msgbox LavaridgeTown_Text_NurseGossipMay, MSGBOX_DEFAULT
	setvar VAR_LAVARIDGE_NURSE_QUEST, 5
	release
	end

LavaridgeTown_EventScript_NurseGossipBrendan::
	msgbox LavaridgeTown_Text_NurseGossipBrendan, MSGBOX_DEFAULT
	setvar VAR_LAVARIDGE_NURSE_QUEST, 5
	release
	end

LavaridgeTown_EventScript_Slugma::
	lock
	faceplayer
	goto_if_eq VAR_LAVARIDGE_NURSE_QUEST, 2, LavaridgeTown_EventScript_SlugmaBetter
	goto_if_eq VAR_LAVARIDGE_NURSE_QUEST, 1, LavaridgeTown_EventScript_SlugmaCheckHeal
	msgbox LavaridgeTown_Text_SlugmaHurt, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_EventScript_SlugmaBetter::
	msgbox LavaridgeTown_Text_SlugmaBetter, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_EventScript_SlugmaCheckHeal::
	checkitem ITEM_BURN_HEAL
	goto_if_eq VAR_RESULT, TRUE, LavaridgeTown_EventScript_SlugmaHealScene
	msgbox LavaridgeTown_Text_SlugmaNeedsHeal, MSGBOX_DEFAULT
	release
	end

@ CUTSCENE - "The Hot Spring Nurse", beat 1: healing the burned
@ SLUGMA. Trigger: talking to the SLUGMA while the quest is
@ active (var 1) and the player holds a BURN HEAL. Plays once.
@ The talk entry already did lock, so this scene stays under
@ lock / release (the fossil-quest pattern) and moves the nurse
@ as a second actor. Beats: (1) the nurse notices - SE_PIN,
@ "!" bubble, turns to face the SLUGMA; (2) she speaks, steady
@ and close; (3) the BURN HEAL is used - SE_USE_ITEM, "!" over
@ the SLUGMA, a beat; (4) the burns fade. No reward yet - the
@ SLUGMA still needs the spring, and the TORKOAL blocks it.
@ The BURN HEAL is taken before the dialogue; setvar 2 here.
LavaridgeTown_EventScript_SlugmaHealScene::
	removeitem ITEM_BURN_HEAL, 1
	playse SE_PIN
	applymovement LOCALID_LAVARIDGE_HOTSPRING_NURSE, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_LAVARIDGE_HOTSPRING_NURSE, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	msgbox LavaridgeTown_Text_NurseHeal1, MSGBOX_DEFAULT
	closemessage
	playse SE_USE_ITEM
	applymovement LOCALID_LAVARIDGE_SLUGMA, Common_Movement_ExclamationMark
	waitmovement 0
	delay 30
	msgbox LavaridgeTown_Text_SlugmaHealed, MSGBOX_DEFAULT
	msgbox LavaridgeTown_Text_NurseHealNext, MSGBOX_DEFAULT
	setvar VAR_LAVARIDGE_NURSE_QUEST, 2
	release
	end

@ CUTSCENE - "The Hot Spring Nurse", beat 2: moving the TORKOAL.
@ Trigger: talking to the TORKOAL at (3,4) once the SLUGMA is
@ healed (var 2). Plays once. The talk entry already did lock,
@ so this scene stays under lock / release. Beats: (1) the
@ TORKOAL notices - SE_PIN, "!" bubble, turns to face the
@ player; (2) it snorts steam and refuses to move; (3) wild
@ battle, TORKOAL Lv 28 - a loss whites out as normal and the
@ var stays 2, running away leaves the TORKOAL in place, so
@ the quest can always be retried; (4) on a win the TORKOAL
@ is removed and flagged beaten, the SLUGMA slides into the
@ spring - "!" over the SLUGMA, a beat, then it is removed and
@ flagged healed; (5) setvar 3, ready to hand in at the nurse.
LavaridgeTown_EventScript_Torkoal::
	lock
	faceplayer
	goto_if_eq VAR_LAVARIDGE_NURSE_QUEST, 2, LavaridgeTown_EventScript_TorkoalBattleScene
	msgbox LavaridgeTown_Text_TorkoalBlocking, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_EventScript_TorkoalBattleScene::
	playse SE_PIN
	applymovement LOCALID_LAVARIDGE_TORKOAL, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_LAVARIDGE_TORKOAL, Common_Movement_FacePlayer
	waitmovement 0
	msgbox LavaridgeTown_Text_TorkoalChallenge, MSGBOX_DEFAULT
	closemessage
	waitse
	playmoncry SPECIES_TORKOAL, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	setwildbattle SPECIES_TORKOAL, 28
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_WON, LavaridgeTown_EventScript_TorkoalNotBeaten
	removeobject LOCALID_LAVARIDGE_TORKOAL
	setflag FLAG_LAVARIDGE_TORKOAL_BEATEN
	@ The SLUGMA may sit outside the spawn rect when the player
	@ talks to the TORKOAL, so force-spawn it before its bubble.
	@ Its hide flag is still unset here (set below), so this is safe.
	addobject LOCALID_LAVARIDGE_SLUGMA
	playse SE_PIN
	applymovement LOCALID_LAVARIDGE_SLUGMA, Common_Movement_ExclamationMark
	waitmovement 0
	delay 30
	msgbox LavaridgeTown_Text_SlugmaSoaks, MSGBOX_DEFAULT
	removeobject LOCALID_LAVARIDGE_SLUGMA
	setflag FLAG_LAVARIDGE_SLUGMA_HEALED
	setvar VAR_LAVARIDGE_NURSE_QUEST, 3
	release
	end

LavaridgeTown_EventScript_TorkoalNotBeaten::
	release
	end

@ =====================================================================
@ QUEST 2 - THE VOLCANO TRAIL (open, no badge gate)
@ Giver: the ranger at the base of the volcano path,
@ LOCALID_LAVARIDGE_RANGER (4,17). A hiker is lost up the path;
@ follow the trail he left to find him - then fetch his pack,
@ which he dropped when a CAMERUPT charged him on the upper
@ trail. Two beats: track the hiker, then recover his pack.
@ The trail stays inside Lavaridge Town (no Mt. Chimney maps
@ touched): four footprint bg events run north through the open
@ ground to the lost hiker at LOCALID_LAVARIDGE_HIKER (14,9),
@ and the pack bg event sits at (18,8) with the CAMERUPT
@ (18,7) guarding it. Tracked by VAR_LAVARIDGE_TRAIL_QUEST
@ (0x412B, define requested from the coordinator): 0 = not
@ offered, 1 = active, 2 = first prints found, 3 = second
@ prints found, 4 = third prints found, 5 = dropped bottle
@ found (ready to find the hiker), 6 = hiker found (need his
@ pack), 7 = pack recovered (ready to hand in at the hiker),
@ 8 = done. Each footprint only advances when examined at its
@ own stage; at any other stage it shows a plain trail line.
@ The CAMERUPT is hidden by FLAG_LAVARIDGE_CAMERUPT_BEATEN
@ once beaten. Reward: 1 UNCOMMON TOKEN + 2 COMMON TOKEN, at
@ the hiker hand-in. The hiker's rescue scene carries a
@ gender-branched trace of the rival passing first.
@ =====================================================================
LavaridgeTown_EventScript_Ranger::
	lock
	faceplayer
	goto_if_eq VAR_LAVARIDGE_TRAIL_QUEST, 8, LavaridgeTown_EventScript_RangerDone
	goto_if_eq VAR_LAVARIDGE_TRAIL_QUEST, 1, LavaridgeTown_EventScript_RangerReminder
	goto_if_eq VAR_LAVARIDGE_TRAIL_QUEST, 2, LavaridgeTown_EventScript_RangerReminder
	goto_if_eq VAR_LAVARIDGE_TRAIL_QUEST, 3, LavaridgeTown_EventScript_RangerReminder
	goto_if_eq VAR_LAVARIDGE_TRAIL_QUEST, 4, LavaridgeTown_EventScript_RangerReminder
	goto_if_eq VAR_LAVARIDGE_TRAIL_QUEST, 5, LavaridgeTown_EventScript_RangerReminder
	msgbox LavaridgeTown_Text_RangerOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, LavaridgeTown_EventScript_RangerDecline
	setvar VAR_LAVARIDGE_TRAIL_QUEST, 1
	msgbox LavaridgeTown_Text_RangerAccepted, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_EventScript_RangerDecline::
	msgbox LavaridgeTown_Text_RangerDecline, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_EventScript_RangerReminder::
	msgbox LavaridgeTown_Text_RangerReminder, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_EventScript_RangerDone::
	msgbox LavaridgeTown_Text_RangerDone, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_EventScript_TrailFootprint1::
	goto_if_eq VAR_LAVARIDGE_TRAIL_QUEST, 1, LavaridgeTown_EventScript_TrailFootprint1Found
	goto_if_eq VAR_LAVARIDGE_TRAIL_QUEST, 8, LavaridgeTown_EventScript_TrailFootprintCold
	msgbox LavaridgeTown_Text_TrailPrints, MSGBOX_SIGN
	end

LavaridgeTown_EventScript_TrailFootprint1Found::
	msgbox LavaridgeTown_Text_TrailPrint1, MSGBOX_SIGN
	setvar VAR_LAVARIDGE_TRAIL_QUEST, 2
	end

LavaridgeTown_EventScript_TrailFootprint2::
	goto_if_eq VAR_LAVARIDGE_TRAIL_QUEST, 2, LavaridgeTown_EventScript_TrailFootprint2Found
	goto_if_eq VAR_LAVARIDGE_TRAIL_QUEST, 8, LavaridgeTown_EventScript_TrailFootprintCold
	msgbox LavaridgeTown_Text_TrailPrints, MSGBOX_SIGN
	end

LavaridgeTown_EventScript_TrailFootprint2Found::
	msgbox LavaridgeTown_Text_TrailPrint2, MSGBOX_SIGN
	setvar VAR_LAVARIDGE_TRAIL_QUEST, 3
	end

LavaridgeTown_EventScript_TrailFootprint3::
	goto_if_eq VAR_LAVARIDGE_TRAIL_QUEST, 3, LavaridgeTown_EventScript_TrailFootprint3Found
	goto_if_eq VAR_LAVARIDGE_TRAIL_QUEST, 8, LavaridgeTown_EventScript_TrailFootprintCold
	msgbox LavaridgeTown_Text_TrailPrints, MSGBOX_SIGN
	end

LavaridgeTown_EventScript_TrailFootprint3Found::
	msgbox LavaridgeTown_Text_TrailPrint3, MSGBOX_SIGN
	setvar VAR_LAVARIDGE_TRAIL_QUEST, 4
	end

LavaridgeTown_EventScript_TrailFootprint4::
	goto_if_eq VAR_LAVARIDGE_TRAIL_QUEST, 4, LavaridgeTown_EventScript_TrailFootprint4Found
	goto_if_eq VAR_LAVARIDGE_TRAIL_QUEST, 8, LavaridgeTown_EventScript_TrailFootprintCold
	msgbox LavaridgeTown_Text_TrailBottleCold, MSGBOX_SIGN
	end

LavaridgeTown_EventScript_TrailFootprint4Found::
	msgbox LavaridgeTown_Text_TrailPrint4, MSGBOX_SIGN
	setvar VAR_LAVARIDGE_TRAIL_QUEST, 5
	end

LavaridgeTown_EventScript_TrailFootprintCold::
	msgbox LavaridgeTown_Text_TrailCold, MSGBOX_SIGN
	end

LavaridgeTown_EventScript_Hiker::
	lock
	faceplayer
	goto_if_eq VAR_LAVARIDGE_TRAIL_QUEST, 8, LavaridgeTown_EventScript_HikerDone
	goto_if_eq VAR_LAVARIDGE_TRAIL_QUEST, 7, LavaridgeTown_EventScript_HikerHandIn
	goto_if_eq VAR_LAVARIDGE_TRAIL_QUEST, 6, LavaridgeTown_EventScript_HikerPackReminder
	goto_if_eq VAR_LAVARIDGE_TRAIL_QUEST, 5, LavaridgeTown_EventScript_HikerRescueScene
	goto_if_eq VAR_LAVARIDGE_TRAIL_QUEST, 0, LavaridgeTown_EventScript_HikerResting
	msgbox LavaridgeTown_Text_HikerFollowPrints, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_EventScript_HikerResting::
	msgbox LavaridgeTown_Text_HikerResting, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_EventScript_HikerPackReminder::
	msgbox LavaridgeTown_Text_HikerPackReminder, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_EventScript_HikerDone::
	msgbox LavaridgeTown_Text_HikerDone, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_EventScript_HikerHandIn::
	checkitemspace ITEM_UNCOMMON_TOKEN
	goto_if_eq VAR_RESULT, FALSE, LavaridgeTown_EventScript_HikerNoRoom
	checkitemspace ITEM_COMMON_TOKEN, 2
	goto_if_eq VAR_RESULT, FALSE, LavaridgeTown_EventScript_HikerNoRoom
	msgbox LavaridgeTown_Text_HikerHandIn, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_UNCOMMON_TOKEN
	giveitem ITEM_COMMON_TOKEN, 2
	setvar VAR_LAVARIDGE_TRAIL_QUEST, 8
	release
	end

@ CUTSCENE - "The Volcano Trail", beat 2: the hiker's pack.
@ Trigger: examining the pack bg event at (18,8) once the hiker
@ has been found (var 6). A CAMERUPT (18,7) is standing over
@ the pack. Plays once. Beats: (1) the CAMERUPT notices - SE_PIN,
@ "!" bubble, turns to face the player; (2) it snorts and
@ stamps - it charged the hiker for coming too close; (3) wild
@ battle, CAMERUPT Lv 30 - a loss whites out as normal and the
@ var stays 6, running away leaves the CAMERUPT in place, so
@ the quest can always be retried; (4) on a win the CAMERUPT
@ is removed and flagged beaten, the pack is recovered;
@ (5) setvar 7, ready to hand in at the hiker. lockall /
@ releaseall throughout (bg-event trigger, no prior lock).
LavaridgeTown_EventScript_HikerPack::
	goto_if_eq VAR_LAVARIDGE_TRAIL_QUEST, 6, LavaridgeTown_EventScript_HikerPackScene
	goto_if_eq VAR_LAVARIDGE_TRAIL_QUEST, 7, LavaridgeTown_EventScript_HikerPackGone
	goto_if_eq VAR_LAVARIDGE_TRAIL_QUEST, 8, LavaridgeTown_EventScript_HikerPackGone
	msgbox LavaridgeTown_Text_HikerPackCold, MSGBOX_SIGN
	end

LavaridgeTown_EventScript_HikerPackGone::
	msgbox LavaridgeTown_Text_HikerPackGone, MSGBOX_SIGN
	end

LavaridgeTown_EventScript_HikerPackScene::
	lockall
	addobject LOCALID_LAVARIDGE_CAMERUPT
	playse SE_PIN
	applymovement LOCALID_LAVARIDGE_CAMERUPT, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_LAVARIDGE_CAMERUPT, Common_Movement_FacePlayer
	waitmovement 0
	msgbox LavaridgeTown_Text_CameruptChallenge, MSGBOX_DEFAULT
	closemessage
	waitse
	playmoncry SPECIES_CAMERUPT, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	setwildbattle SPECIES_CAMERUPT, 30
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_WON, LavaridgeTown_EventScript_HikerPackNotBeaten
	removeobject LOCALID_LAVARIDGE_CAMERUPT
	setflag FLAG_LAVARIDGE_CAMERUPT_BEATEN
	msgbox LavaridgeTown_Text_HikerPackFound, MSGBOX_DEFAULT
	setvar VAR_LAVARIDGE_TRAIL_QUEST, 7
	releaseall
	end

LavaridgeTown_EventScript_HikerPackNotBeaten::
	releaseall
	end

LavaridgeTown_EventScript_Camerupt::
	lock
	faceplayer
	msgbox LavaridgeTown_Text_CameruptBlocking, MSGBOX_DEFAULT
	release
	end

@ CUTSCENE - "The Volcano Trail": finding the lost hiker.
@ Trigger: talking to the hiker at (14,9) once the trail has been
@ followed to the dropped bottle (var 5). Plays once. The talk
@ entry already did lock, so this scene stays under lock / release
@ (the fossil-quest pattern). Beats: (1) the hiker notices the
@ player - SE_PIN, "!" bubble, turns to face them; (2) he
@ explains he followed a SLUGMA's glow and got turned around;
@ (3) a trace of the rival, who passed this way first -
@ gender-branched; (4) he asks for his pack, dropped when a
@ CAMERUPT charged him up the trail - setvar 6, no reward yet.
LavaridgeTown_EventScript_HikerRescueScene::
	playse SE_PIN
	applymovement LOCALID_LAVARIDGE_HIKER, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_LAVARIDGE_HIKER, Common_Movement_FacePlayer
	waitmovement 0
	msgbox LavaridgeTown_Text_HikerFound, MSGBOX_DEFAULT
	checkplayergender
	goto_if_eq VAR_RESULT, MALE, LavaridgeTown_EventScript_HikerRescueMay
	goto LavaridgeTown_EventScript_HikerRescueBrendan

LavaridgeTown_EventScript_HikerRescueMay::
	msgbox LavaridgeTown_Text_HikerSawMay, MSGBOX_DEFAULT
	goto LavaridgeTown_EventScript_HikerRescueClose
	end

LavaridgeTown_EventScript_HikerRescueBrendan::
	msgbox LavaridgeTown_Text_HikerSawBrendan, MSGBOX_DEFAULT
	goto LavaridgeTown_EventScript_HikerRescueClose
	end

LavaridgeTown_EventScript_HikerRescueClose::
	msgbox LavaridgeTown_Text_HikerPackAsk, MSGBOX_DEFAULT
	setvar VAR_LAVARIDGE_TRAIL_QUEST, 6
	release
	end

LavaridgeTown_EventScript_HikerNoRoom::
	msgbox LavaridgeTown_Text_HikerNoRoom, MSGBOX_DEFAULT
	release
	end

@ =====================================================================
@ QUEST 3 - THE COAL BUYER [LOCKED, after Flannery]
@ Giver: the coal merchant, LOCALID_LAVARIDGE_COAL_MERCHANT
@ (17,7). He trades only in swaps: coal for flint, flint for a
@ charm, a charm for something better. Chain: merchant gives
@ ITEM_COAL -> flint trader (8,10) swaps it for ITEM_FLINT ->
@ charm trader (13,11) swaps it for ITEM_CHARM -> the quiet man
@ (11,16) pays 2 UNCOMMON TOKEN for it and tells the player to
@ leave the charm at the furnace drop (17,18) after dark. Second
@ beat: a night stakeout - the buyer himself comes to collect,
@ hooded, and the player watches him take it and leave. Tracked
@ by VAR_LAVARIDGE_COAL_QUEST (0x412C, define requested from
@ the coordinator): 0 = not offered / locked, 1 = holding coal,
@ 2 = holding flint, 3 = holding charm, 4 = paid (stakeout
@ pending), 5 = done. The giver's offer branches on
@ FLAG_BADGE04_GET (Flannery, set in the Gym 1F scripts) and
@ the quest-log row must not show as available before then.
@ Eclipse (SUBTLE): the last trader pays in tokens and says
@ "the buyer takes everything". He has never seen the buyer's
@ face - and neither has the player, even after watching him.
@ No battles. The three chain items are new key items
@ (ITEM_COAL, ITEM_FLINT, ITEM_CHARM - spec for the finisher).
@ Take-aways happen before the swap dialogue; the next item is
@ given after closemessage, then setvar. The buyer figure is
@ hidden by FLAG_LAVARIDGE_BUYER_FIGURE until the stakeout.
@ =====================================================================
LavaridgeTown_EventScript_CoalMerchant::
	lock
	faceplayer
	goto_if_eq VAR_LAVARIDGE_COAL_QUEST, 5, LavaridgeTown_EventScript_CoalMerchantDone
	goto_if_eq VAR_LAVARIDGE_COAL_QUEST, 4, LavaridgeTown_EventScript_CoalMerchantPaid
	goto_if_eq VAR_LAVARIDGE_COAL_QUEST, 1, LavaridgeTown_EventScript_CoalMerchantReminder
	goto_if_eq VAR_LAVARIDGE_COAL_QUEST, 2, LavaridgeTown_EventScript_CoalMerchantReminder
	goto_if_eq VAR_LAVARIDGE_COAL_QUEST, 3, LavaridgeTown_EventScript_CoalMerchantReminder
	goto_if_unset FLAG_BADGE04_GET, LavaridgeTown_EventScript_CoalMerchantNotYet
	msgbox LavaridgeTown_Text_CoalMerchantOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, LavaridgeTown_EventScript_CoalMerchantDecline
	checkitemspace ITEM_COAL
	goto_if_eq VAR_RESULT, FALSE, LavaridgeTown_EventScript_CoalMerchantNoRoom
	setvar VAR_LAVARIDGE_COAL_QUEST, 1
	msgbox LavaridgeTown_Text_CoalMerchantAccepted, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_COAL
	release
	end

LavaridgeTown_EventScript_CoalMerchantNotYet::
	msgbox LavaridgeTown_Text_CoalMerchantNotYet, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_EventScript_CoalMerchantDecline::
	msgbox LavaridgeTown_Text_CoalMerchantDecline, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_EventScript_CoalMerchantReminder::
	msgbox LavaridgeTown_Text_CoalMerchantReminder, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_EventScript_CoalMerchantPaid::
	msgbox LavaridgeTown_Text_CoalMerchantPaid, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_EventScript_CoalMerchantDone::
	msgbox LavaridgeTown_Text_CoalMerchantDone, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_EventScript_CoalMerchantNoRoom::
	msgbox LavaridgeTown_Text_CoalMerchantNoRoom, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_EventScript_FlintTrader::
	lock
	faceplayer
	goto_if_eq VAR_LAVARIDGE_COAL_QUEST, 1, LavaridgeTown_EventScript_FlintTraderCheckCoal
	goto_if_eq VAR_LAVARIDGE_COAL_QUEST, 2, LavaridgeTown_EventScript_FlintTraderDone
	goto_if_eq VAR_LAVARIDGE_COAL_QUEST, 3, LavaridgeTown_EventScript_FlintTraderDone
	goto_if_eq VAR_LAVARIDGE_COAL_QUEST, 4, LavaridgeTown_EventScript_FlintTraderDone
	msgbox LavaridgeTown_Text_FlintTraderDefault, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_EventScript_FlintTraderCheckCoal::
	checkitem ITEM_COAL
	goto_if_eq VAR_RESULT, TRUE, LavaridgeTown_EventScript_FlintTraderSwap
	msgbox LavaridgeTown_Text_FlintTraderNeedCoal, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_EventScript_FlintTraderSwap::
	checkitemspace ITEM_FLINT
	goto_if_eq VAR_RESULT, FALSE, LavaridgeTown_EventScript_FlintTraderNoRoom
	removeitem ITEM_COAL, 1
	msgbox LavaridgeTown_Text_FlintTraderSwap, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_FLINT
	setvar VAR_LAVARIDGE_COAL_QUEST, 2
	release
	end

LavaridgeTown_EventScript_FlintTraderDone::
	msgbox LavaridgeTown_Text_FlintTraderDone, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_EventScript_FlintTraderNoRoom::
	msgbox LavaridgeTown_Text_FlintTraderNoRoom, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_EventScript_CharmTrader::
	lock
	faceplayer
	goto_if_eq VAR_LAVARIDGE_COAL_QUEST, 2, LavaridgeTown_EventScript_CharmTraderCheckFlint
	goto_if_eq VAR_LAVARIDGE_COAL_QUEST, 3, LavaridgeTown_EventScript_CharmTraderDone
	goto_if_eq VAR_LAVARIDGE_COAL_QUEST, 4, LavaridgeTown_EventScript_CharmTraderDone
	msgbox LavaridgeTown_Text_CharmTraderDefault, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_EventScript_CharmTraderCheckFlint::
	checkitem ITEM_FLINT
	goto_if_eq VAR_RESULT, TRUE, LavaridgeTown_EventScript_CharmTraderSwap
	msgbox LavaridgeTown_Text_CharmTraderNeedFlint, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_EventScript_CharmTraderSwap::
	checkitemspace ITEM_CHARM
	goto_if_eq VAR_RESULT, FALSE, LavaridgeTown_EventScript_CharmTraderNoRoom
	removeitem ITEM_FLINT, 1
	msgbox LavaridgeTown_Text_CharmTraderSwap, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_CHARM
	setvar VAR_LAVARIDGE_COAL_QUEST, 3
	release
	end

LavaridgeTown_EventScript_CharmTraderDone::
	msgbox LavaridgeTown_Text_CharmTraderDone, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_EventScript_CharmTraderNoRoom::
	msgbox LavaridgeTown_Text_CharmTraderNoRoom, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_EventScript_TokenMan::
	lock
	faceplayer
	goto_if_eq VAR_LAVARIDGE_COAL_QUEST, 5, LavaridgeTown_EventScript_TokenManDone
	goto_if_eq VAR_LAVARIDGE_COAL_QUEST, 4, LavaridgeTown_EventScript_TokenManDropReminder
	goto_if_eq VAR_LAVARIDGE_COAL_QUEST, 3, LavaridgeTown_EventScript_TokenManCheckCharm
	msgbox LavaridgeTown_Text_TokenManDefault, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_EventScript_TokenManDropReminder::
	msgbox LavaridgeTown_Text_TokenManDropReminder, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_EventScript_TokenManCheckCharm::
	checkitem ITEM_CHARM
	goto_if_eq VAR_RESULT, TRUE, LavaridgeTown_EventScript_TokenManScene
	msgbox LavaridgeTown_Text_TokenManNeedCharm, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_EventScript_TokenManDone::
	msgbox LavaridgeTown_Text_TokenManDone, MSGBOX_DEFAULT
	release
	end

@ CUTSCENE - "The Coal Buyer", beat 1: the last trader pays.
@ Trigger: talking to the quiet man at (11,16) while holding the
@ charm (var 3). Plays once. The talk entry already did lock, so
@ this scene stays under lock / release (the fossil-quest
@ pattern). Beats: (1) he looks left, then right - checking no
@ one is listening; (2) the buyer line - "the buyer takes
@ everything"; (3) SE_PIN, "!" bubble, a beat; (4) "never seen
@ his face, never asked" - and the drop: leave the charm at the
@ furnace drop tonight, the buyer collects after dark. The
@ closing msgbox, closemessage, reward (2 UNCOMMON TOKEN),
@ setvar 4. The charm is NOT taken here - the player carries it
@ to the drop.
LavaridgeTown_EventScript_TokenManScene::
	checkitemspace ITEM_UNCOMMON_TOKEN, 2
	goto_if_eq VAR_RESULT, FALSE, LavaridgeTown_EventScript_TokenManNoRoom
	applymovement LOCALID_LAVARIDGE_TOKEN_MAN, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	applymovement LOCALID_LAVARIDGE_TOKEN_MAN, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	applymovement LOCALID_LAVARIDGE_TOKEN_MAN, Common_Movement_FacePlayer
	waitmovement 0
	msgbox LavaridgeTown_Text_TokenManBuyer, MSGBOX_DEFAULT
	closemessage
	playse SE_PIN
	applymovement LOCALID_LAVARIDGE_TOKEN_MAN, Common_Movement_ExclamationMark
	waitmovement 0
	delay 20
	msgbox LavaridgeTown_Text_TokenManDrop, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_UNCOMMON_TOKEN, 2
	setvar VAR_LAVARIDGE_COAL_QUEST, 4
	release
	end

LavaridgeTown_EventScript_TokenManNoRoom::
	msgbox LavaridgeTown_Text_TokenManNoRoom, MSGBOX_DEFAULT
	release
	end

@ CUTSCENE - "The Coal Buyer", beat 2: the night stakeout.
@ Trigger: examining the furnace drop bg event at (17,18) while
@ the quest is at var 4 (paid, charm in hand) and the RTC says
@ night (TIME_NIGHT = 3). Plays once. Beats: (1) the player
@ leaves the charm at the drop; (2) a wait - delay 60; (3) a
@ hooded figure appears at (16,18), walks to the drop, looks
@ left and right; (4) he takes the charm without a word and
@ walks away - the player watches the buyer succeed and can do
@ nothing about it; (5) the figure is removed and flagged, the
@ charm is gone, setvar 5 (done). lockall / releaseall
@ throughout (bg-event trigger, no prior lock).
LavaridgeTown_EventScript_CharmDrop::
	goto_if_eq VAR_LAVARIDGE_COAL_QUEST, 4, LavaridgeTown_EventScript_CharmDropCheckNight
	goto_if_eq VAR_LAVARIDGE_COAL_QUEST, 5, LavaridgeTown_EventScript_CharmDropDone
	msgbox LavaridgeTown_Text_CharmDropCold, MSGBOX_SIGN
	end

LavaridgeTown_EventScript_CharmDropDone::
	msgbox LavaridgeTown_Text_CharmDropDone, MSGBOX_SIGN
	end

LavaridgeTown_EventScript_CharmDropCheckNight::
	gettimeofday
	goto_if_eq VAR_0x8000, 3, LavaridgeTown_EventScript_CharmDropScene
	msgbox LavaridgeTown_Text_CharmDropNotNight, MSGBOX_SIGN
	end

LavaridgeTown_EventScript_CharmDropScene::
	lockall
	removeitem ITEM_CHARM, 1
	msgbox LavaridgeTown_Text_CharmDropLeave, MSGBOX_DEFAULT
	closemessage
	delay 60
	playse SE_PIN
	addobject LOCALID_LAVARIDGE_BUYER_FIGURE
	applymovement LOCALID_LAVARIDGE_BUYER_FIGURE, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_LAVARIDGE_BUYER_FIGURE, Common_Movement_WalkRight
	waitmovement 0
	applymovement LOCALID_LAVARIDGE_BUYER_FIGURE, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	applymovement LOCALID_LAVARIDGE_BUYER_FIGURE, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	delay 30
	msgbox LavaridgeTown_Text_BuyerFigureTakes, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_LAVARIDGE_BUYER_FIGURE, Common_Movement_WalkLeft
	waitmovement 0
	removeobject LOCALID_LAVARIDGE_BUYER_FIGURE
	setflag FLAG_LAVARIDGE_BUYER_FIGURE
	setvar VAR_LAVARIDGE_COAL_QUEST, 5
	releaseall
	end

LavaridgeTown_EventScript_BuyerFigure::
	lock
	faceplayer
	msgbox LavaridgeTown_Text_BuyerFigureGone, MSGBOX_DEFAULT
	release
	end

@ =====================================================================
@ QUEST 4 - THE OLD FURNACE [LOCKED, after Flannery]
@ Giver: the furnace keeper, LOCALID_LAVARIDGE_FURNACE_KEEPER
@ (16,17). Something is being kept warm in the old furnace room
@ (the furnace crate bg event at (17,17), inside Lavaridge Town
@ itself - no new sub-map and no Mt. Chimney maps touched).
@ Mechanic: night task - the crate only opens at night on the
@ real-time clock, via the gettimeofday macro (VAR_0x8000 =
@ TIME_MORNING 0 / TIME_DAY 1 / TIME_EVENING 2 / TIME_NIGHT 3;
@ night is 20:00-06:00 under the GEN_LATEST config). Two beats:
@ first night, find the warm crate of eggs; second night, a
@ HOUNDOOM (16,16) is guarding the new crate - battle it
@ (wild battle, Lv 30) and read the shipping label, which names
@ SLATEPORT. Tracked by VAR_LAVARIDGE_FURNACE_QUEST (0x412D,
@ define requested from the coordinator): 0 = not offered /
@ locked, 1 = active, 2 = crate seen, 3 = reported (guard
@ coming), 4 = label found (ready to report), 5 = done. The
@ giver's offer branches on FLAG_BADGE04_GET (Flannery) and the
@ quest-log row must not show as available before then. Eclipse
@ (SUBTLE): a crate of eggs sits by the furnace, kept warm,
@ labelled for a buyer. The keeper says he was told not to ask.
@ The HOUNDOOM is hidden by FLAG_LAVARIDGE_HOUNDOOM_BEATEN once
@ beaten. Reward: 2 UNCOMMON TOKEN + 1 FIRE SHARD, at the
@ keeper hand-in. No trainer battles.
@ =====================================================================
LavaridgeTown_EventScript_FurnaceKeeper::
	lock
	faceplayer
	goto_if_eq VAR_LAVARIDGE_FURNACE_QUEST, 5, LavaridgeTown_EventScript_FurnaceKeeperDone
	goto_if_eq VAR_LAVARIDGE_FURNACE_QUEST, 4, LavaridgeTown_EventScript_FurnaceKeeperHandIn
	goto_if_eq VAR_LAVARIDGE_FURNACE_QUEST, 3, LavaridgeTown_EventScript_FurnaceKeeperReminder
	goto_if_eq VAR_LAVARIDGE_FURNACE_QUEST, 2, LavaridgeTown_EventScript_FurnaceKeeperReport
	goto_if_eq VAR_LAVARIDGE_FURNACE_QUEST, 1, LavaridgeTown_EventScript_FurnaceKeeperReminder
	goto_if_unset FLAG_BADGE04_GET, LavaridgeTown_EventScript_FurnaceKeeperNotYet
	msgbox LavaridgeTown_Text_FurnaceKeeperOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, LavaridgeTown_EventScript_FurnaceKeeperDecline
	setvar VAR_LAVARIDGE_FURNACE_QUEST, 1
	msgbox LavaridgeTown_Text_FurnaceKeeperAccepted, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_EventScript_FurnaceKeeperNotYet::
	msgbox LavaridgeTown_Text_FurnaceKeeperNotYet, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_EventScript_FurnaceKeeperDecline::
	msgbox LavaridgeTown_Text_FurnaceKeeperDecline, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_EventScript_FurnaceKeeperReminder::
	msgbox LavaridgeTown_Text_FurnaceKeeperReminder, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_EventScript_FurnaceKeeperDone::
	msgbox LavaridgeTown_Text_FurnaceKeeperDone, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_EventScript_FurnaceKeeperReport::
	msgbox LavaridgeTown_Text_FurnaceKeeperReport, MSGBOX_DEFAULT
	setvar VAR_LAVARIDGE_FURNACE_QUEST, 3
	release
	end

LavaridgeTown_EventScript_FurnaceKeeperHandIn::
	checkitemspace ITEM_UNCOMMON_TOKEN, 2
	goto_if_eq VAR_RESULT, FALSE, LavaridgeTown_EventScript_FurnaceKeeperNoRoom
	checkitemspace ITEM_FIRE_SHARD, 1
	goto_if_eq VAR_RESULT, FALSE, LavaridgeTown_EventScript_FurnaceKeeperNoRoom
	msgbox LavaridgeTown_Text_FurnaceKeeperHandIn, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_UNCOMMON_TOKEN, 2
	giveitem ITEM_FIRE_SHARD, 1
	setvar VAR_LAVARIDGE_FURNACE_QUEST, 5
	release
	end

LavaridgeTown_EventScript_FurnaceKeeperNoRoom::
	msgbox LavaridgeTown_Text_FurnaceKeeperNoRoom, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_EventScript_FurnaceCrate::
	goto_if_eq VAR_LAVARIDGE_FURNACE_QUEST, 1, LavaridgeTown_EventScript_FurnaceCrateCheckNight
	goto_if_eq VAR_LAVARIDGE_FURNACE_QUEST, 3, LavaridgeTown_EventScript_FurnaceCrateCheckNight
	goto_if_eq VAR_LAVARIDGE_FURNACE_QUEST, 2, LavaridgeTown_EventScript_FurnaceCrateFound
	goto_if_eq VAR_LAVARIDGE_FURNACE_QUEST, 4, LavaridgeTown_EventScript_FurnaceCrateFound
	goto_if_eq VAR_LAVARIDGE_FURNACE_QUEST, 5, LavaridgeTown_EventScript_FurnaceCrateFound
	msgbox LavaridgeTown_Text_FurnaceCrateCold, MSGBOX_SIGN
	end

LavaridgeTown_EventScript_FurnaceCrateFound::
	msgbox LavaridgeTown_Text_FurnaceCrateFound, MSGBOX_SIGN
	end

LavaridgeTown_EventScript_FurnaceCrateCheckNight::
	gettimeofday
	goto_if_eq VAR_0x8000, 3, LavaridgeTown_EventScript_FurnaceCrateNight
	msgbox LavaridgeTown_Text_FurnaceCrateNotNight, MSGBOX_SIGN
	end

LavaridgeTown_EventScript_FurnaceCrateNight::
	goto_if_eq VAR_LAVARIDGE_FURNACE_QUEST, 3, LavaridgeTown_EventScript_FurnaceHoundoomScene
	goto LavaridgeTown_EventScript_FurnaceCrateScene
	end

@ CUTSCENE - "The Old Furnace", beat 2: the guard HOUNDOOM.
@ Trigger: examining the furnace crate bg event at (17,17) while
@ the quest is at var 3 (reported, guard coming) and the RTC says
@ night (TIME_NIGHT = 3). Plays once. Beats: (1) the HOUNDOOM
@ notices - SE_PIN, "!" bubble, turns to face the player;
@ (2) it is curled around the new crate, growling; (3) wild
@ battle, HOUNDOOM Lv 30 - a loss whites out as normal and the
@ var stays 3, running away leaves the HOUNDOOM in place, so
@ the quest can always be retried; (4) on a win the HOUNDOOM is
@ removed and flagged beaten, and the player reads the shipping
@ label - bound for a buyer, via SLATEPORT; (5) setvar 4, ready
@ to report to the keeper. lockall / releaseall throughout
@ (bg-event trigger, no prior lock).
LavaridgeTown_EventScript_FurnaceHoundoomScene::
	lockall
	addobject LOCALID_LAVARIDGE_HOUNDOOM
	playse SE_PIN
	applymovement LOCALID_LAVARIDGE_HOUNDOOM, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_LAVARIDGE_HOUNDOOM, Common_Movement_FacePlayer
	waitmovement 0
	msgbox LavaridgeTown_Text_HoundoomChallenge, MSGBOX_DEFAULT
	closemessage
	waitse
	playmoncry SPECIES_HOUNDOOM, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	setwildbattle SPECIES_HOUNDOOM, 30
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_ne VAR_RESULT, B_OUTCOME_WON, LavaridgeTown_EventScript_FurnaceHoundoomNotBeaten
	removeobject LOCALID_LAVARIDGE_HOUNDOOM
	setflag FLAG_LAVARIDGE_HOUNDOOM_BEATEN
	msgbox LavaridgeTown_Text_FurnaceLabel, MSGBOX_DEFAULT
	setvar VAR_LAVARIDGE_FURNACE_QUEST, 4
	releaseall
	end

LavaridgeTown_EventScript_FurnaceHoundoomNotBeaten::
	releaseall
	end

LavaridgeTown_EventScript_Houndoom::
	lock
	faceplayer
	msgbox LavaridgeTown_Text_HoundoomBlocking, MSGBOX_DEFAULT
	release
	end

@ CUTSCENE - "The Old Furnace": the warm crate.
@ Trigger: examining the furnace crate bg event at (17,17) while
@ the quest is active (var 1) and the RTC says night (TIME_NIGHT
@ = 3). Plays once. Beats: (1) a beat, then the lid creaks
@ (SE_DOOR); (2) the crate - warm to the touch; (3) the eggs,
@ every one labelled for a buyer; (4) the state is set to 2 right
@ here, so the quest can never strand on the scene finishing;
@ (5) the keeper notices - SE_PIN, "!" bubble, turns to face
@ the player - and says only "say nothing yet"; (6) he turns
@ back to the furnace. lockall / releaseall throughout (bg-event
@ trigger, no prior lock).
LavaridgeTown_EventScript_FurnaceCrateScene::
	lockall
	delay 30
	playse SE_DOOR
	msgbox LavaridgeTown_Text_FurnaceCrateOpen1, MSGBOX_DEFAULT
	msgbox LavaridgeTown_Text_FurnaceCrateOpen2, MSGBOX_DEFAULT
	setvar VAR_LAVARIDGE_FURNACE_QUEST, 2
	closemessage
	playse SE_PIN
	applymovement LOCALID_LAVARIDGE_FURNACE_KEEPER, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_LAVARIDGE_FURNACE_KEEPER, Common_Movement_FacePlayer
	waitmovement 0
	msgbox LavaridgeTown_Text_FurnaceKeeperSceneReact, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_LAVARIDGE_FURNACE_KEEPER, Common_Movement_FaceOriginalDirection
	waitmovement 0
	releaseall
	end

@ =====================================================================
@ LAVARIDGE STORY QUEST TEXTS
@ All new text follows the house rules: max 2 lines per page (\p
@ after every 2 lines, never 3 lines before a \p), lines at most
@ 34 chars, no em dashes inside .string blocks.
@ =====================================================================

LavaridgeTown_Text_NurseOffer:
	.string "That SLUGMA by the spring\n"
	.string "got caught in a steam vent.\p"
	.string "Its burns need a BURN HEAL,\n"
	.string "and a steady hand.\p"
	.string "Will you lend it a hand?\n"
	.string "I can pay in tokens.$"

LavaridgeTown_Text_NurseAccepted:
	.string "Good. Be gentle with it.\n"
	.string "The burns are on its shell.$"

LavaridgeTown_Text_NurseDecline:
	.string "Ah... then it waits.\n"
	.string "The spring is patient.$"

LavaridgeTown_Text_NurseReminder:
	.string "The SLUGMA is still hurting.\n"
	.string "A BURN HEAL, if you have one.$"

LavaridgeTown_Text_NurseSoakReminder:
	.string "The SLUGMA is healed, but cold.\n"
	.string "The TORKOAL blocks the spring.$"

LavaridgeTown_Text_NurseDone:
	.string "The spring is calm again.\n"
	.string "Thank you, child.$"

LavaridgeTown_Text_NurseHandIn:
	.string "In the spring at last!\n"
	.string "Look at it steam, happy.\p"
	.string "Take these tokens, and a\n"
	.string "FIRE SHARD for the trouble.$"

LavaridgeTown_Text_NurseNoRoom:
	.string "Your BAG is too full for\n"
	.string "the tokens. Make some room.$"

LavaridgeTown_Text_NurseGossipMay:
	.string "Odd thing. A girl came by once,\n"
	.string "soaking her feet, asking after\p"
	.string "rare eggs. MAY, she said.$"

LavaridgeTown_Text_NurseGossipBrendan:
	.string "Odd thing. A boy came by once,\n"
	.string "soaking his feet, asking after\p"
	.string "rare eggs. BRENDAN, he said.$"

LavaridgeTown_Text_SlugmaHurt:
	.string "A SLUGMA is curled up by the\n"
	.string "spring, its shell scorched black.$"

LavaridgeTown_Text_SlugmaBetter:
	.string "The SLUGMA looks better already.\n"
	.string "It eyes the spring, longing.$"

LavaridgeTown_Text_SlugmaNeedsHeal:
	.string "The SLUGMA shivers.\n"
	.string "It needs a BURN HEAL.$"

LavaridgeTown_Text_NurseHeal1:
	.string "Steady... there.\n"
	.string "Hold still, little one.$"

LavaridgeTown_Text_SlugmaHealed:
	.string "The SLUGMA's burns fade.\n"
	.string "It lifts its head, steaming.$"

LavaridgeTown_Text_NurseHealNext:
	.string "Better. But it is cold now.\n"
	.string "It needs the hot spring.\p"
	.string "A TORKOAL has claimed the hot\n"
	.string "spot, and it won't budge.$"

LavaridgeTown_Text_TorkoalBlocking:
	.string "A grumpy TORKOAL is soaking in\n"
	.string "the hottest part of the spring.\p"
	.string "It won't budge.$"

LavaridgeTown_Text_TorkoalChallenge:
	.string "The TORKOAL snorts steam.\n"
	.string "It isn't moving. Not for you.$"

LavaridgeTown_Text_SlugmaSoaks:
	.string "The SLUGMA slides into the\n"
	.string "hot spring and sighs.$"

LavaridgeTown_Text_RangerOffer:
	.string "A hiker went up the volcano\n"
	.string "path and never came back.\p"
	.string "His boot prints are still in\n"
	.string "the dust. Follow them.\p"
	.string "Find him, and I'll pay you.\n"
	.string "Will you take the trail?$"

LavaridgeTown_Text_RangerAccepted:
	.string "Good. Start at the prints\n"
	.string "by my feet. Head north.$"

LavaridgeTown_Text_RangerDecline:
	.string "Then the mountain keeps him.\n"
	.string "For now.$"

LavaridgeTown_Text_RangerReminder:
	.string "His prints head north.\n"
	.string "Follow them, tile by tile.$"

LavaridgeTown_Text_RangerDone:
	.string "You found him! I owe you.\n"
	.string "The mountain gives back.$"

LavaridgeTown_Text_TrailPrints:
	.string "Boot prints in the dust,\n"
	.string "heading north.$"

LavaridgeTown_Text_TrailPrint1:
	.string "Fresh boot prints, heading\n"
	.string "north. And a torn map scrap.$"

LavaridgeTown_Text_TrailPrint2:
	.string "The prints turn east here.\n"
	.string "He was hurrying.$"

LavaridgeTown_Text_TrailPrint3:
	.string "The prints are close together.\n"
	.string "He stopped here. Rested.$"

LavaridgeTown_Text_TrailPrint4:
	.string "A water bottle, still warm.\n"
	.string "He can't be far.$"

LavaridgeTown_Text_TrailBottleCold:
	.string "A scuffed patch of dust.\n"
	.string "Nothing left behind.$"

LavaridgeTown_Text_TrailCold:
	.string "The trail is cold now.\n"
	.string "The hiker is safe.$"

LavaridgeTown_Text_HikerFollowPrints:
	.string "Did you follow the prints?\n"
	.string "Keep to the trail. It knows.$"

LavaridgeTown_Text_HikerResting:
	.string "Huh? Oh... I'm fine.\n"
	.string "Just resting my feet.$"

LavaridgeTown_Text_HikerPackReminder:
	.string "My pack is up the trail.\n"
	.string "The CAMERUPT has it.$"

LavaridgeTown_Text_HikerDone:
	.string "I'm heading down now.\n"
	.string "Tell the ranger I'm fine.$"

LavaridgeTown_Text_HikerHandIn:
	.string "My pack! Map, bandages, all of it.\n"
	.string "You're a lifesaver, truly.\p"
	.string "Here. For the trouble, and\n"
	.string "for the trail.$"

LavaridgeTown_Text_HikerNoRoom:
	.string "Your BAG is too full for\n"
	.string "the tokens. Make some room.$"

LavaridgeTown_Text_HikerFound:
	.string "Oh! A person! Thank goodness.\n"
	.string "I followed a SLUGMA's glow.$"

LavaridgeTown_Text_HikerSawMay:
	.string "A girl passed this way first.\n"
	.string "Fast bike. Asked about eggs.$"

LavaridgeTown_Text_HikerSawBrendan:
	.string "A boy passed this way first.\n"
	.string "Fast bike. Asked about eggs.$"

LavaridgeTown_Text_HikerPackAsk:
	.string "My pack is up the trail. I dropped\n"
	.string "it when a CAMERUPT charged me.\p"
	.string "Could you fetch it? The map's\n"
	.string "in there. And my bandages.$"

LavaridgeTown_Text_HikerPackCold:
	.string "A dusty patch of ground.\n"
	.string "Nothing to find here.$"

LavaridgeTown_Text_HikerPackGone:
	.string "An empty patch of dust where\n"
	.string "the pack was.$"

LavaridgeTown_Text_CameruptChallenge:
	.string "The CAMERUPT snorts and stamps.\n"
	.string "It charged the hiker once.$"

LavaridgeTown_Text_HikerPackFound:
	.string "The pack! Map and bandages,\n"
	.string "all of it, safe and sound.$"

LavaridgeTown_Text_CameruptBlocking:
	.string "A CAMERUPT dozes by the pack.\n"
	.string "Best not to reach past it.$"

LavaridgeTown_Text_CoalMerchantOffer:
	.string "Coal for flint. Flint for\n"
	.string "a charm. A charm for better.\p"
	.string "I only trade in swaps.\n"
	.string "No coins. No exceptions.\p"
	.string "Take this coal. Swap it on.\n"
	.string "Will you run the chain?$"

LavaridgeTown_Text_CoalMerchantNotYet:
	.string "Swaps are for folks the town\n"
	.string "trusts. Beat FLANNERY first.$"

LavaridgeTown_Text_CoalMerchantAccepted:
	.string "Good. The flint woman is\n"
	.string "by the path. Start there.$"

LavaridgeTown_Text_CoalMerchantDecline:
	.string "Then the coal stays put.\n"
	.string "Shame.$"

LavaridgeTown_Text_CoalMerchantReminder:
	.string "Coal, flint, charm. In order.\n"
	.string "Don't break the chain.$"

LavaridgeTown_Text_CoalMerchantPaid:
	.string "The chain held. The buyer\n"
	.string "collects tonight. At the drop.$"

LavaridgeTown_Text_CoalMerchantDone:
	.string "The chain held. You're good\n"
	.string "at this. Come back any time.$"

LavaridgeTown_Text_CoalMerchantNoRoom:
	.string "Your BAG is too full for\n"
	.string "the coal. Make some room.$"

LavaridgeTown_Text_FlintTraderDefault:
	.string "I swap flint for coal.\n"
	.string "That's the whole trade.$"

LavaridgeTown_Text_FlintTraderNeedCoal:
	.string "You need the coal first.\n"
	.string "The merchant has it.$"

LavaridgeTown_Text_FlintTraderSwap:
	.string "Coal! Good, I need the heat.\n"
	.string "Here. Flint, for your coal.$"

LavaridgeTown_Text_FlintTraderDone:
	.string "Flint for coal. That's my trade.\n"
	.string "Nothing else.$"

LavaridgeTown_Text_FlintTraderNoRoom:
	.string "Your BAG is too full for\n"
	.string "the flint. Make some room.$"

LavaridgeTown_Text_CharmTraderDefault:
	.string "I carve charms. Flint is\n"
	.string "what I carve them with.$"

LavaridgeTown_Text_CharmTraderNeedFlint:
	.string "Bring me flint, and I'll\n"
	.string "carve you a charm.$"

LavaridgeTown_Text_CharmTraderSwap:
	.string "Sharp flint! Just what I need.\n"
	.string "Take this charm. Lucky, see?$"

LavaridgeTown_Text_CharmTraderDone:
	.string "The charm suits you.\n"
	.string "Keep it close.$"

LavaridgeTown_Text_CharmTraderNoRoom:
	.string "Your BAG is too full for\n"
	.string "the charm. Make some room.$"

LavaridgeTown_Text_TokenManDefault:
	.string "I buy. I don't sell.\n"
	.string "Bring me something rare.$"

LavaridgeTown_Text_TokenManNeedCharm:
	.string "The charm. Bring it here.\n"
	.string "I'll pay in tokens.$"

LavaridgeTown_Text_TokenManDone:
	.string "The buyer takes everything.\n"
	.string "That's all I know.$"

LavaridgeTown_Text_TokenManDropReminder:
	.string "Leave the charm at the furnace\n"
	.string "drop tonight. After dark.$"

LavaridgeTown_Text_TokenManBuyer:
	.string "The buyer takes everything.\n"
	.string "Eggs. Charms. All of it.$"

LavaridgeTown_Text_TokenManDrop:
	.string "Never seen his face.\n"
	.string "Never asked. I don't ask.\p"
	.string "Leave the charm at the furnace\n"
	.string "drop tonight. After dark.$"

LavaridgeTown_Text_TokenManNoRoom:
	.string "Your BAG is too full for\n"
	.string "the tokens. Make some room.$"

LavaridgeTown_Text_CharmDropCold:
	.string "A hollow in the rock,\n"
	.string "out of sight. Nothing here.$"

LavaridgeTown_Text_CharmDropDone:
	.string "The drop is empty.\n"
	.string "The charm is gone.$"

LavaridgeTown_Text_CharmDropNotNight:
	.string "The drop is empty. The buyer\n"
	.string "only comes at night.$"

LavaridgeTown_Text_CharmDropLeave:
	.string "You set the charm down in\n"
	.string "the hollow and step back.$"

LavaridgeTown_Text_BuyerFigureTakes:
	.string "A hooded figure takes the charm\n"
	.string "without a word, and is gone.$"

LavaridgeTown_Text_BuyerFigureGone:
	.string "The figure is gone.$"

LavaridgeTown_Text_FurnaceKeeperOffer:
	.string "Something is being kept warm\n"
	.string "in the old furnace room.\p"
	.string "It only shows at night.\n"
	.string "After dark. Go and look.\p"
	.string "Tell me what you find.\n"
	.string "Will you check it tonight?$"

LavaridgeTown_Text_FurnaceKeeperNotYet:
	.string "The furnace room is shut\n"
	.string "till FLANNERY's badge is won.$"

LavaridgeTown_Text_FurnaceKeeperAccepted:
	.string "Good. After eight, mind.\n"
	.string "The furnace keeps its heat.$"

LavaridgeTown_Text_FurnaceKeeperDecline:
	.string "Then it stays warm and\n"
	.string "unexplained. Suit yourself.$"

LavaridgeTown_Text_FurnaceKeeperReminder:
	.string "Night. The furnace room.\n"
	.string "Go when it's dark.$"

LavaridgeTown_Text_FurnaceKeeperDone:
	.string "Warm eggs, bound for a buyer...\n"
	.string "I'll keep the fire lit.$"

LavaridgeTown_Text_FurnaceKeeperReport:
	.string "Eggs? In my furnace? Then\n"
	.string "they come for them at night.\p"
	.string "Something guards them now.\n"
	.string "Go and look. Carefully.$"

LavaridgeTown_Text_FurnaceKeeperHandIn:
	.string "Via SLATEPORT, the label said.\n"
	.string "They ship the eggs out by sea.\p"
	.string "Take these tokens. And keep\n"
	.string "this between us.$"

LavaridgeTown_Text_FurnaceKeeperNoRoom:
	.string "Your BAG is too full for\n"
	.string "the tokens. Make some room.$"

LavaridgeTown_Text_FurnaceCrateCold:
	.string "An old furnace, cold and quiet.\n"
	.string "The keeper tends it still.$"

LavaridgeTown_Text_FurnaceCrateFound:
	.string "The crate is still here.\n"
	.string "Still warm.$"

LavaridgeTown_Text_FurnaceCrateNotNight:
	.string "The furnace is banked low.\n"
	.string "Come back when it's dark.$"

LavaridgeTown_Text_FurnaceCrateOpen1:
	.string "Inside the furnace, a crate.\n"
	.string "It is warm to the touch.$"

LavaridgeTown_Text_FurnaceCrateOpen2:
	.string "Eggs. A whole crate of them.\n"
	.string "Each one labelled for a buyer.$"

LavaridgeTown_Text_FurnaceKeeperSceneReact:
	.string "Say nothing yet.\n"
	.string "I was told not to ask.$"

LavaridgeTown_Text_HoundoomChallenge:
	.string "A HOUNDOOM is curled around\n"
	.string "the crate, growling.$"

LavaridgeTown_Text_HoundoomBlocking:
	.string "A HOUNDOOM growls low.\n"
	.string "It guards the crate.$"

LavaridgeTown_Text_FurnaceLabel:
	.string "The label reads: bound for\n"
	.string "a buyer. Via SLATEPORT.$"
