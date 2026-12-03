@ Canopy Mire - Grass grind area (Leaf Shard home).
@ Donor layout: Route101 (20x20, gTileset_General + gTileset_Petalburg).
@ The boss is a roaming Breloom (OWE_MANUAL: the engine runs this template
@ script on talk). No catching anywhere (global). Wild egg/shard drops and
@ the drop feedback message are global - nothing re-implemented here.
@ Boss rematch: daily, by RTC day count (Mart pattern, OldaleTown_Mart).

CanopyMire_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, CanopyMire_OnLoad
	.byte 0

@ If the boss was beaten today, the hide flag is set. On a new RTC day
@ the stored day no longer matches today, so the flag is cleared and
@ the boss is back. (ON_LOAD pattern: data/maps/AncientTomb/scripts.inc)
CanopyMire_OnLoad:
	call_if_set FLAG_HIDE_CANOPY_MIRE_BRELOOM, CanopyMire_OnLoadCheckBossDay
	end

CanopyMire_OnLoadCheckBossDay:
	specialvar VAR_RESULT, GetLocalDayCount
	goto_if_eq VAR_RESULT, VAR_CANOPY_MIRE_BOSS_DAY, CanopyMire_OnLoadKeepHidden
	clearflag FLAG_HIDE_CANOPY_MIRE_BRELOOM
CanopyMire_OnLoadKeepHidden:
	return

@ Boss talk: one short line, then the battle. Lose or run and the boss
@ stays - retry any time. (Battle/outcome pattern: Route120 Kecleon,
@ data/maps/Route120/scripts.inc:189-198. No FLAG_SYS_CTRL_OBJ_DELETE /
@ VAR_0x8009 lines: those are Kecleon's catch-and-remove flow, and
@ catching does not exist in this hack - hiding is done below instead.)
CanopyMire_EventScript_BreloomBoss::
	lock
	faceplayer
	msgbox CanopyMire_Text_BreloomBoss, MSGBOX_DEFAULT
	setwildbattle SPECIES_BRELOOM, 18
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, CanopyMire_EventScript_BreloomBossWin
	release
	end

@ Win: guaranteed loot first, then the 15% egg roll.
@ (randompercentage macro: asm/macros/event.inc - random 100, TRUE if
@ VAR_RESULT < percent.)
CanopyMire_EventScript_BreloomBossWin::
	checkitemspace ITEM_RARE_TOKEN
	goto_if_eq VAR_RESULT, FALSE, CanopyMire_EventScript_BreloomBossNoRoom
	checkitemspace ITEM_LEAF_SHARD, 2
	goto_if_eq VAR_RESULT, FALSE, CanopyMire_EventScript_BreloomBossNoRoom
	checkitemspace ITEM_HYPER_POTION
	goto_if_eq VAR_RESULT, FALSE, CanopyMire_EventScript_BreloomBossNoRoom
	giveitem ITEM_RARE_TOKEN
	giveitem ITEM_LEAF_SHARD, 2
	giveitem ITEM_HYPER_POTION
	randompercentage 15
	goto_if_eq VAR_RESULT, TRUE, CanopyMire_EventScript_BreloomBossEgg
	goto CanopyMire_EventScript_BreloomBossHide
	end

CanopyMire_EventScript_BreloomBossNoRoom::
	msgbox CanopyMire_Text_BreloomBossNoRoom, MSGBOX_DEFAULT
	release
	end

@ Egg roll won. Party-full check first, Mart style
@ (getpartysize / PARTY_SIZE, data/maps/MauvilleCity_Mart/scripts.inc).
@ If the party is full the egg is lost for today: the boss still hides
@ below, so make room before challenging it again tomorrow.
CanopyMire_EventScript_BreloomBossEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, CanopyMire_EventScript_BreloomBossEggNoRoom
	playfanfare MUS_OBTAIN_ITEM
	message CanopyMire_Text_ReceivedShroomishEgg
	waitfanfare
	giveegg SPECIES_SHROOMISH
	goto CanopyMire_EventScript_BreloomBossHide
	end

CanopyMire_EventScript_BreloomBossEggNoRoom::
	msgbox CanopyMire_Text_BreloomBossEggNoRoom, MSGBOX_DEFAULT
	goto CanopyMire_EventScript_BreloomBossHide
	end

@ Hide the boss until tomorrow: set the hide flag, store today's RTC
@ day count (copyvar pattern: OldaleTown_Mart/scripts.inc), and take
@ the sprite off the map right away.
CanopyMire_EventScript_BreloomBossHide::
	setflag FLAG_HIDE_CANOPY_MIRE_BRELOOM
	setflag FLAG_MIRE_BOSS_BEATEN
	specialvar VAR_RESULT, GetLocalDayCount
	copyvar VAR_CANOPY_MIRE_BOSS_DAY, VAR_RESULT
	removeobject LOCALID_CANOPY_MIRE_BRELOOM
	release
	end

@ Woodcutter NPC: one hearsay line only. No mechanics, no Eclipse.
CanopyMire_EventScript_Woodcutter::
	lock
	faceplayer
	msgbox CanopyMire_Text_Woodcutter, MSGBOX_DEFAULT
	release
	end

