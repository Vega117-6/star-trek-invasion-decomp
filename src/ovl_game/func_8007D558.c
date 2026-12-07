/** Weapon_DeployDecoy @ 0x8007D558 (GAME.OVL) [confirmed]
 * Fire handler of the slot 'DECOY CRAFT' (Weapon_BuildSecondaryList, id 0x1A): Ship_Create, Color_InitFade,
 * Reticle_ReleaseTarget; installs Decoy_Update/Decoy_Draw (already named as callbacks loaded from 0x8007D558).
 */
#include "common.h"

typedef struct Fade Fade;
typedef struct Ship Ship;
typedef struct Ext { u8 pad0[0x15C]; Fade *fade; } Ext;
struct Ship {
    Ext *ext;
    u8 pad04[9];
    u8 f0D;
    u8 pad0E[6];
    s32 pos[3];
    u8 pad20[0x18];
    s32 f38;
    s32 f3C;
    s32 draw;
    u8 pad44[4];
    s32 update;
    u8 pad4C[0x6C];
    s32 fB8;
    u8 padBC[0x14];
    Ship *fD0;
    s32 fD4;
    u8 padD8[0x24];
    u32 flags;
    u32 flags2;
    u8 pad104[8];
    u8 matrix[0x34];
    s32 f140;
    u8 pad144[0x1C];
    s16 type;
    s16 f162;
    s16 f164;
};
typedef struct Player { u8 pad0[4]; Ship *ship; } Player;
typedef struct Reticle { u8 pad0[0x18]; Ship *target; u8 pad1C[0xAC]; } Reticle;
extern Player *g_CurrentCamera;
extern s16 D_80058DCA;
extern Ship *g_PlayerShips;
extern Reticle D_8011E650[];
extern Ship *Ship_Create(s32 type, s32 x, s32 y, s32 z, s32 flag);
extern void Math_CopyMatrixRot(void *src, void *dst);
extern void *Mem_Alloc(s32 n);
extern void Color_InitFade(Fade *f, s32 a, s32 b, s32 n, s32 mode);
extern void Reticle_ReleaseTarget(Reticle *r);
extern void Snd_Play(s32 id, s32 pan);
extern void Decoy_Update(void);
extern void Decoy_Draw(void);

void Weapon_DeployDecoy(Ship *owner) {
    Ship *src;
    Ship *decoy;
    Reticle *r;
    s32 idx;
    s32 t3c;
    s16 sidx;

    src = g_CurrentCamera->ship;
    decoy = Ship_Create(src->type, src->pos[0], src->pos[1], src->pos[2], 1);
    decoy->update = (s32)Decoy_Update;
    decoy->draw = (s32)Decoy_Draw;
    Math_CopyMatrixRot(src->matrix, decoy->matrix);
    decoy->f0D = src->f0D;
    decoy->fD0 = src;
    decoy->fD4 = src->f164;
    decoy->fB8 = 0x2EE;
    decoy->f38 = src->f38;
    t3c = src->f3C;
    decoy->flags |= 0x18000;
    decoy->flags |= 0x8004000;
    decoy->flags2 |= 0x8000;
    decoy->f3C = t3c;
    decoy->f140 = owner->f140;
    if (owner->flags & 0x40000000) {
        decoy->flags |= 0x40000000;
    }
    if (owner->ext->fade == 0) {
        owner->ext->fade = Mem_Alloc(0x18);
    }
    Color_InitFade(owner->ext->fade, 0x808080, 0xFFFFFF, 0x1E, 2);
    if (decoy->ext->fade == 0) {
        decoy->ext->fade = Mem_Alloc(0x18);
    }
    Color_InitFade(decoy->ext->fade, 0x808080, 0xFFFFFF, 0x1E, 2);
if (D_80058DCA >= 2) {
        idx = src == g_PlayerShips;
        if (D_8011E650[idx].target == src) {
            Reticle_ReleaseTarget(&D_8011E650[idx]);
        }
    }
    Snd_Play(0x6B, 0xF);
}
