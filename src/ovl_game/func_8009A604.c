/** Score_CheckRecords @ 0x8009A604 (GAME.OVL) [confirmed]
 * Read in part: compares the player's stats (param_3, 0x8005BE54, 0x8011DB08, param_2) with the records
 * 0x8005C304/30C/31C/324 and the ranking, and sets the record bits; if one is beaten, creates the initials entry
 * object with Obj_Create.
 */
#include "common.h"

typedef struct ScoreEntry {
    u8 pad0[0xA8];
    s16 field_A8;
    s16 pad_AA;
    s32 field_AC;
    u8 pad1[0x110];
} ScoreEntry;

typedef struct ScoreHud {
    u8 pad0[0x28];
    void *obj[2];
    s16 state[2];
    s16 f34;
    s16 f36;
    s16 f38;
    s16 flags[2];
} ScoreHud;

typedef struct ScoreObj {
    u8 pad0[0x54];
    s16 f54;
    s16 f56;
    s16 f58;
    s16 f5A;
    s16 f5C;
    s16 f5E;
    s16 f60;
    s16 f62;
    void *f64;
    u8 pad1[0x1A];
    s16 f82;
    s16 f84;
    s16 f86;
    s32 f88;
    s32 f8C;
    s32 f90;
    s32 f94;
    s32 f98;
} ScoreObj;

typedef struct PlayerRec {
    s32 score[2];
    s16 kills[2];
} PlayerRec;

extern s16 D_8005BD64;
extern ScoreEntry D_8005BDA8[];
extern s32 D_8005C304;
extern s32 D_8005C30C;
extern s32 D_8005C31C;
extern s32 D_8005C324;
extern s32 D_8005C330[];
extern s32 D_8005C360;
extern s32 D_8005C364;
extern PlayerRec D_8011DB00;
extern s32 D_8005BD34[];
extern ScoreObj *Obj_Create(s32, s32, s32, s32, s32);
extern void Color_InitFade(void *, s32, s32, s32, s32);

void Score_CheckRecords(ScoreHud *hud, s32 arg1, s32 arg2, s32 x, s32 y, s32 idx) {
    s16 mask;
    s32 count;
    s16 i;
    ScoreEntry *entry;
    ScoreObj *obj;
    s32 v;
    s32 sc;
    s32 ac;

    count = 0;
    entry = &D_8005BDA8[idx];
    if (D_8005BD64 == 1) {
        x -= 0x64;
        y += 0x46;
    }
    mask = 0;
    if (D_8005C304 < arg2) {
        mask = 2;
        D_8005C364 |= 1;
    }
    ac = entry->field_AC;
    if (D_8005C30C >= ac) {
        mask |= 4;
        D_8005C364 |= 2;
    }
    if (D_8005C31C < D_8011DB00.kills[idx]) {
        mask |= 8;
        D_8005C364 |= 4;
    }
    if (D_8005C324 < arg1) {
        mask |= 0x10;
        D_8005C364 |= 8;
    }
    sc = D_8011DB00.score[idx];
    if (sc >= D_8005C360) {
        mask |= 1;
        i = 0;
        v = sc;
loop:
        if (v < D_8005C330[i * 3]) {
            i++;
            do { count++; } while (0);
            if (i < 5) goto loop;
        }
    }
    if (mask != 0) {
        hud->f38 = 1;
        hud->state[idx] = 1;
        obj = Obj_Create(0, 0, 0, 0, 1);
        Color_InitFade((u8 *)obj + 0x68, 0xE05322, 0x802000, 0xF, 0);
        obj->f62 = idx;
        obj->f5C = x;
        obj->f5E = y;
        obj->f60 = 0;
        obj->f64 = hud;
        obj->f82 = mask;
        obj->f54 = 0;
        obj->f56 = 0;
        obj->f58 = 0;
        obj->f5A = 0;
        obj->f98 = arg2;
        obj->f8C = entry->field_AC;
        obj->f90 = entry->field_A8;
        obj->f94 = arg1;
        obj->f88 = D_8011DB00.score[idx];
        obj->f84 = count;
        obj->f86 = D_8005BD34[idx];
        hud->obj[idx] = obj;
    } else {
        hud->state[idx] = 2;
        hud->obj[idx] = 0;
    }
    hud->flags[idx] = mask;
}
