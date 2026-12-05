RustboroCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, RustboroCity_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, RustboroCity_OnFrame
	.byte 0

RustboroCity_OnTransition:
	setflag FLAG_VISITED_RUSTBORO_CITY
	@ Reset the fossil-quest marker timer on map entry. VAR_TEMP_3 is the
	@ frame-table gate (it must stay 0 for the OnFrame script to run
	@ every frame) and VAR_TEMP_4 is the frame counter. Same 120-frame
	@ pulse pattern as Oldale. VAR_TEMP_0/1 are used below by
	@ getplayerxy, so the marker temps are separate.
	setvar VAR_TEMP_3, 0
	setvar VAR_TEMP_4, 0
	call Common_EventScript_SetupRivalGfxId
	call_if_eq VAR_RUSTBORO_CITY_STATE, 6, RustboroCity_EventScript_HideMapNamePopup
	@ Egg Drop hack: hide the May summons scientist on existing
	@ saves too (same New Game flag bug as May in the lab). Only
	@ before the summons (state 0); the summons itself addobjects
	@ him, so it is unaffected.
	call_if_eq VAR_MAY_BREAKIN_STATE, 0, RustboroCity_EventScript_HideMayScientistBeforeSummons
	getplayerxy VAR_TEMP_0, VAR_TEMP_1
	goto_if_eq VAR_RUSTBORO_CITY_STATE, 6, RustboroCity_EventScript_PositionScientistForExit
	end

RustboroCity_EventScript_HideMayScientistBeforeSummons::
	setflag FLAG_HIDE_RUSTBORO_MAY_SCIENTIST
	removeobject LOCALID_RUSTBORO_MAY_SCIENTIST
	return

RustboroCity_EventScript_PositionScientistForExit::
	goto_if_eq VAR_TEMP_0, 11, RustboroCity_EventScript_PositionScientistLeftExit
	setobjectxyperm LOCALID_RUSTBORO_SCIENTIST, 12, 15
	end

RustboroCity_EventScript_PositionScientistLeftExit::
	setobjectxyperm LOCALID_RUSTBORO_SCIENTIST, 11, 15
	end

RustboroCity_EventScript_HideMapNamePopup::
	setflag FLAG_HIDE_MAP_NAME_POPUP
	return

RustboroCity_OnFrame:
	map_script_2 VAR_RUSTBORO_CITY_STATE, 6, RustboroCity_EventScript_ScientistAddMatchCall
	map_script_2 VAR_TEMP_3, 0, RustboroCity_EventScript_FossilQuestMarker
	.2byte 0

RustboroCity_EventScript_ScientistAddMatchCall::
	lockall
	@ Rival scene removed (Oldale-standard polish): the vanilla
	@ May/Brendan encounter must never fire, so do NOT set
	@ VAR_ROUTE104_STATE to 1 here, or the Route 104 rival
	@ trigger would go live on the way south.
	applymovement LOCALID_PLAYER, RustboroCity_Movement_PlayerWalkDown
	waitmovement 0
	playse SE_EXIT
	delay 10
	addobject LOCALID_RUSTBORO_SCIENTIST
	applymovement LOCALID_RUSTBORO_SCIENTIST, RustboroCity_Movement_ScientistApproachPlayer
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_RUSTBORO_SCIENTIST, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_RUSTBORO_SCIENTIST, Common_Movement_Delay48
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	applymovement LOCALID_RUSTBORO_SCIENTIST, RustboroCity_Movement_ScientistWalkInPlaceDown
	waitmovement 0
	msgbox RustboroCity_Text_DevelopedNewPokenavFeature, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_HAS_MATCH_CALL
	applymovement LOCALID_RUSTBORO_SCIENTIST, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	playse SE_CLICK
	delay 10
	playse SE_CLICK
	delay 10
	playse SE_CLICK
	delay 10
	playse SE_CLICK
	delay 20
	applymovement LOCALID_RUSTBORO_SCIENTIST, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox RustboroCity_Text_AddedMatchCallPleaseCallMrStone, MSGBOX_DEFAULT
	closemessage
	delay 20
	goto RustboroCity_EventScript_MatchCallTutorial

RustboroCity_EventScript_MatchCallTutorial::
	setflag FLAG_ADDED_MATCH_CALL_TO_POKENAV
	@ Single prompt, no failure loop: whatever the player picks
	@ (or B), the POKéNAV opens once in call-ready mode and the
	@ scene carries on. OpenPokenavForTutorial does not depend
	@ on VAR_RESULT, so no switch is needed.
	special ScriptMenu_CreateStartMenuForPokenavTutorial
	special OpenPokenavForTutorial
	delay 20
	msgbox RustboroCity_Text_IdBetterGetBackToWork, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_RUSTBORO_SCIENTIST, RustboroCity_Movement_ScientistLeave
	waitmovement 0
	playse SE_EXIT
	removeobject LOCALID_RUSTBORO_SCIENTIST
	setflag FLAG_HIDE_RUSTBORO_CITY_SCIENTIST
	@ Rival scene removed (Oldale-standard polish): state 8, not
	@ 7, so the y=53 rival triggers (gated on state == 7) never
	@ match and the vanilla May/Brendan encounter stays dead.
	setvar VAR_RUSTBORO_CITY_STATE, 8
	clearflag FLAG_HIDE_MAP_NAME_POPUP
	releaseall
	end

RustboroCity_Movement_ScientistWalkInPlaceDown:
	walk_in_place_down
	step_end

RustboroCity_Movement_PlayerWalkDown:
	walk_down
	step_end

RustboroCity_Movement_ScientistApproachPlayer:
	walk_down
	delay_16
	step_end

@ Unused
RustboroCity_Movement_ScientistWalkAroundPlayer:
	delay_16
	walk_left
	walk_down
	walk_down
	walk_right
	walk_in_place_faster_up
	delay_16
	step_end

RustboroCity_Movement_ScientistLeave:
	walk_up
	step_end

RustboroCity_EventScript_FatMan::
	lock
	faceplayer
	goto_if_set FLAG_MAY_BREAKIN_DONE, RustboroCity_EventScript_FatManBreakIn
	goto_if_set FLAG_DEVON_GOODS_STOLEN, RustboroCity_EventScript_FatManSawGrunt
	msgbox RustboroCity_Text_WeShortenItToDevon, MSGBOX_DEFAULT
	release
	end

RustboroCity_EventScript_FatManBreakIn::
	msgbox RustboroCity_Text_FatManBreakIn, MSGBOX_DEFAULT
	release
	end

RustboroCity_EventScript_FatManSawGrunt::
	msgbox RustboroCity_Text_SneakyLookingManWentAroundCorner, MSGBOX_DEFAULT
	release
	end

RustboroCity_EventScript_DevonEmployee2::
	lock
	faceplayer
	goto_if_set FLAG_MAY_BREAKIN_DONE, RustboroCity_EventScript_DevonEmployee2BreakIn
	goto_if_set FLAG_BADGE01_GET, RustboroCity_EventScript_DevonEmployee2Badge
	msgbox RustboroCity_Text_YoureNewAroundHere, MSGBOX_DEFAULT
	release
	end

RustboroCity_EventScript_DevonEmployee2BreakIn::
	msgbox RustboroCity_Text_DevonEmployee2BreakIn, MSGBOX_DEFAULT
	release
	end

RustboroCity_EventScript_DevonEmployee2Badge::
	msgbox RustboroCity_Text_DevonEmployee2Badge, MSGBOX_DEFAULT
	release
	end

RustboroCity_EventScript_Woman::
	lock
	faceplayer
	goto_if_set FLAG_BADGE01_GET, RustboroCity_EventScript_WomanBadge
	msgbox RustboroCity_Text_GymLeaderIsntEasyWithFire, MSGBOX_DEFAULT
	release
	end

RustboroCity_EventScript_WomanBadge::
	msgbox RustboroCity_Text_WomanBadge, MSGBOX_DEFAULT
	release
	end

RustboroCity_EventScript_Man1::
	lock
	faceplayer
	goto_if_set FLAG_BADGE01_GET, RustboroCity_EventScript_Man1HaveBadge
	msgbox RustboroCity_Text_HaveYouChallengedGym, MSGBOX_DEFAULT
	release
	end

RustboroCity_EventScript_Man1HaveBadge::
	msgbox RustboroCity_Text_HeyThatsRustborosGymBadge, MSGBOX_DEFAULT
	release
	end

RustboroCity_EventScript_Boy2::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_POKENAV, RustboroCity_EventScript_Boy2BrineyLeftTunnel
	msgbox RustboroCity_Text_MrBrineyWalksInTheTunnel, MSGBOX_DEFAULT
	release
	end

RustboroCity_EventScript_Boy2BrineyLeftTunnel::
	msgbox RustboroCity_Text_MrBrineyLovesPeeko, MSGBOX_DEFAULT
	release
	end

RustboroCity_EventScript_Twin::
	lock
	faceplayer
	checkplayergender
	goto_if_eq VAR_RESULT, MALE, RustboroCity_EventScript_TwinMay
	goto_if_eq VAR_RESULT, FEMALE, RustboroCity_EventScript_TwinBrendan
	end

RustboroCity_EventScript_TwinMay::
	msgbox RustboroCity_Text_TwinMay, MSGBOX_DEFAULT
	release
	end

