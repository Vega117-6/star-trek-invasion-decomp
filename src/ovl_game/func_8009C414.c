#include "common.h"
/** Cutscene_Update @ 0x8009C414 (GAME.OVL) [confirmed]
 * Called by Game_Main before Cam_Update. Skip icon (482,162); position: path = Path_EvalAtFraction(seg, elapsed,
 * segment duration) (+ anchor offset), fixed camera = entity or record pos; destroyed entity (+0xC==0) or modes
 * 2/3 with destroyed target shorten it; elapsed++; at elapsed>=duration (or Cutscene_bEndRequested) raises
 * CameraReached on end_obj, goes to the next segment (Path_FindLinkedNode flag 0) or closes (flag 8011C36C=0;
 * CameraReached still on the arrival object = twice on the last segment; then Cutscene_End or Cutscene_Start
 * from the queue). docs/cutscenes.md 3.3-3.7
 */

#define F(p, t, o) (*(t *)((u8 *)(p) + (o)))

s32 rsin(s32);
s32 Gfx_ScaleColor(s32, s32);
void Hud_DrawSprite(s32, s32, s32, s32, s32, s32);
void Gfx_SetLetterbox(s32);
void Path_EvalAtFraction(s16 *, s32, s32, s32 *);
s32 Path_FindNextMarker(void *, s32, s32, void **);
void Script_RaiseCameraReached(void *);
void Cutscene_UpdateCameraMatrix(void);
void *Path_FindLinkedNode(void *, s32, s32);
void Path_GetSegment(s16 *, void *);
void Player_CancelManeuvers(s32);
void Cutscene_Start(s32, s32, s32, s32, s32);
void Cutscene_End(void);

extern s32 D_800569BC;
extern s32 D_80056980;
extern s32 D_80056AA0;
extern s32 D_80056B68;
extern s16 D_80058DCA;
extern s16 D_80059044;
extern s8 D_8011B420;
extern s32 D_8011C310;
extern s16 D_8011C36C;
extern s16 D_8011C36E[];
extern s16 D_8011C370;
extern s32 D_8011C374[];
extern s32 D_8011C428;
extern s32 D_8011C42C;
extern s32 D_8011C430;
extern s32 D_8011C434;
extern void *D_8011C438[];
extern void *D_8011C440[];
extern s32 D_8011C534;
extern s16 D_8011C538[];
extern s16 D_8011C53C;
extern s16 D_8011C540[];
extern s16 D_8011C544;
extern void *D_80058C98[];

