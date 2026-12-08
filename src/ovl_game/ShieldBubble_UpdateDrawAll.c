#include "common.h"
/** ShieldBubble_UpdateDrawAll @ 0x800DA4E8 (GAME.OVL) [confirmed]
 * For each active entry computes the fade (20-frame ramp in and out) and calls ShieldBubble_Draw, then in the
 * last viewport zeroes +10 and increments the timer; when timer>duration*30 or ship dead (+0xc==0) it clears
 * flag 8 from ship+0xfc and frees the entry; also plays 0x7e at duration-20; called from Fx_DrawAll 800d6728.
 */

typedef struct Owner {
    u8 pad0[0xC];
    s8 state;
    u8 pad0D[0xFC - 0xD];
    u32 flags;
} Owner;

typedef struct Bubble {
    Owner *owner;
    s32 arg;
    s16 timer;
    s16 extra;
} Bubble;

typedef struct Level {
    u8 pad0[0x288];
    u16 duration;
} Level;

extern void ShieldBubble_Draw(Owner *owner, s32 arg, s32 a, s16 b);
extern void Snd_Play(s32 id, s32 vol);
extern s16 D_80058DCC[];
extern Level *D_8011C308;
extern Bubble *D_8011E0E8;
void ShieldBubble_UpdateDrawAll(void) {
    s32 i;
    s32 a;
    s32 total;
    Bubble *e;

    for (i = 0; i < 2; i++) {
        if (D_8011E0E8[i].owner != 0) {
            e = &D_8011E0E8[i];
            a = e->timer;
            if (a < 20) {
                ShieldBubble_Draw(e->owner, e->arg, a, e->extra);
            } else {
                total = D_8011C308->duration * 30;
                if (total - 20 < a) {
                    ShieldBubble_Draw(e->owner, e->arg, total - a, e->extra);
                } else {
                    ShieldBubble_Draw(e->owner, e->arg, 20, e->extra);
                }
            }
            if ((&D_8011E0E8[i])->timer == D_8011C308->duration * 30 - 20) {
                Snd_Play(0x7E, 0xF);
                Snd_Play(0x7E, 0xF);
                Snd_Play(0x7E, 0xF);
            }
            if (D_80058DCC[0] == D_80058DCC[-1] - 1) {
                Bubble *b = D_8011E0E8;
                Level *lv = D_8011C308;
                b[i].timer++;
                b[i].extra = 0;
                if (lv->duration * 30 < b[i].timer || b[i].owner->state == 0) {
                    b[i].owner->flags &= ~8;
                    b[i].owner = 0;
                }
            }
        }
    }
}
