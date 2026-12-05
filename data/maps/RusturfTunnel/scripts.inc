RusturfTunnel_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, RusturfTunnel_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, RusturfTunnel_OnFrame
	.byte 0

RusturfTunnel_OnFrame:
	map_script_2 VAR_RUSTURF_TUNNEL_STATE, 4, RusturfTunnel_EventScript_ClearTunnelScene
	map_script_2 VAR_RUSTURF_TUNNEL_STATE, 5, RusturfTunnel_EventScript_ClearTunnelScene
	map_script_2 VAR_TEMP_3, 0, RusturfTunnel_EventScript_TunnelQuestMarker
	.2byte 0

RusturfTunnel_OnTransition:
	setvar VAR_TEMP_3, 0
	setvar VAR_TEMP_4, 0
	call_if_eq VAR_RUSTURF_TUNNEL_STATE, 2, RusturfTunnel_EventScript_SetAquaGruntAndPeekoPos
	end

RusturfTunnel_EventScript_SetAquaGruntAndPeekoPos::
	setobjectxyperm LOCALID_RUSTURF_TUNNEL_PEEKO, 13, 4
	setobjectxyperm LOCALID_RUSTURF_TUNNEL_GRUNT, 13, 5
	return

RusturfTunnel_EventScript_Wanda::
	lock
	faceplayer
	msgbox RusturfTunnel_Text_BoyfriendOnOtherSideOfRock, MSGBOX_DEFAULT
	closemessage
	applymovement VAR_LAST_TALKED, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

RusturfTunnel_EventScript_WandasBoyfriend::
	lock
	faceplayer
	goto_if_set FLAG_TEMP_1, RusturfTunnel_EventScript_AlreadySpokenTo
	setflag FLAG_TEMP_1
	msgbox RusturfTunnel_Text_WhyCantTheyKeepDigging, MSGBOX_DEFAULT
	closemessage
	applymovement VAR_LAST_TALKED, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

RusturfTunnel_EventScript_AlreadySpokenTo::
	msgbox RusturfTunnel_Text_ToGetToVerdanturf, MSGBOX_DEFAULT
	closemessage
	applymovement VAR_LAST_TALKED, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

RusturfTunnel_EventScript_ClearTunnelScene::
	lockall
	call_if_eq VAR_TEMP_1, 1, RusturfTunnel_EventScript_FaceWandasBoyfriend1
	call_if_eq VAR_TEMP_1, 2, RusturfTunnel_EventScript_FaceWandasBoyfriend2
	call_if_eq VAR_TEMP_1, 3, RusturfTunnel_EventScript_FaceWandasBoyfriend3
	call RusturfTunnel_EventScript_WandasBoyfriendNotice
	msgbox RusturfTunnel_Text_YouShatteredBoulderTakeHM, MSGBOX_DEFAULT
	call_if_between VAR_TEMP_1, 2, 3, RusturfTunnel_EventScript_WandasBoyfriendApproachPlayer
	giveitem ITEM_HM_STRENGTH
	setflag FLAG_RECEIVED_HM_STRENGTH
	msgbox RusturfTunnel_Text_ExplainStrength, MSGBOX_DEFAULT
	closemessage
	call_if_eq VAR_TEMP_1, 1, RusturfTunnel_EventScript_BoyfriendApproachWanda1
	call_if_eq VAR_TEMP_1, 2, RusturfTunnel_EventScript_BoyfriendApproachWanda2
	call_if_eq VAR_TEMP_1, 3, RusturfTunnel_EventScript_BoyfriendApproachWanda3
	msgbox RusturfTunnel_Text_WandaReunion, MSGBOX_DEFAULT
	closemessage
	call_if_eq VAR_TEMP_1, 1, RusturfTunnel_EventScript_WandaAndBoyfriendExit1
	call_if_between VAR_TEMP_1, 2, 3, RusturfTunnel_EventScript_WandaAndBoyfriendExit
	call RusturfTunnel_EventScript_SetRusturfTunnelOpen
	releaseall
	end

RusturfTunnel_EventScript_BoyfriendApproachWanda1::
	applymovement LOCALID_PLAYER, RusturfTunnel_Movement_PlayerWatchBoyfriend1
	applymovement LOCALID_RUSTURF_TUNNEL_WANDAS_BF, RusturfTunnel_Movement_BoyfriendApproachWanda1
	waitmovement 0
	return

RusturfTunnel_EventScript_BoyfriendApproachWanda2::
	applymovement LOCALID_PLAYER, RusturfTunnel_Movement_PlayerWatchBoyfriend
	applymovement LOCALID_RUSTURF_TUNNEL_WANDAS_BF, RusturfTunnel_Movement_BoyfriendApproachWanda
	waitmovement 0
	applymovement LOCALID_RUSTURF_TUNNEL_WANDA, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	return

