OldaleTown_Mart_MapScripts::
	.byte 0

OldaleTown_Mart_EventScript_Clerk::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	dynmultipush OldaleTown_Mart_Text_ClerkChoiceItems, 0
	dynmultipush OldaleTown_Mart_Text_ClerkChoiceEggs, 1
	dynmultipush OldaleTown_Mart_Text_ClerkChoiceLeave, 2
	dynmultistack 0, 3, FALSE, 3, 0, 0, DYN_MULTICHOICE_CB_NONE
	switch VAR_RESULT
	case 0, OldaleTown_Mart_EventScript_ClerkShop
	case 1, OldaleTown_Mart_EventScript_EggSeller
	case 2, OldaleTown_Mart_EventScript_ClerkLeave
	case MULTI_B_PRESSED, OldaleTown_Mart_EventScript_ClerkLeave
	end

OldaleTown_Mart_EventScript_ClerkShop::
	goto_if_set FLAG_ADVENTURE_STARTED, OldaleTown_Mart_ExpandedItems
	pokemart OldaleTown_Mart_Pokemart_Basic
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

OldaleTown_Mart_EventScript_ClerkLeave::
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

OldaleTown_Mart_Text_ClerkChoiceItems:
	.string "BUY ITEMS$"

OldaleTown_Mart_Text_ClerkChoiceEggs:
	.string "BUY EGGS$"

OldaleTown_Mart_Text_ClerkChoiceLeave:
	.string "LEAVE$"

	.align 2
OldaleTown_Mart_Pokemart_Basic:
	.2byte ITEM_POTION
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_AWAKENING
	pokemartlistend

OldaleTown_Mart_ExpandedItems::
	pokemart OldaleTown_Mart_Pokemart_Expanded
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
OldaleTown_Mart_Pokemart_Expanded:
	.2byte ITEM_POKE_BALL
	.2byte ITEM_POTION
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_AWAKENING
	pokemartlistend

OldaleTown_Mart_EventScript_Woman::
	lock
	faceplayer
	goto_if_set FLAG_ADVENTURE_STARTED, OldaleTown_Mart_EventScript_PokeBallsInStock
	msgbox OldaleTown_Mart_Text_PokeBallsAreSoldOut, MSGBOX_DEFAULT
	release
	end

OldaleTown_Mart_EventScript_PokeBallsInStock::
	msgbox OldaleTown_Mart_Text_ImGoingToBuyPokeBalls, MSGBOX_DEFAULT
	release
	end

OldaleTown_Mart_EventScript_Boy::
	msgbox OldaleTown_Mart_Text_RestoreHPWithPotion, MSGBOX_NPC
	end

OldaleTown_Mart_Text_PokeBallsAreSoldOut:
	.string "The clerk says they're all sold out.\n"
	.string "I can't buy any POKé BALLS.$"

OldaleTown_Mart_Text_ImGoingToBuyPokeBalls:
	.string "I'm going to buy a bunch of POKé BALLS\n"
	.string "and catch a bunch of POKéMON!$"

OldaleTown_Mart_Text_RestoreHPWithPotion:
	.string "If a POKéMON gets hurt and loses its HP\n"
	.string "and faints, it won't be able to battle.\p"
	.string "To prevent your POKéMON from fainting,\n"
	.string "restore its HP with a POTION.$"

@ Mart Egg Seller — MONEY for Pokemon (Brodie decided 3 Dec 2026: money for Mart, tokens for gacha).
@ Eggs are labelled by final evolution and walk to hatch (giveegg, NOT givemon).
@ Prices are PLACEHOLDERS, not confirmed by Brodie yet.
@ Stock: pool of 9, one random egg per tier (1 Common + 1 Uncommon + 1 Rare),
@ plus a 1-in-20 super-rare Garchomp egg. Stock is rolled ONCE PER DAY (RTC day count
@ via the GetLocalDayCount special) and saved in persistent vars, so talking to the
@ clerk again the same day shows the same 3 eggs; it only changes when the day does.
@ VAR_MART_EGG_STOCK_DAY = day the stock was rolled for; VAR_MART_EGG_COMMON /
@ VAR_MART_EGG_UNCOMMON / VAR_MART_EGG_RARE = today's picks (0-2 per tier);
@ VAR_MART_EGG_GARCHOMP = 1 if the Garchomp egg is in stock today.
@ The list is a scrolling dynmultichoice (same pattern as the Move Relearner):
@ pick an egg from the list, confirm Yes/No, then the existing buy checks run.
@ One egg per talk — buying, declining, or cancelling ends the talk.
@ Saying No to a confirm goes back to the list so another egg can be picked.
OldaleTown_Mart_EventScript_EggSeller::
	lock
	faceplayer
	showmoneybox 0, 0
	specialvar VAR_RESULT, GetLocalDayCount
	goto_if_eq VAR_RESULT, VAR_MART_EGG_STOCK_DAY, OldaleTown_Mart_EventScript_EggSellerList
	@ New day — roll fresh stock and save it in the persistent vars.
	copyvar VAR_MART_EGG_STOCK_DAY, VAR_RESULT
	random 20
	goto_if_eq VAR_RESULT, 0, OldaleTown_Mart_EventScript_EggSellerRollGarchomp
	setvar VAR_MART_EGG_GARCHOMP, 0
	goto OldaleTown_Mart_EventScript_EggSellerRollTiers
	end

