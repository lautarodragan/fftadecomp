/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 11946243ba373da48154ed04cb3bb31e52dad97b
 * Original file: src/08088FEC.c
 * Original SHA-256: e8a57e7b0689d04bbf1ecd70793b0a80db82e17d1a88c4d30cbcab458a0e98b3
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred.
 * Local adaptation: hex dump removed from a comment.
 */
#include "abi/interfaces/08001fec_bindings.h"

typedef struct {
    u8 unknown_00;
    u8 x;
    u8 y;
    u8 field_03;
    u8 field_04;
    u8 field_05;
    u8 field_06;
    u8 field_07;
} NavigationEntry08088FEC;

typedef struct {
    u32 active : 1;
    u32 enabled : 1;
    u32 visible : 1;
    u32 palette : 4;
    u32 unknown_07 : 1;
    u32 mode : 2;
    u32 variant : 1;
    u32 style : 2;
    u32 pending : 1;
    u32 reserved : 4;
    u32 unknown_12 : 14;
    NavigationEntry08088FEC entries[32];
    u8 count;
    u8 option;
    u8 selection;
    u8 unknown_107;
    u16 timer;
    u16 delay;
    u8 counter;
    u8 graphic;
    u8 state;
    u8 unknown_10F;
    u8 width;
    u8 height;
} DisplayObject08088FEC;

typedef struct {
    u32 unknown_00;
    u8 *surface;
} RenderState08088FEC;

extern RenderState08088FEC data_03000E30;
extern void func_0804C788(u8 *base, u16 index, u8 lo, u8 hi);
extern void func_08141540(u16 sound);

/* Complete target: [0x08088FEC, 0x080891BC), 464 bytes.
 */
u32 func_08088FEC(DisplayObject08088FEC *object, u16 input)
{
    u8 next;

    object->pending = 0;
    if (object->graphic != 0xFF && !object->active) {
        func_0804C788(data_03000E30.surface, object->graphic,
                     object->width, object->height);
        return 0;
    }
    if (input & 0x80) {
        u8 *option = &object->option;
        next = object->entries[*option].field_07;
        if ((next & 0x80) && !object->visible)
            return 0;
        func_08141540(0x6D);
        object->selection = *option;
        *option = next & 0x7F;
        object->width = object->entries[next].x;
        object->height = object->entries[next].y;
        object->unknown_107 = object->entries[next].field_03;
        return 1;
    } else if (input & 0x40) {
        u8 *option = &object->option;
        next = object->entries[*option].field_06;
        if (!(next & 0x80) || object->visible) {
            func_08141540(0x6D);
            object->selection = *option;
            *option = next & 0x7F;
            object->width = object->entries[next].x;
            object->height = object->entries[next].y;
            object->unknown_107 = object->entries[next].field_03;
            return 1;
        }
        return 0;
    } else if (input & 0x10) {
        u8 *option = &object->option;
        next = object->entries[*option].field_05;
        if ((next & 0x80) && !object->enabled)
            return 0;
        func_08141540(0x6D);
        object->selection = *option;
        *option = next & 0x7F;
        object->width = object->entries[next].x;
        object->height = object->entries[next].y;
        object->unknown_107 = object->entries[next].field_03;
        return 1;
    } else if (input & 0x20) {
        u8 *option = &object->option;
        next = object->entries[*option].field_04;
        if ((next & 0x80) && !object->enabled)
            return 0;
        func_08141540(0x6D);
        object->selection = *option;
        *option = next & 0x7F;
        object->width = object->entries[next].x;
        object->height = object->entries[next].y;
        object->unknown_107 = object->entries[next].field_03;
        return 1;
    }
    {
        u8 *entry;

        next = object->option;
        entry = (u8 *)object + next * 8;

        object->width = entry[5];
        object->height = entry[6];
    }
    return 0;
}
