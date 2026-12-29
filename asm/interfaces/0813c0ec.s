.syntax unified
.thumb
.global ActivateTransition
.thumb_set ActivateTransition, 0x08148601
.global AdvanceCoordinateCue
.thumb_set AdvanceCoordinateCue, 0x0813dd59
.global AdvanceCueObject
.thumb_set AdvanceCueObject, 0x0813ead5
.global AdvanceRectangle
.thumb_set AdvanceRectangle, 0x0813db45
.global AdvanceSceneCue
.thumb_set AdvanceSceneCue, 0x0813d6a1
.global AdvanceTransition
.thumb_set AdvanceTransition, 0x0813eb65
.global BeginCueObject
.thumb_set BeginCueObject, 0x0813e9f5
.global BeginSavedTransition
.thumb_set BeginSavedTransition, 0x08147d2d
.global BeginTransition
.thumb_set BeginTransition, 0x08147ad1
.global BeginTransitionVariant
.thumb_set BeginTransitionVariant, 0x08147a7d
.global BindOwnerSequence
.thumb_set BindOwnerSequence, 0x0813eef9
.global BindRectangle
.thumb_set BindRectangle, 0x0813ec29
.global CallClearViaR2
.thumb_set CallClearViaR2, 0x0814224d
.global ConfigureOwnerMotion
.thumb_set ConfigureOwnerMotion, 0x0813e1dd
.global ConfigureRectangle
.thumb_set ConfigureRectangle, 0x0813ec05
.global ConfigureTransition
.thumb_set ConfigureTransition, 0x0813f141
.global CopyHalfwords
.thumb_set CopyHalfwords, 0x0814186d
.global Cue
.thumb_set Cue, 0x08002825
.global DrawOwner
.thumb_set DrawOwner, 0x0813e349
.global InitializeCueObject
.thumb_set InitializeCueObject, 0x0813f125
.global InitializeOwner
.thumb_set InitializeOwner, 0x0813ee21
.global InitializeRectangle
.thumb_set InitializeRectangle, 0x0813ebc1
.global InitializeTransition
.thumb_set InitializeTransition, 0x0813f135
.global QueueTransition
.thumb_set QueueTransition, 0x0813dafd
.global ReadRectangle
.thumb_set ReadRectangle, 0x0813ec65
.global ReadSceneConnection
.thumb_set ReadSceneConnection, 0x0814180d
.global ReadSceneFlag
.thumb_set ReadSceneFlag, 0x080c9541
.global RefreshSceneAux
.thumb_set RefreshSceneAux, 0x0813d519
.global ReleaseSceneTask
.thumb_set ReleaseSceneTask, 0x08006b9d
.global ReleaseSceneWorkspace
.thumb_set ReleaseSceneWorkspace, 0x0813c0d9
.global RemoveHook
.thumb_set RemoveHook, 0x08000d91
.global RequestSceneWorkspace
.thumb_set RequestSceneWorkspace, 0x0813c0c5
.global ResetSceneResources
.thumb_set ResetSceneResources, 0x08148541
.global SceneOperation_13f22c
.thumb_set SceneOperation_13f22c, 0x0813f22d
.global SceneOperation_13f438
.thumb_set SceneOperation_13f438, 0x0813f439
.global SceneOperation_13f604
.thumb_set SceneOperation_13f604, 0x0813f605
.global SceneOperation_13f794
.thumb_set SceneOperation_13f794, 0x0813f795
.global SceneOperation_13f898
.thumb_set SceneOperation_13f898, 0x0813f899
.global SceneOperation_13f934
.thumb_set SceneOperation_13f934, 0x0813f935
.global SceneOperation_13f9f8
.thumb_set SceneOperation_13f9f8, 0x0813f9f9
.global SceneOperation_13faa0
.thumb_set SceneOperation_13faa0, 0x0813faa1
.global SceneOperation_13fc24
.thumb_set SceneOperation_13fc24, 0x0813fc25
.global SceneOperation_13fc8c
.thumb_set SceneOperation_13fc8c, 0x0813fc8d
.global SceneOperation_13fcf0
.thumb_set SceneOperation_13fcf0, 0x0813fcf1
.global SceneOperation_1457fc
.thumb_set SceneOperation_1457fc, 0x081457fd
.global SetAuthoredSelector
.thumb_set SetAuthoredSelector, 0x0813d4a1
.global SetOwnerActive
.thumb_set SetOwnerActive, 0x0813ef35
.global SetOwnerMode
.thumb_set SetOwnerMode, 0x0813ee19
.global SetOwnerRectangle
.thumb_set SetOwnerRectangle, 0x0813ef39
.global SetOwnerState
.thumb_set SetOwnerState, 0x0813ef2d
.global SetRectangleActive
.thumb_set SetRectangleActive, 0x0813ec5d
.global SetTransitionMode
.thumb_set SetTransitionMode, 0x0813f13d
.global ShowSceneText
.thumb_set ShowSceneText, 0x081416dd
.global StopCueObject
.thumb_set StopCueObject, 0x0813f12d
.global clear_callback
.set clear_callback, 0x0836d4b8
.global cue_selectors
.set cue_selectors, 0x083a9218
.global cue_table
.set cue_table, 0x083a8efc
.global cue_timestamps
.set cue_timestamps, 0x083a9240
.global local_exit_flag
.set local_exit_flag, 0x0300280c
.global scene_buffers
.set scene_buffers, 0x03000e60
.global scene_buffers_second
.set scene_buffers_second, 0x03000e80
.global scene_input_state
.set scene_input_state, 0x03000000
.global scene_mode
.set scene_mode, 0x0200f390
.global scene_palette_buffer
.set scene_palette_buffer, 0x03003860
.global scene_workspace
.set scene_workspace, 0x0200f3b0
