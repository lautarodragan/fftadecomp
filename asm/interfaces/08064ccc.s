.syntax unified
.thumb
.global Allocate
.thumb_set Allocate, 0x08022841
.global InitializeSceneDisplay
.thumb_set InitializeSceneDisplay, 0x0801174d
.global ReleaseOwnedBuffer
.thumb_set ReleaseOwnedBuffer, 0x080c746d
.global ResetSceneHardware
.thumb_set ResetSceneHardware, 0x08004c41
.global SetSceneDisplayBounds
.thumb_set SetSceneDisplayBounds, 0x0802a2c1
.global SetSceneDisplayFlags
.thumb_set SetSceneDisplayFlags, 0x0801339d
.global controller
.set controller, 0x0200f450
.global graphics_context
.set graphics_context, 0x030008b0
.global live_save
.set live_save, 0x02000000
.global palette_context
.set palette_context, 0x03000990
.global scene_status
.set scene_status, 0x03000ed0
