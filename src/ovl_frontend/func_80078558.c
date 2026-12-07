/** Widget_BuildRect @ 0x80078558 (FRONTEND.OVL) [confirmed]
 * Builds a colored POLY_F4 (SetPolyF4, SetSemiTrans) from an entry (color, w, h) of table 0x8009512C
 */
#include "common.h"

extern void SetPolyF4(void *poly);
extern void SetSemiTrans(void *poly, s32 on);

typedef struct {
    u32 word0;
    u32 word1;
    u32 word2;
    u32 word3;
} Quad;

void Widget_BuildRect(u8 *widget, u8 *src) {
    u8 *state;
    u8 *poly;
    Quad *from;
    Quad *to;
    Quad *end;
    u16 x;
    u16 y;
    u16 w;
    u16 h;
    s16 right;
    s16 bottom;

    state = *(u8 **)(widget + 0xC);
    poly = *(u8 **)(state + 8);
    *(u32 *)(poly + 4) = *(u32 *)src;
    SetPolyF4(poly);
    if (*(u16 *)widget & 4) {
        SetSemiTrans(poly, 1);
    }
    x = *(u16 *)(widget + 4);
    y = *(u16 *)(widget + 6);
    w = *(u16 *)(src + 4);
    h = *(u16 *)(src + 6);
    right = x + w;
    bottom = y + h;
    *(u16 *)(poly + 0x10) = x;
    *(u16 *)(poly + 8) = x;
    *(u16 *)(poly + 0xE) = y;
    *(u16 *)(poly + 0xA) = y;
    *(s16 *)(poly + 0x14) = right;
    *(s16 *)(poly + 0xC) = right;
    *(s16 *)(poly + 0x16) = bottom;
    *(s16 *)(poly + 0x12) = bottom;
    from = (Quad *)poly;
    end = from + 4;
    to = *(Quad **)(*(u8 **)(widget + 0xC) + 0xC);
    do {
        *to = *from;
        from++;
        to++;
    } while (from != end);
    *(u16 *)(state + 0x1C) = w;
    *(u16 *)(state + 0x1E) = h;
}
