FortreeCity_MapScripts::
	map_script MAP_SCRIPT_ON_TRANSITION, FortreeCity_OnTransition
	map_script MAP_SCRIPT_ON_RESUME, FortreeCity_OnResume
	map_script MAP_SCRIPT_ON_FRAME_TABLE, FortreeCity_OnFrame
	.byte 0

FortreeCity_OnTransition:
	setflag FLAG_VISITED_FORTREE_CITY
	@ Reset the quest-marker gate on map entry. VAR_TEMP_3 is the
	@ one-shot gate: it must be 0 for the OnFrame marker script to
	@ run (same pattern as Oldale / Rustboro).
	setvar VAR_TEMP_3, 0
	end

FortreeCity_OnFrame:
	map_script_2 VAR_TEMP_3, 0, FortreeCity_EventScript_QuestMarker
	.2byte 0

FortreeCity_OnResume:
	setstepcallback STEP_CB_FORTREE_BRIDGE
	end

FortreeCity_EventScript_Man::
	msgbox FortreeCity_Text_SawGiganticPokemonInSky, MSGBOX_NPC
	end

FortreeCity_EventScript_Woman::
	lock
	faceplayer
	goto_if_set FLAG_KECLEON_FLED_FORTREE, FortreeCity_EventScript_WomanGymAccessible
	msgbox FortreeCity_Text_SomethingBlockingGym, MSGBOX_DEFAULT
	release
	end

FortreeCity_EventScript_WomanGymAccessible::
	msgbox FortreeCity_Text_ThisTimeIllBeatWinona, MSGBOX_DEFAULT
	release
	end

FortreeCity_EventScript_Girl::
	msgbox FortreeCity_Text_TreesGrowByDrinkingRainwater, MSGBOX_NPC
	end

FortreeCity_EventScript_OldMan::
	msgbox FortreeCity_Text_EveryoneHealthyAndLively, MSGBOX_NPC
	end

FortreeCity_EventScript_Boy::
	msgbox FortreeCity_Text_BugPokemonComeThroughWindow, MSGBOX_NPC
	end

FortreeCity_EventScript_GameboyKid::
	msgbox FortreeCity_Text_PokemonThatEvolveWhenTraded, MSGBOX_NPC
	end

FortreeCity_EventScript_CitySign::
	msgbox FortreeCity_Text_CitySign, MSGBOX_SIGN
	end

FortreeCity_EventScript_GymSign::
	msgbox FortreeCity_Text_GymSign, MSGBOX_SIGN
	end

FortreeCity_EventScript_Kecleon::
	lock
	faceplayer
	checkitem ITEM_DEVON_SCOPE
	goto_if_eq VAR_RESULT, TRUE, FortreeCity_EventScript_AskUseDevonScope
	msgbox FortreeCity_Text_SomethingUnseeable, MSGBOX_DEFAULT
	release
	end

FortreeCity_EventScript_AskUseDevonScope::
	msgbox FortreeCity_Text_UnseeableUseDevonScope, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, YES, FortreeCity_EventScript_UseDevonScope
	release
	end

FortreeCity_EventScript_UseDevonScope::
	msgbox FortreeCity_Text_UsedDevonScopePokemonFled, MSGBOX_DEFAULT
	closemessage
	applymovement VAR_LAST_TALKED, Movement_KecleonAppears
	waitmovement 0
	waitse
	playmoncry SPECIES_KECLEON, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	applymovement VAR_LAST_TALKED, FortreeCity_Movement_KecleonFlee
	waitmovement 0
	removeobject VAR_LAST_TALKED
	setflag FLAG_KECLEON_FLED_FORTREE
	release
	end

FortreeCity_Movement_KecleonFlee:
	walk_right
	step_end

FortreeCity_Text_SawGiganticPokemonInSky:
	.string "No one believes me, but I saw this\n"
	.string "gigantic POKéMON in the sky.\p"
	.string "It seemed to squirm as it flew toward\n"
	.string "ROUTE 131.\p"
	.string "By the way… Sniff…\n"
	.string "Um… You, uh…smell singed.\p"
	.string "Were you at a volcano or something?$"

FortreeCity_Text_SomethingBlockingGym:
	.string "I want to go to the POKéMON GYM,\n"
	.string "but something's blocking the way.\p"
	.string "After all the bother I went through\n"
	.string "training on ROUTE 120…$"

FortreeCity_Text_ThisTimeIllBeatWinona:
	.string "I've got my pride-and-joy POKéMON\n"
	.string "with me. This time, I'll beat WINONA.$"

FortreeCity_Text_TreesGrowByDrinkingRainwater:
	.string "The ground absorbs rainwater, and\n"
	.string "trees grow by drinking that water…\p"
	.string "Our FORTREE CITY exists because\n"
	.string "there's both water and soil.$"

FortreeCity_Text_EveryoneHealthyAndLively:
	.string "The CITY consists of homes built on\n"
	.string "trees.\p"
	.string "Perhaps because of that lifestyle,\n"
	.string "everyone is healthy and lively.\p"
	.string "Why, even myself--I feel as if I've\n"
	.string "grown thirty years younger.$"

FortreeCity_Text_BugPokemonComeThroughWindow:
	.string "Living on top of trees is okay.\p"
	.string "But sometimes BUG POKéMON come in\n"
	.string "through windows.\l"
	.string "It can be really startling.$"

FortreeCity_Text_PokemonThatEvolveWhenTraded:
	.string "There are POKéMON that evolve when\n"
	.string "you trade them! That's what I heard.$"

FortreeCity_Text_SomethingUnseeable:
	.string "Something unseeable is in the way.$"

FortreeCity_Text_UnseeableUseDevonScope:
	.string "Something unseeable is in the way.\p"
	.string "Want to use the DEVON SCOPE?$"

FortreeCity_Text_UsedDevonScopePokemonFled:
	.string "{PLAYER} used the DEVON SCOPE.\p"
	.string "An invisible POKéMON became completely\n"
	.string "visible!\p"
	.string "The startled POKéMON fled!$"

FortreeCity_Text_CitySign:
	.string "FORTREE CITY\n"
	.string "“The treetop city that frolics with\l"
	.string "nature.”$"

FortreeCity_Text_GymSign:
	.string "FORTREE CITY POKéMON GYM\n"
	.string "LEADER: WINONA\p"
	.string "“The bird user taking flight into\n"
	.string "the world.”$"

