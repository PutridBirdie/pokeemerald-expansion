SlateportCity_Mart_MapScripts::
	.byte 0

SlateportCity_Mart_EventScript_Clerk::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	dynmultipush SlateportCity_Mart_Text_ClerkChoiceItems, 0
	dynmultipush SlateportCity_Mart_Text_ClerkChoiceEggs, 1
	dynmultipush SlateportCity_Mart_Text_ClerkChoiceLeave, 2
	dynmultistack 0, 3, FALSE, 3, 0, 0, DYN_MULTICHOICE_CB_NONE
	switch VAR_RESULT
	case 0, SlateportCity_Mart_EventScript_ClerkShop
	case 1, SlateportCity_Mart_EventScript_EggSeller
	case 2, SlateportCity_Mart_EventScript_ClerkLeave
	case MULTI_B_PRESSED, SlateportCity_Mart_EventScript_ClerkLeave
	end

SlateportCity_Mart_EventScript_ClerkShop::
	pokemart SlateportCity_Mart_Pokemart
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

SlateportCity_Mart_EventScript_ClerkLeave::
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

SlateportCity_Mart_Text_ClerkChoiceItems:
	.string "BUY ITEMS$"

SlateportCity_Mart_Text_ClerkChoiceEggs:
	.string "BUY EGGS$"

SlateportCity_Mart_Text_ClerkChoiceLeave:
	.string "LEAVE$"

	.align 2
SlateportCity_Mart_Pokemart:
	.2byte ITEM_POKE_BALL
	.2byte ITEM_GREAT_BALL
	.2byte ITEM_POTION
	.2byte ITEM_SUPER_POTION
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_ESCAPE_ROPE
	.2byte ITEM_REPEL
	.2byte ITEM_HARBOR_MAIL
	pokemartlistend

SlateportCity_Mart_EventScript_BlackBelt::
	msgbox SlateportCity_Mart_Text_SomeItemsOnlyAtMart, MSGBOX_NPC
	end

SlateportCity_Mart_EventScript_Man::
	msgbox SlateportCity_Mart_Text_GreatBallIsBetter, MSGBOX_NPC
	end

SlateportCity_Mart_Text_SomeItemsOnlyAtMart:
	.string "The MARKET does have some interesting\n"
	.string "merchandise.\p"
	.string "But there are some items you can only\n"
	.string "get at a POKéMON MART.$"

SlateportCity_Mart_Text_GreatBallIsBetter:
	.string "A GREAT BALL is better than a POKé BALL\n"
	.string "at catching POKéMON.\p"
	.string "With this, I should be able to get that\n"
	.string "elusive POKéMON…$"

@ Mart Egg Seller — MONEY for Pokemon (Brodie decided 3 Dec 2026: money for Mart, tokens for gacha).
@ Eggs are labelled by final evolution and walk to hatch (giveegg, NOT givemon).
@ Stock: pool of 9, one random egg per tier (1 Common + 1 Uncommon + 1 Rare),
@ plus a 1-in-20 super-rare Baxcalibur egg. Stock is rolled ONCE PER DAY (RTC day count
@ via the GetLocalDayCount special) and saved in persistent vars, so talking to the
@ clerk again the same day shows the same 3 eggs; it only changes when the day does.
@ VAR_SLATEPORT_EGG_STOCK_DAY = day the stock was rolled for; VAR_SLATEPORT_EGG_COMMON /
@ VAR_SLATEPORT_EGG_UNCOMMON / VAR_SLATEPORT_EGG_RARE = today's picks (0-2 per tier);
@ VAR_SLATEPORT_EGG_SUPER = 1 if the Baxcalibur egg is in stock today (1-in-20 roll), else 0.
@ The list is a scrolling dynmultichoice (same pattern as the Move Relearner):
@ pick an egg from the list, confirm Yes/No, then the existing buy checks run.
@ One egg per talk — buying, declining, or cancelling ends the talk.
@ Saying No to a confirm goes back to the list so another egg can be picked.
SlateportCity_Mart_EventScript_EggSeller::
	lock
	faceplayer
	showmoneybox 0, 0
	specialvar VAR_RESULT, GetLocalDayCount
	goto_if_eq VAR_RESULT, VAR_SLATEPORT_EGG_STOCK_DAY, SlateportCity_Mart_EventScript_EggSellerList
	@ New day — roll fresh stock and save it in the persistent vars.
	copyvar VAR_SLATEPORT_EGG_STOCK_DAY, VAR_RESULT
	random 20
	goto_if_eq VAR_RESULT, 0, SlateportCity_Mart_EventScript_EggSellerRollBaxcalibur
	setvar VAR_SLATEPORT_EGG_SUPER, 0
	goto SlateportCity_Mart_EventScript_EggSellerRollTiers
	end

