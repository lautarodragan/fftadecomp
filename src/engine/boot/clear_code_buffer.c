/* 0x080027E4 ClearCodeBuffer */
typedef unsigned char InitU8;
typedef unsigned short InitU16;
typedef unsigned int InitU32;

/* Clear the two initialized fields in four records with a 12-byte stride.
 * The other bytes in each record are left untouched.
 */
void ClearCodeBuffer(void *storage)
{
    volatile InitU8 *record = (volatile InitU8 *)storage;
    InitU32 cleared_value = 0;
    int remaining = 3;

    do {
        *(volatile InitU32 *)record = cleared_value;
        *(volatile InitU16 *)(record + 4) = (InitU16)cleared_value;
        record += 12;
        --remaining;
    } while (remaining >= 0);
}
