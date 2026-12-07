/** Script_Cmd_StopMovie @ 0x800A4940 (GAME.OVL) [confirmed]
 * The 'stream' is the FMV movie: 0x80056c90 = open movie (Movie_Open at 0x80041e10), 0x80056c8c = Movie_Request
 * pending; the command clears the request and calls Movie_SignalStop 0x80041f08. 27 uses in 17 files in the
 * clear_text_audio_movies functions.
 */
#include "common.h"

/* machine draft (m2c), tried by autopilot */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

M2C_UNK Movie_SignalStop();                         /* extern */
extern s32 D_80056C8C;
extern s32 D_80056C90;

s32 Script_Cmd_StopMovie(void) {
    if (D_80056C90 != 0) {
        D_80056C8C = 0;
        Movie_SignalStop();
    }
    return 1;
}
