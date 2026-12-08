#include "common.h"
/** Weapon_UpdateMineEntity @ 0x800AFD9C (GAME.OVL) [confirmed]
 * Update of mines: state +0x166 0 moving (stopped if |vel|<0x14 on all three axes), 1 armed (countdown +0x60
 * then +0x50), 2 detonation (+0x58-=+0x5C); at <=0 Ship_CollectInRange (radius +0x0E, or +0x26 if 0x80000) and
 * Ship_ApplyDamage with +2/+0 (or +0x1E/+0x1C), id 0x14 with 0x80000 fires Weapon_FireOmniBurst.
 */

typedef struct Ent Ent;
struct Ent {
    u8 pad00[0xE];
    s16 spriteFrame;
    u8 pad10[4];
    s32 x, y, z;
    s32 anchorX, anchorY, anchorZ;
    u8 pad2C[0x10];
    s32 hp;
    u8 pad40[0xC];
    void (*onFree)(Ent *);
    void (*onExpire)(Ent *);
    s32 frame;
    s32 timer;
    s32 step;
    s32 countdown;
    u8 pad64[0x14];
    s32 owner;
    u8 pad7C[0x30];
    s32 vx, vy, vz;
    s32 ticks;
    u8 padBC[0x10];
    u8 colorR, colorG, colorB, colorA;
    s32 d0, d4, d8, dc;
    u8 padE0[0x1C];
    s32 flags;
    s32 flags2;
    u8 pad104[4];
    s32 damage;
    u8 pad10C[0x5A];
    u8 state;
    u8 pad167;
    u8 type;
};

extern Ent *D_80059AD8[];
extern s32 D_80056A9C;
extern s32 D_80116DA0;
extern u8 *D_8011C308;
extern s16 D_8011DAF6[];

extern void Weapon_UpdateMineHoming(Ent *e);
extern s32 Ship_CollectInRange(Ent *e, s32 radius, Ent **out, s32 mode);
extern void Math_NormalizeVector(s32 *in, s32 *out);
extern void Stats_CountPlayerHit(Ent *e, s32 owner);
extern void Ship_ApplyDamage(Ent *t, s32 dmg, s32 *pos, s32 *dir, s16 a, s16 b, s32 c);
extern void Versus_ScoreKill(Ent *t, s32 killer);
extern void Shield_CheckDomeHit(s32 *pos, s32 radius);
extern void Fx_SpawnSparkBurst(s32 *pos, s32 a, s32 b, s32 c, s32 d);
extern void Fx_SpawnDetonationFlash(Ent *e, s32 *pos, s32 radius, s32 type, s32 flag);
extern void Weapon_FireOmniBurst(Ent *e);
extern void WeaponType_OnProjectileFree(s32 type);

void Weapon_UpdateMineEntity(Ent *e)
{
  u8 *info;
  s32 hit;
  s32 i;
  s32 count;
  s32 radius;
  s32 a;
  s32 b;
  s32 dir[3];
  s32 unused[2];
  Ent *t;
  s32 v;
  s32 v1;
  s32 v2;
  s32 v3;
  s32 dmgType;
  info = D_8011C308 + (e->type * 0x34);
  hit = 0;
  if ((((e->type == 0x14) && (e->state != 0)) && (!(e->flags2 & 0x80000))) && (D_80056A9C != 0))
  {
    Weapon_UpdateMineHoming(e);
  }
  if (!(e->flags & 0x1000))
  {
    e->x = e->x + e->vx;
    e->y = e->y + e->vy;
    e->z = e->z + e->vz;
    e->vx = ((e->x - e->anchorX) * 200) >> 8;
    e->vy = ((e->y - e->anchorY) * 200) >> 8;
    e->vz = ((e->z - e->anchorZ) * 200) >> 8;
  }
  switch (e->state)
  {
    case 0:
      v1 = e->vx;
      if (v1 < 0)
    {
      v1 = -v1;
    }
      if (v1 < 0x14)
    {
      v2 = e->vy;
      if (v2 < 0)
      {
        v2 = -v2;
      }
      if (v2 < 0x14)
      {
        v3 = e->vz;
        if (v3 < 0)
        {
          v3 = -v3;
        }
        if (v3 < 0x14)
        {
          e->state = 1;
          e->d0 = e->d8;
          e->d4 = e->dc;
          e->flags |= 0x10000;
        }
      }
    }
      break;

    case 1:
      v = e->countdown;
      if (v != 0)
    {
      v--;
      e->countdown = v;
      if (v <= 0)
      {
        e->onExpire(e);
      }
    }
      break;

    case 2:
      e->ticks++;
      e->timer -= e->step;
      if (e->timer <= 0)
    {
      if (e->flags2 & 0x80000)
      {
        radius = *((u16 *) (info + 0x26));
        a = *((u16 *) (info + 0x1E));
        b = *((u16 *) (info + 0x1C));
      }
      else
      {
        radius = *((u16 *) (info + 0xE));
        a = *((u16 *) (info + 2));
        b = *((u16 *) (info + 0));
      }
      count = Ship_CollectInRange(e, radius, D_80059AD8, 0);
      do { i = 0; } while (0);
      if (count > 0)
      {
        do
        {
          t = D_80059AD8[i];
          dir[0] = t->x - e->x;
          dir[1] = t->y - e->y;
          dir[2] = t->z - e->z;
          Math_NormalizeVector(dir, dir);
          D_80116DA0 = hit;
          if (hit == 0)
          {
            Stats_CountPlayerHit(t, e->owner);
          }
          if (e->flags2 & 0x80000)
          {
            Ship_ApplyDamage(t, e->damage, &e->x, dir, a, b, -e->type);
          }
          else
          {
            Ship_ApplyDamage(t, e->damage, &e->x, dir, a, b, e->type);
          }
          t->colorR = 0xFF;
          t->colorG = 0xFF;
          t->colorB = 0xFF;
          t->colorA = 0x1E;
          t->flags2 |= 0x100000;
          hit = 1;
          if ((D_8011DAF6[0] != 0) && (t->hp <= 0))
          {
            Versus_ScoreKill(t, e->d0);
          }
          i++;
        }
        while (i < count);
      }
      Shield_CheckDomeHit(&e->x, radius);
      Fx_SpawnSparkBurst(&e->x, 200, 500, -1, 15);
      Fx_SpawnDetonationFlash(e, &e->x, radius, e->type, e->flags2 & 0x80000);
      if (e->flags2 & 0x80000)
      {
        if (e->type != 0x11)
        {
          if (e->type == 0x14)
          {
            Weapon_FireOmniBurst(e);
          }
        }
      }
      WeaponType_OnProjectileFree(e->type);
      e->onFree(e);
      return;
    }
      e->step += 0x10;
      break;

  }

  e->spriteFrame = e->frame;
}
