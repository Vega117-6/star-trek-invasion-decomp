/** Fx_SpawnSpriteBurst @ 0x80090A30 (GAME.OVL) [confirmed]
 * Verified; previous note corrected on callers (Paras_OnDestroyed 800c6b2c and Proj_OnImpactClass11 80075018,
 * not Proj_UpdateMissile): creates once the singleton manager in DAT_8005904C (Obj_Create,
 * +0x48=Fx_UpdateSpriteBurst, +0x4C=Fx_DestroySpriteBurst, block list at +0x54); for each call Mem_Alloc(0x6DC)
 * appended (link +0x6D8): position (VECTOR copied from param_1) at +0, texture descriptor DAT_80056B68+0x11F0 at
 * +0x10, precomputed UV/CLUT/TPage 4bpp (+0x14..+0x1F; tpage with 0x20 = semi-transparency mode 1), 35 (0x23)
 * particles of 0x30 bytes from +0x28, live counter +0x22=0, emission duration +0x24=param_2, identity matrix at
 * +0x6B8.
 */
#include "common.h"

typedef struct Tex {
    u16 w0;
    u16 w2;
    u8 b4;
    u8 pad5;
    u8 b6;
    u8 pad7;
    u16 w8;
    u16 wA;
} Tex;
typedef struct Item { s16 w0; u8 pad2[0x2E]; } Item;
typedef struct Burst {
    u8 vec[0x10];
    Tex *tex;
    u8 b14;
    u8 b15;
    s16 w16;
    u8 b18;
    u8 b19;
    s16 w1A;
    u8 b1C;
    u8 b1D;
    u8 b1E;
    u8 b1F;
    s16 count;
    s16 w22;
    s16 w24;
    s16 pad26;
    Item item[1];
} Burst;
typedef struct BurstNode {
    u8 pad0[0x6D8];
    struct BurstNode *next;
} BurstNode;
typedef struct Mgr {
    u8 pad0[0x48];
    void *update;
    void *destroy;
    u8 pad50[4];
    BurstNode *list;
} Mgr;
typedef struct Ctx {
    u8 pad0[0x11F0];
    Tex tex;
} Ctx;

Mgr *Obj_Create(s32, s32, s32, s32, s32);
void *Mem_Alloc(s32);
void Math_CopyVector(void *, void *);
void Math_SetIdentityMatrix(void *);
extern void Fx_UpdateSpriteBurst(void);
extern void Fx_DestroySpriteBurst(void);
extern Mgr *D_8005904C[];
extern Ctx *D_80056B68;

void Fx_SpawnSpriteBurst(void *pos, s16 arg1) {
    Mgr *mgr;
    BurstNode *cur;
    Burst *b;
    u32 x;
    u32 y;
    s32 i;
    u16 t;
    s32 h;

    if (D_8005904C[0] == 0) {
        D_8005904C[0] = Obj_Create(0, 0, 0, 0, 1);
        D_8005904C[0]->update = Fx_UpdateSpriteBurst;
        D_8005904C[0]->destroy = Fx_DestroySpriteBurst;
        mgr = D_8005904C[0];
        mgr->list = 0;
    } else {
        mgr = D_8005904C[0];
    }
    cur = mgr->list;
    b = Mem_Alloc(0x6DC);
    ((BurstNode *)b)->next = 0;
    if (cur == 0) {
        mgr->list = (BurstNode *)b;
    } else {
        while (cur->next != 0) {
            cur = cur->next;
        }
        cur->next = (BurstNode *)b;
    }
    Math_CopyVector(pos, b);
    Math_SetIdentityMatrix((u8 *)b + 0x6B8);
    b->w24 = arg1;
    b->count = 0x23;
    b->w22 = 0;
    b->tex = &D_80056B68->tex;
    x = (D_80056B68->tex.w0 & 0x3F) * 4;
    y = *((u8 *)&D_80056B68->tex + 2);
    b->b14 = x;
    b->b15 = y;
    b->b18 = x + b->tex->b4 * 4 - 1;
    b->b19 = y;
    b->b1C = x;
    h = b->tex->b6 - 1;
    b->b1D = y + h;
    b->b1E = x + b->tex->b4 * 4 - 1;
    h = b->tex->b6 - 1;
    b->b1F = y + h;
    b->w16 = (b->tex->wA << 6) | ((b->tex->w8 >> 4) & 0x3F);
    b->w1A = ((0 & 0x3) << 7) | ((1 & 0x3) << 5) | ((b->tex->w2 >> 4) & 0x10) | ((b->tex->w0 & 0x3FF) >> 6) | ((b->tex->w2 & 0x200) << 2);
    for (i = 0; i < b->count; i++) {
        b->item[i].w0 = 0;
    }
}
