#include "global.h"
#include "gacha_menu.h"
#include "event_data.h"
#include "item.h"
#include "list_menu.h"
#include "map_name_popup.h"
#include "menu.h"
#include "pokedex.h"
#include "pokemon.h"
#include "random.h"
#include "script.h"
#include "script_pokemon_util.h"
#include "sound.h"
#include "sprite.h"
#include "string_util.h"
#include "task.h"
#include "text.h"
#include "text_window.h"
#include "window.h"
#include "constants/items.h"
#include "constants/pokedex.h"
#include "constants/songs.h"
#include "constants/species.h"

// Gacha pull menu — one shared screen for every gacha machine.
// Quest-log pattern (ListMenu + input task), opened from a map script via
// the waitstate=1 special ShowGachaMenu, so on close it must NOT call
// ShowStartMenu() — it just cleans up and calls ScriptContext_Enable()
// to resume the script.
//
// Layout (two windows, bag pattern — a header window on top, a list
// window below it. The ListMenu's upText_Y is a 4-bit bit-field
// (include/list_menu.h), so it holds 0-15 only: the old single-window
// layout needed upText_Y 48 for the main menu and 16 for the lists,
// which truncated to 0 and printed the items over the header text.
// Splitting the header out keeps upText_Y at 1, quest-log style.
//   Main menu:    header 28x8 at (1,1) — title / TOKENS / POOL / status —
//                 list 28x10 at (1,9), 5 rows. 1+8+10 = 19 of 20 tiles.
//   Results/pool: header 28x2 at (1,1) — title only (bag tab style) —
//                 list 28x16 at (1,3), 8 rows. 1+2+16 = 19 of 20 tiles.
//   Capsule/star icon top-right of the header area on main/results.

#define GACHA_MENU_MAX_SHOWED_MAIN 5
#define GACHA_MENU_MAX_SHOWED_LIST 8
#define GACHA_MENU_MAX_PULLS 10
#define GACHA_MENU_MAX_POOL 27
#define GACHA_MENU_ROW_LENGTH 32
#define GACHA_MENU_POOL_ROW_LENGTH 16
#define GACHA_MENU_TOKEN_CAP 99

#define GACHA_MENU_HEADER_Y_TITLE 2
#define GACHA_MENU_HEADER_Y_TOKENS 18
#define GACHA_MENU_HEADER_Y_POOL 34
#define GACHA_MENU_UPTEXT_Y 1
#define GACHA_MENU_STATUS_Y 50
#define GACHA_MENU_HEADER_X 8

// Icon sprite: header window sits at tile (1,1) = pixel (8,8), 28 tiles
// wide, so the top-right corner of the window is screen x=232. Icon
// top-left at (208,12) -> centre (216,20). 16x16 sprite, priority 1
// like the bag item icons (window interior tiles are transparent, so
// it shows). On the results/pool screens the header is only 2 tall,
// so the icon's bottom 4px overlap the list window's top frame edge —
// over empty space (list rows never reach x=208), same as the old
// single-window layout where it overlapped the frame's top row.
#define GACHA_MENU_ICON_X 216
#define GACHA_MENU_ICON_Y 20

enum GachaMenuScreen
{
    GACHA_SCREEN_MAIN,
    GACHA_SCREEN_RESULTS,
    GACHA_SCREEN_POOL,
};

enum GachaMenuMainItem
{
    GACHA_MAIN_PULL_X1,
    GACHA_MAIN_PULL_X5,
    GACHA_MAIN_PULL_X10,
    GACHA_MAIN_VIEW_POOL,
    GACHA_MAIN_LEAVE,
    GACHA_MAIN_COUNT,
};

// Local sprite tags. Freed again on close, so no clash with anything
// else loaded at the time.
enum
{
    GFXTAG_GACHA_CAPSULE = 0x1000,
    GFXTAG_GACHA_STAR,
    PALTAG_GACHA_CAPSULE = 0x1000,
    PALTAG_GACHA_STAR,
};

