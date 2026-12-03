FallarborTown_Mart_MapScripts::
	.byte 0

FallarborTown_Mart_EventScript_Clerk::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	dynmultipush FallarborTown_Mart_Text_ClerkChoiceItems, 0
	dynmultipush FallarborTown_Mart_Text_ClerkChoiceEggs, 1
	dynmultipush FallarborTown_Mart_Text_ClerkChoiceLeave, 2
	dynmultistack 0, 3, FALSE, 3, 0, 0, DYN_MULTICHOICE_CB_NONE
	switch VAR_RESULT
	case 0, FallarborTown_Mart_EventScript_ClerkShop
	case 1, FallarborTown_Mart_EventScript_EggSeller
	case 2, FallarborTown_Mart_EventScript_ClerkLeave
	case MULTI_B_PRESSED, FallarborTown_Mart_EventScript_ClerkLeave
	end

FallarborTown_Mart_EventScript_ClerkShop::
	pokemart FallarborTown_Mart_Pokemart
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

FallarborTown_Mart_EventScript_ClerkLeave::
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

FallarborTown_Mart_Text_ClerkChoiceItems:
	.string "BUY ITEMS$"

FallarborTown_Mart_Text_ClerkChoiceEggs:
	.string "BUY EGGS$"

FallarborTown_Mart_Text_ClerkChoiceLeave:
	.string "LEAVE$"

	.align 2
FallarborTown_Mart_Pokemart:
	.2byte ITEM_GREAT_BALL
	.2byte ITEM_SUPER_POTION
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_ESCAPE_ROPE
	.2byte ITEM_SUPER_REPEL
	.2byte ITEM_X_SP_ATK
	.2byte ITEM_X_SPEED
	.2byte ITEM_X_ATTACK
	.2byte ITEM_X_DEFENSE
	.2byte ITEM_DIRE_HIT
	.2byte ITEM_GUARD_SPEC
	pokemartlistend

FallarborTown_Mart_EventScript_Woman::
	msgbox FallarborTown_Mart_Text_DecidingSkittyEvolve, MSGBOX_NPC
	end

FallarborTown_Mart_EventScript_PokefanM::
	msgbox FallarborTown_Mart_Text_SellNuggetIFound, MSGBOX_NPC
	end

FallarborTown_Mart_EventScript_Skitty::
	lock
	faceplayer
	waitse
	playmoncry SPECIES_SKITTY, CRY_MODE_NORMAL
	msgbox FallarborTown_Mart_Text_Skitty, MSGBOX_DEFAULT
	waitmoncry
	release
	end

FallarborTown_Mart_Text_DecidingSkittyEvolve:
	.string "I'm having a hard time deciding if I\n"
	.string "should make my SKITTY evolve or not.\p"
	.string "I only have to use this MOON STONE,\n"
	.string "but it's so hard to decide…\p"
	.string "If I make it evolve, it will become\n"
	.string "much stronger.\p"
	.string "But it will look so different, too.$"

FallarborTown_Mart_Text_Skitty:
	.string "SKITTY: Miyao?$"

FallarborTown_Mart_Text_SellNuggetIFound:
	.string "This NUGGET I found here…\n"
	.string "I suppose I'll have to sell it, seeing\l"
	.string "as how it has no other use.$"

@ Mart Egg Seller — MONEY for Pokemon (Brodie decided 3 Dec 2026: money for Mart, tokens for gacha).
@ Eggs are labelled by final evolution and walk to hatch (giveegg, NOT givemon).
@ Stock: pool of 9, one random egg per tier (1 Common + 1 Uncommon + 1 Rare),
@ plus a 1-in-20 super-rare Haxorus egg. Stock is rolled ONCE PER DAY (RTC day count
@ via the GetLocalDayCount special) and saved in persistent vars, so talking to the
@ clerk again the same day shows the same 3 eggs; it only changes when the day does.
@ VAR_FALLARBOR_EGG_STOCK_DAY = day the stock was rolled for; VAR_FALLARBOR_EGG_COMMON /
@ VAR_FALLARBOR_EGG_UNCOMMON / VAR_FALLARBOR_EGG_RARE = today's picks (0-2 per tier);
@ VAR_FALLARBOR_EGG_SUPER = 1 if the Haxorus egg is in stock today (1-in-20 roll), else 0.
@ The list is a scrolling dynmultichoice (same pattern as the Move Relearner):
@ pick an egg from the list, confirm Yes/No, then the existing buy checks run.
@ One egg per talk — buying, declining, or cancelling ends the talk.
@ Saying No to a confirm goes back to the list so another egg can be picked.
FallarborTown_Mart_EventScript_EggSeller::
	lock
	faceplayer
	showmoneybox 0, 0
	specialvar VAR_RESULT, GetLocalDayCount
	goto_if_eq VAR_RESULT, VAR_FALLARBOR_EGG_STOCK_DAY, FallarborTown_Mart_EventScript_EggSellerList
	@ New day — roll fresh stock and save it in the persistent vars.
	copyvar VAR_FALLARBOR_EGG_STOCK_DAY, VAR_RESULT
	random 20
	goto_if_eq VAR_RESULT, 0, FallarborTown_Mart_EventScript_EggSellerRollHaxorus
	setvar VAR_FALLARBOR_EGG_SUPER, 0
	goto FallarborTown_Mart_EventScript_EggSellerRollTiers
	end

