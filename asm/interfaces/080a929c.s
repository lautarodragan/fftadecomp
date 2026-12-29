.syntax unified
.thumb
.global ClearWorkspaceRecordList
.thumb_set ClearWorkspaceRecordList, 0x080c79b5
.global DestroyWorkspaceList
.thumb_set DestroyWorkspaceList, 0x08021b55
.global DestroyWorkspaceRecordContainer
.thumb_set DestroyWorkspaceRecordContainer, 0x080c7909
.global FreeWorkspaceRecordTree
.thumb_set FreeWorkspaceRecordTree, 0x080c79e1
.global NotifyWorkspaceOwner
.thumb_set NotifyWorkspaceOwner, 0x0802d715
.global ReleaseWorkspaceAllocation
.thumb_set ReleaseWorkspaceAllocation, 0x08007171
.global RemoveWorkspaceListEntry
.thumb_set RemoveWorkspaceListEntry, 0x08021bd5
.global gBattleActionWorkspace
.set gBattleActionWorkspace, 0x0200f9e8
