#include "common.h"
/** Cutscene_End @ 0x8009CB00 (GAME.OVL) [confirmed]
 * For each player: Cam_SaveState, flag 8005B470=1 with target and mode saved by Cutscene_Start (or mode from
 * 8011ABBE+i*0x3C if it was in a special mode), current position, ship matrix, clears ext+0xDC..0xF0;
 * Cutscene_LetterboxOffCountdown=2; Snd_SetEngineVoiceCount(3). Raises no events.
 */

typedef struct Q { u8 pad0[0x3C]; s32 f3C; u8 pad1[0x9C]; s32 fDC, fE0, fE4, fE8, fEC, fF0; } Q;
typedef struct P { Q *q; u8 pad[0x108]; u8 mat[1]; } P;
typedef struct Slot { P *p; u8 pad[0xAC]; } Slot;
typedef struct Cam { s32 f0; Q **r; s32 f8, fC, f10; } Cam;
typedef struct Ent { s16 a; s16 p; s32 b; s32 c, d, e; u8 pad[0x24]; u8 mat[0x20]; u16 f58; u16 pad2; } Ent;
typedef struct A1 { union { s16 v; volatile s16 vv; } u; u8 pad[0x1BE]; } A1;
typedef struct A2 { u16 v; u8 pad[0x3A]; } A2;
typedef struct CutState {
    s32 pos[2];         /* 0x8011C378 */
    u16 dir[0xDD];      /* 0x8011C380 */
    s16 state;          /* 0x8011C53A */
} CutState;
s32 Cam_SaveState(s32 i);
void Fx_ResetSparkTrails(void);
void Math_CopyMatrixRot(void *a, void *b);
void Snd_SetEngineVoiceCount(s32 n);
extern s32 D_80056980;
typedef struct Hook { u8 pad[0x4C]; void (*fn)(struct Hook *); } Hook;
extern Hook *D_80058CC0;
extern s16 D_80058DCA;
extern Ent D_8005B470[];
extern Slot D_8005B53C[];
extern A1 D_8005BDB4[];
typedef struct A1x { u8 pad[0xC]; s16 v; u8 pad2[0x1BE]; } A1x;
extern A1x D_8005BDA8[];
extern u16 D_8005BE9C, D_8005BEB0;
extern s32 D_8005BEC4;
extern volatile A2 D_8011ABBE[];
extern CutState D_8011C378;
extern Cam *g_CurrentCamera;
extern s16 g_TurretMode[];

void Cutscene_End(void) {
    s32 unused[2];
    s32 i;
    Ent *e;
    s32 count;
    s16 *st;

    *(s32 *)((u8 *)*g_CurrentCamera->r + 0x3C) = 0;
    count = D_80058DCA;
    i = 0;
    st = &D_8011C378.state;
    D_80056980 = 0;
    { s32 state; do { state = 2; } while (0);
    D_8005BE9C = 0;
    D_8005BEB0 = 0;
    D_8005BEC4 = 0;
    *st = state; }
    if (count > 0) do {
        Cam_SaveState(i);
        e = &D_8005B470[i];
        e->a = 1;
        e->f58 = D_8011C378.dir[i];
        e->b = D_8011C378.pos[i];
        if (g_TurretMode[0] == 0 && D_8005BDB4[i].u.v != 0) {
            D_8005BDB4[i].u.vv = 0;
            e->f58 = D_8011ABBE[i].v;
        }
        *(s32 *)((u8 *)e + 8) = (*(Cam *volatile *)&g_CurrentCamera)->f8;
        *(s32 *)((u8 *)e + 0xC) = (*(Cam *volatile *)&g_CurrentCamera)->fC;
        *(s32 *)((u8 *)e + 0x10) = (*(Cam *volatile *)&g_CurrentCamera)->f10;
        Math_CopyMatrixRot(D_8005B53C[i].p->mat, e->mat);
        D_8005B53C[i].p->q->fDC = 0;
        D_8005B53C[i].p->q->fE0 = 0;
        D_8005B53C[i].p->q->fE4 = 0;
        D_8005B53C[i].p->q->fE8 = 0;
        D_8005B53C[i].p->q->fEC = 0;
        *(s32 *)((u8 *)D_8005B53C[i].p->q + 0xF0) = 0;
    } while (++i < D_80058DCA);
    Snd_SetEngineVoiceCount(3);
    Fx_ResetSparkTrails();
    if (D_80058CC0 != 0) {
        (*(Hook *volatile *)&D_80058CC0)->fn(D_80058CC0);
    }
}
