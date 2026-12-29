.syntax unified
.thumb
.global BeginMenuClosing
.thumb_set BeginMenuClosing, 0x08050de9
.global InitializeModeEight
.thumb_set InitializeModeEight, 0x0804f5bd
.global MenuReadyForInput
.thumb_set MenuReadyForInput, 0x08050e15
.global ProcessModeEightInput
.thumb_set ProcessModeEightInput, 0x0804f745
.global ReleaseFinishedMenuResources
.thumb_set ReleaseFinishedMenuResources, 0x0804ef91
.global ResetMenuResourceRequest
.thumb_set ResetMenuResourceRequest, 0x08050efd
.global UpdateMenuMarkerWidgets
.thumb_set UpdateMenuMarkerWidgets, 0x0804f8a5
.global WaitForMenuOpening
.thumb_set WaitForMenuOpening, 0x0804ef69
.global gMenuOwner
.set gMenuOwner, 0x0201f548