@ Herbalist NPC: one small repeatable fetch quest, Oldale delivery
@ pattern (check item count, take items, give reward). She brews
@ a tea from LEAF SHARDS for her old knees - a personal want,
@ nothing to do with the region. No new flags or vars: the quest
@ is stateless, so talking to her always offers it again and the
@ reward repeats. 3 LEAF SHARDS -> 2 COMMON TOKENS.
CanopyMire_EventScript_Herbalist::
	lock
	faceplayer
	msgbox CanopyMire_Text_HerbalistOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, CanopyMire_EventScript_HerbalistDecline
	checkitem ITEM_LEAF_SHARD, 3
	goto_if_eq VAR_RESULT, FALSE, CanopyMire_EventScript_HerbalistReminder
	checkitemspace ITEM_COMMON_TOKEN, 2
	goto_if_eq VAR_RESULT, FALSE, CanopyMire_EventScript_HerbalistNoRoom
	removeitem ITEM_LEAF_SHARD, 3
	giveitem ITEM_COMMON_TOKEN, 2
	msgbox CanopyMire_Text_HerbalistDone, MSGBOX_DEFAULT
	release
	end

CanopyMire_EventScript_HerbalistDecline::
	msgbox CanopyMire_Text_HerbalistDecline, MSGBOX_DEFAULT
	release
	end

CanopyMire_EventScript_HerbalistReminder::
	msgbox CanopyMire_Text_HerbalistReminder, MSGBOX_DEFAULT
	release
	end

CanopyMire_EventScript_HerbalistNoRoom::
	msgbox CanopyMire_Text_HerbalistNoRoom, MSGBOX_DEFAULT
	release
	end

@ Flavour NPC: one ordinary line about the Mire, which changes
@ after the boss is beaten for the first time (FLAG_MIRE_BOSS_BEATEN,
@ set in the boss-win script and never cleared). She only knows
@ hearsay - the big BRELOOM is gone and the mire feels calm.
@ No Eclipse, no villain talk, no mechanics.
@ (Oldale WestWatcher pattern: data/maps/OldaleTown/scripts.inc)
CanopyMire_EventScript_MireWatcher::
	lock
	faceplayer
	goto_if_set FLAG_MIRE_BOSS_BEATEN, CanopyMire_EventScript_MireWatcherAfter
	msgbox CanopyMire_Text_MireWatcherBefore, MSGBOX_DEFAULT
	release
	end

CanopyMire_EventScript_MireWatcherAfter::
	msgbox CanopyMire_Text_MireWatcherAfter, MSGBOX_DEFAULT
	release
	end

CanopyMire_Text_BreloomBoss::
	.string "A Breloom blocks the path.\n"
	.string "It looks ready to fight!$"

CanopyMire_Text_ReceivedShroomishEgg::
	.string "{PLAYER} received the SHROOMISH EGG!$"

CanopyMire_Text_BreloomBossEggNoRoom::
	.string "Your party is full!\n"
	.string "Make room and come back tomorrow.$"

CanopyMire_Text_BreloomBossNoRoom::
	.string "Your BAG is full.\n"
	.string "Make room, then come back.$"

CanopyMire_Text_Woodcutter::
	.string "I stopped cutting here.\n"
	.string "Eggs keep vanishing in the mire.$"

CanopyMire_Text_HerbalistOffer:
	.string "My tea needs LEAF SHARDS.\n"
	.string "It soothes my old knees.\p"
	.string "Bring me 3 LEAF SHARDS and\n"
	.string "I'll pay 2 COMMON TOKENS.\p"
	.string "Will you help an old woman?$"

CanopyMire_Text_HerbalistDecline:
	.string "No trouble, dear.\n"
	.string "My knees can wait a little.$"

CanopyMire_Text_HerbalistReminder:
	.string "You don't have 3 LEAF SHARDS\n"
	.string "yet. The mire grows plenty.$"

CanopyMire_Text_HerbalistDone:
	.string "Oh, lovely! These will do\n"
	.string "just fine for my tea.\p"
	.string "Here, 2 COMMON TOKENS,\n"
	.string "as I promised. Thank you!$"

CanopyMire_Text_HerbalistNoRoom:
	.string "Your BAG is full!\n"
	.string "Make some room first.$"

CanopyMire_Text_MireWatcherBefore:
	.string "The mire is so quiet today.\n"
	.string "Only the SHROOMISH rustle.$"

CanopyMire_Text_MireWatcherAfter:
	.string "The big BRELOOM is gone!\n"
	.string "You beat it? The mire feels calm.$"

