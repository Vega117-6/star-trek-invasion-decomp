/** Fx_DrawEnergyNet @ 0x801004EC (GAME.OVL) [confirmed]
 * Called from Boss_UpdateEnergyNet (80101844) with (ctx, center, 3x3 short matrix, scale; max 0x30d4). Fills in
 * g8011fc9c (+0..0x3ff) 64 vertices (stride 16: x,y,z,pad) of an 8x8 grid with axes from columns 0 and 1 of the
 * matrix * scale>>15, step from -4 to +3 around the center; if g8011fc98!=0 shifts along the matrix Z axis by
 * weight(+0x8c0)*0x100>>12. rsin does NOT move the vertices: it computes 8 phases rsin((frame&0x7f)*0x20 +
 * i*0x200) for the vertex brightness in +0x780 (|sin|+0x10+(8-weight)*8) and with probability 1/8192 per vertex
 * adds 0x22 to that byte (spark). For each of the g8011fce6=112 edges (pairs of index bytes from +0x7c0) it adds
 * to the endpoints the displacement interpolated between +0x580 (previous) and +0x400 (new) according to
 * counters +0x740/+0x700 and calls Fx_DrawLightningLine(end1,end2,edge brightness +0x908,(average brightness of
 * the ends)<<8|0x10). No projection here: SetRotMatrix(camera DAT_8005b400), the projection is in
 * Fx_DrawLightningLine.
 */
#include "common.h"

typedef struct { s32 vx, vy, vz, pad; } VECTOR;
typedef struct { s16 m[3][3]; s32 t[3]; } MATRIX;

typedef struct EnergyNet {
    VECTOR vtx[64];
    s16 target[64][3];
    s16 origin[64][3];
    u8 duration[64];
    u8 time[64];
    u8 shade[64];
    u8 pairs[128][2];
    u8 amp[64];
    u8 pad900[8];
    u8 spread[128];
} EnergyNet;

void SetRotMatrix(void *);
void SetTransMatrix(void *);
s32 rsin(s32);
void Fx_DrawLightningLine(VECTOR *a, VECTOR *b, s32 spread, s32 rgb);

extern MATRIX D_8005B400;
extern s32 D_8005B418;
extern s32 D_8005B41C;
extern EnergyNet *D_8011FC9C;
extern u8 D_8011FC98;
extern u8 D_8011FCE6;
extern s32 D_800569BC;
extern s32 D_8005695C;

void Fx_DrawEnergyNet(s32 unused, VECTOR *pos, MATRIX *m, s32 scale) {
    VECTOR cur;
    VECTOR col;
    VECTOR row;
    VECTOR acc;
    VECTOR p;
    s16 wave[8];
    EnergyNet *net;
    EnergyNet *net2;
    u8 *shade;
    s16 (*target)[3];
    s16 (*origin)[3];
    u8 *duration;
    u8 *time;
    u8 *pair;
    u8 *amp;
    u8 *spread;
    VECTOR *vw;
    u8 *sw;
    u8 *aw;
    u16 i;
    u16 j;
    u16 count;
    s32 n;
    s32 v;
    s32 a;
    s32 b;
    s32 *mat;

    net2 = D_8011FC9C;
    net = net2;
    shade = net->shade;
    target = net->target;
    origin = net->origin;
    duration = net->duration;
    time = net->time;
    amp = net->amp;
    spread = net->spread;
    D_8005B400.t[0] = 0;
    D_8005B418 = 0;
    D_8005B41C = 0;
    SetRotMatrix(&D_8005B400);
    SetTransMatrix(&D_8005B400);
    col.vx = (m->m[0][0] * scale) >> 15;
    col.vy = (m->m[1][0] * scale) >> 15;
    col.vz = (m->m[2][0] * scale) >> 15;
    row.vx = (m->m[0][1] * scale) >> 15;
    row.vy = (m->m[1][1] * scale) >> 15;
    row.vz = (m->m[2][1] * scale) >> 15;
    cur = *pos;
    cur.vx -= row.vx * 4;
    cur.vy -= row.vy * 4;
    cur.vz -= row.vz * 4;
    vw = net->vtx;
    sw = shade;
    for (i = 0; i < 8; i++) {
        wave[i] = rsin(((D_800569BC & 0x7F) << 5) + (i << 9));
    }
    aw = amp;
    for (j = 0; j < 8; j++) {
        p = cur;
        p.vx -= col.vx * 4;
        p.vy -= col.vy * 4;
        p.vz -= col.vz * 4;
        if (j != 0) {
            p.vx += acc.vx;
            p.vy += acc.vy;
            p.vz += acc.vz;
            acc.vx += row.vx;
            acc.vy += row.vy;
            acc.vz += row.vz;
        } else {
            acc = row;
        }
        for (i = 0; i < 8; i++) {
            vw->vx = p.vx;
            vw->vy = p.vy;
            vw->vz = p.vz;
            if (D_8011FC98) {
                vw->vx += (m->m[0][2] * (*aw << 8)) >> 12;
                vw->vy += (m->m[1][2] * (*aw << 8)) >> 12;
                vw->vz += (m->m[2][2] * (*aw << 8)) >> 12;
            }
            v = wave[i] >> 8;
            *sw++ = (v < 0 ? -v : v) + 0x10 + ((8 - *aw++) << 3);
            D_8005695C = (-D_8005695C >> 3) ^ (D_8005695C << 5);
            if ((D_8005695C & 0x1FFF) == 0) {
                sw[-1] += 0x22;
            }
            vw++;
            p.vx += col.vx;
            p.vy += col.vy;
            p.vz += col.vz;
        }
    }
    count = D_8011FCE6;
    pair = net2->pairs[0];
    for (i = 0; i < count; i++) {
        a = *pair++;
        b = *pair++;
        col = net->vtx[a];
        row = net->vtx[b];
        if (duration[a] != 0) {
            col.vx += origin[a][0] + (target[a][0] - origin[a][0]) * time[a] / duration[a];
            col.vy += origin[a][1] + (target[a][1] - origin[a][1]) * time[a] / duration[a];
            col.vz += origin[a][2] + (target[a][2] - origin[a][2]) * time[a] / duration[a];
        }
        if (duration[b] != 0) {
            row.vx += origin[b][0] + (target[b][0] - origin[b][0]) * time[b] / duration[b];
            row.vy += origin[b][1] + (target[b][1] - origin[b][1]) * time[b] / duration[b];
            row.vz += origin[b][2] + (target[b][2] - origin[b][2]) * time[b] / duration[b];
        }
        Fx_DrawLightningLine(&col, &row, *spread++, (((shade[a] + shade[b]) >> 1) << 8) | 0x10);
    }
}
