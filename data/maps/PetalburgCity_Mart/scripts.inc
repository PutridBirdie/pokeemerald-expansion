PetalburgCity_Mart_MapScripts::
	.byte 0

PetalburgCity_Mart_EventScript_Clerk::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	dynmultipush PetalburgCity_Mart_Text_ClerkChoiceItems, 0
	dynmultipush PetalburgCity_Mart_Text_ClerkChoiceEggs, 1
	dynmultipush PetalburgCity_Mart_Text_ClerkChoiceLeave, 2
	dynmultistack 0, 3, FALSE, 3, 0, 0, DYN_MULTICHOICE_CB_NONE
	switch VAR_RESULT
	case 0, PetalburgCity_Mart_EventScript_ClerkShop
	case 1, PetalburgCity_Mart_EventScript_EggSeller
	case 2, PetalburgCity_Mart_EventScript_ClerkLeave
	case MULTI_B_PRESSED, PetalburgCity_Mart_EventScript_ClerkLeave
	end

PetalburgCity_Mart_EventScript_ClerkShop::
	goto_if_set FLAG_PETALBURG_MART_EXPANDED_ITEMS, PetalburgCity_Mart_EventScript_ExpandedItems
	pokemart PetalburgCity_Mart_Pokemart_Basic
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

PetalburgCity_Mart_EventScript_ClerkLeave::
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

PetalburgCity_Mart_Text_ClerkChoiceItems:
	.string "BUY ITEMS$"

PetalburgCity_Mart_Text_ClerkChoiceEggs:
	.string "BUY EGGS$"

PetalburgCity_Mart_Text_ClerkChoiceLeave:
	.string "LEAVE$"

	.align 2
PetalburgCity_Mart_Pokemart_Basic:
	.2byte ITEM_POKE_BALL
	.2byte ITEM_POTION
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_AWAKENING
	.2byte ITEM_ESCAPE_ROPE
	.2byte ITEM_REPEL
	.2byte ITEM_X_SPEED
	.2byte ITEM_X_ATTACK
	.2byte ITEM_X_DEFENSE
	.2byte ITEM_ORANGE_MAIL
	pokemartlistend

PetalburgCity_Mart_EventScript_ExpandedItems::
	pokemart PetalburgCity_Mart_Pokemart_Expanded
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

	.align 2
PetalburgCity_Mart_Pokemart_Expanded:
	.2byte ITEM_POKE_BALL
	.2byte ITEM_GREAT_BALL
	.2byte ITEM_POTION
	.2byte ITEM_SUPER_POTION
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_AWAKENING
	.2byte ITEM_ESCAPE_ROPE
	.2byte ITEM_REPEL
	.2byte ITEM_X_SPEED
	.2byte ITEM_X_ATTACK
	.2byte ITEM_X_DEFENSE
	.2byte ITEM_ORANGE_MAIL
	pokemartlistend

PetalburgCity_Mart_EventScript_Woman::
	goto_if_set FLAG_DEFEATED_PETALBURG_GYM, PetalburgCity_Mart_EventScript_WomanPostBadge
	msgbox PetalburgCity_Mart_Text_WeakWillGrowStronger, MSGBOX_NPC
	end

@ Immersion: the town talks about the GYM upset in the MART too.
PetalburgCity_Mart_EventScript_WomanPostBadge::
	msgbox PetalburgCity_Mart_Text_WomanPostBadge, MSGBOX_NPC
	end

PetalburgCity_Mart_EventScript_Boy::
	msgbox PetalburgCity_Mart_Text_RepelIsUseful, MSGBOX_NPC
	end

PetalburgCity_Mart_EventScript_Man::
	goto_if_set FLAG_MAY_BREAKIN_DONE, PetalburgCity_Mart_EventScript_ManBreakin
	msgbox PetalburgCity_Mart_Text_TakeSomeAntidotesWithYou, MSGBOX_NPC
	end

@ Immersion: the buyer thread surfaces where EGGS are sold.
@ Hearsay only, no name, no Eclipse mention.
PetalburgCity_Mart_EventScript_ManBreakin::
	msgbox PetalburgCity_Mart_Text_ManBreakin, MSGBOX_NPC
	end