@ Aqua/Magma first-entry cutscene. Plays automatically when the player
@ steps north from either warp (coord triggers in map.json), or when
@ the player talks to either grunt first. Magma claims the mire's
@ eggs, Aqua says the mire swallows everything, and they argue
@ about someone buying eggs and shards in bulk. Nobody names
@ anyone and nothing is explained; the grunts are just as
@ confused as the player. Then they catch the player staring
@ and turn on them. Magma battles first, then Aqua.
@ VAR_MIRE_GRUNT_STATE is only set to 1 at the very end, after
@ both grunts are beaten, so if the player loses either battle
@ and whites out, the coord triggers still fire and the scene
@ replays. (Route102 pattern: data/maps/Route102/scripts.inc)
CanopyMire_EventScript_GruntScene::
	lockall
	goto_if_set FLAG_MIRE_GRUNTS_DONE, CanopyMire_EventScript_GruntSceneEnd
	@ Magma turns to Aqua to argue; Aqua turns to answer him.
	applymovement LOCALID_CANOPY_MIRE_GRUNT_MAGMA, Common_Movement_FaceRight
	applymovement LOCALID_CANOPY_MIRE_GRUNT_AQUA, Common_Movement_FaceLeft
	waitmovement 0
	msgbox CanopyMire_Text_GruntSceneMagmaWant, MSGBOX_DEFAULT
	msgbox CanopyMire_Text_GruntSceneAquaDoubt, MSGBOX_DEFAULT
	msgbox CanopyMire_Text_GruntSceneMagmaHint, MSGBOX_DEFAULT
	msgbox CanopyMire_Text_GruntSceneAquaHint, MSGBOX_DEFAULT
	@ Both turn on the player, standing south of them on the path.
	applymovement LOCALID_CANOPY_MIRE_GRUNT_MAGMA, Common_Movement_FaceDown
	applymovement LOCALID_CANOPY_MIRE_GRUNT_AQUA, Common_Movement_FaceDown
	waitmovement 0
	msgbox CanopyMire_Text_GruntSceneCaughtListening, MSGBOX_DEFAULT
	msgbox CanopyMire_Text_GruntSceneMagmaChallenge, MSGBOX_DEFAULT
	trainerbattle_single TRAINER_GRUNT_MIRE_MAGMA, CanopyMire_Text_GruntMagmaIntro, CanopyMire_Text_GruntMagmaDefeated
	msgbox CanopyMire_Text_GruntSceneAquaStepsIn, MSGBOX_DEFAULT
	trainerbattle_single TRAINER_GRUNT_MIRE_AQUA, CanopyMire_Text_GruntAquaIntro, CanopyMire_Text_GruntAquaDefeated
	setflag FLAG_MIRE_GRUNTS_DONE
	setvar VAR_MIRE_GRUNT_STATE, 1
	setflag FLAG_HIDE_MIRE_GRUNT_MAGMA
	setflag FLAG_HIDE_MIRE_GRUNT_AQUA
	msgbox CanopyMire_Text_GruntSceneAfterBattle, MSGBOX_DEFAULT
	releaseall
	end

CanopyMire_EventScript_GruntSceneEnd::
	releaseall
	end

CanopyMire_Text_GruntSceneMagmaWant:
	.string "TEAM MAGMA GRUNT: The eggs in\n"
	.string "this mire are ours.\p"
	.string "They keep vanishing, and I want\n"
	.string "to know where they go!$"

CanopyMire_Text_GruntSceneAquaDoubt:
	.string "TEAM AQUA GRUNT: Ours? Please.\n"
	.string "This mire swallows all.\p"
	.string "Eggs, shards, boots.\n"
	.string "Nothing comes back out!$"

CanopyMire_Text_GruntSceneMagmaHint:
	.string "TEAM MAGMA GRUNT: Someone is\n"
	.string "buying eggs and shards in bulk.$"

CanopyMire_Text_GruntSceneAquaHint:
	.string "TEAM AQUA GRUNT: And the rare\n"
	.string "ones vanish first.$"

CanopyMire_Text_GruntSceneCaughtListening:
	.string "TEAM MAGMA GRUNT: ...What are\n"
	.string "YOU staring at?\p"
	.string "TEAM AQUA GRUNT: Yeah!\n"
	.string "You heard all that, huh?$"

CanopyMire_Text_GruntSceneMagmaChallenge:
	.string "TEAM MAGMA GRUNT: You think\n"
	.string "you can just listen in?\p"
	.string "Let's see you fight\n"
	.string "after I beat you!$"

CanopyMire_Text_GruntMagmaIntro:
	.string "TEAM MAGMA GRUNT: You want\n"
	.string "the eggs? Beat me first!$"

CanopyMire_Text_GruntMagmaDefeated:
	.string "TEAM MAGMA GRUNT: Ugh...\n"
	.string "Sunk in the mud again...$"

CanopyMire_Text_GruntSceneAquaStepsIn:
	.string "TEAM AQUA GRUNT: My turn now.\n"
	.string "I will finish this!$"

CanopyMire_Text_GruntAquaIntro:
	.string "TEAM AQUA GRUNT: The mire\n"
	.string "does not scare me.\p"
	.string "You do not either!$"

CanopyMire_Text_GruntAquaDefeated:
	.string "TEAM AQUA GRUNT: Argh!\n"
	.string "Even the mud beats me...$"

CanopyMire_Text_GruntSceneAfterBattle:
	.string "TEAM MAGMA GRUNT: Fine...\n"
	.string "We will go. But we will be back!\p"
	.string "TEAM AQUA GRUNT: Yeah...\n"
	.string "Something here is wrong.$"
