#include "ffta/types.h"
#include "text.h"

/* The first line of the first scene: entry 0 of that scene's text table. */
#define OPENING_SCENE_TEXT ((const u8 *)0x089C1580)

/* Puts a page of our own in front of the opening line.
 * Returns the number of bytes written; 0 for every other text. */
u32 WriteHelloWorld(u8 *destination, const u8 *table, u16 entry)
{
    if (table != OPENING_SCENE_TEXT || entry != 0)
        return 0;
    return WriteAsciiText(destination, "HOLA MUNDO!\nSoy un mod en C.\f");
}
