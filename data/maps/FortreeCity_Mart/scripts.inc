FortreeCity_Mart_MapScripts::
	.byte 0

FortreeCity_Mart_EventScript_Clerk::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	dynmultipush FortreeCity_Mart_Text_ClerkChoiceItems, 0
	dynmultipush FortreeCity_Mart_Text_ClerkChoiceEggs, 1
	dynmultipush FortreeCity_Mart_Text_ClerkChoiceLeave, 2
	dynmultistack 0, 3, FALSE, 3, 0, 0, DYN_MULTICHOICE_CB_NONE
	switch VAR_RESULT
	case 0, FortreeCity_Mart_EventScript_ClerkShop
	case 1, FortreeCity_Mart_EventScript_EggSeller
	case 2, FortreeCity_Mart_EventScript_ClerkLeave
	case MULTI_B_PRESSED, FortreeCity_Mart_EventScript_ClerkLeave
	end

FortreeCity_Mart_EventScript_ClerkShop::
	pokemart FortreeCity_Mart_Pokemart
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

FortreeCity_Mart_EventScript_ClerkLeave::
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

FortreeCity_Mart_Text_ClerkChoiceItems:
	.string "BUY ITEMS$"

FortreeCity_Mart_Text_ClerkChoiceEggs:
	.string "BUY EGGS$"

FortreeCity_Mart_Text_ClerkChoiceLeave:
	.string "LEAVE$"

	.align 2
FortreeCity_Mart_Pokemart:
	.2byte ITEM_GREAT_BALL
	.2byte ITEM_ULTRA_BALL
	.2byte ITEM_SUPER_POTION
	.2byte ITEM_HYPER_POTION
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_AWAKENING
	.2byte ITEM_REVIVE
	.2byte ITEM_SUPER_REPEL
	.2byte ITEM_WOOD_MAIL
	pokemartlistend

FortreeCity_Mart_EventScript_Woman::
	msgbox FortreeCity_Mart_Text_SuperRepelBetter, MSGBOX_NPC
	end

FortreeCity_Mart_EventScript_Girl::
	msgbox FortreeCity_Mart_Text_StockUpOnItems, MSGBOX_NPC
	end

FortreeCity_Mart_EventScript_Boy::
	msgbox FortreeCity_Mart_Text_RareCandyMakesMonGrow, MSGBOX_NPC
	end

FortreeCity_Mart_Text_SuperRepelBetter:
	.string "SUPER REPEL lasts a long time,\n"
	.string "and it gets the job done.\p"
	.string "It's much better than an ordinary\n"
	.string "REPEL.$"

FortreeCity_Mart_Text_StockUpOnItems:
	.string "I always stock up on more items than\n"
	.string "I'm sure I'll need.\p"
	.string "You never know what might happen.\n"
	.string "Better to be safe than sorry!$"

FortreeCity_Mart_Text_RareCandyMakesMonGrow:
	.string "A RARE CANDY makes a POKéMON grow\n"
	.string "immediately by one level.$"

@ Mart Egg Seller — MONEY for Pokemon (Brodie decided 3 Dec 2026: money for Mart, tokens for gacha).
@ Eggs are labelled by final evolution and walk to hatch (giveegg, NOT givemon).
@ Stock: pool of 9, one random egg per tier (1 Common + 1 Uncommon + 1 Rare),
@ plus a 1-in-20 super-rare Zoroark egg. Stock is rolled ONCE PER DAY (RTC day count
@ via the GetLocalDayCount special) and saved in persistent vars, so talking to the
@ clerk again the same day shows the same 3 eggs; it only changes when the day does.
@ VAR_FORTREE_EGG_STOCK_DAY = day the stock was rolled for; VAR_FORTREE_EGG_COMMON /
@ VAR_FORTREE_EGG_UNCOMMON / VAR_FORTREE_EGG_RARE = today's picks (0-2 per tier);
@ VAR_FORTREE_EGG_SUPER = 1 if the Zoroark egg is in stock today (1-in-20 roll), else 0.
@ The list is a scrolling dynmultichoice (same pattern as the Move Relearner):
@ pick an egg from the list, confirm Yes/No, then the existing buy checks run.
@ One egg per talk — buying, declining, or cancelling ends the talk.
@ Saying No to a confirm goes back to the list so another egg can be picked.
FortreeCity_Mart_EventScript_EggSeller::
	lock
	faceplayer
	showmoneybox 0, 0
	specialvar VAR_RESULT, GetLocalDayCount
	goto_if_eq VAR_RESULT, VAR_FORTREE_EGG_STOCK_DAY, FortreeCity_Mart_EventScript_EggSellerList
	@ New day — roll fresh stock and save it in the persistent vars.
	copyvar VAR_FORTREE_EGG_STOCK_DAY, VAR_RESULT
	random 20
	goto_if_eq VAR_RESULT, 0, FortreeCity_Mart_EventScript_EggSellerRollZoroark
	setvar VAR_FORTREE_EGG_SUPER, 0
	goto FortreeCity_Mart_EventScript_EggSellerRollTiers
	end

