/* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/0801ED24.c; SHA256 719cacc061e9564e48cabfe3ccb5afa9087fd0d69e4d1ee6d510942d61769ee3; upstream contributors; original notices retained; no additional license grant inferred. */
/* 0x0801ED24 WriteTilemapRuns */
#include "map/map_runs.h"

/* Without screens: to the whole map in RAM. With them: only the part of 32 by 32 tiles from
 * screen_x, screen_y, each layer to its own screen. Every entry is two tiles. Returns where to
 * go on when the budget is used up, 0 at the end. */
const u8 *WriteTilemapRuns(const u8 *runs, const void *dictionary, u8 flags,
                           u16 *front_screen, u16 *back_screen, u16 screen_x,
                           u16 screen_y, s16 budget)
{
    u16 *destination;
    const u16 *short_entries;
    u16 x_on_map;
    u16 y_on_map;
    u8 has_short_entries;
    u8 has_long_indices;
    u8 to_screen;
    u8 *tilemaps;

    destination = 0;
    to_screen = 0;
    tilemaps = GetMapTilemap(0);
    short_entries = dictionary;
    has_short_entries = flags & RUNS_SHORT_ENTRIES;
    if (flags & RUNS_LONG_INDICES)
        has_long_indices = 1;
    else
        has_long_indices = 0;

    if (flags & RUNS_ALL_AT_ONCE)
        budget = 0;
    if (front_screen != 0 || back_screen != 0)
        to_screen = 1;

    x_on_map = 0;
    y_on_map = 0;
    for (;;) {
        u16 offset = runs[0] | (runs[1] << 8);
        s16 count;
        s16 i;

        runs += 2;
        if (to_screen) {
            x_on_map = (offset >> 1) & 0x3f;
            y_on_map = (offset >> 1) >> 6;
            if (offset >= 0x2000)
                y_on_map -= 0x40;
        }

        if (dictionary != 0) {
            count = *runs++;
            if (to_screen) {
                if (y_on_map >= screen_y + 32) {
                    runs += count;
                    if ((runs[0] | runs[1]) == 0)
                        goto end;
                    continue;
                }
            } else {
                destination = (u16 *)(tilemaps + offset);
            }

            for (i = 0; i < count; i++) {
                u32 index;
                u32 pair;

                if (has_long_indices) {
                    index = runs[0] | (runs[1] << 8);
                    runs += 2;
                } else {
                    index = *runs++;
                }

                if (has_short_entries) {
                    pair = short_entries[index];
                    if (pair & 0x80008000) {
                        pair |= short_entries[index + 1] << 16;
                        pair &= 0x7fff7fff;
                    } else {
                        pair |= (pair + 1) << 16;
                    }
                } else {
                    pair = ((const u32 *)dictionary)[index];
                }

                if (to_screen) {
                    s16 x;
                    s16 y;
                    u16 position;

                    destination = 0;
                    x = x_on_map + i * 2;
                    y = y_on_map;
                    if (x > 63) {
                        x -= 64;
                        y++;
                    }
                    x -= screen_x;
                    y -= screen_y;
                    position = x + (y << 5);
                    if (offset < 0x2000) {
                        if (front_screen != 0)
                            destination = front_screen + position;
                    } else {
                        if (back_screen != 0)
                            destination = back_screen + position;
                    }

                    if (destination != 0) {
                        if (x >= 0 && x < 32 && y >= 0 && y < 32)
                            *destination = pair;
                        destination++;
                        if (x + 1 >= 0 && x + 1 < 32 && y >= 0 && y < 32)
                            *destination = pair >> 16;
                    }
                } else {
                    *(u32 *)destination = pair;
                    destination += 2;
                }
            }

            if ((runs[0] | runs[1]) == 0)
                goto end;
            if (budget != 0) {
                budget -= count * 4;
                if (budget <= 0)
                    return runs;
            }
        } else {
            count = runs[0] | (runs[1] << 8);
            count >>= 2;
            runs += 2;
            for (i = 0; i < count; i++) {
                u32 pair = runs[0] | (runs[1] << 8) |
                           (runs[2] << 16) | (runs[3] << 24);
                runs += 4;
                *(u32 *)destination = pair;
                destination += 2;
            }
            if ((runs[0] | runs[1]) == 0)
                goto end;
            if (budget != 0) {
                budget -= count * 4;
                if (budget <= 0)
                    return runs;
            }
        }
    }
end:
    return 0;
}
