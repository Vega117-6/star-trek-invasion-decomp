#include "common.h"
/** Player_EnableLockMode @ 0x800E4F10 (GAME.OVL) [confirmed]
 * String LOCKMODE ON, Snd_Play(0x83), sets +0x0C=1, raycast Collision_RaycastShip along the ship axis for 120000
 * units (matrix +0x110/+0x116/+0x11C) for the attach point, zeroes ext+0x2C and loads lockmode flight parameters
 * into 8011E360+player*0x80 (0x1A00, 400, 12000, 0x2000, 0x8700...), raises script event 0x26; only caller
 * Player_UpdateTargeting.
 */

#define F(p, t, o) (*(t *)((u8 *)(p) + (o)))

extern void ApplyTransposeMatrixLV(void *, void *, void *);
extern void Cam_SaveState(s16);
extern s32 Collision_RaycastShip(s32 *, s32 *, void *, void *);
extern void Hud_ShowMessage(s32, s32, s32, s32, s32, s32, s32);
extern void Script_DispatchEvent(s32 *, s32, s32, s32 *, s32);
extern void Script_RaiseEvent(s32, s32, s32, s32 *, s32);
extern void Snd_Play(s32, s32);
extern s32 D_8004F7A4;
extern s32 D_80058CC0;
extern s16 D_80058DCC;
extern u8 D_8005B470;
extern s16 D_8005BD54;
extern u8 D_8005BDA8;
typedef struct LockSlot {
    s32 flags;
    u8 pad4[0x10];
    void *ptr;
    u8 pad18[4];
    s32 *flag;
    u8 pad20[0x64 - 0x20];
} LockSlot;
extern LockSlot D_8005C9B0[];
extern void *D_80115ED4;
extern void *D_80115ED8;
extern s32 D_80115F2C;
extern s32 D_8011D810;
extern u8 D_8011E360;
extern void *D_80058C98;

