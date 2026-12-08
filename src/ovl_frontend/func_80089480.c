#include "common.h"
/** Screen_HiScoreSave_Handler @ 0x80089480 (FRONTEND.OVL) [confirmed]
 * Handler of screen 28 (descriptor 0x80097C00): string Saved Hi Scores OK!, libmcrd
 * (MemCardInit/Exist/Accept/WriteData, MemCard_CreateSaveFile), switch in 0x800747A0; always returns to 22
 * according to fe.md.
 */

typedef struct { u8 b[104]; } Blob;

typedef struct Screen {
    u8 pad00[0x14];
    volatile s32 done;       /* 0x14 */
    u8 pad18[0x04];
    s32 next;                /* 0x1C */
} Screen;

void MemCard_BuildSaveHeader(void);
void MemCardStop(void);
void MemCardStart(void);
void MemCardInit(s32);
void MemCardSync(s32, void *, void *);
void Pad_InitActuators(void);
u32 Frontend_ReadMenuInput(void);
void Text_SetColor(s32);
void MemCardMenu_DrawSaveInfo(void *);
void PadStopCom(void);
void PadStartCom(void);
void MemCardExist(s32);
void MemCardAccept(s32);
void MemCard_ScanDirectory(void);
s32 MemCard_CreateSaveFile(void);
void memset_80042F00(void *, s32, s32);
s16 MemCardOpen(s32, void *, s32);
s16 MemCardWriteData(void *, s32, s32);
s32 MemCardReadData(void *, s32, s32);
void MemCardClose(void);
void printf(const char *, ...);
s16 MemCardFormat(s32);
void Snd_Play(s32, s32);
s32 MemCardMenu_GetReturnScreen(void);

extern u8 Beam_FireBetweenShips[];
extern u8 Weapon_DropMineBehind[];
extern char D_80074788[];
extern s32 D_800569B4;
extern s8 D_800569B8;
extern u8 D_8005C300[];
extern u16 D_8005C36A[];
extern u8 D_800AB308;
extern u8 D_800AB318[];
extern u16 D_800AB790;
extern u8 D_800AB918[];
extern u8 D_800AB997;
extern u8 D_800ABC18[];
extern s8 D_800ABC97;
extern u8 D_800ABF18[];
extern s8 D_800ABF1C;
extern u8 D_800ABF2C;
extern s16 D_800ABF30;
extern s32 D_800ABF34[];
extern s16 D_8011A100;

#define SCREEN_INFO(off) ((void *)(Beam_FireBetweenShips + (off)))

