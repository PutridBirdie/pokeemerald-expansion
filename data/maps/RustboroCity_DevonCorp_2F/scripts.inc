RustboroCity_DevonCorp_2F_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, RustboroCity_DevonCorp_2F_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, RustboroCity_DevonCorp_2F_OnFrame
	map_script MAP_SCRIPT_ON_LOAD, RustboroCity_DevonCorp_2F_OnLoad
	.byte 0

RustboroCity_DevonCorp_2F_OnTransition:
	call_if_eq VAR_FOSSIL_RESURRECTION_STATE, 1, RustboroCity_DevonCorp_2F_EventScript_SetFossilReady
	end

@ Reset the quest-marker timer on map entry. VAR_TEMP_3 is the
@ frame-table gate (it must stay 0 for the OnFrame script to run
@ every frame) and VAR_TEMP_4 is the frame counter. Both are
@ scratch — no other 2F script uses them.
RustboroCity_DevonCorp_2F_OnLoad::
	setvar VAR_TEMP_3, 0
	setvar VAR_TEMP_4, 0
	end

RustboroCity_DevonCorp_2F_OnFrame:
	map_script_2 VAR_TEMP_3, 0, RustboroCity_DevonCorp_2F_EventScript_QuestMarker
	.2byte 0

RustboroCity_DevonCorp_2F_EventScript_SetFossilReady::
	setvar VAR_FOSSIL_RESURRECTION_STATE, 2
	return

RustboroCity_DevonCorp_2F_EventScript_TalkToPokemonScientist::
	lock
	faceplayer
	call_if_eq VAR_FOSSIL_RESURRECTION_STATE, 1, RustboroCity_DevonCorp_2F_EventScript_SetFossilReady
	goto_if_set FLAG_BADGE01_GET, RustboroCity_DevonCorp_2F_EventScript_TalkToPokemonScientistBadge
	msgbox RustboroCity_DevonCorp_2F_Text_DeviceForTalkingToPokemon, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_2F_EventScript_TalkToPokemonScientistBadge::
	msgbox RustboroCity_DevonCorp_2F_Text_TalkToPokemonBadge, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_2F_EventScript_BallScientist::
	lock
	faceplayer
	call_if_eq VAR_FOSSIL_RESURRECTION_STATE, 1, RustboroCity_DevonCorp_2F_EventScript_SetFossilReady
	goto_if_set FLAG_MET_DEVON_EMPLOYEE, RustboroCity_DevonCorp_2F_EventScript_DevelopedBalls
	msgbox RustboroCity_DevonCorp_2F_Text_DevelopingNewBalls, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_2F_EventScript_DevelopedBalls::
	msgbox RustboroCity_DevonCorp_2F_Text_WeFinallyMadeNewBalls, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_2F_EventScript_PokenavScientist::
	lock
	faceplayer
	call_if_eq VAR_FOSSIL_RESURRECTION_STATE, 1, RustboroCity_DevonCorp_2F_EventScript_SetFossilReady
	goto_if_set FLAG_RECEIVED_POKENAV, RustboroCity_DevonCorp_2F_EventScript_HasPokenav
	msgbox RustboroCity_DevonCorp_2F_Text_IMadePokenav, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_2F_EventScript_HasPokenav::
	msgbox RustboroCity_DevonCorp_2F_Text_WowThatsAPokenav, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_2F_EventScript_PokemonDreamsScientist::
	lock
	faceplayer
	call_if_eq VAR_FOSSIL_RESURRECTION_STATE, 1, RustboroCity_DevonCorp_2F_EventScript_SetFossilReady
	goto_if_set FLAG_MAY_BREAKIN_DONE, RustboroCity_DevonCorp_2F_EventScript_DreamsScientistBreakIn
	msgbox RustboroCity_DevonCorp_2F_Text_DeviceToVisualizePokemonDreams, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_2F_EventScript_DreamsScientistBreakIn::
	msgbox RustboroCity_DevonCorp_2F_Text_DreamsScientistBreakIn, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_2F_EventScript_FossilScientist::
	lock
	faceplayer
	goto_if_eq VAR_FOSSIL_RESURRECTION_STATE, 2, RustboroCity_DevonCorp_2F_EventScript_FossilMonReady
	goto_if_eq VAR_FOSSIL_RESURRECTION_STATE, 1, RustboroCity_DevonCorp_2F_EventScript_StillRegenerating
	msgbox RustboroCity_DevonCorp_2F_Text_DevelopDeviceToResurrectFossils, MSGBOX_DEFAULT
	checkitem ITEM_ROOT_FOSSIL
	goto_if_eq VAR_RESULT, TRUE, RustboroCity_DevonCorp_2F_EventScript_NoticeRootFossil
	checkitem ITEM_CLAW_FOSSIL
	goto_if_eq VAR_RESULT, TRUE, RustboroCity_DevonCorp_2F_EventScript_NoticeClawFossil
	release
	end

