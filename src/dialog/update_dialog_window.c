/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/08011EA4.c
 * Original SHA-256: 7866cc923ce2d926b64d3019201fabc96b70bfb3db53714331bfd24b03f3968a
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
/* 0x08011EA4 UpdateDialogWindow */
#include "dialog/dialog.h"

u8 UpdateDialogWindow(void)
{
    return UpdateWindow(&gDialog->window);
}