SlateportCity_Mart_EventScript_EggSellerRollBaxcalibur::
	setvar VAR_SLATEPORT_EGG_SUPER, 1
SlateportCity_Mart_EventScript_EggSellerRollTiers::
	random 3
	copyvar VAR_SLATEPORT_EGG_COMMON, VAR_RESULT
	random 3
	copyvar VAR_SLATEPORT_EGG_UNCOMMON, VAR_RESULT
	random 3
	copyvar VAR_SLATEPORT_EGG_RARE, VAR_RESULT
	msgbox SlateportCity_Mart_Text_EggSellerIntro, MSGBOX_DEFAULT
	goto SlateportCity_Mart_EventScript_EggSellerList
	end

@ Push the picked Common egg (slot 0), then the picked Uncommon (slot 1),
@ then the picked Rare (slot 2), then Baxcalibur (slot 3) if the roll hit, then CANCEL (slot 4).
SlateportCity_Mart_EventScript_EggSellerList::
	goto_if_eq VAR_SLATEPORT_EGG_COMMON, 0, SlateportCity_Mart_EventScript_EggSellerListCommonDugtrio
	goto_if_eq VAR_SLATEPORT_EGG_COMMON, 1, SlateportCity_Mart_EventScript_EggSellerListCommonGolem
	dynmultipush SlateportCity_Mart_Text_EggListSandslash, 0
	goto SlateportCity_Mart_EventScript_EggSellerListUncommon
	end

SlateportCity_Mart_EventScript_EggSellerListCommonDugtrio::
	dynmultipush SlateportCity_Mart_Text_EggListDugtrio, 0
	goto SlateportCity_Mart_EventScript_EggSellerListUncommon
	end

SlateportCity_Mart_EventScript_EggSellerListCommonGolem::
	dynmultipush SlateportCity_Mart_Text_EggListGolem, 0
	goto SlateportCity_Mart_EventScript_EggSellerListUncommon
	end

SlateportCity_Mart_EventScript_EggSellerListUncommon::
	goto_if_eq VAR_SLATEPORT_EGG_UNCOMMON, 0, SlateportCity_Mart_EventScript_EggSellerListUncommonDonphan
	goto_if_eq VAR_SLATEPORT_EGG_UNCOMMON, 1, SlateportCity_Mart_EventScript_EggSellerListUncommonMarowak
	dynmultipush SlateportCity_Mart_Text_EggListHippowdon, 1
	goto SlateportCity_Mart_EventScript_EggSellerListRare
	end

SlateportCity_Mart_EventScript_EggSellerListUncommonDonphan::
	dynmultipush SlateportCity_Mart_Text_EggListDonphan, 1
	goto SlateportCity_Mart_EventScript_EggSellerListRare
	end

SlateportCity_Mart_EventScript_EggSellerListUncommonMarowak::
	dynmultipush SlateportCity_Mart_Text_EggListMarowak, 1
	goto SlateportCity_Mart_EventScript_EggSellerListRare
	end

SlateportCity_Mart_EventScript_EggSellerListRare::
	goto_if_eq VAR_SLATEPORT_EGG_RARE, 0, SlateportCity_Mart_EventScript_EggSellerListRareRhyperior
	goto_if_eq VAR_SLATEPORT_EGG_RARE, 1, SlateportCity_Mart_EventScript_EggSellerListRareMamoswine
	dynmultipush SlateportCity_Mart_Text_EggListGastrodon, 2
	goto SlateportCity_Mart_EventScript_EggSellerListBaxcalibur
	end

SlateportCity_Mart_EventScript_EggSellerListRareRhyperior::
	dynmultipush SlateportCity_Mart_Text_EggListRhyperior, 2
	goto SlateportCity_Mart_EventScript_EggSellerListBaxcalibur
	end