PetalburgCity_Mart_Text_WeakWillGrowStronger:
	.string "Even if a POKéMON is weak now,\n"
	.string "it will grow stronger.\p"
	.string "The most important thing is love!\n"
	.string "Love for your POKéMON!$"

PetalburgCity_Mart_Text_RepelIsUseful:
	.string "Do you use REPEL?\n"
	.string "It keeps POKéMON away, so it's\p"
	.string "useful when you're in a hurry.$"

PetalburgCity_Mart_Text_TakeSomeAntidotesWithYou:
	.string "Do you have any ANTIDOTES with\n"
	.string "you?\p"
	.string "If a poisoned POKéMON walks\n"
	.string "around, it keeps losing HP.\p"
	.string "Take some ANTIDOTES with you.$"

PetalburgCity_Mart_Text_WomanPostBadge:
	.string "You beat NORMAN? The whole\n"
	.string "town's talking about it!$"

PetalburgCity_Mart_Text_ManBreakin:
	.string "A buyer came through asking\n"
	.string "for rare EGGS.\p"
	.string "Paid cash. No questions asked.$"

@ Mart Egg Seller — MONEY for Pokemon (Brodie decided 3 Dec 2026: money for Mart, tokens for gacha).
@ Eggs are labelled by final evolution and walk to hatch (giveegg, NOT givemon).
@ Stock: pool of 9, one random egg per tier (1 Common + 1 Uncommon + 1 Rare),
@ plus a 1-in-20 super-rare Hydreigon egg. Stock is rolled ONCE PER DAY (RTC day count
@ via the GetLocalDayCount special) and saved in persistent vars, so talking to the
@ clerk again the same day shows the same 3 eggs; it only changes when the day does.
@ VAR_PETALBURG_EGG_STOCK_DAY = day the stock was rolled for; VAR_PETALBURG_EGG_COMMON /
@ VAR_PETALBURG_EGG_UNCOMMON / VAR_PETALBURG_EGG_RARE = today's picks (0-2 per tier);
@ VAR_PETALBURG_EGG_SUPER = 1 if the Hydreigon egg is in stock today (1-in-20 roll), else 0.
@ The list is a scrolling dynmultichoice (same pattern as the Move Relearner):
@ pick an egg from the list, confirm Yes/No, then the existing buy checks run.
@ One egg per talk — buying, declining, or cancelling ends the talk.
@ Saying No to a confirm goes back to the list so another egg can be picked.
PetalburgCity_Mart_EventScript_EggSeller::
	lock
	faceplayer
	showmoneybox 0, 0
	specialvar VAR_RESULT, GetLocalDayCount
	goto_if_eq VAR_RESULT, VAR_PETALBURG_EGG_STOCK_DAY, PetalburgCity_Mart_EventScript_EggSellerList
	@ New day — roll fresh stock and save it in the persistent vars.
	copyvar VAR_PETALBURG_EGG_STOCK_DAY, VAR_RESULT
	random 20
	goto_if_eq VAR_RESULT, 0, PetalburgCity_Mart_EventScript_EggSellerRollHydreigon
	setvar VAR_PETALBURG_EGG_SUPER, 0
	goto PetalburgCity_Mart_EventScript_EggSellerRollTiers
	end

PetalburgCity_Mart_EventScript_EggSellerRollHydreigon::
	setvar VAR_PETALBURG_EGG_SUPER, 1
PetalburgCity_Mart_EventScript_EggSellerRollTiers::
	random 3
	copyvar VAR_PETALBURG_EGG_COMMON, VAR_RESULT
	random 3
	copyvar VAR_PETALBURG_EGG_UNCOMMON, VAR_RESULT
	random 3
	copyvar VAR_PETALBURG_EGG_RARE, VAR_RESULT
	msgbox PetalburgCity_Mart_Text_EggSellerIntro, MSGBOX_DEFAULT
	goto PetalburgCity_Mart_EventScript_EggSellerList
	end

