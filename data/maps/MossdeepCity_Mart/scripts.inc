MossdeepCity_Mart_MapScripts::
	.byte 0

MossdeepCity_Mart_EventScript_Clerk::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	dynmultipush MossdeepCity_Mart_Text_ClerkChoiceItems, 0
	dynmultipush MossdeepCity_Mart_Text_ClerkChoiceEggs, 1
	dynmultipush MossdeepCity_Mart_Text_ClerkChoiceLeave, 2
	dynmultistack 0, 3, FALSE, 3, 0, 0, DYN_MULTICHOICE_CB_NONE
	switch VAR_RESULT
	case 0, MossdeepCity_Mart_EventScript_ClerkShop
	case 1, MossdeepCity_Mart_EventScript_EggSeller
	case 2, MossdeepCity_Mart_EventScript_ClerkLeave
	case MULTI_B_PRESSED, MossdeepCity_Mart_EventScript_ClerkLeave
	end

MossdeepCity_Mart_EventScript_ClerkShop::
	pokemart MossdeepCity_Mart_Pokemart
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

MossdeepCity_Mart_EventScript_ClerkLeave::
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

MossdeepCity_Mart_Text_ClerkChoiceItems:
	.string "BUY ITEMS$"

MossdeepCity_Mart_Text_ClerkChoiceEggs:
	.string "BUY EGGS$"

MossdeepCity_Mart_Text_ClerkChoiceLeave:
	.string "LEAVE$"

	.align 2
MossdeepCity_Mart_Pokemart:
	.2byte ITEM_ULTRA_BALL
	.2byte ITEM_NET_BALL
	.2byte ITEM_DIVE_BALL
	.2byte ITEM_HYPER_POTION
	.2byte ITEM_FULL_HEAL
	.2byte ITEM_REVIVE
	.2byte ITEM_MAX_REPEL
	.2byte ITEM_X_ATTACK
	.2byte ITEM_X_DEFENSE
	pokemartlistend

MossdeepCity_Mart_EventScript_Woman::
	msgbox MossdeepCity_Mart_Text_ReviveIsFantastic, MSGBOX_NPC
	end

MossdeepCity_Mart_EventScript_Boy::
	msgbox MossdeepCity_Mart_Text_MaxRepelLastsLongest, MSGBOX_NPC
	end

MossdeepCity_Mart_EventScript_Sailor::
	msgbox MossdeepCity_Mart_Text_NetAndDiveBallsRare, MSGBOX_NPC
	end

MossdeepCity_Mart_Text_ReviveIsFantastic:
	.string "REVIVE is fantastic!\p"
	.string "Give it to a fainted POKéMON,\n"
	.string "and the POKéMON will arise.\p"
	.string "But be careful, REVIVE doesn't restore\n"
	.string "the used-up PP of moves.$"

MossdeepCity_Mart_Text_MaxRepelLastsLongest:
	.string "MAX REPEL keeps all weak POKéMON away.\p"
	.string "Out of all the REPEL sprays, it lasts\n"
	.string "the longest.$"

MossdeepCity_Mart_Text_NetAndDiveBallsRare:
	.string "The NET and DIVE BALLS are rare POKé\n"
	.string "BALLS that are only made in MOSSDEEP.\p"
	.string "A NET BALL is effective against\n"
	.string "BUG-type and WATER-type POKéMON.\p"
	.string "A DIVE BALL works best on POKéMON\n"
	.string "at the bottom of the sea.$"

