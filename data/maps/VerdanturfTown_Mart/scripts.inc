VerdanturfTown_Mart_MapScripts::
	.byte 0

VerdanturfTown_Mart_EventScript_Clerk::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	dynmultipush VerdanturfTown_Mart_Text_ClerkChoiceItems, 0
	dynmultipush VerdanturfTown_Mart_Text_ClerkChoiceEggs, 1
	dynmultipush VerdanturfTown_Mart_Text_ClerkChoiceLeave, 2
	dynmultistack 0, 3, FALSE, 3, 0, 0, DYN_MULTICHOICE_CB_NONE
	switch VAR_RESULT
	case 0, VerdanturfTown_Mart_EventScript_ClerkShop
	case 1, VerdanturfTown_Mart_EventScript_EggSeller
	case 2, VerdanturfTown_Mart_EventScript_ClerkLeave
	case MULTI_B_PRESSED, VerdanturfTown_Mart_EventScript_ClerkLeave
	end

VerdanturfTown_Mart_EventScript_ClerkShop::
	pokemart VerdanturfTown_Mart_Pokemart
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_Mart_EventScript_ClerkLeave::
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

VerdanturfTown_Mart_Text_ClerkChoiceItems:
	.string "BUY ITEMS$"

VerdanturfTown_Mart_Text_ClerkChoiceEggs:
	.string "BUY EGGS$"

VerdanturfTown_Mart_Text_ClerkChoiceLeave:
	.string "LEAVE$"

	.align 2
VerdanturfTown_Mart_Pokemart:
	.2byte ITEM_GREAT_BALL
	.2byte ITEM_NEST_BALL
	.2byte ITEM_SUPER_POTION
	.2byte ITEM_ANTIDOTE
	.2byte ITEM_PARALYZE_HEAL
	.2byte ITEM_AWAKENING
	.2byte ITEM_BURN_HEAL
	.2byte ITEM_ICE_HEAL
	.2byte ITEM_REPEL
	.2byte ITEM_X_SP_ATK
	.2byte ITEM_FLUFFY_TAIL
	pokemartlistend

VerdanturfTown_Mart_EventScript_Boy::
	msgbox VerdanturfTown_Mart_Text_XSpecialIsCrucial, MSGBOX_NPC
	end

VerdanturfTown_Mart_EventScript_ExpertF::
	msgbox VerdanturfTown_Mart_Text_NoStrategyGuidesForBattleTent, MSGBOX_NPC
	end

VerdanturfTown_Mart_EventScript_Lass::
	msgbox VerdanturfTown_Mart_Text_NestBallOnWeakenedPokemon, MSGBOX_NPC
	end

VerdanturfTown_Mart_Text_XSpecialIsCrucial:
	.string "For any POKéMON match, X SPECIAL\n"
	.string "is crucial.\p"
	.string "It jacks up the power of some moves\n"
	.string "even though it's only for one battle.$"

VerdanturfTown_Mart_Text_NoStrategyGuidesForBattleTent:
	.string "They don't seem to sell any winning\n"
	.string "strategy guides for the BATTLE TENT…\p"
	.string "It seems one must rely on one's\n"
	.string "own wits after all…$"

VerdanturfTown_Mart_Text_NestBallOnWeakenedPokemon:
	.string "The NEST BALL works better on\n"
	.string "weakened POKéMON.\p"
	.string "VERDANTURF is the only place you can\n"
	.string "buy it.$"

