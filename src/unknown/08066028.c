typedef unsigned short u16;
extern void *GetTaskData(void *);
void CoreFrontier_00066028(void *object) {
 u16 *payload = GetTaskData(object);
 payload[3] = 0;
 payload[2] = 64;
}
