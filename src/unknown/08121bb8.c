struct TaskGroup;
struct TaskNode;
struct SceneRoot { struct TaskGroup *group; };
extern struct SceneRoot *gSceneRoot;
extern void DestroyTaskIn(struct TaskGroup *,struct TaskNode *);
void CoreRegion_00121BB8(struct TaskNode *node)
{
 DestroyTaskIn(gSceneRoot->group,node);
}
