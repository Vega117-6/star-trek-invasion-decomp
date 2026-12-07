/** Flash_Init @ 0x800D8FF4 (GAME.OVL) [confirmed]
 * Mem_Alloc(0x380)=16 entries x 0x38 in g8011de6c; per entry +0=0 (free), rotation speed +0x18 random (even
 * entries -100..-50, odd 50..100), angle +0x14 random 0..0xfff; zeroes index g8011881c; precomputes in g8011de78
 * 15 vertices (stride 8 bytes x,y,z,pad) of a star: radius=(rsin(i*0x4000/15 & 0xfff)>>2)+0x1000 (4 lobes),
 * x=sin(a)*r>>12, y=-cos(a)*r>>12, z=0, a=i*0x1000/15. Called from Fx_InitAll.
 */
#include "common.h"

typedef struct FlashParticle { s32 f0; u8 pad4[0x10]; s32 f14; s32 f18; u8 pad1C[0x1C]; } FlashParticle;
typedef struct FlashDir { s16 x; s16 y; s16 z; s16 w; } FlashDir;
extern void *Mem_Alloc(s32 size);
extern s32 Math_RandRange(s32 lo, s32 hi);
extern s32 rsin(s32 a);
extern s32 rcos(s32 a);
extern FlashParticle *D_8011DE6C;
extern s32 D_8011881C;
extern FlashDir D_8011DE78[];

void Flash_Init(void) {
    s32 i;
    D_8011DE6C = Mem_Alloc(0x380);
    for (i = 0; i < 16; i++) {
        D_8011DE6C[i].f0 = 0;
        if (i & 1) {
            D_8011DE6C[i].f18 = Math_RandRange(50, 100);
        } else {
            D_8011DE6C[i].f18 = Math_RandRange(-100, -50);
        }
        D_8011DE6C[i].f14 = Math_RandRange(0, 0xFFF);
    }
    D_8011881C = 0;
    for (i = 0; i < 15; i++) {
        s32 r = (rsin(((i << 14) / 15) & 0xFFF) >> 2) + 0x1000;
        s32 ang = ((i << 12) / 15) & 0xFFF;
        D_8011DE78[i].x = (rsin(ang) * r) >> 12;
        D_8011DE78[i].y = (-rcos(ang) * r) >> 12;
        D_8011DE78[i].z = 0;
    }
}
