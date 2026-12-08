#include "common.h"
/** Player_CheckCinematicSkip @ 0x800773DC (GAME.OVL) [confirmed]
 * Cinematic active, X (0x4000) of P1 (or P2), 8011B42C==0, Cutscene_FramesSinceStart>59: object = fixed camera
 * or end_obj of the last segment (Path_GetLastNode); if its node has a trigger with event code 0x28 ('(') calls
 * Cutscene_RequestSkip; does not check enabled or the counter.
 */

extern void Cutscene_RequestSkip(u16 *);
extern u16 *Path_GetLastNode(u16 *);

extern s16 D_8011C36C;
extern s32 *D_80058C9C;
extern s16 D_80058DCA;
extern s32 D_80056BA8;
extern s32 D_8011B42C;
extern s16 D_8011C540;
extern s16 D_8011C538;
extern u16 *D_8011C438;
extern u8 *D_8011C310;
extern u8 *D_8011C29C;
extern u8 *D_8011C2A0;

void Player_CheckCinematicSkip(void) {
    u16 index;
    u16 *node;
    u8 *record;
    u8 *entry;
    u8 count;

    if (D_8011C36C != 0 && ((D_80058C9C[2] & 0x4000) || (D_80058DCA == 2 && (D_80056BA8 & 0x4000))) && D_8011B42C == 0 && D_8011C540 >= 0x3C) {
        if (D_8011C538 == 0) {
            node = (u16 *)(D_8011C310 + Path_GetLastNode(D_8011C438)[2] * 0x24);
        } else {
            node = D_8011C438;
        }
        record = D_8011C29C + node[0] * 8;
        count = record[1];
        index = 0;
        if (count != 0) {
            entry = D_8011C2A0 + ((u16 *)record)[1] * 0x30;
            for (; index < count; ) {
                index++;
                if (*entry == 0x28) {
                    Cutscene_RequestSkip(node);
                    return;
                }
                entry += 0x30;
            }
        }
    }
}
