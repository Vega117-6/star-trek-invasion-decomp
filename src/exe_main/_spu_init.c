/** _spu_init @ 0x8004D8E0 (SLUS_009.24) [confirmed]
 * strings 'SPU:T/O [%s]' and 'wait (reset)': SPU reset
 */
#include "common.h"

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

extern SpuRegs *D_80056430;
extern volatile s32 *D_80056440;
extern u16 D_80056448;
extern s32 D_8005644C;
extern s32 D_80056450;
extern s32 D_80056454;
extern s32 D_80056458;
extern s32 D_8005645C;
extern s32 D_80056460;
extern s32 D_80056464;
extern volatile s32 D_80056468;
extern volatile s32 D_8005646C;
extern u8 D_80056470[];
extern volatile u16 D_8006C250[];
extern char D_80019054[];
extern char D_80019064[];
void _spu_Fw1ts(void);
void _spu_writeByIO(u8 *, u32);
s32 printf();

s32 _spu_init(s32 mode) {
    s32 i;
    u32 wait;

    *D_80056440 |= 0xB0000;
    D_8005644C = 0;
    D_80056450 = 0;
    D_80056448 = 0;
    D_80056430->main_l = 0;
    D_80056430->main_r = 0;
    D_80056430->spucnt = 0;
    _spu_Fw1ts();
    D_80056430->main_l = 0;
    D_80056430->main_r = 0;
    wait = 0;
    while (D_80056430->spustat & 0x7FF) {
        if (++wait > 0xF00) {
            printf(D_80019054, D_80019064);
            break;
        }
    }
    D_80056454 = 2;
    D_80056458 = 3;
    D_8005645C = 8;
    D_80056460 = 7;
    D_80056430->data_trans = 4;
    D_80056430->rev_l = 0;
    D_80056430->rev_r = 0;
    D_80056430->key_off0 = 0xFFFF;
    D_80056430->key_off1 = 0xFFFF;
    D_80056430->rev_on0 = 0;
    D_80056430->rev_on1 = 0;
    for (i = 0; i < 10; i++) {
        D_8006C250[i] = 0;
    }
    if (mode == 0) {
        D_80056448 = 0x200;
        D_80056430->pmod0 = 0;
        D_80056430->pmod1 = 0;
        D_80056430->noise0 = 0;
        D_80056430->noise1 = 0;
        D_80056430->cd_l = 0;
        D_80056430->cd_r = 0;
        D_80056430->ex_l = 0;
        D_80056430->ex_r = 0;
        _spu_writeByIO(D_80056470, 0x10);
        for (i = 0; i < 24; i++) {
            D_80056430->voice[i].vol_l = 0;
            D_80056430->voice[i].vol_r = 0;
            D_80056430->voice[i].pitch = 0x3FFF;
            D_80056430->voice[i].addr = 0x200;
            D_80056430->voice[i].adsr1 = 0;
            D_80056430->voice[i].adsr2 = 0;
        }
        D_80056430->key_on0 = 0xFFFF;
        D_80056430->key_on1 = 0xFF;
        _spu_Fw1ts();
        _spu_Fw1ts();
        _spu_Fw1ts();
        _spu_Fw1ts();
        D_80056430->key_off0 = 0xFFFF;
        D_80056430->key_off1 = 0xFF;
        _spu_Fw1ts();
        _spu_Fw1ts();
        _spu_Fw1ts();
        _spu_Fw1ts();
    }
    D_80056464 = 1;
    D_80056430->spucnt = 0xC000;
    D_80056468 = 0;
    D_8005646C = 0;
    return 0;
}
