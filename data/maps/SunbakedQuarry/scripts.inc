@ Sunbaked Quarry — Fire grind area (Badge 1, first wild Sun Shard source).
@ Donor layout: Terra Cave Entrance (20x20, General + Cave tilesets).
@ Boss: Tyranitar Lv 22, roaming as its own sprite, daily rematch.
@ Daily rematch: beating the boss sets FLAG_HIDE_SUNBAKED_QUARRY_TYRANITAR
@ and stores today in VAR_QUARRY_BOSS_DAY; OnLoad clears the flag when
@ the stored day is not today, so the boss is back the next RTC day.
@ Note: the global wild drop roll may ALSO fire on the boss battle
@ (egg/shard/nothing message). That is expected, do not suppress it.

SunbakedQuarry_MapScripts::
	map_script MAP_SCRIPT_ON_LOAD, SunbakedQuarry_OnLoad
	.byte 0

SunbakedQuarry_OnLoad:
	specialvar VAR_RESULT, GetLocalDayCount
	goto_if_eq VAR_RESULT, VAR_QUARRY_BOSS_DAY, SunbakedQuarry_OnLoad_End
	clearflag FLAG_HIDE_SUNBAKED_QUARRY_TYRANITAR
SunbakedQuarry_OnLoad_End:
	end

@ Boss pattern copied from the Route 120 Kecleon (setwildbattle /
@ dowildbattle / GetBattleOutcome / B_OUTCOME_WON). Lose or run:
@ no rewards, boss stays, retry anytime.
SunbakedQuarry_EventScript_BossTyranitar::
	lock
	faceplayer
	msgbox SunbakedQuarry_Text_BossRoar, MSGBOX_DEFAULT
	closemessage
	waitse
	playmoncry SPECIES_TYRANITAR, CRY_MODE_ENCOUNTER
	delay 40
	waitmoncry
	setwildbattle SPECIES_TYRANITAR, 22
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, SunbakedQuarry_EventScript_BossReward
	release
	end

@ Win: guaranteed 1 Rare Token + 2 Sun Shards + 1 Hyper Potion,
@ then a 15% roll for a Larvitar egg (random 100 < 15, same pattern
@ as the Mart 1-in-20 Garchomp roll). Party-full check copied from
@ the Mart egg scripts (getpartysize / PARTY_SIZE).
SunbakedQuarry_EventScript_BossReward::
	checkitemspace ITEM_RARE_TOKEN
	goto_if_eq VAR_RESULT, FALSE, SunbakedQuarry_EventScript_BossNoRoom
	checkitemspace ITEM_SUN_SHARD, 2
	goto_if_eq VAR_RESULT, FALSE, SunbakedQuarry_EventScript_BossNoRoom
	checkitemspace ITEM_HYPER_POTION
	goto_if_eq VAR_RESULT, FALSE, SunbakedQuarry_EventScript_BossNoRoom
	msgbox SunbakedQuarry_Text_BossStash, MSGBOX_DEFAULT
	giveitem ITEM_RARE_TOKEN
	giveitem ITEM_SUN_SHARD, 2
	giveitem ITEM_HYPER_POTION
	setflag FLAG_HIDE_SUNBAKED_QUARRY_TYRANITAR
	setflag FLAG_QUARRY_BOSS_BEATEN
	specialvar VAR_RESULT, GetLocalDayCount
	copyvar VAR_QUARRY_BOSS_DAY, VAR_RESULT
	random 100
	goto_if_lt VAR_RESULT, 15, SunbakedQuarry_EventScript_BossEgg
	goto SunbakedQuarry_EventScript_BossLeave
	end

SunbakedQuarry_EventScript_BossNoRoom::
	msgbox SunbakedQuarry_Text_BossNoRoom, MSGBOX_DEFAULT
	release
	end

