.syntax unified
.thumb
.global CompactDeferredUnitRoster
.thumb_set CompactDeferredUnitRoster, 0x080891bd
.global EnterTransitionResetLoop
.thumb_set EnterTransitionResetLoop, 0x080231c1
.global FinishTransitionCallbacks
.thumb_set FinishTransitionCallbacks, 0x08022dd1
.global GetTransitionGameFlag
.thumb_set GetTransitionGameFlag, 0x080c9541
.global ReleaseTransitionAllocation
.thumb_set ReleaseTransitionAllocation, 0x080247fd
.global ReleaseTransitionHeap
.thumb_set ReleaseTransitionHeap, 0x0802282d
.global ReleaseTransitionResources
.thumb_set ReleaseTransitionResources, 0x08096cb9
.global gTransitionCleanup
.set gTransitionCleanup, 0x0200f3ac
.global gTransitionSave
.set gTransitionSave, 0x02000000
