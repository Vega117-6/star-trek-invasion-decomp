#include "common.h"
/** Mission_FixupPointers @ 0x80096D98 (GAME.OVL) [confirmed]
 * 8011c2dc=8011c310; Mission_RelocateString on the strings (objects +4, types +0/+4, groups +4, composites +4,
 * triggers +0x10, functions +0, variables and sets +0, hardpoints +0xc). Types: +0x10<<8,
 * +0x28=8011c2c0+idx*0x10, +0x2e/+0x30 *256/100. Then Ai_BuildClassActionLists.
 */

typedef struct ShipType {
    char *name;
    char *desc;
    u8 pad8[8];
    s32 flags10;
    u8 pad14[0x14];
    union {
        u16 index;
        void *ptr;
    } link;
    u8 pad2C[2];
    s16 scaleA;
    s16 scaleB;
    u8 pad32[0x12];
} ShipType;

void Mission_RelocateString(void *p);
void Ai_BuildClassActionLists(void);
extern u16 D_80115FA0;
extern u16 D_8011C258;
extern u8 *D_8011C25C;
extern u16 D_8011C284;
extern u8 *D_8011C288;
extern u16 D_8011C290;
extern u8 *D_8011C294;
extern u16 D_8011C298;
extern u8 *D_8011C2A0;
extern u8 *D_8011C2C0;
extern u16 D_8011C2D6;
extern u8 *D_8011C2DC;
extern u16 D_8011C2E0;
extern u8 *D_8011C2E4;
extern u16 D_8011C2F0;
extern u8 *D_8011C2F4;
extern u16 D_8011C2F8;
extern ShipType *g_ShipTypes;
extern u16 D_8011C30C;
extern u8 *D_8011C310;

void Mission_FixupPointers(void) {
    u8 *p;
    ShipType *t;
    u16 i;
    u16 n;

    D_8011C2DC = D_8011C310;
    n = D_8011C30C;
    p = D_8011C2DC;
    D_8011C2D6 = n;
    for (i = 0; i < D_8011C30C; i++) {
        Mission_RelocateString(p + 4);
        p += 0x24;
    }
    t = g_ShipTypes;
    i = 0;
    while (i < D_8011C2F8) {
        i++;
        Mission_RelocateString((u8 *)t + 4);
        Mission_RelocateString(t);
        t->scaleA = (t->scaleA << 8) / 100;
        t->flags10 <<= 8;
        t->scaleB = (t->scaleB << 8) / 100;
        t->link.ptr = D_8011C2C0 + t->link.index * 16;
        t++;
    }
    p = D_8011C2E4;
    for (i = 0; i < D_8011C2E0; i++) {
        Mission_RelocateString(p + 4);
        p += 0x14;
    }
    p = D_8011C288;
    for (i = 0; i < D_8011C284; i++) {
        Mission_RelocateString(p + 4);
        p += 0xC;
    }
    p = D_8011C2A0;
    for (i = 0; i < D_8011C298; i++) {
        Mission_RelocateString(p + 0x10);
        p += 0x30;
    }
    p = D_8011C2F4;
    for (i = 0; i < D_8011C2F0; i++) {
        Mission_RelocateString(p);
        p += 0x1C;
    }
    p = D_8011C294;
    for (i = 0; i < D_8011C290; i++) {
        Mission_RelocateString(p);
        p += 0xC;
    }
    p = D_8011C25C;
    for (i = 0; i < D_8011C258; i++) {
        Mission_RelocateString(p);
        p += 0xC;
    }
    p = D_8011C2C0;
    for (i = 0; i < D_80115FA0; i++) {
        Mission_RelocateString(p + 0xC);
        p += 0x10;
    }
    Ai_BuildClassActionLists();
}