@ Push the picked Common egg (slot 0), then the picked Uncommon (slot 1),
@ then the picked Rare (slot 2), then Hydreigon (slot 3) if the roll hit, then CANCEL (slot 4).
PetalburgCity_Mart_EventScript_EggSellerList::
	goto_if_eq VAR_PETALBURG_EGG_COMMON, 0, PetalburgCity_Mart_EventScript_EggSellerListCommonMachamp
	goto_if_eq VAR_PETALBURG_EGG_COMMON, 1, PetalburgCity_Mart_EventScript_EggSellerListCommonShiftry
	dynmultipush PetalburgCity_Mart_Text_EggListWhiscash, 0
	goto PetalburgCity_Mart_EventScript_EggSellerListUncommon
	end

PetalburgCity_Mart_EventScript_EggSellerListCommonMachamp::
	dynmultipush PetalburgCity_Mart_Text_EggListMachamp, 0
	goto PetalburgCity_Mart_EventScript_EggSellerListUncommon
	end

PetalburgCity_Mart_EventScript_EggSellerListCommonShiftry::
	dynmultipush PetalburgCity_Mart_Text_EggListShiftry, 0
	goto PetalburgCity_Mart_EventScript_EggSellerListUncommon
	end

PetalburgCity_Mart_EventScript_EggSellerListUncommon::
	goto_if_eq VAR_PETALBURG_EGG_UNCOMMON, 0, PetalburgCity_Mart_EventScript_EggSellerListUncommonHariyama
	goto_if_eq VAR_PETALBURG_EGG_UNCOMMON, 1, PetalburgCity_Mart_EventScript_EggSellerListUncommonCacturne
	dynmultipush PetalburgCity_Mart_Text_EggListQuagsire, 1
	goto PetalburgCity_Mart_EventScript_EggSellerListRare
	end

PetalburgCity_Mart_EventScript_EggSellerListUncommonHariyama::
	dynmultipush PetalburgCity_Mart_Text_EggListHariyama, 1
	goto PetalburgCity_Mart_EventScript_EggSellerListRare
	end

PetalburgCity_Mart_EventScript_EggSellerListUncommonCacturne::
	dynmultipush PetalburgCity_Mart_Text_EggListCacturne, 1
	goto PetalburgCity_Mart_EventScript_EggSellerListRare
	end

PetalburgCity_Mart_EventScript_EggSellerListRare::
	goto_if_eq VAR_PETALBURG_EGG_RARE, 0, PetalburgCity_Mart_EventScript_EggSellerListRareTyranitar
	goto_if_eq VAR_PETALBURG_EGG_RARE, 1, PetalburgCity_Mart_EventScript_EggSellerListRareMetagross
	dynmultipush PetalburgCity_Mart_Text_EggListDragonite, 2
	goto PetalburgCity_Mart_EventScript_EggSellerListHydreigon
	end

PetalburgCity_Mart_EventScript_EggSellerListRareTyranitar::
	dynmultipush PetalburgCity_Mart_Text_EggListTyranitar, 2
	goto PetalburgCity_Mart_EventScript_EggSellerListHydreigon
	end

PetalburgCity_Mart_EventScript_EggSellerListRareMetagross::
	dynmultipush PetalburgCity_Mart_Text_EggListMetagross, 2
	goto PetalburgCity_Mart_EventScript_EggSellerListHydreigon
	end

PetalburgCity_Mart_EventScript_EggSellerListHydreigon::
	goto_if_eq VAR_PETALBURG_EGG_SUPER, 1, PetalburgCity_Mart_EventScript_EggSellerListHydreigonPush
	goto PetalburgCity_Mart_EventScript_EggSellerListNoHydreigon
	end

PetalburgCity_Mart_EventScript_EggSellerListHydreigonPush::
	dynmultipush PetalburgCity_Mart_Text_EggListHydreigon, 3
PetalburgCity_Mart_EventScript_EggSellerListNoHydreigon::
	dynmultipush PetalburgCity_Mart_Text_EggListCancel, 4
	dynmultistack 0, 3, FALSE, 3, 0, 0, DYN_MULTICHOICE_CB_NONE
	switch VAR_RESULT
	case 0, PetalburgCity_Mart_EventScript_EggSellerCommonPick
	case 1, PetalburgCity_Mart_EventScript_EggSellerUncommonPick
	case 2, PetalburgCity_Mart_EventScript_EggSellerRarePick
	case 3, PetalburgCity_Mart_EventScript_EggSellerHydreigon
	case 4, PetalburgCity_Mart_EventScript_EggSellerDecline
	case MULTI_B_PRESSED, PetalburgCity_Mart_EventScript_EggSellerDecline
	end

