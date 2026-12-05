@ The Scrapworks - fenced scrapyard and warehouse off Route 118, east of Mauville.
@ Opens after Wattson (the Route 118 gate guard checks FLAG_BADGE03_GET).
@ Follows the Mauville "machine for a buyer" thread: broken gacha shells
@ in the scrap, a manifest, a foreman who thinks he works for a rich
@ collector. First physical sight of the trail that leads to the camp.
@ Donor layout: Route101 (20x20, gTileset_General + gTileset_Petalburg).
@ Object coords are on the layout's open ground (3001) tiles, verified
@ from data/layouts/Route101/map.bin - Brodie to confirm in Porymap.
@ The warehouse door is warp (10,3) - a bare warp tile, dungeon-entrance
@ pattern (CanopyMire lobby warp). The yard exit is a coord trigger
@ (10,19) that script-warps to Route 118 (30,8), so no Route 118 warp
@ event is needed and the gate cannot be bypassed by stepping on a tile.
@ Wild encounters: Steel/Poison home (Magnemite, Beldum, Koffing,
@ Grimer, Houndour lines). Boss: wild METAGROSS Lv 34, dungeon pattern
@ (loot + 30% BELDUM egg). Yard trainers are hard classes, so their
@ token drops step up to Rare under the class-based token table.

Scrapworks_MapScripts::
	map_script MAP_SCRIPT_ON_FRAME_TABLE, Scrapworks_OnFrame
	map_script MAP_SCRIPT_ON_LOAD, Scrapworks_OnLoad
	.byte 0

@ Reset the quest-marker timer on map entry. VAR_TEMP_3 is the
@ frame-table gate (it must stay 0 for the OnFrame script to run)
@ and VAR_TEMP_4 is the frame counter. Both are scratch.
Scrapworks_OnLoad::
	setvar VAR_TEMP_3, 0
	setvar VAR_TEMP_4, 0
	end

Scrapworks_OnFrame:
	map_script_2 VAR_TEMP_3, 0, Scrapworks_EventScript_QuestMarker
	.2byte 0

@ Quest marker - a "?" bubble over the foreman when a hand-in is
@ ready, a "!" when a quest is offered. One-shot per entry: it sets
@ VAR_TEMP_3 to 1 on its first run so the entry stops matching (an
@ OnFrame entry that matches every frame eats all player input).
@ "?" when the coat is active and the player holds a METAL COAT,
@ or when the manifest quest is at 3 (crate found, report ready).
@ "!" when the coat is offered (0), or the manifest is offered
@ (coat done, manifest 0). Nothing while a quest is mid-flight.
Scrapworks_EventScript_QuestMarker::
	setvar VAR_TEMP_3, 1
	@ Blue-screen fix: the foreman sits outside the engine's
	@ object-spawn view on entry, so force-spawn him before
	@ any bubble. addobject is a no-op if he is already there.
	addobject LOCALID_SCRAPWORKS_FOREMAN
	goto_if_eq VAR_SCRAPWORKS_MANIFEST_QUEST, 3, Scrapworks_EventScript_QuestMarkerQuestion
	goto_if_eq VAR_SCRAPWORKS_COAT_QUEST, 1, Scrapworks_EventScript_QuestMarkerCoatCheck
	goto_if_eq VAR_SCRAPWORKS_COAT_QUEST, 0, Scrapworks_EventScript_QuestMarkerExclaim
	goto_if_eq VAR_SCRAPWORKS_MANIFEST_QUEST, 0, Scrapworks_EventScript_QuestMarkerManifestOffer
	goto Scrapworks_EventScript_QuestMarkerEnd
	end

Scrapworks_EventScript_QuestMarkerCoatCheck::
	checkitem ITEM_METAL_COAT, 1
	goto_if_eq VAR_RESULT, TRUE, Scrapworks_EventScript_QuestMarkerQuestion
	goto Scrapworks_EventScript_QuestMarkerEnd
	end

Scrapworks_EventScript_QuestMarkerManifestOffer::
	goto_if_eq VAR_SCRAPWORKS_COAT_QUEST, 2, Scrapworks_EventScript_QuestMarkerExclaim
	goto Scrapworks_EventScript_QuestMarkerEnd
	end

Scrapworks_EventScript_QuestMarkerQuestion::
	applymovement LOCALID_SCRAPWORKS_FOREMAN, Common_Movement_QuestionMark
	end

