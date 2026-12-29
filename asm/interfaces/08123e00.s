.syntax unified
.thumb
.global AttachSceneContinuation
.thumb_set AttachSceneContinuation, 0x08006add
.global BattleFrameCallback
.thumb_set BattleFrameCallback, 0x08096e79
.global BattleSceneCallback
.thumb_set BattleSceneCallback, 0x0805cf5d
.global BattleSceneFinalCallback
.thumb_set BattleSceneFinalCallback, 0x0805d0e1
.global ClearSceneObject
.thumb_set ClearSceneObject, 0x08024759
.global CollectionSceneCallback
.thumb_set CollectionSceneCallback, 0x0805873d
.global EnsureSceneRuntimeObject
.thumb_set EnsureSceneRuntimeObject, 0x08121bf5
.global FinishSceneUnitReset
.thumb_set FinishSceneUnitReset, 0x0802dba1
.global GameControllerCallback
.thumb_set GameControllerCallback, 0x080543ed
.global InitializeSceneObject
.thumb_set InitializeSceneObject, 0x08024abd
.global MissionSceneCallback
.thumb_set MissionSceneCallback, 0x080615e1
.global MissionSceneFinalCallback
.thumb_set MissionSceneFinalCallback, 0x08064ef9
.global ReadSceneGameFlag
.thumb_set ReadSceneGameFlag, 0x080c9541
.global ResetSceneUnits
.thumb_set ResetSceneUnits, 0x08096ba1
.global RestorePreviousSceneMode
.thumb_set RestorePreviousSceneMode, 0x08123d51
.global SaveSceneCallback
.thumb_set SaveSceneCallback, 0x08068ae1
.global SceneAuxiliaryCallback
.thumb_set SceneAuxiliaryCallback, 0x080d36b1
.global SceneCoreCallback
.thumb_set SceneCoreCallback, 0x080231e9
.global SceneFinishCallback
.thumb_set SceneFinishCallback, 0x080231f5
.global ScenePolicyCallback
.thumb_set ScenePolicyCallback, 0x08050f1d
.global SetSceneGameFlag
.thumb_set SetSceneGameFlag, 0x080c9575
.global UnitSelectionCallback
.thumb_set UnitSelectionCallback, 0x0802326d
.global WriteSceneSaveByte
.thumb_set WriteSceneSaveByte, 0x080c95c1
.global gSceneClearRoutine
.set gSceneClearRoutine, 0x0836d4b8
.global gSceneContent
.set gSceneContent, 0x020020d0
.global gSceneObjectCell
.set gSceneObjectCell, 0x0200f3ac
.global gSceneRuntime
.set gSceneRuntime, 0x0200f390
.global gSceneSave
.set gSceneSave, 0x02000000
.global gSceneTaskGroup
.set gSceneTaskGroup, 0x03002710
.global gSceneUnitsToClear
.set gSceneUnitsToClear, 0x02002fc4