RusturfTunnel_EventScript_BoyfriendApproachWanda3::
	applymovement LOCALID_PLAYER, RusturfTunnel_Movement_PlayerWatchBoyfriend
	applymovement LOCALID_RUSTURF_TUNNEL_WANDAS_BF, RusturfTunnel_Movement_BoyfriendApproachWanda
	waitmovement 0
	applymovement LOCALID_RUSTURF_TUNNEL_WANDA, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	return

RusturfTunnel_EventScript_FaceWandasBoyfriend1::
	applymovement LOCALID_RUSTURF_TUNNEL_WANDAS_BF, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	return

RusturfTunnel_EventScript_FaceWandasBoyfriend2::
	applymovement LOCALID_RUSTURF_TUNNEL_WANDAS_BF, RusturfTunnel_Movement_BoyfriendFaceRight
	waitmovement 0
	return

RusturfTunnel_EventScript_FaceWandasBoyfriend3::
	return

RusturfTunnel_EventScript_WandasBoyfriendApproachPlayer::
	closemessage
	applymovement LOCALID_RUSTURF_TUNNEL_WANDAS_BF, RusturfTunnel_Movement_WandasBoyfriendApproachPlayer
	waitmovement 0
	return

RusturfTunnel_EventScript_WandaAndBoyfriendExit1::
	applymovement LOCALID_RUSTURF_TUNNEL_WANDA, RusturfTunnel_Movement_WandaExit1
	applymovement LOCALID_RUSTURF_TUNNEL_WANDAS_BF, RusturfTunnel_Movement_WandasBoyfriendExit1
	waitmovement 0
	return

RusturfTunnel_EventScript_WandaAndBoyfriendExit::
	applymovement LOCALID_PLAYER, RusturfTunnel_Movement_PlayerWatchWandaExit
	applymovement LOCALID_RUSTURF_TUNNEL_WANDA, RusturfTunnel_Movement_WandaExit
	applymovement LOCALID_RUSTURF_TUNNEL_WANDAS_BF, RusturfTunnel_Movement_WandasBoyfriendExit
	waitmovement 0
	return

RusturfTunnel_EventScript_WandasBoyfriendNotice::
	playse SE_PIN
	applymovement LOCALID_RUSTURF_TUNNEL_WANDAS_BF, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_RUSTURF_TUNNEL_WANDAS_BF, Common_Movement_Delay48
	waitmovement 0
	return

RusturfTunnel_Movement_WandaExit1:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

RusturfTunnel_Movement_WandaExit:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

RusturfTunnel_Movement_PlayerWatchWandaExit:
	delay_8
	walk_in_place_faster_up
	delay_16
	delay_16
	walk_in_place_faster_right
	step_end

RusturfTunnel_Movement_Unused1:
	walk_left
	walk_in_place_faster_right
	step_end

RusturfTunnel_Movement_Unused2:
	walk_down
	walk_in_place_faster_up
	delay_8
	walk_in_place_faster_right
	step_end

RusturfTunnel_Movement_Unused3:
	walk_up
	walk_in_place_faster_down
	delay_8
	walk_in_place_faster_right
	step_end

RusturfTunnel_Movement_PlayerWatchBoyfriend1:
	walk_left
	walk_in_place_faster_right
	step_end

RusturfTunnel_Movement_PlayerWatchBoyfriend:
	walk_right
	walk_in_place_faster_left
	step_end

RusturfTunnel_Movement_BoyfriendFaceRight:
	walk_up
	walk_in_place_faster_right
	step_end

RusturfTunnel_Movement_WandasBoyfriendExit1:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

RusturfTunnel_Movement_WandasBoyfriendExit:
	walk_up
	walk_right
	walk_right
	walk_right
	walk_right
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

RusturfTunnel_Movement_WandasBoyfriendApproachPlayer:
	walk_right
	step_end

RusturfTunnel_Movement_BoyfriendApproachWanda1:
	walk_in_place_fast_up
	walk_in_place_fast_up
	walk_fast_up
	walk_fast_right
	step_end

RusturfTunnel_Movement_BoyfriendApproachWanda:
	walk_in_place_fast_right
	walk_in_place_fast_right
	walk_fast_right
	walk_in_place_faster_up
	step_end

RusturfTunnel_EventScript_TunnelBlockagePos1::
	setvar VAR_TEMP_1, 1
	end

RusturfTunnel_EventScript_TunnelBlockagePos2::
	setvar VAR_TEMP_1, 2
	end

RusturfTunnel_EventScript_TunnelBlockagePos3::
	setvar VAR_TEMP_1, 3
	end

RusturfTunnel_EventScript_AquaGruntBackUp::
	lockall
	setflag FLAG_SAFE_FOLLOWER_MOVEMENT
	msgbox RusturfTunnel_Text_ComeAndGetSome, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_RUSTURF_TUNNEL_GRUNT, RusturfTunnel_Movement_GruntAndPeekoBackUp
	applymovement LOCALID_RUSTURF_TUNNEL_PEEKO, RusturfTunnel_Movement_GruntAndPeekoBackUp
	waitmovement 0
	copyobjectxytoperm LOCALID_RUSTURF_TUNNEL_GRUNT
	copyobjectxytoperm LOCALID_RUSTURF_TUNNEL_PEEKO
	setvar VAR_RUSTURF_TUNNEL_STATE, 3
	releaseall
	end