FortreeCity_Mart_EventScript_EggSellerRollZoroark::
	setvar VAR_FORTREE_EGG_SUPER, 1
FortreeCity_Mart_EventScript_EggSellerRollTiers::
	random 3
	copyvar VAR_FORTREE_EGG_COMMON, VAR_RESULT
	random 3
	copyvar VAR_FORTREE_EGG_UNCOMMON, VAR_RESULT
	random 3
	copyvar VAR_FORTREE_EGG_RARE, VAR_RESULT
	msgbox FortreeCity_Mart_Text_EggSellerIntro, MSGBOX_DEFAULT
	goto FortreeCity_Mart_EventScript_EggSellerList
	end

@ Push the picked Common egg (slot 0), then the picked Uncommon (slot 1),
@ then the picked Rare (slot 2), then Zoroark (slot 3) if the roll hit, then CANCEL (slot 4).
FortreeCity_Mart_EventScript_EggSellerList::
	goto_if_eq VAR_FORTREE_EGG_COMMON, 0, FortreeCity_Mart_EventScript_EggSellerListCommonMightyena
	goto_if_eq VAR_FORTREE_EGG_COMMON, 1, FortreeCity_Mart_EventScript_EggSellerListCommonSableye
	dynmultipush FortreeCity_Mart_Text_EggListBanette, 0
	goto FortreeCity_Mart_EventScript_EggSellerListUncommon
	end

FortreeCity_Mart_EventScript_EggSellerListCommonMightyena::
	dynmultipush FortreeCity_Mart_Text_EggListMightyena, 0
	goto FortreeCity_Mart_EventScript_EggSellerListUncommon
	end

FortreeCity_Mart_EventScript_EggSellerListCommonSableye::
	dynmultipush FortreeCity_Mart_Text_EggListSableye, 0
	goto FortreeCity_Mart_EventScript_EggSellerListUncommon
	end

FortreeCity_Mart_EventScript_EggSellerListUncommon::
	goto_if_eq VAR_FORTREE_EGG_UNCOMMON, 0, FortreeCity_Mart_EventScript_EggSellerListUncommonGengar
	goto_if_eq VAR_FORTREE_EGG_UNCOMMON, 1, FortreeCity_Mart_EventScript_EggSellerListUncommonScizor
	dynmultipush FortreeCity_Mart_Text_EggListHoundoom, 1
	goto FortreeCity_Mart_EventScript_EggSellerListRare
	end

FortreeCity_Mart_EventScript_EggSellerListUncommonGengar::
	dynmultipush FortreeCity_Mart_Text_EggListGengar, 1
	goto FortreeCity_Mart_EventScript_EggSellerListRare
	end

FortreeCity_Mart_EventScript_EggSellerListUncommonScizor::
	dynmultipush FortreeCity_Mart_Text_EggListScizor, 1
	goto FortreeCity_Mart_EventScript_EggSellerListRare
	end

FortreeCity_Mart_EventScript_EggSellerListRare::
	goto_if_eq VAR_FORTREE_EGG_RARE, 0, FortreeCity_Mart_EventScript_EggSellerListRareChandelure
	goto_if_eq VAR_FORTREE_EGG_RARE, 1, FortreeCity_Mart_EventScript_EggSellerListRareAegislash
	dynmultipush FortreeCity_Mart_Text_EggListVolcarona, 2
	goto FortreeCity_Mart_EventScript_EggSellerListZoroark
	end

FortreeCity_Mart_EventScript_EggSellerListRareChandelure::
	dynmultipush FortreeCity_Mart_Text_EggListChandelure, 2
	goto FortreeCity_Mart_EventScript_EggSellerListZoroark
	end

