#include "common.h"
/** Game_Main @ 0x8006CFEC (GAME.OVL) [confirmed]
 * Entry of GAME.OVL (state 1 of main): subsystem init, per-frame loop while 0x8005BD10 == 0, shutdown; returns 0
 * (frontend); with exit code 8 restarts the mission
 */

typedef struct GameState {
    void *camera;
    u8 pad4[4];
    s32 score;
    s32 padPrev;
    s32 xaTrack;
    u8 pad14[0x4C - 0x14];
    s32 engineVoices;
    u8 pad50[0xF8 - 0x50];
    s16 fadeActive;
    u8 padFA[0x132 - 0xFA];
    s16 padNumPlayers;
    s16 curPlayer;
    s16 noScript;
    s16 paused;
    s16 noMission;
    u8 pad13C[0x146 - 0x13C];
    s16 ordersPending;
    u8 pad148[0x14E - 0x148];
    s16 viewIndex;
    u8 pad150[0x15E - 0x150];
    s16 ambientFade;
    u8 pad160[0x16C - 0x160];
    s16 spaceDebris;
    u8 pad16E[0x174 - 0x16E];
    s16 frozen;
} GameState;

typedef struct Screen {
    u16 width;
    s16 offsetX;
    u16 height;
    s16 offsetY;
    s16 fogFar;
} Screen;

typedef struct ViewCam {
    u8 pad0[4];
    s32 ship;
    u8 pad8[0xB0 - 8];
} ViewCam;

typedef struct Spark {
    s16 active;
    u8 pad2[0x5C - 2];
} Spark;

typedef struct FontPair { u16 w; u16 h; } FontPair;

typedef struct FontInfo {
    u16 a;
    u16 b;
    u16 c;
    u16 d;
} FontInfo;

typedef struct MissionInfo {
    u8 pad0[0x16];
    u8 hudSet;
    u8 pad17;
    s32 hudFlags;
} MissionInfo;

extern GameState D_80058C98;
extern s16 D_80058DCA;
extern s32 D_80058CA4[];
extern Screen D_8005C368;
extern ViewCam D_8005B538[];
extern Spark D_8005B470[];
extern s32 D_8011A178[];
extern s16 D_8011C53A[];
extern s32 D_8005FA54[];
extern s32 D_8005BD10[];

extern FontInfo *D_800569E4;
extern MissionInfo *D_8011E5E4;
extern s32 D_8004F884;
extern s32 D_800569F0;
extern s32 D_800569BC;
extern s32 D_8005695C;
extern s32 D_80056A9C;
extern s32 D_8005BCF0;
extern s32 D_8005BCF8;
extern s32 D_8005BCFC;
extern s32 D_8005BD00[];
extern s32 D_8005BD0C;
extern u16 D_8005BD1C;
extern s16 D_8005BD64;
extern s16 D_8005C484;
extern s16 D_8005C486;
extern s16 D_8005C488;
extern s16 D_80059056;
extern s16 D_80066F12;
extern s32 D_80115E04;
extern s32 D_80115E0C;
extern s32 D_80115ED4;
extern s32 D_80115ED8;
extern s32 D_80116148;
extern s32 D_8011A0F8;
extern s32 D_8011A100;
extern s32 D_8011A110;
extern s32 D_8011A114;
extern s32 D_8011A13C;
extern s32 D_8011A140;
extern s32 D_8011A164;
extern s32 D_8011A170;
extern s32 D_8011A180;
extern s32 D_8011B42C;
extern s16 D_8011C36C;
extern s16 D_8011DAF6;
extern s32 D_8011E0F8;