OldaleTown_Mart_EventScript_EggSellerRollGarchomp::
	setvar VAR_MART_EGG_GARCHOMP, 1
OldaleTown_Mart_EventScript_EggSellerRollTiers::
	random 3
	copyvar VAR_MART_EGG_COMMON, VAR_RESULT
	random 3
	copyvar VAR_MART_EGG_UNCOMMON, VAR_RESULT
	random 3
	copyvar VAR_MART_EGG_RARE, VAR_RESULT
	msgbox OldaleTown_Mart_Text_EggSellerIntro, MSGBOX_DEFAULT
	goto OldaleTown_Mart_EventScript_EggSellerList
	end

@ Push the picked Common egg (slot 0), then the picked Uncommon (slot 1),
@ then the picked Rare (slot 2), then Garchomp (slot 3) if the roll hit, then CANCEL (slot 4).
OldaleTown_Mart_EventScript_EggSellerList::
	goto_if_eq VAR_MART_EGG_COMMON, 0, OldaleTown_Mart_EventScript_EggSellerListCommonLudicolo
	goto_if_eq VAR_MART_EGG_COMMON, 1, OldaleTown_Mart_EventScript_EggSellerListCommonGyarados
	dynmultipush OldaleTown_Mart_Text_EggListSwampert, 0
	goto OldaleTown_Mart_EventScript_EggSellerListUncommon
	end

OldaleTown_Mart_EventScript_EggSellerListCommonLudicolo::
	dynmultipush OldaleTown_Mart_Text_EggListLudicolo, 0
	goto OldaleTown_Mart_EventScript_EggSellerListUncommon
	end

OldaleTown_Mart_EventScript_EggSellerListCommonGyarados::
	dynmultipush OldaleTown_Mart_Text_EggListGyarados, 0
	goto OldaleTown_Mart_EventScript_EggSellerListUncommon
	end

OldaleTown_Mart_EventScript_EggSellerListUncommon::
	goto_if_eq VAR_MART_EGG_UNCOMMON, 0, OldaleTown_Mart_EventScript_EggSellerListUncommonAzumarill
	goto_if_eq VAR_MART_EGG_UNCOMMON, 1, OldaleTown_Mart_EventScript_EggSellerListUncommonBreloom
	dynmultipush OldaleTown_Mart_Text_EggListGardevoir, 1
	goto OldaleTown_Mart_EventScript_EggSellerListRare
	end

OldaleTown_Mart_EventScript_EggSellerListUncommonAzumarill::
	dynmultipush OldaleTown_Mart_Text_EggListAzumarill, 1
	goto OldaleTown_Mart_EventScript_EggSellerListRare
	end

OldaleTown_Mart_EventScript_EggSellerListUncommonBreloom::
	dynmultipush OldaleTown_Mart_Text_EggListBreloom, 1
	goto OldaleTown_Mart_EventScript_EggSellerListRare
	end

OldaleTown_Mart_EventScript_EggSellerListRare::
	goto_if_eq VAR_MART_EGG_RARE, 0, OldaleTown_Mart_EventScript_EggSellerListRareAggron
	goto_if_eq VAR_MART_EGG_RARE, 1, OldaleTown_Mart_EventScript_EggSellerListRareFlygon
	dynmultipush OldaleTown_Mart_Text_EggListSalamence, 2
	goto OldaleTown_Mart_EventScript_EggSellerListGarchomp
	end

