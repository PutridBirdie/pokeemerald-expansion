#include "global.h"
#include "event_data.h"
#include "item.h"
#include "list_menu.h"
#include "map_name_popup.h"
#include "menu.h"
#include "pokemon.h"
#include "quest_log.h"
#include "script_pokemon_util.h"
#include "sound.h"
#include "start_menu.h"
#include "string_util.h"
#include "task.h"
#include "text.h"
#include "text_window.h"
#include "window.h"
#include "constants/items.h"
#include "constants/songs.h"
#include "constants/species.h"

// Quest Log — Start menu "QUESTS" entry. Read-only scrolling list.
// How to add a quest: add ONE entry to sQuestLogEntries. See
// include/quest_log.h for the field-by-field guide and a worked example.
// Nothing else in this file (or the Start menu) needs to change.

#define tMenuTaskId data[0]
#define tWindowId   data[1]

#define QUEST_LOG_MAX_SHOWED 8
#define QUEST_LOG_ROW_LENGTH 32

enum QuestLogStateMode
{
    QUEST_STATE_ALWAYS,      // always active (repeatable fetch quests)
    QUEST_STATE_VAR_EQUALS,  // active when VarGet(stateVar) == stateActive
    QUEST_STATE_VAR_NONZERO, // active when VarGet(stateVar) != 0
    QUEST_STATE_FLAG_SET,    // active when FlagGet(stateVar) == TRUE
};

enum QuestLogProgressKind
{
    QUEST_PROGRESS_NONE,     // no numbers shown
    QUEST_PROGRESS_BAG_ITEM, // progress = count of item in bag
    QUEST_PROGRESS_EGG,      // progress = 0/1, party holds an egg of the species
    QUEST_PROGRESS_VAR,      // progress = VarGet(progressId)
};

struct QuestLogEntry
{
    const u8 *name;                 // static row name (NULL if nameFunc is set)
    u8 *(*nameFunc)(u8 *dest);      // optional dynamic row name builder
    u16 stateVar;                   // var (or flag id) holding quest state; 0 = none
    u8 stateMode;                   // QuestLogStateMode
    u16 stateActive;                // value meaning "in progress" (VAR_EQUALS mode)
    u16 stateDone;                  // 0 = never done; else done when state >= stateDone
    const u8 *lockedText;           // shown when neither active nor done
    const u8 *doneText;             // shown when done
    u8 progressKind;                // QuestLogProgressKind
    u16 progressId;                 // item id / species id / var id
    u16 progressTarget;             // fixed target (ignored when tiered)
    u16 progressTierVar;            // 0 = fixed target; else var driving the tier
    u16 progressTierThresholds[2];  // tier cutoffs on progressTierVar
    u16 progressTierTargets[3];     // target per tier
};

static u8 *QuestLog_SlayerName(u8 *dest);

