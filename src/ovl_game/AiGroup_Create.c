#include "common.h"
/** AiGroup_Create @ 0x800FDCB0 (GAME.OVL) [confirmed]
 * Obj_Create with update +0x48=AiGroup_Update, guide in +0x54, rotation +0x58/5C/60, angular speed +0x64/+0x68,
 * min/max at +0x74/+0x78 and mode at +0x7C, owner +0x98; with param_2!=0 (command 69 Script_Cmd_CreateAiGroup)
 * reads the members from group table 8011C2BC (stride 0xC) into slots 8011FCE8; with param_2==0
 * (Boss_LaunchParasites) installs +0x4C=AiGroup_Destroy and +0x94=1.
 */

typedef struct Rec { u16 shipIndex; u16 pad02; u16 composite; u8 pad06[6]; } Rec;
typedef struct Holder { u8 pad00[0x1C]; struct Ent *ent; } Holder;
typedef struct Ent { u8 pad00[0x100]; u32 flags; } Ent;
typedef struct Group {
    u8 pad00[0x48]; void *update; void *destroy; u8 pad50[4]; Holder *parent;
    s32 f58; s32 f5C; s32 f60; s32 f64; s32 f68; s32 f6C; s32 f70; s32 f74; s32 f78;
    u8 f7C; u8 f7D; u8 f7E; u8 count; s32 f80; u8 pad84[0x94 - 0x84]; u8 f94; u8 pad95[3]; s32 f98;
} Group;
typedef struct Tail { u8 pad00[0x2B]; u8 count; } Tail;
typedef struct Comp { u8 pad00[8]; u16 first; } Comp;
extern Rec *D_8011C2BC;
extern u16 D_8011C2B8;
extern u16 D_8011FCE4;
extern void **D_80116134;
extern Holder *D_8011FCE8[];
Group *Obj_Create(s32 a, s32 b, s32 c, s32 d, s32 e);
void AiGroup_Destroy(Group *g);
void AiGroup_Update(Group *g);
s32 Mission_GetCompositeIndex(Comp *c);
s32 Mission_CountCompositeMembers(Comp *c, s32 idx);
s32 AiGroup_AllocMemberSlots(void *g, s32 count);

Group *AiGroup_Create(Holder *parent, Comp *comp, s32 size, s32 arg3, u8 arg4, s32 arg5) {
    Group *g;
    u16 idx;
    s32 slot;
    s32 count;
    Rec *rec;
    Tail *p;

    g = Obj_Create(0, 0, 0, 0, 1);
    if (comp == 0) {
        g->destroy = AiGroup_Destroy;
    }
    g->f6C = 7;
    g->f68 = size << 2;
    g->f70 = 0x12D;
    g->parent = parent;
    g->f58 = 0;
    g->f5C = 0;
    g->f60 = 0;
    g->f64 = 0;
    g->f74 = size;
    g->f78 = arg3;
    g->f7C = arg4;
    g->f7D = 0;
    g->f80 = 0;
    g->f94 = (comp == 0);
    g->f98 = arg5;
    p = (Tail *)&g->parent;
    parent->ent->flags |= 0x20;
    g->update = AiGroup_Update;
    if (comp != 0) {
        idx = Mission_GetCompositeIndex(comp);
        rec = D_8011C2BC + comp->first;
        count = Mission_CountCompositeMembers(comp, idx);
        slot = AiGroup_AllocMemberSlots(p, count);
        for (; rec < D_8011C2BC + D_8011C2B8; rec++) {
            if (rec->composite != idx) break;
            {
                u16 oldSlot = (u16)slot;
                slot++;
                D_8011FCE8[oldSlot] = (Holder *)D_80116134[rec->shipIndex];
            }
            if (D_8011FCE8[(u16)slot - 1]->ent != 0) {
                D_8011FCE8[(u16)slot - 1]->ent->flags |= 0x80000000;
            }
            p->count++;
            D_8011FCE4++;
        }
        D_8011FCE8[(u16)slot] = 0;
    }
    return g;
}
