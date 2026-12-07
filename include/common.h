/* Shared by every function of SLUS-00924: types, structs, globals and prototypes worked out so far. */

typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef signed long long s64;
typedef unsigned long long u64;
typedef float f32;
typedef double f64;
typedef volatile u8 vu8;
typedef volatile u16 vu16;
typedef volatile u32 vu32;
typedef volatile s32 vs32;
typedef int s32_bool;

#define NULL ((void *)0)
#define TRUE 1
#define FALSE 0
#define ARRAY_COUNT(arr) (s32)(sizeof(arr) / sizeof(arr[0]))

/* This game keeps small globals (8 bytes or less) in $gp-relative small data. Declare those here WITHOUT
 * `extern` (for example `s32 D_8001B278;`): then the compiler reads them through $gp, like the game does.
 * With `extern`, it builds the full address instead and the function can't match. */

/* GTE (geometry coprocessor): macros as in PSY-Q inline_n.h / gtemac.h. The GTE cannot be reached from C:
 * the game uses these inline-asm macros, so the functions that use them are plain C. */
#define gte_SetGeomScreen(r0) __asm__ volatile ("ctc2 %0, $26" : : "r"(r0))
#define gte_SetRotMatrix(r0) __asm__ volatile ( \
    "lw $12, 0(%0); lw $13, 4(%0); ctc2 $12, $0; ctc2 $13, $1; " \
    "lw $12, 8(%0); lw $13, 12(%0); lw $14, 16(%0); ctc2 $12, $2; ctc2 $13, $3; ctc2 $14, $4" \
    : : "r"(r0) : "$12", "$13", "$14")
#define gte_SetTransMatrix(r0) __asm__ volatile ( \
    "lw $12, 20(%0); lw $13, 24(%0); ctc2 $12, $5; lw $14, 28(%0); ctc2 $13, $6; ctc2 $14, $7" \
    : : "r"(r0) : "$12", "$13", "$14")
#define gte_ldv0(r0) __asm__ volatile ("lwc2 $0, 0(%0); lwc2 $1, 4(%0)" : : "r"(r0))
#define gte_rtps() __asm__ volatile ("nop; nop; .word 0x4A180001")
#define gte_ldv3(r0, r1, r2) __asm__ volatile ( \
    "lwc2 $0, 0(%0); lwc2 $1, 4(%0); lwc2 $2, 0(%1); lwc2 $3, 4(%1); lwc2 $4, 0(%2); lwc2 $5, 4(%2)" \
    : : "r"(r0), "r"(r1), "r"(r2))
#define gte_rtpt() __asm__ volatile ("nop; nop; .word 0x4A280030")
#define gte_stsxy3(r0, r1, r2) __asm__ volatile ("swc2 $12, 0(%0); swc2 $13, 0(%1); swc2 $14, 0(%2)" \
    : : "r"(r0), "r"(r1), "r"(r2) : "memory")
#define gte_stsxy(r0) __asm__ volatile ("swc2 $14, 0(%0)" : : "r"(r0) : "memory")
#define gte_stdp(r0) __asm__ volatile ("swc2 $8, 0(%0)" : : "r"(r0) : "memory")
#define gte_stflg(r0) __asm__ volatile ("cfc2 $12, $31; nop; sw $12, 0(%0)" : : "r"(r0) : "$12", "memory")
#define gte_stszotz(r0) __asm__ volatile ("mfc2 $12, $19; nop; sra $12, $12, 2; sw $12, 0(%0)" : : "r"(r0) : "$12", "memory")

/* PSY-Q inline_n.h: MulMatrix0 / ApplyMatrix and the macros they use (Cam_ObjectViewMatrixNear;
   encodings checked against the ROM words 0x4A49E012, 0x4A486012) */
#define gte_ldclmv(r0) __asm__ volatile ( \
    "lhu $12, 0(%0); lhu $13, 6(%0); lhu $14, 12(%0); mtc2 $12, $9; mtc2 $13, $10; mtc2 $14, $11" \
    : : "r"(r0) : "$12", "$13", "$14")
#define gte_rtir() __asm__ volatile ("nop; nop; .word 0x4A49E012")
#define gte_stclmv(r0) __asm__ volatile ( \
    "mfc2 $12, $9; mfc2 $13, $10; mfc2 $14, $11; sh $12, 0(%0); sh $13, 6(%0); sh $14, 12(%0)" \
    : : "r"(r0) : "$12", "$13", "$14", "memory")
#define gte_rtv0() __asm__ volatile ("nop; nop; .word 0x4A486012")
#define gte_stlvnl(r0) __asm__ volatile ("swc2 $25, 0(%0); swc2 $26, 4(%0); swc2 $27, 8(%0)" \
    : : "r"(r0) : "memory")
#define gte_MulMatrix0(r1, r2, r3) { gte_SetRotMatrix(r1); \
    gte_ldclmv(r2); gte_rtir(); gte_stclmv(r3); \
    gte_ldclmv((char *)(r2) + 2); gte_rtir(); gte_stclmv((char *)(r3) + 2); \
    gte_ldclmv((char *)(r2) + 4); gte_rtir(); gte_stclmv((char *)(r3) + 4); }
#define gte_ApplyMatrix(r1, r2, r3) { gte_SetRotMatrix(r1); gte_ldv0(r2); gte_rtv0(); gte_stlvnl(r3); }

/* PSY-Q inline_n.h: normal clip (Projectile_DrawModel; cop2 0x1400006) */
#define gte_ldsxy3(r0, r1, r2) __asm__ volatile ( \
    "mtc2 %0, $12; mtc2 %2, $14; mtc2 %1, $13" : : "r"(r0), "r"(r1), "r"(r2))
#define gte_nclip() __asm__ volatile ("nop; nop; .word 0x4B400006")
#define gte_stopz(r0) __asm__ volatile ("swc2 $24, 0(%0)" : : "r"(r0) : "memory")

/* GTE macros for Gfx_ScaleColor. gte_lddp and gte_dpcs are the PSY-Q inline_n.h forms;
   the other three are hand-written inlines by the original author (ctc2 $zero, mtc2/mfc2 from a register). */
#define gte_SetFarColorZ(r0, r1, r2) __asm__ volatile ( \
    "ctc2 %z0, $21; ctc2 %z1, $22; ctc2 %z2, $23" : : "rJ"(r0), "rJ"(r1), "rJ"(r2))
#define gte_ldrgb_r(r0) __asm__ volatile ("mtc2 %0, $6" : : "r"(r0))
#define gte_lddp(r0) __asm__ volatile ("mtc2 %0, $8" : : "r"(r0))
#define gte_dpcs() __asm__ volatile ("nop; nop; .word 0x4A780010")
#define gte_mvrgb2(r0) __asm__ volatile ("nop; mfc2 %0, $22" : "=r"(r0))
