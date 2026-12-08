#include "common.h"
/** Player_UpdateManeuverSlot @ 0x80079D64 (GAME.OVL) [confirmed]
 * RENAMED: advances the maneuver slot by 0x14 bytes (+0 active, +2 hold timer, +4 value, +6 ramp, +8 release,
 * +0xA duration, +0xC target, +0xE phase 0 rise 1 hold 2 release, +0x10 cost) and scales state+0x124 by +0x10
 * per frame, with voice warnings at 35/15/5% (0x3f6 0x14a 0x222); at zero calls Player_PlayNoEnergySound; called
 * 4 times by Player_UpdateFlight.
 */

typedef struct Maneuver {
    s16 active;
    u16 timer;
    u16 value;
    u16 step;
    u16 decay;
    u16 hold;
    s16 limit;
    s16 state;
    s16 drain;
} Maneuver;

typedef struct Player {
    u8 pad00[0xB6];
    s16 voiceIndex;
    u8 padB8[0x64];
    s32 flag;
    u8 pad120[4];
    s32 energy;
} Player;

extern s16 D_80058DCA;
extern s32 D_80115EF0[];

extern s32 Math_Sign();
extern void Player_PlayNoEnergySound(energy);
extern void Voice_Queue();

void Player_UpdateManeuverSlot(Maneuver *m, Player *p, s32 restart) {
    s32 energy;
    s32 oldPct;
    s32 newPct;
    s32 voice;
    s32 sign;
    s32 value;
    s32 limit;
    s32 saved;
    u16 temp;

    energy = p->energy;
    if (energy != 0) {
        oldPct = energy * 100 / 65280;
        energy -= m->drain;
        p->energy = energy;
        if (energy <= 0) {
            p->energy = 0;
            Player_PlayNoEnergySound(energy);
        } else {
            newPct = energy * 100 / 65280;
            if (D_80058DCA == 1) {
                if (oldPct >= 5) {
                    if (newPct < 5) {
                        Voice_Queue(0x222);
                        goto done;
                    }
                }
            }
            if (D_80058DCA == 1) {
                if (oldPct >= 15) {
                    if (newPct < 15) {
                        Voice_Queue(0x14A);
                        goto done;
                    }
                }
            }
            if (oldPct >= 35) {
                if (newPct < 35) {
                    voice = 0x3F6;
                    if (D_80058DCA == 2) {
                        voice = D_80115EF0[p->voiceIndex];
                    }
                    Voice_Queue(voice);
                }
            }
        }
    }
done:    if (m->state == 1) {
        m->timer--;
        if ((s16)m->timer <= 0) {
            if (restart != 0) {
                m->timer = 1;
            }
            if ((s16)m->timer <= 0) {
                m->state = 2;
            }
        }
    } else if (m->state == 0) {
        m->value = m->value + m->step;
        if (__builtin_abs((s16)m->value) >= __builtin_abs((s16)m->limit)) {
            m->value = m->limit;
            m->state = 1;
            m->timer = m->hold;
        }
    } else if (m->state == 2) {
        sign = Math_Sign((s16)m->value);
        m->value = m->value - m->decay;
        if (sign != Math_Sign((s16)m->value)) {
            m->value = 0;
            m->active = 0;
        }
    }
    if (m->active != 0) {
        p->flag = 1;
    }
}
