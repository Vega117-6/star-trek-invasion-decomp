#include "common.h"

typedef struct {
    int sectors;
    int unk4;
    unsigned int *dest;
    int mode;
    int size;
    int remaining;
    int vsync;
    int start;
    int sector;
    void *sync;
    void *ready;
    void *data;
    unsigned char *result;
} CdReadState;
extern CdReadState D_8004FF10;
extern CdReadState D_8004FF18;
extern CdReadState D_8004FF30;
extern void (*D_8004FB50)(int, unsigned char *);
extern int D_8004FB54;
extern char D_80018F14[];
extern void Lib_CdReadOnSector();
void *CdDataCallback(void *);
void CdGetSector(void *, int);
void CdGetSector2(void *, int);
void CdDataSync(int);
int CdPosToInt(void *);
int puts(const char *);
int VSync(int);
int Lib_CdReadRetry(int);
void *CdReadyCallback(void *);
void *CdSyncCallback(void *);
int CdControlB(int, void *, void *);
#define OPAQUE(x) ((volatile CdReadState *)((unsigned int)&x >> 31 >> 1 | (unsigned int)&x))

void Lib_CdReadCallback(unsigned char intr, unsigned char *result) {
    int pos[3];
    unsigned int t;
    volatile CdReadState *p1, *p2, *p3, *p4, *p5, *p6;

    p1 = OPAQUE(D_8004FF10);
    p1->result = result;
    if (intr == 1) {
        if (p1->remaining > 0) {
            if (p1->size == 0x200) {
                if (D_8004FB54 & 1) {
                    CdDataCallback(0);
                    CdGetSector2(pos, 3);
                    CdDataSync(0);
                    CdDataCallback(Lib_CdReadOnSector);
                } else {
                    CdGetSector(pos, 3);
                }
                p2 = OPAQUE(D_8004FF30);
                if (CdPosToInt(pos) != *(volatile int *)p2) {
                    puts(D_80018F14);
                    t = (unsigned int)p2 - 0x20;
                    ((volatile CdReadState *)(t >> 31 >> 1 | t))->remaining = -1;
                }
            }
            if (D_8004FB54 & 1) {
                p6 = OPAQUE(D_8004FF18);
                CdGetSector2(*(void * volatile *)p6, *(volatile int *)((char *)p6 + 8));
            } else {
                p3 = OPAQUE(D_8004FF18);
                CdGetSector(*(void * volatile *)p3, *(volatile int *)((char *)p3 + 8));
                do { t = (unsigned int)p3 - 8; } while (0);
                p4 = (volatile CdReadState *)(t >> 31 >> 1 | t);
                p4->dest = (unsigned int *)(*(volatile int *)p3 + *(volatile int *)((char *)p3 + 8) * 4);
                p4->remaining = p4->remaining - 1;
                p4->sector = p4->sector + 1;
            }
        }
    } else {
        p1->remaining = -1;
    }
    p5 = OPAQUE(D_8004FF10);
    p5->vsync = VSync(-1);
    if (p5->remaining < 0) {
        Lib_CdReadRetry(1);
    }
    if (VSync(-1) > p5->start + 0x4B0) {
        p5->remaining = -1;
    }
    if (p5->remaining == 0 || VSync(-1) > p5->start + 0x4B0) {
        CdReadyCallback(p5->ready);
        if (D_8004FB54 & 1) {
            CdDataCallback(p5->data);
        }
        CdControlB(9, 0, 0);
        CdSyncCallback(p5->sync);
        if (D_8004FB50 != 0) {
            D_8004FB50(p5->remaining == 0 ? 2 : 5, result);
        }
    }
}