SlateportCity_Mart_EventScript_EggSellerListRareMamoswine::
	dynmultipush SlateportCity_Mart_Text_EggListMamoswine, 2
	goto SlateportCity_Mart_EventScript_EggSellerListBaxcalibur
	end

SlateportCity_Mart_EventScript_EggSellerListBaxcalibur::
	goto_if_eq VAR_SLATEPORT_EGG_SUPER, 1, SlateportCity_Mart_EventScript_EggSellerListBaxcaliburPush
	goto SlateportCity_Mart_EventScript_EggSellerListNoBaxcalibur
	end

SlateportCity_Mart_EventScript_EggSellerListBaxcaliburPush::
	dynmultipush SlateportCity_Mart_Text_EggListBaxcalibur, 3
SlateportCity_Mart_EventScript_EggSellerListNoBaxcalibur::
	dynmultipush SlateportCity_Mart_Text_EggListCancel, 4
	dynmultistack 0, 3, FALSE, 3, 0, 0, DYN_MULTICHOICE_CB_NONE
	switch VAR_RESULT
	case 0, SlateportCity_Mart_EventScript_EggSellerCommonPick
	case 1, SlateportCity_Mart_EventScript_EggSellerUncommonPick
	case 2, SlateportCity_Mart_EventScript_EggSellerRarePick
	case 3, SlateportCity_Mart_EventScript_EggSellerBaxcalibur
	case 4, SlateportCity_Mart_EventScript_EggSellerDecline
	case MULTI_B_PRESSED, SlateportCity_Mart_EventScript_EggSellerDecline
	end

@ Slot 0/1/2 is whichever egg of that tier was picked this talk.
SlateportCity_Mart_EventScript_EggSellerCommonPick::
	goto_if_eq VAR_SLATEPORT_EGG_COMMON, 0, SlateportCity_Mart_EventScript_EggSellerDugtrio
	goto_if_eq VAR_SLATEPORT_EGG_COMMON, 1, SlateportCity_Mart_EventScript_EggSellerGolem
	goto SlateportCity_Mart_EventScript_EggSellerSandslash
	end

SlateportCity_Mart_EventScript_EggSellerUncommonPick::
	goto_if_eq VAR_SLATEPORT_EGG_UNCOMMON, 0, SlateportCity_Mart_EventScript_EggSellerDonphan
	goto_if_eq VAR_SLATEPORT_EGG_UNCOMMON, 1, SlateportCity_Mart_EventScript_EggSellerMarowak
	goto SlateportCity_Mart_EventScript_EggSellerHippowdon
	end

SlateportCity_Mart_EventScript_EggSellerRarePick::
	goto_if_eq VAR_SLATEPORT_EGG_RARE, 0, SlateportCity_Mart_EventScript_EggSellerRhyperior
	goto_if_eq VAR_SLATEPORT_EGG_RARE, 1, SlateportCity_Mart_EventScript_EggSellerMamoswine
	goto SlateportCity_Mart_EventScript_EggSellerGastrodon
	end

SlateportCity_Mart_EventScript_EggSellerBaxcalibur::
	msgbox SlateportCity_Mart_Text_EggSellerBaxcalibur, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SlateportCity_Mart_EventScript_EggSellerList
	goto SlateportCity_Mart_EventScript_BuyBaxcaliburEgg
	end

SlateportCity_Mart_EventScript_EggSellerDugtrio::
	msgbox SlateportCity_Mart_Text_EggSellerDugtrio, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SlateportCity_Mart_EventScript_EggSellerList
	goto SlateportCity_Mart_EventScript_BuyDugtrioEgg
	end

SlateportCity_Mart_EventScript_EggSellerDonphan::
	msgbox SlateportCity_Mart_Text_EggSellerDonphan, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SlateportCity_Mart_EventScript_EggSellerList
	goto SlateportCity_Mart_EventScript_BuyDonphanEgg
	end

SlateportCity_Mart_EventScript_EggSellerRhyperior::
	msgbox SlateportCity_Mart_Text_EggSellerRhyperior, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SlateportCity_Mart_EventScript_EggSellerList
	goto SlateportCity_Mart_EventScript_BuyRhyperiorEgg
	end

SlateportCity_Mart_EventScript_EggSellerGolem::
	msgbox SlateportCity_Mart_Text_EggSellerGolem, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SlateportCity_Mart_EventScript_EggSellerList
	goto SlateportCity_Mart_EventScript_BuyGolemEgg
	end

