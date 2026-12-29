/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/0812F48C.c
 * Original SHA-256: 6b935e0c231393ed489b467b9b3bb7127c3f31c564f92cd95bc6a3c53df47cbd
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 * It replaces a local reconstruction that needed register asm pins or empty
 * asm barriers.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

typedef struct Unit Unit;
extern u32 func_080CCD50(u16 identifier, u8 field);
extern u8 func_080CD50C(const Unit *unit);
extern s32 func_080CA7A4(u16 identifier, u8 selector);

static inline u8 alternate_field(u16 identifier)
{
    if (identifier == 0 || func_080CCD50(identifier, 29))
        return 0;
    return 1;
}

/* Target: complete [0x0812F48C, 0x0812F528), 156 bytes, 72 instructions. */
s16 func_0812F48C(const Unit *unit, s16 value, u16 identifier, u16 fallback,
                  u16 unused)
{
    s32 result = value;
    u32 category = alternate_field(identifier);

    switch (func_080CD50C(unit)) {
    case 1:
        if (category == 0)
            result = (result * 307) >> 8;
        break;
    case 3:
        if (category == 1)
            result = (result * 307) >> 8;
        break;
    case 4:
        if (identifier != 0 && func_080CCD50(identifier, 2))
            result = (result * 332) >> 8;
        break;
    case 7:
        if (identifier == 0 && fallback != 0 &&
            func_080CA7A4(fallback, 6) == 1)
            result = (result * 307) >> 8;
        break;
    }
    return result;
}
