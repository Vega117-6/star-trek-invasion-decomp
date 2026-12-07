#include "common.h"

typedef struct ShipType { u8 pad[0x3C]; u16 value; u8 pad2[6]; } ShipType;
typedef struct Slot { s32 pad[8]; u32 flags; u16 pad2[4]; u16 value; u8 pad3[4]; u8 kind; } Slot;
typedef struct Block { u8 pad[0x20]; u32 f0; } Block;
typedef struct Obj { u8 pad[0x144]; u8 *block; } Obj;
typedef struct Parent { u8 pad[0x1A]; u8 type; u8 pad1; Obj *obj; } Parent;
extern ShipType *D_8011C2FC;

#define BLK(o) (*(u8 **)((o) + 0x144))
#define F32(b, off) (*(u32 *)((b) + (off)))
#define F16(b, off) (*(u16 *)((b) + (off)))
#define F8(b, off) (*(u8 *)((b) + (off)))

void func_800C82EC(Parent *p) {
    u8 *o = *(u8 **)((u8 *)p + 0x1C);
    ShipType *tb1, *tb2, *tb3, *tb4, *tb5, *tb6;
    F32(BLK(o), 0x20) |= 8;
    tb1 = D_8011C2FC; F16(BLK(o), 0x28) = tb1[*((u8 *)p + 0x1A)].value;
    F8(BLK(o), 0x2E) = 3;
    F32(BLK(o), 0x40) |= 8;
    tb2 = D_8011C2FC; F16(BLK(o), 0x48) = tb2[*((u8 *)p + 0x1A)].value;
    F8(BLK(o), 0x4E) = 5;
    F32(BLK(o), 0x60) |= 8;
    tb3 = D_8011C2FC; F16(BLK(o), 0x68) = tb3[*((u8 *)p + 0x1A)].value;
    F32(BLK(o), 0x70) |= 8;
    tb4 = D_8011C2FC; F16(BLK(o), 0x78) = tb4[*((u8 *)p + 0x1A)].value;
    F8(BLK(o), 0x7E) = 8;
    F32(BLK(o), 0x90) |= 8;
    tb5 = D_8011C2FC; F16(BLK(o), 0x98) = tb5[*((u8 *)p + 0x1A)].value;
    F8(BLK(o), 0x9E) = 10;
    F32(BLK(o), 0xB0) |= 8;
    F16(BLK(o), 0xB8) = D_8011C2FC[*((u8 *)p + 0x1A)].value;
}
