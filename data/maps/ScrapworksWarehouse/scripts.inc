@ The Scrapworks warehouse - small interior off the north end of the
@ yard. Reuses the stock Mart layout (shelves read as storage racks,
@ the counter is the foreman's desk). Holds the warehouse manifest
@ for The Manifest quest, one worker, and a crate.

ScrapworksWarehouse_MapScripts::
	.byte 0

@ The warehouse manifest. Before the quest it is just a list;
@ the foreman has to send the player first. On first read
@ (quest state 1) it sets state 2, so the crates in the yard
@ can be matched against it. Re-reading just shows the list.
ScrapworksWarehouse_EventScript_Manifest::
	lock
	goto_if_eq VAR_SCRAPWORKS_MANIFEST_QUEST, 1, ScrapworksWarehouse_EventScript_ManifestRead
	goto_if_ge VAR_SCRAPWORKS_MANIFEST_QUEST, 2, ScrapworksWarehouse_EventScript_ManifestReread
	msgbox ScrapworksWarehouse_Text_ManifestLocked, MSGBOX_SIGN
	release
	end

ScrapworksWarehouse_EventScript_ManifestRead::
	msgbox ScrapworksWarehouse_Text_Manifest, MSGBOX_SIGN
	setvar VAR_SCRAPWORKS_MANIFEST_QUEST, 2
	release
	end

ScrapworksWarehouse_EventScript_ManifestReread::
	msgbox ScrapworksWarehouse_Text_Manifest, MSGBOX_SIGN
	release
	end

ScrapworksWarehouse_EventScript_Worker::
	lock
	faceplayer
	goto_if_set FLAG_MAY_BREAKIN_DONE, ScrapworksWarehouse_EventScript_WorkerAfterBreakin
	msgbox ScrapworksWarehouse_Text_Worker, MSGBOX_DEFAULT
	release
	end

ScrapworksWarehouse_EventScript_WorkerAfterBreakin::
	msgbox ScrapworksWarehouse_Text_WorkerAfterBreakin, MSGBOX_DEFAULT
	release
	end

ScrapworksWarehouse_EventScript_Crate::
	lock
	msgbox ScrapworksWarehouse_Text_Crate, MSGBOX_SIGN
	release
	end

@ --- Text ---

ScrapworksWarehouse_Text_Manifest:
	.string "WAREHOUSE MANIFEST.\n"
	.string "Crates out this week:\p"
	.string "CRATE 114: MAUVILLE.\n"
	.string "CRATE 207: RUSTBORO.\p"
	.string "CRATE 319: A BUYER.$"

ScrapworksWarehouse_Text_ManifestLocked:
	.string "A manifest, full of crate\n"
	.string "numbers.\p"
	.string "REN would know what it means.$"

ScrapworksWarehouse_Text_Worker:
	.string "Mind the shelves. The heavy\n"
	.string "crates are on the bottom.$"

ScrapworksWarehouse_Text_WorkerAfterBreakin:
	.string "Heard about the LAB?\n"
	.string "An egg, gone. Same as our crates.$"

ScrapworksWarehouse_Text_Crate:
	.string "Crates of scrap, sorted by\n"
	.string "weight. Nothing useful.$"
