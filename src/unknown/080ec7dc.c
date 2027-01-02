/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/080EC7DC.c
 * Original SHA-256: d57aef4e3bede3f3bd9ad83cab969932d9247ab2a5551fe3bb43cc683956cf44
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505, and the array initializer copied from its ROM constant by an explicit memcpy (no local .rodata).
 * Local adaptation: hex dump removed from a comment.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"
#include "abi/upstream/shubshub/pin-ee15e505/control_flags.h"

// func_080EC7DC: complete [0x080EC7DC, 0x080ECCDC), 1280 bytes, 541 instructions
// plus literal pools.  A scene effect that drops one screen column at a time:
// it captures two BG maps, opens window 0 over the column, slides it down along
// an interpolated line, shifts the column's map rows and shakes both layers.

typedef struct {
    u16 phase;
    u8 unknown_02[0x12];
    s16 x;
    s16 y;
} Descriptor080EC7DC;

typedef struct LineState {
    s32 x;
    s32 y;
    s32 endX;
    s32 endY;
    s32 stepX;
    s32 stepY;
    s32 deltaX;
    s32 deltaY;
    s32 accumulator;
    s32 error;
    s32 remaining;
} LineState;

typedef struct {
    u8 pending;
    u8 column;
    u8 step;
    u8 first_layer;
    u8 second_layer;
    u8 unknown_05;
    s16 unknown_06;
    s16 column_offsets[11];
    s16 x;
    s16 y;
    s16 tile_x;
    s16 tile_y;
    s16 first_offset;
    s16 second_offset;
    u8 unknown_2A[2];
    LineState line;
    u16 first_map[32][32];
    u16 second_map[32][32];
    u8 timer;
    u8 shake;
    u8 unknown_105A[2];
    void *effect;
} Payload080EC7DC;

typedef struct {
    u8 left;
    u8 right;
    u8 unknown_02[2];
} Column080EC7DC;

typedef struct {
    u8 column;
    u8 drop;
    u8 duration;
    u8 unknown_03;
} Step080EC7DC;

typedef struct TransferRecord TransferRecord;

extern void *memcpy(void *, const void *, unsigned long);
/* The initializer constant of `priorities`, at its ROM address. */
extern const u16 data_08149CE0[4];
extern const Column080EC7DC data_0839914C[];
extern const Step080EC7DC data_08399160[];
extern const u8 data_08399244[];
extern const u8 data_0839924C[];

extern void GetMapBackgrounds(u8 *first, u8 *second);
extern void GetMapPriorities(u8 *first, u8 *second);
extern void PlaceCameraWithMargins(s16 x, s16 y, s16 inset_x, s16 inset_y);
extern void DrawMapTilemapAt(int x, int y, int layer, u16 *first, u16 *second);
extern TransferRecord *func_080D3AF8(void);
extern void func_08000A98(TransferRecord *entry, const void *source,
                          void *destination, u16 count);
extern u16 func_080035A8(u8 layer);
extern u16 func_080035D0(u8 layer);
extern u32 func_08003A74(u32 packed);
extern u32 func_08003A80(u32 packed);
extern void func_080034B8(u16 control, u8 layer);
extern void func_08003508(s16 offset, u8 layer);
extern void func_08003558(s16 offset, u8 layer);
extern void func_080075CC(LineState *state, s32 x, s32 y, s32 endX, s32 endY);
extern void func_080076A0(LineState *state);
extern u32 func_08007880(const void *state);
extern void *func_080DFD8C(const void *, u8, u16, u16, void *);

