#include "abi/upstream/shubshub/pin-f6df61ff/ffta.h" /* Imported shubshub/fftadecomp f6df61ff17768901c47265fab4b261ca541e802c src/08019814.c; original notices retained; no additional license grant. */

typedef struct TextSource08019814 TextSource08019814;

typedef struct {
    u32 unknown_00;
    const TextSource08019814 *selection;
} State08019814;

extern State08019814 gTextContext;
extern const u8 *const g_table_08526680[];
extern const u8 *func_080CA1BC(const TextSource08019814 *source);
extern u16 CopyText(u8 *destination, const u8 *text);

/* Complete [0x08019814, 0x0801984A): 54 bytes, 20 instructions. */
u32 WriteUnitRecordName(u8 *destination)
{
    const TextSource08019814 *selection = gTextContext.selection;
    const u8 *text = func_080CA1BC(selection);

    if (selection == 0)
        CopyText(destination, g_table_08526680[0]);
    else
        CopyText(destination, text);
    return 0;
}
