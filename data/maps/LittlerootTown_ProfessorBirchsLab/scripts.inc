LittlerootTown_ProfessorBirchsLab_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, LittlerootTown_ProfessorBirchsLab_OnTransition
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, LittlerootTown_ProfessorBirchsLab_OnWarp
	map_script MAP_SCRIPT_ON_FRAME_TABLE, LittlerootTown_ProfessorBirchsLab_OnFrame
	map_script MAP_SCRIPT_ON_LOAD, LittlerootTown_ProfessorBirchsLab_OnLoad
	.byte 0

	@ State descriptions for VAR_DEX_UPGRADE_JOHTO_STARTER_STATE
	@ 1: Beat Elite Four, Dex upgrade ready
	@ 2: Received National Dex
	@ 3: Left lab after receiving National Dex
	@ 4: Entered lab after catching all Hoenn mons
	@ 5: Birch told player to choose Johto starter
	@ 6: Chose Johto starter

	@ State descriptions for VAR_BIRCH_LAB_STATE
	@ 1: Never occurs
	@ 2: Chose starter
	@ 3: Received starter in lab
	@ 4: Defeated rival on Route 103
	@ 5: Received pokedex

LittlerootTown_ProfessorBirchsLab_OnTransition:
	call Common_EventScript_SetupRivalGfxId
	call ProfBirch_EventScript_UpdateLocation
	@ Blue-screen hardening: Birch at his desk (3,3) sits outside
	@ the engine's object-spawn view on lab entry, so entry scripts
	@ that move him (the quest marker, and the post-Elite-Four Dex
	@ scenes) would crash on an unspawned object. addobject
	@ force-spawns him from his saved template and is a no-op when
	@ he is already there.
	addobject LOCALID_BIRCHS_LAB_BIRCH
	@ Egg Drop hack: hide May on existing saves too. The New Game
	@ flag above only helps fresh saves, so a save started before
	@ this fix would still show her. setflag alone only applies
	@ on the next map load, so removeobject hides her on this
	@ entry as well. Only runs before the break-in is summoned
	@ (state 0); the scene itself addobjects her, so it is
	@ unaffected.
	call_if_eq VAR_MAY_BREAKIN_STATE, 0, LittlerootTown_ProfessorBirchsLab_EventScript_HideMayBeforeScene
	goto_if_ge VAR_DEX_UPGRADE_JOHTO_STARTER_STATE, 6, LittlerootTown_ProfessorBirchsLab_EventScript_SetAfterJohtoStarterLayout
	goto_if_ge VAR_DEX_UPGRADE_JOHTO_STARTER_STATE, 4, LittlerootTown_ProfessorBirchsLab_EventScript_SetJohtoStarterLayout
	goto_if_eq VAR_DEX_UPGRADE_JOHTO_STARTER_STATE, 3, LittlerootTown_ProfessorBirchsLab_EventScript_CheckReadyForJohtoStarter
	end

LittlerootTown_ProfessorBirchsLab_EventScript_HideMayBeforeScene::
	setflag FLAG_HIDE_LAB_MAY
	removeobject LOCALID_LAB_MAY
	return

LittlerootTown_ProfessorBirchsLab_EventScript_CheckReadyForJohtoStarter::
	specialvar VAR_RESULT, HasAllHoennMons
	goto_if_eq VAR_RESULT, TRUE, LittlerootTown_ProfessorBirchsLab_EventScript_SetReadyForJohtoStarter
	setobjectmovementtype LOCALID_BIRCHS_LAB_RIVAL, MOVEMENT_TYPE_WANDER_UP_AND_DOWN
	setobjectxyperm LOCALID_BIRCHS_LAB_RIVAL, 5, 10
	end

LittlerootTown_ProfessorBirchsLab_EventScript_SetReadyForJohtoStarter::
	setvar VAR_DEX_UPGRADE_JOHTO_STARTER_STATE, 4
	goto LittlerootTown_ProfessorBirchsLab_EventScript_SetJohtoStarterLayout

LittlerootTown_ProfessorBirchsLab_EventScript_SetJohtoStarterLayout::
	setmaplayoutindex LAYOUT_LITTLEROOT_TOWN_PROFESSOR_BIRCHS_LAB_WITH_TABLE
	end

LittlerootTown_ProfessorBirchsLab_EventScript_SetAfterJohtoStarterLayout::
	setmaplayoutindex LAYOUT_LITTLEROOT_TOWN_PROFESSOR_BIRCHS_LAB_WITH_TABLE
	setobjectmovementtype LOCALID_BIRCHS_LAB_RIVAL, MOVEMENT_TYPE_WANDER_UP_AND_DOWN
	setobjectxyperm LOCALID_BIRCHS_LAB_RIVAL, 5, 10
	end

LittlerootTown_ProfessorBirchsLab_OnWarp:
	map_script_2 VAR_BIRCH_LAB_STATE, 2, LittlerootTown_ProfessorBirchsLab_EventScript_SetPlayerPosForReceiveStarter
	map_script_2 VAR_DEX_UPGRADE_JOHTO_STARTER_STATE, 1, LittlerootTown_ProfessorBirchsLab_EventScript_SetObjectPosForDexUpgrade
	map_script_2 VAR_DEX_UPGRADE_JOHTO_STARTER_STATE, 2, LittlerootTown_ProfessorBirchsLab_EventScript_SetObjectPosForDexUpgrade
	map_script_2 VAR_DEX_UPGRADE_JOHTO_STARTER_STATE, 3, LittlerootTown_ProfessorBirchsLab_EventScript_AddRivalObject
	map_script_2 VAR_DEX_UPGRADE_JOHTO_STARTER_STATE, 6, LittlerootTown_ProfessorBirchsLab_EventScript_AddRivalObject
	map_script_2 VAR_DEX_UPGRADE_JOHTO_STARTER_STATE, 4, LittlerootTown_ProfessorBirchsLab_EventScript_SetObjectPosForJohtoStarters
	map_script_2 VAR_DEX_UPGRADE_JOHTO_STARTER_STATE, 5, LittlerootTown_ProfessorBirchsLab_EventScript_SetObjectPosForJohtoStarters
	.2byte 0

LittlerootTown_ProfessorBirchsLab_EventScript_SetPlayerPosForReceiveStarter::
	turnobject LOCALID_PLAYER, DIR_NORTH
	end

LittlerootTown_ProfessorBirchsLab_EventScript_SetObjectPosForDexUpgrade::
	turnobject LOCALID_PLAYER, DIR_NORTH
	addobject LOCALID_BIRCHS_LAB_BIRCH
	addobject LOCALID_BIRCHS_LAB_RIVAL
	turnobject LOCALID_BIRCHS_LAB_RIVAL, DIR_NORTH
	setobjectxy LOCALID_BIRCHS_LAB_RIVAL, 5, 5
	turnobject LOCALID_BIRCHS_LAB_BIRCH, DIR_SOUTH
	setobjectxy LOCALID_BIRCHS_LAB_BIRCH, 6, 4
	turnobject LOCALID_BIRCHS_LAB_AIDE, DIR_EAST
	setobjectxy LOCALID_BIRCHS_LAB_AIDE, 10, 10
	end

LittlerootTown_ProfessorBirchsLab_EventScript_AddRivalObject::
	addobject LOCALID_BIRCHS_LAB_RIVAL
	end

LittlerootTown_ProfessorBirchsLab_EventScript_SetObjectPosForJohtoStarters::
	addobject LOCALID_BIRCHS_LAB_CYNDAQUIL_BALL
	addobject LOCALID_BIRCHS_LAB_TOTODILE_BALL
	addobject LOCALID_BIRCHS_LAB_CHIKORITA_BALL
	addobject LOCALID_BIRCHS_LAB_RIVAL
	turnobject LOCALID_BIRCHS_LAB_CYNDAQUIL_BALL, DIR_SOUTH
	setobjectxy LOCALID_BIRCHS_LAB_CYNDAQUIL_BALL, 8, 4
	turnobject LOCALID_BIRCHS_LAB_TOTODILE_BALL, DIR_SOUTH
	setobjectxy LOCALID_BIRCHS_LAB_TOTODILE_BALL, 9, 4
	turnobject LOCALID_BIRCHS_LAB_CHIKORITA_BALL, DIR_SOUTH
	setobjectxy LOCALID_BIRCHS_LAB_CHIKORITA_BALL, 10, 4
	turnobject LOCALID_BIRCHS_LAB_BIRCH, DIR_SOUTH
	setobjectxy LOCALID_BIRCHS_LAB_BIRCH, 6, 4
	turnobject LOCALID_BIRCHS_LAB_RIVAL, DIR_EAST
	setobjectxy LOCALID_BIRCHS_LAB_RIVAL, 5, 5
	end

LittlerootTown_ProfessorBirchsLab_OnFrame:
	map_script_2 VAR_BIRCH_LAB_STATE, 2, LittlerootTown_ProfessorBirchsLab_EventScript_GiveStarterEvent
	map_script_2 VAR_LITTLEROOT_INTRO_STATE, 7, LittlerootTown_ProfessorBirchsLab_EventScript_GivePokedexEvent
	map_script_2 VAR_DEX_UPGRADE_JOHTO_STARTER_STATE, 1, LittlerootTown_ProfessorBirchsLab_EventScript_UpgradeToNationalDex
	map_script_2 VAR_DEX_UPGRADE_JOHTO_STARTER_STATE, 4, LittlerootTown_ProfessorBirchsLab_EventScript_ChooseJohtoStarter
	@ Egg Drop hack: the May break-in scene (the Eclipse reveal).
	@ Fires once, on lab entry after the Rustboro summons
	@ (VAR_MAY_BREAKIN_STATE == 1). The scene sets the state
	@ to 2 at the end, so this entry stops matching. It must sit
	@ BEFORE the quest marker below (which stays last - see its
	@ NOTE), and it can never shadow the intro entries above:
	@ the state is only 1 after the first gym badge, long after
	@ the intro is done.
	map_script_2 VAR_MAY_BREAKIN_STATE, 1, LittlerootTown_ProfessorBirchsLab_EventScript_MayBreakIn
	map_script_2 VAR_TEMP_3, 0, LittlerootTown_ProfessorBirchsLab_EventScript_QuestMarker
	.2byte 0

@ The starter is technically given prior to this on Route 101 by special ChooseStarter
@ This is just where the game tells you its yours and lets you nickname it
LittlerootTown_ProfessorBirchsLab_EventScript_GiveStarterEvent::
	lockall
	bufferleadmonspeciesname STR_VAR_1
	message LittlerootTown_ProfessorBirchsLab_Text_LikeYouToHavePokemon
	waitmessage
	playfanfare MUS_OBTAIN_ITEM
	waitfanfare
	msgbox LittlerootTown_ProfessorBirchsLab_Text_WhyNotGiveNicknameToMon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, LittlerootTown_ProfessorBirchsLab_EventScript_NicknameStarter
	goto_if_eq VAR_RESULT, NO, LittlerootTown_ProfessorBirchsLab_EventScript_GoSeeRival
	end

LittlerootTown_ProfessorBirchsLab_EventScript_NicknameStarter::
	setvar VAR_0x8004, 0
	call Common_EventScript_NameReceivedPartyMon
	goto LittlerootTown_ProfessorBirchsLab_EventScript_GoSeeRival
	end

LittlerootTown_ProfessorBirchsLab_EventScript_GoSeeRival::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_MightBeGoodIdeaToGoSeeRival, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, LittlerootTown_ProfessorBirchsLab_EventScript_AgreeToSeeRival
	goto_if_eq VAR_RESULT, NO, LittlerootTown_ProfessorBirchsLab_EventScript_DeclineSeeingRival
	end

LittlerootTown_ProfessorBirchsLab_EventScript_AgreeToSeeRival::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_GetRivalToTeachYou, MSGBOX_DEFAULT
	clearflag FLAG_HIDE_ROUTE_101_BOY
	setvar VAR_BIRCH_LAB_STATE, 3
	releaseall
	end

LittlerootTown_ProfessorBirchsLab_EventScript_DeclineSeeingRival::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_DontBeThatWay, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, LittlerootTown_ProfessorBirchsLab_EventScript_AgreeToSeeRival
	goto_if_eq VAR_RESULT, NO, LittlerootTown_ProfessorBirchsLab_EventScript_DeclineSeeingRival
	end

LittlerootTown_ProfessorBirchsLab_EventScript_GivePokedexEvent::
	lockall
	@ Egg Drop hack: the three vanilla Johto starter balls (Cyndaquil 6,8 /
	@ Totodile 5,8 / Chikorita 7,8) must never be usable — Birch gives the
	@ starter via the gacha pull instead. Their hide flags are already set
	@ at New Game (data/scripts/new_game.inc), but set them again here so
	@ the balls stay hidden from the very first lab visit no matter what.
	setflag FLAG_HIDE_LITTLEROOT_TOWN_BIRCHS_LAB_POKEBALL_CYNDAQUIL
	setflag FLAG_HIDE_LITTLEROOT_TOWN_BIRCHS_LAB_POKEBALL_TOTODILE
	setflag FLAG_HIDE_LITTLEROOT_TOWN_BIRCHS_LAB_POKEBALL_CHIKORITA
	@ Egg Drop hack: Birch is ALREADY at the gacha when the player walks
	@ in — tinkering with it at (5,8), facing west toward the machine
	@ at (4,8). He stands beside the machine, not on its tile, so he
	@ never overlaps it. setobjectxyperm writes the template too, so he
	@ spawns there; no walk from the computer at the start.
	setobjectxyperm LOCALID_BIRCHS_LAB_BIRCH, 5, 8
	setobjectxy LOCALID_BIRCHS_LAB_BIRCH, 5, 8
	turnobject LOCALID_BIRCHS_LAB_BIRCH, DIR_WEST
	applymovement LOCALID_PLAYER, LittlerootTown_ProfessorBirchsLab_Movement_PlayerEnterLabForPokedex
	waitmovement LOCALID_PLAYER
	goto LittlerootTown_ProfessorBirchsLab_EventScript_GivePokedex
	end

LittlerootTown_ProfessorBirchsLab_Movement_PlayerEnterLabForPokedex:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

LittlerootTown_ProfessorBirchsLab_EventScript_UpgradeToNationalDex::
	lockall
	delay 30
	msgbox LittlerootTown_ProfessorBirchsLab_Text_OtherRegionsUpgradeToNational, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_BIRCHS_LAB_BIRCH, LittlerootTown_ProfessorBirchsLab_Movement_BirchRetrievePokedexes
	waitmovement 0
	delay 20
	playse SE_CLICK
	delay 10
	playse SE_CLICK
	delay 10
	playse SE_CLICK
	delay 10
	playse SE_CLICK
	delay 20
	applymovement LOCALID_BIRCHS_LAB_RIVAL, Common_Movement_WalkInPlaceFasterRight
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	checkplayergender
	call_if_eq VAR_RESULT, MALE, LittlerootTown_ProfessorBirchsLab_EventScript_MayUpgradeComment
	call_if_eq VAR_RESULT, FEMALE, LittlerootTown_ProfessorBirchsLab_EventScript_BrendanUpgradeComment
	playse SE_PC_ON
	waitse
	delay 20
	applymovement LOCALID_BIRCHS_LAB_BIRCH, LittlerootTown_ProfessorBirchsLab_Movement_BirchReturnPokedex
	waitmovement 0
	applymovement LOCALID_BIRCHS_LAB_RIVAL, Common_Movement_WalkInPlaceFasterUp
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
	waitmovement 0
	msgbox LittlerootTown_ProfessorBirchsLab_Text_OkayAllDone, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message LittlerootTown_ProfessorBirchsLab_Text_PokedexUpgradedToNational
	waitmessage
	waitfanfare
	setflag FLAG_SYS_NATIONAL_DEX
	special EnableNationalPokedex
	msgbox LittlerootTown_ProfessorBirchsLab_Text_GrassyPatchWaiting2, MSGBOX_DEFAULT
	closemessage
	setflag FLAG_HIDE_LITTLEROOT_TOWN_BIRCH
	setflag FLAG_HIDE_LITTLEROOT_TOWN_RIVAL
	setvar VAR_DEX_UPGRADE_JOHTO_STARTER_STATE, 2
	setvar VAR_SCOTT_BF_CALL_STEP_COUNTER, 0
	setflag FLAG_SCOTT_CALL_BATTLE_FRONTIER
	releaseall
	end