u32 func_080EC7DC(void *task, Descriptor080EC7DC *descriptor,
                  Payload080EC7DC *payload)
{
    u8 i;
    const Step080EC7DC *step;
    const Column080EC7DC *column;
    s16 offset;

    switch (descriptor->phase) {
    case 0:
        payload->unknown_06 = descriptor->x;
        for (i = 0; i < 11; i++)
            payload->column_offsets[i] = 0x50;
        payload->x = descriptor->x;
        payload->y = descriptor->y;
        payload->tile_x = descriptor->x >> 3;
        payload->tile_y = (descriptor->y >> 3) - 10;
        GetMapBackgrounds(&payload->first_layer, &payload->second_layer);
        payload->timer = 1;
        break;
    case 1:
        g_control_flags_03000940.display &= ~func_080035A8(2);
        g_control_flags_03000940.display &= ~func_080035A8(3);
        g_control_flags_03000940.display &= ~0x2000;
        break;
    case 0x100:
        DrawMapTilemapAt(payload->tile_x, payload->tile_y, 0,
                      &payload->first_map[0][0], 0);
        func_08000A98(func_080D3AF8(), payload->first_map,
                      (void *)0x06005800, 0x400);
        descriptor->phase++;
        break;
    case 0x101:
        DrawMapTilemapAt(payload->tile_x, payload->tile_y, 0, 0,
                      &payload->second_map[0][0]);
        func_08000A98(func_080D3AF8(), payload->second_map,
                      (void *)0x06005000, 0x400);
        descriptor->phase++;
        break;
    case 0x102: {
        u16 priorities[4];
        u8 first;
        u8 second;
        memcpy(priorities, data_08149CE0, sizeof(priorities));

        PlaceCameraWithMargins(payload->x, payload->y, 0x88, 0x50);
        g_control_flags_03000940.winin_lo =
            0x3F & ~(func_080035D0(2) | func_080035D0(3));
        g_control_flags_03000940.winout_lo =
            0x3F & ~(func_080035D0(payload->first_layer)
                     | func_080035D0(payload->second_layer));
        g_control_flags_03000940.win0h_hi = 0;
        g_control_flags_03000940.win0h_lo = 0;
        g_control_flags_03000940.win0v_hi = 0;
        g_control_flags_03000940.win0v_lo = 0xFF;
        g_control_flags_03000940.display |= 0x2000;
        GetMapPriorities(&first, &second);
        func_080034B8(func_08003A74(0x06005800) | func_08003A80(0x06000000)
                      | priorities[first], 2);
        func_08003508(0, 2);
        func_08003558(0x50, 2);
        func_080034B8(func_08003A74(0x06005000) | func_08003A80(0x06000000)
                      | priorities[second], 3);
        func_08003508(0, 3);
        func_08003558(0x50, 3);
        g_control_flags_03000940.display |= func_080035A8(2);
        g_control_flags_03000940.display |= func_080035A8(3);
        payload->first_offset = 0x50;
        payload->second_offset = 0x50;
        descriptor->phase++;
        break;
    }
    case 0x103:
        if (payload->pending == 0)
            break;
        payload->pending = 0;
        step = &data_08399160[payload->step];
        payload->column = step->column;
        column = &data_0839914C[payload->column];
        g_control_flags_03000940.win0h_hi = column->left;
        g_control_flags_03000940.win0h_lo = column->right;
        func_080075CC(&payload->line, payload->column_offsets[payload->column], 0,
                      payload->column_offsets[payload->column] - step->drop,
                      step->duration);
        payload->second_offset = payload->column_offsets[payload->column];
        if (data_0839924C[payload->step])
            payload->effect = func_080DFD8C(data_08399244, 1, 4, 0, task);
        descriptor->phase++;
        break;
    case 0x104:
        func_080076A0(&payload->line);
        payload->second_offset = payload->line.x;
        if (func_08007880(&payload->line)) {
            payload->column_offsets[payload->column] = payload->line.x;
            descriptor->phase++;
        }
        break;
    case 0x105: {
        u8 left;
        u8 right;
        u8 drop;
        u8 x;
        u8 y;

        left = data_0839914C[payload->column].left >> 3;
        right = data_0839914C[payload->column].right >> 3;
        drop = data_08399160[payload->step].drop >> 3;
        for (x = left; x < right; x++)
            for (y = 31; y >= drop; y--)
                payload->first_map[y][x] = payload->first_map[y - drop][x];
        func_08000A98(func_080D3AF8(), payload->first_map,
                      (void *)0x06005800, 0x400);
        descriptor->phase++;
        break;
    }
    case 0x106: {
        u8 left;
        u8 right;
        u8 drop;
        u8 x;
        u8 y;

        left = data_0839914C[payload->column].left >> 3;
        right = data_0839914C[payload->column].right >> 3;
        drop = data_08399160[payload->step].drop >> 3;
        for (x = left; x < right; x++)
            for (y = 31; y >= drop; y--)
                payload->second_map[y][x] = payload->second_map[y - drop][x];
        func_08000A98(func_080D3AF8(), payload->second_map,
                      (void *)0x06005000, 0x400);
        g_control_flags_03000940.win0h_hi = 0;
        g_control_flags_03000940.win0h_lo = 0;
        descriptor->phase = 0x103;
        break;
    }
    }
    if (descriptor->phase > 0x102) {
        if (--payload->timer == 0) {
            payload->timer = 2;
            payload->shake = !payload->shake;
        }
        offset = payload->shake ? 3 : -3;
        func_08003558(offset + payload->first_offset, 2);
        func_08003558(offset + payload->first_offset, 3);
        func_08003558(offset + payload->second_offset, payload->first_layer);
        func_08003558(offset + payload->second_offset, payload->second_layer);
    }
    return 0;
}
