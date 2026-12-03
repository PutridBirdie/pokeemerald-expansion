LavaridgeTown_Mart_MapScripts::
	.byte 0

LavaridgeTown_Mart_EventScript_Clerk::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	dynmultipush LavaridgeTown_Mart_Text_ClerkChoiceItems, 0
	dynmultipush LavaridgeTown_Mart_Text_ClerkChoiceEggs, 1
	dynmultipush LavaridgeTown_Mart_Text_ClerkChoiceLeave, 2
	dynmultistack 0, 3, FALSE, 3, 0, 0, DYN_MULTICHOICE_CB_NONE
	switch VAR_RESULT
	case 0, LavaridgeTown_Mart_EventScript_ClerkShop
	case 1, LavaridgeTown_Mart_EventScript_EggSeller
	case 2, LavaridgeTown_Mart_EventScript_ClerkLeave
	case MULTI_B_PRESSED, LavaridgeTown_Mart_EventScript_ClerkLeave
	end

LavaridgeTown_Mart_EventScript_ClerkShop::
	pokemart LavaridgeTown_Mart_Pokemart
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_Mart_EventScript_ClerkLeave::
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

LavaridgeTown_Mart_Text_ClerkChoiceItems:
	.string "BUY ITEMS$"

LavaridgeTown_Mart_Text_ClerkChoiceEggs:
	.string "BUY EGGS$"

LavaridgeTown_Mart_Text_ClerkChoiceLeave:
	.string "LEAVE$"

	.align 2
LavaridgeTown_Mart_Pokemart:
	.2byte ITEM_GREAT_BALL
	.2byte ITEM_SUPER_POTION
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_AWAKENING
	.2byte ITEM_BURN_HEAL
	.2byte ITEM_REVIVE
	.2byte ITEM_SUPER_REPEL
	.2byte ITEM_X_SPEED
	pokemartlistend

LavaridgeTown_Mart_EventScript_ExpertM::
	msgbox LavaridgeTown_Mart_Text_XSpeedFirstStrike, MSGBOX_NPC
	end

LavaridgeTown_Mart_EventScript_OldWoman::
	msgbox LavaridgeTown_Mart_Text_LocalSpecialtyOnMtChimney, MSGBOX_NPC
	end

LavaridgeTown_Mart_Text_XSpeedFirstStrike:
	.string "Use X SPEED to add to a POKéMON's\n"
	.string "SPEED in battle.\p"
	.string "That will help it get in the first\n"
	.string "strike--a decided advantage!$"

LavaridgeTown_Mart_Text_LocalSpecialtyOnMtChimney:
	.string "On MT. CHIMNEY's peak, there's a local\n"
	.string "specialty that you can buy only there.\p"
	.string "Give it to a POKéMON--it will be elated.$"

@ Mart Egg Seller — MONEY for Pokemon (Brodie decided 3 Dec 2026: money for Mart, tokens for gacha).
@ Eggs are labelled by final evolution and walk to hatch (giveegg, NOT givemon).
@ Stock: pool of 9, one random egg per tier (1 Common + 1 Uncommon + 1 Rare),
@ plus a 1-in-20 super-rare Urshifu egg. Stock is rolled ONCE PER DAY (RTC day count
@ via the GetLocalDayCount special) and saved in persistent vars, so talking to the
@ clerk again the same day shows the same 3 eggs; it only changes when the day does.
@ VAR_LAVARIDGE_EGG_STOCK_DAY = day the stock was rolled for; VAR_LAVARIDGE_EGG_COMMON /
@ VAR_LAVARIDGE_EGG_UNCOMMON / VAR_LAVARIDGE_EGG_RARE = today's picks (0-2 per tier);
@ VAR_LAVARIDGE_EGG_SUPER = 1 if the Urshifu egg is in stock today (1-in-20 roll), else 0.
@ The list is a scrolling dynmultichoice (same pattern as the Move Relearner):
@ pick an egg from the list, confirm Yes/No, then the existing buy checks run.
@ One egg per talk — buying, declining, or cancelling ends the talk.
@ Saying No to a confirm goes back to the list so another egg can be picked.
LavaridgeTown_Mart_EventScript_EggSeller::
	lock
	faceplayer
	showmoneybox 0, 0
	specialvar VAR_RESULT, GetLocalDayCount
	goto_if_eq VAR_RESULT, VAR_LAVARIDGE_EGG_STOCK_DAY, LavaridgeTown_Mart_EventScript_EggSellerList
	@ New day — roll fresh stock and save it in the persistent vars.
	copyvar VAR_LAVARIDGE_EGG_STOCK_DAY, VAR_RESULT
	random 20
	goto_if_eq VAR_RESULT, 0, LavaridgeTown_Mart_EventScript_EggSellerRollUrshifu
	setvar VAR_LAVARIDGE_EGG_SUPER, 0
	goto LavaridgeTown_Mart_EventScript_EggSellerRollTiers
	end

