/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/08141570.c
 * Original SHA-256: 65a9b8820aa7e0763d33fea0c5a6b76a38a870dbbfa1faea217da36d388fffdc
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 * It replaces a local reconstruction that needed register asm pins or empty
 * asm barriers.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

struct Song08141570 {
    const void *header;
    u16 music_player;
    u16 priority;
};

extern u8 data_020084D8;
extern u8 data_0200F2E0[];
extern u8 data_0200F320[];
extern const struct Song08141570 g_table_0814BB48[];
extern void func_081458AC(void *player, const void *song);

/* Target: [0x08141570, 0x081415C0), 80 bytes, 30 instructions. */
void func_08141570(s32 player_id, u16 song_id)
{
    void *player = 0;

    if (data_020084D8 & 2) {
        switch (player_id) {
        case 1:
            player = data_0200F2E0;
            break;
        case 2:
            player = data_0200F320;
            break;
        }
        {
            const struct Song08141570 *songs = g_table_0814BB48;

            if (player != 0)
                func_081458AC(player, songs[song_id].header);
        }
    }
}
