/* 0x08087FB8 (2,300 bytes): draw the menu overlay for one frame: the record
 * list, the icon, the waving marker, buttons, arrows and captions, then the
 * background scroll shadows. The LCD shadow type comes from
 * shubshub/fftadecomp control_flags.h (attribution aac1e1343862).
 *
 * `hold` is declared in each arm that reads it: as one function-wide variable
 * it trades registers with the wave step. */
#include "abi/upstream/shubshub/pin-f6df61ff/control_flags.h"

typedef struct {
    u16 image;
    u16 duration;
} AnimationFrame;

typedef struct {
    AnimationFrame *frames;
    u8 *object;
    u16 frame;
    u16 timer;
    u8 kind;
    u8 active;
    u8 frame_count;
    u8 tick;
    u8 x;
    u8 y;
    u8 priority;
    u8 palette;
    u8 unknown_14;
    u8 unknown_15;
    u16 tile;
    u8 *images;
} MenuRecordEntry;

typedef struct {
    u16 count;
    u16 unknown_02;
    MenuRecordEntry *records;
} MenuRecordTable;

typedef struct { u16 bg0vofs, bg0hofs, bg1vofs, bg1hofs; } LayerScroll;

typedef struct {
    u8 unknown_0000[0x44d];
    u8 scroll_source;
    u8 unknown_044e[4];
    u8 icon_palette;
    u8 unknown_0453;
    void *icon;
    s16 icon_x;
    s16 icon_y;
    u8 wave_enabled : 1;
    u8 unknown_045c : 7;
    u8 unknown_045d_0 : 3;
    u8 wave_mode : 2;
    u8 wave_hold : 1;
    u8 unknown_045d_6 : 2;
    u8 unknown_045e[0x564 - 0x45e];
    s16 wave_x;
    s16 wave_y;
    u8 wave_step;
    u8 marker;
    u8 unknown_056a[2];
    u8 wave_x_offset;
    u8 wave_y_offset;
    u8 unknown_056e[0x95e - 0x56e];
    u8 button_flags;
    u8 unknown_095f[0x994 - 0x95f];
    LayerScroll scroll_0994;
    u8 unknown_099c[0xc04 - 0x99c];
    LayerScroll scroll_0c04;
    u8 unknown_0c0c[0x124c - 0xc0c];
    LayerScroll scroll_124c;
    u8 unknown_1254[0x1d04 - 0x1254];
    u8 arrow_layout;
    u8 caption_visible;
    u8 caption_layout;
    u8 frame_counter;
} MenuState;
typedef char check_564[(u32)&((MenuState *)0)->wave_x == 0x564 ? 1 : -1];
typedef char check_1d04[(u32)&((MenuState *)0)->arrow_layout == 0x1d04 ? 1 : -1];
typedef char check_454[(u32)&((MenuState *)0)->icon == 0x454 ? 1 : -1];
typedef char check_rec[sizeof(MenuRecordEntry) == 28 ? 1 : -1];

extern MenuState *data_03002818;
extern MenuRecordTable gMenuRecordList;
extern const s8 data_08393CA2[48];
extern const s8 data_08393CD2[48];
extern const u8 data_08393E9E[];
extern const u8 data_08393EA6[];
extern const u8 data_08393EAE[];
extern const u8 data_08393EBC[];
extern const u8 data_08393EE2[];
extern const u8 data_08393EEA[];
extern const u8 data_08393EFE[];
extern void DrawFrontSprite(const void *, s32, s32, u32, u32, u32, u32, u32, u32, u32, u32);
extern void DrawSprite(const void *, s32, s32, u32, u32, u32, u32, u32, u32, u32, u32);
extern void Position(MenuRecordEntry *, u8, u8, u8);

