/** PadInitDirect @ 0x8004CD20 (SLUS_009.24) [confirmed]
 * Receives the two pad buffers from Pad_Init, initializes two states of 0xF0 bytes and installs the libpad
 * callbacks from 0x80056388. Entry from Pad_Init confirmed by the boot trace.
 */
#include "common.h"

typedef struct PadPort {
    u8 pad0[0xC]; s32 state; struct PadPort *self; u8 pad14[0x1C]; u8 *buf; u8 pad34[8];
    u8 *recv; u8 *send; u8 pad44[0x19]; u8 act[6]; u8 pad63[0x8D];
} PadPort;
extern void Lib_PadInstallFuncs(void); extern void Lib_PadInitIntrHandler(void); extern void bzero(void *, s32);
extern void Lib_PadOnTransferDone(void); extern void func_8004CE80(void); extern void func_8004CFEC(void);
extern void Lib_PadAllocMotorPower(void); extern void func_8004D324(void); extern void func_8004D35C(void); extern void Lib_PadClearCmd(void);
extern void *D_80056388; extern void *D_8005638C; extern void *D_80056390; extern void *D_80056394; extern void *D_80056398;
extern void *D_8005639C; extern void *D_800563AC; extern PadPort *D_800563BC; extern s32 D_800563C0; extern s32 D_800563D4;
extern u8 D_8006BFD8[2][0x23]; extern u8 D_8006C020[2][0x23]; extern PadPort D_8006C068[2];
#define ADDR(T, G) ((T *)((u32)&G >> 31 >> 1 | (u32)&G))
void PadInitDirect(u8 *buf1, u8 *buf2) {
    PadPort *p;
    PadPort *port;
    s32 i;
    s32 j;
    u8 *q;

    D_800563C0 = 0;
    D_800563D4 = 0;
    Lib_PadInstallFuncs();
    do { } while (0);
    p = ADDR(PadPort, D_8006C068[0]);
    D_80056388 = Lib_PadOnTransferDone;
    D_8005638C = func_8004CE80;
    D_80056390 = func_8004CFEC;
    D_80056394 = Lib_PadAllocMotorPower;
    D_80056398 = func_8004D324;
    D_8005639C = func_8004D35C;
    D_800563BC = p;
    D_800563AC = Lib_PadClearCmd;
    bzero(p, sizeof(D_8006C068));
    p[0].buf = buf1; p[1].buf = buf2;
    i = 0; port = p;
    do {
        port->state = 0;
        port->self = port;
        port->buf[0] = 0xFF;
        port->buf[1] = 0;
        port->recv = D_8006BFD8[i];
        port->send = D_8006C020[i];
        q = port->act;
        for (j = 5; j >= 0; j--) *q++ = 0xFF;
        i++; port++;
    } while (i < 2);
    Lib_PadInitIntrHandler();
    D_800563C0 = 1;
}
