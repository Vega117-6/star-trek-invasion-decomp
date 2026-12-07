#include "common.h"

typedef struct CdOps {
    u8 pad0[0xC];
    void (*onStart)(void *);
    u8 pad10[4];
    void (*onReady)(void *);
} CdOps;

typedef struct CdReq {
    u8 pad0[4];
    s32 field4;
    u8 kind;
    u8 flags;
    u8 mode;
} CdReq;

s32 D_80056C40;
void (*D_80056C44)(void);
CdReq *D_80056C48;
s32 D_80056C5C;
CdReq *(*D_80056C68)(void);
volatile s32 D_80056C70;
volatile s32 D_80056C74;
CdReq *D_80056C78;
extern CdOps *D_800699A0[];
extern CdOps *D_800699B0;

s32 CdControl(s32, s32, s32);
s32 CdControlB(s32, s32, u8 *);
void Cd_StartNext();

void func_80040578(void) {
    u8 res[8];
    CdReq *req;
    CdReq *cur;
    CdOps *ops;
    s32 mode;

    if (D_80056C44 != 0) {
        D_80056C44();
    }
    cur = D_80056C48;
    if (cur == 0) {
        if (D_80056C74 == 0 && D_80056C68 != 0) {
            req = D_80056C68();
            if (req != 0) {
                *(s32 *)((u8 *)req + 4) = 0;
                D_80056C78 = req;
                D_80056C48 = req;
                D_800699B0->onStart(req);
            }
        }
    } else {
        ops = D_800699A0[cur->kind];
        if (D_80056C40 != 0) {
            CdControlB(1, 0, res);
            D_80056C70 = res[0] & 0x10;
            if (D_80056C70 == 0) {
                mode = D_80056C74;
                D_80056C40 = 0;
                if (mode == 3) {
                    if (CdControl(9, 0, 0) == 0) {
                        D_80056C40 = mode;
                    }
                } else {
                    if (D_80056C48->mode == 4) {
                        D_80056C5C = 1;
                    }
                    Cd_StartNext();
                }
            }
        } else if (ops->onReady != 0 && D_80056C74 == 2 && (*(volatile u8 *)&cur->flags & 7) == 1) {
            ops->onReady(cur);
        }
    }
}
