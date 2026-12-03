MauvilleCity_Mart_MapScripts::
	.byte 0

MauvilleCity_Mart_EventScript_Clerk::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	dynmultipush MauvilleCity_Mart_Text_ClerkChoiceItems, 0
	dynmultipush MauvilleCity_Mart_Text_ClerkChoiceEggs, 1
	dynmultipush MauvilleCity_Mart_Text_ClerkChoiceLeave, 2
	dynmultistack 0, 3, FALSE, 3, 0, 0, DYN_MULTICHOICE_CB_NONE
	switch VAR_RESULT
	case 0, MauvilleCity_Mart_EventScript_ClerkShop
	case 1, MauvilleCity_Mart_EventScript_EggSeller
	case 2, MauvilleCity_Mart_EventScript_ClerkLeave
	case MULTI_B_PRESSED, MauvilleCity_Mart_EventScript_ClerkLeave
	end

MauvilleCity_Mart_EventScript_ClerkShop::
	pokemart MauvilleCity_Mart_Pokemart
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

MauvilleCity_Mart_EventScript_ClerkLeave::
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

MauvilleCity_Mart_Text_ClerkChoiceItems:
	.string "BUY ITEMS$"

MauvilleCity_Mart_Text_ClerkChoiceEggs:
	.string "BUY EGGS$"

MauvilleCity_Mart_Text_ClerkChoiceLeave:
	.string "LEAVE$"

	.align 2
MauvilleCity_Mart_Pokemart:
	.2byte ITEM_POKE_BALL
	.2byte ITEM_GREAT_BALL
	.2byte ITEM_SUPER_POTION
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_AWAKENING
	.2byte ITEM_X_SPEED
	.2byte ITEM_X_ATTACK
	.2byte ITEM_X_DEFENSE
	.2byte ITEM_GUARD_SPEC
	.2byte ITEM_DIRE_HIT
	.2byte ITEM_X_ACCURACY
	pokemartlistend

MauvilleCity_Mart_EventScript_ExpertM::
	msgbox MauvilleCity_Mart_Text_ItemsToTemporarilyElevateStats, MSGBOX_NPC
	end

MauvilleCity_Mart_EventScript_Man::
	msgbox MauvilleCity_Mart_Text_DecisionsDetermineBattle, MSGBOX_NPC
	end

MauvilleCity_Mart_Text_ItemsToTemporarilyElevateStats:
	.string "There are items that temporarily\n"
	.string "elevate the stats of POKéMON.\p"
	.string "The ones I know you use in battle\n"
	.string "are X ATTACK and X DEFEND…\p"
	.string "I do believe that there are others\n"
	.string "like them.$"

MauvilleCity_Mart_Text_DecisionsDetermineBattle:
	.string "Use a certain move, or use an item\n"
	.string "instead…\p"
	.string "The TRAINER's decisions determine how\n"
	.string "battles turn out, I think.$"

@ Mart Egg Seller — MONEY for Pokemon (Brodie decided 3 Dec 2026: money for Mart, tokens for gacha).
@ Eggs are labelled by final evolution and walk to hatch (giveegg, NOT givemon).
@ Stock: pool of 9, one random egg per tier (1 Common + 1 Uncommon + 1 Rare),
@ plus a 1-in-20 super-rare Goodra egg. Stock is rolled ONCE PER DAY (RTC day count
@ via the GetLocalDayCount special) and saved in persistent vars, so talking to the
@ clerk again the same day shows the same 3 eggs; it only changes when the day does.
@ VAR_MAUVILLE_EGG_STOCK_DAY = day the stock was rolled for; VAR_MAUVILLE_EGG_COMMON /
@ VAR_MAUVILLE_EGG_UNCOMMON / VAR_MAUVILLE_EGG_RARE = today's picks (0-2 per tier);
@ VAR_MAUVILLE_EGG_SUPER = 1 if the Goodra egg is in stock today (1-in-20 roll), else 0.
@ The list is a scrolling dynmultichoice (same pattern as the Move Relearner):
@ pick an egg from the list, confirm Yes/No, then the existing buy checks run.
@ One egg per talk — buying, declining, or cancelling ends the talk.
@ Saying No to a confirm goes back to the list so another egg can be picked.
MauvilleCity_Mart_EventScript_EggSeller::
	lock
	faceplayer
	showmoneybox 0, 0
	specialvar VAR_RESULT, GetLocalDayCount
	goto_if_eq VAR_RESULT, VAR_MAUVILLE_EGG_STOCK_DAY, MauvilleCity_Mart_EventScript_EggSellerList
	@ New day — roll fresh stock and save it in the persistent vars.
	copyvar VAR_MAUVILLE_EGG_STOCK_DAY, VAR_RESULT
	random 20
	goto_if_eq VAR_RESULT, 0, MauvilleCity_Mart_EventScript_EggSellerRollGoodra
	setvar VAR_MAUVILLE_EGG_SUPER, 0
	goto MauvilleCity_Mart_EventScript_EggSellerRollTiers
	end

