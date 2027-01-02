#include "abi/upstream/shubshub/pin-f6df61ff/ffta.h" /* Imported shubshub/fftadecomp f6df61ff17768901c47265fab4b261ca541e802c src/08013A5C.c; original notices retained; no additional license grant. Local adaptation: hex dump removed from a comment. */

/* 0x08013A5C..0x08013A86: 42 bytes.
 */
typedef struct {
    u8 unknown_00[0x13];
    u8 mode;
} State08013A5C;

extern State08013A5C g_state_020020D0;
extern const u8 data_084966B0[];

u8 func_08013A5C(u16 index)
{
    u8 result;

    if (g_state_020020D0.mode == 0)
        result = data_084966B0[(s16)index];
    else
        result = 0x10;
    return result;
}