FortreeCity_Mart_EventScript_EggSellerListRareAegislash::
	dynmultipush FortreeCity_Mart_Text_EggListAegislash, 2
	goto FortreeCity_Mart_EventScript_EggSellerListZoroark
	end

FortreeCity_Mart_EventScript_EggSellerListZoroark::
	goto_if_eq VAR_FORTREE_EGG_SUPER, 1, FortreeCity_Mart_EventScript_EggSellerListZoroarkPush
	goto FortreeCity_Mart_EventScript_EggSellerListNoZoroark
	end

FortreeCity_Mart_EventScript_EggSellerListZoroarkPush::
	dynmultipush FortreeCity_Mart_Text_EggListZoroark, 3
FortreeCity_Mart_EventScript_EggSellerListNoZoroark::
	dynmultipush FortreeCity_Mart_Text_EggListCancel, 4
	dynmultistack 0, 3, FALSE, 3, 0, 0, DYN_MULTICHOICE_CB_NONE
	switch VAR_RESULT
	case 0, FortreeCity_Mart_EventScript_EggSellerCommonPick
	case 1, FortreeCity_Mart_EventScript_EggSellerUncommonPick
	case 2, FortreeCity_Mart_EventScript_EggSellerRarePick
	case 3, FortreeCity_Mart_EventScript_EggSellerZoroark
	case 4, FortreeCity_Mart_EventScript_EggSellerDecline
	case MULTI_B_PRESSED, FortreeCity_Mart_EventScript_EggSellerDecline
	end

@ Slot 0/1/2 is whichever egg of that tier was picked this talk.
FortreeCity_Mart_EventScript_EggSellerCommonPick::
	goto_if_eq VAR_FORTREE_EGG_COMMON, 0, FortreeCity_Mart_EventScript_EggSellerMightyena
	goto_if_eq VAR_FORTREE_EGG_COMMON, 1, FortreeCity_Mart_EventScript_EggSellerSableye
	goto FortreeCity_Mart_EventScript_EggSellerBanette
	end

FortreeCity_Mart_EventScript_EggSellerUncommonPick::
	goto_if_eq VAR_FORTREE_EGG_UNCOMMON, 0, FortreeCity_Mart_EventScript_EggSellerGengar
	goto_if_eq VAR_FORTREE_EGG_UNCOMMON, 1, FortreeCity_Mart_EventScript_EggSellerScizor
	goto FortreeCity_Mart_EventScript_EggSellerHoundoom
	end

FortreeCity_Mart_EventScript_EggSellerRarePick::
	goto_if_eq VAR_FORTREE_EGG_RARE, 0, FortreeCity_Mart_EventScript_EggSellerChandelure
	goto_if_eq VAR_FORTREE_EGG_RARE, 1, FortreeCity_Mart_EventScript_EggSellerAegislash
	goto FortreeCity_Mart_EventScript_EggSellerVolcarona
	end

FortreeCity_Mart_EventScript_EggSellerZoroark::
	msgbox FortreeCity_Mart_Text_EggSellerZoroark, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FortreeCity_Mart_EventScript_EggSellerList
	goto FortreeCity_Mart_EventScript_BuyZoroarkEgg
	end

FortreeCity_Mart_EventScript_EggSellerMightyena::
	msgbox FortreeCity_Mart_Text_EggSellerMightyena, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FortreeCity_Mart_EventScript_EggSellerList
	goto FortreeCity_Mart_EventScript_BuyMightyenaEgg
	end

FortreeCity_Mart_EventScript_EggSellerGengar::
	msgbox FortreeCity_Mart_Text_EggSellerGengar, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FortreeCity_Mart_EventScript_EggSellerList
	goto FortreeCity_Mart_EventScript_BuyGengarEgg
	end

FortreeCity_Mart_EventScript_EggSellerChandelure::
	msgbox FortreeCity_Mart_Text_EggSellerChandelure, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FortreeCity_Mart_EventScript_EggSellerList
	goto FortreeCity_Mart_EventScript_BuyChandelureEgg
	end

FortreeCity_Mart_EventScript_EggSellerSableye::
	msgbox FortreeCity_Mart_Text_EggSellerSableye, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FortreeCity_Mart_EventScript_EggSellerList
	goto FortreeCity_Mart_EventScript_BuySableyeEgg
	end