// The quest table. Adding a future quest = adding one entry here.
static const struct QuestLogEntry sQuestLogEntries[] =
{
    // Oldale delivery quests (VAR_DELIVERY_QUEST_STATE: 0 Q1 not offered,
    // 1 Q1 accepted, 2 Q1 done, 3 Q2 accepted, 4 Q2 done, 5 Q3 accepted,
    // 6 all done).
    {
        .name = COMPOUND_STRING("Deliver Fire Shards"),
        .stateVar = VAR_DELIVERY_QUEST_STATE,
        .stateMode = QUEST_STATE_VAR_EQUALS,
        .stateActive = 1,
        .stateDone = 2,
        .lockedText = COMPOUND_STRING("Not yet"),
        .doneText = COMPOUND_STRING("DONE"),
        .progressKind = QUEST_PROGRESS_BAG_ITEM,
        .progressId = ITEM_FIRE_SHARD,
        .progressTarget = 5,
    },
    {
        .name = COMPOUND_STRING("Deliver Lotad Egg"),
        .stateVar = VAR_DELIVERY_QUEST_STATE,
        .stateMode = QUEST_STATE_VAR_EQUALS,
        .stateActive = 3,
        .stateDone = 4,
        .lockedText = COMPOUND_STRING("Not yet"),
        .doneText = COMPOUND_STRING("DONE"),
        .progressKind = QUEST_PROGRESS_EGG,
        .progressId = SPECIES_LOTAD,
        .progressTarget = 1,
    },
    {
        .name = COMPOUND_STRING("Deliver Leaf Shards"),
        .stateVar = VAR_DELIVERY_QUEST_STATE,
        .stateMode = QUEST_STATE_VAR_EQUALS,
        .stateActive = 5,
        .stateDone = 6,
        .lockedText = COMPOUND_STRING("Not yet"),
        .doneText = COMPOUND_STRING("DONE"),
        .progressKind = QUEST_PROGRESS_BAG_ITEM,
        .progressId = ITEM_LEAF_SHARD,
        .progressTarget = 10,
    },
    // Hub slayer tasks (VAR_SLAYER_TASK = target species, 0 = no task;
    // VAR_SLAYER_TASK_COUNT = defeats so far; VAR_SLAYER_TASK_COMPLETED
    // = tasks finished, driving the 25 / 40 / 50 tiers).
    {
        .nameFunc = QuestLog_SlayerName,
        .stateVar = VAR_SLAYER_TASK,
        .stateMode = QUEST_STATE_VAR_NONZERO,
        .stateDone = 0,
        .lockedText = COMPOUND_STRING(""),
        .doneText = COMPOUND_STRING("DONE"),
        .progressKind = QUEST_PROGRESS_VAR,
        .progressId = VAR_SLAYER_TASK_COUNT,
        .progressTierVar = VAR_SLAYER_TASK_COMPLETED,
        .progressTierThresholds = {3, 7},
        .progressTierTargets = {25, 40, 50},
    },
    // Area fetch quests (repeatable, always available — the log shows the
    // shards currently held, so the player can see if they can hand in).
    {
        .name = COMPOUND_STRING("Mire: Leaf Shards"),
        .stateMode = QUEST_STATE_ALWAYS,
        .lockedText = COMPOUND_STRING(""),
        .doneText = COMPOUND_STRING("DONE"),
        .progressKind = QUEST_PROGRESS_BAG_ITEM,
        .progressId = ITEM_LEAF_SHARD,
        .progressTarget = 3,
    },
    {
        .name = COMPOUND_STRING("Quarry: Sun Shards"),
        .stateMode = QUEST_STATE_ALWAYS,
        .lockedText = COMPOUND_STRING(""),
        .doneText = COMPOUND_STRING("DONE"),
        .progressKind = QUEST_PROGRESS_BAG_ITEM,
        .progressId = ITEM_SUN_SHARD,
        .progressTarget = 2,
    },
    {
        .name = COMPOUND_STRING("Coves: Water Shards"),
        .stateMode = QUEST_STATE_ALWAYS,
        .lockedText = COMPOUND_STRING(""),
        .doneText = COMPOUND_STRING("DONE"),
        .progressKind = QUEST_PROGRESS_BAG_ITEM,
        .progressId = ITEM_WATER_SHARD,
        .progressTarget = 3,
    },
    {
        .name = COMPOUND_STRING("Ridge: Thunder Shards"),
        .stateVar = FLAG_RIDGE_QUEST_ACCEPTED,
        .stateMode = QUEST_STATE_FLAG_SET,
        .lockedText = COMPOUND_STRING("Not yet"),
        .doneText = COMPOUND_STRING("DONE"),
        .progressKind = QUEST_PROGRESS_BAG_ITEM,
        .progressId = ITEM_THUNDER_SHARD,
        .progressTarget = 3,
    },
    // Unique one-time area quests (state vars 0x4113-0x4116: 0 not
    // offered, 1 active, 2 done).
    {
        .name = COMPOUND_STRING("Hatch the Lotad Egg"),
        .stateVar = VAR_MIRE_HATCH_QUEST,
        .stateMode = QUEST_STATE_VAR_EQUALS,
        .stateActive = 1,
        .stateDone = 2,
        .lockedText = COMPOUND_STRING("Not yet"),
        .doneText = COMPOUND_STRING("DONE"),
        .progressKind = QUEST_PROGRESS_NONE,
    },
    {
        .name = COMPOUND_STRING("Deliver Sun Shards"),
        .stateVar = VAR_QUARRY_DELIVERY_QUEST,
        .stateMode = QUEST_STATE_VAR_EQUALS,
        .stateActive = 1,
        .stateDone = 2,
        .lockedText = COMPOUND_STRING("Not yet"),
        .doneText = COMPOUND_STRING("DONE"),
        .progressKind = QUEST_PROGRESS_BAG_ITEM,
        .progressId = ITEM_SUN_SHARD,
        .progressTarget = 3,
    },
    {
        .name = COMPOUND_STRING("Find the Feebas Egg"),
        .stateVar = VAR_COVES_FEEBAS_QUEST,
        .stateMode = QUEST_STATE_VAR_EQUALS,
        .stateActive = 1,
        .stateDone = 2,
        .lockedText = COMPOUND_STRING("Not yet"),
        .doneText = COMPOUND_STRING("DONE"),
        .progressKind = QUEST_PROGRESS_EGG,
        .progressId = SPECIES_FEEBAS,
        .progressTarget = 1,
    },
    {
        .name = COMPOUND_STRING("Beat Electivire with 2"),
        .stateVar = VAR_RIDGE_REMATCH_QUEST,
        .stateMode = QUEST_STATE_VAR_EQUALS,
        .stateActive = 1,
        .stateDone = 2,
        .lockedText = COMPOUND_STRING("Not yet"),
        .doneText = COMPOUND_STRING("DONE"),
        .progressKind = QUEST_PROGRESS_NONE,
    },
    // Littleroot main story: Birch's field notes (VAR_NOTES_QUEST:
    // 0 not offered, 1 active, 2 notes found, 3 done).
    {
        .name = COMPOUND_STRING("Find Birch's Field Notes"),
        .stateVar = VAR_NOTES_QUEST,
        .stateMode = QUEST_STATE_VAR_NONZERO,
        .stateDone = 3,
        .lockedText = COMPOUND_STRING("Not yet"),
        .doneText = COMPOUND_STRING("DONE"),
        .progressKind = QUEST_PROGRESS_NONE,
    },
    // Littleroot main story: the aide's test (VAR_AIDE_TEST_QUEST:
    // 0 not offered, 1 active, 2 done).
    {
        .name = COMPOUND_STRING("The Aide's Test"),
        .stateVar = VAR_AIDE_TEST_QUEST,
        .stateMode = QUEST_STATE_VAR_EQUALS,
        .stateActive = 1,
        .stateDone = 2,
        .lockedText = COMPOUND_STRING("Not yet"),
        .doneText = COMPOUND_STRING("DONE"),
        .progressKind = QUEST_PROGRESS_NONE,
    },
    // Oldale main story: the vanished egg (VAR_VANISHED_EGG_QUEST:
    // 0 not offered, 1 active, 2 clue found, 3 witnesses asked,
    // 4 done). Progress = quest stage out of 3 (ready at 3).
    {
        .name = COMPOUND_STRING("The Vanished Egg"),
        .stateVar = VAR_VANISHED_EGG_QUEST,
        .stateMode = QUEST_STATE_VAR_NONZERO,
        .stateDone = 4,
        .lockedText = COMPOUND_STRING("Not yet"),
        .doneText = COMPOUND_STRING("DONE"),
        .progressKind = QUEST_PROGRESS_VAR,
        .progressId = VAR_VANISHED_EGG_QUEST,
        .progressTarget = 3,
    },
    // Oldale main story: the egg merchant (VAR_EGG_MERCHANT_QUEST:
    // 0 not offered, 1 met (scene played, offer pending), 2 done).
    {
        .name = COMPOUND_STRING("The Egg Merchant"),
        .stateVar = VAR_EGG_MERCHANT_QUEST,
        .stateMode = QUEST_STATE_VAR_EQUALS,
        .stateActive = 1,
        .stateDone = 2,
        .lockedText = COMPOUND_STRING("Not yet"),
        .doneText = COMPOUND_STRING("DONE"),
        .progressKind = QUEST_PROGRESS_NONE,
    },
    // Rustboro main story: clear the tunnel (VAR_RUSTBORO_TUNNEL_QUEST:
    // 0 not offered, 1 active, 2 one cleared, 3 two cleared,
    // 4 all cleared (ready to hand in), 5 done).
    {
        .name = COMPOUND_STRING("Clear the Tunnel"),
        .stateVar = VAR_RUSTBORO_TUNNEL_QUEST,
        .stateMode = QUEST_STATE_VAR_NONZERO,
        .stateDone = 5,
        .lockedText = COMPOUND_STRING("Not yet"),
        .doneText = COMPOUND_STRING("DONE"),
        .progressKind = QUEST_PROGRESS_VAR,
        .progressId = VAR_RUSTBORO_TUNNEL_QUEST,
        .progressTarget = 4,
    },
    // Rustboro main story: Devon's broken machine
    // (VAR_RUSTBORO_MACHINE_QUEST: 0 not offered, 1 active,
    // 2 gear found (ready to hand in), 3 done).
    {
        .name = COMPOUND_STRING("Devon's Broken Machine"),
        .stateVar = VAR_RUSTBORO_MACHINE_QUEST,
        .stateMode = QUEST_STATE_VAR_NONZERO,
        .stateDone = 3,
        .lockedText = COMPOUND_STRING("Not yet"),
        .doneText = COMPOUND_STRING("DONE"),
        .progressKind = QUEST_PROGRESS_VAR,
        .progressId = VAR_RUSTBORO_MACHINE_QUEST,
        .progressTarget = 2,
    },
    // Rustboro main story: the night shift (VAR_RUSTBORO_NIGHT_SHIFT_QUEST:
    // 0 not offered (locked before the Roxanne badge), 1 active,
    // 2 egg crate found (ready to report), 3 done).
    {
        .name = COMPOUND_STRING("The Night Shift"),
        .stateVar = VAR_RUSTBORO_NIGHT_SHIFT_QUEST,
        .stateMode = QUEST_STATE_VAR_NONZERO,
        .stateDone = 3,
        .lockedText = COMPOUND_STRING("Not yet"),
        .doneText = COMPOUND_STRING("DONE"),
        .progressKind = QUEST_PROGRESS_VAR,
        .progressId = VAR_RUSTBORO_NIGHT_SHIFT_QUEST,
        .progressTarget = 2,
    },
    // Rustboro main story: the fossil thief (VAR_RUSTBORO_FOSSIL_QUEST:
    // 0 not offered (locked before the Roxanne badge), 1 active,
    // 2 fossil recovered (ready to hand in), 3 done).
    {
        .name = COMPOUND_STRING("The Fossil Thief"),
        .stateVar = VAR_RUSTBORO_FOSSIL_QUEST,
        .stateMode = QUEST_STATE_VAR_NONZERO,
        .stateDone = 3,
        .lockedText = COMPOUND_STRING("Not yet"),
        .doneText = COMPOUND_STRING("DONE"),
        .progressKind = QUEST_PROGRESS_NONE,
    },
    // Dewford main story: the Granite Gauntlet
    // (VAR_DEWFORD_GAUNTLET_QUEST: 0 not offered, 1 active,
    // 2 one won, 3 two won, 4 ready to hand in, 5 done).
    {
        .name = COMPOUND_STRING("The Granite Gauntlet"),
        .stateVar = VAR_DEWFORD_GAUNTLET_QUEST,
        .stateMode = QUEST_STATE_VAR_NONZERO,
        .stateDone = 5,
        .lockedText = COMPOUND_STRING("Not yet"),
        .doneText = COMPOUND_STRING("DONE"),
        .progressKind = QUEST_PROGRESS_NONE,
    },
    // Dewford main story: the Cave Echo (VAR_DEWFORD_RIDDLE_QUEST:
    // 0 not offered, 1 active, 2 done).
    {
        .name = COMPOUND_STRING("The Cave Echo"),
        .stateVar = VAR_DEWFORD_RIDDLE_QUEST,
        .stateMode = QUEST_STATE_VAR_EQUALS,
        .stateActive = 1,
        .stateDone = 2,
        .lockedText = COMPOUND_STRING("Not yet"),
        .doneText = COMPOUND_STRING("DONE"),
        .progressKind = QUEST_PROGRESS_NONE,
    },
    // Dewford main story: the Ferry Ledger (VAR_DEWFORD_LEDGER_QUEST:
    // 0 not offered (locked before the Brawly badge), 1 active,
    // 2 sailor lead, 3 dockworker lead, 4 night boat found, 5 done).
    {
        .name = COMPOUND_STRING("The Ferry Ledger"),
        .stateVar = VAR_DEWFORD_LEDGER_QUEST,
        .stateMode = QUEST_STATE_VAR_NONZERO,
        .stateDone = 5,
        .lockedText = COMPOUND_STRING("Beat Brawly first"),
        .doneText = COMPOUND_STRING("DONE"),
        .progressKind = QUEST_PROGRESS_NONE,
    },
    // Dewford main story: the Heavy Load (VAR_DEWFORD_LOAD_QUEST:
    // 0 not offered (locked before the Brawly badge), 1 active,
    // 2 done).
    {
        .name = COMPOUND_STRING("The Heavy Load"),
        .stateVar = VAR_DEWFORD_LOAD_QUEST,
        .stateMode = QUEST_STATE_VAR_NONZERO,
        .stateDone = 2,
        .lockedText = COMPOUND_STRING("Beat Brawly first"),
        .doneText = COMPOUND_STRING("DONE"),
        .progressKind = QUEST_PROGRESS_NONE,
    },
    // Slateport main story: the Market Haggle (VAR_SLATEPORT_HAGGLE_QUEST:
    // 0 not offered, 1 round 1 done, 2 one witness, 3 two witnesses,
    // 4 three witnesses, 5 confronted, 6 nephew beaten, 7 done).
    {
        .name = COMPOUND_STRING("The Market Haggle"),
        .stateVar = VAR_SLATEPORT_HAGGLE_QUEST,
        .stateMode = QUEST_STATE_VAR_NONZERO,
        .stateDone = 7,
        .lockedText = COMPOUND_STRING("Not yet"),
        .doneText = COMPOUND_STRING("DONE"),
        .progressKind = QUEST_PROGRESS_NONE,
    },
    // Slateport main story: the Museum Night Watch
    // (VAR_SLATEPORT_WATCH_QUEST: 0 not offered, 1 stakeout done,
    // 2 sailor lead, 3 feather identified, 4 reported, 5 done).
    {
        .name = COMPOUND_STRING("The Museum Night Watch"),
        .stateVar = VAR_SLATEPORT_WATCH_QUEST,
        .stateMode = QUEST_STATE_VAR_NONZERO,
        .stateDone = 5,
        .lockedText = COMPOUND_STRING("Not yet"),
        .doneText = COMPOUND_STRING("DONE"),
        .progressKind = QUEST_PROGRESS_NONE,
    },
    // Mauville main story: the Game Corner Bet (VAR_MAUVILLE_WAGER_QUEST:
    // 0 not offered, 1 bet placed, 2 won clean, 3 lost bet,
    // 4 Rollo beaten, 5 reported, 6 done).
    {
        .name = COMPOUND_STRING("The Game Corner Bet"),
        .stateVar = VAR_MAUVILLE_WAGER_QUEST,
        .stateMode = QUEST_STATE_VAR_NONZERO,
        .stateDone = 6,
        .lockedText = COMPOUND_STRING("Not yet"),
        .doneText = COMPOUND_STRING("DONE"),
        .progressKind = QUEST_PROGRESS_NONE,
    },
    // Mauville main story: the Bike Shop Rush (VAR_MAUVILLE_RACE_QUEST:
    // 0 not offered, 1 race 1 done, 2 race 2 done, 3 Axel beaten,
    // 4 Dash beaten, 5 reported, 6 ready to hand in, 7 prize taken,
    // 8 done).
    {
        .name = COMPOUND_STRING("The Bike Shop Rush"),
        .stateVar = VAR_MAUVILLE_RACE_QUEST,
        .stateMode = QUEST_STATE_VAR_NONZERO,
        .stateDone = 8,
        .lockedText = COMPOUND_STRING("Not yet"),
        .doneText = COMPOUND_STRING("DONE"),
        .progressKind = QUEST_PROGRESS_NONE,
    },
    // Mauville main story: the New Machine (VAR_MAUVILLE_MACHINE_QUEST:
    // 0 not offered (locked before the Wattson badge), 1 eavesdropped,
    // 2 reported, 3 watched them leave, 4 docket read,
    // 5 hand-in ready, 6 done).
    {
        .name = COMPOUND_STRING("The New Machine"),
        .stateVar = VAR_MAUVILLE_MACHINE_QUEST,
        .stateMode = QUEST_STATE_VAR_NONZERO,
        .stateDone = 6,
        .lockedText = COMPOUND_STRING("Beat Wattson first"),
        .doneText = COMPOUND_STRING("DONE"),
        .progressKind = QUEST_PROGRESS_NONE,
    },
    // Mauville main story: the Power Drain (VAR_MAUVILLE_POWER_QUEST:
    // 0 not offered (locked before the Wattson badge), 1 surveying,
    // 2 one substation, 3 two substations, 4 three substations,
    // 5 four substations, 6 listened at door, 7 reported, 8 done).
    {
        .name = COMPOUND_STRING("The Power Drain"),
        .stateVar = VAR_MAUVILLE_POWER_QUEST,
        .stateMode = QUEST_STATE_VAR_NONZERO,
        .stateDone = 8,
        .lockedText = COMPOUND_STRING("Beat Wattson first"),
        .doneText = COMPOUND_STRING("DONE"),
        .progressKind = QUEST_PROGRESS_NONE,
    },
    // Scrapworks main story: The Foreman's Coat
    // (VAR_SCRAPWORKS_COAT_QUEST: 0 not offered (locked before the
    // Wattson badge - the yard gate checks it), 1 active, 2 done).
    // Craft a METAL COAT at the hub crafter and bring it to REN.
    {
        .name = COMPOUND_STRING("The Foreman's Coat"),
        .stateVar = VAR_SCRAPWORKS_COAT_QUEST,
        .stateMode = QUEST_STATE_VAR_NONZERO,
        .stateDone = 2,
        .lockedText = COMPOUND_STRING("Beat Wattson first"),
        .doneText = COMPOUND_STRING("DONE"),
        .progressKind = QUEST_PROGRESS_BAG_ITEM,
        .progressId = ITEM_METAL_COAT,
        .progressTarget = 1,
    },
    // Scrapworks main story: The Manifest
    // (VAR_SCRAPWORKS_MANIFEST_QUEST: 0 not offered (locked until
    // the coat is done), 1 active, 2 manifest read, 3 sealed crate
    // found, 4 done). Match the warehouse manifest against the
    // three numbered crates in the yard.
    {
        .name = COMPOUND_STRING("The Manifest"),
        .stateVar = VAR_SCRAPWORKS_MANIFEST_QUEST,
        .stateMode = QUEST_STATE_VAR_NONZERO,
        .stateDone = 4,
        .lockedText = COMPOUND_STRING("Beat Wattson first"),
        .doneText = COMPOUND_STRING("DONE"),
        .progressKind = QUEST_PROGRESS_NONE,
    },
    // Lavaridge main story: the Hot Spring Nurse
    // (VAR_LAVARIDGE_NURSE_QUEST: 0 not offered, 1 active,
    // 2 Slugma healed, 3 Torkoal beaten, 4 done,
    // 5 done + gossip told).
    {
        .name = COMPOUND_STRING("The Hot Spring Nurse"),
        .stateVar = VAR_LAVARIDGE_NURSE_QUEST,
        .stateMode = QUEST_STATE_VAR_NONZERO,
        .stateDone = 4,
        .lockedText = COMPOUND_STRING("Not yet"),
        .doneText = COMPOUND_STRING("DONE"),
        .progressKind = QUEST_PROGRESS_NONE,
    },
    // Lavaridge main story: the Volcano Trail (VAR_LAVARIDGE_TRAIL_QUEST:
    // 0 not offered, 1 active, 2 first prints, 3 second prints,
    // 4 third prints, 5 dropped bottle, 6 hiker found,
    // 7 pack recovered, 8 done).
    {
        .name = COMPOUND_STRING("The Volcano Trail"),
        .stateVar = VAR_LAVARIDGE_TRAIL_QUEST,
        .stateMode = QUEST_STATE_VAR_NONZERO,
        .stateDone = 8,
        .lockedText = COMPOUND_STRING("Not yet"),
        .doneText = COMPOUND_STRING("DONE"),
        .progressKind = QUEST_PROGRESS_NONE,
    },
    // Lavaridge main story: the Coal Buyer (VAR_LAVARIDGE_COAL_QUEST:
    // 0 not offered (locked before the Flannery badge), 1 holding coal,
    // 2 holding flint, 3 holding charm, 4 paid, 5 done).
    {
        .name = COMPOUND_STRING("The Coal Buyer"),
        .stateVar = VAR_LAVARIDGE_COAL_QUEST,
        .stateMode = QUEST_STATE_VAR_NONZERO,
        .stateDone = 5,
        .lockedText = COMPOUND_STRING("Beat Flannery first"),
        .doneText = COMPOUND_STRING("DONE"),
        .progressKind = QUEST_PROGRESS_NONE,
    },
    // Lavaridge main story: the Old Furnace (VAR_LAVARIDGE_FURNACE_QUEST:
    // 0 not offered (locked before the Flannery badge), 1 active,
    // 2 crate seen, 3 reported, 4 Houndoom beaten, 5 done).
    {
        .name = COMPOUND_STRING("The Old Furnace"),
        .stateVar = VAR_LAVARIDGE_FURNACE_QUEST,
        .stateMode = QUEST_STATE_VAR_NONZERO,
        .stateDone = 5,
        .lockedText = COMPOUND_STRING("Beat Flannery first"),
        .doneText = COMPOUND_STRING("DONE"),
        .progressKind = QUEST_PROGRESS_NONE,
    },
    // Petalburg main story: the Gym Kid (VAR_PETALBURG_ESCORT_QUEST:
    // 0 not offered, 1 active, 2 Timmy beaten, 3 done).
    {
        .name = COMPOUND_STRING("The Gym Kid"),
        .stateVar = VAR_PETALBURG_ESCORT_QUEST,
        .stateMode = QUEST_STATE_VAR_NONZERO,
        .stateDone = 3,
        .lockedText = COMPOUND_STRING("Not yet"),
        .doneText = COMPOUND_STRING("DONE"),
        .progressKind = QUEST_PROGRESS_NONE,
    },
    // Petalburg main story: the Fisherman's Catch
    // (VAR_PETALBURG_FISHING_QUEST: 0 not offered, 1 active,
    // 2 Goldeen caught, 3 Gus beaten, 4 done).
    {
        .name = COMPOUND_STRING("The Fisherman's Catch"),
        .stateVar = VAR_PETALBURG_FISHING_QUEST,
        .stateMode = QUEST_STATE_VAR_NONZERO,
        .stateDone = 4,
        .lockedText = COMPOUND_STRING("Not yet"),
        .doneText = COMPOUND_STRING("DONE"),
        .progressKind = QUEST_PROGRESS_NONE,
    },
    // Petalburg main story: the School Visit (VAR_PETALBURG_SCHOOL_QUEST:
    // 0 not offered (locked before the Norman badge), 1 active,
    // 2 showcased, 3 demo won, 4 done).
    {
        .name = COMPOUND_STRING("The School Visit"),
        .stateVar = VAR_PETALBURG_SCHOOL_QUEST,
        .stateMode = QUEST_STATE_VAR_NONZERO,
        .stateDone = 4,
        .lockedText = COMPOUND_STRING("Beat Norman first"),
        .doneText = COMPOUND_STRING("DONE"),
        .progressKind = QUEST_PROGRESS_NONE,
    },
    // Petalburg main story: the Woods Path (VAR_PETALBURG_WOODS_QUEST:
    // 0 not offered (locked before the Norman badge), 1 active,
    // 2 lured, 3 thief beaten, 4 done).
    {
        .name = COMPOUND_STRING("The Woods Path"),
        .stateVar = VAR_PETALBURG_WOODS_QUEST,
        .stateMode = QUEST_STATE_VAR_NONZERO,
        .stateDone = 4,
        .lockedText = COMPOUND_STRING("Beat Norman first"),
        .doneText = COMPOUND_STRING("DONE"),
        .progressKind = QUEST_PROGRESS_NONE,
    },
    // Verdanturf main story: the Windmill Dispute
    // (VAR_VERDANTURF_WINDMILL_QUEST: 0 not offered, 1 active,
    // 2 both sides heard, 3 Rusty beaten, 4 lever recovered,
    // 5 verdict given, 6 done, 7 done one-sided, 8 done one-sided).
    {
        .name = COMPOUND_STRING("The Windmill Dispute"),
        .stateVar = VAR_VERDANTURF_WINDMILL_QUEST,
        .stateMode = QUEST_STATE_VAR_NONZERO,
        .stateDone = 6,
        .lockedText = COMPOUND_STRING("Not yet"),
        .doneText = COMPOUND_STRING("DONE"),
        .progressKind = QUEST_PROGRESS_NONE,
    },
    // Verdanturf main story: the Contest Judge
    // (VAR_VERDANTURF_JUDGE_QUEST: 0 not offered, 1 active,
    // 2 met all three, 3 round 1 done, 4 round 2 done,
    // 5 round 3 done, 6 presentations done, 7 winner picked,
    // 8 done right pick, 9 done wrong pick).
    {
        .name = COMPOUND_STRING("The Contest Judge"),
        .stateVar = VAR_VERDANTURF_JUDGE_QUEST,
        .stateMode = QUEST_STATE_VAR_NONZERO,
        .stateDone = 8,
        .lockedText = COMPOUND_STRING("Not yet"),
        .doneText = COMPOUND_STRING("DONE"),
        .progressKind = QUEST_PROGRESS_NONE,
    },
    // Fallarbor main story: the Ash Dig (VAR_FALLARBOR_DIG_QUEST:
    // 0 not offered, 1 active, 2 first fossil dug, 3 deep spot found,
    // 4 Numel beaten, 5 done).
    {
        .name = COMPOUND_STRING("The Ash Dig"),
        .stateVar = VAR_FALLARBOR_DIG_QUEST,
        .stateMode = QUEST_STATE_VAR_NONZERO,
        .stateDone = 5,
        .lockedText = COMPOUND_STRING("Not yet"),
        .doneText = COMPOUND_STRING("DONE"),
        .progressKind = QUEST_PROGRESS_NONE,
    },
    // Fallarbor main story: the Meteor Count (VAR_FALLARBOR_METEOR_QUEST:
    // 0 not offered, 1 active, 2 counted, 3 mismatch found, 4 done).
    // Progress shows meteor bits found (VAR_FALLARBOR_METEOR_COUNT / 5).
    {
        .name = COMPOUND_STRING("The Meteor Count"),
        .stateVar = VAR_FALLARBOR_METEOR_QUEST,
        .stateMode = QUEST_STATE_VAR_NONZERO,
        .stateDone = 4,
        .lockedText = COMPOUND_STRING("Not yet"),
        .doneText = COMPOUND_STRING("DONE"),
        .progressKind = QUEST_PROGRESS_VAR,
        .progressId = VAR_FALLARBOR_METEOR_COUNT,
        .progressTarget = 5,
    },
    // Fortree main story: the Rooftop Garden (VAR_FORTREE_GARDEN_QUEST:
    // 0 not offered, 1 planted, 2 has can, 3 watered,
    // 4 pest out, 5 pest beaten, 6 done).
    {
        .name = COMPOUND_STRING("The Rooftop Garden"),
        .stateVar = VAR_FORTREE_GARDEN_QUEST,
        .stateMode = QUEST_STATE_VAR_NONZERO,
        .stateDone = 6,
        .lockedText = COMPOUND_STRING("Not yet"),
        .doneText = COMPOUND_STRING("DONE"),
        .progressKind = QUEST_PROGRESS_NONE,
    },
    // Fortree main story: the Treehouse Hideout
    // (VAR_FORTREE_HIDEOUT_QUEST: 0 not offered, 1 active,
    // 2 found 1, 3 found 2, 4 done).
    {
        .name = COMPOUND_STRING("The Treehouse Hideout"),
        .stateVar = VAR_FORTREE_HIDEOUT_QUEST,
        .stateMode = QUEST_STATE_VAR_NONZERO,
        .stateDone = 4,
        .lockedText = COMPOUND_STRING("Not yet"),
        .doneText = COMPOUND_STRING("DONE"),
        .progressKind = QUEST_PROGRESS_NONE,
    },
    // Fortree main story: the Treehouse Ledger
    // (VAR_FORTREE_LEDGER_QUEST: 0 not offered (locked before the
    // Winona badge), 1 active, 2 all three asked, 3 Pip confronted,
    // 4 rope found, 5 done).
    {
        .name = COMPOUND_STRING("The Treehouse Ledger"),
        .stateVar = VAR_FORTREE_LEDGER_QUEST,
        .stateMode = QUEST_STATE_VAR_NONZERO,
        .stateDone = 5,
        .lockedText = COMPOUND_STRING("Beat Winona first"),
        .doneText = COMPOUND_STRING("DONE"),
        .progressKind = QUEST_PROGRESS_NONE,
    },
    // Fortree main story: the Nest Thief (VAR_FORTREE_THIEF_QUEST:
    // 0 not offered (locked before the Winona badge), 1 fake egg
    // planted, 2 thief beaten, 3 done).
    {
        .name = COMPOUND_STRING("The Nest Thief"),
        .stateVar = VAR_FORTREE_THIEF_QUEST,
        .stateMode = QUEST_STATE_VAR_NONZERO,
        .stateDone = 3,
        .lockedText = COMPOUND_STRING("Beat Winona first"),
        .doneText = COMPOUND_STRING("DONE"),
        .progressKind = QUEST_PROGRESS_NONE,
    },
    // Lilycove main story: the Art Auction (VAR_LILYCOVE_AUCTION_QUEST:
    // 0 not offered, 1 accepted, 2 painting verified, 3 bid won,
    // 4 Sterling beaten, 5 done).
    {
        .name = COMPOUND_STRING("The Art Auction"),
        .stateVar = VAR_LILYCOVE_AUCTION_QUEST,
        .stateMode = QUEST_STATE_VAR_NONZERO,
        .stateDone = 5,
        .lockedText = COMPOUND_STRING("Not yet"),
        .doneText = COMPOUND_STRING("DONE"),
        .progressKind = QUEST_PROGRESS_NONE,
    },
    // Lilycove main story: the Museum Donation
    // (VAR_LILYCOVE_DONATION_QUEST: 0 not offered, 1 active, 2 done).
    {
        .name = COMPOUND_STRING("The Museum Donation"),
        .stateVar = VAR_LILYCOVE_DONATION_QUEST,
        .stateMode = QUEST_STATE_VAR_NONZERO,
        .stateDone = 2,
        .lockedText = COMPOUND_STRING("Not yet"),
        .doneText = COMPOUND_STRING("DONE"),
        .progressKind = QUEST_PROGRESS_NONE,
    },
    // Mossdeep main story: the Space Centre Tour
    // (VAR_MOSSDEEP_TOUR_QUEST: 0 not offered, 1 active,
    // 2 one stop, 3 two stops, 4 three stops, 5 four stops,
    // 6 guide beaten, 7 done).
    {
        .name = COMPOUND_STRING("The Space Centre Tour"),
        .stateVar = VAR_MOSSDEEP_TOUR_QUEST,
        .stateMode = QUEST_STATE_VAR_NONZERO,
        .stateDone = 7,
        .lockedText = COMPOUND_STRING("Not yet"),
        .doneText = COMPOUND_STRING("DONE"),
        .progressKind = QUEST_PROGRESS_NONE,
    },
    // Mossdeep main story: the Mind Reader (VAR_MOSSDEEP_MIND_QUEST:
    // 0 not offered, 1 active, 2 first round done, 3 done).
    {
        .name = COMPOUND_STRING("The Mind Reader"),
        .stateVar = VAR_MOSSDEEP_MIND_QUEST,
        .stateMode = QUEST_STATE_VAR_NONZERO,
        .stateDone = 3,
        .lockedText = COMPOUND_STRING("Not yet"),
        .doneText = COMPOUND_STRING("DONE"),
        .progressKind = QUEST_PROGRESS_NONE,
    },
    // Mossdeep main story: the White Rock (VAR_MOSSDEEP_ROCK_QUEST:
    // 0 not offered (locked before the Tate and Liza badge), 1 active,
    // 2 tribute given, 3 carving seen, 4 done).
    {
        .name = COMPOUND_STRING("The White Rock"),
        .stateVar = VAR_MOSSDEEP_ROCK_QUEST,
        .stateMode = QUEST_STATE_VAR_NONZERO,
        .stateDone = 4,
        .lockedText = COMPOUND_STRING("Beat Tate and Liza first"),
        .doneText = COMPOUND_STRING("DONE"),
        .progressKind = QUEST_PROGRESS_NONE,
    },
    // Mossdeep main story: the Restricted Floor
    // (VAR_MOSSDEEP_FLOOR_QUEST: 0 not offered (locked before the
    // Tate and Liza badge), 1 active, 2 manifest read,
    // 3 agent beaten, 4 reported, 5 done).
    {
        .name = COMPOUND_STRING("The Restricted Floor"),
        .stateVar = VAR_MOSSDEEP_FLOOR_QUEST,
        .stateMode = QUEST_STATE_VAR_NONZERO,
        .stateDone = 5,
        .lockedText = COMPOUND_STRING("Beat Tate and Liza first"),
        .doneText = COMPOUND_STRING("DONE"),
        .progressKind = QUEST_PROGRESS_NONE,
    },
    // Sootopolis main story: the Dive (VAR_SOOTOPOLIS_DIVE_QUEST:
    // 0 not offered, 1 searching, 2 one spot, 3 two spots,
    // 4 ring found, 5 done). Gated on the post-Rayquaza city state,
    // not a badge.
    {
        .name = COMPOUND_STRING("The Dive"),
        .stateVar = VAR_SOOTOPOLIS_DIVE_QUEST,
        .stateMode = QUEST_STATE_VAR_NONZERO,
        .stateDone = 5,
        .lockedText = COMPOUND_STRING("Not yet"),
        .doneText = COMPOUND_STRING("DONE"),
        .progressKind = QUEST_PROGRESS_NONE,
    },
    // Sootopolis main story: the Bake-Off (VAR_SOOTOPOLIS_BAKE_QUEST:
    // 0 not offered, 1 gathering, 2 dish cooked, 3 Bruno beaten,
    // 4 done). Gated on the post-Rayquaza city state, not a badge.
    {
        .name = COMPOUND_STRING("The Bake-Off"),
        .stateVar = VAR_SOOTOPOLIS_BAKE_QUEST,
        .stateMode = QUEST_STATE_VAR_NONZERO,
        .stateDone = 4,
        .lockedText = COMPOUND_STRING("Not yet"),
        .doneText = COMPOUND_STRING("DONE"),
        .progressKind = QUEST_PROGRESS_NONE,
    },
    // Sootopolis main story: the Young Diver
    // (VAR_SOOTOPOLIS_SPONSOR_QUEST: 0 not offered (locked before the
    // Wallace badge), 1 active, 2 egg given, 3 hatched, 4 done).
    {
        .name = COMPOUND_STRING("The Young Diver"),
        .stateVar = VAR_SOOTOPOLIS_SPONSOR_QUEST,
        .stateMode = QUEST_STATE_VAR_NONZERO,
        .stateDone = 4,
        .lockedText = COMPOUND_STRING("Beat Wallace first"),
        .doneText = COMPOUND_STRING("DONE"),
        .progressKind = QUEST_PROGRESS_NONE,
    },
    // Sootopolis main story: the Cave Watcher
    // (VAR_SOOTOPOLIS_WATCHER_QUEST: 0 not offered (locked before the
    // Wallace badge), 1 active, 2 cave asked, 3 pocket asked,
    // 4 cracked, 5 grunt beaten, 6 done).
    {
        .name = COMPOUND_STRING("The Cave Watcher"),
        .stateVar = VAR_SOOTOPOLIS_WATCHER_QUEST,
        .stateMode = QUEST_STATE_VAR_NONZERO,
        .stateDone = 6,
        .lockedText = COMPOUND_STRING("Beat Wallace first"),
        .doneText = COMPOUND_STRING("DONE"),
        .progressKind = QUEST_PROGRESS_NONE,
    },
    // Pacifidlog main story: the Drifting Bottle
    // (VAR_PACIFIDLOG_BOTTLE_QUEST: 0 not offered, 1 reply written,
    // 2 done).
    {
        .name = COMPOUND_STRING("The Drifting Bottle"),
        .stateVar = VAR_PACIFIDLOG_BOTTLE_QUEST,
        .stateMode = QUEST_STATE_VAR_NONZERO,
        .stateDone = 2,
        .lockedText = COMPOUND_STRING("Not yet"),
        .doneText = COMPOUND_STRING("DONE"),
        .progressKind = QUEST_PROGRESS_NONE,
    },
    // Pacifidlog main story: the Beached Wailmer
    // (VAR_PACIFIDLOG_WAILMER_QUEST: 0 not offered, 1 active,
    // 2 coaxed, 3 done).
    {
        .name = COMPOUND_STRING("The Beached Wailmer"),
        .stateVar = VAR_PACIFIDLOG_WAILMER_QUEST,
        .stateMode = QUEST_STATE_VAR_NONZERO,
        .stateDone = 3,
        .lockedText = COMPOUND_STRING("Not yet"),
        .doneText = COMPOUND_STRING("DONE"),
        .progressKind = QUEST_PROGRESS_NONE,
    },
    // Ever Grande main story: the Veteran's Trial
    // (VAR_EVERGRANDE_TRIAL_QUEST: 0 not offered (locked before the
    // Wallace badge), 1 active, 2 done).
    {
        .name = COMPOUND_STRING("The Veteran's Trial"),
        .stateVar = VAR_EVERGRANDE_TRIAL_QUEST,
        .stateMode = QUEST_STATE_VAR_NONZERO,
        .stateDone = 2,
        .lockedText = COMPOUND_STRING("Beat Wallace first"),
        .doneText = COMPOUND_STRING("DONE"),
        .progressKind = QUEST_PROGRESS_NONE,
    },
    // Ever Grande main story: the Guest Book
    // (VAR_EVERGRANDE_GUESTBOOK_QUEST: 0 not offered (locked before
    // the Wallace badge), 1 active, 2 done).
    {
        .name = COMPOUND_STRING("The Guest Book"),
        .stateVar = VAR_EVERGRANDE_GUESTBOOK_QUEST,
        .stateMode = QUEST_STATE_VAR_NONZERO,
        .stateDone = 2,
        .lockedText = COMPOUND_STRING("Beat Wallace first"),
        .doneText = COMPOUND_STRING("DONE"),
        .progressKind = QUEST_PROGRESS_NONE,
    },
};

