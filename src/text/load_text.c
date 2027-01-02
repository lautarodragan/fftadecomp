/* 0x08013E9C LoadText */
#include "text/text.h"

extern u32 DecompressLz(void *destination, const void *source);
extern u16 ExpandCompactText(void *destination, const u8 *source);
extern u16 ExpandText(void *destination, const u8 *source);

/* workspace: room for the decompressed entry. unused gets 0, both may be 0. Returns the
 * number of bytes written. */
u16 LoadText(void *destination, const u8 *table, void *workspace, u16 entry, u8 *unused,
             u8 *lines)
{
    const u8 *source = table + entry * 2;
    const u8 *text = table + *(const u16 *)source;
    u32 compact;
    u32 compressed;
    u16 length;

    if (lines)
        *lines = TEXT_ENTRY_LINES(*(const u16 *)text);
    if (unused)
        *unused = 0;
    compact = *(const u16 *)text & TEXT_ENTRY_COMPACT;
    compressed = (*(const u16 *)text & TEXT_ENTRY_COMPRESSED) >> 1;
    source = text + 2;
    if (compressed) {
        DecompressLz(workspace, source);
        source = workspace;
    }
    if (compact)
        length = ExpandCompactText(destination, source);
    else
        length = ExpandText(destination, source);
    if (!compressed && length > 511)
        length -= 512;
    return length;
}
