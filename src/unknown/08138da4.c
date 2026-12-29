/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/08138DA4.c
 * Original SHA-256: 3c0add0711411a879a78daf4cb04fd72f58985aaeef24b32ee8c30641ef61ab4
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 * It replaces a local reconstruction that needed register asm pins or empty
 * asm barriers.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

/* Complete [0x08138DA4, 0x08138E80): 220 bytes, 85 instructions. */
typedef struct {
    u8 unknown_000[0x105];
    u8 first;
    u8 second;
} State08138DA4;

extern u32 func_0808B8E4(u32, u32, u32, u32);
extern void func_0808B7C0(u32, u32, u32, u32, u32);

void func_08138DA4(State08138DA4 *state, u32 mode)
{
    u32 id = 4;
    u32 tile;

    if (mode == 1) {
        tile = 0x209;
        func_0808B7C0(4, func_0808B8E4(4, 1, 1, 3), tile, 11, 0xb000);
    } else if (mode == 2) {
        tile = 0x269;
        func_0808B7C0(5, func_0808B8E4(5, 1, 1, 3), tile, 11, 0xb000);
    } else {
        if (state->second) {
            tile = 0x269;
            id = 5;
        } else
            tile = 0x209;
        func_0808B7C0(id, func_0808B8E4(id, 1, 1, 3), tile, 11, 0xc000);
        if (state->first) {
            tile = 0x269;
            id = 5;
        } else {
            tile = 0x209;
            id = 4;
        }
        func_0808B7C0(id, func_0808B8E4(id, 1, 1, 3), tile, 11, 0xb000);
    }
}