LavaridgeTown_Mart_EventScript_EggSellerRollUrshifu::
	setvar VAR_LAVARIDGE_EGG_SUPER, 1
LavaridgeTown_Mart_EventScript_EggSellerRollTiers::
	random 3
	copyvar VAR_LAVARIDGE_EGG_COMMON, VAR_RESULT
	random 3
	copyvar VAR_LAVARIDGE_EGG_UNCOMMON, VAR_RESULT
	random 3
	copyvar VAR_LAVARIDGE_EGG_RARE, VAR_RESULT
	msgbox LavaridgeTown_Mart_Text_EggSellerIntro, MSGBOX_DEFAULT
	goto LavaridgeTown_Mart_EventScript_EggSellerList
	end

@ Push the picked Common egg (slot 0), then the picked Uncommon (slot 1),
@ then the picked Rare (slot 2), then Urshifu (slot 3) if the roll hit, then CANCEL (slot 4).
LavaridgeTown_Mart_EventScript_EggSellerList::
	goto_if_eq VAR_LAVARIDGE_EGG_COMMON, 0, LavaridgeTown_Mart_EventScript_EggSellerListCommonPrimeape
	goto_if_eq VAR_LAVARIDGE_EGG_COMMON, 1, LavaridgeTown_Mart_EventScript_EggSellerListCommonHitmonlee
	dynmultipush LavaridgeTown_Mart_Text_EggListHitmonchan, 0
	goto LavaridgeTown_Mart_EventScript_EggSellerListUncommon
	end

LavaridgeTown_Mart_EventScript_EggSellerListCommonPrimeape::
	dynmultipush LavaridgeTown_Mart_Text_EggListPrimeape, 0
	goto LavaridgeTown_Mart_EventScript_EggSellerListUncommon
	end

LavaridgeTown_Mart_EventScript_EggSellerListCommonHitmonlee::
	dynmultipush LavaridgeTown_Mart_Text_EggListHitmonlee, 0
	goto LavaridgeTown_Mart_EventScript_EggSellerListUncommon
	end

LavaridgeTown_Mart_EventScript_EggSellerListUncommon::
	goto_if_eq VAR_LAVARIDGE_EGG_UNCOMMON, 0, LavaridgeTown_Mart_EventScript_EggSellerListUncommonMedicham
	goto_if_eq VAR_LAVARIDGE_EGG_UNCOMMON, 1, LavaridgeTown_Mart_EventScript_EggSellerListUncommonToxicroak
	dynmultipush LavaridgeTown_Mart_Text_EggListScrafty, 1
	goto LavaridgeTown_Mart_EventScript_EggSellerListRare
	end

LavaridgeTown_Mart_EventScript_EggSellerListUncommonMedicham::
	dynmultipush LavaridgeTown_Mart_Text_EggListMedicham, 1
	goto LavaridgeTown_Mart_EventScript_EggSellerListRare
	end