struct GachaPoolDef
{
    const u8 *title;
    const u8 *poolTitle;
    u16 tokenItem;
    u8 count;
    const u16 *species;
};

struct GachaPullResult
{
    u16 species;
    bool8 toPC;
    bool8 isNew;
};

static const u16 sGachaPool_Starters[] =
{
    SPECIES_BULBASAUR, SPECIES_CHARMANDER, SPECIES_SQUIRTLE,
    SPECIES_CHIKORITA, SPECIES_CYNDAQUIL, SPECIES_TOTODILE,
    SPECIES_TREECKO, SPECIES_TORCHIC, SPECIES_MUDKIP,
    SPECIES_TURTWIG, SPECIES_CHIMCHAR, SPECIES_PIPLUP,
    SPECIES_SNIVY, SPECIES_TEPIG, SPECIES_OSHAWOTT,
    SPECIES_CHESPIN, SPECIES_FENNEKIN, SPECIES_FROAKIE,
    SPECIES_ROWLET, SPECIES_LITTEN, SPECIES_POPPLIO,
    SPECIES_GROOKEY, SPECIES_SCORBUNNY, SPECIES_SOBBLE,
    SPECIES_SPRIGATITO, SPECIES_FUECOCO, SPECIES_QUAXLY,
};

static const u16 sGachaPool_Common[] =
{
    SPECIES_ZIGZAGOON, SPECIES_WURMPLE, SPECIES_POOCHYENA,
    SPECIES_TAILLOW, SPECIES_WINGULL, SPECIES_LOTAD,
    SPECIES_RATTATA, SPECIES_PIDGEY, SPECIES_CATERPIE,
    SPECIES_WEEDLE, SPECIES_SPEAROW, SPECIES_SENTRET,
    SPECIES_HOOTHOOT, SPECIES_LEDYBA, SPECIES_SPINARAK,
    SPECIES_MARILL, SPECIES_WOOPER, SPECIES_BIDOOF,
    SPECIES_STARLY, SPECIES_SHINX, SPECIES_KRICKETOT,
    SPECIES_BUNNELBY, SPECIES_SKWOVET, SPECIES_ROOKIDEE,
};

static const u16 sGachaPool_Uncommon[] =
{
    SPECIES_RATICATE, SPECIES_FEAROW, SPECIES_FURRET,
    SPECIES_NOCTOWL, SPECIES_QUAGSIRE, SPECIES_BIBAREL,
    SPECIES_STARAPTOR, SPECIES_FLOATZEL, SPECIES_AMBIPOM,
    SPECIES_MISMAGIUS, SPECIES_TOXICROAK, SPECIES_SCOLIPEDE,
    SPECIES_DARMANITAN, SPECIES_TALONFLAME, SPECIES_LYCANROC,
};

static const u16 sGachaPool_Rare[] =
{
    SPECIES_DRAPION, SPECIES_LEAVANNY, SPECIES_KROOKODILE,
    SPECIES_ROSERADE, SPECIES_WEAVILE, SPECIES_GLISCOR,
    SPECIES_TOGEKISS, SPECIES_ELECTIVIRE, SPECIES_MAGMORTAR,
    SPECIES_HAXORUS,
};

static const u16 sGachaPool_UltraRare[] =
{
    SPECIES_DRAGONITE, SPECIES_TYRANITAR, SPECIES_SALAMENCE,
    SPECIES_METAGROSS, SPECIES_GARCHOMP, SPECIES_HYDREIGON,
    SPECIES_GOODRA, SPECIES_DRAGAPULT,
};