FortreeCity_Mart_EventScript_EggSellerBanette::
	msgbox FortreeCity_Mart_Text_EggSellerBanette, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FortreeCity_Mart_EventScript_EggSellerList
	goto FortreeCity_Mart_EventScript_BuyBanetteEgg
	end

FortreeCity_Mart_EventScript_EggSellerScizor::
	msgbox FortreeCity_Mart_Text_EggSellerScizor, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FortreeCity_Mart_EventScript_EggSellerList
	goto FortreeCity_Mart_EventScript_BuyScizorEgg
	end

FortreeCity_Mart_EventScript_EggSellerHoundoom::
	msgbox FortreeCity_Mart_Text_EggSellerHoundoom, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FortreeCity_Mart_EventScript_EggSellerList
	goto FortreeCity_Mart_EventScript_BuyHoundoomEgg
	end

FortreeCity_Mart_EventScript_EggSellerAegislash::
	msgbox FortreeCity_Mart_Text_EggSellerAegislash, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FortreeCity_Mart_EventScript_EggSellerList
	goto FortreeCity_Mart_EventScript_BuyAegislashEgg
	end

FortreeCity_Mart_EventScript_EggSellerVolcarona::
	msgbox FortreeCity_Mart_Text_EggSellerVolcarona, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FortreeCity_Mart_EventScript_EggSellerList
	goto FortreeCity_Mart_EventScript_BuyVolcaronaEgg
	end

FortreeCity_Mart_EventScript_BuyZoroarkEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, FortreeCity_Mart_EventScript_EggSellerNoRoom
	checkmoney 10000
	goto_if_eq VAR_RESULT, FALSE, FortreeCity_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 10000
	updatemoneybox
	msgbox FortreeCity_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message FortreeCity_Mart_Text_ReceivedZoroarkEgg
	waitfanfare
	giveegg SPECIES_ZORUA
	goto FortreeCity_Mart_EventScript_EggSellerEnd
	end

FortreeCity_Mart_EventScript_BuyMightyenaEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, FortreeCity_Mart_EventScript_EggSellerNoRoom
	checkmoney 500
	goto_if_eq VAR_RESULT, FALSE, FortreeCity_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 500
	updatemoneybox
	msgbox FortreeCity_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message FortreeCity_Mart_Text_ReceivedMightyenaEgg
	waitfanfare
	giveegg SPECIES_POOCHYENA
	goto FortreeCity_Mart_EventScript_EggSellerEnd
	end

FortreeCity_Mart_EventScript_BuyGengarEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, FortreeCity_Mart_EventScript_EggSellerNoRoom
	checkmoney 1500
	goto_if_eq VAR_RESULT, FALSE, FortreeCity_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 1500
	updatemoneybox
	msgbox FortreeCity_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message FortreeCity_Mart_Text_ReceivedGengarEgg
	waitfanfare
	giveegg SPECIES_GASTLY
	goto FortreeCity_Mart_EventScript_EggSellerEnd
	end

FortreeCity_Mart_EventScript_BuyChandelureEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, FortreeCity_Mart_EventScript_EggSellerNoRoom
	checkmoney 3000
	goto_if_eq VAR_RESULT, FALSE, FortreeCity_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 3000
	updatemoneybox
	msgbox FortreeCity_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message FortreeCity_Mart_Text_ReceivedChandelureEgg
	waitfanfare
	giveegg SPECIES_LITWICK
	goto FortreeCity_Mart_EventScript_EggSellerEnd
	end

FortreeCity_Mart_EventScript_BuySableyeEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, FortreeCity_Mart_EventScript_EggSellerNoRoom
	checkmoney 500
	goto_if_eq VAR_RESULT, FALSE, FortreeCity_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 500
	updatemoneybox
	msgbox FortreeCity_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message FortreeCity_Mart_Text_ReceivedSableyeEgg
	waitfanfare
	giveegg SPECIES_SABLEYE
	goto FortreeCity_Mart_EventScript_EggSellerEnd
	end

