#include "common.h"
/** Proj_UpdateClass11 @ 0x80075040 (GAME.OVL) [confirmed]
 * Read: iterates list 8011a4c8 (link +0x60), integrates +0x2C with velocity +0x44..4C, lifetime +6 with
 * Proj_Kill, rotates +0x74/+0x76, Model_DrawAt(8011a1ac) and two Fx_DrawWorldSprite; called by Proj_UpdateAll.
 */

typedef struct Proj {
    u8 active;
    u8 pad1[5];
    u16 life;
    u8 pad8[0x10];
    s16 mat[9];
    u8 pad2A[2];
    s32 x;
    s32 y;
    s32 z;
    u8 pad38[0xC];
    s32 vx;
    s32 vy;
    s32 vz;
    u8 pad50[0x10];
    struct Proj *next;
    u8 pad64[0x10];
    u16 angle;
    u16 counter;
} Proj;

void Fx_DrawWorldSprite(void *pos, s32 a, s32 color, s32 b);
void Math_OrthonormalizeMatrix(void *m);
void Math_RotateMatrixYXZ(void *m, s32 a, s32 b, s32 c);
void Model_DrawAt(s16 model, void *pos, void *mat, s32 a, s32 b, s32 c, s32 d);
void Proj_Kill(Proj *p);
s32 rand(void);
s32 rsin(s32 a);
extern s16 D_80058DCC;
extern s16 D_8011A1AC;
extern s32 D_800569BC;

void Proj_UpdateClass11(Proj *p) {
    s16 temp_v0_2;
    s32 temp_a1;
    s32 temp_a2;
    s32 temp_a3;
    s32 temp_s4;
    u16 temp_v0;
    s32 np0, np1, temp_t0;
    s16 *m;
    s32 c1, c2, c3;
    void *pos;
    s32 color;
    s32 cond;

    temp_s4 = 1 - D_80058DCC;
    if (p == 0) return;
    do {
        if (p->active != 0) {
            if (temp_s4 != 0) {
                do { do { do { np0 = *(volatile s32 *)&p->x; } while (0); } while (0); } while (0);
                do { do { temp_a2 = *(volatile s32 *)&p->vx; } while (0); } while (0);
                do { np1 = *(volatile s32 *)&p->y; } while (0);
                do { temp_a3 = *(volatile s32 *)&p->vy; } while (0);
                temp_a1 = *(volatile s32 *)&p->z;
                temp_t0 = *(volatile s32 *)&p->vz;
                np0 += temp_a2;
                np1 += temp_a3;
                temp_a1 += temp_t0;
                temp_v0 = p->life - 1;
                p->life = temp_v0; cond = temp_v0 << 16;
                do { p->x = np0;
                p->y = np1; } while (0);
                p->z = temp_a1;
                if (cond == 0) {
                    Proj_Kill(p);
                } else {
                    p->counter = p->counter + 1;
                    p->angle = (p->angle + 0x100) & 0xFFF;
                }
                m = p->mat;
                Math_RotateMatrixYXZ(m, 0x64, 0xC8, 0x12C);
                temp_v0_2 = p->life;
                if (temp_v0_2 < 10) {
                    m[0] = (m[0] * 0x36B) >> 10;
                    m[1] = (m[1] * 0x36B) >> 10;
                    m[2] = (m[2] * 0x36B) >> 10;
                    m[3] = (m[3] * 0x36B) >> 10;
                    m[4] = (m[4] * 0x36B) >> 10;
                    m[5] = (m[5] * 0x36B) >> 10;
                    m[6] = (m[6] * 0x36B) >> 10;
                    m[7] = (m[7] * 0x36B) >> 10;
                    m[8] = (m[8] * 0x36B) >> 10;
                } else if (!(temp_v0_2 & 8)) {
                    Math_OrthonormalizeMatrix(m);
                }
            }
            rsin(((D_800569BC + (s32)p) << 7) & 0xF80);
            if (D_8011A1AC != 0) {
                Model_DrawAt(D_8011A1AC, &p->x, p->mat, -4, 1, 1, 1);
            }
            pos = &p->x;
            c1 = (rand() & 0x3F) + 0x30;
            c2 = (rand() & 0x2F) + 0x10;
            c3 = rand() & 0x1F;
            color = c1 + (c2 << 8) + (c3 << 16);
            Fx_DrawWorldSprite(pos, 0xB4, 0x5050FF, 1);
            Fx_DrawWorldSprite(pos, 0x226, color, 1);
        }
        p = p->next;
    } while (p != 0);
}
