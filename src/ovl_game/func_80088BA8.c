/** Ship_UpdateBreakApartController @ 0x80088BA8 (GAME.OVL) [confirmed]
 * Read: at +0xb8==0 generates seams Fx_AddWreckSeam from the sides 8005ca10; then checks that the pieces (flag 4
 * node +0x34) are in state 3 and launches them with random speed*600 and Debris_UpdateDrift; uses
 * Ship_UpdateMotion.
 */
#include "common.h"

#define FIELD(p, t, o) (*(t *)((u8 *)(p) + (o)))

extern void Fx_AddWreckSeam(void *, void *, void *, void *);
extern void ApplyMatrix(void *, void *, s32 *);
extern s32 Math_RandRange(s32, s32);
extern void VectorNormal(void *, void *);
extern void Mem_Free(void *);
extern void Ship_UpdateMotion(void *);
extern void Debris_UpdateDrift(void *);
extern u8 D_8005C9B0[];

void Ship_UpdateBreakApartController(u8 *ship) {
    s32 tmp[3];
    u8 *entry;
    u8 *model;
    u8 *slot;
    u8 *node;
    s16 *seam;
    s16 i;
    s16 j;
    s16 k;
    s16 n;
    s16 allDone;
    u8 *first;

    entry = D_8005C9B0 + FIELD(ship, s16, 0x160) * 100;
    model = FIELD(ship, u8 *, 0x6C);
    if (FIELD(ship, s32, 0xB8) == 0) {
        for (i = 0; i < *FIELD(entry, s32 *, 0x60); i++) {
            seam = (s16 *)(FIELD(model, u8 *, 0x20) + i * 8);
            Fx_AddWreckSeam(FIELD(model + seam[0] * 4, void *, 0x24), FIELD(model + seam[1] * 4, void *, 0x24), seam,
                            FIELD(FIELD(entry, u8 *, 0x60), u8 *, 0xC) + seam[2] * 28);
        }
    } else {
        allDone = 1;
        j = 0;
        n = FIELD(entry, s16, 0x10);
        for (i = 0; i < n; i++) {
            if (FIELD(FIELD(entry, u8 *, 0x14) + i * 60, s32, 0x34) & 4) {
                first = FIELD(FIELD(model + j * 4, u8 *, 0x24), u8 *, 0x54);
                if (first != 0) {
                    node = first;
                    do {
                        if (*(s16 *)node != 3) {
                            allDone = 0;
                            node = FIELD(node, u8 *, 0x58);
                            continue;
                        }
                        node = FIELD(node, u8 *, 0x58);
                    } while (node != 0);
                }
                j++;
            }
        }
        j = 0;
        if (allDone) {
            for (i = 0; i < FIELD(entry, s16, 0x10); i++) {
                if (FIELD(FIELD(entry, u8 *, 0x14) + i * 60, s32, 0x34) & 4) {
                    slot = (u8 *)(j * 4 + (s32)model);
                    if (FIELD(FIELD(slot, u8 *, 0x24), void *, 0x48) != Debris_UpdateDrift) {
                        ApplyMatrix(FIELD(slot, u8 *, 0x24) + 0x10C, FIELD(slot, u8 *, 0x24) + 0xC4, tmp);
                        FIELD(FIELD(slot, u8 *, 0x24), s32, 0x58) = Math_RandRange(-300, 300);
                        FIELD(FIELD(slot, u8 *, 0x24), s32, 0x5C) = Math_RandRange(-300, 300);
                        FIELD(FIELD(slot, u8 *, 0x24), s32, 0x60) = Math_RandRange(-300, 300);
                        VectorNormal(FIELD(slot, u8 *, 0x24) + 0x58, FIELD(slot, u8 *, 0x24) + 0x58);
                        FIELD(FIELD(slot, u8 *, 0x24), s32, 0x58) = (((tmp[0] + FIELD(FIELD(slot, u8 *, 0x24), s32, 0x58)) >> 1) * 600) >> 12;
                        FIELD(FIELD(slot, u8 *, 0x24), s32, 0x5C) = (((tmp[1] + FIELD(FIELD(slot, u8 *, 0x24), s32, 0x5C)) >> 1) * 600) >> 12;
                        FIELD(FIELD(slot, u8 *, 0x24), s32, 0x60) = (((tmp[0] + FIELD(FIELD(slot, u8 *, 0x24), s32, 0x60)) >> 1) * 600) >> 12;
                        FIELD(FIELD(slot, u8 *, 0x24), s32, 0x58) += Math_RandRange(-10, 10);
                        FIELD(FIELD(slot, u8 *, 0x24), s32, 0x5C) += Math_RandRange(-10, 10);
                        FIELD(FIELD(slot, u8 *, 0x24), s32, 0x60) += Math_RandRange(-10, 10);
                        FIELD(FIELD(slot, u8 *, 0x24), void *, 0x48) = Debris_UpdateDrift;
                        FIELD(FIELD(slot, u8 *, 0x24), s32, 0xB8) = 0;
                        if (FIELD(ship, s32, 0xFC) & 0x800) {
                            FIELD(FIELD(slot, u8 *, 0x24), s32, 0x58) += (FIELD(ship, s16, 0xC4) * (FIELD(ship, s32, 0x8C) >> 8)) >> 12;
                            FIELD(FIELD(slot, u8 *, 0x24), s32, 0x5C) += (FIELD(ship, s16, 0xC6) * (FIELD(ship, s32, 0x8C) >> 8)) >> 12;
                            FIELD(FIELD(slot, u8 *, 0x24), s32, 0x60) += (FIELD(ship, s16, 0xC8) * (FIELD(ship, s32, 0x8C) >> 8)) >> 12;
                        }
                    }
                    for (k = 0; k < FIELD(FIELD(model + j * 4, u8 *, 0x24), s32, 0x64); k++) {
                        FIELD(FIELD(model + j * 4, u8 *, 0x24), s32 *, 0x6C)[k] = 1;
                    }
                    first = FIELD(FIELD(model + j * 4, u8 *, 0x24), u8 *, 0x54);
                    if (first != 0) {
                        node = first;
                        do {
                            *(s16 *)node = 5;
                            Mem_Free(FIELD(node, void *, 0x4C));
                            Mem_Free(FIELD(node, void *, 0x50));
                            Mem_Free(FIELD(node, void *, 0x54));
                            node = FIELD(node, u8 *, 0x58);
                        } while (node != 0);
                    }
                    j++;
                }
            }
            ((void (*)(void *))FIELD(ship, void *, 0x4C))(ship);
        }
    }
    FIELD(ship, s32, 0xB8) = FIELD(ship, s32, 0xB8) + 1;
    if (FIELD(ship, s32, 0xFC) & 0x800) {
        Ship_UpdateMotion(ship);
    }
}
