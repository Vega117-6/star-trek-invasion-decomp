#include "common.h"
/** BorgTube_SpawnElementHazard @ 0x800D1A88 (GAME.OVL) [confirmed]
 * Element 0x400: Obj_Create(g8011a190, node position, 6) with update 800c0b08 + Fx_UpdateWreckSound, sound 0x81,
 * random rotation +-31 in +0x56..+0x5a; caller ActivateElement.
 */

typedef struct Hazard {
    u8 pad0[0xD];
    s8 b0D;
    u8 pad1[0x32];
    u32 fn40;
    u8 pad2[4];
    u32 fn48;
    u32 fn4C;
    u32 fn50;
    s16 s54;
    s16 s56;
    s16 s58;
    s16 s5A;
    s32 w5C;
    s32 w60;
    s32 w64;
    s32 w68;
    u8 pad3[4];
    s32 w70;
    s32 w74;
    s16 s78;
    u8 pad4[0x1A];
    void *owner;
    void *parent;
    u8 pad5[0x1C];
    s32 w_B8;
    u8 pad6[0x40];
    u32 flags;
} Hazard;
typedef struct Parent {
    u8 pad[0x24];
    u8 pos[0x34];
    s32 node;
    s32 w5C;
    s32 w60;
    s32 w64;
} Parent;
extern s16 D_8011A190;
extern s32 D_8005695C;
extern void func_800C0B08(void);
extern void Fx_UpdateWreckSound(void);
extern void BorgTube_OnHazardHit(void);
extern void BorgTube_DestroyHazard(void);
Hazard *Obj_Create(s32 type, s32 x, s32 y, s32 z, s32 extra);
void Model_NodeToWorld(void *a, void *pos, s32 node, s32 *out);
s32 Snd_PlayAtPosition();
s32 rand(void);
void BorgTube_SpawnElementHazard(void **owner, Parent *parent) {
    s32 pos[3];
    Hazard *h;
    s32 seed;
    Model_NodeToWorld(*owner, parent->pos, parent->node, pos);
    h = Obj_Create(D_8011A190, pos[0], pos[1], pos[2], 6);
    h->fn40 = (u32)func_800C0B08;
    h->fn48 = (u32)Fx_UpdateWreckSound;
    h->fn50 = (u32)BorgTube_OnHazardHit;
    h->fn4C = (u32)BorgTube_DestroyHazard;
    h->b0D = -1;
    h->w_B8 = 0x7FFF;
    h->owner = owner;
    h->parent = parent;
    h->s54 = 0x28A;
    h->w70 = 0;
    h->flags |= 0x10002;
    h->w74 = Snd_PlayAtPosition((u8 *)h + 0x14, 0x81);
    h->s56 = (rand() & 0x3F) - 0x1F;
    h->s58 = (rand() & 0x3F) - 0x1F;
    h->s5A = (rand() & 0x3F) - 0x1F;
    h->w64 = 0;
    h->w60 = 0;
    h->w5C = 0;
    h->w68 = 0;
    parent->w5C = (s32)h;
    parent->w60 = 0;
    parent->w64 = 0;
    D_8005695C = (-D_8005695C >> 3) ^ (D_8005695C << 5);
    if (D_8005695C & 1) {
        h->s78 = 0;
    } else {
        h->s78 = 1;
    }
}
