/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08015858.c
 * Original SHA-256: 98843554aaa0636dd0825acdc2b0dce566d984de2df574f3df3d8e7bd2aef18e
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */
/* 0x08015858 PlaceMissionTextTiles */
#include "text/text_variables.h"

/* The page with the mission details: a title, a line below it, and the page number. */

extern u8 GetGameFlag(u16 bitIndex) __asm__("func_080C9540");
extern u32 GetMissionProperty(u16 id, u32 field) __asm__("func_080CE4DC");

enum {
    MISSION_PROPERTY_TYPE = 2,
    MISSION_PROPERTY_RANK = 4
};

void PlaceMissionTextTiles(u16 *, u8, u8, u8, u8, u8, u16, u8);
void PlaceMissionTextTiles(u16 *tilemap, u8 x, u8 y, u8 width, u8 lines,
                           u8 stride, u16 first_tile, u8 palette)
{
    u16 *row;
    u16 entry;
    u16 tilemap_offset;
    u16 column;
    u16 line;
    s32 i;
    u16 line_stride;
    u32 gap_before_last_line = 0;

    tilemap_offset = stride * y + x;
    row = tilemap + tilemap_offset;
    entry = first_tile + (palette << 12);
    line_stride = stride * 2;
    entry += 4;
    for (column = 2; column < width; column++) {
        row[column] = entry++;
        (row + stride)[column] = entry++;
    }

    if (!(gTextContext.mode == 4 && gTextContext.use_script_text)
        && (GetGameFlag(TEXT_MISSION + 0x2FF)
            || (TEXT_MISSION == 0x1A && GetGameFlag(0x36)))) {
        {
            for (i = 0; i < 6; i++)
                (row + width - 6)[i] = 0xD089 + i;
        }
    }

    if (!(gTextContext.mode == 4 && gTextContext.use_script_text)) {
        {
            for (i = 0; i < 4; i++)
                (row + stride - 5 + width)[i] = 0xD081 + i;
        }
        (row + stride)[width - 1] = 0xD01E
            + GetMissionProperty(TEXT_MISSION, MISSION_PROPERTY_RANK);
    }

    row += line_stride;
    for (column = 0; column < width; column++)
        row[column] = 0xC050;
    row[-1] = 0xC051;
    row[width] = 0xC451;

    if (gTextContext.mode != 3) {
        row += (lines - 2) * line_stride;
        {
            for (i = 0; i < 3; i++)
                (row + stride - 6 + width)[i] = 0xD085 + i;
        }
        (row + stride)[width - 3] = 0xD01F + gTextContext.page;
        (row + stride)[width - 2] = 0xD088;
        (row + stride)[width - 1] = 0xD01E + gTextContext.page_count;
    }

    row = tilemap + (u16)(stride * y + x) + 3 * stride;
    if (GetMissionProperty(TEXT_MISSION, MISSION_PROPERTY_TYPE) == 3) {
        if (gTextContext.page == 1)
            gap_before_last_line = 1;
    } else if (gTextContext.page == 2) {
        gap_before_last_line = 1;
    }

    if (gap_before_last_line) {
        for (line = 1; line < lines - 3; line++) {
            for (column = 0; column < width; column++) {
                row[column] = entry++;
                (row + stride)[column] = entry++;
            }
            row += line_stride;
        }
        for (column = 0; column < width; column++)
            row[column] = 0;
        row += stride;
        for (column = 0; column < width; column++) {
            row[column] = entry++;
            (row + stride)[column] = entry++;
        }
    } else {
        for (line = 1; line < lines - 1; line++) {
            for (column = 0; column < width; column++) {
                row[column] = entry++;
                (row + stride)[column] = entry++;
            }
            row += line_stride;
        }
    }
}
