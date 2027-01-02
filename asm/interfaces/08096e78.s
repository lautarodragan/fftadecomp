.syntax unified
.thumb
.global AdvanceExistingBattlePhase
.thumb_set AdvanceExistingBattlePhase, 0x08092785
.global UpdateExistingBattleFrameDisplay
.thumb_set UpdateExistingBattleFrameDisplay, 0x080bd06d
.global UpdateExistingBattleFrameOverlay
.thumb_set UpdateExistingBattleFrameOverlay, 0x080a94d5
.global UpdateExistingBattleMovement
.thumb_set UpdateExistingBattleMovement, 0x08024815
.global UpdateExistingOptionalActor
.thumb_set UpdateExistingOptionalActor, 0x0809a3f5
.global gBattleFrameContext
.set gBattleFrameContext, 0x0200f4a8
.global gBattleFrameMovement
.set gBattleFrameMovement, 0x0200f3ac
.global gBattleFrameOptionalActor
.set gBattleFrameOptionalActor, 0x0200f4b0
