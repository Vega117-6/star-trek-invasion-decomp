#include "common.h"
/** Pad_DecodeAnalog @ 0x80037C48 (SLUS_009.24) [confirmed]
 * Read: decodes the axes of an analog pad (type 7) into directional bytes with a dead zone. Only caller:
 * Pad_Read.
 */

typedef struct PadOut {
    u8 flag0;
    u8 bit1;
    u8 flag2;
    u8 bit3;
    u8 lx_neg;
    u8 lx_pos;
    u8 ly_neg;
    u8 ly_pos;
    u8 rx_neg;
    u8 rx_pos;
    u8 ry_neg;
    u8 ry_pos;
} PadOut;

u8 D_80056A7B;
u8 D_80056A7C;
u8 D_80056A7D;
u8 D_80056A7E;
s32 D_80056BA4;
s32 D_80056BA8;
s32 D_80056BC0;
s32 D_80056BC4;
extern PadOut D_8005C2E8;
extern PadOut D_8005C2F4;
extern u8 D_80066938[];
extern u8 D_80066960[];

void Pad_DecodeAnalog(u8 *pad) {
    u32 buttons;
    u8 lxn, lxp, lyn, lyp, rxn, rxp, ryn, ryp;
    u32 t;
    u8 b;
    PadOut *out;
    u32 h;

    buttons = 0;
    lxn = 0;
    lxp = 0;
    lyn = 0;
    lyp = 0;
    rxn = 0;
    rxp = 0;
    ryn = 0;
    ryp = 0;
    out = 0;
    if (pad[6] != D_80056A7B || pad[7] != D_80056A7C) {
        D_80056A7B = pad[6];
        D_80056A7C = pad[7];
    }
    if (pad[4] != D_80056A7D || pad[5] != D_80056A7E) {
        D_80056A7D = pad[4];
        D_80056A7E = pad[5];
    }

#define DECODE(src, neg, pos)     b = src; if (b < 0x80) {         neg = ~b - 0x80;         if (neg < 0x20) { neg = 0; } else { neg = ((neg - 0x1F) * 0xA9) >> 7; }     } else {         pos = b - 0x80;         if (pos < 0x20) { pos = 0; } else { pos = ((pos - 0x1F) * 0xA9) >> 7; }     }
    DECODE(D_80056A7B, lxn, lxp)
    DECODE(D_80056A7C, lyn, lyp)
    DECODE(D_80056A7D, rxn, rxp)
    DECODE(D_80056A7E, ryn, ryp)

    h = *(u16 *)(pad + 2);
    if (!(h & 0x8000)) buttons |= 0x8000;
    if (!(h & 0x1000)) buttons |= 0x1000;
    if (!(h & 0x4000)) buttons |= 0x4000;
    if (!(h & 0x2000)) buttons |= 0x2000;
    if (!(h & 0x10)) buttons |= 0x10;
    if (!(h & 0x40)) buttons |= 0x40;
    if (!(h & 0x80)) buttons |= 0x80;
    if (!(h & 0x20)) buttons |= 0x20;
    if (!(h & 0x400)) buttons |= 0x400;
    if (!(h & 0x800)) buttons |= 0x800;
    h = *(u16 *)(pad + 2);
    if (!(h & 0x100)) buttons |= 0x100;
    if (!(h & 0x200)) buttons |= 0x200;
    if (!(h & 1)) buttons |= 1;
    if (!(h & 8)) buttons |= 8;
    if (!(h & 2)) buttons |= 2;
    if (!(h & 4)) buttons |= 4;

    if (pad == D_80066938) {
        D_80056BC0 = buttons;
        if (buttons == 0xFFFF) {
            D_80056BC0 = 0;
            D_80056BA4 = 0;
        }
        out = &D_8005C2E8;
    }
    if (pad == D_80066960) {
        D_80056BC4 = buttons;
        if (buttons == 0xFFFF) {
            D_80056BC4 = 0;
            D_80056BA8 = 0;
        }
        out = &D_8005C2F4;
    }
    if (out->flag0 != 0) {
        out->lx_neg = lxn;
        out->lx_pos = lxp;
        out->ly_neg = lyn;
        out->ly_pos = lyp;
        out->bit1 = (buttons & 2) >> 1;
    }
    if (out->flag2 != 0) {
        out->rx_neg = rxn;
        out->rx_pos = rxp;
        out->ry_neg = ryn;
        out->ry_pos = ryp;
        out->bit3 = (buttons & 4) >> 2;
    }
}
