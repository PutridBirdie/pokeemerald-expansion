MauvilleCity_GameCorner_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, MauvilleCity_GameCorner_OnTransition
	map_script MAP_SCRIPT_ON_FRAME_TABLE, MauvilleCity_GameCorner_OnFrame
	.byte 0

MauvilleCity_GameCorner_OnTransition:
	@ Egg Drop hack: quest-marker gate (one-shot per entry).
	setvar VAR_TEMP_3, 0
	end

MauvilleCity_GameCorner_OnFrame:
	map_script_2 VAR_TEMP_3, 0, MauvilleCity_GameCorner_EventScript_QuestMarker
	map_script_2 VAR_MAUVILLE_MACHINE_QUEST, 3, MauvilleCity_GameCorner_EventScript_FittersLeave
	.2byte 0

	@ Game Corner prices
	.set TM_DOUBLE_TEAM_COINS, 1500
	.set TM_PSYCHIC_COINS, 3500
	.set TM_FLAMETHROWER_COINS, 4000
	.set TM_THUNDERBOLT_COINS, 4000
	.set TM_ICE_BEAM_COINS, 4000
	.set DOLL_COINS, 1000

	.set COINS_PRICE_50,  1000
	.set COINS_PRICE_500, 10000

MauvilleCity_GameCorner_EventScript_CoinsClerk::
	lock
	faceplayer
	msgbox MauvilleCity_GameCorner_Text_ThisIsMauvilleGameCorner, MSGBOX_DEFAULT
	checkitem ITEM_COIN_CASE
	goto_if_eq VAR_RESULT, FALSE, MauvilleCity_GameCorner_EventScript_NeedCoinCase
	message MauvilleCity_GameCorner_Text_WereYouLookingForCoins
	waitmessage
	showmoneybox 0, 0
	showcoinsbox 0, 5
	goto MauvilleCity_GameCorner_EventScript_ChooseCoinsDefault50

MauvilleCity_GameCorner_EventScript_ChooseCoinsDefault50::
	multichoicedefault 15, 0, MULTI_GAME_CORNER_COINS, 0, FALSE
	switch VAR_RESULT
	case 0, MauvilleCity_GameCorner_EventScript_Buy50Coins
	case 1, MauvilleCity_GameCorner_EventScript_Buy500Coins
	goto MauvilleCity_GameCorner_EventScript_CancelBuyCoins
	end

@ Unused
MauvilleCity_GameCorner_EventScript_ChooseCoinsDefault500::
	multichoicedefault 15, 0, MULTI_GAME_CORNER_COINS, 1, FALSE
	switch VAR_RESULT
	case 0, MauvilleCity_GameCorner_EventScript_Buy50Coins
	case 1, MauvilleCity_GameCorner_EventScript_Buy500Coins
	goto MauvilleCity_GameCorner_EventScript_CancelBuyCoins
	end

MauvilleCity_GameCorner_EventScript_Buy50Coins::
	checkcoins VAR_TEMP_1
	goto_if_ge VAR_TEMP_1, (MAX_COINS + 1 - 50), MauvilleCity_GameCorner_EventScript_NoRoomForCoins
	checkmoney COINS_PRICE_50
	goto_if_eq VAR_RESULT, FALSE, MauvilleCity_GameCorner_EventScript_NotEnoughMoney
	addcoins 50
	removemoney COINS_PRICE_50
	updatemoneybox
	updatecoinsbox
	playse SE_SHOP
	msgbox MauvilleCity_GameCorner_Text_ThankYouHereAreYourCoins, MSGBOX_DEFAULT
	hidemoneybox
	hidecoinsbox
	release
	end

MauvilleCity_GameCorner_EventScript_Buy500Coins::
	checkcoins VAR_TEMP_1
	goto_if_ge VAR_TEMP_1, (MAX_COINS + 1 - 500), MauvilleCity_GameCorner_EventScript_NoRoomForCoins
	checkmoney COINS_PRICE_500
	goto_if_eq VAR_RESULT, FALSE, MauvilleCity_GameCorner_EventScript_NotEnoughMoney
	addcoins 500
	removemoney COINS_PRICE_500
	updatemoneybox
	updatecoinsbox
	playse SE_SHOP
	msgbox MauvilleCity_GameCorner_Text_ThankYouHereAreYourCoins, MSGBOX_DEFAULT
	hidemoneybox
	hidecoinsbox
	release
	end

MauvilleCity_GameCorner_EventScript_NeedCoinCase::
	msgbox MauvilleCity_GameCorner_Text_NeedCoinCaseForCoins, MSGBOX_DEFAULT
	release
	end

MauvilleCity_GameCorner_EventScript_NotEnoughMoney::
	msgbox MauvilleCity_GameCorner_Text_DontHaveEnoughMoney, MSGBOX_DEFAULT
	hidemoneybox
	hidecoinsbox
	release
	end

MauvilleCity_GameCorner_EventScript_CancelBuyCoins::
	msgbox MauvilleCity_GameCorner_Text_DontNeedCoinsThen, MSGBOX_DEFAULT
	hidemoneybox
	hidecoinsbox
	release
	end

MauvilleCity_GameCorner_EventScript_NoRoomForCoins::
	msgbox MauvilleCity_GameCorner_Text_CoinCaseIsFull, MSGBOX_DEFAULT
	hidemoneybox
	hidecoinsbox
	release
	end

MauvilleCity_GameCorner_EventScript_PrizeCornerDolls::
	lock
	faceplayer
	msgbox MauvilleCity_GameCorner_Text_ExchangeCoinsForPrizes, MSGBOX_DEFAULT
	checkitem ITEM_COIN_CASE
	goto_if_eq VAR_RESULT, TRUE, MauvilleCity_GameCorner_EventScript_ChooseDollPrizeMessage
	release
	end

MauvilleCity_GameCorner_EventScript_ChooseDollPrizeMessage::
	message MauvilleCity_GameCorner_Text_WhichPrize
	waitmessage
	setvar VAR_TEMP_1, 0
	showcoinsbox 0, 0
	goto MauvilleCity_GameCorner_EventScript_ChooseDollPrize

MauvilleCity_GameCorner_EventScript_ReturnToChooseDollPrize::
	message MauvilleCity_GameCorner_Text_WhichPrize
	waitmessage
	goto MauvilleCity_GameCorner_EventScript_ChooseDollPrize

MauvilleCity_GameCorner_EventScript_ChooseDollPrize::
	multichoice 12, 0, MULTI_GAME_CORNER_DOLLS, FALSE
	switch VAR_RESULT
	case 0, MauvilleCity_GameCorner_EventScript_TreeckoDoll
	case 1, MauvilleCity_GameCorner_EventScript_TorchicDoll
	case 2, MauvilleCity_GameCorner_EventScript_MudkipDoll
	case 3, MauvilleCity_GameCorner_EventScript_CancelDollSelect
	goto MauvilleCity_GameCorner_EventScript_CancelDollSelect
	end

MauvilleCity_GameCorner_EventScript_TreeckoDoll::
	setvar VAR_TEMP_1, 1
	bufferdecorationname STR_VAR_1, DECOR_TREECKO_DOLL
	goto MauvilleCity_GameCorner_EventScript_ConfirmDollPrize

MauvilleCity_GameCorner_EventScript_TorchicDoll::
	setvar VAR_TEMP_1, 2
	bufferdecorationname STR_VAR_1, DECOR_TORCHIC_DOLL
	goto MauvilleCity_GameCorner_EventScript_ConfirmDollPrize

MauvilleCity_GameCorner_EventScript_MudkipDoll::
	setvar VAR_TEMP_1, 3
	bufferdecorationname STR_VAR_1, DECOR_MUDKIP_DOLL
	goto MauvilleCity_GameCorner_EventScript_ConfirmDollPrize

MauvilleCity_GameCorner_EventScript_ConfirmDollPrize::
	msgbox MauvilleCity_GameCorner_Text_SoYourChoiceIsX, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MauvilleCity_GameCorner_EventScript_CancelDollSelect
	switch VAR_TEMP_1
	case 1, MauvilleCity_GameCorner_EventScript_BuyTreeckoDoll
	case 2, MauvilleCity_GameCorner_EventScript_BuyTorchicDoll
	case 3, MauvilleCity_GameCorner_EventScript_BuyMudkipDoll
	end

