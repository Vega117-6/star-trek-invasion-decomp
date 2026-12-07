/** Fx_StartShockwave @ 0x80091B44 (GAME.OVL) [confirmed]
 * Verified: Obj_Create with +0x48=Fx_UpdateShockwave, +0x40=Fx_DrawShockwave, +0x4C=Fx_DestroyShockwave,
 * +0x54=ship, Mem_Alloc(0x3DE0) = 440 (0x1B8) particles of 0x24 bytes in +0x58, Mem_Alloc(0x18) for
 * Color_InitFade 0xFFFFFF -> 0x303030 in 7 frames (+0x5C), max amplitude +0x6C=0x7800 with step 0x7800/param_2
 * (+0x70), delay +0x64=param_3, sprite radius +0x60=40000, model +0x72=ship+0x160; ship of type 'd' (0x64 at
 * +0xC): +0x7C=0, tint 0xFF and sprite 0xFF (red/orange, R byte at bottom) and no particles; otherwise +0x7C=1,
 * particle color 0xFF8080 (RGB 80,80,FF light blue) and sprite 0xFF0000 (blue); disables ship drawing
 * (LAB_80030514), two Snd_Play(0x81,0xF) (handles 0x80115F88/8C), 0x80115F90=1, 0x8011B7DC=100. Called by
 * Ai_OrderStartShockwave. Note: the previous note inverted the colors (0x4080ff is RGB FF,80,40).
 */
#include "common.h"

typedef struct Obj {
    u8 pad0[0x40];
    void *draw;
    u8 pad1[4];
    void *update;
    void *destroy;
    u8 pad2[4];
    void *owner;
    void *buf;
    void *fade;
    s32 f60;
    s32 f64;
    s16 f68;
    s16 f6A;
    s16 f6C;
    s16 f6E;
    s16 f70;
    s16 f72;
    s32 pad74[2];
    s16 f7C;
} Obj;
typedef struct Owner {
    u8 pad0[0xC];
    s8 kind;
    u8 pad1[0x33];
    void *callback;
    u8 pad2[0x11C];
    u16 f160;
} Owner;
typedef struct Wave {
    u8 pad[0x20];
    s16 mode;
    s16 radius;
    s16 f24;
    s16 f26;
    s16 flag;
    s16 f2A;
    s32 color0;
    s32 color1;
} Wave;

Obj *Obj_Create(s32, s32, s32, s32, s32);
void *Mem_Alloc(s32);
void Color_InitFade(void *, s32, s32, s32, s32);
s32 Snd_Play(s32, s32);
extern void Fx_UpdateShockwave(void);
extern void Fx_DrawShockwave(void);
extern void Fx_DestroyShockwave(void);
extern void Callback_Nop(void);
extern s32 D_80115F88;
extern s32 D_80115F8C;
extern s32 D_80115F90;
extern s32 D_8011B7DC;

void Fx_StartShockwave(Owner *owner, s32 div, s32 arg2) {
    Obj *o;
    Wave *w;

    o = Obj_Create(0, 0, 0, 0, 1);
    w = (Wave *)&o->owner;
    o->update = Fx_UpdateShockwave;
    o->draw = Fx_DrawShockwave;
    o->destroy = Fx_DestroyShockwave;
    o->owner = owner;
    o->buf = Mem_Alloc(0x3DE0);
    o->f6C = 0x7800;
    o->f68 = 0;
    o->f6E = 0;
    o->f6A = 0x12C;
    o->f70 = 0x7800 / div;
    o->f72 = owner->f160;
    o->fade = Mem_Alloc(0x18);
    Color_InitFade(o->fade, 0xFFFFFF, 0x303030, 7, 0);
    o->f60 = 0x9C40;
    o->f64 = arg2;
    w = (Wave *)&o->owner;
    if (owner->kind == 0x64) {
        o->f7C = 0;
    } else {
        o->f7C = 1;
    }
    if (w->flag != 0) {
        w->mode = 2;
        w->radius = 0x500;
        w->f24 = 0x28;
        w->f26 = 0x20;
        w->f2A = 0x14;
        w->color0 = 0xFF8080;
        w->color1 = 0xFF0000;
    } else {
        w->mode = 2;
        w->radius = 0x280;
        w->f24 = 0xA;
        w->f26 = 0x10;
        w->f2A = 0x400;
        w->color0 = 0x4080FF;
        w->color1 = 0xFF;
    }
    owner->callback = Callback_Nop;
    D_80115F88 = Snd_Play(0x81, 0xF);
    D_80115F8C = Snd_Play(0x81, 0xF);
    D_80115F90 = 1;
    D_8011B7DC = 0x64;
}
