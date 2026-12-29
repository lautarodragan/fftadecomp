.syntax unified
.thumb
.global ClearEquipmentCounters
.set ClearEquipmentCounters, 0x0836d4b8
.global CopyEquipmentItems
.set CopyEquipmentItems, 0x0836d4bc
.global GetItemProperty
.thumb_set GetItemProperty, 0x080ca7a5
.global GetUnitProperty
.thumb_set GetUnitProperty, 0x080c92f1
.global ReadAbilitySlotBValue
.thumb_set ReadAbilitySlotBValue, 0x080cd50d
.global ReadUnitField
.thumb_set ReadUnitField, 0x080c7ea5
.global _call_via_r2
.thumb_set _call_via_r2, 0x0814224d
.global _call_via_r3
.thumb_set _call_via_r3, 0x08142251
.global gEquipmentClassMasks
.set gEquipmentClassMasks, 0x0851d0f4