LavaridgeTown_Mart_EventScript_EggSellerListUncommonToxicroak::
	dynmultipush LavaridgeTown_Mart_Text_EggListToxicroak, 1
	goto LavaridgeTown_Mart_EventScript_EggSellerListRare
	end

LavaridgeTown_Mart_EventScript_EggSellerListRare::
	goto_if_eq VAR_LAVARIDGE_EGG_RARE, 0, LavaridgeTown_Mart_EventScript_EggSellerListRareLucario
	goto_if_eq VAR_LAVARIDGE_EGG_RARE, 1, LavaridgeTown_Mart_EventScript_EggSellerListRareGallade
	dynmultipush LavaridgeTown_Mart_Text_EggListConkeldurr, 2
	goto LavaridgeTown_Mart_EventScript_EggSellerListUrshifu
	end

LavaridgeTown_Mart_EventScript_EggSellerListRareLucario::
	dynmultipush LavaridgeTown_Mart_Text_EggListLucario, 2
	goto LavaridgeTown_Mart_EventScript_EggSellerListUrshifu
	end

LavaridgeTown_Mart_EventScript_EggSellerListRareGallade::
	dynmultipush LavaridgeTown_Mart_Text_EggListGallade, 2
	goto LavaridgeTown_Mart_EventScript_EggSellerListUrshifu
	end

LavaridgeTown_Mart_EventScript_EggSellerListUrshifu::
	goto_if_eq VAR_LAVARIDGE_EGG_SUPER, 1, LavaridgeTown_Mart_EventScript_EggSellerListUrshifuPush
	goto LavaridgeTown_Mart_EventScript_EggSellerListNoUrshifu
	end

LavaridgeTown_Mart_EventScript_EggSellerListUrshifuPush::
	dynmultipush LavaridgeTown_Mart_Text_EggListUrshifu, 3
LavaridgeTown_Mart_EventScript_EggSellerListNoUrshifu::
	dynmultipush LavaridgeTown_Mart_Text_EggListCancel, 4
	dynmultistack 0, 3, FALSE, 3, 0, 0, DYN_MULTICHOICE_CB_NONE
	switch VAR_RESULT
	case 0, LavaridgeTown_Mart_EventScript_EggSellerCommonPick
	case 1, LavaridgeTown_Mart_EventScript_EggSellerUncommonPick
	case 2, LavaridgeTown_Mart_EventScript_EggSellerRarePick
	case 3, LavaridgeTown_Mart_EventScript_EggSellerUrshifu
	case 4, LavaridgeTown_Mart_EventScript_EggSellerDecline
	case MULTI_B_PRESSED, LavaridgeTown_Mart_EventScript_EggSellerDecline
	end

@ Slot 0/1/2 is whichever egg of that tier was picked this talk.
LavaridgeTown_Mart_EventScript_EggSellerCommonPick::
	goto_if_eq VAR_LAVARIDGE_EGG_COMMON, 0, LavaridgeTown_Mart_EventScript_EggSellerPrimeape
	goto_if_eq VAR_LAVARIDGE_EGG_COMMON, 1, LavaridgeTown_Mart_EventScript_EggSellerHitmonlee
	goto LavaridgeTown_Mart_EventScript_EggSellerHitmonchan
	end

LavaridgeTown_Mart_EventScript_EggSellerUncommonPick::
	goto_if_eq VAR_LAVARIDGE_EGG_UNCOMMON, 0, LavaridgeTown_Mart_EventScript_EggSellerMedicham
	goto_if_eq VAR_LAVARIDGE_EGG_UNCOMMON, 1, LavaridgeTown_Mart_EventScript_EggSellerToxicroak
	goto LavaridgeTown_Mart_EventScript_EggSellerScrafty
	end