@ This whole section has needless duplication and could be condensed considerably
RustboroCity_DevonCorp_2F_EventScript_NoticeRootFossil::
	closemessage
	playse SE_PIN
	applymovement LOCALID_FOSSIL_SCIENTIST, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_FOSSIL_SCIENTIST, Common_Movement_Delay48
	waitmovement 0
	msgbox RustboroCity_DevonCorp_2F_Text_WantToBringFossilBackToLife, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, RustboroCity_DevonCorp_2F_EventScript_DeclineGiveFossil
	checkitem ITEM_CLAW_FOSSIL
	goto_if_eq VAR_RESULT, TRUE, RustboroCity_DevonCorp_2F_EventScript_ChooseFossil
	goto RustboroCity_DevonCorp_2F_EventScript_GiveRootFossil
	end

RustboroCity_DevonCorp_2F_EventScript_GiveRootFossil::
	bufferitemname STR_VAR_1, ITEM_ROOT_FOSSIL
	msgbox RustboroCity_DevonCorp_2F_Text_HandedFossilToResearcher, MSGBOX_DEFAULT
	removeitem ITEM_ROOT_FOSSIL
	setvar VAR_FOSSIL_RESURRECTION_STATE, 1
	setvar VAR_WHICH_FOSSIL_REVIVED, 1
	release
	end

RustboroCity_DevonCorp_2F_EventScript_NoticeClawFossil::
	closemessage
	playse SE_PIN
	applymovement LOCALID_FOSSIL_SCIENTIST, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_FOSSIL_SCIENTIST, Common_Movement_Delay48
	waitmovement 0
	msgbox RustboroCity_DevonCorp_2F_Text_WantToBringFossilBackToLife, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, RustboroCity_DevonCorp_2F_EventScript_DeclineGiveFossil
	checkitem ITEM_ROOT_FOSSIL
	goto_if_eq VAR_RESULT, TRUE, RustboroCity_DevonCorp_2F_EventScript_ChooseFossil
	goto RustboroCity_DevonCorp_2F_EventScript_GiveClawFossil
	end

RustboroCity_DevonCorp_2F_EventScript_GiveClawFossil::
	bufferitemname STR_VAR_1, ITEM_CLAW_FOSSIL
	msgbox RustboroCity_DevonCorp_2F_Text_HandedFossilToResearcher, MSGBOX_DEFAULT
	removeitem ITEM_CLAW_FOSSIL
	setvar VAR_FOSSIL_RESURRECTION_STATE, 1
	setvar VAR_WHICH_FOSSIL_REVIVED, 2
	release
	end

RustboroCity_DevonCorp_2F_EventScript_DeclineGiveFossil::
	msgbox RustboroCity_DevonCorp_2F_Text_OhIsThatSo, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_2F_EventScript_StillRegenerating::
	msgbox RustboroCity_DevonCorp_2F_Text_FossilRegeneratorTakesTime, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_2F_EventScript_FossilMonReady::
	goto_if_eq VAR_WHICH_FOSSIL_REVIVED, 1, RustboroCity_DevonCorp_2F_EventScript_LileepReady
	goto_if_eq VAR_WHICH_FOSSIL_REVIVED, 2, RustboroCity_DevonCorp_2F_EventScript_AnorithReady
	end

RustboroCity_DevonCorp_2F_EventScript_LileepReady::
	bufferspeciesname STR_VAR_2, SPECIES_LILEEP
	msgbox RustboroCity_DevonCorp_2F_Text_FossilizedMonBroughtBackToLife, MSGBOX_DEFAULT
	goto RustboroCity_DevonCorp_2F_EventScript_ReceiveLileep
	end

RustboroCity_DevonCorp_2F_EventScript_AnorithReady::
	bufferspeciesname STR_VAR_2, SPECIES_ANORITH
	msgbox RustboroCity_DevonCorp_2F_Text_FossilizedMonBroughtBackToLife, MSGBOX_DEFAULT
	goto RustboroCity_DevonCorp_2F_EventScript_ReceiveAnorith
	end

