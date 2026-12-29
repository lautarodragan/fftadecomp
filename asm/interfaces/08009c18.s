.syntax unified
.thumb
.global ActivateSceneContinuation
.thumb_set ActivateSceneContinuation, 0x08009afd
.global FindSceneDefinition
.thumb_set FindSceneDefinition, 0x08009a15
.global WriteContinuationParameters
.thumb_set WriteContinuationParameters, 0x08009c05
.global gSceneContinuationRam
.set gSceneContinuationRam, 0x02000000
.global gSceneContinuationRecords
.set gSceneContinuationRecords, 0x085644fc