RusturfTunnel_Movement_GruntAndPeekoBackUp:
	lock_facing_direction
	walk_right
	unlock_facing_direction
	step_end

RusturfTunnel_EventScript_Peeko::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_WINGULL, CRY_MODE_NORMAL
	msgbox RusturfTunnel_Text_Peeko, MSGBOX_DEFAULT
	waitmoncry
	release
	end

RusturfTunnel_EventScript_Grunt::
	lock
	faceplayer
	playbgm MUS_ENCOUNTER_AQUA, FALSE
	msgbox RusturfTunnel_Text_GruntIntro, MSGBOX_DEFAULT
	trainerbattle_no_intro TRAINER_GRUNT_RUSTURF_TUNNEL, RusturfTunnel_Text_GruntDefeat
	msgbox RusturfTunnel_Text_GruntTakePackage, MSGBOX_DEFAULT
	giveitem ITEM_DEVON_PARTS
	closemessage
	applymovement LOCALID_PLAYER, RusturfTunnel_Movement_PushPlayerAsideForGrunt
	applymovement LOCALID_RUSTURF_TUNNEL_GRUNT, RusturfTunnel_Movement_GruntEscape
	waitmovement 0
	removeobject LOCALID_RUSTURF_TUNNEL_GRUNT
	delay 50
	addobject LOCALID_RUSTURF_TUNNEL_BRINEY
	applymovement LOCALID_RUSTURF_TUNNEL_BRINEY, RusturfTunnel_Movement_BrineyApproachPeeko1
	waitmovement 0
	applymovement LOCALID_PLAYER, RusturfTunnel_Movement_PlayerMoveAsideForBriney
	applymovement LOCALID_RUSTURF_TUNNEL_BRINEY, RusturfTunnel_Movement_BrineyApproachPeeko2
	waitmovement 0
	msgbox RusturfTunnel_Text_PeekoGladToSeeYouSafe, MSGBOX_DEFAULT
	applymovement LOCALID_RUSTURF_TUNNEL_BRINEY, Common_Movement_FacePlayer
	waitmovement 0
	message RusturfTunnel_Text_ThankYouLetsGoHomePeeko
	waitmessage
	waitse
	playmoncry SPECIES_WINGULL, CRY_MODE_NORMAL
	waitbuttonpress
	waitmoncry
	closemessage
	applymovement LOCALID_PLAYER, RusturfTunnel_Movement_PlayerWatchBrineyExit
	applymovement LOCALID_RUSTURF_TUNNEL_BRINEY, RusturfTunnel_Movement_BrineyExit
	applymovement LOCALID_RUSTURF_TUNNEL_PEEKO, RusturfTunnel_Movement_PeekoExit
	waitmovement 0
	removeobject LOCALID_RUSTURF_TUNNEL_BRINEY
	removeobject LOCALID_RUSTURF_TUNNEL_PEEKO
	clearflag FLAG_DEVON_GOODS_STOLEN
	setflag FLAG_RECOVERED_DEVON_GOODS
	setvar VAR_RUSTBORO_CITY_STATE, 4
	setvar VAR_BRINEY_HOUSE_STATE, 1
	setflag FLAG_HIDE_ROUTE_116_MR_BRINEY
	release
	end

RusturfTunnel_Movement_PushPlayerAsideForGrunt:
	face_down
	lock_facing_direction
	walk_up
	unlock_facing_direction
	walk_in_place_faster_left
	step_end

RusturfTunnel_Movement_PlayerMoveAsideForBriney:
	walk_down
	walk_in_place_faster_up
	step_end

RusturfTunnel_Movement_GruntEscape:
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	step_end

RusturfTunnel_Movement_BrineyApproachPeeko1:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

RusturfTunnel_Movement_BrineyExit:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

RusturfTunnel_Movement_PlayerWatchBrineyExit:
	delay_16
	delay_8
	delay_4
	walk_in_place_faster_left
	step_end

RusturfTunnel_Movement_BrineyApproachPeeko2:
	delay_16
	walk_right
	step_end

RusturfTunnel_Movement_PeekoExit:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

RusturfTunnel_EventScript_Mike::
	trainerbattle_single TRAINER_MIKE_2, RusturfTunnel_Text_MikeIntro, RusturfTunnel_Text_MikeDefeat
	goto_if_eq VAR_RUSTBORO_TUNNEL_QUEST, 5, RusturfTunnel_EventScript_MikeQuestDone
	msgbox RusturfTunnel_Text_MikePostBattle, MSGBOX_AUTOCLOSE
	end

RusturfTunnel_EventScript_MikeQuestDone::
	msgbox RusturfTunnel_Text_MikeQuestDone, MSGBOX_AUTOCLOSE
	end

