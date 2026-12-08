#include "common.h"
/** Ai_UpdateScriptedFireObject @ 0x800C17F4 (GAME.OVL) [confirmed]
 * Read: every obj+0x64 frames, by obj+0x58 = mode: -1 action of weapon obj+0x54 (Ai_ExecuteAction), 0 random
 * weapon, 1 strongest primary, 2 weakest primary, 3 random secondary, 4 strongest secondary, 5 weakest
 * secondary, 6 Ai_RunRandomActionByMask(0x258000), 7 random between 3 and 0; obj+0x60 = shots remaining, closes
 * at zero or when the ship dies.
 */

typedef struct Owner {
    u8 pad[0xC8];
    s16 shipType;
} Owner;

typedef struct Timer {
    s32 id;
    s32 mode;
    s32 reload;
    s32 count;
    s32 delay;
} Timer;

typedef struct Obj {
    u8 pad[0x4C];
    void (*onDone)(struct Obj *);
    u8 pad2[4];
    Timer t;
    u8 pad3[0xD0 - 0x54 - sizeof(Timer)];
    Owner **owner;
} Obj;

void Ai_ExecuteAction(Owner **o, u8 *action);
void Ai_FireWeapon(Owner **o, u8 *ship, s32 mode, s32 idx, s32 flag);
void Ai_RunRandomActionByMask(Owner **o, u8 *ship, s32 mask);
void Ai_FireRandomWeapon(Owner **o);
void Ai_FireRandomSecondary(Owner **o);

extern u8 *D_8011D8B0;
extern u8 *D_8011C308;
extern u8 *D_8011C2FC;
extern s32 D_8005695C;

void Ai_UpdateScriptedFireObject(Obj *obj) {
    Timer *t;
    Owner **o;
    Owner *owner;
    u8 *ship;
    s32 shipType;
    s32 seed;

    t = &obj->t;
    if (--obj->t.delay == 0) {
        o = obj->owner;
        owner = *o;
        if (owner != 0) {
            shipType = owner->shipType;
            ship = D_8011D8B0 + shipType * 12;
            switch ((u32)obj->t.mode) {
            case 0xFFFFFFFF:
                Ai_ExecuteAction(o, D_8011C308 + obj->t.id * 52);
                break;
            case 0:
                Ai_FireRandomWeapon(o);
                break;
            case 1:
                Ai_FireWeapon(o, ship, 1, 0, 1);
                break;
            case 2:
                Ai_FireWeapon(o, ship, 1, *(u16 *)ship - 1, 1);
                break;
            case 3:
                Ai_FireRandomSecondary(o);
                break;
            case 4:
                Ai_FireWeapon(o, ship, 0, 0, 1);
                break;
            case 5:
                Ai_FireWeapon(o, ship, 0, *(u16 *)(ship + 2) - 1, 1);
                break;
            case 6:
                Ai_RunRandomActionByMask(o, D_8011C2FC + shipType * 68, 0x258000);
                break;
            case 7:
                D_8005695C = (-D_8005695C >> 3) ^ (D_8005695C << 5);
                if (D_8005695C & 1) {
                    Ai_FireRandomWeapon(o);
                } else {
                    Ai_FireRandomSecondary(o);
                }
                break;
            }
            if (--t->count != 0) {
                t->delay = t->reload;
                return;
            }
        }
        obj->onDone(obj);
    }
}
