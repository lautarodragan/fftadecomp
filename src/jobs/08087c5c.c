typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;

#define W2_OFFSETOF(type, member) ((u32)&(((type *)0)->member))
extern void RetailCall_081443FC(void *destination, const void *source, u32 byte_count);
typedef void (*UnitAreaInitializer)(void *, u32);
extern UnitAreaInitializer UnitAreaInitializers[];
extern u8 UnitField01AboveOne(const void *record);
extern void ApplyUnitJob(void *record, u8 candidate_value);
extern u32 ReadUnitRecordPropertyAndSlot(const void *record, u8 *slot);
extern void BattleStateDependency_00005318(const void *source, void *destination,
                                          u8 table_value, u32 one);
extern void BiosCpuSet(const void *source, void *destination, u32 halfword_count);

/* Layout reference: shubshub/fftadecomp aac1e134, src/08087B30.c.
 * Only physical +0x80, stride0x108/+4 are transferred. Current accessed fields
 * below come from 08087C5C itself, not a global semantic reconstruction. */
struct UnitRecord08087C5C {
    u8 unknown00[4];
    u8 field04, field05, unknown06, field07;
    u8 unknown08[34];
    u16 clear_fields[5];
    u8 callback_area[212];
};
struct GameState08087C5C {
    u8 unknown00[0x80];
    struct UnitRecord08087C5C units[24];
};
typedef char unit_size_is264[(sizeof(struct UnitRecord08087C5C)==264)?1:-1];
typedef char clear_field_offset42[(W2_OFFSETOF(struct UnitRecord08087C5C,clear_fields)==42)?1:-1];
typedef char callback_offset52[(W2_OFFSETOF(struct UnitRecord08087C5C,callback_area)==52)?1:-1];
typedef char units_offset128[(W2_OFFSETOF(struct GameState08087C5C,units)==128)?1:-1];
extern struct GameState08087C5C OriginalGameState;




/* Own ROM access proves row stride14 and byte member+2; no row count guessed. */
extern const u8 ThresholdRows08087C5C[][14];
typedef char threshold_row_size14[(sizeof(ThresholdRows08087C5C[0])==14)?1:-1];


/* Same fixed-ROM table view as adjacent08087B30; full32bit index retained. */
extern const u8 PortraitVariantRows08087C5C[][2];
typedef char portrait_row_size2[(sizeof(PortraitVariantRows08087C5C[0])==2)?1:-1];


extern const u8 data_083B5A5C[];
extern u8 data_02003CB0[640];


void CoreScene34_00087C5C(u32 unit_selector, s32 candidate_count,
                          const u8 *candidate_bytes, u8 *derived_bytes)
{
    struct UnitRecord08087C5C unit;
    u8 slot;
    u8 unit_index = unit_selector;
    u32 threshold;
    u32 job;
    s32 field;
    s32 i;

    unit = OriginalGameState.units[unit_index];
    threshold = 0;
    for (field = 0; field < 5; ++field)
        unit.clear_fields[field] = 0;
    UnitAreaInitializers[0](unit.callback_area, 156);

    job = unit.field04;
    if (UnitField01AboveOne(&unit)) {
        const u8 *row = ThresholdRows08087C5C[unit.field04];

        threshold = row[2];
    }
    unit.field04 = 1;
    unit.field05 = unit.field07;

    for (i = 0; i < candidate_count; ++i) {
        void *tiles;
        u8 candidate;

        if (i <= 7)
            tiles = (void *)(0x06011000 + i * 640);
        else
            tiles = (void *)(0x06015300 + (i - 8) * 640);

        candidate = candidate_bytes[(candidate_count - i) % candidate_count] & 0x7f;
        if (candidate == threshold)
            unit.field04 = job;
        else
            unit.field04 = 1;
        ApplyUnitJob(&unit, candidate);
        {
            u32 row = ReadUnitRecordPropertyAndSlot(&unit, &slot);

            *derived_bytes++ = slot;
            BattleStateDependency_00005318(data_083B5A5C, data_02003CB0,
                PortraitVariantRows08087C5C[row][0], 1);
        }
        BiosCpuSet(data_02003CB0, tiles, 320);
    }
}