RustboroCity_EventScript_TwinBrendan::
	msgbox RustboroCity_Text_TwinBrendan, MSGBOX_DEFAULT
	release
	end

RustboroCity_EventScript_NinjaBoy::
	lock
	faceplayer
	goto_if_set FLAG_TEMP_1, RustboroCity_EventScript_NinjaBoyAgain
	setflag FLAG_TEMP_1
	msgbox RustboroCity_Text_CatchRarePokemonIfIGoToSchool, MSGBOX_DEFAULT
	release
	end

RustboroCity_EventScript_NinjaBoyAgain::
	msgbox RustboroCity_Text_NinjaBoyAgain, MSGBOX_DEFAULT
	release
	end

RustboroCity_EventScript_TunnelSign::
	msgbox RustboroCity_Text_TunnelNearingCompletion, MSGBOX_SIGN
	end

RustboroCity_EventScript_DevonCorpSign::
	msgbox RustboroCity_Text_DevonCorpSign, MSGBOX_SIGN
	end

RustboroCity_EventScript_GymSign::
	msgbox RustboroCity_Text_GymSign, MSGBOX_SIGN
	end

@ Unused
RustboroCity_EventScript_DevonCorpBranchOfficeSign::
	msgbox RustboroCity_Text_DevonCorpBranchOfficeSign, MSGBOX_SIGN
	end

RustboroCity_EventScript_CitySign::
	msgbox RustboroCity_Text_CitySign, MSGBOX_SIGN
	end

RustboroCity_EventScript_TrainersSchoolSign::
	msgbox RustboroCity_Text_TrainersSchoolSign, MSGBOX_SIGN
	end

RustboroCity_EventScript_CuttersHouseSign::
	msgbox RustboroCity_Text_CuttersHouse, MSGBOX_SIGN
	end

@ Immersion: DEVON notice board on the east end of the DEVON
@ wall (bg event at (17,15), read from (16,15) or (18,15)). A
@ public trace of the missing-eggs thread - it says eggs are
@ vanishing, nothing about who takes them or why.
RustboroCity_EventScript_NoticeBoard::
	msgbox RustboroCity_Text_NoticeBoard, MSGBOX_SIGN
	end

RustboroCity_EventScript_LittleBoy::
	lock
	faceplayer
	msgbox RustboroCity_Text_PokemonCanChangeLookFromExp, MSGBOX_DEFAULT
	applymovement LOCALID_RUSTBORO_LITTLE_BOY, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

RustboroCity_EventScript_LittleGirl::
	lock
	faceplayer
	msgbox RustboroCity_Text_PokemonChangeShape, MSGBOX_DEFAULT
	applymovement LOCALID_RUSTBORO_LITTLE_GIRL, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

RustboroCity_EventScript_Man2::
	lock
	faceplayer
	msgbox RustboroCity_Text_TradePokemonGrowFast, MSGBOX_DEFAULT
	release
	end

RustboroCity_EventScript_StolenGoodsTrigger0::
	lockall
	setobjectxyperm LOCALID_RUSTBORO_DEVON_EMPLOYEE, 14, 21
	setobjectmovementtype LOCALID_RUSTBORO_DEVON_EMPLOYEE, MOVEMENT_TYPE_FACE_RIGHT
	setvar VAR_0x8004, 0
	goto RustboroCity_EventScript_StolenGoodsScene
	end

RustboroCity_EventScript_StolenGoodsTrigger1::
	lockall
	setobjectxyperm LOCALID_RUSTBORO_DEVON_EMPLOYEE, 14, 21
	setobjectmovementtype LOCALID_RUSTBORO_DEVON_EMPLOYEE, MOVEMENT_TYPE_FACE_RIGHT
	setvar VAR_0x8004, 1
	goto RustboroCity_EventScript_StolenGoodsScene
	end

RustboroCity_EventScript_StolenGoodsTrigger2::
	lockall
	setobjectxyperm LOCALID_RUSTBORO_DEVON_EMPLOYEE, 14, 21
	setobjectmovementtype LOCALID_RUSTBORO_DEVON_EMPLOYEE, MOVEMENT_TYPE_FACE_RIGHT
	setvar VAR_0x8004, 2
	goto RustboroCity_EventScript_StolenGoodsScene
	end

RustboroCity_EventScript_StolenGoodsTrigger3::
	lockall
	setobjectxyperm LOCALID_RUSTBORO_DEVON_EMPLOYEE, 14, 21
	setobjectmovementtype LOCALID_RUSTBORO_DEVON_EMPLOYEE, MOVEMENT_TYPE_FACE_RIGHT
	setvar VAR_0x8004, 3
	goto RustboroCity_EventScript_StolenGoodsScene
	end

RustboroCity_EventScript_StolenGoodsTrigger4::
	lockall
	setobjectxyperm LOCALID_RUSTBORO_DEVON_EMPLOYEE, 14, 21
	setobjectmovementtype LOCALID_RUSTBORO_DEVON_EMPLOYEE, MOVEMENT_TYPE_FACE_RIGHT
	setvar VAR_0x8004, 4
	goto RustboroCity_EventScript_StolenGoodsScene
	end

RustboroCity_EventScript_StolenGoodsScene::
	msgbox RustboroCity_Text_OutOfTheWay, MSGBOX_DEFAULT
	closemessage
	playbgm MUS_ENCOUNTER_AQUA, FALSE
	addobject LOCALID_RUSTBORO_GRUNT
	addobject LOCALID_RUSTBORO_DEVON_EMPLOYEE
	applymovement LOCALID_RUSTBORO_GRUNT, RustboroCity_Movement_GruntEscape
	waitmovement 0
	removeobject LOCALID_RUSTBORO_GRUNT
	applymovement LOCALID_RUSTBORO_DEVON_EMPLOYEE, RustboroCity_Movement_EmployeeChaseGrunt1
	waitmovement 0
	msgbox RustboroCity_Text_WaitDontTakeMyGoods, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_RUSTBORO_DEVON_EMPLOYEE, RustboroCity_Movement_EmployeeChaseGrunt2
	waitmovement 0
	fadedefaultbgm
	removeobject LOCALID_RUSTBORO_DEVON_EMPLOYEE
	setobjectxyperm LOCALID_RUSTBORO_DEVON_EMPLOYEE, 30, 10
	clearflag FLAG_HIDE_RUSTBORO_CITY_DEVON_EMPLOYEE_1
	setflag FLAG_DEVON_GOODS_STOLEN
	setvar VAR_RUSTBORO_CITY_STATE, 2
	setvar VAR_RUSTURF_TUNNEL_STATE, 2
	setvar VAR_ROUTE116_STATE, 1
	clearflag FLAG_HIDE_ROUTE_116_MR_BRINEY
	clearflag FLAG_HIDE_RUSTURF_TUNNEL_PEEKO
	clearflag FLAG_HIDE_RUSTURF_TUNNEL_AQUA_GRUNT
	setflag FLAG_HIDE_BRINEYS_HOUSE_MR_BRINEY
	setflag FLAG_HIDE_BRINEYS_HOUSE_PEEKO
	releaseall
	end

@ Unused
RustboroCity_EventScript_ShadyCharacterTookOff::
	msgbox RustboroCity_Text_ShadyCharacterTookOffTowardsTunnel, MSGBOX_DEFAULT
	return

@ Unused
RustboroCity_EventScript_YouGotItThankYou::
	msgbox RustboroCity_Text_YouGotItThankYou, MSGBOX_DEFAULT
	return

@ Unknown, unused employee movements. Based on the differences in movement theyre for approaching an object (probably the player) in different positions
RustboroCity_EventScript_EmployeeApproachUp::
	applymovement LOCALID_RUSTBORO_DEVON_EMPLOYEE, RustboroCity_Movement_EmployeeApproachUp
	waitmovement 0
	return

@ Unused, see above
RustboroCity_EventScript_EmployeeApproachLeft::
	applymovement LOCALID_RUSTBORO_DEVON_EMPLOYEE, RustboroCity_Movement_EmployeeApproachLeft
	waitmovement 0
	return

@ Unused, see above
RustboroCity_EventScript_EmployeeApproachRight::
	applymovement LOCALID_RUSTBORO_DEVON_EMPLOYEE, RustboroCity_Movement_EmployeeApproachRight
	waitmovement 0
	return

@ Unused, see above
RustboroCity_EventScript_EmployeeApproachDown::
	applymovement LOCALID_RUSTBORO_DEVON_EMPLOYEE, RustboroCity_Movement_EmployeeApproachDown
	waitmovement 0
	return

@ Unused, similar movement to the above scripts
RustboroCity_EventScript_EmployeeApproachPlayerFar::
	applymovement LOCALID_RUSTBORO_DEVON_EMPLOYEE, RustboroCity_Movement_EmployeeApproachPlayerFar
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	return

@ Unused
RustboroCity_Movement_GruntEscapeExtended:
	walk_faster_right
	walk_faster_right
	walk_fast_right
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
	walk_fast_up
	walk_fast_up
	walk_fast_up
	walk_fast_up
	step_end

RustboroCity_Movement_GruntEscape:
	walk_faster_right
	walk_faster_right
	walk_fast_right
	walk_fast_right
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
	walk_fast_up
	walk_fast_up
	step_end