Scrapworks_EventScript_QuestMarkerExclaim::
	applymovement LOCALID_SCRAPWORKS_FOREMAN, Common_Movement_ExclamationMark
	end

Scrapworks_EventScript_QuestMarkerEnd::
	end

@ Yard exit: coord trigger on the south path. Script-warp to
@ Route 118 (30,8), just below the gate guard. No Route 118 warp
@ event, so the gate cannot be bypassed by stepping on a tile.
Scrapworks_EventScript_Exit::
	lockall
	warp MAP_ROUTE118, 30, 8
	waitstate

@ Entrance sign, by the south path.
Scrapworks_EventScript_EntranceSign::
	msgbox Scrapworks_Text_EntranceSign, MSGBOX_SIGN
	end

@ ---------------------------------------------------------------------
@ QUEST 1 - THE FOREMAN'S COAT (VAR_SCRAPWORKS_COAT_QUEST)
@   0 not offered, 1 active, 2 done. REN needs a METAL COAT, made
@   not bought: 5 THUNDER SHARDS + 5 LEAF SHARDS at the hub crafter
@   (already craftable - CentralHub CrafterSpecialMetalCoat).
@   Reward: 1 RARE TOKEN + 2 THUNDER SHARDS.
@ QUEST 2 - THE MANIFEST (VAR_SCRAPWORKS_MANIFEST_QUEST)
@   0 not offered (locked until the coat is done), 1 active,
@   2 manifest read, 3 sealed crate found, 4 done. Read the
@   manifest in the warehouse, then match it against the three
@   numbered crates in the yard to find the one that went to
@   a buyer. Reward: 2 UNCOMMON TOKENS + 2 THUNDER SHARDS.
@   Both quests run through REN, one after the other.
@ ---------------------------------------------------------------------
Scrapworks_EventScript_Foreman::
	lock
	faceplayer
	goto_if_eq VAR_SCRAPWORKS_COAT_QUEST, 1, Scrapworks_EventScript_ForemanCoatCheck
	goto_if_eq VAR_SCRAPWORKS_COAT_QUEST, 2, Scrapworks_EventScript_ForemanManifest
	@ Coat quest state 0: offer.
	msgbox Scrapworks_Text_ForemanCoatOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Scrapworks_EventScript_ForemanCoatDecline
	msgbox Scrapworks_Text_ForemanCoatAccept, MSGBOX_DEFAULT
	setvar VAR_SCRAPWORKS_COAT_QUEST, 1
	release
	end

Scrapworks_EventScript_ForemanCoatDecline::
	msgbox Scrapworks_Text_ForemanCoatDecline, MSGBOX_DEFAULT
	release
	end

Scrapworks_EventScript_ForemanCoatCheck::
	checkitem ITEM_METAL_COAT, 1
	goto_if_eq VAR_RESULT, FALSE, Scrapworks_EventScript_ForemanCoatReminder
	@ Bag space for the whole reward FIRST, before taking the coat.
	checkitemspace ITEM_RARE_TOKEN
	goto_if_eq VAR_RESULT, FALSE, Scrapworks_EventScript_ForemanBagFull
	checkitemspace ITEM_THUNDER_SHARD, 2
	goto_if_eq VAR_RESULT, FALSE, Scrapworks_EventScript_ForemanBagFull
	removeitem ITEM_METAL_COAT, 1
	msgbox Scrapworks_Text_ForemanCoatDone, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_RARE_TOKEN
	giveitem ITEM_THUNDER_SHARD, 2
	setvar VAR_SCRAPWORKS_COAT_QUEST, 2
	release
	end

Scrapworks_EventScript_ForemanCoatReminder::
	msgbox Scrapworks_Text_ForemanCoatReminder, MSGBOX_DEFAULT
	release
	end

Scrapworks_EventScript_ForemanBagFull::
	msgbox Scrapworks_Text_ForemanBagFull, MSGBOX_DEFAULT
	release
	end

@ Coat done (2): the Manifest quest.
Scrapworks_EventScript_ForemanManifest::
	goto_if_eq VAR_SCRAPWORKS_MANIFEST_QUEST, 1, Scrapworks_EventScript_ForemanManifestReminder1
	goto_if_eq VAR_SCRAPWORKS_MANIFEST_QUEST, 2, Scrapworks_EventScript_ForemanManifestReminder2
	goto_if_eq VAR_SCRAPWORKS_MANIFEST_QUEST, 3, Scrapworks_EventScript_ForemanManifestReport
	goto_if_eq VAR_SCRAPWORKS_MANIFEST_QUEST, 4, Scrapworks_EventScript_ForemanManifestDone
	@ Manifest state 0: offer.
	msgbox Scrapworks_Text_ForemanManifestOffer, MSGBOX_YESNO
	goto_if_eq VAR_RESULT, NO, Scrapworks_EventScript_ForemanManifestDecline
	msgbox Scrapworks_Text_ForemanManifestAccept, MSGBOX_DEFAULT
	setvar VAR_SCRAPWORKS_MANIFEST_QUEST, 1
	release
	end

