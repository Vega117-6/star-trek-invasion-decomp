#include "common.h"

typedef struct SpuCtrl {
    u8 pad00[0x1A6];
    volatile s16 field1A6;   /* 0x1A6 */
    u8 pad1A8[2];
    volatile u16 field1AA;   /* 0x1AA */
} SpuCtrl;

extern void _spu_FsetDelayR(void);
extern void _spu_Fw1ts(void);
extern SpuCtrl *D_80056430;
extern volatile s32 *D_80056434;
extern volatile s32 *D_80056438;
extern volatile s32 *D_8005643C;
extern s32 D_80056480;

void func_8004DDDC(s32 arg0, s16 arg1, s32 arg2) {
    D_80056430->field1A6 = arg1;
    _spu_Fw1ts();
    D_80056430->field1AA |= 0x30;
    _spu_Fw1ts();
    _spu_FsetDelayR();
    *D_80056434 = arg0;
    *D_80056438 = (arg2 << 16) | 0x10;
    D_80056480 = 1;
    *D_8005643C = 0x01000200;
}
