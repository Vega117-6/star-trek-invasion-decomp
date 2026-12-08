#include "common.h"
/** Sky_Draw @ 0x8002E998 (SLUS_009.24) [confirmed]
 * Verified: full sky draw, called from Game_Main and Game_PauseMenu. Cull threshold 0x80056B3C =
 * cam[0xAC]*0x4AB>>11. Exits if 0x80056A9C==0 and 0x80058E0C==0. Mode A (0x8005FA54==0): if 0x8005FA4A==1
 * (blended nebula) delegates to Nebula_DrawSphere; otherwise matrix = 0x8005D904 x camera 0x8005B400
 * (SetRotMatrix, translation 0), Gte_TransformVertices over 0x161 groups of 0x8005D924 into SXY 0x80059AD8 and
 * SZ 0x8005AB70 (Gte_TransformVerticesWaveXYZ if 0x8005FA44!=0). Then, only if 0x80058DCA==1 (one viewport) and
 * 0x8005FA86==0, calls Sky_DrawStrips with colours 0x8005FA24 + index 0x8005FA2A*0x14A0, or Sky_DrawStripsLit if
 * 0x8005FA80!=0 (fade 0x800569F4=0x8005FA7C>>8). The sky advances a frame every 0x8005FA2E ticks (0x8005FA28
 * frames). If 0x8005FA32!=0 it only updates angles 0x8005FA36/3A/3E with random jolts and RETURNS without
 * drawing (meaning unknown). Mode B (0x8005FA54!=0, colour 0x8005FA50 = Shield_GetColor() in Game_Main, 0xFF0000
 * when paused): once per frame animates tables D7C0/D840 (bounce, speeds D8C0/D8E0) with an XYZ wave of
 * amplitude 100; randomly (1/16), or if the first or last (pole) vertex is on screen, adds a full-screen white
 * TILE (w/h 0x8005C368/36C, via SetTile) to OT+0x3068 and randomly rotates matrix 0x8005FA58, without drawing
 * strips; otherwise Sky_DrawStripsColored. Strips go into slot OT+0x3068 (the farthest).
 */

typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} Mat;

typedef struct {
    u32 tag;
    u32 rgbc;
    s32 xy;
    u16 w;
    u16 h;
} Tile;

typedef struct {
    s32 unk140;         /* D900 */
    Mat rotMat;         /* D904 */
    u8 verts[0x2100];   /* D924 */
    u8 *texBase;        /* FA24 */
    s16 frameCount;     /* FA28 */
    s16 frame;          /* FA2A */
    s16 frameTimer;     /* FA2C */
    s16 frameDelay;     /* FA2E */
    s16 shakeBase;      /* FA30 */
    s16 shakeTimer;     /* FA32 */
    s16 shakeX;         /* FA34 */
    s16 rotX;           /* FA36 */
    s16 shakeY;         /* FA38 */
    s16 rotY;           /* FA3A */
    s16 shakeZ;         /* FA3C */
    s16 rotZ;           /* FA3E */
    s16 shakeLevel;     /* FA40 */
    s16 bRotate;        /* FA42 */
    s16 waveAmp;        /* FA44 */
    s16 waveRange;      /* FA46 */
    s16 wavePhase;      /* FA48 */
    s16 mode;           /* FA4A */
    s32 unk228C;        /* FA4C */
    s32 colors;         /* FA50 */
    s32 bColored;       /* FA54 */
    Mat flashMat;       /* FA58 */
    s32 lightStep;      /* FA78 */
    s32 light;          /* FA7C */
    s16 bLit;           /* FA80 */
    u16 lightTimer;     /* FA82 */
    s16 unk22C4;        /* FA84 */
    s16 bHidden;        /* FA86 */
    Mat fixedMat;       /* FA88 */
} SkyState;

typedef struct {
    u8 pad[0xAC];
    s16 fov;
} Camera;

extern SkyState D_8005D900;
extern s16 D_8005D7C0[2][32];
extern s16 D_8005D840[2][32];
extern s16 D_8005D8C0[16];
extern s16 D_8005D8E0[16];
extern Camera *g_CurrentCamera;
extern s16 D_80058DDA;
extern s32 D_80056A9C;
extern s16 D_80058E0C;
extern s32 g_FrameCounter;
extern s32 g_RandomSeed;
extern s32 D_80056994;
extern s32 D_80056AF4;
extern Tile *D_80056B18;
extern u8 *D_80056B1C;
extern s16 D_80058DCA;
extern u16 D_80059AD8[];
extern u8 D_8005AB70[];
extern Mat D_8005B400;
extern u16 D_8005C368;
extern u16 D_8005C36C;
typedef struct {
    s16 v[11];
} Table;

extern Table D_80017EA4;
extern Table D_80017EBC;

s32 D_80056B38;
s32 D_80056B3C;
s32 D_800569F4;

