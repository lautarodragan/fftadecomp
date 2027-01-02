 /* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/0800221C.c; SHA256 89263522c4cd29dc71a3df1f087c080a0a0a9cf4af2db639f0f41976c4025ef5; upstream contributors; original notices retained; no additional license grant inferred. */

#include "ffta/types.h"
#include "engine/keys.h"
#include "engine/routines.h"
#include "engine/system.h"

enum { RESET_KEYS = KEY_A | KEY_B | KEY_SELECT | KEY_START, KEY_COUNT = 10 };

/* The 1-based index of the lowest key in keys & mask, or 0 when there is
 * none; the ROM has it twice (0x0800230E-0x0800232C, 0x08002380-0x0800239E). */
static inline u8 first_key(u16 keys, u16 mask)
{
    u16 bit;
    u16 i;

    keys &= mask;
    bit = 1;
    for (i = 0; i < KEY_COUNT; i++) {
        if (bit & keys)
            return i + 1;
        bit <<= 1;
    }
    return 0;
}

void ReadKeys(Keys *state, u16 keys)
{
    if (!gSystem.running)
        return;

    if (keys == RESET_KEYS) {
        /* ResetOnRequest does it in the next V-blank. */
        gSystem.reset_code_low = RESET_CODE_LOW;
        gSystem.reset_code_high = RESET_CODE_HIGH;
        for (;;)
            ;
    }

    if (!(state->flags & KEYS_EVEN_WHEN_LATE) && gMainRoutines.current_slot != NO_CURRENT_SLOT)
        return;

    if (state->flags & KEYS_ACCUMULATE) {
        if (state->flags & KEYS_WERE_READ) {
            state->pressed = keys & ~state->held;
            state->repeat = state->pressed & ~state->repeat_mask;
            state->held = keys;
            state->flags ^= KEYS_WERE_READ;
        } else {
            state->pressed = (keys & ~state->held) | state->pressed;
            state->repeat = (state->pressed & ~state->repeat_mask) | state->repeat;
            state->held |= keys;
        }
    } else {
        state->pressed = keys & ~state->held;
        state->repeat = state->pressed & ~state->repeat_mask;
        state->held = keys;
    }

    keys &= KEY_DIRECTIONS;
    if ((state->flags & KEYS_REPEAT) && state->last_directions == keys) {
        if (keys != 0 && state->hold_count >= state->hold_limit) {
            state->flags |= KEYS_HELD_LONG;
        } else {
            state->flags &= ~KEYS_HELD_LONG;
            state->hold_count++;
        }

        if (!(state->flags & (KEYS_FIRST_DELAY | KEYS_NEXT_DELAY))) {
            state->timer = state->first_delay;
            state->flags |= KEYS_FIRST_DELAY;
            state->repeat |= keys & state->repeat_mask;
            state->repeat_key = first_key(keys, state->repeat_mask);
            if (state->flags & KEYS_REPEAT_AS_PRESSED)
                state->pressed = keys & ~state->held;
        } else {
            state->repeat_key = 0;
            if (state->flags & KEYS_FIRST_DELAY) {
                if (state->timer == 0) {
                    /* The ROM stores the zero timer back
                     * (strb r1, [r4, #0xe] at 0x0800234C). */
                    state->timer = 0;
                    state->flags = (state->flags ^ KEYS_FIRST_DELAY) | KEYS_NEXT_DELAY;
                } else {
                    state->timer--;
                }
            } else if (state->flags & KEYS_NEXT_DELAY) {
                if (state->timer != 0) {
                    state->timer--;
                } else {
                    state->timer = state->next_delay;
                    state->repeat |= keys & state->repeat_mask;
                    state->repeat_key = first_key(keys, state->repeat_mask);
                    if (state->flags & KEYS_REPEAT_AS_PRESSED)
                        state->pressed = keys & ~state->held;
                }
            }
        }
    } else if (!(keys & state->last_directions)) {
        state->flags &= KEYS_ACCUMULATE | KEYS_REPEAT | KEYS_REPEAT_AS_PRESSED | KEYS_WERE_READ;
        state->timer = 0;
        state->hold_count = 0;
        state->repeat_key = 0;
    }
    state->last_directions = keys;
}