LavaridgeTown_Mart_EventScript_EggSellerRarePick::
	goto_if_eq VAR_LAVARIDGE_EGG_RARE, 0, LavaridgeTown_Mart_EventScript_EggSellerLucario
	goto_if_eq VAR_LAVARIDGE_EGG_RARE, 1, LavaridgeTown_Mart_EventScript_EggSellerGallade
	goto LavaridgeTown_Mart_EventScript_EggSellerConkeldurr
	end

LavaridgeTown_Mart_EventScript_EggSellerUrshifu::
	msgbox LavaridgeTown_Mart_Text_EggSellerUrshifu, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, LavaridgeTown_Mart_EventScript_EggSellerList
	goto LavaridgeTown_Mart_EventScript_BuyUrshifuEgg
	end

LavaridgeTown_Mart_EventScript_EggSellerPrimeape::
	msgbox LavaridgeTown_Mart_Text_EggSellerPrimeape, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, LavaridgeTown_Mart_EventScript_EggSellerList
	goto LavaridgeTown_Mart_EventScript_BuyPrimeapeEgg
	end

LavaridgeTown_Mart_EventScript_EggSellerMedicham::
	msgbox LavaridgeTown_Mart_Text_EggSellerMedicham, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, LavaridgeTown_Mart_EventScript_EggSellerList
	goto LavaridgeTown_Mart_EventScript_BuyMedichamEgg
	end

LavaridgeTown_Mart_EventScript_EggSellerLucario::
	msgbox LavaridgeTown_Mart_Text_EggSellerLucario, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, LavaridgeTown_Mart_EventScript_EggSellerList
	goto LavaridgeTown_Mart_EventScript_BuyLucarioEgg
	end

LavaridgeTown_Mart_EventScript_EggSellerHitmonlee::
	msgbox LavaridgeTown_Mart_Text_EggSellerHitmonlee, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, LavaridgeTown_Mart_EventScript_EggSellerList
	goto LavaridgeTown_Mart_EventScript_BuyHitmonleeEgg
	end

LavaridgeTown_Mart_EventScript_EggSellerHitmonchan::
	msgbox LavaridgeTown_Mart_Text_EggSellerHitmonchan, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, LavaridgeTown_Mart_EventScript_EggSellerList
	goto LavaridgeTown_Mart_EventScript_BuyHitmonchanEgg
	end

LavaridgeTown_Mart_EventScript_EggSellerToxicroak::
	msgbox LavaridgeTown_Mart_Text_EggSellerToxicroak, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, LavaridgeTown_Mart_EventScript_EggSellerList
	goto LavaridgeTown_Mart_EventScript_BuyToxicroakEgg
	end

LavaridgeTown_Mart_EventScript_EggSellerScrafty::
	msgbox LavaridgeTown_Mart_Text_EggSellerScrafty, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, LavaridgeTown_Mart_EventScript_EggSellerList
	goto LavaridgeTown_Mart_EventScript_BuyScraftyEgg
	end

LavaridgeTown_Mart_EventScript_EggSellerGallade::
	msgbox LavaridgeTown_Mart_Text_EggSellerGallade, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, LavaridgeTown_Mart_EventScript_EggSellerList
	goto LavaridgeTown_Mart_EventScript_BuyGalladeEgg
	end

LavaridgeTown_Mart_EventScript_EggSellerConkeldurr::
	msgbox LavaridgeTown_Mart_Text_EggSellerConkeldurr, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, LavaridgeTown_Mart_EventScript_EggSellerList
	goto LavaridgeTown_Mart_EventScript_BuyConkeldurrEgg
	end

LavaridgeTown_Mart_EventScript_BuyUrshifuEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, LavaridgeTown_Mart_EventScript_EggSellerNoRoom
	checkmoney 10000
	goto_if_eq VAR_RESULT, FALSE, LavaridgeTown_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 10000
	updatemoneybox
	msgbox LavaridgeTown_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message LavaridgeTown_Mart_Text_ReceivedUrshifuEgg
	waitfanfare
	giveegg SPECIES_KUBFU
	goto LavaridgeTown_Mart_EventScript_EggSellerEnd
	end