SunbakedQuarry_EventScript_BossEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, SunbakedQuarry_EventScript_BossEggNoRoom
	playfanfare MUS_OBTAIN_ITEM
	message SunbakedQuarry_Text_ReceivedLarvitarEgg
	waitfanfare
	giveegg SPECIES_LARVITAR
	goto SunbakedQuarry_EventScript_BossLeave
	end

SunbakedQuarry_EventScript_BossEggNoRoom::
	msgbox SunbakedQuarry_Text_BossEggNoRoom, MSGBOX_DEFAULT
	goto SunbakedQuarry_EventScript_BossLeave
	end

SunbakedQuarry_EventScript_BossLeave::
	fadescreenswapbuffers FADE_TO_BLACK
	removeobject LOCALID_SUNBAKED_QUARRY_TYRANITAR
	fadescreenswapbuffers FADE_FROM_BLACK
	release
	end

@ One quarry worker, hearsay only. No mechanics, no Eclipse talk.
SunbakedQuarry_EventScript_Worker::
	lock
	faceplayer
	msgbox SunbakedQuarry_Text_Worker, MSGBOX_DEFAULT
	release
	end

@ Quest-giver (a): an old potter glazing pots with SUN SHARD dust.
@ Repeatable fetch, no flag/var needed: each talk checks for 2 SUN
@ SHARDS, asks YESNO so the player can keep shards for crafting,
@ then trades 2 SUN SHARDS for 1 COMMON TOKEN. Pattern copied from
@ the Oldale delivery quests (checkitem / checkitemspace /
@ removeitem / giveitem). 2 shards is a fair ask: SUN SHARDS are
@ rare (this quarry is the first wild source) and the boss hands
@ out 2 a day, so one boss win funds one trade.
SunbakedQuarry_EventScript_Potter::
	lock
	faceplayer
	checkitem ITEM_SUN_SHARD, 2
	goto_if_eq VAR_RESULT, FALSE, SunbakedQuarry_EventScript_PotterWant
	msgbox SunbakedQuarry_Text_PotterTrade, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, SunbakedQuarry_EventScript_PotterDecline
	checkitemspace ITEM_COMMON_TOKEN
	goto_if_eq VAR_RESULT, FALSE, SunbakedQuarry_EventScript_PotterNoRoom
	removeitem ITEM_SUN_SHARD, 2
	giveitem ITEM_COMMON_TOKEN
	msgbox SunbakedQuarry_Text_PotterThanks, MSGBOX_DEFAULT
	release
	end

SunbakedQuarry_EventScript_PotterWant::
	msgbox SunbakedQuarry_Text_PotterWant, MSGBOX_DEFAULT
	release
	end

SunbakedQuarry_EventScript_PotterDecline::
	msgbox SunbakedQuarry_Text_PotterDecline, MSGBOX_DEFAULT
	release
	end

SunbakedQuarry_EventScript_PotterNoRoom::
	msgbox SunbakedQuarry_Text_PotterNoRoom, MSGBOX_DEFAULT
	release
	end

@ Flavour NPC (c): a boy hanging around the quarry. His line
@ changes after the boss is beaten for the first time
@ (FLAG_QUARRY_BOSS_BEATEN, set in the boss-win script and never
@ cleared). Before: an ordinary line about the warm rocks. After:
@ hearsay only, he noticed the big TYRANITAR is gone and the
@ quarry is quiet. No Eclipse talk, no mechanics.
SunbakedQuarry_EventScript_Boy::
	lock
	faceplayer
	goto_if_set FLAG_QUARRY_BOSS_BEATEN, SunbakedQuarry_EventScript_BoyAfter
	msgbox SunbakedQuarry_Text_BoyBefore, MSGBOX_DEFAULT
	release
	end

SunbakedQuarry_EventScript_BoyAfter::
	msgbox SunbakedQuarry_Text_BoyAfter, MSGBOX_DEFAULT
	release
	end

SunbakedQuarry_Text_BossRoar:
	.string "The TYRANITAR lets out a huge roar!$"

SunbakedQuarry_Text_BossStash:
	.string "The TYRANITAR drops its stash!$"

