#include "common.h"
/** Player_UpdateWeapons @ 0x8007A19C (GAME.OVL) [confirmed]
 * Exits if mode 2 or cutscene; scans weapon selection (state+0x44, primary list 8011a5e0 stride 0x20 and
 * secondary 8011ac28 stride 0x2c, indices in +0x8a/+0x8e, category +0x90), fire with masks +0x40/+0x42, charge
 * (80058c9c[10] and +0x2a), energy cost via Player_DrainWeaponEnergy, strings 'Primary Weapons Disabled' and
 * 'Secondary Weapons Disabled', charge sound 0xd.
 */

typedef struct {
    s32 held;
    s32 edge;
    s32 pressed;
    s32 padC;
    s16 repeatA;
    s16 pad12;
    s16 repeatB;
    s16 pad16;
    s32 fireMask;
    s32 fireEdge;
    u8 pad20[0x28 - 0x20];
    s16 chargeA;
    s16 chargeB;
} PadState;

typedef struct {
    u8 pad0[0x50];
    s32 id;
} ShipInfo;

typedef struct {
    ShipInfo *info;
} ShipObj;

typedef struct {
    u8 pad0[4];
    ShipObj *ship;
} Camera;

typedef struct PrimaryWeapon PrimaryWeapon;
struct PrimaryWeapon {
    void (*fire)(ShipObj *ship, PrimaryWeapon *w);
    s32 pad4;
    s32 type;
    s16 padC;
    s16 shotCost;
    s16 pad10;
    u16 energy;
    s16 chargeMax;
    s16 pad16;
    void (*fireCharging)(ShipObj *ship, PrimaryWeapon *w, s32 charge);
    void (*fireCharged)(ShipObj *ship, PrimaryWeapon *w, s32 charge);
};

typedef struct SecondaryWeapon SecondaryWeapon;
struct SecondaryWeapon {
    void (*fire)(ShipObj *ship, SecondaryWeapon *w);
    s32 pad4;
    s32 type;
    s32 flags;
    s16 ammo;
    s16 pad12;
    s16 pad14;
    s16 shotCost;
    u8 pad18[4];
    s16 chargeMax;
    s16 pad1E;
    void (*fireCharging)(ShipObj *ship, SecondaryWeapon *w, s32 charge);
    void (*fireCharged)(ShipObj *ship, SecondaryWeapon *w, s32 charge);
    s16 pad28;
    u16 energy;
};

typedef struct {
    u8 pad0[6];
    s16 delay;
    u8 pad8[8];
    s16 rate;
    u8 pad12[0x34 - 0x12];
} RepeatCfg;

typedef struct {
    u8 pad0[0xC];
    s16 mode;
    u8 padE[0x40 - 0xE];
    s16 btnPrimary;
    s16 btnSecondary;
    s16 btnSelect;
    s16 pad46;
    s16 btn48;
    s16 btn4A;
    s16 btn4C;
    s16 btn4E;
    u8 pad50[0x88 - 0x50];
    s16 primaryCount;
    s16 primary;
    s16 secondaryCount;
    s16 secondary;
    s16 bank;
    u8 pad92[0xA0 - 0x92];
    s32 shots;
    u8 padA4[0xCC - 0xA4];
    s16 unkCC;
    u8 padCE[0xDA - 0xCE];
    s16 unkDA;
    u8 padDC[0xE0 - 0xDC];
    s16 unkE0;
    u8 padE2[0xEE - 0xE2];
    s16 unkEE;
    u8 padF0[0x128 - 0xF0];
    s32 energy;
    s32 energyShown;
    u8 pad130[0x180 - 0x130];
    s32 unk180;
    s32 disabled;
    s32 pad188;
    s32 timer18C;
    s32 msgTimerA;
    s32 msgTimerB;
    u8 pad198[0x1A0 - 0x198];
    s32 chargeVoice;
    s32 chargeFull;
    u8 pad1A8[0x1C0 - 0x1A8];
} Player;

typedef struct {
    u8 pad0[0xF];
    s8 cur;
} WeaponSel;