RustboroCity_Movement_EmployeeChaseGrunt1:
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_in_place_faster_up
	step_end

RustboroCity_Movement_EmployeeChaseGrunt2:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

@ Functionally unused
RustboroCity_Movement_EmployeeApproachUp:
	walk_down
	walk_right
	walk_right
	step_end

@ Functionally unused
RustboroCity_Movement_EmployeeApproachLeft:
	walk_down
	walk_down
	walk_right
	walk_right
	step_end

@ Functionally unused
RustboroCity_Movement_EmployeeApproachRight:
	walk_down
	walk_down
	walk_right
	walk_right
	step_end

@ Functionally unused
RustboroCity_Movement_EmployeeApproachDown:
	walk_down
	walk_down
	walk_down
	walk_right
	walk_right
	step_end

@ Functionally unused
RustboroCity_Movement_EmployeeApproachPlayerFar:
	walk_down
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_in_place_faster_down
	step_end

RustboroCity_EventScript_DevonEmployee1::
	lock
	faceplayer
	goto_if_set FLAG_RECOVERED_DEVON_GOODS, RustboroCity_EventScript_ReturnGoodsSpokeToEmployee
	msgbox RustboroCity_Text_ShadyCharacterTookOffTowardsTunnel, MSGBOX_DEFAULT
	release
	end

RustboroCity_EventScript_ReturnGoodsSpokeToEmployee::
	waitse
	setvar VAR_TEMP_1, 4
	goto RustboroCity_EventScript_ReturnGoods
	end

RustboroCity_EventScript_HelpGetGoodsTrigger0::
	lockall
	setvar VAR_TEMP_1, 0
	goto RustboroCity_EventScript_EmployeeAskToGetGoods
	end

RustboroCity_EventScript_HelpGetGoodsTrigger1::
	lockall
	setvar VAR_TEMP_1, 1
	goto RustboroCity_EventScript_EmployeeAskToGetGoods
	end

RustboroCity_EventScript_HelpGetGoodsTrigger2::
	lockall
	setvar VAR_TEMP_1, 2
	goto RustboroCity_EventScript_EmployeeAskToGetGoods
	end

RustboroCity_EventScript_HelpGetGoodsTrigger3::
	lockall
	setvar VAR_TEMP_1, 3
	goto RustboroCity_EventScript_EmployeeAskToGetGoods
	end

RustboroCity_EventScript_EmployeeAskToGetGoods::
	call_if_eq VAR_TEMP_1, 0, RustboroCity_EventScript_EmployeeFacePlayerUp1
	call_if_eq VAR_TEMP_1, 1, RustboroCity_EventScript_EmployeeFacePlayerLeft1
	call_if_eq VAR_TEMP_1, 2, RustboroCity_EventScript_EmployeeFacePlayerDown1
	call_if_eq VAR_TEMP_1, 3, RustboroCity_EventScript_EmployeeApproachPlayerDown1
	setflag FLAG_INTERACTED_WITH_DEVON_EMPLOYEE_GOODS_STOLEN
	setvar VAR_RUSTBORO_CITY_STATE, 3
	copyobjectxytoperm LOCALID_RUSTBORO_DEVON_EMPLOYEE
	msgbox RustboroCity_Text_HelpMeIWasRobbed, MSGBOX_DEFAULT
	releaseall
	end

@ The below movement scripts are either partially or fully duplicated by the movement scripts when the player returns the goods
RustboroCity_EventScript_EmployeeFacePlayerUp1::
	applymovement LOCALID_RUSTBORO_DEVON_EMPLOYEE, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_RUSTBORO_DEVON_EMPLOYEE, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_RUSTBORO_DEVON_EMPLOYEE, Common_Movement_Delay48
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	return

RustboroCity_EventScript_EmployeeFacePlayerLeft1::
	applymovement LOCALID_RUSTBORO_DEVON_EMPLOYEE, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_RUSTBORO_DEVON_EMPLOYEE, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_RUSTBORO_DEVON_EMPLOYEE, Common_Movement_Delay48
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_FaceRight
	waitmovement 0
	return

RustboroCity_EventScript_EmployeeFacePlayerDown1::
	applymovement LOCALID_RUSTBORO_DEVON_EMPLOYEE, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_RUSTBORO_DEVON_EMPLOYEE, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_RUSTBORO_DEVON_EMPLOYEE, Common_Movement_Delay48
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	return

RustboroCity_EventScript_EmployeeApproachPlayerDown1::
	applymovement LOCALID_RUSTBORO_DEVON_EMPLOYEE, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_RUSTBORO_DEVON_EMPLOYEE, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_RUSTBORO_DEVON_EMPLOYEE, Common_Movement_Delay48
	waitmovement 0
	applymovement LOCALID_RUSTBORO_DEVON_EMPLOYEE, RustboroCity_Movement_EmployeeApproachPlayerDown
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	return

RustboroCity_Movement_EmployeeApproachPlayerDown:
	walk_down
	step_end

RustboroCity_EventScript_ReturnGoodsTrigger0::
	lockall
	setvar VAR_TEMP_1, 0
	goto RustboroCity_EventScript_ReturnGoods
	end

RustboroCity_EventScript_ReturnGoodsTrigger1::
	lockall
	setvar VAR_TEMP_1, 1
	goto RustboroCity_EventScript_ReturnGoods
	end

RustboroCity_EventScript_ReturnGoodsTrigger2::
	lockall
	setvar VAR_TEMP_1, 2
	goto RustboroCity_EventScript_ReturnGoods
	end

RustboroCity_EventScript_ReturnGoodsTrigger3::
	lockall
	setvar VAR_TEMP_1, 3
	goto RustboroCity_EventScript_ReturnGoods
	end

RustboroCity_EventScript_ReturnGoods::
	call_if_eq VAR_TEMP_1, 0, RustboroCity_EventScript_EmployeeFacePlayerUp2
	call_if_eq VAR_TEMP_1, 1, RustboroCity_EventScript_EmployeeFacePlayerLeft2
	call_if_eq VAR_TEMP_1, 2, RustboroCity_EventScript_EmployeeFacePlayerDown2
	call_if_eq VAR_TEMP_1, 3, RustboroCity_EventScript_EmployeeApproachPlayerDown2
	call_if_eq VAR_TEMP_1, 4, RustboroCity_EventScript_EmployeeFacePlayerRight
	msgbox RustboroCity_Text_YouGotItThankYou, MSGBOX_DEFAULT
	giveitem ITEM_COMMON_TOKEN, 2
	call_if_eq VAR_RESULT, FALSE, RustboroCity_EventScript_BagFull
	msgbox RustboroCity_Text_PleaseComeWithMe, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_RETURNED_DEVON_GOODS
	setflag FLAG_HIDE_RUSTBORO_CITY_DEVON_EMPLOYEE_1
	setvar VAR_RUSTBORO_CITY_STATE, 5
	delay 30
	warp MAP_RUSTBORO_CITY_DEVON_CORP_3F, 2, 2
	waitstate
	releaseall
	end

RustboroCity_EventScript_BagFull::
	msgbox RustboroCity_Text_YoureLoadedWithItems, MSGBOX_DEFAULT
	return

RustboroCity_EventScript_EmployeeFacePlayerUp2::
	applymovement LOCALID_RUSTBORO_DEVON_EMPLOYEE, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_RUSTBORO_DEVON_EMPLOYEE, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_RUSTBORO_DEVON_EMPLOYEE, Common_Movement_Delay48
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	return

RustboroCity_EventScript_EmployeeFacePlayerLeft2::
	applymovement LOCALID_RUSTBORO_DEVON_EMPLOYEE, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_RUSTBORO_DEVON_EMPLOYEE, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_RUSTBORO_DEVON_EMPLOYEE, Common_Movement_Delay48
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_FaceLeft
	waitmovement 0
	return

RustboroCity_EventScript_EmployeeFacePlayerDown2::
	applymovement LOCALID_RUSTBORO_DEVON_EMPLOYEE, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_RUSTBORO_DEVON_EMPLOYEE, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_RUSTBORO_DEVON_EMPLOYEE, Common_Movement_Delay48
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	return

RustboroCity_EventScript_EmployeeApproachPlayerDown2::
	applymovement LOCALID_RUSTBORO_DEVON_EMPLOYEE, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_RUSTBORO_DEVON_EMPLOYEE, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_RUSTBORO_DEVON_EMPLOYEE, Common_Movement_Delay48
	waitmovement 0
	applymovement LOCALID_RUSTBORO_DEVON_EMPLOYEE, RustboroCity_Movement_EmployeeApproachPlayerDown
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	return

RustboroCity_EventScript_EmployeeFacePlayerRight::
	applymovement LOCALID_RUSTBORO_DEVON_EMPLOYEE, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_RUSTBORO_DEVON_EMPLOYEE, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_RUSTBORO_DEVON_EMPLOYEE, Common_Movement_Delay48
	waitmovement 0
	return

RustboroCity_EventScript_Rival::
	lockall
	call_if_unset FLAG_MET_RIVAL_RUSTBORO, RustboroCity_EventScript_PlayRivalMusic
	applymovement LOCALID_RUSTBORO_RIVAL, Common_Movement_FacePlayer
	waitmovement 0
	goto RustboroCity_EventScript_RivalEncounter

