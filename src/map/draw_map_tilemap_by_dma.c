/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/0801B7F8.c
 * Original SHA-256: 0eec98a873d5449ddb0f1e75af8415567fad2afe5bd31dbbe8c71aa907f58bf6
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 * Local adaptation: hex dump removed from a comment.
 */
#include "abi/interfaces/08001fec_bindings.h"

typedef struct State0801B7F8 State0801B7F8;

extern void DrawMapTilemap(State0801B7F8 *state, void *first, void *second,
                          void *buffer, void *secondary_buffer, u8 enabled);

/* 0x0801B7F8 - 28 bytes.
 */
void DrawMapTilemapByDma(State0801B7F8 *state, void *first, void *second,
                   void *buffer, void *secondary_buffer, u8 enabled)
{
    DrawMapTilemap(state, first, second, buffer, secondary_buffer, enabled);
}