static const struct GachaPoolDef sGachaPools[GACHA_POOL_COUNT] =
{
    [GACHA_POOL_STARTERS] =
    {
        .title = COMPOUND_STRING("STARTER GACHA"),
        .poolTitle = COMPOUND_STRING("STARTER POOL"),
        .tokenItem = ITEM_COMMON_TOKEN,
        .count = ARRAY_COUNT(sGachaPool_Starters),
        .species = sGachaPool_Starters,
    },
    [GACHA_POOL_COMMON] =
    {
        .title = COMPOUND_STRING("COMMON GACHA"),
        .poolTitle = COMPOUND_STRING("COMMON POOL"),
        .tokenItem = ITEM_COMMON_TOKEN,
        .count = ARRAY_COUNT(sGachaPool_Common),
        .species = sGachaPool_Common,
    },
    [GACHA_POOL_UNCOMMON] =
    {
        .title = COMPOUND_STRING("UNCOMMON GACHA"),
        .poolTitle = COMPOUND_STRING("UNCOMMON POOL"),
        .tokenItem = ITEM_UNCOMMON_TOKEN,
        .count = ARRAY_COUNT(sGachaPool_Uncommon),
        .species = sGachaPool_Uncommon,
    },
    [GACHA_POOL_RARE] =
    {
        .title = COMPOUND_STRING("RARE GACHA"),
        .poolTitle = COMPOUND_STRING("RARE POOL"),
        .tokenItem = ITEM_RARE_TOKEN,
        .count = ARRAY_COUNT(sGachaPool_Rare),
        .species = sGachaPool_Rare,
    },
    [GACHA_POOL_ULTRA_RARE] =
    {
        .title = COMPOUND_STRING("ULTRA-RARE GACHA"),
        .poolTitle = COMPOUND_STRING("ULTRA-RARE POOL"),
        .tokenItem = ITEM_ULTRA_RARE_TOKEN,
        .count = ARRAY_COUNT(sGachaPool_UltraRare),
        .species = sGachaPool_UltraRare,
    },
};

static const struct ListMenuItem sGachaMainItems[GACHA_MAIN_COUNT] =
{
    [GACHA_MAIN_PULL_X1] = {COMPOUND_STRING("PULL x1"), GACHA_MAIN_PULL_X1},
    [GACHA_MAIN_PULL_X5] = {COMPOUND_STRING("PULL x5"), GACHA_MAIN_PULL_X5},
    [GACHA_MAIN_PULL_X10] = {COMPOUND_STRING("PULL x10"), GACHA_MAIN_PULL_X10},
    [GACHA_MAIN_VIEW_POOL] = {COMPOUND_STRING("VIEW POOL"), GACHA_MAIN_VIEW_POOL},
    [GACHA_MAIN_LEAVE] = {COMPOUND_STRING("LEAVE"), GACHA_MAIN_LEAVE},
};

// Main screen: header 28x8 at (1,1) holds all four header lines
// (title y=2, TOKENS y=18, POOL y=34, status y=50 — glyphs end at
// y=62, inside the 64px window); list 28x10 at (1,9) holds the 5
// rows (last row y=65, glyphs end at y=77, inside the 80px window).
// A 4-tall header cannot hold these lines: the glyph renderer clamps
// to the window height (CopyGlyphToVRAM, src/text.c), so POOL (y=34)
// and the status line (y=50) would draw nothing at all in 32px.
// Results/pool screens: header 28x2 at (1,1) holds just the title
// (bag tab style); list 28x16 at (1,3) holds the 8 rows (last row
// y=113, glyphs end at y=125, inside the 128px window).
// Window tile blocks: window tile auto-allocation is OFF in this
// fork (gWindowTileAutoAllocEnabled is never set), so AddWindow uses
// the template's baseBlock verbatim. The header and list windows are
// alive at the same time, so their baseBlocks MUST NOT overlap —
// all four templates used to share baseBlock 1, so both windows
// loaded their tile data at the same VRAM tiles and rendered on top
// of each other (two menus overlapping). Each layout totals 504
// tiles, the same footprint as the quest log's single 28x18 window:
//   Main: header 28x8 = 224 tiles (1-224), list 28x10 = 280 (225-504)
//   List: header 28x2 = 56 tiles (1-56), list 28x16 = 448 (57-504)
// Both stay clear of the dialogue window (0x200) and std border
// (0x214). Only one layout is alive at a time, so the two layouts
// may reuse the same range.
static const struct WindowTemplate sGachaMenuHeaderWindowTemplate_Main =
{
    .bg = 0,
    .tilemapLeft = 1,
    .tilemapTop = 1,
    .width = 28,
    .height = 8,
    .paletteNum = 15,
    .baseBlock = 1,
};