SlateportCity_Mart_EventScript_EggSellerSandslash::
	msgbox SlateportCity_Mart_Text_EggSellerSandslash, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SlateportCity_Mart_EventScript_EggSellerList
	goto SlateportCity_Mart_EventScript_BuySandslashEgg
	end

SlateportCity_Mart_EventScript_EggSellerMarowak::
	msgbox SlateportCity_Mart_Text_EggSellerMarowak, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SlateportCity_Mart_EventScript_EggSellerList
	goto SlateportCity_Mart_EventScript_BuyMarowakEgg
	end

SlateportCity_Mart_EventScript_EggSellerHippowdon::
	msgbox SlateportCity_Mart_Text_EggSellerHippowdon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SlateportCity_Mart_EventScript_EggSellerList
	goto SlateportCity_Mart_EventScript_BuyHippowdonEgg
	end

SlateportCity_Mart_EventScript_EggSellerMamoswine::
	msgbox SlateportCity_Mart_Text_EggSellerMamoswine, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SlateportCity_Mart_EventScript_EggSellerList
	goto SlateportCity_Mart_EventScript_BuyMamoswineEgg
	end

SlateportCity_Mart_EventScript_EggSellerGastrodon::
	msgbox SlateportCity_Mart_Text_EggSellerGastrodon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SlateportCity_Mart_EventScript_EggSellerList
	goto SlateportCity_Mart_EventScript_BuyGastrodonEgg
	end

SlateportCity_Mart_EventScript_BuyDugtrioEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, SlateportCity_Mart_EventScript_EggSellerNoRoom
	checkmoney 500
	goto_if_eq VAR_RESULT, FALSE, SlateportCity_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 500
	updatemoneybox
	msgbox SlateportCity_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message SlateportCity_Mart_Text_ReceivedDugtrioEgg
	waitfanfare
	giveegg SPECIES_DIGLETT
	goto SlateportCity_Mart_EventScript_EggSellerEnd
	end

SlateportCity_Mart_EventScript_BuyDonphanEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, SlateportCity_Mart_EventScript_EggSellerNoRoom
	checkmoney 1500
	goto_if_eq VAR_RESULT, FALSE, SlateportCity_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 1500
	updatemoneybox
	msgbox SlateportCity_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message SlateportCity_Mart_Text_ReceivedDonphanEgg
	waitfanfare
	giveegg SPECIES_PHANPY
	goto SlateportCity_Mart_EventScript_EggSellerEnd
	end

SlateportCity_Mart_EventScript_BuyRhyperiorEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, SlateportCity_Mart_EventScript_EggSellerNoRoom
	checkmoney 3000
	goto_if_eq VAR_RESULT, FALSE, SlateportCity_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 3000
	updatemoneybox
	msgbox SlateportCity_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message SlateportCity_Mart_Text_ReceivedRhyperiorEgg
	waitfanfare
	giveegg SPECIES_RHYHORN
	goto SlateportCity_Mart_EventScript_EggSellerEnd
	end

SlateportCity_Mart_EventScript_BuyBaxcaliburEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, SlateportCity_Mart_EventScript_EggSellerNoRoom
	checkmoney 10000
	goto_if_eq VAR_RESULT, FALSE, SlateportCity_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 10000
	updatemoneybox
	msgbox SlateportCity_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message SlateportCity_Mart_Text_ReceivedBaxcaliburEgg
	waitfanfare
	giveegg SPECIES_FRIGIBAX
	goto SlateportCity_Mart_EventScript_EggSellerEnd
	end

SlateportCity_Mart_EventScript_BuyGolemEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, SlateportCity_Mart_EventScript_EggSellerNoRoom
	checkmoney 500
	goto_if_eq VAR_RESULT, FALSE, SlateportCity_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 500
	updatemoneybox
	msgbox SlateportCity_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message SlateportCity_Mart_Text_ReceivedGolemEgg
	waitfanfare
	giveegg SPECIES_GEODUDE
	goto SlateportCity_Mart_EventScript_EggSellerEnd
	end

SlateportCity_Mart_EventScript_BuySandslashEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, SlateportCity_Mart_EventScript_EggSellerNoRoom
	checkmoney 500
	goto_if_eq VAR_RESULT, FALSE, SlateportCity_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 500
	updatemoneybox
	msgbox SlateportCity_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message SlateportCity_Mart_Text_ReceivedSandslashEgg
	waitfanfare
	giveegg SPECIES_SANDSHREW
	goto SlateportCity_Mart_EventScript_EggSellerEnd
	end

