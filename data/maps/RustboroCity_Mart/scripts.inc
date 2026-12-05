RustboroCity_Mart_MapScripts::
	.byte 0

RustboroCity_Mart_EventScript_Clerk::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	dynmultipush RustboroCity_Mart_Text_ClerkChoiceItems, 0
	dynmultipush RustboroCity_Mart_Text_ClerkChoiceEggs, 1
	dynmultipush RustboroCity_Mart_Text_ClerkChoiceLeave, 2
	dynmultistack 0, 3, FALSE, 3, 0, 0, DYN_MULTICHOICE_CB_NONE
	switch VAR_RESULT
	case 0, RustboroCity_Mart_EventScript_ClerkShop
	case 1, RustboroCity_Mart_EventScript_EggSeller
	case 2, RustboroCity_Mart_EventScript_ClerkLeave
	case MULTI_B_PRESSED, RustboroCity_Mart_EventScript_ClerkLeave
	end

RustboroCity_Mart_EventScript_ClerkShop::
	goto_if_unset FLAG_MET_DEVON_EMPLOYEE, RustboroCity_Mart_EventScript_PokemartBasic
	goto_if_set FLAG_MET_DEVON_EMPLOYEE, RustboroCity_Mart_EventScript_PokemartExpanded
	end

RustboroCity_Mart_EventScript_ClerkLeave::
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

RustboroCity_Mart_Text_ClerkChoiceItems:
	.string "BUY ITEMS$"

RustboroCity_Mart_Text_ClerkChoiceEggs:
	.string "BUY EGGS$"

RustboroCity_Mart_Text_ClerkChoiceLeave:
	.string "LEAVE$"

RustboroCity_Mart_EventScript_PokemartBasic::
	pokemart RustboroCity_Mart_Pokemart_Basic
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
RustboroCity_Mart_Pokemart_Basic:
	.2byte ITEM_POKE_BALL
	.2byte ITEM_POTION
	.2byte ITEM_SUPER_POTION
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_ESCAPE_ROPE
	.2byte ITEM_REPEL
	.2byte ITEM_X_SPEED
	.2byte ITEM_X_ATTACK
	.2byte ITEM_X_DEFENSE
	pokemartlistend

RustboroCity_Mart_EventScript_PokemartExpanded::
	pokemart RustboroCity_Mart_Pokemart_Expanded
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
RustboroCity_Mart_Pokemart_Expanded:
	.2byte ITEM_POKE_BALL
	.2byte ITEM_TIMER_BALL
	.2byte ITEM_REPEAT_BALL
	.2byte ITEM_POTION
	.2byte ITEM_SUPER_POTION
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_ESCAPE_ROPE
	.2byte ITEM_REPEL
	.2byte ITEM_X_SPEED
	.2byte ITEM_X_ATTACK
	.2byte ITEM_X_DEFENSE
	pokemartlistend

RustboroCity_Mart_EventScript_PokefanF::
	msgbox RustboroCity_Mart_Text_BuyingHealsInCaseOfShroomish, MSGBOX_NPC
	end

RustboroCity_Mart_EventScript_Boy::
	lock
	faceplayer
	goto_if_set FLAG_BADGE01_GET, RustboroCity_Mart_EventScript_BoyEggs
	msgbox RustboroCity_Mart_Text_ShouldBuySuperPotionsInstead, MSGBOX_DEFAULT
	release
	end

RustboroCity_Mart_EventScript_BoyEggs::
	msgbox RustboroCity_Mart_Text_BoyEggs, MSGBOX_DEFAULT
	release
	end

RustboroCity_Mart_EventScript_BugCatcher::
	msgbox RustboroCity_Mart_Text_GettingEscapeRopeJustInCase, MSGBOX_NPC
	end

RustboroCity_Mart_Text_BuyingHealsInCaseOfShroomish:
	.string "I'm buying some PARLYZ HEALS and\n"
	.string "ANTIDOTES.\p"
	.string "Just in case I run into SHROOMISH\n"
	.string "in PETALBURG WOODS.$"