@ Mart Egg Seller — MONEY for Pokemon (Brodie decided 3 Dec 2026: money for Mart, tokens for gacha).
@ Eggs are labelled by final evolution and walk to hatch (giveegg, NOT givemon).
@ Stock: pool of 9, one random egg per tier (1 Common + 1 Uncommon + 1 Rare),
@ plus a 1-in-20 super-rare Rotom egg. Stock is rolled ONCE PER DAY (RTC day count
@ via the GetLocalDayCount special) and saved in persistent vars, so talking to the
@ clerk again the same day shows the same 3 eggs; it only changes when the day does.
@ VAR_MOSSDEEP_EGG_STOCK_DAY = day the stock was rolled for; VAR_MOSSDEEP_EGG_COMMON /
@ VAR_MOSSDEEP_EGG_UNCOMMON / VAR_MOSSDEEP_EGG_RARE = today's picks (0-2 per tier);
@ VAR_MOSSDEEP_EGG_SUPER = 1 if the Rotom egg is in stock today (1-in-20 roll), else 0.
@ The list is a scrolling dynmultichoice (same pattern as the Move Relearner):
@ pick an egg from the list, confirm Yes/No, then the existing buy checks run.
@ One egg per talk — buying, declining, or cancelling ends the talk.
@ Saying No to a confirm goes back to the list so another egg can be picked.
MossdeepCity_Mart_EventScript_EggSeller::
	lock
	faceplayer
	showmoneybox 0, 0
	specialvar VAR_RESULT, GetLocalDayCount
	goto_if_eq VAR_RESULT, VAR_MOSSDEEP_EGG_STOCK_DAY, MossdeepCity_Mart_EventScript_EggSellerList
	@ New day — roll fresh stock and save it in the persistent vars.
	copyvar VAR_MOSSDEEP_EGG_STOCK_DAY, VAR_RESULT
	random 20
	goto_if_eq VAR_RESULT, 0, MossdeepCity_Mart_EventScript_EggSellerRollRotom
	setvar VAR_MOSSDEEP_EGG_SUPER, 0
	goto MossdeepCity_Mart_EventScript_EggSellerRollTiers
	end

MossdeepCity_Mart_EventScript_EggSellerRollRotom::
	setvar VAR_MOSSDEEP_EGG_SUPER, 1
MossdeepCity_Mart_EventScript_EggSellerRollTiers::
	random 3
	copyvar VAR_MOSSDEEP_EGG_COMMON, VAR_RESULT
	random 3
	copyvar VAR_MOSSDEEP_EGG_UNCOMMON, VAR_RESULT
	random 3
	copyvar VAR_MOSSDEEP_EGG_RARE, VAR_RESULT
	msgbox MossdeepCity_Mart_Text_EggSellerIntro, MSGBOX_DEFAULT
	goto MossdeepCity_Mart_EventScript_EggSellerList
	end

@ Push the picked Common egg (slot 0), then the picked Uncommon (slot 1),
@ then the picked Rare (slot 2), then Rotom (slot 3) if the roll hit, then CANCEL (slot 4).
MossdeepCity_Mart_EventScript_EggSellerList::
	goto_if_eq VAR_MOSSDEEP_EGG_COMMON, 0, MossdeepCity_Mart_EventScript_EggSellerListCommonRaichu
	goto_if_eq VAR_MOSSDEEP_EGG_COMMON, 1, MossdeepCity_Mart_EventScript_EggSellerListCommonAmpharos
	dynmultipush MossdeepCity_Mart_Text_EggListLeafeon, 0
	goto MossdeepCity_Mart_EventScript_EggSellerListUncommon
	end

MossdeepCity_Mart_EventScript_EggSellerListCommonRaichu::
	dynmultipush MossdeepCity_Mart_Text_EggListRaichu, 0
	goto MossdeepCity_Mart_EventScript_EggSellerListUncommon
	end

MossdeepCity_Mart_EventScript_EggSellerListCommonAmpharos::
	dynmultipush MossdeepCity_Mart_Text_EggListAmpharos, 0
	goto MossdeepCity_Mart_EventScript_EggSellerListUncommon
	end

