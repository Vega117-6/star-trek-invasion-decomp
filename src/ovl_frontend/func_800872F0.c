/** Screen_MemCard_Handler @ 0x800872F0 (FRONTEND.OVL) [confirmed]
 * Handler of screen 13 (descriptor 0x80097BDC): strings Select A File To Save To / Select A File To Load /
 * Empty, calls MemCardInit/Exist/Accept/Open/ReadData/WriteData, MemCard_CreateSaveFile,
 * Settings_LoadFromGlobals/StoreToGlobals, exits with MemCardMenu_GetReturnScreen.
 */
#include "common.h"

typedef struct {
    u8 pad0[8];
    s8 a;
    s8 b;
} McSrc;

typedef struct {
    u8 pad0[0x10];
    McSrc *src;
    volatile s32 done;
    s32 unk18;
    s32 next;
    u8 pad20[0x34 - 0x20];
    s16 *pos0;
    s16 *pos1;
} McScreen;

void Cd_Pause(void);
void Cd_Resume(void);
void Settings_StoreToGlobals(void *);
void Settings_LoadFromGlobals(McScreen *);
void MemCard_BuildSaveHeader(void);
void MemCardStop(void);
void MemCardStart(void);
void MemCardInit(s32);
s32 MemCardSync(s32, s32 *, s32 *);
void MemCardExist(s32);
void MemCardAccept(s32);
s32 MemCardOpen(s32, char *, s32);
s32 MemCardReadData(void *, s32, s32);
s32 MemCardWriteData(void *, s32, s32);
void MemCardClose(void);
s32 MemCardFormat(s32);
void Pad_InitActuators(void);
void PadStopCom(void);
void PadStartCom(void);
s32 Frontend_ReadMenuInput(void);
void Text_SetColor(s32);
void MemCardMenu_DrawSaveInfo(void *);
s32 MemCardMenu_GetReturnScreen(void);
void MemCard_ScanDirectory(void);
s32 MemCard_CreateSaveFile(void);
void Snd_Play(s32, s32);
void Text_DrawCentered(char *, s32);
void Gfx_DrawRectF4(s32, s32, s32, s32, s32, s32, s32);
s32 sprintf(char *, const char *, ...);
s16 Campaign_GetCompletionPercent(void);
void *memset_80042F00(void *, s32, s32);
void *memcpy(void *, const void *, s32);
void Snd_SetSfxVolume(u16);
void Xa_SetVolume(s32, u16);
void Snd_SetCdVolume(u16);

extern u8 D_800AB308;
extern s16 D_800AB790;
extern s16 D_8005C36A[];
extern s16 D_8005C368;
#define SCREEN_X (*(s16 *)((u8 *)&D_8005C368 + 2))
extern u8 D_800AAA18[];
extern s32 D_800ABF18[];
extern s32 D_800ABF34[];
extern s8 D_800ABF1C;
extern s8 D_800569B8;
extern s8 D_80094EC8;
extern s32 D_80094ECC;
extern s16 D_800ABF2E;
extern s16 D_800ABF30;
/* result read through an expression different from the argument */
#define MC_RESULT (*(s32 *)((u8 *)&D_800ABF30 + 4))
extern s16 D_800ABF24;
extern s8 D_800ABF2C;
extern s16 D_800AB7D8;
extern s16 D_80094F10;
extern s16 D_8011A100;
extern s32 D_80056B1C;
extern char D_800AB318[];
extern s8 D_800AB898[8][16];
extern u8 D_800AB918[];
extern s8 D_800ABC18[0x300];
extern char D_800AB7E8[];
extern char D_8007437C[];
extern s32 D_800AB808;
extern s32 D_800AB80C;
extern s32 D_800AB810;
extern char *D_80098538;
extern char *D_8009853C;
extern char *D_80098540;
extern char *D_80098544;
extern char *D_80098548;
extern u8 D_8005BCE8[];
extern s16 D_8005BD2C;
extern s16 D_8005BD2E[];
extern struct { u16 v; } D_8005BDA6;
extern struct { s32 v; } D_800ABF4C;
extern struct { s16 x, y; } D_8005BD50;
extern struct { u16 v; } D_8005BD18;
extern u16 D_8005BD1C;
extern s16 D_8005BD5C;

