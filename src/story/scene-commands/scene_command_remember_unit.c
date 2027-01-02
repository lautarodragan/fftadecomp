/* 0x0812260C SceneCommandRememberUnit */
/* Original opcode52 unit/status filter and explicit selection-lane transaction. */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
struct Unit {u8 gap[40];u16 flags;u8 tail[222];};
struct Record {struct Unit *unit;};
struct Game {u8 gap[0x80];struct Unit units[24];u8 gap2[0x2178-0x80-24*264];u8 selections[3];u8 gap3[0x2fc4-0x217b];struct Unit secondary[12];u8 gap4[0x3ca6-0x2fc4-12*264];u16 selected;};
extern struct Game gGame;
extern void * GetContentContext(void);
extern struct Unit * FindSceneUnit(int);
extern struct Record * FindRecord(void *,struct Unit *);
extern int CollectRecords(void *,struct Record **);
extern int Check8240(struct Unit *);
extern int Check8260(struct Unit *);
extern int Check8298(struct Unit *);
extern int ReadProperty(struct Unit *,int);
extern struct Unit * FindNumberedUnit(u8);

static inline void SetSelection(u8 *selection, u32 value) { *selection = value; }

unsigned int SceneCommandRememberUnit(void *unused,u8 *command)
{
    struct Record *records[13];
    struct Unit *selected;
    struct Unit *unit;
    struct Record *record;
    void *context;
    int index = 0;
    int count;
    u8 value;
    int slot;

    if (command[1] > 253) {
        context = GetContentContext();
        if (FindRecord(context,FindSceneUnit(2))) {
            unit = gGame.units;
            unit->flags |= 0x400;
            return 272;
        }
        count = CollectRecords(GetContentContext(),records);
        selected = 0;
        for (; index < count; ++index) {
            record = records[index];
            if ((u8)Check8240(record->unit)) continue;
            if ((u8)Check8260(record->unit)) continue;
            if ((u8)Check8298(record->unit)) continue;
            if (command[1] == 254) {
                value = ReadProperty(record->unit,1);
                if (value == 94) continue;
                if (value == 10) continue;
                if (value == 9) continue;
                if (value == 4) continue;
                if (value == 12) continue;
            }
            selected = record->unit;
            break;
        }
        unit = gGame.units;
        for (index = 0; index <= 23; ++index,++unit) {
            if (unit == selected) {
                unit->flags |= 0x400;
                break;
            }
        }
    } else {
        selected = FindNumberedUnit(command[1]);
        unit = gGame.secondary;
        for (; index <= 11; ++index,++unit) {
            if (unit == selected) {
                switch (command[2]) {
                case 0: SetSelection(&gGame.selections[0], index+1); break;
                case 1: SetSelection(&gGame.selections[1], index+1); break;
                case 2: SetSelection(&gGame.selections[2], index+1); break;
                }
                slot = command[2];
                if (slot == 0) gGame.selected = gGame.selections[slot];
                break;
            }
        }
    }
    return 272;
}
