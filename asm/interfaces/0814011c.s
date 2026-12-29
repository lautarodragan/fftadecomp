.syntax unified
.thumb
.global CreateSceneScreen
.thumb_set CreateSceneScreen, 0x081413f9
.global FinalizeSceneScreen
.thumb_set FinalizeSceneScreen, 0x08141475
.global PollSceneScreen
.thumb_set PollSceneScreen, 0x0814143d
.global PrepareSceneScreen
.thumb_set PrepareSceneScreen, 0x0813fd79
.global display_control
.set display_control, 0x03000940
.global scene_keys
.set scene_keys, 0x03000000
.global scene_mode
.set scene_mode, 0x0200f390
.global scene_screen_token
.set scene_screen_token, 0x0200f3c0
.global func_0813FD78
.thumb_set func_0813FD78, 0x0813fd79
.global func_081413F8
.thumb_set func_081413F8, 0x081413f9
.global func_0814143C
.thumb_set func_0814143C, 0x0814143d
