/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: 6b07e0a673d4ac15c5c45abb51cefd2b6be73f94
 * Original file: src/08003D20.c
 * Original SHA-256: fe3ea2f68990744b21abbac22a32677df682d47fa5d02f6da822b2352ce73510
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 */

#include "link/link.h"

extern LinkState gLink;

/* Both sides must be idle. The other side needs no call of its own: the data appears
 * at destination in its memory. Returns 0 when it cannot start. */
u32 SendLinkData(const void *source, void *destination, u16 halfwords)
{
    LinkState *link = &gLink;
    u8 *step = &link->step;

    if (LINK_STEPS(link) != LINK_BOTH_IDLE || link->connected != LINK_BOTH_ANSWERED)
        return 0;
    {
    unsigned int progress = 0;

    *step = LINK_READY;
    link->source = (u16 *)source;
    link->destination = destination;
    link->send_pieces = (halfwords + 5) / 6;
    link->send_count = halfwords;
    link->send_position = progress;
    link->sent_pieces = progress;
    *step = LINK_SEND;
    return 1;
    }
}
