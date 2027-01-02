/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/08015DAC.c
 * Original SHA-256: bf6d0426adbb81581acdc95644ff3e262c94d7b0a35b9f98a08c05aa178b2602
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
/* 0x08015DAC LoadTextIcon */
#include "text/text_variables.h"

extern u32 GetMissionProperty(u16 mission, u32 property) __asm__("func_080CE4DC");
extern u8 GetScriptIcon(u8 number) __asm__("func_080CEBF8");
extern void DecompressItemIcon(void *destination, u32 icon) __asm__("func_080CB980");
extern u32 GetItemIconPalette(u16 icon) __asm__("func_080CB99C");
extern void DecompressMenuIcon(void *destination, u32 icon) __asm__("func_080CB9B0");
extern u32 GetMenuIconPalette(u32 icon) __asm__("func_080CB9CC");
extern u8 GetGameFlag(u32 flag) __asm__("func_080C9540");

typedef struct {
    u8 icon;
    u8 unknown_01[3];
} TradeGoodIcon;

typedef struct {
    u8 unknown_00[2];
    u8 icon;
    u8 unknown_03[13];
} ItemIcon;

extern const TradeGoodIcon gTradeGoods[] __asm__("data_08528968");
extern const ItemIcon gMissionItems[] __asm__("g_table_08521214");
extern const ItemIcon gCardIcons[] __asm__("data_0851FAA4");

enum {
    MISSION_TEXT_BEHAVIOR = 1,
    MISSION_TEXT_TYPE = 2,
    LAST_ITEM = 375,
    LAST_LAW = 85,              /* law cards, then antilaw cards */
    ITEM_ICON_PALETTE = 13,
};

enum ItemIconNumber {
    ICON_UNKNOWN_REWARD = 386,
    ICON_GIL = 392,
    ICON_LAW_CARD = 393,
    ICON_ANTILAW_CARD = 394,    /* and the icons of mission items after it */
};

/* Writes four tiles and returns the palette. The codes: 0 type of the mission, 1 trade good, 2
 * item, 3 and 4 reward, 0x81 gil, 0x82 to 0x85 rewards of the mission, 0x86 to 0x8D clan
 * skills, 0x8E two clans. missing gets 1 when there is no such reward. */
u8 LoadTextIcon(void *destination, u8 code, u8 *missing)
{
    u8 palette = 0;
    u16 icon;

    switch (code) {
    case 0: {
        u8 menu_icon;

        if (gTextContext.use_script_text) {
            menu_icon = GetScriptIcon(gTextContext.script_text);
        } else {
            menu_icon = GetMissionProperty(TEXT_MISSION, MISSION_TEXT_TYPE);
            menu_icon += 15;
            if (GetMissionProperty(TEXT_MISSION, MISSION_TEXT_BEHAVIOR) == 1)
                menu_icon = 6;
        }
        DecompressMenuIcon(destination, menu_icon);
        palette = GetMenuIconPalette(menu_icon);
        break;
    }

    case 1: {
        u32 offset = gTextContext.number_0e * sizeof(TradeGoodIcon);
        const TradeGoodIcon *good = (const TradeGoodIcon *)((const u8 *)gTradeGoods + offset);

        DecompressMenuIcon(destination, (u8)(good->icon + 31));
        palette = GetMenuIconPalette(good->icon + 31);
        break;
    }

    case 2:
        DecompressItemIcon(destination, gTextContext.number_0c);
        palette = GetItemIconPalette(gTextContext.number_0c) + ITEM_ICON_PALETTE;
        break;

    case 3:
    case 4: {
        u32 reward = gTextContext.object.reward;
        u32 kind = reward >> 16;

        icon = reward;
        switch (kind) {
        case TEXT_REWARD_MISSION_ITEM: {
            u32 offset = icon * sizeof(ItemIcon);
            const ItemIcon *item = (const ItemIcon *)((const u8 *)gMissionItems + offset);

            icon = item->icon ? ICON_ANTILAW_CARD + item->icon : 0;
            break;
        }
        case TEXT_REWARD_LAW_CARD:
            if (icon > LAST_LAW)
                icon = ICON_ANTILAW_CARD;
            else
                icon = ICON_LAW_CARD;
            break;
        }
        DecompressItemIcon(destination, icon);
        palette = GetItemIconPalette(icon) + ITEM_ICON_PALETTE;
        break;
    }

    case 0x81:
        icon = ICON_GIL;
        DecompressItemIcon(destination, icon);
        palette = GetItemIconPalette(icon) + ITEM_ICON_PALETTE;
        break;

    case 0x82:
    case 0x83: {
        const TextMission *mission = gTextContext.subject.mission;
        u8 index;
        u32 hidden_property;

        if (code == 0x82) {
            index = 0;
            hidden_property = MISSION_TEXT_HIDE_ITEM_1;
        } else {
            index = 1;
            hidden_property = MISSION_TEXT_HIDE_ITEM_2;
        }
        if (GetMissionProperty(mission->mission, hidden_property)) {
            icon = ICON_UNKNOWN_REWARD;
            DecompressItemIcon(destination, icon);
            return GetItemIconPalette(icon) + ITEM_ICON_PALETTE;
        } else {
            u16 item = mission->reward_items[index];

            if (item == 0) {
                *missing = 1;
                return 0;
            }
            if (item <= LAST_ITEM) {
                icon = item;
            } else {
                u32 offset = item * sizeof(ItemIcon);
                const ItemIcon *card = (const ItemIcon *)((const u8 *)gCardIcons + offset);

                icon = card->icon ? ICON_ANTILAW_CARD + card->icon : 0;
            }
            DecompressItemIcon(destination, icon);
            palette = GetItemIconPalette(icon) + ITEM_ICON_PALETTE;
        }
        break;
    }

    case 0x84:
    case 0x85: {
        const TextMission *mission = gTextContext.subject.mission;
        u8 index;
        u32 hidden_property;

        if (code == 0x84) {
            index = 0;
            hidden_property = MISSION_TEXT_HIDE_CARD_1;
        } else {
            index = 1;
            hidden_property = MISSION_TEXT_HIDE_CARD_2;
        }
        if (GetMissionProperty(mission->mission, hidden_property)) {
            icon = ICON_UNKNOWN_REWARD;
            DecompressItemIcon(destination, icon);
            return GetItemIconPalette(icon) + ITEM_ICON_PALETTE;
        } else {
            u8 card = mission->reward_cards[index];

            if (card == 0 || !GetGameFlag(0x207)) {
                *missing = 1;
                return 0;
            }
            icon = ICON_LAW_CARD;
            if (card > LAST_LAW)
                icon++;
            DecompressItemIcon(destination, icon);
            palette = GetItemIconPalette(icon) + ITEM_ICON_PALETTE;
        }
        break;
    }

    case 0x86 ... 0x8D:
        icon = code - 0x72;
        DecompressMenuIcon(destination, (u8)icon);
        palette = GetMenuIconPalette(icon);
        break;

    case 0x8E:
        DecompressMenuIcon(destination, 18);
        palette = GetMenuIconPalette(18);
        break;
    }
    return palette;
}
