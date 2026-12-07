/** Player_UpdateFlight @ 0x80077BA8 (GAME.OVL) [confirmed]
 * Mode 0 of state+0xC: reads input (Player_ReadFlightButtons), speed ext+0x2c toward max/min
 * (state+0x00/+0x04/+0x08), angular speeds ext+0x34/+0x38/+0x3c integrated into obj+0xE/+0x10/+0x12 (>>8);
 * double tap (<8 frames) activates maneuver slots +0xCC/+0xE0/+0xF4/+0x108 with events 0x16/0x14/0x13/0x15,
 * L1+R1 = Player_StartEvasiveAction (event 0x18); strings 'SPEEDUP OFF' and 'POWER PHASER OFF'.
 */
#include "common.h"

typedef struct {
    s32 pad0[0x2C / 4];
    s32 speed;
    s32 pad30;
    s32 rate[3];
    u8 pad40[0x50 - 0x40];
    s32 id;
} ShipSub;

typedef struct {
    ShipSub *sub;
    u8 pad4[0xE - 4];
    s16 yaw;
    s16 pitch;
    s16 roll;
    u8 pad14[0xFC - 0x14];
    s32 flags;
    u8 pad100[0x162 - 0x100];
    s16 boost;
} Ship;

typedef struct {
    s16 active;
    s16 enabled;
    u16 value;
    u16 step;
    u16 decay;
    u16 hold;
    s16 limit;
    s16 state;
    s16 drain;
    s16 pad12;
} Maneuver;

typedef struct {
    u8 pad0[0x1A];
    u8 type;
} ShipDef;

typedef struct {
    ShipDef *def;
    u8 pad4[0x50 - 4];
    ShipDef *def2;
} TargetObj;

typedef struct {
    struct {
        u8 pad0[0x50];
        ShipDef *def;
    } *obj;
    u8 pad4[0xC - 4];
    s8 alive;
} TargetRef;

typedef struct {
    u8 pad0[0x18];
    TargetRef *ref;
    u8 pad1C[0x5C - 0x1C];
    s16 docked;
} Linked;

typedef struct {
    s32 x, y, z;
    u8 padC[0x10 - 0xC];
    s16 scaleYaw;
    s16 scalePitch;
    s16 scaleRoll;
    u8 pad16[0x44 - 0x16];
    s16 mask;
    u8 pad46[0x58 - 0x46];
    s16 bank;
    u8 pad5A[0x5C - 0x5A];
    s16 tilt;
    s16 tiltStep;
    s16 swing;
    s16 swingStep;
    s16 yawExtra;
    u8 pad66[0x6C - 0x66];
    s16 yawRef;
    s16 yawOut;
    s16 yawOutStep;
    s16 yawAcc;
    u16 yawDecay;
    s16 pitchRef;
    s16 pitchOut;
    s16 pitchOutStep;
    s16 pitchAcc;
    u16 pitchDecay;
    s16 bankTarget;
    s16 bankStep;
    u8 pad84[0xB4 - 0x84];
    s16 burst;
    s16 player;
    s16 kYaw, kPitch, kRoll;
    s16 kYawStep, kPitchStep, kRollStep;
    s16 kYawDecay, kPitchDecay, kRollDecay;
    u8 padCA[0xCC - 0xCA];
    Maneuver man[4];
} PlayerCtlDummy;

typedef struct {
    s32 x, y, z;
    u8 padC[0x10 - 0xC];
    s16 scaleYaw;
    s16 scalePitch;
    s16 scaleRoll;
    u8 pad16[0x44 - 0x16];
    s16 mask;
    u8 pad46[0x58 - 0x46];
    s16 bank;
    u8 pad5A[0x5C - 0x5A];
    s16 tilt;
    s16 tiltStep;
    s16 swing;
    s16 swingStep;
    s16 yawExtra;
    u8 pad66[0x6C - 0x66];
    s16 yawRef;
    s16 yawOut;
    s16 yawOutStep;
    s16 yawAcc;
    u16 yawDecay;
    s16 pitchRef;
    s16 pitchOut;
    s16 pitchOutStep;
    s16 pitchAcc;
    u16 pitchDecay;
    s16 bankTarget;
    s16 bankStep;
    u8 pad84[0xB4 - 0x84];
    s16 burst;
    s16 player;
    s16 kYaw, kPitch, kRoll;
    s16 kYawStep, kPitchStep, kRollStep;
    s16 kYawDecay, kPitchDecay, kRollDecay;
    u8 padCA[0xCC - 0xCA];
    Maneuver man[4];
    s16 pad11C_;
    s16 pad11E_;
    u8 pad120[0x124 - 0x120];
    s32 energy;
    u8 pad128[0x140 - 0x128];
    s32 lastPress[4];
    Linked *link;
    s32 msgTimer;
    s32 msgTimer2;
} PlayerCtl;

