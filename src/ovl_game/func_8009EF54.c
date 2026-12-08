#include "common.h"
/** Script_Init @ 0x8009EF54 (GAME.OVL) [confirmed]
 * Called by Mission_LoadData: 80115fa4=801199e4 (event descriptors), 8011c274=0x3d, allocates
 * 8011614c=nodes*0x28, clears timer table 80116140 (0xff, 0x100 bytes), Script_ResetThreads, enables all
 * triggers (+0x14=1), clears +0x20 of the objects, starts the functions with bit0 of +0xc
 * (Script_StartAutoThread).
 */

struct AutoEnt { u8 pad0[0xA]; u16 id; u8 flags; u8 pad1[0x1C - 0xD]; };
struct GrpEnt { u8 pad0; u8 count; u16 first; u8 pad1[4]; };
struct Rec30 { u8 pad0[0x14]; u8 flag; u8 pad1[0x30 - 0x15]; };
struct Rec24 { u8 pad0[0x20]; u8 flag; u8 pad1[3]; };

s32 Mem_Alloc(s32 size);
void Script_InitHandlerTables(void);
void Script_NopPostCommandHook(void);
void Script_ResetThreads(void);
void Script_StartAutoThread(struct AutoEnt *e);
void memset_80042F00(void *p, s32 v, s32 n);

extern void *D_80115FA4;
extern u8 D_801199E4[];
extern s16 D_8011C274;
extern u16 D_8011C292;
extern s32 D_8011614C;
extern s32 D_8011D580;
extern u8 D_8011D550;
extern s32 D_8011D568;
extern u8 D_8011D55C;
extern u8 D_8011D574;
extern s32 D_80116148;
extern u8 *D_80116140;
extern u8 D_8011C2D4;
extern struct AutoEnt *D_8011C2F4;
extern u16 D_8011C2F0;
extern s16 D_8011D592;
extern u8 D_8011D56C;
extern u8 D_8011D595;
extern struct GrpEnt *D_8011C29C;
extern struct Rec30 *D_8011C2A0;
extern u16 D_8011C2D6;
extern struct Rec24 *D_8011C2DC;

void Script_Init(void) {
    s32 i, j;
    u16 z = 0;
    s32 size;
    struct AutoEnt *e;
    struct GrpEnt *g;
    struct Rec30 *r;
    struct Rec24 *q;

    D_80115FA4 = D_801199E4;
    D_8011C274 = 0x3D;
    i = 0;
    Script_InitHandlerTables();
    size = D_8011C292 * 40;
    D_8011614C = Mem_Alloc(size);
    memset_80042F00((void *)D_8011614C, 0, size);
    D_8011D580 = 0xFFFF;
    D_8011D550 = 0;
    D_8011D568 = 0;
    D_8011D55C = 0xFF;
    D_8011D574 = 0;
    D_80116148 = 0;
    memset_80042F00(D_80116140, 0xFF, 0x100);
    D_8011C2D4 = 1;
    Script_ResetThreads();
    Script_NopPostCommandHook();
    e = D_8011C2F4;
    D_8011D592 = 0;
    D_8011D56C = 0;
    D_8011D595 = 1;
    if (D_8011C2F0 != 0) {
        do {
            if ((e->flags & 1) && e->id != 0xFFFF) {
                Script_StartAutoThread(e);
            }
            i++;
            e++;
        } while ((u16)i < D_8011C2F0);
    }
    i = 0;
    g = D_8011C29C;
    if (D_8011C292 != 0) {
        do {
            j = 0;
            r = D_8011C2A0 + g->first;
            if (z < g->count) {
                do {
                    r->flag = 1;
                    j++;
                    r++;
                } while ((u16)j < g->count);
            }
            i++;
            g++;
        } while ((u16)i < D_8011C292);
    }
    q = D_8011C2DC;
    i = 0;
    if (D_8011C2D6 != 0) {
        do {
            q->flag = 0;
            i++;
            q++;
        } while ((u16)i < D_8011C2D6);
    }
}