RustboroCity_Mart_Text_ShouldBuySuperPotionsInstead:
	.string "My POKéMON evolved.\n"
	.string "It has a lot of HP now.\p"
	.string "I should buy SUPER POTIONS for it\n"
	.string "instead of ordinary POTIONS.$"

@ Immersion text (5 Dec 2026). Text audit: every page at most
@ 2 lines, every line at most 34 chars, \p after every 2 lines,
@ no em dashes in any .string block.
RustboroCity_Mart_Text_BoyEggs:
	.string "The clerk sells EGGS now!\p"
	.string "They're labelled by what hatches!$"

RustboroCity_Mart_Text_GettingEscapeRopeJustInCase:
	.string "I'm getting an ESCAPE ROPE just in\n"
	.string "case I get lost in a cave.\p"
	.string "I just need to use it to get back to\n"
	.string "the entrance.$"

@ Mart Egg Seller — MONEY for Pokemon (Brodie decided 3 Dec 2026: money for Mart, tokens for gacha).
@ Eggs are labelled by final evolution and walk to hatch (giveegg, NOT givemon).
@ Stock: pool of 9, one random egg per tier (1 Common + 1 Uncommon + 1 Rare),
@ plus a 1-in-20 super-rare Dragapult egg. Stock is rolled ONCE PER DAY (RTC day count
@ via the GetLocalDayCount special) and saved in persistent vars, so talking to the
@ clerk again the same day shows the same 3 eggs; it only changes when the day does.
@ VAR_RUSTBORO_EGG_STOCK_DAY = day the stock was rolled for; VAR_RUSTBORO_EGG_COMMON /
@ VAR_RUSTBORO_EGG_UNCOMMON / VAR_RUSTBORO_EGG_RARE = today's picks (0-2 per tier);
@ VAR_RUSTBORO_EGG_SUPER = 1 if the Dragapult egg is in stock today (1-in-20 roll), else 0.
@ The list is a scrolling dynmultichoice (same pattern as the Move Relearner):
@ pick an egg from the list, confirm Yes/No, then the existing buy checks run.
@ One egg per talk — buying, declining, or cancelling ends the talk.
@ Saying No to a confirm goes back to the list so another egg can be picked.
RustboroCity_Mart_EventScript_EggSeller::
	lock
	faceplayer
	showmoneybox 0, 0
	specialvar VAR_RESULT, GetLocalDayCount
	goto_if_eq VAR_RESULT, VAR_RUSTBORO_EGG_STOCK_DAY, RustboroCity_Mart_EventScript_EggSellerList
	@ New day — roll fresh stock and save it in the persistent vars.
	copyvar VAR_RUSTBORO_EGG_STOCK_DAY, VAR_RESULT
	random 20
	goto_if_eq VAR_RESULT, 0, RustboroCity_Mart_EventScript_EggSellerRollDragapult
	setvar VAR_RUSTBORO_EGG_SUPER, 0
	goto RustboroCity_Mart_EventScript_EggSellerRollTiers
	end

RustboroCity_Mart_EventScript_EggSellerRollDragapult::
	setvar VAR_RUSTBORO_EGG_SUPER, 1
RustboroCity_Mart_EventScript_EggSellerRollTiers::
	random 3
	copyvar VAR_RUSTBORO_EGG_COMMON, VAR_RESULT
	random 3
	copyvar VAR_RUSTBORO_EGG_UNCOMMON, VAR_RESULT
	random 3
	copyvar VAR_RUSTBORO_EGG_RARE, VAR_RESULT
	msgbox RustboroCity_Mart_Text_EggSellerIntro, MSGBOX_DEFAULT
	goto RustboroCity_Mart_EventScript_EggSellerList
	end

