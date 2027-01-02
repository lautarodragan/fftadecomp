/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/08018E94.c
 * Original SHA-256: c4b03be69ff79306ceb9a89928de8de32d4bceae3c1f694e4ad04aa972fcdb3d
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
/* 0x08018E94 WriteMissionItemName */
#include "text/text_variables.h"

extern const u8 *GetMissionItemName(u32 mission_item) __asm__("func_080CB524");

u32 WriteMissionItemName(u8 *output)
{
    CopyText(output, GetMissionItemName(gTextContext.number_0c));
    return 0;
}