#define QUEST_LOG_COUNT (ARRAY_COUNT(sQuestLogEntries))

static const struct WindowTemplate sQuestLogWindowTemplate =
{
    .bg = 0,
    .tilemapLeft = 1,
    .tilemapTop = 1,
    .width = 28,
    .height = 18,
    .paletteNum = 15,
    .baseBlock = 1,
};

static EWRAM_DATA u8 sQuestLogRowText[QUEST_LOG_COUNT][QUEST_LOG_ROW_LENGTH];
static EWRAM_DATA struct ListMenuItem sQuestLogItems[QUEST_LOG_COUNT];

static void Task_QuestLogInput(u8 taskId);

// Slayer row name: "Slay <SPECIES>" while a task is active, otherwise
// "Slayer (<N> done)" so the total tasks completed stays visible.
static u8 *QuestLog_SlayerName(u8 *dest)
{
    u16 species = VarGet(VAR_SLAYER_TASK);
    if (species == SPECIES_NONE)
    {
        dest = StringCopy(dest, COMPOUND_STRING("Slayer ("));
        dest = ConvertIntToDecimalStringN(dest, VarGet(VAR_SLAYER_TASK_COMPLETED), STR_CONV_MODE_LEFT_ALIGN, 2);
        dest = StringCopy(dest, COMPOUND_STRING(" done)"));
    }
    else
    {
        dest = StringCopy(dest, COMPOUND_STRING("Slay "));
        dest = StringCopy(dest, GetSpeciesName(species));
    }
    return dest;
}

