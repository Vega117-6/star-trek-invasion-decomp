/** MemCardOpen @ 0x80091C6C (FRONTEND.OVL) [confirmed]
 * PsyQ libmcrd: open('bu00:'+name, flag); string 'Access Denied. : file already open.'
 */
#include "common.h"

typedef struct McFile { s32 busy; s32 result; s32 step; s32 chan; s32 fd; s32 offset; s32 size; void *buf; char path[64]; } McFile;
extern char D_80075D74[], D_80075E1C[];
s32 printf(const char *, ...);
char *strcat(char *, const char *);
void Lib_McrdPushEvent(void (*)(void), ...);
void Lib_McrdAcceptEvent(void);
void Lib_McrdClearEvents(void);
void Lib_McrdMakePath(s32, char *);
s32 MemCardCallback(s32);
s32 MemCardSync(s32, s32, s32 *);
s32 open(char *, s32);
extern McFile D_800AFBC8;
extern s32 D_800AFBD4;
extern s32 D_800AFC1C;
extern s32 D_800AFBD8;
s32 MemCardOpen(s32 chan, char *name, s32 mode)
{
  s32 *f = (s32 *) (((((u32) (&D_800AFBD8)) >> 31) >> 1) | ((u32) (&D_800AFBD8)));
  s32 *path;
  McFile *g;
  s32 r;
  s32 i = 0;
  s32 k3;
  s32 *new_var;
  s32 *new_var2;
  s32 k5;
  s32 res;
  if ((*f) >= 0)
  {
    printf(D_80075E1C);
    return -1;
  }
  chan += ((u32)name >> 31 >> 1);
  path = f + 4;
  Lib_McrdMakePath(chan, (char *) path);
  strcat((char *) path, name);
  f[-1] = chan;
  g = (McFile *) ((u32)(f - 4) | ((u32)path >> 31 >> 1));
  f = (s32 *) (2 | ((u32)path >> 31 >> 1));
  new_var2 = f;
  k3 = 3;
  k5 = 5;
  do
  {
    Lib_McrdClearEvents();
    path[-4] = open((char *) path, mode | 0x8000);
    new_var = path;
    if (new_var[-4] >= 0)
    {
      goto ok;
    }
    {
      D_800AFC1C = MemCardCallback(0);
      if (new_var[-8] > 0)
      {
        printf(D_80075D74);
      }
      else
      {
        path[-8] = (s32) new_var2;
        g->result = 0;
        g->step = 0;
        D_800AFBD4 = chan;
        Lib_McrdPushEvent(Lib_McrdAcceptEvent);
      }
      MemCardSync(0, 0, &r);
      MemCardCallback(D_800AFC1C);
    }
    res = r;
    if (res != k3)
    {
      if (((int) res) != new_var2)
      {
        break;
      }
      if ((++i) >= 5)
      {
        break;
      }
    }
  }
  while (1);
  if (!res)
  {
    r = k5;
  }
  return r;
  ok:
  return 0;

}
