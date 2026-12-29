.syntax unified
.thumb
.global CollectUpdatedMissionRecords
.thumb_set CollectUpdatedMissionRecords, 0x080d1c95
.global MissionCollectionRoot
.set MissionCollectionRoot, 0x03002810
.global MissionSnapshotsDiffer
.thumb_set MissionSnapshotsDiffer, 0x08035fc5
.global ReloadMissionSnapshotFromSave
.thumb_set ReloadMissionSnapshotFromSave, 0x08035f8d
.global StoreCachedMissionRecord
.thumb_set StoreCachedMissionRecord, 0x080301b1