@ ===========================================================================
@ FORTREE STORY QUESTS (Egg Drop hack, 5 Dec 2026)
@ ---------------------------------------------------------------------------
@ Four custom quests, gym town: 2 open, 2 locked behind FLAG_BADGE06_GET
@ (WINONA - verified: set in FortreeCity_Gym/scripts.inc).
@ Each quest follows the Organic Dialogue Guide: 1 idea per box,
@ 1-2 sentences, max 2 lines per page (\p after every 2 lines),
@ no em dashes, one concrete want per giver, lore rationed.
@
@ State vars (coordinator: define in vars.h; VARS_END is now 0x414B,
@ 40 quest vars 0x4124-0x414B, verified by grep):
@   VAR_FORTREE_GARDEN_QUEST   0x4137 - 0 not offered, 1 planted
@     (needs the watering can), 2 has the can (needs watering),
@     3 watered (waiting for tomorrow), 4 pest out (battle
@     pending), 5 pest beaten (ready to harvest), 6 done.
@   VAR_FORTREE_GARDEN_DAY     0x413B - RTC day count the berry
@     was planted (GetLocalDayCount special, same as the Mart
@     egg-stock pattern).
@   VAR_FORTREE_HIDEOUT_QUEST  0x4138 - 0 not offered, 1 active
@     (kid at spot 1), 2 found 1 (spot 2), 3 found 2 (spot 3),
@     4 done.
@   VAR_FORTREE_LEDGER_QUEST   0x4139 - 0 not offered (locked
@     before WINONA), 1 active (interviewing), 2 all three
@     asked (ready to confront PIP), 3 PIP confronted (rope
@     search), 4 rope found (ready to hand in), 5 done.
@   VAR_FORTREE_THIEF_QUEST    0x413A - 0 not offered (locked
@     before WINONA), 1 active (fake egg planted, trap set),
@     2 thief caught (ready to hand in), 3 done.
@
@ Flags (coordinator: define in flags.h; 0x276-0x27C are all
@ FLAG_UNUSED, verified by grep):
@   FLAG_HIDE_FORTREE_FAKE_EGG    0x276 - fake-egg nest hidden
@     until the thief quest is accepted (set at New Game).
@   FLAG_HIDE_FORTREE_NEST_THIEF  0x277 - thief hidden until the
@     trap springs (set at New Game).
@   FLAG_FORTREE_LEDGER_ASKED_MARO 0x278 - MARO interviewed.
@   FLAG_FORTREE_LEDGER_ASKED_LENA 0x279 - LENA interviewed.
@   FLAG_FORTREE_LEDGER_ASKED_PIP  0x27A - PIP interviewed.
@   FLAG_HIDE_FORTREE_ROPE        0x27B - rope ball hidden until
@     PIP is confronted (set at New Game).
@   FLAG_HIDE_FORTREE_PEST_KID    0x27C - garden pest kid hidden
@     until the sprout is ready (set at New Game).
@ The four HIDE flags must be SET in new_game.inc (same lesson
@ as the lab MAY hide-flag bug: an object whose hide flag is
@ never set at New Game stands visible from the first entry).
@
@ New objects in FortreeCity/map.json (LOCALIDs are 1-based by
@ map.json order; vanilla objects are 1-7, so these are 8-18):
@   LOCALID_FORTREE_GARDENER    8 - gardener at (20,4), the
@     north rooftop platform, elev 4.
@   LOCALID_FORTREE_HIDEOUT_KID 9 - FINN at (12,18), southwest
@     platform; relocates by setobjectxyperm to (39,10), then
@     (2,7), then (33,16), then back home.
@   LOCALID_FORTREE_LEDGER_KEEPER 10 - treehouse keeper at
@     (19,11), central bridge.
@   LOCALID_FORTREE_LEDGER_MARO  11 - MARO at (33,3), north
@     platform by HOUSE4, elev 4.
@   LOCALID_FORTREE_LEDGER_LENA  12 - LENA at (7,16), southwest
@     platform.
@   LOCALID_FORTREE_LEDGER_PIP   13 - PIP at (10,17), southwest
@     platform by the south ladder.
@   LOCALID_FORTREE_BIRDWATCHER 14 - birdwatcher at (32,17),
@     southeast platform.
@   LOCALID_FORTREE_FAKE_EGG    15 - fake-egg nest (QUEST_NEST
@     gfx) at (36,17), southeast platform.
@   LOCALID_FORTREE_NEST_THIEF  16 - thief (HIKER gfx) at
@     (37,17), hidden until the trap springs.
@   LOCALID_FORTREE_ROPE        17 - rope item ball at (6,17),
@     under the south ladder, hidden until PIP cracks.
@   LOCALID_FORTREE_PEST_KID    18 - TOBY (BUG_CATCHER gfx) at
@     (22,4), north rooftop platform, hidden until day 2.
@ All 11 tiles were verified walkable from
@ data/layouts/FortreeCity/map.bin (collision 0, one connected
@ walkable component; door tiles are collision 1 by design).
@ The Decoration Shop lends the watering can: one quest branch
@ at the top of FortreeCity_DecorationShop_EventScript_ClerkDesks
@ (no new objects there; the clerk is LOCALID 3 in that map).
@
@ Trainers (coordinator: define in opponents.h + trainers.party;
@ next free trainer numbers follow the current max in
@ opponents.h - verify at merge time):
@   TRAINER_FORTREE_HIDEOUT_FINN - Youngster FINN, Taillow
@     Lv 26 + Wingull Lv 26, default gen_9 moves (both have
@     damaging moves: Wing Attack / Aerial Ace, Wing Attack /
@     Water Pulse - verified in level_up_learnsets/gen_9.h).
@   TRAINER_FORTREE_PEST_TOBY - Bug Catcher TOBY, Beautifly
@     Lv 28 + Dustox Lv 28, default gen_9 moves (Air Cutter /
@     Mega Drain / Leech Life, Venoshock / Psybeam / Leech Life
@     - verified damaging).
@   TRAINER_FORTREE_NEST_THIEF - Hiker "???", Mightyena Lv 30
@     + Golbat Lv 30. Mightyena's default last-4 at 30 is
@     Roar / Swagger / Assurance / Scary Face (only Assurance
@     damages), so it needs EXPLICIT moves: Bite, Tackle,
@     Howl, Assurance (all learned by Lv 30, verified).
@     Golbat's default last-4 (Mean Look / Poison Fang /
@     Quick Guard / Air Cutter) has two damaging moves, so no
@     explicit moves needed. Name is "???" on purpose: no name,
@     no logo - he runs before you can question him.
@ All three battles use the cutscene-battle rule (setvar
@ VAR_LAST_TALKED + trainerbattle_object, per the Dewford
@ Gauntlet pattern). A loss whites out as normal and the quest
@ state stays put, so the scene replays.
@ ===========================================================================

@ Quest marker - one OnFrame script for all FOUR quest givers,
@ same one-shot pattern as Oldale (setvar VAR_TEMP_3, 1 on the
@ first run so the entry stops matching; an OnFrame entry that
@ matches every frame eats all player input). The bubble shows
@ once when the player walks in; the quest log is the record.
@ addobject first for every giver (spawn-rect rule: they can sit
@ outside the engine's object-spawn view when the player exits
@ a building). Each section falls through to the next, so all
@ four bubbles can show on the same entry.
@ Gardener: "!" when unoffered, "?" when watered and a day has
@ passed (state 3 + day check) or pest beaten (state 5).
@ FINN: "!" only while unoffered - no bubble while he is hiding,
@ the player has to search. Keeper: "!" when unoffered AND the
@ WINONA badge is held, "?" when the rope is found (state 4).
@ Birdwatcher: "!" when unoffered AND the badge is held, "?"
@ when the thief is caught (state 2).
FortreeCity_EventScript_QuestMarker::
	setvar VAR_TEMP_3, 1
	addobject LOCALID_FORTREE_GARDENER
	addobject LOCALID_FORTREE_HIDEOUT_KID
	addobject LOCALID_FORTREE_LEDGER_KEEPER
	addobject LOCALID_FORTREE_BIRDWATCHER
	goto_if_eq VAR_FORTREE_GARDEN_QUEST, 0, FortreeCity_EventScript_QuestMarkerGardenExclaim
	goto_if_eq VAR_FORTREE_GARDEN_QUEST, 3, FortreeCity_EventScript_QuestMarkerGardenCheckReady
	goto_if_eq VAR_FORTREE_GARDEN_QUEST, 5, FortreeCity_EventScript_QuestMarkerGardenQuestion
	goto FortreeCity_EventScript_QuestMarkerKid

FortreeCity_EventScript_QuestMarkerGardenCheckReady::
	specialvar VAR_RESULT, GetLocalDayCount
	goto_if_eq VAR_RESULT, VAR_FORTREE_GARDEN_DAY, FortreeCity_EventScript_QuestMarkerKid
	applymovement LOCALID_FORTREE_GARDENER, Common_Movement_QuestionMark
	goto FortreeCity_EventScript_QuestMarkerKid

FortreeCity_EventScript_QuestMarkerGardenExclaim::
	applymovement LOCALID_FORTREE_GARDENER, Common_Movement_ExclamationMark
	goto FortreeCity_EventScript_QuestMarkerKid

FortreeCity_EventScript_QuestMarkerGardenQuestion::
	applymovement LOCALID_FORTREE_GARDENER, Common_Movement_QuestionMark
	goto FortreeCity_EventScript_QuestMarkerKid

