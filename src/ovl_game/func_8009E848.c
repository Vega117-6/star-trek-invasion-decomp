#include "common.h"
/** Script_Op_PushEventParam @ 0x8009E848 (GAME.OVL) [confirmed]
 * Opcode 75: operands u8 event, u8 argument, u8 node; pushes *(0x8011614C + node*0x28 + desc[event].slot*0x14 +
 * arg*4), the last argument of the ShotAt/Destroyed event of the node (disassembled at 0x8009E848, F039).
 * Previously: Script_Op_PushTableField.
 */

typedef struct { u8 pad[8]; u8 group; u8 pad9[15]; } EventDef;
typedef struct { s32 v[10]; } Row;
typedef struct { s32 c[5]; } Grp;
extern EventDef *D_80115FA4;
extern Grp *D_8011614C;
extern s32 *D_8011D558;

s32 Script_Op_PushEventParam(u8 **ctx, s32 unused, s32 ret) {
    u8 *p = *ctx;
    u8 a, group, b, c;
    s32 *q;
    s32 val;
    EventDef *e;

    *ctx = p + 1;
    a = *p;
    e = D_80115FA4 + a;
    *ctx = p + 2;
    group = e->group;
    q = D_8011614C[group].c;
    b = p[1];
    *ctx = p + 3;
    c = p[2];
    q += b;
    q += c * 10;
    val = *q;
    *D_8011D558++ = val;
    return ret;
}