Scrapworks_EventScript_ForemanManifestDecline::
	msgbox Scrapworks_Text_ForemanManifestDecline, MSGBOX_DEFAULT
	release
	end

Scrapworks_EventScript_ForemanManifestReminder1::
	msgbox Scrapworks_Text_ForemanManifestReminder1, MSGBOX_DEFAULT
	release
	end

Scrapworks_EventScript_ForemanManifestReminder2::
	msgbox Scrapworks_Text_ForemanManifestReminder2, MSGBOX_DEFAULT
	release
	end

Scrapworks_EventScript_ForemanManifestReport::
	checkitemspace ITEM_UNCOMMON_TOKEN, 2
	goto_if_eq VAR_RESULT, FALSE, Scrapworks_EventScript_ForemanBagFull
	checkitemspace ITEM_THUNDER_SHARD, 2
	goto_if_eq VAR_RESULT, FALSE, Scrapworks_EventScript_ForemanBagFull
	msgbox Scrapworks_Text_ForemanManifestDone, MSGBOX_DEFAULT
	closemessage
	giveitem ITEM_UNCOMMON_TOKEN, 2
	giveitem ITEM_THUNDER_SHARD, 2
	setvar VAR_SCRAPWORKS_MANIFEST_QUEST, 4
	release
	end

Scrapworks_EventScript_ForemanManifestDone::
	msgbox Scrapworks_Text_ForemanDone, MSGBOX_DEFAULT
	release
	end

@ Worker NPC: one ordinary line about the yard, which changes
@ after the boss is beaten and after the May break-in. Break-in
@ first (newest event), then the boss flip, then the default.
Scrapworks_EventScript_Worker::
	lock
	faceplayer
	goto_if_set FLAG_MAY_BREAKIN_DONE, Scrapworks_EventScript_WorkerAfterBreakin
	goto_if_set FLAG_SCRAPWORKS_BOSS_BEATEN, Scrapworks_EventScript_WorkerAfterBoss
	msgbox Scrapworks_Text_WorkerBefore, MSGBOX_DEFAULT
	release
	end

Scrapworks_EventScript_WorkerAfterBreakin::
	msgbox Scrapworks_Text_WorkerAfterBreakin, MSGBOX_DEFAULT
	release
	end

Scrapworks_EventScript_WorkerAfterBoss::
	msgbox Scrapworks_Text_WorkerAfterBoss, MSGBOX_DEFAULT
	release
	end

@ Watcher NPC: same pattern as the worker - break-in first,
@ then the boss flip, then the default.
Scrapworks_EventScript_Watcher::
	lock
	faceplayer
	goto_if_set FLAG_MAY_BREAKIN_DONE, Scrapworks_EventScript_WatcherAfterBreakin
	goto_if_set FLAG_SCRAPWORKS_BOSS_BEATEN, Scrapworks_EventScript_WatcherAfterBoss
	msgbox Scrapworks_Text_WatcherBefore, MSGBOX_DEFAULT
	release
	end

Scrapworks_EventScript_WatcherAfterBreakin::
	msgbox Scrapworks_Text_WatcherAfterBreakin, MSGBOX_DEFAULT
	release
	end

Scrapworks_EventScript_WatcherAfterBoss::
	msgbox Scrapworks_Text_WatcherAfterBoss, MSGBOX_DEFAULT
	release
	end

@ ---------------------------------------------------------------------
@ BOSS - wild METAGROSS Lv 34, patrolling the main yard.
@ Dungeon boss pattern: guaranteed loot first (bag-space checks
@ FIRST - full bag means the boss is NOT beaten), then the 30%
@ egg roll (BELDUM). Beating it hides the object for good.
@ ---------------------------------------------------------------------
Scrapworks_EventScript_MetagrossBoss::
	lock
	faceplayer
	goto_if_set FLAG_SCRAPWORKS_BOSS_BEATEN, Scrapworks_EventScript_MetagrossBossDone
	msgbox Scrapworks_Text_MetagrossBoss, MSGBOX_DEFAULT
	setvar VAR_0x8004, SPECIES_METAGROSS
	setvar VAR_0x8005, 34
	special CreateWildMonFromVars
	dowildbattle
	specialvar VAR_RESULT, GetBattleOutcome
	goto_if_eq VAR_RESULT, B_OUTCOME_WON, Scrapworks_EventScript_MetagrossBossWin
	release
	end