RustboroCity_EventScript_PlayRivalMusic::
	checkplayergender
	goto_if_eq VAR_RESULT, MALE, RustboroCity_EventScript_PlayMayMusic
	goto_if_eq VAR_RESULT, FEMALE, RustboroCity_EventScript_PlayBrendanMusic
	return

RustboroCity_EventScript_PlayMayMusic::
	playbgm MUS_ENCOUNTER_MAY, TRUE
	return

RustboroCity_EventScript_PlayBrendanMusic::
	playbgm MUS_ENCOUNTER_BRENDAN, TRUE
	return

RustboroCity_EventScript_RivalTrigger0::
	lockall
	call RustboroCity_EventScript_PlayRivalMusic
	applymovement LOCALID_RUSTBORO_RIVAL, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_RUSTBORO_RIVAL, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_RUSTBORO_RIVAL, Common_Movement_Delay48
	waitmovement 0
	applymovement LOCALID_RUSTBORO_RIVAL, RustboroCity_Movement_RivalApproachPlayer0
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	goto RustboroCity_EventScript_RivalEncounter

RustboroCity_EventScript_RivalTrigger1::
	lockall
	call RustboroCity_EventScript_PlayRivalMusic
	applymovement LOCALID_RUSTBORO_RIVAL, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_RUSTBORO_RIVAL, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_RUSTBORO_RIVAL, Common_Movement_Delay48
	waitmovement 0
	applymovement LOCALID_RUSTBORO_RIVAL, RustboroCity_Movement_RivalApproachPlayer1
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	goto RustboroCity_EventScript_RivalEncounter

RustboroCity_EventScript_RivalTrigger2::
	lockall
	call RustboroCity_EventScript_PlayRivalMusic
	applymovement LOCALID_RUSTBORO_RIVAL, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_RUSTBORO_RIVAL, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_RUSTBORO_RIVAL, Common_Movement_Delay48
	waitmovement 0
	applymovement LOCALID_RUSTBORO_RIVAL, RustboroCity_Movement_RivalApproachPlayer2
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	goto RustboroCity_EventScript_RivalEncounter

RustboroCity_EventScript_RivalTrigger3::
	lockall
	call RustboroCity_EventScript_PlayRivalMusic
	applymovement LOCALID_RUSTBORO_RIVAL, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_RUSTBORO_RIVAL, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_RUSTBORO_RIVAL, Common_Movement_Delay48
	waitmovement 0
	applymovement LOCALID_RUSTBORO_RIVAL, RustboroCity_Movement_RivalApproachPlayer3
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	goto RustboroCity_EventScript_RivalEncounter

RustboroCity_EventScript_RivalTrigger4::
	lockall
	call RustboroCity_EventScript_PlayRivalMusic
	applymovement LOCALID_RUSTBORO_RIVAL, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_RUSTBORO_RIVAL, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_RUSTBORO_RIVAL, Common_Movement_Delay48
	waitmovement 0
	applymovement LOCALID_RUSTBORO_RIVAL, RustboroCity_Movement_RivalApproachPlayer4
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	goto RustboroCity_EventScript_RivalEncounter

RustboroCity_EventScript_RivalTrigger5::
	lockall
	call RustboroCity_EventScript_PlayRivalMusic
	applymovement LOCALID_RUSTBORO_RIVAL, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_RUSTBORO_RIVAL, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_RUSTBORO_RIVAL, Common_Movement_Delay48
	waitmovement 0
	applymovement LOCALID_RUSTBORO_RIVAL, RustboroCity_Movement_RivalApproachPlayer5
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	goto RustboroCity_EventScript_RivalEncounter

RustboroCity_EventScript_RivalTrigger6::
	lockall
	call RustboroCity_EventScript_PlayRivalMusic
	applymovement LOCALID_RUSTBORO_RIVAL, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_RUSTBORO_RIVAL, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_RUSTBORO_RIVAL, Common_Movement_Delay48
	waitmovement 0
	applymovement LOCALID_RUSTBORO_RIVAL, RustboroCity_Movement_RivalApproachPlayer6
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	goto RustboroCity_EventScript_RivalEncounter

RustboroCity_EventScript_RivalTrigger7::
	lockall
	call RustboroCity_EventScript_PlayRivalMusic
	applymovement LOCALID_RUSTBORO_RIVAL, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_RUSTBORO_RIVAL, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_RUSTBORO_RIVAL, Common_Movement_Delay48
	waitmovement 0
	applymovement LOCALID_RUSTBORO_RIVAL, RustboroCity_Movement_RivalApproachPlayer7
	waitmovement 0
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	goto RustboroCity_EventScript_RivalEncounter

RustboroCity_EventScript_RivalEncounter::
	checkplayergender
	goto_if_eq VAR_RESULT, MALE, RustboroCity_EventScript_MayEncounter
	goto_if_eq VAR_RESULT, FEMALE, RustboroCity_EventScript_BrendanEncounter
	end

RustboroCity_EventScript_MayEncounter::
	goto_if_set FLAG_DEFEATED_RIVAL_RUSTBORO, RustboroCity_EventScript_MayBrineyHint
	goto_if_set FLAG_MET_RIVAL_RUSTBORO, RustboroCity_EventScript_MayAskToBattle
	setflag FLAG_MET_RIVAL_RUSTBORO
	msgbox RustboroCity_Text_MayHiLetsRegister, MSGBOX_DEFAULT
	closemessage
	delay 30
	playfanfare MUS_REGISTER_MATCH_CALL
	msgbox RustboroCity_Text_RegisteredMay, MSGBOX_DEFAULT
	waitfanfare
	closemessage
	delay 30
	setflag FLAG_ENABLE_RIVAL_MATCH_CALL
	setvar VAR_RUSTBORO_CITY_STATE, 8
	setvar VAR_ROUTE104_STATE, 2
	setvar VAR_0x8008, 0
	msgbox RustboroCity_Text_MayPassedBrineyWantToBattle, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, RustboroCity_EventScript_BattleMay
	msgbox RustboroCity_Text_MayOhHaventRaisedPokemonEnough, MSGBOX_DEFAULT
	call RustboroCity_EventScript_RestoreBgm
	releaseall
	end

RustboroCity_EventScript_MayAskToBattle::
	setvar VAR_0x8008, 1
	msgbox RustboroCity_Text_MayWantToBattle, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, RustboroCity_EventScript_BattleMay
	msgbox RustboroCity_Text_MayOhHaventRaisedPokemonEnough, MSGBOX_DEFAULT
	releaseall
	end

RustboroCity_EventScript_BattleMay::
	msgbox RustboroCity_Text_MayImNotGoingToLose, MSGBOX_DEFAULT
	switch VAR_STARTER_MON
	case 0, RustboroCity_EventScript_BattleMayTreecko
	case 1, RustboroCity_EventScript_BattleMayTorchic
	case 2, RustboroCity_EventScript_BattleMayMudkip
	end

RustboroCity_EventScript_MayBrineyHint::
	msgbox RustboroCity_Text_MayMrBrineyHint, MSGBOX_DEFAULT
	call_if_eq VAR_0x8008, 0, RustboroCity_EventScript_RestoreBgm
	releaseall
	end

RustboroCity_EventScript_RestoreBgm::
	savebgm MUS_DUMMY
	fadedefaultbgm
	return

RustboroCity_EventScript_BattleMayTreecko::
	trainerbattle_no_intro TRAINER_MAY_RUSTBORO_TREECKO, RustboroCity_Text_MayDefeat
	setflag FLAG_DEFEATED_RIVAL_RUSTBORO
	goto RustboroCity_EventScript_MayBrineyHint
	end

RustboroCity_EventScript_BattleMayTorchic::
	trainerbattle_no_intro TRAINER_MAY_RUSTBORO_TORCHIC, RustboroCity_Text_MayDefeat
	setflag FLAG_DEFEATED_RIVAL_RUSTBORO
	goto RustboroCity_EventScript_MayBrineyHint
	end

RustboroCity_EventScript_BattleMayMudkip::
	trainerbattle_no_intro TRAINER_MAY_RUSTBORO_MUDKIP, RustboroCity_Text_MayDefeat
	setflag FLAG_DEFEATED_RIVAL_RUSTBORO
	goto RustboroCity_EventScript_MayBrineyHint
	end

RustboroCity_EventScript_BrendanEncounter::
	goto_if_set FLAG_DEFEATED_RIVAL_RUSTBORO, RustboroCity_EventScript_BrendanBrineyHint
	goto_if_set FLAG_MET_RIVAL_RUSTBORO, RustboroCity_EventScript_BrendanAskToBattle
	setflag FLAG_MET_RIVAL_RUSTBORO
	msgbox RustboroCity_Text_BrendanHiLetsRegister, MSGBOX_DEFAULT
	closemessage
	delay 30
	playfanfare MUS_REGISTER_MATCH_CALL
	msgbox RustboroCity_Text_RegisteredBrendan, MSGBOX_DEFAULT
	waitfanfare
	closemessage
	delay 30
	setflag FLAG_ENABLE_RIVAL_MATCH_CALL
	setvar VAR_RUSTBORO_CITY_STATE, 8
	setvar VAR_ROUTE104_STATE, 2
	msgbox RustboroCity_Text_BrendanPassedBrineyWantToBattle, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, RustboroCity_EventScript_BattleBrendan
	msgbox RustboroCity_Text_BrendanNoConfidenceInPokemon, MSGBOX_DEFAULT
	call RustboroCity_EventScript_RestoreBgm
	releaseall
	end

