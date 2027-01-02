/* Imported from https://github.com/shubshub/fftadecomp
 * Upstream commit: ee15e50544c499f1d3c7656af3908184ba3c83e1
 * Original file: src/081227F8.c
 * Original SHA-256: f8a39f353b13ebbb04c98c576465f4c82c6c837f36535ae956471db0aa9e5809
 * Authorship: upstream contributors; original notices retained.
 * No additional license grant is inferred.
 * Adaptation: include paths pinned under include/abi/upstream/shubshub/pin-ee15e505.
 */
#include "abi/upstream/shubshub/pin-ee15e505/ffta.h"

typedef struct {
    u8 *data;
} ScriptObject;

typedef struct {
    u32 unknown_00;
    u16 countdown;
} ScriptContext;

ScriptObject *FindSceneActor(u8 selector);
u8 GetCellHeight(u8 x, u8 y);
void WorldToMap(s16 x, s16 y, s16 z, s16 *screen_x,
                  s16 *screen_y, s16 *depth);
u16 MoveCameraAtSpeed(s16 x, s16 y, u16 value);
/* The ROM sign-extends both coordinates for this call
 * (0x0812287C-0x08122882); src/0801BB0C.c takes them as s16. */
u16 MoveCameraInFrames(s16 x, s16 y, u16 value);
void StartCameraGlide(ScriptContext *context, u16 x, u16 y, u8 value);
extern const u8 gCameraSpeeds[];

/* Complete target [0x081227F8, 0x081228D4): 220 bytes, 100 instructions.
 * A script command: projects the tile of the object script[1] names to the
 * screen and starts a move there, in the way script[2] says.  The ROM stores x,
 * z and y before it passes both their values and their addresses
 * (0x08122812, 0x08122822, 0x08122836). */
u32 SceneCommandCameraToUnit(ScriptContext *context, const u8 *script)
{
    ScriptObject *object = FindSceneActor(script[1]);
    s16 x;
    s16 y;
    s16 z;
    u16 screen_x;
    u16 screen_y;

    x = object->data[0xF6] * 32 + 16;
    z = object->data[0xF7] * 32 + 16;
    y = GetCellHeight(object->data[0xF6], object->data[0xF7]) * 16;
    WorldToMap(x, y, z, &x, &y, &z);
    screen_x = x - 120;
    screen_y = y - 100;
    switch (script[2]) {
    case 1:
        context->countdown = MoveCameraInFrames(screen_x, screen_y, script[3]);
        break;
    case 2:
        context->countdown = MoveCameraAtSpeed(screen_x, screen_y, script[3]);
        break;
    case 0:
        context->countdown = MoveCameraAtSpeed(screen_x, screen_y,
                                       gCameraSpeeds[script[3] - 1]);
        break;
    case 3:
        StartCameraGlide(context, screen_x, screen_y, script[3]);
        return 0x115;
    }
    return 0x114;
}
