typedef unsigned char u8;
typedef unsigned short u16;
struct SlotChoice { u16 observed0;u8 choice;u8 observed3; };
struct MenuChoiceView {u8 observed_prefix[296];struct SlotChoice slots[0];};
extern struct MenuChoiceView *gMenuChoiceContext;

unsigned QueryMenuSlotChoice(u8 slot) {
 unsigned offset;
 u8 *base;
 struct MenuChoiceView **cell=&gMenuChoiceContext;
 offset=4*slot+296;
 base=(u8 *)*cell;
 base+=offset;
 return base[2];
}