RustboroCity_DevonCorp_2F_EventScript_ReceiveLileep::
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_LILEEP
	givemon SPECIES_LILEEP, 20
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PARTY, RustboroCity_DevonCorp_2F_EventScript_ReceiveLileepParty
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PC, RustboroCity_DevonCorp_2F_EventScript_ReceiveLileepPC
	goto Common_EventScript_NoMoreRoomForPokemon
	end

RustboroCity_DevonCorp_2F_EventScript_ReceiveLileepParty::
	call RustboroCity_DevonCorp_2F_EventScript_ReceivedLileepFanfare
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, RustboroCity_DevonCorp_2F_EventScript_FinishReceivingLileep
	call Common_EventScript_GetGiftMonPartySlot
	call Common_EventScript_NameReceivedPartyMon
	goto RustboroCity_DevonCorp_2F_EventScript_FinishReceivingLileep
	end

RustboroCity_DevonCorp_2F_EventScript_ReceiveLileepPC::
	call RustboroCity_DevonCorp_2F_EventScript_ReceivedLileepFanfare
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, RustboroCity_DevonCorp_2F_EventScript_TransferLileepToPC
	call Common_EventScript_NameReceivedBoxMon
	goto RustboroCity_DevonCorp_2F_EventScript_TransferLileepToPC
	end

RustboroCity_DevonCorp_2F_EventScript_TransferLileepToPC::
	call Common_EventScript_TransferredToPC
	goto RustboroCity_DevonCorp_2F_EventScript_FinishReceivingLileep
	end

RustboroCity_DevonCorp_2F_EventScript_ReceivedLileepFanfare::
	bufferspeciesname STR_VAR_2, SPECIES_LILEEP
	playfanfare MUS_OBTAIN_ITEM
	message RustboroCity_DevonCorp_2F_Text_ReceivedMonFromResearcher
	waitmessage
	waitfanfare
	bufferspeciesname STR_VAR_1, SPECIES_LILEEP
	return

RustboroCity_DevonCorp_2F_EventScript_FinishReceivingLileep::
	setvar VAR_FOSSIL_RESURRECTION_STATE, 0
	setflag FLAG_RECEIVED_REVIVED_FOSSIL_MON
	release
	end

RustboroCity_DevonCorp_2F_EventScript_ReceiveAnorith::
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_ANORITH
	givemon SPECIES_ANORITH, 20
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PARTY, RustboroCity_DevonCorp_2F_EventScript_ReceiveAnorithParty
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PC, RustboroCity_DevonCorp_2F_EventScript_ReceiveAnorithPC
	goto Common_EventScript_NoMoreRoomForPokemon
	end

RustboroCity_DevonCorp_2F_EventScript_ReceiveAnorithParty::
	call RustboroCity_DevonCorp_2F_EventScript_ReceivedAnorithFanfare
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, RustboroCity_DevonCorp_2F_EventScript_FinishReceivingAnorith
	call Common_EventScript_GetGiftMonPartySlot
	call Common_EventScript_NameReceivedPartyMon
	goto RustboroCity_DevonCorp_2F_EventScript_FinishReceivingAnorith
	end

RustboroCity_DevonCorp_2F_EventScript_ReceiveAnorithPC::
	call RustboroCity_DevonCorp_2F_EventScript_ReceivedAnorithFanfare
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, RustboroCity_DevonCorp_2F_EventScript_TransferAnorithToPC
	call Common_EventScript_NameReceivedBoxMon
	goto RustboroCity_DevonCorp_2F_EventScript_TransferAnorithToPC
	end

RustboroCity_DevonCorp_2F_EventScript_TransferAnorithToPC::
	call Common_EventScript_TransferredToPC
	goto RustboroCity_DevonCorp_2F_EventScript_FinishReceivingAnorith
	end

RustboroCity_DevonCorp_2F_EventScript_ReceivedAnorithFanfare::
	bufferspeciesname STR_VAR_2, SPECIES_ANORITH
	playfanfare MUS_OBTAIN_ITEM
	message RustboroCity_DevonCorp_2F_Text_ReceivedMonFromResearcher
	waitmessage
	waitfanfare
	bufferspeciesname STR_VAR_1, SPECIES_ANORITH
	return

