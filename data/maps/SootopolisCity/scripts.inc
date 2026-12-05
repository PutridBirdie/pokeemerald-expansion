SootopolisCity_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, SootopolisCity_OnLoad
	map_script MAP_SCRIPT_ON_TRANSITION, SootopolisCity_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, SootopolisCity_OnResume
	map_script MAP_SCRIPT_ON_FRAME_TABLE, SootopolisCity_OnFrame
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, SootopolisCity_OnWarp
	.byte 0

SootopolisCity_OnLoad:
	call_if_unset FLAG_SOOTOPOLIS_ARCHIE_MAXIE_LEAVE, SootopolisCity_EventScript_LockGymDoor
	goto_if_unset FLAG_KYOGRE_ESCAPED_SEAFLOOR_CAVERN, SootopolisCity_EventScript_LegendariesNotArrived
	call_if_unset FLAG_SOOTOPOLIS_ARCHIE_MAXIE_LEAVE, SootopolisCity_EventScript_LockHouseDoors
	end

SootopolisCity_EventScript_LegendariesNotArrived::
	end

SootopolisCity_EventScript_LockHouseDoors::
	setmetatile 9, 6, METATILE_Sootopolis_Door_Closed, TRUE
	setmetatile 9, 17, METATILE_Sootopolis_Door_Closed, TRUE
	setmetatile 9, 26, METATILE_Sootopolis_Door_Closed, TRUE
	setmetatile 44, 17, METATILE_Sootopolis_Door_Closed, TRUE
	setmetatile 8, 35, METATILE_Sootopolis_Door_Closed, TRUE
	setmetatile 53, 28, METATILE_Sootopolis_Door_Closed, TRUE
	setmetatile 45, 6, METATILE_Sootopolis_Door_Closed, TRUE
	setmetatile 48, 25, METATILE_Sootopolis_Door_Closed, TRUE
	setmetatile 51, 36, METATILE_Sootopolis_Door_Closed, TRUE
	return

SootopolisCity_EventScript_LockGymDoor::
	setmetatile 31, 32, METATILE_Sootopolis_GymDoor_Closed, TRUE
	return

SootopolisCity_OnTransition:
	setflag FLAG_VISITED_SOOTOPOLIS_CITY
	@ Egg Drop hack: reset the quest-marker gate on map entry.
	@ VAR_TEMP_3 is the one-shot gate for the OnFrame marker
	@ (it must stay 0 for the entry to run; the marker sets it
	@ to 1 on its first run so the entry stops matching - an
	@ OnFrame entry that matches every frame eats all input).
	setvar VAR_TEMP_3, 0
	call_if_eq VAR_SOOTOPOLIS_CITY_STATE, 1, SootopolisCity_EventScript_HideMapNamePopup
	call_if_eq VAR_SKY_PILLAR_STATE, 1, SootopolisCity_EventScript_HideMapNamePopup
	call SootopolisCity_EventScript_SetWeather
	call SootopolisCity_EventScript_SetLayout
	call_if_between VAR_SOOTOPOLIS_CITY_STATE, 1, 5, SootopolisCity_EventScript_SetBattleSpectators
	call_if_between VAR_SOOTOPOLIS_CITY_STATE, 2, 3, SootopolisCity_EventScript_CheckSetEnterCaveOfOriginObjPos
	call_if_eq VAR_SOOTOPOLIS_CITY_STATE, 4, SootopolisCity_EventScript_SetExitCaveOfOriginObjPos
	call_if_eq VAR_SOOTOPOLIS_CITY_STATE, 5, SootopolisCity_EventScript_SetOutsideGymObjPos
	call_if_eq VAR_SOOTOPOLIS_CITY_STATE, 6, SootopolisCity_EventScript_SetExpertBlockCaveEntrance
	@ Egg Drop hack: the three gym-locked quest NPCs (young
	@ diver, cave officer, cave watcher) stay hidden until the
	@ WALLACE badge is held. OnTransition safety net, same as
	@ the lab May hide fix: covers existing saves, and the
	@ finisher also sets the three hide flags at New Game.
	call_if_unset FLAG_BADGE08_GET, SootopolisCity_EventScript_HideQuestLockedNpcs
	call_if_set FLAG_BADGE08_GET, SootopolisCity_EventScript_ShowQuestLockedNpcs
	call SootopolisCity_EventScript_QuestRivalCookVisibility
	call SootopolisCity_EventScript_QuestGruntHide
	end

SootopolisCity_EventScript_HideQuestLockedNpcs::
	setflag FLAG_HIDE_SOOTOPOLIS_CITY_YOUNG_DIVER
	setflag FLAG_HIDE_SOOTOPOLIS_CITY_CAVE_OFFICER
	setflag FLAG_HIDE_SOOTOPOLIS_CITY_CAVE_WATCHER
	removeobject LOCALID_SOOTOPOLIS_YOUNG_DIVER
	removeobject LOCALID_SOOTOPOLIS_CAVE_OFFICER
	removeobject LOCALID_SOOTOPOLIS_CAVE_WATCHER
	return

SootopolisCity_EventScript_ShowQuestLockedNpcs::
	clearflag FLAG_HIDE_SOOTOPOLIS_CITY_YOUNG_DIVER
	clearflag FLAG_HIDE_SOOTOPOLIS_CITY_CAVE_OFFICER
	clearflag FLAG_HIDE_SOOTOPOLIS_CITY_CAVE_WATCHER
	addobject LOCALID_SOOTOPOLIS_YOUNG_DIVER
	addobject LOCALID_SOOTOPOLIS_CAVE_OFFICER
	addobject LOCALID_SOOTOPOLIS_CAVE_WATCHER
	return

SootopolisCity_EventScript_HideMapNamePopup::
	setflag FLAG_HIDE_MAP_NAME_POPUP
	return

SootopolisCity_EventScript_SetBattleSpectators::
	setobjectxyperm LOCALID_KIRI, 13, 48
	setobjectxyperm LOCALID_SOOTOPOLIS_BOY_1, 46, 32
	setobjectxyperm LOCALID_SOOTOPOLIS_NINJA_BOY, 48, 41
	setobjectxyperm LOCALID_SOOTOPOLIS_WOMAN_1, 45, 43
	setobjectmovementtype LOCALID_KIRI, MOVEMENT_TYPE_FACE_UP
	setobjectmovementtype LOCALID_SOOTOPOLIS_BOY_1, MOVEMENT_TYPE_FACE_LEFT
	setobjectmovementtype LOCALID_SOOTOPOLIS_NINJA_BOY, MOVEMENT_TYPE_FACE_LEFT
	setobjectmovementtype LOCALID_SOOTOPOLIS_WOMAN_1, MOVEMENT_TYPE_FACE_LEFT
	return

SootopolisCity_EventScript_SetLayout::
	goto_if_notbetween VAR_SOOTOPOLIS_CITY_STATE, 1, 5, SootopolisCity_EventScript_SetNormalLayout
	goto_if_between VAR_SOOTOPOLIS_CITY_STATE, 1, 4, SootopolisCity_EventScript_SetLegendariesLayout
	goto_if_le VAR_SKY_PILLAR_STATE, 1, SootopolisCity_EventScript_SetLegendariesLayout
	return

SootopolisCity_EventScript_SetNormalLayout::
	return

SootopolisCity_EventScript_SetLegendariesLayout::
	setmaplayoutindex LAYOUT_SOOTOPOLIS_CITY_LEGENDS_BATTLE
	return

SootopolisCity_EventScript_SetWeather::
	goto_if_notbetween VAR_SOOTOPOLIS_CITY_STATE, 1, 5, SootopolisCity_EventScript_SetNormalWeather
	goto_if_eq VAR_SOOTOPOLIS_CITY_STATE, 1, SootopolisCity_EventScript_SetDownpour
	goto_if_eq VAR_SKY_PILLAR_STATE, 1, SootopolisCity_EventScript_SetDownpour
	goto_if_le VAR_SKY_PILLAR_STATE, 1, Common_EventScript_SetAbnormalWeather
	return

SootopolisCity_EventScript_SetNormalWeather::
	return

SootopolisCity_EventScript_SetDownpour::
	setweather WEATHER_DOWNPOUR
	return

SootopolisCity_EventScript_CheckSetEnterCaveOfOriginObjPos::
	goto_if_set FLAG_STEVEN_GUIDES_TO_CAVE_OF_ORIGIN, SootopolisCity_EventScript_SetEnterCaveOfOriginObjPos
	return

SootopolisCity_EventScript_SetEnterCaveOfOriginObjPos::
	setobjectxyperm LOCALID_SOOTOPOLIS_EXPERT, 30, 18
	setobjectxyperm LOCALID_SOOTOPOLIS_STEVEN, 32, 18
	return

SootopolisCity_EventScript_SetExitCaveOfOriginObjPos::
	setobjectxyperm LOCALID_SOOTOPOLIS_EXPERT, 30, 18
	setobjectxyperm LOCALID_SOOTOPOLIS_WALLACE, 31, 18
	setobjectxyperm LOCALID_SOOTOPOLIS_STEVEN, 32, 18
	end

SootopolisCity_EventScript_SetOutsideGymObjPos::
	setobjectxyperm LOCALID_SOOTOPOLIS_EXPERT, 31, 18
	setobjectxyperm LOCALID_SOOTOPOLIS_STEVEN, 29, 33
	setobjectxyperm LOCALID_SOOTOPOLIS_MAXIE, 33, 35
	setobjectxyperm LOCALID_SOOTOPOLIS_ARCHIE, 34, 35
	call_if_eq VAR_SOOTOPOLIS_WALLACE_STATE, 0, SootopolisCity_EventScript_SetWallaceMiddle
	call_if_eq VAR_SOOTOPOLIS_WALLACE_STATE, 1, SootopolisCity_EventScript_SetWallaceRight
	call_if_eq VAR_SOOTOPOLIS_WALLACE_STATE, 2, SootopolisCity_EventScript_SetWallaceLeft
	return

SootopolisCity_EventScript_SetWallaceMiddle::
	setobjectxyperm LOCALID_SOOTOPOLIS_WALLACE, 31, 33
	setobjectmovementtype LOCALID_SOOTOPOLIS_WALLACE, MOVEMENT_TYPE_FACE_DOWN
	return

SootopolisCity_EventScript_SetWallaceRight::
	setobjectxyperm LOCALID_SOOTOPOLIS_WALLACE, 32, 33
	setobjectmovementtype LOCALID_SOOTOPOLIS_WALLACE, MOVEMENT_TYPE_FACE_DOWN
	return

SootopolisCity_EventScript_SetWallaceLeft::
	setobjectxyperm LOCALID_SOOTOPOLIS_WALLACE, 30, 33
	setobjectmovementtype LOCALID_SOOTOPOLIS_WALLACE, MOVEMENT_TYPE_FACE_DOWN
	return

SootopolisCity_EventScript_SetExpertBlockCaveEntrance::
	setobjectxyperm LOCALID_SOOTOPOLIS_EXPERT, 31, 18
	return

SootopolisCity_OnWarp:
	map_script_2 VAR_SOOTOPOLIS_CITY_STATE, 5, SootopolisCity_EventScript_PlayerFaceLegendaries
	.2byte 0

SootopolisCity_EventScript_PlayerFaceLegendaries::
	call_if_eq VAR_SKY_PILLAR_STATE, 1, SootopolisCity_EventScript_PlayerFaceLegendaries1
	call_if_eq VAR_SKY_PILLAR_STATE, 2, SootopolisCity_EventScript_PlayerFaceLegendaries2
	end

SootopolisCity_EventScript_PlayerFaceLegendaries1::
	turnobject LOCALID_PLAYER, DIR_NORTH
	return

SootopolisCity_EventScript_PlayerFaceLegendaries2::
	turnobject LOCALID_PLAYER, DIR_NORTH
	setvar VAR_SKY_PILLAR_STATE, 3
	return

SootopolisCity_OnResume:
	setdivewarp MAP_UNDERWATER_SOOTOPOLIS_CITY, 9, 6
	end

SootopolisCity_OnFrame:
	map_script_2 VAR_SOOTOPOLIS_CITY_STATE, 1, SootopolisCity_EventScript_StartLegendariesScene
	map_script_2 VAR_SKY_PILLAR_STATE, 1, SootopolisCity_EventScript_StartRayquazaScene
	map_script_2 VAR_TEMP_3, 0, SootopolisCity_EventScript_QuestMarker
	.2byte 0

@ If not at PokeCenter, assumed to have arrived via Dive
SootopolisCity_EventScript_StartLegendariesScene::
	lockall
	special StorePlayerCoordsInVars
	goto_if_ne VAR_0x8004, 43, SootopolisCity_EventScript_LegendariesSceneFromDive
	goto_if_ne VAR_0x8005, 32, SootopolisCity_EventScript_LegendariesSceneFromDive
	goto SootopolisCity_EventScript_LegendariesSceneFromPokeCenter
	end

SootopolisCity_EventScript_LegendariesSceneFromPokeCenter::
	delay 60
	special SpawnCameraObject
	applymovement LOCALID_CAMERA, SootopolisCity_Movement_PanToActionFromPokeCenter
	waitmovement 0
	special RemoveCameraObject
	delay 60
	fadescreenspeed FADE_TO_BLACK, 8
	setweather WEATHER_ABNORMAL
	doweather
	setvar VAR_0x8004, FALSE @ Just do Groudon/Kyogre fight scene
	special Script_DoRayquazaScene
	applymovement LOCALID_SOOTOPOLIS_KYOGRE, Common_Movement_WalkInPlaceFasterLeft
	applymovement LOCALID_SOOTOPOLIS_GROUDON, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	delay 60
	waitse
	playmoncry SPECIES_KYOGRE, CRY_MODE_ENCOUNTER
	applymovement LOCALID_SOOTOPOLIS_KYOGRE, SootopolisCity_Movement_KyogreAttack
	applymovement LOCALID_SOOTOPOLIS_GROUDON, SootopolisCity_Movement_GroudonDefend
	waitmovement 0
	setvar VAR_0x8004, 1  @ vertical pan
	setvar VAR_0x8005, 1  @ horizontal pan
	setvar VAR_0x8006, 8  @ num shakes
	setvar VAR_0x8007, 5  @ shake delay
	special ShakeCamera
	waitstate
	applymovement LOCALID_SOOTOPOLIS_KYOGRE, SootopolisCity_Movement_KyogreMoveBack
	applymovement LOCALID_SOOTOPOLIS_GROUDON, SootopolisCity_Movement_GroudonMoveBack
	waitmovement 0
	waitse
	playmoncry SPECIES_GROUDON, CRY_MODE_ENCOUNTER
	applymovement LOCALID_SOOTOPOLIS_KYOGRE, SootopolisCity_Movement_KyogreDefend
	applymovement LOCALID_SOOTOPOLIS_GROUDON, SootopolisCity_Movement_GroudonAttack
	waitmovement 0
	setvar VAR_0x8004, 1  @ vertical pan
	setvar VAR_0x8005, 1  @ horizontal pan
	setvar VAR_0x8006, 8  @ num shakes
	setvar VAR_0x8007, 5  @ shake delay
	special ShakeCamera
	waitstate
	applymovement LOCALID_SOOTOPOLIS_KYOGRE, SootopolisCity_Movement_KyogreMoveBack
	applymovement LOCALID_SOOTOPOLIS_GROUDON, SootopolisCity_Movement_GroudonMoveBack
	waitmovement 0
	waitse
	playmoncry SPECIES_KYOGRE, CRY_MODE_ENCOUNTER
	applymovement LOCALID_SOOTOPOLIS_KYOGRE, SootopolisCity_Movement_KyogreAttack
	applymovement LOCALID_SOOTOPOLIS_GROUDON, SootopolisCity_Movement_GroudonDefend
	waitmovement 0
	setvar VAR_0x8004, 1  @ vertical pan
	setvar VAR_0x8005, 1  @ horizontal pan
	setvar VAR_0x8006, 8  @ num shakes
	setvar VAR_0x8007, 5  @ shake delay
	special ShakeCamera
	waitstate
	applymovement LOCALID_SOOTOPOLIS_KYOGRE, SootopolisCity_Movement_KyogreMoveBack
	applymovement LOCALID_SOOTOPOLIS_GROUDON, SootopolisCity_Movement_GroudonMoveBack
	waitmovement 0
	special SpawnCameraObject
	applymovement LOCALID_SOOTOPOLIS_KYOGRE, SootopolisCity_Movement_KyogreIdle
	applymovement LOCALID_SOOTOPOLIS_GROUDON, SootopolisCity_Movement_GroudonIdle
	applymovement LOCALID_CAMERA, SootopolisCity_Movement_PanBackToPokeCenter
	waitmovement 0
	special RemoveCameraObject
	setvar VAR_SOOTOPOLIS_CITY_STATE, 2
	clearflag FLAG_HIDE_MAP_NAME_POPUP
	releaseall
	end

