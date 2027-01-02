/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/08004FF4.c
 * Original SHA-256: a5194211290d16ccfe61e3f6c50deb0f5e6952b6fd6dca1ef9fb24660b06386f
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
#include "abi/interfaces/08001fec_bindings.h"

extern const char data_03002892[];
extern u32 strlen(const char *string);
extern s32 memcmp(const char *left, const char *right, u32 count);

u32 IsLinkMessage(const char *string)
{
    if (strlen(string) <= 1) {
        return 0;
    }
    if (memcmp(string, data_03002892, strlen(string)) == 0) {
        return 1;
    }
    return 0;
}
