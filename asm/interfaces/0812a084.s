.syntax unified
.thumb
.global LoadNameEntryPortrait
.thumb_set LoadNameEntryPortrait, 0x0812b2ed
.global UpdateNameQuestion
.thumb_set UpdateNameQuestion, 0x0812a5bd
.global Allocate
.thumb_set Allocate, 0x08022841
.global CpuSet
.thumb_set CpuSet, 0x0814186d
.global SetUpBackground
.thumb_set SetUpBackground, 0x0801e459
.global PlaceTextTiles
.thumb_set PlaceTextTiles, 0x080157a9
.global LoadNameEntryGraphics
.thumb_set LoadNameEntryGraphics, 0x0812b259
.global CopyKeyboardTitle
.thumb_set CopyKeyboardTitle, 0x0812b41d
.global CopyKeyboardLetters
.thumb_set CopyKeyboardLetters, 0x0812b44d
.global AllocateForScene
.thumb_set AllocateForScene, 0x08121b65
.global FreeForScene
.thumb_set FreeForScene, 0x08121b79
.global gBackground2
.set gBackground2, 0x030008b0
.global gBackground3
.set gBackground3, 0x03000990
.global DrawNameEntry
.thumb_set DrawNameEntry, 0x0812a441
.global DrawNameEntryBehindQuestion
.thumb_set DrawNameEntryBehindQuestion, 0x0812a52d
.global Free
.thumb_set Free, 0x08022855
.global TakeNameEntryTransfer
.thumb_set TakeNameEntryTransfer, 0x0812b4e1
.global GetEditorResource
.thumb_set GetEditorResource, 0x080cb929
.global SetUpNameEntryLayers
.thumb_set SetUpNameEntryLayers, 0x0812b341
.global gKeys
.set gKeys, 0x03000000
.global DrawNameKeyboard
.thumb_set DrawNameKeyboard, 0x0812b469
.global strlen
.thumb_set strlen, 0x081444b9
.global PadName
.thumb_set PadName, 0x0812b59d
.global SlideOutNameEntry
.thumb_set SlideOutNameEntry, 0x0812b095
.global SlideInNameEntry
.thumb_set SlideInNameEntry, 0x0812af1d
.global LoadNameKeyboard
.thumb_set LoadNameKeyboard, 0x0812ad15
.global PrimaryLiveName
.set PrimaryLiveName, 0x02001f1c
.global RestoreDisplay
.thumb_set RestoreDisplay, 0x0802b8e9
.global RestoreNameResource
.thumb_set RestoreNameResource, 0x080cea81
.global SecondaryLiveName
.set SecondaryLiveName, 0x020021a0
.global SelectNameResource
.thumb_set SelectNameResource, 0x080c83cd
.global UnsignedModulo
.thumb_set UnsignedModulo, 0x08142b29
.global RefreshName
.thumb_set RefreshName, 0x0812ae8d
.global DrawNameCaret
.thumb_set DrawNameCaret, 0x0812b505
.global MoveNameCursor
.thumb_set MoveNameCursor, 0x0812a91d
.global ChangeNameKeyboard
.thumb_set ChangeNameKeyboard, 0x0812ac09