MauvilleCity_GameCorner_EventScript_BuyTreeckoDoll::
	checkcoins VAR_TEMP_2
	goto_if_lt VAR_TEMP_2, DOLL_COINS, MauvilleCity_GameCorner_EventScript_NotEnoughCoinsForDoll
	bufferdecorationname STR_VAR_2, DECOR_TREECKO_DOLL
	checkdecorspace DECOR_TREECKO_DOLL
	goto_if_eq VAR_RESULT, FALSE, MauvilleCity_GameCorner_EventScript_NoRoomForDoll
	removecoins DOLL_COINS
	adddecoration DECOR_TREECKO_DOLL
	updatecoinsbox
	playse SE_SHOP
	msgbox MauvilleCity_GameCorner_Text_SendToYourHomePC, MSGBOX_DEFAULT
	goto MauvilleCity_GameCorner_EventScript_ReturnToChooseDollPrize
	end

MauvilleCity_GameCorner_EventScript_BuyTorchicDoll::
	checkcoins VAR_TEMP_2
	goto_if_lt VAR_TEMP_2, DOLL_COINS, MauvilleCity_GameCorner_EventScript_NotEnoughCoinsForDoll
	bufferdecorationname STR_VAR_2, DECOR_TORCHIC_DOLL
	checkdecorspace DECOR_TORCHIC_DOLL
	goto_if_eq VAR_RESULT, FALSE, MauvilleCity_GameCorner_EventScript_NoRoomForDoll
	removecoins DOLL_COINS
	adddecoration DECOR_TORCHIC_DOLL
	updatecoinsbox
	playse SE_SHOP
	msgbox MauvilleCity_GameCorner_Text_SendToYourHomePC, MSGBOX_DEFAULT
	goto MauvilleCity_GameCorner_EventScript_ReturnToChooseDollPrize
	end

MauvilleCity_GameCorner_EventScript_BuyMudkipDoll::
	checkcoins VAR_TEMP_2
	goto_if_lt VAR_TEMP_2, DOLL_COINS, MauvilleCity_GameCorner_EventScript_NotEnoughCoinsForDoll
	bufferdecorationname STR_VAR_2, DECOR_MUDKIP_DOLL
	checkdecorspace DECOR_MUDKIP_DOLL
	goto_if_eq VAR_RESULT, FALSE, MauvilleCity_GameCorner_EventScript_NoRoomForDoll
	removecoins DOLL_COINS
	adddecoration DECOR_MUDKIP_DOLL
	updatecoinsbox
	playse SE_SHOP
	msgbox MauvilleCity_GameCorner_Text_SendToYourHomePC, MSGBOX_DEFAULT
	goto MauvilleCity_GameCorner_EventScript_ReturnToChooseDollPrize
	end

MauvilleCity_GameCorner_EventScript_NotEnoughCoinsForDoll::
	msgbox MauvilleCity_GameCorner_Text_NotEnoughCoins, MSGBOX_DEFAULT
	goto MauvilleCity_GameCorner_EventScript_ReturnToChooseDollPrize
	end

MauvilleCity_GameCorner_EventScript_NoRoomForDoll::
	call Common_EventScript_NoRoomForDecor
	goto MauvilleCity_GameCorner_EventScript_ReturnToChooseDollPrize
	end

MauvilleCity_GameCorner_EventScript_CancelDollSelect::
	msgbox MauvilleCity_GameCorner_Text_OhIsThatSo, MSGBOX_DEFAULT
	hidecoinsbox
	release
	end

MauvilleCity_GameCorner_EventScript_PrizeCornerTMs::
	lock
	faceplayer
	msgbox MauvilleCity_GameCorner_Text_ExchangeCoinsForPrizes, MSGBOX_DEFAULT
	checkitem ITEM_COIN_CASE
	goto_if_eq VAR_RESULT, TRUE, MauvilleCity_GameCorner_EventScript_ChooseTMPrizeMessage
	release
	end

MauvilleCity_GameCorner_EventScript_ChooseTMPrizeMessage::
	message MauvilleCity_GameCorner_Text_WhichPrize
	waitmessage
	setvar VAR_TEMP_1, 0
	showcoinsbox 0, 0
	goto MauvilleCity_GameCorner_EventScript_ChooseTMPrize

MauvilleCity_GameCorner_EventScript_ReturnToChooseTMPrize::
	message MauvilleCity_GameCorner_Text_WhichPrize
	waitmessage
	goto MauvilleCity_GameCorner_EventScript_ChooseTMPrize

MauvilleCity_GameCorner_EventScript_ChooseTMPrize::
	multichoice 12, 0, MULTI_GAME_CORNER_TMS, FALSE
	switch VAR_RESULT
	case 0, MauvilleCity_GameCorner_EventScript_TMDoubleTeam
	case 1, MauvilleCity_GameCorner_EventScript_TMPsychic
	case 2, MauvilleCity_GameCorner_EventScript_TMFlamethrower
	case 3, MauvilleCity_GameCorner_EventScript_TMThunderbolt
	case 4, MauvilleCity_GameCorner_EventScript_TMIceBeam
	case 5, MauvilleCity_GameCorner_EventScript_CancelTMSelect
	goto MauvilleCity_GameCorner_EventScript_CancelTMSelect
	end

MauvilleCity_GameCorner_EventScript_TMDoubleTeam::
	setvar VAR_TEMP_1, 1
	bufferitemname STR_VAR_1, ITEM_TM_DOUBLE_TEAM
	setvar VAR_0x8004, ITEM_TM_DOUBLE_TEAM
	goto MauvilleCity_GameCorner_EventScript_ConfirmTMPrize

MauvilleCity_GameCorner_EventScript_TMPsychic::
	setvar VAR_TEMP_1, 2
	bufferitemname STR_VAR_1, ITEM_TM_PSYCHIC
	setvar VAR_0x8004, ITEM_TM_PSYCHIC
	goto MauvilleCity_GameCorner_EventScript_ConfirmTMPrize

MauvilleCity_GameCorner_EventScript_TMFlamethrower::
	setvar VAR_TEMP_1, 3
	bufferitemname STR_VAR_1, ITEM_TM_FLAMETHROWER
	setvar VAR_0x8004, ITEM_TM_FLAMETHROWER
	goto MauvilleCity_GameCorner_EventScript_ConfirmTMPrize

MauvilleCity_GameCorner_EventScript_TMThunderbolt::
	setvar VAR_TEMP_1, 4
	bufferitemname STR_VAR_1, ITEM_TM_THUNDERBOLT
	setvar VAR_0x8004, ITEM_TM_THUNDERBOLT
	goto MauvilleCity_GameCorner_EventScript_ConfirmTMPrize

MauvilleCity_GameCorner_EventScript_TMIceBeam::
	setvar VAR_TEMP_1, 5
	bufferitemname STR_VAR_1, ITEM_TM_ICE_BEAM
	setvar VAR_0x8004, ITEM_TM_ICE_BEAM
	goto MauvilleCity_GameCorner_EventScript_ConfirmTMPrize

MauvilleCity_GameCorner_EventScript_ConfirmTMPrize::
	special BufferTMHMMoveName
	msgbox MauvilleCity_GameCorner_Text_SoYourChoiceIsTheTMX, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MauvilleCity_GameCorner_EventScript_CancelTMSelect
	switch VAR_TEMP_1
	case 1, MauvilleCity_GameCorner_EventScript_BuyTMDoubleTeam
	case 2, MauvilleCity_GameCorner_EventScript_BuyTMPsychic
	case 3, MauvilleCity_GameCorner_EventScript_BuyTMFlamethrower
	case 4, MauvilleCity_GameCorner_EventScript_BuyTMThunderbolt
	case 5, MauvilleCity_GameCorner_EventScript_BuyTMIceBeam
	end

MauvilleCity_GameCorner_EventScript_BuyTMDoubleTeam::
	checkcoins VAR_TEMP_2
	goto_if_lt VAR_TEMP_2, TM_DOUBLE_TEAM_COINS, MauvilleCity_GameCorner_EventScript_NotEnoughCoinsForTM
	checkitemspace ITEM_TM_DOUBLE_TEAM
	goto_if_eq VAR_RESULT, FALSE, MauvilleCity_GameCorner_EventScript_NoRoomForTM
	removecoins TM_DOUBLE_TEAM_COINS
	additem ITEM_TM_DOUBLE_TEAM
	updatecoinsbox
	playse SE_SHOP
	msgbox MauvilleCity_GameCorner_Text_HereYouGo, MSGBOX_DEFAULT
	goto MauvilleCity_GameCorner_EventScript_ReturnToChooseTMPrize
	end

