typedef unsigned int u32;

extern void CpuSet(const void *source, void *destination, u32 control);

void RemainingBand43_000DAE70(const void *source, void *destination)
{
    CpuSet(source, destination, 160U);
}

asm("\n.global CopyDefinitionWindowScanlines\n.thumb_set CopyDefinitionWindowScanlines,RemainingBand43_000DAE70\n");