OldaleTown_Mart_EventScript_EggSellerListRareAggron::
	dynmultipush OldaleTown_Mart_Text_EggListAggron, 2
	goto OldaleTown_Mart_EventScript_EggSellerListGarchomp
	end

OldaleTown_Mart_EventScript_EggSellerListRareFlygon::
	dynmultipush OldaleTown_Mart_Text_EggListFlygon, 2
	goto OldaleTown_Mart_EventScript_EggSellerListGarchomp
	end

OldaleTown_Mart_EventScript_EggSellerListGarchomp::
	goto_if_eq VAR_MART_EGG_GARCHOMP, 1, OldaleTown_Mart_EventScript_EggSellerListGarchompPush
	goto OldaleTown_Mart_EventScript_EggSellerListNoGarchomp
	end

OldaleTown_Mart_EventScript_EggSellerListGarchompPush::
	dynmultipush OldaleTown_Mart_Text_EggListGarchomp, 3
OldaleTown_Mart_EventScript_EggSellerListNoGarchomp::
	dynmultipush OldaleTown_Mart_Text_EggListCancel, 4
	dynmultistack 0, 3, FALSE, 3, 0, 0, DYN_MULTICHOICE_CB_NONE
	switch VAR_RESULT
	case 0, OldaleTown_Mart_EventScript_EggSellerCommonPick
	case 1, OldaleTown_Mart_EventScript_EggSellerUncommonPick
	case 2, OldaleTown_Mart_EventScript_EggSellerRarePick
	case 3, OldaleTown_Mart_EventScript_EggSellerGarchomp
	case 4, OldaleTown_Mart_EventScript_EggSellerDecline
	case MULTI_B_PRESSED, OldaleTown_Mart_EventScript_EggSellerDecline
	end

@ Slot 0/1/2 is whichever egg of that tier was picked this talk.
OldaleTown_Mart_EventScript_EggSellerCommonPick::
	goto_if_eq VAR_MART_EGG_COMMON, 0, OldaleTown_Mart_EventScript_EggSellerLudicolo
	goto_if_eq VAR_MART_EGG_COMMON, 1, OldaleTown_Mart_EventScript_EggSellerGyarados
	goto OldaleTown_Mart_EventScript_EggSellerSwampert
	end

OldaleTown_Mart_EventScript_EggSellerUncommonPick::
	goto_if_eq VAR_MART_EGG_UNCOMMON, 0, OldaleTown_Mart_EventScript_EggSellerAzumarill
	goto_if_eq VAR_MART_EGG_UNCOMMON, 1, OldaleTown_Mart_EventScript_EggSellerBreloom
	goto OldaleTown_Mart_EventScript_EggSellerGardevoir
	end

OldaleTown_Mart_EventScript_EggSellerRarePick::
	goto_if_eq VAR_MART_EGG_RARE, 0, OldaleTown_Mart_EventScript_EggSellerAggron
	goto_if_eq VAR_MART_EGG_RARE, 1, OldaleTown_Mart_EventScript_EggSellerFlygon
	goto OldaleTown_Mart_EventScript_EggSellerSalamence
	end

OldaleTown_Mart_EventScript_EggSellerGarchomp::
	msgbox OldaleTown_Mart_Text_EggSellerGarchomp, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OldaleTown_Mart_EventScript_EggSellerList
	goto OldaleTown_Mart_EventScript_BuyGarchompEgg
	end

OldaleTown_Mart_EventScript_EggSellerLudicolo::
	msgbox OldaleTown_Mart_Text_EggSellerLudicolo, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OldaleTown_Mart_EventScript_EggSellerList
	goto OldaleTown_Mart_EventScript_BuyLudicoloEgg
	end

OldaleTown_Mart_EventScript_EggSellerAzumarill::
	msgbox OldaleTown_Mart_Text_EggSellerAzumarill, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OldaleTown_Mart_EventScript_EggSellerList
	goto OldaleTown_Mart_EventScript_BuyAzumarillEgg
	end

OldaleTown_Mart_EventScript_EggSellerAggron::
	msgbox OldaleTown_Mart_Text_EggSellerAggron, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OldaleTown_Mart_EventScript_EggSellerList
	goto OldaleTown_Mart_EventScript_BuyAggronEgg
	end

