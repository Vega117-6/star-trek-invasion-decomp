/** Weapon_ClearSlots @ 0x8007BC8C (GAME.OVL) [confirmed]
 * Read: clears player state 8005BE2C..38, Tractor_Reset, initializes 15 primary slots 8011A5E0 (stride 0x20,
 * +0x1E0 per player, name TYPE-10 PHASER, nop handlers 80030514) and 15 secondary slots 8011AC28 (stride 0x2C,
 * +0x294 per player).
 */
#include "common.h"

typedef struct {
    void *cb0;
    s32 f4;
    s32 f8;
    u8 padC[6];
    s16 f12;
    s16 f14;
    s16 f16;
    void *cb18;
    void *cb1C;
} SlotA;

typedef struct {
    void *cb0;
    u8 pad4[4];
    s32 f8;
    s32 fC;
    s16 f10;
    u8 pad12[0xA];
    s16 f1C;
    s16 f1E;
    void *cb20;
    void *cb24;
    u8 pad28[2];
    s16 f2A;
} SlotB;

extern u8 D_8005BEF8[];
extern u8 D_8005BE30[];
extern u8 D_8005BE32[];
extern u8 D_8005BE34[];
extern u8 D_8005BE36[];
extern u8 D_8005BE38[];
extern u8 D_8005BE2C[];
extern s32 D_8004F700[];
extern SlotA D_8011A5E0[][15];
extern SlotB D_8011AC28[][15];

void Callback_Nop(void);
void Tractor_Reset(s32);

void Weapon_ClearSlots(s32 arg0) {
    s32 i;
    s32 held;

    held = *(s32 *)(D_8005BEF8 + arg0 * 0x1C0);
    *(s16 *)(D_8005BE30 + arg0 * 0x1C0) = 0;
    *(s16 *)(D_8005BE32 + arg0 * 0x1C0) = 0;
    *(s16 *)(D_8005BE34 + arg0 * 0x1C0) = 0;
    *(s16 *)(D_8005BE36 + arg0 * 0x1C0) = 0;
    *(s16 *)(D_8005BE38 + arg0 * 0x1C0) = 0;
    *(s32 *)(D_8005BE2C + arg0 * 0x1C0) = 0;
    Tractor_Reset(held);
    for (i = 0; i < 15; i++) {
        D_8011A5E0[arg0][i].cb0 = Callback_Nop;
        D_8011A5E0[arg0][i].f4 = D_8004F700[0];
        D_8011A5E0[arg0][i].f8 = 0;
        D_8011A5E0[arg0][i].f14 = 0;
        D_8011A5E0[arg0][i].f16 = 0;
        D_8011A5E0[arg0][i].cb18 = Callback_Nop;
        D_8011A5E0[arg0][i].cb1C = Callback_Nop;
        D_8011A5E0[arg0][i].f12 = 0x3300;
    }
    for (i = 0; i < 15; i++) {
        D_8011AC28[arg0][i].cb0 = Callback_Nop;
        D_8011AC28[arg0][i].f8 = 0;
        D_8011AC28[arg0][i].f10 = 0;
        D_8011AC28[arg0][i].fC = 0;
        D_8011AC28[arg0][i].f1C = 0;
        D_8011AC28[arg0][i].f1E = 0;
        D_8011AC28[arg0][i].cb20 = Callback_Nop;
        D_8011AC28[arg0][i].cb24 = Callback_Nop;
        D_8011AC28[arg0][i].f2A = 0x3300;
    }
}
