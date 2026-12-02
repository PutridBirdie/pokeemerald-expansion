CentralHub_MapScripts::
	.byte 0

CentralHub_EventScript_Slayer::
	msgbox CentralHub_Text_Slayer, MSGBOX_NPC
	end

CentralHub_EventScript_Crafter::
	msgbox CentralHub_Text_Crafter, MSGBOX_NPC
	end

CentralHub_EventScript_HubSign::
	msgbox CentralHub_Text_HubSign, MSGBOX_SIGN
	end

@ Common gacha — same pattern as the Oldale one: 1 COMMON TOKEN per pull,
@ six level-5 hatched Pokemon. Tokens for gacha, money for Mart eggs.
CentralHub_EventScript_GachaCommon::
	lock
	faceplayer
	msgbox CentralHub_Text_GachaCommonIntro, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CentralHub_EventScript_GachaCommonDecline
	checkitem ITEM_COMMON_TOKEN
	goto_if_eq VAR_RESULT, FALSE, CentralHub_EventScript_GachaCommonNoToken
	random 6
	goto_if_eq VAR_RESULT, 0, CentralHub_EventScript_GachaCommonZigzagoon
	goto_if_eq VAR_RESULT, 1, CentralHub_EventScript_GachaCommonWurmple
	goto_if_eq VAR_RESULT, 2, CentralHub_EventScript_GachaCommonPoochyena
	goto_if_eq VAR_RESULT, 3, CentralHub_EventScript_GachaCommonTaillow
	goto_if_eq VAR_RESULT, 4, CentralHub_EventScript_GachaCommonWingull
	goto_if_eq VAR_RESULT, 5, CentralHub_EventScript_GachaCommonLotad
	end

CentralHub_EventScript_GachaCommonZigzagoon::
	givemon SPECIES_ZIGZAGOON, 5, ITEM_NONE
	goto CentralHub_EventScript_GachaCommonGiven
	end

CentralHub_EventScript_GachaCommonWurmple::
	givemon SPECIES_WURMPLE, 5, ITEM_NONE
	goto CentralHub_EventScript_GachaCommonGiven
	end

CentralHub_EventScript_GachaCommonPoochyena::
	givemon SPECIES_POOCHYENA, 5, ITEM_NONE
	goto CentralHub_EventScript_GachaCommonGiven
	end

CentralHub_EventScript_GachaCommonTaillow::
	givemon SPECIES_TAILLOW, 5, ITEM_NONE
	goto CentralHub_EventScript_GachaCommonGiven
	end

CentralHub_EventScript_GachaCommonWingull::
	givemon SPECIES_WINGULL, 5, ITEM_NONE
	goto CentralHub_EventScript_GachaCommonGiven
	end

CentralHub_EventScript_GachaCommonLotad::
	givemon SPECIES_LOTAD, 5, ITEM_NONE
	goto CentralHub_EventScript_GachaCommonGiven
	end

CentralHub_EventScript_GachaCommonGiven::
	goto_if_eq VAR_RESULT, 2, CentralHub_EventScript_GachaCommonNoRoom
	removeitem ITEM_COMMON_TOKEN
	playse SE_SHOP
	msgbox CentralHub_Text_GachaCommonGotMon, MSGBOX_DEFAULT
	release
	end

CentralHub_EventScript_GachaCommonDecline::
	msgbox CentralHub_Text_GachaCommonDecline, MSGBOX_DEFAULT
	release
	end

CentralHub_EventScript_GachaCommonNoToken::
	msgbox CentralHub_Text_GachaCommonNoToken, MSGBOX_DEFAULT
	release
	end

CentralHub_EventScript_GachaCommonNoRoom::
	msgbox CentralHub_Text_GachaCommonNoRoom, MSGBOX_DEFAULT
	release
	end

CentralHub_Text_Slayer:
	.string "I hand out SLAYER tasks.\n"
	.string "Hunt what I ask, earn rewards.\p"
	.string "My board's not ready yet.\n"
	.string "Check back soon!$"

CentralHub_Text_Crafter:
	.string "I craft EVO STONES from shards.\n"
	.string "Bring me 10 of one kind.\p"
	.string "My anvil's still warming up.\n"
	.string "Check back soon!$"

CentralHub_Text_HubSign:
	.string "CENTRAL HUB\n"
	.string "A hidden meeting place.$"

CentralHub_Text_GachaCommonIntro:
	.string "This GACHA MACHINE is full of\n"
	.string "bright, colourful eggs!\p"
	.string "It costs 1 COMMON TOKEN\n"
	.string "for one pull. Want a go?$"

CentralHub_Text_GachaCommonDecline:
	.string "Maybe next time, then!$"

CentralHub_Text_GachaCommonNoToken:
	.string "You don't have a COMMON TOKEN.\n"
	.string "Trainers drop them when you beat them.$"

CentralHub_Text_GachaCommonNoRoom:
	.string "Your party and PC are both full!\n"
	.string "Make room and come back.$"

CentralHub_Text_GachaCommonGotMon:
	.string "The machine whirs and clicks!\n"
	.string "A POKéMON hatched straight away!$"
