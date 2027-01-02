/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ece7856b4816550174d46a7e6e9b246a5a70a54c
 * Original file: src/0813D4A0.c
 * Original SHA-256: 1cc2794047efedd2eb83c78a36b56316d3fa3c1484e220138e01bcf2215b1ede
 * Authorship: upstream contributors; existing notices retained.
 * No additional license grant is inferred. Local verification recorded in data/upstream-imports.json.
 */
#include "abi/interfaces/08001fec_bindings.h"

typedef struct {
    const void *first;
    const void *second;
    u8 unknown_08[4];
    const void *third;
    u16 id;
    u8 unknown_12[4];
    u8 mode;
    u8 unknown_17[5];
} Definition;

typedef struct {
    u8 unknown_00[0x8004];
    u8 entries[20][144];
    u16 ids[20];
    u8 active[20];
} DisplayState;

extern DisplayState *gTitleWork;
extern const Definition data_083A9058[];
extern void StartOpeningAnimation(void *entry, const void *first, const void *second,
                         const void *third, u8 mode);

void StartOpeningActor(u8 index)
{
    StartOpeningAnimation(gTitleWork->entries[index],
                  data_083A9058[index].first, data_083A9058[index].second,
                  data_083A9058[index].third, data_083A9058[index].mode);
    gTitleWork->ids[index] = data_083A9058[index].id;
    gTitleWork->active[index] = 1;
}