MauvilleCity_GameCorner_EventScript_BuyTMPsychic::
	checkcoins VAR_TEMP_2
	goto_if_lt VAR_TEMP_2, TM_PSYCHIC_COINS, MauvilleCity_GameCorner_EventScript_NotEnoughCoinsForTM
	checkitemspace ITEM_TM_PSYCHIC
	goto_if_eq VAR_RESULT, FALSE, MauvilleCity_GameCorner_EventScript_NoRoomForTM
	removecoins TM_PSYCHIC_COINS
	additem ITEM_TM_PSYCHIC
	updatecoinsbox
	playse SE_SHOP
	msgbox MauvilleCity_GameCorner_Text_HereYouGo, MSGBOX_DEFAULT
	goto MauvilleCity_GameCorner_EventScript_ReturnToChooseTMPrize
	end

MauvilleCity_GameCorner_EventScript_BuyTMFlamethrower::
	checkcoins VAR_TEMP_2
	goto_if_lt VAR_TEMP_2, TM_FLAMETHROWER_COINS, MauvilleCity_GameCorner_EventScript_NotEnoughCoinsForTM
	checkitemspace ITEM_TM_FLAMETHROWER
	goto_if_eq VAR_RESULT, FALSE, MauvilleCity_GameCorner_EventScript_NoRoomForTM
	removecoins TM_FLAMETHROWER_COINS
	additem ITEM_TM_FLAMETHROWER
	updatecoinsbox
	playse SE_SHOP
	msgbox MauvilleCity_GameCorner_Text_HereYouGo, MSGBOX_DEFAULT
	goto MauvilleCity_GameCorner_EventScript_ReturnToChooseTMPrize
	end

MauvilleCity_GameCorner_EventScript_BuyTMThunderbolt::
	checkcoins VAR_TEMP_2
	goto_if_lt VAR_TEMP_2, TM_THUNDERBOLT_COINS, MauvilleCity_GameCorner_EventScript_NotEnoughCoinsForTM
	checkitemspace ITEM_TM_THUNDERBOLT
	goto_if_eq VAR_RESULT, FALSE, MauvilleCity_GameCorner_EventScript_NoRoomForTM
	removecoins TM_THUNDERBOLT_COINS
	additem ITEM_TM_THUNDERBOLT
	updatecoinsbox
	playse SE_SHOP
	msgbox MauvilleCity_GameCorner_Text_HereYouGo, MSGBOX_DEFAULT
	goto MauvilleCity_GameCorner_EventScript_ReturnToChooseTMPrize
	end

MauvilleCity_GameCorner_EventScript_BuyTMIceBeam::
	checkcoins VAR_TEMP_2
	goto_if_lt VAR_TEMP_2, TM_ICE_BEAM_COINS, MauvilleCity_GameCorner_EventScript_NotEnoughCoinsForTM
	checkitemspace ITEM_TM_ICE_BEAM
	goto_if_eq VAR_RESULT, FALSE, MauvilleCity_GameCorner_EventScript_NoRoomForTM
	removecoins TM_ICE_BEAM_COINS
	additem ITEM_TM_ICE_BEAM
	updatecoinsbox
	playse SE_SHOP
	msgbox MauvilleCity_GameCorner_Text_HereYouGo, MSGBOX_DEFAULT
	goto MauvilleCity_GameCorner_EventScript_ReturnToChooseTMPrize
	end

MauvilleCity_GameCorner_EventScript_NotEnoughCoinsForTM::
	msgbox MauvilleCity_GameCorner_Text_NotEnoughCoins, MSGBOX_DEFAULT
	goto MauvilleCity_GameCorner_EventScript_ReturnToChooseTMPrize
	end

MauvilleCity_GameCorner_EventScript_NoRoomForTM::
	call Common_EventScript_BagIsFull
	goto MauvilleCity_GameCorner_EventScript_ReturnToChooseTMPrize
	end

MauvilleCity_GameCorner_EventScript_CancelTMSelect::
	msgbox MauvilleCity_GameCorner_Text_OhIsThatSo, MSGBOX_DEFAULT
	hidecoinsbox
	release
	end

MauvilleCity_GameCorner_EventScript_Woman2::
	msgbox MauvilleCity_GameCorner_Text_CoinsAreNeededToPlay, MSGBOX_NPC
	end

MauvilleCity_GameCorner_EventScript_Gentleman::
	msgbox MauvilleCity_GameCorner_Text_RouletteOnlyLuck, MSGBOX_NPC
	end

MauvilleCity_GameCorner_EventScript_Girl::
	lock
	faceplayer
	goto_if_set FLAG_RECEIVED_STARTER_DOLL, MauvilleCity_GameCorner_EventScript_ReceivedStarterDoll
	msgbox MauvilleCity_GameCorner_Text_GotTwoOfSameDollWantOne, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MauvilleCity_GameCorner_EventScript_DeclineStarterDoll
	switch VAR_STARTER_MON
	case 0, MauvilleCity_GameCorner_EventScript_GiveTreeckoDoll
	case 1, MauvilleCity_GameCorner_EventScript_GiveTorchicDoll
	case 2, MauvilleCity_GameCorner_EventScript_GiveMudkipDoll
	end

MauvilleCity_GameCorner_EventScript_GiveTreeckoDoll::
	bufferdecorationname STR_VAR_2, DECOR_TREECKO_DOLL
	checkdecorspace DECOR_TREECKO_DOLL
	goto_if_eq VAR_RESULT, FALSE, MauvilleCity_GameCorner_EventScript_NoRoomForStarterDoll
	msgbox MauvilleCity_GameCorner_Text_HereYouGo2, MSGBOX_DEFAULT
	givedecoration DECOR_TREECKO_DOLL
	setflag FLAG_RECEIVED_STARTER_DOLL
	goto MauvilleCity_GameCorner_EventScript_ReceivedStarterDoll
	end

MauvilleCity_GameCorner_EventScript_GiveTorchicDoll::
	bufferdecorationname STR_VAR_2, DECOR_TORCHIC_DOLL
	checkdecorspace DECOR_TORCHIC_DOLL
	goto_if_eq VAR_RESULT, FALSE, MauvilleCity_GameCorner_EventScript_NoRoomForStarterDoll
	msgbox MauvilleCity_GameCorner_Text_HereYouGo2, MSGBOX_DEFAULT
	givedecoration DECOR_TORCHIC_DOLL
	setflag FLAG_RECEIVED_STARTER_DOLL
	goto MauvilleCity_GameCorner_EventScript_ReceivedStarterDoll
	end

MauvilleCity_GameCorner_EventScript_GiveMudkipDoll::
	bufferdecorationname STR_VAR_2, DECOR_MUDKIP_DOLL
	checkdecorspace DECOR_MUDKIP_DOLL
	goto_if_eq VAR_RESULT, FALSE, MauvilleCity_GameCorner_EventScript_NoRoomForStarterDoll
	msgbox MauvilleCity_GameCorner_Text_HereYouGo2, MSGBOX_DEFAULT
	givedecoration DECOR_MUDKIP_DOLL
	setflag FLAG_RECEIVED_STARTER_DOLL
	goto MauvilleCity_GameCorner_EventScript_ReceivedStarterDoll
	end

MauvilleCity_GameCorner_EventScript_NoRoomForStarterDoll::
	call Common_EventScript_NoRoomForDecor
	msgbox MauvilleCity_GameCorner_Text_YouWantItButNotNow, MSGBOX_DEFAULT
	release
	end

MauvilleCity_GameCorner_EventScript_DeclineStarterDoll::
	msgbox MauvilleCity_GameCorner_Text_DontBeNegative, MSGBOX_DEFAULT
	release
	end

MauvilleCity_GameCorner_EventScript_ReceivedStarterDoll::
	msgbox MauvilleCity_GameCorner_Text_CantWinJackpot, MSGBOX_DEFAULT
	release
	end

