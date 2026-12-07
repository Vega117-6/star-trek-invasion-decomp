/** Borg_DestroySweepBeams @ 0x80106250 (GAME.OVL) [confirmed]
 * Beam_Kill of the 3 beams 8012062C of each live odd pod, then Borg_StopBeamSound; called in state 7 of
 * UpdateBeamPhase.
 */
#include "common.h"

void Beam_Kill(s32 beam);
void Borg_StopBeamSound(void);

typedef struct {
    s32 active[0x223];
    s32 beams[3][3];
} BorgSweep;
extern BorgSweep D_8011FDA0;

void Borg_DestroySweepBeams(void) {
    s32 i;
    s32 j;
    s32 k;

    k = 0;
    for (i = 0; i < 6; i++) {
        if (i & 1) {
            if (D_8011FDA0.active[i] != 0) {
                for (j = 0; j < 3; j++) {
                    if (D_8011FDA0.beams[k][j] != 0) {
                        Beam_Kill(D_8011FDA0.beams[k][j]);
                        D_8011FDA0.beams[k][j] = 0;
                    }
                }
            }
            k++;
        }
    }
    Borg_StopBeamSound();
}
