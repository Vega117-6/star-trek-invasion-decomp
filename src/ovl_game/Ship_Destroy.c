#include "common.h"
/** Ship_Destroy @ 0x800C113C (GAME.OVL) [confirmed]
 * Ship destructor (called by Backdrop_Destroy): if +0xfc&0x1000 removes it and posts event 0x1b for the player
 * link 8011e1e8 (step 200); if hostile 0x4000 and hull>0 DAT_8005bd28++ (hypothesis: counter); clears mission
 * record +0x1c and finally Obj_Destroy.
 */

typedef struct Q {
    u8 pad[0x1C];
    s32 f1c;
    u8 flags;
} Q;
typedef struct Obj {
    u8 pad[0x50];
    Q *q;
} Obj;
typedef struct Ship {
    Obj *obj;
    u8 pad[0x3C - 4];
    s32 hp;
    u8 pad2[0xFC - 0x40];
    u32 flags;
} Ship;
typedef struct Slot {
    Ship *ship;
    u8 pad[0xC4];
} Slot;

extern s16 D_80058DCA;
extern s16 D_8011C36C;
extern s32 D_8005BD28[];
extern Slot D_8011E1E8[];
extern Slot D_8011E1D4[];
extern void Script_RaiseEventWithPair(Q *a, Q *b, s32 id);
extern void Obj_Destroy(Ship *s);

void Ship_Destroy(Ship *s) {
    s32 unused[2];
    s32 i;
    if (s->flags & 0x1000) {
        *(u32 *)((u8 *)s + 0xFC) = s->flags & ~0x1000;
        i = 0;
        if (D_80058DCA > 0) {
            do {
                if (D_8011E1E8[i].ship == s) {
                    Script_RaiseEventWithPair(s->obj->q, D_8011E1D4[i].ship->obj->q, 0x1B);
                    break;
                }
                i++;
            } while (i < D_80058DCA);
        }
    }
    if (D_8011C36C == 0 && (s->flags & 0x4000) && s->hp > 0) {
        D_8005BD28[0]++;
    }
    if (s->obj != 0 && s->obj->q != 0) {
        if (s->obj->q->flags & 4) {
            s->obj->q->flags ^= 4;
        }
        s->obj->q->flags |= 1;
        s->obj->q->f1c = 0;
    }
    Obj_Destroy(s);
}