FallarborTown_Mart_EventScript_EggSellerRollHaxorus::
	setvar VAR_FALLARBOR_EGG_SUPER, 1
FallarborTown_Mart_EventScript_EggSellerRollTiers::
	random 3
	copyvar VAR_FALLARBOR_EGG_COMMON, VAR_RESULT
	random 3
	copyvar VAR_FALLARBOR_EGG_UNCOMMON, VAR_RESULT
	random 3
	copyvar VAR_FALLARBOR_EGG_RARE, VAR_RESULT
	msgbox FallarborTown_Mart_Text_EggSellerIntro, MSGBOX_DEFAULT
	goto FallarborTown_Mart_EventScript_EggSellerList
	end

@ Push the picked Common egg (slot 0), then the picked Uncommon (slot 1),
@ then the picked Rare (slot 2), then Haxorus (slot 3) if the roll hit, then CANCEL (slot 4).
FallarborTown_Mart_EventScript_EggSellerList::
	goto_if_eq VAR_FALLARBOR_EGG_COMMON, 0, FallarborTown_Mart_EventScript_EggSellerListCommonAzumarill
	goto_if_eq VAR_FALLARBOR_EGG_COMMON, 1, FallarborTown_Mart_EventScript_EggSellerListCommonOctillery
	dynmultipush FallarborTown_Mart_Text_EggListVaporeon, 0
	goto FallarborTown_Mart_EventScript_EggSellerListUncommon
	end

FallarborTown_Mart_EventScript_EggSellerListCommonAzumarill::
	dynmultipush FallarborTown_Mart_Text_EggListAzumarill, 0
	goto FallarborTown_Mart_EventScript_EggSellerListUncommon
	end

FallarborTown_Mart_EventScript_EggSellerListCommonOctillery::
	dynmultipush FallarborTown_Mart_Text_EggListOctillery, 0
	goto FallarborTown_Mart_EventScript_EggSellerListUncommon
	end

FallarborTown_Mart_EventScript_EggSellerListUncommon::
	goto_if_eq VAR_FALLARBOR_EGG_UNCOMMON, 0, FallarborTown_Mart_EventScript_EggSellerListUncommonPolitoed
	goto_if_eq VAR_FALLARBOR_EGG_UNCOMMON, 1, FallarborTown_Mart_EventScript_EggSellerListUncommonSlowking
	dynmultipush FallarborTown_Mart_Text_EggListTentacruel, 1
	goto FallarborTown_Mart_EventScript_EggSellerListRare
	end

FallarborTown_Mart_EventScript_EggSellerListUncommonPolitoed::
	dynmultipush FallarborTown_Mart_Text_EggListPolitoed, 1
	goto FallarborTown_Mart_EventScript_EggSellerListRare
	end

FallarborTown_Mart_EventScript_EggSellerListUncommonSlowking::
	dynmultipush FallarborTown_Mart_Text_EggListSlowking, 1
	goto FallarborTown_Mart_EventScript_EggSellerListRare
	end

FallarborTown_Mart_EventScript_EggSellerListRare::
	goto_if_eq VAR_FALLARBOR_EGG_RARE, 0, FallarborTown_Mart_EventScript_EggSellerListRareStarmie
	goto_if_eq VAR_FALLARBOR_EGG_RARE, 1, FallarborTown_Mart_EventScript_EggSellerListRareCrawdaunt
	dynmultipush FallarborTown_Mart_Text_EggListSeismitoad, 2
	goto FallarborTown_Mart_EventScript_EggSellerListHaxorus
	end