MossdeepCity_Mart_EventScript_EggSellerListUncommon::
	goto_if_eq VAR_MOSSDEEP_EGG_UNCOMMON, 0, MossdeepCity_Mart_EventScript_EggSellerListUncommonManectric
	goto_if_eq VAR_MOSSDEEP_EGG_UNCOMMON, 1, MossdeepCity_Mart_EventScript_EggSellerListUncommonRoserade
	dynmultipush MossdeepCity_Mart_Text_EggListLuxray, 1
	goto MossdeepCity_Mart_EventScript_EggSellerListRare
	end

MossdeepCity_Mart_EventScript_EggSellerListUncommonManectric::
	dynmultipush MossdeepCity_Mart_Text_EggListManectric, 1
	goto MossdeepCity_Mart_EventScript_EggSellerListRare
	end

MossdeepCity_Mart_EventScript_EggSellerListUncommonRoserade::
	dynmultipush MossdeepCity_Mart_Text_EggListRoserade, 1
	goto MossdeepCity_Mart_EventScript_EggSellerListRare
	end

MossdeepCity_Mart_EventScript_EggSellerListRare::
	goto_if_eq VAR_MOSSDEEP_EGG_RARE, 0, MossdeepCity_Mart_EventScript_EggSellerListRareMagnezone
	goto_if_eq VAR_MOSSDEEP_EGG_RARE, 1, MossdeepCity_Mart_EventScript_EggSellerListRareElectivire
	dynmultipush MossdeepCity_Mart_Text_EggListTorterra, 2
	goto MossdeepCity_Mart_EventScript_EggSellerListRotom
	end

MossdeepCity_Mart_EventScript_EggSellerListRareMagnezone::
	dynmultipush MossdeepCity_Mart_Text_EggListMagnezone, 2
	goto MossdeepCity_Mart_EventScript_EggSellerListRotom
	end

MossdeepCity_Mart_EventScript_EggSellerListRareElectivire::
	dynmultipush MossdeepCity_Mart_Text_EggListElectivire, 2
	goto MossdeepCity_Mart_EventScript_EggSellerListRotom
	end

MossdeepCity_Mart_EventScript_EggSellerListRotom::
	goto_if_eq VAR_MOSSDEEP_EGG_SUPER, 1, MossdeepCity_Mart_EventScript_EggSellerListRotomPush
	goto MossdeepCity_Mart_EventScript_EggSellerListNoRotom
	end

MossdeepCity_Mart_EventScript_EggSellerListRotomPush::
	dynmultipush MossdeepCity_Mart_Text_EggListRotom, 3
MossdeepCity_Mart_EventScript_EggSellerListNoRotom::
	dynmultipush MossdeepCity_Mart_Text_EggListCancel, 4
	dynmultistack 0, 3, FALSE, 3, 0, 0, DYN_MULTICHOICE_CB_NONE
	switch VAR_RESULT
	case 0, MossdeepCity_Mart_EventScript_EggSellerCommonPick
	case 1, MossdeepCity_Mart_EventScript_EggSellerUncommonPick
	case 2, MossdeepCity_Mart_EventScript_EggSellerRarePick
	case 3, MossdeepCity_Mart_EventScript_EggSellerRotom
	case 4, MossdeepCity_Mart_EventScript_EggSellerDecline
	case MULTI_B_PRESSED, MossdeepCity_Mart_EventScript_EggSellerDecline
	end

@ Slot 0/1/2 is whichever egg of that tier was picked this talk.
MossdeepCity_Mart_EventScript_EggSellerCommonPick::
	goto_if_eq VAR_MOSSDEEP_EGG_COMMON, 0, MossdeepCity_Mart_EventScript_EggSellerRaichu
	goto_if_eq VAR_MOSSDEEP_EGG_COMMON, 1, MossdeepCity_Mart_EventScript_EggSellerAmpharos
	goto MossdeepCity_Mart_EventScript_EggSellerLeafeon
	end