@ Immersion: work notice on the south wall of the entrance
@ chamber (bg event at (5,11), read from (5,10)). The tunnel
@ has no readable objects at all - this one explains, in
@ the world, why the digging stopped: bedrock, and the
@ nesting POKéMON the tunnel quest is about.
RusturfTunnel_EventScript_WorkNotice::
	msgbox RusturfTunnel_Text_WorkNotice, MSGBOX_SIGN
	end

@ Rustboro quest 1 - CLEAR THE TUNNEL (clear-out, open straight
@ away, no gym lock). Tracked by VAR_RUSTBORO_TUNNEL_QUEST
@ (coordinator: define at 0x411B, verified free):
@ 0 not offered, 1 active (0 cleared), 2 one cleared,
@ 3 two cleared, 4 all three cleared (ready to hand in), 5 done.
@ Giver: a tunnel worker at (19,5), south row of the corridor,
@ west of the nesters - the north row stays open so he never
@ blocks the path. Nesters: Cubone Lv 10 at (20,5), Machop
@ Lv 11 at (22,4), Kabuto Lv 12 at (22,5) - clustered by the
@ rocks at (24,4)/(24,5), each approachable from a free tile
@ in any order (verified by flood fill over map.bin: the
@ corridor is 2 tiles wide, so no two nesters share a row
@ without a free approach lane - a straight north-row row of
@ three would trap the middle one). Each nester hides behind
@ its own flag (coordinator: 0x3C/0x3D/0x3E), so a cleared
@ nester stays gone across map reloads. Lose or run from a
@ nester battle and it stays - talk again to retry. No quest
@ object sits on a vanilla Strength-scene tile (boyfriend path
@ (23,4)-(27,4)-(27,11), Wanda path (25,4)-(29,4)-(29,11)).
RusturfTunnel_EventScript_TunnelWorker::
	lock
	faceplayer
	goto_if_eq VAR_RUSTBORO_TUNNEL_QUEST, 0, RusturfTunnel_EventScript_TunnelWorkerOffer
	goto_if_eq VAR_RUSTBORO_TUNNEL_QUEST, 4, RusturfTunnel_EventScript_TunnelWorkerHandIn
	goto_if_eq VAR_RUSTBORO_TUNNEL_QUEST, 5, RusturfTunnel_EventScript_TunnelWorkerDone
	msgbox RusturfTunnel_Text_TunnelWorkerReminder, MSGBOX_DEFAULT
	release
	end

RusturfTunnel_EventScript_TunnelWorkerOffer::
	msgbox RusturfTunnel_Text_TunnelWorkerOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, RusturfTunnel_EventScript_TunnelWorkerDecline
	setvar VAR_RUSTBORO_TUNNEL_QUEST, 1
	msgbox RusturfTunnel_Text_TunnelWorkerAccepted, MSGBOX_DEFAULT
	release
	end

RusturfTunnel_EventScript_TunnelWorkerDecline::
	msgbox RusturfTunnel_Text_TunnelWorkerDecline, MSGBOX_DEFAULT
	release
	end

RusturfTunnel_EventScript_TunnelWorkerDone::
	msgbox RusturfTunnel_Text_TunnelWorkerDone, MSGBOX_DEFAULT
	release
	end

@ Hand-in: roll the reward shard first (Oldale Q2 pattern), then
@ check bag space for BOTH rewards before giving either, so a
@ full bag leaves the quest at stage 4 to retry later.
RusturfTunnel_EventScript_TunnelWorkerHandIn::
	msgbox RusturfTunnel_Text_TunnelWorkerHandIn, MSGBOX_DEFAULT
	closemessage
	random 6
	goto_if_eq VAR_RESULT, 0, RusturfTunnel_EventScript_TunnelWorkerShardFire
	goto_if_eq VAR_RESULT, 1, RusturfTunnel_EventScript_TunnelWorkerShardWater
	goto_if_eq VAR_RESULT, 2, RusturfTunnel_EventScript_TunnelWorkerShardThunder
	goto_if_eq VAR_RESULT, 3, RusturfTunnel_EventScript_TunnelWorkerShardLeaf
	goto_if_eq VAR_RESULT, 4, RusturfTunnel_EventScript_TunnelWorkerShardMoon
	goto_if_eq VAR_RESULT, 5, RusturfTunnel_EventScript_TunnelWorkerShardSun
	end

RusturfTunnel_EventScript_TunnelWorkerShardFire::
	setvar VAR_TEMP_1, ITEM_FIRE_SHARD
	goto RusturfTunnel_EventScript_TunnelWorkerHandInGive
	end

RusturfTunnel_EventScript_TunnelWorkerShardWater::
	setvar VAR_TEMP_1, ITEM_WATER_SHARD
	goto RusturfTunnel_EventScript_TunnelWorkerHandInGive
	end

RusturfTunnel_EventScript_TunnelWorkerShardThunder::
	setvar VAR_TEMP_1, ITEM_THUNDER_SHARD
	goto RusturfTunnel_EventScript_TunnelWorkerHandInGive
	end

RusturfTunnel_EventScript_TunnelWorkerShardLeaf::
	setvar VAR_TEMP_1, ITEM_LEAF_SHARD
	goto RusturfTunnel_EventScript_TunnelWorkerHandInGive
	end

