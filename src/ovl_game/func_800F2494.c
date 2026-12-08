#include "common.h"
/** Hud_DrawWeaponSelectList @ 0x800F2494 (GAME.OVL) [confirmed]
 * Column of weapon icons (same tables as Hud_DrawWeapons) with per-entry colors at 8011E570 that fade out via
 * Hud_StepColorFade, name of the selected weapon (index in 8011E5xx+0xF) centered with strlen and
 * Hud_DrawTextBackdrop; on selection change updates player+0x8A/+0x8E and calls Pad_SetRepeatA/B with cooldown
 * +0x10 and period +6 of entry 8011C308+id*0x34 (does not set the weapon).
 */

#define FIELD(p, type, off) (*(type *)((u8 *)(p) + (off)))

typedef struct Pad {
    s32 buttons;
    u8 pad04[0xC];
    u16 repeatA;
    u16 pad12;
    u16 repeatB;
    u8 pad16[0x12];
    s16 counterA;
    s16 counterB;
} Pad;

typedef struct Player {
    u8 pad00[0x44];
    s16 mask;
    u8 pad46[0x44];
    s16 selA;
    u8 pad8C[2];
    s16 selB;
    u8 pad90[0x3A];
    s16 lock;
    u8 padCC[0xF4];
} Player;

typedef struct SelInfo {
    u8 pad00[0xF];
    s8 cur;
} SelInfo;

typedef struct EntryA {
    u8 pad00[4];
    char *name;
    s32 id;
    u8 padC[4];
    s16 icon;
    u8 pad12[2];
    s16 colorSlot;
    u8 pad16[0xA];
} EntryA;

typedef struct EntryB {
    u8 pad00[4];
    char *name;
    s32 id;
    s32 flags;
    s16 count;
    u8 pad12[6];
    s16 icon;
    u8 pad1A[2];
    s16 colorSlot;
    u8 pad1E[0xE];
} EntryB;

typedef struct SpriteDef {
    u8 pad00[4];
    s16 halfWidth;
    s16 height;
    u8 pad08[8];
} SpriteDef;

typedef struct WeaponDef {
    u8 pad00[6];
    s16 f6;
    u8 pad08[8];
    s16 f10;
    u8 pad12[0x22];
} WeaponDef;

s32 Hud_DrawSprite(void *, s32, s32, s32, s32, s32);
s32 Hud_DrawTextBackdrop(char *, s32, s32, s32, s32, s32);
s32 Hud_GetWeaponListColor(s32 *, s32 *, s32 *, s16, s32, s32);
s32 Hud_StepColorFade(s8 *, s32 *, s32 *, s32 *, s32, s32, s32, s32, s32, s32);
s32 Pad_SetRepeatA(Pad *, s16, s16);
s32 Pad_SetRepeatB(Pad *, s16, s16);
s32 Text_Draw(char *, s32, s32);
s32 sprintf(char *, char *, s16);
s32 strlen(char *);
extern SpriteDef *D_80056B68;
extern Pad *D_80058C9C[];
extern s16 D_80058DCA;
extern s16 D_80058DCC;
extern s16 D_80058E0C;
extern char D_8005BBE8[];
extern Player D_8005BDA8[];
extern char D_8006CE08[];
extern SelInfo D_8011A1B8[];
extern EntryA D_8011A5E0[][15];
extern EntryB D_8011AC28[][15];
extern WeaponDef *D_8011C308;
extern s8 D_8011E56B;
extern u8 D_8011E570[];
extern s32 D_8011E5D8;
extern s32 D_8011E5DC;
extern s32 D_8011E5E0;
extern s32 D_8011E64C;
extern s32 g_FrameCounter;

