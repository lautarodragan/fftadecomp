.syntax unified
.thumb
.global ClearPrimaryContents
.thumb_set ClearPrimaryContents, 0x0802cead
.global DrawPrimaryContents
.thumb_set DrawPrimaryContents, 0x0802d05d
.global PreparePrimaryContents
.thumb_set PreparePrimaryContents, 0x0802cabd
.global PreparePrimaryTransfer
.thumb_set PreparePrimaryTransfer, 0x0802d015
.global RestorePrimaryContents
.thumb_set RestorePrimaryContents, 0x0802cfb1
.global TakeUnitTaskRingRecord
.thumb_set TakeUnitTaskRingRecord, 0x0802ba09
.global UpdatePrimaryContents
.thumb_set UpdatePrimaryContents, 0x0802cbd5
.global gUnitTaskContext
.set gUnitTaskContext, 0x0200f440
