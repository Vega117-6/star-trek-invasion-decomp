/** Obj_UpdateAttachments @ 0x8008B7AC (GAME.OVL) [confirmed]
 * Every frame from Game_Main: for each active entry, if child or parent has obj+0xC==0 frees the entry;
 * otherwise child+0x14 = parent position + ApplyMatrixLV(offset) and, if +2, MulMatrix0(parent matrix, +0x18)
 * into child+0x10c.
 */
#include "common.h"

extern void ApplyMatrixLV(void *, void *, void *);
extern void MulMatrix0(void *, void *, void *);
typedef struct Obj { u8 p0[0xC]; s8 active; u8 pD[7]; s32 x, y, z; u8 p20[0xEC]; u8 mat[1]; } Obj;
typedef struct Link { Obj *child; Obj *parent; u8 pad[0x1C]; } Link;
typedef struct Att { s16 used; s16 flag; u8 a[0xC]; u8 b[0x4]; } Att;
extern u8 D_8011B800[];
void Obj_UpdateAttachments(void) {
    u8 *att;
    s32 i;
    Obj **rec;
    att = D_8011B800;
    for (i = 0; i < 45; att += 0x2C, i++) {
        rec = (Obj **)(att + 0x10);
        if (*(s16 *)att != 0) {
            if (rec[0]->active != 0 && rec[1]->active != 0) {
                ApplyMatrixLV(rec[1]->mat, att + 4, &rec[0]->x);
                rec[0]->x += rec[1]->x;
                rec[0]->y += rec[1]->y;
                rec[0]->z += rec[1]->z;
                if (*(s16 *)(att + 2) != 0) MulMatrix0(rec[1]->mat, att + 0x18, rec[0]->mat);
            } else {
                *(s16 *)att = 0;
            }
        }
    }
}
