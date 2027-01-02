/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 11946243ba373da48154ed04cb3bb31e52dad97b
 * Original file: src/0801D980.c
 * Original SHA-256: 97966ec7b71957902a8c624f796a28ddc995cfc8be3ecb163ce0145ff6566a83
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred.
 */
/* 0x0801D980 LoadBackdrop */
#include "map/map.h"

extern const u16 gBackdrops[];
extern void CpuSet(const void *source, void *destination, u32 control);

typedef struct {
    u16 color_count;
    u16 scroll_length;
    u16 top;
    u16 colors[1];
} Backdrop;

enum { BACKDROP_LINES = 160 };

/* Returns the first colour, or 0 for a map without backdrop. */
u16 LoadBackdrop(u16 number, u8 at_vblank)
{
    MapBackdrop *backdrop = &gMapBackdrop;
    const u16 *offsets;
    const Backdrop *data;
    const u16 *colors;

    if (backdrop->number == 0xFF)
        return 0;
    offsets = gBackdrops;
    data = (const Backdrop *)((const u8 *)offsets + offsets[number]);
    colors = data->colors;
    if (at_vblank != 0) {
        backdrop->changed = 1;
        backdrop->source = colors;
    } else {
        u16 *buffer = gBackdropColors;
        u16 first;

        CpuSet(colors, buffer, BACKDROP_LINES + 1);
        first = *buffer;
        buffer += BACKDROP_LINES;
        *buffer = first;
    }
    backdrop->color_count = data->color_count;
    backdrop->top = data->top;
    backdrop->bottom = data->top + data->scroll_length - 1;
    backdrop->first = colors;
    backdrop->last = colors + backdrop->color_count - BACKDROP_LINES;
    backdrop->number = number;
    return colors[0];
}