static const struct WindowTemplate sGachaMenuListWindowTemplate_Main =
{
    .bg = 0,
    .tilemapLeft = 1,
    .tilemapTop = 9,
    .width = 28,
    .height = 10,
    .paletteNum = 15,
    .baseBlock = 225,
};

static const struct WindowTemplate sGachaMenuHeaderWindowTemplate_List =
{
    .bg = 0,
    .tilemapLeft = 1,
    .tilemapTop = 1,
    .width = 28,
    .height = 2,
    .paletteNum = 15,
    .baseBlock = 1,
};

static const struct WindowTemplate sGachaMenuListWindowTemplate_List =
{
    .bg = 0,
    .tilemapLeft = 1,
    .tilemapTop = 3,
    .width = 28,
    .height = 16,
    .paletteNum = 15,
    .baseBlock = 57,
};

// Menu icons (16x16, mode P, palette index 0 magenta = transparent).
// PNGs live at graphics/interface/gacha_capsule.png and
// graphics/interface/gacha_star.png — Brodie drops the PNGs in; the
// .pal files are text and already in the repo.
static const u8 sGachaCapsule_Gfx[] = INCGFX_U8("graphics/interface/gacha_capsule.png", ".4bpp");
static const u16 sGachaCapsule_Pal[] = INCGFX_U16("graphics/interface/gacha_capsule.pal", ".gbapal");
static const u8 sGachaStar_Gfx[] = INCGFX_U8("graphics/interface/gacha_star.png", ".4bpp");
static const u16 sGachaStar_Pal[] = INCGFX_U16("graphics/interface/gacha_star.pal", ".gbapal");

static const struct SpriteSheet sSpriteSheet_GachaCapsule =
{
    .data = sGachaCapsule_Gfx,
    .size = sizeof(sGachaCapsule_Gfx),
    .tag = GFXTAG_GACHA_CAPSULE,
};

static const struct SpritePalette sSpritePalette_GachaCapsule =
{
    .data = sGachaCapsule_Pal,
    .tag = PALTAG_GACHA_CAPSULE,
};

static const struct SpriteSheet sSpriteSheet_GachaStar =
{
    .data = sGachaStar_Gfx,
    .size = sizeof(sGachaStar_Gfx),
    .tag = GFXTAG_GACHA_STAR,
};

static const struct SpritePalette sSpritePalette_GachaStar =
{
    .data = sGachaStar_Pal,
    .tag = PALTAG_GACHA_STAR,
};

static const struct OamData sOamData_GachaIcon =
{
    .y = 0,
    .affineMode = ST_OAM_AFFINE_OFF,
    .objMode = ST_OAM_OBJ_NORMAL,
    .mosaic = FALSE,
    .bpp = ST_OAM_4BPP,
    .shape = SPRITE_SHAPE(16x16),
    .x = 0,
    .matrixNum = 0,
    .size = SPRITE_SIZE(16x16),
    .tileNum = 0,
    .priority = 1,
    .paletteNum = 0,
    .affineParam = 0,
};

static const union AnimCmd sAnim_GachaIcon[] =
{
    ANIMCMD_FRAME(0, 0),
    ANIMCMD_END,
};

static const union AnimCmd *const sAnims_GachaIcon[] =
{
    sAnim_GachaIcon,
};

static const struct SpriteTemplate sSpriteTemplate_GachaCapsule =
{
    .tileTag = GFXTAG_GACHA_CAPSULE,
    .paletteTag = PALTAG_GACHA_CAPSULE,
    .oam = &sOamData_GachaIcon,
    .anims = sAnims_GachaIcon,
};

static const struct SpriteTemplate sSpriteTemplate_GachaStar =
{
    .tileTag = GFXTAG_GACHA_STAR,
    .paletteTag = PALTAG_GACHA_STAR,
    .oam = &sOamData_GachaIcon,
    .anims = sAnims_GachaIcon,
};