MossdeepCity_Mart_EventScript_EggSellerUncommonPick::
	goto_if_eq VAR_MOSSDEEP_EGG_UNCOMMON, 0, MossdeepCity_Mart_EventScript_EggSellerManectric
	goto_if_eq VAR_MOSSDEEP_EGG_UNCOMMON, 1, MossdeepCity_Mart_EventScript_EggSellerRoserade
	goto MossdeepCity_Mart_EventScript_EggSellerLuxray
	end

MossdeepCity_Mart_EventScript_EggSellerRarePick::
	goto_if_eq VAR_MOSSDEEP_EGG_RARE, 0, MossdeepCity_Mart_EventScript_EggSellerMagnezone
	goto_if_eq VAR_MOSSDEEP_EGG_RARE, 1, MossdeepCity_Mart_EventScript_EggSellerElectivire
	goto MossdeepCity_Mart_EventScript_EggSellerTorterra
	end

MossdeepCity_Mart_EventScript_EggSellerRotom::
	msgbox MossdeepCity_Mart_Text_EggSellerRotom, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MossdeepCity_Mart_EventScript_EggSellerList
	goto MossdeepCity_Mart_EventScript_BuyRotomEgg
	end

MossdeepCity_Mart_EventScript_EggSellerRaichu::
	msgbox MossdeepCity_Mart_Text_EggSellerRaichu, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MossdeepCity_Mart_EventScript_EggSellerList
	goto MossdeepCity_Mart_EventScript_BuyRaichuEgg
	end

MossdeepCity_Mart_EventScript_EggSellerManectric::
	msgbox MossdeepCity_Mart_Text_EggSellerManectric, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MossdeepCity_Mart_EventScript_EggSellerList
	goto MossdeepCity_Mart_EventScript_BuyManectricEgg
	end

MossdeepCity_Mart_EventScript_EggSellerMagnezone::
	msgbox MossdeepCity_Mart_Text_EggSellerMagnezone, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MossdeepCity_Mart_EventScript_EggSellerList
	goto MossdeepCity_Mart_EventScript_BuyMagnezoneEgg
	end

MossdeepCity_Mart_EventScript_EggSellerAmpharos::
	msgbox MossdeepCity_Mart_Text_EggSellerAmpharos, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MossdeepCity_Mart_EventScript_EggSellerList
	goto MossdeepCity_Mart_EventScript_BuyAmpharosEgg
	end

MossdeepCity_Mart_EventScript_EggSellerLeafeon::
	msgbox MossdeepCity_Mart_Text_EggSellerLeafeon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MossdeepCity_Mart_EventScript_EggSellerList
	goto MossdeepCity_Mart_EventScript_BuyLeafeonEgg
	end

MossdeepCity_Mart_EventScript_EggSellerRoserade::
	msgbox MossdeepCity_Mart_Text_EggSellerRoserade, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MossdeepCity_Mart_EventScript_EggSellerList
	goto MossdeepCity_Mart_EventScript_BuyRoseradeEgg
	end

MossdeepCity_Mart_EventScript_EggSellerLuxray::
	msgbox MossdeepCity_Mart_Text_EggSellerLuxray, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MossdeepCity_Mart_EventScript_EggSellerList
	goto MossdeepCity_Mart_EventScript_BuyLuxrayEgg
	end

MossdeepCity_Mart_EventScript_EggSellerElectivire::
	msgbox MossdeepCity_Mart_Text_EggSellerElectivire, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MossdeepCity_Mart_EventScript_EggSellerList
	goto MossdeepCity_Mart_EventScript_BuyElectivireEgg
	end

MossdeepCity_Mart_EventScript_EggSellerTorterra::
	msgbox MossdeepCity_Mart_Text_EggSellerTorterra, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MossdeepCity_Mart_EventScript_EggSellerList
	goto MossdeepCity_Mart_EventScript_BuyTorterraEgg
	end

