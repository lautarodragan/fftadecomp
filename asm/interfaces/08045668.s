.syntax unified
.thumb
.global ConfigureNativeMenuWindow
.thumb_set ConfigureNativeMenuWindow, 0x0808a269
.global CopyNativeHalfwords
.thumb_set CopyNativeHalfwords, 0x0814186d
.global FillNativeTextRows
.thumb_set FillNativeTextRows, 0x08016561
.global LoadNativeWindowDescriptorTiles
.thumb_set LoadNativeWindowDescriptorTiles, 0x08018525
.global NativeLayerCell
.thumb_set NativeLayerCell, 0x0808b8e5
.global RenderNativeTextLayout
.thumb_set RenderNativeTextLayout, 0x08016345
.global WriteNativeTilePairs
.thumb_set WriteNativeTilePairs, 0x0808b7c1
.global WriteSequentialNativeTiles
.thumb_set WriteSequentialNativeTiles, 0x08035679
.global gNativeCaptionScratch
.set gNativeCaptionScratch, 0x02003cb0
.global gNativeDetailContext
.set gNativeDetailContext, 0x03002810
.global gNativeMenuDisplay
.set gNativeMenuDisplay, 0x030009e0
.global gNativeMenuGraphics
.set gNativeMenuGraphics, 0x03002740
