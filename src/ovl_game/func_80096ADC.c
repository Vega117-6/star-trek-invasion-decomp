#include "common.h"
/** Mission_LoadData @ 0x80096ADC (GAME.OVL) [confirmed]
 * Res_Load(a0=mission file id, 0, 0), returns 0x80096AF4 (recognized by the invasion.mission-override filter,
 * F053), then 22 Mission_ReadSection calls (count 8011c2xx / pointer: ship types 8011c2fc, weapons 8011c308,
 * triggers 8011c2a0, bytecode 8011c2b0, etc.), then Mission_FixupPointers, Script_AllocStateTables,
 * Mission_ResolveReferences, Script_Init; returns the buffer. Only caller Mission_LoadModels.
 */

s32 Mission_FixupPointers();
s32 Mission_ReadSection(s32 *, void *, s32, void *);
s32 Mission_ResolveReferences();
s32 Res_Load(char *, s32, s32);
s32 Script_AllocStateTables();
s32 Script_Init();
extern s32 D_80115F98, D_80115FA0, D_8011C24A, D_8011C24C, D_8011C250, D_8011C258, D_8011C25C, D_8011C260;
extern s32 D_8011C268, D_8011C26C, D_8011C26E, D_8011C270, D_8011C278, D_8011C280, D_8011C284, D_8011C286;
extern s32 D_8011C288, D_8011C28C, D_8011C290, D_8011C292, D_8011C294, D_8011C298, D_8011C29C, D_8011C2A0;
extern s32 D_8011C2AC, D_8011C2B0, D_8011C2B8, D_8011C2BC, D_8011C2C0, D_8011C2C4, D_8011C2C8, D_8011C2E0;
extern s32 D_8011C2E4, D_8011C2E8, D_8011C2EC, D_8011C2F0, D_8011C2F4, D_8011C2F8, D_8011C304, D_8011C308;
extern s32 D_8011C30C, D_8011C310, g_ShipTypes;

s32 Mission_LoadData(char *name) {
    s32 cursor;
    s32 tmp;
    s32 data;

    data = Res_Load(name, 0, 0);
    cursor = data;
    Mission_ReadSection(&cursor, &tmp, data, &D_80115F98);
    Mission_ReadSection(&cursor, &D_8011C2C4, data, &D_8011C268);
    Mission_ReadSection(&cursor, &D_8011C30C, data, &D_8011C310);
    Mission_ReadSection(&cursor, &D_8011C2F8, data, &g_ShipTypes);
    Mission_ReadSection(&cursor, &D_8011C2E0, data, &D_8011C2E4);
    Mission_ReadSection(&cursor, &D_8011C284, data, &D_8011C288);
    Mission_ReadSection(&cursor, &D_8011C298, data, &D_8011C2A0);
    Mission_ReadSection(&cursor, &D_8011C2AC, data, &D_8011C2B0);
    Mission_ReadSection(&cursor, &D_8011C292, data, &D_8011C29C);
    Mission_ReadSection(&cursor, &D_8011C2F0, data, &D_8011C2F4);
    Mission_ReadSection(&cursor, &D_8011C2B8, data, &D_8011C2BC);
    Mission_ReadSection(&cursor, &D_8011C24A, data, &D_8011C250);
    Mission_ReadSection(&cursor, &D_8011C2E8, data, &D_8011C2EC);
    Mission_ReadSection(&cursor, &D_8011C286, data, &D_8011C28C);
    Mission_ReadSection(&cursor, &D_8011C304, data, &D_8011C308);
    Mission_ReadSection(&cursor, &D_8011C26E, data, &D_8011C278);
    Mission_ReadSection(&cursor, &D_8011C290, data, &D_8011C294);
    Mission_ReadSection(&cursor, &D_8011C258, data, &D_8011C25C);
    Mission_ReadSection(&cursor, &D_8011C26C, data, &D_8011C270);
    Mission_ReadSection(&cursor, &D_80115FA0, data, &D_8011C2C0);
    Mission_ReadSection(&cursor, &D_8011C24C, data, &D_8011C280);
    Mission_ReadSection(&cursor, &D_8011C2C8, data, &D_8011C260);
    Mission_FixupPointers();
    Script_AllocStateTables();
    Mission_ResolveReferences();
    Script_Init();
    return data;
}
