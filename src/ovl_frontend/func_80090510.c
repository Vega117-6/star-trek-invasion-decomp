#include "common.h"
/** Movie_InitDecodeEnv @ 0x80090510 (FRONTEND.OVL) [confirmed]
 * Prepares struct 0x800AFB28: image/RL buffers from the param+0x10 buffer, height 0x100 or 0xF0, saves callbacks
 * (Movie_SaveCallbacks)
 */

typedef struct MovieInfo { s32 pad0; s32 type; s32 shift; s32 pad3; s32 buf; } MovieInfo;
typedef struct DecodeEnv {
    s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; s32 f14; s32 f18; s32 f1C;
    s32 f20; s32 f24; s32 f28; s32 f2C; s32 f30; s32 f34; s32 f38; s32 f3C;
    s32 f40; s32 f44; s32 f48; s32 f4C; s32 f50; s32 f54; s32 f58; s32 f5C;
    s32 f60; s32 f64; s32 f68; s32 f6C; s32 f70; s32 f74; s32 f78; s32 f7C;
    MovieInfo *info;
} DecodeEnv;
extern void Movie_VSyncCallback(void);
extern void Movie_SaveCallbacks(void *env, void *cb);

void Movie_InitDecodeEnv(DecodeEnv *env, MovieInfo *info) {
    s32 base;
    env->info = info;
    if (info->type == 0) {
        env->f3C = 0xF0;
    } else {
        env->f3C = 0x100;
    }
    base = info->buf;
    env->fC = 0;
    env->f18 = 0;
    env->f2C = 0;
    env->f40 = 0;
    env->f4 = base;
    base += 0x10000;
    env->f8 = base;
    base += 0x10000;
    env->f10 = base;
    base += 0x3000;
    env->f14 = base;
    base += 0x3000;
    env->f0 = base;
    env->f4C = 4 >> info->shift;
    env->f48 = 0;
    env->f50 = 0;
    Movie_SaveCallbacks(env, Movie_VSyncCallback);
}
