.syntax unified
.thumb
.global AllocatePanelStorage
.thumb_set AllocatePanelStorage, 0x08005b29
.global CreateDescriptorPanel
.thumb_set CreateDescriptorPanel, 0x08017491
.global DescriptorPanelCallback
.thumb_set DescriptorPanelCallback, 0x080603f5
.global InvokeDescriptorCopy
.thumb_set InvokeDescriptorCopy, 0x08142251
.global PopulateDescriptorPanel
.thumb_set PopulateDescriptorPanel, 0x08013b7d
.global QueryPanelStorage
.thumb_set QueryPanelStorage, 0x08013b51
.global RegisterDescriptorCallback
.thumb_set RegisterDescriptorCallback, 0x080098f5
.global SetDescriptorPanelMode
.thumb_set SetDescriptorPanelMode, 0x08016c91
.global gDescriptorCopy
.set gDescriptorCopy, 0x0836d4bc
.global gPanelDimensions
.set gPanelDimensions, 0x08393910
.global gPanelRoot
.set gPanelRoot, 0x0200f44c
.global gPanelTemplates
.set gPanelTemplates, 0x08393890
