SootopolisCity_Mart_MapScripts::
	.byte 0

SootopolisCity_Mart_EventScript_Clerk::
	lock
	faceplayer
	message gText_HowMayIServeYou
	waitmessage
	dynmultipush SootopolisCity_Mart_Text_ClerkChoiceItems, 0
	dynmultipush SootopolisCity_Mart_Text_ClerkChoiceEggs, 1
	dynmultipush SootopolisCity_Mart_Text_ClerkChoiceLeave, 2
	dynmultistack 0, 3, FALSE, 3, 0, 0, DYN_MULTICHOICE_CB_NONE
	switch VAR_RESULT
	case 0, SootopolisCity_Mart_EventScript_ClerkShop
	case 1, SootopolisCity_Mart_EventScript_EggSeller
	case 2, SootopolisCity_Mart_EventScript_ClerkLeave
	case MULTI_B_PRESSED, SootopolisCity_Mart_EventScript_ClerkLeave
	end

SootopolisCity_Mart_EventScript_ClerkShop::
	pokemart SootopolisCity_Mart_Pokemart
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

SootopolisCity_Mart_EventScript_ClerkLeave::
	msgbox gText_PleaseComeAgain, MSGBOX_DEFAULT
	release
	end

SootopolisCity_Mart_Text_ClerkChoiceItems:
	.string "BUY ITEMS$"

SootopolisCity_Mart_Text_ClerkChoiceEggs:
	.string "BUY EGGS$"

SootopolisCity_Mart_Text_ClerkChoiceLeave:
	.string "LEAVE$"

	.align 2
SootopolisCity_Mart_Pokemart:
	.2byte ITEM_ULTRA_BALL
	.2byte ITEM_HYPER_POTION
	.2byte ITEM_MAX_POTION
	.2byte ITEM_FULL_HEAL
	.2byte ITEM_REVIVE
	.2byte ITEM_MAX_REPEL
	.2byte ITEM_X_ATTACK
	.2byte ITEM_X_DEFENSE
	.2byte ITEM_SHADOW_MAIL
	pokemartlistend

SootopolisCity_Mart_EventScript_FatMan::
	lock
	faceplayer
	goto_if_ge VAR_SKY_PILLAR_STATE, 2, SootopolisCity_Mart_EventScript_FatManNoLegendaries
	goto_if_unset FLAG_KYOGRE_ESCAPED_SEAFLOOR_CAVERN, SootopolisCity_Mart_EventScript_FatManNoLegendaries
	msgbox SootopolisCity_Mart_Text_TooScaryOutside, MSGBOX_DEFAULT
	release
	end

SootopolisCity_Mart_EventScript_FatManNoLegendaries::
	msgbox SootopolisCity_Mart_Text_PPUpIsGreat, MSGBOX_DEFAULT
	release
	end

SootopolisCity_Mart_EventScript_Gentleman::
	lock
	faceplayer
	goto_if_ge VAR_SKY_PILLAR_STATE, 2, SootopolisCity_Mart_EventScript_GentlemanNoLegendaries
	goto_if_unset FLAG_KYOGRE_ESCAPED_SEAFLOOR_CAVERN, SootopolisCity_Mart_EventScript_GentlemanNoLegendaries
	msgbox SootopolisCity_Mart_Text_DidSomethingAwaken, MSGBOX_DEFAULT
	release
	end

SootopolisCity_Mart_EventScript_GentlemanNoLegendaries::
	msgbox SootopolisCity_Mart_Text_FullRestoreItemOfDreams, MSGBOX_DEFAULT
	release
	end

SootopolisCity_Mart_Text_PPUpIsGreat:
	.string "PP UP is great!\p"
	.string "It raises the POWER POINTS, the PP,\n"
	.string "of a POKéMON move.$"

SootopolisCity_Mart_Text_TooScaryOutside:
	.string "What…\n"
	.string "What is happening?\p"
	.string "I really want to know, but it's too\n"
	.string "scary to go outside.$"