MauvilleCity_Mart_EventScript_EggSellerRollGoodra::
	setvar VAR_MAUVILLE_EGG_SUPER, 1
MauvilleCity_Mart_EventScript_EggSellerRollTiers::
	random 3
	copyvar VAR_MAUVILLE_EGG_COMMON, VAR_RESULT
	random 3
	copyvar VAR_MAUVILLE_EGG_UNCOMMON, VAR_RESULT
	random 3
	copyvar VAR_MAUVILLE_EGG_RARE, VAR_RESULT
	msgbox MauvilleCity_Mart_Text_EggSellerIntro, MSGBOX_DEFAULT
	goto MauvilleCity_Mart_EventScript_EggSellerList
	end

@ Push the picked Common egg (slot 0), then the picked Uncommon (slot 1),
@ then the picked Rare (slot 2), then Goodra (slot 3) if the roll hit, then CANCEL (slot 4).
MauvilleCity_Mart_EventScript_EggSellerList::
	goto_if_eq VAR_MAUVILLE_EGG_COMMON, 0, MauvilleCity_Mart_EventScript_EggSellerListCommonTentacruel
	goto_if_eq VAR_MAUVILLE_EGG_COMMON, 1, MauvilleCity_Mart_EventScript_EggSellerListCommonKingler
	dynmultipush MauvilleCity_Mart_Text_EggListCrawdaunt, 0
	goto MauvilleCity_Mart_EventScript_EggSellerListUncommon
	end

MauvilleCity_Mart_EventScript_EggSellerListCommonTentacruel::
	dynmultipush MauvilleCity_Mart_Text_EggListTentacruel, 0
	goto MauvilleCity_Mart_EventScript_EggSellerListUncommon
	end

MauvilleCity_Mart_EventScript_EggSellerListCommonKingler::
	dynmultipush MauvilleCity_Mart_Text_EggListKingler, 0
	goto MauvilleCity_Mart_EventScript_EggSellerListUncommon
	end

MauvilleCity_Mart_EventScript_EggSellerListUncommon::
	goto_if_eq VAR_MAUVILLE_EGG_UNCOMMON, 0, MauvilleCity_Mart_EventScript_EggSellerListUncommonStarmie
	goto_if_eq VAR_MAUVILLE_EGG_UNCOMMON, 1, MauvilleCity_Mart_EventScript_EggSellerListUncommonProbopass
	dynmultipush MauvilleCity_Mart_Text_EggListSteelix, 1
	goto MauvilleCity_Mart_EventScript_EggSellerListRare
	end

MauvilleCity_Mart_EventScript_EggSellerListUncommonStarmie::
	dynmultipush MauvilleCity_Mart_Text_EggListStarmie, 1
	goto MauvilleCity_Mart_EventScript_EggSellerListRare
	end

MauvilleCity_Mart_EventScript_EggSellerListUncommonProbopass::
	dynmultipush MauvilleCity_Mart_Text_EggListProbopass, 1
	goto MauvilleCity_Mart_EventScript_EggSellerListRare
	end

MauvilleCity_Mart_EventScript_EggSellerListRare::
	goto_if_eq VAR_MAUVILLE_EGG_RARE, 0, MauvilleCity_Mart_EventScript_EggSellerListRareOmastar
	goto_if_eq VAR_MAUVILLE_EGG_RARE, 1, MauvilleCity_Mart_EventScript_EggSellerListRareKabutops
	dynmultipush MauvilleCity_Mart_Text_EggListAerodactyl, 2
	goto MauvilleCity_Mart_EventScript_EggSellerListGoodra
	end

MauvilleCity_Mart_EventScript_EggSellerListRareOmastar::
	dynmultipush MauvilleCity_Mart_Text_EggListOmastar, 2
	goto MauvilleCity_Mart_EventScript_EggSellerListGoodra
	end

