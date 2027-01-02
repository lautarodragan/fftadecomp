#define ADDRESS_0200F430 0x0200f430

struct TaskGroup;
struct TaskNode;
extern void DestroyTaskIn(struct TaskGroup *, struct TaskNode *);


/* The actual removal retains all real task callbacks, unlinking and frees. */
void RemoveManagedTask(struct TaskNode *node)
    __asm__("SceneActionDependency_000D3864");
void RemoveManagedTask(struct TaskNode *node)
{
    DestroyTaskIn(*(struct TaskGroup **)ADDRESS_0200F430, node);
}
