/* 0x0812B2EC LoadNameEntryPortrait */
typedef unsigned char u8;
typedef unsigned int u32;
typedef void (*CopyRoutine)(void *,const void *,u32);
extern u8 NamePageWorkspace[];
extern u8 NamePageShadow[];
extern CopyRoutine gCopyBytes;
extern u32 DecodeRecordAsset(void *,const void *);
extern void CpuSet(const void *,void *,u32);
extern u32 LoadRecordSlot(const void *,u32);
extern void CopyRecordTable(void *,u32);
void LoadNameEntryPortrait(const void *);
void LoadNameEntryPortrait(const void *record)
{
    u32 count=DecodeRecordAsset(NamePageWorkspace,record);
    CpuSet(NamePageWorkspace,(void *)0x06014800,(count<<10)>>11);
    CopyRecordTable(NamePageWorkspace,(u8)LoadRecordSlot(record,1));
    gCopyBytes(NamePageShadow,NamePageWorkspace,96);
}
