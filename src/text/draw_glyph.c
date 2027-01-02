/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/0801360C.c
 * Original SHA-256: b6717c30ba6e8eab3bc379453e4256982aceb552ad02fcdb3501e5f0f0469735
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
#include "ffta/types.h"

typedef struct {
    u32 unknown_00;
    u8 *output_cursor;
    u16 pixel_cursor;
    u8 glyph_style;
    u8 unknown_0B[0x205];
    u8 glyph_scratch[1];
} TextGlyphLayoutView;

s16 LoadGlyphInColor(void *glyph_scratch, s16 requested_glyph_index, u8 glyph_style);
void MergeGlyphColumn(u8 *context, s32 word_column, s32 source_block, s32 pixel_shift);
void WriteGlyphColumn(TextGlyphLayoutView *context, u32 source_column, u32 destination_column);
void CopyGlyphColumn(TextGlyphLayoutView *context, u32 destination_column, u32 source_column);
void ClearGlyphColumns(TextGlyphLayoutView *context, s32 first_column, s32 column_count);

/* Complete target: [0x0801360C, 0x08013728), 284 bytes. */
void DrawGlyph(TextGlyphLayoutView *context, s32 requested_glyph_index);

void DrawGlyph(TextGlyphLayoutView *context, s32 requested_glyph_index)
{
    s32 pixel_shift = context->pixel_cursor & 7;
    s32 glyph_width = LoadGlyphInColor(context->glyph_scratch, requested_glyph_index, context->glyph_style);
    s32 remaining_pixels = glyph_width;
    s32 column_index = 0;
    s32 occupied_pixels;

    if (pixel_shift == 0) {
        occupied_pixels = glyph_width;
        if (remaining_pixels > 0) {
            do {
                MergeGlyphColumn((u8 *)context, column_index, column_index, 0);
                WriteGlyphColumn(context, column_index, column_index);
                remaining_pixels -= 8;
                if (remaining_pixels < 0) {
                    break;
                }
                column_index++;
            } while (remaining_pixels > 0);
        }
    } else {
        MergeGlyphColumn((u8 *)context, 0, 0, pixel_shift);
        WriteGlyphColumn(context, 0, 0);
        {
            s32 after_first_column = glyph_width - 8;
            remaining_pixels = after_first_column + pixel_shift;
        }
        occupied_pixels = pixel_shift + glyph_width;
        if (remaining_pixels > 0) {
            column_index = 1;
            do {
                if (column_index <= 1) {
                    MergeGlyphColumn((u8 *)context, column_index, column_index, pixel_shift);
                }
                WriteGlyphColumn(context, column_index, column_index);
                remaining_pixels -= 8;
                if (remaining_pixels < 0) {
                    break;
                }
                column_index++;
            } while (remaining_pixels > 0);
        }
    }

    pixel_shift = occupied_pixels;
    context->pixel_cursor += glyph_width;
    context->output_cursor += (pixel_shift & 0xFFF8) * 8;
    if (column_index) {
        CopyGlyphColumn(context, 6, column_index - 1);
    } else {
        CopyGlyphColumn(context, 6, 0);
    }
    if ((pixel_shift & 7) == 0) {
        ClearGlyphColumns(context, 0, 0);
    } else {
        CopyGlyphColumn(context, 7, column_index);
        if (column_index) {
            CopyGlyphColumn(context, 0, column_index);
            ClearGlyphColumns(context, 1, column_index);
        }
    }
}
