.syntax unified
.thumb
.global AllocateSelectionMemory
.thumb_set AllocateSelectionMemory, 0x08005b01
.global gBattleStateFlags
.set gBattleStateFlags, 0x03000940
.global gFirstSelectionCallback
.set gFirstSelectionCallback, 0x08028b95
.global gSecondSelectionCallback
.set gSecondSelectionCallback, 0x08028ba9
.global gSelectionOutput
.set gSelectionOutput, 0x030008b0
.global gSelectionState
.set gSelectionState, 0x03000990
.global gTurnSelectionWorkspace
.set gTurnSelectionWorkspace, 0x0200f438
