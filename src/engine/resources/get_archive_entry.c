/* Byte-identical upstream C import: c9e042201cbff2afeb0108cda849e8eb036ee382.
 * Linkage aliases only; no emitted instructions or helper implementations.
 * Local adaptation: hex dump removed from a comment. */

#define GetArchiveEntry GetArchiveEntry
/* GetArchiveEntry - 0x080071A8, 60 bytes (0x080071A8 .. 0x080071E4)
 *
 * MATCHED byte-for-byte with: agbcc -mthumb-interwork -O2
 *
 * The function ends at the interworking return `pop {r1}; bx r1` on
 * 0x080071E0/0x080071E2; the next function (CountArchiveEntries) starts at
 * 0x080071E4, so the indexed span is right.
 *
 * The object this walks has a header and a table of offsets:
 *   +0x00 u8    kind - 2 selects the narrow table
 *   +0x02 u16   count - read by CountArchiveEntries (`ldrh r0, [r0, #2]`)
 *   +0x04       the table itself
 * For kind == 2 the table entries are 16-bit offsets, otherwise they are
 * 32-bit ones.  The result is the table base plus the indexed offset, and
 * an out-of-range index gives 0.
 *
 * The count and the index are both u16, so the range test is unsigned
 * (`blo`), and the table base is recomputed in each arm.  The parameter is
 * used directly for the narrow table and through a widened copy for the
 * wide one, which is what puts the index in two registers.
 */
#include "ffta/types.h"

u16 CountArchiveEntries(void *a);

u8 *GetArchiveEntry(u8 *a, u16 b)
{
    u32 index = b;
    u32 count = CountArchiveEntries(a);
    u8 *result;

    if (b >= count)
        return 0;
    if (a[0] == 2) {
        u8 *base = a + 4;
        result = base + *(u16 *)(base + b * 2);
    } else {
        u8 *base = a + 4;
        result = base + *(u32 *)(base + index * 4);
    }
    return result;
}