SlateportCity_Mart_EventScript_BuyMarowakEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, SlateportCity_Mart_EventScript_EggSellerNoRoom
	checkmoney 1500
	goto_if_eq VAR_RESULT, FALSE, SlateportCity_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 1500
	updatemoneybox
	msgbox SlateportCity_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message SlateportCity_Mart_Text_ReceivedMarowakEgg
	waitfanfare
	giveegg SPECIES_CUBONE
	goto SlateportCity_Mart_EventScript_EggSellerEnd
	end

SlateportCity_Mart_EventScript_BuyHippowdonEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, SlateportCity_Mart_EventScript_EggSellerNoRoom
	checkmoney 1500
	goto_if_eq VAR_RESULT, FALSE, SlateportCity_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 1500
	updatemoneybox
	msgbox SlateportCity_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message SlateportCity_Mart_Text_ReceivedHippowdonEgg
	waitfanfare
	giveegg SPECIES_HIPPOPOTAS
	goto SlateportCity_Mart_EventScript_EggSellerEnd
	end

SlateportCity_Mart_EventScript_BuyMamoswineEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, SlateportCity_Mart_EventScript_EggSellerNoRoom
	checkmoney 3000
	goto_if_eq VAR_RESULT, FALSE, SlateportCity_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 3000
	updatemoneybox
	msgbox SlateportCity_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message SlateportCity_Mart_Text_ReceivedMamoswineEgg
	waitfanfare
	giveegg SPECIES_SWINUB
	goto SlateportCity_Mart_EventScript_EggSellerEnd
	end

SlateportCity_Mart_EventScript_BuyGastrodonEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, SlateportCity_Mart_EventScript_EggSellerNoRoom
	checkmoney 3000
	goto_if_eq VAR_RESULT, FALSE, SlateportCity_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 3000
	updatemoneybox
	msgbox SlateportCity_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message SlateportCity_Mart_Text_ReceivedGastrodonEgg
	waitfanfare
	giveegg SPECIES_SHELLOS
	goto SlateportCity_Mart_EventScript_EggSellerEnd
	end

SlateportCity_Mart_EventScript_EggSellerDecline::
	msgbox SlateportCity_Mart_Text_EggSellerDecline, MSGBOX_DEFAULT
	goto SlateportCity_Mart_EventScript_EggSellerEnd
	end

SlateportCity_Mart_EventScript_EggSellerNoMoney::
	msgbox SlateportCity_Mart_Text_EggSellerNoMoney, MSGBOX_DEFAULT
	goto SlateportCity_Mart_EventScript_EggSellerEnd
	end

SlateportCity_Mart_EventScript_EggSellerNoRoom::
	msgbox SlateportCity_Mart_Text_EggSellerNoRoom, MSGBOX_DEFAULT
	goto SlateportCity_Mart_EventScript_EggSellerEnd
	end

SlateportCity_Mart_EventScript_EggSellerEnd::
	hidemoneybox
	release
	end

SlateportCity_Mart_Text_EggSellerIntro:
	.string "Welcome! I sell POKéMON EGGS here.\n"
	.string "They're labelled by what they hatch into.\p"
	.string "The eggs need walking to hatch.\n"
	.string "Take a look at what I have today!$"

@ Scrolling egg list entries (one line each — the price is part of the entry).
SlateportCity_Mart_Text_EggListDugtrio:
	.string "DUGTRIO EGG ¥500$"

SlateportCity_Mart_Text_EggListGolem:
	.string "GOLEM EGG ¥500$"

SlateportCity_Mart_Text_EggListSandslash:
	.string "SANDSLASH EGG ¥500$"

SlateportCity_Mart_Text_EggListDonphan:
	.string "DONPHAN EGG ¥1,500$"

SlateportCity_Mart_Text_EggListMarowak:
	.string "MAROWAK EGG ¥1,500$"

SlateportCity_Mart_Text_EggListHippowdon:
	.string "HIPPOWDON EGG ¥1,500$"

SlateportCity_Mart_Text_EggListRhyperior:
	.string "RHYPERIOR EGG ¥3,000$"

