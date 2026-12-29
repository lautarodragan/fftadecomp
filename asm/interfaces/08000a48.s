.syntax unified
.thumb
.global gDmaActiveChannels
.set gDmaActiveChannels, 0x03002c10
.global gDmaChannelBusy
.set gDmaChannelBusy, 0x03002bc0
.global gDmaPendingChannels
.set gDmaPendingChannels, 0x03002bd0
.global gDmaQueueHead
.set gDmaQueueHead, 0x03002bcc
.global gDmaRamInitRoutineAddress
.set gDmaRamInitRoutineAddress, 0x0836d4b8
