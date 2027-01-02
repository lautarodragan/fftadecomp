#include "abi/upstream/shubshub/headers-bad4d0d19d61/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/0808118C.c; SHA256 0bd45e84967e0bd45677f57fdbda6f95270ae0da84bca22c07765d3fa661b438; upstream contributors; original notices retained; no additional license grant inferred. Local adaptation: hex dump removed from a comment. */

typedef struct {
    u8 unknown_00[0x16];
    u8 value;
} Owner0808118C;

typedef struct {
    u32 unknown_00;
    Owner0808118C *owner;
    u16 x;
    u16 y;
    u16 counter;
    u16 unknown_0e;
    u8 flags;
} Control0808118C;

typedef struct {
    u8 unknown_00;
    u8 layer;
    u8 unknown_02[0x32];
    s8 x;
    s8 y;
    u8 unknown_36[0x12];
    s8 x_offset;
    s8 y_offset;
    u8 unknown_4a[2];
} Render0808118C;

typedef struct {
    u8 unknown_000[0x44d];
    u8 field_44d;
    u8 unknown_44e[0x18b6];
    u8 field_1d04;
} Context0808118C;

extern Context0808118C *data_03002818;
extern Render0808118C data_030009E0[];
extern const u8 gScrollArrowImage[];
extern u16 GetDownArrowY(const Control0808118C *control);
extern void DrawSprite(const void *source, s32 x, s32 y, u8 variant,
                         u8 flip_x, u8 flip_y, u8 flag_28, u8 flag_29,
                         u32 value, u8 mode, const void *transform);

/* Complete target [0x0808118C, 0x080812E8): 348 bytes, 160 instructions.
 */
void func_0808118C(u32 index, void *context)
{
    Control0808118C *control = context;

    if (data_03002818->field_44d == 2 && data_030009E0[6].x <= 30)
        return;
    if (data_03002818->field_44d == 1 && data_03002818->field_1d04 > 7)
        return;

    if (control->flags & 4) {
        DrawSprite(gScrollArrowImage,
            (data_030009E0[index].x + data_030009E0[index].x_offset - 1) * 8 +
                control->x,
            (data_030009E0[index].y + data_030009E0[index].y_offset - 1) * 8 +
                control->y - ((control->counter >> 3) & 1),
            0, 0, 0, 0, 0, 0, data_030009E0[index].layer, 0);
    }
    if (control->flags & 8) {
        DrawSprite(gScrollArrowImage,
            (data_030009E0[index].x + data_030009E0[index].x_offset - 1) * 8 +
                control->x,
            GetDownArrowY(control) +
                (data_030009E0[index].y + data_030009E0[index].y_offset - 1) * 8 +
                ((control->counter >> 3) & 1),
            0, 0, 0, 0, 1, 0, data_030009E0[index].layer, 0);
    }
    control->counter++;
}