void Hud_DrawWeaponSelectList(s32 count, s32 isA, s32 x, s32 y)
{
  s32 c0;
  s32 c1;
  s32 c2;
  s8 fade;
  s32 n0;
  s32 n1;
  s32 n2;
  Player *pl;
  SelInfo *sel;
  SpriteDef *spr;
  u8 *col;
  void *e;
  char *name;
  u16 id16;
  s32 colorSlot;
  s32 i;
  s32 r;
  s32 g;
  s32 b;
  s32 cur;
  s8 selected;
  pl = &D_8005BDA8[D_80058DCC];
  col = D_8011E570;
  spr = (void *) 0;
  if (((D_80058C9C[0]->buttons & pl->mask) && (D_80058E0C == 0)) && (pl->lock == 0))
  {
    i = count - 1;
    sel = &D_8011A1B8[D_80058DCC];
    if (i >= 0)
    {
      do
      {
        if (isA != 0)
        {
          EntryA *ea = &D_8011A5E0[D_80058DCC][i];
          e = ea;
          spr = D_80056B68 + ea->icon;
          colorSlot = ea->colorSlot;
          id16 = ea->id;
          y -= spr->height + 2;
        }
        else
        {
          EntryB *eb = &D_8011AC28[D_80058DCC][i];
          e = eb;
          spr = D_80056B68 + eb->icon;
          colorSlot = eb->colorSlot;
          id16 = eb->id;
          y -= spr->height + 2;
          if (((*col) != 0) && (!(eb->flags & 1)))
          {
            sprintf(D_8005BBE8, D_8006CE08, eb->count);
            Text_Draw(D_8005BBE8, (x + (spr->halfWidth * 4)) + 2, y + 2);
          }
        }
        n0 = *col;
        n1 = col[1];
        n2 = col[2];
        Hud_GetWeaponListColor(&c0, &c1, &c2, colorSlot, isA, id16 & 0xFFFF);
        if (n0 != c0)
        {
          s32 time = D_8011E64C;
          s32 frame = g_FrameCounter;
          s32 delay = count - 1;
          delay -= i;
          delay &= 0xFFFF;
          delay *= 2;
          if ((time + delay) < frame)
          {
            fade = 0;
            Hud_StepColorFade(&fade, &n0, &n1, &n2, 0, 0, 0, c0, c1, c2);
            *col = n0;
            col[1] = n1;
            col[2] = n2;
          }
        }
        if ((sel->cur == i) && (n0 == c0))
        {
          if (D_8011E5E0 == (-1))
          {
            D_8011E5E0 = n0;
            D_8011E5DC = c1;
            D_8011E5D8 = c2;
          }
          Hud_StepColorFade(&D_8011E56B, &D_8011E5E0, &D_8011E5DC, &D_8011E5D8, n0, c1, c2, 0xFF, 0xFF, 0xFF);
          Hud_DrawSprite(spr, x, y, 1, ((D_8011E5D8 << 16) | (D_8011E5DC << 8)) | D_8011E5E0, 0);
        }
        else
        {
          Hud_DrawSprite(spr, x, y, 1, ((n2 << 16) | (n1 << 8)) | n0, 0);
        }
        col += 3;
        i--;
      }
      while (i >= 0);
    }
    if (isA != 0)
    {
      cur = sel->cur;
      if (cur == (-1))
      {
        e = &D_8011A5E0[D_80058DCC][pl->selA];
      }
      else
      {
        e = &D_8011A5E0[D_80058DCC][cur];
      }
    }
    else
    {
      cur = sel->cur;
      if (cur == (-1))
      {
        e = &D_8011AC28[D_80058DCC][pl->selB];
      }
      else
        if (D_8011E5E0)
      {
        e = &D_8011AC28[D_80058DCC][cur];
      }
      else
      {
        e = &D_8011AC28[D_80058DCC][cur];
      }
    }
    {
      name = ((EntryA *) e)->name;
      if (spr != ((void *) 0))
      {
        x -= ((strlen(name) * 5) - (spr->halfWidth * 4)) >> 1;
      }
      y -= 8;
      if (D_80058DCA == 2)
      {
        if (x < 0x10)
        {
          x = 0x10;
        }
      }
      Hud_DrawTextBackdrop(name, x, y, 0, 0x909090, 1);
      Text_Draw(name, x, y);
    }
    selected = sel->cur;
    if (selected != (-1))
    {
      if (isA != 0)
      {
        if (pl->selA != selected)
        {
          *((u16 *) (((u8 *) pl) + 0x8A)) = selected;
          e = &D_8011A5E0[D_80058DCC][pl->selA];
          Pad_SetRepeatA(D_80058C9C[0], D_8011C308[((EntryA *) e)->id].f10, D_8011C308[((EntryA *) e)->id].f6);
          *((u16 *) (((u8 *) D_80058C9C[0]) + 0x10)) = D_8011C308[((EntryA *) e)->id].f10;
          *((s16 *) (((u8 *) D_80058C9C[0]) + 0x28)) = 0;
        }
      }
      else
        if (pl->selB != selected)
      {
        *((u16 *) (((u8 *) pl) + 0x8E)) = selected;
        e = &D_8011AC28[D_80058DCC][pl->selB];
        Pad_SetRepeatB(D_80058C9C[0], D_8011C308[((EntryB *) e)->id].f10, D_8011C308[((EntryB *) e)->id].f6);
        *((u16 *) (((u8 *) D_80058C9C[0]) + 0x14)) = D_8011C308[((EntryB *) e)->id].f10;
        *((s16 *) (((u8 *) D_80058C9C[0]) + 0x2A)) = 0;
      }
    }
  }
}