Scrapworks_EventScript_MetagrossBossDone::
	msgbox Scrapworks_Text_MetagrossBossDone, MSGBOX_DEFAULT
	release
	end

Scrapworks_EventScript_MetagrossBossWin::
	checkitemspace ITEM_RARE_TOKEN
	goto_if_eq VAR_RESULT, FALSE, Scrapworks_EventScript_MetagrossBossNoRoom
	checkitemspace ITEM_THUNDER_SHARD, 2
	goto_if_eq VAR_RESULT, FALSE, Scrapworks_EventScript_MetagrossBossNoRoom
	checkitemspace ITEM_HYPER_POTION
	goto_if_eq VAR_RESULT, FALSE, Scrapworks_EventScript_MetagrossBossNoRoom
	giveitem ITEM_RARE_TOKEN
	giveitem ITEM_THUNDER_SHARD, 2
	giveitem ITEM_HYPER_POTION
	setflag FLAG_SCRAPWORKS_BOSS_BEATEN
	randompercentage 30
	goto_if_eq VAR_RESULT, TRUE, Scrapworks_EventScript_MetagrossBossEgg
	goto Scrapworks_EventScript_MetagrossBossBeaten
	end

Scrapworks_EventScript_MetagrossBossNoRoom::
	msgbox Scrapworks_Text_MetagrossBossNoRoom, MSGBOX_DEFAULT
	release
	end

@ Egg roll won. Party-full check first. If the party is full the
@ egg is lost for this win - the boss is still beaten, so make
@ room before the next boss.
Scrapworks_EventScript_MetagrossBossEgg::
	getpartysize
	goto_if_eq VAR_RESULT, PARTY_SIZE, Scrapworks_EventScript_MetagrossBossEggNoRoom
	playfanfare MUS_OBTAIN_ITEM
	message Scrapworks_Text_ReceivedBeldumEgg
	waitfanfare
	giveegg SPECIES_BELDUM
	goto Scrapworks_EventScript_MetagrossBossBeaten
	end

Scrapworks_EventScript_MetagrossBossEggNoRoom::
	msgbox Scrapworks_Text_MetagrossBossEggNoRoom, MSGBOX_DEFAULT
	goto Scrapworks_EventScript_MetagrossBossBeaten
	end

Scrapworks_EventScript_MetagrossBossBeaten::
	setflag FLAG_HIDE_SCRAPWORKS_METAGROSS
	removeobject LOCALID_SCRAPWORKS_METAGROSS
	msgbox Scrapworks_Text_MetagrossBossBeaten, MSGBOX_DEFAULT
	release
	end

@ ---------------------------------------------------------------------
@ YARD TRAINERS - sight trainers (Route 118 pattern). Hard classes,
@ so their token drops step up to Rare under the class-based
@ token table. trainerbattle_single skips the battle if the
@ trainer is already defeated and falls through to the post text.
@ ---------------------------------------------------------------------
Scrapworks_EventScript_Expert::
	trainerbattle_single TRAINER_SCRAPWORKS_EXPERT, Scrapworks_Text_ExpertIntro, Scrapworks_Text_ExpertDefeat
	msgbox Scrapworks_Text_ExpertPostBattle, MSGBOX_AUTOCLOSE
	end

Scrapworks_EventScript_BlackBelt::
	trainerbattle_single TRAINER_SCRAPWORKS_BLACKBELT, Scrapworks_Text_BlackBeltIntro, Scrapworks_Text_BlackBeltDefeat
	msgbox Scrapworks_Text_BlackBeltPostBattle, MSGBOX_AUTOCLOSE
	end

Scrapworks_EventScript_Collector::
	trainerbattle_single TRAINER_SCRAPWORKS_COLLECTOR, Scrapworks_Text_CollectorIntro, Scrapworks_Text_CollectorDefeat
	msgbox Scrapworks_Text_CollectorPostBattle, MSGBOX_AUTOCLOSE
	end