FallarborTown_Mart_EventScript_EggSellerListRareStarmie::
	dynmultipush FallarborTown_Mart_Text_EggListStarmie, 2
	goto FallarborTown_Mart_EventScript_EggSellerListHaxorus
	end

FallarborTown_Mart_EventScript_EggSellerListRareCrawdaunt::
	dynmultipush FallarborTown_Mart_Text_EggListCrawdaunt, 2
	goto FallarborTown_Mart_EventScript_EggSellerListHaxorus
	end

FallarborTown_Mart_EventScript_EggSellerListHaxorus::
	goto_if_eq VAR_FALLARBOR_EGG_SUPER, 1, FallarborTown_Mart_EventScript_EggSellerListHaxorusPush
	goto FallarborTown_Mart_EventScript_EggSellerListNoHaxorus
	end

FallarborTown_Mart_EventScript_EggSellerListHaxorusPush::
	dynmultipush FallarborTown_Mart_Text_EggListHaxorus, 3
FallarborTown_Mart_EventScript_EggSellerListNoHaxorus::
	dynmultipush FallarborTown_Mart_Text_EggListCancel, 4
	dynmultistack 0, 3, FALSE, 3, 0, 0, DYN_MULTICHOICE_CB_NONE
	switch VAR_RESULT
	case 0, FallarborTown_Mart_EventScript_EggSellerCommonPick
	case 1, FallarborTown_Mart_EventScript_EggSellerUncommonPick
	case 2, FallarborTown_Mart_EventScript_EggSellerRarePick
	case 3, FallarborTown_Mart_EventScript_EggSellerHaxorus
	case 4, FallarborTown_Mart_EventScript_EggSellerDecline
	case MULTI_B_PRESSED, FallarborTown_Mart_EventScript_EggSellerDecline
	end

@ Slot 0/1/2 is whichever egg of that tier was picked this talk.
FallarborTown_Mart_EventScript_EggSellerCommonPick::
	goto_if_eq VAR_FALLARBOR_EGG_COMMON, 0, FallarborTown_Mart_EventScript_EggSellerAzumarill
	goto_if_eq VAR_FALLARBOR_EGG_COMMON, 1, FallarborTown_Mart_EventScript_EggSellerOctillery
	goto FallarborTown_Mart_EventScript_EggSellerVaporeon
	end

FallarborTown_Mart_EventScript_EggSellerUncommonPick::
	goto_if_eq VAR_FALLARBOR_EGG_UNCOMMON, 0, FallarborTown_Mart_EventScript_EggSellerPolitoed
	goto_if_eq VAR_FALLARBOR_EGG_UNCOMMON, 1, FallarborTown_Mart_EventScript_EggSellerSlowking
	goto FallarborTown_Mart_EventScript_EggSellerTentacruel
	end

FallarborTown_Mart_EventScript_EggSellerRarePick::
	goto_if_eq VAR_FALLARBOR_EGG_RARE, 0, FallarborTown_Mart_EventScript_EggSellerStarmie
	goto_if_eq VAR_FALLARBOR_EGG_RARE, 1, FallarborTown_Mart_EventScript_EggSellerCrawdaunt
	goto FallarborTown_Mart_EventScript_EggSellerSeismitoad
	end

FallarborTown_Mart_EventScript_EggSellerHaxorus::
	msgbox FallarborTown_Mart_Text_EggSellerHaxorus, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FallarborTown_Mart_EventScript_EggSellerList
	goto FallarborTown_Mart_EventScript_BuyHaxorusEgg
	end

FallarborTown_Mart_EventScript_EggSellerAzumarill::
	msgbox FallarborTown_Mart_Text_EggSellerAzumarill, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FallarborTown_Mart_EventScript_EggSellerList
	goto FallarborTown_Mart_EventScript_BuyAzumarillEgg
	end

FallarborTown_Mart_EventScript_EggSellerPolitoed::
	msgbox FallarborTown_Mart_Text_EggSellerPolitoed, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FallarborTown_Mart_EventScript_EggSellerList
	goto FallarborTown_Mart_EventScript_BuyPolitoedEgg
	end

FallarborTown_Mart_EventScript_EggSellerStarmie::
	msgbox FallarborTown_Mart_Text_EggSellerStarmie, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FallarborTown_Mart_EventScript_EggSellerList
	goto FallarborTown_Mart_EventScript_BuyStarmieEgg
	end

