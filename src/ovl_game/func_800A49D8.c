#include "common.h"
/** Script_Cmd_PlaySoundAt @ 0x800A49D8 (GAME.OVL) [confirmed]
 * 2 args (object, type): position = the object's ship+0x14, or the camera if 0/-1 (in all 121 uses it is 'none'
 * = camera); type 0..3 = Snd_PlayExplosion with table 0x8006c89c {4,1,-1,0} (huge, large, small, small), 4 =
 * Snd_PickRandomBlast, 5 = sound 0xd4 with Snd_Play(0xd4)+2x(0x6a).
 */

typedef struct SoundTable {
    s16 id[4];
} SoundTable;

typedef struct Entity {
    u8 pad0[8];
    s32 pos[3];
    u8 pad14[0x1C - 0x14];
    u8 *linked;
} Entity;

extern SoundTable D_8006C89C;
extern u8 *g_CurrentCamera;
extern s16 D_801168DC[];
extern void Math_CopyVector(void *src, s32 *dst);
extern void Snd_PlayExplosion(s32 *pos, s32 id);
extern void Snd_PlayAtPosition(s32 *pos, s32 id);
extern s32 Snd_PickRandomBlast(void);
extern void Snd_Play(s32 id, s32 vol);

s32 Script_Cmd_PlaySoundAt(void *ctx, s32 *args) {
    s32 pos[4];
    SoundTable table;
    s32 sound;
    Entity *target;
    s32 id;
    void *src;

    sound = args[1];
    target = (Entity *)args[0];
    table = D_8006C89C;
    if (sound < 0) {
        sound = id = 0;
    }
    if (target == NULL) goto cam;
    if (target == (Entity *)-1) {
cam:
        Math_CopyVector(g_CurrentCamera + 8, pos);
    } else if (target->linked != NULL) {
        Math_CopyVector(target->linked + 0x14, pos);
    } else {
        Math_CopyVector(target->pos, pos);
    }
    if (sound < 4) {
        Snd_PlayExplosion(pos, table.id[sound]);
        return 1;
    }
    if (sound == 4) {
        Snd_PlayAtPosition(pos, Snd_PickRandomBlast());
        return 1;
    }
    id = D_801168DC[sound];
    if (id != 0xD4) {
        Snd_PlayAtPosition(pos, id);
        return 1;
    }
        Snd_PlayAtPosition(pos, 0xD4);
        Snd_Play(0xD4, 0xF);
        Snd_Play(0x6A, 0xF);
        Snd_Play(0x6A, 0xF);
    return 1;
}
