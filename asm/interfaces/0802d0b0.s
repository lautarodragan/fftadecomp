.syntax unified
.thumb
.global ClearPrimaryContents
.thumb_set ClearPrimaryContents, 0x0802cead
.global ConfigureLayer
.thumb_set ConfigureLayer, 0x0801e459
.global DrawPrimaryContents
.thumb_set DrawPrimaryContents, 0x0802d05d
.global PreparePrimaryContents
.thumb_set PreparePrimaryContents, 0x0802cabd
.global PreparePrimaryTransfer
.thumb_set PreparePrimaryTransfer, 0x0802d015
.global QueuePrimaryTransfer
.thumb_set QueuePrimaryTransfer, 0x08000add
.global RestorePrimaryContents
.thumb_set RestorePrimaryContents, 0x0802cfb1
.global TakeUnitTaskRingRecord
.thumb_set TakeUnitTaskRingRecord, 0x0802ba09
.global UpdatePrimaryContents
.thumb_set UpdatePrimaryContents, 0x0802cbd5
.global gDisplayShadow
.set gDisplayShadow, 0x03000940
.global gLayer2
.set gLayer2, 0x030008b0
.global gLayer3
.set gLayer3, 0x03000990
.global gMemoryCopy
.set gMemoryCopy, 0x0836d4bc
.global gUnitTaskContext
.set gUnitTaskContext, 0x0200f440