typedef struct {
    u8 pad0[4];
    u8 a0;
    u8 a1;
    u8 a2;
    u8 a3;
    u8 pad8[4];
} FlightCfg;

void Text_SetFont(s32 f);
void Hud_ResetWeaponListFade(void);
s32 Snd_Play(s32 id, s32 vol);
void Snd_Stop(s32 v);
void Snd_SetPitch(s32 voice, s32 a, s16 pitch);
void Snd_SetChannelVolume(s32 voice, s32 a, s32 vol);
void Pad_SetRepeatA(PadState *p, s32 rate, s32 delay);
void Pad_SetRepeatB(PadState *p, s32 rate, s32 delay);
void Weapon_StopFiring(s32 player);
void Beam_KillByOwner(ShipObj *ship);
void Msg_Push(char *text, s32 time, s32 player, s32 a, s32 b);
void Mission_PostShipEvent(s32 id, s32 ev, s32 a, s32 b, s32 c);
void WeaponCharge_Stop(ShipObj *ship);
void Player_DrainWeaponEnergy(Player *p, s32 amount);

extern char *D_8004F6E8;
extern char *D_8004F6EC;
extern s32 g_FrameCounter;
extern Camera *g_CurrentCamera;
typedef struct { PadState *p; } PadHolder;
extern PadHolder D_80058C9C;
extern s16 D_80058DCC[];
extern s16 D_80058DCE;
extern s16 D_80058DE8;
extern s16 D_80058DEA;
extern s32 D_8005902C;
extern s16 D_8005BD90[];
extern Player D_8005BDA8[];
extern FlightCfg D_8005C2E8[];
extern WeaponSel D_8011A1B8[];
extern PrimaryWeapon D_8011A5E0[][15];
extern s32 D_8011AB88[];
extern SecondaryWeapon D_8011AC28[][15];
extern s32 D_8011B3F0[];
extern RepeatCfg *D_8011C308;
extern s16 D_8011C36C;

