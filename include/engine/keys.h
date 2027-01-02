#ifndef FFTA_ENGINE_KEYS_H
#define FFTA_ENGINE_KEYS_H

#include "ffta/unsigned_types.h"

enum Key {
    KEY_A = 0x001, KEY_B = 0x002, KEY_SELECT = 0x004, KEY_START = 0x008,
    KEY_RIGHT = 0x010, KEY_LEFT = 0x020, KEY_UP = 0x040, KEY_DOWN = 0x080,
    KEY_R = 0x100, KEY_L = 0x200,
    KEY_DIRECTIONS = 0x0F0
};

enum KeyFlag {
    KEYS_ACCUMULATE = 0x01,     /* keep pressed and repeat until someone has read them */
    KEYS_REPEAT = 0x02,
    KEYS_REPEAT_AS_PRESSED = 0x04,
    KEYS_WERE_READ = 0x08,      /* with KEYS_ACCUMULATE: start again at the next read */
    KEYS_EVEN_WHEN_LATE = 0x10, /* also when a routine is still running */
    KEYS_HELD_LONG = 0x20,
    KEYS_FIRST_DELAY = 0x40,    /* waiting for the first repetition */
    KEYS_NEXT_DELAY = 0x80      /* repeating */
};

/* Filled by ReadKeys once per frame. */
typedef struct Keys {
    u16 held;                   /* down now */
    u16 pressed;                /* went down in this frame */
    u16 repeat;                 /* pressed, and again while a direction is held */
    u8 repeat_key;              /* number of that direction key, 1 to 10, or 0 */
    u8 flags;                   /* enum KeyFlag */
    u16 repeat_mask;            /* KEY_DIRECTIONS */
    u8 first_delay;             /* frames; option Cursor Speed */
    u8 next_delay;
    u16 last_directions;
    u8 timer;
    u8 hold_limit;
    u8 hold_count;
} Keys;

extern Keys gKeys;

#endif