void Cutscene_Update(void) {
    struct { s32 v; } col;
#define color F(&col, s32, 0)
    void *marker;
    void *node = 0;
    s32 ok;
    s32 sc;
    s32 dur;
    void *cur;
    void *p;
    s16 *q;
    s16 *t;

    sc = rsin(D_800569BC << 7);
    sc >>= 8;
    sc += 0x40;
    color = 0x909090;
    if (D_8011C540[0] >= 0x3C) {
        color = Gfx_ScaleColor(0x909090, (sc * 0xFFF) / 80);
    }
    Hud_DrawSprite(D_80056B68 + 0x1260, 0x1E2, 0xA2, 1, color, 0);
    if (D_8011C53C != 0) {
        D_8011C53C = D_8011C53C - 1;
        if ((D_8011C53C << 16) == 0) {
            Gfx_SetLetterbox(0x1E);
        }
    }
    D_80056980 = 1;
    if (D_8011C538[0] == 1) {
        if (F(D_8011C438[0], void *, 0x1C) != 0) {
            if (F(F(D_8011C438[0], void *, 0x1C), s8, 0xC) == 0) {
                D_80056AA0 = D_8011C428;
            }
            F(D_80058C98[0], s32, 8) = F(F(D_8011C438[0], void *, 0x1C), s32, 0x14);
            F(D_80058C98[0], s32, 0xC) = F(F(D_8011C438[0], void *, 0x1C), s32, 0x18);
            F(D_80058C98[0], s32, 0x10) = F(F(D_8011C438[0], void *, 0x1C), s32, 0x1C);
        } else {
            F(D_80058C98[0], s32, 8) = F(D_8011C438[0], s32, 8);
            F(D_80058C98[0], s32, 0xC) = F(D_8011C438[0], s32, 0xC);
            F(D_80058C98[0], s32, 0x10) = F(D_8011C438[0], s32, 0x10);
        }
    }
    if (D_8011C538[0] == 0) {
        Path_EvalAtFraction(D_8011C538 - 0x7A, D_80056AA0, D_8011C428, &F(D_80058C98[0], s32, 8));
        p = D_8011C440[0];
        if (p != 0 && F(p, void *, 0x1C) != 0) {
            if (F(F(p, void *, 0x1C), s8, 0xC) == 0) {
                D_80056AA0 = D_8011C428;
            }
            F(D_80058C98[0], s32, 8) += F(F(p, void *, 0x1C), s32, 0x14) - F(p, s32, 8);
            F(D_80058C98[0], s32, 0xC) += F(F(D_8011C440[0], void *, 0x1C), s32, 0x18) - F(D_8011C440[0], s32, 0xC);
            F(D_80058C98[0], s32, 0x10) += F(F(D_8011C440[0], void *, 0x1C), s32, 0x1C) - F(D_8011C440[0], s32, 0x10);
        }
        if (D_8011C374[0] > 0 && D_8011C374[0] < (D_80056AA0 << 12) / D_8011C428) {
            D_8011C374[0] = Path_FindNextMarker(D_8011C438[0], D_80056AA0, D_8011C428, &marker);
            Script_RaiseCameraReached(marker);
        }
    }
    if ((u32)(F(D_80058C98[0], u16, 0x98) - 2) < 2) {
        if (F(F(D_80058C98[0], void *, 0), s8, 0xC) == 0 && D_8011C428 - D_80056AA0 > 0x3C) {
            D_80056AA0 = D_8011C428 - 0x3C;
        }
    } else {
        Cutscene_UpdateCameraMatrix();
    }
    t = D_8011C540;
    { u16 x = t[0] + 1; D_80056AA0 = D_80056AA0 + 1; t[0] = x; }

    if (D_80056AA0 >= D_8011C428 || D_8011C544 != 0) {
        D_8011C544 = 0;
        if (F(&D_8011C53C, s16, -4) == 0) {
            node = D_8011C438[0];
            marker = (void *)(D_8011C310 + F(node, u16, 4) * 0x24);
            Script_RaiseCameraReached(marker);
        }
        ok = 1;
        if (F(&D_8011C53C, s16, -4) == 0 && D_8011C430 >= 2) {
            node = Path_FindLinkedNode(node, F(node, u16, 4), 0);
            if (node != 0) {
                D_8011C438[0] = node;
                Path_GetSegment(t - 0x7E, node);
                D_80056AA0 = 0;
                if (D_8011C434 != 0) {
                    D_8011C428 = (D_8011C42C * D_8011C534) / D_8011C434;
                } else {
                    D_8011C428 = D_8011C42C / D_8011C430;
                }
                D_8011C374[0] = Path_FindNextMarker(node, 0, 1, 0);
                ok = 0;
            }
        }
        if (ok != 0) {
            D_8011B420 = 0;
            Player_CancelManeuvers(0);
            if (D_80058DCA == 2) {
                Player_CancelManeuvers(1);
            }
            {
                cur = D_8011C438[0];
                D_8011C36C = 0;
                D_80059044 = 0;
                marker = cur;
                if (D_8011C538[0] != 1) {
                    s32 id = F(cur, u16, 4); cur = (void *)D_8011C310; cur = (u8 *)cur + id * 0x24; marker = cur;
                }
            }
            Script_RaiseCameraReached(cur);
            q = D_8011C36E;
            if (q[0] != 0) {
                s32 off = D_8011C370 * 4;
                Cutscene_Start((*(s32 *)((s32)q + ((u32)off >> 31 >> 1) + off + 0x16)), (*(s32 *)((s32)q + ((u32)off >> 31 >> 2) + off + 0x36)), (*(s32 *)((s32)q + ((u32)off >> 31 >> 3) + off + 0x56)), (*(s32 *)((s32)q + ((u32)off >> 31 >> 4) + off + 0x76)), (*(s32 *)((s32)q + ((u32)off >> 31 >> 5) + off + 0x96)));
                q[0] = q[0] - 1;
                D_8011C370 = D_8011C370 + 1;
                if (D_8011C370 >= 8) {
                    D_8011C370 = 0;
                }
            } else {
                Cutscene_End();
            }
        }
    }
}
