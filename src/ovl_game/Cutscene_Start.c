#include "common.h"
/** Cutscene_Start @ 0x8009B6B8 (GAME.OVL) [confirmed]
 * Command 13. If there is no cutscene: clears Cutscene_FramesSinceStart (empty queue), SetGeomOffset(cx,cy-30),
 * Gfx_SetLetterbox(30), saves the players' camera target/mode (only with an empty queue), Cam_SaveState(0),
 * picks mode 4 (no target or target without entity), 3 (follow=0) or 2 (follow=1); a0 path
 * (Mission_GetRecordType==0xFFFF) -> Path_GetSegment+Path_GetChainLength, otherwise fixed camera (entity or
 * record pos); then flag 8011C36C and 80059044, Weapon_StopFiring, Snd_SetEngineVoiceCount(5). If a cutscene is
 * running it queues (max 8, ring 8011C384..C404), beyond that the entry is lost. CORRECTS the note:
 * Path_FindNextMarker here looks for time markers (never present), not the path. docs/cutscenes.md 3.1-3.2
 */

typedef struct CsLink {
    u8 unused0[0x14];
    s32 x;
    s32 y;
    s32 z;
} CsLink;

typedef struct CsObj {
    u8 unused0[8];
    s32 x;
    s32 y;
    s32 z;
    u8 unused1[8];
    CsLink *link;
} CsObj;

typedef struct CsSlot {
    s16 active;
    u8 unused0[2];
    CsLink *link;
    s32 x;
    s32 y;
    s32 z;
    u8 unused1[0x24];
    u8 matrix[0x20];
    u16 mode;
    u8 unused2[2];
} CsSlot;

extern s16 D_8011C542[];
extern s16 D_8011C36C;
extern struct { s16 v; } D_8011C36E;
extern struct { s16 v; } D_8011C372;
extern s16 D_8011C53C;
extern s16 D_8011C540;
extern s16 D_8011C53A;
extern s16 D_8011C538;
extern s16 D_8011C544;
extern s32 D_8011C374;
extern s32 D_8011C428[];
extern s32 D_8011C42C;
extern CsObj *volatile D_8011C438;
extern CsObj *D_8011C43C;
extern s32 D_8011C440;
extern s32 D_8011C534;
extern s32 D_80056AA0;
extern s32 D_800569BC;
extern s32 D_80058CC0[];
extern s16 D_80058DCA[];
extern s16 D_80058DCC;
extern s16 D_8005C36A;
extern s16 D_8005C36E;
extern s16 D_80059044;
extern u8 D_8005BDB4[];
extern u8 D_8005B470[];
extern u8 D_8005B474[];
extern u8 D_8005B4C8[];
extern u8 D_8005B538[];
extern u8 D_8005B5D0[];
extern s32 D_8011C444[];

u16 Mission_GetRefKind(void);
void SetGeomOffset(s32, s32);
void Gfx_SetLetterbox(s32);
s32 Path_FindNextMarker(CsObj *, s32, s32, s32);
void Player_DisableLockMode(s32);
void Fx_ResetSparkTrails(void);
void Cam_SaveState(s32);
void Math_CopyMatrixRot(void *, void *);
void Path_GetSegment(void *, CsObj *);
void Path_GetChainLength(CsObj *, void *, void *);
void Weapon_StopFiring(s32);
void Snd_SetEngineVoiceCount(s32);
void Player_CancelManeuvers(s32);

