.syntax unified
.thumb
.global ClearTransitionDisplayWithFlag
.thumb_set ClearTransitionDisplayWithFlag, 0x08003935
.global CompactDeferredUnitRoster
.thumb_set CompactDeferredUnitRoster, 0x080891bd
.global EnterTransitionResetLoop
.thumb_set EnterTransitionResetLoop, 0x080231c1
.global FinishTransitionCallbacks
.thumb_set FinishTransitionCallbacks, 0x08022dd1
.global GetTransitionGameFlag
.thumb_set GetTransitionGameFlag, 0x080c9541
.global IsTransitionDisplayActive
.thumb_set IsTransitionDisplayActive, 0x0800395d
.global ReleaseTransitionAllocation
.thumb_set ReleaseTransitionAllocation, 0x080247fd
.global ReleaseTransitionHeap
.thumb_set ReleaseTransitionHeap, 0x0802282d
.global ReleaseTransitionResources
.thumb_set ReleaseTransitionResources, 0x08096cb9
.global SetTransitionDisplayValue
.thumb_set SetTransitionDisplayValue, 0x080038e9
.global SetTransitionDisplayValueHighBit
.thumb_set SetTransitionDisplayValueHighBit, 0x080038c9
.global gTransitionCleanup
.set gTransitionCleanup, 0x0200f3ac
.global gTransitionIwram
.set gTransitionIwram, 0x03000000
.global gTransitionPaletteControl
.set gTransitionPaletteControl, 0x03003860
.global gTransitionSave
.set gTransitionSave, 0x02000000
.global gTransitionTransient
.set gTransitionTransient, 0x0200f390