// Count of an item in the bag, capped at the target (CheckBagHasItem only
// answers "at least N", so probe downwards from the target).
static u16 QuestLog_GetBagCount(u16 itemId, u16 target)
{
    u16 count;
    for (count = target; count > 0; count--)
    {
        if (CheckBagHasItem(itemId, count))
            return count;
    }
    return 0;
}

static u16 QuestLog_GetTarget(const struct QuestLogEntry *entry)
{
    u16 value;
    if (entry->progressTierVar == 0)
        return entry->progressTarget;
    value = VarGet(entry->progressTierVar);
    if (value < entry->progressTierThresholds[0])
        return entry->progressTierTargets[0];
    if (value < entry->progressTierThresholds[1])
        return entry->progressTierTargets[1];
    return entry->progressTierTargets[2];
}

static u16 QuestLog_GetProgress(const struct QuestLogEntry *entry)
{
    switch (entry->progressKind)
    {
    case QUEST_PROGRESS_BAG_ITEM:
        return QuestLog_GetBagCount(entry->progressId, QuestLog_GetTarget(entry));
    case QUEST_PROGRESS_EGG:
        gSpecialVar_0x8004 = entry->progressId;
        return CheckPartyHasSpeciesEgg() ? 1 : 0;
    case QUEST_PROGRESS_VAR:
        return VarGet(entry->progressId);
    default:
        return 0;
    }
}

