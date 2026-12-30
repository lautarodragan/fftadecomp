typedef signed short s16;
struct BattleContext;
struct ContextSelection { unsigned char unknown[78]; s16 selected; };
struct BattleContext *CoreRegion30_000A86EC(struct ContextSelection *selection)
{
    struct ContextSelection *base = selection;
    int offset = base->selected * 4;
    /* Original input base stays unchanged while the signed selector is read. */
    base = (struct ContextSelection *)((unsigned char *)base + 8);
    /* Preserve the separately formed slot base before the indexed word load. */
    return *(struct BattleContext **)((unsigned int)base + offset);
}
