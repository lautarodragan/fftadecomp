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
} SystemStart;

typedef struct {
    u16 value : 16;
} MainRoutinesFlag;

typedef struct {
    u8 unknown_00[9];
    u8 active;
} LinkStart;

typedef struct {
    u32 words[15];
} IntrTable;

extern u16 REG_WAITCNT __asm__("data_04000204");
extern InterruptState gInterrupts;
extern u16 gInterruptEnable;
extern u32 REG_DMA0CNT __asm__("data_040000B8");
extern u32 REG_DMA1CNT __asm__("data_040000C4");
extern u32 REG_DMA2CNT __asm__("data_040000D0");
extern u32 REG_DMA3CNT __asm__("data_040000DC");
extern IntrTable gIntrTable;
extern const IntrTable gDefaultIntrTable __asm__("data_0814942C");
extern u32 gBiosInterruptHandler __asm__("data_03007FFC");
extern u32 gInterruptCode;
extern SystemStart gSystem;
extern u32 gFlash;
extern LinkStart gLink;
extern u32 gLinkReceived;
extern MainRoutinesFlag gMainRoutines;

extern void BlankScreenAtBoot(void);
extern void ClearMemoryAtBoot(void);
extern void InitializeDma(void);
extern void InitializeSpriteLists(void);
extern void InitializeSound(void);
extern void InitializePaletteEffects(void);
extern void InitializeDisplayRegisters(void);
extern void InitializeBackgrounds(void);
extern void InstallInterruptCode(void);
extern void InitializeKeyRepeat(void);
extern u16 IdentifyFlash(void);
extern void InitializeGame(void);
extern void InitializeRoutineLists(void);
extern void EnableInterrupts(void);
extern void IntrWait(u32 discard, u32 flags);
extern void UpdateLink(void);
extern void UpdateFrame(void);

void AgbMain(void)
{
    REG_WAITCNT = 0x45B6;
    gInterrupts.interrupt_enable = gInterruptEnable = 0;
    BlankScreenAtBoot();
    ClearMemoryAtBoot();
    REG_DMA0CNT = 0;
    REG_DMA1CNT = 0;
    REG_DMA2CNT = 0;
    REG_DMA3CNT = 0;
    InitializeDma();
    InitializeSpriteLists();
    InitializeSound();
    InitializePaletteEffects();
    InitializeDisplayRegisters();
    InitializeBackgrounds();
    InstallInterruptCode();
    gIntrTable.words[0] = gDefaultIntrTable.words[0];
    gIntrTable.words[1] = gDefaultIntrTable.words[1];
    gIntrTable.words[2] = gDefaultIntrTable.words[2];
    gIntrTable.words[3] = gDefaultIntrTable.words[3];
    gIntrTable.words[4] = gDefaultIntrTable.words[4];
    gIntrTable.words[5] = gDefaultIntrTable.words[5];
    gIntrTable.words[6] = gDefaultIntrTable.words[6];
    gIntrTable.words[7] = gDefaultIntrTable.words[7];
    gIntrTable.words[8] = gDefaultIntrTable.words[8];
    gIntrTable.words[9] = gDefaultIntrTable.words[9];
    gIntrTable.words[10] = gDefaultIntrTable.words[10];
    gIntrTable.words[11] = gDefaultIntrTable.words[11];
    gIntrTable.words[12] = gDefaultIntrTable.words[12];
    gIntrTable.words[13] = gDefaultIntrTable.words[13];
    gIntrTable.words[14] = gDefaultIntrTable.words[14];
    gBiosInterruptHandler = gInterruptCode;
    InitializeKeyRepeat();
    gSystem.enabled = 1;
    if (IdentifyFlash())
        gFlash = 0;
    InitializeGame();
    InitializeRoutineLists();
    EnableInterrupts();
    while (1) {
        if (gLink.active) {
            /* Two players. UpdateLink never sets bit 8, so the wait for the serial
             * interrupt is not used. */
            if (!(gLinkReceived & 0x100) || (gLinkReceived & 0x80)) {
                while (gMainRoutines.value == 0)
                    ;
            } else {
                IntrWait(1, 0x80);
            }
            gMainRoutines.value = 0;
            UpdateLink();
            UpdateFrame();
        } else {
            gMainRoutines.value = 0;
            while (gMainRoutines.value == 0)
                ;
            UpdateFrame();
        }
    }
    /* Unreachable; at -O0 this explicit return is the branch to the
     * epilogue at 0x08000430. */
    return;
}