SlateportCity_Mart_Text_EggListMamoswine:
	.string "MAMOSWINE EGG ¥3,000$"

SlateportCity_Mart_Text_EggListGastrodon:
	.string "GASTRODON EGG ¥3,000$"

SlateportCity_Mart_Text_EggListBaxcalibur:
	.string "BAXCALIBUR EGG ¥10,000$"

SlateportCity_Mart_Text_EggListCancel:
	.string "CANCEL$"

SlateportCity_Mart_Text_EggSellerDugtrio:
	.string "A DUGTRIO EGG - ¥500.\n"
	.string "It hatches into a DIGLETT. Want it?$"

SlateportCity_Mart_Text_EggSellerDonphan:
	.string "An DONPHAN EGG - ¥1,500.\n"
	.string "It hatches into a PHANPY. Want it?$"

SlateportCity_Mart_Text_EggSellerRhyperior:
	.string "An RHYPERIOR EGG - ¥3,000.\n"
	.string "It hatches into an RHYHORN. Want it?$"

SlateportCity_Mart_Text_EggSellerBaxcalibur:
	.string "Wait... a BAXCALIBUR EGG - ¥10,000!\n"
	.string "It hatches into a FRIGIBAX. Want it?$"

SlateportCity_Mart_Text_EggSellerGolem:
	.string "A GOLEM EGG - ¥500.\n"
	.string "It hatches into a GEODUDE. Want it?$"

SlateportCity_Mart_Text_EggSellerSandslash:
	.string "A SANDSLASH EGG - ¥500.\n"
	.string "It hatches into a SANDSHREW. Want it?$"

SlateportCity_Mart_Text_EggSellerMarowak:
	.string "A MAROWAK EGG - ¥1,500.\n"
	.string "It hatches into a CUBONE. Want it?$"

SlateportCity_Mart_Text_EggSellerHippowdon:
	.string "A HIPPOWDON EGG - ¥1,500.\n"
	.string "It hatches into a HIPPOPOTAS. Want it?$"

SlateportCity_Mart_Text_EggSellerMamoswine:
	.string "A MAMOSWINE EGG - ¥3,000.\n"
	.string "It hatches into a SWINUB. Want it?$"

SlateportCity_Mart_Text_EggSellerGastrodon:
	.string "A GASTRODON EGG - ¥3,000.\n"
	.string "It hatches into a SHELLOS. Want it?$"

SlateportCity_Mart_Text_EggSellerBought:
	.string "Pleasure doing business!\n"
	.string "Walk plenty and it'll hatch soon.$"

SlateportCity_Mart_Text_EggSellerDecline:
	.string "No worries! Come back anytime\n"
	.string "if you change your mind.$"

SlateportCity_Mart_Text_EggSellerNoMoney:
	.string "You don't have enough money\n"
	.string "for that egg.$"

SlateportCity_Mart_Text_EggSellerNoRoom:
	.string "Your party is full!\n"
	.string "Make room and come back.$"

SlateportCity_Mart_Text_ReceivedDugtrioEgg:
	.string "{PLAYER} received the DUGTRIO EGG!$"

SlateportCity_Mart_Text_ReceivedDonphanEgg:
	.string "{PLAYER} received the DONPHAN EGG!$"

SlateportCity_Mart_Text_ReceivedRhyperiorEgg:
	.string "{PLAYER} received the RHYPERIOR EGG!$"

SlateportCity_Mart_Text_ReceivedBaxcaliburEgg:
	.string "{PLAYER} received the BAXCALIBUR EGG!$"

SlateportCity_Mart_Text_ReceivedGolemEgg:
	.string "{PLAYER} received the GOLEM EGG!$"

SlateportCity_Mart_Text_ReceivedSandslashEgg:
	.string "{PLAYER} received the SANDSLASH EGG!$"

SlateportCity_Mart_Text_ReceivedMarowakEgg:
	.string "{PLAYER} received the MAROWAK EGG!$"

SlateportCity_Mart_Text_ReceivedHippowdonEgg:
	.string "{PLAYER} received the HIPPOWDON EGG!$"

SlateportCity_Mart_Text_ReceivedMamoswineEgg:
	.string "{PLAYER} received the MAMOSWINE EGG!$"

SlateportCity_Mart_Text_ReceivedGastrodonEgg:
	.string "{PLAYER} received the GASTRODON EGG!$"
