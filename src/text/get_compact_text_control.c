/* 0x0801439C GetCompactTextControl */
#include "text/text.h"

/* 0x92 is unused. */
u8 GetCompactTextControl(u8 code)
{
    switch (code) {
    case 0x88: return TEXT_NEW_LINE;
    case 0x89: return TEXT_SPACE;
    case 0x8A: return TEXT_CLEAR;
    case 0x8B: return TEXT_FAST;
    case 0x8C: return TEXT_SLOW;
    case 0x8D: return TEXT_WAIT_LAST;
    case 0x8E: return TEXT_WAIT;
    case 0x8F: return TEXT_UNUSED_B;
    case 0x90: return TEXT_WAIT_FOR_CALLER;
    case 0x91: return TEXT_AUTO;
    case 0x95: return TEXT_ALIGN_RIGHT;
    case 0x80: return TEXT_VARIABLE;
    case 0x82: return TEXT_COLOR;
    case 0x86: return TEXT_PAUSE;
    case 0x87: return TEXT_CHARACTER_NAME;
    case 0x83:
    case 0x84: return TEXT_FORMAT_F;
    case 0x81: return TEXT_ICON;
    case 0x93: return TEXT_MOVE_LEFT;
    case 0x94: return TEXT_MOVE_RIGHT;
    case 0x96: return TEXT_SOUND;
    default: return 0;
    }
}
