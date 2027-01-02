extern unsigned char *GetTaskData(void*);extern void UpdateScrollArrowFlags(void*);
void RemainingCore48_00068820(unsigned char *panel){if(panel[8]==4){if(GetTaskData(*(void **)(panel+16))[9]&1)return;}UpdateScrollArrowFlags(panel+132);}
