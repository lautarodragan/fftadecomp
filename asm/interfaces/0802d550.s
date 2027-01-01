.syntax unified
.thumb
.global DrawSecondaryTaskContents
.thumb_set DrawSecondaryTaskContents, 0x0802c399
.global InitializeSecondaryTaskPosition
.thumb_set InitializeSecondaryTaskPosition, 0x0802d521
.global InvokeTaskCallback
.thumb_set InvokeTaskCallback, 0x08005c05
.global PlayTaskSound
.thumb_set PlayTaskSound, 0x08141521
.global PrepareSecondaryTaskContents
.thumb_set PrepareSecondaryTaskContents, 0x0802c169
.global UpdateSecondaryTaskContents
.thumb_set UpdateSecondaryTaskContents, 0x0802c271
.global gInputState
.set gInputState, 0x03000000
.global gUnitTaskContext
.set gUnitTaskContext, 0x0200f440
.global data_020020D0
.set data_020020D0, 0x020020d0