@ Push the picked Common egg (slot 0), then the picked Uncommon (slot 1),
@ then the picked Rare (slot 2), then Dragapult (slot 3) if the roll hit, then CANCEL (slot 4).
RustboroCity_Mart_EventScript_EggSellerList::
	goto_if_eq VAR_RUSTBORO_EGG_COMMON, 0, RustboroCity_Mart_EventScript_EggSellerListCommonSwellow
	goto_if_eq VAR_RUSTBORO_EGG_COMMON, 1, RustboroCity_Mart_EventScript_EggSellerListCommonXatu
	dynmultipush RustboroCity_Mart_Text_EggListTogekiss, 0
	goto RustboroCity_Mart_EventScript_EggSellerListUncommon
	end

RustboroCity_Mart_EventScript_EggSellerListCommonSwellow::
	dynmultipush RustboroCity_Mart_Text_EggListSwellow, 0
	goto RustboroCity_Mart_EventScript_EggSellerListUncommon
	end

RustboroCity_Mart_EventScript_EggSellerListCommonXatu::
	dynmultipush RustboroCity_Mart_Text_EggListXatu, 0
	goto RustboroCity_Mart_EventScript_EggSellerListUncommon
	end

RustboroCity_Mart_EventScript_EggSellerListUncommon::
	goto_if_eq VAR_RUSTBORO_EGG_UNCOMMON, 0, RustboroCity_Mart_EventScript_EggSellerListUncommonCrobat
	goto_if_eq VAR_RUSTBORO_EGG_UNCOMMON, 1, RustboroCity_Mart_EventScript_EggSellerListUncommonGrumpig
	dynmultipush RustboroCity_Mart_Text_EggListClefable, 1
	goto RustboroCity_Mart_EventScript_EggSellerListRare
	end

RustboroCity_Mart_EventScript_EggSellerListUncommonCrobat::
	dynmultipush RustboroCity_Mart_Text_EggListCrobat, 1
	goto RustboroCity_Mart_EventScript_EggSellerListRare
	end

RustboroCity_Mart_EventScript_EggSellerListUncommonGrumpig::
	dynmultipush RustboroCity_Mart_Text_EggListGrumpig, 1
	goto RustboroCity_Mart_EventScript_EggSellerListRare
	end

RustboroCity_Mart_EventScript_EggSellerListRare::
	goto_if_eq VAR_RUSTBORO_EGG_RARE, 0, RustboroCity_Mart_EventScript_EggSellerListRareGliscor
	goto_if_eq VAR_RUSTBORO_EGG_RARE, 1, RustboroCity_Mart_EventScript_EggSellerListRareHawlucha
	dynmultipush RustboroCity_Mart_Text_EggListSigilyph, 2
	goto RustboroCity_Mart_EventScript_EggSellerListDragapult
	end

RustboroCity_Mart_EventScript_EggSellerListRareGliscor::
	dynmultipush RustboroCity_Mart_Text_EggListGliscor, 2
	goto RustboroCity_Mart_EventScript_EggSellerListDragapult
	end

RustboroCity_Mart_EventScript_EggSellerListRareHawlucha::
	dynmultipush RustboroCity_Mart_Text_EggListHawlucha, 2
	goto RustboroCity_Mart_EventScript_EggSellerListDragapult
	end

RustboroCity_Mart_EventScript_EggSellerListDragapult::
	goto_if_eq VAR_RUSTBORO_EGG_SUPER, 1, RustboroCity_Mart_EventScript_EggSellerListDragapultPush
	goto RustboroCity_Mart_EventScript_EggSellerListNoDragapult
	end

RustboroCity_Mart_EventScript_EggSellerListDragapultPush::
	dynmultipush RustboroCity_Mart_Text_EggListDragapult, 3
RustboroCity_Mart_EventScript_EggSellerListNoDragapult::
	dynmultipush RustboroCity_Mart_Text_EggListCancel, 4
	dynmultistack 0, 3, FALSE, 3, 0, 0, DYN_MULTICHOICE_CB_NONE
	switch VAR_RESULT
	case 0, RustboroCity_Mart_EventScript_EggSellerCommonPick
	case 1, RustboroCity_Mart_EventScript_EggSellerUncommonPick
	case 2, RustboroCity_Mart_EventScript_EggSellerRarePick
	case 3, RustboroCity_Mart_EventScript_EggSellerDragapult
	case 4, RustboroCity_Mart_EventScript_EggSellerDecline
	case MULTI_B_PRESSED, RustboroCity_Mart_EventScript_EggSellerDecline
	end

