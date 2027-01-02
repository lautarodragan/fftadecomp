#ifndef FFTA_TEXT_TEXT_CONTEXT_H
#define FFTA_TEXT_TEXT_CONTEXT_H

#include "ffta/types.h"

/* A mission that the clan has taken. */
typedef struct __attribute__((packed)) TextMission {
    u16 mission : 10;
    u16 unknown_bits : 6;   /* with the two low bits of flags: days, battles or enemies to go */
    u8 flags;               /* 0x1C: taken */
    u8 days_available;
    u8 items_brought[2];    /* 0x04 */
    u8 unknown_06[2];
    u16 reward_items[2];    /* 0x08 */
    u16 reward_cards[2];    /* 0x0C */
} TextMission;

/* A clan that helps with a mission. */
typedef struct TextClan {
    u8 name[20];
    u8 level;               /* 0x14 */
    u8 unknown_15;
    u8 joint_wins;          /* 0x16 */
    u8 joint_losses;
    u8 wins;
    u8 losses;
    u16 joint_missions;     /* 0x1A: one bit for each success */
} TextClan;

enum TextRewardKind {
    TEXT_REWARD_ITEM = 0,
    TEXT_REWARD_MISSION_ITEM = 1,
    TEXT_REWARD_LAW_CARD = 2,
};

/* What the '@%' codes of a text stand for. Set the field before the text is loaded or
 * printed; docs/text.md says which code reads which. It is part of the saved game, at
 * 0x20D0, and also holds a few values that menus share. */
typedef struct TextContext {
    union {
        const TextMission *mission;     /* 0: use number_0c */
        const TextClan *clan;
        const u8 *name;
    } subject;                          /* 0x00 */
    union {
        const u8 *const *unit;          /* a unit begins with the address of its name */
        u32 reward;                     /* enum TextRewardKind << 16 | number */
        const void *record;
    } object;                           /* 0x04 */
    union {
        u32 number;
        const u8 *name;
    } value;                            /* 0x08 */
    u16 number_0c;                      /* 0x0C: mission, item or mission item */
    u16 number_0e;                      /* 0x0E: trade good, item or a number */
    u8 page;                            /* 0x10: of the mission details */
    u8 page_count;
    u8 mode;                            /* 0x12 */
    u8 fixed_width;                     /* 0x13: 16 pixels for each glyph */
    u8 unknown_14[0xAE - 0x14];
    u8 scroll_bar_height;               /* 0xAE: 0: as high as the window */
    u8 unknown_af;
    s16 cursor_tile;                    /* 0xB0: first tile of the hand and the arrows */
    u8 script_text;                     /* 0xB2 */
    u8 unknown_b3;
    u8 use_script_text;                 /* 0xB4 */
    u8 unknown_b5;
    u8 confirmed_with_select;           /* 0xB6 */
} TextContext;

#define TEXT_CONTEXT_OFFSET(field) ((u32)&((TextContext *)0)->field)
typedef char TextContextCursorCheck[TEXT_CONTEXT_OFFSET(cursor_tile) == 0xB0 ? 1 : -1];
typedef char TextContextSelectCheck[TEXT_CONTEXT_OFFSET(confirmed_with_select) == 0xB6 ? 1 : -1];
typedef char TextMissionSizeCheck[sizeof(TextMission) == 0x10 ? 1 : -1];

extern TextContext gTextContext;

#endif