@ Slot 0/1/2 is whichever egg of that tier was picked this talk.
PetalburgCity_Mart_EventScript_EggSellerCommonPick::
	goto_if_eq VAR_PETALBURG_EGG_COMMON, 0, PetalburgCity_Mart_EventScript_EggSellerMachamp
	goto_if_eq VAR_PETALBURG_EGG_COMMON, 1, PetalburgCity_Mart_EventScript_EggSellerShiftry
	goto PetalburgCity_Mart_EventScript_EggSellerWhiscash
	end

PetalburgCity_Mart_EventScript_EggSellerUncommonPick::
	goto_if_eq VAR_PETALBURG_EGG_UNCOMMON, 0, PetalburgCity_Mart_EventScript_EggSellerHariyama
	goto_if_eq VAR_PETALBURG_EGG_UNCOMMON, 1, PetalburgCity_Mart_EventScript_EggSellerCacturne
	goto PetalburgCity_Mart_EventScript_EggSellerQuagsire
	end

PetalburgCity_Mart_EventScript_EggSellerRarePick::
	goto_if_eq VAR_PETALBURG_EGG_RARE, 0, PetalburgCity_Mart_EventScript_EggSellerTyranitar
	goto_if_eq VAR_PETALBURG_EGG_RARE, 1, PetalburgCity_Mart_EventScript_EggSellerMetagross
	goto PetalburgCity_Mart_EventScript_EggSellerDragonite
	end

PetalburgCity_Mart_EventScript_EggSellerHydreigon::
	msgbox PetalburgCity_Mart_Text_EggSellerHydreigon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, PetalburgCity_Mart_EventScript_EggSellerList
	goto PetalburgCity_Mart_EventScript_BuyHydreigonEgg
	end

PetalburgCity_Mart_EventScript_EggSellerMachamp::
	msgbox PetalburgCity_Mart_Text_EggSellerMachamp, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, PetalburgCity_Mart_EventScript_EggSellerList
	goto PetalburgCity_Mart_EventScript_BuyMachampEgg
	end

PetalburgCity_Mart_EventScript_EggSellerHariyama::
	msgbox PetalburgCity_Mart_Text_EggSellerHariyama, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, PetalburgCity_Mart_EventScript_EggSellerList
	goto PetalburgCity_Mart_EventScript_BuyHariyamaEgg
	end

PetalburgCity_Mart_EventScript_EggSellerTyranitar::
	msgbox PetalburgCity_Mart_Text_EggSellerTyranitar, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, PetalburgCity_Mart_EventScript_EggSellerList
	goto PetalburgCity_Mart_EventScript_BuyTyranitarEgg
	end

PetalburgCity_Mart_EventScript_EggSellerShiftry::
	msgbox PetalburgCity_Mart_Text_EggSellerShiftry, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, PetalburgCity_Mart_EventScript_EggSellerList
	goto PetalburgCity_Mart_EventScript_BuyShiftryEgg
	end

PetalburgCity_Mart_EventScript_EggSellerWhiscash::
	msgbox PetalburgCity_Mart_Text_EggSellerWhiscash, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, PetalburgCity_Mart_EventScript_EggSellerList
	goto PetalburgCity_Mart_EventScript_BuyWhiscashEgg
	end

PetalburgCity_Mart_EventScript_EggSellerCacturne::
	msgbox PetalburgCity_Mart_Text_EggSellerCacturne, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, PetalburgCity_Mart_EventScript_EggSellerList
	goto PetalburgCity_Mart_EventScript_BuyCacturneEgg
	end

PetalburgCity_Mart_EventScript_EggSellerQuagsire::
	msgbox PetalburgCity_Mart_Text_EggSellerQuagsire, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, PetalburgCity_Mart_EventScript_EggSellerList
	goto PetalburgCity_Mart_EventScript_BuyQuagsireEgg
	end

