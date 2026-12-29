.syntax unified
.thumb
.global CreateChoiceTask
.thumb_set CreateChoiceTask, 0x08005955
.global Mode11ChoiceCallback
.thumb_set Mode11ChoiceCallback, 0x08065b59
.global Mode4ChoiceCallback
.thumb_set Mode4ChoiceCallback, 0x08065609
.global Mode9Or10ChoiceCallback
.thumb_set Mode9Or10ChoiceCallback, 0x080659ad
.global StandardChoiceCallback
.thumb_set StandardChoiceCallback, 0x080651fd
.global gChoiceOwner
.set gChoiceOwner, 0x0200f454
