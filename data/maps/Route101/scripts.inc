Route101_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, Route101_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, Route101_OnFrame
	.byte 0

Route101_OnTransition:
	call ProfBirch_EventScript_UpdateLocation
	end

Route101_OnFrame:
	map_script_2 VAR_ROUTE101_STATE, 0, Route101_EventScript_HideMapNamePopup
	.2byte 0

Route101_EventScript_HideMapNamePopup::
	@ Egg Drop hack: the Route 101 rescue is removed — Mom sends the player
	@ straight to Birch's lab, so Birch, the Zigzagoon and his bag must
	@ never appear here, and the rescue trigger must never fire.
	@ Skip straight to state 3 (rescue done/skipped) and hide the rescue
	@ objects, the same as GivePokedex does in the lab. This covers the
	@ case where the player walks to Route 101 before visiting the lab.
	@ FLAG_HIDE_MAP_NAME_POPUP is deliberately NOT set any more —
	@ there is no rescue cutscene to hide the map name from.
	setvar VAR_ROUTE101_STATE, 3
	setflag FLAG_HIDE_ROUTE_101_BIRCH_ZIGZAGOON_BATTLE
	setflag FLAG_HIDE_ROUTE_101_ZIGZAGOON
	setflag FLAG_HIDE_ROUTE_101_BIRCH_STARTERS_BAG
	end

@ Leftover data? This command is unused.
	step_end

Route101_Movement_Unused1:
	walk_up
	walk_up
	step_end

Route101_Movement_Unused2:
	walk_up
	walk_left
	walk_up
	step_end

@ Egg Drop hack (immersion): the Youngster hears the town news —
@ the LAB break-in first, then a badge once the player has one.
Route101_EventScript_Youngster::
	goto_if_set FLAG_MAY_BREAKIN_DONE, Route101_EventScript_YoungsterBreakIn
	goto_if_set FLAG_BADGE01_GET, Route101_EventScript_YoungsterBadge
	msgbox Route101_Text_TakeTiredPokemonToPokeCenter, MSGBOX_NPC
	end

Route101_EventScript_YoungsterBreakIn::
	msgbox Route101_Text_YoungsterBreakIn, MSGBOX_NPC
	end

Route101_EventScript_YoungsterBadge::
	msgbox Route101_Text_YoungsterBadge, MSGBOX_NPC
	end

@ Egg Drop hack (immersion): the Boy wishes he had seen the
@ Route 102 fight instead of standing here.
Route101_EventScript_Boy::
	goto_if_set FLAG_ROUTE102_GRUNTS_DONE, Route101_EventScript_BoyRoute102
	msgbox Route101_Text_WildPokemonInTallGrass, MSGBOX_NPC
	end

Route101_EventScript_BoyRoute102::
	msgbox Route101_Text_BoyRoute102, MSGBOX_NPC
	end

Route101_EventScript_RouteSign::
	msgbox Route101_Text_RouteSign, MSGBOX_SIGN
	end

Route101_EventScript_BirchsBag::
	lock
	faceplayer
	setflag FLAG_SYS_POKEMON_GET
	setflag FLAG_RESCUED_BIRCH
	fadescreen FADE_TO_BLACK
	removeobject LOCALID_ROUTE101_ZIGZAGOON
	setobjectxy LOCALID_PLAYER, 6, 13
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	special ChooseStarter
	applymovement LOCALID_ROUTE101_BIRCH, Route101_Movement_BirchApproachPlayer
	waitmovement 0
	msgbox Route101_Text_YouSavedMe, MSGBOX_DEFAULT
	special HealPlayerParty
	setflag FLAG_HIDE_ROUTE_101_BIRCH_ZIGZAGOON_BATTLE
	clearflag FLAG_HIDE_LITTLEROOT_TOWN_BIRCHS_LAB_BIRCH
	setflag FLAG_HIDE_ROUTE_101_BIRCH_STARTERS_BAG
	setvar VAR_BIRCH_LAB_STATE, 2
	setvar VAR_ROUTE101_STATE, 3
	clearflag FLAG_HIDE_MAP_NAME_POPUP
	checkplayergender
	call_if_eq VAR_RESULT, MALE, Route101_EventScript_HideMayInBedroom
	call_if_eq VAR_RESULT, FEMALE, Route101_EventScript_HideBrendanInBedroom
	warp MAP_LITTLEROOT_TOWN_PROFESSOR_BIRCHS_LAB, 6, 5
	waitstate
	release
	end

Route101_EventScript_HideMayInBedroom::
	setflag FLAG_HIDE_LITTLEROOT_TOWN_MAYS_HOUSE_RIVAL_BEDROOM
	return

Route101_EventScript_HideBrendanInBedroom::
	setflag FLAG_HIDE_LITTLEROOT_TOWN_BRENDANS_HOUSE_RIVAL_BEDROOM
	return