static EWRAM_DATA struct
{
    u8 poolId;
    u8 screen;
    u8 menuTaskId;
    u8 headerWindowId;
    u8 listWindowId;
    u8 iconSpriteId;
    u8 resultCount;
    bool8 pulledAny;
    bool8 windowActive;
    u8 statusText[GACHA_MENU_ROW_LENGTH];
    u8 headerText[GACHA_MENU_ROW_LENGTH];
    u8 poolText[GACHA_MENU_ROW_LENGTH];
    struct GachaPullResult results[GACHA_MENU_MAX_PULLS];
    u8 resultRowText[GACHA_MENU_MAX_PULLS][GACHA_MENU_ROW_LENGTH];
    struct ListMenuItem resultItems[GACHA_MENU_MAX_PULLS];
    u8 poolRowText[GACHA_MENU_MAX_POOL][GACHA_MENU_POOL_ROW_LENGTH];
    struct ListMenuItem poolItems[GACHA_MENU_MAX_POOL];
} sGachaMenu;

static void Task_GachaMenuInput(u8 taskId);
static void GachaMenu_ShowMain(u8 selectedRow);
static void GachaMenu_ShowResults(void);
static void GachaMenu_ShowPool(void);

// Count of an item in the bag, capped (CheckBagHasItem only answers
// "at least N", so probe downwards from the cap — same as the quest log).
static u16 GachaMenu_GetTokenCount(void)
{
    u16 count;
    u16 tokenItem = sGachaPools[sGachaMenu.poolId].tokenItem;
    for (count = GACHA_MENU_TOKEN_CAP; count > 0; count--)
    {
        if (CheckBagHasItem(tokenItem, count))
            return count;
    }
    return 0;
}

static void GachaMenu_CreateIcon(const struct SpriteSheet *sheet, const struct SpritePalette *palette, const struct SpriteTemplate *template)
{
    FreeSpriteTilesByTag(sheet->tag);
    FreeSpritePaletteByTag(palette->tag);
    LoadSpriteSheet(sheet);
    LoadSpritePalette(palette);
    sGachaMenu.iconSpriteId = CreateSprite(template, GACHA_MENU_ICON_X, GACHA_MENU_ICON_Y, 0);
}

static void GachaMenu_DestroyIcon(void)
{
    if (sGachaMenu.iconSpriteId != SPRITE_NONE)
    {
        DestroySpriteAndFreeResources(&gSprites[sGachaMenu.iconSpriteId]);
        sGachaMenu.iconSpriteId = SPRITE_NONE;
    }
}

static void GachaMenu_DestroyCurrentScreen(void)
{
    if (sGachaMenu.windowActive)
    {
        DestroyListMenuTask(sGachaMenu.menuTaskId, NULL, NULL);
        ClearStdWindowAndFrame(sGachaMenu.headerWindowId, TRUE);
        RemoveWindow(sGachaMenu.headerWindowId);
        ClearStdWindowAndFrame(sGachaMenu.listWindowId, TRUE);
        RemoveWindow(sGachaMenu.listWindowId);
        sGachaMenu.windowActive = FALSE;
    }
    GachaMenu_DestroyIcon();
}

static void GachaMenu_CreateWindows(const struct WindowTemplate *headerTemplate, const struct WindowTemplate *listTemplate)
{
    sGachaMenu.headerWindowId = AddWindow(headerTemplate);
    DrawStdWindowFrame(sGachaMenu.headerWindowId, FALSE);
    CopyWindowToVram(sGachaMenu.headerWindowId, COPYWIN_GFX);
    sGachaMenu.listWindowId = AddWindow(listTemplate);
    DrawStdWindowFrame(sGachaMenu.listWindowId, FALSE);
    CopyWindowToVram(sGachaMenu.listWindowId, COPYWIN_GFX);
    sGachaMenu.windowActive = TRUE;
}

