/* 0x080023D0 CancelKeyRepeat */
#include "engine/keys.h"

/* A list calls it when it has moved, so that the next step waits again. */
void CancelKeyRepeat(Keys *keys)
{
    if (keys->flags & KEYS_NEXT_DELAY)
        keys->timer = keys->next_delay;
    keys->repeat = 0;
}