LavaridgeTown_Mart_EventScript_BuyPrimeapeEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, LavaridgeTown_Mart_EventScript_EggSellerNoRoom
	checkmoney 500
	goto_if_eq VAR_RESULT, FALSE, LavaridgeTown_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 500
	updatemoneybox
	msgbox LavaridgeTown_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message LavaridgeTown_Mart_Text_ReceivedPrimeapeEgg
	waitfanfare
	giveegg SPECIES_MANKEY
	goto LavaridgeTown_Mart_EventScript_EggSellerEnd
	end

LavaridgeTown_Mart_EventScript_BuyMedichamEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, LavaridgeTown_Mart_EventScript_EggSellerNoRoom
	checkmoney 1500
	goto_if_eq VAR_RESULT, FALSE, LavaridgeTown_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 1500
	updatemoneybox
	msgbox LavaridgeTown_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message LavaridgeTown_Mart_Text_ReceivedMedichamEgg
	waitfanfare
	giveegg SPECIES_MEDITITE
	goto LavaridgeTown_Mart_EventScript_EggSellerEnd
	end

LavaridgeTown_Mart_EventScript_BuyLucarioEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, LavaridgeTown_Mart_EventScript_EggSellerNoRoom
	checkmoney 3000
	goto_if_eq VAR_RESULT, FALSE, LavaridgeTown_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 3000
	updatemoneybox
	msgbox LavaridgeTown_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message LavaridgeTown_Mart_Text_ReceivedLucarioEgg
	waitfanfare
	giveegg SPECIES_RIOLU
	goto LavaridgeTown_Mart_EventScript_EggSellerEnd
	end

LavaridgeTown_Mart_EventScript_BuyHitmonleeEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, LavaridgeTown_Mart_EventScript_EggSellerNoRoom
	checkmoney 500
	goto_if_eq VAR_RESULT, FALSE, LavaridgeTown_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 500
	updatemoneybox
	msgbox LavaridgeTown_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message LavaridgeTown_Mart_Text_ReceivedHitmonleeEgg
	waitfanfare
	giveegg SPECIES_HITMONLEE
	goto LavaridgeTown_Mart_EventScript_EggSellerEnd
	end

LavaridgeTown_Mart_EventScript_BuyHitmonchanEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, LavaridgeTown_Mart_EventScript_EggSellerNoRoom
	checkmoney 500
	goto_if_eq VAR_RESULT, FALSE, LavaridgeTown_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 500
	updatemoneybox
	msgbox LavaridgeTown_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message LavaridgeTown_Mart_Text_ReceivedHitmonchanEgg
	waitfanfare
	giveegg SPECIES_HITMONCHAN
	goto LavaridgeTown_Mart_EventScript_EggSellerEnd
	end

LavaridgeTown_Mart_EventScript_BuyToxicroakEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, LavaridgeTown_Mart_EventScript_EggSellerNoRoom
	checkmoney 1500
	goto_if_eq VAR_RESULT, FALSE, LavaridgeTown_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 1500
	updatemoneybox
	msgbox LavaridgeTown_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message LavaridgeTown_Mart_Text_ReceivedToxicroakEgg
	waitfanfare
	giveegg SPECIES_CROAGUNK
	goto LavaridgeTown_Mart_EventScript_EggSellerEnd
	end

LavaridgeTown_Mart_EventScript_BuyScraftyEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, LavaridgeTown_Mart_EventScript_EggSellerNoRoom
	checkmoney 1500
	goto_if_eq VAR_RESULT, FALSE, LavaridgeTown_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 1500
	updatemoneybox
	msgbox LavaridgeTown_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message LavaridgeTown_Mart_Text_ReceivedScraftyEgg
	waitfanfare
	giveegg SPECIES_SCRAGGY
	goto LavaridgeTown_Mart_EventScript_EggSellerEnd
	end

