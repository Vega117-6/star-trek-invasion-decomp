/** DifficultyMenu_Apply @ 0x8007EBBC (FRONTEND.OVL) [confirmed]
 * Read: looks up the id in list 0x80093C00 and writes (index-1) into option +4 (0x8005BD5A); GAME.OVL uses it as
 * the difficulty level (enemy shields).
 */
#include "common.h"

typedef struct Menu { u8 pad[0x10]; struct Sel *sel; } Menu;
typedef struct Sel { u8 pad[4]; s8 index; } Sel;
typedef struct Arg { u8 pad[0x10]; s16 value; } Arg;
extern s16 D_80093C00[];

void DifficultyMenu_Apply(Menu *menu, Arg *arg) {
    s16 value = arg->value;
    s16 i = 1;

    while (value != D_80093C00[i]) {
        i++;
    }
    menu->sel->index = i - 1;
}
