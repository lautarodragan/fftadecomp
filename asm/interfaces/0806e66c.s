.syntax unified
.thumb
.global ClearTiles
.thumb_set ClearTiles, 0x08013a89
.global CopyTiles
.thumb_set CopyTiles, 0x0814186d
.global DecodeIcon
.thumb_set DecodeIcon, 0x080cb981
.global DrawNumber
.thumb_set DrawNumber, 0x0802979d
.global DrawText
.thumb_set DrawText, 0x08015111
.global RecordDetail
.thumb_set RecordDetail, 0x080cbc15
.global RecordPalette
.thumb_set RecordPalette, 0x080cb99d
.global RecordProperty
.thumb_set RecordProperty, 0x080ca7a5
.global ResolveRow
.thumb_set ResolveRow, 0x08017b69
.global SetRowPalette
.thumb_set SetRowPalette, 0x0806f6ad
.global SignedRemainder
.thumb_set SignedRemainder, 0x08142951
.global TextWidth
.thumb_set TextWidth, 0x080161bd
.global gDisplay
.set gDisplay, 0x030008b0
.global gMenuRoot
.set gMenuRoot, 0x0200f428
.global gNames
.set gNames, 0x08526680
.global gRecords
.set gRecords, 0x0851d180
.global gSpecialLabel
.set gSpecialLabel, 0x085567f0
