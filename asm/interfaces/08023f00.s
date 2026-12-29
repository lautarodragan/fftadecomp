.syntax unified
.thumb
.global AdvanceMenuController
.thumb_set AdvanceMenuController, 0x080241b5
.global AdvanceTransitionGroup
.thumb_set AdvanceTransitionGroup, 0x080069f5
.global CompleteTransitionCleanup
.thumb_set CompleteTransitionCleanup, 0x08024109
.global FillTransitionTiles
.thumb_set FillTransitionTiles, 0x0814186d
.global InitializeTransitionGroup
.thumb_set InitializeTransitionGroup, 0x08006a7d
.global PollMenuTransition
.thumb_set PollMenuTransition, 0x0802304d
.global PrepareMenuTransition
.thumb_set PrepareMenuTransition, 0x080227e9
.global ResetMenuTransition
.thumb_set ResetMenuTransition, 0x08023fd1
.global SetTransitionCallback
.thumb_set SetTransitionCallback, 0x08006add
.global StartTransitionDisplay
.thumb_set StartTransitionDisplay, 0x0808f74d
.global TransitionPrimaryCallback
.thumb_set TransitionPrimaryCallback, 0x080231d9
.global TransitionSecondaryCallback
.thumb_set TransitionSecondaryCallback, 0x08121909
.global gTransitionGroup
.set gTransitionGroup, 0x03002710
.global gTransitionMode
.set gTransitionMode, 0x0200f390
.global gTransitionNode
.set gTransitionNode, 0x03000e40
.global gTransitionWorkspace
.set gTransitionWorkspace, 0x03002820