@ Slot 0/1/2 is whichever egg of that tier was picked this talk.
RustboroCity_Mart_EventScript_EggSellerCommonPick::
	goto_if_eq VAR_RUSTBORO_EGG_COMMON, 0, RustboroCity_Mart_EventScript_EggSellerSwellow
	goto_if_eq VAR_RUSTBORO_EGG_COMMON, 1, RustboroCity_Mart_EventScript_EggSellerXatu
	goto RustboroCity_Mart_EventScript_EggSellerTogekiss
	end

RustboroCity_Mart_EventScript_EggSellerUncommonPick::
	goto_if_eq VAR_RUSTBORO_EGG_UNCOMMON, 0, RustboroCity_Mart_EventScript_EggSellerCrobat
	goto_if_eq VAR_RUSTBORO_EGG_UNCOMMON, 1, RustboroCity_Mart_EventScript_EggSellerGrumpig
	goto RustboroCity_Mart_EventScript_EggSellerClefable
	end

RustboroCity_Mart_EventScript_EggSellerRarePick::
	goto_if_eq VAR_RUSTBORO_EGG_RARE, 0, RustboroCity_Mart_EventScript_EggSellerGliscor
	goto_if_eq VAR_RUSTBORO_EGG_RARE, 1, RustboroCity_Mart_EventScript_EggSellerHawlucha
	goto RustboroCity_Mart_EventScript_EggSellerSigilyph
	end

RustboroCity_Mart_EventScript_EggSellerDragapult::
	msgbox RustboroCity_Mart_Text_EggSellerDragapult, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, RustboroCity_Mart_EventScript_EggSellerList
	goto RustboroCity_Mart_EventScript_BuyDragapultEgg
	end

RustboroCity_Mart_EventScript_EggSellerSwellow::
	msgbox RustboroCity_Mart_Text_EggSellerSwellow, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, RustboroCity_Mart_EventScript_EggSellerList
	goto RustboroCity_Mart_EventScript_BuySwellowEgg
	end

RustboroCity_Mart_EventScript_EggSellerCrobat::
	msgbox RustboroCity_Mart_Text_EggSellerCrobat, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, RustboroCity_Mart_EventScript_EggSellerList
	goto RustboroCity_Mart_EventScript_BuyCrobatEgg
	end

RustboroCity_Mart_EventScript_EggSellerGliscor::
	msgbox RustboroCity_Mart_Text_EggSellerGliscor, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, RustboroCity_Mart_EventScript_EggSellerList
	goto RustboroCity_Mart_EventScript_BuyGliscorEgg
	end

RustboroCity_Mart_EventScript_EggSellerXatu::
	msgbox RustboroCity_Mart_Text_EggSellerXatu, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, RustboroCity_Mart_EventScript_EggSellerList
	goto RustboroCity_Mart_EventScript_BuyXatuEgg
	end

RustboroCity_Mart_EventScript_EggSellerTogekiss::
	msgbox RustboroCity_Mart_Text_EggSellerTogekiss, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, RustboroCity_Mart_EventScript_EggSellerList
	goto RustboroCity_Mart_EventScript_BuyTogekissEgg
	end

RustboroCity_Mart_EventScript_EggSellerGrumpig::
	msgbox RustboroCity_Mart_Text_EggSellerGrumpig, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, RustboroCity_Mart_EventScript_EggSellerList
	goto RustboroCity_Mart_EventScript_BuyGrumpigEgg
	end

RustboroCity_Mart_EventScript_EggSellerClefable::
	msgbox RustboroCity_Mart_Text_EggSellerClefable, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, RustboroCity_Mart_EventScript_EggSellerList
	goto RustboroCity_Mart_EventScript_BuyClefableEgg
	end

