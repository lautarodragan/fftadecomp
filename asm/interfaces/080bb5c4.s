.syntax unified
.thumb
.global GetFrame
.thumb_set GetFrame, 0x080a88ed
.global GetFrameCount
.thumb_set GetFrameCount, 0x080a88e1
.global GetFrameHeader
.thumb_set GetFrameHeader, 0x080a880d
.global GetFrameRelation
.thumb_set GetFrameRelation, 0x080a8811
.global GetRelationCount
.thumb_set GetRelationCount, 0x080a8831
.global GetRelationFlag
.thumb_set GetRelationFlag, 0x080a8859
.global ActionFollowsRecommendation
.thumb_set ActionFollowsRecommendation, 0x081352cd
.global UnitHasExclusionFlag
.thumb_set UnitHasExclusionFlag, 0x080c8281
.global gGame
.set gGame, 0x02000000