MossdeepCity_Mart_EventScript_BuyRotomEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, MossdeepCity_Mart_EventScript_EggSellerNoRoom
	checkmoney 10000
	goto_if_eq VAR_RESULT, FALSE, MossdeepCity_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 10000
	updatemoneybox
	msgbox MossdeepCity_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message MossdeepCity_Mart_Text_ReceivedRotomEgg
	waitfanfare
	giveegg SPECIES_ROTOM
	goto MossdeepCity_Mart_EventScript_EggSellerEnd
	end

MossdeepCity_Mart_EventScript_BuyRaichuEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, MossdeepCity_Mart_EventScript_EggSellerNoRoom
	checkmoney 500
	goto_if_eq VAR_RESULT, FALSE, MossdeepCity_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 500
	updatemoneybox
	msgbox MossdeepCity_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message MossdeepCity_Mart_Text_ReceivedRaichuEgg
	waitfanfare
	giveegg SPECIES_PIKACHU
	goto MossdeepCity_Mart_EventScript_EggSellerEnd
	end

MossdeepCity_Mart_EventScript_BuyManectricEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, MossdeepCity_Mart_EventScript_EggSellerNoRoom
	checkmoney 1500
	goto_if_eq VAR_RESULT, FALSE, MossdeepCity_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 1500
	updatemoneybox
	msgbox MossdeepCity_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message MossdeepCity_Mart_Text_ReceivedManectricEgg
	waitfanfare
	giveegg SPECIES_ELECTRIKE
	goto MossdeepCity_Mart_EventScript_EggSellerEnd
	end

MossdeepCity_Mart_EventScript_BuyMagnezoneEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, MossdeepCity_Mart_EventScript_EggSellerNoRoom
	checkmoney 3000
	goto_if_eq VAR_RESULT, FALSE, MossdeepCity_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 3000
	updatemoneybox
	msgbox MossdeepCity_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message MossdeepCity_Mart_Text_ReceivedMagnezoneEgg
	waitfanfare
	giveegg SPECIES_MAGNETON
	goto MossdeepCity_Mart_EventScript_EggSellerEnd
	end

MossdeepCity_Mart_EventScript_BuyAmpharosEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, MossdeepCity_Mart_EventScript_EggSellerNoRoom
	checkmoney 500
	goto_if_eq VAR_RESULT, FALSE, MossdeepCity_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 500
	updatemoneybox
	msgbox MossdeepCity_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message MossdeepCity_Mart_Text_ReceivedAmpharosEgg
	waitfanfare
	giveegg SPECIES_MAREEP
	goto MossdeepCity_Mart_EventScript_EggSellerEnd
	end

MossdeepCity_Mart_EventScript_BuyLeafeonEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, MossdeepCity_Mart_EventScript_EggSellerNoRoom
	checkmoney 500
	goto_if_eq VAR_RESULT, FALSE, MossdeepCity_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 500
	updatemoneybox
	msgbox MossdeepCity_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message MossdeepCity_Mart_Text_ReceivedLeafeonEgg
	waitfanfare
	giveegg SPECIES_EEVEE
	goto MossdeepCity_Mart_EventScript_EggSellerEnd
	end

MossdeepCity_Mart_EventScript_BuyRoseradeEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, MossdeepCity_Mart_EventScript_EggSellerNoRoom
	checkmoney 1500
	goto_if_eq VAR_RESULT, FALSE, MossdeepCity_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 1500
	updatemoneybox
	msgbox MossdeepCity_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message MossdeepCity_Mart_Text_ReceivedRoseradeEgg
	waitfanfare
	giveegg SPECIES_ROSELIA
	goto MossdeepCity_Mart_EventScript_EggSellerEnd
	end

