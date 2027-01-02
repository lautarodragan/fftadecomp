/* 0x08013B7C SetUpWindowLabels */
#include "windows/window.h"

struct WindowSetup {
    u8 unknown_00[12];
    union {
        u16 both;
        struct {
            u8 first;
            u8 second;
        } each;
    } labels;
};

/* buffer: room for both labels, 192 bytes for the first. */
void SetUpWindowLabels(const struct WindowSetup *setup, Window *window, u8 *buffer)
{
    if (setup->labels.both != 0) {
        u8 *tiles = buffer;

        SetWindowLabels(window, setup->labels.each.first, setup->labels.each.second);
        if (setup->labels.each.first != 0)
            LoadWindowLabel(window, tiles, 1);
        if (setup->labels.each.second != 0) {
            tiles = buffer + 192;
            LoadWindowLabel(window, tiles, 0);
        }
    }
}
