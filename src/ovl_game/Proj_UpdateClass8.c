#include "common.h"
/** Proj_UpdateClass8 @ 0x800735B0 (GAME.OVL) [confirmed]
 * Sets GTE matrix g8005b400 with zero translation, calls Proj_DrawBolts on the class 8 list (g8011a4bc) and, if
 * DAT_80058dcc==0, for each active one: lifetime +6--, Proj_Kill at <=0, otherwise pos += vel +0x44..4c; with
 * flag +8&4 emits sparks Fx_SpawnSparkBurst(pos,1,0x80,descriptor color+4).
 */

typedef struct Proj {
    u8 active;
    u8 pad1[5];
    s16 life;
    u16 flags;
    u8 pad2[0x2C - 0xA];
    s32 pos[3];
    u8 pad3[0x44 - 0x38];
    s32 vel[3];
    u8 pad4[0x60 - 0x50];
    struct Proj *next;
    u8 pad5[0x6C - 0x64];
    s32 *owner;
} Proj;

extern s32 D_8005B400[];
extern s32 D_8005B414;
extern s32 D_8005B418;
extern s32 D_8005B41C;
extern s32 g_CurrentCamera;
extern s16 D_80058DCC;
extern s16 D_8005C368[];
extern void Proj_DrawBolts(Proj *, s32, s32, s16 *);
extern void Proj_Kill(Proj *);
extern void Fx_SpawnSparkBurst(s32 *, s32, s32, s32, s32);

void Proj_UpdateClass8(Proj *p) {
    D_8005B414 = 0;
    D_8005B418 = 0;
    D_8005B41C = 0;
    gte_SetRotMatrix(D_8005B400);
    gte_SetTransMatrix(D_8005B400);
    if (p != NULL) {
        Proj_DrawBolts(p, g_CurrentCamera, D_80058DCC, D_8005C368);
    }
    if (D_80058DCC != 0) return;
    if (p != NULL) {
        do {
            if (p->active) {
                if (--p->life <= 0) {
                    Proj_Kill(p);
                } else {
                    p->pos[0] += p->vel[0];
                    p->pos[1] += p->vel[1];
                    p->pos[2] += p->vel[2];
                }
                if (p->flags & 4) {
                    Fx_SpawnSparkBurst(p->pos, 1, 0x80, p->owner[1], 0xF);
                }
            }
            p = p->next;
        } while (p != NULL);
    }
}
