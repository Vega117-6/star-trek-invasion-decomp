#include "common.h"
/** MemCard_BuildSaveHeader @ 0x80086E28 (FRONTEND.OVL) [confirmed]
 * Prepares the save buffer 0x800AB918 with checksum, file name 'BASLUS-00924STARTREK'+'%.2d', header 'SC' 0x11
 * with icon (0x80094E28) and title 'Star Trek Invasion' in Shift-JIS, play time 0x8005BCF0 in h/m/s
 */

typedef struct { char b[32]; } B32;
typedef struct { char b[64]; } B64;
typedef struct { char b[128]; } B128;
extern void memset_80042F00(void *, int, int);
extern void memcpy(void *, void *, int);
extern unsigned short MemCard_AsciiToSjis(int);
extern int D_8005BCF0;
extern short D_8005BDA6[];
extern B32 D_80074364;
typedef struct { char p0[0x2C]; B32 clut; B128 icon; char flag; int size; signed char name[32]; } Src;
extern Src Weapon_DropMineBehind;
extern volatile char D_80094EC8;
extern B128 D_80094E48;

extern B32 D_800AB318;
typedef struct { char magic[4]; B64 title; char pad[28]; B32 clut; B128 icon; } Hdr;
extern Hdr D_800AB338;
extern B64 D_800AB798;
extern int D_800AB808, D_800AB80C, D_800AB810;
extern char D_800AB818[];
extern char D_800AB898[];
extern unsigned char D_800AB918[];
extern unsigned char D_800ABC17;
extern short D_800ABF24;
extern unsigned char D_800ABF2C;
extern int D_800ABF4C;
extern short D_8011A100;

void MemCard_BuildSaveHeader(void)
{
    unsigned short c;
    unsigned char sum;

    D_800ABF24 = 0xC0;
    memset_80042F00(D_800AB918, 0, 0x300);
    D_8005BDA6[0] = D_800ABF4C;
    memcpy(D_800AB918, (char *)D_8005BDA6 - 0xBE, D_800ABF24);
    D_800ABF2C = 0;
    D_8011A100 = 0;
    do {
        D_800ABF2C = sum = D_800ABF2C + D_800AB918[D_8011A100];
    } while (++D_8011A100 < 0x2FF);
    D_800ABC17 = sum;
    D_80094EC8 = 0;
    D_800AB808 = D_8005BCF0 / 3600;
    D_800AB80C = D_8005BCF0 / 60 - D_800AB808 * 60;
    D_800AB810 = D_8005BCF0 % 60;
    D_800AB318 = D_80074364;
    Weapon_DropMineBehind.size = 0x1E000;
    memset_80042F00(D_800AB818, 0, 0x80);
    memset_80042F00(&D_800AB798, 0, 0x40);
    memset_80042F00(D_800AB898, 0, 0x80);
    D_800AB338.magic[0] = 'S';
    D_800AB338.magic[1] = 'C';
    D_800AB338.magic[2] = 0x11;
    D_800AB338.magic[3] = 1;
    D_800AB338.clut = Weapon_DropMineBehind.clut;
    D_800AB338.icon = D_80094E48;
    for (D_8011A100 = 0; D_8011A100 < 0x20; D_8011A100++) {
        if (Weapon_DropMineBehind.name[D_8011A100] == 0) break;
        c = MemCard_AsciiToSjis((unsigned char)Weapon_DropMineBehind.name[D_8011A100]);
        D_800AB798.b[D_8011A100 * 2] = c >> 8;
        D_800AB798.b[D_8011A100 * 2 + 1] = c;
    }
    D_800AB338.title = D_800AB798;
}