// Build one row: name + status suffix ("have/target", "DONE", "Not yet").
static void QuestLog_BuildRow(u8 index, u8 *dest)
{
    const struct QuestLogEntry *entry = &sQuestLogEntries[index];
    u8 *ptr = dest;
    u16 state = 0;
    bool8 isDone = FALSE;
    bool8 isActive = FALSE;

    if (entry->stateMode == QUEST_STATE_FLAG_SET)
        state = FlagGet(entry->stateVar) ? 1 : 0;
    else if (entry->stateMode != QUEST_STATE_ALWAYS)
        state = VarGet(entry->stateVar);

    if (entry->stateDone != 0 && entry->stateMode != QUEST_STATE_FLAG_SET && state >= entry->stateDone)
        isDone = TRUE;
    else if (entry->stateMode == QUEST_STATE_ALWAYS)
        isActive = TRUE;
    else if (entry->stateMode == QUEST_STATE_VAR_EQUALS)
        isActive = (state == entry->stateActive);
    else if (entry->stateMode == QUEST_STATE_VAR_NONZERO)
        isActive = (state != 0);
    else if (entry->stateMode == QUEST_STATE_FLAG_SET)
        isActive = (state != 0);

    if (entry->nameFunc != NULL)
        ptr = entry->nameFunc(ptr);
    else
        ptr = StringCopy(ptr, entry->name);

    if (isDone)
    {
        ptr = StringCopy(ptr, COMPOUND_STRING(" "));
        ptr = StringCopy(ptr, entry->doneText);
    }
    else if (isActive)
    {
        if (entry->progressKind != QUEST_PROGRESS_NONE)
        {
            ptr = StringCopy(ptr, COMPOUND_STRING(" "));
            ptr = ConvertIntToDecimalStringN(ptr, QuestLog_GetProgress(entry), STR_CONV_MODE_LEFT_ALIGN, 2);
            ptr = StringCopy(ptr, COMPOUND_STRING("/"));
            ptr = ConvertIntToDecimalStringN(ptr, QuestLog_GetTarget(entry), STR_CONV_MODE_LEFT_ALIGN, 2);
        }
    }
    else if (entry->lockedText[0] != EOS)
    {
        ptr = StringCopy(ptr, COMPOUND_STRING(" "));
        ptr = StringCopy(ptr, entry->lockedText);
    }
}