LittlerootTown_ProfessorBirchsLab_EventScript_MayUpgradeComment::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_MayUpgradeSoCool, MSGBOX_DEFAULT
	closemessage
	return

LittlerootTown_ProfessorBirchsLab_EventScript_BrendanUpgradeComment::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_BrendanYouCanThankMe, MSGBOX_DEFAULT
	closemessage
	return

LittlerootTown_ProfessorBirchsLab_Movement_BirchRetrievePokedexes:
	walk_left
	walk_in_place_faster_down
	delay_16
	delay_16
	walk_right
	walk_in_place_faster_down
	delay_16
	delay_16
	walk_right
	walk_down
	walk_down
	walk_down
	walk_down
	walk_right
	walk_right
	walk_right
	walk_in_place_faster_up
	step_end

LittlerootTown_ProfessorBirchsLab_Movement_BirchReturnPokedex:
	walk_left
	walk_left
	walk_left
	walk_up
	walk_up
	walk_up
	walk_up
	walk_left
	walk_in_place_faster_down
	step_end

LittlerootTown_ProfessorBirchsLab_EventScript_ChooseJohtoStarter::
	lockall
	applymovement LOCALID_PLAYER, LittlerootTown_ProfessorBirchsLab_Movement_PlayerEnterLabForJohtoStarter
	waitmovement 0
	msgbox LittlerootTown_ProfessorBirchsLab_Text_CompletedDexChoosePokemon, MSGBOX_DEFAULT
	setvar VAR_DEX_UPGRADE_JOHTO_STARTER_STATE, 5
	releaseall
	end

LittlerootTown_ProfessorBirchsLab_Movement_PlayerEnterLabForJohtoStarter:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

LittlerootTown_ProfessorBirchsLab_EventScript_Aide::
	lock
	faceplayer
	@ Egg Drop hack: before the starter pull, the aide points the
	@ player at the gacha instead of his usual lines — the player
	@ has no POKéMON yet, and shouldn't be heading out the door.
	goto_if_set FLAG_LAB_STARTER_GACHA_USED, LittlerootTown_ProfessorBirchsLab_EventScript_AideNormal
	msgbox LittlerootTown_ProfessorBirchsLab_Text_AideGoPullGacha, MSGBOX_DEFAULT
	release
	end

LittlerootTown_ProfessorBirchsLab_EventScript_AideNormal::
	@ Egg Drop hack: Littleroot story quest 2 (the aide's practice
	@ battle). Only after the intro (state 8) - and the starter
	@ pull, since the flag check in EventScript_Aide already
	@ passed - so the player always has a POKéMON for the battle.
	@ Var 1 re-offers, so a loss can be retried by talking again.
	goto_if_eq VAR_AIDE_TEST_QUEST, 2, LittlerootTown_ProfessorBirchsLab_EventScript_AideTestDone
	goto_if_eq VAR_AIDE_TEST_QUEST, 1, LittlerootTown_ProfessorBirchsLab_EventScript_AideTestOffer
	goto_if_eq VAR_LITTLEROOT_INTRO_STATE, 8, LittlerootTown_ProfessorBirchsLab_EventScript_AideTestOffer
	goto_if_ge VAR_BIRCH_LAB_STATE, 3, LittlerootTown_ProfessorBirchsLab_EventScript_AideReceivedStarter
	goto_if_set FLAG_BIRCH_AIDE_MET, LittlerootTown_ProfessorBirchsLab_EventScript_AideAlreadyMet
	msgbox LittlerootTown_ProfessorBirchsLab_Text_BirchAwayOnFieldwork, MSGBOX_DEFAULT
	setflag FLAG_BIRCH_AIDE_MET
	release
	end

LittlerootTown_ProfessorBirchsLab_EventScript_AideAlreadyMet::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_BirchIsntOneForDeskWork, MSGBOX_DEFAULT
	release
	end

LittlerootTown_ProfessorBirchsLab_EventScript_AideReceivedStarter::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_BirchEnjoysRivalsHelpToo, MSGBOX_DEFAULT
	release
	end

@ Egg Drop hack: the player can't leave the lab before pulling the
@ starter gacha — the aide stops them at the door. Fires on the
@ tiles just inside the door (6,11) and (7,11), gated on the intro
@ being done (VAR_LITTLEROOT_INTRO_STATE == 8, set at the end of
@ GivePokedex and never changed after). The flag check makes it
@ fully inert once the pull is done, so leaving works normally
@ afterwards. The aide just turns to face the player and calls out
@ from where he stands, then the player is walked one step back up.
LittlerootTown_ProfessorBirchsLab_EventScript_StopAtDoor::
	lockall
	goto_if_set FLAG_LAB_STARTER_GACHA_USED, LittlerootTown_ProfessorBirchsLab_EventScript_StopAtDoorEnd
	@ Staging: the aide spots the player making for the door -
	@ "!" and a call-out before he speaks. He stays where he
	@ stands: he wanders (range 1 around (9,8)), so his tile is
	@ not fixed and no walk-to-the-player path is safe - a step
	@ in place toward the player reads as him stepping in.
	playse SE_PIN
	applymovement LOCALID_BIRCHS_LAB_AIDE, Common_Movement_ExclamationMark
	waitmovement LOCALID_BIRCHS_LAB_AIDE
	delay 20
	applymovement LOCALID_BIRCHS_LAB_AIDE, Common_Movement_FacePlayer
	waitmovement LOCALID_BIRCHS_LAB_AIDE
	applymovement LOCALID_BIRCHS_LAB_AIDE, Common_Movement_WalkInPlaceFasterDown
	waitmovement LOCALID_BIRCHS_LAB_AIDE
	msgbox LittlerootTown_ProfessorBirchsLab_Text_AideStopAtDoor, MSGBOX_DEFAULT
	closemessage
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_WalkUp
	waitmovement 0
	releaseall
	end

LittlerootTown_ProfessorBirchsLab_EventScript_StopAtDoorEnd::
	releaseall
	end

@ Egg Drop hack: the Johto starter balls are disabled. The objects are hidden
@ by their hide flags, but the post-game Johto flow uses `addobject`, which
@ spawns objects WITHOUT checking the hide flag — so the scripts themselves
@ are guarded: talking to a ball does nothing and can never give a Pokemon.
@ (The Give/Send/Received labels below are now unreachable; left in place.)
LittlerootTown_ProfessorBirchsLab_EventScript_Cyndaquil::
	release
	end

LittlerootTown_ProfessorBirchsLab_EventScript_Totodile::
	release
	end

LittlerootTown_ProfessorBirchsLab_EventScript_Chikorita::
	release
	end

LittlerootTown_ProfessorBirchsLab_EventScript_AlreadyChoseJohtoStarter::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_BetterLeaveOthersAlone, MSGBOX_DEFAULT
	releaseall
	end

LittlerootTown_ProfessorBirchsLab_EventScript_TakeYourTime::
	hidemonpic
	msgbox LittlerootTown_ProfessorBirchsLab_Text_TakeYourTimeAllInvaluable, MSGBOX_DEFAULT
	releaseall
	end

LittlerootTown_ProfessorBirchsLab_EventScript_GiveCyndaquil::
	bufferspeciesname STR_VAR_1, SPECIES_CYNDAQUIL
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_CYNDAQUIL
	givemon SPECIES_CYNDAQUIL, 5, ITEM_NONE, 5
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PARTY, LittlerootTown_ProfessorBirchsLab_EventScript_SendCyndaquilToParty
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PC, LittlerootTown_ProfessorBirchsLab_EventScript_SendCyndaquilToPC
	hidemonpic
	goto Common_EventScript_NoMoreRoomForPokemon
	end

LittlerootTown_ProfessorBirchsLab_EventScript_SendCyndaquilToParty::
	call LittlerootTown_ProfessorBirchsLab_EventScript_ReceivedJohtoStarter
	removeobject LOCALID_BIRCHS_LAB_CYNDAQUIL_BALL
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, LittlerootTown_ProfessorBirchsLab_EventScript_ReceivedCyndaquil
	call Common_EventScript_GetGiftMonPartySlot
	call Common_EventScript_NameReceivedPartyMon
	goto LittlerootTown_ProfessorBirchsLab_EventScript_ReceivedCyndaquil
	end

LittlerootTown_ProfessorBirchsLab_EventScript_SendCyndaquilToPC::
	call LittlerootTown_ProfessorBirchsLab_EventScript_ReceivedJohtoStarter
	removeobject LOCALID_BIRCHS_LAB_CYNDAQUIL_BALL
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, LittlerootTown_ProfessorBirchsLab_EventScript_CyndaquilTransferredToPC
	call Common_EventScript_NameReceivedBoxMon
	goto LittlerootTown_ProfessorBirchsLab_EventScript_CyndaquilTransferredToPC
	end

LittlerootTown_ProfessorBirchsLab_EventScript_CyndaquilTransferredToPC::
	call Common_EventScript_TransferredToPC
	goto LittlerootTown_ProfessorBirchsLab_EventScript_ReceivedCyndaquil
	end

LittlerootTown_ProfessorBirchsLab_EventScript_ReceivedCyndaquil::
	hidemonpic
	msgbox LittlerootTown_ProfessorBirchsLab_Text_GrassyPatchWaiting, MSGBOX_DEFAULT
	setvar VAR_DEX_UPGRADE_JOHTO_STARTER_STATE, 6
	releaseall
	end

LittlerootTown_ProfessorBirchsLab_EventScript_GiveTotodile::
	bufferspeciesname STR_VAR_1, SPECIES_TOTODILE
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_TOTODILE
	givemon SPECIES_TOTODILE, 5, ITEM_NONE, 5
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PARTY, LittlerootTown_ProfessorBirchsLab_EventScript_SendTotodileToParty
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PC, LittlerootTown_ProfessorBirchsLab_EventScript_SendTotodileToPC
	hidemonpic
	goto Common_EventScript_NoMoreRoomForPokemon
	end

LittlerootTown_ProfessorBirchsLab_EventScript_SendTotodileToParty::
	call LittlerootTown_ProfessorBirchsLab_EventScript_ReceivedJohtoStarter
	removeobject LOCALID_BIRCHS_LAB_TOTODILE_BALL
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, LittlerootTown_ProfessorBirchsLab_EventScript_ReceivedTotodile
	call Common_EventScript_GetGiftMonPartySlot
	call Common_EventScript_NameReceivedPartyMon
	goto LittlerootTown_ProfessorBirchsLab_EventScript_ReceivedTotodile
	end

LittlerootTown_ProfessorBirchsLab_EventScript_SendTotodileToPC::
	call LittlerootTown_ProfessorBirchsLab_EventScript_ReceivedJohtoStarter
	removeobject LOCALID_BIRCHS_LAB_TOTODILE_BALL
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, LittlerootTown_ProfessorBirchsLab_EventScript_TotodileTransferredToPC
	call Common_EventScript_NameReceivedBoxMon
	goto LittlerootTown_ProfessorBirchsLab_EventScript_TotodileTransferredToPC
	end

LittlerootTown_ProfessorBirchsLab_EventScript_TotodileTransferredToPC::
	call Common_EventScript_TransferredToPC
	goto LittlerootTown_ProfessorBirchsLab_EventScript_ReceivedTotodile
	end

LittlerootTown_ProfessorBirchsLab_EventScript_ReceivedTotodile::
	hidemonpic
	msgbox LittlerootTown_ProfessorBirchsLab_Text_GrassyPatchWaiting, MSGBOX_DEFAULT
	setvar VAR_DEX_UPGRADE_JOHTO_STARTER_STATE, 6
	releaseall
	end

LittlerootTown_ProfessorBirchsLab_EventScript_GiveChikorita::
	bufferspeciesname STR_VAR_1, SPECIES_CHIKORITA
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_CHIKORITA
	givemon SPECIES_CHIKORITA, 5, ITEM_NONE, 5
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PARTY, LittlerootTown_ProfessorBirchsLab_EventScript_SendChikoritaToParty
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PC, LittlerootTown_ProfessorBirchsLab_EventScript_SendChikoritaToPC
	hidemonpic
	goto Common_EventScript_NoMoreRoomForPokemon
	end

LittlerootTown_ProfessorBirchsLab_EventScript_SendChikoritaToParty::
	call LittlerootTown_ProfessorBirchsLab_EventScript_ReceivedJohtoStarter
	removeobject LOCALID_BIRCHS_LAB_CHIKORITA_BALL
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, LittlerootTown_ProfessorBirchsLab_EventScript_ReceivedChikorita
	call Common_EventScript_GetGiftMonPartySlot
	call Common_EventScript_NameReceivedPartyMon
	goto LittlerootTown_ProfessorBirchsLab_EventScript_ReceivedChikorita
	end

LittlerootTown_ProfessorBirchsLab_EventScript_SendChikoritaToPC::
	call LittlerootTown_ProfessorBirchsLab_EventScript_ReceivedJohtoStarter
	removeobject LOCALID_BIRCHS_LAB_CHIKORITA_BALL
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, LittlerootTown_ProfessorBirchsLab_EventScript_ChikoritaTransferredToPC
	call Common_EventScript_NameReceivedBoxMon
	goto LittlerootTown_ProfessorBirchsLab_EventScript_ChikoritaTransferredToPC
	end

LittlerootTown_ProfessorBirchsLab_EventScript_ChikoritaTransferredToPC::
	call Common_EventScript_TransferredToPC
	goto LittlerootTown_ProfessorBirchsLab_EventScript_ReceivedChikorita
	end

LittlerootTown_ProfessorBirchsLab_EventScript_ReceivedChikorita::
	hidemonpic
	msgbox LittlerootTown_ProfessorBirchsLab_Text_GrassyPatchWaiting, MSGBOX_DEFAULT
	setvar VAR_DEX_UPGRADE_JOHTO_STARTER_STATE, 6
	releaseall
	end

LittlerootTown_ProfessorBirchsLab_EventScript_ReceivedJohtoStarter::
	playfanfare MUS_OBTAIN_ITEM
	message LittlerootTown_ProfessorBirchsLab_Text_ReceivedJohtoStarter
	waitmessage
	waitfanfare
	return

