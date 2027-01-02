.syntax unified
.thumb
.global CheckSavedSelectionEligibility
.thumb_set CheckSavedSelectionEligibility, 0x08028ff5
.global GetSelectionPalette
.thumb_set GetSelectionPalette, 0x080cba85
.global PrepareSelectionDisplay
.thumb_set PrepareSelectionDisplay, 0x08022b25
.global RunSelectionController
.thumb_set RunSelectionController, 0x08028de1
.global gManagedSelection
.set gManagedSelection, 0x0200f438
.global gSelectionPaletteColor
.set gSelectionPaletteColor, 0x030039f8