FortreeCity_EventScript_QuestMarkerKid::
	goto_if_eq VAR_FORTREE_HIDEOUT_QUEST, 0, FortreeCity_EventScript_QuestMarkerKidExclaim
	goto FortreeCity_EventScript_QuestMarkerKeeper

FortreeCity_EventScript_QuestMarkerKidExclaim::
	applymovement LOCALID_FORTREE_HIDEOUT_KID, Common_Movement_ExclamationMark
	goto FortreeCity_EventScript_QuestMarkerKeeper

FortreeCity_EventScript_QuestMarkerKeeper::
	goto_if_eq VAR_FORTREE_LEDGER_QUEST, 4, FortreeCity_EventScript_QuestMarkerKeeperQuestion
	goto_if_eq VAR_FORTREE_LEDGER_QUEST, 0, FortreeCity_EventScript_QuestMarkerKeeperCheckBadge
	goto FortreeCity_EventScript_QuestMarkerBirdwatcher

FortreeCity_EventScript_QuestMarkerKeeperCheckBadge::
	goto_if_unset FLAG_BADGE06_GET, FortreeCity_EventScript_QuestMarkerBirdwatcher
	applymovement LOCALID_FORTREE_LEDGER_KEEPER, Common_Movement_ExclamationMark
	goto FortreeCity_EventScript_QuestMarkerBirdwatcher

FortreeCity_EventScript_QuestMarkerKeeperQuestion::
	applymovement LOCALID_FORTREE_LEDGER_KEEPER, Common_Movement_QuestionMark
	goto FortreeCity_EventScript_QuestMarkerBirdwatcher

FortreeCity_EventScript_QuestMarkerBirdwatcher::
	goto_if_eq VAR_FORTREE_THIEF_QUEST, 2, FortreeCity_EventScript_QuestMarkerBirdwatcherQuestion
	goto_if_eq VAR_FORTREE_THIEF_QUEST, 0, FortreeCity_EventScript_QuestMarkerBirdwatcherCheckBadge
	goto FortreeCity_EventScript_QuestMarkerEnd

FortreeCity_EventScript_QuestMarkerBirdwatcherCheckBadge::
	goto_if_unset FLAG_BADGE06_GET, FortreeCity_EventScript_QuestMarkerEnd
	applymovement LOCALID_FORTREE_BIRDWATCHER, Common_Movement_ExclamationMark
	end

FortreeCity_EventScript_QuestMarkerBirdwatcherQuestion::
	applymovement LOCALID_FORTREE_BIRDWATCHER, Common_Movement_QuestionMark
	end

FortreeCity_EventScript_QuestMarkerEnd::
	end

@ ===========================================================================
@ QUEST 1 - THE ROOFTOP GARDEN (open)
@ Gardener on the north rooftop platform. His soil is dry and
@ his watering can is broken. Beat 1: plant the ORAN BERRY he
@ gives you. Beat 2: borrow the DECORATION SHOP's can and water
@ it. Beat 3 (next real day): a kid's bug POKéMON is eating the
@ sprout - battle TOBY, then harvest. Reward: 3 ORAN BERRIES
@ (the harvest) + 2 COMMON TOKENS.
@ ===========================================================================

FortreeCity_EventScript_Gardener::
	lock
	faceplayer
	goto_if_eq VAR_FORTREE_GARDEN_QUEST, 5, FortreeCity_EventScript_GardenHarvest
	goto_if_eq VAR_FORTREE_GARDEN_QUEST, 4, FortreeCity_EventScript_GardenPestReminder
	goto_if_eq VAR_FORTREE_GARDEN_QUEST, 3, FortreeCity_EventScript_GardenWaiting
	goto_if_eq VAR_FORTREE_GARDEN_QUEST, 2, FortreeCity_EventScript_GardenWater
	goto_if_eq VAR_FORTREE_GARDEN_QUEST, 1, FortreeCity_EventScript_GardenNeedCan
	goto_if_eq VAR_FORTREE_GARDEN_QUEST, 6, FortreeCity_EventScript_GardenDone
	msgbox FortreeCity_Text_GardenOffer, MSGBOX_DEFAULT
	closemessage
	msgbox FortreeCity_Text_GardenOfferAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FortreeCity_EventScript_GardenDecline
	goto FortreeCity_EventScript_GardenAccept
	end

FortreeCity_EventScript_GardenDecline::
	msgbox FortreeCity_Text_GardenDecline, MSGBOX_DEFAULT
	release
	end

FortreeCity_EventScript_GardenNoRoom::
	msgbox FortreeCity_Text_GardenNoRoom, MSGBOX_DEFAULT
	release
	end

FortreeCity_EventScript_GardenAccept::
	@ Bag check first: the berry is given in this talk.
	checkitemspace ITEM_ORAN_BERRY
	goto_if_eq VAR_RESULT, FALSE, FortreeCity_EventScript_GardenNoRoom
	setvar VAR_FORTREE_GARDEN_QUEST, 1
	specialvar VAR_RESULT, GetLocalDayCount
	copyvar VAR_FORTREE_GARDEN_DAY, VAR_RESULT
	msgbox FortreeCity_Text_GardenAccepted, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_ORAN_BERRY
	msgbox FortreeCity_Text_GardenPlanted, MSGBOX_DEFAULT
	closemessage
	msgbox FortreeCity_Text_GardenNeedWater, MSGBOX_DEFAULT
	release
	end

FortreeCity_EventScript_GardenNeedCan::
	msgbox FortreeCity_Text_GardenNeedCan, MSGBOX_DEFAULT
	release
	end

@ The watering: the gardener turns to the bed beside him,
@ the rain sound plays for the watering, then he turns back.
FortreeCity_EventScript_GardenWater::
	msgbox FortreeCity_Text_GardenWater, MSGBOX_DEFAULT
	closemessage
	applymovement LOCALID_FORTREE_GARDENER, Common_Movement_WalkInPlaceFasterRight
	waitmovement 0
	playse SE_RAIN
	delay 40
	applymovement LOCALID_FORTREE_GARDENER, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox FortreeCity_Text_GardenWatered, MSGBOX_DEFAULT
	setvar VAR_FORTREE_GARDEN_QUEST, 3
	release
	end

@ Day check: same RTC day as planting means not ready yet.
FortreeCity_EventScript_GardenWaiting::
	specialvar VAR_RESULT, GetLocalDayCount
	goto_if_eq VAR_RESULT, VAR_FORTREE_GARDEN_DAY, FortreeCity_EventScript_GardenNotReady
	@ A day has passed - and something is eating the sprout.
	msgbox FortreeCity_Text_GardenPestSpotted, MSGBOX_DEFAULT
	closemessage
	clearflag FLAG_HIDE_FORTREE_PEST_KID
	addobject LOCALID_FORTREE_PEST_KID
	playse SE_PIN
	applymovement LOCALID_FORTREE_PEST_KID, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_FORTREE_PEST_KID, Common_Movement_Delay48
	waitmovement 0
	msgbox FortreeCity_Text_GardenPestPoint, MSGBOX_DEFAULT
	setvar VAR_FORTREE_GARDEN_QUEST, 4
	release
	end

FortreeCity_EventScript_GardenNotReady::
	msgbox FortreeCity_Text_GardenNotReady, MSGBOX_DEFAULT
	release
	end

FortreeCity_EventScript_GardenPestReminder::
	msgbox FortreeCity_Text_GardenPestReminder, MSGBOX_DEFAULT
	release
	end

