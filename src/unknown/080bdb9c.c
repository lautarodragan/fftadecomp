typedef unsigned char u8;

struct BattleRecordSource {
    u8 x : 4;
    u8 y : 4;
} __attribute__((packed));

/* Unpack the record's first byte; either output may alias it. */
void GetBattleRecordSource(const struct BattleRecordSource *record, u8 *source_x, u8 *source_y)
{

    *source_x = record->x;
    *source_y = record->y;
}
