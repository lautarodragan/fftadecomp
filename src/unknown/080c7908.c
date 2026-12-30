typedef unsigned int u32;
struct ListNode { u32 word; struct ListNode *previous, *next; };
struct TreeNode { u32 word0, word4; struct TreeNode *parent, *left, *right; };
struct TreeContainer { void *pool; struct ListNode *head; struct TreeNode *root; };
typedef char HeadAt4[(u32)&((struct TreeContainer *)0)->head == 4 ? 1 : -1];
typedef char RootAt8[(u32)&((struct TreeContainer *)0)->root == 8 ? 1 : -1];
extern void FreeRemainingListNodes(void *pool, struct ListNode *node);
extern void ReleaseContainerAllocation(void *pool, void *allocation);

static inline void ClearContainerListInline(struct TreeContainer *owner)
{
    struct TreeContainer *clear_owner = owner;
    void *pool;
    struct ListNode *head;
    pool = owner->pool;
    head = owner->head;
    if (head != 0) {
        struct ListNode *next = head->next;
        if (next != 0)
            FreeRemainingListNodes(pool, next);
        ReleaseContainerAllocation(pool, head);
    }
    clear_owner->head = 0;
}
static inline void FreeTreeNodesInline(struct TreeContainer *container)
{
    struct TreeContainer *clear_owner = container;
    void *pool;
    struct TreeNode *node;
    struct TreeNode *previous;
    struct TreeNode *root;
    /* The original retains this separate root-clear alias across traversal. */
    pool = container->pool;
    node = container->root;
    previous = (struct TreeNode *)-1;
    root = node;
scan_node:
    if (node != 0) {
        struct TreeNode *left = node->left;
        struct TreeNode *right = node->right;
        if (left != 0 && left != previous && right != previous) {
            previous = node;
            node = left;
            goto scan_node;
        }
        if (right != 0 && right != previous) {
            previous = node;
            node = right;
            goto scan_node;
        }
        ReleaseContainerAllocation(pool, node);
        if (node != root) {
            previous = node;
            node = node->parent;
            goto scan_node;
        }
    }
    {
        struct TreeNode *cleared = 0;
        /* Preserve the original defined zero value before root-address materialization. */
        clear_owner->root = cleared;
    }
}
/* Each cleanup captures its own pool. The final pool is reloaded only after
 * both phases, retained across container release, and returned in full. */
void *DestroyTreeContainer(struct TreeContainer *container)
{
    struct TreeContainer *final_owner = container;
    void *pool;
    /* Defined incoming alias retained for the original final pool reload. */
    ClearContainerListInline(container);
    FreeTreeNodesInline(container);
    pool = final_owner->pool;
    ReleaseContainerAllocation(pool, container);
    return pool;
}