OldaleTown_Mart_EventScript_EggSellerGyarados::
	msgbox OldaleTown_Mart_Text_EggSellerGyarados, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OldaleTown_Mart_EventScript_EggSellerList
	goto OldaleTown_Mart_EventScript_BuyGyaradosEgg
	end

OldaleTown_Mart_EventScript_EggSellerSwampert::
	msgbox OldaleTown_Mart_Text_EggSellerSwampert, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OldaleTown_Mart_EventScript_EggSellerList
	goto OldaleTown_Mart_EventScript_BuySwampertEgg
	end

OldaleTown_Mart_EventScript_EggSellerBreloom::
	msgbox OldaleTown_Mart_Text_EggSellerBreloom, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OldaleTown_Mart_EventScript_EggSellerList
	goto OldaleTown_Mart_EventScript_BuyBreloomEgg
	end

OldaleTown_Mart_EventScript_EggSellerGardevoir::
	msgbox OldaleTown_Mart_Text_EggSellerGardevoir, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OldaleTown_Mart_EventScript_EggSellerList
	goto OldaleTown_Mart_EventScript_BuyGardevoirEgg
	end

OldaleTown_Mart_EventScript_EggSellerFlygon::
	msgbox OldaleTown_Mart_Text_EggSellerFlygon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OldaleTown_Mart_EventScript_EggSellerList
	goto OldaleTown_Mart_EventScript_BuyFlygonEgg
	end

OldaleTown_Mart_EventScript_EggSellerSalamence::
	msgbox OldaleTown_Mart_Text_EggSellerSalamence, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, OldaleTown_Mart_EventScript_EggSellerList
	goto OldaleTown_Mart_EventScript_BuySalamenceEgg
	end

OldaleTown_Mart_EventScript_BuyLudicoloEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, OldaleTown_Mart_EventScript_EggSellerNoRoom
	checkmoney 500
	goto_if_eq VAR_RESULT, FALSE, OldaleTown_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 500
	updatemoneybox
	msgbox OldaleTown_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message OldaleTown_Mart_Text_ReceivedLudicoloEgg
	waitfanfare
	giveegg SPECIES_LOTAD
	goto OldaleTown_Mart_EventScript_EggSellerEnd
	end

OldaleTown_Mart_EventScript_BuyAzumarillEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, OldaleTown_Mart_EventScript_EggSellerNoRoom
	checkmoney 1500
	goto_if_eq VAR_RESULT, FALSE, OldaleTown_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 1500
	updatemoneybox
	msgbox OldaleTown_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message OldaleTown_Mart_Text_ReceivedAzumarillEgg
	waitfanfare
	giveegg SPECIES_MARILL
	goto OldaleTown_Mart_EventScript_EggSellerEnd
	end

OldaleTown_Mart_EventScript_BuyAggronEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, OldaleTown_Mart_EventScript_EggSellerNoRoom
	checkmoney 3000
	goto_if_eq VAR_RESULT, FALSE, OldaleTown_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 3000
	updatemoneybox
	msgbox OldaleTown_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message OldaleTown_Mart_Text_ReceivedAggronEgg
	waitfanfare
	giveegg SPECIES_ARON
	goto OldaleTown_Mart_EventScript_EggSellerEnd
	end

OldaleTown_Mart_EventScript_BuyGarchompEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, OldaleTown_Mart_EventScript_EggSellerNoRoom
	checkmoney 10000
	goto_if_eq VAR_RESULT, FALSE, OldaleTown_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 10000
	updatemoneybox
	msgbox OldaleTown_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message OldaleTown_Mart_Text_ReceivedGarchompEgg
	waitfanfare
	giveegg SPECIES_GIBLE
	goto OldaleTown_Mart_EventScript_EggSellerEnd
	end

OldaleTown_Mart_EventScript_BuyGyaradosEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, OldaleTown_Mart_EventScript_EggSellerNoRoom
	checkmoney 750
	goto_if_eq VAR_RESULT, FALSE, OldaleTown_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 750
	updatemoneybox
	msgbox OldaleTown_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message OldaleTown_Mart_Text_ReceivedGyaradosEgg
	waitfanfare
	giveegg SPECIES_MAGIKARP
	goto OldaleTown_Mart_EventScript_EggSellerEnd
	end

