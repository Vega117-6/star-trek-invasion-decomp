#include "common.h"
/** Ai_BankIntoTurn @ 0x8008117C (GAME.OVL) [confirmed]
 * If the ship's forward axis (obj+0x110/0x116/0x11C) diverges from the direction to the next sample
 * (|1-dot|>=100) adds ±0x80 to the target roll ext+0x48 and to obj+0x54+0x60 (limit 0x28B); obj+0x54+0x62 =
 * state (1 active, 2 stopped). Sole caller Ai_FollowPath.
 */

typedef struct Body { u8 pad[0x48]; s32 bank; } Body;
typedef struct Ship {
    Body *body;
    u8 pad04[0x108];
    s16 m[3][3]; /* 0x10C */
} Ship;
typedef struct Order {
    u8 pad[0x13];
    u8 locked;     /* 0x13 */
    u8 pad14[0x4C];
    s16 bank;      /* 0x60 */
    u8 state;      /* 0x62 */
} Order;

extern void VectorNormal(s32 *in, s32 *out);
extern void Math_NormalizeVector(s32 *in, s32 *out);
extern s32 Math_DotProduct(s32 *a, s32 *b);
extern void ApplyTransposeMatrixLV(void *m, s32 *in, s32 *out);
extern void Math_LookAtMatrix(s32 *a, s32 *b, s16 *m);
extern s32 ratan2(s32 y, s32 x);

void Ai_BankIntoTurn(Ship *ship, Order *order, s32 *dir) {
    s16 mat[16];
    s32 cur[4];
    s32 tgt[4];
    s32 up[4];
    s32 *c;
    s32 *t;
    s32 step;
    s32 diff;
    s32 a;
    s32 b;

    if (order->locked == 0 && order->state != 2) {
        cur[0] = ship->m[0][2];
        cur[1] = ship->m[1][2];
        cur[2] = ship->m[2][2];
        if (__builtin_abs(dir[0]) < 0x4000 && __builtin_abs(dir[1]) < 0x4000 && __builtin_abs(dir[2]) < 0x4000) {
            VectorNormal(dir, tgt);
        } else {
            Math_NormalizeVector(dir, tgt);
        }
        c = cur;
        t = tgt;
        if (__builtin_abs(0x1000 - Math_DotProduct(c, t)) >= 0x64) {
            ApplyTransposeMatrixLV(ship->m, t, c);
            if (cur[0] < 0) { step = -0x80; a = 0; }
            else step = 0x80;
            up[0] = 0;
            up[1] = -0x1000;
            up[2] = 0;
            Math_LookAtMatrix(t, up, mat);
            b = ratan2(ship->m[1][0], ship->m[1][1]);
            a = ratan2(mat[3], mat[4]);
            diff = __builtin_abs((s16)a - (s16)b) + __builtin_abs(step);
            if (order->bank > 0) {
                if (step < 0) goto lock;
            }
            if (order->bank < 0) {
                if (step > 0) {
                lock:
                    order->locked = 1;
                    return;
                }
            }
            if (__builtin_abs(order->bank + step) > __builtin_abs(order->bank)) order->state = 1;
            else order->state = 2;
            if (diff < 0x28B) {
                order->bank = order->bank + step;
                ship->body->bank += step;
            } else {
                order->state = 2;
            }
        }
    }
}