LittlerootTown_ProfessorBirchsLab_EventScript_Birch::
	lock
	faceplayer
	@ Egg Drop hack: Littleroot story quest 1 (Birch's field notes).
	@ Checked first so it works before and after the POKéDEX
	@ handover, and never clashes with the intro (intro state 8).
	@ Var 2 is the hand-in cutscene, var 1 the reminder, var 0
	@ with the intro done is the offer.
	@ Egg Drop hack: May break-in re-sequencing (5 Dec 2026).
	@ The POKéDEX handover now waits for the May scene, and the
	@ old priority had a real bug: the notes offer below fired
	@ whenever the intro state was 8, whatever VAR_NOTES_QUEST
	@ was — so with the notes quest done (var 3) Birch re-offered
	@ it forever, and the Dex branch below was UNREACHABLE (the
	@ intro state stays 8 for the whole game). New order:
	@ notes hand-in / reminder first, then the May Dex gate
	@ (scene done, no Dex yet -> handover), then the badge
	@ redirect (badge held, scene not done -> he sent a
	@ scientist to fetch the player), then the notes offer
	@ (var 0 only - var 3 falls through now), then the
	@ no-Dex / post-Dex flow.
	goto_if_eq VAR_NOTES_QUEST, 2, LittlerootTown_ProfessorBirchsLab_EventScript_BirchNotesHandIn
	goto_if_eq VAR_NOTES_QUEST, 1, LittlerootTown_ProfessorBirchsLab_EventScript_BirchNotesReminder
	goto_if_set FLAG_MAY_BREAKIN_DONE, LittlerootTown_ProfessorBirchsLab_EventScript_BirchMayDexGate
	goto_if_set FLAG_BADGE01_GET, LittlerootTown_ProfessorBirchsLab_EventScript_BirchBadgeNoScene
	goto LittlerootTown_ProfessorBirchsLab_EventScript_BirchNotesOfferCheck
	end

@ Egg Drop hack: May break-in - the POKéDEX handover gate. Only
@ fires once the scene is done, and only while the player still
@ lacks the Dex. After the handover the flag is set, so this
@ falls through to the notes offer check below — the notes quest
@ must stay available even if the player never took it before
@ the scene, so a Dex-holding player with var 0 gets the offer
@ instead of skipping straight to the post-Dex flow.
LittlerootTown_ProfessorBirchsLab_EventScript_BirchMayDexGate::
	goto_if_unset FLAG_SYS_POKEDEX_GET, LittlerootTown_ProfessorBirchsLab_EventScript_BirchGivePokedex
	goto LittlerootTown_ProfessorBirchsLab_EventScript_BirchNotesOfferCheck
	end

@ Egg Drop hack: May break-in - the player has the first badge
@ but the scene hasn't happened yet. Birch sent a scientist to
@ fetch them from Rustboro; point them back there instead of
@ handing over a Dex that isn't ready yet.
LittlerootTown_ProfessorBirchsLab_EventScript_BirchBadgeNoScene::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_BirchDexSentScientist, MSGBOX_DEFAULT
	closemessage
	goto LittlerootTown_ProfessorBirchsLab_EventScript_BirchResearchOffer
	end

@ Egg Drop hack: the notes offer is only for a fresh quest (var 0)
@ once the intro is done. Var 3 (done) falls through to the Dex /
@ post-Dex flow instead of re-offering the quest. The var check
@ lives here (not in the caller) so both the main talk script and
@ the May Dex gate can fall through to this label safely.
LittlerootTown_ProfessorBirchsLab_EventScript_BirchNotesOfferCheck::
	goto_if_eq VAR_NOTES_QUEST, 0, LittlerootTown_ProfessorBirchsLab_EventScript_BirchNotesOfferCheckIntro
	goto_if_unset FLAG_SYS_POKEDEX_GET, LittlerootTown_ProfessorBirchsLab_EventScript_BirchNoPokedexYet
	goto LittlerootTown_ProfessorBirchsLab_EventScript_BirchPostDex
	end

LittlerootTown_ProfessorBirchsLab_EventScript_BirchNotesOfferCheckIntro::
	goto_if_eq VAR_LITTLEROOT_INTRO_STATE, 8, LittlerootTown_ProfessorBirchsLab_EventScript_BirchNotesOffer
	goto_if_unset FLAG_SYS_POKEDEX_GET, LittlerootTown_ProfessorBirchsLab_EventScript_BirchNoPokedexYet
	goto LittlerootTown_ProfessorBirchsLab_EventScript_BirchPostDex
	end

LittlerootTown_ProfessorBirchsLab_EventScript_BirchPostDex::
	goto_if_eq VAR_DEX_UPGRADE_JOHTO_STARTER_STATE, 5, LittlerootTown_ProfessorBirchsLab_EventScript_CanHaveAnyOneOfRarePokemon
	goto_if_eq VAR_DEX_UPGRADE_JOHTO_STARTER_STATE, 2, LittlerootTown_ProfessorBirchsLab_EventScript_GrassyPatchWaiting
	goto_if_unset FLAG_HAS_MATCH_CALL, LittlerootTown_ProfessorBirchsLab_EventScript_TryRatePokedexOrRegister
	goto_if_unset FLAG_ENABLE_PROF_BIRCH_MATCH_CALL, EventScript_RegisterProfBirch
	goto LittlerootTown_ProfessorBirchsLab_EventScript_TryRatePokedexOrRegister
	end

LittlerootTown_ProfessorBirchsLab_EventScript_BirchNoPokedexYet::
	@ Egg Drop hack: if the player hasn't pulled the starter gacha
	@ yet, Birch nudges them to the machine instead of anything else
	@ — and hands over a token if they somehow don't have one, so the
	@ pull can never be soft-locked by spending or losing the token.
	@ Once the pull is done, flow falls through to the Dex branch.
	goto_if_set FLAG_LAB_STARTER_GACHA_USED, LittlerootTown_ProfessorBirchsLab_EventScript_BirchNoPokedexYetDex
	checkitem ITEM_COMMON_TOKEN
	goto_if_eq VAR_RESULT, TRUE, LittlerootTown_ProfessorBirchsLab_EventScript_BirchNudge
	msgbox LittlerootTown_ProfessorBirchsLab_Text_BirchTokenAgain, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_COMMON_TOKEN, 1
	goto_if_eq VAR_RESULT, FALSE, LittlerootTown_ProfessorBirchsLab_EventScript_BirchTokenNoRoomTalk
LittlerootTown_ProfessorBirchsLab_EventScript_BirchNudge::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_BirchNudge, MSGBOX_DEFAULT
	closemessage
	release
	end

LittlerootTown_ProfessorBirchsLab_EventScript_BirchNoPokedexYetDex::
	@ Egg Drop hack: May break-in re-sequencing (5 Dec 2026).
	@ The POKéDEX handover no longer lives here — it moved to
	@ BirchMayDexGate in the talk script above, so the Dex can
	@ only be collected after the May scene is done. This branch
	@ is only reached before the first badge now (the talk script
	@ sends badge-holders to BirchBadgeNoScene instead), so the
	@ Dex is simply still not ready here.
	msgbox LittlerootTown_ProfessorBirchsLab_Text_BirchNoPokedexYet, MSGBOX_DEFAULT
	closemessage
	goto LittlerootTown_ProfessorBirchsLab_EventScript_BirchResearchOffer
	end

LittlerootTown_ProfessorBirchsLab_EventScript_BirchTokenNoRoomTalk::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_OhYourBagsFull, MSGBOX_DEFAULT
	closemessage
	release
	end

LittlerootTown_ProfessorBirchsLab_EventScript_BirchGivePokedex::
	@ Staging: Birch celebrates the badge - "!" before he even
	@ speaks - and the handover ends in a fumble: he looks down
	@ at the floor, the DEX bounces once, and only then comes
	@ the "Oops!" line. SE_BALL_BOUNCE_1 is the same bounce the
	@ Route 102 MASTER BALL scene uses.
	playse SE_PIN
	applymovement LOCALID_BIRCHS_LAB_BIRCH, Common_Movement_ExclamationMark
	waitmovement LOCALID_BIRCHS_LAB_BIRCH
	delay 20
	msgbox LittlerootTown_ProfessorBirchsLab_Text_BirchDexReady, MSGBOX_DEFAULT
	closemessage
	delay 30
	call LittlerootTown_ProfessorBirchsLab_EventScript_ReceivePokedex
	applymovement LOCALID_BIRCHS_LAB_BIRCH, Common_Movement_WalkInPlaceFasterDown
	waitmovement LOCALID_BIRCHS_LAB_BIRCH
	playse SE_BALL_BOUNCE_1
	delay 30
	msgbox LittlerootTown_ProfessorBirchsLab_Text_BirchDexDropped, MSGBOX_DEFAULT
	closemessage
	goto LittlerootTown_ProfessorBirchsLab_EventScript_BirchResearchOffer
	end

@ Egg Drop hack: Birch research hand-ins. Bring him a hatched POKéMON,
@ he takes it, it ticks off the POKéDEX, and he pays in tokens +
@ shards + money by evolution stage. (Late-game reveal: the player
@ has been building the Eclipse army — not built here, and nothing
@ in this dialogue hints at it.)
LittlerootTown_ProfessorBirchsLab_EventScript_BirchResearchOffer::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_BirchResearchAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, LittlerootTown_ProfessorBirchsLab_EventScript_BirchResearchDone
LittlerootTown_ProfessorBirchsLab_EventScript_BirchResearchChoose::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_BirchResearchChoose, MSGBOX_DEFAULT
	special ChoosePartyMon
	goto_if_ge VAR_0x8004, PARTY_SIZE, LittlerootTown_ProfessorBirchsLab_EventScript_BirchResearchDone
	special IsSelectedMonEgg
	goto_if_eq VAR_RESULT, TRUE, LittlerootTown_ProfessorBirchsLab_EventScript_BirchResearchEggRefusal
	getpartysize
	goto_if_eq VAR_RESULT, 1, LittlerootTown_ProfessorBirchsLab_EventScript_BirchResearchOnlyMonRefusal
	specialvar VAR_RESULT, GetSelectedMonNicknameAndSpecies
	copyvar VAR_0x8006, VAR_RESULT
	bufferspeciesname STR_VAR_1, VAR_RESULT
	specialvar VAR_RESULT, GetSelectedMonEvolutionStage
	copyvar VAR_0x8005, VAR_RESULT
	msgbox LittlerootTown_ProfessorBirchsLab_Text_BirchResearchConfirm, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, LittlerootTown_ProfessorBirchsLab_EventScript_BirchResearchOffer
	@ Talk first, reward after: the stage thanks comes before the
	@ hand-in, so the tokens/shards/money never land before Birch
	@ has finished speaking. On the bag-full path the player hears
	@ Thanks, then the BagFull box, keeps the mon, and can retry.
	goto_if_eq VAR_0x8005, 1, LittlerootTown_ProfessorBirchsLab_EventScript_BirchResearchThanksStage1
	goto_if_eq VAR_0x8005, 2, LittlerootTown_ProfessorBirchsLab_EventScript_BirchResearchThanksStage2
	msgbox LittlerootTown_ProfessorBirchsLab_Text_BirchResearchThanksStage3, MSGBOX_DEFAULT
	closemessage
	goto LittlerootTown_ProfessorBirchsLab_EventScript_BirchResearchGiveReward
	end

LittlerootTown_ProfessorBirchsLab_EventScript_BirchResearchThanksStage1::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_BirchResearchThanksStage1, MSGBOX_DEFAULT
	closemessage
	goto LittlerootTown_ProfessorBirchsLab_EventScript_BirchResearchGiveReward
	end

LittlerootTown_ProfessorBirchsLab_EventScript_BirchResearchThanksStage2::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_BirchResearchThanksStage2, MSGBOX_DEFAULT
	closemessage
	goto LittlerootTown_ProfessorBirchsLab_EventScript_BirchResearchGiveReward
	end

LittlerootTown_ProfessorBirchsLab_EventScript_BirchResearchGiveReward::
	specialvar VAR_RESULT, GiveBirchResearchReward
	goto_if_eq VAR_RESULT, FALSE, LittlerootTown_ProfessorBirchsLab_EventScript_BirchResearchBagFull
	special SetSelectedMonPokedexCaught
	special RemoveSelectedPartyMon
	goto_if_eq VAR_0x8005, 1, LittlerootTown_ProfessorBirchsLab_EventScript_BirchResearchRewardStage1
	goto_if_eq VAR_0x8005, 2, LittlerootTown_ProfessorBirchsLab_EventScript_BirchResearchRewardStage2
	addmoney 3000
	release
	end

LittlerootTown_ProfessorBirchsLab_EventScript_BirchResearchRewardStage1::
	addmoney 500
	release
	end

LittlerootTown_ProfessorBirchsLab_EventScript_BirchResearchRewardStage2::
	addmoney 1500
	release
	end

LittlerootTown_ProfessorBirchsLab_EventScript_BirchResearchEggRefusal::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_BirchResearchEggRefusal, MSGBOX_DEFAULT
	goto LittlerootTown_ProfessorBirchsLab_EventScript_BirchResearchOffer
	end

LittlerootTown_ProfessorBirchsLab_EventScript_BirchResearchOnlyMonRefusal::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_BirchResearchOnlyMon, MSGBOX_DEFAULT
	goto LittlerootTown_ProfessorBirchsLab_EventScript_BirchResearchOffer
	end

LittlerootTown_ProfessorBirchsLab_EventScript_BirchResearchBagFull::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_BirchResearchBagFull, MSGBOX_DEFAULT
	release
	end

LittlerootTown_ProfessorBirchsLab_EventScript_BirchResearchDone::
	release
	end

LittlerootTown_ProfessorBirchsLab_EventScript_CanHaveAnyOneOfRarePokemon::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_CanHaveAnyOneOfRarePokemon, MSGBOX_DEFAULT
	release
	end

LittlerootTown_ProfessorBirchsLab_EventScript_GrassyPatchWaiting::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_GrassyPatchWaiting2, MSGBOX_DEFAULT
	release
	end

LittlerootTown_ProfessorBirchsLab_EventScript_TryRatePokedexOrRegister::
	goto_if_unset FLAG_HIDE_LITTLEROOT_TOWN_BIRCHS_LAB_UNKNOWN_0x380, ProfBirch_EventScript_RatePokedexOrRegister
	goto_if_eq VAR_DEX_UPGRADE_JOHTO_STARTER_STATE, 3, ProfBirch_EventScript_RatePokedexOrRegister
	goto_if_ge VAR_DEX_UPGRADE_JOHTO_STARTER_STATE, 6, ProfBirch_EventScript_RatePokedexOrRegister
	goto_if_eq VAR_BIRCH_LAB_STATE, 5, LittlerootTown_ProfessorBirchsLab_EventScript_PokemonAwait
	msgbox LittlerootTown_ProfessorBirchsLab_Text_BirchRivalGoneHome, MSGBOX_DEFAULT
	release
	end

EventScript_RegisterProfBirch::
	msgbox MatchCall_Text_BirchRegisterCall, MSGBOX_DEFAULT
	closemessage
	delay 30
	playfanfare MUS_REGISTER_MATCH_CALL
	msgbox MatchCall_Text_RegisteredBirch, MSGBOX_DEFAULT
	waitfanfare
	closemessage
	delay 30
	setflag FLAG_ENABLE_PROF_BIRCH_MATCH_CALL
	setvar VAR_REGISTER_BIRCH_STATE, 2
	release
	end

LittlerootTown_ProfessorBirchsLab_EventScript_GivePokedex::
	@ Egg Drop hack, intro rework: the POKéDEX comes LATER in this game.
	@ This first meeting is the gacha only — Birch is tinkering with his
	@ machine, shows it off, then gives the player one COMMON TOKEN to
	@ test it themselves. The pull itself lives on the gacha object.
	@ No ReceivePokedex call here, and FLAG_SYS_POKEMON_GET is only set
	@ once the pull actually succeeds (on the machine script).
	@ Staging: Birch is elbow-deep in the machine as the
	@ player walks in - a fiddle at the gacha and a couple of
	@ tool clicks before he even speaks.
	applymovement LOCALID_BIRCHS_LAB_BIRCH, Common_Movement_WalkInPlaceFasterLeft
	waitmovement LOCALID_BIRCHS_LAB_BIRCH
	playse SE_CLICK
	delay 10
	playse SE_CLICK
	delay 10
	msgbox LittlerootTown_ProfessorBirchsLab_Text_BirchTinkering, MSGBOX_DEFAULT
	closemessage
	delay 30
	@ Birch is mid-mutter at the machine; he turns and notices the
	@ player only now, so the turn goes between the mutter and the
	@ "Oh!" line (the tinkering text is split across two blocks so the
	@ turn can happen between them — no words changed).
	playse SE_PIN
	applymovement LOCALID_BIRCHS_LAB_BIRCH, Common_Movement_ExclamationMark
	waitmovement LOCALID_BIRCHS_LAB_BIRCH
	delay 20
	applymovement LOCALID_BIRCHS_LAB_BIRCH, Common_Movement_WalkInPlaceFasterUp
	waitmovement LOCALID_BIRCHS_LAB_BIRCH
	msgbox LittlerootTown_ProfessorBirchsLab_Text_BirchNoticesPlayer, MSGBOX_DEFAULT
	closemessage
	delay 30
	@ Egg Drop hack: Birch comes to the player — after the surprise
	@ he walks up from the gacha to stand in front of the player
	@ and the rest of the talk happens face to face. The player
	@ ends at (6,5) or (7,5) depending on which door they came
	@ through, so Birch's spot is (6,3) or (7,3). Every tile on
	@ both paths is open floor (0x3202) from the lab layout.
	getplayerxy VAR_TEMP_1, VAR_TEMP_2
	goto_if_eq VAR_TEMP_1, 6, LittlerootTown_ProfessorBirchsLab_EventScript_BirchToPlayer6
	applymovement LOCALID_BIRCHS_LAB_BIRCH, LittlerootTown_ProfessorBirchsLab_Movement_BirchToPlayerFront7
	waitmovement LOCALID_BIRCHS_LAB_BIRCH
	goto LittlerootTown_ProfessorBirchsLab_EventScript_BirchAtPlayer
LittlerootTown_ProfessorBirchsLab_EventScript_BirchToPlayer6::
	applymovement LOCALID_BIRCHS_LAB_BIRCH, LittlerootTown_ProfessorBirchsLab_Movement_BirchToPlayerFront6
	waitmovement LOCALID_BIRCHS_LAB_BIRCH
LittlerootTown_ProfessorBirchsLab_EventScript_BirchAtPlayer::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_ExplainEggs, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox LittlerootTown_ProfessorBirchsLab_Text_ExplainBalls, MSGBOX_DEFAULT
	closemessage
	delay 30
	msgbox LittlerootTown_ProfessorBirchsLab_Text_ExplainMissing, MSGBOX_DEFAULT
	closemessage
	delay 30
	@ Staging: the worry beat - Birch's head drops for a moment
	@ at the missing eggs, then he looks back up to the player.
	applymovement LOCALID_BIRCHS_LAB_BIRCH, Common_Movement_WalkInPlaceFasterDown
	waitmovement LOCALID_BIRCHS_LAB_BIRCH
	delay 40
	applymovement LOCALID_BIRCHS_LAB_BIRCH, Common_Movement_WalkInPlaceFasterUp
	waitmovement LOCALID_BIRCHS_LAB_BIRCH
	msgbox LittlerootTown_ProfessorBirchsLab_Text_DexNotReady, MSGBOX_DEFAULT
	closemessage
	delay 30
	@ Egg Drop hack: Birch stays facing the player for the gacha
	@ talk now — he walked up to them, so there is no turn back
	@ to the machine any more. The machine is right there on
	@ screen while he talks about it.
	msgbox LittlerootTown_ProfessorBirchsLab_Text_ExplainGacha, MSGBOX_DEFAULT
	closemessage
	delay 30
	@ Egg Drop hack: Birch does NOT pull for the player any more — he
	@ gives them one COMMON TOKEN and lets them test the machine
	@ themselves. The pull lives on the gacha object now. If the bag
	@ is somehow full, the token isn't lost: the give just fails and
	@ Birch hands one over again when talked to before the pull.
	msgbox LittlerootTown_ProfessorBirchsLab_Text_BirchGiveToken, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_COMMON_TOKEN, 1
	call_if_eq VAR_RESULT, FALSE, LittlerootTown_ProfessorBirchsLab_EventScript_BirchTokenNoRoom
	delay 30
	@ Walk back to his computer at (3,3) from in front of the
	@ player ((6,3) or (7,3)): down to row 4 first, then left
	@ along it, then up into (3,3) — around the player, never
	@ through them. Every tile is open floor (0x3202), and (3,3)
	@ is the desk tile Birch already walks onto.
	goto_if_eq VAR_TEMP_1, 6, LittlerootTown_ProfessorBirchsLab_EventScript_BirchToDesk6
	applymovement LOCALID_BIRCHS_LAB_BIRCH, LittlerootTown_ProfessorBirchsLab_Movement_BirchToDesk7
	waitmovement LOCALID_BIRCHS_LAB_BIRCH
	goto LittlerootTown_ProfessorBirchsLab_EventScript_BirchAtDesk
LittlerootTown_ProfessorBirchsLab_EventScript_BirchToDesk6::
	applymovement LOCALID_BIRCHS_LAB_BIRCH, LittlerootTown_ProfessorBirchsLab_Movement_BirchToDesk6
	waitmovement LOCALID_BIRCHS_LAB_BIRCH
LittlerootTown_ProfessorBirchsLab_EventScript_BirchAtDesk::
	@ Save (3,3) as Birch's permanent spot, so on later map loads he
	@ spawns at his computer, not back at the gacha.
	copyobjectxytoperm LOCALID_BIRCHS_LAB_BIRCH
	setvar VAR_BIRCH_LAB_STATE, 5
	setvar VAR_LITTLEROOT_INTRO_STATE, 8
	setvar VAR_ROUTE101_STATE, 3
	setflag FLAG_ADVENTURE_STARTED
	setflag FLAG_HIDE_ROUTE_101_BIRCH_ZIGZAGOON_BATTLE
	setflag FLAG_HIDE_ROUTE_101_ZIGZAGOON
	setflag FLAG_HIDE_ROUTE_101_BIRCH_STARTERS_BAG
	clearflag FLAG_HIDE_ROUTE_101_BOY
	setflag FLAG_HIDE_ROUTE101_BIRCH_NOTES
	setflag FLAG_HIDE_DEVON_CORP_MISSING_GEAR
	setflag FLAG_HIDE_OLDALE_NEST
	setvar VAR_OLDALE_TOWN_STATE, 1
	setvar VAR_LITTLEROOT_RIVAL_STATE, 4
	setvar VAR_LITTLEROOT_TOWN_STATE, 3
	releaseall
	end

LittlerootTown_ProfessorBirchsLab_EventScript_RandomStarterEggPull::
	random 27
	goto_if_eq VAR_RESULT, 0, LittlerootTown_ProfessorBirchsLab_EventScript_givemonBulbasaur
	goto_if_eq VAR_RESULT, 1, LittlerootTown_ProfessorBirchsLab_EventScript_givemonCharmander
	goto_if_eq VAR_RESULT, 2, LittlerootTown_ProfessorBirchsLab_EventScript_givemonSquirtle
	goto_if_eq VAR_RESULT, 3, LittlerootTown_ProfessorBirchsLab_EventScript_givemonChikorita
	goto_if_eq VAR_RESULT, 4, LittlerootTown_ProfessorBirchsLab_EventScript_givemonCyndaquil
	goto_if_eq VAR_RESULT, 5, LittlerootTown_ProfessorBirchsLab_EventScript_givemonTotodile
	goto_if_eq VAR_RESULT, 6, LittlerootTown_ProfessorBirchsLab_EventScript_givemonTreecko
	goto_if_eq VAR_RESULT, 7, LittlerootTown_ProfessorBirchsLab_EventScript_givemonTorchic
	goto_if_eq VAR_RESULT, 8, LittlerootTown_ProfessorBirchsLab_EventScript_givemonMudkip
	goto_if_eq VAR_RESULT, 9, LittlerootTown_ProfessorBirchsLab_EventScript_givemonTurtwig
	goto_if_eq VAR_RESULT, 10, LittlerootTown_ProfessorBirchsLab_EventScript_givemonChimchar
	goto_if_eq VAR_RESULT, 11, LittlerootTown_ProfessorBirchsLab_EventScript_givemonPiplup
	goto_if_eq VAR_RESULT, 12, LittlerootTown_ProfessorBirchsLab_EventScript_givemonSnivy
	goto_if_eq VAR_RESULT, 13, LittlerootTown_ProfessorBirchsLab_EventScript_givemonTepig
	goto_if_eq VAR_RESULT, 14, LittlerootTown_ProfessorBirchsLab_EventScript_givemonOshawott
	goto_if_eq VAR_RESULT, 15, LittlerootTown_ProfessorBirchsLab_EventScript_givemonChespin
	goto_if_eq VAR_RESULT, 16, LittlerootTown_ProfessorBirchsLab_EventScript_givemonFennekin
	goto_if_eq VAR_RESULT, 17, LittlerootTown_ProfessorBirchsLab_EventScript_givemonFroakie
	goto_if_eq VAR_RESULT, 18, LittlerootTown_ProfessorBirchsLab_EventScript_givemonRowlet
	goto_if_eq VAR_RESULT, 19, LittlerootTown_ProfessorBirchsLab_EventScript_givemonLitten
	goto_if_eq VAR_RESULT, 20, LittlerootTown_ProfessorBirchsLab_EventScript_givemonPopplio
	goto_if_eq VAR_RESULT, 21, LittlerootTown_ProfessorBirchsLab_EventScript_givemonGrookey
	goto_if_eq VAR_RESULT, 22, LittlerootTown_ProfessorBirchsLab_EventScript_givemonScorbunny
	goto_if_eq VAR_RESULT, 23, LittlerootTown_ProfessorBirchsLab_EventScript_givemonSobble
	goto_if_eq VAR_RESULT, 24, LittlerootTown_ProfessorBirchsLab_EventScript_givemonSprigatito
	goto_if_eq VAR_RESULT, 25, LittlerootTown_ProfessorBirchsLab_EventScript_givemonFuecoco
	goto_if_eq VAR_RESULT, 26, LittlerootTown_ProfessorBirchsLab_EventScript_givemonQuaxly
	end

LittlerootTown_ProfessorBirchsLab_EventScript_givemonBulbasaur::
	givemon SPECIES_BULBASAUR, 5, ITEM_NONE,
	goto LittlerootTown_ProfessorBirchsLab_EventScript_AfterEggPull
	end

LittlerootTown_ProfessorBirchsLab_EventScript_givemonCharmander::
	givemon SPECIES_CHARMANDER, 5, ITEM_NONE
	goto LittlerootTown_ProfessorBirchsLab_EventScript_AfterEggPull
	end

LittlerootTown_ProfessorBirchsLab_EventScript_givemonSquirtle::
	givemon SPECIES_SQUIRTLE, 5, ITEM_NONE
	goto LittlerootTown_ProfessorBirchsLab_EventScript_AfterEggPull
	end

LittlerootTown_ProfessorBirchsLab_EventScript_givemonChikorita::
	givemon SPECIES_CHIKORITA, 5, ITEM_NONE
	goto LittlerootTown_ProfessorBirchsLab_EventScript_AfterEggPull
	end

LittlerootTown_ProfessorBirchsLab_EventScript_givemonCyndaquil::
	givemon SPECIES_CYNDAQUIL, 5, ITEM_NONE
	goto LittlerootTown_ProfessorBirchsLab_EventScript_AfterEggPull
	end

LittlerootTown_ProfessorBirchsLab_EventScript_givemonTotodile::
	givemon SPECIES_TOTODILE, 5, ITEM_NONE
	goto LittlerootTown_ProfessorBirchsLab_EventScript_AfterEggPull
	end

LittlerootTown_ProfessorBirchsLab_EventScript_givemonTreecko::
	givemon SPECIES_TREECKO, 5, ITEM_NONE
	goto LittlerootTown_ProfessorBirchsLab_EventScript_AfterEggPull
	end

LittlerootTown_ProfessorBirchsLab_EventScript_givemonTorchic::
	givemon SPECIES_TORCHIC, 5, ITEM_NONE
	goto LittlerootTown_ProfessorBirchsLab_EventScript_AfterEggPull
	end

LittlerootTown_ProfessorBirchsLab_EventScript_givemonMudkip::
	givemon SPECIES_MUDKIP, 5, ITEM_NONE
	goto LittlerootTown_ProfessorBirchsLab_EventScript_AfterEggPull
	end

LittlerootTown_ProfessorBirchsLab_EventScript_givemonTurtwig::
	givemon SPECIES_TURTWIG, 5, ITEM_NONE
	goto LittlerootTown_ProfessorBirchsLab_EventScript_AfterEggPull
	end

LittlerootTown_ProfessorBirchsLab_EventScript_givemonChimchar::
	givemon SPECIES_CHIMCHAR, 5, ITEM_NONE
	goto LittlerootTown_ProfessorBirchsLab_EventScript_AfterEggPull
	end

LittlerootTown_ProfessorBirchsLab_EventScript_givemonPiplup::
	givemon SPECIES_PIPLUP, 5, ITEM_NONE
	goto LittlerootTown_ProfessorBirchsLab_EventScript_AfterEggPull
	end

LittlerootTown_ProfessorBirchsLab_EventScript_givemonSnivy::
	givemon SPECIES_SNIVY, 5, ITEM_NONE
	goto LittlerootTown_ProfessorBirchsLab_EventScript_AfterEggPull
	end

LittlerootTown_ProfessorBirchsLab_EventScript_givemonTepig::
	givemon SPECIES_TEPIG, 5, ITEM_NONE
	goto LittlerootTown_ProfessorBirchsLab_EventScript_AfterEggPull
	end

LittlerootTown_ProfessorBirchsLab_EventScript_givemonOshawott::
	givemon SPECIES_OSHAWOTT, 5, ITEM_NONE
	goto LittlerootTown_ProfessorBirchsLab_EventScript_AfterEggPull
	end

LittlerootTown_ProfessorBirchsLab_EventScript_givemonChespin::
	givemon SPECIES_CHESPIN, 5, ITEM_NONE
	goto LittlerootTown_ProfessorBirchsLab_EventScript_AfterEggPull
	end

LittlerootTown_ProfessorBirchsLab_EventScript_givemonFennekin::
	givemon SPECIES_FENNEKIN, 5, ITEM_NONE
	goto LittlerootTown_ProfessorBirchsLab_EventScript_AfterEggPull
	end

LittlerootTown_ProfessorBirchsLab_EventScript_givemonFroakie::
	givemon SPECIES_FROAKIE, 5, ITEM_NONE
	goto LittlerootTown_ProfessorBirchsLab_EventScript_AfterEggPull
	end

LittlerootTown_ProfessorBirchsLab_EventScript_givemonRowlet::
	givemon SPECIES_ROWLET, 5, ITEM_NONE
	goto LittlerootTown_ProfessorBirchsLab_EventScript_AfterEggPull
	end

LittlerootTown_ProfessorBirchsLab_EventScript_givemonLitten::
	givemon SPECIES_LITTEN, 5, ITEM_NONE
	goto LittlerootTown_ProfessorBirchsLab_EventScript_AfterEggPull
	end

LittlerootTown_ProfessorBirchsLab_EventScript_givemonPopplio::
	givemon SPECIES_POPPLIO, 5, ITEM_NONE
	goto LittlerootTown_ProfessorBirchsLab_EventScript_AfterEggPull
	end

LittlerootTown_ProfessorBirchsLab_EventScript_givemonGrookey::
	givemon SPECIES_GROOKEY, 5, ITEM_NONE
	goto LittlerootTown_ProfessorBirchsLab_EventScript_AfterEggPull
	end

LittlerootTown_ProfessorBirchsLab_EventScript_givemonScorbunny::
	givemon SPECIES_SCORBUNNY, 5, ITEM_NONE
	goto LittlerootTown_ProfessorBirchsLab_EventScript_AfterEggPull
	end

LittlerootTown_ProfessorBirchsLab_EventScript_givemonSobble::
	givemon SPECIES_SOBBLE, 5, ITEM_NONE
	goto LittlerootTown_ProfessorBirchsLab_EventScript_AfterEggPull
	end

LittlerootTown_ProfessorBirchsLab_EventScript_givemonSprigatito::
	givemon SPECIES_SPRIGATITO, 5, ITEM_NONE
	goto LittlerootTown_ProfessorBirchsLab_EventScript_AfterEggPull
	end

LittlerootTown_ProfessorBirchsLab_EventScript_givemonFuecoco::
	givemon SPECIES_FUECOCO, 5, ITEM_NONE
	goto LittlerootTown_ProfessorBirchsLab_EventScript_AfterEggPull
	end

LittlerootTown_ProfessorBirchsLab_EventScript_givemonQuaxly::
	givemon SPECIES_QUAXLY, 5, ITEM_NONE
	goto LittlerootTown_ProfessorBirchsLab_EventScript_AfterEggPull
	end

LittlerootTown_ProfessorBirchsLab_Text_GotStarterEgg:
	.string "{PLAYER} received a POKéMON!$"

LittlerootTown_ProfessorBirchsLab_EventScript_AfterEggPull::
	@ Save the givemon result first, before any msgbox: 0 = party,
	@ 1 = PC, 2 = no room anywhere. The gacha machine script reads
	@ VAR_0x8006 to decide whether the pull worked (and only then
	@ spends the token and sets the done flag).
	copyvar VAR_0x8006, VAR_RESULT
	goto_if_eq VAR_0x8006, 2, LittlerootTown_ProfessorBirchsLab_EventScript_AfterEggPullFail
	msgbox LittlerootTown_ProfessorBirchsLab_Text_GotStarterEgg, MSGBOX_DEFAULT
	closemessage
	bufferleadmonspeciesname STR_VAR_1
	msgbox LittlerootTown_ProfessorBirchsLab_Text_YourStarterLikesYou, MSGBOX_DEFAULT
	closemessage
	return

LittlerootTown_ProfessorBirchsLab_EventScript_AfterEggPullFail::
	return

LittlerootTown_ProfessorBirchsLab_EventScript_MayGivePokeBalls::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_MayGotPokedexTooTakeThese, MSGBOX_DEFAULT
	giveitem ITEM_POKE_BALL, 5
	call_if_eq VAR_RESULT, FALSE, LittlerootTown_ProfessorBirchsLab_EventScript_MayNoRoomForPokeBalls
	msgbox LittlerootTown_ProfessorBirchsLab_Text_CatchCutePokemonWithPokeBalls, MSGBOX_DEFAULT
	setvar VAR_RESULT, 0
	return

LittlerootTown_ProfessorBirchsLab_EventScript_BrendanGivePokeBalls::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_BrendanGotPokedexTooTakeThese, MSGBOX_DEFAULT
	giveitem ITEM_POKE_BALL, 5
	call_if_eq VAR_RESULT, FALSE, LittlerootTown_ProfessorBirchsLab_EventScript_BrendanNoRoomForPokeBalls
	msgbox LittlerootTown_ProfessorBirchsLab_Text_CatchCoolPokemonWithPokeBalls, MSGBOX_DEFAULT
	setvar VAR_RESULT, 1
	return

@ Egg Drop hack: kept for the LATER POKéDEX handover (not called during the
@ first meeting any more — Birch's POKéDEX isn't working yet then).
LittlerootTown_ProfessorBirchsLab_EventScript_ReceivePokedex::
	playfanfare MUS_OBTAIN_ITEM
	message LittlerootTown_ProfessorBirchsLab_Text_ReceivedPokedex
	waitfanfare
	setflag FLAG_SYS_POKEDEX_GET
	special SetUnlockedPokedexFlags
	setflag FLAG_RECEIVED_POKEDEX_FROM_BIRCH
	setvar VAR_CABLE_CLUB_TUTORIAL_STATE, 1
	return

LittlerootTown_ProfessorBirchsLab_EventScript_PokemonAwait::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_CountlessPokemonAwait, MSGBOX_DEFAULT
	closemessage
	goto LittlerootTown_ProfessorBirchsLab_EventScript_BirchResearchOffer
	end

LittlerootTown_ProfessorBirchsLab_EventScript_MayNoRoomForPokeBalls::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_OhYourBagsFull, MSGBOX_DEFAULT
	return

LittlerootTown_ProfessorBirchsLab_EventScript_BrendanNoRoomForPokeBalls::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_HeyYourBagsFull, MSGBOX_DEFAULT
	return

@ Egg Drop hack: the intro token hand-out failed because the bag is
@ full (practically impossible at New Game — the bag is empty — but
@ the scene must never soft-lock). The token is simply not given;
@ Birch hands one over again when talked to before the pull.
LittlerootTown_ProfessorBirchsLab_EventScript_BirchTokenNoRoom::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_OhYourBagsFull, MSGBOX_DEFAULT
	closemessage
	return

LittlerootTown_ProfessorBirchsLab_Movement_RivalApproachPlayer:
	walk_down
	walk_in_place_faster_left
	step_end

LittlerootTown_ProfessorBirchsLab_EventScript_Machine::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_SeriousLookingMachine, MSGBOX_SIGN
	end

@ Egg Drop hack: the lab starter gacha. Birch gives the player one
@ COMMON TOKEN in the intro; talking to the machine spends it on the
@ one-time starter pull (the same 27-starter pull the intro used to
@ do for the player). The pull only ever happens once, and the token
@ is only spent when the pull actually succeeds.
LittlerootTown_ProfessorBirchsLab_EventScript_GachaMachine::
	lock
	faceplayer
	goto_if_set FLAG_LAB_STARTER_GACHA_USED, LittlerootTown_ProfessorBirchsLab_EventScript_GachaMachineDone
	checkitem ITEM_COMMON_TOKEN
	goto_if_eq VAR_RESULT, FALSE, LittlerootTown_ProfessorBirchsLab_EventScript_GachaMachineNoToken
	call LittlerootTown_ProfessorBirchsLab_EventScript_RandomStarterEggPull
	goto_if_eq VAR_0x8006, 2, LittlerootTown_ProfessorBirchsLab_EventScript_GachaMachineNoRoom
	removeitem ITEM_COMMON_TOKEN
	playse SE_SHOP
	setflag FLAG_LAB_STARTER_GACHA_USED
	setflag FLAG_SYS_POKEMON_GET
	release
	end

LittlerootTown_ProfessorBirchsLab_EventScript_GachaMachineDone::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_GachaMachineDone, MSGBOX_DEFAULT
	release
	end

LittlerootTown_ProfessorBirchsLab_EventScript_GachaMachineNoToken::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_GachaMachineNoToken, MSGBOX_DEFAULT
	release
	end

LittlerootTown_ProfessorBirchsLab_EventScript_GachaMachineNoRoom::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_GachaMachineNoRoom, MSGBOX_DEFAULT
	release
	end


LittlerootTown_ProfessorBirchsLab_EventScript_Rival::
	lock
	faceplayer
	goto_if_eq VAR_DEX_UPGRADE_JOHTO_STARTER_STATE, 5, LittlerootTown_ProfessorBirchsLab_EventScript_RivalFuturePlans
	goto_if_ge VAR_DEX_UPGRADE_JOHTO_STARTER_STATE, 6, LittlerootTown_ProfessorBirchsLab_EventScript_RivalHaveYouGoneToBattleFrontier
	goto_if_ge VAR_DEX_UPGRADE_JOHTO_STARTER_STATE, 2, LittlerootTown_ProfessorBirchsLab_EventScript_RivalTakeBreakFromFieldwork
	checkplayergender
	call_if_eq VAR_RESULT, MALE, LittlerootTown_ProfessorBirchsLab_EventScript_MayWhereShouldIGoNext
	call_if_eq VAR_RESULT, FEMALE, LittlerootTown_ProfessorBirchsLab_EventScript_BrendanWhereShouldIGoNext
	release
	end

LittlerootTown_ProfessorBirchsLab_EventScript_MayWhereShouldIGoNext::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_MayWhereShouldIGoNext, MSGBOX_DEFAULT
	return

LittlerootTown_ProfessorBirchsLab_EventScript_BrendanWhereShouldIGoNext::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_BrendanWhereShouldIGoNext, MSGBOX_DEFAULT
	return

LittlerootTown_ProfessorBirchsLab_EventScript_RivalFuturePlans::
	checkplayergender
	call_if_eq VAR_RESULT, MALE, LittlerootTown_ProfessorBirchsLab_EventScript_MayWhatNextImStayingHere
	call_if_eq VAR_RESULT, FEMALE, LittlerootTown_ProfessorBirchsLab_EventScript_BrendanPreferCollectingSlowly
	release
	end

LittlerootTown_ProfessorBirchsLab_EventScript_MayWhatNextImStayingHere::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_MayWhatNextImStayingHere, MSGBOX_DEFAULT
	return

LittlerootTown_ProfessorBirchsLab_EventScript_BrendanPreferCollectingSlowly:
	msgbox LittlerootTown_ProfessorBirchsLab_Text_BrendanPreferCollectingSlowly, MSGBOX_DEFAULT
	return

LittlerootTown_ProfessorBirchsLab_EventScript_RivalHaveYouGoneToBattleFrontier::
	checkplayergender
	call_if_eq VAR_RESULT, MALE, LittlerootTown_ProfessorBirchsLab_EventScript_MayHaveYouGoneToBattleFrontier
	call_if_eq VAR_RESULT, FEMALE, LittlerootTown_ProfessorBirchsLab_EventScript_BrendanHaveYouGoneToBattleFrontier
	release
	end

LittlerootTown_ProfessorBirchsLab_EventScript_MayHaveYouGoneToBattleFrontier::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_MayHaveYouGoneToBattleFrontier, MSGBOX_DEFAULT
	return

LittlerootTown_ProfessorBirchsLab_EventScript_BrendanHaveYouGoneToBattleFrontier::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_BrendanHaveYouGoneToBattleFrontier, MSGBOX_DEFAULT
	return

LittlerootTown_ProfessorBirchsLab_EventScript_RivalTakeBreakFromFieldwork::
	checkplayergender
	call_if_eq VAR_RESULT, MALE, LittlerootTown_ProfessorBirchsLab_EventScript_MayTakeBreakFromFieldwork
	call_if_eq VAR_RESULT, FEMALE, LittlerootTown_ProfessorBirchsLab_EventScript_BrendanTakeBreakFromFieldwork
	release
	end

LittlerootTown_ProfessorBirchsLab_EventScript_MayTakeBreakFromFieldwork::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_MayTakeBreakFromFieldwork, MSGBOX_DEFAULT
	return

LittlerootTown_ProfessorBirchsLab_EventScript_BrendanTakeBreakFromFieldwork::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_BrendanTakeBreakFromFieldwork, MSGBOX_DEFAULT
	return

LittlerootTown_ProfessorBirchsLab_EventScript_PC::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_PCUsedForResearch, MSGBOX_SIGN
	end

LittlerootTown_ProfessorBirchsLab_EventScript_Bookshelf::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_CrammedWithBooksOnPokemon, MSGBOX_SIGN
	end

LittlerootTown_ProfessorBirchsLab_EventScript_Book::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_BookTooHardToRead, MSGBOX_SIGN
	end

LittlerootTown_ProfessorBirchsLab_EventScript_ScottAboardSSTidalCall::
	lockall
	pokenavcall LittlerootTown_ProfessorBirchsLab_Text_ScottAboardSSTidalCall
	waitmessage
	clearflag FLAG_SCOTT_CALL_BATTLE_FRONTIER
	releaseall
	end

LittlerootTown_ProfessorBirchsLab_Text_BirchAwayOnFieldwork:
	.string "Hunh? PROF. BIRCH?\p"
	.string "The PROF's away on fieldwork.\n"
	.string "Ergo, he isn't here.\p"
	.string "Oh, let me explain what fieldwork is.\p"
	.string "It is to study things in the natural\n"
	.string "environment, like fields and mountains,\l"
	.string "instead of a laboratory.\p"
	.string "The PROF isn't one for doing desk work.\n"
	.string "He's the type of person who would\l"
	.string "rather go outside and experience\l"
	.string "things than read about them here.$"

LittlerootTown_ProfessorBirchsLab_Text_BirchIsntOneForDeskWork:
	.string "The PROF isn't one for doing desk work.\n"
	.string "He's the type of person who would\l"
	.string "rather go outside and experience\l"
	.string "things than read about them here.$"

LittlerootTown_ProfessorBirchsLab_Text_BirchEnjoysRivalsHelpToo:
	.string "PROF. BIRCH is studying the habitats\n"
	.string "and distribution of POKéMON.\p"
	.string "The PROF enjoys {RIVAL}'s help, too.\n"
	.string "There's a lot of love there.$"

LittlerootTown_ProfessorBirchsLab_Text_AideStopAtDoor:
	.string "Hold it! Where do you think\n"
	.string "you're going?\p"
	.string "Out there with no POKéMON?\n"
	.string "You'd be in trouble out there!\p"
	.string "Go on, give that gacha a pull\n"
	.string "first. You've got a TOKEN.$"

LittlerootTown_ProfessorBirchsLab_Text_AideGoPullGacha:
	.string "That gacha's ready when you are.\n"
	.string "Give it a pull, then you can go.$"

LittlerootTown_ProfessorBirchsLab_Text_LikeYouToHavePokemon:
	.string "PROF. BIRCH: So, {PLAYER}{KUN}.\p"
	.string "I've heard so much about you from\n"
	.string "your father.\p"
	.string "I've heard that you don't have your\n"
	.string "own POKéMON yet.\p"
	.string "But the way you battled earlier,\n"
	.string "you pulled it off with aplomb!\p"
	.string "I guess you have your father's blood\n"
	.string "in your veins after all!\p"
	.string "Oh, yes. As thanks for rescuing me,\n"
	.string "I'd like you to have the POKéMON you\l"
	.string "used earlier.\p"
	.string "{PLAYER} received the {STR_VAR_1}!$"

LittlerootTown_ProfessorBirchsLab_Text_WhyNotGiveNicknameToMon:
	.string "PROF. BIRCH: While you're at it, why not\n"
	.string "give a nickname to that {STR_VAR_1}?$"

LittlerootTown_ProfessorBirchsLab_Text_MightBeGoodIdeaToGoSeeRival:
	.string "PROF. BIRCH: If you work at POKéMON\n"
	.string "and gain experience, I think you'll make\l"
	.string "an extremely good TRAINER.\p"
	.string "My kid, {RIVAL}, is also studying\n"
	.string "POKéMON while helping me out.\p"
	.string "{PLAYER}{KUN}, don't you think it might be\n"
	.string "a good idea to go see {RIVAL}?$"

LittlerootTown_ProfessorBirchsLab_Text_GetRivalToTeachYou:
	.string "PROF. BIRCH: Great!\n"
	.string "{RIVAL} should be happy, too.\p"
	.string "Get {RIVAL} to teach you what it\n"
	.string "means to be a TRAINER.$"

LittlerootTown_ProfessorBirchsLab_Text_DontBeThatWay:
	.string "PROF. BIRCH: Oh, don't be that way.\n"
	.string "You should go meet my kid.$"

LittlerootTown_ProfessorBirchsLab_Text_BirchRivalGoneHome:
	.string "PROF. BIRCH: {RIVAL}?\n"
	.string "Gone home, I think.\p"
	.string "Or maybe that kid's scrabbling around\n"
	.string "in tall grass again somewhere…\p"
	.string "If you or your POKéMON get tired,\n"
	.string "you should get some rest at home.$"

LittlerootTown_ProfessorBirchsLab_Text_BirchTinkering:
	.string "Come on... just one more\n"
	.string "tweak and she'll-$"

LittlerootTown_ProfessorBirchsLab_Text_BirchNoticesPlayer:
	.string "Oh! {PLAYER}! When did\n"
	.string "you get here?\p"
	.string "Sorry. I've been at that\n"
	.string "gacha all morning.$"

LittlerootTown_ProfessorBirchsLab_Text_BirchNoPokedexYet:
	.string "Still working on that\n"
	.string "POKéDEX, {PLAYER}.\p"
	.string "It blinks at me. I blink back.\n"
	.string "Neither of us is winning.\p"
	.string "Come back soon. I'll have\n"
	.string "it figured out.$"

LittlerootTown_ProfessorBirchsLab_Text_BirchDexReady:
	.string "{PLAYER}! A badge! You did it!\n"
	.string "And look! I finally\p"
	.string "got it working.\p"
	.string "This POKéDEX. It records the ones\n"
	.string "you hatch, not the ones you catch.\p"
	.string "It tells you an egg's tier, and\n"
	.string "what it can hatch into.\p"
	.string "Here, take it...$"

LittlerootTown_ProfessorBirchsLab_Text_BirchDexDropped:
	.string "Oops! I dropped it again.\n"
	.string "It still works, though. Probably.$"

@ Egg Drop hack: May break-in - the redirect for a badge-holder
@ who hasn't had the scene yet. Birch sent a scientist to fetch
@ the player from Rustboro; the Dex waits for the scene.
LittlerootTown_ProfessorBirchsLab_Text_BirchDexSentScientist:
	.string "The POKéDEX? I sent a scientist\n"
	.string "to RUSTBORO to fetch you.\p"
	.string "I think I've finally fixed it.\n"
	.string "Go and find him.$"

@ Egg Drop hack: May break-in scene texts. One idea per box,
@ one or two sentences, two lines per page at most.
LittlerootTown_ProfessorBirchsLab_Text_MayBreakInStop:
	.string "Stop. I'm not running\n"
	.string "any more.$"

LittlerootTown_ProfessorBirchsLab_Text_MayBreakInEgg:
	.string "You want to know what\n"
	.string "I took, don't you?\p"
	.string "A super rare egg.\n"
	.string "The rarest one here.$"

LittlerootTown_ProfessorBirchsLab_Text_MayBreakInKey:
	.string "It was never a break-in.\n"
	.string "I have a key.\p"
	.string "He gave it to me.$"

LittlerootTown_ProfessorBirchsLab_Text_MayBreakInBirchLetHerGo:
	.string "Let her go.\n"
	.string "Please. I will explain.$"

LittlerootTown_ProfessorBirchsLab_Text_MayBreakInAskHim:
	.string "Ask him what the research\n"
	.string "is for.\p"
	.string "Ask him where they all go.$"

LittlerootTown_ProfessorBirchsLab_Text_MayBreakInChallenge:
	.string "You want it back?\n"
	.string "Then take it from me.$"

LittlerootTown_ProfessorBirchsLab_Text_MayBattleIntro:
	.string "Let's see what you've got!$"

LittlerootTown_ProfessorBirchsLab_Text_MayBattleDefeated:
	.string "Huh. You're stronger\n"
	.string "than I thought.$"

LittlerootTown_ProfessorBirchsLab_Text_MayBattleVictory:
	.string "See? You weren't ready.\n"
	.string "Not yet.$"

LittlerootTown_ProfessorBirchsLab_Text_MayBreakInWinBranch:
	.string "I was holding back.\n"
	.string "But the egg stays with me.$"

LittlerootTown_ProfessorBirchsLab_Text_MayBreakInExit:
	.string "See you around, {PLAYER}.\n"
	.string "Don't follow me.$"

LittlerootTown_ProfessorBirchsLab_Text_MayBreakInBirchAfter:
	.string "Come and talk to me.\n"
	.string "I'll explain what I can.$"

LittlerootTown_ProfessorBirchsLab_Text_BirchResearchAsk:
	.string "Say, {PLAYER}. I'm collecting\n"
	.string "POKéMON for my research.\p"
	.string "Got one you could spare?\n"
	.string "I'd make it worth your while.$"

LittlerootTown_ProfessorBirchsLab_Text_BirchResearchChoose:
	.string "Which one will you\n"
	.string "give me?$"

LittlerootTown_ProfessorBirchsLab_Text_BirchResearchConfirm:
	.string "You'll give me your\n"
	.string "{STR_VAR_1}? Are you sure?$"

LittlerootTown_ProfessorBirchsLab_Text_BirchResearchThanksStage1:
	.string "Thank you, {PLAYER}!\n"
	.string "This helps my research a lot.\p"
	.string "Here's a COMMON TOKEN, a SHARD,\n"
	.string "and ¥500 for it.$"

LittlerootTown_ProfessorBirchsLab_Text_BirchResearchThanksStage2:
	.string "Thank you, {PLAYER}!\n"
	.string "This helps my research a lot.\p"
	.string "Here's an UNCOMMON TOKEN,\n"
	.string "2 SHARDS, and ¥1,500 for it.$"

LittlerootTown_ProfessorBirchsLab_Text_BirchResearchThanksStage3:
	.string "Thank you, {PLAYER}!\n"
	.string "This helps my research a lot.\p"
	.string "Here's a RARE TOKEN, 3 SHARDS,\n"
	.string "and ¥3,000 for it.$"

LittlerootTown_ProfessorBirchsLab_Text_BirchResearchEggRefusal:
	.string "Oh, that's an egg!\n"
	.string "I need one that's hatched.$"

LittlerootTown_ProfessorBirchsLab_Text_BirchResearchOnlyMon:
	.string "That's your only POKéMON!\n"
	.string "I can't take that one.$"

LittlerootTown_ProfessorBirchsLab_Text_BirchResearchBagFull:
	.string "Oh dear, your BAG is full!\n"
	.string "I can't fit the reward in.$"

LittlerootTown_ProfessorBirchsLab_Text_ReceivedPokedex:
	.string "{PLAYER} received the POKéDEX!$"

LittlerootTown_ProfessorBirchsLab_Text_ExplainBalls:
	.string "It's the eggs I'm worried\n"
	.string "about. They're getting rarer.\p"
	.string "Something is happening\n"
	.string "to them. I just know it.\p"
	.string "And that... that worries me.$"

LittlerootTown_ProfessorBirchsLab_Text_ExplainEggs:
	.string "So, eggs are it now.\n"
	.string "That's how you get POKéMON.\p"
	.string "Beat one in battle, and it\n"
	.string "may drop an egg.\p"
	.string "Or buy one at the POKéMART.$"

LittlerootTown_ProfessorBirchsLab_Text_ExplainMissing:
	.string "Train them. Battle the GYMS.\n"
	.string "Build the rarest, toughest\p"
	.string "team you can.\p"
	.string "But listen... the rarest\n"
	.string "eggs are going missing.\p"
	.string "Someone is taking them.\n"
	.string "I need your help, {PLAYER}.$"

LittlerootTown_ProfessorBirchsLab_Text_DexNotReady:
	.string "Oh, and that thing on my\n"
	.string "desk? That's the POKéDEX.\p"
	.string "That one's still thinking\n"
	.string "about it, I'm afraid.\p"
	.string "Come back once I've figured\n"
	.string "out what it's doing.$"

	LittlerootTown_ProfessorBirchsLab_Text_ExplainGacha:
	.string "This beauty? My starter\n"
	.string "gacha. It's free, just for you.\p"
	.string "One pull, one egg.\p"
	.string "It can be any starter,\n"
	.string "from any region.\p"
	.string "All 27 of them.\p"
	.string "And it hatches straight away.\n"
	.string "No walking, no waiting.\p"
	.string "Other gachas out in the world\n"
	.string "work the same way, but they\p"
	.string "won't all be free.$"

	LittlerootTown_ProfessorBirchsLab_Text_BirchGiveToken:
	.string "Here, take this TOKEN.\n"
	.string "Go on, give her a pull.\p"
	.string "She's been acting up all\n"
	.string "morning. Test it for me.$"

LittlerootTown_ProfessorBirchsLab_Text_BirchTokenAgain:
	.string "Oh, you need a TOKEN?\n"
	.string "Here, take this one.\p"
	.string "Go on, give her a pull.$"

LittlerootTown_ProfessorBirchsLab_Text_BirchNudge:
	.string "Go on, give the gacha\n"
	.string "a pull!\p"
	.string "That TOKEN's burning a hole\n"
	.string "in your pocket.$"

LittlerootTown_ProfessorBirchsLab_Text_GachaMachineNoToken:
	.string "This gacha needs a COMMON\n"
	.string "TOKEN to run.$"

LittlerootTown_ProfessorBirchsLab_Text_GachaMachineDone:
	.string "The starter gacha sits quiet.\n"
	.string "You've already had your pull.$"

LittlerootTown_ProfessorBirchsLab_Text_GachaMachineNoRoom:
	.string "There's no room for a new\n"
	.string "POKéMON! Make some space first.$"

	LittlerootTown_ProfessorBirchsLab_Text_YourStarterLikesYou:
	.string "BIRCH: A {STR_VAR_1}!\n"
	.string "What a great first pull.\p"
	.string "I can tell it likes you\n"
	.string "already, {PLAYER}.$"

LittlerootTown_ProfessorBirchsLab_Text_CountlessPokemonAwait:
	.string "PROF. BIRCH: Countless POKéMON\n"
	.string "await you!\p"
	.string "Argh, I'm getting the itch to get out\n"
	.string "and do fieldwork again!$"

LittlerootTown_ProfessorBirchsLab_Text_MayGotPokedexTooTakeThese:
	.string "MAY: Oh, wow, {PLAYER}{KUN}!\n"
	.string "You got a POKéDEX, too!\p"
	.string "That's great! Just like me!\n"
	.string "I've got something for you, too!$"

LittlerootTown_ProfessorBirchsLab_Text_CatchCutePokemonWithPokeBalls:
	.string "MAY: It's fun if you can get a lot of\n"
	.string "POKéMON!\p"
	.string "I'm going to look all over the place\n"
	.string "because I want different POKéMON.\p"
	.string "If I find any cute POKéMON, I'll catch\n"
	.string "them with POKé BALLS!$"

LittlerootTown_ProfessorBirchsLab_Text_OhYourBagsFull:
	.string "Oh? Your BAG's full.$"

LittlerootTown_ProfessorBirchsLab_Text_MayWhereShouldIGoNext:
	.string "MAY: I wonder where I should go look\n"
	.string "for POKéMON next?$"

LittlerootTown_ProfessorBirchsLab_Text_BrendanGotPokedexTooTakeThese:
	.string "BRENDAN: Huh…\n"
	.string "So you got a POKéDEX, too.\p"
	.string "Well then, here.\n"
	.string "I'll give you these.$"

LittlerootTown_ProfessorBirchsLab_Text_CatchCoolPokemonWithPokeBalls:
	.string "BRENDAN: You know it's more fun to\n"
	.string "have a whole bunch of POKéMON.\p"
	.string "I'm going to explore all over the place\n"
	.string "to find different POKéMON.\p"
	.string "If I find any cool POKéMON, you bet\n"
	.string "I'll try to get them with POKé BALLS.$"

LittlerootTown_ProfessorBirchsLab_Text_HeyYourBagsFull:
	.string "Hey, your BAG's full.$"

LittlerootTown_ProfessorBirchsLab_Text_BrendanWhereShouldIGoNext:
	.string "BRENDAN: Where should I look for\n"
	.string "POKéMON next…$"

LittlerootTown_ProfessorBirchsLab_Text_SeriousLookingMachine:
	.string "It's a serious-looking machine.\n"
	.string "The PROF must use this for research.$"

LittlerootTown_ProfessorBirchsLab_Text_PCUsedForResearch:
	.string "It's a PC used for research.\n"
	.string "Better not mess around with it.$"

LittlerootTown_ProfessorBirchsLab_Text_CrammedWithBooksOnPokemon:
	.string "It's crammed with books on POKéMON.$"

LittlerootTown_ProfessorBirchsLab_Text_BookTooHardToRead:
	.string "It's a book that's too hard to read.$"

LittlerootTown_ProfessorBirchsLab_Text_OtherRegionsUpgradeToNational:
	.string "PROF. BIRCH: Now…\p"
	.string "{PLAYER}{KUN} and {RIVAL}, I've had the two\n"
	.string "of you help me study POKéMON.\p"
	.string "Thanks to your help, new facts\n"
	.string "are coming to light.\p"
	.string "It appears that in the HOENN region,\n"
	.string "there are also POKéMON from other\l"
	.string "regions.\p"
	.string "It goes to show how rich and varied\n"
	.string "the natural environments of HOENN\l"
	.string "happen to be.\p"
	.string "That's why I think it's necessary for\n"
	.string "me to upgrade your POKéDEX to\l"
	.string "the NATIONAL Mode.\p"
	.string "Here, let me see your POKéDEX units.$"

LittlerootTown_ProfessorBirchsLab_Text_MayUpgradeSoCool:
	.string "MAY: Eheheh!\p"
	.string "It's so cool that even my POKéDEX\n"
	.string "is getting updated!\p"
	.string "It's because you went out and caught\n"
	.string "so many POKéMON, {PLAYER}{KUN}!$"

LittlerootTown_ProfessorBirchsLab_Text_BrendanYouCanThankMe:
	.string "BRENDAN: I went out all over HOENN\n"
	.string "and checked out POKéMON.\p"
	.string "You can thank me for getting\n"
	.string "the NATIONAL Mode POKéDEX.\p"
	.string "Yep, you're lucky, {PLAYER}!$"

LittlerootTown_ProfessorBirchsLab_Text_OkayAllDone:
	.string "PROF. BIRCH: Okay, all done!$"

LittlerootTown_ProfessorBirchsLab_Text_PokedexUpgradedToNational:
	.string "{PLAYER}'s POKéDEX was upgraded\n"
	.string "to the NATIONAL Mode!$"

LittlerootTown_ProfessorBirchsLab_Text_GrassyPatchWaiting2:
	.string "PROF. BIRCH: But listen.\n"
	.string "You've become the CHAMPION,\l"
	.string "but your POKéMON journey isn't over.\p"
	.string "There is no end to the road\n"
	.string "that is POKéMON.\p"
	.string "Somewhere, there is a grassy patch\n"
	.string "that's waiting for you!$"

LittlerootTown_ProfessorBirchsLab_Text_MayTakeBreakFromFieldwork:
	.string "MAY: I think I'll take a short break\n"
	.string "from fieldwork.\p"
	.string "I think I'll help the PROF here for\n"
	.string "a while.$"

LittlerootTown_ProfessorBirchsLab_Text_BrendanTakeBreakFromFieldwork:
	.string "BRENDAN: For the time being,\n"
	.string "I'm taking a break from fieldwork.\p"
	.string "I'll be helping out the PROF here\n"
	.string "for a while.$"

LittlerootTown_ProfessorBirchsLab_Text_CompletedDexChoosePokemon:
	.string "PROF. BIRCH: Oh, {PLAYER}{KUN}!\n"
	.string "Let's have a look at your POKéDEX.\p"
	.string "… … … … … …\n"
	.string "… … … … … …\p"
	.string "Yes, there's no doubt about it.\p"
	.string "You really have completed the HOENN\n"
	.string "region's POKéDEX.\p"
	.string "That's more than just impressive.\p"
	.string "I have a gift for you.\p"
	.string "Consider it my show of appreciation\n"
	.string "for the fantastic work you've done.\p"
	.string "My gift is a rare POKéMON only found\n"
	.string "in another region!\p"
	.string "You can have any one of these\n"
	.string "three POKéMON!$"

LittlerootTown_ProfessorBirchsLab_Text_CanHaveAnyOneOfRarePokemon:
	.string "PROF. BIRCH: These are rare POKéMON\n"
	.string "only found in another region!\p"
	.string "You can have any one of these\n"
	.string "three POKéMON!$"

LittlerootTown_ProfessorBirchsLab_Text_YoullTakeCyndaquil:
	.string "PROF. BIRCH: The FIRE POKéMON\n"
	.string "CYNDAQUIL caught your eye!\p"
	.string "You're as sharp as ever!\p"
	.string "So the CYNDAQUIL is your choice?$"

LittlerootTown_ProfessorBirchsLab_Text_YoullTakeTotodile:
	.string "PROF. BIRCH: The WATER POKéMON\n"
	.string "TOTODILE is your choice!\p"
	.string "You know how to pick a good one.\p"
	.string "So, you'll take the TOTODILE?$"

LittlerootTown_ProfessorBirchsLab_Text_YoullTakeChikorita:
	.string "PROF. BIRCH: The GRASS POKéMON\n"
	.string "CHIKORITA is your choice!\p"
	.string "You sure know what you're doing.\p"
	.string "So, you'll take the CHIKORITA?$"

LittlerootTown_ProfessorBirchsLab_Text_TakeYourTimeAllInvaluable:
	.string "PROF. BIRCH: Take your time before\n"
	.string "you decide.\p"
	.string "They're all invaluable POKéMON.$"

@ Unused
LittlerootTown_ProfessorBirchsLab_Text_PickedFinePokemon:
	.string "PROF. BIRCH: I see!\n"
	.string "You picked a fine POKéMON!$"

LittlerootTown_ProfessorBirchsLab_Text_ReceivedJohtoStarter:
	.string "{PLAYER} received the {STR_VAR_1}\n"
	.string "from PROF. BIRCH!$"

@ Unused
LittlerootTown_ProfessorBirchsLab_Text_NicknameJohtoStarter:
	.string "Want to give a nickname to\n"
	.string "the {STR_VAR_1} you received?$"

LittlerootTown_ProfessorBirchsLab_Text_GrassyPatchWaiting:
	.string "PROF. BIRCH: Listen, {PLAYER}{KUN}.\n"
	.string "You've completed the HOENN POKéDEX,\l"
	.string "but your POKéMON journey isn't over.\p"
	.string "There is no end to the road\n"
	.string "that is POKéMON.\p"
	.string "Somewhere, there is a grassy patch\n"
	.string "that's waiting for you!$"

LittlerootTown_ProfessorBirchsLab_Text_BetterLeaveOthersAlone:
	.string "You received the promised POKéMON.\n"
	.string "Better leave the others alone.$"

@ Unused
LittlerootTown_ProfessorBirchsLab_Text_DontHaveAnyRoomForPokemon:
	.string "Oh, you don't have any room for\n"
	.string "this POKéMON.$"

LittlerootTown_ProfessorBirchsLab_Text_MayWhatNextImStayingHere:
	.string "MAY: {PLAYER}{KUN}, after this…\n"
	.string "What are you going to do?\p"
	.string "Are you going to keep battling\n"
	.string "and sharpening your skills?\p"
	.string "Or are you going to try filling\n"
	.string "the NATIONAL POKéDEX?\p"
	.string "I'm staying here to help the PROF.$"

LittlerootTown_ProfessorBirchsLab_Text_BrendanPreferCollectingSlowly:
	.string "BRENDAN: Rather than collecting\n"
	.string "POKéMON, I prefer slowly and \l"
	.string "steadily raising the one I chose.$"

LittlerootTown_ProfessorBirchsLab_Text_MayHaveYouGoneToBattleFrontier:
	.string "MAY: Oh, hi, {PLAYER}{KUN}!\n"
	.string "Have you gone to that place,\l"
	.string "the BATTLE FRONTIER?$"

LittlerootTown_ProfessorBirchsLab_Text_BrendanHaveYouGoneToBattleFrontier:
	.string "BRENDAN: Hey, {PLAYER}!\n"
	.string "Have you gone out to that place,\l"
	.string "the BATTLE FRONTIER?$"

LittlerootTown_ProfessorBirchsLab_Text_ScottAboardSSTidalCall:
	.string "… … … … … …\n"
	.string "… … … … … Beep!\p"
	.string "SCOTT: Hi, hi, {PLAYER}!\n"
	.string "It's me, SCOTT.\p"
	.string "I'm aboard the S.S. TIDAL now.\n"
	.string "It feels great to be on the sea!\p"
	.string "By the way…\p"
	.string "There's this place that I'd like to\n"
	.string "invite you to for a visit.\p"
	.string "If you're interested, board a ferry\n"
	.string "at either SLATEPORT or LILYCOVE.\p"
	.string "I'll fill you in on the details when\n"
	.string "we meet. I'll be waiting!\p"
	.string "… … … … … …\n"
	.string "… … … … … Click!$"

Movement_BirchFromComputer:
	walk_right
	walk_right
	walk_right
	walk_down
	walk_in_place_faster_down
	step_end

Movement_BirchToComputer:
	walk_left
	walk_left
	walk_left
	walk_up
	walk_in_place_faster_up
	step_end

@ Egg Drop hack: walk back to the computer at (3,3) from the gacha
@ at (5,8) — up the open floor of column 5, left along row 4, then
@ up into (3,3). Never steps onto the gacha machine's tile (4,8).
Movement_BirchGachaToComputer:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_left
	walk_left
	walk_up
	walk_in_place_faster_up
	step_end

@ Egg Drop hack: no longer used — Birch walks to the player first
@ now, so the walk back starts in front of the player, not at
@ the gacha. Kept so the old path is still here to read.

@ Birch walks from the gacha (5,8) to stand in front of the
@ player at (6,3): up column 5, one step right, face down.
LittlerootTown_ProfessorBirchsLab_Movement_BirchToPlayerFront6:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_right
	walk_in_place_faster_down
	step_end

@ Same, for the player who came through the other door and
@ stands at (7,4): Birch ends at (7,3), facing down.
LittlerootTown_ProfessorBirchsLab_Movement_BirchToPlayerFront7:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_right
	walk_right
	walk_in_place_faster_down
	step_end

@ Birch walks from in front of the player at (6,3) back to his
@ computer (3,3): left, down to row 4, left along it, up in.
LittlerootTown_ProfessorBirchsLab_Movement_BirchToDesk6:
	walk_left
	walk_down
	walk_left
	walk_left
	walk_up
	walk_in_place_faster_up
	step_end

@ Same, from (7,3): two steps left first, then the same route.
LittlerootTown_ProfessorBirchsLab_Movement_BirchToDesk7:
	walk_left
	walk_left
	walk_down
	walk_left
	walk_left
	walk_up
	walk_in_place_faster_up
	step_end

Movement_BirchToGacha:
	walk_left
	walk_left
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

Movement_BirchToPlayer:
	walk_right
	walk_right
	walk_up
	walk_up
	walk_up
	walk_up
	walk_in_place_faster_down
	step_end
@ ---------------------------------------------------------------------------
@ Egg Drop hack: Littleroot main story quests.
@   Quest 1 - Birch's field notes (VAR_NOTES_QUEST, 0x4117):
@     0 not offered, 1 active (notes not found), 2 notes found
@     (ready to hand in), 3 done. Reward: 2 COMMON TOKENs.
@   Quest 2 - the aide's practice battle (VAR_AIDE_TEST_QUEST, 0x4118):
@     0 not offered, 1 active, 2 done. Reward: 1 COMMON TOKEN
@     plus a full party heal after the win.
@ Both open only after the lab intro (VAR_LITTLEROOT_INTRO_STATE
@ == 8). The var defines and quest-log rows are merged by the
@ coordinator (include/constants/vars.h, src/event_data.c,
@ src/quest_log.c) - see the handoff report for the exact entries.
@ ---------------------------------------------------------------------------

@ Reset the quest-marker timer on map entry. VAR_TEMP_3 is the
@ frame-table gate (it must stay 0 for the OnFrame script to run
@ every frame) and VAR_TEMP_4 is the frame counter. Both are
@ scratch - no other lab script uses them (grep: only
@ VAR_TEMP_TRANSFERRED_SPECIES appears in this file).
LittlerootTown_ProfessorBirchsLab_OnLoad::
	setvar VAR_TEMP_3, 0
	setvar VAR_TEMP_4, 0
	end

@ Quest markers - a "!" bubble over Birch when the notes quest is
@ available, a "?" when the notes are found and ready to hand in;
@ a "!" over the aide when the practice battle is available (or
@ still to be won). Same 120-frame pulse as Oldale (the bubble
@ lasts about 60 frames). Both bubbles can show on the same tick.
@ Gated on the intro being done, so it never fires during the
@ intro cutscene. OnFrame scripts only run when no other script
@ is active, so the marker can never interrupt a talk or a scene.
@ NOTE: this entry MUST stay last in the OnFrame table above -
@ MapHeaderCheckScriptTable runs the FIRST matching entry, and
@ VAR_TEMP_3 is 0 almost always, so it would shadow the intro
@ entries (GivePokedexEvent etc.) if it came first.
@ NOTE (5 Dec 2026): this marker used to pulse every 120 frames, but an
@ OnFrame entry that matches every frame eats ALL player input (the engine
@ checks TryRunOnFrameMapScript before Start/movement), soft-locking the
@ game on map entry. It is now one-shot per entry: it sets VAR_TEMP_3 to 1
@ on its first run so the entry stops matching. The bubble shows once when
@ the player walks in; the quest log is the persistent record.
LittlerootTown_ProfessorBirchsLab_EventScript_QuestMarker::
	setvar VAR_TEMP_3, 1
	goto_if_ne VAR_LITTLEROOT_INTRO_STATE, 8, LittlerootTown_ProfessorBirchsLab_EventScript_QuestMarkerEnd
	goto_if_eq VAR_NOTES_QUEST, 0, LittlerootTown_ProfessorBirchsLab_EventScript_QuestMarkerBirchExclaim
	goto_if_eq VAR_NOTES_QUEST, 2, LittlerootTown_ProfessorBirchsLab_EventScript_QuestMarkerBirchQuestion
	goto LittlerootTown_ProfessorBirchsLab_EventScript_QuestMarkerAideCheck
	end

LittlerootTown_ProfessorBirchsLab_EventScript_QuestMarkerBirchExclaim::
	@ Blue-screen fix: Birch stands at his desk (3,3), which is
	@ OUTSIDE the engine's object-spawn view on lab entry (the
	@ entry rect starts at the player's y, and Birch sits 2 tiles
	@ above it), so he simply isn't spawned yet when this OnFrame
	@ script runs on the first frame. addobject force-spawns him
	@ from his saved template (ignoring the view rect) and is a
	@ no-op if he is already there, so the bubble can never fire
	@ on a missing object again.
	addobject LOCALID_BIRCHS_LAB_BIRCH
	applymovement LOCALID_BIRCHS_LAB_BIRCH, Common_Movement_ExclamationMark
	goto LittlerootTown_ProfessorBirchsLab_EventScript_QuestMarkerAideCheck
	end