SootopolisCity_Movement_PanToActionFromPokeCenter:
	walk_slow_diag_southwest
	walk_slow_diag_southwest
	walk_slow_diag_southwest
	walk_slow_diag_southwest
	walk_slow_diag_southwest
	walk_slow_diag_southwest
	walk_slow_diag_southwest
	walk_slow_diag_southwest
	walk_slow_diag_southwest
	walk_slow_diag_southwest
	walk_slow_diag_southwest
	walk_slow_diag_southwest
	step_end

SootopolisCity_Movement_PanBackToPokeCenter:
	walk_slow_diag_northeast
	walk_slow_diag_northeast
	walk_slow_diag_northeast
	walk_slow_diag_northeast
	walk_slow_diag_northeast
	walk_slow_diag_northeast
	walk_slow_diag_northeast
	walk_slow_diag_northeast
	walk_slow_diag_northeast
	walk_slow_diag_northeast
	walk_slow_diag_northeast
	walk_slow_diag_northeast
	step_end

SootopolisCity_EventScript_LegendariesSceneFromDive::
	delay 60
	special SpawnCameraObject
	applymovement LOCALID_CAMERA, SootopolisCity_Movement_PanToActionFromDive
	waitmovement 0
	special RemoveCameraObject
	delay 60
	fadescreenspeed FADE_TO_BLACK, 8
	setweather WEATHER_ABNORMAL
	doweather
	setvar VAR_0x8004, FALSE @ Just do Groudon/Kyogre fight scene
	special Script_DoRayquazaScene
	applymovement LOCALID_SOOTOPOLIS_KYOGRE, Common_Movement_WalkInPlaceFasterLeft
	applymovement LOCALID_SOOTOPOLIS_GROUDON, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	delay 60
	waitse
	playmoncry SPECIES_KYOGRE, CRY_MODE_ENCOUNTER
	applymovement LOCALID_SOOTOPOLIS_KYOGRE, SootopolisCity_Movement_KyogreAttack
	applymovement LOCALID_SOOTOPOLIS_GROUDON, SootopolisCity_Movement_GroudonDefend
	waitmovement 0
	setvar VAR_0x8004, 1  @ vertical pan
	setvar VAR_0x8005, 1  @ horizontal pan
	setvar VAR_0x8006, 8  @ num shakes
	setvar VAR_0x8007, 5  @ shake delay
	special ShakeCamera
	waitstate
	applymovement LOCALID_SOOTOPOLIS_KYOGRE, SootopolisCity_Movement_KyogreMoveBack
	applymovement LOCALID_SOOTOPOLIS_GROUDON, SootopolisCity_Movement_GroudonMoveBack
	waitmovement 0
	waitse
	playmoncry SPECIES_GROUDON, CRY_MODE_ENCOUNTER
	applymovement LOCALID_SOOTOPOLIS_KYOGRE, SootopolisCity_Movement_KyogreDefend
	applymovement LOCALID_SOOTOPOLIS_GROUDON, SootopolisCity_Movement_GroudonAttack
	waitmovement 0
	setvar VAR_0x8004, 1  @ vertical pan
	setvar VAR_0x8005, 1  @ horizontal pan
	setvar VAR_0x8006, 8  @ num shakes
	setvar VAR_0x8007, 5  @ shake delay
	special ShakeCamera
	waitstate
	applymovement LOCALID_SOOTOPOLIS_KYOGRE, SootopolisCity_Movement_KyogreMoveBack
	applymovement LOCALID_SOOTOPOLIS_GROUDON, SootopolisCity_Movement_GroudonMoveBack
	waitmovement 0
	waitse
	playmoncry SPECIES_KYOGRE, CRY_MODE_ENCOUNTER
	applymovement LOCALID_SOOTOPOLIS_KYOGRE, SootopolisCity_Movement_KyogreAttack
	applymovement LOCALID_SOOTOPOLIS_GROUDON, SootopolisCity_Movement_GroudonDefend
	waitmovement 0
	setvar VAR_0x8004, 1  @ vertical pan
	setvar VAR_0x8005, 1  @ horizontal pan
	setvar VAR_0x8006, 8  @ num shakes
	setvar VAR_0x8007, 5  @ shake delay
	special ShakeCamera
	waitstate
	applymovement LOCALID_SOOTOPOLIS_KYOGRE, SootopolisCity_Movement_KyogreMoveBack
	applymovement LOCALID_SOOTOPOLIS_GROUDON, SootopolisCity_Movement_GroudonMoveBack
	waitmovement 0
	special SpawnCameraObject
	applymovement LOCALID_SOOTOPOLIS_KYOGRE, SootopolisCity_Movement_KyogreIdle
	applymovement LOCALID_SOOTOPOLIS_GROUDON, SootopolisCity_Movement_GroudonIdle
	applymovement LOCALID_CAMERA, SootopolisCity_Movement_PanBackToDive
	waitmovement 0
	special RemoveCameraObject
	setvar VAR_SOOTOPOLIS_CITY_STATE, 2
	clearflag FLAG_HIDE_MAP_NAME_POPUP
	releaseall
	end

SootopolisCity_Movement_PanToActionFromDive:
	walk_slow_diag_northeast
	walk_slow_diag_northeast
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

SootopolisCity_Movement_PanBackToDive:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_slow_diag_southwest
	walk_slow_diag_southwest
	step_end

SootopolisCity_Movement_KyogreAttack:
	walk_in_place_slow_left
	walk_in_place_slow_left
	walk_in_place_slow_left
	delay_16
	delay_16
	delay_16
	init_affine_anim
	walk_left_affine
	clear_affine_anim
	step_end

SootopolisCity_Movement_KyogreDefend:
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	init_affine_anim
	walk_left_affine
	clear_affine_anim
	step_end

SootopolisCity_Movement_KyogreMoveBack:
	lock_facing_direction
	walk_right
	delay_16
	delay_16
	delay_16
	unlock_facing_direction
	step_end

SootopolisCity_Movement_KyogreIdle:
	walk_in_place_slow_left
	walk_in_place_slow_left
	walk_in_place_slow_left
	walk_in_place_slow_left
	walk_in_place_slow_left
	walk_in_place_slow_left
	step_end

SootopolisCity_Movement_GroudonAttack:
	walk_in_place_slow_right
	walk_in_place_slow_right
	walk_in_place_slow_right
	delay_16
	delay_16
	delay_16
	walk_fast_right
	step_end

SootopolisCity_Movement_GroudonDefend:
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	delay_16
	walk_fast_right
	step_end

SootopolisCity_Movement_GroudonMoveBack:
	lock_facing_direction
	walk_left
	delay_16
	delay_16
	delay_16
	unlock_facing_direction
	step_end

SootopolisCity_Movement_GroudonIdle:
	walk_in_place_slow_right
	walk_in_place_slow_right
	walk_in_place_slow_right
	walk_in_place_slow_right
	walk_in_place_slow_right
	walk_in_place_slow_right
	step_end

@ If not at PokeCenter, assumed to have arrived via Dive
SootopolisCity_EventScript_StartRayquazaScene::
	lockall
	special StorePlayerCoordsInVars
	goto_if_ne VAR_0x8004, 43, SootopolisCity_EventScript_RayquazaSceneFromDive
	goto_if_ne VAR_0x8005, 32, SootopolisCity_EventScript_RayquazaSceneFromDive
	goto SootopolisCity_EventScript_RayquazaSceneFromPokeCenter
	end

SootopolisCity_EventScript_RayquazaSceneFromPokeCenter::
	delay 60
	special SpawnCameraObject
	applymovement LOCALID_CAMERA, SootopolisCity_Movement_PanToActionFromPokeCenter
	waitmovement 0
	special RemoveCameraObject
	delay 60
	fadescreenspeed FADE_TO_BLACK, 8
	call SootopolisCity_EventScript_SetRoughWater
	removeobject LOCALID_SOOTOPOLIS_GROUDON
	removeobject LOCALID_SOOTOPOLIS_KYOGRE
	addobject LOCALID_SOOTOPOLIS_RAYQUAZA
	hideobjectat LOCALID_SOOTOPOLIS_RAYQUAZA, MAP_SOOTOPOLIS_CITY
	setvar VAR_0x8004, TRUE
	special Script_DoRayquazaScene
	playse SE_THUNDER
	special SpawnCameraObject
	applymovement LOCALID_CAMERA, SootopolisCity_Movement_PanUp
	waitmovement 0
	waitse
	playmoncry SPECIES_RAYQUAZA, CRY_MODE_ENCOUNTER
	setvar VAR_0x8004, 1  @ vertical pan
	setvar VAR_0x8005, 1  @ horizontal pan
	setvar VAR_0x8006, 8  @ num shakes
	setvar VAR_0x8007, 3  @ shake delay
	special ShakeCamera
	waitstate
	waitse
	playmoncry SPECIES_RAYQUAZA, CRY_MODE_ENCOUNTER
	setvar VAR_0x8004, 1  @ vertical pan
	setvar VAR_0x8005, 2  @ horizontal pan
	setvar VAR_0x8006, 8  @ num shakes
	setvar VAR_0x8007, 5  @ shake delay
	special ShakeCamera
	waitstate
	waitmoncry
	setweather WEATHER_NONE
	doweather
	applymovement LOCALID_SOOTOPOLIS_RAYQUAZA, SootopolisCity_Movement_RayquazaFlyOff
	waitmovement 0
	removeobject LOCALID_SOOTOPOLIS_RAYQUAZA
	special WaitWeather
	clearflag FLAG_SYS_WEATHER_CTRL
	setvar VAR_SKY_PILLAR_STATE, 3
	clearflag FLAG_LEGENDARIES_IN_SOOTOPOLIS
	fadenewbgm MUS_SOOTOPOLIS
	delay 120
	clearflag FLAG_HIDE_MAP_NAME_POPUP
	warpwhitefade MAP_SOOTOPOLIS_CITY, 43, 32
	waitstate
	end

SootopolisCity_EventScript_RayquazaSceneFromDive::
	delay 60
	special SpawnCameraObject
	applymovement LOCALID_CAMERA, SootopolisCity_Movement_PanToActionFromDive
	waitmovement 0
	special RemoveCameraObject
	delay 60
	fadescreenspeed FADE_TO_BLACK, 8
	call SootopolisCity_EventScript_SetRoughWater
	removeobject LOCALID_SOOTOPOLIS_GROUDON
	removeobject LOCALID_SOOTOPOLIS_KYOGRE
	addobject LOCALID_SOOTOPOLIS_RAYQUAZA
	setvar VAR_0x8004, TRUE
	special Script_DoRayquazaScene
	special SpawnCameraObject
	applymovement LOCALID_CAMERA, SootopolisCity_Movement_PanUp
	applymovement LOCALID_PLAYER, SootopolisCity_Movement_PlayerApproachLegendaries
	waitmovement 0
	waitse
	playmoncry SPECIES_RAYQUAZA, CRY_MODE_ENCOUNTER
	setvar VAR_0x8004, 1  @ vertical pan
	setvar VAR_0x8005, 1  @ horizontal pan
	setvar VAR_0x8006, 8  @ num shakes
	setvar VAR_0x8007, 3  @ shake delay
	special ShakeCamera
	waitstate
	waitse
	playmoncry SPECIES_RAYQUAZA, CRY_MODE_ENCOUNTER
	setvar VAR_0x8004, 1  @ vertical pan
	setvar VAR_0x8005, 2  @ horizontal pan
	setvar VAR_0x8006, 8  @ num shakes
	setvar VAR_0x8007, 5  @ shake delay
	special ShakeCamera
	waitstate
	waitmoncry
	setweather WEATHER_NONE
	doweather
	applymovement LOCALID_SOOTOPOLIS_RAYQUAZA, SootopolisCity_Movement_RayquazaFlyOff
	waitmovement 0
	removeobject LOCALID_SOOTOPOLIS_RAYQUAZA
	special WaitWeather
	clearflag FLAG_SYS_WEATHER_CTRL
	setvar VAR_SKY_PILLAR_STATE, 2
	clearflag FLAG_LEGENDARIES_IN_SOOTOPOLIS
	fadenewbgm MUS_SURF
	delay 120
	clearflag FLAG_HIDE_MAP_NAME_POPUP
	warpwhitefade MAP_SOOTOPOLIS_CITY, 29, 53
	waitstate
	end

SootopolisCity_EventScript_SetRoughWater::
	setmetatile 27, 43, METATILE_Sootopolis_RoughWater, FALSE
	setmetatile 28, 43, METATILE_Sootopolis_RoughWater, FALSE
	setmetatile 29, 43, METATILE_Sootopolis_RoughWater, FALSE
	setmetatile 30, 43, METATILE_Sootopolis_RoughWater, FALSE
	setmetatile 27, 44, METATILE_Sootopolis_RoughWater, FALSE
	setmetatile 28, 44, METATILE_Sootopolis_RoughWater, FALSE
	setmetatile 29, 44, METATILE_Sootopolis_RoughWater, FALSE
	setmetatile 30, 44, METATILE_Sootopolis_RoughWater, FALSE
	setmetatile 27, 45, METATILE_Sootopolis_RoughWater, FALSE
	setmetatile 28, 45, METATILE_Sootopolis_RoughWater, FALSE
	setmetatile 29, 45, METATILE_Sootopolis_RoughWater, FALSE
	setmetatile 30, 45, METATILE_Sootopolis_RoughWater, FALSE
	setmetatile 32, 43, METATILE_Sootopolis_RoughWater, FALSE
	setmetatile 33, 43, METATILE_Sootopolis_RoughWater, FALSE
	setmetatile 34, 43, METATILE_Sootopolis_RoughWater, FALSE
	setmetatile 35, 43, METATILE_Sootopolis_RoughWater, FALSE
	setmetatile 32, 44, METATILE_Sootopolis_RoughWater, FALSE
	setmetatile 33, 44, METATILE_Sootopolis_RoughWater, FALSE
	setmetatile 34, 44, METATILE_Sootopolis_RoughWater, FALSE
	setmetatile 35, 44, METATILE_Sootopolis_RoughWater, FALSE
	setmetatile 32, 45, METATILE_Sootopolis_RoughWater, FALSE
	setmetatile 33, 45, METATILE_Sootopolis_RoughWater, FALSE
	setmetatile 34, 45, METATILE_Sootopolis_RoughWater, FALSE
	setmetatile 35, 45, METATILE_Sootopolis_RoughWater, FALSE
	return

SootopolisCity_Movement_RayquazaFlyOff:
	walk_fast_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	walk_faster_up
	step_end