RusturfTunnel_EventScript_TunnelWorkerShardMoon::
	setvar VAR_TEMP_1, ITEM_MOON_SHARD
	goto RusturfTunnel_EventScript_TunnelWorkerHandInGive
	end

RusturfTunnel_EventScript_TunnelWorkerShardSun::
	setvar VAR_TEMP_1, ITEM_SUN_SHARD
	goto RusturfTunnel_EventScript_TunnelWorkerHandInGive
	end

RusturfTunnel_EventScript_TunnelWorkerHandInGive::
	bufferitemname STR_VAR_1, VAR_TEMP_1
	checkitemspace ITEM_COMMON_TOKEN, 2
	goto_if_eq VAR_RESULT, FALSE, RusturfTunnel_EventScript_TunnelWorkerNoRoom
	checkitemspace VAR_TEMP_1
	goto_if_eq VAR_RESULT, FALSE, RusturfTunnel_EventScript_TunnelWorkerNoRoom
	msgbox RusturfTunnel_Text_TunnelWorkerHandInDone, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_COMMON_TOKEN, 2
	giveitem VAR_TEMP_1
	setvar VAR_RUSTBORO_TUNNEL_QUEST, 5
	release
	end

RusturfTunnel_EventScript_TunnelWorkerNoRoom::
	msgbox RusturfTunnel_Text_TunnelWorkerNoRoom, MSGBOX_DEFAULT
	release
	end

@ Quest marker - the established 120-frame pulse (OldaleTown
@ pattern): VAR_TEMP_3 is the frame-table gate (must stay 0,
@ reset in OnTransition), VAR_TEMP_4 the frame counter. The
@ bubble re-shows every 120 frames while the state warrants it.
@ "!" while the quest is unoffered (var 0), "?" when it is ready
@ to hand in (var 4), nothing otherwise.
@ NOTE (5 Dec 2026): this marker used to pulse every 120 frames, but an
@ OnFrame entry that matches every frame eats ALL player input (the engine
@ checks TryRunOnFrameMapScript before Start/movement), soft-locking the
@ game on map entry. It is now one-shot per entry: it sets VAR_TEMP_3 to 1
@ on its first run so the entry stops matching. The bubble shows once when
@ the player walks in; the quest log is the persistent record.
RusturfTunnel_EventScript_TunnelQuestMarker::
	setvar VAR_TEMP_3, 1
	@ Blue-screen fix (same as the lab Birch crash): the worker
	@ can sit outside the engine's object-spawn view on entry,
	@ so force-spawn him before any bubble. addobject is a
	@ no-op if he is already there.
	addobject LOCALID_RUSTURF_TUNNEL_WORKER
	goto_if_eq VAR_RUSTBORO_TUNNEL_QUEST, 0, RusturfTunnel_EventScript_TunnelQuestMarkerExclaim
	goto_if_eq VAR_RUSTBORO_TUNNEL_QUEST, 4, RusturfTunnel_EventScript_TunnelQuestMarkerQuestion
	goto RusturfTunnel_EventScript_TunnelQuestMarkerEnd

RusturfTunnel_EventScript_TunnelQuestMarkerExclaim::
	applymovement LOCALID_RUSTURF_TUNNEL_WORKER, Common_Movement_ExclamationMark
	end

RusturfTunnel_EventScript_TunnelQuestMarkerQuestion::
	applymovement LOCALID_RUSTURF_TUNNEL_WORKER, Common_Movement_QuestionMark
	end

RusturfTunnel_EventScript_TunnelQuestMarkerEnd::
	end

@ Nester 1 - Cubone Lv 10 at (20,5). Wild battle pattern:
@ CanopyMireFloor boss (setvar VAR_0x8004 species /
@ VAR_0x8005 level, special CreateWildMonFromVars, dowildbattle,
@ specialvar VAR_RESULT, GetBattleOutcome). A win hides the
@ nester behind its flag and advances the quest var by one
@ (stage = 1 + nesters cleared); a loss or run leaves it there.
RusturfTunnel_EventScript_TunnelNester1::
	lock
	faceplayer
	goto_if_eq VAR_RUSTBORO_TUNNEL_QUEST, 0, RusturfTunnel_EventScript_TunnelNester1NotOffered
	msgbox RusturfTunnel_Text_TunnelNester1Battle, MSGBOX_DEFAULT
	setvar VAR_0x8004, SPECIES_CUBONE
	setvar VAR_0x8005, 10
	special CreateWildMonFromVars
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, RusturfTunnel_EventScript_TunnelNester1Win
	release
	end

RusturfTunnel_EventScript_TunnelNester1NotOffered::
	msgbox RusturfTunnel_Text_TunnelNester1NotOffered, MSGBOX_DEFAULT
	release
	end