FortreeCity_EventScript_GardenHarvest::
	@ Bag checks before the closing dialogue (reward-order rule).
	checkitemspace ITEM_ORAN_BERRY, 3
	goto_if_eq VAR_RESULT, FALSE, FortreeCity_EventScript_GardenNoRoom
	checkitemspace ITEM_COMMON_TOKEN, 2
	goto_if_eq VAR_RESULT, FALSE, FortreeCity_EventScript_GardenNoRoom
	msgbox FortreeCity_Text_GardenHarvest, MSGBOX_DEFAULT
	closemessage
	playse SE_SUCCESS
	giveitem ITEM_ORAN_BERRY, 3
	giveitem ITEM_COMMON_TOKEN, 2
	setvar VAR_FORTREE_GARDEN_QUEST, 6
	release
	end

FortreeCity_EventScript_GardenDone::
	msgbox FortreeCity_Text_GardenDone, MSGBOX_DEFAULT
	release
	end

@ TOBY, the garden pest: his bug POKéMON got loose in the bed.
@ Talk-started battle, Dewford Gauntlet pattern (setvar
@ VAR_LAST_TALKED + trainerbattle_object). A loss whites out
@ and the quest stays at 4, so the battle replays.
FortreeCity_EventScript_PestKid::
	lock
	faceplayer
	msgbox FortreeCity_Text_PestKidIntro, MSGBOX_DEFAULT
	closemessage
	setvar VAR_LAST_TALKED, LOCALID_FORTREE_PEST_KID
	trainerbattle_object LOCALID_FORTREE_PEST_KID, TRAINER_FORTREE_PEST_TOBY, FortreeCity_Text_PestKidBattleIntro, FortreeCity_Text_PestKidBattleDefeat
	msgbox FortreeCity_Text_PestKidAfter, MSGBOX_DEFAULT
	closemessage
	removeobject LOCALID_FORTREE_PEST_KID
	setflag FLAG_HIDE_FORTREE_PEST_KID
	setvar VAR_FORTREE_GARDEN_QUEST, 5
	release
	end

FortreeCity_Text_GardenOffer:
	.string "My rooftop garden's soil\n"
	.string "is bone dry.\p"
	.string "Plant this berry, water\n"
	.string "it, and come back tomorrow.\p"
	.string "I'll split the harvest\n"
	.string "with you. Deal?$"

FortreeCity_Text_GardenOfferAsk:
	.string "Will you help my garden\n"
	.string "grow?$"

FortreeCity_Text_GardenDecline:
	.string "Ah, well. The soil can\n"
	.string "wait. It has waited years.$"

FortreeCity_Text_GardenAccepted:
	.string "Grand! Take this ORAN\n"
	.string "BERRY.\p"
	.string "Plant it in the bed\n"
	.string "beside me.$"

FortreeCity_Text_GardenPlanted:
	.string "You plant the ORAN BERRY\n"
	.string "in the rooftop bed.\p"
	.string "Good soil. It'll take\n"
	.string "root by nightfall.$"

FortreeCity_Text_GardenNeedWater:
	.string "Now it needs water, and\n"
	.string "my can broke yesterday.\p"
	.string "The DECORATION SHOP lent\n"
	.string "me one before. Go and ask.$"

FortreeCity_Text_GardenNeedCan:
	.string "The berry's in the bed.\p"
	.string "Fetch that watering can\n"
	.string "from the DECORATION SHOP.$"

FortreeCity_Text_GardenWater:
	.string "The can! Let's give that\n"
	.string "berry a drink.$"

FortreeCity_Text_GardenWatered:
	.string "There. The soil drinks\n"
	.string "it right up.\p"
	.string "Come back tomorrow. It'll\n"
	.string "be a sprout by then.$"

FortreeCity_Text_GardenNotReady:
	.string "It's still drinking. Come\n"
	.string "back tomorrow.$"

FortreeCity_Text_GardenPestSpotted:
	.string "...Wait. Something's moving\n"
	.string "in the bed!$"

FortreeCity_Text_GardenPestPoint:
	.string "That's TOBY's bug POKéMON!\n"
	.string "It's eating my sprout!\p"
	.string "Go on, tell him to call\n"
	.string "it off!$"

FortreeCity_Text_GardenPestReminder:
	.string "TOBY's bug is still in my\n"
	.string "bed! Go and tell him!$"

FortreeCity_Text_PestKidIntro:
	.string "Huh? My BUG POKéMON just\n"
	.string "wanted a snack!\p"
	.string "If you want it gone,\n"
	.string "you'll have to beat me!$"

FortreeCity_Text_PestKidBattleIntro:
	.string "My bugs are hungry, and\n"
	.string "so am I! Let's go!$"

FortreeCity_Text_PestKidBattleDefeat:
	.string "Aw, fine! I'll call it\n"
	.string "back. Happy?$"

FortreeCity_Text_PestKidAfter:
	.string "OK, OK! I'll call it back.\n"
	.string "Tell the old man I'm sorry.$"

FortreeCity_Text_GardenHarvest:
	.string "Look at it! Three fat\n"
	.string "berries, overnight.\p"
	.string "You kept your half of the\n"
	.string "deal. Take these.$"

FortreeCity_Text_GardenDone:
	.string "My garden's the greenest\n"
	.string "rooftop in FORTREE.\p"
	.string "Thanks to you.$"

FortreeCity_Text_GardenNoRoom:
	.string "Your BAG is full. Make\n"
	.string "some room first.$"

@ ===========================================================================
@ QUEST 2 - THE TREEHOUSE HIDEOUT (open)
@ FINN, hide-and-seek champion of FORTREE. He hides three
@ times - east bridge (39,10), west bridge (2,7), south
@ platform (33,16) - and each time he runs off he shouts a
@ clue to the next spot. Third find: he challenges the player
@ to a battle for his treasure. Reward: 1 UNCOMMON TOKEN +
@ 1 COMMON TOKEN. No Eclipse thread: a kid and three hiding
@ spots, on purpose.
@ ===========================================================================

FortreeCity_EventScript_HideoutKid::
	lock
	faceplayer
	goto_if_eq VAR_FORTREE_HIDEOUT_QUEST, 3, FortreeCity_EventScript_HideoutFound3
	goto_if_eq VAR_FORTREE_HIDEOUT_QUEST, 2, FortreeCity_EventScript_HideoutFound2
	goto_if_eq VAR_FORTREE_HIDEOUT_QUEST, 1, FortreeCity_EventScript_HideoutFound1
	goto_if_eq VAR_FORTREE_HIDEOUT_QUEST, 4, FortreeCity_EventScript_HideoutDone
	msgbox FortreeCity_Text_HideoutOffer, MSGBOX_DEFAULT
	closemessage
	msgbox FortreeCity_Text_HideoutOfferAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FortreeCity_EventScript_HideoutDecline
	setvar VAR_FORTREE_HIDEOUT_QUEST, 1
	msgbox FortreeCity_Text_HideoutAccepted, MSGBOX_DEFAULT
	closemessage
	playse SE_EXIT
	removeobject LOCALID_FORTREE_HIDEOUT_KID
	setobjectxyperm LOCALID_FORTREE_HIDEOUT_KID, 39, 10
	addobject LOCALID_FORTREE_HIDEOUT_KID
	release
	end

FortreeCity_EventScript_HideoutDecline::
	msgbox FortreeCity_Text_HideoutDecline, MSGBOX_DEFAULT
	release
	end

FortreeCity_EventScript_HideoutNoRoom::
	msgbox FortreeCity_Text_HideoutNoRoom, MSGBOX_DEFAULT
	release
	end

FortreeCity_EventScript_HideoutFound1::
	playse SE_PIN
	applymovement LOCALID_FORTREE_HIDEOUT_KID, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_FORTREE_HIDEOUT_KID, Common_Movement_Delay48
	waitmovement 0
	msgbox FortreeCity_Text_HideoutFound1, MSGBOX_DEFAULT
	closemessage
	playse SE_EXIT
	removeobject LOCALID_FORTREE_HIDEOUT_KID
	setobjectxyperm LOCALID_FORTREE_HIDEOUT_KID, 2, 7
	addobject LOCALID_FORTREE_HIDEOUT_KID
	setvar VAR_FORTREE_HIDEOUT_QUEST, 2
	release
	end