RustboroCity_DevonCorp_2F_EventScript_FinishReceivingAnorith::
	setvar VAR_FOSSIL_RESURRECTION_STATE, 0
	setflag FLAG_RECEIVED_REVIVED_FOSSIL_MON
	release
	end

RustboroCity_DevonCorp_2F_EventScript_ChooseFossil::
	message RustboroCity_DevonCorp_2F_Text_TwoFossilsPickOne
	waitmessage
	multichoice 17, 6, MULTI_FOSSIL, FALSE
	switch VAR_RESULT
	case 0, RustboroCity_DevonCorp_2F_EventScript_ChooseClawFossil
	case 1, RustboroCity_DevonCorp_2F_EventScript_ChooseRootFossil
	case 2, RustboroCity_DevonCorp_2F_EventScript_CancelFossilSelect
	case MULTI_B_PRESSED, RustboroCity_DevonCorp_2F_EventScript_CancelFossilSelect
	end

RustboroCity_DevonCorp_2F_EventScript_ChooseClawFossil::
	goto RustboroCity_DevonCorp_2F_EventScript_GiveClawFossil
	end

RustboroCity_DevonCorp_2F_EventScript_ChooseRootFossil::
	goto RustboroCity_DevonCorp_2F_EventScript_GiveRootFossil
	end

RustboroCity_DevonCorp_2F_EventScript_CancelFossilSelect::
	release
	end

RustboroCity_DevonCorp_2F_EventScript_MatchCallScientist::
	lock
	faceplayer
	call_if_eq VAR_FOSSIL_RESURRECTION_STATE, 1, RustboroCity_DevonCorp_2F_EventScript_SetFossilReady
	goto_if_ge VAR_RUSTBORO_CITY_STATE, 6, RustboroCity_DevonCorp_2F_EventScript_WorkOnNext
	msgbox RustboroCity_DevonCorp_2F_Text_DevelopNewPokenavFeature, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_2F_EventScript_WorkOnNext::
	msgbox RustboroCity_DevonCorp_2F_Text_WhatToWorkOnNext, MSGBOX_DEFAULT
	release
	end

@ Quest marker — one OnFrame script for the night-shift guard, on
@ the same 120-frame pulse as the Oldale quests (VAR_TEMP_3 is the
@ frame-table gate, VAR_TEMP_4 the frame counter). The engine's
@ icon bubble only lasts about 1 second (its animation is 60
@ frames), so this re-shows it every 120 frames while the quest
@ state warrants it: the bubble pulses above the guard. It
@ re-checks the state every tick, so taking or handing in the
@ quest updates the marker without a map reload. Uses the existing
@ Common_Movement_ExclamationMark / QuestionMark movements.
@ "!" when the quest is unoffered (var 0) AND the player has the
@ Roxanne badge (FLAG_BADGE01_GET) — never before the badge.
@ "?" when the egg crate has been found (var 2, ready to report).
@ Nothing otherwise (1 in progress, 3 done, or pre-badge var 0).
@ NOTE (5 Dec 2026): this marker used to pulse every 120 frames, but an
@ OnFrame entry that matches every frame eats ALL player input (the engine
@ checks TryRunOnFrameMapScript before Start/movement), soft-locking the
@ game on map entry. It is now one-shot per entry: it sets VAR_TEMP_3 to 1
@ on its first run so the entry stops matching. The bubble shows once when
@ the player walks in; the quest log is the persistent record.
RustboroCity_DevonCorp_2F_EventScript_QuestMarker::
	setvar VAR_TEMP_3, 1
	@ Blue-screen fix (same as the lab Birch crash): the guard
	@ can sit outside the engine's object-spawn view on entry,
	@ so force-spawn him before any bubble. addobject is a
	@ no-op if he is already there.
	addobject LOCALID_RUSTBORO_NIGHT_SHIFT_GUARD
	goto_if_eq VAR_RUSTBORO_NIGHT_SHIFT_QUEST, 2, RustboroCity_DevonCorp_2F_EventScript_QuestMarkerQuestion
	goto_if_eq VAR_RUSTBORO_NIGHT_SHIFT_QUEST, 0, RustboroCity_DevonCorp_2F_EventScript_QuestMarkerCheckBadge
	goto RustboroCity_DevonCorp_2F_EventScript_QuestMarkerEnd

