/** Gfx_DrawFullscreenTile @ 0x80023420 (SLUS_009.24) [confirmed]
 * SetTile + SetSemiTrans on a TILE from buffer 0x80056B18, colour r,g,b, size 0x8005C368 x 0x8005C36C
 * (resolution), added at the head of the OT 0x80056B1C.
 */
#include "common.h"

typedef struct {
    u32 addr : 24;
    u32 len : 8;
    u8 r0, g0, b0, code;
    s16 x0, y0;
    s16 w, h;
} TILE;
typedef struct {
    u32 addr : 24;
    u32 pad : 8;
} OTTAG;

extern void SetTile(TILE *);
extern void SetSemiTrans(TILE *, s32);
extern TILE *D_80056B18;
extern OTTAG *D_80056B1C;
extern u16 D_8005C368[];
extern u16 D_8005C36C[];

void Gfx_DrawFullscreenTile(u8 r, u8 g, u8 b) {
    TILE *tile;

    tile = D_80056B18;
    D_80056B18 = tile + 1;
    SetTile(tile);
    tile->r0 = r;
    tile->g0 = g;
    tile->b0 = b;
    tile->x0 = 0;
    tile->y0 = 0;
    tile->w = D_8005C368[0];
    tile->h = D_8005C36C[0];
    SetSemiTrans(tile, 1);
    tile->addr = D_80056B1C->addr;
    D_80056B1C->addr = (u32)tile;
}
