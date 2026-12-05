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