FortreeCity_EventScript_HideoutFound2::
	playse SE_PIN
	applymovement LOCALID_FORTREE_HIDEOUT_KID, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_FORTREE_HIDEOUT_KID, Common_Movement_Delay48
	waitmovement 0
	msgbox FortreeCity_Text_HideoutFound2, MSGBOX_DEFAULT
	closemessage
	playse SE_EXIT
	removeobject LOCALID_FORTREE_HIDEOUT_KID
	setobjectxyperm LOCALID_FORTREE_HIDEOUT_KID, 33, 16
	addobject LOCALID_FORTREE_HIDEOUT_KID
	setvar VAR_FORTREE_HIDEOUT_QUEST, 3
	release
	end

@ Third find: the battle for his treasure. Bag space is checked
@ BEFORE the battle so a full bag never strands the reward; a
@ loss whites out and the quest stays at 3, so the challenge
@ replays.
FortreeCity_EventScript_HideoutFound3::
	playse SE_PIN
	applymovement LOCALID_FORTREE_HIDEOUT_KID, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_FORTREE_HIDEOUT_KID, Common_Movement_Delay48
	waitmovement 0
	msgbox FortreeCity_Text_HideoutFound3, MSGBOX_DEFAULT
	closemessage
	checkitemspace ITEM_UNCOMMON_TOKEN
	goto_if_eq VAR_RESULT, FALSE, FortreeCity_EventScript_HideoutNoRoom
	checkitemspace ITEM_COMMON_TOKEN
	goto_if_eq VAR_RESULT, FALSE, FortreeCity_EventScript_HideoutNoRoom
	setvar VAR_LAST_TALKED, LOCALID_FORTREE_HIDEOUT_KID
	trainerbattle_object LOCALID_FORTREE_HIDEOUT_KID, TRAINER_FORTREE_HIDEOUT_FINN, FortreeCity_Text_HideoutBattleIntro, FortreeCity_Text_HideoutBattleDefeat
	msgbox FortreeCity_Text_HideoutTreasure, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_UNCOMMON_TOKEN
	giveitem ITEM_COMMON_TOKEN
	playse SE_EXIT
	removeobject LOCALID_FORTREE_HIDEOUT_KID
	setobjectxyperm LOCALID_FORTREE_HIDEOUT_KID, 12, 18
	addobject LOCALID_FORTREE_HIDEOUT_KID
	setvar VAR_FORTREE_HIDEOUT_QUEST, 4
	release
	end

FortreeCity_EventScript_HideoutDone::
	msgbox FortreeCity_Text_HideoutDone, MSGBOX_DEFAULT
	release
	end

FortreeCity_Text_HideoutOffer:
	.string "I'm FINN, hide-and-seek\n"
	.string "champion of FORTREE!\p"
	.string "Find me three times and\n"
	.string "I'll give you my treasure.\p"
	.string "I hide where ROUTE 120\n"
	.string "comes in. Ready?$"

FortreeCity_Text_HideoutOfferAsk:
	.string "Three finds, and my\n"
	.string "treasure is yours. Play?$"

FortreeCity_Text_HideoutDecline:
	.string "Aw. Nobody ever wants\n"
	.string "to play...$"

FortreeCity_Text_HideoutAccepted:
	.string "Yes! Count to ten, then\n"
	.string "come and find me!$"

FortreeCity_Text_HideoutFound1:
	.string "You found me! I'm the\n"
	.string "best hider ever!\p"
	.string "Next I'm going west, where\n"
	.string "ROUTE 119 comes in!$"

FortreeCity_Text_HideoutFound2:
	.string "Found me again! You're\n"
	.string "good at this.\p"
	.string "Last spot! Way down south,\n"
	.string "past the GYM!$"

FortreeCity_Text_HideoutFound3:
	.string "Three times! OK, you win\n"
	.string "at hiding.\p"
	.string "But can you beat me in a\n"
	.string "battle? Let's see!$"

FortreeCity_Text_HideoutBattleIntro:
	.string "My POKéMON are fast as\n"
	.string "the wind! Here we go!$"

FortreeCity_Text_HideoutBattleDefeat:
	.string "Wow... You're strong\n"
	.string "too...$"

FortreeCity_Text_HideoutTreasure:
	.string "OK, a deal's a deal.\n"
	.string "Here's my treasure!\p"
	.string "I was saving it for a\n"
	.string "rainy day, but you earned it.$"

FortreeCity_Text_HideoutDone:
	.string "You're the only one who\n"
	.string "ever found me three times!$"

FortreeCity_Text_HideoutNoRoom:
	.string "Your BAG is full. Come back\n"
	.string "when you can carry my treasure.$"

@ ===========================================================================
@ QUEST 3 - THE TREEHOUSE LEDGER (locked, after WINONA)
@ The treehouse keeper lost a rope from the stores. Ask MARO,
@ LENA and PIP the same question - where were you last night?
@ - and compare the answers. MARO was asleep by dusk, alone.
@ LENA heard someone on the south ladder after dark. PIP
@ claims he was playing cards with MARO all evening. One of
@ them is lying: the keeper knows MARO never plays cards.
@ Confront PIP and he cracks: a man paid him in tokens to
@ muddy the rope question, and asked about the nests. The rope
@ is stashed under the south ladder. Reward: 2 UNCOMMON TOKENS.
@ Eclipse (SUBTLE): the liar was paid to keep quiet about
@ someone taking eggs from the nests. He never saw who paid.
@ ===========================================================================

FortreeCity_EventScript_LedgerKeeper::
	lock
	faceplayer
	goto_if_eq VAR_FORTREE_LEDGER_QUEST, 4, FortreeCity_EventScript_LedgerHandIn
	goto_if_eq VAR_FORTREE_LEDGER_QUEST, 3, FortreeCity_EventScript_LedgerRopeSearch
	goto_if_eq VAR_FORTREE_LEDGER_QUEST, 2, FortreeCity_EventScript_LedgerAllAskedKeeper
	goto_if_eq VAR_FORTREE_LEDGER_QUEST, 1, FortreeCity_EventScript_LedgerReminder
	goto_if_eq VAR_FORTREE_LEDGER_QUEST, 5, FortreeCity_EventScript_LedgerDone
	goto_if_unset FLAG_BADGE06_GET, FortreeCity_EventScript_LedgerNotYet
	msgbox FortreeCity_Text_LedgerOffer, MSGBOX_DEFAULT
	closemessage
	msgbox FortreeCity_Text_LedgerOfferAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FortreeCity_EventScript_LedgerDecline
	setvar VAR_FORTREE_LEDGER_QUEST, 1
	msgbox FortreeCity_Text_LedgerAccepted, MSGBOX_DEFAULT
	release
	end

FortreeCity_EventScript_LedgerNotYet::
	msgbox FortreeCity_Text_LedgerNotYet, MSGBOX_DEFAULT
	release
	end

FortreeCity_EventScript_LedgerDecline::
	msgbox FortreeCity_Text_LedgerDecline, MSGBOX_DEFAULT
	release
	end

FortreeCity_EventScript_LedgerNoRoom::
	msgbox FortreeCity_Text_LedgerNoRoom, MSGBOX_DEFAULT
	release
	end

FortreeCity_EventScript_LedgerReminder::
	msgbox FortreeCity_Text_LedgerReminder, MSGBOX_DEFAULT
	release
	end

FortreeCity_EventScript_LedgerAllAskedKeeper::
	msgbox FortreeCity_Text_LedgerAllAskedKeeper, MSGBOX_DEFAULT
	release
	end

FortreeCity_EventScript_LedgerRopeSearch::
	msgbox FortreeCity_Text_LedgerRopeSearch, MSGBOX_DEFAULT
	release
	end

