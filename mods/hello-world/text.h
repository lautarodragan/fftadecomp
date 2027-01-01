/* Write ASCII text in the game's own encoding. "\n" is a new line, "\f" waits for
 * a button and starts a new page. Characters without a known glyph become spaces.
 * Returns the number of bytes written; no terminator is added. */
extern u32 WriteAsciiText(u8 *destination, const char *text);