MossdeepCity_Mart_EventScript_BuyLuxrayEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, MossdeepCity_Mart_EventScript_EggSellerNoRoom
	checkmoney 1500
	goto_if_eq VAR_RESULT, FALSE, MossdeepCity_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 1500
	updatemoneybox
	msgbox MossdeepCity_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message MossdeepCity_Mart_Text_ReceivedLuxrayEgg
	waitfanfare
	giveegg SPECIES_SHINX
	goto MossdeepCity_Mart_EventScript_EggSellerEnd
	end

MossdeepCity_Mart_EventScript_BuyElectivireEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, MossdeepCity_Mart_EventScript_EggSellerNoRoom
	checkmoney 3000
	goto_if_eq VAR_RESULT, FALSE, MossdeepCity_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 3000
	updatemoneybox
	msgbox MossdeepCity_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message MossdeepCity_Mart_Text_ReceivedElectivireEgg
	waitfanfare
	giveegg SPECIES_ELECTABUZZ
	goto MossdeepCity_Mart_EventScript_EggSellerEnd
	end

MossdeepCity_Mart_EventScript_BuyTorterraEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, MossdeepCity_Mart_EventScript_EggSellerNoRoom
	checkmoney 3000
	goto_if_eq VAR_RESULT, FALSE, MossdeepCity_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 3000
	updatemoneybox
	msgbox MossdeepCity_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message MossdeepCity_Mart_Text_ReceivedTorterraEgg
	waitfanfare
	giveegg SPECIES_TURTWIG
	goto MossdeepCity_Mart_EventScript_EggSellerEnd
	end

MossdeepCity_Mart_EventScript_EggSellerDecline::
	msgbox MossdeepCity_Mart_Text_EggSellerDecline, MSGBOX_DEFAULT
	goto MossdeepCity_Mart_EventScript_EggSellerEnd
	end

MossdeepCity_Mart_EventScript_EggSellerNoMoney::
	msgbox MossdeepCity_Mart_Text_EggSellerNoMoney, MSGBOX_DEFAULT
	goto MossdeepCity_Mart_EventScript_EggSellerEnd
	end

MossdeepCity_Mart_EventScript_EggSellerNoRoom::
	msgbox MossdeepCity_Mart_Text_EggSellerNoRoom, MSGBOX_DEFAULT
	goto MossdeepCity_Mart_EventScript_EggSellerEnd
	end

MossdeepCity_Mart_EventScript_EggSellerEnd::
	hidemoneybox
	release
	end

MossdeepCity_Mart_Text_EggSellerIntro:
	.string "Welcome! I sell POKéMON EGGS here.\n"
	.string "They're labelled by what they hatch into.\p"
	.string "The eggs need walking to hatch.\n"
	.string "Take a look at what I have today!$"

@ Scrolling egg list entries (one line each — the price is part of the entry).
MossdeepCity_Mart_Text_EggListRaichu:
	.string "RAICHU EGG ¥500$"

MossdeepCity_Mart_Text_EggListAmpharos:
	.string "AMPHAROS EGG ¥500$"

MossdeepCity_Mart_Text_EggListLeafeon:
	.string "LEAFEON EGG ¥500$"

MossdeepCity_Mart_Text_EggListManectric:
	.string "MANECTRIC EGG ¥1,500$"

MossdeepCity_Mart_Text_EggListRoserade:
	.string "ROSERADE EGG ¥1,500$"

MossdeepCity_Mart_Text_EggListLuxray:
	.string "LUXRAY EGG ¥1,500$"

MossdeepCity_Mart_Text_EggListMagnezone:
	.string "MAGNEZONE EGG ¥3,000$"

MossdeepCity_Mart_Text_EggListElectivire:
	.string "ELECTIVIRE EGG ¥3,000$"

MossdeepCity_Mart_Text_EggListTorterra:
	.string "TORTERRA EGG ¥3,000$"

MossdeepCity_Mart_Text_EggListRotom:
	.string "ROTOM EGG ¥10,000$"

MossdeepCity_Mart_Text_EggListCancel:
	.string "CANCEL$"

