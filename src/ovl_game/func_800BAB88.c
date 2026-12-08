#include "common.h"
/** Ship_ApplyDamage @ 0x800BAB88 (GAME.OVL) [confirmed]
 * Shields +0x38 absorb param_5 (if +0xf6==0), then hull +0x3C -= param_6*weak-point multiplier; flags +0xfc
 * 0x800000 invincible, 0x20000/0x40000 player with cap 200/100; hull<1 calls Mission_OnShipDestroyed and
 * callback +0x50.
 */

typedef struct {
    u8 pad0[0xA];
    s16 kind;
    s16 maxShield;
    s16 maxHull;
    u8 pad10[0x1D];
    u8 type;
    u8 pad2E[0x12];
    u32 weakMask;
} ClassEntry;

typedef struct Ship Ship;

typedef struct {
    u8 pad0[0x1A];
    u8 cls;
    u8 pad1B;
    Ship *owner;
} Proj;

typedef struct {
    u8 pad0[0x50];
    Proj *def;
    u8 pad54[0x4C];
    s32 immuneMask;
    u8 padA4[0x24];
    s16 cls;
    u8 padCA[0xBE];
    s16 ffA;
    s16 ffB;
} Info;

typedef struct {
    u8 pad0[0xA];
    s16 state;
    u8 padC[4];
} Part;

struct Ship {
    Info *info;
    u8 pad4[8];
    s8 active;
    s8 team;
    u8 padE[6];
    s32 x, y, z;
    s32 ox, oy, oz;
    u8 pad2C[0xC];
    s32 shield;
    s32 hull;
    u8 pad40[0x10];
    void (*callback)(Ship *);
    u8 pad54[0x78];
    u8 flashR, flashG, flashB, flashTime;
    u8 padD0[0x26];
    s16 invuln;
    u8 padF8[4];
    s32 flags;
    s32 flags2;
    s32 flags3;
    u8 pad108[8];
    s16 m[3][3];
    u8 pad122[0x22];
    Part *parts;
    u8 pad148[0x18];
    s16 partSet;
};

typedef struct {
    u8 pad0[0xA6];
    u16 kills;
    u8 padA8[0xE];
    s16 index;
    u8 padB8[0xC0];
    s32 energy;
    u8 pad17C[0x30];
    s16 saidShield60;
    s16 saidShield30;
    s16 saidShield15;
    s16 saidHull25;
    u8 pad1B4[0xC];
} Player;

typedef struct {
    s32 x0;
    s32 color;
    s32 x8;
    s32 xC;
} HitFx;

typedef struct {
    u8 pad0[0x10];
    s16 count;
    u8 pad12[0x52];
} PartSet;

typedef struct {
    u8 pad0[4];
    Ship *ship;
} PlayerRef;

extern s32 D_80116D90;
extern s32 D_80116DA0;
extern s32 D_80116DA4;
extern s32 D_80116DA8;
extern s16 D_80058DCE;
extern s16 D_80059066;
extern s16 D_80058DCA;
extern s16 D_80058DE4;
extern ClassEntry *D_8011C2FC;
extern HitFx *D_80116B5C[];
extern HitFx *D_8011D840;
extern s32 D_8011D7E0[3];
extern Player D_8005BDA8;
extern Player D_8005BF68;
extern s32 D_8011D814;
extern s32 D_8011D7B0;
extern ClassEntry *D_8011D858;
extern ClassEntry *D_8011D798;
extern s16 D_8011C36C;
extern s16 D_8011DAF6;
extern s16 D_8011DAF0;
extern s16 D_8011E164;
extern s32 D_8011D7F0;
extern s32 D_8011D838;
extern PartSet *D_8011D818;
extern PartSet D_8005C9B0[];
extern Part *D_8011D7C8;
extern s16 D_80058DF0;
extern s16 D_80058DEE;
extern PlayerRef *D_80058C98;
extern s16 D_8005BD9A;
extern s32 D_8011D760[3];
extern s32 D_8011D820;
extern s32 D_8005695C;
extern s32 D_800569BC;
extern u16 D_80116DC0;
extern Ship *D_80058DB8[3];
extern Ship *D_8011D81C;
typedef struct {
    s32 lastVoice;
} VoiceState;
extern VoiceState D_80059034;
extern s16 D_80116DAC[];
extern s16 D_80116DB0[];
extern s16 D_80116DB4[];
extern s16 D_80116DB8[];
extern s16 D_80116DBC[];
extern Ship *D_80115ED4;
extern Ship *D_80115ED8;