RustboroCity_Mart_EventScript_EggSellerHawlucha::
	msgbox RustboroCity_Mart_Text_EggSellerHawlucha, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, RustboroCity_Mart_EventScript_EggSellerList
	goto RustboroCity_Mart_EventScript_BuyHawluchaEgg
	end

RustboroCity_Mart_EventScript_EggSellerSigilyph::
	msgbox RustboroCity_Mart_Text_EggSellerSigilyph, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, RustboroCity_Mart_EventScript_EggSellerList
	goto RustboroCity_Mart_EventScript_BuySigilyphEgg
	end

RustboroCity_Mart_EventScript_BuySwellowEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, RustboroCity_Mart_EventScript_EggSellerNoRoom
	checkmoney 500
	goto_if_eq VAR_RESULT, FALSE, RustboroCity_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 500
	updatemoneybox
	msgbox RustboroCity_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message RustboroCity_Mart_Text_ReceivedSwellowEgg
	waitfanfare
	giveegg SPECIES_TAILLOW
	goto RustboroCity_Mart_EventScript_EggSellerEnd
	end

RustboroCity_Mart_EventScript_BuyCrobatEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, RustboroCity_Mart_EventScript_EggSellerNoRoom
	checkmoney 1500
	goto_if_eq VAR_RESULT, FALSE, RustboroCity_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 1500
	updatemoneybox
	msgbox RustboroCity_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message RustboroCity_Mart_Text_ReceivedCrobatEgg
	waitfanfare
	giveegg SPECIES_ZUBAT
	goto RustboroCity_Mart_EventScript_EggSellerEnd
	end

RustboroCity_Mart_EventScript_BuyGliscorEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, RustboroCity_Mart_EventScript_EggSellerNoRoom
	checkmoney 3000
	goto_if_eq VAR_RESULT, FALSE, RustboroCity_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 3000
	updatemoneybox
	msgbox RustboroCity_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message RustboroCity_Mart_Text_ReceivedGliscorEgg
	waitfanfare
	giveegg SPECIES_GLIGAR
	goto RustboroCity_Mart_EventScript_EggSellerEnd
	end

RustboroCity_Mart_EventScript_BuyDragapultEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, RustboroCity_Mart_EventScript_EggSellerNoRoom
	checkmoney 10000
	goto_if_eq VAR_RESULT, FALSE, RustboroCity_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 10000
	updatemoneybox
	msgbox RustboroCity_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message RustboroCity_Mart_Text_ReceivedDragapultEgg
	waitfanfare
	giveegg SPECIES_DREEPY
	goto RustboroCity_Mart_EventScript_EggSellerEnd
	end

RustboroCity_Mart_EventScript_BuyXatuEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, RustboroCity_Mart_EventScript_EggSellerNoRoom
	checkmoney 500
	goto_if_eq VAR_RESULT, FALSE, RustboroCity_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 500
	updatemoneybox
	msgbox RustboroCity_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message RustboroCity_Mart_Text_ReceivedXatuEgg
	waitfanfare
	giveegg SPECIES_NATU
	goto RustboroCity_Mart_EventScript_EggSellerEnd
	end

RustboroCity_Mart_EventScript_BuyTogekissEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, RustboroCity_Mart_EventScript_EggSellerNoRoom
	checkmoney 500
	goto_if_eq VAR_RESULT, FALSE, RustboroCity_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 500
	updatemoneybox
	msgbox RustboroCity_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message RustboroCity_Mart_Text_ReceivedTogekissEgg
	waitfanfare
	giveegg SPECIES_TOGEPI
	goto RustboroCity_Mart_EventScript_EggSellerEnd
	end

RustboroCity_Mart_EventScript_BuyGrumpigEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, RustboroCity_Mart_EventScript_EggSellerNoRoom
	checkmoney 1500
	goto_if_eq VAR_RESULT, FALSE, RustboroCity_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 1500
	updatemoneybox
	msgbox RustboroCity_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message RustboroCity_Mart_Text_ReceivedGrumpigEgg
	waitfanfare
	giveegg SPECIES_SPOINK
	goto RustboroCity_Mart_EventScript_EggSellerEnd
	end