typedef struct {
    s32 held;
    s32 unk4;
    s32 pressed;
    s32 unkC;
} PadState;

typedef struct {
    u8 b0, b1, b2, b3;
    u8 yawAssist, yawAssist2, pitchAssist, pitchAssist2;
    u8 rollAssist, rollAssist2, speedAssist, speedAssist2;
} FlightCfg;

typedef struct {
    u8 pad0[4];
    struct {
        u8 pad0[0x100];
        s32 flags;
    } *view;
    u8 pad8[0x98 - 8];
    s16 mode;
    s16 lock;
} Camera;

typedef struct {
    u8 pad0[0x678];
    s32 kind;
} Mission;

typedef struct {
    u8 pad0[0x32];
    s16 agility;
    u8 pad34[0x44 - 0x34];
} ShipType;

typedef struct {
    s16 busy;
    u8 pad2[0xC8 - 2];
} Slot;

typedef struct {
    s16 sel;
    u8 pad2[0x4C - 2];
    s16 flag[4];
} CamSel;

s32 Math_ApproachZero(s32 v, s32 step);
s32 Math_ApproachClamped(s32 v, s32 target, s32 step);
void Player_ReadFlightButtons(PlayerCtl *p);
void Player_UpdateManeuverSlot(Maneuver *m, PlayerCtl *p, s32 restart);
void Player_PlayNoEnergySound(void);
void Hud_ShowMessage(char *msg, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
void Mission_PostShipEvent(s32 id, s32 ev, s32 a, s32 b, s32 c);
void Beam_KillByOwner(Ship *ship);
void Player_StartEvasiveAction(PlayerCtl *p, s32 a);

extern char *D_8004F854;
extern char *D_8004F858;
extern s32 g_RandomSeed;
extern s32 g_FrameCounter;
extern Camera *g_CurrentCamera;
extern PadState *D_80058C9C;
extern s32 D_80058CC0;
extern s16 D_80058DCC[];
extern s16 D_80058DE2[];
extern s16 D_80058DFE[];
extern s16 D_8005BD2C[];
extern FlightCfg D_8005C2E8[];
extern Mission *D_80117144;
extern s16 D_8011A5C0;
extern s16 D_8011A5D8;
extern s16 D_8011AB80;
extern s16 D_8011AB90;
extern s16 D_8011AC10;
extern s16 D_8011AC12;
extern s16 D_8011AC14;
extern s16 D_8011AC24;
extern s16 D_8011AC26;
extern s16 D_8011B3E4;
extern s16 D_8011B3F8;
extern s16 D_8011B3FA;
extern s16 D_8011B3FC;
extern s16 D_8011B3FE;
extern s16 D_8011B400;
extern s16 D_8011B402;
extern ShipType *g_ShipTypes;
extern Slot D_8011E22C[];
extern u8 D_8011FC98;
extern s32 D_8011FD98;

void Player_UpdateFlight(Ship *ship, PlayerCtl *ctl) {
    s32 kYaw;
    s32 kPitch;
    s32 kRoll;
    s32 kYawDecay;
    s32 kPitchDecay;
    s32 kRollDecay;
    s16 blocked;
    s16 noBoost;
    s32 speedGoal;
    s32 speedMin;
    s32 speedStep;
    s32 yawRate;
    s32 pitchRate;
    s32 rollRate;
    s32 yawExtra;
    s32 scale;
    s32 agility;
    ShipType *st;
    s32 turn;
    s32 lim;
    s32 v;
    s32 restart;
    s32 active;
    s32 bank;
    FlightCfg *cfg;
    Linked *link;
    TargetRef *ref;
    ShipDef *def;
    PadState *pad;
    s32 held;
    char **msg1;
    char **msg2;

    blocked = 0;
    noBoost = 0;
    if ((ship->flags & 0x1000) || D_80058DFE[1] != 0 || (g_CurrentCamera->view->flags & 0x10000)) {
        blocked = 1;
    }
    if (ctl->link->docked != 0 || (D_80058DE2[1] != 0 && D_80117144->kind != 1)) {
        noBoost = 1;
    }
    if (D_80058DE2[1] != 0 && D_80117144->kind != 1 && D_80117144->kind != 2) {
        bank = -0x113;
    } else {
        bank = -0x226;
        v = 0;
    }
    *(volatile s16 *)&ctl->man[2].limit = bank;
    *(s32 *)&ctl->pad11C_ = 0;
    if (g_CurrentCamera->mode == 2) {
        return;
    }
    if (D_80058DE2[1] != 0) {
        v = D_80117144->kind;
        if (v != 1) {
            if (v != 7) {
                speedGoal = ctl->x * 4 + (ctl->x >> 1);
                speedMin = ctl->y * 4;
                D_8011FD98 = speedGoal;
                speedStep = ctl->z * 4 + (ctl->z >> 1);
                goto speedDone;
            }
        }
    }
    if (D_80058DE2[1] != 0 && D_80117144->kind == 7) {
        speedGoal = ctl->x * 8;
        speedMin = ctl->y * 4;
        D_8011FD98 = speedGoal;
        speedStep = ctl->z * 8;
    } else if (ctl->burst != 0) {
        speedMin = ctl->y;
        ctl->burst--;
        speedGoal = ctl->x * 4;
        speedStep = ctl->z * 4;
    } else {
        speedGoal = ctl->x;
        speedMin = ctl->y;
        speedStep = ctl->z;
    }
speedDone:
    kYaw = ctl->kYawStep * ctl->scalePitch >> 8;
    kPitch = ctl->kPitchStep * ctl->scalePitch >> 8;
    kRoll = ctl->kRollStep * ctl->scalePitch >> 8;
    kYawDecay = ctl->kYawDecay * ctl->scaleRoll >> 8;
    kPitchDecay = ctl->kPitchDecay * ctl->scaleRoll >> 8;
    kRollDecay = ctl->kRollDecay * ctl->scaleRoll >> 8;
    Player_ReadFlightButtons(ctl);
    yawRate = ctl->kYaw * ctl->scaleYaw >> 8;
    pitchRate = ctl->kPitch * ctl->scaleYaw >> 8;
    yawExtra = ctl->yawExtra;
    rollRate = ctl->kRoll * ctl->scaleYaw >> 8;
    cfg = &D_8005C2E8[D_80058DCC[0]];
    switch (D_8005BD2C[D_80058DCC[0]]) {
    case 3:
    case 5:
        if (D_8011AC14 == 0) {
            if ((scale = cfg->yawAssist) != 0) {
                yawRate = yawRate * scale >> 7;
                yawExtra = yawExtra * scale >> 7;
                kYaw = kYaw * scale >> 7;
            }
            if ((scale = cfg->yawAssist2) != 0) {
                yawRate = yawRate * scale >> 7;
                yawExtra = yawExtra * scale >> 7;
                kYaw = kYaw * scale >> 7;
            }
        }
        if (D_8011AC10 == 0) {
            if ((scale = cfg->pitchAssist) != 0) {
                pitchRate = pitchRate * scale >> 7;
                kPitch = kPitch * scale >> 7;
            }
            if ((scale = cfg->pitchAssist2) != 0) {
                pitchRate = pitchRate * scale >> 7;
                kPitch = kPitch * scale >> 7;
            }
        }
        break;
    case 4:
        if (D_8011AC14 == 0) {
            if ((scale = cfg->yawAssist) != 0) {
                yawRate = yawRate * scale >> 7;
                yawExtra = yawExtra * scale >> 7;
                kYaw = kYaw * scale >> 7;
            }
            if ((scale = cfg->yawAssist2) != 0) {
                yawRate = yawRate * scale >> 7;
                yawExtra = yawExtra * scale >> 7;
                kYaw = kYaw * scale >> 7;
            }
            if ((scale = cfg->rollAssist) != 0) {
                rollRate = rollRate * scale >> 7;
                kRoll = kRoll * scale >> 7;
            }
            if ((scale = cfg->rollAssist2) != 0) {
                rollRate = rollRate * scale >> 7;
                kRoll = kRoll * scale >> 7;
            }
        }
        if (D_8011AC10 == 0) {
            if ((scale = cfg->pitchAssist) != 0) {
                pitchRate = pitchRate * scale >> 7;
            }
            if ((scale = cfg->pitchAssist2) != 0) {
                pitchRate = pitchRate * scale >> 7;
            }
            if ((scale = cfg->speedAssist) != 0) {
                speedGoal = speedGoal * scale >> 7;
            } else if ((scale = cfg->speedAssist2) != 0) {
                speedGoal = speedGoal * scale >> 7;
                speedMin = speedMin * scale >> 7;
            } else {
                speedGoal = 0;
                speedMin = 0;
            }
        }
        break;
    }
    link = ctl->link;
    if (link->docked != 0 && (ref = link->ref) != NULL && ref->alive != 0 && ref->obj != NULL &&
        (def = ref->obj->def) != NULL && (st = &g_ShipTypes[held = def->type], (agility = st->agility) != 0)) {
        turn = agility * 5 >> 2;
        speedGoal = speedGoal * agility / 100;
        yawRate = yawRate * turn / 100;
        pitchRate = pitchRate * turn / 100;
        rollRate = rollRate * turn / 100;
    }
    if (D_8011B3FE != 0 && D_8011B3E4 != 0) {
        yawRate = yawRate * 3 >> 1;
        D_8011B3E4 = 0;
        D_8011B3FC = 0;
        ctl->bank = Math_ApproachClamped(ctl->bank, -ctl->bankTarget, -ctl->bankStep);
    } else if (D_8011A5C0 != 0 && D_8011B3FC != 0) {
        D_8011B3E4 = 0;
        D_8011B3FC = 0;
        yawRate = yawRate * 3 >> 1;
        ctl->bank = Math_ApproachClamped(ctl->bank, ctl->bankTarget, ctl->bankStep);
    } else {
        ctl->bank = Math_ApproachZero(ctl->bank, ctl->bankStep);
    }
    msg1 = &D_8004F854;
    msg2 = &D_8004F858;
    if (ctl->msgTimer != 0) {
        ctl->msgTimer--;
        speedGoal += ctl->x * 2;
        if (ctl->msgTimer == 0 && D_80058CC0 == 0) {
            Hud_ShowMessage(*msg1, 0, 1, 0x1E, 0x96, 1, D_80058DCC[0]);
        }
    }
    if (ctl->msgTimer2 != 0) {
        ctl->msgTimer2--;
        if (ctl->msgTimer2 == 0 && D_80058CC0 == 0) {
            Hud_ShowMessage(*msg2, 0, 1, 0x1E, 0x96, 1, D_80058DCC[0]);
        }
    }
    if (!(ship->flags & 0x1000)) {
        v = ship->sub->speed;
        if (speedGoal < v) {
            ship->sub->speed = v - speedStep;
            if (ship->sub->speed < speedGoal) {
                ship->sub->speed = speedGoal;
            }
        } else if (D_8011AB90 != 0) {
            if (v < speedGoal) {
                ship->sub->speed = v + speedStep;
            }
            if (D_8011A5D8 != 0) {
              if (blocked == 0) {
                if (noBoost == 0) {
                if (g_FrameCounter - ctl->lastPress[0] < 8) {
                    if (ctl->energy > 0) {
                        ctl->man[0].state = 0;
                        Beam_KillByOwner(ship);
                        if (ctl->man[0].active == 0) {
                            ctl->man[0].active = 1;
                            ctl->man[0].value = 0;
                        }
                        Mission_PostShipEvent(ship->sub->id, 0x16, 0, 0, 0);
                    } else {
                        Player_PlayNoEnergySound();
                    }
                }
                ctl->lastPress[0] = g_FrameCounter;
                }
              }
            }
        }
    }
    if (ctl->man[0].active != 0) {
        restart = 0;
        if (ctl->man[0].enabled != 0 && D_8011AB90 != 0 && ctl->energy != 0) {
            restart = 1;
            if (D_8005BD2C[D_80058DCC[0]] == 4) {
                restart = D_8005C2E8[D_80058DCC[0]].b3 != 0;
            }
        }
        Player_UpdateManeuverSlot(&ctl->man[0], ctl, restart);
    }
    if (D_8011AC12 != 0 && !(ship->flags & 0x1000)) {
        if (ship->sub->speed != 0 || D_8005BD2C[D_80058DCC[0]] == 4 || D_8011AB80 != 0) {
            if (ship->sub->speed > 0) {
                ship->sub->speed -= speedStep;
                if (ship->sub->speed <= 0) {
                    ship->sub->speed = 0;
                }
            } else {
                ship->sub->speed -= speedStep;
                if (ship->sub->speed < speedMin) {
                    ship->sub->speed = speedMin;
                }
            }
            if (D_8011AB80 != 0) {
              if (blocked == 0) {
                if (noBoost == 0) {
                if (g_FrameCounter - ctl->lastPress[1] < 8) {
                    if (ctl->energy > 0) {
                        if (D_8005BD2C[D_80058DCC[0]] != 4 && ship->sub->speed > 0 && ctl->man[1].active == 0) {
                            ctl->man[1].active = 1;
                            ctl->man[1].state = 3;
                            ctl->man[1].value = 0;
                        } else {
                            ctl->man[1].state = 0;
                            Beam_KillByOwner(ship);
                            if (ctl->man[1].active == 0) {
                                ctl->man[1].active = 1;
                                ctl->man[1].value = ship->sub->speed >> 8;
                                ship->sub->speed = 0;
                            }
                        }
                        Mission_PostShipEvent(ship->sub->id, 0x14, 0, 0, 0);
                    } else {
                        Player_PlayNoEnergySound();
                    }
                }
                ctl->lastPress[1] = g_FrameCounter;
                }
              }
            }
        }
    } else if (D_8005BD2C[D_80058DCC[0]] == 4) {
        v = ship->sub->speed;
        if (v < speedMin) {
            ship->sub->speed = v + speedStep;
            if (speedMin < ship->sub->speed) {
                ship->sub->speed = speedMin;
            }
        }
    }
    if (ctl->man[1].active != 0) {
        if (ctl->man[1].state == 3) {
            ship->sub->speed = ship->sub->speed >> 8;
            if (ship->sub->speed < 11) {
                ship->sub->speed = 0;
                if (D_8011AC12 != 0) {
                    ctl->man[1].state = 4;
                    ctl->man[1].value = 3;
                } else {
                    ctl->man[1].active = 0;
                }
            }
        } else if (ctl->man[1].state == 4) {
            if ((s16)--ctl->man[1].value <= 0) {
                if (D_8011AC12 != 0) {
                    ctl->man[1].state = 0;
                    Beam_KillByOwner(ship);
                    ctl->man[1].value = 0;
                } else {
                    ctl->man[1].active = 0;
                }
            }
        } else {
            restart = 0;
            if (ctl->man[1].enabled != 0 && D_8011AC12 != 0 && ctl->energy != 0) {
                restart = 1;
                if (D_8005BD2C[D_80058DCC[0]] == 4) {
                    restart = D_8005C2E8[D_80058DCC[0]].b3 != 0;
                }
            }
            Player_UpdateManeuverSlot(&ctl->man[1], ctl, restart);
        }
    }
    if (D_8011FC98 != 0) {
        g_RandomSeed = (-g_RandomSeed >> 3) ^ (g_RandomSeed << 5);
        if (g_RandomSeed & 1) {
            D_8011AC24 = 0;
            D_8011B400 = 0;
            D_8011B3FE = 0;
            D_8011A5C0 = 0;
            D_8011B3E4 = 0;
            D_8011B3FC = 0;
            D_8011AC26 = 0;
            D_8011B3F8 = 0;
            D_8011B3FA = 0;
            D_8011B402 = 0;
        }
    }
    lim = 0;
    if (speedGoal != 0) {
        lim = __builtin_abs(ctl->pitchRef * ship->sub->speed / speedGoal);
    }
    if (lim < ctl->pitchOut) {
        ctl->pitchOut -= ctl->pitchDecay * 8;
        if (ctl->pitchOut < lim) {
            ctl->pitchOut = lim;
        }
    }
    if (ctl->pitchOut < -lim) {
        ctl->pitchOut += ctl->pitchDecay * 8;
        if (-lim < ctl->pitchOut) {
            ctl->pitchOut = -lim;
        }
    }
    active = 0;
    if (!(D_80058C9C->held & ctl->mask)) {
        if (D_8011AC24 != 0) {
            ship->sub->rate[1] = Math_ApproachClamped(ship->sub->rate[1], -pitchRate, -kPitch);
            ctl->pitchAcc = Math_ApproachClamped(ctl->pitchAcc, ctl->pitchOutStep, 1);
            ctl->pitchOut = Math_ApproachClamped(ctl->pitchOut, lim, ctl->pitchAcc);
            active = 1;
        }
        if (D_8011B400 != 0) {
            ship->sub->rate[1] = Math_ApproachClamped(ship->sub->rate[1], pitchRate, kPitch);
            ctl->pitchAcc = Math_ApproachClamped(ctl->pitchAcc, ctl->pitchOutStep, 1);
            ctl->pitchOut = Math_ApproachClamped(ctl->pitchOut, -lim, -ctl->pitchAcc);
            active = 1;
        }
    }
    if (!active) {
        if (ship->sub->rate[1] != 0) {
            ship->sub->rate[1] = Math_ApproachZero(ship->sub->rate[1], kPitchDecay);
        }
        if (ctl->pitchOut != 0) {
            ctl->pitchOut = Math_ApproachZero(ctl->pitchOut, (s16)ctl->pitchDecay);
        }
        if (ctl->pitchAcc != 0) {
            ctl->pitchAcc = Math_ApproachZero(ctl->pitchAcc, 1);
        }
        if (ctl->tilt != 0) {
            ctl->tilt = Math_ApproachZero(ctl->tilt, ctl->tiltStep);
        }
    }
    active = 0;
    if (ctl->man[2].active == 0 && D_8011B3E4 != 0 && ship->sub->rate[2] >= -rollRate) {
        ship->sub->rate[2] = Math_ApproachClamped(ship->sub->rate[2], -rollRate, -kRoll);
        active = 1;
    }
    if (ctl->man[3].active == 0 && D_8011B3FC != 0 && ship->sub->rate[2] <= rollRate) {
        ship->sub->rate[2] = Math_ApproachClamped(ship->sub->rate[2], rollRate, kRoll);
        active = 1;
    }
    if (ship->sub->rate[2] != 0) {
        if (!active) {
            ship->sub->rate[2] = Math_ApproachZero(ship->sub->rate[2], kRollDecay);
        }
    }
    if (blocked == 0 && D_8011AC26 != 0 && ctl->man[3].active == 0) {
        if (g_FrameCounter - ctl->lastPress[2] < 8) {
            if (ctl->energy != 0) {
                ctl->man[2].state = 0;
                if (ctl->man[2].active == 0) {
                    ctl->man[2].active = 1;
                    ctl->man[2].value = 0;
                    Mission_PostShipEvent(ship->sub->id, 0x13, 0, 0, 0);
                }
            } else {
                Player_PlayNoEnergySound();
            }
        }
        ctl->lastPress[2] = g_FrameCounter;
    }
    if (blocked == 0 && D_8011B3F8 != 0 && ctl->man[2].active == 0) {
        if (g_FrameCounter - ctl->lastPress[3] < 8) {
            if (ctl->energy != 0) {
                ctl->man[3].state = 0;
                if (ctl->man[3].active == 0) {
                    ctl->man[3].active = 1;
                    ctl->man[3].value = 0;
                    Mission_PostShipEvent(ship->sub->id, 0x15, 0, 0, 0);
                }
            } else {
                Player_PlayNoEnergySound();
            }
        }
        ctl->lastPress[3] = g_FrameCounter;
    }
    if (ctl->man[2].active != 0) {
        restart = 0;
        if (ctl->man[2].enabled != 0 && D_8011B3FA != 0) {
            restart = ctl->energy != 0;
        }
        Player_UpdateManeuverSlot(&ctl->man[2], ctl, restart);
    }
    if (ctl->man[3].active != 0) {
        restart = 0;
        if (ctl->man[3].enabled != 0 && D_8011B402 != 0) {
            restart = ctl->energy != 0;
        }
        Player_UpdateManeuverSlot(&ctl->man[3], ctl, restart);
    }
    lim = 0;
    if (speedGoal != 0) {
        lim = __builtin_abs(ctl->yawRef * ship->sub->speed / speedGoal);
    }
    if (lim < ctl->yawOut) {
        ctl->yawOut -= ctl->yawDecay * 8;
        if (ctl->yawOut < lim) {
            ctl->yawOut = lim;
        }
    }
    if (ctl->yawOut < -lim) {
        ctl->yawOut += ctl->yawDecay * 8;
        if (-lim < ctl->yawOut) {
            ctl->yawOut = -lim;
        }
    }
    active = 0;
    if (!(D_80058C9C->held & ctl->mask)) {
        if (D_8011B3FE != 0) {
            ship->sub->rate[0] = Math_ApproachClamped(ship->sub->rate[0], -yawRate, -kYaw);
            ctl->swing = Math_ApproachClamped(ctl->swing, -yawExtra, -ctl->swingStep);
            ctl->yawAcc = Math_ApproachClamped(ctl->yawAcc, ctl->yawOutStep, 1);
            ctl->yawOut = Math_ApproachClamped(ctl->yawOut, lim, ctl->yawAcc);
            active = 1;
        }
        if (D_8011A5C0 != 0) {
            ship->sub->rate[0] = Math_ApproachClamped(ship->sub->rate[0], yawRate, kYaw);
            ctl->swing = Math_ApproachClamped(ctl->swing, yawExtra, ctl->swingStep);
            ctl->yawAcc = Math_ApproachClamped(ctl->yawAcc, ctl->yawOutStep, 1);
            ctl->yawOut = Math_ApproachClamped(ctl->yawOut, -lim, -ctl->yawAcc);
            active = 1;
        }
    }
    if (!active) {
        if (ship->sub->rate[0] != 0) {
            ship->sub->rate[0] = Math_ApproachZero(ship->sub->rate[0], kYawDecay);
        }
        if (ctl->yawOut != 0) {
            ctl->yawOut = Math_ApproachZero(ctl->yawOut, (s16)ctl->yawDecay);
        }
        if (ctl->swing != 0) {
            ctl->swing = Math_ApproachZero(ctl->swing, ctl->swingStep);
        }
        if (ctl->yawAcc != 0) {
            ctl->yawAcc = Math_ApproachZero(ctl->yawAcc, 1);
        }
    }
    if (g_CurrentCamera->lock == 0 && ((D_80058C9C->pressed | D_80058C9C->unkC) & 0xC00) == 0xC00 &&
        !(D_80058C9C->held & 0x300) && (D_80058DE2[1] == 0 || D_80117144->kind == 1) &&
        D_8011E22C[ctl->player].busy == 0 && *(s32 *)&ctl->pad11C_ == 0 && D_8011FC98 == 0 &&
        !(ship->flags & 0x1000)) {
        Player_StartEvasiveAction(ctl, 0);
        Mission_PostShipEvent(ship->sub->id, 0x18, 0, 0, 0);
    }
    pad = D_80058C9C;
    held = pad->pressed;
    if (((held & 0x2000) && (pad->held & 0x1000)) || ((pad->held & 0x2000) && (held & 0x1000))) {
        D_80058DCC[D_80058DCC[0] + 0x26] ^= 1;
    }
    ship->yaw += ship->sub->rate[0] >> 8;
    ship->pitch += ship->sub->rate[1] >> 8;
    ship->roll += ship->sub->rate[2] >> 8;
    if (ship->boost >= 6) {
        ship->boost = 5;
    }
}
