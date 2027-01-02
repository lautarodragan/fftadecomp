/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/080191B0.c
 * Original SHA-256: 50849da3067898c054359280d01816cb6c38074abb8788333cb6ce7ba5180d2a
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
/* 0x080191B0 WriteMissionName */
#include "text/text_variables.h"

extern const u8 *GetScriptText(u8 number) __asm__("func_080CEB34");

u32 WriteMissionName(u8 *output)
{
    if (gTextContext.use_script_text != 0)
        CopyText(output, GetScriptText(gTextContext.script_text));
    else
        CopyText(output, gMissionNames[TEXT_MISSION]);
    return 0;
}