RusturfTunnel_EventScript_TunnelNester1Win::
	setflag FLAG_HIDE_RUSTURF_TUNNEL_NESTER_1
	addvar VAR_RUSTBORO_TUNNEL_QUEST, 1
	msgbox RusturfTunnel_Text_TunnelNester1Win, MSGBOX_DEFAULT
	closemessage
	goto_if_unset FLAG_HIDE_RUSTURF_TUNNEL_NESTER_1, RusturfTunnel_EventScript_TunnelNester1WinEnd
	goto_if_unset FLAG_HIDE_RUSTURF_TUNNEL_NESTER_2, RusturfTunnel_EventScript_TunnelNester1WinEnd
	goto_if_unset FLAG_HIDE_RUSTURF_TUNNEL_NESTER_3, RusturfTunnel_EventScript_TunnelNester1WinEnd
	goto RusturfTunnel_EventScript_TunnelClearingScene
	end

RusturfTunnel_EventScript_TunnelNester1WinEnd::
	release
	end

@ Nester 2 - Machop Lv 11 at (22,4). Same pattern as nester 1.
RusturfTunnel_EventScript_TunnelNester2::
	lock
	faceplayer
	goto_if_eq VAR_RUSTBORO_TUNNEL_QUEST, 0, RusturfTunnel_EventScript_TunnelNester2NotOffered
	msgbox RusturfTunnel_Text_TunnelNester2Battle, MSGBOX_DEFAULT
	setvar VAR_0x8004, SPECIES_MACHOP
	setvar VAR_0x8005, 11
	special CreateWildMonFromVars
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, RusturfTunnel_EventScript_TunnelNester2Win
	release
	end

RusturfTunnel_EventScript_TunnelNester2NotOffered::
	msgbox RusturfTunnel_Text_TunnelNester2NotOffered, MSGBOX_DEFAULT
	release
	end

RusturfTunnel_EventScript_TunnelNester2Win::
	setflag FLAG_HIDE_RUSTURF_TUNNEL_NESTER_2
	addvar VAR_RUSTBORO_TUNNEL_QUEST, 1
	msgbox RusturfTunnel_Text_TunnelNester2Win, MSGBOX_DEFAULT
	closemessage
	goto_if_unset FLAG_HIDE_RUSTURF_TUNNEL_NESTER_1, RusturfTunnel_EventScript_TunnelNester2WinEnd
	goto_if_unset FLAG_HIDE_RUSTURF_TUNNEL_NESTER_2, RusturfTunnel_EventScript_TunnelNester2WinEnd
	goto_if_unset FLAG_HIDE_RUSTURF_TUNNEL_NESTER_3, RusturfTunnel_EventScript_TunnelNester2WinEnd
	goto RusturfTunnel_EventScript_TunnelClearingScene
	end

RusturfTunnel_EventScript_TunnelNester2WinEnd::
	release
	end

@ Nester 3 - Kabuto Lv 12 at (22,5). Same pattern as nester 1.
RusturfTunnel_EventScript_TunnelNester3::
	lock
	faceplayer
	goto_if_eq VAR_RUSTBORO_TUNNEL_QUEST, 0, RusturfTunnel_EventScript_TunnelNester3NotOffered
	msgbox RusturfTunnel_Text_TunnelNester3Battle, MSGBOX_DEFAULT
	setvar VAR_0x8004, SPECIES_KABUTO
	setvar VAR_0x8005, 12
	special CreateWildMonFromVars
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, RusturfTunnel_EventScript_TunnelNester3Win
	release
	end

RusturfTunnel_EventScript_TunnelNester3NotOffered::
	msgbox RusturfTunnel_Text_TunnelNester3NotOffered, MSGBOX_DEFAULT
	release
	end

RusturfTunnel_EventScript_TunnelNester3Win::
	setflag FLAG_HIDE_RUSTURF_TUNNEL_NESTER_3
	addvar VAR_RUSTBORO_TUNNEL_QUEST, 1
	msgbox RusturfTunnel_Text_TunnelNester3Win, MSGBOX_DEFAULT
	closemessage
	goto_if_unset FLAG_HIDE_RUSTURF_TUNNEL_NESTER_1, RusturfTunnel_EventScript_TunnelNester3WinEnd
	goto_if_unset FLAG_HIDE_RUSTURF_TUNNEL_NESTER_2, RusturfTunnel_EventScript_TunnelNester3WinEnd
	goto_if_unset FLAG_HIDE_RUSTURF_TUNNEL_NESTER_3, RusturfTunnel_EventScript_TunnelNester3WinEnd
	goto RusturfTunnel_EventScript_TunnelClearingScene
	end

RusturfTunnel_EventScript_TunnelNester3WinEnd::
	release
	end

