.syntax unified
.thumb
.global ClearMenuHeapMemory
.set ClearMenuHeapMemory, 0x0836d4b8
.global InitializeMenuHeapPool
.thumb_set InitializeMenuHeapPool, 0x080070c9
.global gMenuHeap
.set gMenuHeap, 0x0200f434
.global gMenuHeapStart
.set gMenuHeapStart, 0x020159d0
