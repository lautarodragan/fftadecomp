typedef unsigned char u8;
typedef unsigned int u32;
typedef void (*CopyBytes)(void *, const void *, u32);
extern CopyBytes PairBlockCopyCell;
void TaskConstructor45_0002807C(u8 *destination_arg, const u8 *source_arg)
{
    u8 *destination = destination_arg;
    const u8 *source = source_arg;
    int group = 0;
    do {
        int saved_group;
        const u8 *second_source;
        u8 *second_destination;
        const u8 *first_source;
        u8 *first_destination;
        int column;
        ++group;
        /* The original spills this initialized snapshot across copy calls.
           The preceding counter value is dead until reloaded at the latch. */
        saved_group = group;
        second_source = source + 32;
        second_destination = destination + 128;
        first_source = source;
        first_destination = destination;
        column = 3;
        do {
            CopyBytes *first_cell = &PairBlockCopyCell;
            CopyBytes first_callback;
            int step;
            first_callback = *first_cell;
            first_callback(first_destination, first_source, 32);
            PairBlockCopyCell(second_destination, second_source, 32);
            second_source += 64;
            second_destination += 32;
            first_source += 64;
            first_destination += 32;
            step = -1;
            column += step;
        } while (column >= 0);
        source += 256;
        destination += 256;
        group = saved_group;
    } while (group <= 1);
}
