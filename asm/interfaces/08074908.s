.syntax unified
.thumb
.global ClearPreviewArea
.thumb_set ClearPreviewArea, 0x08016345
.global CopyItemPreview
.thumb_set CopyItemPreview, 0x0814186d
.global DecodeItemPreview
.thumb_set DecodeItemPreview, 0x080cb981
.global DecodePreviewResource
.thumb_set DecodePreviewResource, 0x08018525
.global DrawPreviewName
.thumb_set DrawPreviewName, 0x08089aad
.global DrawPreviewTiles
.thumb_set DrawPreviewTiles, 0x08089249
.global FillPreviewArea
.thumb_set FillPreviewArea, 0x08016561
.global ReadItemPreviewVariant
.thumb_set ReadItemPreviewVariant, 0x080cb99d
.global ResolvePreviewTilemap
.thumb_set ResolvePreviewTilemap, 0x0808b8e5
.global TransferPreviewResource
.thumb_set TransferPreviewResource, 0x08035679
.global gEquipmentDisplay
.set gEquipmentDisplay, 0x030009e0
.global gEquipmentMenuOwner
.set gEquipmentMenuOwner, 0x03002818
.global gItemNames
.set gItemNames, 0x08526680
.global gItemTextRows
.set gItemTextRows, 0x0851d180