RustboroCity_EventScript_BrendanAskToBattle::
	msgbox RustboroCity_Text_BrendanWantToBattle, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, RustboroCity_EventScript_BattleBrendan
	msgbox RustboroCity_Text_BrendanNoConfidenceInPokemon, MSGBOX_DEFAULT
	releaseall
	end

RustboroCity_EventScript_BattleBrendan::
	msgbox RustboroCity_Text_BrendanIWontGoEasy, MSGBOX_DEFAULT
	switch VAR_STARTER_MON
	case 0, RustboroCity_EventScript_BattleBrendanTreecko
	case 1, RustboroCity_EventScript_BattleBrendanTorchic
	case 2, RustboroCity_EventScript_BattleBrendanMudkip
	end

RustboroCity_EventScript_BrendanBrineyHint::
	msgbox RustboroCity_Text_BrendanMrBrineyHint, MSGBOX_DEFAULT
	call_if_eq VAR_0x8008, 0, RustboroCity_EventScript_RestoreBgm
	releaseall
	end

RustboroCity_EventScript_BattleBrendanTreecko::
	trainerbattle_no_intro TRAINER_BRENDAN_RUSTBORO_TREECKO, RustboroCity_Text_BrendanDefeat
	setflag FLAG_DEFEATED_RIVAL_RUSTBORO
	goto RustboroCity_EventScript_BrendanBrineyHint
	end

RustboroCity_EventScript_BattleBrendanTorchic::
	trainerbattle_no_intro TRAINER_BRENDAN_RUSTBORO_TORCHIC, RustboroCity_Text_BrendanDefeat
	setflag FLAG_DEFEATED_RIVAL_RUSTBORO
	goto RustboroCity_EventScript_BrendanBrineyHint
	end

RustboroCity_EventScript_BattleBrendanMudkip::
	trainerbattle_no_intro TRAINER_BRENDAN_RUSTBORO_MUDKIP, RustboroCity_Text_BrendanDefeat
	setflag FLAG_DEFEATED_RIVAL_RUSTBORO
	goto RustboroCity_EventScript_BrendanBrineyHint
	end

RustboroCity_Movement_RivalApproachPlayer0:
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_down
	step_end

RustboroCity_Movement_RivalApproachPlayer1:
	walk_down
	walk_left
	walk_left
	walk_left
	walk_down
	step_end

RustboroCity_Movement_RivalApproachPlayer2:
	walk_down
	walk_left
	walk_left
	walk_down
	step_end

RustboroCity_Movement_RivalApproachPlayer3:
	walk_down
	walk_left
	walk_down
	step_end

RustboroCity_Movement_RivalApproachPlayer4:
	walk_down
	walk_down
	step_end

RustboroCity_Movement_RivalApproachPlayer5:
	walk_down
	walk_right
	walk_down
	step_end

RustboroCity_Movement_RivalApproachPlayer6:
	walk_down
	walk_right
	walk_right
	walk_down
	step_end

RustboroCity_Movement_RivalApproachPlayer7:
	walk_down
	walk_right
	walk_right
	walk_right
	walk_down
	step_end

RustboroCity_EventScript_Boy1::
	msgbox RustboroCity_Text_YouCanHave2On2Battle, MSGBOX_NPC
	end

RustboroCity_Text_WeShortenItToDevon:
	.string "The DEVON CORPORATION…\n"
	.string "We all just shorten it to DEVON.\p"
	.string "That company makes all sorts of\n"
	.string "convenient products.$"

RustboroCity_Text_SneakyLookingManWentAroundCorner:
	.string "Hm? A sneaky-looking man?\p"
	.string "Come to think of it, yes, a shady-\n"
	.string "looking guy went around the corner.$"

RustboroCity_Text_HaveYouChallengedGym:
	.string "Have you taken the POKéMON GYM\n"
	.string "challenge?\p"
	.string "When you get that shiny GYM BADGE\n"
	.string "in hand, I guess TRAINERS begin to\l"
	.string "realize what is required of them.$"

RustboroCity_Text_HeyThatsRustborosGymBadge:
	.string "Hey, that's RUSTBORO's GYM BADGE!\p"
	.string "Out of all the POKéMON GYM BADGES,\n"
	.string "RUSTBORO's is the coolest, I'd say.$"

RustboroCity_Text_YoureNewAroundHere:
	.string "Oh? Who might you be?\n"
	.string "You're a new face around these parts.\p"
	.string "Have you just transferred into the\n"
	.string "POKéMON TRAINER'S SCHOOL?$"

RustboroCity_Text_GymLeaderIsntEasyWithFire:
	.string "I challenged the GYM LEADER, but…\p"
	.string "It's not going to be easy winning with\n"
	.string "my FIRE-type POKéMON…\p"
	.string "FIRE-type POKéMON don't match up\n"
	.string "well against ROCK-type POKéMON…$"

RustboroCity_Text_MrBrineyWalksInTheTunnel:
	.string "The old sailor MR. BRINEY lives in\n"
	.string "a cottage by the sea.\p"
	.string "He goes for walks in the tunnel every\n"
	.string "so often.$"

RustboroCity_Text_MrBrineyLovesPeeko:
	.string "The old sailor MR. BRINEY lives in\n"
	.string "a cottage by the sea.\p"
	.string "He said he was going shopping in\n"
	.string "SLATEPORT for his pet, PEEKO.\p"
	.string "That old sea dog, he must really love\n"
	.string "that PEEKO.$"

RustboroCity_Text_WowYouHavePokemon:
	.string "Wow, you have POKéMON with you, too.\p"
	.string "When I get bigger, I'm going to go\n"
	.string "places with POKéMON, too.$"

RustboroCity_Text_CatchRarePokemonIfIGoToSchool:
	.string "POKéMON TRAINER'S SCHOOL!\p"
	.string "If I go to this school, will I\n"
	.string "find rare POKéMON easily?$"

@ Immersion texts (5 Dec 2026). Text audit: every page at most
@ 2 lines, every line at most 34 chars, \p after every 2 lines,
@ no em dashes in any .string block. Rival naming is gender
@ branched (May for boy players, Brendan for girl players).
RustboroCity_Text_FatManBreakIn:
	.string "Did you hear? Someone broke into\n"
	.string "PROF. BIRCH's lab!\p"
	.string "Everyone in town is talking.$"

RustboroCity_Text_DevonEmployee2BreakIn:
	.string "Heard about the lab break-in?\p"
	.string "DEVON's doubling the night guard.$"

RustboroCity_Text_DevonEmployee2Badge:
	.string "You beat ROXANNE? DEVON's hiring\n"
	.string "TRAINERS like you.\p"
	.string "Ask at the front desk.$"

RustboroCity_Text_WomanBadge:
	.string "ROXANNE lost? The whole town's\n"
	.string "talking!\p"
	.string "They say the winner came from\n"
	.string "LITTLEROOT.$"

RustboroCity_Text_TwinMay:
	.string "My brother saw MAY battle once!\p"
	.string "She won with just one POKéMON!$"

RustboroCity_Text_TwinBrendan:
	.string "My brother saw BRENDAN battle!\p"
	.string "He won with just one POKéMON!$"

RustboroCity_Text_NinjaBoyAgain:
	.string "Wait. If POKé BALLS don't work...\p"
	.string "How do you get POKéMON? Oh. EGGS!$"

RustboroCity_Text_NoticeBoard:
	.string "DEVON NOTICE\p"
	.string "Rare EGGS are going missing\n"
	.string "across HOENN.\p"
	.string "Report anything strange to\n"
	.string "DEVON.$"

RustboroCity_Text_PokemonCanChangeLookFromExp:
	.string "A POKéMON can change\n"
	.string "the way it looks.\p"
	.string "If it holds a stone crafted\n"
	.string "from SHARDS, it evolves!$"

RustboroCity_Text_PokemonChangeShape:
	.string "A POKéMON changes shape?\n"
	.string "If one did that, I would be shocked!$"

RustboroCity_Text_TradePokemonGrowFast:
	.string "A POKéMON you get in a trade from\n"
	.string "someone grows fast.\p"
	.string "But if you don't have certain GYM\n"
	.string "BADGES, it may not obey you…$"

RustboroCity_Text_OutOfTheWay:
	.string "Get out!\n"
	.string "Out of the way!$"

RustboroCity_Text_WaitDontTakeMyGoods:
	.string "Wait! Pleeeaaase!\p"
	.string "Don't take my GOODS!$"

RustboroCity_Text_HelpMeIWasRobbed:
	.string "Oh, it's you!\p"
	.string "You're that fantastic TRAINER who\n"
	.string "helped me in PETALBURG WOODS!\p"
	.string "Help me! I was robbed by TEAM AQUA!\n"
	.string "I have to get the DEVON GOODS back!\p"
	.string "If I don't…\n"
	.string "I'm going to be in serious trouble.$"

