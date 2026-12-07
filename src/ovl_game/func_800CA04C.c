/** Versus_SpawnBotShip @ 0x800CA04C (GAME.OVL) [confirmed]
 * Read in part: chooses the bot model (0x8011DAD0/D4/D8 according to option 0x8005BD31), random position,
 * Mission_SpawnShip and Ai_AssignTarget on one of the two players; called by Versus_ResetRound and
 * Versus_OnBotDestroyed.
 */
#include "common.h"

typedef struct Desc { u8 pad0[0x1C]; s32 f1C; } Desc;
typedef struct Bot {
    u8 pad0[0x14];
    s32 pos[3];
    s32 vel[3];
    u8 pad2C[0x20];
    void *destroy;
    void *onDestroyed;
    u8 pad54[0xB8];
    u8 matrix[0x54];
} Bot;
extern u8 D_8005BD31;
extern Desc *D_8011DAD0;
extern Desc *D_8011DAD4;
extern Desc *D_8011DAD8;
extern s32 D_8011DAC0, D_8011DAC4, D_8011DAC8;
extern void *D_80115ED4;
extern void *D_80115ED8;
extern s32 Math_RandRangeSigned(s32 a, s32 b);
extern s32 Math_RandRange(s32 a, s32 b);
extern Bot *Mission_SpawnShip(Desc *d);
extern void Math_SetIdentityMatrix(void *m);
extern void Math_RotateMatrixYXZ(void *m, s32 a, s32 b, s32 c);
extern void Math_OrthonormalizeMatrix(void *m);
extern void Ai_AssignTarget(Bot *b, void *t);
extern void Versus_OnBotDestroyed(void);
extern void Versus_DestroyBot(void);

void Versus_SpawnBotShip(void) {
    s32 pos[3];
    Desc *desc;
    Bot *bot;
    u8 *m;
    s32 rx, ry;
    if (D_8005BD31 == 0) {
        desc = D_8011DAD0;
    } else if (D_8005BD31 == 1) {
        desc = D_8011DAD4;
    } else {
        desc = D_8011DAD8;
    }
    pos[0] = D_8011DAC0;
    pos[1] = D_8011DAC4;
    pos[2] = D_8011DAC8;
    pos[0] += Math_RandRangeSigned(0x7530, 0x2AB98);
    pos[1] += Math_RandRangeSigned(0x7530, 0x2AB98);
    pos[2] += Math_RandRangeSigned(0x7530, 0x2AB98);
    desc->f1C = 0;
    bot = Mission_SpawnShip(desc);
    bot->onDestroyed = Versus_OnBotDestroyed;
    bot->destroy = Versus_DestroyBot;
    bot->pos[0] = bot->vel[0] = pos[0];
    bot->pos[1] = bot->vel[1] = pos[1];
    bot->pos[2] = bot->vel[2] = pos[2];
    m = bot->matrix;
    Math_SetIdentityMatrix(m);
    rx = Math_RandRange(0, 0xFFF);
    ry = Math_RandRange(0, 0xFFF);
    Math_RotateMatrixYXZ(m, rx, ry, Math_RandRange(0, 0xFFF));
    Math_OrthonormalizeMatrix(m);
    if (Math_RandRange(0, 1) != 0) {
        Ai_AssignTarget(bot, D_80115ED4);
    } else {
        Ai_AssignTarget(bot, D_80115ED8);
    }
}
