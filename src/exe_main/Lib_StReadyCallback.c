#include "common.h"
/** Lib_StReadyCallback @ 0x800477B0 (SLUS_009.24) [confirmed]
 * Read partly: streaming callback (reads CdReady, CDROM registers, DMA MDEC_OUT_CHCR, ring with step 0x10/0x20)
 * using Lib_StClearSlots/StDmaCallback/StDmaStart; only root Lib_StReadyThunk.
 */

typedef struct { unsigned char b[4]; } StTime;
typedef struct { unsigned short state, type, part, count, id; unsigned char pad[18]; StTime time; } StSlot;
extern int D_80069AFC, D_80069AE8, D_80069AEC, D_80069B00;
extern int D_80069B04, D_80069B08, D_80069B18;
extern unsigned int D_80069B14, D_80069B24, D_80069AE0;
extern short D_80069AE4;
extern unsigned int D_80069AF4, D_80069AF8, D_80069AF0;
extern unsigned char *D_80069B10;
extern StSlot *D_80069B20;
extern struct { StSlot *p; } D_8006BF78;
extern unsigned char *D_80069B1C;
extern int D_80069B58; extern struct { int value; } D_80050018;
extern volatile unsigned char *D_8004FFD0, *D_8004FFD8, *D_8004FFDC;
extern volatile unsigned int *D_8004FFF0, *D_80050000;
extern struct { unsigned int *p; } D_8004FFE0, D_8004FFE4;
extern void (*D_8006BF74)(void);
extern int CdReady(int, unsigned char *);
extern void Lib_StCopyWords(void *, void *, int, int);
extern void Lib_StDmaStart(int, void *, int, int, unsigned int, int, int);
extern void Lib_StClearSlots(int, int);
extern void Lib_StDmaCallback(void);
void Lib_StReadyCallback(void) {
    struct { unsigned short unused; volatile unsigned short status, error; } info;
    StTime time;
    unsigned char result[8];
    unsigned int i, mode, available, command;
    int words, flag, channel, zero;
    void *destination, *source;
    unsigned char *timep; StSlot *slot; StSlot *badslot;
    unsigned int *src, *dst;
    if (D_80069AFC == 1) return;
    if (D_80069AE8 && (*D_8004FFF0 & 0x1000000)) {
        D_80069AEC = 1;
        if (D_80069B10) {
            D_80069B00++;
        }
        D_80050018.value = 1;
        return;
    }
    if (CdReady(1, result) == 5) return;
    info.status = result[0];
    info.error = result[1];
    if (info.status & 4) { D_80050018.value = 3; return; }
    D_8006BF78.p = D_80069B20 + D_80069B04;
    if (D_8006BF78.p->state) {
        if (D_80069B10) D_80069B00++;
        D_80050018.value = 4;
        return;
    }
    *D_8004FFD0 = 0;
    *D_8004FFDC = 0;
    *D_8004FFD0 = 0;
    *D_8004FFDC = 0x80;
    *D_8004FFE0.p = 0x20943;
    *D_8004FFE4.p = 0x1323;
    i = 0;
    if (!D_80069B58) {
        timep = time.b;
read_time:
        { volatile unsigned char *p = timep + i; *p = *D_8004FFD8; }
        i++;
        if (i < 4) goto read_time;
        for (i = 0; i < 8; i++) *D_8004FFD8;
    }
    mode = 0x11000000;
    if (D_80069B10) { words = 8; flag = 0; source = D_80069B10 + (D_80069B00 << 11); destination = D_8006BF78.p; Lib_StCopyWords(destination, source, words, flag); }
    else { channel = 3; zero = 0; destination = D_8006BF78.p; Lib_StDmaStart(channel, destination, zero, 8, mode, 0, 0); }
    while (*D_80050000 & 0x1000000) {}
    { unsigned int *reg = D_8004FFE0.p; D_8006BF78.p->time = time; *reg = 0x20843; }
    *D_8004FFE4.p = 0x1325;
    if (D_80069B18 == 1 && D_80069AF4) {
        if (D_80069AF4 != D_8006BF78.p->id) {
            *(unsigned short *)D_8006BF78.p = 0;
            if (D_80069B10) D_80069B00++;
            return;
        }
        D_80069B18 = 0;
    }
    if (D_8006BF78.p->state != 0x160 || ((D_8006BF78.p->type >> 10) & 31) != D_80069AF8) {
        if (D_80069B10) D_80069B00 = 0;
        else (void)*(volatile unsigned short *)D_8006BF78.p;
        badslot = *(StSlot *volatile *)&D_8006BF78.p;
        D_80050018.value = 5;
        *(unsigned short *)badslot = 0;
        return;
    }
    if (D_80069AE4 != D_8006BF78.p->part || (D_80069AE0 && D_80069AE0 != D_8006BF78.p->id)) {
        D_80069AE0 = 0;
        D_80069AE4 = 0;
        Lib_StClearSlots(D_80069B08, D_80069B04 - D_80069B08);
        D_80069B04 = D_80069B08;
        *(unsigned short *)D_8006BF78.p = 0;
        if (D_80069B10) D_80069B00++;
        D_80050018.value = 6;
        return;
    }
    if (D_8006BF78.p->part == 0) {
        D_80069AE0 = (unsigned short)*(volatile short *)&D_8006BF78.p->id;
        D_80069AE4 = 0;
        if (D_80069B14 && D_80069AE0 >= D_80069B14) {
            D_80069AE0 = 0;
            D_80069AE4 = 0;
            Lib_StClearSlots(D_80069B08, D_80069B04 - D_80069B08);
            D_80069B04 = D_80069B08;
            *(unsigned short *)D_8006BF78.p = 0;
            D_80069B18 = 1;
            if (D_8006BF74) D_8006BF74();
            if (D_80069B10) D_80069B00++;
            D_80050018.value = 7;
            return;
        }
        available = D_80069B24 - D_80069B04 - 1;
        slot = D_8006BF78.p;
        if (available < slot->count) {
            if (!D_80069B14) {
                *(unsigned short *)slot = 1;
                D_80069B18 = 1;
                if (D_8006BF74) D_8006BF74();
                if (D_80069B10) D_80069B00++;
                D_80050018.value = 8;
                return;
            }
            if (*(short *)D_80069B20) {
                *(unsigned short *)D_8006BF78.p = 0;
                if (D_80069B10) D_80069B00++;
                D_80050018.value = 9;
                return;
            }
            *(unsigned short *)slot = 1;
            D_80069B04 = 0;
            dst = (unsigned int *)D_80069B20;
            src = (unsigned int *)D_8006BF78.p;
            for (i = 0; i < 8; i++) *dst++ = *src++;
            D_8006BF78.p = D_80069B20;
        }
        *(volatile int *)&D_80069B08 = D_80069B04;
    }
    D_80050018.value = 10;
    D_80069AE4++;
    D_80069B1C = (unsigned char *)(D_80069B24 + D_80069B20) + D_80069B04 * 2016;
    mode = 0x11000000;
    if (D_80069AE8) {
        *D_8004FFE0.p = 0x20943;
        *D_8004FFE4.p = 0x1323;
    } else {
        *D_8004FFE0.p = 0x21020843;
        mode = 0x11400100;
    }
    if (D_8006BF78.p->count - 1 == D_8006BF78.p->part) {
        D_80069AFC = 1;
        if (D_80069B10) {
            Lib_StCopyWords(D_80069B1C, D_80069B10 + (D_80069B00 << 11) + 32, 504, 1);
            D_80069B00++;
        } else Lib_StDmaStart(3, D_80069B1C, 0, 504, mode, 1, 0);
        D_80069AE4 = 0;
        D_80069AE0 = 0;
        D_80069AF8 = D_80069AF0;
    } else {
        if (D_80069B10) {
            Lib_StCopyWords(D_80069B1C, D_80069B10 + (D_80069B00 << 11) + 32, 504, 0);
            D_80069B00++;
        } else Lib_StDmaStart(3, D_80069B1C, 0, 504, mode, 0, 0);
    }
    *D_8004FFE4.p = 0x1325;
    *(unsigned short *)D_8006BF78.p = 3;
    D_80069B04++;
    if (D_80069B10 && D_80069AFC) Lib_StDmaCallback();
}