void Player_UpdateWeapons(void) {
    Player *pl;
    WeaponSel *sel;
    FlightCfg *cfg;
    PrimaryWeapon *pw;
    SecondaryWeapon *sw;
    PadState *pad;
    PadState *pad2;
    s32 locked;
    s32 btn;
    s16 up;
    s16 down;
    s8 cur;
    s32 charge;
    s32 max;
    s32 ratio;

    pl = &D_8005BDA8[D_80058DCC[0]];
    sel = &D_8011A1B8[D_80058DCC[0]];
    locked = 0;
    if (pl->mode == 2 || D_8011C36C != 0) {
        return;
    }
    Text_SetFont(0x72);
    if (D_80058C9C.p->pressed & pl->btnSelect) {
        Hud_ResetWeaponListFade();
    }
    if ((*(PadState *volatile *)&D_80058C9C.p)->held & pl->btnSelect) {
        cfg = &D_8005C2E8[D_80058DCC[0]];
        if (sel->cur == -1) {
            if (pl->bank == 0) {
                sel->cur = pl->primary;
            } else {
                sel->cur = pl->secondary;
            }
        }
        if (D_80058C9C.p->pressed & pl->btnSelect) {
            Snd_Play(0x31, 0xF);
        }
        if ((D_80058C9C.p->pressed & pl->btn4C) || (D_80058C9C.p->pressed & pl->btn4E) || (D_80058C9C.p->pressed & pl->btn48) || (D_80058C9C.p->pressed & pl->btn4A)) {
            Snd_Play(0x30, 0xF);
        }
        btn = D_80058C9C.p->held;
        down = 0;
        up = 0;
        if (btn & 0x80) {
            up = 1;
        } else if (btn & 0x20) {
            down = 1;
        } else if (cfg->a0 > 0x3C) {
            up = 1;
        } else if (cfg->a1 > 0x3C) {
            down = 1;
        }
        if (up) {
            pl->bank = 0;
            sel->cur = pl->primary;
        }
        if (down) {
            pl->bank = 1;
            sel->cur = pl->secondary;
        }
        btn = D_80058C9C.p->pressed;
        down = 0;
        up = 0;
        if (btn & 0x10) {
            D_8011AB88[D_80058DCC[0]] = g_FrameCounter - 6;
            up = 1;
        } else if (btn & 0x40) {
            D_8011B3F0[D_80058DCC[0]] = g_FrameCounter - 6;
            down = 1;
        } else if (cfg->a2 > 0x3C) {
            up = 1;
        } else if (cfg->a3 > 0x3C) {
            down = 1;
        }
        if (up && g_FrameCounter - D_8011AB88[D_80058DCC[0]] >= 6) {
            if ((pl->bank == 0 && D_80058C9C.p->chargeA != 0) || (pl->bank == 1 && D_80058C9C.p->chargeB != 0)) {
                Weapon_StopFiring(D_80058DCC[0]);
            }
            if (pl->bank == 0) {
                Beam_KillByOwner(g_CurrentCamera->ship);
            }
            sel->cur--;
            D_8011AB88[D_80058DCC[0]] = g_FrameCounter;
            if (sel->cur < 0) {
                sel->cur = 0;
            }
        } else if (down && g_FrameCounter - D_8011B3F0[D_80058DCC[0]] >= 6) {
            if ((pl->bank == 0 && D_80058C9C.p->chargeA != 0) || (pl->bank == 1 && D_80058C9C.p->chargeB != 0)) {
                Weapon_StopFiring(D_80058DCC[0]);
            }
            if (pl->bank == 0) {
                Beam_KillByOwner(g_CurrentCamera->ship);
            }
            sel->cur++;
            D_8011B3F0[D_80058DCC[0]] = g_FrameCounter;
            if (pl->bank == 0) {
                if (sel->cur >= pl->primaryCount) {
                    sel->cur = pl->primaryCount - 1;
                }
            } else {
                if (sel->cur >= pl->secondaryCount) {
                    sel->cur = pl->secondaryCount - 1;
                }
            }
        }
    } else {
        cur = sel->cur;
        if (cur != -1) {
            if (pl->bank == 0) {
                if (pl->primary != cur) {
                    pl->primary = cur;
                    pw = &D_8011A5E0[D_80058DCC[0]][pl->primary];
                    Pad_SetRepeatA(D_80058C9C.p, D_8011C308[pw->type].rate, D_8011C308[pw->type].delay);
                    D_80058C9C.p->repeatA = D_8011C308[pw->type].rate;
                    D_80058C9C.p->chargeA = 0;
                }
            } else {
                if (pl->secondary != cur) {
                    pl->secondary = cur;
                    sw = &D_8011AC28[D_80058DCC[0]][pl->secondary];
                    Pad_SetRepeatB(D_80058C9C.p, D_8011C308[sw->type].rate, D_8011C308[sw->type].delay);
                    D_80058C9C.p->repeatB = D_8011C308[sw->type].rate;
                    D_80058C9C.p->chargeB = 0;
                }
            }
            sel->cur = -1;
        }
    }
    if (pl->mode == 3 || (pl->unkCC != 0 && pl->unkDA != 2) || (pl->unkE0 != 0 && pl->unkEE != 2)) {
        locked = 1;
        if (*(s32 *)&D_80058C9C.p->chargeA == 0) {
            Weapon_StopFiring(D_80058DCC[0]);
            return;
        }
    }
    if (pl->msgTimerA != 0) {
        pl->msgTimerA--;
    }
    if (pl->msgTimerB != 0) {
        pl->msgTimerB--;
    }
    if (pl->timer18C != 0) {
        pl->timer18C--;
    }
    pl->energyShown = pl->energy;
    if (pl->disabled != 0) {
        Weapon_StopFiring(D_80058DCC[0]);
        if (((D_80058C9C.p->pressed & D_80058C9C.p->fireEdge) | D_80058C9C.p->fireMask) & pl->btnPrimary) {
            if (pl->msgTimerA == 0) {
                Msg_Push(D_8004F6E8, 0x1E, D_80058DCC[0], -1, 0);
                pl->msgTimerA = 0x5A;
            }
        }
        if ((D_80058C9C.p->edge & pl->btnSecondary) && !(D_80058C9C.p->held & pl->btnSecondary) && pl->msgTimerB == 0) {
            Msg_Push(D_8004F6EC, 0x1E, D_80058DCC[0], -1, 0);
            pl->msgTimerB = 0x5A;
        }
    } else {
        if (pl->primaryCount != 0 && D_80058DCE == 0) {
            pw = &D_8011A5E0[D_80058DCC[0]][pl->primary];
            if (((D_80058C9C.p->pressed & D_80058C9C.p->fireEdge) | D_80058C9C.p->fireMask) & pl->btnPrimary) {
                if (!locked) {
                    if (D_80058DE8 != 0) {
                        *(s32 *)((u8 *)pl + 0xA0) += pw->shotCost;
                        pw->fire(g_CurrentCamera->ship, pw);
                        D_80058C9C.p->repeatA = 0;
                    } else if (pl->msgTimerA == 0) {
                        Msg_Push(D_8004F6E8, 0x1E, 0, -1, 0);
                        pl->msgTimerA = 0x5A;
                    }
                }
            }
            if (!(D_80058C9C.p->held & pl->btnPrimary) || pw->type == 0) {
                if (pw->chargeMax != 0 && D_80058C9C.p->chargeA == pw->chargeMax) {
                    if (locked) {
                        Weapon_StopFiring(D_80058DCC[0]);
                    } else if (D_8005BD90[0] != 0 || pl->energy >= pw->energy) {
                        *(s32 *)((u8 *)pl + 0xA0) += 1;
                        pw->fireCharged(g_CurrentCamera->ship, pw, D_80058C9C.p->chargeA);
                        Mission_PostShipEvent(g_CurrentCamera->ship->info->id, 0x32, 0, 0, 0);
                        WeaponCharge_Stop(g_CurrentCamera->ship);
                        if (D_8005BD90[0] == 0) {
                            Player_DrainWeaponEnergy(pl, pw->energy);
                            pl->energyShown = pl->energy;
                        }
                    }
                    D_80058C9C.p->chargeA = 0;
                }
            }
            if ((D_80058C9C.p->held & pl->btnPrimary) && pw->chargeMax != 0
                && (pl->energy != 0 || D_8005BD90[0] != 0) && pl->unk180 == 0 && D_8005902C != 0) {
                if (!locked) {
                    if (D_80058C9C.p->chargeA < pw->chargeMax && D_80058C9C.p->chargeB == 0) {
                        D_80058C9C.p->chargeA++;
                    }
                    if (pl->energy < pw->energy) {
                        Weapon_StopFiring(D_80058DCC[0]);
                    }
                    if (D_80058C9C.p->chargeA >= 11) {
                        pw->fireCharging(g_CurrentCamera->ship, pw, D_80058C9C.p->chargeA);
                        *(s32 *)((u8 *)pl + 0x12C) -= pw->energy;
                        if (D_80058C9C.p->chargeA >= pw->chargeMax) {
                            D_80058C9C.p->chargeA = pw->chargeMax;
                        }
                    }
                }
            } else {
                D_80058C9C.p->chargeA = 0;
            }
        }
        if (pl->secondaryCount != 0 && D_80058DCE == 0) {
            sw = &D_8011AC28[D_80058DCC[0]][pl->secondary];
            if ((D_80058C9C.p->pressed & pl->btnSecondary) && sw->ammo == 0 && D_8005BD90[0] == 0) {
                Snd_Play(0xC8, 0xF);
            }
            if (sw->chargeMax != 0) {
                if (!(D_80058C9C.p->edge & pl->btnSecondary)) {
                    goto secondary_hold;
                }
                if (D_80058C9C.p->held & pl->btnSecondary) {
                    goto secondary_hold;
                }
            } else if (!(D_80058C9C.p->pressed & pl->btnSecondary)) {
                goto secondary_hold;
            }
            if (sw->ammo != 0 || (sw->flags & 1) || D_8005BD90[0] != 0) {
                if (D_80058DEA != 0) {
                    if (sw->chargeMax != 0 && D_80058C9C.p->chargeB == sw->chargeMax) {
                        if (sw->ammo > 0 || (sw->flags & 1) || D_8005BD90[0] != 0) {
                            if (locked) {
                                Weapon_StopFiring(D_80058DCC[0]);
                            } else if (D_8005BD90[0] != 0 || pl->energy >= sw->energy) {
                                *(s32 *)((u8 *)pl + 0xA0) += 1;
                                sw->fireCharged(g_CurrentCamera->ship, sw, D_80058C9C.p->chargeB);
                                Mission_PostShipEvent(g_CurrentCamera->ship->info->id, 0x32, 0, 0, 0);
                                WeaponCharge_Stop(g_CurrentCamera->ship);
                                if (D_8005BD90[0] == 0) {
                                    Player_DrainWeaponEnergy(pl, sw->energy);
                                    pl->energyShown = pl->energy;
                                    sw->ammo--;
                                }
                            }
                            D_80058C9C.p->chargeB = 0;
                        }
                    } else if ((sw->ammo > 0 || (sw->flags & 1) || D_8005BD90[0] != 0) && !locked) {
                        if (sw->type != 0xD) {
                            *(s32 *)((u8 *)pl + 0xA0) += sw->shotCost;
                        }
                        sw->fire(g_CurrentCamera->ship, sw);
                        D_80058C9C.p->repeatB = 0;
                        if (D_8005BD90[0] == 0 && sw->ammo > 0 && !(sw->flags & 2)) {
                            sw->ammo--;
                        }
                    }
                } else if (pl->msgTimerB == 0) {
                    Msg_Push(D_8004F6EC, 0x1E, 0, -1, 0);
                    pl->msgTimerB = 0x5A;
                }
            }
        secondary_hold:
            pad = D_80058C9C.p;
            if ((pad->held & pl->btnSecondary) && sw->chargeMax != 0
                && (D_8005BD90[0] != 0 || pl->energy != 0) && sw->ammo != 0 && D_8005902C != 0) {
                if (!locked) {
                    if (pad->chargeB < sw->chargeMax && pad->chargeA == 0) {
                        pad->chargeB++;
                    }
                    if (pl->energy < sw->energy) {
                        Weapon_StopFiring(D_80058DCC[0]);
                    }
                    if (D_80058C9C.p->chargeB >= 11) {
                        sw->fireCharging(g_CurrentCamera->ship, sw, D_80058C9C.p->chargeB);
                        *(s32 *)((u8 *)pl + 0x12C) -= sw->energy;
                        if (D_80058C9C.p->chargeB >= sw->chargeMax) {
                            D_80058C9C.p->chargeB = sw->chargeMax;
                        }
                    }
                }
            } else {
                D_80058C9C.p->chargeB = 0;
            }
        }
    }
    if (pl->energyShown < 0) {
        pl->energyShown = 0;
    }
    if (*(s32 *)&D_80058C9C.p->chargeA != 0 && D_80058DCE == 0 && D_8011C36C == 0) {
        if (pl->chargeVoice == 0) {
            pl->chargeVoice = Snd_Play(0xD, 0xF);
        }
        pad2 = D_80058C9C.p;
        if (pad2->chargeA != 0) {
            pw = &D_8011A5E0[D_80058DCC[0]][pl->primary];
            ratio = (pad2->chargeA << 8) / pw->chargeMax;
            if (pad2->chargeA == pw->chargeMax) {
                goto full;
            }
        } else {
            sw = &D_8011AC28[D_80058DCC[0]][pl->secondary];
            ratio = (pad2->chargeB << 8) / sw->chargeMax;
            if (pad2->chargeB == sw->chargeMax) {
            full:
                if (pl->chargeFull == 0) {
                    Snd_Play(0x31, 0xF);
                    pl->chargeFull = 1;
                }
            }
        }
        Snd_SetPitch(pl->chargeVoice, 0, ratio);
        Snd_SetChannelVolume(pl->chargeVoice, 0, (ratio >> 1) & 0xFF);
    } else if (pl->chargeVoice != 0) {
        Snd_Stop(pl->chargeVoice);
        pl->chargeVoice = 0;
        pl->chargeFull = 0;
    }
}