MossdeepCity_Mart_Text_EggSellerRotom:
	.string "Wait... a ROTOM EGG - ¥10,000!\n"
	.string "It hatches into a ROTOM. Want it?$"

MossdeepCity_Mart_Text_EggSellerRaichu:
	.string "A RAICHU EGG - ¥500.\n"
	.string "It hatches into a PIKACHU. Want it?$"

MossdeepCity_Mart_Text_EggSellerManectric:
	.string "A MANECTRIC EGG - ¥1,500.\n"
	.string "It hatches into an ELECTRIKE. Want it?$"

MossdeepCity_Mart_Text_EggSellerMagnezone:
	.string "A MAGNEZONE EGG - ¥3,000.\n"
	.string "It hatches into a MAGNETON. Want it?$"

MossdeepCity_Mart_Text_EggSellerAmpharos:
	.string "An AMPHAROS EGG - ¥500.\n"
	.string "It hatches into a MAREEP. Want it?$"

MossdeepCity_Mart_Text_EggSellerLeafeon:
	.string "A LEAFEON EGG - ¥500.\n"
	.string "It hatches into an EEVEE. Want it?$"

MossdeepCity_Mart_Text_EggSellerRoserade:
	.string "A ROSERADE EGG - ¥1,500.\n"
	.string "It hatches into a ROSELIA. Want it?$"

MossdeepCity_Mart_Text_EggSellerLuxray:
	.string "A LUXRAY EGG - ¥1,500.\n"
	.string "It hatches into a SHINX. Want it?$"

MossdeepCity_Mart_Text_EggSellerElectivire:
	.string "An ELECTIVIRE EGG - ¥3,000.\n"
	.string "It hatches into an ELECTABUZZ. Want it?$"

MossdeepCity_Mart_Text_EggSellerTorterra:
	.string "A TORTERRA EGG - ¥3,000.\n"
	.string "It hatches into a TURTWIG. Want it?$"

MossdeepCity_Mart_Text_EggSellerBought:
	.string "Pleasure doing business!\n"
	.string "Walk plenty and it'll hatch soon.$"

MossdeepCity_Mart_Text_EggSellerDecline:
	.string "No worries! Come back anytime\n"
	.string "if you change your mind.$"

MossdeepCity_Mart_Text_EggSellerNoMoney:
	.string "You don't have enough money\n"
	.string "for that egg.$"

MossdeepCity_Mart_Text_EggSellerNoRoom:
	.string "Your party is full!\n"
	.string "Make room and come back.$"

MossdeepCity_Mart_Text_ReceivedRotomEgg:
	.string "{PLAYER} received the ROTOM EGG!$"

MossdeepCity_Mart_Text_ReceivedRaichuEgg:
	.string "{PLAYER} received the RAICHU EGG!$"

MossdeepCity_Mart_Text_ReceivedManectricEgg:
	.string "{PLAYER} received the MANECTRIC EGG!$"

MossdeepCity_Mart_Text_ReceivedMagnezoneEgg:
	.string "{PLAYER} received the MAGNEZONE EGG!$"

MossdeepCity_Mart_Text_ReceivedAmpharosEgg:
	.string "{PLAYER} received the AMPHAROS EGG!$"

MossdeepCity_Mart_Text_ReceivedLeafeonEgg:
	.string "{PLAYER} received the LEAFEON EGG!$"

MossdeepCity_Mart_Text_ReceivedRoseradeEgg:
	.string "{PLAYER} received the ROSERADE EGG!$"

MossdeepCity_Mart_Text_ReceivedLuxrayEgg:
	.string "{PLAYER} received the LUXRAY EGG!$"

MossdeepCity_Mart_Text_ReceivedElectivireEgg:
	.string "{PLAYER} received the ELECTIVIRE EGG!$"

MossdeepCity_Mart_Text_ReceivedTorterraEgg:
	.string "{PLAYER} received the TORTERRA EGG!$"