void Fx_SpawnImpactFlash(s32 *pos, s32 *dir, s32 a, s32 b, s32 flag, s32 amount);
void Fx_SpawnSparkBurst(s32 *pos, s32 amount, s32 a, s32 b, s32 c);
void Fx_SpawnExplosionAt(Ship *ship, s32 *pos, s32 kind);
void Snd_PlayExplosion(s32 *pos, s32 kind);
void Fx_SpawnHitBurst(Ship *ship, s32 *pos, s32 color);
void Ship_StartTemporaryVanish(Ship *ship);
void Borg_TryAdaptToWeapon(s32 weapon);
s32 Fx_TrySpawnHitDebris(Ship *ship, s32 *pos, s32 dir, s32 weapon, s32 a);
s16 Ship_GetWeakPointMultiplier(Ship *ship, s32 *pos, s32 dir);
void Pad_SetVibration(s32 pad, s32 a, s32 b, s32 c);
void Ship_ApplyImpactSpin(Ship *ship, s32 *pos, s32 dir);
void Snd_PlayAtPosition(s32 *pos, s32 id);
void ShieldBubble_FlashHit(Ship *ship);
void ShieldBubble_Collapse(Ship *ship);
void Mission_OnShipHit(Proj *def, Proj *attacker, s32 weapon);
void Mission_OnShipDestroyed(Proj *def, Proj *attacker, s32 a);
void Player_CheckFriendlyFire(Ship *owner, Ship *ship, s32 shield, s32 hull, s32 ff, ClassEntry *cls);
void Voice_Queue(s32 id);
void Callback_Nop(Ship *ship);