FortreeCity_EventScript_LedgerHandIn::
	@ Bag checks before the closing dialogue (reward-order rule).
	checkitemspace ITEM_UNCOMMON_TOKEN, 2
	goto_if_eq VAR_RESULT, FALSE, FortreeCity_EventScript_LedgerNoRoom
	msgbox FortreeCity_Text_LedgerHandIn, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_UNCOMMON_TOKEN, 2
	setvar VAR_FORTREE_LEDGER_QUEST, 5
	release
	end

FortreeCity_EventScript_LedgerDone::
	msgbox FortreeCity_Text_LedgerDone, MSGBOX_DEFAULT
	release
	end

@ MARO - witness 1. Each witness is tracked by its own flag
@ (Oldale vanished-egg pattern), so talking to the same
@ witness twice never advances the quest. When the third flag
@ is set the quest moves to stage 2 and the witness says so.
FortreeCity_EventScript_LedgerMaro::
	lock
	faceplayer
	goto_if_eq VAR_FORTREE_LEDGER_QUEST, 1, FortreeCity_EventScript_MaroWitness
	goto_if_eq VAR_FORTREE_LEDGER_QUEST, 2, FortreeCity_EventScript_MaroAfterAsked
	msgbox FortreeCity_Text_MaroNormal, MSGBOX_DEFAULT
	release
	end

FortreeCity_EventScript_MaroWitness::
	goto_if_set FLAG_FORTREE_LEDGER_ASKED_MARO, FortreeCity_EventScript_MaroAlready
	msgbox FortreeCity_Text_MaroWitness, MSGBOX_DEFAULT
	setflag FLAG_FORTREE_LEDGER_ASKED_MARO
	goto_if_set FLAG_FORTREE_LEDGER_ASKED_LENA, FortreeCity_EventScript_MaroCheckPip
	release
	end

FortreeCity_EventScript_MaroCheckPip::
	goto_if_set FLAG_FORTREE_LEDGER_ASKED_PIP, FortreeCity_EventScript_MaroAllAsked
	release
	end

FortreeCity_EventScript_MaroAllAsked::
	setvar VAR_FORTREE_LEDGER_QUEST, 2
	msgbox FortreeCity_Text_LedgerAllAsked, MSGBOX_DEFAULT
	release
	end

FortreeCity_EventScript_MaroAlready::
	msgbox FortreeCity_Text_MaroAlready, MSGBOX_DEFAULT
	release
	end

FortreeCity_EventScript_MaroAfterAsked::
	msgbox FortreeCity_Text_MaroAfterAsked, MSGBOX_DEFAULT
	release
	end

@ LENA - witness 2.
FortreeCity_EventScript_LedgerLena::
	lock
	faceplayer
	goto_if_eq VAR_FORTREE_LEDGER_QUEST, 1, FortreeCity_EventScript_LenaWitness
	goto_if_eq VAR_FORTREE_LEDGER_QUEST, 2, FortreeCity_EventScript_LenaAfterAsked
	msgbox FortreeCity_Text_LenaNormal, MSGBOX_DEFAULT
	release
	end

FortreeCity_EventScript_LenaWitness::
	goto_if_set FLAG_FORTREE_LEDGER_ASKED_LENA, FortreeCity_EventScript_LenaAlready
	msgbox FortreeCity_Text_LenaWitness, MSGBOX_DEFAULT
	setflag FLAG_FORTREE_LEDGER_ASKED_LENA
	goto_if_set FLAG_FORTREE_LEDGER_ASKED_MARO, FortreeCity_EventScript_LenaCheckPip
	release
	end

FortreeCity_EventScript_LenaCheckPip::
	goto_if_set FLAG_FORTREE_LEDGER_ASKED_PIP, FortreeCity_EventScript_LenaAllAsked
	release
	end

FortreeCity_EventScript_LenaAllAsked::
	setvar VAR_FORTREE_LEDGER_QUEST, 2
	msgbox FortreeCity_Text_LedgerAllAsked, MSGBOX_DEFAULT
	release
	end

FortreeCity_EventScript_LenaAlready::
	msgbox FortreeCity_Text_LenaAlready, MSGBOX_DEFAULT
	release
	end

FortreeCity_EventScript_LenaAfterAsked::
	msgbox FortreeCity_Text_LenaAfterAsked, MSGBOX_DEFAULT
	release
	end

@ PIP - witness 3, and the liar. At stage 2 the player
@ confronts him: he cracks, names the tokens and the nests,
@ and the rope ball appears under the south ladder.
FortreeCity_EventScript_LedgerPip::
	lock
	faceplayer
	goto_if_eq VAR_FORTREE_LEDGER_QUEST, 2, FortreeCity_EventScript_PipConfront
	goto_if_eq VAR_FORTREE_LEDGER_QUEST, 1, FortreeCity_EventScript_PipWitness
	goto_if_eq VAR_FORTREE_LEDGER_QUEST, 3, FortreeCity_EventScript_PipAfterConfront
	msgbox FortreeCity_Text_PipNormal, MSGBOX_DEFAULT
	release
	end

FortreeCity_EventScript_PipWitness::
	goto_if_set FLAG_FORTREE_LEDGER_ASKED_PIP, FortreeCity_EventScript_PipAlready
	msgbox FortreeCity_Text_PipWitness, MSGBOX_DEFAULT
	setflag FLAG_FORTREE_LEDGER_ASKED_PIP
	goto_if_set FLAG_FORTREE_LEDGER_ASKED_MARO, FortreeCity_EventScript_PipCheckLena
	release
	end

FortreeCity_EventScript_PipCheckLena::
	goto_if_set FLAG_FORTREE_LEDGER_ASKED_LENA, FortreeCity_EventScript_PipAllAsked
	release
	end

FortreeCity_EventScript_PipAllAsked::
	setvar VAR_FORTREE_LEDGER_QUEST, 2
	msgbox FortreeCity_Text_LedgerAllAsked, MSGBOX_DEFAULT
	release
	end

FortreeCity_EventScript_PipAlready::
	msgbox FortreeCity_Text_PipAlready, MSGBOX_DEFAULT
	release
	end

FortreeCity_EventScript_PipAfterConfront::
	msgbox FortreeCity_Text_PipAfterConfront, MSGBOX_DEFAULT
	release
	end

FortreeCity_EventScript_PipConfront::
	playse SE_PIN
	applymovement LOCALID_FORTREE_LEDGER_PIP, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_FORTREE_LEDGER_PIP, Common_Movement_Delay48
	waitmovement 0
	msgbox FortreeCity_Text_PipConfront, MSGBOX_DEFAULT
	closemessage
	clearflag FLAG_HIDE_FORTREE_ROPE
	addobject LOCALID_FORTREE_ROPE
	msgbox FortreeCity_Text_PipConfrontHint, MSGBOX_DEFAULT
	setvar VAR_FORTREE_LEDGER_QUEST, 3
	release
	end

@ The stashed rope (Route 101 notes-pickup pattern: lock,
@ msgbox, setvar, removeobject, setflag, release).
FortreeCity_EventScript_RopePickup::
	lock
	msgbox FortreeCity_Text_RopeFound, MSGBOX_DEFAULT
	setvar VAR_FORTREE_LEDGER_QUEST, 4
	removeobject LOCALID_FORTREE_ROPE
	setflag FLAG_HIDE_FORTREE_ROPE
	release
	end

FortreeCity_Text_LedgerOffer:
	.string "A rope's gone missing from\n"
	.string "the treehouse stores.\p"
	.string "Ask MARO, LENA, and PIP\n"
	.string "where they were last night.\p"
	.string "One of them is lying.\n"
	.string "Find out who.$"

FortreeCity_Text_LedgerOfferAsk:
	.string "Will you ask them for\n"
	.string "me?$"

FortreeCity_Text_LedgerDecline:
	.string "Then the rope stays lost,\n"
	.string "I suppose.$"

FortreeCity_Text_LedgerNotYet:
	.string "Sorry, I'm tied up now.\n"
	.string "Come back after the GYM.$"