SootopolisCity_Mart_Text_FullRestoreItemOfDreams:
	.string "Do you know FULL RESTORE?\p"
	.string "Full restoration of HP!\n"
	.string "Eradication of all status problems!\p"
	.string "It's truly an item of your dreams!$"

SootopolisCity_Mart_Text_DidSomethingAwaken:
	.string "This weather…\n"
	.string "Did something awaken?$"

@ Mart Egg Seller — MONEY for Pokemon (Brodie decided 3 Dec 2026: money for Mart, tokens for gacha).
@ Eggs are labelled by final evolution and walk to hatch (giveegg, NOT givemon).
@ Stock: pool of 9, one random egg per tier (1 Common + 1 Uncommon + 1 Rare),
@ plus a 1-in-20 super-rare Greninja egg. Stock is rolled ONCE PER DAY (RTC day count
@ via the GetLocalDayCount special) and saved in persistent vars, so talking to the
@ clerk again the same day shows the same 3 eggs; it only changes when the day does.
@ VAR_SOOTOPOLIS_EGG_STOCK_DAY = day the stock was rolled for; VAR_SOOTOPOLIS_EGG_COMMON /
@ VAR_SOOTOPOLIS_EGG_UNCOMMON / VAR_SOOTOPOLIS_EGG_RARE = today's picks (0-2 per tier);
@ VAR_SOOTOPOLIS_EGG_SUPER = 1 if the Greninja egg is in stock today (1-in-20 roll), else 0.
@ The list is a scrolling dynmultichoice (same pattern as the Move Relearner):
@ pick an egg from the list, confirm Yes/No, then the existing buy checks run.
@ One egg per talk — buying, declining, or cancelling ends the talk.
@ Saying No to a confirm goes back to the list so another egg can be picked.
SootopolisCity_Mart_EventScript_EggSeller::
	lock
	faceplayer
	showmoneybox 0, 0
	specialvar VAR_RESULT, GetLocalDayCount
	goto_if_eq VAR_RESULT, VAR_SOOTOPOLIS_EGG_STOCK_DAY, SootopolisCity_Mart_EventScript_EggSellerList
	@ New day — roll fresh stock and save it in the persistent vars.
	copyvar VAR_SOOTOPOLIS_EGG_STOCK_DAY, VAR_RESULT
	random 20
	goto_if_eq VAR_RESULT, 0, SootopolisCity_Mart_EventScript_EggSellerRollGreninja
	setvar VAR_SOOTOPOLIS_EGG_SUPER, 0
	goto SootopolisCity_Mart_EventScript_EggSellerRollTiers
	end

SootopolisCity_Mart_EventScript_EggSellerRollGreninja::
	setvar VAR_SOOTOPOLIS_EGG_SUPER, 1
SootopolisCity_Mart_EventScript_EggSellerRollTiers::
	random 3
	copyvar VAR_SOOTOPOLIS_EGG_COMMON, VAR_RESULT
	random 3
	copyvar VAR_SOOTOPOLIS_EGG_UNCOMMON, VAR_RESULT
	random 3
	copyvar VAR_SOOTOPOLIS_EGG_RARE, VAR_RESULT
	msgbox SootopolisCity_Mart_Text_EggSellerIntro, MSGBOX_DEFAULT
	goto SootopolisCity_Mart_EventScript_EggSellerList
	end

@ Push the picked Common egg (slot 0), then the picked Uncommon (slot 1),
@ then the picked Rare (slot 2), then Greninja (slot 3) if the roll hit, then CANCEL (slot 4).
SootopolisCity_Mart_EventScript_EggSellerList::
	goto_if_eq VAR_SOOTOPOLIS_EGG_COMMON, 0, SootopolisCity_Mart_EventScript_EggSellerListCommonNidoking
	goto_if_eq VAR_SOOTOPOLIS_EGG_COMMON, 1, SootopolisCity_Mart_EventScript_EggSellerListCommonNidoqueen
	dynmultipush SootopolisCity_Mart_Text_EggListArcanine, 0
	goto SootopolisCity_Mart_EventScript_EggSellerListUncommon
	end

