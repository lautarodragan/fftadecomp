.syntax unified
.thumb
.global CreateSprite
.thumb_set CreateSprite, 0x08021a3d
.global DrawMarker
.thumb_set DrawMarker, 0x08001cf1
.global DrawPreview
.thumb_set DrawPreview, 0x08021f19
.global FillPalette
.thumb_set FillPalette, 0x0814186d
.global FreeSprite
.thumb_set FreeSprite, 0x08021ad1
.global GetSpriteAnimation
.thumb_set GetSpriteAnimation, 0x08021b1d
.global ReleaseAnimationNode
.thumb_set ReleaseAnimationNode, 0x08021bd5
.global SetAnimationMode
.thumb_set SetAnimationMode, 0x08021df9
.global StartAnimation
.thumb_set StartAnimation, 0x08021619
.global TickSprite
.thumb_set TickSprite, 0x08021e7d
.global gContext
.set gContext, 0x03002818
.global gPreviewContinuation
.set gPreviewContinuation, 0x0200f292
