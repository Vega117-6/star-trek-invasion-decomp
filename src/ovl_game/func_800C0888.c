/** Fx_SpawnWreckageChunk @ 0x800C0888 (GAME.OVL) [confirmed]
 * Verified: if DAT_80059046==0 Obj_Create(model param_3,pos,list 6), +0x40=LAB_800C0B08 (draw),
 * +0x48=Fx_UpdateWreckSound, +0x50=Fx_DestroyWreckageChunk, scale byte +0xD=0xFF, life +0xB8=param_2 (0=0x7FFF),
 * flag +0xFC|=2, +0x54=0x28A, random rotation 3 shorts at +0x56/58/5A (rand&0x3F)-0x1F, sound loop
 * Snd_PlayAtPosition(0x81) in +0x74; if param_4!=0 random normalized direction (+0x5C..+0x64) with speed
 * (param_4+Rand(100,200))*0x100 in +0x68 and +0x6C=0x40; +0x78 = random bit. Callers: Fx_UpdatePeriodicWreckage,
 * Script_Cmd_SpawnWreck (800A2CA0), Ship_OnDestroyed (800C0FD8)
 */
#include "common.h"

typedef struct Wreck {
    u8 pad0[0xD];
    s8 b0D;
    u8 pad1[6];
    s32 pos[3];
    u8 pad2[0x20];
    void (*update)(void);
    u8 pad3[4];
    void (*sound)(void);
    u8 pad4[4];
    void (*destroy)(void);
    s16 ra;
    s16 rb;
    s16 rc;
    s16 rd;
    s32 v[3];
    s32 speed;
    s32 f6C;
    s32 f70;
    s32 f74;
    s16 flip;
    u8 pad6[0xB8 - 0x7A];
    s32 f_B8;
    u8 pad7[0xFC - 0xBC];
    s32 flags;
} Wreck;

extern s16 D_80059046;
extern s32 D_8005695C;
extern void func_800C0B08(void);
extern void Fx_DestroyWreckageChunk(void);
extern void Fx_UpdateWreckSound(void);
Wreck *Obj_Create(s32 type, s32 x, s32 y, s32 z, s32 kind);
s32 Snd_PlayAtPosition(void *pos, s32 id);
void VectorNormal(void *a, void *b);
s32 Math_RandRange(s32 lo, s32 hi);
s32 rand(void);

void Fx_SpawnWreckageChunk(s32 *pos, s32 arg1, s32 type, s32 arg3) {
    Wreck *o;
    s16 *r;

    if (D_80059046 == 0) {
        o = Obj_Create(type, pos[0], pos[1], pos[2], 6);
        o->update = func_800C0B08;
        o->destroy = Fx_DestroyWreckageChunk;
        o->sound = Fx_UpdateWreckSound;
        o->b0D = -1;
        o->f_B8 = arg1;
        o->flags |= 2;
        if (arg1 == 0) {
            o->f_B8 = 0x7FFF;
        }
        o->ra = 0x28A;
        o->rb = (rand() & 0x3F) - 0x1F;
        o->rc = (rand() & 0x3F) - 0x1F;
        o->rd = (rand() & 0x3F) - 0x1F;
        o->f70 = 0;
        o->f74 = Snd_PlayAtPosition(o->pos, 0x81);
        r = &o->ra;
        if (arg3 != 0) {
            D_8005695C = ((-D_8005695C) >> 3) ^ (D_8005695C << 5);
            o->v[0] = D_8005695C & 0x2047;
            D_8005695C = ((-D_8005695C) >> 3) ^ (D_8005695C << 5);
            o->v[1] = D_8005695C & 0x2047;
            D_8005695C = ((-D_8005695C) >> 3) ^ (D_8005695C << 5);
            o->v[2] = D_8005695C & 0x2047;
            VectorNormal(o->v, o->v);
            o->speed = (arg3 + Math_RandRange(0x64, 0xC8)) << 8;
            o->f6C = 0x40;
        } else {
            o->speed = 0;
            o->v[2] = 0;
            o->v[1] = 0;
            o->v[0] = 0;
        }
        D_8005695C = ((-D_8005695C) >> 3) ^ (D_8005695C << 5);
        if (D_8005695C & 1) {
            r[0x12] = 0;
        } else {
            r[0x12] = 1;
        }
    }
}
