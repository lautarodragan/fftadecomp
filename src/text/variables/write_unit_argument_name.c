/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/08018DF0.c
 * Original SHA-256: 03d77df74c47d49204341964396c146005d578b3806138b2a174ce65b0f65c3d
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
/* 0x08018DF0 WriteUnitArgumentName */
#include "text/text_variables.h"

u32 WriteUnitArgumentName(u8 *output)
{
    const u8 *const *unit = gTextContext.object.unit;

    if (unit == 0)
        CopyText(output, gNames[NAME_NONE]);
    else
        CopyText(output, unit[0]);
    return 0;
}
