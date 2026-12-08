#include "common.h"
/** _spu_t @ 0x8004DE84 (SLUS_009.24) [confirmed]
 * Read: modes 0..3 (param_1) of SPU transfer control: waits on register 0x1A6, modes of register 0x1AA (0x20
 * write, DMA), uses _spu_FsetDelayR/W; called by SpuWrite0, _spu_read, _spu_write.
 */

typedef struct {
    volatile u16 vol_l;
    volatile u16 vol_r;
    volatile u16 pitch;
    volatile u16 addr;
    volatile u16 adsr1;
    volatile u16 adsr2;
    volatile u16 vol_x;
    volatile u16 loop_addr;
} SpuVoice;

typedef struct {
    SpuVoice voice[24];
    volatile u16 main_l;      /* 0x180 */
    volatile u16 main_r;      /* 0x182 */
    volatile u16 rev_l;       /* 0x184 */
    volatile u16 rev_r;       /* 0x186 */
    volatile u16 key_on0;     /* 0x188 */
    volatile u16 key_on1;     /* 0x18A */
    volatile u16 key_off0;    /* 0x18C */
    volatile u16 key_off1;    /* 0x18E */
    volatile u16 pmod0;       /* 0x190 */
    volatile u16 pmod1;       /* 0x192 */
    volatile u16 noise0;      /* 0x194 */
    volatile u16 noise1;      /* 0x196 */
    volatile u16 rev_on0;     /* 0x198 */
    volatile u16 rev_on1;     /* 0x19A */
    volatile u16 chan_on0;    /* 0x19C */
    volatile u16 chan_on1;    /* 0x19E */
    volatile u16 pad1A0;
    volatile u16 rev_addr;    /* 0x1A2 */
    volatile u16 irq_addr;    /* 0x1A4 */
    volatile u16 trans_addr;  /* 0x1A6 */
    volatile u16 trans_fifo;  /* 0x1A8 */
    volatile u16 spucnt;      /* 0x1AA */
    volatile u16 data_trans;  /* 0x1AC */
    volatile u16 spustat;     /* 0x1AE */
    volatile u16 cd_l;        /* 0x1B0 */
    volatile u16 cd_r;        /* 0x1B2 */
    volatile u16 ex_l;        /* 0x1B4 */
    volatile u16 ex_r;        /* 0x1B6 */
} SpuRegs;
typedef char *va_list;
#define va_start(ap, last) ap = (char *)&last + sizeof(last)
#define va_arg(ap, t) (((t *)(ap += sizeof(t)))[-1])

extern SpuRegs *D_80056430;
extern volatile u32 *D_80056434;
extern volatile u32 *D_80056438;
extern volatile u32 *D_8005643C;
extern u16 D_80056448;
extern s32 D_80056458;
extern s32 D_80056480;
extern u32 D_80056484;
extern u32 D_80056488;

void _spu_FsetDelayR(void);
void _spu_FsetDelayW(void);

s32 _spu_t(s32 mode, ...) {
    va_list ap;
    u32 addr;
    u32 size;
    u32 i;
    u16 bits;
    u32 ctrl;
    s32 tsa;

    va_start(ap, mode);
    switch (mode) {
    case 2:
        addr = va_arg(ap, u32);
        D_80056430->trans_addr = D_80056448 = addr >> D_80056458;
        break;
    case 1:
        D_80056480 = 0;
        tsa = D_80056448;
        i = 0;
        while (D_80056430->trans_addr != tsa) {
            if (++i > 0xF00) return -2;
        }
        D_80056430->spucnt = (D_80056430->spucnt & ~0x30) | 0x20;
        break;
    case 0:
        D_80056480 = 1;
        tsa = D_80056448;
        i = 0;
        while (D_80056430->trans_addr != tsa) {
            if (++i > 0xF00) return -2;
        }
        D_80056430->spucnt |= 0x30;
        break;
    case 3:
        bits = 0x20;
        if (D_80056480 == 1) bits = 0x30;
        i = 0;
        while ((D_80056430->spucnt & 0x30) != bits) {
            if (++i > 0xF00) return -2;
        }
        if (D_80056480 == 1) _spu_FsetDelayR();
        else _spu_FsetDelayW();
        addr = va_arg(ap, u32);
        D_80056484 = addr;
        addr = va_arg(ap, u32);
        D_80056488 = (addr >> 6) + ((addr & 0x3F) != 0);
        *D_80056434 = *(volatile u32 *)&D_80056484;
        *D_80056438 = (D_80056488 << 16) | 0x10;
        ctrl = 0x1000201;
        if (D_80056480 == 1) ctrl = 0x1000200;
        *D_8005643C = ctrl;
        break;
    }
    return 0;
}