FortreeCity_Mart_EventScript_BuyBanetteEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, FortreeCity_Mart_EventScript_EggSellerNoRoom
	checkmoney 500
	goto_if_eq VAR_RESULT, FALSE, FortreeCity_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 500
	updatemoneybox
	msgbox FortreeCity_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message FortreeCity_Mart_Text_ReceivedBanetteEgg
	waitfanfare
	giveegg SPECIES_SHUPPET
	goto FortreeCity_Mart_EventScript_EggSellerEnd
	end

FortreeCity_Mart_EventScript_BuyScizorEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, FortreeCity_Mart_EventScript_EggSellerNoRoom
	checkmoney 1500
	goto_if_eq VAR_RESULT, FALSE, FortreeCity_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 1500
	updatemoneybox
	msgbox FortreeCity_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message FortreeCity_Mart_Text_ReceivedScizorEgg
	waitfanfare
	giveegg SPECIES_SCYTHER
	goto FortreeCity_Mart_EventScript_EggSellerEnd
	end

FortreeCity_Mart_EventScript_BuyHoundoomEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, FortreeCity_Mart_EventScript_EggSellerNoRoom
	checkmoney 1500
	goto_if_eq VAR_RESULT, FALSE, FortreeCity_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 1500
	updatemoneybox
	msgbox FortreeCity_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message FortreeCity_Mart_Text_ReceivedHoundoomEgg
	waitfanfare
	giveegg SPECIES_HOUNDOUR
	goto FortreeCity_Mart_EventScript_EggSellerEnd
	end

FortreeCity_Mart_EventScript_BuyAegislashEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, FortreeCity_Mart_EventScript_EggSellerNoRoom
	checkmoney 3000
	goto_if_eq VAR_RESULT, FALSE, FortreeCity_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 3000
	updatemoneybox
	msgbox FortreeCity_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message FortreeCity_Mart_Text_ReceivedAegislashEgg
	waitfanfare
	giveegg SPECIES_HONEDGE
	goto FortreeCity_Mart_EventScript_EggSellerEnd
	end

FortreeCity_Mart_EventScript_BuyVolcaronaEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, FortreeCity_Mart_EventScript_EggSellerNoRoom
	checkmoney 3000
	goto_if_eq VAR_RESULT, FALSE, FortreeCity_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 3000
	updatemoneybox
	msgbox FortreeCity_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message FortreeCity_Mart_Text_ReceivedVolcaronaEgg
	waitfanfare
	giveegg SPECIES_LARVESTA
	goto FortreeCity_Mart_EventScript_EggSellerEnd
	end

FortreeCity_Mart_EventScript_EggSellerDecline::
	msgbox FortreeCity_Mart_Text_EggSellerDecline, MSGBOX_DEFAULT
	goto FortreeCity_Mart_EventScript_EggSellerEnd
	end

FortreeCity_Mart_EventScript_EggSellerNoMoney::
	msgbox FortreeCity_Mart_Text_EggSellerNoMoney, MSGBOX_DEFAULT
	goto FortreeCity_Mart_EventScript_EggSellerEnd
	end

FortreeCity_Mart_EventScript_EggSellerNoRoom::
	msgbox FortreeCity_Mart_Text_EggSellerNoRoom, MSGBOX_DEFAULT
	goto FortreeCity_Mart_EventScript_EggSellerEnd
	end

FortreeCity_Mart_EventScript_EggSellerEnd::
	hidemoneybox
	release
	end

FortreeCity_Mart_Text_EggSellerIntro:
	.string "Welcome! I sell POKéMON EGGS here.\n"
	.string "They're labelled by what they hatch into.\p"
	.string "The eggs need walking to hatch.\n"
	.string "Take a look at what I have today!$"

@ Scrolling egg list entries (one line each — the price is part of the entry).
FortreeCity_Mart_Text_EggListMightyena:
	.string "MIGHTYENA EGG ¥500$"

FortreeCity_Mart_Text_EggListSableye:
	.string "SABLEYE EGG ¥500$"

FortreeCity_Mart_Text_EggListBanette:
	.string "BANETTE EGG ¥500$"

FortreeCity_Mart_Text_EggListGengar:
	.string "GENGAR EGG ¥1,500$"

FortreeCity_Mart_Text_EggListScizor:
	.string "SCIZOR EGG ¥1,500$"

FortreeCity_Mart_Text_EggListHoundoom:
	.string "HOUNDOOM EGG ¥1,500$"

FortreeCity_Mart_Text_EggListChandelure:
	.string "CHANDELURE EGG ¥3,000$"

