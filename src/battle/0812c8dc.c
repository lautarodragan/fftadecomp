/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/0812C8DC.c
 * Original SHA-256: 05e901f64287127ab6bb20bbe0b3937c4e132952ae0e9e96abc1a2ba0bdeccf8
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 * It replaces a local reconstruction that needed register asm pins or empty
 * asm barriers.
 */
#include "abi/upstream/shubshub/pin-ee15e505/positioned_equipment.h"

extern s32 func_0812F0D8(const void *unit, u16 *entries);

/* Inlined copy of func_0812EF94 (src/0812EF94.c). */
static inline s32 positioned_chance(struct Unit *source, struct Unit *target, u16 entry,
                                    u8 mode, u8 option)
{
    s32 result = GetPhysicalHitChance(source, target, entry, (s8)source->x, (s8)source->y,
                               (s8)target->x, (s8)target->y, (s8)target->direction,
                               mode, option);

    if (result != 0 && func_080CDA64(target))
        result = 100;
    return result;
}

/* 0812C8DC..0812C95E, 130 bytes. */
s32 func_0812C8DC(const void *source, const void *target, u32 mode, u32 unused)
{
    u8 position_mode = mode;
    u16 entries[2];
    u16 entry;

    func_0812F0D8(source, entries);
    entry = entries[0];
    return positioned_chance((struct Unit *)source, (struct Unit *)target, entry,
                             position_mode == 1, 1);
}