MauvilleCity_GameCorner_EventScript_PokefanM::
	lock
	faceplayer
	checkitem ITEM_COIN_CASE
	goto_if_eq VAR_RESULT, TRUE, MauvilleCity_GameCorner_EventScript_TryGive20Coins
	msgbox MauvilleCity_GameCorner_Text_NeedCoinCaseGoNextDoor, MSGBOX_DEFAULT
	goto MauvilleCity_GameCorner_EventScript_NPCReturnToSlots
	end

MauvilleCity_GameCorner_EventScript_TryGive20Coins::
	goto_if_set FLAG_RECEIVED_20_COINS, MauvilleCity_GameCorner_EventScript_PokefanMNormal
	checkcoins VAR_TEMP_1
	goto_if_ge VAR_TEMP_1, 1, MauvilleCity_GameCorner_EventScript_PokefanMNormal @ Only give 20 coins if player has no coins
	setflag FLAG_RECEIVED_20_COINS
	addcoins 20
	msgbox MauvilleCity_GameCorner_Text_LuckOnlyLastSoLongTakeCoins, MSGBOX_DEFAULT
	playse SE_SHOP
	goto MauvilleCity_GameCorner_EventScript_PokefanMNormal
	end

MauvilleCity_GameCorner_EventScript_PokefanMNormal::
	msgbox MauvilleCity_GameCorner_Text_MauvilleSomethingForEveryone, MSGBOX_DEFAULT
	goto MauvilleCity_GameCorner_EventScript_NPCReturnToSlots
	end

MauvilleCity_GameCorner_EventScript_OldMan::
	lock
	faceplayer
	msgbox MauvilleCity_GameCorner_Text_RouletteTablesDifferentRates, MSGBOX_DEFAULT
	goto MauvilleCity_GameCorner_EventScript_NPCReturnToSlots
	end

MauvilleCity_GameCorner_EventScript_Cook::
	lock
	faceplayer
	msgbox MauvilleCity_GameCorner_Text_EasyToLoseTrackOfTime, MSGBOX_DEFAULT
	goto MauvilleCity_GameCorner_EventScript_NPCReturnToSlots
	end

MauvilleCity_GameCorner_EventScript_Man::
	lock
	faceplayer
	msgbox MauvilleCity_GameCorner_Text_UpTo3CoinsCanBeUsed, MSGBOX_DEFAULT
	goto MauvilleCity_GameCorner_EventScript_NPCReturnToSlots
	end

MauvilleCity_GameCorner_EventScript_NPCReturnToSlots::
	closemessage
	applymovement VAR_LAST_TALKED, Common_Movement_FaceOriginalDirection
	waitmovement 0
	release
	end

MauvilleCity_GameCorner_EventScript_Maniac::
	lock
	faceplayer
	msgbox MauvilleCity_GameCorner_Text_DifficultToStopOn7, MSGBOX_DEFAULT
	goto MauvilleCity_GameCorner_EventScript_NPCReturnToSlots
	end

MauvilleCity_GameCorner_EventScript_Woman::
	lock
	faceplayer
	msgbox MauvilleCity_GameCorner_Text_HeresSomeSlotsInfo, MSGBOX_DEFAULT
	goto MauvilleCity_GameCorner_EventScript_NPCReturnToSlots
	end

MauvilleCity_GameCorner_EventScript_SlotMachine0::
	lockall
	checkitem ITEM_COIN_CASE
	goto_if_eq VAR_RESULT, FALSE, MauvilleCity_GameCorner_EventScript_NoCoinCase
	setvar VAR_0x8004, 0
	specialvar VAR_RESULT, GetSlotMachineId
	playslotmachine VAR_RESULT
	releaseall
	end

MauvilleCity_GameCorner_EventScript_SlotMachine1::
	lockall
	checkitem ITEM_COIN_CASE
	goto_if_eq VAR_RESULT, FALSE, MauvilleCity_GameCorner_EventScript_NoCoinCase
	setvar VAR_0x8004, 1
	specialvar VAR_RESULT, GetSlotMachineId
	playslotmachine VAR_RESULT
	releaseall
	end

MauvilleCity_GameCorner_EventScript_SlotMachine2::
	lockall
	checkitem ITEM_COIN_CASE
	goto_if_eq VAR_RESULT, FALSE, MauvilleCity_GameCorner_EventScript_NoCoinCase
	setvar VAR_0x8004, 2
	specialvar VAR_RESULT, GetSlotMachineId
	playslotmachine VAR_RESULT
	releaseall
	end

MauvilleCity_GameCorner_EventScript_SlotMachine3::
	lockall
	checkitem ITEM_COIN_CASE
	goto_if_eq VAR_RESULT, FALSE, MauvilleCity_GameCorner_EventScript_NoCoinCase
	setvar VAR_0x8004, 3
	specialvar VAR_RESULT, GetSlotMachineId
	playslotmachine VAR_RESULT
	releaseall
	end

MauvilleCity_GameCorner_EventScript_SlotMachine4::
	lockall
	checkitem ITEM_COIN_CASE
	goto_if_eq VAR_RESULT, FALSE, MauvilleCity_GameCorner_EventScript_NoCoinCase
	setvar VAR_0x8004, 4
	specialvar VAR_RESULT, GetSlotMachineId
	playslotmachine VAR_RESULT
	releaseall
	end

MauvilleCity_GameCorner_EventScript_SlotMachine5::
	lockall
	checkitem ITEM_COIN_CASE
	goto_if_eq VAR_RESULT, FALSE, MauvilleCity_GameCorner_EventScript_NoCoinCase
	setvar VAR_0x8004, 5
	specialvar VAR_RESULT, GetSlotMachineId
	playslotmachine VAR_RESULT
	releaseall
	end

MauvilleCity_GameCorner_EventScript_SlotMachine6::
	lockall
	checkitem ITEM_COIN_CASE
	goto_if_eq VAR_RESULT, FALSE, MauvilleCity_GameCorner_EventScript_NoCoinCase
	setvar VAR_0x8004, 6
	specialvar VAR_RESULT, GetSlotMachineId
	playslotmachine VAR_RESULT
	releaseall
	end

MauvilleCity_GameCorner_EventScript_SlotMachine7::
	lockall
	checkitem ITEM_COIN_CASE
	goto_if_eq VAR_RESULT, FALSE, MauvilleCity_GameCorner_EventScript_NoCoinCase
	setvar VAR_0x8004, 7
	specialvar VAR_RESULT, GetSlotMachineId
	playslotmachine VAR_RESULT
	releaseall
	end

MauvilleCity_GameCorner_EventScript_SlotMachine8::
	lockall
	checkitem ITEM_COIN_CASE
	goto_if_eq VAR_RESULT, FALSE, MauvilleCity_GameCorner_EventScript_NoCoinCase
	setvar VAR_0x8004, 8
	specialvar VAR_RESULT, GetSlotMachineId
	playslotmachine VAR_RESULT
	releaseall
	end

MauvilleCity_GameCorner_EventScript_SlotMachine9::
	lockall
	checkitem ITEM_COIN_CASE
	goto_if_eq VAR_RESULT, FALSE, MauvilleCity_GameCorner_EventScript_NoCoinCase
	setvar VAR_0x8004, 9
	specialvar VAR_RESULT, GetSlotMachineId
	playslotmachine VAR_RESULT
	releaseall
	end

MauvilleCity_GameCorner_EventScript_SlotMachine10::
	lockall
	checkitem ITEM_COIN_CASE
	goto_if_eq VAR_RESULT, FALSE, MauvilleCity_GameCorner_EventScript_NoCoinCase
	setvar VAR_0x8004, 10
	specialvar VAR_RESULT, GetSlotMachineId
	playslotmachine VAR_RESULT
	releaseall
	end

MauvilleCity_GameCorner_EventScript_SlotMachine11::
	lockall
	checkitem ITEM_COIN_CASE
	goto_if_eq VAR_RESULT, FALSE, MauvilleCity_GameCorner_EventScript_NoCoinCase
	setvar VAR_0x8004, 11
	specialvar VAR_RESULT, GetSlotMachineId
	playslotmachine VAR_RESULT
	releaseall
	end

MauvilleCity_GameCorner_EventScript_NoCoinCase::
	msgbox MauvilleCity_GameCorner_Text_CantPlayWithNoCoinCase, MSGBOX_DEFAULT
	releaseall
	end

