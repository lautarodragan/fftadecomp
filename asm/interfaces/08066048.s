.syntax unified
.thumb
.global CopyTrampoline
.thumb_set CopyTrampoline, 0x08142251
.global FillRecords
.thumb_set FillRecords, 0x080d29d5
.global GetGameFlag
.thumb_set GetGameFlag, 0x080c9541
.global SetGameFlag
.thumb_set SetGameFlag, 0x080c9575
.global gContext
.set gContext, 0x0200f454
