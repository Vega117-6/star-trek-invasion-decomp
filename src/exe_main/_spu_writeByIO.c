/** _spu_writeByIO @ 0x8004DB60 (SLUS_009.24) [confirmed]
 * Read: strings 'SPU:T/O [%s]', 'wait (wrdy H -> L)', 'wait (dmaf clear/W)'; writes SPU RAM via I/O (data
 * register +0x1A6/+0x1AA); internal libspu name.
 */
#include "common.h"

typedef struct {
    u8 pad0[0x1A6];
    volatile u16 trans_addr;  /* 0x1A6 */
    volatile u16 trans_fifo;  /* 0x1A8 */
    volatile u16 spucnt;      /* 0x1AA */
    volatile u16 pad1AC;
    volatile u16 spustat;     /* 0x1AE */
} SpuRegs;

extern SpuRegs *D_80056430;
extern u16 D_80056448;
extern char D_80019054[];
extern char D_80019074[];
extern char D_80019088[];
void _spu_Fw1ts(void);
s32 printf();

void _spu_writeByIO(u8 *addr, u32 size) {
    u16 status;
    s32 i;
    s32 chunk;
    u32 wait;
    u16 *p;
    u16 cnt;

    p = (u16 *)addr;
    status = D_80056430->spustat & 0x7FF;
    D_80056430->trans_addr = D_80056448;
    _spu_Fw1ts();
    while (size != 0) {
        chunk = size > 0x40 ? 0x40 : size;
        i = 0;
        if (chunk > 0) do {
            D_80056430->trans_fifo = *p++;
            i += 2;
        } while (i < chunk);
        cnt = D_80056430->spucnt;
        D_80056430->spucnt = (cnt & ~0x30) | 0x10;
        _spu_Fw1ts();
        wait = 0;
        while (D_80056430->spustat & 0x400) {
            if (++wait > 0xF00) {
                printf(D_80019054, D_80019074);
                break;
            }
        }
        _spu_Fw1ts();
        _spu_Fw1ts();
        size -= chunk;
    }
    cnt = D_80056430->spucnt;
    D_80056430->spucnt = cnt & ~0x30;
    wait = 0;
    while ((D_80056430->spustat & 0x7FF) != status) {
        if (++wait > 0xF00) {
            printf(D_80019054, D_80019088);
            break;
        }
    }
}