MauvilleCity_GameCorner_Text_ThisIsMauvilleGameCorner:
	.string "This is MAUVILLE GAME CORNER.$"

MauvilleCity_GameCorner_Text_NeedCoinCaseForCoins:
	.string "Okay, you wanted some COINS for\n"
	.string "the games?\p"
	.string "But you don't have a COIN CASE for\n"
	.string "stowing the COINS.$"

MauvilleCity_GameCorner_Text_WereYouLookingForCoins:
	.string "Were you looking for COINS?\p"
	.string "It's ¥1000 for 50 COINS.\n"
	.string "Would you like some?$"

MauvilleCity_GameCorner_Text_ThankYouHereAreYourCoins:
	.string "Thank you very much!\n"
	.string "Here are your COINS!$"

MauvilleCity_GameCorner_Text_DontHaveEnoughMoney:
	.string "Um… You don't appear to have\n"
	.string "enough money…$"

MauvilleCity_GameCorner_Text_CoinCaseIsFull:
	.string "Oh?\n"
	.string "Your COIN CASE is full.$"

MauvilleCity_GameCorner_Text_DontNeedCoinsThen:
	.string "Oh… You don't need COINS, then?\n"
	.string "Good luck on your adventure!$"

MauvilleCity_GameCorner_Text_ExchangeCoinsForPrizes:
	.string "Welcome.\p"
	.string "You can exchange your COINS for\n"
	.string "prizes here.$"

MauvilleCity_GameCorner_Text_WhichPrize:
	.string "Which prize would you like?$"

MauvilleCity_GameCorner_Text_SoYourChoiceIsTheTMX:
	.string "So your choice is\n"
	.string "the {STR_VAR_1} {STR_VAR_2}?$"

MauvilleCity_GameCorner_Text_SendToYourHomePC:
	.string "Thank you!\n"
	.string "We'll send it to your PC at home.$"

MauvilleCity_GameCorner_Text_NotEnoughCoins:
	.string "You don't have enough COINS.$"

@ Unused
MauvilleCity_GameCorner_Text_NoRoomForPlacingDecor:
	.string "There isn't any room available for\n"
	.string "placing {STR_VAR_1}.$"

MauvilleCity_GameCorner_Text_OhIsThatSo:
	.string "Oh, is that so? \n"
	.string "You need to save some COINS before\l"
	.string "coming back here.$"

MauvilleCity_GameCorner_Text_SoYourChoiceIsX:
	.string "So your choice is {STR_VAR_1}?$"

MauvilleCity_GameCorner_Text_HereYouGo:
	.string "Here you go!$"

@ Unused
MauvilleCity_GameCorner_Text_CantCarryAnyMore:
	.string "Oh, you can't carry any more than that.$"

MauvilleCity_GameCorner_Text_GotTwoOfSameDollWantOne:
	.string "I made a mistake and got two of\n"
	.string "the same DOLLS.\p"
	.string "Would you like one of them?$"

MauvilleCity_GameCorner_Text_HereYouGo2:
	.string "Here you go!$"

MauvilleCity_GameCorner_Text_YouWantItButNotNow:
	.string "Huh?\n"
	.string "You want it, but not right now?$"

MauvilleCity_GameCorner_Text_DontBeNegative:
	.string "Oh, don't be so negative!\n"
	.string "You can have this!$"

MauvilleCity_GameCorner_Text_CantWinJackpot:
	.string "There's a prize I want, but I can't win\n"
	.string "the jackpot.$"

MauvilleCity_GameCorner_Text_NeedCoinCaseGoNextDoor:
	.string "Hey, kid, if you want to play here,\n"
	.string "you need a COIN CASE.\p"
	.string "I think the young lady next door\n"
	.string "had one. Go see her!$"

MauvilleCity_GameCorner_Text_LuckOnlyLastSoLongTakeCoins:
	.string "My luck can only last so long.\n"
	.string "This is too much for me.\l"
	.string "Here, take some COINS!$"

MauvilleCity_GameCorner_Text_MauvilleSomethingForEveryone:
	.string "MAUVILLE has something for\n"
	.string "everyone.\p"
	.string "For me, it's the GAME CORNER.$"

MauvilleCity_GameCorner_Text_RouletteTablesDifferentRates:
	.string "The ROULETTE tables have different\n"
	.string "rates.\p"
	.string "Check your COINS if you're going to\n"
	.string "pick a table.$"

MauvilleCity_GameCorner_Text_EasyToLoseTrackOfTime:
	.string "It's easy to lose track of time in here. \n"
	.string "I should get back to work.$"

MauvilleCity_GameCorner_Text_CoinsAreNeededToPlay:
	.string "COINS are needed to play here\n"
	.string "in the GAME CORNER.$"

MauvilleCity_GameCorner_Text_RouletteOnlyLuck:
	.string "This ROULETTE thing…\n"
	.string "It's rather demanding.\p"
	.string "Win or lose, it's only by luck.$"

MauvilleCity_GameCorner_Text_UpTo3CoinsCanBeUsed:
	.string "Up to three COINS can be used to play\n"
	.string "the SLOTS.$"

MauvilleCity_GameCorner_Text_DifficultToStopOn7:
	.string "It's very difficult to make it stop\n"
	.string "right on “7.”\p"
	.string "If it stops on “7” during the REEL TIME\n"
	.string "bonus game, you'll receive extra COINS.$"

MauvilleCity_GameCorner_Text_HeresSomeSlotsInfo:
	.string "Here's some information for you\n"
	.string "about the SLOTS.\p"
	.string "The more lightning bolts you stock,\n"
	.string "the more REEL TIME chances you get.\p"
	.string "In a game with the maximum five\n"
	.string "REEL TIME chances…\p"
	.string "It is possible to receive four regular\n"
	.string "bonuses, then a big bonus.\p"
	.string "That would total 660 COINS, but it's\n"
	.string "very difficult to get.$"

MauvilleCity_GameCorner_Text_CantPlayWithNoCoinCase:
	.string "You can't play if you don't have\n"
	.string "a COIN CASE.$"


@ ===========================================================================
@ EGG DROP HACK - MAUVILLE STORY QUESTS (GAME CORNER)
@ Quest 1 (open): The Game Corner Bet (VAR_MAUVILLE_WAGER_QUEST)
@   0 not offered, 1 bet placed (waiting on the next TRAINER
@   battle), 2 bet won (collect double), 3 bet lost, 4 high-roller
@   battle pending, 5 high-roller beaten but Bag full, 6 done.
@   The bet is resolved by a battle-end hook (see the shared-file
@   spec in the report): at the end of the player's next TRAINER
@   battle, if it was won with no POKéMON fainted the var becomes
@   2, otherwise 3. Wild battles do not count.
@   Beat 2: ROLLO the high roller, by the roulette, battles the
@   player for 2 COMMON TOKENS (TRAINER_HIGH_ROLLER).
@ Quest 3 (locked, after Wattson): The New Machine
@   (VAR_MAUVILLE_MACHINE_QUEST) - the eavesdrop, the fitters, the
@   foreman and the docket live here; the giver (KIP) is outside.
@   1 active (go eavesdrop), 2 overheard, 3 watch them leave,
@   4 docket stage (read the docket), 5 report, 6 done.
@ Markers: one OnFrame script for REGGIE and ROLLO. One-shot per
@ entry (sets VAR_TEMP_3 to 1 on its first run).
@ ===========================================================================

MauvilleCity_GameCorner_EventScript_QuestMarker::
	setvar VAR_TEMP_3, 1
	@ Blue-screen fix (same as the lab Birch crash): these two
	@ can sit outside the engine's object-spawn view when the
	@ player walks in, so force-spawn them before any bubble.
	@ addobject is a no-op if they are already there.
	addobject LOCALID_MAUVILLE_GAME_CORNER_REGULAR
	addobject LOCALID_MAUVILLE_GAME_CORNER_HIGH_ROLLER
	@ REGGIE: "!" when the bet is offered (0); "?" when the bet
	@ is settled and the payout (or the gloating) is waiting
	@ (2, 3). Nothing while the bet is open (1), while ROLLO
	@ holds the quest (4, 5), or when done (6).
	goto_if_eq VAR_MAUVILLE_WAGER_QUEST, 0, MauvilleCity_GameCorner_EventScript_QuestMarkerRegularExclaim
	goto_if_eq VAR_MAUVILLE_WAGER_QUEST, 2, MauvilleCity_GameCorner_EventScript_QuestMarkerRegularQuestion
	goto_if_eq VAR_MAUVILLE_WAGER_QUEST, 3, MauvilleCity_GameCorner_EventScript_QuestMarkerRegularQuestion
	goto MauvilleCity_GameCorner_EventScript_QuestMarkerHighRoller