void Nebula_DrawSphere(void);
s32 Math_RandRange(s32 lo, s32 hi);
void Math_SetIdentityMatrix(Mat *m);
void Math_RotateMatrixYXZ(Mat *m, s32 x, s32 y, s32 z);
void MulMatrix0(Mat *a, Mat *b, Mat *out);
void SetRotMatrix(Mat *m);
void SetTransMatrix(Mat *m);
void Gte_TransformVertices(void *in, void *out, void *aux, s32 count);
void Gte_TransformVerticesWaveXYZ(void *in, void *out, void *aux, s32 count);
void SetTile(Tile *p);
void Sky_DrawStrips(void *verts, void *aux, u8 *tex, u8 *tex2);
void Sky_DrawStripsLit(void *verts, void *aux, u8 *tex, u8 *tex2);
void Sky_DrawStripsColored(void *verts, void *aux, s32 colors, u8 *tex2);

void Sky_Draw(void) {
    Mat mat;
    Table shakeTable;
    Table delayTable;
    s32 i;
    s32 dx;
    s32 dy;
    s32 dz;
    s32 savedAmp;
    s32 savedPhase;
    s32 flag;
    s32 a;
    s32 b;
    s32 c;
    s32 r;
    u8 *tex;
    u8 *tex2;
    s32 v;
    s16 *va;
    s16 *vc;
    s16 *pc;
    s16 *pa;
    s16 *vel;
    u16 *verts;
    u8 *aux;

    shakeTable = D_80017EA4;
    delayTable = D_80017EBC;
    D_80056B3C = (g_CurrentCamera->fov * 0x4AB) >> 11;
    if (D_80058DDA != 0 && D_8005D900.bColored == 0) {
        return;
    }
    if (D_80056A9C == 0 && D_80058E0C == 0) {
        return;
    }
    if (D_8005D900.mode == 1 && D_8005D900.bColored == 0) {
        if (D_8005D900.bHidden == 0) {
            Nebula_DrawSphere();
        }
        return;
    }
    if (D_8005D900.bColored != 0 && g_FrameCounter != D_80056B38 && D_80058E0C == 0) {
        D_80056B38 = g_FrameCounter;
        for (i = 0, vel = D_8005D8C0, pa = D_8005D7C0[0]; i < 32; i += 2, pa += 2) {
            va = (s16 *)((i >> 1) * 2 + (s32)vel);
            *pa += *va;
            pc = &D_8005D840[0][i];
            vc = &D_8005D8E0[i >> 1];
            *pc += *vc;
            if (*pa >= 0x6E1) {
                *va = -__builtin_abs(*va);
            }
            if (*pa < 0x1E0) {
                *va = __builtin_abs(*va);
            }
            if (*pc >= 0x6E1) {
                *vc = -__builtin_abs(*vc);
            }
            if (*pc < 0x1E0) {
                *vc = __builtin_abs(*vc);
            }
        }
        for (i = 1; i < 32; i += 2) {
            D_8005D7C0[0][i] = (D_8005D7C0[0][i - 1] >> 1) + (D_8005D7C0[0][(i + 1) & 0x1F] >> 1);
            D_8005D840[0][i] = (D_8005D840[0][i - 1] >> 1) + (D_8005D840[0][(i + 1) & 0x1F] >> 1);
        }
        for (i = 0; i < 32; i++) {
            D_8005D7C0[1][i] = D_8005D7C0[0][i];
            D_8005D840[1][i] = D_8005D840[0][i];
        }
    }
    if (D_8005D900.shakeTimer != 0) {
        D_8005D900.shakeTimer--;
        dx = D_8005D900.shakeX + Math_RandRange(0, shakeTable.v[D_8005D900.shakeLevel]);
        dy = D_8005D900.shakeY + Math_RandRange(0, shakeTable.v[D_8005D900.shakeLevel]);
        dz = D_8005D900.shakeZ + Math_RandRange(0, shakeTable.v[D_8005D900.shakeLevel]);
        D_8005D900.rotX = (D_8005D900.rotX + dx) & 0xFFF;
        D_8005D900.rotY = (D_8005D900.rotY + dy) & 0xFFF;
        D_8005D900.rotZ = (D_8005D900.rotZ + dz) & 0xFFF;
        return;
    }
    D_8005B400.t[0] = 0;
    D_8005B400.t[1] = 0;
    D_8005B400.t[2] = 0;
    if (D_80058E0C != 0) {
        mat = D_8005D900.fixedMat;
    } else if (D_8005D900.bColored != 0) {
        MulMatrix0(&D_8005B400, &D_8005D900.flashMat, &mat);
    } else {
        if (D_8005D900.bRotate != 0) {
            Math_SetIdentityMatrix(&D_8005D900.rotMat);
            Math_RotateMatrixYXZ(&D_8005D900.rotMat, D_8005D900.rotX, D_8005D900.rotY, D_8005D900.rotZ);
        }
        MulMatrix0(&D_8005B400, &D_8005D900.rotMat, &mat);
    }
    SetRotMatrix(&mat);
    SetTransMatrix(&D_8005B400);
    if (D_8005D900.bColored != 0) {
        savedAmp = D_80056994;
        savedPhase = D_80056AF4;
        r = Math_RandRange(4, 300);
        D_80056994 = 100;
        D_8005D900.wavePhase = (D_8005D900.wavePhase + r) & 0xFFF;
        D_80056AF4 += D_8005D900.wavePhase;
        Gte_TransformVerticesWaveXYZ(D_8005D900.verts, D_80059AD8, D_8005AB70, 0x161);
        D_80056AF4 = savedPhase;
        D_80056994 = savedAmp;
    } else if (D_8005D900.waveAmp != 0) {
        savedAmp = D_80056994;
        savedPhase = D_80056AF4;
        r = Math_RandRange(4, D_8005D900.waveRange);
        D_8005D900.wavePhase = (D_8005D900.wavePhase + r) & 0xFFF;
        D_80056994 = D_8005D900.waveAmp;
        D_80056AF4 += D_8005D900.wavePhase;
        Gte_TransformVerticesWaveXYZ(D_8005D900.verts, D_80059AD8, D_8005AB70, 0x161);
        D_80056AF4 = savedPhase;
        D_80056994 = savedAmp;
    } else {
        Gte_TransformVertices(D_8005D900.verts, D_80059AD8, D_8005AB70, 0x161);
    }
    verts = D_80059AD8;
    aux = D_8005AB70;
    if (D_8005D900.bColored != 0 && D_80058E0C == 0) {
        g_RandomSeed = (-g_RandomSeed >> 3) ^ (g_RandomSeed << 5);
        flag = (g_RandomSeed & 0xF) == 0;
        if ((u16)(verts[0] + 0x27) < 0x24F && (u16)(D_80059AD8[1] + 0x27) < 0x14F) {
            flag = 1;
        }
        if ((u16)(D_80059AD8[0x7FE] + 0x27) < 0x24F && (u16)(D_80059AD8[0x7FF] + 0x27) < 0x14F) {
            flag = 1;
        }
        if (flag != 0) {
            *(s32 *)((u8 *)D_80056B18 + 8) = 0;
            *(u16 *)((u8 *)D_80056B18 + 0xC) = D_8005C368;
            *(u16 *)((u8 *)D_80056B18 + 0xE) = D_8005C36C;
            *(u32 *)((u8 *)D_80056B18 + 4) = 0xFFFFFF;
            SetTile(D_80056B18);
            D_80056B18->tag = (D_80056B18->tag & 0xFF000000) | (*(u32 *)(D_80056B1C + 0x3068) & 0xFFFFFF);
            *(u32 *)(D_80056B1C + 0x3068) = (*(u32 *)(D_80056B1C + 0x3068) & 0xFF000000) | ((u32)D_80056B18++ & 0xFFFFFF);
            Math_SetIdentityMatrix(&D_8005D900.flashMat);
            a = (-g_RandomSeed >> 3) ^ (g_RandomSeed << 5);
            b = (-a >> 3) ^ (a << 5);
            c = (-b >> 3) ^ (b << 5);
            g_RandomSeed = c;
            Math_RotateMatrixYXZ(&D_8005D900.flashMat, a & 0xFFF, b & 0xFFF, c & 0xFFF);
            return;
        }
    }
    tex = D_8005D900.texBase + D_8005D900.frame * 0x14A0;
    tex2 = tex + 0x1080;
    if (D_8005D900.bColored != 0) {
        Sky_DrawStripsColored(verts, aux, D_8005D900.colors, tex2);
    } else if (D_8005D900.bHidden == 0 && D_80058DCA == 1) {
        if (D_8005D900.bLit != 0) {
            D_800569F4 = D_8005D900.light >> 8;
            Sky_DrawStripsLit(verts, aux, tex, tex2);
            if (D_8005D900.lightTimer != 0) {
                D_8005D900.lightTimer--;
                D_8005D900.light += D_8005D900.lightStep;
            }
        } else {
            Sky_DrawStrips(verts, aux, tex, tex2);
        }
    }
    if (D_8005D900.frameCount > 0 && D_8005D900.frameTimer != 0) {
        if (--D_8005D900.frameTimer <= 0) {
            D_8005D900.frame++;
            D_8005D900.frameTimer = D_8005D900.frameDelay;
            if (D_8005D900.frame >= D_8005D900.frameCount) {
                D_8005D900.frame = 0;
                if (D_8005D900.bRotate != 0) {
                    D_8005D900.shakeTimer = D_8005D900.shakeBase + Math_RandRange(0, delayTable.v[D_8005D900.shakeLevel]);
                }
            }
        }
    }
}