SootopolisCity_Movement_PanUp:
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

SootopolisCity_Movement_PlayerApproachLegendaries:
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

@ Unused
SootopolisCity_Movement_PlayerApproachLegendariesDown:
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

@ Unused
SootopolisCity_Movement_UnusedPanUp:
	walk_slow_diag_northeast
	walk_slow_diag_northeast
	walk_slow_diag_northeast
	walk_slow_diag_northeast
	walk_slow_diag_northeast
	walk_slow_diag_northeast
	walk_slow_diag_northeast
	walk_slow_diag_northeast
	walk_right
	walk_right
	walk_right
	walk_right
	step_end

@ Unused
SootopolisCity_Movement_UnusedPanBack:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_slow_diag_southwest
	walk_slow_diag_southwest
	step_end

SootopolisCity_EventScript_CaveOfOriginExpert::
	lock
	faceplayer
	goto_if_ge VAR_SOOTOPOLIS_CITY_STATE, 6, SootopolisCity_EventScript_ExpertPostLegendaries
	goto_if_eq VAR_SOOTOPOLIS_CITY_STATE, 5, SootopolisCity_EventScript_ExpertLegendaries
	goto_if_ge VAR_SOOTOPOLIS_CITY_STATE, 2, SootopolisCity_EventScript_ExpertLeadToCave
	msgbox SootopolisCity_Text_CaveOfOriginPleaseLeave, MSGBOX_DEFAULT
	release
	end

SootopolisCity_EventScript_ExpertLeadToCave::
	msgbox SootopolisCity_Text_LeadSuperiorTrainerToCave, MSGBOX_DEFAULT
	release
	end

SootopolisCity_EventScript_ExpertPostLegendaries::
	msgbox SootopolisCity_Text_CaveOfOriginSleepsToo, MSGBOX_DEFAULT
	release
	end

SootopolisCity_EventScript_ExpertLegendaries::
	msgbox SootopolisCity_Text_AwakenedPokemonClash, MSGBOX_DEFAULT
	release
	end

SootopolisCity_EventScript_Kiri::
	lock
	faceplayer
	goto_if_notbetween VAR_SOOTOPOLIS_CITY_STATE, 2, 5, SootopolisCity_EventScript_KiriGiveBerry
	goto_if_eq VAR_SOOTOPOLIS_CITY_STATE, 5, SootopolisCity_EventScript_KiriRayquaza
	msgbox SootopolisCity_Text_BigPokemonFighting, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_KIRI, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

SootopolisCity_EventScript_KiriRayquaza::
	msgbox SootopolisCity_Text_PrettyMonCameFromSky, MSGBOX_DEFAULT
	closemessage
	release
	end

@ Gives 2 berries daily. First ranges from BERRY_ID_POMEG to BERRY_ID_NOMEL, second is always Figy or Iapapa
SootopolisCity_EventScript_KiriGiveBerry::
	dotimebasedevents
	special GetPlayerBigGuyGirlString
	goto_if_set FLAG_DAILY_SOOTOPOLIS_RECEIVED_BERRY, SootopolisCity_EventScript_KiriReceivedBerry
	msgbox SootopolisCity_Text_NameIsKiriHaveOneOfThese, MSGBOX_DEFAULT
	giverandomberry BERRY_ID_POMEG, BERRY_ID_NOMEL
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	setflag FLAG_DAILY_SOOTOPOLIS_RECEIVED_BERRY
	msgbox SootopolisCity_Text_GiveYouThisBerryToo, MSGBOX_DEFAULT
	random 2
	goto_if_eq VAR_RESULT, 0, SootopolisCity_EventScript_GiveFigyBerry
	goto_if_eq VAR_RESULT, 1, SootopolisCity_EventScript_GiveIapapaBerry
	end

SootopolisCity_EventScript_GiveFigyBerry::
	giveitem ITEM_FIGY_BERRY
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox SootopolisCity_Text_WhatKindOfWishInYourName, MSGBOX_DEFAULT
	release
	end

SootopolisCity_EventScript_GiveIapapaBerry::
	giveitem ITEM_IAPAPA_BERRY
	goto_if_eq VAR_RESULT, FALSE, Common_EventScript_ShowBagIsFull
	msgbox SootopolisCity_Text_WhatKindOfWishInYourName, MSGBOX_DEFAULT
	release
	end

SootopolisCity_EventScript_KiriReceivedBerry::
	msgbox SootopolisCity_Text_LikeSeasonBornIn, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, SootopolisCity_EventScript_KiriLikeSeasonBornIn
	msgbox SootopolisCity_Text_OhDoesntMatter, MSGBOX_DEFAULT
	release
	end

SootopolisCity_EventScript_KiriLikeSeasonBornIn::
	msgbox SootopolisCity_Text_ThenILoveAutumn, MSGBOX_DEFAULT
	release
	end

SootopolisCity_EventScript_Woman2::
	lockall
	applymovement LOCALID_SOOTOPOLIS_WOMAN_2, Common_Movement_FacePlayer
	waitmovement 0
	goto_if_eq VAR_SOOTOPOLIS_CITY_STATE, 5, SootopolisCity_EventScript_Woman2Rayquaza
	msgbox SootopolisCity_Text_WeatherWentWild, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SOOTOPOLIS_WOMAN_2, Common_Movement_FaceOriginalDirection
	waitmovement 0
	releaseall
	end

SootopolisCity_EventScript_Woman2Rayquaza::
	msgbox SootopolisCity_Text_YouBroughtFlyingMon, MSGBOX_DEFAULT
	releaseall
	end

SootopolisCity_EventScript_Man::
	lock
	faceplayer
	goto_if_ge VAR_SOOTOPOLIS_CITY_STATE, 6, SootopolisCity_EventScript_ManPostLegendaries
	msgbox SootopolisCity_Text_NoOrdinaryTourist, MSGBOX_DEFAULT
	release
	end

SootopolisCity_EventScript_ManPostLegendaries::
	msgbox SootopolisCity_Text_CityRegainedCalm, MSGBOX_DEFAULT
	release
	end

SootopolisCity_EventScript_Woman1::
	lock
	faceplayer
	goto_if_ge VAR_SOOTOPOLIS_CITY_STATE, 6, SootopolisCity_EventScript_Woman1PostLegendaries
	goto_if_eq VAR_SOOTOPOLIS_CITY_STATE, 5, SootopolisCity_EventScript_Woman1Rayquaza
	goto_if_ge VAR_SOOTOPOLIS_CITY_STATE, 2, SootopolisCity_EventScript_Woman1Legendaries
	msgbox SootopolisCity_Text_SootopolisSkyBeautiful, MSGBOX_DEFAULT
	release
	end

SootopolisCity_EventScript_Woman1Legendaries::
	msgbox SootopolisCity_Text_GiganticPokemonFight, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SOOTOPOLIS_WOMAN_1, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

SootopolisCity_EventScript_Woman1PostLegendaries::
	msgbox SootopolisCity_Text_NightSkyFavoriteScenery, MSGBOX_DEFAULT
	release
	end

SootopolisCity_EventScript_Woman1Rayquaza::
	msgbox SootopolisCity_Text_FearedWorstWhenPokemonFlewDown, MSGBOX_DEFAULT
	release
	end

SootopolisCity_EventScript_NinjaBoy::
	lockall
	applymovement LOCALID_SOOTOPOLIS_NINJA_BOY, Common_Movement_FacePlayer
	waitmovement 0
	goto_if_eq VAR_SOOTOPOLIS_CITY_STATE, 5, SootopolisCity_EventScript_NinjaBoyRayquaza
	goto_if_notbetween VAR_SOOTOPOLIS_CITY_STATE, 2, 5, SootopolisCity_EventScript_NinjaBoyNormal
	msgbox SootopolisCity_Text_ThisIsWicked, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SOOTOPOLIS_NINJA_BOY, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

SootopolisCity_EventScript_NinjaBoyNormal::
	msgbox SootopolisCity_Text_WonderWhatWorldIsLike, MSGBOX_DEFAULT
	release
	end

SootopolisCity_EventScript_NinjaBoyRayquaza::
	msgbox SootopolisCity_Text_ThatWasWicked, MSGBOX_DEFAULT
	release
	end

SootopolisCity_EventScript_Boy1::
	lockall
	applymovement LOCALID_SOOTOPOLIS_BOY_1, Common_Movement_FacePlayer
	waitmovement 0
	goto_if_eq VAR_SOOTOPOLIS_CITY_STATE, 5, SootopolisCity_EventScript_Boy1Rayquaza
	goto_if_set FLAG_SYS_GAME_CLEAR, SootopolisCity_EventScript_Boy1GameClear
	goto_if_notbetween VAR_SOOTOPOLIS_CITY_STATE, 2, 5, SootopolisCity_EventScript_Boy1Normal
	msgbox SootopolisCity_Text_GiantPokemonSuddenlyAppeared, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SOOTOPOLIS_BOY_1, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

SootopolisCity_EventScript_Boy1Rayquaza::
	msgbox SootopolisCity_Text_WhatIsThatGreenPokemon, MSGBOX_DEFAULT
	release
	end

SootopolisCity_EventScript_Boy1GameClear::
	msgbox SootopolisCity_Text_WhereDidLegendariesGo, MSGBOX_DEFAULT
	release
	end

SootopolisCity_EventScript_Boy1Normal::
	msgbox SootopolisCity_Text_PhysicallyFitLivingHere, MSGBOX_DEFAULT
	release
	end

SootopolisCity_EventScript_GymSign::
	msgbox SootopolisCity_Text_GymSign, MSGBOX_SIGN
	end

SootopolisCity_EventScript_CitySign::
	msgbox SootopolisCity_Text_CitySign, MSGBOX_SIGN
	end

EventScript_ClosedSootopolisDoor::
	msgbox SootopolisCity_Text_DoorIsClosed, MSGBOX_SIGN
	end

SootopolisCity_EventScript_Steven::
	lockall
	applymovement LOCALID_SOOTOPOLIS_STEVEN, Common_Movement_FacePlayer
	waitmovement 0
	call_if_unset FLAG_STEVEN_GUIDES_TO_CAVE_OF_ORIGIN, SootopolisCity_EventScript_StevenLeadPlayerCaveOfOrigin
	goto_if_eq VAR_SOOTOPOLIS_CITY_STATE, 2, SootopolisCity_EventScript_StevenHelpWallace
	goto_if_between VAR_SOOTOPOLIS_CITY_STATE, 3, 4, SootopolisCity_EventScript_StevenHelpedWallace
	goto_if_set FLAG_SOOTOPOLIS_ARCHIE_MAXIE_LEAVE, SootopolisCity_EventScript_StevenMaxieArchieLeft
	msgbox SootopolisCity_Text_SoThatsRayquaza, MSGBOX_DEFAULT
	releaseall
	end

SootopolisCity_EventScript_StevenHelpWallace::
	msgbox SootopolisCity_Text_KnowWhatsNeededToHelpHim, MSGBOX_DEFAULT
	releaseall
	end

SootopolisCity_EventScript_StevenMaxieArchieLeft::
	msgbox SootopolisCity_Text_MaxieArchieLeft, MSGBOX_DEFAULT
	releaseall
	end

SootopolisCity_EventScript_StevenHelpedWallace::
	msgbox SootopolisCity_Text_NeverBeenToSkyPillar, MSGBOX_DEFAULT
	releaseall
	end

SootopolisCity_EventScript_StevenLeadPlayerCaveOfOrigin::
	msgbox SootopolisCity_Text_InvolvedWithCrisisComeWithMe, MSGBOX_DEFAULT
	closemessage
	call_if_eq VAR_FACING, DIR_WEST, SootopolisCity_EventScript_StartWalkToCaveOfOriginWest
	call_if_eq VAR_FACING, DIR_NORTH, SootopolisCity_EventScript_StartWalkToCaveOfOriginNorth
	msgbox SootopolisCity_Text_DoesThisMakeYourFearPokemon, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SOOTOPOLIS_STEVEN, SootopolisCity_Movement_StevenWalkToCaveOfOrigin
	applymovement LOCALID_PLAYER, SootopolisCity_Movement_PlayerWalkToCaveOfOrigin
	waitmovement 0
	delay 120
	applymovement LOCALID_SOOTOPOLIS_EXPERT, SootopolisCity_Movement_ExpertMoveAside
	waitmovement 0
	applymovement LOCALID_SOOTOPOLIS_STEVEN, SootopolisCity_Movement_StevenArriveCaveEntrance
	applymovement LOCALID_PLAYER, SootopolisCity_Movement_PlayerArriveCaveEntrance
	waitmovement 0
	msgbox SootopolisCity_Text_HereWereAreHelpWallace, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_STEVEN_GUIDES_TO_CAVE_OF_ORIGIN
	applymovement LOCALID_PLAYER, SootopolisCity_Movement_PlayerEnterCaveOfOrigin
	waitmovement 0
	warp MAP_CAVE_OF_ORIGIN_ENTRANCE, 9, 20
	waitstate
	end

SootopolisCity_EventScript_StartWalkToCaveOfOriginWest::
	applymovement LOCALID_SOOTOPOLIS_STEVEN, SootopolisCity_Movement_StevenStartWalkToCaveOfOrigin
	applymovement LOCALID_PLAYER, SootopolisCity_Movement_PlayerStartWalkToCaveOfOriginWest
	waitmovement 0
	return

SootopolisCity_EventScript_StartWalkToCaveOfOriginNorth::
	applymovement LOCALID_SOOTOPOLIS_STEVEN, SootopolisCity_Movement_StevenStartWalkToCaveOfOrigin
	applymovement LOCALID_PLAYER, SootopolisCity_Movement_PlayerStartWalkToCaveOfOriginNorth
	waitmovement 0
	return

SootopolisCity_Movement_StevenStartWalkToCaveOfOrigin:
	walk_up
	walk_up
	walk_up
	walk_right
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_left
	walk_up
	walk_up
	walk_up
	walk_up
	walk_left
	walk_left
	walk_left
	walk_left
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_in_place_faster_down
	step_end

SootopolisCity_Movement_PlayerStartWalkToCaveOfOriginWest:
	walk_left
	walk_up
	walk_up
	walk_up
	walk_right
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_left
	walk_up
	walk_up
	walk_up
	walk_up
	walk_left
	walk_left
	walk_left
	walk_left
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

SootopolisCity_Movement_PlayerStartWalkToCaveOfOriginNorth:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_right
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_left
	walk_up
	walk_up
	walk_up
	walk_up
	walk_left
	walk_left
	walk_left
	walk_left
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

SootopolisCity_Movement_StevenWalkToCaveOfOrigin:
	walk_up
	walk_up
	walk_right
	walk_right
	walk_right
	walk_right
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_up
	walk_right
	walk_right
	walk_right
	walk_right
	walk_down
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_down
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	delay_4
	walk_in_place_faster_left
	delay_16
	delay_16
	walk_right
	walk_up
	walk_up
	step_end

SootopolisCity_Movement_PlayerWalkToCaveOfOrigin:
	walk_up
	walk_up
	walk_up
	walk_right
	walk_right
	walk_right
	walk_right
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_up
	walk_right
	walk_right
	walk_right
	walk_right
	walk_down
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_right
	walk_right
	walk_down
	walk_down
	walk_down
	walk_down
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_left
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	step_end

SootopolisCity_Movement_ExpertMoveAside:
	walk_slow_left
	walk_in_place_faster_right
	step_end

SootopolisCity_Movement_StevenArriveCaveEntrance:
	walk_down
	walk_down
	walk_left
	delay_8
	walk_right
	walk_up
	walk_up
	walk_up
	walk_right
	walk_in_place_faster_left
	step_end

