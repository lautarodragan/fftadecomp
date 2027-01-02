/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0811836C.c
 * Original SHA-256: 6fbb5f416b94ed711c2e6b4bcb4f65f68239bd7432185c16ee68a2e80b738a87
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

/* func_0811836C: 0x0811836C-0x08118500 (404 bytes) */

typedef struct {
    u16 phase;
    u16 unknown_02;
    void *actor;
    u8 *ready;
    u8 unknown_0C[8];
    u16 slot;
} Descriptor;
typedef struct {
    s16 x, y;
    u16 offset;
    u8 slot;
    u8 palette;
    u8 *ready;
    u8 *object;
    void *actor;
    void *transfer;
    void *input_actor;
} Payload;
typedef struct { u16 colors[16]; } Palette;

extern const Palette gSpritePalette[];
extern void *func_080DD4A4(void *, u8);
extern void *func_080DD748(void *, s16 *, s16 *, s16 *);
extern u8 func_080DBC18(void *, u32);
extern void func_080DBEB4(void *, u8);
extern void RemoveSprite(void *);
extern int func_080DE488(void *);
extern u8 func_080DBC58(void *, u32);
extern void *FadePaletteToMix(u16, u16, u16, u16, u8, u8);
extern void *FreeFinishedPaletteEffect(void *);
extern u32 func_080DBD30(void *, u8 *, u8 *);
extern u32 func_080DBD48(void *);
extern u32 CreateAnimatedSprite(u32, u32, u16, u8, s16, s16, s16, s16, s16, u16);
extern void SetSpriteFlipX(u8 *, u8);
extern void SetSpriteFlipY(u8 *, u8);
extern void SetSpriteOamPriority(u8 *, u8);
extern void *FadePaletteToColors(int, u16, u16, const u16 *);

u32 func_0811836C(void *task, Descriptor *descriptor, Payload *payload)
{
    u8 first, second;
    u32 resource;
    u32 frame;

    switch (descriptor->phase) {
    case 0:
        payload->input_actor = descriptor->actor;
        payload->ready = descriptor->ready;
        payload->slot = descriptor->slot;
        *payload->ready = 0;
        payload->actor = func_080DD748(func_080DD4A4(payload->input_actor, payload->slot),
                                     &payload->x, &payload->y, 0);
        payload->offset = payload->slot * 2;
        break;
    case 1:
        if (payload->actor) {
            func_080DBC18(payload->actor, payload->palette);
            func_080DBEB4(payload->actor, 1);
        }
        if (payload->object) {
            RemoveSprite(payload->object);
            payload->object = 0;
        }
        break;
    case 0x100:
        if ((u8)func_080DE488(payload->actor)) {
            payload->palette = func_080DBC58(payload->actor, (u8)(payload->slot + 7));
            payload->transfer = FadePaletteToMix(0x171 + payload->slot * 16, 15, 12, 0x7FFF, 16, 16);
            descriptor->phase++;
        }
        break;
    case 0x101:
        payload->transfer = FreeFinishedPaletteEffect(payload->transfer);
        if (!payload->transfer) {
            resource = func_080DBD30(payload->actor, &first, &second);
            frame = func_080DBD48(payload->actor);
            payload->object = (u8 *)CreateAnimatedSprite(resource, 0, 0, 0,
                payload->x, (s16)(payload->y + 8), 0, (s16)frame, 7, 6);
            SetSpriteFlipX(payload->object, first);
            SetSpriteFlipY(payload->object, second);
            SetSpriteOamPriority(payload->object, 1);
            payload->transfer = FadePaletteToColors(0x100 + (payload->slot + 7) * 16, 16, 20,
                gSpritePalette[payload->palette].colors);
            *payload->ready = 1;
            descriptor->phase++;
        }
        break;
    case 0x102:
        payload->transfer = FreeFinishedPaletteEffect(payload->transfer);
        if (!payload->transfer) {
            func_080DBEB4(payload->actor, 0);
            descriptor->phase++;
        }
        break;
    case 0x103:
        break;
    }
    return 0;
}