#define DECOR_A(image, x, y, palette) DrawFrontSprite(image, x, y, 0, 0, 0, 0, 0, 0, palette, 0)
#define DECOR_B(image, x, y, palette) DrawSprite(image, x, y, 0, 0, 0, 0, 0, 0, palette, 0)
#define SCROLL_ALL(source) \
    gDisplayRegisters.bg0vofs = (source).bg0vofs; \
    gDisplayRegisters.bg0hofs = (source).bg0hofs; \
    gDisplayRegisters.bg1vofs = (source).bg1vofs; \
    gDisplayRegisters.bg1hofs = (source).bg1hofs;

/* The image table holds offsets from its own start. */
static inline u8 *RecordImage(MenuRecordEntry *record)
{
    u32 offset = record->frames[record->frame].image * 4;
    u8 *images = record->images;
    return images + *(u32 *)(images + offset);
}

void CoreRegion_00087FB8(void)
{
    MenuRecordEntry *record = gMenuRecordList.records;
    u16 ordinal;
    u16 tile[4];
    u8 *image;
    s32 x, y;
    u32 enabled;

    for (ordinal = 0; ordinal < gMenuRecordList.count; ordinal++, record++) {
        if (!record->active)
            continue;
        switch (record->kind) {
        case 0:
        case 1:
            image = RecordImage(record);
            if (record->kind == 1)
                DrawFrontSprite(image, record->x, record->y, record->unknown_14, 0, 0, 0, 0, record->tile, record->palette, 0);
            else
                DrawSprite(image, record->x, record->y, record->unknown_14, 0, 0, 0, 0, record->tile, record->palette, record->priority);
            if (++record->tick >= record->frames[record->frame].duration) {
                record->tick = 0;
                if (record->timer == 1)
                    record->frame = (record->frame + 1) % record->frame_count;
                else if (record->frame + 1 < record->frame_count)
                    record->frame++;
            }
            break;
        case 2:
            tile[0] = 1;
            tile[1] = 0;
            tile[2] = 0;
            tile[3] = record->frame;
            DrawSprite(tile, record->x, record->y, record->unknown_14, 0, 0, 0, 0, 0, record->palette, record->priority);
            break;
        case 3:
            DrawSprite(record->object, record->x, record->y, 0, 0, 0, 0, 0, 0, record->palette, record->priority);
            break;
        case 4:
            DrawFrontSprite(record->object, record->x, record->y, 0, 0, 0, 0, 0, 0, record->palette, record->priority);
            break;
        case 6:
            image = RecordImage(record);
            DrawSprite(image, record->x, record->y, 0, 0, 0, 0, 0, record->tile, record->palette, 0);
            break;
        case 5:
            DrawSprite(record->object + record->tick * 8, record->x, record->y, 0, 0, 0, 0, 0, 0, record->palette, record->priority);
            if (++record->timer >= record->frame) {
                record->timer = 0;
                if (++record->tick >= record->frame_count)
                    record->tick = 0;
            }
            break;
        }
    }
    if (data_03002818->icon_palette)
        DrawFrontSprite(data_03002818->icon, data_03002818->icon_x, data_03002818->icon_y, 0, 0, 1, 1, 0, 536, data_03002818->icon_palette, 0);
    enabled = data_03002818->wave_enabled;
    if (enabled && data_03002818->marker) {
        switch (data_03002818->wave_mode) {
        case 1: {
            u32 hold;
            x = data_03002818->wave_x_offset + data_03002818->wave_x + data_08393CA2[data_03002818->wave_step];
            hold = data_03002818->wave_hold;
            if (!hold) {
                if (++data_03002818->wave_step > 47)
                    data_03002818->wave_step = 0;
            } else {
                x = data_03002818->wave_x_offset + data_03002818->wave_x + data_08393CA2[24];
            }
            break;
        }
        default: {
            u32 hold;
            x = data_03002818->wave_x_offset + data_03002818->wave_x + data_08393CD2[data_03002818->wave_step];
            hold = data_03002818->wave_hold;
            if (!hold) {
                if (++data_03002818->wave_step > 47)
                    data_03002818->wave_step = 0;
            } else {
                x = data_03002818->wave_x_offset + data_03002818->wave_x + data_08393CD2[8];
                data_03002818->wave_step = 8;
            }
            break;
        }
        case 0:
            x = data_03002818->wave_x_offset + data_03002818->wave_x;
            break;
        }
        y = data_03002818->wave_y_offset + data_03002818->wave_y;
        if (x > 0 && x < 240 && y > 0 && y < 180)
            Position(gMenuRecordList.records, data_03002818->marker, x, y);
        else
            Position(gMenuRecordList.records, data_03002818->marker, x, 200);
    }
    if (data_03002818->button_flags & 2)
        DECOR_A(data_08393EE2, 168, 94, 0);
    if ((data_03002818->button_flags & 12) == 4)
        DECOR_B(data_08393EEA, 148, 122, 1);
    else if ((data_03002818->button_flags & 12) == 8)
        DECOR_B(data_08393EFE, 148, 122, 1);
    switch (data_03002818->arrow_layout) {
    case 1: {
        u32 slide = (data_03002818->frame_counter & 15) >> 2;
        DECOR_B(data_08393E9E, 80 - slide, 48, 10);
        DECOR_B(data_08393EA6, slide + 220, 48, 10);
        break;
    }
    case 2: {
        u32 slide = (data_03002818->frame_counter & 15) >> 2;
        DECOR_B(data_08393EA6, slide + 220, 48, 10);
        break;
    }
    case 3: {
        u32 slide = (data_03002818->frame_counter & 15) >> 2;
        DECOR_A(data_08393E9E, 8 - slide, 48, 10);
        DECOR_A(data_08393EA6, slide + 164, 48, 10);
        break;
    }
    case 4: {
        u32 slide = (data_03002818->frame_counter & 15) >> 2;
        DECOR_B(data_08393E9E, 4 - slide, 0, 10);
        DECOR_B(data_08393EA6, slide + 178, 0, 10);
        break;
    }
    case 5: {
        u32 slide = (data_03002818->frame_counter & 15) >> 2;
        DECOR_B(data_08393E9E, 4 - slide, 0, 10);
        break;
    }
    case 6: {
        u32 slide = (data_03002818->frame_counter & 15) >> 2;
        DECOR_B(data_08393E9E, 120 - slide, 142, 10);
        DECOR_B(data_08393EA6, slide + 220, 142, 10);
        break;
    }
    case 7: {
        u32 slide = (data_03002818->frame_counter & 15) >> 2;
        DECOR_B(data_08393E9E, 164 - slide, 60, 10);
        DECOR_B(data_08393EA6, slide + 220, 60, 10);
        break;
    }
    case 8: {
        u32 slide = (data_03002818->frame_counter & 15) >> 2;
        DECOR_A(data_08393E9E, 8 - slide, 48, 10);
        break;
    }
    }
    if (data_03002818->caption_visible)
        DECOR_B(data_08393EAE, 60, 62, 1);
    switch (data_03002818->caption_layout) {
    case 1: DECOR_B(data_08393EBC, 200, 8, 1); break;
    case 2: DECOR_B(data_08393EBC, 100, 62, 1); break;
    case 3: DECOR_B(data_08393EBC, 132, 62, 1); break;
    case 4: DECOR_B(data_08393EBC, 212, 0, 1); break;
    case 5: DECOR_A(data_08393EBC, 96, 48, 3); break;
    }
    if (data_03002818->scroll_source == 0) {
        SCROLL_ALL(data_03002818->scroll_0994)
    } else if (data_03002818->scroll_source == 1) {
        SCROLL_ALL(data_03002818->scroll_0c04)
    } else if (data_03002818->scroll_source == 2) {
        gDisplayRegisters.bg0hofs = data_03002818->scroll_124c.bg0hofs;
        gDisplayRegisters.bg1vofs = data_03002818->scroll_124c.bg1vofs;
        gDisplayRegisters.bg1hofs = data_03002818->scroll_124c.bg1hofs;
    }
    data_03002818->frame_counter++;
}
