typedef unsigned char u8;
struct SelectionRoot {u8 observed[0x560];u8 group;u8 observed561;u8 subindex;u8 option;};
struct SelectionContext {struct SelectionRoot *root;};
unsigned QueryNormalizedMenuSelection(struct SelectionContext *ctx)
{
    unsigned base = 1 + ctx->root->group * 18;
    unsigned start = 18 * ctx->root->group + 1;

    if (ctx->root->group == 16) if (ctx->root->option == 2)
        ctx->root->option = 1;
    return base = start + 6 * ctx->root->option + ctx->root->subindex;
}