OldaleTown_Mart_EventScript_BuySwampertEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, OldaleTown_Mart_EventScript_EggSellerNoRoom
	checkmoney 1000
	goto_if_eq VAR_RESULT, FALSE, OldaleTown_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 1000
	updatemoneybox
	msgbox OldaleTown_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message OldaleTown_Mart_Text_ReceivedSwampertEgg
	waitfanfare
	giveegg SPECIES_MUDKIP
	goto OldaleTown_Mart_EventScript_EggSellerEnd
	end

OldaleTown_Mart_EventScript_BuyBreloomEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, OldaleTown_Mart_EventScript_EggSellerNoRoom
	checkmoney 2000
	goto_if_eq VAR_RESULT, FALSE, OldaleTown_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 2000
	updatemoneybox
	msgbox OldaleTown_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message OldaleTown_Mart_Text_ReceivedBreloomEgg
	waitfanfare
	giveegg SPECIES_SHROOMISH
	goto OldaleTown_Mart_EventScript_EggSellerEnd
	end

OldaleTown_Mart_EventScript_BuyGardevoirEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, OldaleTown_Mart_EventScript_EggSellerNoRoom
	checkmoney 2500
	goto_if_eq VAR_RESULT, FALSE, OldaleTown_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 2500
	updatemoneybox
	msgbox OldaleTown_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message OldaleTown_Mart_Text_ReceivedGardevoirEgg
	waitfanfare
	giveegg SPECIES_RALTS
	goto OldaleTown_Mart_EventScript_EggSellerEnd
	end

OldaleTown_Mart_EventScript_BuyFlygonEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, OldaleTown_Mart_EventScript_EggSellerNoRoom
	checkmoney 4000
	goto_if_eq VAR_RESULT, FALSE, OldaleTown_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 4000
	updatemoneybox
	msgbox OldaleTown_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message OldaleTown_Mart_Text_ReceivedFlygonEgg
	waitfanfare
	giveegg SPECIES_TRAPINCH
	goto OldaleTown_Mart_EventScript_EggSellerEnd
	end

OldaleTown_Mart_EventScript_BuySalamenceEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, OldaleTown_Mart_EventScript_EggSellerNoRoom
	checkmoney 5000
	goto_if_eq VAR_RESULT, FALSE, OldaleTown_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 5000
	updatemoneybox
	msgbox OldaleTown_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message OldaleTown_Mart_Text_ReceivedSalamenceEgg
	waitfanfare
	giveegg SPECIES_BAGON
	goto OldaleTown_Mart_EventScript_EggSellerEnd
	end

OldaleTown_Mart_EventScript_EggSellerDecline::
	msgbox OldaleTown_Mart_Text_EggSellerDecline, MSGBOX_DEFAULT
	goto OldaleTown_Mart_EventScript_EggSellerEnd
	end

OldaleTown_Mart_EventScript_EggSellerNoMoney::
	msgbox OldaleTown_Mart_Text_EggSellerNoMoney, MSGBOX_DEFAULT
	goto OldaleTown_Mart_EventScript_EggSellerEnd
	end

OldaleTown_Mart_EventScript_EggSellerNoRoom::
	msgbox OldaleTown_Mart_Text_EggSellerNoRoom, MSGBOX_DEFAULT
	goto OldaleTown_Mart_EventScript_EggSellerEnd
	end

OldaleTown_Mart_EventScript_EggSellerEnd::
	hidemoneybox
	release
	end

OldaleTown_Mart_Text_EggSellerIntro:
	.string "Welcome! I sell POKéMON EGGS here.\n"
	.string "They're labelled by what they hatch into.\p"
	.string "The eggs need walking to hatch.\n"
	.string "Take a look at what I have today!$"

@ Scrolling egg list entries (one line each — the price is part of the entry).
OldaleTown_Mart_Text_EggListLudicolo:
	.string "LUDICOLO EGG ¥500$"

OldaleTown_Mart_Text_EggListGyarados:
	.string "GYARADOS EGG ¥750$"

OldaleTown_Mart_Text_EggListSwampert:
	.string "SWAMPERT EGG ¥1,000$"

OldaleTown_Mart_Text_EggListAzumarill:
	.string "AZUMARILL EGG ¥1,500$"

OldaleTown_Mart_Text_EggListBreloom:
	.string "BRELOOM EGG ¥2,000$"

OldaleTown_Mart_Text_EggListGardevoir:
	.string "GARDEVOIR EGG ¥2,500$"