void Ai_FreeClassActionLists(void);
void Ai_UpdateCollisionAvoidance(void);
void Ai_UpdateOrders(void);
void Ai_UpdateScriptedFire(void);
void Asteroid_ClearState(void);
void Asteroid_DrawAll(void);
void Asteroid_FreeAll(void);
void Asteroid_UpdateAll(void);
void Backdrop_FreeRingTables(void);
void Backdrop_ResetRingTables(void);
void Beam_FreePool(void);
void Beam_InitPool(void);
void Beam_UpdateAll(void);
void Borg_DrawInterior(void);
void Borg_FreeAdaptation(void);
void Borg_Shutdown(void);
void Borg_UpdateLevel(void);
void Boss_Init(void);
void Boss_Shutdown(void);
void Cam_ApplySavedStates(void);
void Cam_InitAll(void);
void Cam_Update(void *cam);
void Cd_Cancel(s32 a);
void Collision_AllocProbeDirections(void);
void Collision_FreeProbeDirections(void);
void Collision_UpdateAll(void);
void Cutscene_Update(void);
void Cutscene_UpdateSkip(void);
void Fx_AllocGlowDiscQueue(void);
void Fx_ClearFlashLight(void);
void Fx_DrawAll(void);
void Fx_DrawBreakupChunks(void);
void Fx_DrawDebrisModels(void);
void Fx_DrawGlowDiscQueue(void);
void Fx_DrawGlows(void);
void Fx_DrawParticles(void);
void Fx_DrawSparkPool(void);
void Fx_DrawSuns(void);
void Fx_FreeAll(void);
void Fx_FreeParticles(void);
void Fx_FreeSpaceDebris(void);
void Fx_FreeSuns(void);
void Fx_InitAll(void);
void Fx_InitDirectionTables(void);
void Fx_InitParticles(void);
void Fx_InitSpaceDebris(void);
void Fx_InitSparkPool(void);
void Fx_InitSprites(void);
void Fx_InitWreckSeams(void);
void Fx_ResetGlows(void);
void Fx_ResetSparkTrails(s32 n);
void Fx_ResetSuns(void);
void Fx_ShutdownSparkPool(void);
void Fx_ShutdownWreckSeams(void);
void Fx_UpdateScreenFlash(void);
void Fx_UpdateSpaceDebris(void);
void Game_DrawSplitDivider(s32 view);
void Game_EmptyFrameHook(void);
void Game_EmptyInitHook(void);
void Game_EmptyShutdownHook(void);
void Game_EmptyUpdateHook(void);
void Game_PauseMenu(void);
void Game_ResetGlobals(void);
void Game_RestoreSavedOptions(void);
void Game_SetupSplitViewport(s32 view);
void Game_StopMediaStreams(void);
void Gfx_AllocPrimBuffers(s32 size);
void Gfx_BeginFrame(void);
void Gfx_ClearVram(s32 a, s32 b);
void Gfx_DrawScreenFade(void);
void Gfx_EndFrame(void);
void Gfx_FreeFontAtlas(void);
void Gfx_FreePrimBuffers(void);
void Gfx_LoadFontAndVramImage(s32 a, s32 b, s32 c);
void Gfx_PresentEmptyFrame(void);
void Gfx_SetClearColor(s32 r, s32 g, s32 b);
void Gfx_SetLetterbox(s32 on);
void Gfx_UpdateAmbientColorFade(void);
void Gfx_UpdateFreePrimSpace(void);
void Hud_Draw(void);
void Hud_DrawOtherPlayerMarker(s32 a);
void Hud_FreeSprites(void);
void Hud_Init(void);
void Hud_LoadSprites(s32 set, s32 flags);
void Hud_UpdateIncomingWarning(void);
void Light_InitDefaults(void);
void LoadScreen_Start(void);
void LoadScreen_Stop(void);
void Mission_FreeData(s32 a);
void Mission_FreeDynamicEntities(void);
void Mission_FreeRuntime(void);
void Mission_LoadDataAndModels(s32 id);
void Mission_LoadExtraModels(void);
void Mission_LoadObjectivesText(void);
void Mission_PostLoadInit(void);
void Mission_ResetState(void);
void Model_FreeAll(void);
void Model_FreeTextureTables(void);
void Model_ResetAll(void);
void Movie_Stop(void);
void Msg_Reset(void);
void Msg_Update(void);
void Nebula_Free(void);
void Nebula_Init(void);
void Obj_DestroyAll(void);
void Obj_DrawEngineMeshes(void);
void Obj_InitAttachments(void);
void Obj_InitPool(void);
void Obj_RenderAll(void);
void Obj_UpdateAll(void);
void Obj_UpdateAttachments(void);
void Pad_CheckQuitCombo(void);
void Pad_StopVibration(void);
void Pad_Update(void);
void Pad_UpdateControlConfig(void);
void Path_InitHermiteTables(void);
void PauseMenu_InitLayout(void);
void Pickup_Reset(void);
void Pickup_UpdateSpawner(void);
void Player_InitStates(void);
void Player_MoveShip(s32 ship, s32 player);
void Player_UpdateControl(void);
void Player_UpdateEnergy(void);
void Player_UpdateShieldDomeContact(void);
s32 Proj_GetNearestIncoming(s32 player);
void Proj_InitPool(void);
void Proj_ResetIncoming(void);
void Proj_SavePrevPositions(void);
void Proj_ShutdownPool(void);
void Proj_UpdateAll(void);
void Radar_Init(void);
void Reticle_Init(void);
void Reticle_Render(void);
s32 Script_BuildProximityWatches(s32 a);
void Script_InitProximityWatches(s32 n);
void Script_UpdateProximityWatches(void);
void Script_UpdateThreads(void);
void SetBackColor(s32 r, s32 g, s32 b);
void SetFogFar(s32 a, s32 b);
void SetGeomOffset(s32 x, s32 y);
s32 SetSp(s32 sp);
void Shield_FreeHits(void);
s32 Shield_GetColor(s32 a);
void Shield_InitHits(void);
void Shield_UpdateDomeAndDrawHits(void);
void Ship_UpdateAllPerViewport(void);
void Sky_Draw(void);
void Snd_InitGameAudio(void);
void Snd_LoadBank(s32 bank);
s32 Snd_PollBankLoad(void);
void Snd_RecoverVoices(void);
void Snd_SetEngineVoiceCount(s32 n);
void Snd_StopAll(void);
void Snd_UnloadBank(void);
void Snd_UpdateNearbyEngines(void);
void Snd_UpdatePlayerEngine(void);
void Snd_UpdateSfxDucking(void);
void Stars_Draw(void);
void Stars_DrawDust(void);
void Stars_Free(void);
void Stars_Init(s32 n);
void Text_DrawCentered(s32 text, s32 y);
void Text_Init(s32 a, s32 b);
void Text_SetColor(s32 c);
void Text_SetFont(s32 f);
void Trail_UpdateAll(void);
void Versus_Init(void);
void Versus_PlacePlayerShip(s32 ship, s32 player);
void Versus_SpawnPlayerShips(void);
void Voice_InitIdTable(void);
void Voice_Reset(void);
void Voice_Update(void);
void Vram_AddPages(s32 pages);
void Vram_Reset(void);
void Vram_SetClutArea(s32 a, s32 b, s32 c);
void WeaponType_InitCounters(void);
void WeaponType_UpdateCounters(s32 n);
void Weapon_PatchDefinitions(void);
void Xa_FadeOut(s32 a);
s32 Xa_Play(s32 track, s32 b, s32 c, s32 d, s32 e);
void Fx_FreeGlowDiscQueue(void);
void srand(s32 seed);