static void GachaMenu_PrintHeader(u8 windowId, const u8 *title)
{
    AddTextPrinterParameterized(windowId, FONT_NORMAL, title, GACHA_MENU_HEADER_X, GACHA_MENU_HEADER_Y_TITLE, TEXT_SKIP_DRAW, NULL);
}

static u8 GachaMenu_InitListMenu(u8 windowId, struct ListMenuItem *items, u8 totalItems, u8 maxShowed, u8 upText_Y, u8 selectedRow)
{
    struct ListMenuTemplate menuTemplate = {0};

    menuTemplate.items = items;
    menuTemplate.moveCursorFunc = ListMenuDefaultCursorMoveFunc;
    menuTemplate.itemPrintFunc = NULL;
    menuTemplate.totalItems = totalItems;
    menuTemplate.maxShowed = maxShowed;
    menuTemplate.windowId = windowId;
    menuTemplate.header_X = 0;
    menuTemplate.item_X = 8;
    menuTemplate.cursor_X = 0;
    menuTemplate.upText_Y = upText_Y;
    menuTemplate.cursorPal = 2;
    menuTemplate.fillValue = 1;
    menuTemplate.cursorShadowPal = 3;
    menuTemplate.lettersSpacing = 1;
    menuTemplate.itemVerticalPadding = 0;
    menuTemplate.scrollMultiple = LIST_NO_MULTIPLE_SCROLL;
    menuTemplate.fontId = FONT_NORMAL;
    menuTemplate.cursorKind = 0;
    return ListMenuInit(&menuTemplate, 0, selectedRow);
}

static void GachaMenu_ShowMain(u8 selectedRow)
{
    u8 *ptr;

    GachaMenu_DestroyCurrentScreen();
    sGachaMenu.screen = GACHA_SCREEN_MAIN;

    GachaMenu_CreateWindows(&sGachaMenuHeaderWindowTemplate_Main, &sGachaMenuListWindowTemplate_Main);
    GachaMenu_PrintHeader(sGachaMenu.headerWindowId, sGachaPools[sGachaMenu.poolId].title);

    ptr = StringCopy(sGachaMenu.headerText, COMPOUND_STRING("TOKENS: "));
    ConvertIntToDecimalStringN(ptr, GachaMenu_GetTokenCount(), STR_CONV_MODE_LEFT_ALIGN, 3);
    AddTextPrinterParameterized(sGachaMenu.headerWindowId, FONT_NORMAL, sGachaMenu.headerText, GACHA_MENU_HEADER_X, GACHA_MENU_HEADER_Y_TOKENS, TEXT_SKIP_DRAW, NULL);

    ptr = StringCopy(sGachaMenu.poolText, COMPOUND_STRING("POOL: "));
    ptr = ConvertIntToDecimalStringN(ptr, sGachaPools[sGachaMenu.poolId].count, STR_CONV_MODE_LEFT_ALIGN, 2);
    ptr = StringCopy(ptr, COMPOUND_STRING(" POKéMON"));
    AddTextPrinterParameterized(sGachaMenu.headerWindowId, FONT_NORMAL, sGachaMenu.poolText, GACHA_MENU_HEADER_X, GACHA_MENU_HEADER_Y_POOL, TEXT_SKIP_DRAW, NULL);

    // Status line is rebuilt from sGachaMenu.statusText every time the
    // main screen is shown, so it survives a ShowMain rebuild.
    if (sGachaMenu.statusText[0] != EOS)
        AddTextPrinterParameterized(sGachaMenu.headerWindowId, FONT_NORMAL, sGachaMenu.statusText, GACHA_MENU_HEADER_X, GACHA_MENU_STATUS_Y, TEXT_SKIP_DRAW, NULL);

    sGachaMenu.menuTaskId = GachaMenu_InitListMenu(sGachaMenu.listWindowId, (struct ListMenuItem *)sGachaMainItems, GACHA_MAIN_COUNT, GACHA_MENU_MAX_SHOWED_MAIN, GACHA_MENU_UPTEXT_Y, selectedRow);
    GachaMenu_CreateIcon(&sSpriteSheet_GachaCapsule, &sSpritePalette_GachaCapsule, &sSpriteTemplate_GachaCapsule);

    CopyWindowToVram(sGachaMenu.headerWindowId, COPYWIN_FULL);
    CopyWindowToVram(sGachaMenu.listWindowId, COPYWIN_FULL);
}