FallarborTown_Mart_EventScript_EggSellerOctillery::
	msgbox FallarborTown_Mart_Text_EggSellerOctillery, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FallarborTown_Mart_EventScript_EggSellerList
	goto FallarborTown_Mart_EventScript_BuyOctilleryEgg
	end

FallarborTown_Mart_EventScript_EggSellerVaporeon::
	msgbox FallarborTown_Mart_Text_EggSellerVaporeon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FallarborTown_Mart_EventScript_EggSellerList
	goto FallarborTown_Mart_EventScript_BuyVaporeonEgg
	end

FallarborTown_Mart_EventScript_EggSellerSlowking::
	msgbox FallarborTown_Mart_Text_EggSellerSlowking, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FallarborTown_Mart_EventScript_EggSellerList
	goto FallarborTown_Mart_EventScript_BuySlowkingEgg
	end

FallarborTown_Mart_EventScript_EggSellerTentacruel::
	msgbox FallarborTown_Mart_Text_EggSellerTentacruel, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FallarborTown_Mart_EventScript_EggSellerList
	goto FallarborTown_Mart_EventScript_BuyTentacruelEgg
	end

FallarborTown_Mart_EventScript_EggSellerCrawdaunt::
	msgbox FallarborTown_Mart_Text_EggSellerCrawdaunt, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FallarborTown_Mart_EventScript_EggSellerList
	goto FallarborTown_Mart_EventScript_BuyCrawdauntEgg
	end

FallarborTown_Mart_EventScript_EggSellerSeismitoad::
	msgbox FallarborTown_Mart_Text_EggSellerSeismitoad, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FallarborTown_Mart_EventScript_EggSellerList
	goto FallarborTown_Mart_EventScript_BuySeismitoadEgg
	end

FallarborTown_Mart_EventScript_BuyHaxorusEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, FallarborTown_Mart_EventScript_EggSellerNoRoom
	checkmoney 10000
	goto_if_eq VAR_RESULT, FALSE, FallarborTown_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 10000
	updatemoneybox
	msgbox FallarborTown_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message FallarborTown_Mart_Text_ReceivedHaxorusEgg
	waitfanfare
	giveegg SPECIES_AXEW
	goto FallarborTown_Mart_EventScript_EggSellerEnd
	end

FallarborTown_Mart_EventScript_BuyAzumarillEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, FallarborTown_Mart_EventScript_EggSellerNoRoom
	checkmoney 500
	goto_if_eq VAR_RESULT, FALSE, FallarborTown_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 500
	updatemoneybox
	msgbox FallarborTown_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message FallarborTown_Mart_Text_ReceivedAzumarillEgg
	waitfanfare
	giveegg SPECIES_MARILL
	goto FallarborTown_Mart_EventScript_EggSellerEnd
	end

FallarborTown_Mart_EventScript_BuyPolitoedEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, FallarborTown_Mart_EventScript_EggSellerNoRoom
	checkmoney 1500
	goto_if_eq VAR_RESULT, FALSE, FallarborTown_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 1500
	updatemoneybox
	msgbox FallarborTown_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message FallarborTown_Mart_Text_ReceivedPolitoedEgg
	waitfanfare
	giveegg SPECIES_POLIWHIRL
	goto FallarborTown_Mart_EventScript_EggSellerEnd
	end

FallarborTown_Mart_EventScript_BuyStarmieEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, FallarborTown_Mart_EventScript_EggSellerNoRoom
	checkmoney 3000
	goto_if_eq VAR_RESULT, FALSE, FallarborTown_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 3000
	updatemoneybox
	msgbox FallarborTown_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message FallarborTown_Mart_Text_ReceivedStarmieEgg
	waitfanfare
	giveegg SPECIES_STARYU
	goto FallarborTown_Mart_EventScript_EggSellerEnd
	end

FallarborTown_Mart_EventScript_BuyOctilleryEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, FallarborTown_Mart_EventScript_EggSellerNoRoom
	checkmoney 500
	goto_if_eq VAR_RESULT, FALSE, FallarborTown_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 500
	updatemoneybox
	msgbox FallarborTown_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message FallarborTown_Mart_Text_ReceivedOctilleryEgg
	waitfanfare
	giveegg SPECIES_REMORAID
	goto FallarborTown_Mart_EventScript_EggSellerEnd
	end

