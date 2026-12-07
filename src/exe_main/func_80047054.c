#include "common.h"

typedef struct { s32 pad[5]; s32 f14; s32 pad2[3]; s32 f24; s32 f28; s32 f2C; } CdT;
extern s32 D_8004FB54; extern CdT D_8004FF10;
int CdDataSync(int); int CdReadyCallback(int); int CdDataCallback(int); int CdControlB(int,int,int); int CdSyncCallback(int);
void func_80047054(void) {
    CdT *p;
    if (D_8004FB54 & 1) CdDataSync(0);
    p = (CdT *)((u32)&D_8004FF10 >> 31 >> 1 | (u32)&D_8004FF10);
    *(volatile s32 *)&p->f14 = 0;
    CdReadyCallback(*(volatile s32 *)&p->f28);
    if (D_8004FB54 & 1) CdDataCallback(*(volatile s32 *)&p->f2C);
    CdControlB(9, 0, 0);
    CdSyncCallback(*(volatile s32 *)&p->f24);
}
