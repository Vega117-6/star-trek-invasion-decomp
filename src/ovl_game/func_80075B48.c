/** Pad_ApplyControlConfig @ 0x80075B48 (GAME.OVL) [confirmed]
 * Read: copies the key mapping 0x8004F4F4 + idx*0x1E into the player fields 0x8005BDE8.. (stride 0x1C0); called
 * by Pad_UpdateControlConfig and Player_InitStates.
 */
#include "common.h"

typedef struct PadCfgSrc {
    u16 v[15];
} PadCfgSrc;

typedef struct PadCfgDst {
    u16 v[12];
    u8 pad[16];
    u16 a;
    u16 b;
    u8 rest[0x40 - 0x2C];
} PadCfgDst;

extern PadCfgSrc D_8004F4F6[];
extern PadCfgDst D_8005BDE8[];

void Pad_ApplyControlConfig(s32 idx) {
    u16 first = D_8004F4F6[idx].v[0];
    D_8005BDE8[idx * 7].v[0] = first;
    D_8005BDE8[idx * 7].v[1] = D_8004F4F6[idx].v[1];
    D_8005BDE8[idx * 7].v[2] = D_8004F4F6[idx].v[2];
    D_8005BDE8[idx * 7].v[3] = D_8004F4F6[idx].v[3];
    D_8005BDE8[idx * 7].v[4] = D_8004F4F6[idx].v[4];
    D_8005BDE8[idx * 7].v[5] = D_8004F4F6[idx].v[5];
    D_8005BDE8[idx * 7].v[6] = D_8004F4F6[idx].v[6];
    D_8005BDE8[idx * 7].v[7] = D_8004F4F6[idx].v[7];
    D_8005BDE8[idx * 7].v[8] = D_8004F4F6[idx].v[8];
    D_8005BDE8[idx * 7].v[9] = D_8004F4F6[idx].v[9];
    D_8005BDE8[idx * 7].v[10] = D_8004F4F6[idx].v[10];
    D_8005BDE8[idx * 7].v[11] = D_8004F4F6[idx].v[11];
    D_8005BDE8[idx * 7].a = D_8004F4F6[idx].v[12];
    D_8005BDE8[idx * 7].b = D_8004F4F6[idx].v[13];
}