s32 Game_Main(void) {
    s32 seed;
    s16 t;
    FontInfo *font;
    s32 n;
    s32 m;
    s32 w;
    s32 v;

restart:
        D_8011A110 = 0;
        D_8011A13C = 0;
        D_8011A114 = 0;
        D_8011A140 = 0;
        Game_StopMediaStreams();
        D_800569F0 = 1;
        Cam_InitAll();
        Game_ResetGlobals();
        Nebula_Init();
        if ((u32)(D_8005BCF8 - 0xF7) < 9 || D_8005BD00[0] != 0) {
            D_80115E0C = 2;
            switch (D_8005BCF8) {
            case 0xF8:
            case 0xFA:
                D_8011A100 = 0x21800;
                break;
            case 0xFB:
                D_8011A100 = 0x26C00;
                break;
            default:
                D_8011A100 = 0x26000;
                break;
            }
        } else {
            D_80115E0C = 1;
            switch (D_8005BCF8) {
            case 0xDC:
                D_8011A100 = 0x1AC00;
                break;
            case 0xDF:
                D_8011A100 = 0x1CC00;
                break;
            case 0xE4:
                D_8011A100 = 0x18000;
                break;
            case 0xEF:
                D_8011A100 = 0x18800;
                break;
            default:
                D_8011A100 = 0x18C00;
                break;
            }
        }
        Gfx_AllocPrimBuffers(D_8011A100);
        Model_ResetAll();
        Stars_Init(D_80115E0C == 1 ? 0x28A : 0xF0);
        Player_InitStates();
        Obj_InitPool();
        Mission_LoadObjectivesText();
        LoadScreen_Start();
        Gfx_LoadFontAndVramImage(0xB, 0xC, 0xC0);
        Vram_SetClutArea(0x2B0, 0, 0xFF);
        font = D_800569E4;
        v = font->a;
        do { } while (0);
        w = font->b;
        font->c = v;
        font->d = w;
        Text_Init(0x72, w);
        Snd_LoadBank(D_8005BD0C);
        while (Snd_PollBankLoad() == 0) {
        }
        Voice_InitIdTable();
        Vram_Reset();
        Vram_AddPages(0xFF00F800);
        if (D_8005BD00[0] != 0) {
            D_80115E04 = D_8005BD00[0];
            Versus_Init();
        } else if (D_8005BCF8 != 0) {
            D_80115E04 = D_8005BCF8;
        } else {
            D_80058C98.paused = 1;
            D_80115E04 = D_8005BCFC;
        }
        seed = 0x5A6B7C8D;
        D_800569BC = 0;
        D_8005695C = seed;
        srand(0x5A6B7C8D);
        Backdrop_ResetRingTables();
        Proj_ResetIncoming();
        Path_InitHermiteTables();
        Radar_Init();
        D_8011E0F8 = 0;
        Fx_ClearFlashLight();
        Reticle_Init();
        Hud_Init();
        Fx_InitSprites();
        Fx_InitDirectionTables();
        Nebula_Init();
        Asteroid_ClearState();
        Msg_Reset();
        Fx_ResetGlows();
        Obj_InitAttachments();
        Pickup_Reset();
        Fx_InitSpaceDebris();
        Boss_Init();
        WeaponType_InitCounters();
        Shield_InitHits();
        Voice_Reset();
        Mission_ResetState();
        if (D_80058C98.noMission == 0) {
            D_80058C98.score = 0;
            Mission_LoadDataAndModels(D_80115E04);
            Weapon_PatchDefinitions();
            Mission_LoadExtraModels();
        }
        LoadScreen_Stop();
        if (D_8005BD00[0] != 0) {
            Versus_SpawnPlayerShips();
        }
        Gfx_SetClearColor(0, 0, 0);
        SetFogFar(5, D_8005C368.fogFar);
        SetBackColor(D_8005C484, D_8005C486, D_8005C488);
        Collision_AllocProbeDirections();
        Light_InitDefaults();
        Fx_ResetSuns();
        if (D_80058C98.noMission == 0) {
            Snd_InitGameAudio();
            Mission_PostLoadInit();
            Script_InitProximityWatches(Script_BuildProximityWatches(0) & 0xFFFF);
            Hud_LoadSprites(D_8011E5E4->hudSet, D_8011E5E4->hudFlags);
        }
        if (D_8005BD00[0] != 0) {
            Versus_PlacePlayerShip(D_80115ED4, 0);
            Versus_PlacePlayerShip(D_80115ED8, 1);
        }
        Model_FreeTextureTables();
        Proj_InitPool();
        Fx_InitSparkPool();
        Fx_InitAll();
        Beam_InitPool();
        Game_EmptyInitHook();
        Fx_AllocGlowDiscQueue();
        Fx_InitParticles();
        PauseMenu_InitLayout();
        Fx_InitWreckSeams();
        D_8005695C = seed;
        D_800569BC = 0;
        D_80058C98.score = 0;
        Vram_Reset();
        Snd_SetEngineVoiceCount(D_80058C98.engineVoices);
        if (D_80058C98.xaTrack != 0) {
            D_80058C98.xaTrack = Xa_Play(D_80058C98.xaTrack, D_8005BD1C, 1, 0, 1);
        }
        D_80059056 = 1;
        while (D_8005BD10[0] == 0) {
            Snd_UpdateSfxDucking();
            Voice_Update();
            Pad_UpdateControlConfig();
            D_8011A0F8 = SetSp(0x1F8003F0);
            if (D_8011C53A[0] != 0) {
                t = D_8011C53A[0] - 1;
                D_8011C53A[0] = t;
                if (t == 1) {
                    SetGeomOffset(D_8005C368.offsetX, D_8005C368.offsetY);
                }
                if (D_8011C53A[0] == 0) {
                    Gfx_SetLetterbox(0);
                }
            }
            D_80058C98.curPlayer = 0;
            v = (s32)&D_8005B538[0];
            D_80058C98.camera = (void *)v;
            D_80058C98.viewIndex = 0;
            D_8005B538[0].ship = D_80115ED4;
            m = D_80058DCA;
            if (m == 1 || D_8011C36C != 0) {
                D_8005C368.offsetX = (s16)D_8005C368.width >> 1;
                D_8005C368.offsetY = (s16)D_8005C368.height >> 1;
            } else if (D_8005BD64 != 0) {
                D_8005C368.offsetX = (s16)D_8005C368.width >> 2;
                D_8005C368.offsetY = (s16)D_8005C368.height >> 1;
            } else {
                D_8005C368.offsetX = (s16)D_8005C368.width >> 1;
                D_8005C368.offsetY = (s16)D_8005C368.height >> 2;
            }
            WeaponType_UpdateCounters(m);
            D_80066F12 = 0;
            D_8011A100 = 0;
            if (D_80058DCA > 0) {
                n = D_80058C98.padNumPlayers;
                do {
                    if (D_8005B470[D_8011A100].active != 0) {
                        D_80066F12 = 1;
                        Fx_ResetSparkTrails(n);
                        break;
                    }
                    D_8011A100++;
                } while (D_8011A100 < n);
            }
            Cam_ApplySavedStates();
            if (D_8011C36C != 0) {
                Cutscene_Update();
            }
            Cam_Update(D_80058C98.camera);
            Pad_Update();
            Gfx_BeginFrame();
            if (D_80058C98.frozen == 0) {
                D_80116148 = D_80058C98.score;
                if (D_80058C98.noScript == 0) {
                    Script_UpdateThreads();
                    Script_UpdateProximityWatches();
                }
                if (D_8011B42C != 0) {
                    Cutscene_UpdateSkip();
                }
                if (D_80058C98.ordersPending != 0 && D_80058C98.noScript == 0) {
                    Ai_UpdateOrders();
                    D_80058C98.ordersPending = 0;
                }
            }
            if (D_80058C98.paused != 0 && D_8011C36C == 0) {
                SetSp(D_8011A0F8);
                Gfx_EndFrame();
                D_8005BD10[0] = 9;
                break;
            }
            Ai_UpdateCollisionAvoidance();
            Obj_UpdateAll();
            Borg_UpdateLevel();
            if (D_80058C98.noMission == 0) {
                Player_MoveShip(D_80115ED4, 0);
                if (D_80058DCA == 2) {
                    Player_MoveShip(D_80115ED8, 1);
                }
            }
            Asteroid_UpdateAll();
            Ai_UpdateScriptedFire();
            Obj_UpdateAttachments();
            if (D_80058CA4[0] != D_80058C98.score) {
                D_80058CA4[0] = D_80058C98.score;
            }
            if (D_8011C36C != 0) {
                D_8011A170 = 1;
            } else {
                D_8011A170 = D_80058DCA;
            }
            Proj_SavePrevPositions();
            for (D_8011A180 = 0; D_8011A180 < D_8011A170; D_8011A180++) {
                D_80058C98.camera = &D_8005B538[D_8011A180];
                if (D_8011A170 == 2) {
                    Game_SetupSplitViewport(D_8011A180);
                    Pickup_UpdateSpawner();
                }
                Player_UpdateShieldDomeContact();
                if (D_80058C98.fadeActive != 0) {
                    Gfx_DrawScreenFade();
                }
                D_8011A178[D_80058C98.curPlayer] = Proj_GetNearestIncoming(D_80058C98.curPlayer);
                Ship_UpdateAllPerViewport();
                if (D_80058C98.frozen == 0) {
                    Player_UpdateControl();
                }
                if (D_80058C98.noMission == 0) {
                    Snd_UpdatePlayerEngine();
                    Snd_UpdateNearbyEngines();
                    Snd_RecoverVoices();
                }
                Player_UpdateEnergy();
                if (D_8011A164 == 0) {
                    Fx_DrawSuns();
                }
                Proj_UpdateAll();
                Beam_UpdateAll();
                if (D_80058C98.noMission == 0) {
                    Hud_Draw();
                }
                Reticle_Render();
                Msg_Update();
                Fx_DrawParticles();
                if (D_80058C98.frozen == 0) {
                    Fx_DrawGlows();
                    Game_EmptyFrameHook();
                    Trail_UpdateAll();
                }
                Game_EmptyUpdateHook();
                Fx_DrawSparkPool();
                SetSp(D_8011A0F8);
                Asteroid_DrawAll();
                if (D_80058C98.spaceDebris != 0) {
                    Fx_UpdateSpaceDebris();
                }
                Obj_RenderAll();
                Borg_DrawInterior();
                Obj_DrawEngineMeshes();
                Fx_DrawBreakupChunks();
                D_8011A0F8 = SetSp(0x1F8003F0);
                if (D_80058C98.frozen == 0) {
                    Fx_UpdateScreenFlash();
                    if (D_80058C98.ambientFade != 0) {
                        Gfx_UpdateAmbientColorFade();
                    }
                }
                Shield_UpdateDomeAndDrawHits();
                Fx_DrawAll();
                SetSp(D_8011A0F8);
                Fx_DrawDebrisModels();
                D_8011A0F8 = SetSp(0x1F8003F0);
                Fx_DrawGlowDiscQueue();
                D_8005FA54[0] = D_8011A164;
                if (D_8011A164 != 0) {
                    D_8005FA54[-1] = Shield_GetColor(D_8011A164);
                }
                if (D_8011DAF6 == 0) {
                    Sky_Draw();
                }
                if (D_8011A170 >= 2) {
                    Game_DrawSplitDivider(D_8011A180);
                    Hud_DrawOtherPlayerMarker(0);
                }
                if (D_8011A164 == 0) {
                    Stars_Draw();
                } else {
                    Stars_DrawDust();
                }
                Pad_CheckQuitCombo();
            }
            Collision_UpdateAll();
            Gfx_UpdateFreePrimSpace();
            SetSp(D_8011A0F8);
            Hud_UpdateIncomingWarning();
            if (D_80058C98.paused != 0 && (D_800569BC & 0x10)) {
                Text_SetFont(2);
                Text_SetColor(0x808080);
                Text_DrawCentered(D_8004F884, 0xF);
            }
            Gfx_EndFrame();
            if (D_8005BD10[0] != 0) {
                break;
            }
            if (D_80058C98.paused == 0) {
                Game_PauseMenu();
            }
        }
        Pad_StopVibration();
        D_80056A9C = 1;
        *(u16 *)0x1F801D8C = 0xFFFF;
        *(u16 *)0x1F801D8E = 0xFFFF;
        Snd_StopAll();
        Snd_UnloadBank();
        Movie_Stop();
        if (D_80058C98.xaTrack != 0) {
            Xa_FadeOut(1);
            D_80058C98.xaTrack = 0;
        }
        Gfx_PresentEmptyFrame();
        Gfx_ClearVram(1, 1);
        Fx_FreeParticles();
        Fx_FreeGlowDiscQueue();
        Game_EmptyShutdownHook();
        Beam_FreePool();
        Fx_FreeAll();
        Fx_ShutdownSparkPool();
        Proj_ShutdownPool();
        Obj_DestroyAll();
        Fx_ShutdownWreckSeams();
        Backdrop_FreeRingTables();
        Asteroid_FreeAll();
        Ai_FreeClassActionLists();
        Mission_FreeRuntime();
        Nebula_Free();
        Fx_FreeSpaceDebris();
        Collision_FreeProbeDirections();
        Fx_FreeSuns();
        Borg_Shutdown();
        Shield_FreeHits();
        Hud_FreeSprites();
        Borg_FreeAdaptation();
        Boss_Shutdown();
        Mission_FreeDynamicEntities();
        Mission_FreeData(1);
        Gfx_FreeFontAtlas();
        Stars_Free();
        Model_FreeAll();
        Snd_UnloadBank();
        Gfx_FreePrimBuffers();
        Cd_Cancel(0);
    if (D_8005BD10[0] == 8) goto restart;
    D_8005BCF0 += D_80058C98.score;
    Game_RestoreSavedOptions();
    Game_StopMediaStreams();
    return 0;
}