MauvilleCity_Mart_EventScript_EggSellerListRareKabutops::
	dynmultipush MauvilleCity_Mart_Text_EggListKabutops, 2
	goto MauvilleCity_Mart_EventScript_EggSellerListGoodra
	end

MauvilleCity_Mart_EventScript_EggSellerListGoodra::
	goto_if_eq VAR_MAUVILLE_EGG_SUPER, 1, MauvilleCity_Mart_EventScript_EggSellerListGoodraPush
	goto MauvilleCity_Mart_EventScript_EggSellerListNoGoodra
	end

MauvilleCity_Mart_EventScript_EggSellerListGoodraPush::
	dynmultipush MauvilleCity_Mart_Text_EggListGoodra, 3
MauvilleCity_Mart_EventScript_EggSellerListNoGoodra::
	dynmultipush MauvilleCity_Mart_Text_EggListCancel, 4
	dynmultistack 0, 3, FALSE, 3, 0, 0, DYN_MULTICHOICE_CB_NONE
	switch VAR_RESULT
	case 0, MauvilleCity_Mart_EventScript_EggSellerCommonPick
	case 1, MauvilleCity_Mart_EventScript_EggSellerUncommonPick
	case 2, MauvilleCity_Mart_EventScript_EggSellerRarePick
	case 3, MauvilleCity_Mart_EventScript_EggSellerGoodra
	case 4, MauvilleCity_Mart_EventScript_EggSellerDecline
	case MULTI_B_PRESSED, MauvilleCity_Mart_EventScript_EggSellerDecline
	end

@ Slot 0/1/2 is whichever egg of that tier was picked this talk.
MauvilleCity_Mart_EventScript_EggSellerCommonPick::
	goto_if_eq VAR_MAUVILLE_EGG_COMMON, 0, MauvilleCity_Mart_EventScript_EggSellerTentacruel
	goto_if_eq VAR_MAUVILLE_EGG_COMMON, 1, MauvilleCity_Mart_EventScript_EggSellerKingler
	goto MauvilleCity_Mart_EventScript_EggSellerCrawdaunt
	end

MauvilleCity_Mart_EventScript_EggSellerUncommonPick::
	goto_if_eq VAR_MAUVILLE_EGG_UNCOMMON, 0, MauvilleCity_Mart_EventScript_EggSellerStarmie
	goto_if_eq VAR_MAUVILLE_EGG_UNCOMMON, 1, MauvilleCity_Mart_EventScript_EggSellerProbopass
	goto MauvilleCity_Mart_EventScript_EggSellerSteelix
	end

MauvilleCity_Mart_EventScript_EggSellerRarePick::
	goto_if_eq VAR_MAUVILLE_EGG_RARE, 0, MauvilleCity_Mart_EventScript_EggSellerOmastar
	goto_if_eq VAR_MAUVILLE_EGG_RARE, 1, MauvilleCity_Mart_EventScript_EggSellerKabutops
	goto MauvilleCity_Mart_EventScript_EggSellerAerodactyl
	end

MauvilleCity_Mart_EventScript_EggSellerGoodra::
	msgbox MauvilleCity_Mart_Text_EggSellerGoodra, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MauvilleCity_Mart_EventScript_EggSellerList
	goto MauvilleCity_Mart_EventScript_BuyGoodraEgg
	end

MauvilleCity_Mart_EventScript_EggSellerTentacruel::
	msgbox MauvilleCity_Mart_Text_EggSellerTentacruel, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MauvilleCity_Mart_EventScript_EggSellerList
	goto MauvilleCity_Mart_EventScript_BuyTentacruelEgg
	end

MauvilleCity_Mart_EventScript_EggSellerStarmie::
	msgbox MauvilleCity_Mart_Text_EggSellerStarmie, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MauvilleCity_Mart_EventScript_EggSellerList
	goto MauvilleCity_Mart_EventScript_BuyStarmieEgg
	end

MauvilleCity_Mart_EventScript_EggSellerOmastar::
	msgbox MauvilleCity_Mart_Text_EggSellerOmastar, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MauvilleCity_Mart_EventScript_EggSellerList
	goto MauvilleCity_Mart_EventScript_BuyOmastarEgg
	end

MauvilleCity_Mart_EventScript_EggSellerKingler::
	msgbox MauvilleCity_Mart_Text_EggSellerKingler, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MauvilleCity_Mart_EventScript_EggSellerList
	goto MauvilleCity_Mart_EventScript_BuyKinglerEgg
	end