FortreeCity_Mart_Text_EggListAegislash:
	.string "AEGISLASH EGG ¥3,000$"

FortreeCity_Mart_Text_EggListVolcarona:
	.string "VOLCARONA EGG ¥3,000$"

FortreeCity_Mart_Text_EggListZoroark:
	.string "ZOROARK EGG ¥10,000$"

FortreeCity_Mart_Text_EggListCancel:
	.string "CANCEL$"

FortreeCity_Mart_Text_EggSellerZoroark:
	.string "Wait... a ZOROARK EGG - ¥10,000!\n"
	.string "It hatches into a ZORUA. Want it?$"

FortreeCity_Mart_Text_EggSellerMightyena:
	.string "A MIGHTYENA EGG - ¥500.\n"
	.string "It hatches into a POOCHYENA. Want it?$"

FortreeCity_Mart_Text_EggSellerGengar:
	.string "A GENGAR EGG - ¥1,500.\n"
	.string "It hatches into a GASTLY. Want it?$"

FortreeCity_Mart_Text_EggSellerChandelure:
	.string "A CHANDELURE EGG - ¥3,000.\n"
	.string "It hatches into a LITWICK. Want it?$"

FortreeCity_Mart_Text_EggSellerSableye:
	.string "A SABLEYE EGG - ¥500.\n"
	.string "It hatches into a SABLEYE. Want it?$"

FortreeCity_Mart_Text_EggSellerBanette:
	.string "A BANETTE EGG - ¥500.\n"
	.string "It hatches into a SHUPPET. Want it?$"

FortreeCity_Mart_Text_EggSellerScizor:
	.string "A SCIZOR EGG - ¥1,500.\n"
	.string "It hatches into a SCYTHER. Want it?$"

FortreeCity_Mart_Text_EggSellerHoundoom:
	.string "A HOUNDOOM EGG - ¥1,500.\n"
	.string "It hatches into a HOUNDOUR. Want it?$"

FortreeCity_Mart_Text_EggSellerAegislash:
	.string "An AEGISLASH EGG - ¥3,000.\n"
	.string "It hatches into a HONEDGE. Want it?$"

FortreeCity_Mart_Text_EggSellerVolcarona:
	.string "A VOLCARONA EGG - ¥3,000.\n"
	.string "It hatches into a LARVESTA. Want it?$"

FortreeCity_Mart_Text_EggSellerBought:
	.string "Pleasure doing business!\n"
	.string "Walk plenty and it'll hatch soon.$"

FortreeCity_Mart_Text_EggSellerDecline:
	.string "No worries! Come back anytime\n"
	.string "if you change your mind.$"

FortreeCity_Mart_Text_EggSellerNoMoney:
	.string "You don't have enough money\n"
	.string "for that egg.$"

FortreeCity_Mart_Text_EggSellerNoRoom:
	.string "Your party is full!\n"
	.string "Make room and come back.$"

FortreeCity_Mart_Text_ReceivedZoroarkEgg:
	.string "{PLAYER} received the ZOROARK EGG!$"

FortreeCity_Mart_Text_ReceivedMightyenaEgg:
	.string "{PLAYER} received the MIGHTYENA EGG!$"

FortreeCity_Mart_Text_ReceivedGengarEgg:
	.string "{PLAYER} received the GENGAR EGG!$"

FortreeCity_Mart_Text_ReceivedChandelureEgg:
	.string "{PLAYER} received the CHANDELURE EGG!$"

FortreeCity_Mart_Text_ReceivedSableyeEgg:
	.string "{PLAYER} received the SABLEYE EGG!$"

FortreeCity_Mart_Text_ReceivedBanetteEgg:
	.string "{PLAYER} received the BANETTE EGG!$"

FortreeCity_Mart_Text_ReceivedScizorEgg:
	.string "{PLAYER} received the SCIZOR EGG!$"

FortreeCity_Mart_Text_ReceivedHoundoomEgg:
	.string "{PLAYER} received the HOUNDOOM EGG!$"

FortreeCity_Mart_Text_ReceivedAegislashEgg:
	.string "{PLAYER} received the AEGISLASH EGG!$"

FortreeCity_Mart_Text_ReceivedVolcaronaEgg:
	.string "{PLAYER} received the VOLCARONA EGG!$"