Scrapworks_EventScript_Psychic::
	trainerbattle_single TRAINER_SCRAPWORKS_PSYCHIC, Scrapworks_Text_PsychicIntro, Scrapworks_Text_PsychicDefeat
	msgbox Scrapworks_Text_PsychicPostBattle, MSGBOX_AUTOCLOSE
	end

@ Broken gacha shell, in the scrap pile. Lore through exploration:
@ the shell came from the Game Corner in Mauville - the same
@ machine the fitters were installing "for a buyer".
Scrapworks_EventScript_GachaShell::
	lock
	msgbox Scrapworks_Text_GachaShell, MSGBOX_SIGN
	release
	end

@ Worker's log, left open on the ground. Lore through exploration:
@ crates in and out, three to a buyer who pays in tokens.
Scrapworks_EventScript_WorkerLog::
	lock
	msgbox Scrapworks_Text_WorkerLog, MSGBOX_SIGN
	release
	end

@ Numbered crates. Each one shows its number and destination.
@ Crate 319 only reveals itself after the manifest is read
@ (quest state 2): before that the stencil is smudged.
Scrapworks_EventScript_Crate114::
	lock
	msgbox Scrapworks_Text_Crate114, MSGBOX_SIGN
	release
	end

Scrapworks_EventScript_Crate207::
	lock
	msgbox Scrapworks_Text_Crate207, MSGBOX_SIGN
	release
	end

Scrapworks_EventScript_Crate319::
	lock
	goto_if_eq VAR_SCRAPWORKS_MANIFEST_QUEST, 2, Scrapworks_EventScript_Crate319Found
	msgbox Scrapworks_Text_Crate319Smudged, MSGBOX_SIGN
	release
	end

Scrapworks_EventScript_Crate319Found::
	msgbox Scrapworks_Text_Crate319Found, MSGBOX_SIGN
	setvar VAR_SCRAPWORKS_MANIFEST_QUEST, 3
	release
	end

@ --- Text ---

Scrapworks_Text_EntranceSign:
	.string "SCRAPWORKS.\n"
	.string "Watch for wild STEEL types.$"

Scrapworks_Text_ForemanCoatOffer:
	.string "You're the new face.\n"
	.string "I'm REN, I run this yard.\p"
	.string "I need a METAL COAT.\n"
	.string "Made, not bought.\p"
	.string "The hub crafter can make one.\n"
	.string "5 THUNDER SHARDS, 5 LEAF SHARDS.\p"
	.string "Will you bring me one?$"

Scrapworks_Text_ForemanCoatAccept:
	.string "Good. Bring the coat here\n"
	.string "when it's done.$"

Scrapworks_Text_ForemanCoatDecline:
	.string "Fair enough.\n"
	.string "The scrap won't sort itself.$"

Scrapworks_Text_ForemanCoatReminder:
	.string "The coat? The hub crafter\n"
	.string "makes it.\p"
	.string "5 THUNDER SHARDS, 5 LEAF SHARDS.$"

Scrapworks_Text_ForemanCoatDone:
	.string "That's the one! Fits like\n"
	.string "it was made for the job.\p"
	.string "Here, 1 RARE TOKEN and\n"
	.string "2 THUNDER SHARDS. Fair pay.$"

Scrapworks_Text_ForemanBagFull:
	.string "Your BAG is full!\n"
	.string "Make some room first.$"

Scrapworks_Text_ForemanManifestOffer:
	.string "One more thing. The warehouse\n"
	.string "manifest lists every crate.\p"
	.string "Three crates in the yard have\n"
	.string "numbers on them.\p"
	.string "Match the manifest to the crates.\n"
	.string "Find the one that went wrong.$"

Scrapworks_Text_ForemanManifestAccept:
	.string "The manifest is in the\n"
	.string "warehouse, north end.$"

Scrapworks_Text_ForemanManifestDecline:
	.string "Suit yourself.\n"
	.string "The crates aren't going anywhere.$"

Scrapworks_Text_ForemanManifestReminder1:
	.string "Read the manifest in the\n"
	.string "warehouse first.\p"
	.string "Then match the crates.$"

Scrapworks_Text_ForemanManifestReminder2:
	.string "The manifest lists three\n"
	.string "crates.\p"
	.string "One of them went somewhere\n"
	.string "strange.$"

Scrapworks_Text_ForemanManifestDone:
	.string "Crate 319? Sealed, for a buyer,\n"
	.string "and already gone.\p"
	.string "That's the third one this month.\n"
	.string "Someone is buying them up.\p"
	.string "Here, 2 UNCOMMON TOKENS and\n"
	.string "2 THUNDER SHARDS. Keep it quiet.$"