MauvilleCity_GameCorner_EventScript_QuestMarkerRegularExclaim::
	applymovement LOCALID_MAUVILLE_GAME_CORNER_REGULAR, Common_Movement_ExclamationMark
	goto MauvilleCity_GameCorner_EventScript_QuestMarkerHighRoller

MauvilleCity_GameCorner_EventScript_QuestMarkerRegularQuestion::
	applymovement LOCALID_MAUVILLE_GAME_CORNER_REGULAR, Common_Movement_QuestionMark
	goto MauvilleCity_GameCorner_EventScript_QuestMarkerHighRoller

MauvilleCity_GameCorner_EventScript_QuestMarkerHighRoller::
	@ ROLLO: "?" when the high-roller battle is pending (4).
	@ Nothing otherwise.
	goto_if_eq VAR_MAUVILLE_WAGER_QUEST, 4, MauvilleCity_GameCorner_EventScript_QuestMarkerHighRollerQuestion
	goto MauvilleCity_GameCorner_EventScript_QuestMarkerEnd

MauvilleCity_GameCorner_EventScript_QuestMarkerHighRollerQuestion::
	applymovement LOCALID_MAUVILLE_GAME_CORNER_HIGH_ROLLER, Common_Movement_QuestionMark
	goto MauvilleCity_GameCorner_EventScript_QuestMarkerEnd

MauvilleCity_GameCorner_EventScript_QuestMarkerEnd::
	end

@ ---------------------------------------------------------------------
@ QUEST 1 - THE GAME CORNER BET (open, no badge gate)
@ Giver: REGGIE the regular at (5,5), by the slots.
@ Beat 1: bet 1 UNCOMMON TOKEN on your next TRAINER battle.
@ Win it without losing a POKéMON and REGGIE pays double (2
@ UNCOMMON TOKENS). Lose a POKéMON, or lose the battle, and the
@ TOKEN is his. The bet is one-shot: after it settles, the quest
@ moves on to beat 2 and never re-offers.
@ Beat 2: ROLLO the high roller wants a battle. Beat him for
@ 2 COMMON TOKENS.
@ ---------------------------------------------------------------------
MauvilleCity_GameCorner_EventScript_Regular::
	lock
	faceplayer
	goto_if_eq VAR_MAUVILLE_WAGER_QUEST, 6, MauvilleCity_GameCorner_EventScript_RegularDone
	goto_if_eq VAR_MAUVILLE_WAGER_QUEST, 5, MauvilleCity_GameCorner_EventScript_RegularHighRollerPending
	goto_if_eq VAR_MAUVILLE_WAGER_QUEST, 4, MauvilleCity_GameCorner_EventScript_RegularHighRollerPending
	goto_if_eq VAR_MAUVILLE_WAGER_QUEST, 3, MauvilleCity_GameCorner_EventScript_RegularLost
	goto_if_eq VAR_MAUVILLE_WAGER_QUEST, 2, MauvilleCity_GameCorner_EventScript_RegularWon
	goto_if_eq VAR_MAUVILLE_WAGER_QUEST, 1, MauvilleCity_GameCorner_EventScript_RegularReminder
	goto MauvilleCity_GameCorner_EventScript_RegularOffer
	end

MauvilleCity_GameCorner_EventScript_RegularOffer::
	msgbox MauvilleCity_GameCorner_Text_RegularOffer, MSGBOX_DEFAULT
	msgbox MauvilleCity_GameCorner_Text_RegularAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, MauvilleCity_GameCorner_EventScript_RegularAccept
	goto_if_eq VAR_RESULT, NO, MauvilleCity_GameCorner_EventScript_RegularDecline
	end

MauvilleCity_GameCorner_EventScript_RegularAccept::
	@ The stake is taken before the accept dialogue.
	checkitem ITEM_UNCOMMON_TOKEN
	goto_if_eq VAR_RESULT, FALSE, MauvilleCity_GameCorner_EventScript_RegularNoToken
	removeitem ITEM_UNCOMMON_TOKEN
	msgbox MauvilleCity_GameCorner_Text_RegularAccepted, MSGBOX_DEFAULT
	setvar VAR_MAUVILLE_WAGER_QUEST, 1
	release
	end

MauvilleCity_GameCorner_EventScript_RegularDecline::
	msgbox MauvilleCity_GameCorner_Text_RegularDecline, MSGBOX_DEFAULT
	release
	end

MauvilleCity_GameCorner_EventScript_RegularNoToken::
	msgbox MauvilleCity_GameCorner_Text_RegularNoToken, MSGBOX_DEFAULT
	release
	end

MauvilleCity_GameCorner_EventScript_RegularReminder::
	msgbox MauvilleCity_GameCorner_Text_RegularReminder, MSGBOX_DEFAULT
	release
	end

MauvilleCity_GameCorner_EventScript_RegularWon::
	@ Bag space is checked before anything is given, so a full
	@ bag keeps the quest ready (var stays 2).
	checkitemspace ITEM_UNCOMMON_TOKEN, 2
	goto_if_eq VAR_RESULT, FALSE, MauvilleCity_GameCorner_EventScript_RegularNoRoom
	msgbox MauvilleCity_GameCorner_Text_RegularWon, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_UNCOMMON_TOKEN, 2
	msgbox MauvilleCity_GameCorner_Text_RegularHighRollerAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, MauvilleCity_GameCorner_EventScript_RegularHighRollerAccepted
	goto_if_eq VAR_RESULT, NO, MauvilleCity_GameCorner_EventScript_RegularHighRollerDeclined
	end

MauvilleCity_GameCorner_EventScript_RegularLost::
	msgbox MauvilleCity_GameCorner_Text_RegularLost, MSGBOX_DEFAULT
	msgbox MauvilleCity_GameCorner_Text_RegularHighRollerAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, MauvilleCity_GameCorner_EventScript_RegularHighRollerAccepted
	goto_if_eq VAR_RESULT, NO, MauvilleCity_GameCorner_EventScript_RegularHighRollerDeclined
	end

MauvilleCity_GameCorner_EventScript_RegularHighRollerAccepted::
	msgbox MauvilleCity_GameCorner_Text_RegularHighRollerAccepted, MSGBOX_DEFAULT
	setvar VAR_MAUVILLE_WAGER_QUEST, 4
	release
	end

MauvilleCity_GameCorner_EventScript_RegularHighRollerDeclined::
	msgbox MauvilleCity_GameCorner_Text_RegularHighRollerDeclined, MSGBOX_DEFAULT
	setvar VAR_MAUVILLE_WAGER_QUEST, 6
	release
	end

MauvilleCity_GameCorner_EventScript_RegularHighRollerPending::
	msgbox MauvilleCity_GameCorner_Text_RegularHighRollerPending, MSGBOX_DEFAULT
	release
	end

MauvilleCity_GameCorner_EventScript_RegularNoRoom::
	msgbox MauvilleCity_GameCorner_Text_RegularNoRoom, MSGBOX_DEFAULT
	release
	end

MauvilleCity_GameCorner_EventScript_RegularDone::
	msgbox MauvilleCity_GameCorner_Text_RegularDone, MSGBOX_DEFAULT
	release
	end

@ ROLLO the high roller, by the roulette at (16,6). Beat 2 of
@ the bet: a straight trainer battle, started by talking to him.
@ A loss whites out as normal and the var stays 4, so talking
@ to him again re-offers the battle.
MauvilleCity_GameCorner_EventScript_HighRoller::
	lock
	faceplayer
	goto_if_eq VAR_MAUVILLE_WAGER_QUEST, 6, MauvilleCity_GameCorner_EventScript_HighRollerDone
	goto_if_eq VAR_MAUVILLE_WAGER_QUEST, 5, MauvilleCity_GameCorner_EventScript_HighRollerCollect
	goto_if_eq VAR_MAUVILLE_WAGER_QUEST, 4, MauvilleCity_GameCorner_EventScript_HighRollerBattle
	msgbox MauvilleCity_GameCorner_Text_HighRollerWaiting, MSGBOX_DEFAULT
	release
	end

