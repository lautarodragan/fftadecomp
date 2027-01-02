/* 0x0813EBB4 CopyRectangle */
#include "ffta/types.h"

extern void CpuSet(const void *source, void *destination, u32 control);

/* BIOS CpuSet with control word 4 (four halfwords). */
void CopyRectangle(const void *source, void *destination)
{
    CpuSet(source, destination, 4);
}
