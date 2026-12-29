/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/08141540.c
 * Original SHA-256: c164a1a3f5b7ad033de556ddf8b95d920f6222d3ffcf868eb7d72ba4f595f07d
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 * It replaces a local reconstruction that needed register asm pins or empty
 * asm barriers.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

struct Song08141540 {
    const void *header;
    u16 music_player;
    u16 priority;
};

extern u8 data_020084D8;
extern u8 data_0200F320[];
extern const struct Song08141540 g_table_0814BB48[];
extern void func_081458AC(void *player, const void *song);

/* Complete target: [0x08141540, 0x08141570), 48 bytes.
 * 00b50004030c0748017802200840002806d00548054ad9008918096804f0a6f901bc0047d884000220f3000248bb1408
 */
void func_08141540(u16 song_id)
{
    if (data_020084D8 & 2) {
        void *player = data_0200F320;
        const struct Song08141540 *songs = g_table_0814BB48;

        func_081458AC(player, songs[song_id].header);
    }
}
