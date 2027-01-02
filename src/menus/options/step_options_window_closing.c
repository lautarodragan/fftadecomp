/* 0x08008E78 StepOptionsWindowClosing */
typedef unsigned char u8;extern u8 *gOptionsMenu;extern unsigned UpdateWindow(void*);unsigned StepOptionsWindowClosing(unsigned unused){return (u8)UpdateWindow(gOptionsMenu+708);}