LittlerootTown_ProfessorBirchsLab_EventScript_QuestMarkerBirchQuestion::
	addobject LOCALID_BIRCHS_LAB_BIRCH
	applymovement LOCALID_BIRCHS_LAB_BIRCH, Common_Movement_QuestionMark
	goto LittlerootTown_ProfessorBirchsLab_EventScript_QuestMarkerAideCheck
	end

LittlerootTown_ProfessorBirchsLab_EventScript_QuestMarkerAideCheck::
	goto_if_eq VAR_AIDE_TEST_QUEST, 0, LittlerootTown_ProfessorBirchsLab_EventScript_QuestMarkerAideExclaim
	goto_if_eq VAR_AIDE_TEST_QUEST, 1, LittlerootTown_ProfessorBirchsLab_EventScript_QuestMarkerAideExclaim
	end

LittlerootTown_ProfessorBirchsLab_EventScript_QuestMarkerAideExclaim::
	applymovement LOCALID_BIRCHS_LAB_AIDE, Common_Movement_ExclamationMark
	end

LittlerootTown_ProfessorBirchsLab_EventScript_QuestMarkerEnd::
	end

@ Quest 1 - offer (var 0, intro done). A NO answer leaves the
@ var at 0, so the "!" marker stays and the offer can be taken
@ later by talking to Birch again.
LittlerootTown_ProfessorBirchsLab_EventScript_BirchNotesOffer::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_BirchNotesOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, LittlerootTown_ProfessorBirchsLab_EventScript_BirchNotesDeclined
	setvar VAR_NOTES_QUEST, 1
	clearflag FLAG_HIDE_ROUTE101_BIRCH_NOTES
	msgbox LittlerootTown_ProfessorBirchsLab_Text_BirchNotesAccepted, MSGBOX_DEFAULT
	release
	end

