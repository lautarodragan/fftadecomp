struct Task;
extern unsigned int IsTaskDone(struct Task *);
extern void DestroyTask(struct Task *);

static inline unsigned char Finished(struct Task *task)
{ if(IsTaskDone(task) != 0) return 1; else return 0; }
struct Task *RemainingBand43_000E07F8(struct Task *task)
{
 if(task != (struct Task *)0) {
   if(Finished(task)) {DestroyTask(task);return (struct Task *)0;}
 }
 return task;
}