PetalburgCity_Mart_EventScript_EggSellerMetagross::
	msgbox PetalburgCity_Mart_Text_EggSellerMetagross, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, PetalburgCity_Mart_EventScript_EggSellerList
	goto PetalburgCity_Mart_EventScript_BuyMetagrossEgg
	end

PetalburgCity_Mart_EventScript_EggSellerDragonite::
	msgbox PetalburgCity_Mart_Text_EggSellerDragonite, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, PetalburgCity_Mart_EventScript_EggSellerList
	goto PetalburgCity_Mart_EventScript_BuyDragoniteEgg
	end

PetalburgCity_Mart_EventScript_BuyMachampEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, PetalburgCity_Mart_EventScript_EggSellerNoRoom
	checkmoney 500
	goto_if_eq VAR_RESULT, FALSE, PetalburgCity_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 500
	updatemoneybox
	msgbox PetalburgCity_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message PetalburgCity_Mart_Text_ReceivedMachampEgg
	waitfanfare
	giveegg SPECIES_MACHOP
	goto PetalburgCity_Mart_EventScript_EggSellerEnd
	end

PetalburgCity_Mart_EventScript_BuyHariyamaEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, PetalburgCity_Mart_EventScript_EggSellerNoRoom
	checkmoney 1500
	goto_if_eq VAR_RESULT, FALSE, PetalburgCity_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 1500
	updatemoneybox
	msgbox PetalburgCity_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message PetalburgCity_Mart_Text_ReceivedHariyamaEgg
	waitfanfare
	giveegg SPECIES_MAKUHITA
	goto PetalburgCity_Mart_EventScript_EggSellerEnd
	end

PetalburgCity_Mart_EventScript_BuyTyranitarEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, PetalburgCity_Mart_EventScript_EggSellerNoRoom
	checkmoney 3000
	goto_if_eq VAR_RESULT, FALSE, PetalburgCity_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 3000
	updatemoneybox
	msgbox PetalburgCity_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message PetalburgCity_Mart_Text_ReceivedTyranitarEgg
	waitfanfare
	giveegg SPECIES_LARVITAR
	goto PetalburgCity_Mart_EventScript_EggSellerEnd
	end

PetalburgCity_Mart_EventScript_BuyHydreigonEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, PetalburgCity_Mart_EventScript_EggSellerNoRoom
	checkmoney 10000
	goto_if_eq VAR_RESULT, FALSE, PetalburgCity_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 10000
	updatemoneybox
	msgbox PetalburgCity_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message PetalburgCity_Mart_Text_ReceivedHydreigonEgg
	waitfanfare
	giveegg SPECIES_DEINO
	goto PetalburgCity_Mart_EventScript_EggSellerEnd
	end

PetalburgCity_Mart_EventScript_BuyShiftryEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, PetalburgCity_Mart_EventScript_EggSellerNoRoom
	checkmoney 500
	goto_if_eq VAR_RESULT, FALSE, PetalburgCity_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 500
	updatemoneybox
	msgbox PetalburgCity_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message PetalburgCity_Mart_Text_ReceivedShiftryEgg
	waitfanfare
	giveegg SPECIES_SEEDOT
	goto PetalburgCity_Mart_EventScript_EggSellerEnd
	end

PetalburgCity_Mart_EventScript_BuyWhiscashEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, PetalburgCity_Mart_EventScript_EggSellerNoRoom
	checkmoney 500
	goto_if_eq VAR_RESULT, FALSE, PetalburgCity_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 500
	updatemoneybox
	msgbox PetalburgCity_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message PetalburgCity_Mart_Text_ReceivedWhiscashEgg
	waitfanfare
	giveegg SPECIES_BARBOACH
	goto PetalburgCity_Mart_EventScript_EggSellerEnd
	end

PetalburgCity_Mart_EventScript_BuyCacturneEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, PetalburgCity_Mart_EventScript_EggSellerNoRoom
	checkmoney 1500
	goto_if_eq VAR_RESULT, FALSE, PetalburgCity_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 1500
	updatemoneybox
	msgbox PetalburgCity_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message PetalburgCity_Mart_Text_ReceivedCacturneEgg
	waitfanfare
	giveegg SPECIES_CACNEA
	goto PetalburgCity_Mart_EventScript_EggSellerEnd
	end

