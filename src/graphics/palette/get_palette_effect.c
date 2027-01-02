/* 0x08148738 GetPaletteEffect */
struct RangeRequestNode;

/* The caller consumes the unchanged full pointer before inspecting its links. */
struct RangeRequestNode *GetPaletteEffect(struct RangeRequestNode *node);
struct RangeRequestNode *GetPaletteEffect(struct RangeRequestNode *node)
{
    return node;
}