Route101_Movement_BirchApproachPlayer:
	walk_right
	step_end

Route101_Text_YouSavedMe:
	.string "PROF. BIRCH: Whew…\p"
	.string "I was in the tall grass studying wild\n"
	.string "POKéMON when I was jumped.\p"
	.string "You saved me.\n"
	.string "Thanks a lot!\p"
	.string "Oh?\p"
	.string "Hi, you're {PLAYER}{KUN}!\p"
	.string "This is not the place to chat, so come\n"
	.string "by my POKéMON LAB later, okay?$"

Route101_Text_TakeTiredPokemonToPokeCenter:
	.string "If POKéMON get tired, take them to\n"
	.string "a POKéMON CENTER.\p"
	.string "There's a POKéMON CENTER in OLDALE\n"
	.string "TOWN right close by.$"

Route101_Text_WildPokemonInTallGrass:
	.string "Wild POKéMON jump out at you\n"
	.string "in tall grass.\p"
	.string "Beat them in battle, and they\n"
	.string "might drop an EGG.$"

Route101_Text_RouteSign:
	.string "ROUTE 101\n"
	.string "{UP_ARROW} OLDALE TOWN$"

@ A kid whose egg hatched into the wrong Pokemon. Hearsay only:
@ no Eclipse mention, no lecture, just a small strange thing.
@ Egg Drop hack (immersion): once the player has a badge, the
@ kid's "wrong egg" gets a small happy sequel — his WURMPLE won.
Route101_EventScript_WrongEggKid::
	goto_if_set FLAG_BADGE01_GET, Route101_EventScript_WrongEggKidWon
	msgbox Route101_Text_WrongEggKid, MSGBOX_NPC
	end

Route101_EventScript_WrongEggKidWon::
	msgbox Route101_Text_WrongEggKidWon, MSGBOX_NPC
	end

Route101_Text_WrongEggKid:
	.string "My egg finally hatched!\n"
	.string "But it wasn't what I wanted...\p"
	.string "I was so sure it was\n"
	.string "going to be a TAILLOW!\p"
	.string "It came out a WURMPLE.\n"
	.string "A WURMPLE!$"

@ Egg Drop hack (immersion): reactive lines for Route 101.
@ One idea per box, two lines per page at most.
Route101_Text_YoungsterBreakIn:
	.string "Heard the LAB in LITTLEROOT\n"
	.string "got broken into.\p"
	.string "Wild, huh? Nothing's safe,\n"
	.string "not even here.$"

Route101_Text_YoungsterBadge:
	.string "A BADGE already? Nice!\p"
	.string "Route 101's just the start.\n"
	.string "Keep those EGGS hatching!$"

Route101_Text_BoyRoute102:
	.string "Heard there was a big fight\n"
	.string "on Route 102!\p"
	.string "I wish I'd seen it.\n"
	.string "I was stuck here.$"

Route101_Text_WrongEggKidWon:
	.string "My WURMPLE won a battle!\n"
	.string "All by itself!\p"
	.string "Maybe it was the right\n"
	.string "EGG after all…$"

@ Egg Drop hack: Littleroot story quest 1 - Birch's lost field
@ notes, at (3,3) in the tall grass. Tile verified against the
@ Route 101 layout (data/layouts/Route101/map.bin): (3,3) is tall
@ grass, reachable on foot from the path at (6,3); no object,
@ trigger or sign within 2 tiles (nearest: the route sign at
@ (5,9), the kid at (15,8), the Youngster at (16,8)). The notes
@ are a visible ITEM_BALL object (not a hidden sign) so the
@ player can see where to look: hidden by
@ FLAG_HIDE_ROUTE101_BIRCH_NOTES until Birch offers the quest,
@ shown once it is accepted, hidden again once picked up. A true
@ hidden item can only dispense items, and the notes are a quest
@ state, not an item.
Route101_EventScript_BirchNotes::
	lock
	goto_if_eq VAR_NOTES_QUEST, 1, Route101_EventScript_BirchNotesFound
	msgbox Route101_Text_JustTallGrass, MSGBOX_SIGN
	release
	end

Route101_EventScript_BirchNotesFound::
	msgbox Route101_Text_BirchNotesFound, MSGBOX_DEFAULT
	msgbox Route101_Text_BirchNotesContent, MSGBOX_DEFAULT
	setvar VAR_NOTES_QUEST, 2
	removeobject LOCALID_ROUTE101_BIRCH_NOTES
	setflag FLAG_HIDE_ROUTE101_BIRCH_NOTES
	release
	end

Route101_Text_JustTallGrass:
	.string "Just tall grass.$"

Route101_Text_BirchNotesFound:
	.string "Something's lying in the grass...\p"
	.string "It's PROF. BIRCH's field notes!$"

Route101_Text_BirchNotesContent:
	.string "One page says: fewer eggs\n"
	.string "on Route 101 this week.\p"
	.string "You pick up the notes.$"