SootopolisCity_Movement_PlayerArriveCaveEntrance:
	delay_16
	delay_16
	delay_16
	delay_8
	walk_right
	walk_right
	walk_up
	walk_up
	walk_up
	walk_in_place_faster_right
	step_end

SootopolisCity_Movement_PlayerEnterCaveOfOrigin:
	walk_up
	walk_up
	step_end

SootopolisCity_EventScript_Boy2::
	lockall
	applymovement LOCALID_SOOTOPOLIS_BOY_2, Common_Movement_FacePlayer
	waitmovement 0
	goto_if_eq VAR_SOOTOPOLIS_CITY_STATE, 5, SootopolisCity_EventScript_Boy2Rayquaza
	msgbox SootopolisCity_Text_TwoPokemonArentAngry, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SOOTOPOLIS_BOY_2, Common_Movement_FaceOriginalDirection
	waitmovement 0
	releaseall
	end

SootopolisCity_EventScript_Boy2Rayquaza::
	msgbox SootopolisCity_Text_FlyingMonStoppedRampage, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

SootopolisCity_EventScript_BlackBelt::
	lockall
	goto_if_eq VAR_SOOTOPOLIS_CITY_STATE, 5, SootopolisCity_EventScript_BlackBeltRayquaza
	msgbox SootopolisCity_Text_GoRedAndBlueMon, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SOOTOPOLIS_BLACK_BELT, Common_Movement_FacePlayer
	waitmovement 0
	msgbox SootopolisCity_Text_DoYouKnowMonNames, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SOOTOPOLIS_BLACK_BELT, Common_Movement_FaceOriginalDirection
	waitmovement 0
	releaseall
	end

SootopolisCity_EventScript_BlackBeltRayquaza::
	applymovement LOCALID_SOOTOPOLIS_BLACK_BELT, Common_Movement_FacePlayer
	waitmovement 0
	msgbox SootopolisCity_Text_GreenOneSettlesThings, MSGBOX_DEFAULT
	releaseall
	end

SootopolisCity_EventScript_Girl::
	lockall
	applymovement LOCALID_SOOTOPOLIS_GIRL, Common_Movement_FacePlayer
	waitmovement 0
	goto_if_eq VAR_SOOTOPOLIS_CITY_STATE, 5, SootopolisCity_EventScript_GirlRayquaza
	msgbox SootopolisCity_Text_SootopolisWillBeWrecked, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SOOTOPOLIS_GIRL, Common_Movement_FaceOriginalDirection
	waitmovement 0
	releaseall
	end

SootopolisCity_EventScript_GirlRayquaza::
	msgbox SootopolisCity_Text_SootopolisDidntGetWrecked, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

SootopolisCity_EventScript_Maniac::
	lockall
	applymovement LOCALID_SOOTOPOLIS_MANIAC, Common_Movement_FacePlayer
	waitmovement 0
	goto_if_eq VAR_SOOTOPOLIS_CITY_STATE, 5, SootopolisCity_EventScript_ManiacRayquaza
	msgbox SootopolisCity_Text_SeeingLegendWithOwnEyes, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SOOTOPOLIS_MANIAC, Common_Movement_FaceOriginalDirection
	waitmovement 0
	releaseall
	end

SootopolisCity_EventScript_ManiacRayquaza::
	msgbox SootopolisCity_Text_SawLegendWithOwnEyes, MSGBOX_DEFAULT
	releaseall
	end

SootopolisCity_EventScript_Wallace::
	lock
	faceplayer
	goto_if_eq VAR_SOOTOPOLIS_CITY_STATE, 4, SootopolisCity_EventScript_GoToSkyPillar
	goto_if_set FLAG_RECEIVED_HM_WATERFALL, SootopolisCity_EventScript_GoToGym
	goto_if_set FLAG_SOOTOPOLIS_ARCHIE_MAXIE_LEAVE, SootopolisCity_EventScript_GiveWaterfall
	msgbox SootopolisCity_Text_AquaMagmaDidntMeanHarm, MSGBOX_DEFAULT
	release
	end

SootopolisCity_EventScript_GiveWaterfall::
	msgbox SootopolisCity_Text_ThankYouForHelpAcceptThis, MSGBOX_DEFAULT
	giveitem ITEM_HM_WATERFALL
	setflag FLAG_RECEIVED_HM_WATERFALL
	msgbox SootopolisCity_Text_ExplainWaterfallGoToGym, MSGBOX_DEFAULT
	closemessage
	call_if_eq VAR_FACING, DIR_NORTH, SootopolisCity_EventScript_WallaceMoveFromGym
	call_if_eq VAR_FACING, DIR_EAST, SootopolisCity_EventScript_WallaceMoveFromGym
	call_if_eq VAR_FACING, DIR_WEST, SootopolisCity_EventScript_WallaceMoveFromGymWest
	release
	end

SootopolisCity_EventScript_WallaceMoveFromGym::
	applymovement LOCALID_SOOTOPOLIS_WALLACE, SootopolisCity_Movement_WallaceMoveFromGym
	waitmovement 0
	copyobjectxytoperm LOCALID_SOOTOPOLIS_WALLACE
	setvar VAR_SOOTOPOLIS_WALLACE_STATE, 1
	return

SootopolisCity_EventScript_WallaceMoveFromGymWest::
	applymovement LOCALID_SOOTOPOLIS_WALLACE, SootopolisCity_Movement_WallaceMoveFromGymWest
	waitmovement 0
	copyobjectxytoperm LOCALID_SOOTOPOLIS_WALLACE
	setvar VAR_SOOTOPOLIS_WALLACE_STATE, 2
	return

SootopolisCity_EventScript_GoToSkyPillar::
	msgbox SootopolisCity_Text_HaventYouScaledSkyPillar, MSGBOX_DEFAULT
	release
	end

SootopolisCity_EventScript_GoToGym::
	msgbox SootopolisCity_Text_DazzledByMentor, MSGBOX_DEFAULT
	release
	end

SootopolisCity_Movement_WallaceMoveFromGym:
	walk_right
	walk_in_place_faster_down
	step_end

SootopolisCity_Movement_WallaceMoveFromGymWest:
	walk_left
	walk_in_place_faster_down
	step_end

SootopolisCity_EventScript_Maxie::
	lockall
	goto_if_eq VAR_SOOTOPOLIS_CITY_STATE, 5, SootopolisCity_EventScript_MaxieRayquaza
	msgbox SootopolisCity_Text_GroudonPleaseStop, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

SootopolisCity_EventScript_MaxieRayquaza::
	msgbox SootopolisCity_Text_AfterAllOurScheming, MSGBOX_DEFAULT
	setflag FLAG_MET_MAXIE_SOOTOPOLIS
	goto_if_set FLAG_MET_ARCHIE_SOOTOPOLIS, SootopolisCity_EventScript_MaxieArchieLeave
	releaseall
	end

SootopolisCity_EventScript_Archie::
	lockall
	goto_if_eq VAR_SOOTOPOLIS_CITY_STATE, 5, SootopolisCity_EventScript_ArchieRayquaza
	msgbox SootopolisCity_Text_KyogreCalmDown, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

SootopolisCity_EventScript_ArchieRayquaza::
	msgbox SootopolisCity_Text_TryingMeaninglessToPokemon, MSGBOX_DEFAULT
	setflag FLAG_MET_ARCHIE_SOOTOPOLIS
	goto_if_set FLAG_MET_MAXIE_SOOTOPOLIS, SootopolisCity_EventScript_MaxieArchieLeave
	releaseall
	end

SootopolisCity_EventScript_MaxieArchieLeave::
	setflag FLAG_HIDE_SOOTOPOLIS_CITY_MAXIE
	setflag FLAG_HIDE_SOOTOPOLIS_CITY_ARCHIE
	setflag FLAG_SOOTOPOLIS_ARCHIE_MAXIE_LEAVE
	clearflag FLAG_HIDE_MT_PYRE_SUMMIT_MAXIE
	clearflag FLAG_HIDE_MT_PYRE_SUMMIT_ARCHIE
	setvar VAR_MT_PYRE_STATE, 2
	warpsilent MAP_SOOTOPOLIS_CITY, 31, 34
	waitstate
	releaseall
	end

@ Unused
SootopolisCity_Movement_Levitate::
	levitate
	step_end

@ Unused
SootopolisCity_Movement_DestroyTask::
	destroy_extra_task
	step_end

SootopolisCity_Text_GymSign:
	.string "SOOTOPOLIS CITY POKéMON GYM\n"
	.string "LEADER: JUAN\p"
	.string "“The GYM LEADER with the beauty\n"
	.string "of pure water!”$"

SootopolisCity_Text_CitySign:
	.string "SOOTOPOLIS CITY\p"
	.string "“The mystical city where history\n"
	.string "slumbers.”$"

SootopolisCity_Text_DoorIsClosed:
	.string "The door is closed.$"

SootopolisCity_Text_PhysicallyFitLivingHere:
	.string "Diving in the sea. Climbing up and\n"
	.string "down stairs all the time…\p"
	.string "If you live in this town, you end up\n"
	.string "getting physically fit.$"

SootopolisCity_Text_GiantPokemonSuddenlyAppeared:
	.string "These giant POKéMON suddenly appeared\n"
	.string "in the middle of the city!\p"
	.string "And, I've never seen them before!\p"
	.string "Why are they smashing into each\n"
	.string "other like that?\p"
	.string "Why can't they be friends, those\n"
	.string "POKéMON?$"

SootopolisCity_Text_WhatIsThatGreenPokemon:
	.string "What? What? What?\n"
	.string "What is that green POKéMON?!$"

SootopolisCity_Text_WhereDidLegendariesGo:
	.string "GROUDON and KYOGRE…\n"
	.string "Where did they go?\p"
	.string "Will they cause droughts or downpours\n"
	.string "somewhere else?$"

SootopolisCity_Text_TwoPokemonArentAngry:
	.string "I just get this sense somehow that\n"
	.string "the two POKéMON aren't angry.\p"
	.string "I think… They probably can't control\n"
	.string "their own power…$"

SootopolisCity_Text_FlyingMonStoppedRampage:
	.string "That flying POKéMON came down from\n"
	.string "the sky and stopped the rampaging\l"
	.string "POKéMON…$"

SootopolisCity_Text_WonderWhatWorldIsLike:
	.string "I… I've never been out of this city.\p"
	.string "I wonder what the world is like on\n"
	.string "the other side of this round sky?$"

SootopolisCity_Text_ThisIsWicked:
	.string "Wow!\n"
	.string "This is wicked!$"

SootopolisCity_Text_ThatWasWicked:
	.string "Wow!\n"
	.string "That was wicked!$"

SootopolisCity_Text_GoRedAndBlueMon:
	.string "Go for it, red POKéMON!\n"
	.string "Don't back off, blue POKéMON!$"

SootopolisCity_Text_DoYouKnowMonNames:
	.string "… … … … … …\p"
	.string "Hi, do you know the names of those\n"
	.string "POKéMON fighting over there?$"

SootopolisCity_Text_GreenOneSettlesThings:
	.string "I was wondering which one would win,\n"
	.string "the red one or the blue one, but, oh no,\l"
	.string "it's the green one that settles things!\p"
	.string "Talk about a huge turn of events!$"

SootopolisCity_Text_SeeingLegendWithOwnEyes:
	.string "There's an ancient legend that claims\n"
	.string "the land and sea were shaped by\l"
	.string "a colossal battle between POKéMON.\p"
	.string "Well, I'm seeing that happen with\n"
	.string "my very own eyes!\p"
	.string "Whoa! I never expected to be\n"
	.string "witness to something this huge!$"

SootopolisCity_Text_SawLegendWithOwnEyes:
	.string "There's an ancient legend that claims\n"
	.string "the land and sea were shaped by\l"
	.string "a colossal battle between POKéMON.\p"
	.string "Well, I saw that happen with\n"
	.string "my very own eyes!\p"
	.string "Whoa! I never expected to be\n"
	.string "witness to something this huge!$"

SootopolisCity_Text_BigPokemonFighting:
	.string "A big POKéMON is fighting with\n"
	.string "another big POKéMON!\p"
	.string "Please, someone make them stop!$"

SootopolisCity_Text_PrettyMonCameFromSky:
	.string "A pretty POKéMON came down from\n"
	.string "the sky…$"

SootopolisCity_Text_SootopolisWillBeWrecked:
	.string "Oh, no!\n"
	.string "SOOTOPOLIS CITY will get wrecked!$"

SootopolisCity_Text_SootopolisDidntGetWrecked:
	.string "SOOTOPOLIS CITY didn't get wrecked!$"

SootopolisCity_Text_NoOrdinaryTourist:
	.string "Hm!\n"
	.string "You've come all the way to SOOTOPOLIS?\l"
	.string "You're no ordinary tourist.\p"
	.string "But I suppose that doesn't make you\n"
	.string "an extraordinary tourist, either.$"

SootopolisCity_Text_CityRegainedCalm:
	.string "The city has regained its calm…$"

SootopolisCity_Text_CaveOfOriginPleaseLeave:
	.string "Who might you be?\p"
	.string "This is the CAVE OF ORIGIN.\p"
	.string "The spirits of POKéMON, becalmed at\n"
	.string "MT. PYRE, are said to be revived here.\p"
	.string "Please leave.$"

SootopolisCity_Text_LeadSuperiorTrainerToCave:
	.string "A person with a strong will and\n"
	.string "superior talent…\p"
	.string "A TRAINER who has knowledge and\n"
	.string "experience of many kinds of POKéMON…\p"
	.string "If such a person were to appear, I was\n"
	.string "instructed by WALLACE to lead that\l"
	.string "TRAINER to this CAVE.$"

SootopolisCity_Text_AwakenedPokemonClash:
	.string "Oh, my…\p"
	.string "The clash between the two awakened\n"
	.string "POKéMON was quelled by the awakening\l"
	.string "of a third POKéMON…$"

SootopolisCity_Text_CaveOfOriginSleepsToo:
	.string "This is the CAVE OF ORIGIN…\p"
	.string "With the passing of the crisis,\n"
	.string "the cave, too, shall sleep…$"

SootopolisCity_Text_SootopolisSkyBeautiful:
	.string "SOOTOPOLIS sprang up as a town in\n"
	.string "the crater of a volcano.\p"
	.string "If you look up at the sky, the lip of\n"
	.string "the crater is also visible.\l"
	.string "So, all you see is the sky in a circle.\p"
	.string "But that's what makes the sky above\n"
	.string "SOOTOPOLIS the most beautiful.$"

SootopolisCity_Text_GiganticPokemonFight:
	.string "When two POKéMON that gigantic\n"
	.string "are fighting that savagely, there's\l"
	.string "not much that we can do.$"

SootopolisCity_Text_FearedWorstWhenPokemonFlewDown:
	.string "When that third POKéMON flew down,\n"
	.string "I feared the worst.$"

SootopolisCity_Text_NightSkyFavoriteScenery:
	.string "A circle of a night sky framed by\n"
	.string "the crater of a volcano…\p"
	.string "And in that ring, stars flicker and\n"
	.string "blink as if they were alive…\l"
	.string "It's my favorite scenery.$"

SootopolisCity_Text_WeatherWentWild:
	.string "The weather was clear this morning,\n"
	.string "but…\p"
	.string "All of a sudden, dark clouds brewed up,\n"
	.string "rain started falling in sheets, and\l"
	.string "there was thunder and lightning, too.\p"
	.string "The weather just went completely\n"
	.string "wild!\p"
	.string "Is all of this because of those\n"
	.string "POKéMON?$"

SootopolisCity_Text_YouBroughtFlyingMon:
	.string "Oh?\p"
	.string "It was you who brought that flying\n"
	.string "POKéMON here?\p"
	.string "Well, aren't you amazing!$"

