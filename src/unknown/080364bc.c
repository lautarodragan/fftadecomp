typedef unsigned char u8;
typedef unsigned int u32;

extern volatile u8 gSaveData[];

/* Return the first of five selector-field slots, or 0xffffffff if absent. */
u32 FindSceneSelectorFieldSlot(u32 selector_value)
{
    u32 selector = (u8)selector_value;
    u32 slot;
    u32 field_offset;
    volatile u8 *record;
    u32 compared_selector;
    volatile u8 *save_base;

    /* The separate success label retains the retail early-return layout. */
    if (selector != 0)
        goto scan_records;
    goto no_match;

record_found:
    return slot;

scan_records:
    slot = 0;
    /* Keep the save base, compared byte, and field offset in retail registers. */
    save_base = gSaveData;
    compared_selector = selector;
    field_offset = 0x2e36;
    record = save_base + field_offset;

    do {
        u32 stored_selector = *record;
        stored_selector = (stored_selector << 27) >> 27;
        if (stored_selector == compared_selector)
            goto record_found;
        record += 6;
        slot++;
    } while ((int)slot <= 4);

no_match:
    return 0xffffffff;
}