static void GachaMenu_BuildResultRow(u8 index)
{
    u8 *ptr = sGachaMenu.resultRowText[index];
    const struct GachaPullResult *result = &sGachaMenu.results[index];

    ptr = StringCopy(ptr, GetSpeciesName(result->species));
    ptr = StringCopy(ptr, COMPOUND_STRING(" Lv5"));
    if (result->isNew)
        ptr = StringCopy(ptr, COMPOUND_STRING(" NEW!"));
    if (result->toPC)
        ptr = StringCopy(ptr, COMPOUND_STRING(" (PC)"));
}

static void GachaMenu_ShowResults(void)
{
    u8 i;

    GachaMenu_DestroyCurrentScreen();
    sGachaMenu.screen = GACHA_SCREEN_RESULTS;

    for (i = 0; i < sGachaMenu.resultCount; i++)
    {
        GachaMenu_BuildResultRow(i);
        sGachaMenu.resultItems[i].name = sGachaMenu.resultRowText[i];
        sGachaMenu.resultItems[i].id = i;
    }

    GachaMenu_CreateWindows(&sGachaMenuHeaderWindowTemplate_List, &sGachaMenuListWindowTemplate_List);
    GachaMenu_PrintHeader(sGachaMenu.headerWindowId, COMPOUND_STRING("RESULTS"));
    sGachaMenu.menuTaskId = GachaMenu_InitListMenu(sGachaMenu.listWindowId, sGachaMenu.resultItems, sGachaMenu.resultCount, GACHA_MENU_MAX_SHOWED_LIST, GACHA_MENU_UPTEXT_Y, 0);
    GachaMenu_CreateIcon(&sSpriteSheet_GachaStar, &sSpritePalette_GachaStar, &sSpriteTemplate_GachaStar);

    CopyWindowToVram(sGachaMenu.headerWindowId, COPYWIN_FULL);
    CopyWindowToVram(sGachaMenu.listWindowId, COPYWIN_FULL);
}

static void GachaMenu_ShowPool(void)
{
    u8 i;
    const struct GachaPoolDef *pool = &sGachaPools[sGachaMenu.poolId];

    GachaMenu_DestroyCurrentScreen();
    sGachaMenu.screen = GACHA_SCREEN_POOL;

    for (i = 0; i < pool->count; i++)
    {
        StringCopy(sGachaMenu.poolRowText[i], GetSpeciesName(pool->species[i]));
        sGachaMenu.poolItems[i].name = sGachaMenu.poolRowText[i];
        sGachaMenu.poolItems[i].id = i;
    }

    GachaMenu_CreateWindows(&sGachaMenuHeaderWindowTemplate_List, &sGachaMenuListWindowTemplate_List);
    GachaMenu_PrintHeader(sGachaMenu.headerWindowId, pool->poolTitle);
    sGachaMenu.menuTaskId = GachaMenu_InitListMenu(sGachaMenu.listWindowId, sGachaMenu.poolItems, pool->count, GACHA_MENU_MAX_SHOWED_LIST, GACHA_MENU_UPTEXT_Y, 0);

    CopyWindowToVram(sGachaMenu.headerWindowId, COPYWIN_FULL);
    CopyWindowToVram(sGachaMenu.listWindowId, COPYWIN_FULL);
}