RustboroCity_DevonCorp_2F_EventScript_QuestMarkerCheckBadge::
	goto_if_unset FLAG_BADGE01_GET, RustboroCity_DevonCorp_2F_EventScript_QuestMarkerEnd
	applymovement LOCALID_RUSTBORO_NIGHT_SHIFT_GUARD, Common_Movement_ExclamationMark
	goto RustboroCity_DevonCorp_2F_EventScript_QuestMarkerEnd

RustboroCity_DevonCorp_2F_EventScript_QuestMarkerQuestion::
	applymovement LOCALID_RUSTBORO_NIGHT_SHIFT_GUARD, Common_Movement_QuestionMark
	goto RustboroCity_DevonCorp_2F_EventScript_QuestMarkerEnd

RustboroCity_DevonCorp_2F_EventScript_QuestMarkerEnd::
	end

@ THE NIGHT SHIFT — Rustboro quest 3 (gym-locked behind the
@ Roxanne badge, FLAG_BADGE01_GET). A DEVON warehouse guard on
@ this floor asks the player to check the crates after dark.
@ The "after dark" framing is dialogue only — there is no RTC
@ time gate. Tracked by VAR_RUSTBORO_NIGHT_SHIFT_QUEST (0x411D,
@ define requested from the coordinator): 0 = not offered,
@ 1 = active (crates not yet checked), 2 = egg crate found
@ (ready to report), 3 = done. One-time quest, no battles.
@ Giver: the guard at (15,2), just south-east of the 1F warp
@ at (14,1), facing the entrance path. Reward: 1 UNCOMMON TOKEN
@ + 2 COMMON TOKENS. No villain naming anywhere — the eggs are
@ just "bound for a buyer" and nobody explains anything.
RustboroCity_DevonCorp_2F_EventScript_NightShiftGuard::
	lock
	faceplayer
	goto_if_eq VAR_RUSTBORO_NIGHT_SHIFT_QUEST, 3, RustboroCity_DevonCorp_2F_EventScript_NightShiftDone
	goto_if_eq VAR_RUSTBORO_NIGHT_SHIFT_QUEST, 2, RustboroCity_DevonCorp_2F_EventScript_NightShiftHandIn
	goto_if_eq VAR_RUSTBORO_NIGHT_SHIFT_QUEST, 1, RustboroCity_DevonCorp_2F_EventScript_NightShiftReminder
	goto_if_unset FLAG_BADGE01_GET, RustboroCity_DevonCorp_2F_EventScript_NightShiftNotYet
	msgbox RustboroCity_DevonCorp_2F_Text_NightShiftOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, RustboroCity_DevonCorp_2F_EventScript_NightShiftDecline
	setvar VAR_RUSTBORO_NIGHT_SHIFT_QUEST, 1
	msgbox RustboroCity_DevonCorp_2F_Text_NightShiftAccepted, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_2F_EventScript_NightShiftNotYet::
	msgbox RustboroCity_DevonCorp_2F_Text_NightShiftNotYet, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_2F_EventScript_NightShiftDecline::
	msgbox RustboroCity_DevonCorp_2F_Text_NightShiftDecline, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_2F_EventScript_NightShiftReminder::
	msgbox RustboroCity_DevonCorp_2F_Text_NightShiftReminder, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_2F_EventScript_NightShiftHandIn::
	msgbox RustboroCity_DevonCorp_2F_Text_NightShiftHandIn, MSGBOX_DEFAULT
	@ Bag space for BOTH rewards is checked before anything is
	@ given, so a full bag keeps the quest ready (var stays 2).
	checkitemspace ITEM_UNCOMMON_TOKEN
	goto_if_eq VAR_RESULT, FALSE, RustboroCity_DevonCorp_2F_EventScript_NightShiftNoRoom
	checkitemspace ITEM_COMMON_TOKEN, 2
	goto_if_eq VAR_RESULT, FALSE, RustboroCity_DevonCorp_2F_EventScript_NightShiftNoRoom
	msgbox RustboroCity_DevonCorp_2F_Text_NightShiftQuiet, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_UNCOMMON_TOKEN
	giveitem ITEM_COMMON_TOKEN, 2
	setvar VAR_RUSTBORO_NIGHT_SHIFT_QUEST, 3
	release
	end

RustboroCity_DevonCorp_2F_EventScript_NightShiftNoRoom::
	msgbox RustboroCity_DevonCorp_2F_Text_NightShiftNoRoom, MSGBOX_DEFAULT
	release
	end

RustboroCity_DevonCorp_2F_EventScript_NightShiftDone::
	msgbox RustboroCity_DevonCorp_2F_Text_NightShiftDone, MSGBOX_DEFAULT
	release
	end

