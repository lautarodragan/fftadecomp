/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/080008E0.c
 * Original SHA-256: 4114fd7478b06d420c0c792302f965ac732b49ce70e9d047b054bc002b521b7e
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "abi/upstream/shubshub/ffta.h"

struct DmaRequest080008E0 {
    const void *source;
    void *destination;
    u32 control;
    u8 state;
    u8 flags;
    u16 unknown_0E;
};

struct DmaRegisters080008E0 {
    const void *source;
    void *destination;
    u32 control;
};

extern u16 gMainRoutines;
extern u16 gDmaReserved[4];
extern struct DmaRequest080008E0 gHBlankDmaRequests[4];
extern struct DmaRequest080008E0 gHBlankDmas[4];
extern struct DmaRegisters080008E0 *const gDmaRegisters[4];

void UpdateHBlankDmas(void)
{
    s32 i;

    for (i = 0; i < 4; i++) {
        if (gDmaReserved[i] != 0)
            continue;
        if (gMainRoutines == 1 && (gHBlankDmaRequests[i].flags & 0x80))
            continue;
        switch (gHBlankDmaRequests[i].state) {
        case 0:
            gHBlankDmas[i].state = 0;
            break;
        case 1:
            gHBlankDmaRequests[i].state = 3;
            gHBlankDmas[i] = gHBlankDmaRequests[i];
            break;
        case 2:
            gHBlankDmaRequests[i].state = 0;
            gHBlankDmas[i].state = 0;
            break;
        }
    }
    for (i = 0; i < 4; i++) {
        struct DmaRequest080008E0 *request = &gHBlankDmas[i];
        struct DmaRegisters080008E0 *registers;

        if (gDmaReserved[i] != 0 || request->state != 3)
            continue;
        registers = gDmaRegisters[i];
        registers->control = 0;
        registers->source = request->source;
        registers->destination = request->destination;
        registers->control = request->control;
    }
}
