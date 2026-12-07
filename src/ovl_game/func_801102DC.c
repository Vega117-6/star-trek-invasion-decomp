/** Fx_DrawBreakupChunks @ 0x801102DC (GAME.OVL) [confirmed]
 * Renamed as above. Called by Game_Main (0x8006DB20) for each viewport. For the 36 debris of 0x80120980 with
 * life +0x30 != 0: SetBackColor(+0x34 bytes R/G/B, or ambient color 0x8005C484..88 if 0), Model_DrawAt(model
 * +0x2E, pos +0x14, matrix +0, shift +0x2C, 1, 0, field +0x28 of the model (table 0x8005C9C4 stride 0x64));
 * model drawn in 3D (the GTE is inside Model_DrawAt). Only in the last viewport (DAT_80058DCC ==
 * DAT_80058DCA-1): in the last 15 frames factor +0x32 -= 0x111, pos += vel (+0x20), rotation
 * Math_RotateMatrixYXZ with angles depending on index, every 8 frames (or in the last 15) Math_TransformInverse
 * and scaling of the matrix by +0x32 >>12, life--. The exact shrinking mechanism is partly a hypothesis.
 */
#include "common.h"

typedef struct Chunk {
    s16 mat[9];
    s16 pad12;
    s32 pos[3];
    s32 vel[3];
    s16 a3;
    s16 model;
    s16 life;
    u16 scale;
    u8 col[4];
    u8 pad38[0];
} Chunk;

typedef struct ModelEntry {
    void **data;
    u8 pad[0x60];
} ModelEntry;

void Math_OrthonormalizeMatrix(s16 *m);
void Math_RotateMatrixYXZ(s16 *m, s32 x, s32 y, s32 z);
void Model_DrawAt(s16 model, void *pos, s16 *mat, s16 a3, s32 a, s32 b, s32 c);
void SetBackColor(s16 r, s16 g, s16 b);

extern s16 D_80058DCA;
extern s16 D_80058DCC;
extern s16 D_8005C484;
extern s16 D_8005C486;
extern s16 D_8005C488;
extern ModelEntry D_8005C9C4[];
extern volatile s32 D_801206F4;
extern Chunk D_80120980[];

void Fx_DrawBreakupChunks(void) {
    Chunk *c;
    s32 i;
    s32 a, b, d;
    s32 s2;
    s16 life;
    s32 k;
    s32 t;

    i = 0;
    c = D_80120980;
    k = 0;
    b = 0;
    a = 0;
    D_801206F4 = 0;
    do {
        if (c->life != 0) {
            {
                s32 *data = (s32 *)D_8005C9C4[c->model].data;
                s32 t = ((volatile s32 *)data)[10];
                D_801206F4 = 1;
                s2 = t;
            }
            if (*(s32 *)c->col != 0) {
                SetBackColor(c->col[0], c->col[1], c->col[2]);
            } else {
                SetBackColor(D_8005C484, D_8005C486, D_8005C488);
            }
            Model_DrawAt(c->model, c->pos, c->mat, c->a3, 1, 0, s2);
            if (D_80058DCC == D_80058DCA - 1) {
                if (c->life < 0xF) {
                    c->scale -= 0x111;
                }
                c->pos[0] += c->vel[0];
                c->pos[1] += c->vel[1];
                c->pos[2] += c->vel[2];
                Math_RotateMatrixYXZ(c->mat, 0xF - ((i * 0x23E) & 0x1F), 0x1F - ((i * 0x159) & 0x3F), 0x3F - ((i * 0x28E) & 0x7F));
                t = c->life;
                if (((t + i) & 7) == 0 || c->life < 0xF) {
                    Math_OrthonormalizeMatrix(c->mat);
                    t = c->mat[0] * (s16)c->scale; c->mat[0] = t >> 12;
                    c->mat[1] = (c->mat[1] * (s16)c->scale) >> 12;
                    c->mat[2] = (c->mat[2] * (s16)c->scale) >> 12;
                    c->mat[3] = (c->mat[3] * (s16)c->scale) >> 12;
                    c->mat[4] = (c->mat[4] * (s16)c->scale) >> 12;
                    c->mat[5] = (c->mat[5] * (s16)c->scale) >> 12;
                    c->mat[6] = (c->mat[6] * (s16)c->scale) >> 12;
                    c->mat[7] = (c->mat[7] * (s16)c->scale) >> 12;
                    c->mat[8] = (c->mat[8] * (s16)c->scale) >> 12;
                }
                c->life = c->life - 1;
            }
        }
        k += 0x28E;
        b += 0x159;
        a += 0x23E;
        i += 1;
        c++;
    } while (i < 0x24);
    SetBackColor(D_8005C484, D_8005C486, D_8005C488);
}