RustboroCity_Mart_EventScript_BuyClefableEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, RustboroCity_Mart_EventScript_EggSellerNoRoom
	checkmoney 1500
	goto_if_eq VAR_RESULT, FALSE, RustboroCity_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 1500
	updatemoneybox
	msgbox RustboroCity_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message RustboroCity_Mart_Text_ReceivedClefableEgg
	waitfanfare
	giveegg SPECIES_CLEFAIRY
	goto RustboroCity_Mart_EventScript_EggSellerEnd
	end

RustboroCity_Mart_EventScript_BuyHawluchaEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, RustboroCity_Mart_EventScript_EggSellerNoRoom
	checkmoney 3000
	goto_if_eq VAR_RESULT, FALSE, RustboroCity_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 3000
	updatemoneybox
	msgbox RustboroCity_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message RustboroCity_Mart_Text_ReceivedHawluchaEgg
	waitfanfare
	giveegg SPECIES_HAWLUCHA
	goto RustboroCity_Mart_EventScript_EggSellerEnd
	end

RustboroCity_Mart_EventScript_BuySigilyphEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, RustboroCity_Mart_EventScript_EggSellerNoRoom
	checkmoney 3000
	goto_if_eq VAR_RESULT, FALSE, RustboroCity_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 3000
	updatemoneybox
	msgbox RustboroCity_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message RustboroCity_Mart_Text_ReceivedSigilyphEgg
	waitfanfare
	giveegg SPECIES_SIGILYPH
	goto RustboroCity_Mart_EventScript_EggSellerEnd
	end

RustboroCity_Mart_EventScript_EggSellerDecline::
	msgbox RustboroCity_Mart_Text_EggSellerDecline, MSGBOX_DEFAULT
	goto RustboroCity_Mart_EventScript_EggSellerEnd
	end

RustboroCity_Mart_EventScript_EggSellerNoMoney::
	msgbox RustboroCity_Mart_Text_EggSellerNoMoney, MSGBOX_DEFAULT
	goto RustboroCity_Mart_EventScript_EggSellerEnd
	end

RustboroCity_Mart_EventScript_EggSellerNoRoom::
	msgbox RustboroCity_Mart_Text_EggSellerNoRoom, MSGBOX_DEFAULT
	goto RustboroCity_Mart_EventScript_EggSellerEnd
	end

RustboroCity_Mart_EventScript_EggSellerEnd::
	hidemoneybox
	release
	end

RustboroCity_Mart_Text_EggSellerIntro:
	.string "Welcome! I sell POKéMON EGGS here.\p"
	.string "They're labelled by what they\n"
	.string "hatch into.\p"
	.string "The eggs need walking to hatch.\n"
	.string "Take a look at what I have today!$"

@ Scrolling egg list entries (one line each — the price is part of the entry).
RustboroCity_Mart_Text_EggListSwellow:
	.string "SWELLOW EGG ¥500$"

RustboroCity_Mart_Text_EggListXatu:
	.string "XATU EGG ¥500$"

RustboroCity_Mart_Text_EggListTogekiss:
	.string "TOGEKISS EGG ¥500$"

RustboroCity_Mart_Text_EggListCrobat:
	.string "CROBAT EGG ¥1,500$"

RustboroCity_Mart_Text_EggListGrumpig:
	.string "GRUMPIG EGG ¥1,500$"

RustboroCity_Mart_Text_EggListClefable:
	.string "CLEFABLE EGG ¥1,500$"

RustboroCity_Mart_Text_EggListGliscor:
	.string "GLISCOR EGG ¥3,000$"

RustboroCity_Mart_Text_EggListHawlucha:
	.string "HAWLUCHA EGG ¥3,000$"

RustboroCity_Mart_Text_EggListSigilyph:
	.string "SIGILYPH EGG ¥3,000$"

