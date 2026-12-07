/** Beam_UpdateBolts @ 0x800EAB9C (GAME.OVL) [confirmed]
 * List type 3 (8011E520): kills at life +0x9C==0 or on detach (+0xB8) with +0x98<=2*+0xB4; while growing +0x94
 * += +0xB4 up to +0xB0 then +0xB8=1 and the segment advances along +0x40 by +0xB4>>12; draws Beam_ProjectBolt
 * and Fx_DrawGlowSprite 0xFF8080 if +0x90.
 */
#include "common.h"

typedef struct BoltOwner {
    u8 pad0[0x14];
    s32 x;
    s32 y;
    s32 z;
} BoltOwner;

typedef struct Bolt {
    s32 active;
    u8 pad4[4];
    s32 flags;
    u8 pad0C[8];
    BoltOwner *owner;
    s32 matrix;
    s32 pos[3];
    u8 pad28[0x18];
    s32 vel[3];
    u8 pad4C[0x24];
    u8 start[0x10];
    u8 end[0x10];
    s32 glow;
    s32 progress;
    s32 length;
    s32 life;
    u8 padA0[0x10];
    s32 limit;
    s32 speed;
    s32 state;
    u8 padBC[0xC];
    u8 projData[0x24];
    struct Bolt *next;
} Bolt;

extern s16 D_80058DCC;
extern s16 D_8005C370;

void ApplyMatrixLV(s32, void *, void *);
void Beam_Kill(Bolt *);
s32 Beam_ProjectBolt(void *, void *, s32, s32, s32 *, s32 *, u32 *, void *);
void Fx_DrawGlowSprite(s32 *, u32, s32, s32);

void Beam_UpdateBolts(Bolt *bolt)
{
  s32 screen[2];
  s32 dx;
  s32 dy;
  s32 dz;
  s32 vz;
  s32 len;
  s32 x;
  s32 y;
  s32 z;
  s32 visible;
  u32 depth;
  s32 result;
  s32 size;
  s32 flags;
  s32 g;
  s32 life;
  s32 state;
  s32 progress;
  s32 limit;
  BoltOwner *owner;
  if (bolt != 0)
  {
    do
    {
      if (bolt->active != 0)
      {
        life = bolt->life;
        bolt->flags &= 0xFFFF7FFF;
        if ((life != 0) && ((bolt->state == 0) || ((bolt->speed * 2) < bolt->length)))
        {
          if (D_80058DCC == 0)
          {
            bolt->life = life - 1;
            switch (bolt->state)
            {
              case 0:
                limit = bolt->limit;
                progress = bolt->progress + bolt->speed;
                bolt->progress = progress;
                if (limit < progress)
              {
                flags = bolt->flags;
                owner = bolt->owner;
                bolt->state = 1;
                bolt->progress = limit;
                g = flags & (~1);
                bolt->flags = g;
                if (flags & 2)
                {
                  bolt->flags = g & (~2);
                  ApplyMatrixLV(bolt->matrix, bolt->vel, bolt->vel);
                }
                ApplyMatrixLV(bolt->matrix, bolt->pos, bolt->pos);
                bolt->pos[0] += owner->x;
                bolt->pos[1] += owner->y;
                bolt->pos[2] += owner->z;
              }
                break;

              case 1:
                dx = bolt->vel[0] * (*((volatile s32 *) (&bolt->speed)));
                dy = bolt->vel[1] * (*((volatile s32 *) (&bolt->speed)));
                vz = *((volatile s32 *) (&bolt->vel[2]));
                len = *((volatile s32 *) (&bolt->length));
                z = *((volatile s32 *) (&bolt->speed));
                y = *((volatile s32 *) (&bolt->pos[1]));
                x = *((volatile s32 *) (&bolt->pos[0]));
                dz = vz * z;
                bolt->progress = len;
                bolt->pos[0] = x + (dx >> 12);
                bolt->pos[1] = y + (dy >> 12);
                bolt->pos[2] = (*((volatile s32 *) (&bolt->pos[2]))) + (dz >> 12);
                break;

            }

          }
          result = Beam_ProjectBolt(bolt->start, bolt->end, 0xAFC8, 0x1D4C0, screen, &visible, &depth, bolt->projData);
          if (visible != 0)
          {
            bolt->flags |= 0x8000;
            if ((bolt->glow != 0) && (result & 2))
            {
              size = ((s32) (((D_8005C370 << 16) / depth) * 0xC8)) >> 16;
              if (size > 0x20)
              {
                size = 0x20;
              }
              Fx_DrawGlowSprite(screen, depth, size, 0xFF8080);
            }
          }
        }
        else
        {
          Beam_Kill(bolt);
        }
      }
      bolt = bolt->next;
    }
    while (bolt != 0);
  }
}