SootopolisCity_Mart_EventScript_EggSellerListCommonNidoking::
	dynmultipush SootopolisCity_Mart_Text_EggListNidoking, 0
	goto SootopolisCity_Mart_EventScript_EggSellerListUncommon
	end

SootopolisCity_Mart_EventScript_EggSellerListCommonNidoqueen::
	dynmultipush SootopolisCity_Mart_Text_EggListNidoqueen, 0
	goto SootopolisCity_Mart_EventScript_EggSellerListUncommon
	end

SootopolisCity_Mart_EventScript_EggSellerListUncommon::
	goto_if_eq VAR_SOOTOPOLIS_EGG_UNCOMMON, 0, SootopolisCity_Mart_EventScript_EggSellerListUncommonStaraptor
	goto_if_eq VAR_SOOTOPOLIS_EGG_UNCOMMON, 1, SootopolisCity_Mart_EventScript_EggSellerListUncommonWeavile
	dynmultipush SootopolisCity_Mart_Text_EggListHeracross, 1
	goto SootopolisCity_Mart_EventScript_EggSellerListRare
	end

SootopolisCity_Mart_EventScript_EggSellerListUncommonStaraptor::
	dynmultipush SootopolisCity_Mart_Text_EggListStaraptor, 1
	goto SootopolisCity_Mart_EventScript_EggSellerListRare
	end

SootopolisCity_Mart_EventScript_EggSellerListUncommonWeavile::
	dynmultipush SootopolisCity_Mart_Text_EggListWeavile, 1
	goto SootopolisCity_Mart_EventScript_EggSellerListRare
	end

SootopolisCity_Mart_EventScript_EggSellerListRare::
	goto_if_eq VAR_SOOTOPOLIS_EGG_RARE, 0, SootopolisCity_Mart_EventScript_EggSellerListRareAlakazam
	goto_if_eq VAR_SOOTOPOLIS_EGG_RARE, 1, SootopolisCity_Mart_EventScript_EggSellerListRareExcadrill
	dynmultipush SootopolisCity_Mart_Text_EggListEspeon, 2
	goto SootopolisCity_Mart_EventScript_EggSellerListGreninja
	end

SootopolisCity_Mart_EventScript_EggSellerListRareAlakazam::
	dynmultipush SootopolisCity_Mart_Text_EggListAlakazam, 2
	goto SootopolisCity_Mart_EventScript_EggSellerListGreninja
	end

SootopolisCity_Mart_EventScript_EggSellerListRareExcadrill::
	dynmultipush SootopolisCity_Mart_Text_EggListExcadrill, 2
	goto SootopolisCity_Mart_EventScript_EggSellerListGreninja
	end

SootopolisCity_Mart_EventScript_EggSellerListGreninja::
	goto_if_eq VAR_SOOTOPOLIS_EGG_SUPER, 1, SootopolisCity_Mart_EventScript_EggSellerListGreninjaPush
	goto SootopolisCity_Mart_EventScript_EggSellerListNoGreninja
	end

SootopolisCity_Mart_EventScript_EggSellerListGreninjaPush::
	dynmultipush SootopolisCity_Mart_Text_EggListGreninja, 3
SootopolisCity_Mart_EventScript_EggSellerListNoGreninja::
	dynmultipush SootopolisCity_Mart_Text_EggListCancel, 4
	dynmultistack 0, 3, FALSE, 3, 0, 0, DYN_MULTICHOICE_CB_NONE
	switch VAR_RESULT
	case 0, SootopolisCity_Mart_EventScript_EggSellerCommonPick
	case 1, SootopolisCity_Mart_EventScript_EggSellerUncommonPick
	case 2, SootopolisCity_Mart_EventScript_EggSellerRarePick
	case 3, SootopolisCity_Mart_EventScript_EggSellerGreninja
	case 4, SootopolisCity_Mart_EventScript_EggSellerDecline
	case MULTI_B_PRESSED, SootopolisCity_Mart_EventScript_EggSellerDecline
	end

