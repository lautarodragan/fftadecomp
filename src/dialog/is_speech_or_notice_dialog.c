/* 0x08018484 IsSpeechOrNoticeDialog */
typedef unsigned char u8;
typedef unsigned int u32;
extern u32 IsNoticeDialog(u32 profile);

static inline u32 IsExtendedStreamProfile(u8 profile)
{
    u32 result = 0;
    if ((u8)(profile - 3) <= 1 || profile == 10 || profile == 11 ||
        profile == 12 || profile == 13 || profile == 15 || profile == 14)
        result = 1;
    return result;
}
u32 IsSpeechOrNoticeDialog(u8 profile);
u32 IsSpeechOrNoticeDialog(u8 profile)
{
    u32 result = 0;
    if (IsExtendedStreamProfile(profile) || (u8)IsNoticeDialog(profile))
        result = 1;
    return result;
}