@ Clearing cutscene - plays once, right after the third nester
@ is beaten (reached from any nester's Win label once all three
@ hide flags are set). Staging, in order:
@   1. lockall (player locked throughout; releaseall at the end).
@   2. "!" over the worker + SE_PIN, then a Delay48 beat
@      (WandasBoyfriendNotice pattern) - he has noticed.
@   3. Worker walks to the cleared mouth: (19,5) up to (19,4),
@      then east along the north row (20,4) (21,4) (22,4) (23,4).
@      Every tile is walkable (decoded from map.bin: collision
@      bits 0, elevation 3) and free - the only nester that stood
@      on this path, at (22,4), is hidden by now. (23,4) is a
@      vanilla coord-trigger tile (TunnelBlockagePos1); NPC
@      movement does not fire coord triggers.
@   4. SE_EXIT as he reaches the mouth, then he faces the player.
@   5. His reaction lines, then he walks back the same way:
@      (23,4) (22,4) (21,4) (20,4) (19,4) (19,5), ending facing
@      right (toward the mouth, his home facing).
@ Engine note (verified in src/event_object_movement.c):
@ applymovement steps do NOT collision-check (InitNpcForMovement
@ shifts coords with no GetCollisionAtCoords call - which is why
@ the vanilla grunt script moves the player aside first). So the
@ worker always reaches (23,4) and always returns to (19,5);
@ if the player happens to stand on a path tile, the worker
@ briefly passes through them. Cosmetic only, never a lock.
RusturfTunnel_EventScript_TunnelClearingScene::
	lockall
	playse SE_PIN
	applymovement LOCALID_RUSTURF_TUNNEL_WORKER, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_RUSTURF_TUNNEL_WORKER, Common_Movement_Delay48
	waitmovement 0
	applymovement LOCALID_RUSTURF_TUNNEL_WORKER, RusturfTunnel_Movement_WorkerToMouth
	waitmovement 0
	playse SE_EXIT
	applymovement LOCALID_RUSTURF_TUNNEL_WORKER, Common_Movement_FacePlayer
	waitmovement 0
	msgbox RusturfTunnel_Text_TunnelClearingScene, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_RUSTURF_TUNNEL_WORKER, RusturfTunnel_Movement_WorkerBackToPost
	waitmovement 0
	releaseall
	end

RusturfTunnel_Movement_WorkerToMouth:
	walk_up
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

RusturfTunnel_Movement_WorkerBackToPost:
	walk_left
	walk_left
	walk_left
	walk_left
	walk_down
	walk_in_place_faster_right
	step_end

RusturfTunnel_Text_ComeAndGetSome:
	.string "What, are you coming?\n"
	.string "Come and get some, then!$"

RusturfTunnel_Text_Peeko:
	.string "PEEKO: Pii pihyoh!$"

RusturfTunnel_Text_GruntIntro:
	.string "Grah, keelhaul it all!\p"
	.string "That hostage POKéMON turned out to\n"
	.string "be worthless!\p"
	.string "And to think I made a getaway…\n"
	.string "In this tunnel to nowhere!\p"
	.string "Hey! You!\n"
	.string "So you want to battle me?$"

RusturfTunnel_Text_GruntDefeat:
	.string "Urrrggh! My career in crime comes to\n"
	.string "a dead end!$"

RusturfTunnel_Text_GruntTakePackage:
	.string "This is plain not right…\p"
	.string "The BOSS told me this would be a\n"
	.string "slick-and-easy job to pull.\p"
	.string "All I had to do was steal some package\n"
	.string "from DEVON.\p"
	.string "Tch!\n"
	.string "You want it back that badly, take it!$"

RusturfTunnel_Text_PeekoGladToSeeYouSafe:
	.string "PEEKO!\n"
	.string "Am I glad to see you're safe!$"

RusturfTunnel_Text_ThankYouLetsGoHomePeeko:
	.string "PEEKO owes her life to you!\p"
	.string "They call me MR. BRINEY.\n"
	.string "And, you are?\p"
	.string "… … … … … … … …\n"
	.string "… … … … … … … …\p"
	.string "Ah, so you are {PLAYER}{KUN}!\n"
	.string "I sincerely thank you!\p"
	.string "Now, if there's anything that troubles\n"
	.string "you, don't hesitate to tell me!\p"
	.string "You can usually find me in my cottage\n"
	.string "by the sea near PETALBURG WOODS.\p"
	.string "Come, PEEKO, we should make our way\n"
	.string "home.\p"
	.string "PEEKO: Pihyoh!$"

RusturfTunnel_Text_WhyCantTheyKeepDigging:
	.string "… …\p"
	.string "Why can't they keep digging?\n"
	.string "Is the bedrock too hard?\p"
	.string "My beloved awaits me in VERDANTURF\n"
	.string "TOWN just beyond here…\p"
	.string "If RUSTBORO and VERDANTURF were\n"
	.string "joined by this tunnel, I could visit\l"
	.string "her every day…\p"
	.string "But this…\n"
	.string "What am I to do?$"

RusturfTunnel_Text_ToGetToVerdanturf:
	.string "To get from RUSTBORO to VERDANTURF,\n"
	.string "you need to go to DEWFORD, then pass\l"
	.string "through SLATEPORT and MAUVILLE…$"

RusturfTunnel_Text_YouShatteredBoulderTakeHM:
	.string "Wow! You shattered that boulder\n"
	.string "blocking the way.\p"
	.string "To show you how much I appreciate it,\n"
	.string "I'd like you to have this HM.$"