SunbakedQuarry_Text_ReceivedLarvitarEgg:
	.string "{PLAYER} received the LARVITAR EGG!$"

SunbakedQuarry_Text_BossEggNoRoom:
	.string "Your party is full!\pNo room for the egg.$"

SunbakedQuarry_Text_BossNoRoom:
	.string "Your BAG is full.\n"
	.string "Make room, then come back.$"

SunbakedQuarry_Text_Worker:
	.string "Some buyer pays us in tokens.\pNever once seen their face.$"

SunbakedQuarry_Text_PotterWant:
	.string "My pots need SUN SHARD dust.\n"
	.string "My kiln stays too cold alone.$"

SunbakedQuarry_Text_PotterTrade:
	.string "You have SUN SHARDS!\n"
	.string "Trade 2 for a COMMON TOKEN?$"

SunbakedQuarry_Text_PotterDecline:
	.string "Keep them warm for me.\n"
	.string "I will be here glazing.$"

SunbakedQuarry_Text_PotterThanks:
	.string "These will fire my pots gold!\p"
	.string "Come back with more shards.$"

SunbakedQuarry_Text_PotterNoRoom:
	.string "Your BAG is full.\n"
	.string "Make room, then come back.$"

SunbakedQuarry_Text_BoyBefore:
	.string "The rocks here soak up the sun.\n"
	.string "They stay warm all night long.$"

SunbakedQuarry_Text_BoyAfter:
	.string "The TYRANITAR is gone!\n"
	.string "The quarry is quiet now!$"

@ Aqua/Magma first-entry cutscene. Plays automatically when the player
@ walks north from either entrance warp (coord triggers on y17, gated
@ on VAR_QUARRY_GRUNT_STATE = 0), or when the player talks to either
@ grunt first. The grunts argue over the quarry's SUN SHARDS, the hot
@ vents and the buyer who pays in tokens, then turn on the player
@ for staring. Magma battles first, then Aqua.
@ FLAG_QUARRY_GRUNTS_DONE / VAR_QUARRY_GRUNT_STATE are only set at
@ the very end, after BOTH battles are won, so if the player loses
@ either battle and whites out, the triggers still fire and the
@ scene replays. The grunt objects carry the hide flags in map.json,
@ so they vanish on the next map load after the scene.
SunbakedQuarry_EventScript_GruntScene::
	lockall
	goto_if_set FLAG_QUARRY_GRUNTS_DONE, SunbakedQuarry_EventScript_GruntSceneEnd
	@ Magma turns to Aqua to argue; Aqua turns to answer him.
	applymovement LOCALID_SUNBAKED_QUARRY_GRUNT_MAGMA, Common_Movement_WalkInPlaceFasterRight
	applymovement LOCALID_SUNBAKED_QUARRY_GRUNT_AQUA, Common_Movement_WalkInPlaceFasterLeft
	waitmovement 0
	msgbox SunbakedQuarry_Text_GruntSceneMagmaClaim, MSGBOX_DEFAULT
	msgbox SunbakedQuarry_Text_GruntSceneAquaDoubt, MSGBOX_DEFAULT
	msgbox SunbakedQuarry_Text_GruntSceneMagmaBuyer, MSGBOX_DEFAULT
	msgbox SunbakedQuarry_Text_GruntSceneAquaHint, MSGBOX_DEFAULT
	msgbox SunbakedQuarry_Text_GruntSceneMagmaDig, MSGBOX_DEFAULT
	msgbox SunbakedQuarry_Text_GruntSceneAquaLaugh, MSGBOX_DEFAULT
	@ Both turn on the player, standing below them by the vents.
	applymovement LOCALID_SUNBAKED_QUARRY_GRUNT_MAGMA, Common_Movement_WalkInPlaceFasterDown
	applymovement LOCALID_SUNBAKED_QUARRY_GRUNT_AQUA, Common_Movement_WalkInPlaceFasterDown
	waitmovement 0
	msgbox SunbakedQuarry_Text_GruntSceneMagmaCaught, MSGBOX_DEFAULT
	msgbox SunbakedQuarry_Text_GruntSceneAquaJoins, MSGBOX_DEFAULT
	msgbox SunbakedQuarry_Text_GruntSceneMagmaChallenge, MSGBOX_DEFAULT
	trainerbattle_single TRAINER_GRUNT_QUARRY_MAGMA, SunbakedQuarry_Text_GruntMagmaIntro, SunbakedQuarry_Text_GruntMagmaDefeated
	msgbox SunbakedQuarry_Text_GruntSceneAquaStepsIn, MSGBOX_DEFAULT
	trainerbattle_single TRAINER_GRUNT_QUARRY_AQUA, SunbakedQuarry_Text_GruntAquaIntro, SunbakedQuarry_Text_GruntAquaDefeated
	setflag FLAG_QUARRY_GRUNTS_DONE
	setvar VAR_QUARRY_GRUNT_STATE, 1
	setflag FLAG_HIDE_QUARRY_GRUNT_MAGMA
	setflag FLAG_HIDE_QUARRY_GRUNT_AQUA
	msgbox SunbakedQuarry_Text_GruntSceneAfterBattle, MSGBOX_DEFAULT
	releaseall
	end

