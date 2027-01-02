/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/081208C8.c
 * Original SHA-256: 89030e21699f59f33663a6f776448b74413588e75104e13cad102a1484047b83
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"
#include "abi/upstream/shubshub/pin-ee15e505/control_flags.h"

// 081208C8: complete 812-byte target [0x081208C8, 0x08120BF4), including its literal pools.
// Task callback: in phase 0x100, R opens the window of phase 0x106; without R a full map overview follows.

typedef struct {
    u16 phase;
} TaskRequest;

typedef struct {
    u16 pressed;
    u16 held;
} Input;

typedef union {
    s16 values[6];
    struct {
        s16 left, top, right, bottom;
        u16 width, height;
    } rect;
} MapBounds;

typedef struct {
    u8 unknown_00[4];
    s16 x;
    s16 y;
    u8 size;
    u8 unknown_09;
    u8 saved[0x202];
    void *fade;
    void *window;
    void *first;
    void *second;
} State;

extern Input gKeys;
extern u8 data_03003862[];
extern void CpuSet(const void *source, void *destination, u32 control);
extern void *func_080D3904(void);
extern void ShowMapLayers(void);
extern u32 GetMapBaseBits(u32 packed);
extern u32 GetTileBaseBits(u32 packed);
extern void SetBackgroundControl(u16 control, u8 layer);
extern void SetBackgroundScrollX(s16 coordinate, u8 layer);
extern void SetBackgroundScrollY(s16 coordinate, u8 layer);
extern u16 GetBackgroundDisplayBit(u8 index);
extern u16 GetFirstBlendTargetBit(u8);
extern void SetDisplayMode(u8);
extern u8 IsCameraMoving(void);
extern void GetCamera(u16 *x, u16 *y);
extern u16 MoveCameraAtSpeed(s16 x, s16 y, u16 speed);
extern void GetMapPixelBounds(s16 *out);
extern void *func_080D89D0(u8, u8, u8, u8, u16, u16, void *, void *, u16,
                           u8, u8, u8, u8, void *);
extern void *func_080D8AEC(void *);
extern void *func_080D9B64(void *);
extern void *func_080DAD94(u16, u16, u8, void *);
extern void *func_080DAE44(void *);

/* Shared text with src/08112AEC.c and src/08113FEC.c. */
static inline void get_map_bounds(MapBounds *bounds)
{
    GetMapPixelBounds(bounds->values);
}

/* The map height, or 0x137 when it is 0x138 or more.  Nothing reads the
 * result.  Both ROM functions keep only the compare's operand loads after
 * GetMapPixelBounds: movs r2, #0x9c; lsls r2, r2, #1; ldrh r1, [r0, #0xa] at
 * 0x0812096E-0x08120972 (081208C8) and 0x08111122-0x08111126 (08110FE0).
 * Neither compares r1 with r2, branches on them or decrements r2: the else
 * arm leaves no instruction, and both registers are written again before
 * any read (from 0x081209B2; from 0x0811112A). */
static inline u32 clamp_height(MapBounds *b)
{
    u32 height = 0x138;

    if (b->rect.height < height)
        height = b->rect.height;
    else
        height--;
    return height;
}

/* Map size class from the map height in tiles: over 47 rows 0, over 31 rows 1,
 * else 2. */
static inline void get_map_size(u8 *size)
{
    MapBounds bounds;

    get_map_bounds(&bounds);
    clamp_height(&bounds);
    if (bounds.rect.height >> 3 > 0x2F)
        *size = 0;
    else if (bounds.rect.height >> 3 > 0x1F)
        *size = 1;
    else
        *size = 2;
}

int func_081208C8(void *parent, TaskRequest *request, State *state)
{
    u16 x;
    u16 y;
    u8 ready;

    switch (request->phase) {
    case 0:
    case 1:
        break;
    case 0x100:
        if (gKeys.pressed & 0x100) {
            request->phase = 0x106;
            break;
        }
        GetCamera(&x, &y);
        state->x = x;
        state->y = y;
        MoveCameraAtSpeed(x, -160, 4);
        get_map_size(&state->size);
        state->fade = func_080D89D0(0, 0, 0, 0x10, 0x240, 0x1B8, (void *)0x0600C800,
                                    (void *)0x06005800, 0x3FF, 0, 0, 0x40, 0x40, parent);
        request->phase++;
        break;
    case 0x101:
        ready = 1;
        if (IsCameraMoving())
            ready = 0;
        state->fade = func_080D8AEC(state->fade);
        if (state->fade)
            ready = 0;
        if (!ready)
            break;
        CpuSet(data_03003862, state->saved, 0x5F);
        CpuSet(func_080D3904(), data_03003862, 0x5F);
        SetBackgroundControl(GetMapBaseBits(0x06005800) | GetTileBaseBits(0x06008000), 2);
        SetBackgroundScrollX(0, 2);
        SetBackgroundScrollY(0, 2);
        gDisplayRegisters.display |= GetBackgroundDisplayBit(2);
        request->phase++;
        break;
    case 0x102:
        request->phase++;
        break;
    case 0x103:
        if (!(gKeys.held & 1))
            break;
        gDisplayRegisters.display &= ~GetBackgroundDisplayBit(2);
        SetDisplayMode(0);
        request->phase++;
        break;
    case 0x104:
        MoveCameraAtSpeed(state->x, state->y, 4);
        CpuSet(state->saved, data_03003862, 0x5F);
        ShowMapLayers();
        gDisplayRegisters.display &= 0xDFFF;
        request->phase++;
        break;
    case 0x105:
        if (IsCameraMoving())
            break;
        state->first = func_080D9B64(state->first);
        if (state->first)
            break;
        state->second = func_080D9B64(state->second);
        if (state->second)
            break;
        request->phase = 2;
        break;
    case 0x106:
        state->window = func_080DAD94(120, 80, 0, parent);
        gDisplayRegisters.winin_lo = 0x3F & ~(GetFirstBlendTargetBit(1) | GetFirstBlendTargetBit(0));
        gDisplayRegisters.winin_hi = 0x3F & ~(GetFirstBlendTargetBit(1) | GetFirstBlendTargetBit(0));
        gDisplayRegisters.winout_lo = 0x3F;
        gDisplayRegisters.win0h_hi = 0;
        gDisplayRegisters.win0h_lo = 0;
        gDisplayRegisters.win0v_hi = 0;
        gDisplayRegisters.win0v_lo = 0xFF;
        gDisplayRegisters.win1h_hi = 0;
        gDisplayRegisters.win1h_lo = 0;
        gDisplayRegisters.win1v_hi = 0;
        gDisplayRegisters.win1v_lo = 0xFF;
        gDisplayRegisters.display |= 0x6000;
        request->phase++;
        break;
    case 0x107:
        state->window = func_080DAE44(state->window);
        if (state->window)
            break;
        gDisplayRegisters.display &= 0x9FFF;
        request->phase = 2;
        break;
    }
    return 0;
}
