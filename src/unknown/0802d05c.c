#include "ffta/unsigned_types.h"
typedef signed short s16;
struct PrimaryTaskGraphic {
    u8 unknown0[8];
    s16 secondary_x;
    s16 height;
    u8 unknown12[6];
    u8 status;
    u8 columns;
    u8 unknown20[16];
    void *graphic;
};
extern void SubmitTaskGraphic(void *, int, int, u32, u32, u32, u32, u32,
                              u32, u32, u32);

/* Truncate the optional displacement before the outgoing signed-halfword conversion. */
void DrawPrimaryUnitTaskGraphic(struct PrimaryTaskGraphic *payload)
{
    u16 position = (u16)payload->secondary_x;
    void *graphic;
    if (payload->status & 16) {
        u32 columns = payload->columns * 8;
        int signed_position = (s16)position;
        /* Preserve the original pre-subtraction sign extension, not just final low16 equivalence. */
        position = signed_position - columns;
    }
    graphic = payload->graphic;
    if (graphic != 0)
        SubmitTaskGraphic(graphic, (s16)position, payload->height, 0,
                          0, 1, 1, 0, 576, 1, 0);
}
