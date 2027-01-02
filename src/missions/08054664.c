#include "missions/interfaces/08054664_bindings.h"

enum SelectedUnitInterfaceState {
    UNIT_POOL_INITIALIZE = 0,
    UNIT_POOL_SHOW_SELECTED_NOTICE = 200,
    UNIT_POOL_WAIT_NOTICE_CONTROLLER = 201,
    UNIT_POOL_PREPARE_NOTICE_TEXTURE = 202,
    UNIT_POOL_WAIT_NOTICE_ACK = 203,
    UNIT_POOL_WAIT_NOTICE_CLOSE = 204,
    UNIT_POOL_SHOW_MAIN_MESSAGE = 20,
    UNIT_POOL_OPEN_MAIN_LIST = 21,
    UNIT_POOL_BIND_MAIN_LIST = 22,
    UNIT_POOL_HANDLE_MAIN_LIST = 23,
    UNIT_POOL_HIDE_MAIN_WINDOW = 40,
    UNIT_POOL_WAIT_MAIN_WINDOW_CLOSE = 41,
    UNIT_POOL_SHOW_FINISH_MESSAGE = 44,
    UNIT_POOL_WAIT_FINISH_CONTROLLER = 45,
    UNIT_POOL_WAIT_DETAILS = 60,
    UNIT_POOL_CLOSE_INTERFACE = 255
};

/* Callback ABIs remain unconfirmed; retain their original scalar addresses. */
enum SelectedUnitCallbackAddress {
    SELECTED_UNIT_CALLBACK_08017E81_ADDRESS = 0x08017E81,
    SELECTED_UNIT_CALLBACK_0805463D_ADDRESS = 0x0805463D,
    SELECTED_UNIT_CALLBACK_08054DA9_ADDRESS = 0x08054DA9,
    SELECTED_UNIT_CALLBACK_08054E15_ADDRESS = 0x08054E15,
    SELECTED_UNIT_CALLBACK_08055F11_ADDRESS = 0x08055F11
};

