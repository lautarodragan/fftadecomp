/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/080D2F2C.c
 * Original SHA-256: ebee8dfc74dd1bf7623cbc64548ac648c17595c2102f4964c46c83f49ba01c60
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 * It replaces a local reconstruction that needed register asm pins or empty
 * asm barriers.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

/* Complete target: [0x080D2F2C, 0x080D2F78), 76 bytes.
 * 10b500230a48021c84328424640017211078002800d00133121901390029f7da052b
 * 09dd03480021f6f70efb08e0000000000002a705000003480121f6f704fb10bc01bc
 * 00470000a7050000
 */
typedef struct {
    u8 unknown_00[0x84];
    u8 value;
    u8 unknown_85[0x83];
} RecordFlagView080D2F2C;

extern RecordFlagView080D2F2C g_state_02000000[24];
extern void func_080C9574(u16 bitIndex, u16 enabled);

void func_080D2F2C(void)
{
    s32 count = 0;
    s32 index;

    for (index = 0; index < 24; index++) {
        if (g_state_02000000[index].value != 0)
            count++;
    }
    if (count > 5)
        func_080C9574(0x5A7, 0);
    else
        func_080C9574(0x5A7, 1);
}