// One pull batch. A token is spent only when its pull succeeds, so a
// MON_CANT_GIVE stops the batch with that pull (and the rest) uncharged.
// The NEW check runs BEFORE giving: giving sets the Pokédex CAUGHT flag.
static void GachaMenu_DoPull(u8 count)
{
    u8 i;
    u8 pulled = 0;
    const struct GachaPoolDef *pool = &sGachaPools[sGachaMenu.poolId];

    for (i = 0; i < count; i++)
    {
        u16 species = pool->species[Random() % pool->count];
        bool8 isNew = !GetSetPokedexFlag(SpeciesToNationalPokedexNum(species), FLAG_GET_CAUGHT);
        u32 result = ScriptGiveMon(species, 5, ITEM_NONE);

        if (result == MON_CANT_GIVE)
            break;

        RemoveBagItem(pool->tokenItem, 1);
        sGachaMenu.results[pulled].species = species;
        sGachaMenu.results[pulled].toPC = (result == MON_GIVEN_TO_PC);
        sGachaMenu.results[pulled].isNew = isNew;
        pulled++;
    }

    sGachaMenu.resultCount = pulled;
    if (pulled > 0)
        sGachaMenu.pulledAny = TRUE;
}

static void GachaMenu_Close(u8 taskId)
{
    GachaMenu_DestroyCurrentScreen();
    gSpecialVar_Result = sGachaMenu.pulledAny ? 1 : 0;
    ScriptContext_Enable();
    DestroyTask(taskId);
}

void ShowGachaMenu(void)
{
    u8 poolId = gSpecialVar_0x8004;
    u8 inputTaskId;

    // Out-of-range pool id: no menu. The script is still waiting on this
    // waitstate=1 special, so the context must be re-enabled or the game
    // soft-locks — report "no pull" and let the script carry on.
    if (poolId >= GACHA_POOL_COUNT)
    {
        gSpecialVar_Result = 0;
        ScriptContext_Enable();
        return;
    }

    sGachaMenu.poolId = poolId;
    sGachaMenu.screen = GACHA_SCREEN_MAIN;
    sGachaMenu.iconSpriteId = SPRITE_NONE;
    sGachaMenu.resultCount = 0;
    sGachaMenu.pulledAny = FALSE;
    sGachaMenu.windowActive = FALSE;
    sGachaMenu.statusText[0] = EOS;

    HideMapNamePopUpWindow();
    LoadMessageBoxAndBorderGfx();
    GachaMenu_ShowMain(0);

    inputTaskId = CreateTask(Task_GachaMenuInput, 3);
}

static void Task_GachaMenuInput(u8 taskId)
{
    s32 input = ListMenu_ProcessInput(sGachaMenu.menuTaskId);

    if (sGachaMenu.screen == GACHA_SCREEN_MAIN)
    {
        if (input == LIST_CANCEL || input == GACHA_MAIN_LEAVE)
        {
            PlaySE(SE_SELECT);
            GachaMenu_Close(taskId);
        }
        else if (input == GACHA_MAIN_VIEW_POOL)
        {
            PlaySE(SE_SELECT);
            GachaMenu_ShowPool();
        }
        else if (input == GACHA_MAIN_PULL_X1 || input == GACHA_MAIN_PULL_X5 || input == GACHA_MAIN_PULL_X10)
        {
            u8 count = (input == GACHA_MAIN_PULL_X1) ? 1 : (input == GACHA_MAIN_PULL_X5) ? 5 : 10;

            if (GachaMenu_GetTokenCount() < count)
            {
                PlaySE(SE_FAILURE);
                StringCopy(sGachaMenu.statusText, COMPOUND_STRING("NOT ENOUGH TOKENS!"));
                GachaMenu_ShowMain((u8)input);
            }
            else
            {
                GachaMenu_DoPull(count);
                if (sGachaMenu.resultCount > 0)
                {
                    PlaySE(SE_SHOP);
                    GachaMenu_ShowResults();
                }
                else
                {
                    PlaySE(SE_FAILURE);
                    StringCopy(sGachaMenu.statusText, COMPOUND_STRING("PARTY AND PC ARE FULL!"));
                    GachaMenu_ShowMain((u8)input);
                }
            }
        }
    }
    else
    {
        // Results / pool screens are read-only: A does nothing, B goes
        // back to the main menu with a fresh token count.
        if (input == LIST_CANCEL)
        {
            PlaySE(SE_SELECT);
            sGachaMenu.statusText[0] = EOS;
            GachaMenu_ShowMain(0);
        }
    }
}
