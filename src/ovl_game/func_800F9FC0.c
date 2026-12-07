/** Fx_UpdateRiftEmitterMarker @ 0x800F9FC0 (GAME.OVL) [confirmed]
 * Callback +0x48 of the marker objects created by Fx_DrawRift: if the rift (+0xd0) is dead (+0xc==0) or the life
 * +0xb8 (150) reaches 0 it calls +0x4c (destruction). Otherwise it places the marker on hardpoint +0x54 of the
 * rift (Ship_GetHardpointPos + ApplyMatrixLV with rift matrix +0x10c + rift position), relative to the camera,
 * halves the offset while the components are <= (+0x58<<15), then brings it back to absolute: moves the beam
 * origin near the player so it is visible. Sole purpose: anchor for Beam_FireBolt/Beam_FireBetweenShips of
 * Fx_DrawRift.
 */
#include "common.h"

typedef struct Vec3 {
    s32 x, y, z;
} Vec3;

typedef struct Camera {
    u8 pad0[0x8];
    Vec3 pos;
} Camera;

typedef struct Owner {
    u8 pad0[0xC];
    s8 active;
    u8 pad1[0x7];
    Vec3 pos;
    u8 pad2[0x10C - 0x20];
    u8 matrix[0x20];
} Owner;

typedef struct Marker {
    u8 pad0[0x14];
    Vec3 pos;
    u8 pad1[0x4C - 0x20];
    void (*callback)(struct Marker *);
    u8 pad2[0x4];
    s32 hardpoint;
    s32 radius;
    u8 pad3[0xB8 - 0x5C];
    s32 life;
    u8 pad4[0xD0 - 0xBC];
    Owner *owner;
} Marker;

extern Camera *D_80058C98[];
#define g_CurrentCamera (D_80058C98[0])
extern void Ship_GetHardpointPos(Owner *, s32, Vec3 *);
extern void ApplyMatrixLV(void *, Vec3 *, Vec3 *);

void Fx_UpdateRiftEmitterMarker(Marker *m) {
    Owner *owner = m->owner;
    Vec3 *pos;
    s32 lim;
    s32 z;

    if (owner->active == 0) {
        m->callback(m);
        return;
    }
    pos = &m->pos;
    Ship_GetHardpointPos(owner, m->hardpoint, pos);
    ApplyMatrixLV(owner->matrix, pos, pos);
    m->pos.x += owner->pos.x;
    m->pos.y += owner->pos.y;
    m->pos.z += owner->pos.z;
    m->pos.x -= g_CurrentCamera->pos.x;
    m->pos.y -= g_CurrentCamera->pos.y;
    lim = m->radius;
    lim <<= 15;
    z = m->pos.z - g_CurrentCamera->pos.z;
    m->pos.z = z;
    if (lim >= m->pos.x) goto b4;
loop:
    m->pos.x >>= 1;
    z = m->pos.z >> 1;
    lim = m->radius << 15;
    m->pos.z = z;
    m->pos.y >>= 1;
    if (lim < m->pos.x) goto loop;
b4:
    if (lim < m->pos.y) goto loop;
    if (lim < z) goto loop;
    m->pos.x += g_CurrentCamera->pos.x;
    m->pos.y += g_CurrentCamera->pos.y;
    m->pos.z += g_CurrentCamera->pos.z;
    if (--m->life <= 0) {
        m->callback(m);
    }
}
