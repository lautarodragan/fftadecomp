.syntax unified
.thumb
.global ApplyMapBankPatches
.thumb_set ApplyMapBankPatches, 0x0801f125
.global CopyMapBank
.thumb_set CopyMapBank, 0x08141869
.global DecompressMapBank
.thumb_set DecompressMapBank, 0x08141891
.global MapPatchScratch
.set MapPatchScratch, 0x02003cb0
.global MapRenderState
.set MapRenderState, 0x02007f40
.global MapResourceRecords
.set MapResourceRecords, 0x08569104
.global QueueMapBankTransfer
.thumb_set QueueMapBankTransfer, 0x0801ed25
.global ReadMapBankFill
.thumb_set ReadMapBankFill, 0x0801e6e5
.global SelectMapBank
.thumb_set SelectMapBank, 0x0801ad1d
