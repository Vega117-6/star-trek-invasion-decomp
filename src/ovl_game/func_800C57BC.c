#include "common.h"
/** Asteroid_UpdateAll @ 0x800C57BC (GAME.OVL) [confirmed]
 * For each node with scale +0x46 <= 9 adds speed +0x34..0x38 to position; type 1 wraps by 2R if it leaves the
 * cube R=330000<<scale around the camera; type 2 shrinks the matrix (Math_ScaleMatrixRot 0xF8), decrements +0x56
 * and at zero calls Asteroid_FreeNode; called by Game_Main.
 */

typedef struct Asteroid {
    s32 x, y, z;
    u8 pad0[0x28];
    s16 vx, vy, vz;
    u8 pad1[0x0C];
    s16 shift;
    u8 pad2[0x0C];
    s16 kind;
    u16 timer;
    u8 pad3[0x08];
    struct Asteroid *next;
} Asteroid;

typedef struct Camera {
    u8 pad[8];
    s32 x, y, z;
} Camera;

extern Asteroid *D_8011DA34;
extern s16 D_80058DCC;
extern Camera *D_80058C98;
void Math_ScaleMatrixRot(void *, void *, s32);
int abs(int);
void Asteroid_FreeNode(Asteroid *);

void Asteroid_UpdateAll(void) {
    Asteroid *a;
    Asteroid *next;
    s32 r, r2, d;
    s16 sh;

    for (a = D_8011DA34; a != 0; a = next) {
        next = a->next;
        if (D_80058DCC == 0 && a->shift < 10) {
            a->x = a->x + a->vx;
            a->y = a->y + a->vy;
            a->z = a->z + a->vz;
            if (a->kind == 2) {
                Math_ScaleMatrixRot((u8 *)a + 0x14, (u8 *)a + 0x14, 0xF8);
                a->timer--;
                if ((s16)a->timer <= 0) {
                    Asteroid_FreeNode(a);
                }
            }
            if (a->kind == 1) {
                if (a->shift >= 0) {
                    r = 0x50910 << a->shift;
                } else {
                    r = 0x50910 >> abs(a->shift);
                }
                r2 = r * 2;
                d = a->x - D_80058C98->x;
                if (r < d) {
                    a->x = a->x - r2;
                } else if (d < -r) {
                    a->x = a->x + r2;
                }
                d = a->y - D_80058C98->y;
                if (r < d) {
                    a->y = a->y - r2;
                } else if (d < -r) {
                    a->y = a->y + r2;
                }
                d = a->z - D_80058C98->z;
                if (r < d) {
                    a->z = a->z - r2;
                } else if (d < -r) {
                    a->z = a->z + r2;
                }
            }
        }
    }
}
