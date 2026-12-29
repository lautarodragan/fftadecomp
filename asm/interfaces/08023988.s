.syntax unified
.thumb
.global BeginSceneRequestTransition
.thumb_set BeginSceneRequestTransition, 0x08022cd5
.global FindPrimaryActor
.thumb_set FindPrimaryActor, 0x08099561
.global GetBattleActionRegistry
.thumb_set GetBattleActionRegistry, 0x08096d7d
.global GetSelectedBattleUnit
.thumb_set GetSelectedBattleUnit, 0x080294fd
.global GetUnitTaskHandle
.thumb_set GetUnitTaskHandle, 0x0802d72d
.global ReadUnitTaskState
.thumb_set ReadUnitTaskState, 0x0802b881
.global gSceneRequest
.set gSceneRequest, 0x0200f390
.global gSelectedSceneObject
.set gSelectedSceneObject, 0x030027d4
.global gSelectedSceneUnit
.set gSelectedSceneUnit, 0x030027f4