@ Mart Egg Seller — MONEY for Pokemon (Brodie decided 3 Dec 2026: money for Mart, tokens for gacha).
@ Eggs are labelled by final evolution and walk to hatch (giveegg, NOT givemon).
@ Stock: pool of 9, one random egg per tier (1 Common + 1 Uncommon + 1 Rare),
@ plus a 1-in-20 super-rare Kommo-O egg. Stock is rolled ONCE PER DAY (RTC day count
@ via the GetLocalDayCount special) and saved in persistent vars, so talking to the
@ clerk again the same day shows the same 3 eggs; it only changes when the day does.
@ VAR_VERDANTURF_EGG_STOCK_DAY = day the stock was rolled for; VAR_VERDANTURF_EGG_COMMON /
@ VAR_VERDANTURF_EGG_UNCOMMON / VAR_VERDANTURF_EGG_RARE = today's picks (0-2 per tier);
@ VAR_VERDANTURF_EGG_SUPER = 1 if the Kommo-O egg is in stock today (1-in-20 roll), else 0.
@ The list is a scrolling dynmultichoice (same pattern as the Move Relearner):
@ pick an egg from the list, confirm Yes/No, then the existing buy checks run.
@ One egg per talk — buying, declining, or cancelling ends the talk.
@ Saying No to a confirm goes back to the list so another egg can be picked.
VerdanturfTown_Mart_EventScript_EggSeller::
	lock
	faceplayer
	showmoneybox 0, 0
	specialvar VAR_RESULT, GetLocalDayCount
	goto_if_eq VAR_RESULT, VAR_VERDANTURF_EGG_STOCK_DAY, VerdanturfTown_Mart_EventScript_EggSellerList
	@ New day — roll fresh stock and save it in the persistent vars.
	copyvar VAR_VERDANTURF_EGG_STOCK_DAY, VAR_RESULT
	random 20
	goto_if_eq VAR_RESULT, 0, VerdanturfTown_Mart_EventScript_EggSellerRollKommoO
	setvar VAR_VERDANTURF_EGG_SUPER, 0
	goto VerdanturfTown_Mart_EventScript_EggSellerRollTiers
	end

VerdanturfTown_Mart_EventScript_EggSellerRollKommoO::
	setvar VAR_VERDANTURF_EGG_SUPER, 1
VerdanturfTown_Mart_EventScript_EggSellerRollTiers::
	random 3
	copyvar VAR_VERDANTURF_EGG_COMMON, VAR_RESULT
	random 3
	copyvar VAR_VERDANTURF_EGG_UNCOMMON, VAR_RESULT
	random 3
	copyvar VAR_VERDANTURF_EGG_RARE, VAR_RESULT
	msgbox VerdanturfTown_Mart_Text_EggSellerIntro, MSGBOX_DEFAULT
	goto VerdanturfTown_Mart_EventScript_EggSellerList
	end

@ Push the picked Common egg (slot 0), then the picked Uncommon (slot 1),
@ then the picked Rare (slot 2), then Kommo-O (slot 3) if the roll hit, then CANCEL (slot 4).
VerdanturfTown_Mart_EventScript_EggSellerList::
	goto_if_eq VAR_VERDANTURF_EGG_COMMON, 0, VerdanturfTown_Mart_EventScript_EggSellerListCommonGyarados
	goto_if_eq VAR_VERDANTURF_EGG_COMMON, 1, VerdanturfTown_Mart_EventScript_EggSellerListCommonSwampert
	dynmultipush VerdanturfTown_Mart_Text_EggListCloyster, 0
	goto VerdanturfTown_Mart_EventScript_EggSellerListUncommon
	end

VerdanturfTown_Mart_EventScript_EggSellerListCommonGyarados::
	dynmultipush VerdanturfTown_Mart_Text_EggListGyarados, 0
	goto VerdanturfTown_Mart_EventScript_EggSellerListUncommon
	end

VerdanturfTown_Mart_EventScript_EggSellerListCommonSwampert::
	dynmultipush VerdanturfTown_Mart_Text_EggListSwampert, 0
	goto VerdanturfTown_Mart_EventScript_EggSellerListUncommon
	end

VerdanturfTown_Mart_EventScript_EggSellerListUncommon::
	goto_if_eq VAR_VERDANTURF_EGG_UNCOMMON, 0, VerdanturfTown_Mart_EventScript_EggSellerListUncommonKingdra
	goto_if_eq VAR_VERDANTURF_EGG_UNCOMMON, 1, VerdanturfTown_Mart_EventScript_EggSellerListUncommonLudicolo
	dynmultipush VerdanturfTown_Mart_Text_EggListSharpedo, 1
	goto VerdanturfTown_Mart_EventScript_EggSellerListRare
	end