void Screen_HiScoreSave_Handler(Screen *screen, s32 arg1, s32 mode) {
    u32 input;
    s16 result;
    s32 found;

    if (mode == 0) {
        MemCard_BuildSaveHeader();
        D_800AB790 = D_8005C36A[0];
        D_8005C36A[0] = 0x120;
        D_800AB308 = 0;
        return;
    }
    if (mode == 2) {
        MemCardStop();
        MemCardSync(0, D_800ABF18, D_800ABF34);
        Pad_InitActuators();
        D_8005C36A[0] = D_800AB790;
        return;
    }
    if (mode != 1) {
        return;
    }
    input = Frontend_ReadMenuInput();
    Text_SetColor(0x808080);
    switch (D_800AB308) {
    case 0:
        D_800ABF1C = 0;
        MemCardMenu_DrawSaveInfo(SCREEN_INFO(0x18C));
        D_800AB308 = 1;
        break;
    case 1:
        MemCardMenu_DrawSaveInfo(SCREEN_INFO(0x18C));
        D_800AB308 = 2;
        break;
    case 2:
        MemCardMenu_DrawSaveInfo(SCREEN_INFO(0x18C));
        PadStopCom();
        if (D_800569B8 == 0) {
            MemCardInit(0);
            MemCardSync(0, D_800ABF18, D_800ABF34);
            D_800569B8 = 1;
        }
        MemCardStart();
        MemCardSync(0, D_800ABF18, D_800ABF34);
        PadStartCom();
        MemCard_BuildSaveHeader();
        D_800AB308 = 3;
        break;
    case 3:
        MemCardMenu_DrawSaveInfo(SCREEN_INFO(0x18C));
        D_800AB308 = 4;
        break;
    case 4:
        MemCardMenu_DrawSaveInfo(SCREEN_INFO(0x18C));
        D_800AB308 = 5;
        break;
    case 5:
        MemCardMenu_DrawSaveInfo(SCREEN_INFO(0x18C));
        MemCardExist(0);
        MemCardSync(0, D_800ABF18, D_800ABF34);
        if (*(s32 *)((u8 *)&D_800ABF30 + 4) == 4) {
            if (D_800ABF1C++ < 4) {
                D_800AB308 = 1;
                break;
            }
        }
        if (*(s32 *)((u8 *)&D_800ABF30 + 4) == 1) {
            D_800AB308 = 0xFF;
            break;
        }
        MemCardAccept(0);
        MemCardSync(0, D_800ABF18, D_800ABF34);
        if (*(s32 *)((u8 *)&D_800ABF30 + 4) == 4) {
            D_800AB308 = 0xC0;
        } else {
            D_800AB308 = 6;
        }
        break;
    case 6:
        MemCardMenu_DrawSaveInfo(SCREEN_INFO(0x18C));
        MemCard_ScanDirectory();
        if (*(s8 *)(Weapon_DropMineBehind + 0xCC) != 0) {
            D_800AB308 = 0xC8;
        } else if (*(s32 *)(Weapon_DropMineBehind + 0xD0) == 0x1E000) {
            D_800AB308 = 0x1A;
        } else {
            D_800AB308 = 0x1C;
        }
        break;
    case 0x24:
        MemCardMenu_DrawSaveInfo(SCREEN_INFO(0x18C));
        D_800AB308 = 0x25;
        break;
    case 0x25:
        MemCardMenu_DrawSaveInfo(SCREEN_INFO(0x18C));
        D_800AB308 = 0x26;
        break;
    case 0x26:
        MemCardMenu_DrawSaveInfo(SCREEN_INFO(0x18C));
        D_800AB308 = 0x27;
        break;
    case 0x27:
        MemCardMenu_DrawSaveInfo(SCREEN_INFO(0x18C));
        D_800AB308 = 0x28;
        break;
    case 0x28:
        MemCardMenu_DrawSaveInfo(SCREEN_INFO(0x18C));
        if (MemCard_CreateSaveFile() == 0) {
            D_800AB308 = 0x64;
        } else {
            D_800AB308 = 0xC8;
        }
        break;
    case 0xC8:
        MemCardMenu_DrawSaveInfo(SCREEN_INFO(0x18C));
        D_800AB308 = 0xC9;
        break;
    case 0xC9:
        MemCardMenu_DrawSaveInfo(SCREEN_INFO(0x18C));
        D_800AB308 = 0xCA;
        break;
    case 0xCA:
        MemCardMenu_DrawSaveInfo(SCREEN_INFO(0x18C));
        D_800AB308 = 0xCB;
        break;
    case 0xCB:
        MemCardMenu_DrawSaveInfo(SCREEN_INFO(0x18C));
        MemCardExist(0);
        MemCardSync(0, D_800ABF18, D_800ABF34);
        if (*(s32 *)((u8 *)&D_800ABF30 + 4) == 1) {
            D_800AB308 = 0x64;
            break;
        }
        memset_80042F00(D_800AB918, 0, 0x300);
        D_800AB918[0] = 'S';
        D_800AB918[1] = 'A';
        D_800AB918[2] = 'V';
        D_800AB918[3] = 'E';
        *(Blob *)(D_800AB918 + 4) = *(Blob *)D_8005C300;
        D_800ABF2C = 0;
        D_8011A100 = 0;
        do {
            D_800ABF2C += D_800AB918[D_8011A100];
            D_8011A100++;
        } while (D_8011A100 < 0x7F);
        D_800AB997 = D_800ABF2C;
        D_800ABF1C = 0;
    retry:
        found = 0;
        D_800ABF30 = MemCardOpen(0, D_800AB318, 2);
        if (D_800ABF30 == 1) {
            goto fail;
        }
        if (D_800ABF30 == 0) {
            D_800ABF30 = MemCardWriteData(D_800AB918, 0x1F80, 0x80);
            if (D_800ABF30 != 0) {
                MemCardSync(0, D_800ABF18, D_800ABF34);
                if (*(s32 *)((u8 *)&D_800ABF30 + 4) == 0) {
                    if (MemCardReadData(D_800ABC18, 0x1F80, 0x80) != 0) {
                        MemCardSync(0, D_800ABF18, D_800ABF34);
                        if (*(s32 *)((u8 *)&D_800ABF30 + 4) == 0) {
                            MemCardClose();
                            D_800ABF2C = 0;
                            D_8011A100 = 0;
                            do {
                                D_800ABF2C += D_800ABC18[D_8011A100];
                                D_8011A100++;
                            } while (D_8011A100 < 0x7F);
                            if (D_800ABC97 == (s8)D_800ABF2C) {
                                found = 1;
                            }
                            MemCardExist(0);
                            MemCardSync(0, D_800ABF18, D_800ABF34);
                            if (*(s32 *)((u8 *)&D_800ABF30 + 4) == 1) {
                                D_800AB308 = 0x64;
                                break;
                            }
                            goto check;
                        }
                    }
                }
            }
            MemCardClose();
        }
    check:
        if (found == 0) {
            if (D_800ABF1C++ < 6) {
                goto retry;
            }
        fail:
            D_800AB308 = 0x64;
            break;
        }
        printf(D_80074788);
        D_800569B4 = 0;
        D_800AB308 = 0x80;
        break;
    case 0xC0:
        MemCardMenu_DrawSaveInfo(SCREEN_INFO(0xE4));
        MemCardExist(0);
        MemCardSync(0, D_800ABF18, D_800ABF34);
        if (*(s32 *)((u8 *)&D_800ABF30 + 4) == 1) {
            D_800AB308 = 0xFF;
            break;
        }
        if (input & 0x4000) {
            screen->next = 0x16;
            screen->done = 1;
            Snd_Play(0xD5, 0xF);
        }
        if (input & 0x1000) {
            D_800AB308 = 0xC1;
        }
        break;
    case 0xC1:
        MemCardMenu_DrawSaveInfo(SCREEN_INFO(0x114));
        D_800AB308 = 0xC2;
        break;
    case 0xC2:
        MemCardMenu_DrawSaveInfo(SCREEN_INFO(0x114));
        D_800AB308 = 0xC3;
        break;
    case 0xC3:
        MemCardMenu_DrawSaveInfo(SCREEN_INFO(0x114));
        result = MemCardFormat(0);
        MemCardExist(0);
        MemCardSync(0, D_800ABF18, D_800ABF34);
        if (*(s32 *)((u8 *)&D_800ABF30 + 4) == 1) {
            D_800AB308 = 0xFF;
            break;
        }
        if (result == 0) {
            D_800AB308 = 0x24;
        } else {
            D_800AB308 = 0xC4;
        }
        break;
    case 0xC4:
        MemCardMenu_DrawSaveInfo(SCREEN_INFO(0xFC));
        MemCardExist(0);
        MemCardSync(0, D_800ABF18, D_800ABF34);
        if (*(s32 *)((u8 *)&D_800ABF30 + 4) == 1) {
            D_800AB308 = 0xFF;
            break;
        }
        if (input & 0x4000) {
            screen->next = 0x16;
            screen->done = 1;
            Snd_Play(0xD5, 0xF);
        }
        if (input & 0x1000) {
            D_800AB308 = 0xC1;
        }
        break;
    case 0xFF:
        MemCardMenu_DrawSaveInfo(SCREEN_INFO(0x12C));
        MemCardExist(0);
        MemCardSync(0, D_800ABF18, D_800ABF34);
        if (*(s32 *)((u8 *)&D_800ABF30 + 4) != 1) {
            D_800AB308 = 0;
        }
        if (input & 0x1000) {
            screen->next = 0x16;
            screen->done = 1;
            Snd_Play(0xD5, 0xF);
        }
        break;
    case 0x1C:
        MemCardMenu_DrawSaveInfo(SCREEN_INFO(0xC));
        if (input & 0x1000) {
            screen->next = 0x16;
            screen->done = 1;
            Snd_Play(0xD5, 0xF);
        }
        if (input & 0x4000) {
            Snd_Play(0xD5, 0xF);
            D_800AB308 = 0x24;
        }
        MemCardExist(0);
        MemCardSync(0, D_800ABF18, D_800ABF34);
        if (*(s32 *)((u8 *)&D_800ABF30 + 4) == 1) {
            D_800AB308 = 0xFF;
        }
        break;
    case 0x1A:
        MemCardMenu_DrawSaveInfo(SCREEN_INFO(0x174));
        MemCardExist(0);
        MemCardSync(0, D_800ABF18, D_800ABF34);
        if (*(s32 *)((u8 *)&D_800ABF30 + 4) == 1) {
            D_800AB308 = 0xFF;
        }
        if (input & 0x1000) {
            screen->next = 0x16;
            screen->done = 1;
            Snd_Play(0xD5, 0xF);
        }
        if (input & 0x4000) {
            Snd_Play(0xD5, 0xF);
            D_800AB308 = 0;
        }
        break;
    case 0x80:
        MemCardMenu_DrawSaveInfo(SCREEN_INFO(0xB4));
        MemCardSync(0, D_800ABF18, D_800ABF34);
        if (*(s32 *)((u8 *)&D_800ABF30 + 4) == 1) {
            D_800AB308 = 0xFF;
        }
        if (input & 0x4000) {
            screen->next = 0x16;
            screen->done = 1;
            Snd_Play(0xD5, 0xF);
        }
        break;
    case 0x64:
        MemCardMenu_DrawSaveInfo(SCREEN_INFO(0x84));
        if (input & 0x1000) {
            screen->next = 0x16;
            screen->done = 1;
            Snd_Play(0xD5, 0xF);
        }
        break;
    default:
        screen->next = MemCardMenu_GetReturnScreen();
        screen->done = 1;
        Snd_Play(0xD5, 0xF);
        break;
    }
}
