.syntax unified
.thumb
.global CompactSavedUnitRoster
.thumb_set CompactSavedUnitRoster, 0x080891bd
.global CpuFastSetSceneRestore
.thumb_set CpuFastSetSceneRestore, 0x08141869
.global DecodeSceneRestoreResource
.thumb_set DecodeSceneRestoreResource, 0x0800543d
.global DestroySceneRestoreChild
.thumb_set DestroySceneRestoreChild, 0x080247fd
.global EnsureSceneRestoreActor
.thumb_set EnsureSceneRestoreActor, 0x08121bf5
.global ReadSceneRestoreFlag
.thumb_set ReadSceneRestoreFlag, 0x080c9541
.global RefreshSceneRestoreDisplay
.thumb_set RefreshSceneRestoreDisplay, 0x08022a9d
.global RefreshSceneRestoreResources
.thumb_set RefreshSceneRestoreResources, 0x08022dd1
.global ReleaseCurrentSceneState
.thumb_set ReleaseCurrentSceneState, 0x08096cb9
.global UpdateCurrentContentFlag
.thumb_set UpdateCurrentContentFlag, 0x08096de5
.global gSceneRestoreBuffer
.set gSceneRestoreBuffer, 0x02003cb0
.global gSceneRestoreChild
.set gSceneRestoreChild, 0x0200f3ac
.global gSceneRestoreResource
.set gSceneRestoreResource, 0x083bbc7c
.global gSceneRestoreVram
.set gSceneRestoreVram, 0x06012500
.global gSceneSaveBlock
.set gSceneSaveBlock, 0x02000000