@ Slot 0/1/2 is whichever egg of that tier was picked this talk.
SootopolisCity_Mart_EventScript_EggSellerCommonPick::
	goto_if_eq VAR_SOOTOPOLIS_EGG_COMMON, 0, SootopolisCity_Mart_EventScript_EggSellerNidoking
	goto_if_eq VAR_SOOTOPOLIS_EGG_COMMON, 1, SootopolisCity_Mart_EventScript_EggSellerNidoqueen
	goto SootopolisCity_Mart_EventScript_EggSellerArcanine
	end

SootopolisCity_Mart_EventScript_EggSellerUncommonPick::
	goto_if_eq VAR_SOOTOPOLIS_EGG_UNCOMMON, 0, SootopolisCity_Mart_EventScript_EggSellerStaraptor
	goto_if_eq VAR_SOOTOPOLIS_EGG_UNCOMMON, 1, SootopolisCity_Mart_EventScript_EggSellerWeavile
	goto SootopolisCity_Mart_EventScript_EggSellerHeracross
	end

SootopolisCity_Mart_EventScript_EggSellerRarePick::
	goto_if_eq VAR_SOOTOPOLIS_EGG_RARE, 0, SootopolisCity_Mart_EventScript_EggSellerAlakazam
	goto_if_eq VAR_SOOTOPOLIS_EGG_RARE, 1, SootopolisCity_Mart_EventScript_EggSellerExcadrill
	goto SootopolisCity_Mart_EventScript_EggSellerEspeon
	end

SootopolisCity_Mart_EventScript_EggSellerGreninja::
	msgbox SootopolisCity_Mart_Text_EggSellerGreninja, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SootopolisCity_Mart_EventScript_EggSellerList
	goto SootopolisCity_Mart_EventScript_BuyGreninjaEgg
	end

SootopolisCity_Mart_EventScript_EggSellerNidoking::
	msgbox SootopolisCity_Mart_Text_EggSellerNidoking, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SootopolisCity_Mart_EventScript_EggSellerList
	goto SootopolisCity_Mart_EventScript_BuyNidokingEgg
	end

SootopolisCity_Mart_EventScript_EggSellerStaraptor::
	msgbox SootopolisCity_Mart_Text_EggSellerStaraptor, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SootopolisCity_Mart_EventScript_EggSellerList
	goto SootopolisCity_Mart_EventScript_BuyStaraptorEgg
	end

SootopolisCity_Mart_EventScript_EggSellerAlakazam::
	msgbox SootopolisCity_Mart_Text_EggSellerAlakazam, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SootopolisCity_Mart_EventScript_EggSellerList
	goto SootopolisCity_Mart_EventScript_BuyAlakazamEgg
	end

SootopolisCity_Mart_EventScript_EggSellerNidoqueen::
	msgbox SootopolisCity_Mart_Text_EggSellerNidoqueen, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SootopolisCity_Mart_EventScript_EggSellerList
	goto SootopolisCity_Mart_EventScript_BuyNidoqueenEgg
	end

SootopolisCity_Mart_EventScript_EggSellerArcanine::
	msgbox SootopolisCity_Mart_Text_EggSellerArcanine, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SootopolisCity_Mart_EventScript_EggSellerList
	goto SootopolisCity_Mart_EventScript_BuyArcanineEgg
	end

SootopolisCity_Mart_EventScript_EggSellerWeavile::
	msgbox SootopolisCity_Mart_Text_EggSellerWeavile, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SootopolisCity_Mart_EventScript_EggSellerList
	goto SootopolisCity_Mart_EventScript_BuyWeavileEgg
	end

SootopolisCity_Mart_EventScript_EggSellerHeracross::
	msgbox SootopolisCity_Mart_Text_EggSellerHeracross, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SootopolisCity_Mart_EventScript_EggSellerList
	goto SootopolisCity_Mart_EventScript_BuyHeracrossEgg
	end

SootopolisCity_Mart_EventScript_EggSellerExcadrill::
	msgbox SootopolisCity_Mart_Text_EggSellerExcadrill, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SootopolisCity_Mart_EventScript_EggSellerList
	goto SootopolisCity_Mart_EventScript_BuyExcadrillEgg
	end

