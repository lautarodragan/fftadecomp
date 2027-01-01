#ifndef INITIAL_PROGRESSION_DEFAULTS_INTERFACES_H
#define INITIAL_PROGRESSION_DEFAULTS_INTERFACES_H
#include "ffta/unsigned_types.h"
struct InitialProgressionSave {
    u8 unknown_0000[0x1f1c];
    u8 primary_name[0x274];
    u8 field_2190;
    u8 field_2191;
    u8 unknown_2192[14];
    u8 secondary_name[16];
};
extern struct InitialProgressionSave gInitialProgressionSave;
extern const u8 *const gPrimaryDefaultNames[];
extern const u8 *const gSecondaryDefaultNames[];
extern u16 CopyEncodedTextToBuffer(u8 *destination, const u8 *source);

#endif


/* The persistent progression numbers and default-name table entries are kept
 * literal; no narrative mode labels are inferred from these initial values. */
void InitializeProgressionDefaults(void)
{
    gInitialProgressionSave.field_2190 = 1;
    gInitialProgressionSave.field_2191 = 1;
    CopyEncodedTextToBuffer(gInitialProgressionSave.primary_name, gPrimaryDefaultNames[2]);
    CopyEncodedTextToBuffer(gInitialProgressionSave.secondary_name, gSecondaryDefaultNames[0]);
}
