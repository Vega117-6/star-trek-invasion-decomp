#include "common.h"
/** Debrief_DrawRevealSprites @ 0x80083F0C (FRONTEND.OVL) [hot]
 * Callback obj+0x48 of the failure debriefing. After an 8-byte header, the obj+0x9C block holds 11 entries of 16
 * bytes. Each adds a POLY_FT4 with a Borg sprite 0x8B–0x8F from VRAM/FE.TOP. Mode 0: vertical growth. Modes 1
 * and 2: growing width from the left or right, with UVs inverted in mode 2.
 */

typedef struct Reveal { s32 delay; s32 count; s16 posX; s16 posY; s16 duration; u8 mode; u8 sprite; } Reveal;
typedef struct RevealState { s32 pad00; s32 timer; Reveal items[11]; } RevealState;
typedef struct SpriteDef { u16 packed; u8 y; u8 flags; s16 width; s16 height; u16 w8; u16 wA; u8 padC[4]; } SpriteDef;
typedef struct Prim { u8 pad00[3]; u8 size; u32 rgb; s16 x0; s16 y0; u16 uv0; u16 clut; s16 x1; s16 y1; u16 uv1; u16 tpage;
    s16 x2; s16 y2; u16 uv2; u16 pad1E; s16 x3; s16 y3; u16 uv3; u16 pad26; } Prim;
typedef struct Screen { u8 pad00[0x9C]; RevealState *reveals; } Screen;
extern void Gfx_AddPrimByDepth(s32 depth, Prim *p);
extern Prim *D_80056B18;
extern SpriteDef *D_80056B68;
void Debrief_DrawRevealSprites(Screen *screen) {
    s32 y; RevealState *base; s32 i; SpriteDef *t; Prim *p;
    s32 f2; s32 x2; s32 w; s32 h; s32 u; s32 v; s32 x; s32 f; s32 tp; s32 ww; s16 pos[2];
    base = screen->reveals;
    base->timer++;
    for (i = 0; i < 11; i++) {
        if (base->timer >= base->items[i].delay) {
            base->items[i].count++;
            t = &D_80056B68[base->items[i].sprite];
            p = D_80056B18;
            D_80056B18 = p + 1;
            f = base->items[i].mode; if (f == 0) {
                w = t->width * 4;
                h = t->height;
                if (base->items[i].count < base->items[i].duration) {
                    h = h * base->items[i].count / base->items[i].duration;
                }
                x = t->packed;
                y = t->y;
                u = (x << 16) >> 14;
                do { do { do { do { do { v = y; } while (0); } while (0); } while (0); } while (0); } while (0);
                { s32 vs; do { do { do { vs = v << 8; } while (0); } while (0); } while (0);
                p->uv0 = u + vs;
                x &= 0x3F;
                x <<= 2;
                u = x + t->width * 4 - 1;
                p->uv1 = u + vs; }
                u = x;
                { s32 q = v - 1; v = q + t->height; }
                p->uv2 = u + (v << 8);
                u = u + t->width * 4 - 1;
                { s32 q = y - 1; v = q + t->height; }
                p->uv3 = u + (v << 8);
                pos[0] = base->items[i].posX;
                pos[1] = base->items[i].posY;
                p->x0 = pos[0];
            } else {
            if (f == 1) {
                ww = t->width * 4;
                h = t->height;
                if (base->items[i].count < base->items[i].duration) {
                    ww = ww * base->items[i].count / base->items[i].duration;
                }
                y = t->y;
                x = t->packed & 0x3F;
                u = x << 2;
                v = y;
                x = u + (v << 8); p->uv0 = x;
                f = u;
                u = f + ww - 1;
                p->uv1 = u + (v << 8);
                u = f;
                { s32 q = v - 1; v = q + t->height; }
                p->uv2 = u + (v << 8);
                u = u + ww - 1;
                { s32 q = y - 1; v = q + t->height; }
                p->uv3 = u + (v << 8);
                pos[0] = base->items[i].posX;
                pos[1] = base->items[i].posY;
                p->x0 = pos[0];
            } else if (f == 2) {
                w = t->width * 4;
                h = t->height;
                if (base->items[i].count < base->items[i].duration) {
                    w = w * base->items[i].count / base->items[i].duration;
                }
                y = t->y;
                y <<= 1;
                y >>= 1;
                tp = t->packed; x2 = tp & 0x3F;
                x2 <<= 1;
                x2 <<= 1;
                u = x2 + w - 1;
                v = y;
                p->uv0 = u + (v << 8);
                u = x2;
                p->uv1 = u | (v << 8);
                u = x2 + w - 1;
                f2 = y - 1;
                v = f2 + t->height;
                p->uv2 = u + (v << 8);
                u = x2;
                f2 = y - 1;
                v = f2 + t->height;
                p->uv3 = u + (v << 8);
                pos[0] = base->items[i].posX;
                pos[1] = base->items[i].posY;
                pos[0] -= w;
                p->x0 = pos[0];
                ww = w;
            } else {
                goto attributes;
            }
            w = ww;
            }
            p->y0 = pos[1];
            p->x1 = pos[0] + w;
            p->y1 = pos[1];
            p->x2 = pos[0];
            p->y2 = pos[1] + h;
            p->x3 = pos[0] + w;
            p->y3 = pos[1] + h;
            p->rgb = 0x808080;
attributes:
            p->clut = (t->wA << 6) | ((t->w8 >> 4) & 0x3F);
            tp = ((*(u16 *)&t->y >> 4) & 0x10);
            tp |= (0x20 | ((t->packed & 0x3FF) >> 6)); tp |= ((*(u16 *)&t->y & 0x200) << 2);
            p->size = 9;
            *((u8 *)p + 7) = 0x2C;
            p->tpage = tp;
            Gfx_AddPrimByDepth(0x3EE4, p);
        }
    }
}