/* Shared task frame: selected-unit processing and its notification/choice continuation. */
void UpdatePrisonMenu(void *unused, u8 *state);
void UpdatePrisonMenu(void *unused, u8 *state)
{
    u8 tiles[512], palette[512];
    u8 phase = *state;
    switch (phase) {
    case UNIT_POOL_INITIALIZE: {
        u8 stage;
        void *controller;
        u16 tile;
        NSetupRegion(0,0,240,160);
        SetListCursorFlags(AT(0x14dc),0); SetListCursorFlags(AT(0x14f0),0);
        SetListCursorFlags(AT(0x1778),0); SetListCursorFlags(AT(0x178c),0);
        NInitializeMenu();
        stage=NGetStage(AT(0xcd4));
        controller=AT(0xcd4);
        NInitializeController(controller,stage,4,0,55,(u16)(((s32)(0x0600a800-gBackground2.tiles))/32));
        NSetControllerOption(AT(0xcd4),0);
        NSetControllerEnabled(AT(0xcd4),1);
        if ((u8)NHasSelectedPoolUnit()) *state=UNIT_POOL_SHOW_SELECTED_NOTICE; else *state=UNIT_POOL_SHOW_MAIN_MESSAGE;
        break;
    }
    case UNIT_POOL_SHOW_SELECTED_NOTICE:
        NSetControllerMode(AT(0xcd4),1); NSetControllerText(AT(0xcd4),107); *state=UNIT_POOL_WAIT_NOTICE_CONTROLLER; break;
    case UNIT_POOL_WAIT_NOTICE_CONTROLLER:
        if (NGetStage(AT(0xcd4))!=5) break;
        InitializeWindow(AT(0x1490),gBackground2.data,gBackground3.data,6,10,18,6,2048,32,13,3,11);
        OpenWindow(AT(0x1490),1); NSetRegion(6,10,18,6); *state=UNIT_POOL_PREPARE_NOTICE_TEXTURE; break;
    case UNIT_POOL_PREPARE_NOTICE_TEXTURE: {
        void *window,*buffer;
        u16 tile;
        if (!UpdateWindow(AT(0x1490))) break;
        NFillWindow(gBackground3.data+((BYTE(0x14a1)*32+BYTE(0x14a0))*2+2),832,11,4);
        window=AT(0x1490); buffer=AT(0x1504);
        tile=(u16)(((s32)(0x0600c000-gBackground2.tiles))/32);
        InitializeMenuListForWindow(window,buffer,tile,2);
        {
        u8 *formatAddress=AT(0x14db);
        u32 zero=0;
        *formatAddress=11;
        LoadText(tiles,gTextureSource,palette,9,zero,zero);
        ClearTextTiles((void*)0x0600c000,BYTE(0x14d1)<<2);
        DrawText(AT(0x19c8),(void*)0x0600c000,tiles,BYTE(0x14d1),zero,zero,zero);
        RedrawList(AT(0x14bc)); BYTE(0x2db0)=zero; *state=UNIT_POOL_WAIT_NOTICE_ACK; } break;
    }
    case UNIT_POOL_WAIT_NOTICE_ACK: {
        if (BYTE(0x2db0)<=19) ++BYTE(0x2db0);
        /* A requires the minimum display delay; B bypasses it. */
        if (!((gKeys.pressed&1) && BYTE(0x2db0)>19) && !(gKeys.pressed&2)) break;
        CloseMenu(AT(0x1490),1); ReleaseServedPrisoners(); *state=UNIT_POOL_WAIT_NOTICE_CLOSE; break;
    }
    case UNIT_POOL_WAIT_NOTICE_CLOSE:
        if (!UpdateWindow(AT(0x1490))) break;
        *state=UNIT_POOL_SHOW_MAIN_MESSAGE; NSetRegion(0,0,0,0); break;
    case UNIT_POOL_SHOW_MAIN_MESSAGE:
        if (NGetStage(AT(0xcd4))==5) NSetControllerMode(AT(0xcd4),4);
        else NSetControllerMode(AT(0xcd4),1);
        NSetControllerText(AT(0xcd4),90); *state=UNIT_POOL_OPEN_MAIN_LIST; break;
    case UNIT_POOL_OPEN_MAIN_LIST:
        if (NGetStage(AT(0xcd4))!=5) break;
        NOpenListWindow(AT(0x1490),0,9,12,9,384,0);
        NBindList(AT(0x1490),AT(0xb54),3,0); *state=UNIT_POOL_BIND_MAIN_LIST; break;
    case UNIT_POOL_BIND_MAIN_LIST: {
        void *window,*buffer;
        u16 tile;
        u8 index;
        if (!UpdateWindow(AT(0x1490))) break;
        window=AT(0x1490); buffer=AT(0x1504);
        tile=(u16)(((s32)(0x0600c000-gBackground2.tiles))/32);
        InitializeMenuListForWindow(window,buffer,tile,3);
        for (index=0;index<CountVisibleListRows(AT(0x14bc));index=(u8)(index+1))
            NSetListText(gTextTable[24+index],AT(0x14bc),index,0);
        RedrawList(AT(0x14bc)); InitializeMenuCursors(AT(0x1490),(void*)SELECTED_UNIT_CALLBACK_08017E81_ADDRESS,0);
        SetListCursorFlags(AT(0x14dc),3); SetListRowPalette(AT(0x14bc),0,11);
        {
            u8 *root=gRoot;
            *(u16*)(root+0x2cec)=2;
            *(void**)(root+0x2ce4)=(void*)SELECTED_UNIT_CALLBACK_0805463D_ADDRESS;
            *(void**)(root+0x2ce8)=root+0x2d08;
            *(void**)(root+0x2d08)=state;
            *(u32*)(root+0x2d0c)=40;
            *(u32*)(root+0x2d10)=44;
            *(u16*)(root+0x2cf8)=1;
            *(void**)(root+0x2cf0)=(void*)SELECTED_UNIT_CALLBACK_08054DA9_ADDRESS;
            *(void**)(root+0x2cf4)=state;
            SetListCursorFlags(root+0x14dc,3);
        } *state=UNIT_POOL_HANDLE_MAIN_LIST; break;
    }
    case UNIT_POOL_HANDLE_MAIN_LIST:
        if (gKeys.pressed&4) {
            const u8 *messages=gMessageBytes;
            const u16 *map=gMessageMap;
            struct DetailEffect { u8 prefix[17]; u8 row; };
            struct DetailEffect *effect=(struct DetailEffect*)AT(0x14dc);
            OpenHelpDialogAtRow(gRoot,messages[map[effect->row]*2],&gBackground2,&gBackground3,2);
            SetCurrentDialog(gRoot); SaveFullRowsBehindDialog(); *state=UNIT_POOL_WAIT_DETAILS; BYTE(0x1475)=phase;
        } else {
            NAdvanceChoice(AT(0x1490),128,0,0,AT(0x2ce4),2); UpdateMenuCursors(AT(0x1490));
        }
        break;
    case UNIT_POOL_HIDE_MAIN_WINDOW: CloseMenu(AT(0x1490),0); *state=UNIT_POOL_WAIT_MAIN_WINDOW_CLOSE; break;
    case UNIT_POOL_WAIT_MAIN_WINDOW_CLOSE: if (UpdateWindow(AT(0x1490))) *state=BYTE(0x2d38); break;
    case 42: SetRoutine(AT(0x1478),0,(void*)SELECTED_UNIT_CALLBACK_08054E15_ADDRESS); break;
    case 43: SetRoutine(AT(0x1478),0,(void*)SELECTED_UNIT_CALLBACK_08055F11_ADDRESS); break;
    case UNIT_POOL_SHOW_FINISH_MESSAGE: NSetControllerMode(AT(0xcd4),4); NSetControllerText(AT(0xcd4),102); *state=UNIT_POOL_WAIT_FINISH_CONTROLLER; break;
    case UNIT_POOL_WAIT_FINISH_CONTROLLER: if (!NGetStage(AT(0xcd4))) *state=UNIT_POOL_CLOSE_INTERFACE; break;
    case UNIT_POOL_WAIT_DETAILS: if (UpdateDialog()) { SetCurrentDialog(AT(0xcd4)); *state=BYTE(0x1475); } break;
    case UNIT_POOL_CLOSE_INTERFACE:
        NCloseMenu(); NClearRegion(0,0,0,0); NSetRegion(0,0,0,0);
        DisposeRoutines(AT(0x1478)); BYTE(0x1474)=254; break;
    }
}