FortreeCity_Text_LedgerAccepted:
	.string "Good. Ask them all the\n"
	.string "same question.\p"
	.string "Then come back and tell\n"
	.string "me who's lying.$"

FortreeCity_Text_LedgerReminder:
	.string "MARO, LENA, and PIP.\n"
	.string "Same question, all three.$"

FortreeCity_Text_LedgerAllAsked:
	.string "That's all three of us.\p"
	.string "Tell the keeper what\n"
	.string "you heard.$"

FortreeCity_Text_LedgerAllAskedKeeper:
	.string "Well? Who's lying?\p"
	.string "MARO doesn't play cards.\n"
	.string "Never has.\p"
	.string "Go and tell the liar\n"
	.string "you know.$"

FortreeCity_Text_LedgerRopeSearch:
	.string "PIP cracked, did he? Good.\p"
	.string "The rope's stashed by the\n"
	.string "south ladder, I'll bet.\p"
	.string "Check under it. Bring the\n"
	.string "rope back to me.$"

FortreeCity_Text_LedgerHandIn:
	.string "That's my rope! You found\n"
	.string "it under the ladder?\p"
	.string "Then PIP's man used it to\n"
	.string "reach the nests...\p"
	.string "Here. You've earned this.$"

FortreeCity_Text_LedgerDone:
	.string "The stores are locked up\n"
	.string "tight now.\p"
	.string "No more ropes going\n"
	.string "walkabout.$"

FortreeCity_Text_LedgerNoRoom:
	.string "Your BAG is full. Come back\n"
	.string "when you can carry these.$"

FortreeCity_Text_MaroNormal:
	.string "Thirty years in this treehouse,\n"
	.string "and I've never locked my door.\p"
	.string "Up here, we trust each other.$"

FortreeCity_Text_MaroWitness:
	.string "Last night? Asleep by\n"
	.string "dusk.\p"
	.string "Same as every night for\n"
	.string "thirty years.$"

FortreeCity_Text_MaroAlready:
	.string "Asleep by dusk, I said.\n"
	.string "Ask the others.$"

FortreeCity_Text_MaroAfterAsked:
	.string "PIP says he was with me?\n"
	.string "I was asleep by dusk.$"

FortreeCity_Text_LenaNormal:
	.string "The south ladder creaks\n"
	.string "something awful.\p"
	.string "I hear everyone who\n"
	.string "climbs it.$"

FortreeCity_Text_LenaWitness:
	.string "After dark, I heard rope\n"
	.string "creak on the south ladder.\p"
	.string "Someone climbed down with\n"
	.string "something heavy.\p"
	.string "I never saw who.$"

FortreeCity_Text_LenaAlready:
	.string "I only heard the ladder.\n"
	.string "I never saw who it was.$"

FortreeCity_Text_LenaAfterAsked:
	.string "PIP was with MARO? Then\n"
	.string "who was on my ladder?$"

FortreeCity_Text_PipNormal:
	.string "The stores are the keeper's\n"
	.string "job, not mine.\p"
	.string "I just live here.$"

FortreeCity_Text_PipWitness:
	.string "Last night? I was with\n"
	.string "MARO all evening.\p"
	.string "Cards, in his treehouse.\n"
	.string "Ask him.$"

FortreeCity_Text_PipAlready:
	.string "I told you. Cards, with\n"
	.string "MARO. All evening.$"

FortreeCity_Text_PipAfterConfront:
	.string "I told you everything.\p"
	.string "The rope's by the south\n"
	.string "ladder, probably.$"

FortreeCity_Text_PipConfront:
	.string "What? I told you, I was\n"
	.string "with MARO!\p"
	.string "...Fine. A man paid me\n"
	.string "tokens to say that.\p"
	.string "He wanted the rope question\n"
	.string "muddied.\p"
	.string "He asked about the nests.\n"
	.string "I never saw his face.$"

FortreeCity_Text_PipConfrontHint:
	.string "The rope? He stashed it\n"
	.string "by the south ladder.\p"
	.string "Go and look.$"

FortreeCity_Text_RopeFound:
	.string "Something's under the ladder...\p"
	.string "The missing rope, coiled\n"
	.string "up tight!$"

@ ===========================================================================
@ QUEST 4 - THE NEST THIEF (locked, after WINONA)
@ A birdwatcher: eggs are going missing from the nests in the
@ trees. Beat 1: the fake egg is planted in the east nest.
@ Beat 2: wait on the path - the trap springs (coord triggers
@ at (34,17) and (35,17), gated on state 1). The thief drops
@ from the tree, grabs for the egg, and the player catches
@ him. Beat 3: he battles rather than answer - a grunt in
@ plain clothes (Hiker "???", Mightyena + Golbat). He loses,
@ drops a COMMON TOKEN, and runs before you can question him.
@ The birdwatcher notes he knew just which nest to hit. And
@ once, a kid from LITTLEROOT was up here counting eggs...
@ (gender-branched May / Brendan trace - the rival's first
@ Fortree footprint, never just a name.)
@ Reward: the dropped token in the scene + 1 UNCOMMON TOKEN
@ + 1 COMMON TOKEN at the hand-in.
@ If the player loses the battle they white out as normal:
@ the thief and the egg are still there, the quest stays at
@ 1, and the trap (or talking to the thief) replays the scene.
@ ===========================================================================

FortreeCity_EventScript_Birdwatcher::
	lock
	faceplayer
	goto_if_eq VAR_FORTREE_THIEF_QUEST, 2, FortreeCity_EventScript_ThiefHandIn
	goto_if_eq VAR_FORTREE_THIEF_QUEST, 1, FortreeCity_EventScript_ThiefReminder
	goto_if_eq VAR_FORTREE_THIEF_QUEST, 3, FortreeCity_EventScript_ThiefDone
	goto_if_unset FLAG_BADGE06_GET, FortreeCity_EventScript_ThiefNotYet
	msgbox FortreeCity_Text_ThiefOffer, MSGBOX_DEFAULT
	closemessage
	msgbox FortreeCity_Text_ThiefOfferAsk, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, FortreeCity_EventScript_ThiefDecline
	goto FortreeCity_EventScript_ThiefAccept
	end

FortreeCity_EventScript_ThiefNotYet::
	msgbox FortreeCity_Text_ThiefNotYet, MSGBOX_DEFAULT
	release
	end

FortreeCity_EventScript_ThiefDecline::
	msgbox FortreeCity_Text_ThiefDecline, MSGBOX_DEFAULT
	release
	end

FortreeCity_EventScript_ThiefNoRoom::
	msgbox FortreeCity_Text_ThiefNoRoom, MSGBOX_DEFAULT
	release
	end

FortreeCity_EventScript_ThiefAccept::
	setvar VAR_FORTREE_THIEF_QUEST, 1
	msgbox FortreeCity_Text_ThiefAccepted, MSGBOX_DEFAULT
	closemessage
	clearflag FLAG_HIDE_FORTREE_FAKE_EGG
	addobject LOCALID_FORTREE_FAKE_EGG
	msgbox FortreeCity_Text_ThiefEggPlanted, MSGBOX_DEFAULT
	release
	end

FortreeCity_EventScript_ThiefReminder::
	msgbox FortreeCity_Text_ThiefReminder, MSGBOX_DEFAULT
	release
	end