VerdanturfTown_Mart_EventScript_EggSellerListUncommonKingdra::
	dynmultipush VerdanturfTown_Mart_Text_EggListKingdra, 1
	goto VerdanturfTown_Mart_EventScript_EggSellerListRare
	end

VerdanturfTown_Mart_EventScript_EggSellerListUncommonLudicolo::
	dynmultipush VerdanturfTown_Mart_Text_EggListLudicolo, 1
	goto VerdanturfTown_Mart_EventScript_EggSellerListRare
	end

VerdanturfTown_Mart_EventScript_EggSellerListRare::
	goto_if_eq VAR_VERDANTURF_EGG_RARE, 0, VerdanturfTown_Mart_EventScript_EggSellerListRareMilotic
	goto_if_eq VAR_VERDANTURF_EGG_RARE, 1, VerdanturfTown_Mart_EventScript_EggSellerListRareLapras
	dynmultipush VerdanturfTown_Mart_Text_EggListWalrein, 2
	goto VerdanturfTown_Mart_EventScript_EggSellerListKommoO
	end

VerdanturfTown_Mart_EventScript_EggSellerListRareMilotic::
	dynmultipush VerdanturfTown_Mart_Text_EggListMilotic, 2
	goto VerdanturfTown_Mart_EventScript_EggSellerListKommoO
	end

VerdanturfTown_Mart_EventScript_EggSellerListRareLapras::
	dynmultipush VerdanturfTown_Mart_Text_EggListLapras, 2
	goto VerdanturfTown_Mart_EventScript_EggSellerListKommoO
	end

VerdanturfTown_Mart_EventScript_EggSellerListKommoO::
	goto_if_eq VAR_VERDANTURF_EGG_SUPER, 1, VerdanturfTown_Mart_EventScript_EggSellerListKommoOPush
	goto VerdanturfTown_Mart_EventScript_EggSellerListNoKommoO
	end

VerdanturfTown_Mart_EventScript_EggSellerListKommoOPush::
	dynmultipush VerdanturfTown_Mart_Text_EggListKommoO, 3
VerdanturfTown_Mart_EventScript_EggSellerListNoKommoO::
	dynmultipush VerdanturfTown_Mart_Text_EggListCancel, 4
	dynmultistack 0, 3, FALSE, 3, 0, 0, DYN_MULTICHOICE_CB_NONE
	switch VAR_RESULT
	case 0, VerdanturfTown_Mart_EventScript_EggSellerCommonPick
	case 1, VerdanturfTown_Mart_EventScript_EggSellerUncommonPick
	case 2, VerdanturfTown_Mart_EventScript_EggSellerRarePick
	case 3, VerdanturfTown_Mart_EventScript_EggSellerKommoO
	case 4, VerdanturfTown_Mart_EventScript_EggSellerDecline
	case MULTI_B_PRESSED, VerdanturfTown_Mart_EventScript_EggSellerDecline
	end

@ Slot 0/1/2 is whichever egg of that tier was picked this talk.
VerdanturfTown_Mart_EventScript_EggSellerCommonPick::
	goto_if_eq VAR_VERDANTURF_EGG_COMMON, 0, VerdanturfTown_Mart_EventScript_EggSellerGyarados
	goto_if_eq VAR_VERDANTURF_EGG_COMMON, 1, VerdanturfTown_Mart_EventScript_EggSellerSwampert
	goto VerdanturfTown_Mart_EventScript_EggSellerCloyster
	end

