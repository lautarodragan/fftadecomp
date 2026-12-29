.syntax unified
.thumb
.global AllocateSavedTransition
.thumb_set AllocateSavedTransition, 0x08022841
.global DecodeSavedTransition
.thumb_set DecodeSavedTransition, 0x0800543d
.global GetSavedTransitionPalette
.thumb_set GetSavedTransitionPalette, 0x080cbabd
.global QueueSavedTransitionCopy
.thumb_set QueueSavedTransitionCopy, 0x08000a99
.global QueueSavedTransitionSequence
.thumb_set QueueSavedTransitionSequence, 0x08000bad
.global SavedTransitionBuffers
.set SavedTransitionBuffers, 0x030008b0
.global SavedTransitionClear
.set SavedTransitionClear, 0x0836d4b8
.global SavedTransitionCopy
.set SavedTransitionCopy, 0x0836d4bc
.global SavedTransitionShadow
.set SavedTransitionShadow, 0x03000940
.global TransitionMapRows
.set TransitionMapRows, 0x083c33dc
.global TransitionPackedTiles
.set TransitionPackedTiles, 0x083c2fe0
.global TransitionPaletteDestination
.set TransitionPaletteDestination, 0x03003920