LavaridgeTown_Mart_EventScript_BuyGalladeEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, LavaridgeTown_Mart_EventScript_EggSellerNoRoom
	checkmoney 3000
	goto_if_eq VAR_RESULT, FALSE, LavaridgeTown_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 3000
	updatemoneybox
	msgbox LavaridgeTown_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message LavaridgeTown_Mart_Text_ReceivedGalladeEgg
	waitfanfare
	giveegg SPECIES_RALTS
	goto LavaridgeTown_Mart_EventScript_EggSellerEnd
	end

LavaridgeTown_Mart_EventScript_BuyConkeldurrEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, LavaridgeTown_Mart_EventScript_EggSellerNoRoom
	checkmoney 3000
	goto_if_eq VAR_RESULT, FALSE, LavaridgeTown_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 3000
	updatemoneybox
	msgbox LavaridgeTown_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message LavaridgeTown_Mart_Text_ReceivedConkeldurrEgg
	waitfanfare
	giveegg SPECIES_TIMBURR
	goto LavaridgeTown_Mart_EventScript_EggSellerEnd
	end

LavaridgeTown_Mart_EventScript_EggSellerDecline::
	msgbox LavaridgeTown_Mart_Text_EggSellerDecline, MSGBOX_DEFAULT
	goto LavaridgeTown_Mart_EventScript_EggSellerEnd
	end

LavaridgeTown_Mart_EventScript_EggSellerNoMoney::
	msgbox LavaridgeTown_Mart_Text_EggSellerNoMoney, MSGBOX_DEFAULT
	goto LavaridgeTown_Mart_EventScript_EggSellerEnd
	end

LavaridgeTown_Mart_EventScript_EggSellerNoRoom::
	msgbox LavaridgeTown_Mart_Text_EggSellerNoRoom, MSGBOX_DEFAULT
	goto LavaridgeTown_Mart_EventScript_EggSellerEnd
	end

LavaridgeTown_Mart_EventScript_EggSellerEnd::
	hidemoneybox
	release
	end

LavaridgeTown_Mart_Text_EggSellerIntro:
	.string "Welcome! I sell POKéMON EGGS here.\n"
	.string "They're labelled by what they hatch into.\p"
	.string "The eggs need walking to hatch.\n"
	.string "Take a look at what I have today!$"

@ Scrolling egg list entries (one line each — the price is part of the entry).
LavaridgeTown_Mart_Text_EggListPrimeape:
	.string "PRIMEAPE EGG ¥500$"

LavaridgeTown_Mart_Text_EggListHitmonlee:
	.string "HITMONLEE EGG ¥500$"

LavaridgeTown_Mart_Text_EggListHitmonchan:
	.string "HITMONCHAN EGG ¥500$"

LavaridgeTown_Mart_Text_EggListMedicham:
	.string "MEDICHAM EGG ¥1,500$"

LavaridgeTown_Mart_Text_EggListToxicroak:
	.string "TOXICROAK EGG ¥1,500$"

LavaridgeTown_Mart_Text_EggListScrafty:
	.string "SCRAFTY EGG ¥1,500$"

LavaridgeTown_Mart_Text_EggListLucario:
	.string "LUCARIO EGG ¥3,000$"

LavaridgeTown_Mart_Text_EggListGallade:
	.string "GALLADE EGG ¥3,000$"

LavaridgeTown_Mart_Text_EggListConkeldurr:
	.string "CONKELDURR EGG ¥3,000$"

LavaridgeTown_Mart_Text_EggListUrshifu:
	.string "URSHIFU EGG ¥10,000$"

LavaridgeTown_Mart_Text_EggListCancel:
	.string "CANCEL$"

LavaridgeTown_Mart_Text_EggSellerUrshifu:
	.string "Wait... a URSHIFU EGG - ¥10,000!\n"
	.string "It hatches into a KUBFU. Want it?$"