VerdanturfTown_Mart_EventScript_EggSellerUncommonPick::
	goto_if_eq VAR_VERDANTURF_EGG_UNCOMMON, 0, VerdanturfTown_Mart_EventScript_EggSellerKingdra
	goto_if_eq VAR_VERDANTURF_EGG_UNCOMMON, 1, VerdanturfTown_Mart_EventScript_EggSellerLudicolo
	goto VerdanturfTown_Mart_EventScript_EggSellerSharpedo
	end

VerdanturfTown_Mart_EventScript_EggSellerRarePick::
	goto_if_eq VAR_VERDANTURF_EGG_RARE, 0, VerdanturfTown_Mart_EventScript_EggSellerMilotic
	goto_if_eq VAR_VERDANTURF_EGG_RARE, 1, VerdanturfTown_Mart_EventScript_EggSellerLapras
	goto VerdanturfTown_Mart_EventScript_EggSellerWalrein
	end

VerdanturfTown_Mart_EventScript_EggSellerKommoO::
	msgbox VerdanturfTown_Mart_Text_EggSellerKommoO, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, VerdanturfTown_Mart_EventScript_EggSellerList
	goto VerdanturfTown_Mart_EventScript_BuyKommoOEgg
	end

VerdanturfTown_Mart_EventScript_EggSellerGyarados::
	msgbox VerdanturfTown_Mart_Text_EggSellerGyarados, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, VerdanturfTown_Mart_EventScript_EggSellerList
	goto VerdanturfTown_Mart_EventScript_BuyGyaradosEgg
	end

VerdanturfTown_Mart_EventScript_EggSellerKingdra::
	msgbox VerdanturfTown_Mart_Text_EggSellerKingdra, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, VerdanturfTown_Mart_EventScript_EggSellerList
	goto VerdanturfTown_Mart_EventScript_BuyKingdraEgg
	end

VerdanturfTown_Mart_EventScript_EggSellerMilotic::
	msgbox VerdanturfTown_Mart_Text_EggSellerMilotic, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, VerdanturfTown_Mart_EventScript_EggSellerList
	goto VerdanturfTown_Mart_EventScript_BuyMiloticEgg
	end

VerdanturfTown_Mart_EventScript_EggSellerSwampert::
	msgbox VerdanturfTown_Mart_Text_EggSellerSwampert, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, VerdanturfTown_Mart_EventScript_EggSellerList
	goto VerdanturfTown_Mart_EventScript_BuySwampertEgg
	end

VerdanturfTown_Mart_EventScript_EggSellerCloyster::
	msgbox VerdanturfTown_Mart_Text_EggSellerCloyster, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, VerdanturfTown_Mart_EventScript_EggSellerList
	goto VerdanturfTown_Mart_EventScript_BuyCloysterEgg
	end

VerdanturfTown_Mart_EventScript_EggSellerLudicolo::
	msgbox VerdanturfTown_Mart_Text_EggSellerLudicolo, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, VerdanturfTown_Mart_EventScript_EggSellerList
	goto VerdanturfTown_Mart_EventScript_BuyLudicoloEgg
	end

VerdanturfTown_Mart_EventScript_EggSellerSharpedo::
	msgbox VerdanturfTown_Mart_Text_EggSellerSharpedo, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, VerdanturfTown_Mart_EventScript_EggSellerList
	goto VerdanturfTown_Mart_EventScript_BuySharpedoEgg
	end

VerdanturfTown_Mart_EventScript_EggSellerLapras::
	msgbox VerdanturfTown_Mart_Text_EggSellerLapras, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, VerdanturfTown_Mart_EventScript_EggSellerList
	goto VerdanturfTown_Mart_EventScript_BuyLaprasEgg
	end

VerdanturfTown_Mart_EventScript_EggSellerWalrein::
	msgbox VerdanturfTown_Mart_Text_EggSellerWalrein, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, VerdanturfTown_Mart_EventScript_EggSellerList
	goto VerdanturfTown_Mart_EventScript_BuyWalreinEgg
	end