void Ship_ApplyDamage(Ship *ship, Proj *attacker, s32 *pos, s32 dir, s16 shieldDmg, s16 hullDmg, s32 weapon)
{
    s16 mult;
    s16 targetType;
    s16 debris;
    s16 friendly;
    s16 type;
    Player *pl;
    s16 mask;
    s16 ffA;
    s16 ffB;
    s32 w;
    s32 color;
    s32 adapt;
    s16 ff;
    s16 zero;
    s16 i;
    PartSet *set;
    s16 pct;
    s32 id;


    mult = 1;
    debris = 0;
    friendly = ship->team > 0;
    if (ship->flags & 0x60000) {
        if (shieldDmg > 200) {
            shieldDmg = 200;
        }
        if (hullDmg > 100) {
            hullDmg = 100;
        }
    }
    if (D_80116D90 != 0) {
        D_80116DA0 = 1;
    }
    if (D_80058DCE != 0 || D_80059066 == D_80058DCA) {
        hullDmg = 0;
        shieldDmg = 0;
    }
    if (attacker != NULL) {
        type = D_8011C2FC[attacker->cls].type;
    } else {
        type = 7;
        if (D_80058DE4 != 0) {
            type = 3;
            id = 0;
        }
    }
    if ((ship->flags2 & 0x800) || (ship->flags3 & 0x80000)) {
        D_80116DA0 = 0;
        D_80116DA4 = 0;
        D_80116D90 = 0;
        D_80116DA8 = 0;
        if (type != 7) {
            w = __builtin_abs(weapon);
            if ((0x1FFE >> w) & 1) {
/*S*/
                D_8011D840 = D_80116B5C[type];
                D_8011D7E0[0] = ship->x - ship->ox;
                D_8011D7E0[1] = ship->y - ship->oy;
                D_8011D7E0[2] = ship->z - ship->oz;
/*E*/
                Fx_SpawnImpactFlash(pos, D_8011D7E0, *(s32 *)((u8 *)&D_8011D840[w] + 4),
                    *(s32 *)((u8 *)&D_8011D840[w] + 8), 1, hullDmg * mult);
                Fx_SpawnSparkBurst(pos, hullDmg * (mult << 1), 0, -1, 15);
                return;
            }
        }
        if ((0x2165C000 >> __builtin_abs(weapon)) & 1) {
            Fx_SpawnExplosionAt(NULL, pos, -3);
            Snd_PlayExplosion(pos, -3);
            return;
        }
        return;
    }
    if (ship->flags & 0x20000) {
        pl = &D_8005BDA8;
    } else {
        pl = NULL;
        if (ship->flags & 0x40000) {
            pl = &D_8005BF68;
        }
    }
    if (D_80058DCE != 0) {
        goto end;
    }
    D_8011D814 = ship->shield;
    D_8011D7B0 = ship->hull;
    if (ship->info != NULL) {
        D_8011D858 = &D_8011C2FC[ship->info->cls];
        ffA = ship->info->ffA;
        ffB = ship->info->ffB;
    } else {
        D_8011D858 = NULL;
        ffB = 0;
        ffA = 0;
    }
    if (ship->info != NULL) {
        D_8011D798 = &D_8011C2FC[ship->info->def->cls];
        mask = D_8011D798->weakMask & (1 << weapon);
        targetType = D_8011D798->type;
    } else {
        mask = 0;
        D_8011D798 = NULL;
        targetType = 0;
    }
    if (mask != 0) {
        shieldDmg = shieldDmg * 6 / 4;
        hullDmg = hullDmg * 6 / 4;
        D_8011D840 = D_80116B5C[type];
        color = __builtin_abs(weapon);
        if (color < 13) {
            Fx_SpawnHitBurst(ship, pos, D_8011D840[color].color);
        } else if (color == 14) {
            Fx_SpawnHitBurst(ship, pos, 0x40F0F0);
        } else if (color == 15) {
            Fx_SpawnHitBurst(ship, pos, 0xF000F0);
        } else {
            Fx_SpawnHitBurst(ship, pos, 0xF0F0F0);
        }
    }
    if ((ship->flags & 0x60000) && D_8011C36C != 0) {
        hullDmg = 0;
        shieldDmg = 0;
    }
    if (D_8011DAF6 != 0 && D_8011DAF0 != 1) {
        hullDmg = 0;
        shieldDmg = 0;
    }
    if (D_8011D858 != NULL && D_8011D858->kind == 20) {
        hullDmg = 0;
        shieldDmg = 0;
        Ship_StartTemporaryVanish(ship);
    }
    zero = 0;
    if (D_8011E164 == 0) {
        if (targetType == 3) {
            if ((u32)type < 2) {
                adapt = __builtin_abs(weapon);
                Borg_TryAdaptToWeapon(adapt);
                if (Fx_TrySpawnHitDebris(ship, pos, dir, adapt, 0) != 0) {
                    shieldDmg = 0;
                    hullDmg = 0;
                    debris = 1;
                }
            }
        }
    }
    if (ship->shield == 0) {
        mult = Ship_GetWeakPointMultiplier(ship, pos, dir);
    }
    if (D_80116D90 == 0) {
        if (type == 7) {
            goto explode;
        }
        if (!((0x1FFE >> weapon) & 1)) {
            goto explode;
        }
        if (debris) {
            goto explode;
        }
        {
            D_8011D840 = D_80116B5C[type];
            D_8011D7E0[zero] = ship->x - ship->ox;
            D_8011D7E0[1] = ship->y - ship->oy;
            D_8011D7E0[2] = ship->z - ship->oz;
            if (ship->shield != 0) {
                Fx_SpawnImpactFlash(pos, D_8011D7E0, D_8011D840[weapon].color, D_8011D840[weapon].x8, 0, shieldDmg);
            } else {
                Fx_SpawnImpactFlash(pos, D_8011D7E0, D_8011D840[weapon].color, D_8011D840[weapon].x8, 1, hullDmg * mult);
                Fx_SpawnSparkBurst(pos, hullDmg * (mult << 1), 0, -1, 15);
            }
            goto fxdone;
        }
    explode:
        if ((0x2165C000 >> __builtin_abs(weapon)) & 1) {
            Fx_SpawnExplosionAt(NULL, pos, -3);
            Snd_PlayExplosion(pos, -3);
        }
    }
fxdone:
    if (pl != NULL) {
        if (D_8011E164 == 0) {
            goto vib;
        }
        if (shieldDmg != 0) {
            goto vib;
        }
        if (hullDmg != 0) {
        vib:
            Pad_SetVibration(pl->index, 1, 0x80, 10);
        }
    }
    D_8011D7F0 = 0;
    D_8011D838 = 0;
    if (ship->active == 0) {
        goto end;
    }
    if (ship->flags2 & 0x8000000) {
        if (!debris) {
            D_8011D818 = &D_8005C9B0[ship->partSet];
            D_8011D7C8 = ship->parts;
            for (i = 0; i < D_8011D818->count; i++) {
                D_8011D7C8->state = 2;
                D_8011D7C8++;
            }
        }
    }
    if (D_80058DF0 != 0) {
        goto end;
    }
    if (D_80058DEE != 0) {
        if (ship == D_80058C98->ship) {
            goto end;
        }
    }
    if (ship->info != NULL) {
        if ((ship->info->immuneMask >> weapon) & 1) {
            shieldDmg = 0;
            hullDmg = 0;
        }
    }
    if (D_8005BD9A != 0) {
        if (attacker != NULL && attacker->owner != NULL && !(ship->flags & 0x800000)
            && (attacker->owner->flags & 0x60000) && !(ship->flags & 0x20)) {
            ship->hull = 0;
            ship->shield = 0;
        }
    }
    if (dir != 0) {
        if (weapon != 0) {
            goto spin;
        }
        if (shieldDmg == 0) {
            goto spin;
        }
        if (hullDmg == 0) {
        spin:
            Ship_ApplyImpactSpin(ship, pos, dir);
        }
    }
    D_8011D760[0] = pos[0] - ship->x;
    D_8011D760[1] = pos[1] - ship->y;
    D_8011D760[2] = pos[2] - ship->z;
    D_8011D820 = D_8011D760[0] * ship->m[0][0] + D_8011D760[1] * ship->m[1][0] + D_8011D760[2] * ship->m[2][0];
    if ((ship->flags & 0x800020) != 0x800000) {
        if (ship->flags & 8) {
            ShieldBubble_FlashHit(ship);
            if (pl != NULL && (pl->energy -= shieldDmg) < 0) {
                ShieldBubble_Collapse(ship);
            }
        } else {
            if (ship->shield != 0) {
                if (ship->invuln == 0) {
                    if ((ship->shield -= shieldDmg) < 0) {
                        ship->shield = 0;
                    }
                    if (D_80116D90 == 0 && (D_80116DA4 == 0
                        || ((D_8005695C = (-D_8005695C >> 3) ^ (D_8005695C << 5)) & 1) == 0)) {
                        if (friendly) {
                            Snd_PlayAtPosition(pos, 0x4F);
                        } else {
                            Snd_PlayAtPosition(pos, 0x4C);
                        }
                    }
                }
                if (ship->shield > 0 && ship->invuln == 0) {
                    goto after;
                }
            }
            ship->hull -= hullDmg * mult;
            if (D_80116D90 == 0 && (D_80116DA4 == 0
                || ((D_8005695C = (-D_8005695C >> 3) ^ (D_8005695C << 5)) & 1) == 0)) {
                if (friendly) {
                    Snd_PlayAtPosition(pos, 0x53);
                } else {
                    Snd_PlayAtPosition(pos, 0x52);
                }
            }
            if (mult > 1) {
                ship->flashR = 0xFF >> (D_800569BC & 1);
                ship->flashG = 0xFF >> (D_800569BC & 1);
                ship->flags2 |= 0x100000;
                ship->flashB = 0xFF >> (D_800569BC & 1);
                ship->flashTime = 7;
            }
            if ((ship->flags & 0x100000) && (D_80116DC0++ & 3) == 0) {
                Fx_SpawnExplosionAt(ship, pos, -2);
            }
        }
    }
after:
    if ((ship->flags & 0x20) && ship->hull <= 0) {
        ship->shield = D_8011D814;
        ship->hull = D_8011D7B0;
    }
    if (!(ship->flags2 & 0x40000000)) {
        if (ship->info != NULL) {
            if (attacker != NULL) {
                if (!(ship->flags2 & 0x2000)) {
                    if (ship->info->def != NULL) {
                        if (D_80116DA8 == 0) {
                            Mission_OnShipHit(ship->info->def, attacker, weapon);
                        }
                        if (ship->hull <= 0) {
                            Mission_OnShipDestroyed(ship->info->def, attacker, 0);
                        }
                    }
                }
            }
        }
    }
    if (ship->flags3 & 0x800000) {
        if (ship != D_80058DB8[0]) {
            D_80058DB8[0]->hull = ship->hull;
            D_80058DB8[0]->shield = ship->shield;
            if (D_80058DB8[0] != NULL && D_80058DB8[0]->info != NULL) {
                Mission_OnShipHit(D_80058DB8[0]->info->def, attacker, weapon);
            }
        }
        if (ship != D_80058DB8[1]) {
            D_80058DB8[1]->hull = ship->hull;
            D_80058DB8[1]->shield = ship->shield;
        }
        if (ship != D_80058DB8[2]) {
            D_80058DB8[2]->hull = ship->hull;
            D_80058DB8[2]->shield = ship->shield;
        }
    }
    if (ship->shield < 0) {
        ship->shield = 0;
    }
    if (ship->hull < 0) {
        ship->hull = 0;
    }
    if (!(ship->flags & 4)) {
        goto voice;
    }
    if (attacker != NULL && attacker->owner != NULL) {
        D_8011D81C = attacker->owner;
        if ((D_8011D81C->flags & 0x60000) && !(ship->flags & 0x60000) && D_8011DAF6 == 0) {
            switch (type) {
            case 0:
            case 1:
                if (ship->flags & 0x4000) {
                    goto voice;
                }
                break;
            case 2:
            case 5:
                if (type != targetType) {
                    goto voice;
                }
                break;
            }
            ff = ffB;
            if (D_8011D81C->flags & 0x20000) {
                ff = ffA;
            }
            Player_CheckFriendlyFire(D_8011D81C, ship, D_8011D814, D_8011D7B0, ff, D_8011D858);
        }
    }
voice:
    if (pl == NULL) {
        goto final;
    }
    if (D_8011D814 > ship->shield) {
        pct = ship->shield * 100 / D_8011D858->maxShield;
        if (pct < 61 && pl->saidShield60 == 0) {
            pl->saidShield60 = 1;
            if (D_800569BC - D_80059034.lastVoice > 150) {
                id = 0x572;
                if (D_80058DCA == 2) {
                    id = D_80116DAC[pl->index];
                }
                Voice_Queue(id);
                D_80059034.lastVoice = D_800569BC;
            }
        }
        if (pct < 31 && pl->saidShield30 == 0) {
            pl->saidShield30 = 1;
            if (D_800569BC - D_80059034.lastVoice > 150) {
                id = 0x5F2;
                if (D_80058DCA == 2) {
                    id = D_80116DB0[pl->index];
                }
                Voice_Queue(id);
                D_80059034.lastVoice = D_800569BC;
            }
        }
        if (pct < 16 && pl->saidShield15 == 0) {
            if (ship->shield == 0) {
                goto lost;
            }
            pl->saidShield15 = 1;
            if (D_800569BC - D_80059034.lastVoice > 150) {
                id = 0x4F6;
                if (D_80058DCA == 2) {
                    id = D_80116DB4[pl->index];
                }
                Voice_Queue(id);
                D_80059034.lastVoice = D_800569BC;
            }
        }
        if (ship->shield > 0) {
            goto final;
        }
    lost:
        if (D_800569BC - D_80059034.lastVoice > 150) {
            if (D_80058DCA == 2) {
                Voice_Queue(D_80116DB8[pl->index]);
            } else {
                Voice_Queue(0x8FA);
            }
        }
    } else {
        pct = ship->hull * 100 / D_8011D858->maxHull;
        if (pct < 26 && pl->saidHull25 == 0 && D_800569BC - D_80059034.lastVoice > 150) {
            id = 0x776;
            if (D_80058DCA == 2) {
                id = D_80116DBC[pl->index];
            }
            Voice_Queue(id);
            pl->saidHull25 = 1;
        }
    }
final:
    if (ship->hull <= 0) {
        if (ship->flags2 & 0x40000000) {
        } else if (attacker != NULL) {
            if (attacker->owner == D_80115ED4) {
                D_8005BDA8.kills++;
            }
            if (attacker->owner == D_80115ED8) {
                D_8005BF68.kills++;
            }
        }
        ship->callback(ship);
        ship->callback = Callback_Nop;
        ship->flags |= 0x2000000;
        ship->flags2 |= 0x40000000;
    }
end:
    D_80116DA0 = 0;
    D_80116DA4 = 0;
    D_80116D90 = 0;
    D_80116DA8 = 0;
}