LittlerootTown_ProfessorBirchsLab_EventScript_BirchNotesDeclined::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_BirchNotesDeclined, MSGBOX_DEFAULT
	release
	end

@ Quest 1 - reminder while the notes are still out there (var 1).
LittlerootTown_ProfessorBirchsLab_EventScript_BirchNotesReminder::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_BirchNotesReminder, MSGBOX_DEFAULT
	release
	end

@ Quest 1 - hand-in CUTSCENE (var 2). Birch reads the notes,
@ goes quiet at the line about eggs going missing, then brushes
@ it off. Beats:
@   1. Birch takes the notes (he is already facing the player
@      from the talk's faceplayer).
@   2. He turns back to his desk to read (WalkInPlaceFasterUp -
@      his computer is north of him at (3,3)), a 1-second pause.
@   3. He reads the eggs line aloud.
@   4. Quiet beat: a 1-second pause, then the "...Huh." box.
@   5. Brush-off: he turns back to the player (FacePlayer) and
@      waves it away as bad counting, then thanks and pays.
@ All movement is in place at his computer (3,3) - no tile
@ changes, nothing for Porymap to confirm. The quest state only
@ advances to 3 after the reward, so talking to Birch again
@ replays the scene if anything ever interrupts it.
LittlerootTown_ProfessorBirchsLab_EventScript_BirchNotesHandIn::
	lockall
	msgbox LittlerootTown_ProfessorBirchsLab_Text_BirchNotesReturn, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_BIRCHS_LAB_BIRCH, Common_Movement_WalkInPlaceFasterUp
	waitmovement LOCALID_BIRCHS_LAB_BIRCH
	delay 60
	@ Staging: a "?" over Birch as the eggs line sinks in. No
	@ SE with it - the fork never pairs a sound with the
	@ question-mark bubble (the quest markers use it silent).
	applymovement LOCALID_BIRCHS_LAB_BIRCH, Common_Movement_QuestionMark
	waitmovement LOCALID_BIRCHS_LAB_BIRCH
	delay 20
	msgbox LittlerootTown_ProfessorBirchsLab_Text_BirchNotesRead, MSGBOX_DEFAULT
	closemessage
	delay 60
	msgbox LittlerootTown_ProfessorBirchsLab_Text_BirchNotesQuiet, MSGBOX_DEFAULT
	closemessage
	@ Staging: let the quiet beat land a moment longer before he
	@ turns back to the player and brushes it off.
	delay 30
	applymovement LOCALID_BIRCHS_LAB_BIRCH, Common_Movement_FacePlayer
	waitmovement LOCALID_BIRCHS_LAB_BIRCH
	msgbox LittlerootTown_ProfessorBirchsLab_Text_BirchNotesBrushOff, MSGBOX_DEFAULT
	closemessage
	msgbox LittlerootTown_ProfessorBirchsLab_Text_BirchNotesThanks, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_COMMON_TOKEN, 2
	goto_if_eq VAR_RESULT, FALSE, LittlerootTown_ProfessorBirchsLab_EventScript_BirchNotesBagFull
	setvar VAR_NOTES_QUEST, 3
	msgbox LittlerootTown_ProfessorBirchsLab_Text_BirchNotesDone, MSGBOX_DEFAULT
	releaseall
	end

LittlerootTown_ProfessorBirchsLab_EventScript_BirchNotesBagFull::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_OhYourBagsFull, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

@ Quest 2 - offer (var 0 with the intro done, or var 1 talking
@ again to retry). A NO answer leaves the var alone, so the "!"
@ marker stays and the test can be taken later.
LittlerootTown_ProfessorBirchsLab_EventScript_AideTestOffer::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_AideTestOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, LittlerootTown_ProfessorBirchsLab_EventScript_AideTestDeclined
	setvar VAR_AIDE_TEST_QUEST, 1
	goto LittlerootTown_ProfessorBirchsLab_EventScript_AideTestScene
	end

LittlerootTown_ProfessorBirchsLab_EventScript_AideTestDeclined::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_AideTestDeclined, MSGBOX_DEFAULT
	release
	end

@ Quest 2 - done line (var 2).
LittlerootTown_ProfessorBirchsLab_EventScript_AideTestDone::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_AideTestDone, MSGBOX_DEFAULT
	release
	end

@ Quest 2 - battle lead-in CUTSCENE, then the practice battle.
@ Beats:
@   1. The aide calls it on, right here in the lab.
@   2. Birch turns from his computer (WalkInPlaceFasterRight -
@      he faces up at (3,3) after the intro, and the aide and
@      player are east of him) to watch, a short pause, then a
@      line from him.
@   3. The aide squares up to the player (FacePlayer, then a
@      bracing step in place) and the battle starts.
@ All movement is in place - the aide wanders (range 1 around
@ (9,8)), so no fixed tile walk is safe, and none is needed.
@ The scene replays on a retry, since it is the lead-in to the
@ battle. On a loss the player whites out and VAR_AIDE_TEST_QUEST
@ stays 1, so talking to the aide again re-offers the test.
@ Only a win reaches the hint line and the reward (the lines
@ after trainerbattle_single never run on a loss).
LittlerootTown_ProfessorBirchsLab_EventScript_AideTestScene::
	lockall
	@ Staging: the aide calls it on - "!" and a beat before he
	@ speaks.
	playse SE_PIN
	applymovement LOCALID_BIRCHS_LAB_AIDE, Common_Movement_ExclamationMark
	waitmovement LOCALID_BIRCHS_LAB_AIDE
	delay 20
	msgbox LittlerootTown_ProfessorBirchsLab_Text_AideTestReady, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_BIRCHS_LAB_BIRCH, Common_Movement_WalkInPlaceFasterRight
	waitmovement LOCALID_BIRCHS_LAB_BIRCH
	@ Staging: Birch perks up at the challenge - "!" as he turns
	@ from his computer to watch.
	playse SE_PIN
	applymovement LOCALID_BIRCHS_LAB_BIRCH, Common_Movement_ExclamationMark
	waitmovement LOCALID_BIRCHS_LAB_BIRCH
	delay 30
	msgbox LittlerootTown_ProfessorBirchsLab_Text_AideTestBirchWatching, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_BIRCHS_LAB_AIDE, Common_Movement_FacePlayer
	waitmovement LOCALID_BIRCHS_LAB_AIDE
	applymovement LOCALID_BIRCHS_LAB_AIDE, Common_Movement_WalkInPlaceFasterUp
	waitmovement LOCALID_BIRCHS_LAB_AIDE
	trainerbattle_single TRAINER_LAB_AIDE, LittlerootTown_ProfessorBirchsLab_Text_AideTestIntro, LittlerootTown_ProfessorBirchsLab_Text_AideTestDefeated
	special HealPlayerParty
	applymovement LOCALID_BIRCHS_LAB_BIRCH, Common_Movement_WalkInPlaceFasterUp
	waitmovement LOCALID_BIRCHS_LAB_BIRCH
	msgbox LittlerootTown_ProfessorBirchsLab_Text_AideTestHint, MSGBOX_DEFAULT
	closemessage
	msgbox LittlerootTown_ProfessorBirchsLab_Text_AideTestReward, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_COMMON_TOKEN, 1
	goto_if_eq VAR_RESULT, FALSE, LittlerootTown_ProfessorBirchsLab_EventScript_AideTestBagFull
	setvar VAR_AIDE_TEST_QUEST, 2
	msgbox LittlerootTown_ProfessorBirchsLab_Text_AideTestWon, MSGBOX_DEFAULT
	releaseall
	end

LittlerootTown_ProfessorBirchsLab_EventScript_AideTestBagFull::
	msgbox LittlerootTown_ProfessorBirchsLab_Text_OhYourBagsFull, MSGBOX_DEFAULT
	closemessage
	releaseall
	end

@ ---------------------------------------------------------------------------
@ Egg Drop hack: the May break-in scene — the Eclipse reveal (Option C).
@ Triggered once, on lab entry after the Rustboro summons
@ (VAR_MAY_BREAKIN_STATE == 1, set by the summons trigger). The scene
@ sets the state to 2 and FLAG_MAY_BREAKIN_DONE at the end, so the
@ OnFrame entry stops matching and the POKéDEX handover unlocks.
@ Beats (locked 5 Dec 2026):
@   1. Arrival: the player walks in as May is just leaving with
@      the super rare egg. She is at the door (x,10), facing it.
@   2. Chase: she spots the player ("!"), bolts north up the
@      aisle to (x,5); the player gives chase to (x,7).
@   3. Truth: she stops and tells it, Birch standing in the
@      doorway behind them — he walks down from his desk (3,3)
@      to (5,11). Birch does NOT explain Eclipse.
@   4. Battle: scripted loss via the vanilla rival mechanism
@      (earlyRival + RIVAL_BATTLE_HEAL_AFTER) — no white-out,
@      party healed, scene carries on. If the player wins
@      anyway, one different line and she still keeps the egg.
@   5. Exit: she slips past the player and out the door with
@      the egg. Birch holds the door, then walks back to his
@      desk. Talking to him afterwards gives the POKéDEX.
@ Tile safety: every step is on confirmed open floor (0x3202)
@ from the lab layout — the aisle (x 6-7), row 4, column 5,
@ and (x,11)/(x,12). The Johto ball tiles (5-7,8) are open
@ floor with hidden balls, so they never block. May and Birch
@ are addobject'd first (spawn-rect rule: Birch at (3,3) sits
@ outside the entry view rect).
@ ---------------------------------------------------------------------------
LittlerootTown_ProfessorBirchsLab_EventScript_MayBreakIn::
	lockall
	addobject LOCALID_LAB_MAY
	addobject LOCALID_BIRCHS_LAB_BIRCH
	setobjectxy LOCALID_BIRCHS_LAB_BIRCH, 3, 3
	turnobject LOCALID_BIRCHS_LAB_BIRCH, DIR_SOUTH
	getplayerxy VAR_TEMP_1, VAR_TEMP_2
	goto_if_eq VAR_TEMP_1, 6, LittlerootTown_ProfessorBirchsLab_EventScript_MayBreakInCol6
	setobjectxy LOCALID_LAB_MAY, 7, 10
	turnobject LOCALID_LAB_MAY, DIR_SOUTH
	goto LittlerootTown_ProfessorBirchsLab_EventScript_MayBreakInStart
