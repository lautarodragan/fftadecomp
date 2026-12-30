typedef unsigned int u32;
struct LinkedNode { u32 word; u32 unknown_04; struct LinkedNode *next; };
struct ListOwner { u32 word; struct LinkedNode *head; };
typedef u32 (*ListNodeVisitor)(struct LinkedNode *node, void *context);


void VisitLinkedNodesFrom(const struct ListOwner *owner, struct LinkedNode *start,
                         ListNodeVisitor visit, void *context)
    __asm__("CoreClosure31_000C7CE4");
void VisitLinkedNodesFrom(const struct ListOwner *owner, struct LinkedNode *start,
                         ListNodeVisitor visit, void *context)
{
    void *incoming_context = context;
    struct LinkedNode *start_node = start;
    ListNodeVisitor visitor;
    void *visitor_context;
    const struct ListOwner *list_owner;
    struct LinkedNode *node;
    visitor = visit;
    visitor_context = incoming_context;
    list_owner = owner;
    node = start_node;
    /* The caller supplies a valid start; callback mutations govern subsequent links. */
    do {
        if (visitor(node, visitor_context) == 0)
            break;
        node = node->next;
        if (node == 0)
            node = list_owner->head;
    } while (start_node != node);
}
