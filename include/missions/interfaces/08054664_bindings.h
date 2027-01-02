typedef unsigned char u8; typedef unsigned short u16; typedef unsigned int u32; typedef int s32;
struct Surface { u8 reserved[16]; u32 tiles; u8 *data; };
struct Keys { u16 held, pressed; };
extern u8 *gRoot;
extern struct Surface gBackground2,gBackground3;
extern struct Keys gKeys;
extern const void *gTextTable[];
extern const u16 gMessageMap[];
extern const u8 gMessageBytes[],gTextureSource[];
extern void NSetupRegion(int,int,int,int);
extern void SetListCursorFlags(void*,int);
extern void NInitializeMenu(void);
extern u8 NGetStage(void*);
extern void NInitializeController(void*,u8,int,int,int,u16);
extern void NSetControllerOption(void*,int);
extern void NSetControllerEnabled(void*,int);
extern int NHasSelectedPoolUnit(void);
extern void NSetControllerMode(void*,int);
extern void NSetControllerText(void*,int);
extern void InitializeWindow(void*,void*,void*,int,int,int,int,int,int,int,int,int);
extern void OpenWindow(void*,int);
extern void NSetRegion(int,int,int,int);
extern u8 UpdateWindow(void*);
extern void NFillWindow(void*,int,int,int);
extern void InitializeMenuListForWindow(void*,void*,u16,int);
extern void LoadText(void*,const void*,void*,int,int,int);
extern void ClearTextTiles(void*,int);
extern void DrawText(void*,void*,void*,u8,int,int,int);
extern void RedrawList(void*);
extern void CloseMenu(void*,int);
extern void ReleaseServedPrisoners(void);
extern void NOpenListWindow(void*,int,int,int,int,int,int);
extern void NBindList(void*,void*,int,int);
extern u16 CountVisibleListRows(void*);
extern void NSetListText(const void*,void*,u8,int);
extern void InitializeMenuCursors(void*,void*,int);
extern void SetListRowPalette(void*,int,int);
extern void OpenHelpDialogAtRow(void*,u8,void*,void*,int);
extern void SetCurrentDialog(void*);
extern void SaveFullRowsBehindDialog(void);
extern void NAdvanceChoice(void*,int,int,int,void*,int);
extern void UpdateMenuCursors(void*);
extern void SetRoutine(void*,int,void*);
extern u16 UpdateDialog(void);
extern void NCloseMenu(void);
extern void NClearRegion(int,int,int,int);
extern void DisposeRoutines(void*);
#define AT(o) (gRoot + (o))
#define BYTE(o) (*(u8*)AT(o))
#define HALF(o) (*(u16*)AT(o))
#define WORD(o) (*(u32*)AT(o))
#define POINTER(o) (*(void**)AT(o))