SunbakedQuarry_EventScript_GruntSceneEnd::
	releaseall
	end

SunbakedQuarry_Text_GruntSceneMagmaClaim:
	.string "These SUN SHARDS are ours.\n"
	.string "The quarry belongs to MAGMA!$"

SunbakedQuarry_Text_GruntSceneAquaDoubt:
	.string "The vents cook everything here.\n"
	.string "These stones are not worth it!$"

SunbakedQuarry_Text_GruntSceneMagmaBuyer:
	.string "The buyer pays in tokens!\n"
	.string "Real tokens, for every shard!$"

SunbakedQuarry_Text_GruntSceneAquaHint:
	.string "And the rare ones vanish first.\n"
	.string "Someone takes them before us!$"

SunbakedQuarry_Text_GruntSceneMagmaDig:
	.string "Then we dig faster!\n"
	.string "We take every shard here!$"

SunbakedQuarry_Text_GruntSceneAquaLaugh:
	.string "Hah! Dig faster in this heat?\n"
	.string "You will melt before noon!$"

SunbakedQuarry_Text_GruntSceneMagmaCaught:
	.string "What are YOU staring at?\n"
	.string "Think this is funny, kid?$"

SunbakedQuarry_Text_GruntSceneAquaJoins:
	.string "Yeah! Got something to say?\n"
	.string "Or just here to watch us melt?$"

SunbakedQuarry_Text_GruntSceneMagmaChallenge:
	.string "You want the shards too?\n"
	.string "Come and take them from MAGMA!$"

SunbakedQuarry_Text_GruntMagmaIntro:
	.string "TEAM MAGMA GRUNT: The shards\n"
	.string "are ours! Now face me!$"

SunbakedQuarry_Text_GruntMagmaDefeated:
	.string "TEAM MAGMA GRUNT: Ugh...\n"
	.string "The heat... got to me...$"

SunbakedQuarry_Text_GruntSceneAquaStepsIn:
	.string "TEAM AQUA GRUNT: My turn now.\n"
	.string "I will show you how it is done!$"

SunbakedQuarry_Text_GruntAquaIntro:
	.string "TEAM AQUA GRUNT: My POKéMON\n"
	.string "will soak you, kid!$"

SunbakedQuarry_Text_GruntAquaDefeated:
	.string "TEAM AQUA GRUNT: Argh!\n"
	.string "Beaten... in this heat...$"

SunbakedQuarry_Text_GruntSceneAfterBattle:
	.string "TEAM MAGMA GRUNT: Fine...\n"
	.string "We will go. But we will be back!\p"
	.string "TEAM AQUA GRUNT: Yeah...\n"
	.string "Those rare ones... still gone.$"