LavaridgeTown_Mart_Text_EggSellerPrimeape:
	.string "A PRIMEAPE EGG - ¥500.\n"
	.string "It hatches into a MANKEY. Want it?$"

LavaridgeTown_Mart_Text_EggSellerMedicham:
	.string "A MEDICHAM EGG - ¥1,500.\n"
	.string "It hatches into a MEDITITE. Want it?$"

LavaridgeTown_Mart_Text_EggSellerLucario:
	.string "A LUCARIO EGG - ¥3,000.\n"
	.string "It hatches into a RIOLU. Want it?$"

LavaridgeTown_Mart_Text_EggSellerHitmonlee:
	.string "A HITMONLEE EGG - ¥500.\n"
	.string "It hatches into a HITMONLEE. Want it?$"

LavaridgeTown_Mart_Text_EggSellerHitmonchan:
	.string "A HITMONCHAN EGG - ¥500.\n"
	.string "It hatches into a HITMONCHAN. Want it?$"

LavaridgeTown_Mart_Text_EggSellerToxicroak:
	.string "A TOXICROAK EGG - ¥1,500.\n"
	.string "It hatches into a CROAGUNK. Want it?$"

LavaridgeTown_Mart_Text_EggSellerScrafty:
	.string "A SCRAFTY EGG - ¥1,500.\n"
	.string "It hatches into a SCRAGGY. Want it?$"

LavaridgeTown_Mart_Text_EggSellerGallade:
	.string "A GALLADE EGG - ¥3,000.\n"
	.string "It hatches into a RALTS. Want it?$"

LavaridgeTown_Mart_Text_EggSellerConkeldurr:
	.string "A CONKELDURR EGG - ¥3,000.\n"
	.string "It hatches into a TIMBURR. Want it?$"

LavaridgeTown_Mart_Text_EggSellerBought:
	.string "Pleasure doing business!\n"
	.string "Walk plenty and it'll hatch soon.$"

LavaridgeTown_Mart_Text_EggSellerDecline:
	.string "No worries! Come back anytime\n"
	.string "if you change your mind.$"

LavaridgeTown_Mart_Text_EggSellerNoMoney:
	.string "You don't have enough money\n"
	.string "for that egg.$"

LavaridgeTown_Mart_Text_EggSellerNoRoom:
	.string "Your party is full!\n"
	.string "Make room and come back.$"

LavaridgeTown_Mart_Text_ReceivedUrshifuEgg:
	.string "{PLAYER} received the URSHIFU EGG!$"

LavaridgeTown_Mart_Text_ReceivedPrimeapeEgg:
	.string "{PLAYER} received the PRIMEAPE EGG!$"

LavaridgeTown_Mart_Text_ReceivedMedichamEgg:
	.string "{PLAYER} received the MEDICHAM EGG!$"

LavaridgeTown_Mart_Text_ReceivedLucarioEgg:
	.string "{PLAYER} received the LUCARIO EGG!$"

LavaridgeTown_Mart_Text_ReceivedHitmonleeEgg:
	.string "{PLAYER} received the HITMONLEE EGG!$"

LavaridgeTown_Mart_Text_ReceivedHitmonchanEgg:
	.string "{PLAYER} received the HITMONCHAN EGG!$"

LavaridgeTown_Mart_Text_ReceivedToxicroakEgg:
	.string "{PLAYER} received the TOXICROAK EGG!$"

LavaridgeTown_Mart_Text_ReceivedScraftyEgg:
	.string "{PLAYER} received the SCRAFTY EGG!$"

LavaridgeTown_Mart_Text_ReceivedGalladeEgg:
	.string "{PLAYER} received the GALLADE EGG!$"

LavaridgeTown_Mart_Text_ReceivedConkeldurrEgg:
	.string "{PLAYER} received the CONKELDURR EGG!$"