LittlerootTown_ProfessorBirchsLab_EventScript_MayBreakInCol6::
	setobjectxy LOCALID_LAB_MAY, 6, 10
	turnobject LOCALID_LAB_MAY, DIR_SOUTH
LittlerootTown_ProfessorBirchsLab_EventScript_MayBreakInStart::
	@ The player walks up into the lab and meets May at the door.
	applymovement LOCALID_PLAYER, LittlerootTown_ProfessorBirchsLab_Movement_MayBreakInPlayerStepUp
	waitmovement 0
	@ May spots the player ("!") and bolts north up the aisle.
	playse SE_PIN
	applymovement LOCALID_LAB_MAY, Common_Movement_ExclamationMark
	waitmovement 0
	delay 20
	applymovement LOCALID_LAB_MAY, LittlerootTown_ProfessorBirchsLab_Movement_MayBreakInMayRunNorth
	waitmovement 0
	@ The player gives chase.
	applymovement LOCALID_PLAYER, LittlerootTown_ProfessorBirchsLab_Movement_MayBreakInPlayerChase
	waitmovement 0
	applymovement LOCALID_LAB_MAY, Common_Movement_FacePlayer
	waitmovement 0
	@ The aide turns to watch.
	addobject LOCALID_BIRCHS_LAB_AIDE
	turnobject LOCALID_BIRCHS_LAB_AIDE, DIR_WEST
	@ Birch comes down from his desk to stand in the doorway
	@ behind them, at (5,11).
	applymovement LOCALID_BIRCHS_LAB_BIRCH, LittlerootTown_ProfessorBirchsLab_Movement_MayBreakInBirchToDoor
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_BIRCHS_LAB_BIRCH, Common_Movement_ExclamationMark
	waitmovement 0
	delay 20
	@ The truth.
	msgbox LittlerootTown_ProfessorBirchsLab_Text_MayBreakInStop, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox LittlerootTown_ProfessorBirchsLab_Text_MayBreakInEgg, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox LittlerootTown_ProfessorBirchsLab_Text_MayBreakInKey, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_BIRCHS_LAB_BIRCH, Common_Movement_FacePlayer
	waitmovement 0
	msgbox LittlerootTown_ProfessorBirchsLab_Text_MayBreakInBirchLetHerGo, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox LittlerootTown_ProfessorBirchsLab_Text_MayBreakInAskHim, MSGBOX_DEFAULT
	closemessage
	delay 20
	msgbox LittlerootTown_ProfessorBirchsLab_Text_MayBreakInChallenge, MSGBOX_DEFAULT
	closemessage
	@ The battle. Scripted loss via the rival mechanism — do NOT
	@ use trainerbattle_earlyrival (it passes OBJ_ID_NONE as the
	@ local id, which would hit the battle_setup.c:1398 assert)
	@ and do NOT use trainerbattle_object (it never sets
	@ earlyRival). This direct trainerbattle call passes May's
	@ local id (fixes 1398, like the Route 102 battles) plus
	@ earlyRival on and the heal-after flag. Arg order, from the
	@ trainerbattle macro in asm/macros/event.inc:
	@ localIdA, trainer, intro, lose, eventScript, localIdB,
	@ trainerB, introB, loseB, eventScriptB, victoryText,
	@ cannotBattle, isDouble, playMusicA, playMusicB, isRematch,
	@ continueScript, facePlayer, earlyRival, skipFlagCheck,
	@ rivalBattleFlags. continueScript MUST be TRUE so the scene
	@ carries on after the battle (EndTrainerBattle would
	@ releaseall and kill the scene). On a loss the engine sets
	@ gSpecialVar_Result TRUE and heals the party; on a win it
	@ sets it FALSE (battle_setup.c, the earlyRival branch).
	setvar VAR_LAST_TALKED, LOCALID_LAB_MAY
	trainerbattle LOCALID_LAB_MAY, TRAINER_MAY_BREAKIN, LittlerootTown_ProfessorBirchsLab_Text_MayBattleIntro, LittlerootTown_ProfessorBirchsLab_Text_MayBattleDefeated, NULL, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, LittlerootTown_ProfessorBirchsLab_Text_MayBattleVictory, NULL, FALSE, TRUE, FALSE, FALSE, TRUE, TRUE, TRUE, FALSE, RIVAL_BATTLE_HEAL_AFTER
	goto_if_eq VAR_RESULT, TRUE, LittlerootTown_ProfessorBirchsLab_EventScript_MayBreakInAfterBattle
	@ The player won anyway — she is impressed, admits she was
	@ holding back, and still leaves with the egg.
	msgbox LittlerootTown_ProfessorBirchsLab_Text_MayBreakInWinBranch, MSGBOX_DEFAULT
	closemessage