SootopolisCity_Text_GroudonPleaseStop:
	.string "MAXIE: G… GROUDON…\n"
	.string "Please! Stop what you're doing!\p"
	.string "I know the extent of your power now!\p"
	.string "If you keep going, all HOENN, not just\n"
	.string "SOOTOPOLIS, will be utterly ruined!$"

SootopolisCity_Text_AfterAllOurScheming:
	.string "MAXIE: So the super-ancient POKéMON\n"
	.string "weren't only GROUDON and KYOGRE…\p"
	.string "After all our fruitless scheming and\n"
	.string "frantic efforts, that one POKéMON's\l"
	.string "simple action puts everything right\l"
	.string "again as if nothing had happened…\p"
	.string "Fu…\n"
	.string "Fuhahaha…$"

SootopolisCity_Text_KyogreCalmDown:
	.string "ARCHIE: KYOGRE! What's wrong?!\n"
	.string "Look over here! It's the RED ORB!\l"
	.string "Calm down! KYOGRE!\p"
	.string "… … … … … …\n"
	.string "… … … … … …\p"
	.string "It's no good!\n"
	.string "It's not responding at all!$"

SootopolisCity_Text_TryingMeaninglessToPokemon:
	.string "ARCHIE: KYOGRE and GROUDON both\n"
	.string "flew off to who knows where.\p"
	.string "The weather in HOENN has returned\n"
	.string "to its normal state…\p"
	.string "Haha…\n"
	.string "Hahaha…\p"
	.string "Maybe what we were trying to do was\n"
	.string "something small, even meaningless,\l"
	.string "to POKéMON…$"

SootopolisCity_Text_InvolvedWithCrisisComeWithMe:
	.string "STEVEN: Those POKéMON fighting…\n"
	.string "GROUDON… And KYOGRE…\p"
	.string "The two super-ancient POKéMON\n"
	.string "were awakened from a long sleep…\p"
	.string "And now they are smashing each other\n"
	.string "with their uncontrollable energy…\p"
	.string "…{PLAYER}{KUN}.\p"
	.string "You being here now I'll take to mean\n"
	.string "that you're prepared to become\l"
	.string "involved in this crisis.\p"
	.string "Well, then, there's someone that\n"
	.string "I'd like you to meet.\p"
	.string "Come with me, please.$"

SootopolisCity_Text_DoesThisMakeYourFearPokemon:
	.string "STEVEN: Listen, {PLAYER}{KUN}.\p"
	.string "Does seeing GROUDON and KYOGRE make\n"
	.string "you think POKéMON are to be feared?\p"
	.string "But that's not true.\n"
	.string "POKéMON are really more…\p"
	.string "…Why am I asking you this?\n"
	.string "You already know.$"

SootopolisCity_Text_HereWereAreHelpWallace:
	.string "STEVEN: Okay, here we are!\p"
	.string "Inside here you'll find someone named\n"
	.string "WALLACE.\p"
	.string "I think you have what's needed to\n"
	.string "help him…$"

SootopolisCity_Text_KnowWhatsNeededToHelpHim:
	.string "STEVEN: I think you have what's\n"
	.string "needed to help him…$"

SootopolisCity_Text_NeverBeenToSkyPillar:
	.string "STEVEN: The SKY PILLAR…\p"
	.string "I've never been there.\n"
	.string "I wonder where it could be?$"

SootopolisCity_Text_SoThatsRayquaza:
	.string "STEVEN: So that's RAYQUAZA…\p"
	.string "It's incredible how the two rampaging\n"
	.string "POKéMON would flee from it in fear…$"

SootopolisCity_Text_MaxieArchieLeft:
	.string "STEVEN: It looks like both MAXIE and\n"
	.string "ARCHIE have gone away somewhere.\p"
	.string "Perhaps they've gone to MT. PYRE to\n"
	.string "return those ORBS…$"

SootopolisCity_Text_HaventYouScaledSkyPillar:
	.string "WALLACE: Oh?\n"
	.string "{PLAYER}{KUN}?\p"
	.string "Haven't you scaled the SKY PILLAR\n"
	.string "yet?\p"
	.string "I'm sure that you can make it to\n"
	.string "the top of the SKY PILLAR…$"

SootopolisCity_Text_AquaMagmaDidntMeanHarm:
	.string "WALLACE: {PLAYER}{KUN}…\p"
	.string "The leaders of TEAM MAGMA and AQUA,\n"
	.string "I don't think they meant harm.\p"
	.string "It wouldn't hurt to hear what they\n"
	.string "have to say for themselves.$"

SootopolisCity_Text_ThankYouForHelpAcceptThis:
	.string "WALLACE: {PLAYER}{KUN}…\n"
	.string "My eyes didn't deceive me.\p"
	.string "Thanks to your help, SOOTOPOLIS…\n"
	.string "No, all of HOENN was saved.\p"
	.string "On behalf of the people, I thank you.\p"
	.string "This is a gift from me.\n"
	.string "Please accept it.$"

SootopolisCity_Text_ExplainWaterfallGoToGym:
	.string "That HIDDEN MACHINE contains\n"
	.string "WATERFALL.\p"
	.string "If you have the RAIN BADGE, a POKéMON\n"
	.string "that has learned that HM move can\l"
	.string "force its way up waterfalls.\p"
	.string "And where does one get the RAIN BADGE?\n"
	.string "You know, don't you?\p"
	.string "That's right! You have to beat\n"
	.string "the SOOTOPOLIS GYM LEADER.\p"
	.string "When you're all set to go, step through\n"
	.string "that door.$"

SootopolisCity_Text_DazzledByMentor:
	.string "WALLACE: I'm sure that you will be\n"
	.string "dazzled by my mentor's breathtakingly\l"
	.string "elegant battle style.$"

@ ===========================================================================
@ EGG DROP HACK - SOOTOPOLIS MAIN STORY QUESTS (4)
@ Built by the Sootopolis town agent, 5 Dec 2026. Do NOT push - the
@ coordinator verifies and pushes. Shared-file spec (vars, flags,
@ trainers, quest-log rows, multichoice list) is in the agent's
@ report; nothing in this section defines a shared constant.
@
@ Gating, same for all four quests:
@ - The Dive and The Bake-Off open once the legendaries are calmed
@   (VAR_SOOTOPOLIS_CITY_STATE >= 5, set at SKY PILLAR). Before
@   that the town is in crisis and both givers say so.
@ - The Young Diver and The Cave Watcher open once WALLACE is
@   beaten (FLAG_BADGE08_GET, verified in SootopolisCity_Gym_1F:
@   setflag FLAG_BADGE08_GET). Their NPCs are hidden until then
@   (OnTransition safety net above; finisher also sets the three
@   hide flags at New Game). Quest-log rows must not show as
@   available before then.
@ - Markers: one OnFrame script, one-shot per entry (VAR_TEMP_3
@   gate, reset in OnTransition). addobject each bubbled NPC
@   first (spawn-rect rule); locked NPCs are only addobjected
@   behind the badge check, so addobject can never reveal a
@   hidden one.
@ - Reward order everywhere: closing msgbox first, then
@   closemessage, then reward giveitem(s), then setvar. Bag
@   checks and take-aways stay before the closing dialogue.
@ - Text: 1 idea per box, 1-2 sentences, max 2 lines per page
@   (\p after every 2 lines), lines <= 34 chars, no em dashes
@   inside .string blocks. Gender branches use checkplayergender
@   (VAR_RESULT: MALE = 0, FEMALE = 1); the rival is never
@   hardcoded as May in new text.
@ ===========================================================================

@ ===========================================================================
@ QUEST 1 - THE DIVE (open from VAR_SOOTOPOLIS_CITY_STATE 5)
@ Giver: DAN the diver at (17,43), west shore, facing the water.
@ The trench: three glint spots in Underwater_SootopolisCity,
@ found in order by following the hints - (6,7) a PEARL, (13,7)
@ a WATER SHARD, (11,5) the ring. Each spot is a coord trigger
@ gated on the quest var (see Underwater_SootopolisCity /
@ scripts.inc). All three spots are seabed tiles (metatile 552,
@ collision 0, elevation 3), on the walkable route from the dive
@ entry at (9,6). The player needs DIVE to get down there.
@ State var: VAR_SOOTOPOLIS_DIVE_QUEST (finisher: 0x4142):
@ 0 not offered, 1 searching (0 spots), 2 one spot found,
@ 3 two spots found, 4 ring found (ready to hand in), 5 done.
@ Reward: 1 UNCOMMON TOKEN + 2 COMMON TOKENS.
@ No trainer battles. No Eclipse thread - dark water, a lost
@ ring, and a diver who gets his grandfather's ring back.
@ ===========================================================================

SootopolisCity_EventScript_Diver::
	lock
	faceplayer
	goto_if_eq VAR_SOOTOPOLIS_DIVE_QUEST, 5, SootopolisCity_EventScript_DiveDone
	goto_if_eq VAR_SOOTOPOLIS_DIVE_QUEST, 4, SootopolisCity_EventScript_DiveHandIn
	goto_if_between VAR_SOOTOPOLIS_DIVE_QUEST, 1, 3, SootopolisCity_EventScript_DiveReminder
	goto_if_lt VAR_SOOTOPOLIS_CITY_STATE, 5, SootopolisCity_EventScript_DiveNotYet
	msgbox SootopolisCity_Text_DiveOffer, MSGBOX_DEFAULT
	closemessage
	msgbox SootopolisCity_Text_DiveOfferAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SootopolisCity_EventScript_DiveDecline
	setvar VAR_SOOTOPOLIS_DIVE_QUEST, 1
	msgbox SootopolisCity_Text_DiveAccepted, MSGBOX_DEFAULT
	closemessage
	@ CUTSCENE - "The lost ring": DAN turns to the water he
	@ is about to send the player into, looks at it a beat,
	@ then turns back. One gesture, no speech.
	applymovement LOCALID_SOOTOPOLIS_DIVER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	delay 30
	applymovement LOCALID_SOOTOPOLIS_DIVER, Common_Movement_FacePlayer
	waitmovement 0
	release
	end

SootopolisCity_EventScript_DiveNotYet::
	msgbox SootopolisCity_Text_DiveNotYet, MSGBOX_DEFAULT
	release
	end

SootopolisCity_EventScript_DiveDecline::
	msgbox SootopolisCity_Text_DiveDecline, MSGBOX_DEFAULT
	release
	end

SootopolisCity_EventScript_DiveReminder::
	msgbox SootopolisCity_Text_DiveReminder, MSGBOX_DEFAULT
	release
	end

SootopolisCity_EventScript_DiveDone::
	msgbox SootopolisCity_Text_DiveDone, MSGBOX_DEFAULT
	release
	end

SootopolisCity_EventScript_DiveHandIn::
	msgbox SootopolisCity_Text_DiveHandIn, MSGBOX_DEFAULT
	closemessage
	@ Bag space for BOTH rewards is checked before anything is
	@ given, so a full bag keeps the quest ready (var stays 4).
	checkitemspace ITEM_UNCOMMON_TOKEN
	goto_if_eq VAR_RESULT, FALSE, SootopolisCity_EventScript_DiveNoRoom
	checkitemspace ITEM_COMMON_TOKEN, 2
	goto_if_eq VAR_RESULT, FALSE, SootopolisCity_EventScript_DiveNoRoom
	msgbox SootopolisCity_Text_DiveReward, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_UNCOMMON_TOKEN
	giveitem ITEM_COMMON_TOKEN, 2
	setvar VAR_SOOTOPOLIS_DIVE_QUEST, 5
	release
	end

SootopolisCity_EventScript_DiveNoRoom::
	msgbox SootopolisCity_Text_DiveNoRoom, MSGBOX_DEFAULT
	release
	end

SootopolisCity_Text_DiveNotYet:
	.string "Not now. The sea's gone mad.\n"
	.string "Ask me when the sky calms down.$"

SootopolisCity_Text_DiveOffer:
	.string "I'm DAN. I dive the trench\n"
	.string "below SOOTOPOLIS.\p"
	.string "I lost my ring down there.\n"
	.string "It's dark, and I can't find it.$"

SootopolisCity_Text_DiveOfferAsk:
	.string "Dive down and find my ring?\n"
	.string "I'll pay you in TOKENS.$"

SootopolisCity_Text_DiveAccepted:
	.string "Thank you! The trench is\n"
	.string "south of here, under the lake.\p"
	.string "Dive where the water turns\n"
	.string "dark. You'll know it.$"

SootopolisCity_Text_DiveDecline:
	.string "I see. The ring can wait.\n"
	.string "The trench isn't going anywhere.$"

SootopolisCity_Text_DiveReminder:
	.string "The ring is in the trench,\n"
	.string "south of here, under the lake.\p"
	.string "You'll need DIVE to get down.\n"
	.string "The water turns dark there.$"

SootopolisCity_Text_DiveHandIn:
	.string "That's it! That's my ring!\n"
	.string "You found it in the dark!\p"
	.string "I thought it was gone for\n"
	.string "good. Thank you.$"

SootopolisCity_Text_DiveReward:
	.string "Here - take these TOKENS.\n"
	.string "You earned every one.$"

SootopolisCity_Text_DiveNoRoom:
	.string "Your bag is full.\n"
	.string "Make some room and come back.$"

SootopolisCity_Text_DiveDone:
	.string "That ring was my grandfather's.\n"
	.string "I dive with it on, always.$"

@ ===========================================================================
@ QUEST 2 - THE BAKE-OFF (open from VAR_SOOTOPOLIS_CITY_STATE 5)
@ Giver: MARA the cook at (43,37), by the POKéMON CENTER plaza.
@ Beat 1: gather three ingredients - SHOAL SALT and a SHOAL
@ SHELL from SHOAL CAVE (vanilla item balls, still there), and
@ one sweet berry, FIGY or IAPAPA, from KIRI at (9,43), who
@ hands out one of the two daily. MARA cooks the festival dish.
@ Beat 2: BRUNO, the rival cook at (28,33) on the gym plaza,
@ says his dish is better. He appears (hide flag cleared) once
@ the dish is cooked, and the player beats him in a trainer
@ battle. MARA then gives the festival verdict and the reward.
@ State var: VAR_SOOTOPOLIS_BAKE_QUEST (finisher: 0x4143):
@ 0 not offered, 1 gathering, 2 dish cooked (BRUNO waiting),
@ 3 BRUNO beaten (ready for the verdict), 4 done.
@ Trainer: TRAINER_SOOTOPOLIS_RIVAL_COOK (finisher: 1067).
@ Reward: 3 COMMON TOKENS.
@ No Eclipse thread - three ingredients, a festival, and a cook
@ who settles arguments with a battle.
@ ===========================================================================

SootopolisCity_EventScript_Cook::
	lock
	faceplayer
	goto_if_eq VAR_SOOTOPOLIS_BAKE_QUEST, 4, SootopolisCity_EventScript_BakeDone
	goto_if_eq VAR_SOOTOPOLIS_BAKE_QUEST, 3, SootopolisCity_EventScript_BakeVerdict
	goto_if_eq VAR_SOOTOPOLIS_BAKE_QUEST, 2, SootopolisCity_EventScript_BakeCookedReminder
	goto_if_eq VAR_SOOTOPOLIS_BAKE_QUEST, 1, SootopolisCity_EventScript_BakeCheck
	goto_if_lt VAR_SOOTOPOLIS_CITY_STATE, 5, SootopolisCity_EventScript_BakeNotYet
	msgbox SootopolisCity_Text_BakeOffer, MSGBOX_DEFAULT
	closemessage
	msgbox SootopolisCity_Text_BakeOfferAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SootopolisCity_EventScript_BakeDecline
	setvar VAR_SOOTOPOLIS_BAKE_QUEST, 1
	msgbox SootopolisCity_Text_BakeAccepted, MSGBOX_DEFAULT
	release
	end

