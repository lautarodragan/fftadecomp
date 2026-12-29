/* Thumb main loop, complete [0x08000254, 0x08000438): 484 bytes.  Compiled at
 * -O0 like the rest of its object [0x08000254, 0x080007C8): every function
 * there sets up the -O0 frame pointer (push {r7, lr}, then r7 = sp) and reloads each
 * global per statement.  The startup code enters here through the Thumb
 * pointer 0x08000255; the loop below never returns. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    u16 unknown_00[3];
    u16 interrupt_enable : 16;
} InterruptState;

typedef struct {
    u8 unknown_00[5];
    u8 enabled : 8;
} DisplayState;

typedef struct {
    u16 value : 16;
} FrameFlag;

typedef struct {
    u8 unknown_00[9];
    u8 active;
} SoftResetGate;

typedef struct {
    u32 words[15];
} IrqCode;

extern u16 data_04000204;          /* WAITCNT */
extern InterruptState data_03000EA0;
extern u16 data_03000E50;
extern u32 data_040000B8;          /* DMA0CNT */
extern u32 data_040000C4;          /* DMA1CNT */
extern u32 data_040000D0;          /* DMA2CNT */
extern u32 data_040000DC;          /* DMA3CNT */
extern IrqCode data_030008D0;
extern const IrqCode data_0814942C;
extern u32 data_03007FFC;
extern u32 data_03000EE0;
extern DisplayState data_03000ED0;
extern u32 data_0200F370;
extern SoftResetGate data_030028A0;
extern u32 data_03000E58;
extern FrameFlag data_03000E10;

extern void func_0800337C(void);
extern void func_08002710(void);
extern void func_08000A48(void);
extern void func_0800105C(void);
extern void func_081414BC(void);
extern void func_081479DC(void);
extern void func_080032B0(void);
extern void func_0800323C(void);
extern void func_0800058C(void);
extern void func_08000670(void);
extern u16 func_08141D9C(void);
extern void func_0800977C(void);
extern void func_0800052C(void);
extern void func_080005CC(void);
extern void func_08141884(u32 discard, u32 flags);
extern void func_08003F10(void);
extern void func_08000460(void);

void func_08000254(void)
{
    data_04000204 = 0x45B6;
    data_03000EA0.interrupt_enable = data_03000E50 = 0;
    func_0800337C();
    func_08002710();
    data_040000B8 = 0;
    data_040000C4 = 0;
    data_040000D0 = 0;
    data_040000DC = 0;
    func_08000A48();
    func_0800105C();
    func_081414BC();
    func_081479DC();
    func_080032B0();
    func_0800323C();
    func_0800058C();
    data_030008D0.words[0] = data_0814942C.words[0];
    data_030008D0.words[1] = data_0814942C.words[1];
    data_030008D0.words[2] = data_0814942C.words[2];
    data_030008D0.words[3] = data_0814942C.words[3];
    data_030008D0.words[4] = data_0814942C.words[4];
    data_030008D0.words[5] = data_0814942C.words[5];
    data_030008D0.words[6] = data_0814942C.words[6];
    data_030008D0.words[7] = data_0814942C.words[7];
    data_030008D0.words[8] = data_0814942C.words[8];
    data_030008D0.words[9] = data_0814942C.words[9];
    data_030008D0.words[10] = data_0814942C.words[10];
    data_030008D0.words[11] = data_0814942C.words[11];
    data_030008D0.words[12] = data_0814942C.words[12];
    data_030008D0.words[13] = data_0814942C.words[13];
    data_030008D0.words[14] = data_0814942C.words[14];
    data_03007FFC = data_03000EE0;
    func_08000670();
    data_03000ED0.enabled = 1;
    if (func_08141D9C())
        data_0200F370 = 0;
    func_0800977C();
    func_0800052C();
    func_080005CC();
    while (1) {
        if (data_030028A0.active) {
            if (!(data_03000E58 & 0x100) || (data_03000E58 & 0x80)) {
                while (data_03000E10.value == 0)
                    ;
            } else {
                func_08141884(1, 0x80);
            }
            data_03000E10.value = 0;
            func_08003F10();
            func_08000460();
        } else {
            data_03000E10.value = 0;
            while (data_03000E10.value == 0)
                ;
            func_08000460();
        }
    }
    /* Unreachable; at -O0 this explicit return is the branch to the
     * epilogue at 0x08000430. */
    return;
}