LittlerootTown_ProfessorBirchsLab_EventScript_MayBreakInAfterBattle::
	@ She leaves with the egg. Birch holds the door.
	msgbox LittlerootTown_ProfessorBirchsLab_Text_MayBreakInExit, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_LAB_MAY, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	@ She slips past the player into the other aisle column and
	@ out the door. The sidestep direction depends on which
	@ column the player is in.
	getplayerxy VAR_TEMP_1, VAR_TEMP_2
	goto_if_eq VAR_TEMP_1, 6, LittlerootTown_ProfessorBirchsLab_EventScript_MayBreakInSidestepRight
	applymovement LOCALID_LAB_MAY, LittlerootTown_ProfessorBirchsLab_Movement_MayBreakInMaySidestepLeft
	waitmovement 0
	goto LittlerootTown_ProfessorBirchsLab_EventScript_MayBreakInExitSouth
LittlerootTown_ProfessorBirchsLab_EventScript_MayBreakInSidestepRight::
	applymovement LOCALID_LAB_MAY, LittlerootTown_ProfessorBirchsLab_Movement_MayBreakInMaySidestepRight
	waitmovement 0
LittlerootTown_ProfessorBirchsLab_EventScript_MayBreakInExitSouth::
	applymovement LOCALID_LAB_MAY, LittlerootTown_ProfessorBirchsLab_Movement_MayBreakInMayExitSouth
	waitmovement 0
	playse SE_DOOR
	delay 20
	removeobject LOCALID_LAB_MAY
	setflag FLAG_HIDE_LAB_MAY
	@ Birch turns back to the player. He does not explain
	@ Eclipse — that stays hidden. Talking to him now gives
	@ the POKéDEX (BirchMayDexGate in the talk script).
	applymovement LOCALID_BIRCHS_LAB_BIRCH, Common_Movement_FacePlayer
	waitmovement 0
	msgbox LittlerootTown_ProfessorBirchsLab_Text_MayBreakInBirchAfter, MSGBOX_DEFAULT
	closemessage
	@ Birch walks back to his desk and the lab is back to normal.
	applymovement LOCALID_BIRCHS_LAB_BIRCH, LittlerootTown_ProfessorBirchsLab_Movement_MayBreakInBirchToDesk
	waitmovement 0
	copyobjectxytoperm LOCALID_BIRCHS_LAB_BIRCH
	setvar VAR_MAY_BREAKIN_STATE, 2
	setflag FLAG_MAY_BREAKIN_DONE
	@ Gate the quest marker for this map visit: without this the
	@ OnFrame marker fires its "!" over Birch the moment the scene
	@ ends (VAR_TEMP_3 is still 0 from map entry).
	setvar VAR_TEMP_3, 1
	releaseall
	end

