#include "common.h"
/** Lib_CdReadRetry @ 0x80046E6C (SLUS_009.24) [confirmed]
 * Read: strings 'CdRead: Shell open...' and 'CdRead: retry...', uses CdStatus/VSync/CdControlF; body of
 * CdRead/CdReadSync.
 */

int CdControl(int, unsigned char *, unsigned char *);
int CdControlF(int, unsigned char *);
void *CdDataCallback(void *);
void CdFlush(void);
unsigned char *CdLastPos(void);
int CdMode(void);
int CdPosToInt(unsigned char *);
void *CdReadyCallback(void *);
int CdStatus(void);
void *CdSyncCallback(void *);
int VSync(int);
int puts(const char *);
extern char D_80018F2C[];
extern char D_80018F44[];
extern int D_8004FB54;
typedef struct { int size; int total; int cnt; int pad; int pad2; volatile int ret; int alarm; int alarm2; int pos; } ReadState;
extern ReadState D_8004FF10;
extern volatile int D_8004FF1C;
extern void Lib_CdReadOnSector();
extern char strncmp[];
#define P ((ReadState *)((u32)&D_8004FF10 >> 31 >> 1 | (u32)&D_8004FF10))
#define M ((volatile int *)((u32)&D_8004FF1C >> 31 >> 1 | (u32)&D_8004FF1C))
static inline int ModeDiffers(volatile int *mp, unsigned char *param)
{
    int m = *mp;
    *(volatile unsigned char *)param = m;
    return (m & 0xFF) != CdMode();
}
int Lib_CdReadRetry(int mode)
{
    unsigned char param[4];
    ReadState *p1, *p2, *p3;
    int *mp;
    int m;
    int command;
    CdSyncCallback(0);
    CdReadyCallback(0);
    if (D_8004FB54 & 1)
        CdDataCallback(0);
    if (CdStatus() & 0x10) {
        if ((VSync(-1) & 0x3F) == 0)
            puts(D_80018F2C);
        CdControlF(1, 0);
        m = VSync(-1);
        p1 = P;
        p1->alarm2 = m;
        p1->ret = -1;
        return p1->ret;
    }
    if (mode) {
        puts(D_80018F44);
        CdControl(9, 0, 0);
        if (CdControl(2, CdLastPos(), 0) == 0)
            goto fail;
    }
    CdFlush();
    mp = (int *)M; m = *(volatile int *)mp;
    *(volatile unsigned char *)param = m;
    if ((m & 0xFF) != CdMode() || mode) {
        if (CdControl(0xE + ((u32)mp >> 31 >> 1), param, 0) == 0) {
fail:
            p2 = P;
            return p2->ret = -1;
        }
    }
    m = CdPosToInt(CdLastPos());
    p3 = P;
    p3->pos = m;
    CdReadyCallback(strncmp + 0x10);
    if (D_8004FB54 & 1) {
        CdDataCallback(Lib_CdReadOnSector);
        command = 6;
    } else {
        command = 6 + ((u32)mode >> 31 >> 1);
    }
    p3->cnt = p3->total;
    CdControlF(command, 0);
    p3->ret = p3->size;
    p3->alarm = VSync(-1);
    return p3->ret;
}