SootopolisCity_EventScript_BakeNotYet::
	msgbox SootopolisCity_Text_BakeNotYet, MSGBOX_DEFAULT
	release
	end

SootopolisCity_EventScript_BakeDecline::
	msgbox SootopolisCity_Text_BakeDecline, MSGBOX_DEFAULT
	release
	end

SootopolisCity_EventScript_BakeCookedReminder::
	msgbox SootopolisCity_Text_BakeCookedReminder, MSGBOX_DEFAULT
	release
	end

SootopolisCity_EventScript_BakeDone::
	msgbox SootopolisCity_Text_BakeDone, MSGBOX_DEFAULT
	release
	end

@ State 1: check the bag. Salt and shell first; if either is
@ missing the generic reminder names all three. If both are
@ there but no berry, a shorter reminder says just the berry.
SootopolisCity_EventScript_BakeCheck::
	checkitem ITEM_SHOAL_SALT
	goto_if_eq VAR_RESULT, FALSE, SootopolisCity_EventScript_BakeReminder
	checkitem ITEM_SHOAL_SHELL
	goto_if_eq VAR_RESULT, FALSE, SootopolisCity_EventScript_BakeReminder
	checkitem ITEM_FIGY_BERRY
	goto_if_eq VAR_RESULT, TRUE, SootopolisCity_EventScript_BakeCookFigy
	checkitem ITEM_IAPAPA_BERRY
	goto_if_eq VAR_RESULT, TRUE, SootopolisCity_EventScript_BakeCookIapapa
	msgbox SootopolisCity_Text_BakeReminderBerryOnly, MSGBOX_DEFAULT
	release
	end

SootopolisCity_EventScript_BakeReminder::
	msgbox SootopolisCity_Text_BakeReminder, MSGBOX_DEFAULT
	release
	end

@ No reward is paid at the cooking step (the TOKENS come at
@ the verdict), so there is no bag check here - the
@ ingredients are taken, the dish is cooked, and the bag
@ check happens at the verdict instead.
SootopolisCity_EventScript_BakeCookFigy::
	removeitem ITEM_SHOAL_SALT
	removeitem ITEM_SHOAL_SHELL
	removeitem ITEM_FIGY_BERRY
	goto SootopolisCity_EventScript_BakeStir

SootopolisCity_EventScript_BakeCookIapapa::
	removeitem ITEM_SHOAL_SALT
	removeitem ITEM_SHOAL_SHELL
	removeitem ITEM_IAPAPA_BERRY
	goto SootopolisCity_EventScript_BakeStir

SootopolisCity_EventScript_BakeNoRoom::
	msgbox SootopolisCity_Text_BakeNoRoom, MSGBOX_DEFAULT
	release
	end

@ CUTSCENE - "The festival dish": MARA stirs the pot (a turn
@ in place each way), the done-bell rings, she tastes it, and
@ she sends the player to BRUNO. BRUNO appears on the plaza.
SootopolisCity_EventScript_BakeStir::
	msgbox SootopolisCity_Text_BakeCooking, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_SOOTOPOLIS_COOK, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	applymovement LOCALID_SOOTOPOLIS_COOK, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	playse SE_DING_DONG
	delay 20
	msgbox SootopolisCity_Text_BakeCookDone, MSGBOX_DEFAULT
	closemessage
	msgbox SootopolisCity_Text_BakeCookRival, MSGBOX_DEFAULT
	closemessage
	setvar VAR_SOOTOPOLIS_BAKE_QUEST, 2
	clearflag FLAG_HIDE_SOOTOPOLIS_CITY_RIVAL_COOK
	addobject LOCALID_SOOTOPOLIS_RIVAL_COOK
	release
	end

SootopolisCity_EventScript_BakeVerdict::
	msgbox SootopolisCity_Text_BakeVerdict, MSGBOX_DEFAULT
	closemessage
	checkitemspace ITEM_COMMON_TOKEN, 3
	goto_if_eq VAR_RESULT, FALSE, SootopolisCity_EventScript_BakeNoRoom
	msgbox SootopolisCity_Text_BakeReward, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_COMMON_TOKEN, 3
	setvar VAR_SOOTOPOLIS_BAKE_QUEST, 4
	release
	end

@ BRUNO the rival cook. Talk-started battle, so plain
@ trainerbattle_single (the cutscene-battle rule only applies
@ to battles the player does NOT start by talking). A loss
@ whites out as normal and the var stays 2, so he re-offers.
SootopolisCity_EventScript_RivalCook::
	lock
	faceplayer
	goto_if_eq VAR_SOOTOPOLIS_BAKE_QUEST, 4, SootopolisCity_EventScript_BrunoDone
	goto_if_eq VAR_SOOTOPOLIS_BAKE_QUEST, 3, SootopolisCity_EventScript_BrunoBeaten
	goto_if_ne VAR_SOOTOPOLIS_BAKE_QUEST, 2, SootopolisCity_EventScript_BrunoDone
	playse SE_PIN
	applymovement LOCALID_SOOTOPOLIS_RIVAL_COOK, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_SOOTOPOLIS_RIVAL_COOK, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox SootopolisCity_Text_BrunoChallenge, MSGBOX_DEFAULT
	closemessage
	trainerbattle_single TRAINER_SOOTOPOLIS_RIVAL_COOK, SootopolisCity_Text_BrunoIntro, SootopolisCity_Text_BrunoDefeat
	msgbox SootopolisCity_Text_BrunoConcede, MSGBOX_DEFAULT
	closemessage
	setvar VAR_SOOTOPOLIS_BAKE_QUEST, 3
	release
	end

SootopolisCity_EventScript_BrunoBeaten::
	msgbox SootopolisCity_Text_BrunoBeaten, MSGBOX_DEFAULT
	release
	end

SootopolisCity_EventScript_BrunoDone::
	msgbox SootopolisCity_Text_BrunoDone, MSGBOX_DEFAULT
	release
	end

SootopolisCity_Text_BakeNotYet:
	.string "The festival's on hold\n"
	.string "till the sky calms down.\p"
	.string "Come back when the town\n"
	.string "is celebrating again.$"

SootopolisCity_Text_BakeOffer:
	.string "I'm MARA. I cook for the\n"
	.string "festival, and I'm short.\p"
	.string "I need SHOAL SALT, a SHOAL\n"
	.string "SHELL, and one sweet berry.$"

SootopolisCity_Text_BakeOfferAsk:
	.string "Bring me all three, and\n"
	.string "I'll cook the festival dish?$"

SootopolisCity_Text_BakeAccepted:
	.string "Thank you! Salt and shell\n"
	.string "come from SHOAL CAVE.\p"
	.string "Go at low tide. KIRI, by the\n"
	.string "west shore, hands out berries.$"

SootopolisCity_Text_BakeDecline:
	.string "No rush. The pot can wait.\n"
	.string "The festival can't, though.$"

SootopolisCity_Text_BakeReminder:
	.string "I still need SHOAL SALT,\n"
	.string "a SHOAL SHELL, and a berry.\p"
	.string "Salt and shell are in\n"
	.string "SHOAL CAVE. Ask KIRI for a berry.$"

SootopolisCity_Text_BakeReminderBerryOnly:
	.string "Salt and shell, done.\n"
	.string "Just one sweet berry to go!$"

SootopolisCity_Text_BakeCooking:
	.string "Watch the pot now.\n"
	.string "Salt, shell, berry, in!$"

SootopolisCity_Text_BakeCookDone:
	.string "There! Taste it.\n"
	.string "Sweet salt sea, in one spoon.\p"
	.string "The festival will love this.\n"
	.string "You saved my stall, dear.$"

SootopolisCity_Text_BakeCookRival:
	.string "But BRUNO, the cook at\n"
	.string "the plaza, says his dish\p"
	.string "is better. Go and prove\n"
	.string "him wrong, with a battle!$"

SootopolisCity_Text_BakeCookedReminder:
	.string "BRUNO is at the plaza.\n"
	.string "Show him what a real dish is!$"

SootopolisCity_Text_BakeVerdict:
	.string "BRUNO lost? Ha!\n"
	.string "The judges tasted both dishes.\p"
	.string "Mine won. The festival\n"
	.string "loves it. Thank you, dear!$"

SootopolisCity_Text_BakeReward:
	.string "Take these TOKENS.\n"
	.string "The festival pays its cooks.$"

SootopolisCity_Text_BakeNoRoom:
	.string "My hands are full of dough!\n"
	.string "Come back when your bag isn't.$"

SootopolisCity_Text_BakeDone:
	.string "The dish sold out by noon!\n"
	.string "They're still talking about it.$"

SootopolisCity_Text_BrunoChallenge:
	.string "So you're MARA's errand\n"
	.string "runner? Her dish beat mine?\p"
	.string "My fire is hotter than\n"
	.string "her pot. Prove me wrong!$"

SootopolisCity_Text_BrunoIntro:
	.string "My dish, my fire, my rules.\n"
	.string "Taste defeat!$"

SootopolisCity_Text_BrunoDefeat:
	.string "Burned... My fire's gone out.\n"
	.string "MARA wins. Fair and square.$"

SootopolisCity_Text_BrunoConcede:
	.string "Go on. Tell MARA she won.\n"
	.string "I'll be at the plaza, sulking.$"

SootopolisCity_Text_BrunoBeaten:
	.string "MARA's waiting for you.\n"
	.string "Go on, before I change my mind.$"

SootopolisCity_Text_BrunoDone:
	.string "Next year, I win.\n"
	.string "Next year, MARA. Just wait.$"

