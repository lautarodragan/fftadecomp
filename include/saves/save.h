#ifndef FFTA_SAVES_SAVE_H
#define FFTA_SAVES_SAVE_H

#include "ffta/unsigned_types.h"

/* A save is the block at 0x02000000 (Game), in four sectors of the flash chip. Its
 * first 0x80 bytes are this header. See docs/saves.md. */

enum SaveSlot { SAVE_SLOT_1 = 0, SAVE_SLOT_2 = 1, SAVE_SLOT_SUSPEND = 2, SAVE_SLOT_COUNT = 3 };

enum {
    SAVE_SIGNATURE_BYTES = 8,
    SAVE_SECTORS = 16,          /* of the chip, 4 KB each */
    SAVE_PARTS = 4,             /* sectors for one save */
    SAVE_SECTOR_FREE = 0xFFFF,  /* in gSaveSectors */
    SAVE_BYTES = 0x2FC4,        /* slots 1 and 2: Game without battle */
    SAVE_BYTES_SUSPEND = 0x3CA8 /* with Game.battle */
};

enum SaveFlag {
    SAVE_FLAG_ALL_MISSIONS = 2  /* flag 0x5AE: shown instead of the number of missions */
};

typedef struct SaveHeader {
    u8 signature[SAVE_SIGNATURE_BYTES];
    u32 sequence;               /* one more with each save */
    u32 checksum;               /* CRC-32 of the save with checksum, sectors and byte 0x16 zero */
    u8 slot;                    /* 0x10: enum SaveSlot */
    u8 flags;                   /* 0x11: enum SaveFlag */
    u8 sectors[SAVE_PARTS];     /* 0x12: where the four parts are */
    u8 unknown_16;
    u8 has_battle;              /* 0x17 */
    u8 unknown_18[2];
    u8 player_name[20];         /* 0x1A */
    u8 player_level;            /* 0x2E */
    u8 place_is_region;         /* 0x2F */
    u16 hours : 10;             /* 0x30: play time */
    u16 minutes : 6;
    u16 version;                /* 0x32: 1 */
    u8 unknown_34[2];
    u16 place;                  /* 0x36: number of a place name or of a mission */
    u16 place_high;
    u8 unknown_3a[0x52 - 0x3A];
    u8 clan_name[20];           /* 0x52 */
    u8 unknown_66[0x74 - 0x66];
    u16 clan_level;             /* 0x74 */
    u16 completed_missions;     /* 0x76 */
    u8 unknown_78[8];
} SaveHeader;

#define SAVE_HEADER_OFFSET(field) ((u32)&((SaveHeader *)0)->field)
typedef char SaveHeaderSizeCheck[sizeof(SaveHeader) == 0x80 ? 1 : -1];
typedef char SaveHeaderNameCheck[SAVE_HEADER_OFFSET(player_name) == 0x1A ? 1 : -1];
typedef char SaveHeaderPlaceCheck[SAVE_HEADER_OFFSET(place) == 0x36 ? 1 : -1];
typedef char SaveHeaderClanCheck[SAVE_HEADER_OFFSET(clan_name) == 0x52 ? 1 : -1];
typedef char SaveHeaderMissionsCheck[SAVE_HEADER_OFFSET(completed_missions) == 0x76 ? 1 : -1];

#endif
