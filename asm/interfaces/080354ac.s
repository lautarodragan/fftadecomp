.syntax unified
.thumb
.global CreateMenuPreview
.thumb_set CreateMenuPreview, 0x0801174d
.global LoadPreviewPair
.thumb_set LoadPreviewPair, 0x08013109
.global LoadPreviewRecord
.thumb_set LoadPreviewRecord, 0x08013211
.global QueryPreviewValue
.thumb_set QueryPreviewValue, 0x080c8571
.global gMenuPreviewRoot
.set gMenuPreviewRoot, 0x03002810
.global gPreviewRecords
.set gPreviewRecords, 0x08526cd8
.global gPreviewUnitRecords
.set gPreviewUnitRecords, 0x02000080
