.syntax unified
.thumb
.global ActorPaletteBank
.set ActorPaletteBank, 0x03003a60
.global BeginActorPaletteRange
.thumb_set BeginActorPaletteRange, 0x08147d2d
.global CopyPaletteHalfwords
.thumb_set CopyPaletteHalfwords, 0x0814186d
.global ExchangeActorPalette
.thumb_set ExchangeActorPalette, 0x080dbc19
.global ReleaseActorPaletteRange
.thumb_set ReleaseActorPaletteRange, 0x081484cd