@ The crates — four sign-type bg events on solid desk tiles,
@ spread across the floor. The desks are the only solid tiles
@ this floor has (there are no crate metatiles in the Facility
@ tileset and map.bin is out of scope for this quest), so the
@ "crates" are the stacked storage along the desk rows.
@ Plain crates show one short ordinary line at any stage.
@ The egg crate (2,4) is the only crate with a single approach
@ tile — (2,3) facing south, since (2,5), (1,4) and (3,4) are
@ all solid — so the opening cutscene's player step is
@ unambiguous. Before accepting (var 0) it shows only the plain
@ sealed line, with no egg reveal. At var 2/3 it shows the
@ already-found line.
RustboroCity_DevonCorp_2F_EventScript_CrateSpareParts::
	msgbox RustboroCity_DevonCorp_2F_Text_CrateSpareParts, MSGBOX_SIGN
	end

RustboroCity_DevonCorp_2F_EventScript_CratePaperwork::
	msgbox RustboroCity_DevonCorp_2F_Text_CratePaperwork, MSGBOX_SIGN
	end

RustboroCity_DevonCorp_2F_EventScript_CrateEmpty::
	msgbox RustboroCity_DevonCorp_2F_Text_CrateEmpty, MSGBOX_SIGN
	end

@ Immersion: shipping manifest on a desk tile at (6,4),
@ read from (6,3). One entry is torn away - a quiet plant
@ that something on this floor is being hidden, without
@ naming the eggs or the buyer. The night-shift quest still
@ does the actual revealing.
RustboroCity_DevonCorp_2F_EventScript_ShippingManifest::
	msgbox RustboroCity_DevonCorp_2F_Text_ShippingManifest, MSGBOX_SIGN
	end

RustboroCity_DevonCorp_2F_EventScript_EggCrateExamine::
	goto_if_eq VAR_RUSTBORO_NIGHT_SHIFT_QUEST, 1, RustboroCity_DevonCorp_2F_EventScript_EggCrateScene
	goto_if_eq VAR_RUSTBORO_NIGHT_SHIFT_QUEST, 2, RustboroCity_DevonCorp_2F_EventScript_EggCrateFound
	goto_if_eq VAR_RUSTBORO_NIGHT_SHIFT_QUEST, 3, RustboroCity_DevonCorp_2F_EventScript_EggCrateFound
	msgbox RustboroCity_DevonCorp_2F_Text_EggCrateSealed, MSGBOX_SIGN
	end

RustboroCity_DevonCorp_2F_EventScript_EggCrateFound::
	msgbox RustboroCity_DevonCorp_2F_Text_EggCrateFound, MSGBOX_SIGN
	end

@ CUTSCENE — "The night shift": opening the egg crate.
@ Trigger: examining the egg-crate bg event at (2,4) while the
@ quest is at stage 1 (accepted, crates not yet checked). Plays
@ once. Beats: (1) the player lifts the lid; (2) a slow beat
@ (delay 60) and the lid creaks (SE_DOOR); (3) the player steps
@ closer — a step in place facing south toward the crate, since
@ the crate tile itself is solid and there is no walkable tile
@ to step onto (player stands at (2,3), the only approach);
@ (4) the eggs are revealed — a whole crate, every one labelled
@ "bound for a buyer"; (5) the state is set to 2 right here, so
@ the quest can never strand on the scene finishing; (6) the
@ guard at (15,2) notices — SE_PIN, "!" bubble, turns to face
@ the player — and says nothing more than "say nothing yet";
@ (7) he turns back to face the entrance path. lockall /
@ releaseall throughout, so the player is never left stuck.
RustboroCity_DevonCorp_2F_EventScript_EggCrateScene::
	lockall
	msgbox RustboroCity_DevonCorp_2F_Text_EggCrateOpen1, MSGBOX_DEFAULT
	closemessage
	delay 60
	playse SE_DOOR
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox RustboroCity_DevonCorp_2F_Text_EggCrateOpen2, MSGBOX_DEFAULT
	setvar VAR_RUSTBORO_NIGHT_SHIFT_QUEST, 2
	closemessage
	playse SE_PIN
	applymovement LOCALID_RUSTBORO_NIGHT_SHIFT_GUARD, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_RUSTBORO_NIGHT_SHIFT_GUARD, Common_Movement_FacePlayer
	waitmovement 0
	msgbox RustboroCity_DevonCorp_2F_Text_GuardSceneReact, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_RUSTBORO_NIGHT_SHIFT_GUARD, Common_Movement_FaceOriginalDirection
	waitmovement 0
	releaseall
	end

