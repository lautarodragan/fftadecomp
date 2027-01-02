/* Imported from https://github.com/shubshub/fftadecomp; commit e1149cf7e771448e8d531abeded13923916237fc; src/08018E20.c; SHA256 73a2e8cc8a82aa1b940e5a40696f12a77fd0d2cc7acbee309bf7114d4a69f21e; upstream contributors; original notices retained; no additional license grant inferred. */
/* 0x08018E20 WriteDispatchedUnitName */
#include "text/text_variables.h"
#include "game/state.h"

enum { CLAN_UNITS = 24 };

/* Unit offset 0x16: the mission on which the unit is away. */
#define UNIT_MISSION(unit) (*(const u16 *)((const u8 *)(unit) + 0x16))

/* The clan and gTextContext as one object, as the original reaches them here. */
typedef struct {
    Unit units[CLAN_UNITS];
    u8 unknown_18c0[0x2050 - 0x18C0];
    TextContext context;
} ClanAndContext;

extern ClanAndContext gClanAndContext __asm__("g_state_02000080");

u32 WriteDispatchedUnitName(u8 *output)
{
    const Unit *unit = gClanAndContext.units;
    s32 i;

    for (i = 0; i < CLAN_UNITS; i++, unit++) {
        TextContext *context = &gClanAndContext.context;

        if (UNIT_MISSION(unit) == (context->subject.mission
                              ? context->subject.mission->mission : context->number_0c))
            break;
    }
    if (i == CLAN_UNITS)
        CopyText(output, gNames[NAME_NONE]);
    else
        CopyText(output, unit->name);
    return 0;
}
