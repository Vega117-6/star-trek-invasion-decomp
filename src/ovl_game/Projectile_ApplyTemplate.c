#include "common.h"
/** Projectile_ApplyTemplate @ 0x800B3ADC (GAME.OVL) [confirmed]
 * Copies the descriptor from template[weapon*0x10+0xC] into +0x6C, the matrix into +0x18; for class 8 computes
 * the tail +0x74..+0x78 = Z column*descriptor[0]>>12 and ORs the flags into +8; with DAT_8005BF00 of the player
 * set and weapon 2 doubles +0x50/+0x52 and uses descriptor 80116C64; callers Carrier_Update and
 * SpawnFromTemplate.
 */

typedef struct Owner {
    u8 pad0[0xFC];
    s32 flags;
} Owner;

typedef struct Projectile {
    u8 pad0[2];
    u8 kind;
    u8 pad1[5];
    u16 flags;
    u8 pad2[0x0E];
    s32 matrix;
    s16 scaleA;
    u8 pad3[4];
    s16 scaleB;
    u8 pad4[4];
    s16 scaleC;
    u8 pad5[0x26];
    u16 sizeX;
    u16 sizeY;
    u8 pad6[0x18];
    s32 *scale;
    s32 pad7;
    s16 outX;
    s16 outY;
    s16 outZ;
} Projectile;

typedef struct TemplateEntry {
    s32 pad[3];
    s32 value;
} TemplateEntry;

extern void Math_CopyMatrixRot(s32 arg0, void *matrix);
extern s16 D_80058DCC;
extern u8 D_8005BF00[];
extern s32 *D_80116C64;

void Projectile_ApplyTemplate(Owner *owner, Projectile *proj, s32 arg2, s32 index, s32 flags, TemplateEntry *table) {
    s32 *temp_a0;

    proj->scale = (s32 *) table[index].value;
    Math_CopyMatrixRot(arg2, &proj->matrix);
    if (proj->kind == 8) {
        temp_a0 = proj->scale;
        proj->outX = (s16) ((s32) (proj->scaleA * *temp_a0) >> 12);
        proj->outY = (s16) ((s32) (proj->scaleB * *temp_a0) >> 12);
        proj->outZ = (s16) ((s32) (proj->scaleC * *temp_a0) >> 12);
    }
    proj->flags = (u16) (proj->flags | flags);
    if (owner->flags & 0x60000) {
        if (*(s32 *) (D_8005BF00 + D_80058DCC * 0x1C0) != 0) {
            if (index == 2) {
                *(u16 *)((u8 *)proj + 0x50) = (u16) (proj->sizeX * 2);
                *(u16 *)((u8 *)proj + 0x52) = (u16) (proj->sizeY * 2);
                proj->flags = (u16) (proj->flags | 4);
                proj->scale = D_80116C64;
            }
        }
    }
}