MauvilleCity_Mart_EventScript_EggSellerCrawdaunt::
	msgbox MauvilleCity_Mart_Text_EggSellerCrawdaunt, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MauvilleCity_Mart_EventScript_EggSellerList
	goto MauvilleCity_Mart_EventScript_BuyCrawdauntEgg
	end

MauvilleCity_Mart_EventScript_EggSellerProbopass::
	msgbox MauvilleCity_Mart_Text_EggSellerProbopass, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MauvilleCity_Mart_EventScript_EggSellerList
	goto MauvilleCity_Mart_EventScript_BuyProbopassEgg
	end

MauvilleCity_Mart_EventScript_EggSellerSteelix::
	msgbox MauvilleCity_Mart_Text_EggSellerSteelix, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MauvilleCity_Mart_EventScript_EggSellerList
	goto MauvilleCity_Mart_EventScript_BuySteelixEgg
	end

MauvilleCity_Mart_EventScript_EggSellerKabutops::
	msgbox MauvilleCity_Mart_Text_EggSellerKabutops, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MauvilleCity_Mart_EventScript_EggSellerList
	goto MauvilleCity_Mart_EventScript_BuyKabutopsEgg
	end

MauvilleCity_Mart_EventScript_EggSellerAerodactyl::
	msgbox MauvilleCity_Mart_Text_EggSellerAerodactyl, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, MauvilleCity_Mart_EventScript_EggSellerList
	goto MauvilleCity_Mart_EventScript_BuyAerodactylEgg
	end

MauvilleCity_Mart_EventScript_BuyTentacruelEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, MauvilleCity_Mart_EventScript_EggSellerNoRoom
	checkmoney 500
	goto_if_eq VAR_RESULT, FALSE, MauvilleCity_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 500
	updatemoneybox
	msgbox MauvilleCity_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message MauvilleCity_Mart_Text_ReceivedTentacruelEgg
	waitfanfare
	giveegg SPECIES_TENTACOOL
	goto MauvilleCity_Mart_EventScript_EggSellerEnd
	end

MauvilleCity_Mart_EventScript_BuyStarmieEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, MauvilleCity_Mart_EventScript_EggSellerNoRoom
	checkmoney 1500
	goto_if_eq VAR_RESULT, FALSE, MauvilleCity_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 1500
	updatemoneybox
	msgbox MauvilleCity_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message MauvilleCity_Mart_Text_ReceivedStarmieEgg
	waitfanfare
	giveegg SPECIES_STARYU
	goto MauvilleCity_Mart_EventScript_EggSellerEnd
	end

MauvilleCity_Mart_EventScript_BuyOmastarEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, MauvilleCity_Mart_EventScript_EggSellerNoRoom
	checkmoney 3000
	goto_if_eq VAR_RESULT, FALSE, MauvilleCity_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 3000
	updatemoneybox
	msgbox MauvilleCity_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message MauvilleCity_Mart_Text_ReceivedOmastarEgg
	waitfanfare
	giveegg SPECIES_OMANYTE
	goto MauvilleCity_Mart_EventScript_EggSellerEnd
	end

MauvilleCity_Mart_EventScript_BuyGoodraEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, MauvilleCity_Mart_EventScript_EggSellerNoRoom
	checkmoney 10000
	goto_if_eq VAR_RESULT, FALSE, MauvilleCity_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 10000
	updatemoneybox
	msgbox MauvilleCity_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message MauvilleCity_Mart_Text_ReceivedGoodraEgg
	waitfanfare
	giveegg SPECIES_GOOMY
	goto MauvilleCity_Mart_EventScript_EggSellerEnd
	end

MauvilleCity_Mart_EventScript_BuyKinglerEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, MauvilleCity_Mart_EventScript_EggSellerNoRoom
	checkmoney 500
	goto_if_eq VAR_RESULT, FALSE, MauvilleCity_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 500
	updatemoneybox
	msgbox MauvilleCity_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message MauvilleCity_Mart_Text_ReceivedKinglerEgg
	waitfanfare
	giveegg SPECIES_KRABBY
	goto MauvilleCity_Mart_EventScript_EggSellerEnd
	end

