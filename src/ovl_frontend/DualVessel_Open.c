#include "common.h"
/** DualVessel_Open @ 0x800828A8 (FRONTEND.OVL) [confirmed]
 * Allocates 0x150 bytes, sets GTE lights and loads with Trk_LoadByIndex the 3 models of table 0x80093CF8 for
 * both players, positions the cursor on the ships of options +0x14/+0x18
 */

typedef struct VesselSlot {
    s32 trk;
    s32 a;
    s32 b;
    s32 c;
    s32 pad;
    u8 matrix[0x20];
} VesselSlot;

typedef struct DualState {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
    VesselSlot first[3];
    VesselSlot second[3];
} DualState;

typedef struct TrkEntry {
    s32 id;
    s32 a;
    s32 b;
    s32 c;
    s32 pad2;
    s32 d;
    s32 e;
    s32 f;
    s32 pad3[4];
} TrkEntry;

typedef struct Owner {
    u8 pad[0x10];
    u8 *info;
} Owner;

typedef struct Slot4 {
    u8 pad[4];
    DualState *state;
} Slot4;

extern s32 D_8009978C, D_80099790, D_80099794;
extern s32 D_8009979C, D_800997A0, D_800997A4;
extern u8 D_80099784, D_80099785, D_80099786;
extern u8 D_80099788, D_80099789, D_8009978A;
extern s32 *D_80056B68;
extern s32 D_800AFA88;
extern TrkEntry D_80093CF8[];

void *Mem_Alloc(s32);
void Light_InitDefaults(void);
void VectorNormal(s32 *, s32 *);
void Light_SetDirection(s32, s32 *);
void Light_SetColor(s32, u8, u8, u8);
void SetBackColor(s32, s32, s32);
void Model_ResetAll(void);
void Vram_SetClutArea(s32, s32, s32);
void Frontend_LoadFontAndVerify(void);
s32 Trk_LoadByIndex(u16, s32);
void Math_SetIdentityMatrix(void *);
void DualVessel_ShowName(void *, void *, s32, s32);
void DualVessel_ShowStatBars(void *, void *, s32, s32);

void DualVessel_Open(Owner *arg0, Slot4 *arg1) {
    s32 v[3];
    s32 *saved;
    s32 *ids;
    DualState *st;
    s32 i;
    s32 trk;
    s32 off4, off5, off6;

    st = Mem_Alloc(0x150);
    arg1->state = st;
    st->fC = 0;
    st->f8 = 0;
    st->f4 = 0;
    st->f0 = 0;
    Light_InitDefaults();
    v[0] = D_8009978C;
    v[1] = D_80099790;
    v[2] = D_80099794;
    VectorNormal(v, v);
    Light_SetDirection(0, v);
    Light_SetColor(0, D_80099784, D_80099785, D_80099786);
    v[0] = D_8009979C;
    v[1] = D_800997A0;
    v[2] = D_800997A4;
    VectorNormal(v, v);
    Light_SetDirection(1, v);
    Light_SetColor(1, D_80099788, D_80099789, D_8009978A);
    Light_SetColor(2, 0, 0, 0);
    SetBackColor(0x20, 0x20, 0x20);
    i = 0;
    Model_ResetAll();
    Vram_SetClutArea(0x230, 0x46, 0xB9);
    saved = D_80056B68;
    D_80056B68 = &D_800AFA88;
    Frontend_LoadFontAndVerify();
    ids = (s32 *)(arg0->info + 0x14);
    off6 = 0xB4;
    off5 = 0x18;
    off4 = 0;
    do {
        TrkEntry *e = (TrkEntry *)((u8 *)D_80093CF8 + off4);
        VesselSlot *p;
        trk = Trk_LoadByIndex(e->id, 0);
        if (e->id == ids[0]) {
            st->f8 = i;
        }
        if (e->id == ids[1]) {
            st->fC = i;
        }
        p = (VesselSlot *)((u8 *)st + off5);
        p->trk = trk;
        p->a = e->a;
        p->b = e->b;
        p->c = e->c;
        Math_SetIdentityMatrix(p->matrix);
        p = (VesselSlot *)((u8 *)st + off6);
        p->trk = trk;
        p->a = e->d;
        off5 += 0x34;
        off4 += 0x30;
        p->b = e->e;
        i++;
        p->c = e->f;
        Math_SetIdentityMatrix(p->matrix);
        off6 += 0x34;
    } while (i != 3);
    {
        D_80056B68 = saved;
        st->f10 = st->f8;
        st->f14 = st->fC;
    }
    DualVessel_ShowName(arg0, arg1, 0, 0x1E);
    DualVessel_ShowName(arg0, arg1, 1, 0x1E);
    DualVessel_ShowStatBars(arg0, arg1, 0, 0x1E);
    DualVessel_ShowStatBars(arg0, arg1, 1, 0x1E);
}
