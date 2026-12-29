.syntax unified
.thumb
.global AllocateSceneTaskBytes
.thumb_set AllocateSceneTaskBytes, 0x08121b65
.global CopyDisplayBytes
.thumb_set CopyDisplayBytes, 0x081443fd
.global InitializeManagedDialog
.thumb_set InitializeManagedDialog, 0x0801174d
.global PollManagedDialog
.thumb_set PollManagedDialog, 0x08011861
.global ReleaseSceneTaskAllocation
.thumb_set ReleaseSceneTaskAllocation, 0x08121b79
.global SetManagedDialogOutputFlags
.thumb_set SetManagedDialogOutputFlags, 0x0801339d
.global gDialogFirstData
.set gDialogFirstData, 0x030008b0
.global gDialogSecondData
.set gDialogSecondData, 0x03000990
.global gDisplayShadow
.set gDisplayShadow, 0x03000940
