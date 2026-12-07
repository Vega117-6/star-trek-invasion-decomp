/** Lib_McrdMakePath @ 0x80092FCC (FRONTEND.OVL) [confirmed]
 * libmcrd internal: writes 'bu00:' with the two channel digits
 */
#include "common.h"

typedef struct { s8 c[6]; } McrdPath6;
extern McrdPath6 D_80075EE4;

void Lib_McrdMakePath(s32 chan, s8 *path)
{
    *(McrdPath6 *)path = D_80075EE4;
    path[2] = chan / 16 + '0';
    path[3] = chan % 16 + '0';
}
