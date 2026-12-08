#include "common.h"
/** Cutscene_FastForwardTimers @ 0x80085490 (GAME.OVL) [confirmed]
 * With param_1: time = remaining of the shot + duration (seconds*30) of the queued voices; advances the mission
 * clocks (80058CA0, 800569BC, 80116148), consumes the periods of StartTimer timers (clears finished ones without
 * running the function), kills threads in Delay with residual delay < skipped time (others shortened), removes
 * ship trails and orders. Read, not tested.
 */

typedef struct ObjDef ObjDef;
typedef struct Obj Obj;
typedef struct Timer Timer;
typedef struct Entry Entry;

struct ObjDef {
    u8 pad00[0x2C];
    s32 field2C;
    u8 pad30[0x1C];
    s32 field4C;
    s32 orders;
    u8 pad54[0x114];
    s32 field168;
};

struct Obj {
    ObjDef *def;
    u8 pad04[8];
    s8 alive;
    u8 pad0D[0x33];
    s32 field40;
    s32 field44;
    void (*callback)(Obj *);
    void (*onHit)(Obj *);
    u8 pad50[4];
    u32 mode;
    u8 pad58[0x78];
    Obj *target;
    u8 padD4[0x28];
    u32 flagsFC;
    u32 flags100;
    u32 flags104;
    u8 pad108[0x28];
    Obj *nextA;
};

struct Timer {
    s32 id;
    u16 reload;
    u16 count;
    u16 counter;
    u16 arg;
    s32 stamp;
};

struct Entry {
    s32 active;
    u8 pad04[0x7A];
    u8 flags7E;
    u8 pad7F[5];
    s32 timeLeft;
    u8 pad88[0x10];
};

extern void Ai_ClearOrders(s32 orders, s32 z);
extern Obj *Obj_GetListHead(s32 list);
extern void Script_Cmd_CancelTimer(s32 ctx, s32 *args);
extern void Trail_FreeAll(Obj *o);
extern void Callback_Nop(Obj *o);

extern s32 D_80056AA0;
extern s32 D_80058CA0[];
extern s32 D_80058D78;
extern s32 D_80058D7C;
extern s32 D_80058D80;
extern s16 D_80058D90;
extern u8 *D_80116144;
extern Timer *D_80116140;
extern s32 D_80116148;
extern s16 D_8011C36E;
extern s16 D_8011C370;
extern s32 D_8011C42C[];
extern u16 D_8011D592;
extern u8 D_8011D594;
extern s32 g_FrameCounter;

void Cutscene_FastForwardTimers(s32 arg0) {
    s32 args[4];
    s32 *hist;
    s32 *tab;
    u8 *ebase;
    s32 total;
    s32 frames;
    s32 n;
    s32 cur;
    s32 base;
    s32 idx;
    u16 i;
    s32 k;
    s32 more;
    s32 tl;
    Entry *end;
    s32 j;
    s32 count;
    u16 tmp;
    u16 tmp2;
    Entry *e;
    Timer *t;
    Obj *o;

    if (arg0 != 0) {
        hist = D_8011C42C;
        total = hist[0] - D_80056AA0;
        n = D_8011C36E;
        idx = D_8011C370;
        for (n--; n != -1; n--) {
            tab = hist - 26;
            total += tab[idx] * 30;
            idx++;
        }
        frames = total / 30;
        count = D_8011D594;
        ebase = D_80116144;
        if (count != 0) {
            k = 0;
            e = (Entry *)(ebase + 0x10);
            end = (Entry *)(ebase + 0xE50);
loop:
            if (e < end) {
                if (e->active == 0) goto next;
                if (!(e->flags7E & 1)) {
                    tl = e->timeLeft;
                    if (tl != 0) {
                        tl -= total;
                        e->timeLeft = tl;
                        if (tl < 0) {
                            k--;
                            e->active = 0;
                            D_8011D594--;
                        }
                    }
                }
                k++;
next:
                e++;
                do { if (k < count) goto loop; } while (0);
            }
        }
        t = D_80116140;
        count = D_8011D592;
        D_80116148 += frames;
        D_80058CA0[0] += frames;
        g_FrameCounter += frames * 30;
        for (i = 0; i < count; t++) {
            if (t->id == -1) continue;
            if (t->count != 0) {
                for (j = frames - 1; j != -1; j--) {
                    tmp2 = t->counter - 1;
                    t->counter = tmp2;
                    if ((s16)tmp2 <= 0) {
                        tmp = t->count - 1;
                        t->count = tmp;
                        t->stamp = D_80116148;
                        if (tmp != 0) {
                            t->counter = t->reload;
                        } else {
                            args[0] = t->arg;
                            Script_Cmd_CancelTimer(0, args);
                        }
                    }
                }
            }
            do { i++; } while (0);
        }
        D_80058D80 = 0;
        D_80058D7C = 0;
        D_80058D78 = 0;
        D_80058D90 = 0;
        for (o = Obj_GetListHead(1); o != 0; o = o->nextA) {
            if (o->def != 0) {
                o->flagsFC &= 0xFDFFFFFF;
                if (o->def->field4C != 0) {
                    Trail_FreeAll(o);
                }
                if (o->flags100 & 0x400000) {
                    o->flags100 &= 0xFFBFFFFF;
                    o->flags104 &= 0xFFFBFFFF;
                    if (o->def->field168 == 0) {
                        o->field40 = o->field44;
                    }
                    o->callback = Callback_Nop;
                    o->def->field2C = 0;
                    if (o->flagsFC & 0x60000) {
                        if (o->def->orders != 0) {
                            Ai_ClearOrders(o->def->orders, 0);
                        }
                    }
                }
            }
            if (o->alive != 0 && (o->flags100 & 0x20000)) {
                if (o->mode < 2) {
                    if (o->mode == 1) {
                        o->target->field40 = o->target->field44;
                    }
                    o->onHit(o);
                }
            }
        }
    }
}
