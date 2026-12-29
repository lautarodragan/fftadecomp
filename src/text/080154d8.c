/* func_080154D8: [0x080154D8, 0x080157A8), 720 bytes, pure C.
 * Draws an encoded text script into a text window: glyph pairs (high bit
 * set), '@' commands (new line at width * 64 bytes, spacing, cursor moves,
 * name and reference expansions read through a resume pointer, and '@g'
 * icons through RenderTextCommandIcon, whose header names this caller).
 * Written from the opcode-skeleton sibling src/unknown/08015110.c (77%).
 *
 * Both style tests read `(s16)flags & 0x820`: the original loads the mask
 * into one register and copies it (movs r2,#0x82; lsls #4; adds r1,r2,#0)
 * before the AND, the shape of an AND done in HImode; `flags & 0x820` on the
 * u16 parameter loads the mask straight into the AND operand.  The glyph
 * pair's u16 cast before `& 0x7FFF` gives the same copy (as in 08015110).
 * The icon tile base is a local computed before the call's other
 * arguments, as the original orders them. */
#include "text/command_icon.h"

typedef struct {
    u8 unknown_00[0x13];
    u8 unknown_13;
} TextSpacingStateView;

extern TextSpacingStateView gTextSpacingState __asm__("g_state_020020D0");

extern void BeginTextLine(TextIconCursorView *cursor, void *destination) __asm__("func_08013528");
extern void SetTextStyle(TextIconCursorView *cursor, u8 style) __asm__("func_080137C0");
extern void DrawTextGlyph(TextIconCursorView *cursor, s32 glyph) __asm__("func_0801360C");
extern void AdvanceTextCursor(TextIconCursorView *cursor, s32 amount) __asm__("func_08013728");
extern u8 ExpandNameToken(u8 *destination, u8 code) __asm__("func_08018CEC");
extern u16 ExpandNativeReferenceTextToken(u8 *destination, u8 index) __asm__("func_0801624C");

void func_080154D8(TextIconCursorView *cursor, u8 *buffer, const u8 *text, u8 width,
                   u8 x, u8 y, u8 spacing, TextIconSurfaceView *surface, u16 flags)
{
    const u8 *p = text;
    const u8 *resume = 0;
    u8 *line = buffer;
    u8 name[0x2C];
    u8 c;

    gTextSpacingState.unknown_13 = spacing;
    BeginTextLine(cursor, buffer);
    if ((s16)flags & 0x820)
        SetTextStyle(cursor, 5);

    for (;;) {
        c = *p;
        if (c == 0) {
            if (resume) {
                p = resume;
                resume = 0;
                continue;
            }
            gTextSpacingState.unknown_13 = 0;
            return;
        }
        if (c & 0x80) {
            DrawTextGlyph(cursor, (u16)((c << 8) | p[1]) & 0x7FFF);
            p += 2;
        } else if (c == '@') {
            switch (p[1]) {
            case 'a':
            case 'b':
            case 'k':
            case 'p':
            case 'u':
            case 'w':
            case 'x':
                p += 2;
                break;
            case 'c':
                gTextSpacingState.unknown_13 = 0;
                return;
            case 'n':
                line += width << 6;
                BeginTextLine(cursor, line);
                if ((s16)flags & 0x820)
                    SetTextStyle(cursor, 5);
                p += 2;
                break;
            case 's':
                AdvanceTextCursor(cursor, gTextSpacingState.unknown_13 ? 16 : 6);
                p += 2;
                break;
            case '<':
                AdvanceTextCursor(cursor, -p[2]);
                p += 3;
                break;
            case '>':
                AdvanceTextCursor(cursor, p[2]);
                p += 3;
                break;
            case '!':
            case 't':
                p += 3;
                break;
            case '%':
                ExpandNameToken(name, p[2]);
                p += 3;
                resume = p;
                p = name;
                break;
            case 'r':
                ExpandNativeReferenceTextToken(name, p[2]);
                p += 3;
                resume = p;
                p = name;
                break;
            case 'g':
                {
                    u16 base = (buffer - surface->tiles) >> 5;

                    RenderTextCommandIcon(p[2], cursor, surface, width, x, y, base, flags);
                }
                p += 3;
                break;
            }
        }
    }
}