PetalburgCity_Mart_EventScript_BuyQuagsireEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, PetalburgCity_Mart_EventScript_EggSellerNoRoom
	checkmoney 1500
	goto_if_eq VAR_RESULT, FALSE, PetalburgCity_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 1500
	updatemoneybox
	msgbox PetalburgCity_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message PetalburgCity_Mart_Text_ReceivedQuagsireEgg
	waitfanfare
	giveegg SPECIES_WOOPER
	goto PetalburgCity_Mart_EventScript_EggSellerEnd
	end

PetalburgCity_Mart_EventScript_BuyMetagrossEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, PetalburgCity_Mart_EventScript_EggSellerNoRoom
	checkmoney 3000
	goto_if_eq VAR_RESULT, FALSE, PetalburgCity_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 3000
	updatemoneybox
	msgbox PetalburgCity_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message PetalburgCity_Mart_Text_ReceivedMetagrossEgg
	waitfanfare
	giveegg SPECIES_BELDUM
	goto PetalburgCity_Mart_EventScript_EggSellerEnd
	end

PetalburgCity_Mart_EventScript_BuyDragoniteEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, PetalburgCity_Mart_EventScript_EggSellerNoRoom
	checkmoney 3000
	goto_if_eq VAR_RESULT, FALSE, PetalburgCity_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 3000
	updatemoneybox
	msgbox PetalburgCity_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message PetalburgCity_Mart_Text_ReceivedDragoniteEgg
	waitfanfare
	giveegg SPECIES_DRATINI
	goto PetalburgCity_Mart_EventScript_EggSellerEnd
	end

PetalburgCity_Mart_EventScript_EggSellerDecline::
	msgbox PetalburgCity_Mart_Text_EggSellerDecline, MSGBOX_DEFAULT
	goto PetalburgCity_Mart_EventScript_EggSellerEnd
	end

PetalburgCity_Mart_EventScript_EggSellerNoMoney::
	msgbox PetalburgCity_Mart_Text_EggSellerNoMoney, MSGBOX_DEFAULT
	goto PetalburgCity_Mart_EventScript_EggSellerEnd
	end

PetalburgCity_Mart_EventScript_EggSellerNoRoom::
	msgbox PetalburgCity_Mart_Text_EggSellerNoRoom, MSGBOX_DEFAULT
	goto PetalburgCity_Mart_EventScript_EggSellerEnd
	end

PetalburgCity_Mart_EventScript_EggSellerEnd::
	hidemoneybox
	release
	end

PetalburgCity_Mart_Text_EggSellerIntro:
	.string "Welcome! I sell POKéMON EGGS.\p"
	.string "They're labelled by what\n"
	.string "they hatch into.\p"
	.string "The eggs need walking to hatch.\n"
	.string "Take a look at what I have today!\p"
	.string "A girl came in last week and\n"
	.string "bought the DRAGONITE EGG.$"

@ Scrolling egg list entries (one line each — the price is part of the entry).
PetalburgCity_Mart_Text_EggListMachamp:
	.string "MACHAMP EGG ¥500$"

PetalburgCity_Mart_Text_EggListShiftry:
	.string "SHIFTRY EGG ¥500$"

PetalburgCity_Mart_Text_EggListWhiscash:
	.string "WHISCASH EGG ¥500$"

PetalburgCity_Mart_Text_EggListHariyama:
	.string "HARIYAMA EGG ¥1,500$"

PetalburgCity_Mart_Text_EggListCacturne:
	.string "CACTURNE EGG ¥1,500$"

PetalburgCity_Mart_Text_EggListQuagsire:
	.string "QUAGSIRE EGG ¥1,500$"

PetalburgCity_Mart_Text_EggListTyranitar:
	.string "TYRANITAR EGG ¥3,000$"

PetalburgCity_Mart_Text_EggListMetagross:
	.string "METAGROSS EGG ¥3,000$"

PetalburgCity_Mart_Text_EggListDragonite:
	.string "DRAGONITE EGG ¥3,000$"

