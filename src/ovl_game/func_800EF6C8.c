/** Hud_Draw @ 0x800EF6C8 (GAME.OVL) [confirmed]
 * In-game HUD: nothing if 80058DCE, toggle 80058E18[player] (inverted in OVL_GAME 80077BA8), 80059072, +0x9A
 * camera or 8011C36C; draws CLOAKED (blinking with DAT_800569BC&0x10), ship sprite, Hud_DrawWeapons,
 * Hud_DrawShipDamage, color bars and Radar_Draw; caller Game_Main.
 */
#include "common.h"

typedef struct HudImage {
    u16 x;
    u16 y;
    s16 w;
    s16 h;
    s16 clutX;
    s16 clutY;
    u8 pad[4];
} HudImage;

/* HUD panel (D_80119360 / D_801193F4), 0x94 bytes */
typedef struct HudPanel {
    s16 o00, o02, o04, o06, o08, o0A, o0C, o0E;
    s16 o10, o12, o14, o16, o18, o1A, o1C, o1E;
    s16 o20, o22, o24, o26, o28, o2A, o2C, o2E;
    s16 o30, o32, o34, o36, o38, o3A, o3C, o3E;
    s16 o40;
    u8 b42, b43, b44, b45, b46, b47, b48, b49, b4A;
    u8 b4B, b4C, b4D, b4E, b4F, b50, b51, b52, b53;
    s16 o54, o56, o58, o5A, o5C, o5E;
    s16 o60, o62, o64, o66, o68, o6A, o6C, o6E;
    s16 o70, o72;
    u8 b74, b75, b76, b77, b78, b79;
    s16 o7A, o7C, o7E, o80, o82, o84, o86;
    s8 c88, c89, c8A, c8B, c8C, c8D, c8E, c8F, c90, c91, c92, c93;
} HudPanel;

typedef struct HudLayout {
    s16 o00;
    u8 pad2[6];
    u16 o08;
    u16 o0A;
    s16 o0C;
    s16 o0E;
    u8 pad10[7];
    s8 type;
} HudLayout;

typedef struct HudExt {
    u8 pad0[7];
    u8 o07;
    s16 o08;
    s16 o0A;
    u8 padC[4];
    s32 color;
} HudExt;

typedef struct ShipInfo {
    u8 pad[0xC8];
    s16 type;
} ShipInfo;

typedef struct Ship {
    ShipInfo *info;
    u8 pad[0xF8];
    s32 flags;
} Ship;

typedef struct Camera {
    u8 pad0[4];
    Ship *ship;
    u8 pad8[0x90];
    s16 o98;
    s16 o9A;
} Camera;

typedef struct ShipType {
    u8 pad[0x2D];
    u8 o2D;
    u8 pad2E[0x16];
} ShipType;

typedef struct PlayerStats {
    u8 pad0[0xE];
    s16 o0E;
    u8 pad10[0x110];
    s32 o120;
    s32 o124;
    s32 o128;
    s32 o12C;
    u8 pad130[0x90];
} PlayerStats;

