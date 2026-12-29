.syntax unified
.thumb
.global AllocateText
.thumb_set AllocateText, 0x08005b29
.global ClearTextDestination
.thumb_set ClearTextDestination, 0x08013a89
.global ComposeFixedText
.thumb_set ComposeFixedText, 0x08013e9d
.global CopyTextName
.thumb_set CopyTextName, 0x08018c25
.global DrawPanelNumber
.thumb_set DrawPanelNumber, 0x0804ffb9
.global DrawTextNumber
.thumb_set DrawTextNumber, 0x0804fdf5
.global QueryTextSelection
.thumb_set QueryTextSelection, 0x080502ed
.global QueryTextTransfer
.thumb_set QueryTextTransfer, 0x0804ca8d
.global ReleaseText
.thumb_set ReleaseText, 0x08005b41
.global RenderText
.thumb_set RenderText, 0x08015111
.global ScheduleTextTransfer
.thumb_set ScheduleTextTransfer, 0x08000bad
.global TextDefaults
.set TextDefaults, 0x085567f0
.global TextIds
.set TextIds, 0x08529ee4
.global gTextChannel
.set gTextChannel, 0x030008b0
.global gTextState
.set gTextState, 0x020020d0