MauvilleCity_GameCorner_EventScript_HighRollerBattle::
	lockall
	playse SE_PIN
	applymovement LOCALID_MAUVILLE_GAME_CORNER_HIGH_ROLLER, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox MauvilleCity_GameCorner_Text_HighRollerIntro, MSGBOX_DEFAULT
	closemessage
	setvar VAR_LAST_TALKED, LOCALID_MAUVILLE_GAME_CORNER_HIGH_ROLLER
	trainerbattle_object LOCALID_MAUVILLE_GAME_CORNER_HIGH_ROLLER, TRAINER_HIGH_ROLLER, MauvilleCity_GameCorner_Text_HighRollerBattleIntro, MauvilleCity_GameCorner_Text_HighRollerDefeat
	msgbox MauvilleCity_GameCorner_Text_HighRollerWon, MSGBOX_DEFAULT
	closemessage
	checkitemspace ITEM_COMMON_TOKEN, 2
	goto_if_eq VAR_RESULT, FALSE, MauvilleCity_GameCorner_EventScript_HighRollerNoRoom
	giveitem ITEM_COMMON_TOKEN, 2
	setvar VAR_MAUVILLE_WAGER_QUEST, 6
	releaseall
	end

MauvilleCity_GameCorner_EventScript_HighRollerNoRoom::
	setvar VAR_MAUVILLE_WAGER_QUEST, 5
	msgbox MauvilleCity_GameCorner_Text_HighRollerNoRoom, MSGBOX_DEFAULT
	releaseall
	end

MauvilleCity_GameCorner_EventScript_HighRollerCollect::
	checkitemspace ITEM_COMMON_TOKEN, 2
	goto_if_eq VAR_RESULT, FALSE, MauvilleCity_GameCorner_EventScript_HighRollerCollectNoRoom
	msgbox MauvilleCity_GameCorner_Text_HighRollerWon, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_COMMON_TOKEN, 2
	setvar VAR_MAUVILLE_WAGER_QUEST, 6
	release
	end

MauvilleCity_GameCorner_EventScript_HighRollerCollectNoRoom::
	msgbox MauvilleCity_GameCorner_Text_HighRollerNoRoom, MSGBOX_DEFAULT
	release
	end

MauvilleCity_GameCorner_EventScript_HighRollerDone::
	msgbox MauvilleCity_GameCorner_Text_HighRollerDone, MSGBOX_DEFAULT
	release
	end

@ ---------------------------------------------------------------------
@ QUEST 3 - THE NEW MACHINE (Game Corner half)
@ Eavesdrop: a coord trigger at (17,7), by the roulette tables.
@ The player overhears JO and PAT. The Eclipse thread, kept
@ subtle: a black and purple machine, "for a buyer", that
@ hatches anything. Neither fitter knows what that means.
@ ---------------------------------------------------------------------
MauvilleCity_GameCorner_EventScript_Eavesdrop::
	goto_if_ne VAR_MAUVILLE_MACHINE_QUEST, 1, MauvilleCity_GameCorner_EventScript_EavesdropDone
	lockall
	@ Blue-screen fix: the fitters stand far from the entry
	@ warp, so force-spawn them before any movement.
	addobject LOCALID_MAUVILLE_GAME_CORNER_FITTER_JO
	addobject LOCALID_MAUVILLE_GAME_CORNER_FITTER_PAT
	applymovement LOCALID_MAUVILLE_GAME_CORNER_FITTER_JO, Common_Movement_FaceRight
	applymovement LOCALID_MAUVILLE_GAME_CORNER_FITTER_PAT, Common_Movement_FaceLeft
	waitmovement 0
	playse SE_PIN
	applymovement LOCALID_MAUVILLE_GAME_CORNER_FITTER_PAT, Common_Movement_ExclamationMark
	waitmovement 0
	msgbox MauvilleCity_GameCorner_Text_FitterPatColours, MSGBOX_DEFAULT
	msgbox MauvilleCity_GameCorner_Text_FitterJoBuyer, MSGBOX_DEFAULT
	msgbox MauvilleCity_GameCorner_Text_FitterPatHatches, MSGBOX_DEFAULT
	msgbox MauvilleCity_GameCorner_Text_FitterJoOrder, MSGBOX_DEFAULT
	applymovement LOCALID_MAUVILLE_GAME_CORNER_FITTER_JO, Common_Movement_FaceUp
	applymovement LOCALID_MAUVILLE_GAME_CORNER_FITTER_PAT, Common_Movement_FaceUp
	waitmovement 0
	setvar VAR_MAUVILLE_MACHINE_QUEST, 2
	releaseall
	end

MauvilleCity_GameCorner_EventScript_EavesdropDone::
	end

@ Fitters leave: an OnFrame cutscene, gated on the machine var
@ being 3 (KIP has sent the player back inside to watch). It
@ sets the var to 4 at the end, so the entry stops matching --
@ one-shot by the quest var itself. The fitters walk out one
@ after the other (sequential, so they never collide on the
@ same tile) and are hidden by flags so they stay gone.
@ BRICK stays behind to guard the empty site.
MauvilleCity_GameCorner_EventScript_FittersLeave::
	lockall
	addobject LOCALID_MAUVILLE_GAME_CORNER_FITTER_JO
	addobject LOCALID_MAUVILLE_GAME_CORNER_FITTER_PAT
	addobject LOCALID_MAUVILLE_GAME_CORNER_FOREMAN
	applymovement LOCALID_MAUVILLE_GAME_CORNER_FITTER_JO, Common_Movement_FaceDown
	applymovement LOCALID_MAUVILLE_GAME_CORNER_FITTER_PAT, Common_Movement_FaceDown
	waitmovement 0
	delay 20
	applymovement LOCALID_MAUVILLE_GAME_CORNER_FITTER_JO, MauvilleCity_GameCorner_Movement_FitterJoLeave
	waitmovement 0
	removeobject LOCALID_MAUVILLE_GAME_CORNER_FITTER_JO
	setflag FLAG_HIDE_MAUVILLE_GAME_CORNER_FITTER_JO
	applymovement LOCALID_MAUVILLE_GAME_CORNER_FITTER_PAT, MauvilleCity_GameCorner_Movement_FitterPatLeave
	waitmovement 0
	removeobject LOCALID_MAUVILLE_GAME_CORNER_FITTER_PAT
	setflag FLAG_HIDE_MAUVILLE_GAME_CORNER_FITTER_PAT
	applymovement LOCALID_MAUVILLE_GAME_CORNER_FOREMAN, Common_Movement_FaceDown
	waitmovement 0
	msgbox MauvilleCity_GameCorner_Text_ForemanLeave, MSGBOX_DEFAULT
	msgbox MauvilleCity_GameCorner_Text_FittersGoneHint, MSGBOX_DEFAULT
	setvar VAR_MAUVILLE_MACHINE_QUEST, 4
	releaseall
	end

MauvilleCity_GameCorner_Movement_FitterJoLeave:
	walk_fast_left
	walk_fast_left
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	step_end

MauvilleCity_GameCorner_Movement_FitterPatLeave:
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_down
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	step_end

@ Docket: a coord trigger at (19,3), where the fitters worked.
@ The trigger only acts once they have left (var 4). The label
@ is signed "B." -- a plant, not an answer.
MauvilleCity_GameCorner_EventScript_Docket::
	goto_if_ne VAR_MAUVILLE_MACHINE_QUEST, 4, MauvilleCity_GameCorner_EventScript_DocketDone
	lock
	msgbox MauvilleCity_GameCorner_Text_Docket, MSGBOX_DEFAULT
	setvar VAR_MAUVILLE_MACHINE_QUEST, 5
	release
	end

MauvilleCity_GameCorner_EventScript_DocketDone::
	end

@ JO and PAT, the fitters. Talk lines change once they are
@ packing up (var 2-3); after they leave they are hidden.
MauvilleCity_GameCorner_EventScript_FitterJo::
	lock
	faceplayer
	goto_if_eq VAR_MAUVILLE_MACHINE_QUEST, 2, MauvilleCity_GameCorner_EventScript_FitterJoPacking
	goto_if_eq VAR_MAUVILLE_MACHINE_QUEST, 3, MauvilleCity_GameCorner_EventScript_FitterJoPacking
	msgbox MauvilleCity_GameCorner_Text_FitterJoWorking, MSGBOX_DEFAULT
	release
	end