RustboroCity_DevonCorp_2F_Text_DeviceForTalkingToPokemon:
	.string "We're developing a device for talking\n"
	.string "with POKéMON.\p"
	.string "But we haven't had much success…$"

RustboroCity_DevonCorp_2F_Text_DevelopingNewBalls:
	.string "I'm developing a warmer\n"
	.string "for POKéMON EGGS…\p"
	.string "But I haven't made much headway…$"

RustboroCity_DevonCorp_2F_Text_WeFinallyMadeNewBalls:
	.string "We finally cracked it!\n"
	.string "A warmer for EGGS!\p"
	.string "It keeps an EGG warm and safe\n"
	.string "while it hatches.\p"
	.string "All thanks to DEVON research.$"

RustboroCity_DevonCorp_2F_Text_IMadePokenav:
	.string "I made the POKéNAV!\p"
	.string "As an engineer, I feel blessed to have\n"
	.string "made something so great!$"

RustboroCity_DevonCorp_2F_Text_WowThatsAPokenav:
	.string "Oh, wow!\n"
	.string "That's a POKéNAV!\p"
	.string "It came about as a result of our\n"
	.string "PRESIDENT's desire to learn about\l"
	.string "the feelings of POKéMON.\p"
	.string "Would you like me to describe its\n"
	.string "features in detail?\p"
	.string "No, no. I think you'll find out just by\n"
	.string "trying the POKéNAV out.$"

RustboroCity_DevonCorp_2F_Text_DeviceToVisualizePokemonDreams:
	.string "I'm trying to develop a device that\n"
	.string "visually reproduces the dreams of\l"
	.string "POKéMON…\p"
	.string "But it's not going well.$"

RustboroCity_DevonCorp_2F_Text_DevelopDeviceToResurrectFossils:
	.string "I've been trying to develop a device\n"
	.string "that resurrects POKéMON from fossils…\p"
	.string "And, it's working!$"

RustboroCity_DevonCorp_2F_Text_WantToBringFossilBackToLife:
	.string "Wait! That thing you have there…\n"
	.string "Is that a POKéMON fossil?\p"
	.string "Would you like to bring that POKéMON\n"
	.string "back to life?\p"
	.string "I can with my newly developed\n"
	.string "FOSSIL REGENERATOR.$"

RustboroCity_DevonCorp_2F_Text_OhIsThatSo:
	.string "Oh, is that so?\p"
	.string "DEVON's technological expertise\n"
	.string "is outstanding, I tell you.$"

RustboroCity_DevonCorp_2F_Text_TwoFossilsPickOne:
	.string "Oh, now that's a surprise!\n"
	.string "You have not one, but two, fossils?\p"
	.string "Unfortunately, my machine can only\n"
	.string "regenerate one POKéMON at a time.\p"
	.string "Would you like to pick one of your\n"
	.string "fossils for regeneration?$"

RustboroCity_DevonCorp_2F_Text_HandedFossilToResearcher:
	.string "Excellent!\n"
	.string "Let's do this right away.\p"
	.string "{PLAYER} handed the {STR_VAR_1} to\n"
	.string "the DEVON RESEARCHER.$"

RustboroCity_DevonCorp_2F_Text_FossilRegeneratorTakesTime:
	.string "The FOSSIL REGENERATOR, which I made,\n"
	.string "is incredible.\p"
	.string "But it has one drawback--it takes\n"
	.string "a long time to work.\p"
	.string "So, uh… How about you go for a stroll\n"
	.string "and look around for a while?$"

RustboroCity_DevonCorp_2F_Text_FossilizedMonBroughtBackToLife:
	.string "Thanks for waiting!\p"
	.string "Your fossilized POKéMON has been\n"
	.string "brought back to life!\p"
	.string "The fossil was an ancient POKéMON.\n"
	.string "{STR_VAR_2}, it was!$"

RustboroCity_DevonCorp_2F_Text_ReceivedMonFromResearcher:
	.string "{PLAYER} received {STR_VAR_2} from\n"
	.string "the DEVON RESEARCHER.$"

@ Unused
RustboroCity_DevonCorp_2F_Text_TooManyPokemon:
	.string "Uh-oh, you've got too many POKéMON.\n"
	.string "You have no room for this one.$"

