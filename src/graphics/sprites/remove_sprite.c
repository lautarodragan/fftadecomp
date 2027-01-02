/* 0x08011428 RemoveSprite */
#include "engine/tasks/task_tree.h"

struct DefinitionListNode {
    u8 entry_state;
    u8 unknown_01[27];
    u8 list_index;
    u8 unknown_1d[27];
    struct DefinitionListNode *previous;
    struct DefinitionListNode *next;
};
typedef char DefinitionListNodeMustBe64Bytes[
    sizeof(struct DefinitionListNode) == 64 ? 1 : -1];

extern struct DefinitionListNode *gSpriteList0;
extern struct DefinitionListNode *gSpriteList1;
extern struct DefinitionListNode *gDrawnSprites;
extern struct DefinitionListNode *gSpriteList3;

void RemoveSprite(struct DefinitionListNode *node_pointer)
{
    struct DefinitionListNode *node = node_pointer;
    struct DefinitionListNode **head = 0;
    struct DefinitionListNode *previous;
    struct DefinitionListNode *next;

    switch (node->list_index) {
    case 0:
        head = &gSpriteList0;
        break;
    case 1:
        head = &gSpriteList1;
        break;
    case 2:
        head = &gDrawnSprites;
        break;
    case 3:
        head = &gSpriteList3;
        break;
    }

    previous = node->previous;
    next = node->next;
    if (previous != 0)
        previous->next = next;
    else
        *head = next;
    if (next != 0)
        next->previous = previous;
    node->entry_state = 0;
}
