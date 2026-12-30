#include "symbol-map/unknown_rom.h"
const void **LookupOperationProgramTable(u32 bank, u32 selector) __asm__("Remaining38_00021004");
const void **LookupOperationProgramTable(u32 bank, u32 selector)
{
    u32 encoded_selector = selector;
    unsigned char **banks = (unsigned char **)data_08390E44;
    unsigned char *base;
    u32 offset;
    base = banks[bank];
    switch ((int)(encoded_selector & 3)) {
    case 1:
    case 2:
        offset = (encoded_selector & ~3U) * 6 + 12;
        break;
    default:
        offset = (encoded_selector & ~3U) * 6;
        break;
    }
    return (const void **)(base + offset);
}