RustboroCity_DevonCorp_2F_Text_DevelopNewPokenavFeature:
	.string "I'm trying to develop a new feature\n"
	.string "for the POKéNAV…\p"
	.string "But it's not going well.$"

RustboroCity_DevonCorp_2F_Text_WhatToWorkOnNext:
	.string "Well, now what shall I work on\n"
	.string "developing next?\p"
	.string "Our company allows us to make our\n"
	.string "inspirations into reality.\p"
	.string "One couldn't ask for a better\n"
	.string "environment as an engineer.$"

RustboroCity_DevonCorp_2F_Text_NightShiftNotYet:
	.string "Sorry. Night shift's\n"
	.string "no place for visitors.\p"
	.string "Come back when you've\n"
	.string "got the STONE BADGE.$"

RustboroCity_DevonCorp_2F_Text_NightShiftOffer:
	.string "You're the TRAINER\n"
	.string "with the BADGE, right?\p"
	.string "Good. I need a hand\n"
	.string "on the night shift.\p"
	.string "Walk the floor and check\n"
	.string "the crates for me.\p"
	.string "Will you do it?$"

RustboroCity_DevonCorp_2F_Text_NightShiftAccepted:
	.string "Thanks. Check every\n"
	.string "crate on this floor.\p"
	.string "Shout if anything\n"
	.string "looks wrong.$"

RustboroCity_DevonCorp_2F_Text_NightShiftDecline:
	.string "No harm done.\n"
	.string "Ask me again any time.$"

RustboroCity_DevonCorp_2F_Text_NightShiftReminder:
	.string "Crates, all of them.\n"
	.string "Every last one.$"

RustboroCity_DevonCorp_2F_Text_NightShiftHandIn:
	.string "Well? Find anything?$"

RustboroCity_DevonCorp_2F_Text_NightShiftQuiet:
	.string "Eggs... A whole crate\n"
	.string "of them.\p"
	.string "Bound for a buyer.\n"
	.string "That's all it says.\p"
	.string "Here. For checking.\n"
	.string "You earned it.$"

RustboroCity_DevonCorp_2F_Text_NightShiftNoRoom:
	.string "Make room and come back.$"

RustboroCity_DevonCorp_2F_Text_NightShiftDone:
	.string "Night shift's quiet\n"
	.string "again. Thanks.$"

RustboroCity_DevonCorp_2F_Text_CrateSpareParts:
	.string "Spare parts.$"

RustboroCity_DevonCorp_2F_Text_CratePaperwork:
	.string "Paperwork. Years of it.$"

RustboroCity_DevonCorp_2F_Text_CrateEmpty:
	.string "Empty. Just dust.$"

RustboroCity_DevonCorp_2F_Text_EggCrateSealed:
	.string "Sealed tight.$"

RustboroCity_DevonCorp_2F_Text_EggCrateFound:
	.string "The egg crate.\n"
	.string "Still full of eggs.$"

RustboroCity_DevonCorp_2F_Text_EggCrateOpen1:
	.string "You lift the lid.\n"
	.string "It is heavy.$"

RustboroCity_DevonCorp_2F_Text_EggCrateOpen2:
	.string "Eggs. A whole crate\n"
	.string "of them, packed in straw.\p"
	.string "Every one is labelled.\n"
	.string "Bound for a buyer.$"

RustboroCity_DevonCorp_2F_Text_GuardSceneReact:
	.string "Eggs...\p"
	.string "Say nothing yet.\n"
	.string "Come and see me.$"

@ Immersion texts (5 Dec 2026). Text audit: every page at most
@ 2 lines, every line at most 34 chars, \p after every 2 lines,
@ no em dashes in any .string block.
RustboroCity_DevonCorp_2F_Text_TalkToPokemonBadge:
	.string "The POKéMON won't talk to the\n"
	.string "device.\p"
	.string "Maybe they only talk to\n"
	.string "TRAINERS.$"

RustboroCity_DevonCorp_2F_Text_DreamsScientistBreakIn:
	.string "My dream machine picked up\n"
	.string "something odd last night.\p"
	.string "EGGS. Hundreds of them, all\n"
	.string "hatching at once.$"

RustboroCity_DevonCorp_2F_Text_ShippingManifest:
	.string "SHIPPING MANIFEST\p"
	.string "Crate 7: contents torn away.$"