RustboroCity_Text_ShadyCharacterTookOffTowardsTunnel:
	.string "That shady character, I think he took\n"
	.string "off towards the tunnel over there.$"

RustboroCity_Text_YouGotItThankYou:
	.string "You got them back!\n"
	.string "You're a great TRAINER!\p"
	.string "Take these TOKENS for it.$"

RustboroCity_Text_YoureLoadedWithItems:
	.string "You're loaded with items.\n"
	.string "I can't give you these TOKENS.$"

RustboroCity_Text_PleaseComeWithMe:
	.string "Excuse me, please!\n"
	.string "Please come with me!$"

RustboroCity_Text_MayHiLetsRegister:
	.string "MAY: Oh, hi, {PLAYER}{KUN}!\p"
	.string "You had a MATCH CALL feature put\n"
	.string "on your POKéNAV!\p"
	.string "Let's register each other so we can\n"
	.string "contact one another anytime!\p"
	.string "… … … … … …$"

RustboroCity_Text_RegisteredMay:
	.string "Registered MAY\n"
	.string "in the POKéNAV.$"

RustboroCity_Text_MayPassedBrineyWantToBattle:
	.string "MAY: Oh, by the way, I passed\n"
	.string "MR. BRINEY in PETALBURG WOODS.\p"
	.string "I guess he's on his way home to his\n"
	.string "cottage by the sea.\p"
	.string "How's your POKéDEX coming along,\n"
	.string "{PLAYER}{KUN}? Mine's looking pretty decent!\p"
	.string "So…\n"
	.string "How about a little battle?$"

RustboroCity_Text_MayOhHaventRaisedPokemonEnough:
	.string "MAY: Oh, what's the matter?\p"
	.string "Haven't you caught or raised your\n"
	.string "POKéMON very much?\p"
	.string "That's not very good for a TRAINER!$"

RustboroCity_Text_MayWantToBattle:
	.string "MAY: So, what do you think?\n"
	.string "How about a little battle here?$"

RustboroCity_Text_MayImNotGoingToLose:
	.string "MAY: You just became a TRAINER,\n"
	.string "{PLAYER}{KUN}. I'm not going to lose!$"

RustboroCity_Text_MayDefeat:
	.string "Yikes!\n"
	.string "You're better than I expected!$"

RustboroCity_Text_MayMrBrineyHint:
	.string "MAY: Oh, by the way, MR. BRINEY, who\n"
	.string "I just passed…\p"
	.string "{PLAYER}{KUN}, you just moved here so you\n"
	.string "might not know this, but MR. BRINEY\l"
	.string "was once a revered seafarer.$"

RustboroCity_Text_BrendanHiLetsRegister:
	.string "BRENDAN: Oh, hey, {PLAYER}!\p"
	.string "You had a MATCH CALL feature put\n"
	.string "on your POKéNAV! Cool!\p"
	.string "Let's register each other so we can\n"
	.string "get in touch anytime!\p"
	.string "… … … … … …$"

RustboroCity_Text_RegisteredBrendan:
	.string "Registered BRENDAN\n"
	.string "in the POKéNAV.$"

RustboroCity_Text_BrendanPassedBrineyWantToBattle:
	.string "BRENDAN: By the way, {PLAYER}, I walked\n"
	.string "by MR. BRINEY in PETALBURG WOODS.\p"
	.string "I bet he was on his way home to his\n"
	.string "cottage by the sea.\p"
	.string "{PLAYER}, how's your POKéDEX?\n"
	.string "Have you filled in any pages yet?\p"
	.string "Mine rules.\p"
	.string "Want to have a battle to test how\n"
	.string "far you've progressed?$"

RustboroCity_Text_BrendanNoConfidenceInPokemon:
	.string "BRENDAN: What's the matter? Don't have\n"
	.string "any confidence in your POKéMON?$"

RustboroCity_Text_BrendanWantToBattle:
	.string "BRENDAN: What's up?\n"
	.string "Want to have a battle with me?$"

RustboroCity_Text_BrendanIWontGoEasy:
	.string "BRENDAN: I know you just became\n"
	.string "a TRAINER, but I won't go easy!$"

RustboroCity_Text_BrendanDefeat:
	.string "Hmm…\n"
	.string "You're pretty good.$"

RustboroCity_Text_BrendanMrBrineyHint:
	.string "BRENDAN: By the way, you know\n"
	.string "MR. BRINEY? The guy I just passed?\p"
	.string "I bet you didn't know this, since you\n"
	.string "just moved here, {PLAYER}, but\l"
	.string "MR. BRINEY was once a great sailor.$"

RustboroCity_Text_TunnelNearingCompletion:
	.string "“Timesaving tunnel nearing\n"
	.string "completion!”\p"
	.string "…Is what it says on the sign, but\n"
	.string "there's also a big “X” splashed\l"
	.string "across it in red paint…$"

RustboroCity_Text_DevonCorpSign:
	.string "DEVON CORPORATION\p"
	.string "“For all your living needs, we make\n"
	.string "it all.”$"

RustboroCity_Text_GymSign:
	.string "RUSTBORO CITY POKéMON GYM\n"
	.string "LEADER: ROXANNE\p"
	.string "“The ROCK-loving honors student!”$"

RustboroCity_Text_DevonCorpBranchOfficeSign:
	.string "DEVON CORP. BRANCH OFFICE\p"
	.string "“Access limited to DEVON employees\n"
	.string "and authorized personnel.”$"

RustboroCity_Text_CitySign:
	.string "RUSTBORO CITY\p"
	.string "“The city probing the integration of\n"
	.string "nature and science.”$"

RustboroCity_Text_TrainersSchoolSign:
	.string "POKéMON TRAINER'S SCHOOL\p"
	.string "“We'll teach you anything about\n"
	.string "POKéMON!”$"

RustboroCity_Text_CuttersHouse:
	.string "CUTTER'S HOUSE$"

RustboroCity_Text_DevelopedNewPokenavFeature:
	.string "I've been developing an added feature\n"
	.string "for the POKéNAV…\p"
	.string "And it turned out great!\p"
	.string "{PLAYER}, may I see that POKéNAV?\n"
	.string "The one our PRESIDENT gave you?$"

RustboroCity_Text_AddedMatchCallPleaseCallMrStone:
	.string "There! MATCH CALL is on your\n"
	.string "POKéNAV now.\p"
	.string "Give the PRESIDENT a ring.$"

RustboroCity_Text_IdBetterGetBackToWork:
	.string "Okay, I'd better get back to work.\n"
	.string "Please take care, {PLAYER}!$"

RustboroCity_Text_YouCanHave2On2Battle:
	.string "Did you know this?\p"
	.string "You can have a 2-on-2 battle even\n"
	.string "if you're not with another TRAINER.\p"
	.string "If you catch the eyes of two TRAINERS\n"
	.string "when you have two or more POKéMON,\l"
	.string "they'll both challenge you.\p"
	.string "Don't you think it'd be cool if you\n"
	.string "could beat two TRAINERS by yourself?$"