VerdanturfTown_Mart_EventScript_BuyKommoOEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, VerdanturfTown_Mart_EventScript_EggSellerNoRoom
	checkmoney 10000
	goto_if_eq VAR_RESULT, FALSE, VerdanturfTown_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 10000
	updatemoneybox
	msgbox VerdanturfTown_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message VerdanturfTown_Mart_Text_ReceivedKommoOEgg
	waitfanfare
	giveegg SPECIES_JANGMO_O
	goto VerdanturfTown_Mart_EventScript_EggSellerEnd
	end

VerdanturfTown_Mart_EventScript_BuyGyaradosEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, VerdanturfTown_Mart_EventScript_EggSellerNoRoom
	checkmoney 500
	goto_if_eq VAR_RESULT, FALSE, VerdanturfTown_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 500
	updatemoneybox
	msgbox VerdanturfTown_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message VerdanturfTown_Mart_Text_ReceivedGyaradosEgg
	waitfanfare
	giveegg SPECIES_MAGIKARP
	goto VerdanturfTown_Mart_EventScript_EggSellerEnd
	end

VerdanturfTown_Mart_EventScript_BuyKingdraEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, VerdanturfTown_Mart_EventScript_EggSellerNoRoom
	checkmoney 1500
	goto_if_eq VAR_RESULT, FALSE, VerdanturfTown_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 1500
	updatemoneybox
	msgbox VerdanturfTown_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message VerdanturfTown_Mart_Text_ReceivedKingdraEgg
	waitfanfare
	giveegg SPECIES_HORSEA
	goto VerdanturfTown_Mart_EventScript_EggSellerEnd
	end

VerdanturfTown_Mart_EventScript_BuyMiloticEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, VerdanturfTown_Mart_EventScript_EggSellerNoRoom
	checkmoney 3000
	goto_if_eq VAR_RESULT, FALSE, VerdanturfTown_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 3000
	updatemoneybox
	msgbox VerdanturfTown_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message VerdanturfTown_Mart_Text_ReceivedMiloticEgg
	waitfanfare
	giveegg SPECIES_FEEBAS
	goto VerdanturfTown_Mart_EventScript_EggSellerEnd
	end

VerdanturfTown_Mart_EventScript_BuySwampertEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, VerdanturfTown_Mart_EventScript_EggSellerNoRoom
	checkmoney 500
	goto_if_eq VAR_RESULT, FALSE, VerdanturfTown_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 500
	updatemoneybox
	msgbox VerdanturfTown_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message VerdanturfTown_Mart_Text_ReceivedSwampertEgg
	waitfanfare
	giveegg SPECIES_MUDKIP
	goto VerdanturfTown_Mart_EventScript_EggSellerEnd
	end

VerdanturfTown_Mart_EventScript_BuyCloysterEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, VerdanturfTown_Mart_EventScript_EggSellerNoRoom
	checkmoney 500
	goto_if_eq VAR_RESULT, FALSE, VerdanturfTown_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 500
	updatemoneybox
	msgbox VerdanturfTown_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message VerdanturfTown_Mart_Text_ReceivedCloysterEgg
	waitfanfare
	giveegg SPECIES_SHELLDER
	goto VerdanturfTown_Mart_EventScript_EggSellerEnd
	end

VerdanturfTown_Mart_EventScript_BuyLudicoloEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, VerdanturfTown_Mart_EventScript_EggSellerNoRoom
	checkmoney 1500
	goto_if_eq VAR_RESULT, FALSE, VerdanturfTown_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 1500
	updatemoneybox
	msgbox VerdanturfTown_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message VerdanturfTown_Mart_Text_ReceivedLudicoloEgg
	waitfanfare
	giveegg SPECIES_LOTAD
	goto VerdanturfTown_Mart_EventScript_EggSellerEnd
	end

