.syntax unified
.thumb
.global CurrentSceneResourceContext
.set CurrentSceneResourceContext, 0x0200f3b0
.global CurrentSceneState
.set CurrentSceneState, 0x03000e80
.global InitializeResourceBlock
.thumb_set InitializeResourceBlock, 0x08142251
.global InitializeSceneResourceObject
.thumb_set InitializeSceneResourceObject, 0x0813fb0d
.global QuerySceneResource
.thumb_set QuerySceneResource, 0x0800543d
.global SceneDisplayShadow
.set SceneDisplayShadow, 0x03000940
.global SceneResourceFormat
.set SceneResourceFormat, 0x0836d4bc
.global TransferSceneResource
.thumb_set TransferSceneResource, 0x08141869