MauvilleCity_Mart_EventScript_BuyCrawdauntEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, MauvilleCity_Mart_EventScript_EggSellerNoRoom
	checkmoney 500
	goto_if_eq VAR_RESULT, FALSE, MauvilleCity_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 500
	updatemoneybox
	msgbox MauvilleCity_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message MauvilleCity_Mart_Text_ReceivedCrawdauntEgg
	waitfanfare
	giveegg SPECIES_CORPHISH
	goto MauvilleCity_Mart_EventScript_EggSellerEnd
	end

MauvilleCity_Mart_EventScript_BuyProbopassEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, MauvilleCity_Mart_EventScript_EggSellerNoRoom
	checkmoney 1500
	goto_if_eq VAR_RESULT, FALSE, MauvilleCity_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 1500
	updatemoneybox
	msgbox MauvilleCity_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message MauvilleCity_Mart_Text_ReceivedProbopassEgg
	waitfanfare
	giveegg SPECIES_NOSEPASS
	goto MauvilleCity_Mart_EventScript_EggSellerEnd
	end

MauvilleCity_Mart_EventScript_BuySteelixEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, MauvilleCity_Mart_EventScript_EggSellerNoRoom
	checkmoney 1500
	goto_if_eq VAR_RESULT, FALSE, MauvilleCity_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 1500
	updatemoneybox
	msgbox MauvilleCity_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message MauvilleCity_Mart_Text_ReceivedSteelixEgg
	waitfanfare
	giveegg SPECIES_ONIX
	goto MauvilleCity_Mart_EventScript_EggSellerEnd
	end

MauvilleCity_Mart_EventScript_BuyKabutopsEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, MauvilleCity_Mart_EventScript_EggSellerNoRoom
	checkmoney 3000
	goto_if_eq VAR_RESULT, FALSE, MauvilleCity_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 3000
	updatemoneybox
	msgbox MauvilleCity_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message MauvilleCity_Mart_Text_ReceivedKabutopsEgg
	waitfanfare
	giveegg SPECIES_KABUTO
	goto MauvilleCity_Mart_EventScript_EggSellerEnd
	end

MauvilleCity_Mart_EventScript_BuyAerodactylEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, MauvilleCity_Mart_EventScript_EggSellerNoRoom
	checkmoney 3000
	goto_if_eq VAR_RESULT, FALSE, MauvilleCity_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 3000
	updatemoneybox
	msgbox MauvilleCity_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message MauvilleCity_Mart_Text_ReceivedAerodactylEgg
	waitfanfare
	giveegg SPECIES_AERODACTYL
	goto MauvilleCity_Mart_EventScript_EggSellerEnd
	end

MauvilleCity_Mart_EventScript_EggSellerDecline::
	msgbox MauvilleCity_Mart_Text_EggSellerDecline, MSGBOX_DEFAULT
	goto MauvilleCity_Mart_EventScript_EggSellerEnd
	end

MauvilleCity_Mart_EventScript_EggSellerNoMoney::
	msgbox MauvilleCity_Mart_Text_EggSellerNoMoney, MSGBOX_DEFAULT
	goto MauvilleCity_Mart_EventScript_EggSellerEnd
	end

MauvilleCity_Mart_EventScript_EggSellerNoRoom::
	msgbox MauvilleCity_Mart_Text_EggSellerNoRoom, MSGBOX_DEFAULT
	goto MauvilleCity_Mart_EventScript_EggSellerEnd
	end

MauvilleCity_Mart_EventScript_EggSellerEnd::
	hidemoneybox
	release
	end

MauvilleCity_Mart_Text_EggSellerIntro:
	.string "Welcome! I sell POKéMON EGGS here.\n"
	.string "They're labelled by what they hatch into.\p"
	.string "The eggs need walking to hatch.\n"
	.string "Take a look at what I have today!$"

@ Scrolling egg list entries (one line each — the price is part of the entry).
MauvilleCity_Mart_Text_EggListTentacruel:
	.string "TENTACRUEL EGG ¥500$"

MauvilleCity_Mart_Text_EggListKingler:
	.string "KINGLER EGG ¥500$"

MauvilleCity_Mart_Text_EggListCrawdaunt:
	.string "CRAWDAUNT EGG ¥500$"

MauvilleCity_Mart_Text_EggListStarmie:
	.string "STARMIE EGG ¥1,500$"

MauvilleCity_Mart_Text_EggListProbopass:
	.string "PROBOPASS EGG ¥1,500$"

MauvilleCity_Mart_Text_EggListSteelix:
	.string "STEELIX EGG ¥1,500$"

