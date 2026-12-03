FieryPath_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FieryPath_OnTransition
	.byte 0

FieryPath_OnTransition:
	call_if_unset FLAG_LANDMARK_FIERY_PATH, FieryPath_EventScript_MoveScottToFallarbor
	setflag FLAG_LANDMARK_FIERY_PATH
	end

FieryPath_EventScript_MoveScottToFallarbor::
	setflag FLAG_HIDE_VERDANTURF_TOWN_SCOTT
	clearflag FLAG_HIDE_FALLARBOR_TOWN_BATTLE_TENT_SCOTT
	return

@ World entrance to the Sunbaked Quarry grind area.
FieryPath_EventScript_SunbakedQuarrySign::
	msgbox FieryPath_Text_SunbakedQuarrySign, MSGBOX_SIGN
	end

FieryPath_Text_SunbakedQuarrySign:
	.string "SUNBAKED QUARRY$"

@ Entrance NPC: a traveller who heard about the quarry second-hand.
FieryPath_EventScript_QuarryHiker::
	msgbox FieryPath_Text_QuarryHiker, MSGBOX_NPC
	end

FieryPath_Text_QuarryHiker::
	.string "Heard the quarry's so hot,\n"
	.string "the stones soak up the sun.$"
