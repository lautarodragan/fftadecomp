/* Complete target: [0x08037E28, 0x08037F0C), 228 bytes, 100 instructions.
 */
#include "abi/upstream/shubshub/pin-f6df61ff/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit f6df61ff17768901c47265fab4b261ca541e802c; src/08037E28.c; original SHA256 ffd9026cbc11bbe4bb2bded6ed787318a1aeac625f08f4ae814ef31a61378ae4; original notices retained; no additional license grant. Local adaptation: hex dump removed from a comment. */

typedef struct {
    u8 unknown_00[0x18];
    u16 field_18;
    u16 field_1A;
} ClampState08017B68;

typedef struct {
    u8 unknown_00[0x30];
    u16 object_id;
    u8 unknown_32[4];
    u8 field_36;
    u8 unknown_37[0x41];
    ClampState08017B68 list;
    u8 unknown_94[0x38];
} Record08037E28;

typedef struct {
    u8 unknown_000[0x954];
    Record08037E28 records[0];
} State08037E28;

typedef struct {
    u8 unknown_00[0x1C];
    u16 *second_plane;
    u8 unknown_20[0x16];
    s8 plane_stride;
    u8 unknown_37[0x12];
    s8 field_49;
    s8 width;
    s8 height;
} Window08037E28;

extern State08037E28 *g_state_03002810;
extern Window08037E28 data_030009E0[];
extern u16 func_08017B68(ClampState08017B68 *state, u32 index);

void func_08037E28(s32 slot, u16 selection)
{
    u16 *values;
    u16 window;
    s32 column;

    g_state_03002810->records[slot].field_36 =
        func_08017B68(&g_state_03002810->records[slot].list,
                     (s8)selection);
    window = g_state_03002810->records[slot].object_id;
    /* lsls r6, r6, #1 at 0x08037E7A doubles the stride before the remainder
     * call, the (field_15 << 1) of func_08017B9C (src/08017B9C.c). */
    values = data_030009E0[window].second_plane
        + (data_030009E0[window].plane_stride << 1)
        * (data_030009E0[window].field_49
           + (s16)selection % (data_030009E0[window].height >> 1));

    for (column = 1; column < data_030009E0[window].width; column++) {
        values[0] = (values[0] & 0x0FFF) + 0xB000;
        values[data_030009E0[window].plane_stride] =
            (values[data_030009E0[window].plane_stride] & 0x0FFF) + 0xB000;
        values++;
    }
}
