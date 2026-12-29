/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/08001244.c
 * Original SHA-256: 626bb674ac4812479c14f456834eda99f3fbc3cad2f654c6984efb5ead1e5703
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 */
#include "abi/upstream/shubshub/pin-ee15e505/oam_lists.h"

void func_08001244(void)
{
    HideEntries(data_03002F68[data_03002F58], data_03002F60[data_03002F58]);
    HideEntries(data_03003170[data_03002F58], data_03003168[data_03002F58]);

    data_03002F60[data_03002F58] = data_03003168[data_03002F58] = 0;
}
