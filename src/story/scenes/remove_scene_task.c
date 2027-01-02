/* 0x08121BB8 RemoveSceneTask */
struct TaskGroup;
struct TaskNode;
struct SceneRoot { struct TaskGroup *group; };
extern struct SceneRoot *gStoryScene;
extern void DestroyTaskIn(struct TaskGroup *,struct TaskNode *);
void RemoveSceneTask(struct TaskNode *node)
{
 DestroyTaskIn(gStoryScene->group,node);
}