MauvilleCity_GameCorner_EventScript_FitterJoPacking::
	msgbox MauvilleCity_GameCorner_Text_FitterJoPacking, MSGBOX_DEFAULT
	release
	end

MauvilleCity_GameCorner_EventScript_FitterPat::
	lock
	faceplayer
	goto_if_eq VAR_MAUVILLE_MACHINE_QUEST, 2, MauvilleCity_GameCorner_EventScript_FitterPatPacking
	goto_if_eq VAR_MAUVILLE_MACHINE_QUEST, 3, MauvilleCity_GameCorner_EventScript_FitterPatPacking
	msgbox MauvilleCity_GameCorner_Text_FitterPatWorking, MSGBOX_DEFAULT
	release
	end

MauvilleCity_GameCorner_EventScript_FitterPatPacking::
	msgbox MauvilleCity_GameCorner_Text_FitterPatPacking, MSGBOX_DEFAULT
	release
	end

@ BRICK the foreman. He guards the installation site and his
@ line changes once the fitters have left.
MauvilleCity_GameCorner_EventScript_Foreman::
	lock
	faceplayer
	goto_if_ge VAR_MAUVILLE_MACHINE_QUEST, 4, MauvilleCity_GameCorner_EventScript_ForemanAfter
	msgbox MauvilleCity_GameCorner_Text_ForemanKeepBack, MSGBOX_DEFAULT
	release
	end

MauvilleCity_GameCorner_EventScript_ForemanAfter::
	msgbox MauvilleCity_GameCorner_Text_ForemanAfter, MSGBOX_DEFAULT
	release
	end

@ --- Quest 1 text: The Game Corner Bet ---
MauvilleCity_GameCorner_Text_RegularOffer:
	.string "REGGIE: I'm REGGIE. I practically\n"
	.string "live in this GAME CORNER.\p"
	.string "One UNCOMMON TOKEN says you\n"
	.string "can't win your next TRAINER\p"
	.string "battle without losing a\n"
	.string "POKéMON.$"

MauvilleCity_GameCorner_Text_RegularAsk:
	.string "REGGIE: Well? One TOKEN says\n"
	.string "you'll lose one.$"

MauvilleCity_GameCorner_Text_RegularAccepted:
	.string "REGGIE: Ha! The TOKEN, then.\p"
	.string "Win clean, and I'll pay double.\n"
	.string "Lose one, and it's mine.$"

MauvilleCity_GameCorner_Text_RegularDecline:
	.string "REGGIE: No guts, no glory.\p"
	.string "Come back when you're feeling\n"
	.string "lucky.$"

MauvilleCity_GameCorner_Text_RegularNoToken:
	.string "REGGIE: A bet needs a TOKEN.\p"
	.string "Come back with an UNCOMMON\n"
	.string "TOKEN.$"

MauvilleCity_GameCorner_Text_RegularReminder:
	.string "REGGIE: The bet's on. Your next\n"
	.string "TRAINER battle.\p"
	.string "Win it clean, or the TOKEN's\n"
	.string "mine.$"

MauvilleCity_GameCorner_Text_RegularWon:
	.string "REGGIE: Well, I'll be... Not one\n"
	.string "fainted POKéMON. You win.\p"
	.string "A bet's a bet. Here's double.\n"
	.string "Two UNCOMMON TOKENS.$"

MauvilleCity_GameCorner_Text_RegularLost:
	.string "REGGIE: Told you. A POKéMON went\n"
	.string "down. Or you lost outright.\p"
	.string "The TOKEN's mine. Them's the\n"
	.string "rules.$"

MauvilleCity_GameCorner_Text_RegularHighRollerAsk:
	.string "REGGIE: My mate ROLLO saw that.\n"
	.string "He wants a battle with you.\p"
	.string "Beat him, and he'll pay you\n"
	.string "two COMMON TOKENS. You in?$"

MauvilleCity_GameCorner_Text_RegularHighRollerAccepted:
	.string "REGGIE: He's by the ROULETTE.\n"
	.string "The one in the fancy jacket.\p"
	.string "Go on, then.$"

MauvilleCity_GameCorner_Text_RegularHighRollerDeclined:
	.string "REGGIE: Ha! Smart. ROLLO's no\n"
	.string "joke.$"

MauvilleCity_GameCorner_Text_RegularHighRollerPending:
	.string "REGGIE: ROLLO's by the ROULETTE.\n"
	.string "Go on, then.$"

MauvilleCity_GameCorner_Text_RegularNoRoom:
	.string "REGGIE: Your Bag is full! Make\n"
	.string "some room first.$"

MauvilleCity_GameCorner_Text_RegularDone:
	.string "REGGIE: That was fun. But I only\n"
	.string "bet against a TRAINER once.$"

MauvilleCity_GameCorner_Text_HighRollerWaiting:
	.string "ROLLO: I'm waiting for a real\n"
	.string "challenger. REGGIE knows.$"

MauvilleCity_GameCorner_Text_HighRollerIntro:
	.string "ROLLO: So you're the TRAINER\n"
	.string "REGGIE's been on about.\p"
	.string "I don't bet on luck. I bet on\n"
	.string "winning. Let's see it.$"

MauvilleCity_GameCorner_Text_HighRollerBattleIntro:
	.string "ROLLO: I never lose. Ask the\n"
	.string "tables.$"

MauvilleCity_GameCorner_Text_HighRollerDefeat:
	.string "ROLLO: ...The tables were rigged.\n"
	.string "They must have been.$"

MauvilleCity_GameCorner_Text_HighRollerWon:
	.string "ROLLO: Hmph. A deal's a deal.\n"
	.string "Take the TOKENS.$"

MauvilleCity_GameCorner_Text_HighRollerNoRoom:
	.string "ROLLO: Your Bag's full. Come back\n"
	.string "when you can carry it.$"

MauvilleCity_GameCorner_Text_HighRollerDone:
	.string "ROLLO: You beat me once. I don't\n"
	.string "give rematches.$"

@ --- Quest 3 text (Game Corner half): The New Machine ---
MauvilleCity_GameCorner_Text_FitterPatColours:
	.string "PAT: Black and purple, too.\n"
	.string "Weird colours for a machine.$"

MauvilleCity_GameCorner_Text_FitterJoBuyer:
	.string "JO: The buyer wanted it that way.\n"
	.string "Don't ask. I stopped asking.$"

MauvilleCity_GameCorner_Text_FitterPatHatches:
	.string "PAT: A buyer? For a machine that\n"
	.string "hatches anything?$"

MauvilleCity_GameCorner_Text_FitterJoOrder:
	.string "JO: That's what the order says.\n"
	.string "Hatches anything.\p"
	.string "Don't ask me how.$"

MauvilleCity_GameCorner_Text_FitterJoWorking:
	.string "JO: We're working. Keep back.$"

MauvilleCity_GameCorner_Text_FitterJoPacking:
	.string "JO: We're packing up. Keep back.$"

MauvilleCity_GameCorner_Text_FitterPatWorking:
	.string "PAT: The foreman said keep back.$"

MauvilleCity_GameCorner_Text_FitterPatPacking:
	.string "PAT: We're packing up. Keep back.$"

MauvilleCity_GameCorner_Text_ForemanKeepBack:
	.string "BRICK: Keep back. We're working.$"

MauvilleCity_GameCorner_Text_ForemanAfter:
	.string "BRICK: They've gone. The machine\n"
	.string "comes next week.$"

MauvilleCity_GameCorner_Text_ForemanLeave:
	.string "BRICK: That's the lot. The machine\n"
	.string "comes next week.\p"
	.string "You. Keep back.$"

MauvilleCity_GameCorner_Text_FittersGoneHint:
	.string "The fitters are gone. Something\n"
	.string "small lies where they worked.$"

MauvilleCity_GameCorner_Text_Docket:
	.string "A docket, left on the floor.\p"
	.string "MAUVILLE GAME CORNER. One\n"
	.string "machine, black and purple.\p"
	.string "HOLD FOR COLLECTION. Signed:\n"
	.string "B.$"
