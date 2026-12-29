.syntax unified
.thumb
.global BindMenuTransition
.thumb_set BindMenuTransition, 0x08017db5
.global MenuTransitionCallback
.thumb_set MenuTransitionCallback, 0x08017f05
.global QueryMenuBoundaryMode
.thumb_set QueryMenuBoundaryMode, 0x0806fe15
.global UpdateMenuPastLastRow
.thumb_set UpdateMenuPastLastRow, 0x0806e4e1
.global gMenuBoundaryContext
.set gMenuBoundaryContext, 0x0200f428
