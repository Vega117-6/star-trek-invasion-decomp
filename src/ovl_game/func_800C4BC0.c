/** Asteroid_InitField @ 0x800C4BC0 (GAME.OVL) [confirmed]
 * With resource 0x129 loads model Trk 0x5A into da86, otherwise 4 models Trk 0x77+rand(0..16) into 8011daa8;
 * allocates the pool, once Res_Load+Tim_Upload of the texture (da8c..daa2, color param_8 in da94), then
 * Asteroid_SetFieldCounts and Asteroid_InitBackdropSprites; callers opcode 32 and
 * Asteroid_InitFieldRandomModels.
 */
#include "common.h"

s16 Trk_LoadByIndex(s32 index, s32 flag);
s32 Math_RandRange(s32 lo, s32 hi);
void Asteroid_AllocPool(void);
s32 Res_Load(s32 id, s32 a, s32 b);
void Tim_Upload(s32 data, u16 **rect, s32 a, s32 b, s32 c, s32 d);
void Mem_Free(s32 p);
void Asteroid_SetFieldCounts(s32 a, s32 b, s32 c, s32 d, s32 e);
void Asteroid_InitBackdropSprites(s32 a, s32 b, s32 c);

typedef struct {
    s32 tpage;   /* DA8C */
    s32 clut;    /* DA90 */
    s32 a7;      /* DA94 */
    s16 loaded;  /* DA98 */
    s16 pad;
    u16 w4;      /* DA9C */
    s16 b5;      /* DA9E */
    u16 w6;      /* DAA0 */
    u16 w7;      /* DAA2 */
} AstField;

typedef struct { u16 *hdr; u16 cx; s16 cy; } TimInfo;
extern TimInfo D_80056B28;
extern s32 D_8011DA30;
extern s16 D_8011DA86[];
extern AstField D_8011DA8C;
extern s16 D_8011DA98;
extern s16 D_8011DAA8[];

void Asteroid_InitField(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 id, s32 a6, s32 a7) {
    s32 i;
    s32 res;
    u16 *hdr;

    if (id == 0x129) {
        if (D_8011DA86[0] == 0) {
            D_8011DA86[0] = Trk_LoadByIndex(0x5A, 1);
        }
    } else {
        for (i = 0; i < 4; i++) {
            D_8011DAA8[i] = Trk_LoadByIndex((Math_RandRange(0, 0x10) + 0x77) & 0xFFFF, 1);
        }
    }
    if (D_8011DA30 == 0) {
        Asteroid_AllocPool();
    }
    if (D_8011DA98 == 0) {
        res = Res_Load(id, 0, 0);
        Tim_Upload(res, (u16 **)&D_80056B28, 1, 1, 1, 0);
        Mem_Free(res);
        hdr = D_80056B28.hdr;
        D_8011DA8C.tpage = (s16)(hdr[3] | 0x20);
        D_8011DA8C.clut = (D_80056B28.cy << 6) | ((D_80056B28.cx >> 4) & 0x3F);
        D_8011DA8C.w4 = hdr[4];
        D_8011DA8C.b5 = *(u8 *)&hdr[5];
        D_8011DA8C.w6 = hdr[6];
        D_8011DA8C.w7 = hdr[7];
        D_8011DA8C.a7 = a7;
        D_8011DA8C.loaded = 1;
    }
    Asteroid_SetFieldCounts(a0, a1, a3, a4, id);
    if (a2 != 0) {
        Asteroid_InitBackdropSprites(a2, a6, id);
    }
}
