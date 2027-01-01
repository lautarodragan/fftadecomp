typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;

struct UnitPoolRecord {
    u8 unknown_000[4];
    u8 id;
    u8 unknown_005[0x103];
};

extern struct UnitPoolRecord gUnitPoolA[12];
extern struct UnitPoolRecord gUnitPoolB[24];

/* Search the two observed unit pools in retail priority order. */
struct UnitPoolRecord *FindUnitPoolRecordById(u32 requested_id)
{
    u8 unit_id = (u8)requested_id;
    struct UnitPoolRecord *record;
    s32 slot;
    s32 count;

    if (unit_id <= 1)
        return 0;
    record = gUnitPoolA;
    count = 12;
    for (slot = 0; slot < count; slot++, record++) {
        if (record->id == unit_id)
            return record;
    }
    record = gUnitPoolB;
    count = 24;
    for (slot = 0; slot < count; slot++, record++) {
        if (record->id == unit_id)
            return record;
    }
    return 0;
}
