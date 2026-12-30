#ifndef INITIAL_PROGRESSION_DEFAULTS_INTERFACES_H
#define INITIAL_PROGRESSION_DEFAULTS_INTERFACES_H
#include "ffta/unsigned_types.h"
extern u8 gInitialProgressionSave[];
extern const u8 *const gPrimaryDefaultNames[];
extern const u8 *const gSecondaryDefaultNames[];
extern u16 CopyEncodedTextToBuffer(u8 *destination, const u8 *source);

#endif


/* The persistent progression numbers and default-name table entries are kept
 * literal; no narrative mode labels are inferred from these initial values. */
void InitializeProgressionDefaults(void)
{
    u8 *save = gInitialProgressionSave;
    {
        u32 first_offset = 0x2190;
        u8 *destination;
        register u32 initial_progression asm("r1");
        u32 second_offset;
        destination = save + first_offset;
        initial_progression = 1;
        *destination = initial_progression;
        second_offset = 0x2191;
        destination = save + second_offset;
        *destination = initial_progression;
    }
    {
        u32 primary_offset = 0x1f1c;
        u8 *destination;
        destination = save + primary_offset;
        CopyEncodedTextToBuffer(destination, gPrimaryDefaultNames[2]);
    }
    {
        u32 secondary_offset = 0x21a0;
        const u8 *const *defaults;
        save += secondary_offset;
        defaults = gSecondaryDefaultNames;
        {
            const u8 *source = defaults[0];
            CopyEncodedTextToBuffer(save, source);
        }
    }
}
