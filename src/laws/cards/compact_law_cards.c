/* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/080CC2B4.c; SHA256 c514904d06c22513adebc7137e914e29c0ca8d4f833e5520d3829669d91a539d; upstream contributors; original notices retained; no additional license grant inferred. Local adaptation: hex dump removed from a comment. */
/* 0x080CC2B4 CompactLawCards */
#include "laws/functions.h"

/* Each free place takes the next card behind it.
 *
 * `place` is formed at the top of the inner loop: the ROM loads the address of
 * gLawCards a second time there. gLawCards[i] inside the if is 80 bytes. */
void CompactLawCards(void)
{
    u8 i;
    u8 next;

    for (i = 0; i < CARRIED_LAW_CARDS_MAX; i++) {
        if (gLawCards[i] == 0) {
            for (next = i + 1; next < CARRIED_LAW_CARDS_MAX; next++) {
                u16 *place = &gLawCards[i];

                if (gLawCards[next] != 0) {
                    *place = gLawCards[next];
                    gLawCards[next] = 0;
                    break;
                }
            }
        }
    }
}
