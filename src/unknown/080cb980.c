#include "ffta/unsigned_types.h"
#include "asset_addresses.h"

#define ITEM_ICON_ARCHIVE ((const u8 *)ITEM_ICON_ARCHIVE_ADDRESS)

extern void DecodeDictionaryEntries(const u8 *archive, u8 *destination,
                                    u16 entry_index, u32 decode_mode);

void LoadItemIconGraphic(u8 *destination, u16 entry_index)
{
    DecodeDictionaryEntries(ITEM_ICON_ARCHIVE, destination,
                            entry_index, 1);
}
