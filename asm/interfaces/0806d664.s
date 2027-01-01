.syntax unified
.thumb
.global AdvanceDialog
.thumb_set AdvanceDialog, 0x8011861
.global AppendRewardRow
.thumb_set AppendRewardRow, 0x806e849
.global CancelRewardInput
.set CancelRewardInput, 0x8069549
.global ClearTiles
.thumb_set ClearTiles, 0x8013a89
.global CloseWindow
.thumb_set CloseWindow, 0x802a291
.global ColorRewardRow
.thumb_set ColorRewardRow, 0x802acd5
.global CompactRewardItems
.thumb_set CompactRewardItems, 0x80cbce1
.global ConfigureSceneWindow
.thumb_set ConfigureSceneWindow, 0x802a2c1
.global ConfirmRewardInput
.set ConfirmRewardInput, 0x806e0f1
.global CopyRewardRows
.thumb_set CopyRewardRows, 0x802b109
.global CountRandomItemSlots
.thumb_set CountRandomItemSlots, 0x80cc7cd
.global CreateLayerBuffers
.thumb_set CreateLayerBuffers, 0x802b369
.global DecodeItemFont
.thumb_set DecodeItemFont, 0x8013e9d
.global DisplayMoney
.thumb_set DisplayMoney, 0x8029f19
.global DrawTextTiles
.thumb_set DrawTextTiles, 0x80161d5
.global DrawWindowCursor
.set DrawWindowCursor, 0x8017e81
.global FillTiles
.thumb_set FillTiles, 0x802aca1
.global InitializeWindow
.thumb_set InitializeWindow, 0x8017425
.global OpenWindow
.thumb_set OpenWindow, 0x8016c91
.global PrepareTextSubwindow
.thumb_set PrepareTextSubwindow, 0x8017ad9
.global ProcessWindowInput
.thumb_set ProcessWindowInput, 0x8029f7d
.global ReadConfirmation
.thumb_set ReadConfirmation, 0x8013381
.global ReadDialogState
.thumb_set ReadDialogState, 0x802b549
.global RefreshWindow
.thumb_set RefreshWindow, 0x8016235
.global RenderWindowStep
.thumb_set RenderWindowStep, 0x8017181
.global ResetRewardRows
.thumb_set ResetRewardRows, 0x806f67d
.global ResumeInventoryMenu
.set ResumeInventoryMenu, 0x8068c11
.global SelectDialogContext
.thumb_set SelectDialogContext, 0x8013391
.global SetDialogMessage
.thumb_set SetDialogMessage, 0x802b555
.global SetDialogState
.thumb_set SetDialogState, 0x802b53d
.global SetupWindow
.thumb_set SetupWindow, 0x802a1fd
.global SetupWindowCallbacks
.thumb_set SetupWindowCallbacks, 0x8015d59
.global StartItemHelp
.thumb_set StartItemHelp, 0x8019a8d
.global UploadWindow
.thumb_set UploadWindow, 0x8016211
.global gInput
.set gInput, 0x3000000
.global gItemClassRules
.set gItemClassRules, 0x8528968
.global gItemDefinitions
.set gItemDefinitions, 0x851d180
.global gItemFontArchive
.set gItemFontArchive, 0x84c3e60
.global gItemVram
.set gItemVram, 0x600c800
.global gPrimaryLayer
.set gPrimaryLayer, 0x30008b0
.global gRewardControllerAddress
.set gRewardControllerAddress, 0x200f428
.global gRewardLabels
.set gRewardLabels, 0x85567f0
.global gRewardSave
.set gRewardSave, 0x2000000
.global gSecondaryLayer
.set gSecondaryLayer, 0x3000990