static void QuestLog_BuildRows(void)
{
    u8 i;
    for (i = 0; i < QUEST_LOG_COUNT; i++)
    {
        QuestLog_BuildRow(i, sQuestLogRowText[i]);
        sQuestLogItems[i].name = sQuestLogRowText[i];
        sQuestLogItems[i].id = i;
    }
}

void QuestLog_Show(void)
{
    struct ListMenuTemplate menuTemplate = {0};
    u8 windowId;
    u8 menuTaskId;
    u8 inputTaskId;

    HideMapNamePopUpWindow();
    LoadMessageBoxAndBorderGfx();
    windowId = AddWindow(&sQuestLogWindowTemplate);
    DrawStdWindowFrame(windowId, FALSE);
    CopyWindowToVram(windowId, COPYWIN_GFX);

    QuestLog_BuildRows();

    menuTemplate.items = sQuestLogItems;
    menuTemplate.moveCursorFunc = ListMenuDefaultCursorMoveFunc;
    menuTemplate.itemPrintFunc = NULL;
    menuTemplate.totalItems = QUEST_LOG_COUNT;
    menuTemplate.maxShowed = QUEST_LOG_MAX_SHOWED;
    menuTemplate.windowId = windowId;
    menuTemplate.header_X = 0;
    menuTemplate.item_X = 8;
    menuTemplate.cursor_X = 0;
    menuTemplate.upText_Y = 1;
    menuTemplate.cursorPal = 2;
    menuTemplate.fillValue = 1;
    menuTemplate.cursorShadowPal = 3;
    menuTemplate.lettersSpacing = 1;
    menuTemplate.itemVerticalPadding = 0;
    menuTemplate.scrollMultiple = LIST_NO_MULTIPLE_SCROLL;
    menuTemplate.fontId = FONT_NORMAL;
    menuTemplate.cursorKind = 0;
    menuTaskId = ListMenuInit(&menuTemplate, 0, 0);

    inputTaskId = CreateTask(Task_QuestLogInput, 3);
    gTasks[inputTaskId].tMenuTaskId = menuTaskId;
    gTasks[inputTaskId].tWindowId = windowId;

    CopyWindowToVram(windowId, COPYWIN_FULL);
}

static void Task_QuestLogInput(u8 taskId)
{
    s32 input = ListMenu_ProcessInput(gTasks[taskId].tMenuTaskId);

    // Read-only log: A on a row does nothing. B closes the log and
    // reopens the Start menu, like the Bag does.
    if (input == LIST_CANCEL)
    {
        PlaySE(SE_SELECT);
        DestroyListMenuTask(gTasks[taskId].tMenuTaskId, NULL, NULL);
        ClearStdWindowAndFrame(gTasks[taskId].tWindowId, TRUE);
        RemoveWindow(gTasks[taskId].tWindowId);
        ShowStartMenu();
        DestroyTask(taskId);
    }
}
