#include "common.h"
/** Script_UpdateReinforcementWatch @ 0x8008ED54 (GAME.OVL) [confirmed]
 * Callback created by Script_Cmd_StartReinforcementWatch (cmd 49; not a trigger): countdown +0x6c; at 0, if
 * Mission_CountRefAlive(+0x58)<+0x64, starts function +0x68 (tab 80116138) with Script_StartThread and reloads
 * +0x5c+(+0x60)*(+0x5c>>3)*30. Renamed for consistency with the command.
 */

typedef struct Watch { u8 pad0[0x58]; s32 group; s32 base; s32 mult; s32 minAlive; s32 script; s32 timer; } Watch;
extern s32 Mission_CountRefAlive(s32 g);
extern void Script_StartThread(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
typedef struct ScriptTab { s32 ptr; s32 pad; } ScriptTab;
extern ScriptTab *D_80116138;
void Script_UpdateReinforcementWatch(Watch *w) {
    s32 t = w->timer;
    s32 base, mult, script, id, step;
    ScriptTab *tab;
    if (t > 0) {
        t--;
        w->timer = t;
        if (t > 0) return;
    }
    if (Mission_CountRefAlive(w->group) < w->minAlive) {
        script = w->script;
        Script_StartThread(*(s32 *)((u8 *)D_80116138 + (script << 3)), 0, 1, 0, script & 0xFF, 0);
        base = w->base;
        step = (base >> 3) * 30;
        mult = w->mult;
        w->timer = base + mult * step;
    }
}