SootopolisCity_Mart_EventScript_EggSellerEspeon::
	msgbox SootopolisCity_Mart_Text_EggSellerEspeon, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SootopolisCity_Mart_EventScript_EggSellerList
	goto SootopolisCity_Mart_EventScript_BuyEspeonEgg
	end

SootopolisCity_Mart_EventScript_BuyGreninjaEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, SootopolisCity_Mart_EventScript_EggSellerNoRoom
	checkmoney 10000
	goto_if_eq VAR_RESULT, FALSE, SootopolisCity_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 10000
	updatemoneybox
	msgbox SootopolisCity_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message SootopolisCity_Mart_Text_ReceivedGreninjaEgg
	waitfanfare
	giveegg SPECIES_FROAKIE
	goto SootopolisCity_Mart_EventScript_EggSellerEnd
	end

SootopolisCity_Mart_EventScript_BuyNidokingEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, SootopolisCity_Mart_EventScript_EggSellerNoRoom
	checkmoney 500
	goto_if_eq VAR_RESULT, FALSE, SootopolisCity_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 500
	updatemoneybox
	msgbox SootopolisCity_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message SootopolisCity_Mart_Text_ReceivedNidokingEgg
	waitfanfare
	giveegg SPECIES_NIDORINO
	goto SootopolisCity_Mart_EventScript_EggSellerEnd
	end

SootopolisCity_Mart_EventScript_BuyStaraptorEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, SootopolisCity_Mart_EventScript_EggSellerNoRoom
	checkmoney 1500
	goto_if_eq VAR_RESULT, FALSE, SootopolisCity_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 1500
	updatemoneybox
	msgbox SootopolisCity_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message SootopolisCity_Mart_Text_ReceivedStaraptorEgg
	waitfanfare
	giveegg SPECIES_STARLY
	goto SootopolisCity_Mart_EventScript_EggSellerEnd
	end

SootopolisCity_Mart_EventScript_BuyAlakazamEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, SootopolisCity_Mart_EventScript_EggSellerNoRoom
	checkmoney 3000
	goto_if_eq VAR_RESULT, FALSE, SootopolisCity_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 3000
	updatemoneybox
	msgbox SootopolisCity_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message SootopolisCity_Mart_Text_ReceivedAlakazamEgg
	waitfanfare
	giveegg SPECIES_KADABRA
	goto SootopolisCity_Mart_EventScript_EggSellerEnd
	end

SootopolisCity_Mart_EventScript_BuyNidoqueenEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, SootopolisCity_Mart_EventScript_EggSellerNoRoom
	checkmoney 500
	goto_if_eq VAR_RESULT, FALSE, SootopolisCity_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 500
	updatemoneybox
	msgbox SootopolisCity_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message SootopolisCity_Mart_Text_ReceivedNidoqueenEgg
	waitfanfare
	giveegg SPECIES_NIDORINA
	goto SootopolisCity_Mart_EventScript_EggSellerEnd
	end

SootopolisCity_Mart_EventScript_BuyArcanineEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, SootopolisCity_Mart_EventScript_EggSellerNoRoom
	checkmoney 500
	goto_if_eq VAR_RESULT, FALSE, SootopolisCity_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 500
	updatemoneybox
	msgbox SootopolisCity_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message SootopolisCity_Mart_Text_ReceivedArcanineEgg
	waitfanfare
	giveegg SPECIES_GROWLITHE
	goto SootopolisCity_Mart_EventScript_EggSellerEnd
	end

SootopolisCity_Mart_EventScript_BuyWeavileEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, SootopolisCity_Mart_EventScript_EggSellerNoRoom
	checkmoney 1500
	goto_if_eq VAR_RESULT, FALSE, SootopolisCity_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 1500
	updatemoneybox
	msgbox SootopolisCity_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message SootopolisCity_Mart_Text_ReceivedWeavileEgg
	waitfanfare
	giveegg SPECIES_SNEASEL
	goto SootopolisCity_Mart_EventScript_EggSellerEnd
	end