FallarborTown_Mart_EventScript_BuyVaporeonEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, FallarborTown_Mart_EventScript_EggSellerNoRoom
	checkmoney 500
	goto_if_eq VAR_RESULT, FALSE, FallarborTown_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 500
	updatemoneybox
	msgbox FallarborTown_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message FallarborTown_Mart_Text_ReceivedVaporeonEgg
	waitfanfare
	giveegg SPECIES_EEVEE
	goto FallarborTown_Mart_EventScript_EggSellerEnd
	end

FallarborTown_Mart_EventScript_BuySlowkingEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, FallarborTown_Mart_EventScript_EggSellerNoRoom
	checkmoney 1500
	goto_if_eq VAR_RESULT, FALSE, FallarborTown_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 1500
	updatemoneybox
	msgbox FallarborTown_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message FallarborTown_Mart_Text_ReceivedSlowkingEgg
	waitfanfare
	giveegg SPECIES_SLOWPOKE
	goto FallarborTown_Mart_EventScript_EggSellerEnd
	end

FallarborTown_Mart_EventScript_BuyTentacruelEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, FallarborTown_Mart_EventScript_EggSellerNoRoom
	checkmoney 1500
	goto_if_eq VAR_RESULT, FALSE, FallarborTown_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 1500
	updatemoneybox
	msgbox FallarborTown_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message FallarborTown_Mart_Text_ReceivedTentacruelEgg
	waitfanfare
	giveegg SPECIES_TENTACOOL
	goto FallarborTown_Mart_EventScript_EggSellerEnd
	end

FallarborTown_Mart_EventScript_BuyCrawdauntEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, FallarborTown_Mart_EventScript_EggSellerNoRoom
	checkmoney 3000
	goto_if_eq VAR_RESULT, FALSE, FallarborTown_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 3000
	updatemoneybox
	msgbox FallarborTown_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message FallarborTown_Mart_Text_ReceivedCrawdauntEgg
	waitfanfare
	giveegg SPECIES_CORPHISH
	goto FallarborTown_Mart_EventScript_EggSellerEnd
	end

FallarborTown_Mart_EventScript_BuySeismitoadEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, FallarborTown_Mart_EventScript_EggSellerNoRoom
	checkmoney 3000
	goto_if_eq VAR_RESULT, FALSE, FallarborTown_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 3000
	updatemoneybox
	msgbox FallarborTown_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message FallarborTown_Mart_Text_ReceivedSeismitoadEgg
	waitfanfare
	giveegg SPECIES_PALPITOAD
	goto FallarborTown_Mart_EventScript_EggSellerEnd
	end

FallarborTown_Mart_EventScript_EggSellerDecline::
	msgbox FallarborTown_Mart_Text_EggSellerDecline, MSGBOX_DEFAULT
	goto FallarborTown_Mart_EventScript_EggSellerEnd
	end

FallarborTown_Mart_EventScript_EggSellerNoMoney::
	msgbox FallarborTown_Mart_Text_EggSellerNoMoney, MSGBOX_DEFAULT
	goto FallarborTown_Mart_EventScript_EggSellerEnd
	end

FallarborTown_Mart_EventScript_EggSellerNoRoom::
	msgbox FallarborTown_Mart_Text_EggSellerNoRoom, MSGBOX_DEFAULT
	goto FallarborTown_Mart_EventScript_EggSellerEnd
	end

FallarborTown_Mart_EventScript_EggSellerEnd::
	hidemoneybox
	release
	end

FallarborTown_Mart_Text_EggSellerIntro:
	.string "Welcome! I sell POKéMON EGGS here.\n"
	.string "They're labelled by what they hatch into.\p"
	.string "The eggs need walking to hatch.\n"
	.string "Take a look at what I have today!$"

@ Scrolling egg list entries (one line each — the price is part of the entry).
FallarborTown_Mart_Text_EggListAzumarill:
	.string "AZUMARILL EGG ¥500$"

FallarborTown_Mart_Text_EggListOctillery:
	.string "OCTILLERY EGG ¥500$"

FallarborTown_Mart_Text_EggListVaporeon:
	.string "VAPOREON EGG ¥500$"

FallarborTown_Mart_Text_EggListPolitoed:
	.string "POLITOED EGG ¥1,500$"

FallarborTown_Mart_Text_EggListSlowking:
	.string "SLOWKING EGG ¥1,500$"

FallarborTown_Mart_Text_EggListTentacruel:
	.string "TENTACRUEL EGG ¥1,500$"

