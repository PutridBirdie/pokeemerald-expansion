@ Dev Area - test teleports to the four grind areas.
@ Donor layout: Route101 (20x20, gTileset_General + gTileset_Petalburg).
@ Warp 0 (10,19) goes back to the Central Hub. Warps 1-4 go to the
@ four areas' warp 0 tiles (their return warps). Arriving on a warp
@ tile does NOT re-trigger it - the player must step off and back on
@ (same as the hub's own warp 0), so nobody bounces straight through.
@ Signs sit one tile north of each warp; read them from beside the
@ sign (the warp tile itself teleports on step). No wild encounters
@ here (no wild_encounters.json entry), no NPCs, no story.

DevArea_MapScripts::
	.byte 0

DevArea_EventScript_SignMire::
	msgbox DevArea_Text_SignMire, MSGBOX_SIGN
	end

DevArea_EventScript_SignQuarry::
	msgbox DevArea_Text_SignQuarry, MSGBOX_SIGN
	end

DevArea_EventScript_SignCoves::
	msgbox DevArea_Text_SignCoves, MSGBOX_SIGN
	end

DevArea_EventScript_SignRidge::
	msgbox DevArea_Text_SignRidge, MSGBOX_SIGN
	end

DevArea_EventScript_SignExit::
	msgbox DevArea_Text_SignExit, MSGBOX_SIGN
	end

DevArea_Text_SignMire:
	.string "CANOPY MIRE (DEV)\n"
	.string "Step on the warp below.$"

DevArea_Text_SignQuarry:
	.string "SUNBAKED QUARRY (DEV)\n"
	.string "Step on the warp below.$"

DevArea_Text_SignCoves:
	.string "TIDAL COVES (DEV)\n"
	.string "Step on the warp below.$"

DevArea_Text_SignRidge:
	.string "STORM RIDGE (DEV)\n"
	.string "Step on the warp below.$"

DevArea_Text_SignExit:
	.string "EXIT - CENTRAL HUB (DEV)\n"
	.string "Step on the warp below.$"