extern void Hud_DrawSprite(HudImage *, s32, s32, s32, s32, s32);
extern void Hud_DrawRect(s32, s32, s32, s32, s32, s32);
extern void Hud_DrawShipDamage(ShipType *, s32, s32, HudPanel *, HudExt *);
extern void Hud_DrawWeapons(s32, s32, s32, s32);
extern void Hud_DrawQuadF4(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void Hud_DrawTriangleF3(s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 Hud_StepColorFade(u8 *, s32 *, s32 *, s32 *, s32, s32, s32, s32, s32, s32);
extern s32 Hud_StepValueFade(u8 *, s32 *, s32, s32);
extern void Hud_AdjustIconOffset(ShipType *, s32 *, s32 *);
extern void Text_SetFont(s32);
extern void Text_SetColor(s32);
extern void Text_Draw(char *, s32, s32);
extern void Gfx_AddBlendAdd(s32);
extern void Gfx_AddBlendSubtract(s32);
extern void Gfx_DrawRectF4(s32, s32, s32, s32, s32, s32, u32 *);
extern void Radar_Draw(void);

extern char *D_8004F91C;
extern s32 g_FrameCounter;
extern u32 *D_80056B1C;
extern Camera *g_CurrentCamera;
extern s16 D_80058DCA;
extern s16 D_80058DCC[];
extern s16 D_80058DCE[];
extern s16 D_80059072;
extern s16 D_8005BD64;
extern PlayerStats D_8005BDA8[];
extern s16 D_8005C368;
extern s16 D_8005C36C;
extern u16 D_8005C36E;
extern s16 D_8005C372;
extern char D_8006CDFC[];
extern u8 D_80115EE0;
extern u8 D_80115EE1;
extern s32 D_8011925C;
extern HudPanel D_80119360;
extern HudPanel D_801193F4;
extern ShipType *g_ShipTypes;
extern s16 D_8011C36C;
extern s16 D_8011E156;
extern s16 D_8011E15A;
extern u8 D_8011E56A;
extern u8 D_8011E5A4;
extern s32 D_8011E5B0;
extern u8 D_8011E5B4;
extern u8 D_8011E5C8;
extern HudLayout *D_8011E5E4;
extern u8 D_8011E5E8;
extern s32 D_8011E5F4;
extern s32 D_8011E5FC;
extern s32 D_8011E600;
extern s32 D_8011E608;
extern s32 D_8011E60C;
extern s32 D_8011E610;
extern s32 D_8011E614;
extern s32 D_8011E618;
extern HudImage *D_8011E61C;
extern s32 D_8011E620;
extern s32 D_8011E624;
extern s32 D_8011E628;
extern u8 D_8011E62C[];
extern s32 D_8011E630;
extern s32 D_8011E634;
extern HudExt *D_8011E638;
extern HudExt *D_8011E63C;
extern s32 D_8011E640;
extern u8 D_8011E645;


/* ship icon position: x and y adjacent, one struct */
typedef struct HudPos {
    s32 x;
    s32 y;
} HudPos;
extern HudPos D_8011D5A0[];
extern s32 D_8011D5A4;
/* colours of panel D_80119360 (fields 0x42..0x47) read as separate symbols */
extern u8 D_801193A2;
extern u8 D_801193A3;
extern u8 D_801193A4;
extern u8 D_801193A5;
extern u8 D_801193A6;
extern u8 D_801193A7;
#define SPR(v) ((HudImage *)(v))
#define EXT(v) ((HudExt *)(v))
/* direct access through the neighbour: an array would keep the address in a register */
#define POS ((HudPos *)((u8 *)&D_8011D5A4 - 4))
#define POSX POS->x
#define POSY POS->y

void Hud_Draw(void)
{
  s32 sp28;
  s32 sp2C;
  u8 sp30;
  PlayerStats *stats;
  ShipType *ship;
  s32 top;
  s32 left;
  s32 y2;
  s32 x1;
  s32 ya;
  s32 y1;
  s32 r0;
  s32 g0;
  s32 b0;
  s32 textColor;
  s32 off;
  HudPanel *tbl;
  HudImage *img;
  HudExt *ext;
  s32 type;
  s32 len;
  s32 old;
  s32 r;
  s32 g;
  s32 b;
  s32 p;
  s32 q;
  s16 base;
  s32 done;
  s32 val;
  s16 tx;
  s16 ty;
  HudImage *spr;
  s32 ax;
  int new_var2;
  s32 ay;
  s32 ab;
  s32 t;
  s32 pz;
  if (((((D_80058DCE[0] != 0) || (D_80058DCE[D_80058DCC[0] + 0x25] != 0)) || (D_80059072 != 0)) || (g_CurrentCamera->o9A != 0)) || (D_8011C36C != 0))
  {
    return;
  }
  textColor = 0x33;
  if ((g_FrameCounter & 3) < 2)
  {
    textColor = 0xCC;
  }
  D_8011E608 = -1;
  ship = g_ShipTypes + g_CurrentCamera->ship->info->type;
  stats = &D_8005BDA8[D_80058DCC[0]];
  if (D_8011E5E4->type != 4)
  {
    tbl = &D_80119360;
    top = 0xB4;
  }
  else
  {
    tbl = &D_801193F4;
    top = 0xB9;
  }
  if (D_8005C372 == 1)
  {
    top += 0x10;
  }
  if ((((g_CurrentCamera->o98 == 0) && (stats->o0E == 0)) && (g_CurrentCamera->ship->flags & 0x10)) && (g_FrameCounter & 0x10))
  {
    q = 0x19E;
    tx = top + 5;
    if (D_80058DCA == 2)
    {
      q = 0xB0;
      if (D_8005BD64 == 0)
      {
        q = 0x1B0;
        {
          s32 initial = top - 5;
          tx = initial - (D_8005C36E * 2);
        }
      }
      else
      {
        tx = top - 9;
      }
    }
    Text_SetFont(0x72);
    Text_SetColor(0x905050);
    Text_Draw(D_8004F91C, q, tx);
  }
  if ((D_80058DCA != 2) && ((type = D_8011E5E4->type) == 3))
  {
    img = D_8011E61C;
    *((volatile s32 *) (&((HudPos *) (((u8 *) (&D_8011D5A4)) - 4))->y)) = (top = 0x10);
    ((HudPos *) (((u8 *) (&D_8011D5A4)) - 4))->x = 0x14;
    Hud_DrawSprite(img, 0x10, *((volatile s32 *) (&((HudPos *) (((u8 *) (&D_8011D5A4)) - 4))->y)), 1, 0x923850, 0);
    {
      s32 m;
      HudImage *n4;
      m = (s32) D_8011E61C;
      ab = (D_8005C368 - (((HudImage *) m)[2].w * 4)) - (((HudImage *) m)[3].w * 4);
      x1 = ab - 0xF;
      Hud_DrawSprite(&((HudImage *) m)[2], x1, 0x10, 1, 0x808080, 0);
      do { } while (0);
      b = (s32) &((HudImage *) m)[3];
      ax = x1 + (((HudImage *) m)[2].w * 4);
      Hud_DrawSprite((HudImage *) b, ax + 1, 0x10, 1, 0x808080, 0);
      n4 = &((HudImage *) m)[4];
      m = ((HudImage *) m)[3].h;
      Hud_DrawSprite(n4, ((ax + b) - b) + 5, m + 0x10, 1, 0x808080, 0);
      Hud_DrawShipDamage(ship, ax - 0x27, m + 0xD, tbl, 0);
    }
    val = D_8011E156 << 8;
    val -= D_8011E156;
    val /= D_8011E15A;
    len = (D_8011E156 * 0x57) / D_8011E15A;
    r = 0xFF;
    left = ab - 0x10;
    Hud_DrawRect(((g = r - val) << 8) | 0xFF, ab - 5, 0x12, len, type, 1);
    p = len < 0x57;
    if (!p)
    {
      D_8011E5E8 = 1;
    }
    if (D_8011E5E8 != 0)
    {
      if (Hud_StepColorFade(&D_8011E5A4, &D_8011E618, &D_8011E614, &D_8011E610, 0xE6, 0, 0, r, r, r) != 0)
      {
        if (D_8011E5A4 == 0)
        {
          if (p)
          {
            D_8011E5E8 = 0;
          }
        }
      }
      Hud_DrawRect(((D_8011E610 << 16) | (D_8011E614 << 8)) | D_8011E618, x1 + 0x6B, top + 2, 0xA, 3, 1);
    }
    if (D_8011E62C[D_80058DCC[0]] != 0)
    {
      img = &D_8011E61C[D_8011E5E4->o08];
      Text_SetFont(0x72);
      Text_SetColor(textColor);
      Text_Draw(D_8006CDFC, left + 3, top + 9);
      Gfx_AddBlendAdd(0);
      ((s32 (*)(s32, s32, s32, s32, s32, s32, u32 *)) Gfx_DrawRectF4)(left - 2, top + 8, (img->w << 2) | 2, img->h - 1, 0x505050, 1, D_80056B1C);
      ((s32 (*)(s32)) Gfx_AddBlendSubtract)(0);
    }
  }
  else
    if (D_80058DCA == 2)
  {
    base = 0x14;
    if (g_CurrentCamera->ship->flags & 0x20000)
    {
      q = (s32) D_8011E638;
    }
    else
    {
      q = (s32) D_8011E63C;
    }
    img = &D_8011E61C[((HudExt *) q)->o07];
    if (D_8005BD64 != 1)
    {
      g = D_8005C368;
      b = D_8005C36C >> 1;
    }
    else
    {
      b = D_8005C36C;
      g = D_8005C368 >> 1;
    }
    D_8011D5A0[0].x = (g - (img->w * 4)) - 0x10;
    t = b - base;
    t -= img->h;
    ((HudPos *) (((u8 *) (&D_8011D5A4)) - 4))->y = t - 4;
    Hud_DrawSprite(img, D_8011D5A0[0].x, t, 1, ((HudExt *) q)->color, 0);
    if ((g_CurrentCamera->o98 == 0) && (stats->o0E != 0))
    {
      if (D_8011E56A != 0)
      {
        new_var2 = 0xB;
        sp28 = D_8011D5A0[0].x + (((HudExt *) q)->o0A - new_var2);
        sp2C = ((HudPos *) (((u8 *) (&D_8011D5A4)) - 4))->y;
        Gfx_AddBlendAdd(2);
        D_8011925C = 1;
        Hud_DrawSprite(&D_8011E61C[D_8011E5E4->o0A], sp28, sp2C, 1, 0x606060, 2);
        D_8011925C = 0;
      }
    }
    pz = base;
    Hud_DrawWeapons(0x10, (b - pz) - 8, 0x34, (b - pz) - 8);
    Hud_DrawShipDamage(ship, (g - (img->w * 4)) - 0xA, pz - 4, tbl, (HudExt *) q);
    img = &D_8011E61C[((HudExt *) q)->o08];
    if (ship->o2D != 1)
    {
      do { do {
      r = D_801193A5;
      g = D_801193A6;
      b = D_801193A7;
      } while (0); } while (0);
      off = 0xA;
      r0 = D_801193A2;
      g0 = D_801193A3;
      b0 = D_801193A4;
      tbl = &D_80119360;
    }
    else
    {
      tbl = &D_801193F4;
      off = 7;
      r = 0xAA;
      b = (g = 0);
      r0 = 0xFF;
      g0 = 0xFF;
      b0 = 0;
    }
    ya = img->h;
    {
    s32 w;
    w = ((tbl->o2E + 8) >> 1) - 1;
    r = tbl->b48 - ((stats->o124 * (tbl->b48 - r)) / 65280);
    g = tbl->b49 - ((stats->o124 * (tbl->b49 - g)) / 65280);
    b = tbl->b4A - ((stats->o124 * (tbl->b4A - b)) / 65280);
    Hud_DrawSprite(img, 0x10, base - 4, 1, 0x808080, 0);
    left = off + 0x10;
    y2 = base - 2;
    pz = 0;
    len = (w * stats->o124) / 65280;
    Hud_DrawRect(((b << 16) | (g << 8)) | r, left + (w - len), y2, len, 3, 1);
    { s32 lx = off + 0x12; left = lx + w; }
    r = tbl->b48 - ((stats->o128 * (tbl->b48 - r0)) / 65280);
    g = tbl->b49 - ((stats->o128 * (tbl->b49 - g0)) / 65280);
    b = tbl->b4A - ((stats->o128 * (tbl->b4A - b0)) / 65280);
    Hud_DrawRect(((b << 16) | (g << 8)) | r, left, y2, (w * stats->o128) / 65280, 3, 1);
    }
    if (D_8011E62C[D_80058DCC[0]] != 0)
    {
      s16 textX;
      s32 pp;
      s32 qq;
      img = &D_8011E61C[D_8011E5E4->o08];
      if (D_8005BD64 == 0)
      {
        textX = 0x4B;
        ty = -0xD;
      }
      else
      {
        textX = -0x3D;
        ty = -2;
      }
      Text_SetFont(0x72);
      Text_SetColor(textColor);
      pp = left + textX;
      qq = (y2 + ya) + ty;
      Text_Draw(D_8006CDFC, pp + 3, qq + 3);
      Gfx_AddBlendAdd(0);
      Gfx_DrawRectF4(pp - 1, qq + 2, (img->w << 2) | 2, img->h - 1, 0x505050, 1, D_80056B1C);
      Gfx_AddBlendSubtract(0);
    }
  }
  else
  {
    if (D_8011E62C[D_80058DCC[0]] != 0)
    {
      s32 px;
      s32 qq;
      img = &D_8011E61C[D_8011E5E4->o08];
      px = D_8005C368 >> 1;
      qq = D_8011E5E4->o0E + top;
      px -= img->w * 2;
      px += D_8011E5E4->o0C;
      Text_SetFont(0x72);
      Text_SetColor(textColor);
      Text_Draw(D_8006CDFC, px + 3, qq + 3);
      Gfx_AddBlendAdd(0);
      Gfx_DrawRectF4(px - 2, qq + 2, (img->w << 2) | 2, img->h - 1, 0x505050, 1, D_80056B1C);
      Gfx_AddBlendSubtract(0);
    }
    img = &D_8011E61C[tbl->o00];
    ((HudPos *) (((u8 *) (&D_8011D5A4)) - 4))->x = ((D_8005C368 >> 1) - (img->w * 2)) + tbl->o0E;
    ((HudPos *) (((u8 *) (&D_8011D5A4)) - 4))->y = top + tbl->o10;
    Hud_DrawSprite(img, ((HudPos *) (((u8 *) (&D_8011D5A4)) - 4))->x - 4, ((HudPos *) (((u8 *) (&D_8011D5A4)) - 4))->y + 5, 1, D_8011E5F4, 0);
    if (((g_CurrentCamera->o98 == 0) && (stats->o0E != 0)) || (D_8011E56A == 0))
    {
      r = 0x404040;
      if (D_8011E56A != 0)
      {
        r = 0x808080;
      }
      sp28 = ((HudPos *) (((u8 *) (&D_8011D5A4)) - 4))->x - 4;
      sp2C = ((HudPos *) (((u8 *) (&D_8011D5A4)) - 4))->y + 5;
      Hud_AdjustIconOffset(ship, &sp28, &sp2C);
      Gfx_AddBlendAdd(2);
      D_8011925C = 1;
      Hud_DrawSprite(&D_8011E61C[D_8011E5E4->o0A], sp28, sp2C, 1, r, 2);
      D_8011925C = 0;
    }
    left = ((HudPos *) (((u8 *) (&D_8011D5A4)) - 4))->x + tbl->o12;
    y2 = ((HudPos *) (((u8 *) (&D_8011D5A4)) - 4))->y + tbl->o14;
    img = &D_8011E61C[tbl->o02];
    Hud_DrawSprite(img, left, y2, 1, 0x808080, 0);
    x1 = (left + (img->w * 4)) + tbl->o16;
    ya = y2 + tbl->o18;
    img = &D_8011E61C[tbl->o04];
    if (D_80115EE0 == 0)
    {
      Hud_DrawSprite(img, x1, ya, 1, 0x808080, 0);
    }
    else
    {
      Hud_DrawSprite(img, x1, ya, 1, ((D_8011E620 << 16) | (D_8011E624 << 8)) | D_8011E628, 0);
    }
    img = &D_8011E61C[tbl->o0A];
    if (D_80115EE1 == 0)
    {
      Hud_DrawSprite(img, x1, ya, 1, 0x808080, 0);
    }
    else
    {
      Hud_DrawSprite(img, x1, ya, 1, ((D_8011E620 << 16) | (D_8011E624 << 8)) | D_8011E628, 0);
    }
    len = (tbl->o2E * stats->o128) / 65280;
    if (len >= (tbl->o2E >> 2))
    {
      r = tbl->b42;
      g = tbl->b43;
      b = tbl->b44;
    }
    else
    {
      r = tbl->b48 - ((stats->o128 * (tbl->b48 - tbl->b42)) / 16320);
      g = tbl->b49 - ((stats->o128 * (tbl->b49 - tbl->b43)) / 16320);
      b = tbl->b4A - ((stats->o128 * (tbl->b4A - tbl->b44)) / 16320);
    }
    Hud_DrawRect(((b << 16) | (g << 8)) | r, x1 + tbl->o26, ya + tbl->o28, len, 2, 1);
    if (stats->o12C < stats->o128)
    {
      Hud_StepColorFade(&D_8011E5C8, &D_8011E640, &D_8011E634, &D_8011E630, r, g, b, 0xFF, 0, 0);
      old = len;
      len = (tbl->o2E * (stats->o128 - stats->o12C)) / 65280;
      t = ya + tbl->o28;
      Hud_DrawRect(((D_8011E630 << 16) | (D_8011E634 << 8)) | D_8011E640, (x1 + tbl->o26) + (old - len), t, len, 2, 1);
    }
    else
    {
      do { do {
      D_8011E640 = r;
      D_8011E634 = g;
      D_8011E630 = b;
      } while (0); } while (0);
      D_8011E5C8 = 0;
    }
    len = (tbl->o2E * stats->o124) / 65280;
    if (len >= (tbl->o2E >> 2))
    {
      r = tbl->b45;
      g = tbl->b46;
      b = tbl->b47;
    }
    else
    {
      r = tbl->b48 - ((stats->o124 * (tbl->b48 - tbl->b45)) / 16320);
      g = tbl->b49 - ((stats->o124 * (tbl->b49 - tbl->b46)) / 16320);
      b = tbl->b4A - ((stats->o124 * (tbl->b4A - tbl->b47)) / 16320);
    }
    Hud_DrawRect(((b << 16) | (g << 8)) | r, x1 + tbl->o2A, ya + tbl->o2C, len, 2, 1);
    {
      s32 o1a;
      s32 o1c;
      s32 py;
      o1a = tbl->o1A;
      o1c = tbl->o1C;
      py = ((HudPos *) (((u8 *) (&D_8011D5A4)) - 4))->y;
      img = &D_8011E61C[tbl->o06];
      p = x1 + o1a;
      q = py + o1c;
    }
    if (D_80115EE0 == 0)
    {
      Hud_DrawSprite(img, p, q, 1, 0x808080, 0);
    }
    else
    {
      Hud_DrawSprite(img, p, q, 1, ((D_8011E620 << 16) | (D_8011E624 << 8)) | D_8011E628, 0);
    }
    img = &D_8011E61C[tbl->o0C];
    if (D_80115EE1 == 0)
    {
      Hud_DrawSprite(img, p, q, 1, 0x808080, 0);
    }
    else
    {
      Hud_DrawSprite(img, p, q, 1, ((D_8011E620 << 16) | (D_8011E624 << 8)) | D_8011E628, 0);
    }
    img = &D_8011E61C[tbl->o08];
    y1 = q + tbl->o20;
    q = (p - (img->w * 4)) + tbl->o1E;
    Hud_DrawSprite(img, q, y1, 1, 0x808080, 0);
    if (D_80115EE0 != 0)
    {
      sp30 = D_8011E5B4;
      len = Hud_StepColorFade(&D_8011E5B4, &D_8011E60C, &D_8011E600, &D_8011E5FC, 0x3F, 0x49, 0xA2, 0xFF, 0xFF, 0xFF);
      Hud_StepColorFade(&sp30, &D_8011E628, &D_8011E624, &D_8011E620, 0x80, 0x80, 0x80, 0xFF, 0xFF, 0xFF);
      if ((len != 0) && (D_8011E60C == 0x3F))
      {
        D_80115EE0 = 0;
      }
      if (D_80115EE0 != 0)
      {
        Hud_DrawTriangleF3(((D_8011E5FC << 16) | (D_8011E600 << 8)) | D_8011E60C, q + tbl->c88, y1 + tbl->c89, tbl->c8A, tbl->c8B, tbl->c8C, tbl->c8D, 0, -1);
      }
    }
    if (D_80115EE1 != 0)
    {
      if (D_80115EE0 == 0)
      {
        sp30 = D_8011E5B4;
        len = Hud_StepColorFade(&D_8011E5B4, &D_8011E60C, &D_8011E600, &D_8011E5FC, 0x3F, 0x49, 0xA2, 0xFF, 0xFF, 0xFF);
        Hud_StepColorFade(&sp30, &D_8011E628, &D_8011E624, &D_8011E620, 0x80, 0x80, 0x80, 0xFF, 0xFF, 0xFF);
      }
      if ((len != 0) && (D_8011E60C == 0x3F))
      {
        D_80115EE1 = 0;
      }
      if (D_80115EE1 != 0)
      {
        Hud_DrawTriangleF3(((D_8011E5FC << 16) | (D_8011E600 << 8)) | D_8011E60C, q + tbl->c8E, y1 + tbl->c8F, tbl->c90, tbl->c91, tbl->c92, tbl->c93, 0, -1);
      }
    }
    val = stats->o120;
    len = (val * tbl->o30) / 65280;
    if (val < 0x3FC1)
    {
      Hud_StepValueFade(&D_8011E645, &D_8011E5B0, 100, 0x8C);
      do { do {
      r = D_8011E5B0;
      g = 0;
      b = 0;
      } while (0); } while (0);
    }
    else
    {
      r = 100 - ((val * (100 - tbl->b51)) / 65280);
      g = (val * tbl->b52) / 65280;
      b = (val * tbl->b53) / 65280;
    }
    Hud_DrawQuadF4(((b << 16) | (g << 8)) | r, q + tbl->o32, y1 + tbl->o34, tbl->o36 - len, tbl->o38, tbl->o3A, tbl->o3C, -(len + tbl->o3E), tbl->o40, 1);
    img = &D_8011E61C[D_8011E5E4->o00];
    Hud_DrawShipDamage(ship, (q - (img->w * 4)) + tbl->o22, y1 + tbl->o24, tbl, 0);
    {
      s32 ya;
      s32 yb;
      s32 yc;
      s32 xa;
      s32 xb;
      s32 gz;
      img = &D_8011E61C[tbl->o82];
      ya = y2 + tbl->o58;
      r = (left - (img->w * 4)) + tbl->o56;
      Hud_DrawSprite(img, r, ya, 1, 0x808080, 0);
      xa = (r - tbl->o5A) + tbl->o60;
      yb = (ya + (img->h - tbl->o5C)) + tbl->o62;
      Hud_DrawRect(((tbl->b76 << 16) | (tbl->b75 << 8)) | tbl->b74, xa, yb, tbl->o5A + tbl->o5E, tbl->o5C, 1);
      {
        s32 o5c;
        img = &D_8011E61C[tbl->o84];
        q = (xa - (img->w * 4)) + tbl->o64;
        o5c = tbl->o5C;
        gz = (yb - (img->h + o5c)) + tbl->o66;
        Hud_DrawSprite(img, q, gz, 1, 0x808080, 0);
      }
      {
        s32 w = img->w;
        s32 o68 = tbl->o68;
        s32 o6a = tbl->o6A;
        img = &D_8011E61C[tbl->o86];
        xb = ((q + (w * 4)) + w) + o68;
        yc = gz + o6a;
        Hud_DrawSprite(img, xb, yc, 1, 0x808080, 0);
      }
      {
        s32 xd = (xb + (img->w * 4)) + tbl->o70;
        s32 yd = (yc + (img->h - tbl->o6E)) + tbl->o72;
        Hud_DrawRect(((tbl->b79 << 16) | (tbl->b78 << 8)) | tbl->b77, xd, yd, tbl->o6C, tbl->o6E, 1);
        if (D_8011E5E4->type != 4)
        {
          Hud_DrawSprite(&D_8011E61C[16], r - 0x1E, (yd - D_8011E61C[16].h) + 2, 1, 0x808080, 0);
        }
      }
      Hud_DrawWeapons(q + tbl->o7A, gz + tbl->o7C, xb + tbl->o7E, gz + tbl->o80);
    }
  }
  Radar_Draw();
}