FortreeCity_EventScript_ThiefHandIn::
	@ Bag checks before the closing dialogue (reward-order rule).
	checkitemspace ITEM_UNCOMMON_TOKEN
	goto_if_eq VAR_RESULT, FALSE, FortreeCity_EventScript_ThiefNoRoom
	checkitemspace ITEM_COMMON_TOKEN
	goto_if_eq VAR_RESULT, FALSE, FortreeCity_EventScript_ThiefNoRoom
	msgbox FortreeCity_Text_ThiefHandIn, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_UNCOMMON_TOKEN
	giveitem ITEM_COMMON_TOKEN
	setvar VAR_FORTREE_THIEF_QUEST, 3
	@ The rival's trace in Fortree: a kid from LITTLEROOT was
	@ up here counting eggs a while back. Gender-branched, same
	@ pattern as the lab notebook (checkplayergender; MALE = 0
	@ means the rival is MAY, FEMALE = 1 means BRENDAN).
	checkplayergender
	call_if_eq VAR_RESULT, MALE, FortreeCity_EventScript_ThiefMayGossip
	call_if_eq VAR_RESULT, FEMALE, FortreeCity_EventScript_ThiefBrendanGossip
	release
	end

FortreeCity_EventScript_ThiefMayGossip::
	msgbox FortreeCity_Text_ThiefMayGossip, MSGBOX_DEFAULT
	return

FortreeCity_EventScript_ThiefBrendanGossip::
	msgbox FortreeCity_Text_ThiefBrendanGossip, MSGBOX_DEFAULT
	return

FortreeCity_EventScript_ThiefDone::
	msgbox FortreeCity_Text_ThiefDone, MSGBOX_DEFAULT
	release
	end

@ The fake egg in the east nest. Talking to it before the trap
@ springs points the player at the trigger tiles (34,17) /
@ (35,17), just west of the nest.
FortreeCity_EventScript_FakeEgg::
	lock
	msgbox FortreeCity_Text_FakeEgg, MSGBOX_DEFAULT
	release
	end

@ The trap. Fires when the player steps on (34,17) or (35,17)
@ with the quest active. The thief drops from the tree above
@ the nest; the player spots him; he battles rather than
@ answer. Bag space for the dropped token is checked first,
@ so a full bag keeps the trap set (state stays 1) instead of
@ losing the token.
FortreeCity_EventScript_ThiefTrap::
	lockall
	checkitemspace ITEM_COMMON_TOKEN
	goto_if_eq VAR_RESULT, FALSE, FortreeCity_EventScript_ThiefTrapNoRoom
	clearflag FLAG_HIDE_FORTREE_NEST_THIEF
	addobject LOCALID_FORTREE_NEST_THIEF
	delay 20
	playse SE_PIN
	applymovement LOCALID_FORTREE_NEST_THIEF, Common_Movement_ExclamationMark
	waitmovement 0
	applymovement LOCALID_FORTREE_NEST_THIEF, Common_Movement_Delay48
	waitmovement 0
	msgbox FortreeCity_Text_ThiefTrapSpotted, MSGBOX_DEFAULT
	closemessage
	goto FortreeCity_EventScript_ThiefConfront
	end

FortreeCity_EventScript_ThiefTrapNoRoom::
	msgbox FortreeCity_Text_ThiefTrapNoRoom, MSGBOX_DEFAULT
	releaseall
	end

@ Talking to the thief after a lost battle replays the
@ confrontation (same label the trap jumps to).
FortreeCity_EventScript_NestThief::
	lock
	faceplayer
	msgbox FortreeCity_Text_ThiefAgain, MSGBOX_DEFAULT
	closemessage
	goto FortreeCity_EventScript_ThiefConfront
	end

FortreeCity_EventScript_ThiefConfront::
	msgbox FortreeCity_Text_ThiefTrapThief, MSGBOX_DEFAULT
	closemessage
	delay 20
	setvar VAR_LAST_TALKED, LOCALID_FORTREE_NEST_THIEF
	trainerbattle_object LOCALID_FORTREE_NEST_THIEF, TRAINER_FORTREE_NEST_THIEF, FortreeCity_Text_ThiefBattleIntro, FortreeCity_Text_ThiefBattleDefeat
	msgbox FortreeCity_Text_ThiefDroppedToken, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_COMMON_TOKEN
	playse SE_FLEE
	applymovement LOCALID_FORTREE_NEST_THIEF, FortreeCity_Movement_ThiefFlee
	waitmovement 0
	removeobject LOCALID_FORTREE_NEST_THIEF
	setflag FLAG_HIDE_FORTREE_NEST_THIEF
	removeobject LOCALID_FORTREE_FAKE_EGG
	setflag FLAG_HIDE_FORTREE_FAKE_EGG
	msgbox FortreeCity_Text_ThiefGone, MSGBOX_DEFAULT
	closemessage
	setvar VAR_FORTREE_THIEF_QUEST, 2
	releaseall
	end

FortreeCity_Movement_ThiefFlee:
	walk_fast_down
	walk_fast_left
	walk_fast_left
	walk_fast_left
	walk_fast_left
	step_end

FortreeCity_Text_ThiefOffer:
	.string "Eggs are going missing\n"
	.string "from the nests in the trees.\p"
	.string "Help me plant a fake egg\n"
	.string "and catch whoever comes for it.$"

FortreeCity_Text_ThiefOfferAsk:
	.string "I'll plant the fake egg\n"
	.string "in the east nest.\p"
	.string "Will you wait with me?$"

FortreeCity_Text_ThiefDecline:
	.string "Then the nests stay empty,\n"
	.string "I suppose.$"

FortreeCity_Text_ThiefNotYet:
	.string "Sorry, I'm tied up now.\n"
	.string "Come back after the GYM.$"

FortreeCity_Text_ThiefAccepted:
	.string "Good. I'll put the fake\n"
	.string "egg in the east nest.\p"
	.string "Wait on the path, just\n"
	.string "west of it. He'll come.$"

FortreeCity_Text_ThiefEggPlanted:
	.string "It's set. Wait on the path,\n"
	.string "just west of the nest.$"

FortreeCity_Text_ThiefReminder:
	.string "The fake egg is in the\n"
	.string "east nest.\p"
	.string "Wait on the path, just\n"
	.string "west of it.$"

FortreeCity_Text_FakeEgg:
	.string "The fake egg sits in the\n"
	.string "nest.\p"
	.string "Best to wait on the path,\n"
	.string "just west of here.$"

FortreeCity_Text_ThiefTrapSpotted:
	.string "There! In the tree above\n"
	.string "the nest!$"

FortreeCity_Text_ThiefTrapThief:
	.string "...! You weren't supposed\n"
	.string "to be here.$"

FortreeCity_Text_ThiefAgain:
	.string "You again? Get out of\n"
	.string "my way!$"

FortreeCity_Text_ThiefBattleIntro:
	.string "Fine. You want the egg?\n"
	.string "Come and take it!$"

FortreeCity_Text_ThiefBattleDefeat:
	.string "Tch. Not worth it...$"

FortreeCity_Text_ThiefDroppedToken:
	.string "He dropped something as he\n"
	.string "ran... a COMMON TOKEN!$"

FortreeCity_Text_ThiefGone:
	.string "He's gone. Into the trees\n"
	.string "before I could follow.$"

FortreeCity_Text_ThiefHandIn:
	.string "You caught him in the act!\n"
	.string "Did he say anything?\p"
	.string "...Nothing. Then he knew\n"
	.string "just which nest to hit.\p"
	.string "Here. You've earned this.$"

FortreeCity_Text_ThiefMayGossip:
	.string "Funny thing. A girl from\n"
	.string "LITTLEROOT was up here.\p"
	.string "Counting eggs, a while back.\n"
	.string "Said it was for research.$"

FortreeCity_Text_ThiefBrendanGossip:
	.string "Funny thing. A boy from\n"
	.string "LITTLEROOT was up here.\p"
	.string "Counting eggs, a while back.\n"
	.string "Said it was for research.$"

FortreeCity_Text_ThiefDone:
	.string "No eggs have gone missing\n"
	.string "since.\p"
	.string "But I still check the\n"
	.string "nests every night.$"

FortreeCity_Text_ThiefNoRoom:
	.string "Your BAG is full. Come back\n"
	.string "when you can carry these.$"

FortreeCity_Text_ThiefTrapNoRoom:
	.string "Your BAG is full. Make\n"
	.string "some room first.$"

