/** Ship_UpdateHullEmitters @ 0x800AAEA8 (GAME.OVL) [confirmed]
 * Read: walks the list (*ship)+0x9c (next +0x48), timer +0x34, computes points with matrix +0x10c and LFSR noise
 * 8005695c, type +0x18 0/2 sparks (SparkBurst or SparkJet if +0x24), type 1/2 smoke 0x114181; caller
 * Player_Update.
 */
#include "common.h"

typedef struct Owner {
    s32 pad0[5];
    s32 posX;
    s32 posY;
    s32 posZ;
    u8 pad20[0xEC];
    s32 matrix[1];
} Owner;

typedef struct Emitter {
    Owner *owner;
    s32 pad4;
    s32 localPos[3];
    s32 pad14;
    s32 type;
    s32 count;
    s32 dirParam;
    s32 flag;
    s32 reset;
    s32 blockCounter;
    s32 burstArg;
    s32 timer;
    s32 offset[3];
    s32 pad44;
    struct Emitter *next;
} Emitter;

typedef struct Hull {
    u8 pad[0x9C];
    Emitter *emitters;
} Hull;

typedef struct Ship {
    Hull *hull;
    u8 pad[0x138];
    s32 range;
} Ship;

extern s32 D_8005695C;

void ApplyMatrixLV(void *mat, void *in, void *out);
void Fx_SpawnSparkBurst(void *pos, s32 n, s32 a, s32 color, s32 b);
void Fx_SpawnSparkJet(void *pos, void *dir, s32 n, s32 a, s32 color, s32 b, s32 c);
void Fx_SpawnParticlesRandom(void *pos, s32 color, s32 n, s32 a, s32 b);
void Fx_SpawnParticlesDir(void *pos, void *dir, s32 color, s32 n, s32 a);

void Ship_UpdateHullEmitters(Ship *ship) {
    Emitter *e;
    s32 dir[3];
    s32 pos[3];
    s32 n;
    s32 x, y, z;

    for (e = ship->hull->emitters; e != 0; e = e->next) {
        if (--e->timer <= 0) {
            e->timer = 0;
            ApplyMatrixLV(&e->owner->matrix, &e->offset, dir);
            x = dir[0] - 0x80;
            y = dir[1] - 0x80;
            z = dir[2] - 0x80;
            D_8005695C = (-D_8005695C >> 3) ^ (D_8005695C << 5);
            dir[0] = x + (D_8005695C & 0xFF);
            D_8005695C = (-D_8005695C >> 3) ^ (D_8005695C << 5);
            dir[1] = y + (D_8005695C & 0xFF);
            D_8005695C = (-D_8005695C >> 3) ^ (D_8005695C << 5);
            dir[2] = z + (D_8005695C & 0xFF);
            ApplyMatrixLV(&e->owner->matrix, &e->localPos, pos);
            pos[0] += e->owner->posX;
            pos[1] += e->owner->posY;
            pos[2] += e->owner->posZ;
            n = 2;
            if (ship->range > 100000) {
                n = 1;
            }
            switch (e->type) {
            case 0:
            case 2:
                if (e->flag == 0) {
                    Fx_SpawnSparkBurst(pos, n, e->count, 0xC0C0, e->burstArg);
                } else {
                    Fx_SpawnSparkJet(pos, dir, n, e->count, 0xC0C0, e->burstArg, e->flag);
                }
                break;
            }
            if (e->type == 1 || e->type == 2) {
                if (e->flag == 0) {
                    Fx_SpawnParticlesRandom(pos, 0x114181, n, 0x14, 0x186);
                } else {
                    dir[0] >>= 1;
                    dir[1] >>= 1;
                    dir[2] >>= 1;
                    Fx_SpawnParticlesDir(pos, dir, 0x114181, n, e->dirParam);
                }
            }
            if (e->blockCounter != 0) {
                if (--e->blockCounter <= 0) {
                    e->timer = 0x62E080;
                }
            }
            D_8005695C = (-D_8005695C >> 3) ^ (D_8005695C << 5);
            e->timer += e->reset + (D_8005695C & 1);
        }
    }
}