OldaleTown_Mart_Text_EggListAggron:
	.string "AGGRON EGG ¥3,000$"

OldaleTown_Mart_Text_EggListFlygon:
	.string "FLYGON EGG ¥4,000$"

OldaleTown_Mart_Text_EggListSalamence:
	.string "SALAMENCE EGG ¥5,000$"

OldaleTown_Mart_Text_EggListGarchomp:
	.string "GARCHOMP EGG ¥10,000$"

OldaleTown_Mart_Text_EggListCancel:
	.string "CANCEL$"

OldaleTown_Mart_Text_EggSellerLudicolo:
	.string "A LUDICOLO EGG - ¥500.\n"
	.string "It hatches into a LOTAD. Want it?$"

OldaleTown_Mart_Text_EggSellerAzumarill:
	.string "An AZUMARILL EGG - ¥1,500.\n"
	.string "It hatches into a MARILL. Want it?$"

OldaleTown_Mart_Text_EggSellerAggron:
	.string "An AGGRON EGG - ¥3,000.\n"
	.string "It hatches into an ARON. Want it?$"

OldaleTown_Mart_Text_EggSellerGarchomp:
	.string "Wait... a GARCHOMP EGG - ¥10,000!\n"
	.string "It hatches into a GIBLE. Want it?$"

OldaleTown_Mart_Text_EggSellerGyarados:
	.string "A GYARADOS EGG - ¥750.\n"
	.string "It hatches into a MAGIKARP. Want it?$"

OldaleTown_Mart_Text_EggSellerSwampert:
	.string "A SWAMPERT EGG - ¥1,000.\n"
	.string "It hatches into a MUDKIP. Want it?$"

OldaleTown_Mart_Text_EggSellerBreloom:
	.string "A BRELOOM EGG - ¥2,000.\n"
	.string "It hatches into a SHROOMISH. Want it?$"

OldaleTown_Mart_Text_EggSellerGardevoir:
	.string "A GARDEVOIR EGG - ¥2,500.\n"
	.string "It hatches into a RALTS. Want it?$"

OldaleTown_Mart_Text_EggSellerFlygon:
	.string "A FLYGON EGG - ¥4,000.\n"
	.string "It hatches into a TRAPINCH. Want it?$"

OldaleTown_Mart_Text_EggSellerSalamence:
	.string "A SALAMENCE EGG - ¥5,000.\n"
	.string "It hatches into a BAGON. Want it?$"

OldaleTown_Mart_Text_EggSellerBought:
	.string "Pleasure doing business!\n"
	.string "Walk plenty and it'll hatch soon.$"

OldaleTown_Mart_Text_EggSellerDecline:
	.string "No worries! Come back anytime\n"
	.string "if you change your mind.$"

OldaleTown_Mart_Text_EggSellerNoMoney:
	.string "You don't have enough money\n"
	.string "for that egg.$"

OldaleTown_Mart_Text_EggSellerNoRoom:
	.string "Your party is full!\n"
	.string "Make room and come back.$"

OldaleTown_Mart_Text_ReceivedLudicoloEgg:
	.string "{PLAYER} received the LUDICOLO EGG!$"

OldaleTown_Mart_Text_ReceivedAzumarillEgg:
	.string "{PLAYER} received the AZUMARILL EGG!$"

OldaleTown_Mart_Text_ReceivedAggronEgg:
	.string "{PLAYER} received the AGGRON EGG!$"

OldaleTown_Mart_Text_ReceivedGarchompEgg:
	.string "{PLAYER} received the GARCHOMP EGG!$"

OldaleTown_Mart_Text_ReceivedGyaradosEgg:
	.string "{PLAYER} received the GYARADOS EGG!$"

OldaleTown_Mart_Text_ReceivedSwampertEgg:
	.string "{PLAYER} received the SWAMPERT EGG!$"

OldaleTown_Mart_Text_ReceivedBreloomEgg:
	.string "{PLAYER} received the BRELOOM EGG!$"

OldaleTown_Mart_Text_ReceivedGardevoirEgg:
	.string "{PLAYER} received the GARDEVOIR EGG!$"

OldaleTown_Mart_Text_ReceivedFlygonEgg:
	.string "{PLAYER} received the FLYGON EGG!$"

OldaleTown_Mart_Text_ReceivedSalamenceEgg:
	.string "{PLAYER} received the SALAMENCE EGG!$"