RustboroCity_Mart_Text_EggListDragapult:
	.string "DRAGAPULT EGG ¥10,000$"

RustboroCity_Mart_Text_EggListCancel:
	.string "CANCEL$"

RustboroCity_Mart_Text_EggSellerSwellow:
	.string "A SWELLOW EGG - ¥500.\n"
	.string "It hatches into a TAILLOW. Want it?$"

RustboroCity_Mart_Text_EggSellerCrobat:
	.string "An CROBAT EGG - ¥1,500.\n"
	.string "It hatches into a ZUBAT. Want it?$"

RustboroCity_Mart_Text_EggSellerGliscor:
	.string "An GLISCOR EGG - ¥3,000.\n"
	.string "It hatches into an GLIGAR. Want it?$"

RustboroCity_Mart_Text_EggSellerDragapult:
	.string "Wait... a DRAGAPULT EGG - ¥10,000!\n"
	.string "It hatches into a DREEPY. Want it?$"

RustboroCity_Mart_Text_EggSellerXatu:
	.string "An XATU EGG - ¥500.\n"
	.string "It hatches into a NATU. Want it?$"

RustboroCity_Mart_Text_EggSellerTogekiss:
	.string "A TOGEKISS EGG - ¥500.\n"
	.string "It hatches into a TOGEPI. Want it?$"

RustboroCity_Mart_Text_EggSellerGrumpig:
	.string "A GRUMPIG EGG - ¥1,500.\n"
	.string "It hatches into a SPOINK. Want it?$"

RustboroCity_Mart_Text_EggSellerClefable:
	.string "A CLEFABLE EGG - ¥1,500.\n"
	.string "It hatches into a CLEFAIRY. Want it?$"

RustboroCity_Mart_Text_EggSellerHawlucha:
	.string "A HAWLUCHA EGG - ¥3,000.\n"
	.string "It hatches into a HAWLUCHA. Want it?$"

RustboroCity_Mart_Text_EggSellerSigilyph:
	.string "A SIGILYPH EGG - ¥3,000.\n"
	.string "It hatches into a SIGILYPH. Want it?$"

RustboroCity_Mart_Text_EggSellerBought:
	.string "Pleasure doing business!\n"
	.string "Walk plenty and it'll hatch soon.$"

RustboroCity_Mart_Text_EggSellerDecline:
	.string "No worries! Come back anytime\n"
	.string "if you change your mind.$"

RustboroCity_Mart_Text_EggSellerNoMoney:
	.string "You don't have enough money\n"
	.string "for that egg.$"

RustboroCity_Mart_Text_EggSellerNoRoom:
	.string "Your party is full!\n"
	.string "Make room and come back.$"

RustboroCity_Mart_Text_ReceivedSwellowEgg:
	.string "{PLAYER} received the SWELLOW EGG!$"

RustboroCity_Mart_Text_ReceivedCrobatEgg:
	.string "{PLAYER} received the CROBAT EGG!$"

RustboroCity_Mart_Text_ReceivedGliscorEgg:
	.string "{PLAYER} received the GLISCOR EGG!$"

RustboroCity_Mart_Text_ReceivedDragapultEgg:
	.string "{PLAYER} received the DRAGAPULT EGG!$"

RustboroCity_Mart_Text_ReceivedXatuEgg:
	.string "{PLAYER} received the XATU EGG!$"

RustboroCity_Mart_Text_ReceivedTogekissEgg:
	.string "{PLAYER} received the TOGEKISS EGG!$"

RustboroCity_Mart_Text_ReceivedGrumpigEgg:
	.string "{PLAYER} received the GRUMPIG EGG!$"

RustboroCity_Mart_Text_ReceivedClefableEgg:
	.string "{PLAYER} received the CLEFABLE EGG!$"

RustboroCity_Mart_Text_ReceivedHawluchaEgg:
	.string "{PLAYER} received the HAWLUCHA EGG!$"

RustboroCity_Mart_Text_ReceivedSigilyphEgg:
	.string "{PLAYER} received the SIGILYPH EGG!$"