SootopolisCity_Mart_EventScript_BuyHeracrossEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, SootopolisCity_Mart_EventScript_EggSellerNoRoom
	checkmoney 1500
	goto_if_eq VAR_RESULT, FALSE, SootopolisCity_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 1500
	updatemoneybox
	msgbox SootopolisCity_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message SootopolisCity_Mart_Text_ReceivedHeracrossEgg
	waitfanfare
	giveegg SPECIES_HERACROSS
	goto SootopolisCity_Mart_EventScript_EggSellerEnd
	end

SootopolisCity_Mart_EventScript_BuyExcadrillEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, SootopolisCity_Mart_EventScript_EggSellerNoRoom
	checkmoney 3000
	goto_if_eq VAR_RESULT, FALSE, SootopolisCity_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 3000
	updatemoneybox
	msgbox SootopolisCity_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message SootopolisCity_Mart_Text_ReceivedExcadrillEgg
	waitfanfare
	giveegg SPECIES_DRILBUR
	goto SootopolisCity_Mart_EventScript_EggSellerEnd
	end

SootopolisCity_Mart_EventScript_BuyEspeonEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, SootopolisCity_Mart_EventScript_EggSellerNoRoom
	checkmoney 3000
	goto_if_eq VAR_RESULT, FALSE, SootopolisCity_Mart_EventScript_EggSellerNoMoney
	playse SE_SHOP
	removemoney 3000
	updatemoneybox
	msgbox SootopolisCity_Mart_Text_EggSellerBought, MSGBOX_DEFAULT
	playfanfare MUS_OBTAIN_ITEM
	message SootopolisCity_Mart_Text_ReceivedEspeonEgg
	waitfanfare
	giveegg SPECIES_EEVEE
	goto SootopolisCity_Mart_EventScript_EggSellerEnd
	end

SootopolisCity_Mart_EventScript_EggSellerDecline::
	msgbox SootopolisCity_Mart_Text_EggSellerDecline, MSGBOX_DEFAULT
	goto SootopolisCity_Mart_EventScript_EggSellerEnd
	end

SootopolisCity_Mart_EventScript_EggSellerNoMoney::
	msgbox SootopolisCity_Mart_Text_EggSellerNoMoney, MSGBOX_DEFAULT
	goto SootopolisCity_Mart_EventScript_EggSellerEnd
	end

SootopolisCity_Mart_EventScript_EggSellerNoRoom::
	msgbox SootopolisCity_Mart_Text_EggSellerNoRoom, MSGBOX_DEFAULT
	goto SootopolisCity_Mart_EventScript_EggSellerEnd
	end

SootopolisCity_Mart_EventScript_EggSellerEnd::
	hidemoneybox
	release
	end

SootopolisCity_Mart_Text_EggSellerIntro:
	.string "Welcome! I sell POKéMON EGGS here.\n"
	.string "They're labelled by what they hatch into.\p"
	.string "The eggs need walking to hatch.\n"
	.string "Take a look at what I have today!$"

@ Scrolling egg list entries (one line each — the price is part of the entry).
SootopolisCity_Mart_Text_EggListNidoking:
	.string "NIDOKING EGG ¥500$"

SootopolisCity_Mart_Text_EggListNidoqueen:
	.string "NIDOQUEEN EGG ¥500$"

SootopolisCity_Mart_Text_EggListArcanine:
	.string "ARCANINE EGG ¥500$"

SootopolisCity_Mart_Text_EggListStaraptor:
	.string "STARAPTOR EGG ¥1,500$"

SootopolisCity_Mart_Text_EggListWeavile:
	.string "WEAVILE EGG ¥1,500$"

SootopolisCity_Mart_Text_EggListHeracross:
	.string "HERACROSS EGG ¥1,500$"

SootopolisCity_Mart_Text_EggListAlakazam:
	.string "ALAKAZAM EGG ¥3,000$"

SootopolisCity_Mart_Text_EggListExcadrill:
	.string "EXCADRILL EGG ¥3,000$"

SootopolisCity_Mart_Text_EggListEspeon:
	.string "ESPEON EGG ¥3,000$"

SootopolisCity_Mart_Text_EggListGreninja:
	.string "GRENINJA EGG ¥10,000$"

