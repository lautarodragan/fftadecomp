.syntax unified
.thumb
.global CopyMapBank
.thumb_set CopyMapBank, 0x08141869
.global DecompressMapBank
.thumb_set DecompressMapBank, 0x08141891
.global MapPatchScratch
.set MapPatchScratch, 0x02003cb0
.global GetEmptyMapTile
.thumb_set GetEmptyMapTile, 0x0801e6e5
