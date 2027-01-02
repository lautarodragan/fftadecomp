/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/08A39774.c
 * Original SHA-256: b15acb92c1d64a93e16f91cfbfa5a885a2e186cc2f22110df40ace7667376ded
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 * It replaces a local reconstruction that needed empty asm barriers.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

typedef struct ObjectNode08A39774 {
    u8 unknown_000[0x15C];
    struct ObjectNode08A39774 *left;
    struct ObjectNode08A39774 *right;
    struct ObjectNode08A39774 *parent;
} ObjectNode08A39774;

extern u32 data_03005F2C;
extern s32 IsObjectBehind(const ObjectNode08A39774 *current,
                         const ObjectNode08A39774 *node);

/* Insert the object under the root supplied by the caller at 0x0808F1C6. */
void InsertObjectByDepth(ObjectNode08A39774 *current, ObjectNode08A39774 *node)
{
    node->left = 0;
    node->right = 0;
    if (current == 0) {
        data_03005F2C = (u32)node;
        return;
    }

    for (;;) {
        if (IsObjectBehind(current, node)) {
            if (current->right != 0) {
                current = current->right;
            } else {
                current->right = node;
                node->parent = current;
                return;
            }
        } else {
            if (current->left != 0) {
                current = current->left;
            } else {
                current->left = node;
                node->parent = current;
                return;
            }
        }
    }
}