FallarborTown_Mart_Text_EggListStarmie:
	.string "STARMIE EGG ¥3,000$"

FallarborTown_Mart_Text_EggListCrawdaunt:
	.string "CRAWDUNT EGG ¥3,000$"

FallarborTown_Mart_Text_EggListSeismitoad:
	.string "SEISMITOAD EGG ¥3,000$"

FallarborTown_Mart_Text_EggListHaxorus:
	.string "HAXORUS EGG ¥10,000$"

FallarborTown_Mart_Text_EggListCancel:
	.string "CANCEL$"

FallarborTown_Mart_Text_EggSellerHaxorus:
	.string "Wait... a HAXORUS EGG - ¥10,000!\n"
	.string "It hatches into an AXEW. Want it?$"

FallarborTown_Mart_Text_EggSellerAzumarill:
	.string "An AZUMARILL EGG - ¥500.\n"
	.string "It hatches into a MARILL. Want it?$"

FallarborTown_Mart_Text_EggSellerPolitoed:
	.string "A POLITOED EGG - ¥1,500.\n"
	.string "It hatches into a POLIWHIRL. Want it?$"

FallarborTown_Mart_Text_EggSellerStarmie:
	.string "A STARMIE EGG - ¥3,000.\n"
	.string "It hatches into a STARYU. Want it?$"

FallarborTown_Mart_Text_EggSellerOctillery:
	.string "An OCTILLERY EGG - ¥500.\n"
	.string "It hatches into a REMORAID. Want it?$"

FallarborTown_Mart_Text_EggSellerVaporeon:
	.string "A VAPOREON EGG - ¥500.\n"
	.string "It hatches into an EEVEE. Want it?$"

FallarborTown_Mart_Text_EggSellerSlowking:
	.string "A SLOWKING EGG - ¥1,500.\n"
	.string "It hatches into a SLOWPOKE. Want it?$"

FallarborTown_Mart_Text_EggSellerTentacruel:
	.string "A TENTACRUEL EGG - ¥1,500.\n"
	.string "It hatches into a TENTACOOL. Want it?$"

FallarborTown_Mart_Text_EggSellerCrawdaunt:
	.string "A CRAWDUNT EGG - ¥3,000.\n"
	.string "It hatches into a CORPHISH. Want it?$"

FallarborTown_Mart_Text_EggSellerSeismitoad:
	.string "A SEISMITOAD EGG - ¥3,000.\n"
	.string "It hatches into a PALPITOAD. Want it?$"

FallarborTown_Mart_Text_EggSellerBought:
	.string "Pleasure doing business!\n"
	.string "Walk plenty and it'll hatch soon.$"

FallarborTown_Mart_Text_EggSellerDecline:
	.string "No worries! Come back anytime\n"
	.string "if you change your mind.$"

FallarborTown_Mart_Text_EggSellerNoMoney:
	.string "You don't have enough money\n"
	.string "for that egg.$"

FallarborTown_Mart_Text_EggSellerNoRoom:
	.string "Your party is full!\n"
	.string "Make room and come back.$"

FallarborTown_Mart_Text_ReceivedHaxorusEgg:
	.string "{PLAYER} received the HAXORUS EGG!$"

FallarborTown_Mart_Text_ReceivedAzumarillEgg:
	.string "{PLAYER} received the AZUMARILL EGG!$"

FallarborTown_Mart_Text_ReceivedPolitoedEgg:
	.string "{PLAYER} received the POLITOED EGG!$"

FallarborTown_Mart_Text_ReceivedStarmieEgg:
	.string "{PLAYER} received the STARMIE EGG!$"

FallarborTown_Mart_Text_ReceivedOctilleryEgg:
	.string "{PLAYER} received the OCTILLERY EGG!$"

FallarborTown_Mart_Text_ReceivedVaporeonEgg:
	.string "{PLAYER} received the VAPOREON EGG!$"

FallarborTown_Mart_Text_ReceivedSlowkingEgg:
	.string "{PLAYER} received the SLOWKING EGG!$"

FallarborTown_Mart_Text_ReceivedTentacruelEgg:
	.string "{PLAYER} received the TENTACRUEL EGG!$"

FallarborTown_Mart_Text_ReceivedCrawdauntEgg:
	.string "{PLAYER} received the CRAWDUNT EGG!$"

FallarborTown_Mart_Text_ReceivedSeismitoadEgg:
	.string "{PLAYER} received the SEISMITOAD EGG!$"
