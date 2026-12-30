/* Embedded42_00A398B0
   entry 0x08A398B0, 6 bytes (plus 2 bytes of alignment), between
   0x08A398A8 and 0x08A398B8 in the block that is copied to IWRAM
   (installed at 0x03006CFC). No catalogue row covered it. */
typedef unsigned char u8;

struct BattleContextByte63View {
    u8 unknown00[63];
    u8 control63;
};

/* Table slot 0x08394050 dispatches to the installed Thumb code at 0x03006CFC. */
void func_08A398B0(struct BattleContextByte63View *context, u8 value)
{
    context->control63 = value;
}
