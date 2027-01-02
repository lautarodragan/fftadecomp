#include "abi/upstream/shubshub/pin-f6df61ff/ffta.h" /* Imported from https://github.com/shubshub/fftadecomp, commit f6df61ff17768901c47265fab4b261ca541e802c; src/08003B1C.c; original SHA256 08203d0f6c0c4056e8b7de0b8eb95490b82e104e833f4caa689119a0f8193674; original notices retained; no additional license grant. */

// Complete [0x08003B1C, 0x08003D20): 516 bytes, 181 instructions.

typedef struct {
    u8 mode;
    u8 unknown_01[0x11F];
    u16 unknown_120;
    u16 unknown_122;
    u8 phase;
    u8 flags;
    u16 step;
} LinkState;

extern u32 gLinkReceived;
extern LinkState gLink;
extern u16 data_030034D8;
extern u16 data_03002B68;
extern u16 gLinkMessageIn[];
extern u16 gLinkMessageOut[];
extern void CpuSet(const void *source, void *destination, u32 control);
extern u32 IsLinkMessage(const char *string);
extern u32 SendLinkMessage(const char *input);

/* The first eight statements are the body of the merged ResetLinkPhrase.  Both
 * calls are inlined, and cross-jumping keeps one copy of the block from
 * 0x08003CA6; each case keeps its own data_03002B68 store (0x08003C52,
 * 0x08003C9E).  The fills use sp+0 and sp+2. */
static inline void reset_link(void)
{
    u16 first_fill;
    u16 second_fill;

    data_03002B68 = 0;
    gLink.step = gLink.mode == 8 ? 0 : 5;
    gLinkMessageIn[0] = 0;
    gLinkMessageOut[0] = 0;
    first_fill = 0;
    CpuSet(&first_fill, &gLinkMessageIn[1], 0x01000006);
    second_fill = 0;
    CpuSet(&second_fill, &gLinkMessageOut[1], 0x01000006);
    gLink.phase = 0x17;
    gLink.unknown_120 = 0;
    gLink.unknown_122 = 0;
}

s32 ExchangeLinkPhrase(const char *first, const char *second)
{
    if (gLinkReceived != 3)
        return 0;
    if (gLink.phase != 1 && gLink.flags != 1)
        return 0;
    switch (gLink.step) {
    case 0:
        data_030034D8 = 0;
        gLink.phase = 1;
        gLink.step = 1;
        break;
    case 1:
        gLink.phase = 1;
        if (data_030034D8++ > 5)
            gLink.step = 10;
        break;
    case 10:
        if (IsLinkMessage(first)) {
            SendLinkMessage(second);
            gLink.step = 11;
        } else {
            SendLinkMessage(first);
        }
        break;
    case 11:
        data_030034D8 = 0;
        gLink.step = 12;
        SendLinkMessage(second);
        break;
    case 12:
        if (data_030034D8++ > 15 || gLink.flags == 1) {
            reset_link();
            return 1;
        }
        SendLinkMessage(second);
        break;
    case 5:
        if (IsLinkMessage(first)) {
            SendLinkMessage(first);
            gLink.step = 6;
        }
        break;
    case 6:
        if (IsLinkMessage(second)) {
            reset_link();
            return 1;
        }
        SendLinkMessage(first);
        break;
    }
    return 0;
}