@ ===========================================================================
@ QUEST 4 - THE FOSSIL THIEF (Rustboro, gym-locked behind FLAG_BADGE01_GET)
@ ===========================================================================
@ A fossil has gone missing from the Devon display. The player tails the
@ suspect through town to a back alley, where he is handing it to a
@ stranger in a dark coat. The player scares him off and recovers it.
@ The stranger is never named and never explains anything. One-time.
@
@ State var: VAR_RUSTBORO_FOSSIL_QUEST (coordinator: define as 0x411E in
@ vars.h - verified free 3 Dec 2026: VARS_END is 0x411A, 0x411B-0x411E
@ are all unused. Stages: 0 not offered (locked before the badge),
@ 1 active (tail not yet done), 2 fossil recovered (ready to hand in),
@ 3 done.
@
@ NPCs (coordinator: add these three defines to map_event_ids.h -
@ Rustboro objects are numbered 1-based by map.json order, Boy1 is 16,
@ so the three appended objects are 17/18/19):
@   LOCALID_RUSTBORO_FOSSIL_GIVER    17 - Devon employee at (13,16),
@     on the plaza in front of Devon Corp, facing south. Always present.
@   LOCALID_RUSTBORO_FOSSIL_SUSPECT  18 - shady man at (14,17), hidden
@     by FLAG_HIDE_RUSTBORO_CITY_FOSSIL_SUSPECT until the quest is
@     accepted; then he walks the tail path below to the alley.
@   LOCALID_RUSTBORO_FOSSIL_STRANGER 19 - dark-coated man at (30,18),
@     hidden by FLAG_HIDE_RUSTBORO_CITY_FOSSIL_STRANGER; only ever
@     added during the alley scene, then removed again.
@ (Coordinator: add both hide flags to flags.h - suspect 0x2D9,
@ replacing FLAG_UNUSED_0x2D9, stranger 0x264, replacing
@ FLAG_UNUSED_0x264; both verified unused by grep 3 Dec 2026.)
@
@ The display: a bg sign event at (10,15), the Devon wall just west of
@ the door. It shows the empty case (or the fossil back in its case
@ once the quest is done). The giver stands at (13,16), so the case
@ is readable from (10,16) without the giver in the way.
@
@ The tail: on accept the suspect appears at (14,17), shows a "!"
@ bubble, then walks his fixed path while the player stays FREE -
@ the walk is queued with applymovement and NO waitmovement, then the
@ giver script releases. Every path tile was verified walkable from
@ data/layouts/RustboroCity/map.bin (collision bits 0, behaviour
@ MB_NORMAL, elevation 3):
@   (14,17) start -> (14,18) -> (13,18) -> (13,19) -> (13,20) ->
@   (13,21) -> (14,21) -> ... east along the y=21 road ... -> (30,21)
@   -> (30,20) -> (30,19) -> (30,18) -> (30,17) end.
@ The path deliberately avoids the blocked tiles on the y=20 road
@ (14,20) and (17,20) and the blocked (16,19)/(17,19). It crosses
@ the vanilla stolen-goods trigger at (23,21): that trigger only
@ fires while VAR_RUSTBORO_CITY_STATE == 1, and the giver refuses
@ the quest while the state is 1 (see the FossilGiver guard), so
@ the tail can never run during the stolen-goods window.
@ If the player talks to the suspect mid-path he just says to keep
@ away; the walk may stall while blocked but never breaks, and the
@ alley scene re-positions him anyway, so the quest can never strand.
@ If the player leaves the map mid-tail and returns, the suspect is
@ back at (14,17) (his permanent position) - he waits there with the
@ same line until the player goes to the alley.
@
@ The alley: the 1-wide gap between the Gym (west wall x=25-29,
@ y=16-19) and House1 (east wall x=31-35, y=16-19) - column x=30,
@ y=14-20, all verified walkable. No vanilla object, warp, trigger
@ or bg event touches x=30, y=15-19. Trigger tile (30,15) is the
@ north mouth of the gap, one tile in from the y=14 road. The
@ handoff is staged at (30,17) suspect / (30,18) stranger, player
@ stepping in from (30,15) to (30,16). Stranger exits south then
@ east: (30,19) (30,20) (31,20) (32,20) (33,20) (34,20) (35,20),
@ then removed. Suspect flees south: (30,18) (30,19) (30,20) (30,21)
@ (30,22), then removed. All exit tiles verified walkable.
@ The player can only reach the trigger from the north mouth; coming
@ up from the south the suspect blocks the gap, and the player loops
@ around via the main road (x=21-23) to the north mouth.
@
@ Marker: pulsing "!" / "?" on the giver, same 120-frame pattern as
@ Oldale (VAR_TEMP_3 gate, VAR_TEMP_4 counter, reset in
@ OnTransition above). "!" only when var == 0 AND FLAG_BADGE01_GET
@ is set; "?" when var == 2; nothing otherwise. The marker entry is
@ SECOND in the OnFrame table so the vanilla ScientistAddMatchCall
@ entry (VAR_RUSTBORO_CITY_STATE == 6) still takes priority.
@
@ Reward: 1 UNCOMMON TOKEN + 2 COMMON TOKENS (bag checked first,
@ same pattern as the Oldale vanished-egg hand-in). The fossil
@ itself is text only - no key item is given.
@ No villain talk, no trainer battles.
@ ===========================================================================

RustboroCity_EventScript_FossilGiver::
	lock
	faceplayer
	goto_if_eq VAR_RUSTBORO_FOSSIL_QUEST, 2, RustboroCity_EventScript_FossilHandIn
	goto_if_eq VAR_RUSTBORO_FOSSIL_QUEST, 1, RustboroCity_EventScript_FossilReminder
	goto_if_eq VAR_RUSTBORO_FOSSIL_QUEST, 3, RustboroCity_EventScript_FossilDone
	@ State 1 is the stolen-goods window (badge beaten, goods
	@ not yet returned): the fossil tail crosses the stolen-goods
	@ trigger at (23,21), so refuse the quest until the robbery
	@ is resolved. Reuses the "Come back after the GYM." line.
	goto_if_eq VAR_RUSTBORO_CITY_STATE, 1, RustboroCity_EventScript_FossilNotYet
	goto_if_unset FLAG_BADGE01_GET, RustboroCity_EventScript_FossilNotYet
	msgbox RustboroCity_Text_FossilOffer, MSGBOX_DEFAULT
	closemessage
	msgbox RustboroCity_Text_FossilOfferAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, RustboroCity_EventScript_FossilDecline
	setvar VAR_RUSTBORO_FOSSIL_QUEST, 1
	msgbox RustboroCity_Text_FossilAccepted, MSGBOX_DEFAULT
	closemessage
	clearflag FLAG_HIDE_RUSTBORO_CITY_FOSSIL_SUSPECT
	addobject LOCALID_RUSTBORO_FOSSIL_SUSPECT
	applymovement LOCALID_RUSTBORO_FOSSIL_SUSPECT, Common_Movement_FacePlayer
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_RUSTBORO_FOSSIL_SUSPECT, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_RUSTBORO_FOSSIL_SUSPECT, Common_Movement_Delay48
	waitmovement 0
	applymovement LOCALID_RUSTBORO_FOSSIL_SUSPECT, RustboroCity_Movement_FossilSuspectTail
	release
	end

RustboroCity_EventScript_FossilNotYet::
	msgbox RustboroCity_Text_FossilNotYet, MSGBOX_DEFAULT
	release
	end

RustboroCity_EventScript_FossilDecline::
	msgbox RustboroCity_Text_FossilDecline, MSGBOX_DEFAULT
	release
	end

RustboroCity_EventScript_FossilReminder::
	msgbox RustboroCity_Text_FossilReminder, MSGBOX_DEFAULT
	release
	end

RustboroCity_EventScript_FossilDone::
	msgbox RustboroCity_Text_FossilDone, MSGBOX_DEFAULT
	release
	end

RustboroCity_EventScript_FossilHandIn::
	msgbox RustboroCity_Text_FossilHandIn, MSGBOX_DEFAULT
	closemessage
	@ Bag space for BOTH rewards is checked before anything is
	@ given, so a full bag keeps the quest ready (var stays 2).
	checkitemspace ITEM_UNCOMMON_TOKEN
	goto_if_eq VAR_RESULT, FALSE, RustboroCity_EventScript_FossilNoRoom
	checkitemspace ITEM_COMMON_TOKEN, 2
	goto_if_eq VAR_RESULT, FALSE, RustboroCity_EventScript_FossilNoRoom
	msgbox RustboroCity_Text_FossilReward, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_UNCOMMON_TOKEN
	giveitem ITEM_COMMON_TOKEN, 2
	setvar VAR_RUSTBORO_FOSSIL_QUEST, 3
	release
	end

RustboroCity_EventScript_FossilNoRoom::
	msgbox RustboroCity_Text_FossilNoRoom, MSGBOX_DEFAULT
	release
	end

RustboroCity_EventScript_FossilSuspect::
	lock
	faceplayer
	msgbox RustboroCity_Text_FossilSuspect, MSGBOX_DEFAULT
	release
	end

RustboroCity_EventScript_FossilDisplay::
	goto_if_eq VAR_RUSTBORO_FOSSIL_QUEST, 3, RustboroCity_EventScript_FossilDisplayDone
	msgbox RustboroCity_Text_FossilDisplayEmpty, MSGBOX_SIGN
	end

RustboroCity_EventScript_FossilDisplayDone::
	msgbox RustboroCity_Text_FossilDisplayDone, MSGBOX_SIGN
	end

@ The alley handoff. Fires when the player steps on (30,15) with
@ the quest active. lockall ONLY for this scene - the tail itself
@ never locks the player. The suspect is re-positioned here so the
@ scene works even if his walk was interrupted or the player ran
@ ahead of him.
RustboroCity_EventScript_FossilAlleyTrigger::
	lockall
	setobjectxyperm LOCALID_RUSTBORO_FOSSIL_SUSPECT, 30, 17
	setobjectxyperm LOCALID_RUSTBORO_FOSSIL_STRANGER, 30, 18
	clearflag FLAG_HIDE_RUSTBORO_CITY_FOSSIL_STRANGER
	addobject LOCALID_RUSTBORO_FOSSIL_STRANGER
	applymovement LOCALID_RUSTBORO_FOSSIL_SUSPECT, Common_Movement_WalkInPlaceFasterDown
	applymovement LOCALID_RUSTBORO_FOSSIL_STRANGER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	delay 30
	msgbox RustboroCity_Text_FossilAlleySuspect, MSGBOX_DEFAULT
	closemessage
	msgbox RustboroCity_Text_FossilAlleyStranger, MSGBOX_DEFAULT
	closemessage
	delay 20
	applymovement LOCALID_PLAYER, RustboroCity_Movement_FossilPlayerStepIn
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_RUSTBORO_FOSSIL_SUSPECT, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_RUSTBORO_FOSSIL_SUSPECT, Common_Movement_Delay48
	waitmovement 0
	msgbox RustboroCity_Text_FossilAlleySpotted, MSGBOX_DEFAULT
	closemessage
	@ The stranger says nothing more. He just slips away, south
	@ out of the alley and east along the road, then he is gone.
	applymovement LOCALID_RUSTBORO_FOSSIL_STRANGER, RustboroCity_Movement_FossilStrangerExit
	waitmovement 0
	removeobject LOCALID_RUSTBORO_FOSSIL_STRANGER
	setflag FLAG_HIDE_RUSTBORO_CITY_FOSSIL_STRANGER
	msgbox RustboroCity_Text_FossilAlleyFlee, MSGBOX_DEFAULT
	closemessage
	playse SE_FLEE
	applymovement LOCALID_RUSTBORO_FOSSIL_SUSPECT, RustboroCity_Movement_FossilSuspectFlee
	waitmovement 0
	removeobject LOCALID_RUSTBORO_FOSSIL_SUSPECT
	setflag FLAG_HIDE_RUSTBORO_CITY_FOSSIL_SUSPECT
	msgbox RustboroCity_Text_FossilRecovered, MSGBOX_DEFAULT
	closemessage
	setvar VAR_RUSTBORO_FOSSIL_QUEST, 2
	releaseall
	end

RustboroCity_Movement_FossilSuspectTail:
	walk_down
	walk_left
	walk_down
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

RustboroCity_Movement_FossilPlayerStepIn:
	walk_down
	walk_in_place_faster_down
	step_end

RustboroCity_Movement_FossilStrangerExit:
	walk_fast_down
	walk_fast_down
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	walk_fast_right
	step_end

RustboroCity_Movement_FossilSuspectFlee:
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	step_end

@ Quest marker - one OnFrame script, same 120-frame pulse as Oldale.
@ The bubble lasts about 1 second, so it is re-shown every 120
@ frames while the quest state warrants it. "!" when the quest is
@ available (var 0 AND the Roxanne badge is held), "?" when the
@ fossil is recovered and ready to hand in (var 2), nothing
@ otherwise - in particular nothing before the badge.
@ NOTE (5 Dec 2026): this marker used to pulse every 120 frames, but an
@ OnFrame entry that matches every frame eats ALL player input (the engine
@ checks TryRunOnFrameMapScript before Start/movement), soft-locking the
@ game on map entry. It is now one-shot per entry: it sets VAR_TEMP_3 to 1
@ on its first run so the entry stops matching. The bubble shows once when
@ the player walks in; the quest log is the persistent record.
RustboroCity_EventScript_FossilQuestMarker::
	setvar VAR_TEMP_3, 1
	@ Blue-screen fix (same as the lab Birch crash): the giver
	@ can sit outside the engine's object-spawn view on entry,
	@ so force-spawn him before any bubble. addobject is a
	@ no-op if he is already there.
	addobject LOCALID_RUSTBORO_FOSSIL_GIVER
	goto_if_eq VAR_RUSTBORO_FOSSIL_QUEST, 2, RustboroCity_EventScript_FossilQuestMarkerQuestion
	goto_if_eq VAR_RUSTBORO_FOSSIL_QUEST, 0, RustboroCity_EventScript_FossilQuestMarkerCheckBadge
	goto RustboroCity_EventScript_FossilQuestMarkerEnd

RustboroCity_EventScript_FossilQuestMarkerCheckBadge::
	goto_if_unset FLAG_BADGE01_GET, RustboroCity_EventScript_FossilQuestMarkerEnd
	applymovement LOCALID_RUSTBORO_FOSSIL_GIVER, Common_Movement_ExclamationMark
	end

RustboroCity_EventScript_FossilQuestMarkerQuestion::
	applymovement LOCALID_RUSTBORO_FOSSIL_GIVER, Common_Movement_QuestionMark
	end

RustboroCity_EventScript_FossilQuestMarkerEnd::
	end

RustboroCity_Text_FossilNotYet:
	.string "Sorry, I'm tied up now.\n"
	.string "Come back after the GYM.$"

RustboroCity_Text_FossilOffer:
	.string "A FOSSIL went missing\n"
	.string "from our display case.\p"
	.string "I saw the man who took\n"
	.string "it. He's still in town.$"

RustboroCity_Text_FossilOfferAsk:
	.string "Please, follow him and\n"
	.string "get it back for me?$"

RustboroCity_Text_FossilAccepted:
	.string "Thank you! There he is.\n"
	.string "Don't let him see you.$"

RustboroCity_Text_FossilDecline:
	.string "I see. I'll have to find\n"
	.string "someone else, then.$"

RustboroCity_Text_FossilReminder:
	.string "Follow him, but don't\n"
	.string "let him spot you.$"

RustboroCity_Text_FossilDone:
	.string "Thanks to you, the FOSSIL\n"
	.string "is safe in its case.$"

RustboroCity_Text_FossilHandIn:
	.string "You got it back!\n"
	.string "My FOSSIL! Thank you!$"

RustboroCity_Text_FossilReward:
	.string "Here - take these TOKENS.\n"
	.string "You've earned them.$"

RustboroCity_Text_FossilNoRoom:
	.string "Your Bag is full!\n"
	.string "Make some room first.$"

RustboroCity_Text_FossilSuspect:
	.string "Hey! Keep your distance.\n"
	.string "I'm just out for a walk.$"

RustboroCity_Text_FossilDisplayEmpty:
	.string "The display case is empty.\n"
	.string "A small card reads: FOSSIL.$"

RustboroCity_Text_FossilDisplayDone:
	.string "The FOSSIL sits in its\n"
	.string "case, safe and sound.$"

RustboroCity_Text_FossilAlleySuspect:
	.string "Here it is.\n"
	.string "Just like we agreed.$"

RustboroCity_Text_FossilAlleyStranger:
	.string "…$"

RustboroCity_Text_FossilAlleySpotted:
	.string "You! How did you find\n"
	.string "me? Stay back!$"

RustboroCity_Text_FossilAlleyFlee:
	.string "Fine! Take it! Just\n"
	.string "leave me alone!$"

RustboroCity_Text_FossilRecovered:
	.string "You picked up the FOSSIL.\n"
	.string "It's safe now.$"

@ ---------------------------------------------------------------------------
@ Egg Drop hack: the May break-in summons (the Eclipse reveal, Option C).
@ After the first gym badge (Roxanne), a Devon scientist catches the
@ player as they leave the gym and tells them Birch needs them at
@ the lab — he thinks he has fixed the POKéDEX. That summons arms
@ the lab scene (VAR_MAY_BREAKIN_STATE 0 -> 1).
@ Trigger net: four coord triggers around the gym exit — (26,20),
@ (27,20), (28,20) and (27,21) — all gated on VAR_MAY_BREAKIN_STATE
@ == 0. The player lands on (27,20) when they exit the gym, and must
@ step on one of the four tiles to leave the gym area, so the summons
@ cannot be missed. Before the badge the script ends silently (the
@ trigger still fires while the state is 0, but the badge check runs
@ before any lock is taken, so there is no visible hitch). Once the
@ state is 1 the triggers stop matching, so it can never re-fire.
@ The scientist starts at (22,21), hurries east to (26,21), delivers
@ the summons, then hurries back west and is hidden again. All tiles
@ are the walkable gym-forecourt path (0x32F9 in the layout).
@ ---------------------------------------------------------------------------
RustboroCity_EventScript_MaySummonsTrigger::
	goto_if_unset FLAG_BADGE01_GET, RustboroCity_EventScript_MaySummonsTriggerEnd
	lockall
	@ The scientist hurries in from the west and catches the player.
	addobject LOCALID_RUSTBORO_MAY_SCIENTIST
	applymovement LOCALID_RUSTBORO_MAY_SCIENTIST, RustboroCity_Movement_MayScientistApproach
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_RUSTBORO_MAY_SCIENTIST, Common_Movement_ExclamationMark
	waitmovement 0
	delay 20
	applymovement LOCALID_RUSTBORO_MAY_SCIENTIST, Common_Movement_FacePlayer
	waitmovement 0
	msgbox RustboroCity_Text_MaySummons, MSGBOX_DEFAULT
	closemessage
	@ He hurries off back west.
	applymovement LOCALID_RUSTBORO_MAY_SCIENTIST, RustboroCity_Movement_MayScientistLeave
	waitmovement 0
	removeobject LOCALID_RUSTBORO_MAY_SCIENTIST
	setflag FLAG_HIDE_RUSTBORO_MAY_SCIENTIST
	setflag FLAG_MAY_SUMMONS_DONE
	setvar VAR_MAY_BREAKIN_STATE, 1
	releaseall
	end
RustboroCity_EventScript_MaySummonsTriggerEnd:
	end

@ The scientist's talk script. He is hidden until the trigger
@ fires and hidden again right after, so this is a safety net —
@ if the player somehow talks to him while he is visible, they
@ get the summons the same way.
RustboroCity_EventScript_MayScientistTalk::
	lock
	faceplayer
	msgbox RustboroCity_Text_MaySummons, MSGBOX_DEFAULT
	closemessage
	removeobject LOCALID_RUSTBORO_MAY_SCIENTIST
	setflag FLAG_HIDE_RUSTBORO_MAY_SCIENTIST
	setflag FLAG_MAY_SUMMONS_DONE
	setvar VAR_MAY_BREAKIN_STATE, 1
	release
	end

RustboroCity_Movement_MayScientistApproach:
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

RustboroCity_Movement_MayScientistLeave:
	walk_left
	walk_left
	walk_left
	walk_left
	step_end

RustboroCity_Text_MaySummons:
	.string "There you are! PROF. BIRCH\n"
	.string "needs you at the lab.\p"
	.string "He says he's finally fixed\n"
	.string "the POKéDEX.$"
