typedef unsigned char u8;
typedef unsigned int u32;

extern volatile u8 gSaveData[];
extern void UpdateSceneSelectorRecordFields(u32 selector_value);

/* Refresh a record, then store the current selector after the five records. */
void UpdateCurrentSceneSelectorValue(u32 selector_value)
{
    register u32 selector __asm__("r4") = selector_value;
    volatile u8 *current;
    u32 offset;
    register u32 previous __asm__("r2");
    u32 mask;

    /* Keep the original byte truncation after copying the argument to r4. */
    __asm__ volatile ("" : "+r" (selector));
    selector = (u8)selector;
    UpdateSceneSelectorRecordFields(selector);

    current = gSaveData;
    offset = 0x2e54;
    current += offset;

    selector &= 0x1f;
    previous = *current;
    mask = 32;
    __asm__ volatile ("" : "+r" (mask));
    mask = (u32)-mask;
    mask &= previous;
    mask |= selector;
    *current = (u8)mask;
}
