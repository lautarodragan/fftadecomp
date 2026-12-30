typedef unsigned int u32;
void CoreFrontier_0002BD44(u32 *destination, const u32 *source)
{
    const u32 *input = source;
    u32 *output = destination;
    int word = 0;
    /* Native outer-loop address and counter lifetimes begin with real inputs. */
    do {
        u32 pixels = *input++;
        u32 overwrite = 0;
        u32 nibble = 15;
        u32 *next = output;
        u32 previous = *next++;
        const u32 *saved_input = input;
        int saved_word = word + 1;
        int position = 7;
        /* Preserve loaded words and the postincrement cursor across nibble work. */
        do {
            if (pixels & nibble)
                overwrite |= nibble;
            --position;
            nibble <<= 4;
        } while (position >= 0);
        *output = (previous & ~overwrite) | pixels;
        input = saved_input;
        output = next;
        word = saved_word;
    } while (word <= 7);
}