extern u8 D_80094F64[];
extern u8 D_80094F7C[];
extern u8 D_80094F94[];
extern u8 D_80094FAC[];
extern u8 D_80094FC4[];
extern u8 D_80094FDC[];
extern u8 D_80094FF4[];
extern u8 D_8009500C[];
extern u8 D_80095024[];
extern u8 D_8009503C[];
extern u8 D_80095054[];
extern u8 D_8009506C[];
extern u8 D_80095084[];
extern u8 D_8009509C[];
extern u8 D_800950B4[];
extern u8 D_800950CC[];
extern u8 D_800950E4[];
extern u8 D_800950FC[];

void Screen_MemCard_Handler(McScreen *screen, s32 unused, s32 phase) {
    s32 input;
    s16 pct;
    s16 r;
    s16 old[2];
    char *s;
    s32 off;
    McSrc *src;
    s16 v;

    if (phase == 0) {
        Cd_Pause();
        Settings_StoreToGlobals(D_800AAA18);
        MemCard_BuildSaveHeader();
        D_800AB790 = D_8005C36A[0];
        D_8005C36A[0] = 0x120;
        D_800AB308 = 0;
    } else if (phase == 2) {
        MemCardStop();
        MemCardSync(0, D_800ABF18, D_800ABF34);
        Pad_InitActuators();
        SCREEN_X = D_800AB790;
        Cd_Resume();
    } else if (phase == 1) {
        input = Frontend_ReadMenuInput();
        Text_SetColor(0x808080);
        switch (D_800AB308) {
        case 0:
            MemCardMenu_DrawSaveInfo(D_80094F64);
            D_800AB308 = 1;
            D_800ABF1C = 0;
            break;
        case 1:
            MemCardMenu_DrawSaveInfo(D_80094F64);
            D_800AB308 = 2;
            break;
        case 2:
            PadStopCom();
            if (D_800569B8 == 0) {
                MemCardInit(0);
                MemCardSync(0, D_800ABF18, D_800ABF34);
                D_800569B8 = 1;
            }
            MemCardStart();
            MemCardSync(0, D_800ABF18, D_800ABF34);
            PadStartCom();
            MemCardMenu_DrawSaveInfo(D_80094F64);
            Settings_StoreToGlobals(D_800AAA18);
            MemCard_BuildSaveHeader();
            D_800AB308 = 3;
            break;
        case 3:
            MemCardMenu_DrawSaveInfo(D_80094F64);
            D_800AB308 = 4;
            break;
        case 4:
            MemCardMenu_DrawSaveInfo(D_80094F64);
            D_800AB308 = 5;
            break;
        case 5:
            MemCardMenu_DrawSaveInfo(D_80094F64);
            MemCardExist(0);
            MemCardSync(0, D_800ABF18, D_800ABF34);
            if (MC_RESULT == 4) {
                if (D_800ABF1C++ < 4) {
                    D_800AB308 = 1;
                    break;
                }
            }
            if (MC_RESULT == 1) {
                D_800AB308 = 0xFF;
                break;
            }
            MemCardAccept(0);
            MemCardSync(0, D_800ABF18, D_800ABF34);
            if (MC_RESULT == 4) {
                D_800AB308 = 0xC0;
            } else {
                D_800AB308 = 6;
            }
            break;
        case 6:
            MemCard_ScanDirectory();
            if (D_80094EC8 != 0) {
                if (D_800ABF2E == 0x14) {
                    D_800AB308 = 0x18;
                } else {
                    D_800AB308 = 10;
                }
            } else if (D_80094ECC == 0x1E000) {
                D_800AB308 = 0x1A;
            } else {
                D_800AB308 = 0x1C;
            }
            break;
        case 10:
            MemCardMenu_DrawSaveInfo(D_80094F7C);
            MemCardExist(0);
            MemCardSync(0, D_800ABF18, D_800ABF34);
            if (MC_RESULT == 1) {
                D_800AB308 = 0xFF;
                break;
            }
            if (input & 0x4000) {
                Snd_Play(0xD5, 0xF);
                D_800AB308 = 0x16;
            }
            if (input & 0x8000) {
                Snd_Play(0xD5, 0xF);
                D_800AB308 = 0x18;
            }
            if (input & 0x1000) {
                screen->next = MemCardMenu_GetReturnScreen();
                screen->done = 1;
                Snd_Play(0xD5, 0xF);
            }
            break;
        case 0x1C:
            MemCardMenu_DrawSaveInfo(D_80094F94);
            if (input & 0x1000) {
                screen->next = MemCardMenu_GetReturnScreen();
                screen->done = 1;
                Snd_Play(0xD5, 0xF);
            }
            if (input & 0x4000) {
                Snd_Play(0xD5, 0xF);
                D_800AB308 = 0x24;
            }
            MemCardExist(0);
            MemCardSync(0, D_800ABF18, D_800ABF34);
            if (MC_RESULT == 1) {
                D_800AB308 = 0xFF;
            }
            break;
        case 0x24:
            MemCardMenu_DrawSaveInfo(D_80094FAC);
            D_800AB308 = 0x25;
            break;
        case 0x25:
            MemCardMenu_DrawSaveInfo(D_80094FAC);
            D_800AB308 = 0x26;
            break;
        case 0x26:
            MemCardMenu_DrawSaveInfo(D_80094FAC);
            D_800AB308 = 0x27;
            break;
        case 0x27:
            MemCardMenu_DrawSaveInfo(D_80094FAC);
            D_800AB308 = 0x28;
            break;
        case 0x28:
            if (MemCard_CreateSaveFile() == 0) {
                D_800AB308 = 100;
            } else if (D_800ABF2E == 0x14) {
                D_800AB308 = 0x18;
            } else {
                D_800AB308 = 10;
            }
            break;
        case 0x18:
            D_800ABF30 = MemCardOpen(0, D_800AB318, 1);
            MemCardSync(0, D_800ABF18, D_800ABF34);
            MemCardReadData(D_800AB898, 0x200, 0x80);
            MemCardSync(0, D_800ABF18, D_800ABF34);
            MemCardClose();
            MemCardExist(0);
            MemCardSync(0, D_800ABF18, D_800ABF34);
            if (MC_RESULT == 1) {
                D_800AB308 = 0xFF;
            }
            D_800AB308 = 0x19;
            D_800AB7D8 = D_80094F10;
            break;
        case 0x19:
            Text_DrawCentered(D_80098540, 0x2D);
            if (input & 0x40) {
                Snd_Play(0xBB, 0xF);
                D_800AB7D8++;
            }
            if (input & 0x10) {
                Snd_Play(0xBB, 0xF);
                D_800AB7D8--;
            }
            D_800AB7D8 &= 7;
            Gfx_DrawRectF4(SCREEN_X - 100, D_800AB7D8 * 16 + 0x3E, 200, 16, 0x800000, 1, D_80056B1C + 0x28);
            for (D_8011A100 = 0; D_8011A100 < 8; D_8011A100++) {
                off = D_8011A100 * 16;
                Text_DrawCentered(((s8 *)D_800AB898)[off] != 0 ? (char *)D_800AB898 + off : D_80098548, off + 0x41);
            }
            Text_DrawCentered(D_80098538, 0xCD);
            MemCardExist(0);
            MemCardSync(0, D_800ABF18, D_800ABF34);
            if (MC_RESULT == 1) {
                D_800AB308 = 0xFF;
                break;
            }
            if (input & 0x1000) {
                screen->next = MemCardMenu_GetReturnScreen();
                screen->done = 1;
                Snd_Play(0xD5, 0xF);
            }
            if (input & 0x4000) {
                Snd_Play(0xD5, 0xF);
                if (D_800AB898[D_800AB7D8][0] != 0) {
                    D_800AB308 = 0x32;
                } else {
                    D_800AB308 = 0x33;
                }
            }
            break;
        case 0x33:
            MemCardMenu_DrawSaveInfo(D_80094FC4);
            if (input & 0x1000) {
                Snd_Play(0xD5, 0xF);
                D_800AB308 = 0x19;
            }
            if (input & 0x4000) {
                Snd_Play(0xD5, 0xF);
                D_800AB308 = 0x38;
            }
            MemCardExist(0);
            MemCardSync(0, D_800ABF18, D_800ABF34);
            if (MC_RESULT == 1) {
                D_800AB308 = 0xFF;
            }
            break;
        case 0x32:
            MemCardMenu_DrawSaveInfo(D_80094FDC);
            if (input & 0x4000) {
                Snd_Play(0xD5, 0xF);
                D_800AB308 = 0x19;
            }
            if (input & 0x1000) {
                Snd_Play(0xD5, 0xF);
                D_800AB308 = 0x38;
            }
            MemCardExist(0);
            MemCardSync(0, D_800ABF18, D_800ABF34);
            if (MC_RESULT == 1) {
                D_800AB308 = 0xFF;
            }
            break;
        case 0x38:
            MemCardMenu_DrawSaveInfo(D_80094FF4);
            D_800AB308 = 0x39;
            break;
        case 0x39:
            MemCardMenu_DrawSaveInfo(D_80094FF4);
            D_800AB308 = 0x3A;
            break;
        case 0x3A:
            MemCardMenu_DrawSaveInfo(D_80094FF4);
            sprintf(D_800AB7E8, D_8007437C, D_800AB808);
            D_800AB898[D_800AB7D8][0] = D_800AB7E8[0];
            D_800AB898[D_800AB7D8][1] = D_800AB7E8[1];
            D_800AB898[D_800AB7D8][2] = ':';
            sprintf(D_800AB7E8, D_8007437C, D_800AB80C);
            D_800AB898[D_800AB7D8][3] = D_800AB7E8[0];
            D_800AB898[D_800AB7D8][4] = D_800AB7E8[1];
            D_800AB898[D_800AB7D8][5] = ':';
            sprintf(D_800AB7E8, D_8007437C, D_800AB810);
            D_800AB898[D_800AB7D8][6] = D_800AB7E8[0];
            D_800AB898[D_800AB7D8][7] = D_800AB7E8[1];
            D_800AB898[D_800AB7D8][8] = ' ';
            D_800AB898[D_800AB7D8][9] = ' ';
            D_800AB898[D_800AB7D8][10] = ' ';
            pct = Campaign_GetCompletionPercent();
            if (pct < 100) {
                D_800AB898[D_800AB7D8][11] = pct / 10 + '0';
                D_800AB898[D_800AB7D8][12] = pct % 10 + '0';
                D_800AB898[D_800AB7D8][13] = '%';
            } else {
                D_800AB898[D_800AB7D8][11] = '1';
                D_800AB898[D_800AB7D8][12] = '0';
                D_800AB898[D_800AB7D8][13] = '0';
                D_800AB898[D_800AB7D8][14] = '%';
            }
            D_800ABF30 = MemCardOpen(0, D_800AB318, 2);
            if (D_800ABF30 == 1) {
                D_800AB308 = 100;
                break;
            }
            if (D_800ABF30 != 0) {
                MemCardClose();
                D_800AB308 = 100;
                break;
            }
            D_800ABF30 = MemCardWriteData(D_800AB898, 0x200, 0x80);
            if (D_800ABF30 == 0) {
                MemCardClose();
                D_800AB308 = 100;
                break;
            }
            MemCardSync(0, D_800ABF18, D_800ABF34);
            if (MC_RESULT != 0) {
                MemCardClose();
                D_800AB308 = 100;
                break;
            }
            D_800ABF30 = MemCardWriteData(D_800AB918, D_800AB7D8 * 0x300 + 0x300, 0x300);
            if (D_800ABF30 == 0) {
                MemCardClose();
                D_800AB308 = 100;
                break;
            }
            MemCardSync(0, D_800ABF18, D_800ABF34);
            if (MC_RESULT != 0) {
                MemCardClose();
                D_800AB308 = 100;
                break;
            }
            MemCardSync(0, D_800ABF18, D_800ABF34);
            MemCardClose();
            MemCardExist(0);
            MemCardSync(0, D_800ABF18, D_800ABF34);
            if (MC_RESULT == 1) {
                D_800AB308 = 100;
                break;
            }
            if (MC_RESULT != 0) {
                MemCardClose();
                D_800AB308 = 100;
                break;
            }
                                            D_800ABF1C = 0;
        save_retry:
            memset_80042F00(D_800ABC18, 0, 0x300);
            D_800ABF30 = MemCardOpen(0, D_800AB318, 1);
            MemCardReadData(D_800ABC18, D_800AB7D8 * 0x300 + 0x300, 0x300);
            MemCardSync(0, D_800ABF18, D_800ABF34);
            MemCardClose();
            D_800ABF2C = 0;
            for (D_8011A100 = 0; D_8011A100 < 0x2FF; D_8011A100++) {
                D_800ABF2C += D_800ABC18[D_8011A100];
            }
            MemCardExist(0);
            MemCardSync(0, D_800ABF18, D_800ABF34);
            if (MC_RESULT == 1) {
                D_800AB308 = 100;
                break;
            }
            if (D_800ABC18[0x2FF] == D_800ABF2C) goto save_ok;
            if (D_800ABF1C++ < 6) goto save_retry;
            D_800AB308 = 100;
            break;
        save_ok:
            D_800AB308 = 0x80;
            break;
        case 100:
            MemCardMenu_DrawSaveInfo(D_8009500C);
            if (input & 0x1000) {
                screen->next = MemCardMenu_GetReturnScreen();
                screen->done = 1;
                Snd_Play(0xD5, 0xF);
            }
            break;
        case 0x80:
            MemCardMenu_DrawSaveInfo(D_8009503C);
            D_80094F10 = D_800AB7D8;
            MemCardSync(0, D_800ABF18, D_800ABF34);
            if (MC_RESULT == 1) {
                D_800AB308 = 0xFF;
            }
            if (input & 0x4000) {
                screen->next = MemCardMenu_GetReturnScreen();
                screen->done = 1;
                Snd_Play(0xD5, 0xF);
            }
            break;
        case 0xC0:
            MemCardMenu_DrawSaveInfo(D_8009506C);
            MemCardExist(0);
            MemCardSync(0, D_800ABF18, D_800ABF34);
            if (MC_RESULT == 1) {
                D_800AB308 = 0xFF;
                break;
            }
            if (input & 0x4000) {
                screen->next = MemCardMenu_GetReturnScreen();
                screen->done = 1;
                Snd_Play(0xD5, 0xF);
            }
            if (input & 0x1000) {
                D_800AB308 = 0xC1;
            }
            break;
        case 0xC1:
            MemCardMenu_DrawSaveInfo(D_8009509C);
            D_800AB308 = 0xC2;
            break;
        case 0xC2:
            MemCardMenu_DrawSaveInfo(D_8009509C);
            D_800AB308 = 0xC3;
            break;
        case 0xC3:
            MemCardMenu_DrawSaveInfo(D_8009509C);
            r = MemCardFormat(0);
            MemCardExist(0);
            MemCardSync(0, D_800ABF18, D_800ABF34);
            if (MC_RESULT == 1) {
                D_800AB308 = 0xFF;
                break;
            }
            if (r == 0) {
                D_800AB308 = 0x24;
            } else {
                D_800AB308 = 0xC4;
            }
            break;
        case 0xC4:
            MemCardMenu_DrawSaveInfo(D_80095084);
            MemCardExist(0);
            MemCardSync(0, D_800ABF18, D_800ABF34);
            if (MC_RESULT == 1) {
                D_800AB308 = 0xFF;
                break;
            }
            if (input & 0x4000) {
                screen->next = MemCardMenu_GetReturnScreen();
                screen->done = 1;
                Snd_Play(0xD5, 0xF);
            }
            if (input & 0x1000) {
                D_800AB308 = 0xC1;
            }
            break;
        case 0xFF:
            MemCardMenu_DrawSaveInfo(D_800950B4);
            MemCardExist(0);
            MemCardSync(0, D_800ABF18, D_800ABF34);
            if (MC_RESULT != 1) {
                D_800AB308 = 0;
            }
            if (input & 0x1000) {
                screen->next = MemCardMenu_GetReturnScreen();
                screen->done = 1;
                Snd_Play(0xD5, 0xF);
            }
            break;
        case 0x16:
            D_800ABF30 = MemCardOpen(0, D_800AB318, 1);
            MemCardReadData(D_800AB898, 0x200, 0x80);
            MemCardSync(0, D_800ABF18, D_800ABF34);
            MemCardClose();
            MemCardExist(0);
            MemCardSync(0, D_800ABF18, D_800ABF34);
            if (MC_RESULT == 1) {
                D_800AB308 = 0xFF;
            }
            D_800AB308 = 0x29;
            D_800AB7D8 = D_80094F10;
            break;
        case 0x29:
            Text_DrawCentered(D_80098544, 0x2D);
            if (input & 0x40) {
                Snd_Play(0xBB, 0xF);
                D_800AB7D8++;
            }
            if (input & 0x10) {
                Snd_Play(0xBB, 0xF);
                D_800AB7D8--;
            }
            D_800AB7D8 &= 7;
            Gfx_DrawRectF4(SCREEN_X - 100, D_800AB7D8 * 16 + 0x3E, 200, 16, 0x800000, 1, D_80056B1C + 0x28);
            for (D_8011A100 = 0; D_8011A100 < 8; D_8011A100++) {
                off = D_8011A100 * 16;
                Text_DrawCentered(((s8 *)D_800AB898)[off] != 0 ? (char *)D_800AB898 + off : D_80098548, off + 0x41);
            }
            Text_DrawCentered(D_8009853C, 0xCD);
            MemCardExist(0);
            MemCardSync(0, D_800ABF18, D_800ABF34);
            if (MC_RESULT == 1) {
                D_800AB308 = 0xFF;
                break;
            }
            if (input & 0x1000) {
                screen->next = MemCardMenu_GetReturnScreen();
                screen->done = 1;
                Snd_Play(0xD5, 0xF);
            }
            if (input & 0x4000) {
                Snd_Play(0xD5, 0xF);
                if (D_800AB898[D_800AB7D8][0] == 0) {
                    D_800AB308 = 0x2A;
                } else {
                    D_800AB308 = 0x2B;
                }
            }
            break;
        case 0x2A:
            MemCardMenu_DrawSaveInfo(D_800950CC);
            MemCardExist(0);
            MemCardSync(0, D_800ABF18, D_800ABF34);
            if (MC_RESULT == 1) {
                D_800AB308 = 0xFF;
                break;
            }
            if (input & 0x1000) {
                Snd_Play(0xD5, 0xF);
                D_800AB308 = 0x29;
            }
            break;
        case 0x2B:
            MemCardMenu_DrawSaveInfo(D_800950E4);
            D_800AB308 = 0x2C;
            break;
        case 0x2C:
            MemCardMenu_DrawSaveInfo(D_800950E4);
            D_800AB308 = 0x2D;
            break;
        case 0x2D:
            MemCardMenu_DrawSaveInfo(D_800950E4);
            D_800AB308 = 0x2E;
            break;
        case 0x2E:
            MemCardMenu_DrawSaveInfo(D_800950E4);
            D_800ABF1C = 0;
        load_retry:
            memset_80042F00(D_800ABC18, 0, 0x300);
            D_800ABF30 = MemCardOpen(0, D_800AB318, 1);
            MemCardReadData(D_800ABC18, D_800AB7D8 * 0x300 + 0x300, 0x300);
            MemCardSync(0, D_800ABF18, D_800ABF34);
            if (MC_RESULT == 1) goto load_fail;
            if (MC_RESULT != 0) {
                MemCardClose();
            } else {
                MemCardClose();
                D_800ABF2C = 0;
                for (D_8011A100 = 0; D_8011A100 < 0x2FF; D_8011A100++) {
                    D_800ABF2C += D_800ABC18[D_8011A100];
                }
                MemCardExist(0);
                MemCardSync(0, D_800ABF18, D_800ABF34);
                if (MC_RESULT == 1) goto load_fail;
                if (D_800ABC18[0x2FF] == D_800ABF2C) goto load_ok;
            }
            if (D_800ABF1C++ < 6) goto load_retry;
        load_fail:
            D_800AB308 = 0x30;
            break;
        load_ok:
            src = screen->src;
            v = src->a;
            old[0] = v;
            if (old[0] >= 3) {
                old[0] = v - 1;
            }
            v = src->b;
            old[1] = v;
            if (old[1] >= 3) {
                old[1] = v - 1;
            }
            memcpy(D_8005BCE8, D_800ABC18, D_800ABF24);
            if (D_8005BD2C >= 3) {
                if (old[0] < 3) {
                    D_8005BD2C -= 3;
                }
            } else if (old[0] >= 3) {
                D_8005BD2C += 3;
            }
            if (D_8005BD2E[0] >= 3) {
                if (old[1] < 3) {
                    D_8005BD2E[0] -= 3;
                }
            } else if (old[1] >= 3) {
                D_8005BD2E[0] += 3;
            }
            Settings_LoadFromGlobals(screen);
            D_800ABF4C.v = D_8005BDA6.v;
            screen->pos0[4] = D_8005BD50.x;
            screen->pos0[5] = D_8005BD50.y;
            screen->pos1[4] = D_8005BD50.x;
            screen->pos1[5] = D_8005BD50.y;
            Snd_SetSfxVolume(D_8005BD18.v);
            Xa_SetVolume(0, D_8005BD1C);
            Snd_SetCdVolume(D_8005BD1C);
            D_800AB308 = 0x31;
            break;
        case 0x30:
            MemCardMenu_DrawSaveInfo(D_80095024);
            if (input & 0x1000) {
                screen->next = MemCardMenu_GetReturnScreen();
                screen->done = 1;
                Snd_Play(0xD5, 0xF);
            }
            break;
        case 0x31:
            MemCardMenu_DrawSaveInfo(D_80095054);
            D_80094F10 = D_800AB7D8;
            MemCardExist(0);
            MemCardSync(0, D_800ABF18, D_800ABF34);
            if (MC_RESULT == 1) {
                D_800AB308 = 0xFF;
                break;
            }
            if (input & 0x4000) {
                screen->next = 1;
                D_8005BD5C = 1;
                screen->done = 1;
                Snd_Play(0xD5, 0xF);
            }
            break;
        case 0x1A:
            MemCardMenu_DrawSaveInfo(D_800950FC);
            MemCardExist(0);
            MemCardSync(0, D_800ABF18, D_800ABF34);
            if (MC_RESULT == 1) {
                D_800AB308 = 0xFF;
            }
            if (input & 0x1000) {
                screen->next = MemCardMenu_GetReturnScreen();
                screen->done = 1;
                Snd_Play(0xD5, 0xF);
            }
            if (input & 0x4000) {
                Snd_Play(0xD5, 0xF);
                D_800AB308 = 0;
            }
            break;
        default:
            screen->next = MemCardMenu_GetReturnScreen();
            screen->done = 1;
            Snd_Play(0xD5, 0xF);
            break;
        }
    }
}
