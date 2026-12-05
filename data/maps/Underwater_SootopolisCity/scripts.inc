Underwater_SootopolisCity_MapScripts::
	map_script MAP_SCRIPT_ON_RESUME, Underwater_SootopolisCity_OnResume
	.byte 0

Underwater_SootopolisCity_OnResume:
	setdivewarp MAP_SOOTOPOLIS_CITY, 29, 53
	end


@ ===========================================================================
@ EGG DROP HACK - THE DIVE trench spots (Quest 1, Sootopolis).
@ Three glint spots on the seabed, found in order by following
@ the hints. Coord triggers in map.json gate on the quest var:
@ (6,7) var 1 -> PEARL, var 2; (13,7) var 2 -> WATER SHARD,
@ var 3; (11,5) var 3 -> the ring, var 4 (ready to hand in).
@ All three are seabed tiles (metatile 552, collision 0,
@ elevation 3) on the walkable route from the dive entry (9,6).
@ A full bag keeps the spot unfound (var does not advance), so
@ the player can step off and back on to retry.
@ ===========================================================================

Underwater_SootopolisCity_EventScript_DiveSpotPearl::
	lockall
	playse SE_SHINY
	msgbox Underwater_SootopolisCity_Text_DiveSpotPearl, MSGBOX_DEFAULT
	closemessage
	checkitemspace ITEM_PEARL
	goto_if_eq VAR_RESULT, FALSE, Underwater_SootopolisCity_EventScript_DiveSpotNoRoom
	giveitem ITEM_PEARL
	setvar VAR_SOOTOPOLIS_DIVE_QUEST, 2
	releaseall
	end

Underwater_SootopolisCity_EventScript_DiveSpotNoRoom::
	msgbox Underwater_SootopolisCity_Text_DiveSpotNoRoom, MSGBOX_DEFAULT
	releaseall
	end

Underwater_SootopolisCity_EventScript_DiveSpotShard::
	lockall
	playse SE_SHINY
	msgbox Underwater_SootopolisCity_Text_DiveSpotShard, MSGBOX_DEFAULT
	closemessage
	checkitemspace ITEM_WATER_SHARD
	goto_if_eq VAR_RESULT, FALSE, Underwater_SootopolisCity_EventScript_DiveSpotNoRoom
	giveitem ITEM_WATER_SHARD
	setvar VAR_SOOTOPOLIS_DIVE_QUEST, 3
	releaseall
	end

Underwater_SootopolisCity_EventScript_DiveSpotRing::
	lockall
	playse SE_SHINY
	msgbox Underwater_SootopolisCity_Text_DiveSpotRing, MSGBOX_DEFAULT
	closemessage
	setvar VAR_SOOTOPOLIS_DIVE_QUEST, 4
	releaseall
	end

Underwater_SootopolisCity_Text_DiveSpotPearl:
	.string "Something glints on the seabed.\n"
	.string "A PEARL! Not the ring, though.\p"
	.string "The trench glints again,\n"
	.string "further east. Keep looking.$"

Underwater_SootopolisCity_Text_DiveSpotShard:
	.string "Another glint, in the dark.\n"
	.string "A WATER SHARD, cold and blue.\p"
	.string "Something brighter glints\n"
	.string "to the north. Almost there.$"

Underwater_SootopolisCity_Text_DiveSpotRing:
	.string "A glint in the dark water.\n"
	.string "That's it. DAN's ring!\p"
	.string "Cold and bright, after all\n"
	.string "this time under the sea.$"

Underwater_SootopolisCity_Text_DiveSpotNoRoom:
	.string "Your bag is full!\n"
	.string "Make some room, then come back.$"
