#ifndef GUARD_QUEST_LOG_H
#define GUARD_QUEST_LOG_H

// Quest Log — the Start menu "QUESTS" entry.
//
// Read-only list of the hack's quests. Selecting a row does nothing;
// quests are still accepted and handed in by talking to the NPCs.
// The log only reads quest state (vars / flags / bag / party) and
// displays it. It never changes any quest state, reward or dialogue.
//
// ---------------------------------------------------------------------------
// HOW TO ADD A QUEST (data-driven — one table entry, no screen/menu code):
// ---------------------------------------------------------------------------
// 1. Open src/quest_log.c and find sQuestLogEntries.
// 2. Add ONE entry to that table (and nothing else — QUEST_LOG_COUNT is
//    computed from the table, and the list scrolls on its own if it grows
//    past 8 rows).
// 3. Fill in the fields:
//
//    .name           Short row name, e.g. "Deliver Fire Shards".
//                    Set to NULL and use .nameFunc instead only if the
//                    name itself changes (e.g. the slayer's target
//                    species — see QuestLog_SlayerName).
//    .nameFunc       Optional. Builds the row name into dest and returns
//                    dest. NULL for a static name.
//    .stateVar       Var (or flag id) holding the quest's state.
//                    0 when the quest has no state (always available).
//    .stateMode      How to read .stateVar:
//                      QUEST_STATE_ALWAYS      always active (repeatable
//                                              fetch quests, e.g. the
//                                              area shard quests).
//                      QUEST_STATE_VAR_EQUALS  active when
//                                              VarGet(stateVar) == .stateActive.
//                      QUEST_STATE_VAR_NONZERO active when
//                                              VarGet(stateVar) != 0.
//                      QUEST_STATE_FLAG_SET    active when
//                                              FlagGet(stateVar) == TRUE
//                                              (.stateVar holds a flag id).
//    .stateActive    Value meaning "in progress" (VAR_EQUALS mode only).
//    .stateDone      0 = never done (repeatable). Otherwise the quest is
//                    done when VarGet(stateVar) >= .stateDone
//                    (e.g. delivery Q1 is done once the state var
//                    reaches 2). Not used with FLAG_SET mode.
//    .lockedText     Shown when the quest is neither active nor done,
//                    e.g. "Not yet". "" when nothing should show.
//    .doneText       Shown when done, e.g. "DONE".
//    .progressKind   How to read progress:
//                      QUEST_PROGRESS_NONE     no numbers.
//                      QUEST_PROGRESS_BAG_ITEM progress = how many of
//                                              .progressId (an item) are
//                                              in the bag.
//                      QUEST_PROGRESS_EGG      progress = 0/1, whether
//                                              the party holds an egg of
//                                              .progressId (a species).
//                      QUEST_PROGRESS_VAR      progress =
//                                              VarGet(.progressId).
//    .progressId     Item id / species id / var id (see .progressKind).
//    .progressTarget Fixed target count (ignored when tiered).
//    .progressTierVar  0 = fixed target. Otherwise the target is tiered:
//                    the target is .progressTierTargets[0] while
//                    VarGet(.progressTierVar) < .progressTierThresholds[0],
//                    .progressTierTargets[1] while it is <
//                    .progressTierThresholds[1], and
//                    .progressTierTargets[2] after that
//                    (e.g. the slayer tiers 25 / 40 / 50 by tasks done).
//    .progressTierThresholds  Cutoffs for the tiered target (see above).
//    .progressTierTargets    Target per tier (see above).
//
// WORKED EXAMPLE — a future quest: the hub crafter wants 1 Rare Token.
// (Assumes a new var VAR_CRAFTER_QUEST_STATE, 0 = not offered,
//  1 = accepted, 2 = done, and a new item check; the NPC script itself
//  is separate — the log only displays it.)
//
//    {
//        .name = "Give Rare Token",
//        .stateVar = VAR_CRAFTER_QUEST_STATE,
//        .stateMode = QUEST_STATE_VAR_EQUALS,
//        .stateActive = 1,
//        .stateDone = 2,
//        .lockedText = COMPOUND_STRING("Not yet"),
//        .doneText = COMPOUND_STRING("DONE"),
//        .progressKind = QUEST_PROGRESS_BAG_ITEM,
//        .progressId = ITEM_RARE_TOKEN,
//        .progressTarget = 1,
//    },
//
// That is the whole change: one entry, no new functions, no edits to the
// list screen, the Start menu, or the rendering code.

void QuestLog_Show(void);

#endif // GUARD_QUEST_LOG_H
