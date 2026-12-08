#include "common.h"
/** Proj_FireGlowingShot @ 0x800E035C (GAME.OVL) [confirmed]
 * Read: Proj_Alloc(owner,7), position in +0x2C/+0x38, lifetime +6=arma[+0x14]*30, velocity +0x44..4C =
 * normalized direction*arma[+4]>>12 (arma=8011c308+id*0x34), light radii +0x7C=r*9 +0x80=r*7 +0x84=r*5, Snd
 * 0x32; callers Player_UpdateSpecialMode and Weapon_UpdateTurretBurst.
 */

typedef struct { u8 pad0[4]; u16 speed; u8 pad1[0xE]; u16 life; u8 pad2[0x1E]; } ShotDef;
typedef struct Owner { struct Owner *parent; u8 pad[0x4C]; s32 root; u8 pad2[0x110]; s16 team; } Owner;
typedef struct Proj {
    u8 pad0[6];
    s16 life;
    u8 pad1[8];
    Owner *owner;
    s32 team;
    u8 pad2[0x14];
    s32 pos0[3];
    s32 pos[3];
    s32 vel[3];
    u8 pad3[0x24];
    s16 spin[3];
    u16 pad4;
    s32 f7C;
    s32 f80;
    s32 f84;
    s32 f88;
} Proj;
extern ShotDef *D_8011C308;
Proj *Proj_Alloc(s32 a, s32 b);
void Math_NormalizeVector(s32 *src, s32 *dst);
void Snd_PlayAtPosition(s32 *pos, s32 id, s32 v);

Proj *Proj_FireGlowingShot(Owner *owner, s32 *pos, s32 *dir, s32 power, s32 weapon)
{
  ShotDef *def = D_8011C308 + weapon;
  Proj *p;
  s32 vec[3];
  s32 t;
  s32 root;
  if ((owner->parent == 0) || ((root = owner->parent->root) == 0))
  {
    root = 0;
  }
  p = Proj_Alloc(root, 7);
  if (p != 0)
  {
    t = pos[0];
    p->pos[0] = t;
    p->pos0[0] = t;
    t = pos[1];
    p->pos[1] = t;
    p->pos0[1] = t;
    t = pos[2];
    p->pos[2] = t;
    p->pos0[2] = t;
    p->life = def->life * 30;
    p->owner = owner;
    p->team = owner->team;
    Math_NormalizeVector(dir, vec);
    p->vel[0] = (vec[0] * def->speed) >> 12;
    p->vel[1] = (vec[1] * def->speed) >> 12;
    p->vel[2] = (vec[2] * def->speed) >> 12;
    p->spin[0] = ((u32) (vec[0] * 75)) >> 9;
    p->spin[1] = ((u32) (vec[1] * 75)) >> 9;
    weapon = vec[2];
    p->f7C = power * 9;
    p->f80 = power * 7;
    p->f84 = power * 5;
    p->f88 = 0;
    p->spin[2] = ((u32) (weapon * 75)) >> 9;
    Snd_PlayAtPosition(pos, 50, weapon);
  }
  return p;
}
