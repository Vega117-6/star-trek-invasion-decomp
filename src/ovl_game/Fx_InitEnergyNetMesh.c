#include "common.h"
/** Fx_InitEnergyNetMesh @ 0x801011B4 (GAME.OVL) [confirmed]
 * Called from Boss_Update (800fe778). Writes into g8011fc9c+0x7c0 the index pairs (bytes) of the edges of the
 * 8x8 grid: 56 horizontal (i+8r, i+8r+1, i<7) then 56 vertical = 112 edges (g8011fce6=0x38+0x38=0x70); +0x8c0
 * weights of the 64 vertices from Fx_GetNetVertexWeight (801014e4); +0x908 edge brightness = 0x3f if the sum of
 * the weights of the two ends <6, 0x7f if <0xb, otherwise 0xff.
 */

u8 Fx_GetNetVertexWeight(u16 index);
extern u8 *D_8011FC9C;
extern u8 D_8011FCE6;

void Fx_InitEnergyNetMesh(void) {
    u8 *edges;
    u8 *weights;
    u8 *shades;
    u16 i;
    u16 j;
    u8 v;
    s32 sum;

    D_8011FCE6 = 0x38;
    edges = D_8011FC9C + 0x7C0;
    weights = D_8011FC9C + 0x8C0;
    shades = D_8011FC9C + 0x908;
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 7; j++) {
            v = j + i * 8;
            *edges++ = v;
            *edges++ = v + 1;
        }
    }
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 7; j++) {
            *edges++ = j * 8 + i;
            *edges++ = (j + 1) * 8 + i;
        }
    }
    D_8011FCE6 += 0x38;
    for (i = 0; i < 0x40; i++) {
        *weights++ = Fx_GetNetVertexWeight(i);
    }
    weights = D_8011FC9C + 0x8C0;
    edges = D_8011FC9C + 0x7C0;
    for (i = 0; i < D_8011FCE6; i++) {
        sum = weights[*edges++];
        sum += weights[*edges++];
        if (sum < 6) {
            v = 0x3F;
        } else {
            v = 0xFF;
            if (sum < 11) {
                v = 0x7F;
                j = 0;
            }
        }
        *shades++ = v;
    }
}