MauvilleCity_Mart_Text_EggListOmastar:
	.string "OMASTAR EGG ¥3,000$"

MauvilleCity_Mart_Text_EggListKabutops:
	.string "KABUTOPS EGG ¥3,000$"

MauvilleCity_Mart_Text_EggListAerodactyl:
	.string "AERODACTYL EGG ¥3,000$"

MauvilleCity_Mart_Text_EggListGoodra:
	.string "GOODRA EGG ¥10,000$"

MauvilleCity_Mart_Text_EggListCancel:
	.string "CANCEL$"

MauvilleCity_Mart_Text_EggSellerTentacruel:
	.string "A TENTACRUEL EGG - ¥500.\n"
	.string "It hatches into a TENTACOOL. Want it?$"

MauvilleCity_Mart_Text_EggSellerStarmie:
	.string "An STARMIE EGG - ¥1,500.\n"
	.string "It hatches into a STARYU. Want it?$"

MauvilleCity_Mart_Text_EggSellerOmastar:
	.string "An OMASTAR EGG - ¥3,000.\n"
	.string "It hatches into an OMANYTE. Want it?$"

MauvilleCity_Mart_Text_EggSellerGoodra:
	.string "Wait... a GOODRA EGG - ¥10,000!\n"
	.string "It hatches into a GOOMY. Want it?$"

MauvilleCity_Mart_Text_EggSellerKingler:
	.string "A KINGLER EGG - ¥500.\n"
	.string "It hatches into a KRABBY. Want it?$"

MauvilleCity_Mart_Text_EggSellerCrawdaunt:
	.string "A CRAWDAUNT EGG - ¥500.\n"
	.string "It hatches into a CORPHISH. Want it?$"

MauvilleCity_Mart_Text_EggSellerProbopass:
	.string "A PROBOPASS EGG - ¥1,500.\n"
	.string "It hatches into a NOSEPASS. Want it?$"

MauvilleCity_Mart_Text_EggSellerSteelix:
	.string "A STEELIX EGG - ¥1,500.\n"
	.string "It hatches into an ONIX. Want it?$"

MauvilleCity_Mart_Text_EggSellerKabutops:
	.string "A KABUTOPS EGG - ¥3,000.\n"
	.string "It hatches into a KABUTO. Want it?$"

MauvilleCity_Mart_Text_EggSellerAerodactyl:
	.string "An AERODACTYL EGG - ¥3,000.\n"
	.string "It hatches into an AERODACTYL. Want it?$"

MauvilleCity_Mart_Text_EggSellerBought:
	.string "Pleasure doing business!\n"
	.string "Walk plenty and it'll hatch soon.$"

MauvilleCity_Mart_Text_EggSellerDecline:
	.string "No worries! Come back anytime\n"
	.string "if you change your mind.$"

MauvilleCity_Mart_Text_EggSellerNoMoney:
	.string "You don't have enough money\n"
	.string "for that egg.$"

MauvilleCity_Mart_Text_EggSellerNoRoom:
	.string "Your party is full!\n"
	.string "Make room and come back.$"

MauvilleCity_Mart_Text_ReceivedTentacruelEgg:
	.string "{PLAYER} received the TENTACRUEL EGG!$"

MauvilleCity_Mart_Text_ReceivedStarmieEgg:
	.string "{PLAYER} received the STARMIE EGG!$"

MauvilleCity_Mart_Text_ReceivedOmastarEgg:
	.string "{PLAYER} received the OMASTAR EGG!$"

MauvilleCity_Mart_Text_ReceivedGoodraEgg:
	.string "{PLAYER} received the GOODRA EGG!$"

MauvilleCity_Mart_Text_ReceivedKinglerEgg:
	.string "{PLAYER} received the KINGLER EGG!$"

MauvilleCity_Mart_Text_ReceivedCrawdauntEgg:
	.string "{PLAYER} received the CRAWDAUNT EGG!$"

MauvilleCity_Mart_Text_ReceivedProbopassEgg:
	.string "{PLAYER} received the PROBOPASS EGG!$"

MauvilleCity_Mart_Text_ReceivedSteelixEgg:
	.string "{PLAYER} received the STEELIX EGG!$"

MauvilleCity_Mart_Text_ReceivedKabutopsEgg:
	.string "{PLAYER} received the KABUTOPS EGG!$"

MauvilleCity_Mart_Text_ReceivedAerodactylEgg:
	.string "{PLAYER} received the AERODACTYL EGG!$"
