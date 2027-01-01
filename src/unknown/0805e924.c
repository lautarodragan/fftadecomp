typedef unsigned char u8;
typedef unsigned long u32;
struct ChoiceContext {
    u8 unknown_0000[0x1199];
    u8 field_1199;
    u8 field_119a;
    u8 unknown_119b;
    u8 active;
    u8 unknown_119d[13];
    u8 first_row;
    u8 unknown_11ab[0x9d];
    void *entries[0];
};
extern struct ChoiceContext *gMenuSelectionContext;
extern void ResetPanel(unsigned,unsigned,unsigned,unsigned);
extern void SetupChoice(unsigned,unsigned);
extern void ShowChoice(unsigned);
extern void SetChoiceRows(void *,unsigned);
extern void StepChoice(unsigned,unsigned);
extern unsigned QueryChoice(unsigned);
extern void ApplyChoice(void *);
extern void FinishChoice(void);

static inline void *GetChoiceEntry(unsigned index)
{
 return gMenuSelectionContext->entries[index];
}

void StepMenuChoice(void)
{
 do { if (gMenuSelectionContext->active == 0) {
  ResetPanel(0,0,30,10);
  SetupChoice(5,2);
  ShowChoice(5);
  SetChoiceRows(gMenuSelectionContext->entries,gMenuSelectionContext->first_row+2);
  gMenuSelectionContext->active=1;
  gMenuSelectionContext->field_119a=9;
  gMenuSelectionContext->field_1199=1;
 } else {
  u8 choice;

  StepChoice(5,0);
  choice=QueryChoice(5);
  if (choice != 2) {
   void *value=GetChoiceEntry(gMenuSelectionContext->first_row+choice);

   if (value) ApplyChoice(value);
  }
  gMenuSelectionContext->active=0;
  gMenuSelectionContext->field_119a=10;
  gMenuSelectionContext->field_1199=1;
  FinishChoice();
 } } while (0);
}