@ May's talk script. She is hidden outside the scene (her hide
@ flag is only cleared by the scene itself), so this is a safety
@ net — if the player somehow talks to her, she just brushes
@ them off and the scene state is untouched.
LittlerootTown_ProfessorBirchsLab_EventScript_May::
	lock
	faceplayer
	msgbox LittlerootTown_ProfessorBirchsLab_Text_MayBreakInExit, MSGBOX_DEFAULT
	release
	end

LittlerootTown_ProfessorBirchsLab_Movement_MayBreakInPlayerStepUp:
	walk_up
	step_end

LittlerootTown_ProfessorBirchsLab_Movement_MayBreakInMayRunNorth:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

LittlerootTown_ProfessorBirchsLab_Movement_MayBreakInPlayerChase:
	walk_up
	walk_up
	walk_up
	walk_up
	step_end

LittlerootTown_ProfessorBirchsLab_Movement_MayBreakInBirchToDoor:
	walk_down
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

LittlerootTown_ProfessorBirchsLab_Movement_MayBreakInMaySidestepRight:
	walk_right
	step_end

LittlerootTown_ProfessorBirchsLab_Movement_MayBreakInMaySidestepLeft:
	walk_left
	step_end

LittlerootTown_ProfessorBirchsLab_Movement_MayBreakInMayExitSouth:
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	walk_down
	step_end

LittlerootTown_ProfessorBirchsLab_Movement_MayBreakInBirchToDesk:
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_up
	walk_left
	walk_left
	walk_up
	step_end

LittlerootTown_ProfessorBirchsLab_Text_BirchNotesOffer:
	.string "I lost my field notes out\n"
	.string "on Route 101.\p"
	.string "Could you fetch them for me?$"

LittlerootTown_ProfessorBirchsLab_Text_BirchNotesAccepted:
	.string "Wonderful! They're somewhere\n"
	.string "in the tall grass, I think.\p"
	.string "Thank you, {PLAYER}!$"

LittlerootTown_ProfessorBirchsLab_Text_BirchNotesDeclined:
	.string "No rush. They'll keep.\n"
	.string "Probably.$"

LittlerootTown_ProfessorBirchsLab_Text_BirchNotesReminder:
	.string "My notes are out on Route 101.\n"
	.string "Somewhere in the tall grass.$"

LittlerootTown_ProfessorBirchsLab_Text_BirchNotesReturn:
	.string "You found them!\n"
	.string "Let me have a look.$"

LittlerootTown_ProfessorBirchsLab_Text_BirchNotesRead:
	.string "Let's see... Route 101,\n"
	.string "morning.\p"
	.string "Fewer eggs this week.\n"
	.string "I counted twice.$"

LittlerootTown_ProfessorBirchsLab_Text_BirchNotesQuiet:
	.string "...Huh.\p"
	.string "That's odd. I could have\n"
	.string "sworn there were more.$"

LittlerootTown_ProfessorBirchsLab_Text_BirchNotesBrushOff:
	.string "Ah, well. Probably just\n"
	.string "my bad counting.$"

LittlerootTown_ProfessorBirchsLab_Text_BirchNotesThanks:
	.string "Thanks for fetching them.\n"
	.string "These are for you.$"

LittlerootTown_ProfessorBirchsLab_Text_BirchNotesDone:
	.string "Now, off you go.\n"
	.string "Route 101 won't study itself!$"

LittlerootTown_ProfessorBirchsLab_Text_AideTestOffer:
	.string "Before you run off, how about\n"
	.string "a practice battle?\p"
	.string "I want to see what that\n"
	.string "starter of yours can do!$"

LittlerootTown_ProfessorBirchsLab_Text_AideTestDeclined:
	.string "No rush. The offer stands\n"
	.string "whenever you're ready.$"

LittlerootTown_ProfessorBirchsLab_Text_AideTestReady:
	.string "Then let's do it here!\n"
	.string "No need to go outside.$"

LittlerootTown_ProfessorBirchsLab_Text_AideTestBirchWatching:
	.string "I'll be watching, {PLAYER}.\n"
	.string "Show me what you've got.$"

LittlerootTown_ProfessorBirchsLab_Text_AideTestIntro:
	.string "Here I come!\n"
	.string "No holding back!$"

LittlerootTown_ProfessorBirchsLab_Text_AideTestDefeated:
	.string "Ha! That was a\n"
	.string "proper test!$"

LittlerootTown_ProfessorBirchsLab_Text_AideTestHint:
	.string "You and that starter...\n"
	.string "you'll go far.\p"
	.string "The PROF's been getting letters\n"
	.string "about eggs lately.\p"
	.string "He reads them twice, then\n"
	.string "says nothing at all.$"

LittlerootTown_ProfessorBirchsLab_Text_AideTestReward:
	.string "Here. For the practice.$"

LittlerootTown_ProfessorBirchsLab_Text_AideTestWon:
	.string "Come back any time.\n"
	.string "I'll always take a battle!$"

LittlerootTown_ProfessorBirchsLab_Text_AideTestDone:
	.string "That starter of yours...\n"
	.string "proper strong already.$"