PetalburgCity_Mart_Text_EggListHydreigon:
	.string "HYDREIGON EGG ¥10,000$"

PetalburgCity_Mart_Text_EggListCancel:
	.string "CANCEL$"

PetalburgCity_Mart_Text_EggSellerMachamp:
	.string "A MACHAMP EGG - ¥500.\n"
	.string "It hatches into a MACHOP. Want it?$"

PetalburgCity_Mart_Text_EggSellerHariyama:
	.string "A HARIYAMA EGG - ¥1,500.\n"
	.string "It hatches into a MAKUHITA. Want it?$"

PetalburgCity_Mart_Text_EggSellerTyranitar:
	.string "A TYRANITAR EGG - ¥3,000.\n"
	.string "It hatches into a LARVITAR. Want it?$"

PetalburgCity_Mart_Text_EggSellerHydreigon:
	.string "Wait... a HYDREIGON EGG - ¥10,000!\n"
	.string "It hatches into a DEINO. Want it?$"

PetalburgCity_Mart_Text_EggSellerShiftry:
	.string "A SHIFTRY EGG - ¥500.\n"
	.string "It hatches into a SEEDOT. Want it?$"

PetalburgCity_Mart_Text_EggSellerWhiscash:
	.string "A WHISCASH EGG - ¥500.\n"
	.string "It hatches into a BARBOACH. Want it?$"

PetalburgCity_Mart_Text_EggSellerCacturne:
	.string "A CACTURNE EGG - ¥1,500.\n"
	.string "It hatches into a CACNEA. Want it?$"

PetalburgCity_Mart_Text_EggSellerQuagsire:
	.string "A QUAGSIRE EGG - ¥1,500.\n"
	.string "It hatches into a WOOPER. Want it?$"

PetalburgCity_Mart_Text_EggSellerMetagross:
	.string "A METAGROSS EGG - ¥3,000.\n"
	.string "It hatches into a BELDUM. Want it?$"

PetalburgCity_Mart_Text_EggSellerDragonite:
	.string "A DRAGONITE EGG - ¥3,000.\n"
	.string "It hatches into a DRATINI. Want it?$"

PetalburgCity_Mart_Text_EggSellerBought:
	.string "Pleasure doing business!\n"
	.string "Walk plenty and it'll hatch soon.$"

PetalburgCity_Mart_Text_EggSellerDecline:
	.string "No worries! Come back anytime\n"
	.string "if you change your mind.$"

PetalburgCity_Mart_Text_EggSellerNoMoney:
	.string "You don't have enough money\n"
	.string "for that egg.$"

PetalburgCity_Mart_Text_EggSellerNoRoom:
	.string "Your party is full!\n"
	.string "Make room and come back.$"

PetalburgCity_Mart_Text_ReceivedMachampEgg:
	.string "{PLAYER} received the MACHAMP EGG!$"

PetalburgCity_Mart_Text_ReceivedHariyamaEgg:
	.string "{PLAYER} received the HARIYAMA EGG!$"

PetalburgCity_Mart_Text_ReceivedTyranitarEgg:
	.string "{PLAYER} received the TYRANITAR EGG!$"

PetalburgCity_Mart_Text_ReceivedHydreigonEgg:
	.string "{PLAYER} received the HYDREIGON EGG!$"

PetalburgCity_Mart_Text_ReceivedShiftryEgg:
	.string "{PLAYER} received the SHIFTRY EGG!$"

PetalburgCity_Mart_Text_ReceivedWhiscashEgg:
	.string "{PLAYER} received the WHISCASH EGG!$"

PetalburgCity_Mart_Text_ReceivedCacturneEgg:
	.string "{PLAYER} received the CACTURNE EGG!$"

PetalburgCity_Mart_Text_ReceivedQuagsireEgg:
	.string "{PLAYER} received the QUAGSIRE EGG!$"

PetalburgCity_Mart_Text_ReceivedMetagrossEgg:
	.string "{PLAYER} received the METAGROSS EGG!$"

PetalburgCity_Mart_Text_ReceivedDragoniteEgg:
	.string "{PLAYER} received the DRAGONITE EGG!$"
