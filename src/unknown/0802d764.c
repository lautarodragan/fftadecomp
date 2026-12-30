typedef unsigned char u8;
typedef unsigned short u16;
extern u8 UnitPairGameState[];

u8 CountOccupiedSelectionRecordIds(void)
{
    int count = 0;
    const u8 *game = UnitPairGameState;
    unsigned int bound;

    bound = game[0x3c32];
    if (count < (int)bound) {
        unsigned int table_offset = 0x3c34;
        const u16 *records;
        int remaining;
        records = (const u16 *)(game + table_offset);
        remaining = bound;
        do {
            if (*records != 0)
                ++count;
            ++records;
            --remaining;
        } while (remaining != 0);
    }
    return count;
}
