/* 0x08019A50 FindHelpText */
#include "dialog/dialog.h"

struct HelpTextRange {
    u8 kind;
    u8 unknown_01;
    u16 first;
    u16 last;
    u16 unknown_06;
};

extern const struct HelpTextRange gHelpTextRanges[];

/* Help texts are numbered over all their tables, in this order: commands, abilities,
 * combos, skill sets, jobs, items, mission items, laws, trade goods, towns. */
void FindHelpText(u32 number_arg, u8 *kind, u16 *entry)
{
    u16 number = (u16)number_arg;
    const struct HelpTextRange *range = gHelpTextRanges;
    int i = 0;

    do {
        if (range->first <= number && number <= range->last) {
            *kind = range->kind;
            *entry = number - range->first;
            break;
        }
        ++i;
        ++range;
    } while (i <= 10);
}