void Cutscene_Start(CsObj *src, CsObj *target, s32 duration, s32 arg3, s32 flag) {
    s32 unused[4];
    u8 isRef;
    s32 i;
    s32 one;
    s32 idx;
    s32 off;
    s32 *q;
    u8 *qb;
    u8 *slot;
    CsLink *l;
    CsObj *o;
    CsObj *savedSrc;
    s16 *countPtr;
    CsLink *posLink;

    qb = (u8 *) D_8011C542;
    if (*(s16 *) qb != 0) return;
    isRef = Mission_GetRefKind() == 0xFFFF;

    if (D_8011C36C != 0) {
        if (D_8011C36E.v >= 8) return;
        idx = D_8011C372.v;
        idx <<= 2;
        q = (s32 *)(qb - 0x1BE);
        q = (s32 *)((u8 *)q + idx);
        *q = (s32)src;
        q = (s32 *)(qb - 0x19E);
        q = (s32 *)((u8 *)q + idx);
        *q = (s32)target;
        q = (s32 *)(qb - 0x17E);
        q = (s32 *)((u8 *)q + idx);
        *q = duration;
        q = (s32 *)(qb - 0x15E);
        q = (s32 *)((u8 *)q + idx);
        *q = arg3;
        q = (s32 *)(qb - 0x13E);
        idx += (s32)q;
        *(s32 *)idx = flag;
        D_8011C53C = 0;
        D_8011C372.v = D_8011C372.v + 1;
        if (D_8011C372.v >= 8) {
            D_8011C372.v = 0;
        }
        D_8011C36E.v = D_8011C36E.v + 1;
        return;
    }

    if (D_8011C36E.v == 0) {
        D_8011C540 = 0;
        if (D_80058CC0[0] != 0 && D_80058DCA[0] == 2 && D_800569BC != 0) {
            (**(void (**)(s32)) (D_80058CC0[0] + 0x4C))(D_80058CC0[0]);
            D_80058CC0[0] = 0;
        }
    }
    D_8011C53A = 0;
    SetGeomOffset(D_8005C36A, D_8005C36E - 30);
    Gfx_SetLetterbox(30);
    if (isRef) {
        savedSrc = 0;
        D_8011C374 = Path_FindNextMarker(src, 0, 1, (s32)savedSrc);
    }
    else D_8011C374 = 0;

    i = 0;
    if (D_80058DCA[0] > 0) {
      one = 1;
      off = 0;
      do {
        if (*(s16 *) (D_8005BDB4 + off) == one) Player_DisableLockMode(i);
        off += 0x1C0;
      } while (++i < D_80058DCA[0]);
    }

    D_80056AA0 = 0;
    D_8011C428[0] = duration * 30;
    D_8011C42C = duration * 30;
    savedSrc = src;
    if (D_8011C36E.v == 0) {
        idx = (s32)D_80058DCA;
        i = 0;
        if (*(s16 *)idx > 0) {
        s32 *posOut;
        s16 *angleOut;
        s32 offA;
        do { countPtr = (s16 *)idx; } while (0);
        posOut = D_8011C428 - 44;
        angleOut = (s16 *) ((u8 *) D_8011C428 - 0xA8);
        offA = 0;
        idx = 0;
        do {
            savedSrc = (CsObj *)~(u32)savedSrc;
            savedSrc = (CsObj *)~(u32)savedSrc;
            if (*(s16 *) (D_8005B470 + idx) != 0) {
                *angleOut = *(u16 *) (D_8005B4C8 + idx);
                *posOut = *(s32 *) (D_8005B474 + idx);
            } else {
                *angleOut = *(u16 *) (D_8005B5D0 + offA);
                *posOut = *(s32 *) (D_8005B538 + offA);
            }
            posOut++;
            angleOut++;
            offA += 0xB0;
            idx += 0x5C;
        } while (++i < *countPtr);
        }
    }
    D_8011C438 = savedSrc;
    D_8011C43C = target;
    D_8011C440 = arg3;
    Fx_ResetSparkTrails();
    Cam_SaveState(0);

    slot = D_8005B470 + D_80058DCC * 0x5C;
    *(s16 *) slot = 1;
    if (target != 0 && target->link != 0) {
        if (flag != 0) {
            *(u16 *) (slot + 0x58) = 2;
        } else {
            *(u16 *) (slot + 0x58) = 3;
            if (!isRef && (l = D_8011C438->link) != 0) {
                Math_CopyMatrixRot((u8 *) l + 0x10C, slot + 0x38);
            } else {
                Math_CopyMatrixRot((u8 *) target->link + 0x10C, slot + 0x38);
            }
        }
        *(CsLink **) (slot + 4) = target->link;
    } else {
        *(u16 *) (slot + 0x58) = 4;
    }

    { s32 active;
    if (!isRef) {
        do { active = 1; } while (0);
        o = D_8011C438;
        D_8011C538 = active;
        if ((active = *(s32 *)((u8 *)o + 0x1c)) != 0) {
            *(s32 *) (slot + 0x8) = ((s32 *)active)[5];
            *(s32 *) (slot + 0xc) = D_8011C438->link->y;
            *(s32 *) (slot + 0x10) = D_8011C438->link->z;
        } else {
            *(s32 *) (slot + 0x8) = o->x;
            *(s32 *) (slot + 0xc) = D_8011C438->y;
            *(s32 *) (slot + 0x10) = D_8011C438->z;
        }
    } else {
        Path_GetSegment(D_8011C444, src);
        D_8011C538 = 0;
        Path_GetChainLength(src, &D_8011C444[-5], &D_8011C444[-4]);
        if (D_8011C444[-5] >= 2) {
            D_80056AA0 = 0;
            if (D_8011C444[-4] != 0) D_8011C428[0] = (D_8011C42C * D_8011C534) / D_8011C444[-4];
            else D_8011C428[0] = D_8011C42C / D_8011C444[-5];
        }
    }

    }
    D_8011C36C = 1;
    D_80059044 = 1;
    D_8011C544 = 0;
    for (i = 0; i < D_80058DCA[0]; i++) Weapon_StopFiring(i);
    Snd_SetEngineVoiceCount(5);
    Player_CancelManeuvers(0);
    if (D_80058DCA[0] == 2) Player_CancelManeuvers(1);
}