void Player_EnableLockMode(void *arg0, void *arg1)
{
  s32 sp20[3];
  s32 sp30[3];
  s32 sp40[2];
  u8 *st;
  s16 *flag;
  void *cam;
  u8 *c;
  void *v;
  u8 *w;
  s32 *new_var;
  st = (&D_8011E360) + (D_80058DCC << 7);
  if (D_8005C9B0[*((s16 *) (((u8 *) arg1) + 0x160))].flags & 1)
  {
    flag = (s16 *) D_8005C9B0[*((s16 *) (((u8 *) arg1) + 0x160))].flag;
  }
  else
  {
    flag = (s16 *) (*((s32 *) (((u8 *) D_8005C9B0[*((s16 *) (((u8 *) arg1) + 0x160))].ptr) + 0x30)));
  }
  if (((*((s8 *) (((u8 *) arg1) + 0xD))) >= 2) && ((*flag) == 1))
  {
    *((s16 *) (((u8 *) st) + 0x7C)) = 0;
    sp20[0] = *((s32 *) (((u8 *) (*((void **) (((u8 *) D_80058C98) + 4)))) + 0x14));
    sp20[1] = *((s32 *) (((u8 *) (*((void **) (((u8 *) D_80058C98) + 4)))) + 0x18));
    sp20[2] = *((s32 *) (((u8 *) (*((void **) (((u8 *) D_80058C98) + 4)))) + 0x1C));
    sp30[0] = (*((s32 *) (((u8 *) (*((u8 **) (((u8 *) D_80058C98) + 4)))) + 0x14))) + (((*((s16 *) (((u8 *) (*((u8 **) (((u8 *) D_80058C98) + 4)))) + 0x110))) * 0x1D4C0) >> 12);
    sp30[1] = (*((s32 *) (((u8 *) (*((u8 **) (((u8 *) D_80058C98) + 4)))) + 0x18))) + (((*((s16 *) (((u8 *) (*((u8 **) (((u8 *) D_80058C98) + 4)))) + 0x116))) * 0x1D4C0) >> 12);
    c = *((u8 **) (((u8 *) D_80058C98) + 4));
    c = *((u8 **) (((u8 *) D_80058C98) + 4));
    sp30[2] = (*((s32 *) (((u8 *) c) + 0x1C))) + (((*((s16 *) (((u8 *) c) + 0x11C))) * 0x1D4C0) >> 12);
    if (Collision_RaycastShip(sp20, sp30, arg1, st + 0x3C) != 0)
    {
      *((s32 *) (((u8 *) st) + 0x78)) = D_8011D810;
      *((s32 *) (((u8 *) st) + 0x3C)) -= *((s32 *) (((u8 *) arg1) + 0x14));
      *((s32 *) (((u8 *) st) + 0x40)) -= *((s32 *) (((u8 *) arg1) + 0x18));
      *((s32 *) (((u8 *) st) + 0x44)) -= *((s32 *) (((u8 *) arg1) + 0x1C));
      ApplyTransposeMatrixLV(((u8 *) arg1) + 0x10C, st + 0x3C, st + 0x3C);
      goto common;
    }
  }
  else
  {
    *((s16 *) (((u8 *) st) + 0x7C)) = 1;
    *((s32 *) (((u8 *) st) + 0x44)) = 0;
    *((s32 *) (((u8 *) st) + 0x40)) = 0;
    *((s32 *) (((u8 *) st) + 0x3C)) = 0;
    *((s32 *) (((u8 *) st) + 0x78)) = 0;
    common:
    if (arg0 == (&D_8005BDA8))
    {
      v = D_80115ED4;
    }
    else
    {
      v = D_80115ED8;
    }

    do
    {
      s32 *q = (s32 *) (((((u32) v) >> 31) >> 1) | ((u32) v));
      q[0x104 / 4] |= 0x10000;
    }
    while (0);
    Snd_Play(0x83, 0xF);
    *((s16 *) (((u8 *) arg0) + 0xC)) = 1;
    *((s16 *) (((u8 *) arg0) + 0xCC)) = 0;
    *((s16 *) (((u8 *) arg0) + 0xD0)) = 0;
    *((s16 *) (((u8 *) arg0) + 0xE0)) = 0;
    new_var = &D_8004F7A4;
    *((s16 *) (((u8 *) arg0) + 0xE4)) = 0;
    *((s32 *) (((u8 *) st) + 0x74)) = 0x9C40;
    if ((*((s8 *) (((u8 *) arg1) + 0xD))) > 0)
    {
      *((s32 *) (((u8 *) st) + 0x74)) = ((*((s8 *) (((u8 *) arg1) + 0xD))) * 0x2710) + 0x9C40;
    }
    *((s32 *) (((u8 *) st) + 0x4C)) = 0;
    *((s32 *) (((u8 *) st) + 0)) = 0;
    *((s32 *) (((u8 *) st) + 0xC)) = *((s32 *) (((u8 *) (*((void **) (((u8 *) (*((void **) (((u8 *) D_80058C98) + 4)))) + 0)))) + 0x2C));
    *((s32 *) (((u8 *) st) + 0x10)) = (*((s32 *) (((u8 *) arg0) + 0))) + ((*((s32 *) (((u8 *) arg0) + 0))) >> 2);
    *((s32 *) (((u8 *) st) + 0x14)) = (*((s32 *) (((u8 *) arg0) + 8))) + ((*((s32 *) (((u8 *) arg0) + 8))) >> 1);
    *((void **) (((u8 *) st) + 0x38)) = arg1;
    *((s32 *) (((u8 *) st) + 0x18)) = *((s16 *) (((u8 *) arg0) + 0x6E));
    *((s32 *) (((u8 *) st) + 0x1C)) = *((s16 *) (((u8 *) arg0) + 0x78));
    *((s32 *) (((u8 *) st) + 0x58)) = 0;
    *((s32 *) (((u8 *) st) + 0x2C)) = 0;
    *((s32 *) (((u8 *) st) + 0x5C)) = 0;
    *((s32 *) (((u8 *) st) + 0x68)) = 0;
    (*((s32 **) (((u8 *) (*((void **) (((u8 *) (*((void * volatile *) (&D_80058C98)))) + 4)))) + 0)))[0x2C / 4] = 0;
    *((s32 *) (((u8 *) st) + 4)) = 0x1A00;
    *((s32 *) (((u8 *) st) + 8)) = 0x190;
    *((s32 *) (((u8 *) st) + 0x20)) = 0x2EE0;
    *((s32 *) (((u8 *) st) + 0x30)) = 0x2000;
    *((s32 *) (((u8 *) st) + 0x34)) = 0x300;
    *((s32 *) (((u8 *) st) + 0x60)) = 0x5DC;
    *((s32 *) (((u8 *) st) + 0x64)) = 0x8700;
    *((s32 *) (((u8 *) st) + 0x24)) = 0x1F400;
    *((s32 *) (((u8 *) st) + 0x28)) = 0x12C00;
    *((s32 *) (((u8 *) st) + 0x6C)) = 0x514;
    *((s32 *) (((u8 *) st) + 0x70)) = 0x6400;
    if (D_80058CC0 == 0)
    {
      D_80115F2C = 0;
      Hud_ShowMessage(*new_var, 0, 1, 0x1E, 0xA0, 1, D_80058DCC);
    }
    if (D_8005BD54 == 2)
    {
      *((s32 *) (((u8 *) st) + 0x54)) = *((s16 *) (((u8 *) D_80058C98) + 0x98));
      Cam_SaveState(D_80058DCC);
      w = (&D_8005B470) + (D_80058DCC * 0x5C);
      *((s16 *) (((u8 *) w) + 0x58)) = 1;
      *((s16 *) (((u8 *) w) + 0)) = 1;
    }
    if ((*((void **) (((u8 *) arg1) + 0))) != 0)
    {
      s32 t = *((s32 *) (((u8 *) (*((void **) (((u8 *) (*((void **) (((u8 *) D_80058C98) + 4)))) + 0)))) + 0x50));
      s32 *s0 = *((s32 **) (((u8 *) (*((void **) (((u8 *) arg1) + 0)))) + 0x50));
      sp40[1] = (s32) s0;
      sp40[0] = t;
      Script_RaiseEvent(*s0, 0xFF, 0x26, sp40, 2);
      Script_DispatchEvent(s0, 0x26, 2, sp40, 0xFF);
    }
  }
}
