typedef unsigned char u8;
typedef short s16;

struct PositionSubject {
    u8 unknown_00[24];
    struct { s16 value; } *limit;
};
struct PositionOwner {
    void *unknown_00;
    u8 *subject;
};
struct PositionFlags {
    u8 unknown_00[16];
    u8 flags;
};
extern unsigned position(void *, unsigned);

void CoreClosure31_000541B0(struct PositionFlags *panel, struct PositionOwner *owner)
{
    if ((u8)position(owner->subject, 0))
        panel->flags |= 4;
    else
        panel->flags &= 251;
    if ((u8)position(owner->subject, 0) == *(s16 *)(owner->subject + 24) - 4)
        panel->flags &= 247;
    else
        panel->flags |= 8;
}