VerdanturfTown_Mart_EventScript_BuySharpedoEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, VerdanturfTown_Mart_EventScript_EggSellerNoRoom
	checkmoney 1500
	goto_if_eq VAR_RESULT, FALSE, VerdanturfTown_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 1500
	updatemoneybox
	msgbox VerdanturfTown_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message VerdanturfTown_Mart_Text_ReceivedSharpedoEgg
	waitfanfare
	giveegg SPECIES_CARVANHA
	goto VerdanturfTown_Mart_EventScript_EggSellerEnd
	end

VerdanturfTown_Mart_EventScript_BuyLaprasEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, VerdanturfTown_Mart_EventScript_EggSellerNoRoom
	checkmoney 3000
	goto_if_eq VAR_RESULT, FALSE, VerdanturfTown_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 3000
	updatemoneybox
	msgbox VerdanturfTown_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message VerdanturfTown_Mart_Text_ReceivedLaprasEgg
	waitfanfare
	giveegg SPECIES_LAPRAS
	goto VerdanturfTown_Mart_EventScript_EggSellerEnd
	end

VerdanturfTown_Mart_EventScript_BuyWalreinEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, VerdanturfTown_Mart_EventScript_EggSellerNoRoom
	checkmoney 3000
	goto_if_eq VAR_RESULT, FALSE, VerdanturfTown_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 3000
	updatemoneybox
	msgbox VerdanturfTown_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message VerdanturfTown_Mart_Text_ReceivedWalreinEgg
	waitfanfare
	giveegg SPECIES_SPHEAL
	goto VerdanturfTown_Mart_EventScript_EggSellerEnd
	end

VerdanturfTown_Mart_EventScript_EggSellerDecline::
	msgbox VerdanturfTown_Mart_Text_EggSellerDecline, MSGBOX_DEFAULT
	goto VerdanturfTown_Mart_EventScript_EggSellerEnd
	end

VerdanturfTown_Mart_EventScript_EggSellerNoMoney::
	msgbox VerdanturfTown_Mart_Text_EggSellerNoMoney, MSGBOX_DEFAULT
	goto VerdanturfTown_Mart_EventScript_EggSellerEnd
	end

VerdanturfTown_Mart_EventScript_EggSellerNoRoom::
	msgbox VerdanturfTown_Mart_Text_EggSellerNoRoom, MSGBOX_DEFAULT
	goto VerdanturfTown_Mart_EventScript_EggSellerEnd
	end

VerdanturfTown_Mart_EventScript_EggSellerEnd::
	hidemoneybox
	release
	end

VerdanturfTown_Mart_Text_EggSellerIntro:
	.string "Welcome! I sell POKéMON EGGS here.\n"
	.string "They're labelled by what they hatch into.\p"
	.string "The eggs need walking to hatch.\n"
	.string "Take a look at what I have today!$"

@ Scrolling egg list entries (one line each — the price is part of the entry).
VerdanturfTown_Mart_Text_EggListGyarados:
	.string "GYARADOS EGG ¥500$"

VerdanturfTown_Mart_Text_EggListSwampert:
	.string "SWAMPERT EGG ¥500$"

VerdanturfTown_Mart_Text_EggListCloyster:
	.string "CLOYSTER EGG ¥500$"

VerdanturfTown_Mart_Text_EggListKingdra:
	.string "KINGDRA EGG ¥1,500$"

VerdanturfTown_Mart_Text_EggListLudicolo:
	.string "LUDICOLO EGG ¥1,500$"

VerdanturfTown_Mart_Text_EggListSharpedo:
	.string "SHARPEDO EGG ¥1,500$"

VerdanturfTown_Mart_Text_EggListMilotic:
	.string "MILOTIC EGG ¥3,000$"

VerdanturfTown_Mart_Text_EggListLapras:
	.string "LAPRAS EGG ¥3,000$"

VerdanturfTown_Mart_Text_EggListWalrein:
	.string "WALREIN EGG ¥3,000$"

VerdanturfTown_Mart_Text_EggListKommoO:
	.string "KOMMO-O EGG ¥10,000$"

VerdanturfTown_Mart_Text_EggListCancel:
	.string "CANCEL$"