SootopolisCity_Mart_Text_EggListCancel:
	.string "CANCEL$"

SootopolisCity_Mart_Text_EggSellerGreninja:
	.string "Wait... a GRENINJA EGG - ¥10,000!\n"
	.string "It hatches into a FROAKIE. Want it?$"

SootopolisCity_Mart_Text_EggSellerNidoking:
	.string "A NIDOKING EGG - ¥500.\n"
	.string "It hatches into a NIDORINO. Want it?$"

SootopolisCity_Mart_Text_EggSellerStaraptor:
	.string "A STARAPTOR EGG - ¥1,500.\n"
	.string "It hatches into a STARLY. Want it?$"

SootopolisCity_Mart_Text_EggSellerAlakazam:
	.string "An ALAKAZAM EGG - ¥3,000.\n"
	.string "It hatches into a KADABRA. Want it?$"

SootopolisCity_Mart_Text_EggSellerNidoqueen:
	.string "A NIDOQUEEN EGG - ¥500.\n"
	.string "It hatches into a NIDORINA. Want it?$"

SootopolisCity_Mart_Text_EggSellerArcanine:
	.string "An ARCANINE EGG - ¥500.\n"
	.string "It hatches into a GROWLITHE. Want it?$"

SootopolisCity_Mart_Text_EggSellerWeavile:
	.string "A WEAVILE EGG - ¥1,500.\n"
	.string "It hatches into a SNEASEL. Want it?$"

SootopolisCity_Mart_Text_EggSellerHeracross:
	.string "A HERACROSS EGG - ¥1,500.\n"
	.string "It hatches into a HERACROSS. Want it?$"

SootopolisCity_Mart_Text_EggSellerExcadrill:
	.string "An EXCADRILL EGG - ¥3,000.\n"
	.string "It hatches into a DRILBUR. Want it?$"

SootopolisCity_Mart_Text_EggSellerEspeon:
	.string "An ESPEON EGG - ¥3,000.\n"
	.string "It hatches into an EEVEE. Want it?$"

SootopolisCity_Mart_Text_EggSellerBought:
	.string "Pleasure doing business!\n"
	.string "Walk plenty and it'll hatch soon.$"

SootopolisCity_Mart_Text_EggSellerDecline:
	.string "No worries! Come back anytime\n"
	.string "if you change your mind.$"

SootopolisCity_Mart_Text_EggSellerNoMoney:
	.string "You don't have enough money\n"
	.string "for that egg.$"

SootopolisCity_Mart_Text_EggSellerNoRoom:
	.string "Your party is full!\n"
	.string "Make room and come back.$"

SootopolisCity_Mart_Text_ReceivedGreninjaEgg:
	.string "{PLAYER} received the GRENINJA EGG!$"

SootopolisCity_Mart_Text_ReceivedNidokingEgg:
	.string "{PLAYER} received the NIDOKING EGG!$"

SootopolisCity_Mart_Text_ReceivedStaraptorEgg:
	.string "{PLAYER} received the STARAPTOR EGG!$"

SootopolisCity_Mart_Text_ReceivedAlakazamEgg:
	.string "{PLAYER} received the ALAKAZAM EGG!$"

SootopolisCity_Mart_Text_ReceivedNidoqueenEgg:
	.string "{PLAYER} received the NIDOQUEEN EGG!$"

SootopolisCity_Mart_Text_ReceivedArcanineEgg:
	.string "{PLAYER} received the ARCANINE EGG!$"

SootopolisCity_Mart_Text_ReceivedWeavileEgg:
	.string "{PLAYER} received the WEAVILE EGG!$"

SootopolisCity_Mart_Text_ReceivedHeracrossEgg:
	.string "{PLAYER} received the HERACROSS EGG!$"

SootopolisCity_Mart_Text_ReceivedExcadrillEgg:
	.string "{PLAYER} received the EXCADRILL EGG!$"

SootopolisCity_Mart_Text_ReceivedEspeonEgg:
	.string "{PLAYER} received the ESPEON EGG!$"