Scrapworks_Text_ForemanDone:
	.string "Most of this scrap is broken\n"
	.string "gachas.\p"
	.string "A buyer keeps ordering them.$"

Scrapworks_Text_WorkerBefore:
	.string "Watch the MAGNEMITE.\n"
	.string "They chew the wires.$"

Scrapworks_Text_WorkerAfterBreakin:
	.string "Folks say the LAB was broken into.\n"
	.string "An egg, gone. Like our crates.$"

Scrapworks_Text_WorkerAfterBoss:
	.string "You beat the METAGROSS?\n"
	.string "The yard feels quiet now.$"

Scrapworks_Text_WatcherBefore:
	.string "The big METAGROSS paces the\n"
	.string "yard. Nobody goes near it.$"

Scrapworks_Text_WatcherAfterBreakin:
	.string "Heard about the LAB?\n"
	.string "An egg, gone. Same as here.$"

Scrapworks_Text_WatcherAfterBoss:
	.string "The METAGROSS is gone!\n"
	.string "You beat it? The yard feels calm.$"

Scrapworks_Text_MetagrossBoss:
	.string "The METAGROSS turns.\n"
	.string "Its eyes lock on you.$"

Scrapworks_Text_MetagrossBossDone:
	.string "The METAGROSS is gone.\n"
	.string "The yard is quiet.$"

Scrapworks_Text_MetagrossBossNoRoom:
	.string "Your BAG is full!\n"
	.string "Make some room first.$"

Scrapworks_Text_ReceivedBeldumEgg:
	.string "{PLAYER} received the BELDUM EGG!$"

Scrapworks_Text_MetagrossBossEggNoRoom:
	.string "Your party is full!\n"
	.string "Make some room first.$"

Scrapworks_Text_MetagrossBossBeaten:
	.string "The METAGROSS sinks to the\n"
	.string "ground, still.\p"
	.string "The yard feels quieter already.$"

Scrapworks_Text_ExpertIntro:
	.string "Steel does not bend.\n"
	.string "Neither do I.$"

Scrapworks_Text_ExpertDefeat:
	.string "Bent... but not broken.$"

Scrapworks_Text_ExpertPostBattle:
	.string "The METAGROSS is the real\n"
	.string "test here.$"

Scrapworks_Text_BlackBeltIntro:
	.string "This yard is my gym.\n"
	.string "Show me your form!$"

Scrapworks_Text_BlackBeltDefeat:
	.string "Your form is strong.$"

Scrapworks_Text_BlackBeltPostBattle:
	.string "Train here. The scrap makes\n"
	.string "you tough.$"

Scrapworks_Text_CollectorIntro:
	.string "I collect the broken ones.\n"
	.string "Want to see?$"

Scrapworks_Text_CollectorDefeat:
	.string "My collection... beaten.$"

Scrapworks_Text_CollectorPostBattle:
	.string "One day I'll own a METAGROSS.$"

Scrapworks_Text_PsychicIntro:
	.string "I hear the METAGROSS think.\n"
	.string "It thinks in steel.$"

Scrapworks_Text_PsychicDefeat:
	.string "Its thoughts... fade.$"

Scrapworks_Text_PsychicPostBattle:
	.string "The METAGROSS dreams of\n"
	.string "the yard. Only the yard.$"

Scrapworks_Text_GachaShell:
	.string "A broken gacha shell.\n"
	.string "Its dome is cracked.\p"
	.string "A plaque reads: PROPERTY OF\n"
	.string "THE GAME CORNER, MAUVILLE.$"

Scrapworks_Text_WorkerLog:
	.string "A worker's log, left open.\n"
	.string "Crates in: 12. Crates out: 9.\p"
	.string "Three went to a buyer.\n"
	.string "No name. Paid in tokens.$"

Scrapworks_Text_Crate114:
	.string "CRATE 114.\n"
	.string "Stencilled: MAUVILLE.$"

Scrapworks_Text_Crate207:
	.string "CRATE 207.\n"
	.string "Stencilled: RUSTBORO.$"

Scrapworks_Text_Crate319Smudged:
	.string "CRATE 319.\n"
	.string "Sealed. The stencil is smudged.$"

Scrapworks_Text_Crate319Found:
	.string "CRATE 319.\n"
	.string "Sealed. Stencilled: A BUYER.\p"
	.string "This is the one. It went to\n"
	.string "a buyer, and it is gone.$"