@ ===========================================================================
@ QUEST 3 - THE YOUNG DIVER (locked until FLAG_BADGE08_GET)
@ Giver: FINN, a young diver at (17,42), west shore, next to DAN.
@ Beat 1: FINN wants to be strong but has nothing to train with.
@ The player gives him an egg (ChoosePartyMon + IsSelectedMonEgg
@ + only-mon guard, Oldale/Birch pattern). The egg's species is
@ kept in VAR_SOOTOPOLIS_SPONSOR_SPECIES so the payoff names it.
@ Beat 2: come back tomorrow. The day gate is a daily flag
@ (FLAG_DAILY_SOOTOPOLIS_SPONSOR_GIVEN, cleared once a day by
@ dotimebasedevents, same as KIRI's daily berry flag): while it
@ is set FINN is still training; once it clears, the egg has
@ hatched and grown. Beat 3: FINN challenges the player to a
@ trainer battle to show how strong they got. The reward is
@ paid after the battle, and a re-talk after a win skips
@ straight to the reward (checktrainerflag).
@ Eclipse (SUBTLE): FINN says a nice lady - a nice young man
@ for a girl player - gave him his first egg, and gives eggs to
@ young TRAINERS all over HOENN. That is the rival, branched by
@ gender. He does not know her/his name.
@ State var: VAR_SOOTOPOLIS_SPONSOR_QUEST (finisher: 0x4144):
@ 0 not offered (locked), 1 active (no egg yet), 2 egg given
@ (waiting a day), 3 hatched (battle pending), 4 done.
@ Trainer: TRAINER_SOOTOPOLIS_YOUNG_DIVER (finisher: 1068).
@ Reward: 1 UNCOMMON TOKEN + 2 COMMON TOKENS.
@ ===========================================================================

SootopolisCity_EventScript_YoungDiver::
	lock
	faceplayer
	goto_if_eq VAR_SOOTOPOLIS_SPONSOR_QUEST, 4, SootopolisCity_EventScript_SponsorDone
	goto_if_eq VAR_SOOTOPOLIS_SPONSOR_QUEST, 3, SootopolisCity_EventScript_SponsorBattleReady
	goto_if_eq VAR_SOOTOPOLIS_SPONSOR_QUEST, 2, SootopolisCity_EventScript_SponsorReturn
	goto_if_eq VAR_SOOTOPOLIS_SPONSOR_QUEST, 1, SootopolisCity_EventScript_SponsorPending
	goto_if_unset FLAG_BADGE08_GET, SootopolisCity_EventScript_SponsorLocked
	@ Gender-branched offer: the "nice lady" is MAY for a boy
	@ player, the "nice young man" is BRENDAN for a girl
	@ player. Never hardcoded.
	checkplayergender
	goto_if_eq VAR_RESULT, FEMALE, SootopolisCity_EventScript_SponsorOfferBrendan
	msgbox SootopolisCity_Text_SponsorOfferMay, MSGBOX_DEFAULT
	closemessage
	goto SootopolisCity_EventScript_SponsorOfferAsk

SootopolisCity_EventScript_SponsorOfferBrendan::
	msgbox SootopolisCity_Text_SponsorOfferBrendan, MSGBOX_DEFAULT
	closemessage
	goto SootopolisCity_EventScript_SponsorOfferAsk

SootopolisCity_EventScript_SponsorOfferAsk::
	msgbox SootopolisCity_Text_SponsorOfferAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SootopolisCity_EventScript_SponsorDecline
	setvar VAR_SOOTOPOLIS_SPONSOR_QUEST, 1
	goto SootopolisCity_EventScript_SponsorChoose

SootopolisCity_EventScript_SponsorLocked::
	msgbox SootopolisCity_Text_SponsorLocked, MSGBOX_DEFAULT
	release
	end

SootopolisCity_EventScript_SponsorDecline::
	msgbox SootopolisCity_Text_SponsorDecline, MSGBOX_DEFAULT
	release
	end

SootopolisCity_EventScript_SponsorPending::
	msgbox SootopolisCity_Text_SponsorPending, MSGBOX_DEFAULT
	closemessage
	goto SootopolisCity_EventScript_SponsorChoose

SootopolisCity_EventScript_SponsorDone::
	msgbox SootopolisCity_Text_SponsorDone, MSGBOX_DEFAULT
	release
	end

@ The egg handover (Oldale Q2 / Birch research pattern):
@ CountPartyEggs, ChoosePartyMon, IsSelectedMonEgg, only-mon
@ guard, GetSelectedMonNicknameAndSpecies. The species is kept
@ in VAR_SOOTOPOLIS_SPONSOR_SPECIES for the hatch payoff.
SootopolisCity_EventScript_SponsorChoose::
	specialvar VAR_RESULT, CountPartyEggs
	goto_if_eq VAR_RESULT, 0, SootopolisCity_EventScript_SponsorNoEggs
	msgbox SootopolisCity_Text_SponsorChooseEgg, MSGBOX_DEFAULT
	special ChoosePartyMon
	goto_if_ge VAR_0x8004, PARTY_SIZE, SootopolisCity_EventScript_SponsorCancelled
	special IsSelectedMonEgg
	goto_if_eq VAR_RESULT, FALSE, SootopolisCity_EventScript_SponsorNotEgg
	getpartysize
	goto_if_eq VAR_RESULT, 1, SootopolisCity_EventScript_SponsorOnlyMon
	specialvar VAR_RESULT, GetSelectedMonNicknameAndSpecies
	copyvar VAR_SOOTOPOLIS_SPONSOR_SPECIES, VAR_RESULT
	bufferspeciesname STR_VAR_1, VAR_RESULT
	msgbox SootopolisCity_Text_SponsorConfirm, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SootopolisCity_EventScript_SponsorChoose
	@ Take-away before the dialogue: the egg leaves the party
	@ here, then FINN reacts to it.
	special RemoveSelectedPartyMon
	setvar VAR_SOOTOPOLIS_SPONSOR_QUEST, 2
	setflag FLAG_DAILY_SOOTOPOLIS_SPONSOR_GIVEN
	playse SE_PIN
	applymovement LOCALID_SOOTOPOLIS_YOUNG_DIVER, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_SOOTOPOLIS_YOUNG_DIVER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox SootopolisCity_Text_SponsorGiven, MSGBOX_DEFAULT
	release
	end

SootopolisCity_EventScript_SponsorNoEggs::
	msgbox SootopolisCity_Text_SponsorNoEggs, MSGBOX_DEFAULT
	release
	end

SootopolisCity_EventScript_SponsorNotEgg::
	msgbox SootopolisCity_Text_SponsorNotEgg, MSGBOX_DEFAULT
	closemessage
	goto SootopolisCity_EventScript_SponsorChoose

SootopolisCity_EventScript_SponsorOnlyMon::
	msgbox SootopolisCity_Text_SponsorOnlyMon, MSGBOX_DEFAULT
	closemessage
	goto SootopolisCity_EventScript_SponsorChoose

SootopolisCity_EventScript_SponsorCancelled::
	msgbox SootopolisCity_Text_SponsorCancelled, MSGBOX_DEFAULT
	release
	end

@ State 2: the day gate. dotimebasedevents clears the daily
@ flag once a day, same as KIRI's berry flag. Flag set means
@ FINN is still training; flag cleared means a new day, and
@ the egg has hatched.
SootopolisCity_EventScript_SponsorReturn::
	dotimebasedevents
	goto_if_set FLAG_DAILY_SOOTOPOLIS_SPONSOR_GIVEN, SootopolisCity_EventScript_SponsorGivenToday
	@ CUTSCENE - "It hatched!": FINN jumps when he sees the
	@ player, then shows off the hatched POKéMON by name.
	playse SE_PIN
	applymovement LOCALID_SOOTOPOLIS_YOUNG_DIVER, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_SOOTOPOLIS_YOUNG_DIVER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	delay 10
	applymovement LOCALID_SOOTOPOLIS_YOUNG_DIVER, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	bufferspeciesname STR_VAR_1, VAR_SOOTOPOLIS_SPONSOR_SPECIES
	msgbox SootopolisCity_Text_SponsorHatched, MSGBOX_DEFAULT
	closemessage
	setvar VAR_SOOTOPOLIS_SPONSOR_QUEST, 3
	goto SootopolisCity_EventScript_SponsorChallenge

SootopolisCity_EventScript_SponsorGivenToday::
	msgbox SootopolisCity_Text_SponsorGivenToday, MSGBOX_DEFAULT
	release
	end

@ State 3: if the battle was already won, skip straight to
@ the reward (a full bag on the first try leaves the quest
@ here, and FINN must not re-challenge a battle already won).
SootopolisCity_EventScript_SponsorBattleReady::
	checktrainerflag TRAINER_SOOTOPOLIS_YOUNG_DIVER
	goto_if_eq VAR_RESULT, TRUE, SootopolisCity_EventScript_SponsorReward
	goto SootopolisCity_EventScript_SponsorChallenge

@ Talk-started battle, so plain trainerbattle_single. A loss
@ whites out as normal and the var stays 3, so FINN re-offers.
SootopolisCity_EventScript_SponsorChallenge::
	msgbox SootopolisCity_Text_SponsorChallengeAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SootopolisCity_EventScript_SponsorChallengeDecline
	trainerbattle_single TRAINER_SOOTOPOLIS_YOUNG_DIVER, SootopolisCity_Text_SponsorIntro, SootopolisCity_Text_SponsorDefeat
	msgbox SootopolisCity_Text_SponsorWon, MSGBOX_DEFAULT
	closemessage
	goto SootopolisCity_EventScript_SponsorReward

SootopolisCity_EventScript_SponsorChallengeDecline::
	msgbox SootopolisCity_Text_SponsorChallengeDecline, MSGBOX_DEFAULT
	release
	end

SootopolisCity_EventScript_SponsorReward::
	checkitemspace ITEM_UNCOMMON_TOKEN
	goto_if_eq VAR_RESULT, FALSE, SootopolisCity_EventScript_SponsorNoRoom
	checkitemspace ITEM_COMMON_TOKEN, 2
	goto_if_eq VAR_RESULT, FALSE, SootopolisCity_EventScript_SponsorNoRoom
	msgbox SootopolisCity_Text_SponsorReward, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_UNCOMMON_TOKEN
	giveitem ITEM_COMMON_TOKEN, 2
	setvar VAR_SOOTOPOLIS_SPONSOR_QUEST, 4
	release
	end

SootopolisCity_EventScript_SponsorNoRoom::
	msgbox SootopolisCity_Text_SponsorNoRoom, MSGBOX_DEFAULT
	release
	end

SootopolisCity_Text_SponsorLocked:
	.string "I'm training to be strong.\n"
	.string "Come back after the GYM.$"

SootopolisCity_Text_SponsorOfferMay:
	.string "I'm FINN. I want to be\n"
	.string "strong, like the divers.\p"
	.string "A nice lady gave me my first\n"
	.string "egg. She gives eggs to young\p"
	.string "TRAINERS all over HOENN.$"

SootopolisCity_Text_SponsorOfferBrendan:
	.string "I'm FINN. I want to be\n"
	.string "strong, like the divers.\p"
	.string "A nice young man gave me\n"
	.string "my first egg once. He gives\p"
	.string "eggs to young TRAINERS\n"
	.string "all over HOENN.$"

SootopolisCity_Text_SponsorOfferAsk:
	.string "I've got nothing to train\n"
	.string "with. Give me an egg to raise?$"

SootopolisCity_Text_SponsorDecline:
	.string "Oh. Okay.\n"
	.string "I'll keep watching the divers.$"

SootopolisCity_Text_SponsorPending:
	.string "Got an egg for me?\n"
	.string "Any egg will do!$"

SootopolisCity_Text_SponsorChooseEgg:
	.string "Pick an egg from your party.\n"
	.string "Any egg will do!$"

SootopolisCity_Text_SponsorConfirm:
	.string "Hand over your {STR_VAR_1}\n"
	.string "EGG for FINN to raise?$"

SootopolisCity_Text_SponsorGiven:
	.string "Really? Thank you!\n"
	.string "I'll train it every day.\p"
	.string "Come back tomorrow, and\n"
	.string "I'll show you how strong it got!$"

SootopolisCity_Text_SponsorNoEggs:
	.string "You don't have an egg?\n"
	.string "Come back when you do.$"

SootopolisCity_Text_SponsorNotEgg:
	.string "That's not an egg!\n"
	.string "Pick an egg from your party.$"

SootopolisCity_Text_SponsorOnlyMon:
	.string "That's your only POKéMON!\n"
	.string "I can't take your last one.$"

SootopolisCity_Text_SponsorCancelled:
	.string "Changed your mind?\n"
	.string "The offer stands, you know.$"

SootopolisCity_Text_SponsorGivenToday:
	.string "I'm training it right now!\n"
	.string "Come back tomorrow, okay?$"

SootopolisCity_Text_SponsorHatched:
	.string "Look! My {STR_VAR_1} hatched!\n"
	.string "It's so much stronger now!\p"
	.string "I trained it every day,\n"
	.string "just like I promised.$"

SootopolisCity_Text_SponsorChallengeAsk:
	.string "Battle me! Let's see how\n"
	.string "strong we got, you and me?$"

SootopolisCity_Text_SponsorChallengeDecline:
	.string "Come back when you're ready.\n"
	.string "We'll be training till then.$"

SootopolisCity_Text_SponsorIntro:
	.string "Watch how strong we got!\n"
	.string "You gave me this chance!$"

SootopolisCity_Text_SponsorDefeat:
	.string "Wow... You're really strong.\n"
	.string "I'll train even harder!$"

SootopolisCity_Text_SponsorWon:
	.string "That was great! My POKéMON\n"
	.string "and I gave it everything.\p"
	.string "You're the best trainer\n"
	.string "I've ever battled!$"

SootopolisCity_Text_SponsorReward:
	.string "You gave me a start.\n"
	.string "Take these TOKENS, please.$"

SootopolisCity_Text_SponsorNoRoom:
	.string "Your bag is full.\n"
	.string "Come back when you've room.$"

SootopolisCity_Text_SponsorDone:
	.string "My POKéMON and I train\n"
	.string "every day now. Watch us!$"

@ ===========================================================================
@ QUEST 4 - THE CAVE WATCHER (locked until FLAG_BADGE08_GET)
@ Giver: OFFICER REED at (30,17), at the cave mouth. The subject
@ is the watcher at (32,17). NOTHING here touches the RAYQUAZA
@ / CAVE OF ORIGIN story events - the quest only adds the
@ officer and the watcher outside the cave, and its own grunt.
@ Beat 1: interrogation. The watcher answers three questions,
@ but only in the right order - cave, then pocket, then payer.
@ The officer hints the order ("Start soft"). A wrong question
@ shuts him down for that talk (stage unchanged). The list is a
@ multichoice (finisher: MULTI_WATCHER_QUESTIONS, repurposing
@ MULTI_UNUSED_9): "Why watch the cave?", "What's in your
@ pocket?", "Who pays you?", "Leave him alone."
@ Beat 2: after he cracks, the player goes back to check on
@ him - and an ECLIPSE grunt (never named as such; he says
@ "the buyer") tries to silence him. Cutscene ambush battle:
@ setvar VAR_LAST_TALKED + trainerbattle_object (the player
@ does NOT start this battle by talking to the grunt). The
@ grunt slips away after losing (no walk-out: every tile
@ around the cave mouth is rock except the pockets).
@ Beat 3: report to the officer for the reward.
@ Eclipse (SUBTLE, the hottest clue before the ELITE FOUR): he
@ was paid in TOKENS to watch the cave and report who goes in.
@ He never saw the buyer's face. Once, a boat slipped in after
@ dark - the night ship from the escalation thread.
@ State var: VAR_SOOTOPOLIS_WATCHER_QUEST (finisher: 0x4146):
@ 0 not offered (locked), 1 active, 2 cave asked, 3 pocket
@ asked, 4 cracked, 5 grunt beaten (ready to report), 6 done.
@ Trainer: TRAINER_SOOTOPOLIS_ECLIPSE_GRUNT (finisher: 1069).
@ Reward: 2 UNCOMMON TOKENS.
@ ===========================================================================

SootopolisCity_EventScript_CaveOfficer::
	lock
	faceplayer
	goto_if_eq VAR_SOOTOPOLIS_WATCHER_QUEST, 6, SootopolisCity_EventScript_OfficerDone
	goto_if_eq VAR_SOOTOPOLIS_WATCHER_QUEST, 5, SootopolisCity_EventScript_OfficerHandIn
	goto_if_eq VAR_SOOTOPOLIS_WATCHER_QUEST, 4, SootopolisCity_EventScript_OfficerCheckOnHim
	goto_if_between VAR_SOOTOPOLIS_WATCHER_QUEST, 1, 3, SootopolisCity_EventScript_OfficerReminder
	goto_if_unset FLAG_BADGE08_GET, SootopolisCity_EventScript_OfficerLocked
	msgbox SootopolisCity_Text_OfficerOffer, MSGBOX_DEFAULT
	closemessage
	msgbox SootopolisCity_Text_OfficerOfferAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SootopolisCity_EventScript_OfficerDecline
	setvar VAR_SOOTOPOLIS_WATCHER_QUEST, 1
	msgbox SootopolisCity_Text_OfficerAccept, MSGBOX_DEFAULT
	closemessage
	@ CUTSCENE - "The job": REED looks east, at the watcher
	@ by the cave mouth, then back at the player. One look.
	applymovement LOCALID_SOOTOPOLIS_CAVE_OFFICER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	delay 20
	applymovement LOCALID_SOOTOPOLIS_CAVE_OFFICER, Common_Movement_FacePlayer
	waitmovement 0
	release
	end

SootopolisCity_EventScript_OfficerLocked::
	msgbox SootopolisCity_Text_OfficerLocked, MSGBOX_DEFAULT
	release
	end

SootopolisCity_EventScript_OfficerDecline::
	msgbox SootopolisCity_Text_OfficerDecline, MSGBOX_DEFAULT
	release
	end

SootopolisCity_EventScript_OfficerReminder::
	msgbox SootopolisCity_Text_OfficerReminder, MSGBOX_DEFAULT
	release
	end

SootopolisCity_EventScript_OfficerCheckOnHim::
	msgbox SootopolisCity_Text_OfficerCheckOnHim, MSGBOX_DEFAULT
	release
	end

SootopolisCity_EventScript_OfficerDone::
	msgbox SootopolisCity_Text_OfficerDone, MSGBOX_DEFAULT
	release
	end

SootopolisCity_EventScript_OfficerHandIn::
	msgbox SootopolisCity_Text_OfficerHandIn, MSGBOX_DEFAULT
	closemessage
	checkitemspace ITEM_UNCOMMON_TOKEN, 2
	goto_if_eq VAR_RESULT, FALSE, SootopolisCity_EventScript_OfficerNoRoom
	msgbox SootopolisCity_Text_OfficerReward, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_UNCOMMON_TOKEN, 2
	setvar VAR_SOOTOPOLIS_WATCHER_QUEST, 6
	release
	end

SootopolisCity_EventScript_OfficerNoRoom::
	msgbox SootopolisCity_Text_OfficerNoRoom, MSGBOX_DEFAULT
	release
	end

SootopolisCity_EventScript_CaveWatcher::
	lock
	faceplayer
	goto_if_eq VAR_SOOTOPOLIS_WATCHER_QUEST, 6, SootopolisCity_EventScript_WatcherDone
	goto_if_eq VAR_SOOTOPOLIS_WATCHER_QUEST, 5, SootopolisCity_EventScript_WatcherReport
	goto_if_eq VAR_SOOTOPOLIS_WATCHER_QUEST, 4, SootopolisCity_EventScript_WatcherAmbush
	goto_if_between VAR_SOOTOPOLIS_WATCHER_QUEST, 1, 3, SootopolisCity_EventScript_WatcherInterrogate
	msgbox SootopolisCity_Text_WatcherDeflect, MSGBOX_DEFAULT
	release
	end

SootopolisCity_EventScript_WatcherDone::
	msgbox SootopolisCity_Text_WatcherDone, MSGBOX_DEFAULT
	release
	end

SootopolisCity_EventScript_WatcherReport::
	msgbox SootopolisCity_Text_WatcherReport, MSGBOX_DEFAULT
	release
	end

@ The interrogation. One question at a time, in the right
@ order: cave (stage 1), pocket (stage 2), payer (stage 3).
@ A wrong question shuts him down; the stage does not change.
@ B backs out of the menu, as does "Leave him alone."
SootopolisCity_EventScript_WatcherInterrogate::
	multichoice 20, 8, MULTI_WATCHER_QUESTIONS, FALSE
	switch VAR_RESULT
	case 0, SootopolisCity_EventScript_WatcherAskCave
	case 1, SootopolisCity_EventScript_WatcherAskPocket
	case 2, SootopolisCity_EventScript_WatcherAskPayer
	case 3, SootopolisCity_EventScript_WatcherLeave
	case MULTI_B_PRESSED, SootopolisCity_EventScript_WatcherLeave
	release
	end

SootopolisCity_EventScript_WatcherAskCave::
	goto_if_ne VAR_SOOTOPOLIS_WATCHER_QUEST, 1, SootopolisCity_EventScript_WatcherShutdown
	msgbox SootopolisCity_Text_WatcherCaveAnswer, MSGBOX_DEFAULT
	closemessage
	setvar VAR_SOOTOPOLIS_WATCHER_QUEST, 2
	release
	end

SootopolisCity_EventScript_WatcherAskPocket::
	goto_if_ne VAR_SOOTOPOLIS_WATCHER_QUEST, 2, SootopolisCity_EventScript_WatcherShutdown
	msgbox SootopolisCity_Text_WatcherPocketAnswer, MSGBOX_DEFAULT
	closemessage
	setvar VAR_SOOTOPOLIS_WATCHER_QUEST, 3
	release
	end

SootopolisCity_EventScript_WatcherAskPayer::
	goto_if_ne VAR_SOOTOPOLIS_WATCHER_QUEST, 3, SootopolisCity_EventScript_WatcherShutdown
	@ CUTSCENE - "The crack": he looks left, looks right,
	@ checks no one is listening, then talks. The reveal is
	@ four short boxes, then the officer's job is done - the
	@ player only has to check on him.
	applymovement LOCALID_SOOTOPOLIS_CAVE_WATCHER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	applymovement LOCALID_SOOTOPOLIS_CAVE_WATCHER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	delay 30
	msgbox SootopolisCity_Text_WatcherCrack, MSGBOX_DEFAULT
	closemessage
	setvar VAR_SOOTOPOLIS_WATCHER_QUEST, 4
	release
	end

SootopolisCity_EventScript_WatcherShutdown::
	msgbox SootopolisCity_Text_WatcherShutdown, MSGBOX_DEFAULT
	release
	end

SootopolisCity_EventScript_WatcherLeave::
	msgbox SootopolisCity_Text_WatcherLeave, MSGBOX_DEFAULT
	release
	end

@ The ambush. The player talks to the watcher (state 4) and
@ the grunt appears to silence him. Cutscene battle: the
@ player does NOT start it by talking to the grunt, so it
@ needs BOTH setvar VAR_LAST_TALKED and trainerbattle_object.
@ A loss whites out as normal and the var stays 4, so the
@ ambush refires on the next talk.
SootopolisCity_EventScript_WatcherAmbush::
	msgbox SootopolisCity_Text_WatcherAmbushIntro, MSGBOX_DEFAULT
	closemessage
	clearflag FLAG_HIDE_SOOTOPOLIS_CITY_CAVE_GRUNT
	addobject LOCALID_SOOTOPOLIS_CAVE_GRUNT
	applymovement LOCALID_SOOTOPOLIS_CAVE_GRUNT, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_SOOTOPOLIS_CAVE_GRUNT, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox SootopolisCity_Text_GruntThreat, MSGBOX_DEFAULT
	closemessage
	setvar VAR_LAST_TALKED, LOCALID_SOOTOPOLIS_CAVE_GRUNT
	trainerbattle_object LOCALID_SOOTOPOLIS_CAVE_GRUNT, TRAINER_SOOTOPOLIS_ECLIPSE_GRUNT, SootopolisCity_Text_GruntIntro, SootopolisCity_Text_GruntDefeat
	playse SE_FLEE
	removeobject LOCALID_SOOTOPOLIS_CAVE_GRUNT
	setflag FLAG_HIDE_SOOTOPOLIS_CITY_CAVE_GRUNT
	msgbox SootopolisCity_Text_WatcherThanks, MSGBOX_DEFAULT
	closemessage
	setvar VAR_SOOTOPOLIS_WATCHER_QUEST, 5
	release
	end

SootopolisCity_Text_OfficerLocked:
	.string "No loitering by the cave.\n"
	.string "Come back after the GYM.$"

SootopolisCity_Text_OfficerOffer:
	.string "I'm OFFICER REED. That man\n"
	.string "has been hanging round the cave.\p"
	.string "He won't say why he's here.\n"
	.string "Get it out of him for me.$"

SootopolisCity_Text_OfficerOfferAsk:
	.string "Ask him the right questions,\n"
	.string "in the right order. Start soft?$"

SootopolisCity_Text_OfficerAccept:
	.string "Good. He's over there.\n"
	.string "Don't let him walk away.$"

SootopolisCity_Text_OfficerDecline:
	.string "Suit yourself. He isn't\n"
	.string "going anywhere. Yet.$"

SootopolisCity_Text_OfficerReminder:
	.string "He's still over there.\n"
	.string "Start with the cave.\p"
	.string "Then ask about the money.$"

SootopolisCity_Text_OfficerCheckOnHim:
	.string "He talked? Good work.\n"
	.string "Now go and check on him.\p"
	.string "He's our only witness.$"

SootopolisCity_Text_OfficerHandIn:
	.string "So it's true. Paid to watch,\n"
	.string "and he never saw a face.\p"
	.string "I'll put extra patrols on\n"
	.string "the cave. Take these.$"

SootopolisCity_Text_OfficerReward:
	.string "Two UNCOMMON TOKENS.\n"
	.string "That's the town's thanks.$"

SootopolisCity_Text_OfficerNoRoom:
	.string "Your bag is full.\n"
	.string "Come back when you've room.$"

SootopolisCity_Text_OfficerDone:
	.string "The cave's quiet now.\n"
	.string "I'm keeping it that way.$"

SootopolisCity_Text_WatcherDeflect:
	.string "Just looking at the cave.\n"
	.string "Pretty, isn't it?$"

SootopolisCity_Text_WatcherShutdown:
	.string "He folds his arms.\n"
	.string "He's done talking for now.$"

SootopolisCity_Text_WatcherLeave:
	.string "You step back.\n"
	.string "He watches the cave again.$"

SootopolisCity_Text_WatcherCaveAnswer:
	.string "The cave? I like the view.\n"
	.string "Old stones. Quiet air.\p"
	.string "...Something glints in his\n"
	.string "pocket as he talks.$"

SootopolisCity_Text_WatcherPocketAnswer:
	.string "My pocket? Nothing!\n"
	.string "Just... coins. For the ferry.\p"
	.string "He won't meet your eye.\n"
	.string "The coins are TOKENS.$"

SootopolisCity_Text_WatcherCrack:
	.string "All right. All right.\n"
	.string "I'm paid to watch the cave.\p"
	.string "TOKENS, left where I find\n"
	.string "them. I report who goes in.\p"
	.string "I've never seen who pays me.\n"
	.string "Never seen a face.\p"
	.string "Once, a boat slipped in\n"
	.string "after dark. I never told anyone.$"

SootopolisCity_Text_WatcherAmbushIntro:
	.string "You again? I told you\n"
	.string "everything. Leave me alone...$"

SootopolisCity_Text_GruntThreat:
	.string "You talk too much, old man.\n"
	.string "The buyer doesn't like talkers.\p"
	.string "Step aside, kid. This\n"
	.string "isn't your business.$"

SootopolisCity_Text_GruntIntro:
	.string "Eyes off our business,\n"
	.string "or you'll regret it!$"

SootopolisCity_Text_GruntDefeat:
	.string "Tch... The buyer won't\n"
	.string "like this. Not at all...$"

SootopolisCity_Text_WatcherThanks:
	.string "You saved me. Thank you.\n"
	.string "I'll tell the officer everything.$"

SootopolisCity_Text_WatcherReport:
	.string "I've told you everything.\n"
	.string "Talk to the officer.$"

SootopolisCity_Text_WatcherDone:
	.string "I don't watch the cave\n"
	.string "any more. I swear it.$"

@ ===========================================================================
@ QUEST MARKER - one OnFrame script for all four givers (Dewford
@ pattern). One-shot per map entry: VAR_TEMP_3 is set to 1 on the
@ first line, so the entry stops matching (an OnFrame entry that
@ matches every frame eats all player input). "!" when a quest is
@ available, "?" when it is ready to hand in or needs the player
@ to check back. addobject each bubbled NPC first (spawn-rect
@ rule); the locked NPCs are only addobjected behind the badge
@ check, and the rival cook only once the dish is cooked, so
@ addobject can never reveal a hidden NPC. No waitmovement here
@ (Dewford/Rustboro pattern): the bubble plays on its own.
@ ===========================================================================

SootopolisCity_EventScript_QuestMarker::
	setvar VAR_TEMP_3, 1
	addobject LOCALID_SOOTOPOLIS_DIVER
	addobject LOCALID_SOOTOPOLIS_COOK
	goto_if_eq VAR_SOOTOPOLIS_DIVE_QUEST, 4, SootopolisCity_EventScript_QuestMarkerDiveQuestion
	goto_if_eq VAR_SOOTOPOLIS_DIVE_QUEST, 0, SootopolisCity_EventScript_QuestMarkerDiveCheck
	goto SootopolisCity_EventScript_QuestMarkerBake

SootopolisCity_EventScript_QuestMarkerDiveQuestion::
	applymovement LOCALID_SOOTOPOLIS_DIVER, Common_Movement_QuestionMark
	goto SootopolisCity_EventScript_QuestMarkerBake

SootopolisCity_EventScript_QuestMarkerDiveCheck::
	goto_if_lt VAR_SOOTOPOLIS_CITY_STATE, 5, SootopolisCity_EventScript_QuestMarkerBake
	applymovement LOCALID_SOOTOPOLIS_DIVER, Common_Movement_ExclamationMark
	goto SootopolisCity_EventScript_QuestMarkerBake

SootopolisCity_EventScript_QuestMarkerBake::
	goto_if_eq VAR_SOOTOPOLIS_BAKE_QUEST, 3, SootopolisCity_EventScript_QuestMarkerBakeVerdict
	goto_if_eq VAR_SOOTOPOLIS_BAKE_QUEST, 2, SootopolisCity_EventScript_QuestMarkerBakeRival
	goto_if_eq VAR_SOOTOPOLIS_BAKE_QUEST, 1, SootopolisCity_EventScript_QuestMarkerBakeCheck
	goto_if_eq VAR_SOOTOPOLIS_BAKE_QUEST, 0, SootopolisCity_EventScript_QuestMarkerBakeOffer
	goto SootopolisCity_EventScript_QuestMarkerLocked

SootopolisCity_EventScript_QuestMarkerBakeVerdict::
	applymovement LOCALID_SOOTOPOLIS_COOK, Common_Movement_QuestionMark
	goto SootopolisCity_EventScript_QuestMarkerLocked

SootopolisCity_EventScript_QuestMarkerBakeRival::
	addobject LOCALID_SOOTOPOLIS_RIVAL_COOK
	applymovement LOCALID_SOOTOPOLIS_RIVAL_COOK, Common_Movement_QuestionMark
	goto SootopolisCity_EventScript_QuestMarkerLocked

SootopolisCity_EventScript_QuestMarkerBakeCheck::
	checkitem ITEM_SHOAL_SALT
	goto_if_eq VAR_RESULT, FALSE, SootopolisCity_EventScript_QuestMarkerLocked
	checkitem ITEM_SHOAL_SHELL
	goto_if_eq VAR_RESULT, FALSE, SootopolisCity_EventScript_QuestMarkerLocked
	checkitem ITEM_FIGY_BERRY
	goto_if_eq VAR_RESULT, TRUE, SootopolisCity_EventScript_QuestMarkerBakeReady
	checkitem ITEM_IAPAPA_BERRY
	goto_if_eq VAR_RESULT, TRUE, SootopolisCity_EventScript_QuestMarkerBakeReady
	goto SootopolisCity_EventScript_QuestMarkerLocked

SootopolisCity_EventScript_QuestMarkerBakeReady::
	applymovement LOCALID_SOOTOPOLIS_COOK, Common_Movement_QuestionMark
	goto SootopolisCity_EventScript_QuestMarkerLocked

SootopolisCity_EventScript_QuestMarkerBakeOffer::
	goto_if_lt VAR_SOOTOPOLIS_CITY_STATE, 5, SootopolisCity_EventScript_QuestMarkerLocked
	applymovement LOCALID_SOOTOPOLIS_COOK, Common_Movement_ExclamationMark
	goto SootopolisCity_EventScript_QuestMarkerLocked

SootopolisCity_EventScript_QuestMarkerLocked::
	goto_if_unset FLAG_BADGE08_GET, SootopolisCity_EventScript_QuestMarkerEnd
	addobject LOCALID_SOOTOPOLIS_YOUNG_DIVER
	addobject LOCALID_SOOTOPOLIS_CAVE_OFFICER
	addobject LOCALID_SOOTOPOLIS_CAVE_WATCHER
	goto_if_eq VAR_SOOTOPOLIS_SPONSOR_QUEST, 0, SootopolisCity_EventScript_QuestMarkerSponsorOffer
	goto_if_eq VAR_SOOTOPOLIS_SPONSOR_QUEST, 2, SootopolisCity_EventScript_QuestMarkerSponsorCheck
	goto_if_eq VAR_SOOTOPOLIS_SPONSOR_QUEST, 3, SootopolisCity_EventScript_QuestMarkerSponsorCheck
	goto SootopolisCity_EventScript_QuestMarkerWatcher

SootopolisCity_EventScript_QuestMarkerSponsorOffer::
	applymovement LOCALID_SOOTOPOLIS_YOUNG_DIVER, Common_Movement_ExclamationMark
	goto SootopolisCity_EventScript_QuestMarkerWatcher

SootopolisCity_EventScript_QuestMarkerSponsorCheck::
	applymovement LOCALID_SOOTOPOLIS_YOUNG_DIVER, Common_Movement_QuestionMark
	goto SootopolisCity_EventScript_QuestMarkerWatcher

SootopolisCity_EventScript_QuestMarkerWatcher::
	goto_if_eq VAR_SOOTOPOLIS_WATCHER_QUEST, 0, SootopolisCity_EventScript_QuestMarkerWatcherOffer
	goto_if_eq VAR_SOOTOPOLIS_WATCHER_QUEST, 4, SootopolisCity_EventScript_QuestMarkerWatcherCracked
	goto_if_eq VAR_SOOTOPOLIS_WATCHER_QUEST, 5, SootopolisCity_EventScript_QuestMarkerWatcherReport
	goto SootopolisCity_EventScript_QuestMarkerEnd

SootopolisCity_EventScript_QuestMarkerWatcherOffer::
	applymovement LOCALID_SOOTOPOLIS_CAVE_OFFICER, Common_Movement_ExclamationMark
	goto SootopolisCity_EventScript_QuestMarkerEnd

SootopolisCity_EventScript_QuestMarkerWatcherCracked::
	applymovement LOCALID_SOOTOPOLIS_CAVE_WATCHER, Common_Movement_QuestionMark
	goto SootopolisCity_EventScript_QuestMarkerEnd

SootopolisCity_EventScript_QuestMarkerWatcherReport::
	applymovement LOCALID_SOOTOPOLIS_CAVE_OFFICER, Common_Movement_QuestionMark
	goto SootopolisCity_EventScript_QuestMarkerEnd

SootopolisCity_EventScript_QuestMarkerEnd::
	end

@ OnTransition visibility for the two NPCs that appear and
@ disappear mid-quest (BRUNO once the dish is cooked, the
@ grunt only ever inside the ambush cutscene). The grunt is
@ hidden unconditionally on every entry: he is only ever
@ added inside the ambush, and removed again right after the
@ battle, so he must never persist on the map. The finisher
@ also sets both hide flags at New Game (same May-hide
@ pattern as the three locked NPCs above).
SootopolisCity_EventScript_QuestRivalCookVisibility::
	goto_if_lt VAR_SOOTOPOLIS_BAKE_QUEST, 2, SootopolisCity_EventScript_HideRivalCook
	clearflag FLAG_HIDE_SOOTOPOLIS_CITY_RIVAL_COOK
	addobject LOCALID_SOOTOPOLIS_RIVAL_COOK
	return

SootopolisCity_EventScript_HideRivalCook::
	setflag FLAG_HIDE_SOOTOPOLIS_CITY_RIVAL_COOK
	removeobject LOCALID_SOOTOPOLIS_RIVAL_COOK
	return

SootopolisCity_EventScript_QuestGruntHide::
	setflag FLAG_HIDE_SOOTOPOLIS_CITY_CAVE_GRUNT
	removeobject LOCALID_SOOTOPOLIS_CAVE_GRUNT
	return