RusturfTunnel_Text_ExplainStrength:
	.string "That HM contains STRENGTH.\p"
	.string "If a muscular POKéMON were to learn\n"
	.string "that, it would be able to move even\l"
	.string "large boulders.$"

RusturfTunnel_Text_WandaReunion:
	.string "WANDA!\n"
	.string "Now I can see you anytime!\p"
	.string "WANDA: That's…wonderful.\p"
	.string "Please, take some rest at my home.$"

RusturfTunnel_Text_BoyfriendOnOtherSideOfRock:
	.string "On the other side of this rock…\n"
	.string "My boyfriend is there.\p"
	.string "He… He's not just digging the tunnel\n"
	.string "to come see me.\p"
	.string "He works his hands raw and rough\n"
	.string "for the benefit of everyone.$"

RusturfTunnel_Text_MikeIntro:
	.string "What do you call a wild man up in the\n"
	.string "mountains? A mountain man, right?\p"
	.string "So why don't they call a POKéMON in\n"
	.string "the mountains a mountain POKéMON?$"

RusturfTunnel_Text_MikeDefeat:
	.string "My POKéMON…\n"
	.string "Ran out of power…$"

RusturfTunnel_Text_MikePostBattle:
	.string "They halted development here to\n"
	.string "protect POKéMON, right?\l"
	.string "There's a feel-good story!$"

RusturfTunnel_Text_TunnelWorkerOffer:
	.string "Wild POKéMON moved into\n"
	.string "the tunnel mouth.\p"
	.string "We can't get through to\n"
	.string "VERDANTURF at all.\p"
	.string "Clear them out for us?\n"
	.string "There's three of them.$"

RusturfTunnel_Text_TunnelWorkerAccepted:
	.string "Thanks! They're just up\n"
	.string "the tunnel, by the rocks.$"

RusturfTunnel_Text_TunnelWorkerDecline:
	.string "No worries. The tunnel\n"
	.string "will still be here.$"

RusturfTunnel_Text_TunnelWorkerReminder:
	.string "Three nesters, all up by\n"
	.string "the rocks. Good luck!$"

RusturfTunnel_Text_TunnelWorkerHandIn:
	.string "That's the last of them?\n"
	.string "The mouth is clear!$"

RusturfTunnel_Text_TunnelWorkerHandInDone:
	.string "Here - 2 COMMON TOKENS\n"
	.string "and a {STR_VAR_1} for you.\p"
	.string "We can get back to work now.\n"
	.string "Thanks!$"

RusturfTunnel_Text_TunnelWorkerNoRoom:
	.string "Your bag is full.\n"
	.string "Come back when it isn't.$"

RusturfTunnel_Text_TunnelWorkerDone:
	.string "All clear, all quiet.\n"
	.string "Thanks for the help.$"

RusturfTunnel_Text_TunnelNester1NotOffered:
	.string "A CUBONE is curled up here,\n"
	.string "nesting in the tunnel.\p"
	.string "The worker to the west\n"
	.string "can tell you more.$"

RusturfTunnel_Text_TunnelNester2NotOffered:
	.string "A MACHOP is nesting here,\n"
	.string "blocking the tunnel.\p"
	.string "The worker to the west\n"
	.string "can tell you more.$"

RusturfTunnel_Text_TunnelNester3NotOffered:
	.string "A KABUTO is nesting here,\n"
	.string "blocking the tunnel.\p"
	.string "The worker to the west\n"
	.string "can tell you more.$"

RusturfTunnel_Text_TunnelNester1Battle:
	.string "The CUBONE stands its ground!\n"
	.string "It won't move!$"

RusturfTunnel_Text_TunnelNester2Battle:
	.string "The MACHOP flexes!\n"
	.string "It won't move!$"

RusturfTunnel_Text_TunnelNester3Battle:
	.string "The KABUTO digs in!\n"
	.string "It won't move!$"

RusturfTunnel_Text_TunnelNester1Win:
	.string "The CUBONE scurries off\n"
	.string "into the dark.$"

RusturfTunnel_Text_TunnelNester2Win:
	.string "The MACHOP stomps off\n"
	.string "into the dark.$"

RusturfTunnel_Text_TunnelNester3Win:
	.string "The KABUTO scuttles off\n"
	.string "into the dark.$"

RusturfTunnel_Text_TunnelClearingScene:
	.string "That's the last of them!\n"
	.string "The mouth is clear!\p"
	.string "No more scratching in\n"
	.string "the walls. Quiet at last.$"

@ Immersion texts (5 Dec 2026). Text audit: every page at most
@ 2 lines, every line at most 34 chars, \p after every 2 lines,
@ no em dashes in any .string block.
RusturfTunnel_Text_MikeQuestDone:
	.string "Quiet in here now.\p"
	.string "You cleared the nesters out.\n"
	.string "Good work.$"

RusturfTunnel_Text_WorkNotice:
	.string "WORK NOTICE\p"
	.string "Digging halted. Bedrock too\n"
	.string "hard.\p"
	.string "Nesting POKéMON come first.$"