VerdanturfTown_Mart_Text_EggSellerKommoO:
	.string "Wait... a KOMMO-O EGG - ¥10,000!\n"
	.string "It hatches into a JANGMO-O. Want it?$"

VerdanturfTown_Mart_Text_EggSellerGyarados:
	.string "A GYARADOS EGG - ¥500.\n"
	.string "It hatches into a MAGIKARP. Want it?$"

VerdanturfTown_Mart_Text_EggSellerKingdra:
	.string "A KINGDRA EGG - ¥1,500.\n"
	.string "It hatches into a HORSEA. Want it?$"

VerdanturfTown_Mart_Text_EggSellerMilotic:
	.string "A MILOTIC EGG - ¥3,000.\n"
	.string "It hatches into a FEEBAS. Want it?$"

VerdanturfTown_Mart_Text_EggSellerSwampert:
	.string "A SWAMPERT EGG - ¥500.\n"
	.string "It hatches into a MUDKIP. Want it?$"

VerdanturfTown_Mart_Text_EggSellerCloyster:
	.string "A CLOYSTER EGG - ¥500.\n"
	.string "It hatches into a SHELLDER. Want it?$"

VerdanturfTown_Mart_Text_EggSellerLudicolo:
	.string "A LUDICOLO EGG - ¥1,500.\n"
	.string "It hatches into a LOTAD. Want it?$"

VerdanturfTown_Mart_Text_EggSellerSharpedo:
	.string "A SHARPEDO EGG - ¥1,500.\n"
	.string "It hatches into a CARVANHA. Want it?$"

VerdanturfTown_Mart_Text_EggSellerLapras:
	.string "A LAPRAS EGG - ¥3,000.\n"
	.string "It hatches into a LAPRAS. Want it?$"

VerdanturfTown_Mart_Text_EggSellerWalrein:
	.string "A WALREIN EGG - ¥3,000.\n"
	.string "It hatches into a SPHEAL. Want it?$"

VerdanturfTown_Mart_Text_EggSellerBought:
	.string "Pleasure doing business!\n"
	.string "Walk plenty and it'll hatch soon.$"

VerdanturfTown_Mart_Text_EggSellerDecline:
	.string "No worries! Come back anytime\n"
	.string "if you change your mind.$"

VerdanturfTown_Mart_Text_EggSellerNoMoney:
	.string "You don't have enough money\n"
	.string "for that egg.$"

VerdanturfTown_Mart_Text_EggSellerNoRoom:
	.string "Your party is full!\n"
	.string "Make room and come back.$"

VerdanturfTown_Mart_Text_ReceivedKommoOEgg:
	.string "{PLAYER} received the KOMMO-O EGG!$"

VerdanturfTown_Mart_Text_ReceivedGyaradosEgg:
	.string "{PLAYER} received the GYARADOS EGG!$"

VerdanturfTown_Mart_Text_ReceivedKingdraEgg:
	.string "{PLAYER} received the KINGDRA EGG!$"

VerdanturfTown_Mart_Text_ReceivedMiloticEgg:
	.string "{PLAYER} received the MILOTIC EGG!$"

VerdanturfTown_Mart_Text_ReceivedSwampertEgg:
	.string "{PLAYER} received the SWAMPERT EGG!$"

VerdanturfTown_Mart_Text_ReceivedCloysterEgg:
	.string "{PLAYER} received the CLOYSTER EGG!$"

VerdanturfTown_Mart_Text_ReceivedLudicoloEgg:
	.string "{PLAYER} received the LUDICOLO EGG!$"

VerdanturfTown_Mart_Text_ReceivedSharpedoEgg:
	.string "{PLAYER} received the SHARPEDO EGG!$"

VerdanturfTown_Mart_Text_ReceivedLaprasEgg:
	.string "{PLAYER} received the LAPRAS EGG!$"

VerdanturfTown_Mart_Text_ReceivedWalreinEgg:
	.string "{PLAYER} received the WALREIN EGG!$"
