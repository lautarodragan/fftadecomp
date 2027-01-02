typedef unsigned short u16;
extern void *GetTaskData(void *);
void RemainingCore48_00066018(void *object) {
 u16 *payload = GetTaskData(object);
 payload[2] = 128;
}
