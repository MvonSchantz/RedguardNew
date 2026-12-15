
#include "redguard.h"
#include "3dobjman.h"
#include "fileio.h"
#include "heapman.h"
#include "log.h"
#include "main.h"
#include "map.h"
#include "memory.h"
#include "mnumain.h"
#include "obj_bld.h"
#include "obj_fman.h"
#include "obj_sys.h"
#include "system.h"

#include <windows.h>

#include "3dlib.h"
#include "3dfx.h"
#include "andyvid.h"
#include "animate.h"
#include "anchor.h"
#include "bsfile5.h"
#include "camera.h"
#include "candle.h"
#include "codeobj.h"
#include "combat.h"
#include "cheats.h"
#include "collide.h"
#include "compass.h"
#include "console.h"
#include "control.h"
#include "credits.h"
#include "debug.h"
#include "dialog.h"
#include "disk.h"
#include "DosEmulation.h"
#include "effects.h"
#include "flags.h"
#include "fx.h"
#include "fxtex.h"
#include "fxlights.h"
#include "gentask.h"
#include "ini.h"
#include "item.h"
#include "keyboard.h"
#include "logbook.h"
#include "main.h"
#include "mapfam.h"
#include "mnuinv.h"
#include "mprintf.h"
#include "node.h"
#include "nodeput.h"
#include "object.h"
#include "parse.h"
#include "physics.h"
#include "player.h"
#include "pvolist.h"
#include "quote.h"
#include "rai.h"
#include "rain.h"
#include "rope.h"
#include "rtx.h"
#include "savegame.h"
#include "session.h"
#include "shell.h"
#include "sky.h"
#include "smacker.h"
#include "spheres.h"
#include "surface.h"
#include "speed.h"
#include "task.h"
#include "transfer.h"
#include "usermark.h"
#include "world.h"
#include "xngine.h"
#include "WatcomEmulation.h"
#include "KeyboardEmulation.h"
#include "io.h"
#include "sys/stat.h"
#include "direct.h"

// Address: 0x001A3FA7
ThreeDManagerSettings1A3FA7 rec3DManagerSettings1A3FA7 = { 1000, 5000, 255, 2 };

// Address: 0x001A3FC7
IntPoint recZeroPosition1A3FC7;

// Address: 0x001A3FD3
int i3DManagerDummyManager;

// Address: 0x001A3FD7
static char strs3DManagerDummyObjectFile[12] = "MKCRATE1.3D";
char *str3DManagerDummyObjectFile1A3FD7 = strs3DManagerDummyObjectFile;

// Address: 0x001A404B
int b3DManagerOpen1A404B = TRUE;

// Address: 0x001A6ECB
int dw3DManager1A6ECB;

// Address: 0x001A6ED3
int dw3DManagerFlags1A6ED3;

// Address: 0x001E9EE4
int dw3DManagerHeapBytes1E9EE4;

// Address: 0x0005231E
int Open3DManager(int iMaxObjects, int iHeapBytes, int iBufferBytes)
{
    LOG_INCOMPLETE_FUNCTION()

    if (i3DManagerDummyManager == 1)
    {
        return iMaxObjects;
    }

    CloseObjectManager();

    SetObjectManagerRedirect(1, (void *)AllocateMemoryChecked);
    Log("GENERAL.LOG", "Open3dManager( %d, %d, %d ) Redirect malloc error status: %s",
        iMaxObjects, iHeapBytes, iBufferBytes, strObjectManagerOrErrorDescription[GetObjectManagerError()]);

    SetObjectManagerRedirect(2, (void *)FreeMemoryChecked);
    Log("GENERAL.LOG", "Open3dManager( %d, %d, %d ) Redirect free error status: %s",
        iMaxObjects, iHeapBytes, iBufferBytes, strObjectManagerOrErrorDescription[GetObjectManagerError()]);

    SetObjectManagerRedirect(3, (void *)FileExists);
    SetObjectManagerRedirect(4, (void *)GetFileSizeByName);

    Log("GENERAL.LOG", "Open3dManager( %d, %d, %d ) Opening the manager", iMaxObjects, iHeapBytes, iBufferBytes);

    dw3DManagerHeapBytes1E9EE4 = iHeapBytes;

    if (OpenObjectManager(iMaxObjects, iHeapBytes, 50000) == 0)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "3dobjman.c");
        SysExit(37);
    }

    Log("GENERAL.LOG", "Open3dManager( %d, %d, %d ) Checking heap", iMaxObjects, iHeapBytes, iBufferBytes);

    if (CheckMenuSystem() == 0)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "3dobjman.c");
        SysExit(115);
    }

    Set3DManagerFlags(32, FALSE);

    Set3DManagerFlags(4, FALSE);
    if (GetObjectManagerError() != 0)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "3dobjman.c");
        SysExit(45);
    }

    Set3DManagerFlags(16, FALSE);
    if (GetObjectManagerError() != 0)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "3dobjman.c");
        SysExit(45);
    }

    return Set3DManagerFlags(128, TRUE);
}

// Address: 0x000539E6
int GetFileSizeByName(char *strFileName)
{
    LOG_INCOMPLETE_FUNCTION()

    FILE *file;
    int iSize;

    file = fopenRedguard(strFileName, "rb");
    if (file == NULL)
    {
        return 0;
    }

    fseek(file, 0, SEEK_END);
    iSize = ftell(file);
    CloseFile(file);

    return iSize;
}

// Address: 0x000B9AA5
int Set3DManagerFlags(int iBits, int bSet)
{
    LOG_INCOMPLETE_FUNCTION()

    if (bSet != 0)
    {
        dw3DManagerFlags1A6ED3 |= iBits;
    }
    else
    {
        dw3DManagerFlags1A6ED3 &= ~iBits;
    }

    return dw3DManagerFlags1A6ED3;
}

// Address: 0x000B9A83
// Address: 0x000B9A83
int Get3DManager1A6ECB_B9A83()
{
    LOG_INCOMPLETE_FUNCTION()

    return dw3DManager1A6ECB;
}

// Address: 0x000B9AE7
// Address: 0x000B9AE7
int Get3DManager1A6ECB_B9AE7()
{
    LOG_INCOMPLETE_FUNCTION()

    return dw3DManager1A6ECB;
}

// Address: 0x001A406F
int iScreenResolutionB;

// Address: 0x001A4070
int rgTestMapWorldList1A4070[27];

// Address: 0x001E9F78
int iMainLoopFrame1E9F78;

// Address: 0x001E9F18
int dwTestMapListIndex1E9F18;

// Address: 0x001E9F1C
int dwTestMapTickBase1E9F1C;

// Address: 0x001E9F20
int dwTestMapCountdown1E9F20;

// Address: 0x001E9F30
int dwMainloopMenuRequest1E9F30;

// Address: 0x001E9F34
int dwMainloopDebugRequest1E9F34;

// Address: 0x001E9F3C
int dwMainloopInventoryRequest1E9F3C;

// Address: 0x001E9F44
int dwMainloopSavedDisableText1E9F44;

// Address: 0x001E9F58
int iFadeValue;

// Address: 0x001E9F60
struct BitmapEntry *pvMainloopSplashBitmap1E9F60;

// Address: 0x001E9F70
struct BitmapEntry *pvMainloopSplashBitmap21E9F70;

// Address: 0x001E9F7C
int dwMainloopExitState1E9F7C;

// Address: 0x001A419C
int bSceneTransition1A419C;

// Address: 0x001A41A0
int iFrameStepAccumulator1A41A0;

// Address: 0x001A41A4
int milliseconds;

// Address: 0x001A41A8
int dwFrameLockActive1A41A8;

// Address: 0x001A642A


// Address: 0x00053E15
int MainLoop()
{
    LOG_INCOMPLETE_FUNCTION()

    int iSavedSoftwareInterrupt = iDebugSoftwareInterrupt;
    int iAnimationFinished;
    int iGridIndex;
    int16_t iPlayerControlResult;
    IntPoint *pvLocation;
    char *strInkIni;
    struct MapGridRecord *pvGrid;

    iFadeValue = -256;
    iMainLoopFrame1E9F78 = 0;
    if (CheckForCommandLineParameter("slog") != NULL)
    {
        BuildSurfaceConfigRegistry(strsCommandLineArguments[1]);
    }
    if (iDebugEnableLogs == 3)
    {
        iDebugEnableLogs = 2;
    }
    else if (iDebugEnableLogs == 5)
    {
        iDebugEnableLogs = 4;
    }
    if (bRtxTextMode1A5B44 == 1)
    {
        RtxRestoreMode();
    }
    WriteLogHeader("MAINLOOP.LOG");
    pvTextBuffer2006A0 = NULL;
    pvTextFont2006A4 = pvRedSelFont;
    if (iSystemStartFade == 1)
    {
        SetGraphicsFlag();
    }
    if (iScreenResolutionB != -1)
    {
        iScreenResolution = iScreenResolutionB;
        iScreenResolutionB = -1;
        SwitchScreenMode(iScreenResolution);
    }
    Pre_Light_Entire_World();
    DrawLoadingBar(100, 100);
    Log("MAINLOOP.LOG", "Beginning mainloop");
    SetFullPaletteBuffer(pvXnginePaletteBuffer1A3659);
    recInkColors1A7006.iLight = (unsigned char)FindTextColor(0x3F, 0x3F, 0x3F);
    recInkColors1A7006.iDark = (unsigned char)FindTextColor(0, 0, 0);
    strInkIni = ReadIniFileString("system.ini", "system", "normal_ink");
    if (strInkIni != NULL && *strInkIni != 0)
    {
        if (atoi_(strInkIni) != 0)
        {
            recInkColors1A7006.iSelected = recInkColors1A7006.iDark;
        }
        else
        {
            recInkColors1A7006.iSelected = recInkColors1A7006.iLight;
        }
    }
    else
    {
        recInkColors1A7006.iSelected = recInkColors1A7006.iDark;
    }
    if (iSystemStartFade == 0)
    {
        iFadeValue = 0;
        PushText(pvRedSelFont, 0, 1, strTextBuffer200CB8);
        SetFadeValue(pvXnginePaletteBuffer1A3659);
        Init3dfxSurface(0, 0);
    }
    iPlayerCollideObjectCount1EFC0C = 0;
    pwMapGridRemapActiveCell1A3796 = NULL;
    iDebugSoftwareBreak = 0;
    perhaps_bExitFlag1A4067 = 1;
    pvMainloopSplashBitmap1E9F60 = NULL;
    iMainLoopFrame1E9F78 = 0;
    perhaps_dwItemFlag1EA9E8 = 0;
    pvRtxEntry1A4231 = NULL;
    dwMainloopExitState1E9F7C = 0;
    ResetMapSystem();
    iPlayerFlag1A38B1 = 0;
    perhaps_iPlayerDeathFrameCount1A38B9 = 0;
    perhaps_iPlayerDeathAnimationGroup1A38B5 = 0;
    recFrameTimingState1EEBF4.iFrameStepPublished = 0;
    iUnknown1A1E0F = 0;
    iUnknown1A1E13 = 0;
    if (bRainSystemOpen1A6FAF != 0)
    {
        FillRainSystemDrops();
    }
    SetFirstSoundEffectHandle(7);
    recFrameRateState1A461C.iForcedFrameCount = 12;
    bFrameTimingRestoreBlocked1A4670 = 0;
    iDragonBreathFireballDelay1F0598 = 0;
    iFrameStepAccumulator1A41A0 = 0;
    recUnknownTriple1DE9F0.iUnknown0 = pvPlayerObject->recPosition.iX;
    recUnknownTriple1DE9F0.iUnknown4 = pvPlayerObject->recPosition.iY;
    recUnknownTriple1DE9F0.iUnknown8 = pvPlayerObject->recPosition.iZ;
    if (pBitmapEntryGameBitmapChain1A4DC9 == NULL && strSystemGameBitmap != NULL)
    {
        iBitmapBindingPending1A3179 = 1;
        pBitmapEntryGameBitmapChain1A4DC9 = OpenBitmap(strSystemGameBitmap, NULL);
    }
    GetGameBitmap4AC22();
    BindTextures();
    if (recPvoListState1A7386.bPvoListOpen != 0)
    {
        if (CheckForCommandLineParameter("pvod") != NULL)
        {
            RunPvoDebugFlyThrough();
            return 0;
        }
        if (CheckForCommandLineParameter("pvom") != NULL)
        {
            RunPvoOctTreeMovieDebug();
            return 0;
        }
    }
    if (bTempSaveGameLoaded1E05A8 == 1)
    {
        RestoreObjectAfterWorldLoad6387D(pvPlayerObject);
        xresetcamera(pvPlayerObject);
    }
    else if (bLoadedSavedGame1E9EDC == 0)
    {
        InitWorld51F8F();
    }
    if (bPlayerBActive1A3869 != 0)
    {
        if (pvPlayerObject != pvPlayerObjectB)
        {
            pvPlayerObject = pvPlayerObjectB;
            pvPlayerObjectA->bHidden = 1;
            pvPlayerObjectB->bHidden = 0;
            ApplyCameraParameters();
            UpdatePlayerViewAttrib(pvPlayerObject);
        }
    }
    else if (pvPlayerObject != pvPlayerObjectA)
    {
        pvPlayerObject = pvPlayerObjectA;
        pvPlayerObjectA->bHidden = 0;
        pvPlayerObjectB->bHidden = 1;
        ApplyCameraParameters();
        UpdatePlayerViewAttrib(pvPlayerObject);
    }
    ResetMapSystem();
    dwTestMapTickBase1E9F1C = (int)Dos_GetTimerTick();
    dwTestMapCountdown1E9F20 = 18 * ReadIniFileInt("WORLD.INI", "WORLD", "test_map_delay");
    if (dwTestMapCountdown1E9F20 == 0)
    {
        dwTestMapCountdown1E9F20 = 90;
    }
    LogTestMapMessage("Loaded world %d, entering mainloop", recWorldLoadState1A3F58.iWorldNumber);
    while (1)
    {
        if (recKeyboardData2055C0.rgKeyState[68] != 0)
        {
            recKeyboardData2055C0.rgKeyState[68] = 0;
            ShowMenuIntro();
        }
        if (milliseconds != 0)
        {
            delay(milliseconds);
        }
        iniReadCount = 0;
        Log("GENERAL.LOG", "MainLoop() Start of loop");
        ++iMainLoopFrame1E9F78;
#if defined(_DEBUG)
        Log("GENERAL.LOG", "CAMSTAGE frame=%d top angle=(%d,%d,%d) pos=(%d,%d,%d) camAngle=(%d,%d,%d)",
            iMainLoopFrame1E9F78,
            pvPlayerObject->recAngle.iX, pvPlayerObject->recAngle.iY, pvPlayerObject->recAngle.iZ,
            pvPlayerObject->recPosition.iX, pvPlayerObject->recPosition.iY, pvPlayerObject->recPosition.iZ,
            recCameraState1DE95C.recSceneState.recAngle.iX, recCameraState1DE95C.recSceneState.recAngle.iY,
            recCameraState1DE95C.recSceneState.recAngle.iZ);
#endif
        iUnknown1A1EB7 = 1;
        dwMainloopSavedDisableText1E9F44 = iSystemDisableText;
        bCameraGlideMoveActive1A36D6 = 1;
        if (iDebugFinalVersion != 0)
        {
            if (dwMainloopMenuRequest1E9F30 > 0)
            {
                if (dwMainloopMenuRequest1E9F30 == 1)
                {
                    dwMenuFlag1E9F74 = ShowMainMenu(0);
                }
                else
                {
                    dwMenuFlag1E9F74 = ShowMainMenu(dwMainloopMenuRequest1E9F30);
                }
            }
            if (dwMenuFlag1E9F74 == MAIN_STATE_EXIT)
            {
                break;
            }
        }
        else
        {
            if (recKeyboardData2055C0.rgKeyState[41] != 0)
            {
                dwMenuFlag1E9F74 = ShowMainMenu(0);
            }
            if (dwMenuFlag1E9F74 == MAIN_STATE_EXIT)
            {
                break;
            }
        }
        if ((dwCheatYeahbaby1F29E0 != 0 || iDebugFinalVersion == 0) && bFxLightFlag1A5B7C == 0)
        {
            MainLoopControls55644();
        }
        if (iDebugFinalVersion != 0 && dwMainloopDebugRequest1E9F34 != 0)
        {
            DebugRequest4F73C();
            dwMainloopDebugRequest1E9F34 = 0;
        }
        if (dwMainloopInventoryRequest1E9F3C != 0)
        {
            RunInventoryGrid();
            dwMainloopInventoryRequest1E9F3C = 0;
        }
        else
        {
            dwMainloopInventoryRequest1E9F3C = recKeyboardData2055C0.rgKeyState[rgInventoryKeys1A6DCD[0]] != 0;
        }
        if (dwMenuFlag1E9F74 == MAIN_STATE_LOAD_SAVED_GAME)
        {
            iWorldFlag1A3F74 = 0;
            LoadSavedGame(iSavedGameSlotToLoad, 1);
            Pre_Light_Entire_World();
            iSavedGameSlotToLoad = 0;
            dwMenuFlag1E9F74 = 0;
            if (iScreenResolutionB != -1)
            {
                iScreenResolution = iScreenResolutionB;
                iScreenResolutionB = -1;
                SwitchScreenMode(iScreenResolution);
            }
            RestoreFrameTimingStateUnconditional();
        }
        Log("GENERAL.LOG", "MainLoop() Clearing spheres");
        ClearSpheres7918D();
        Log("GENERAL.LOG", "MainLoop() Transfer");
        if (perhaps_bConsoleActive1A1E0B == 0)
        {
            nop_B9F2F();
        }
        Log("GENERAL.LOG", "MainLoop() Sky render");
        if (dwSkyMode1A6E8E == 1 && perhaps_bConsoleActive1A1E0B == 0)
        {
            RenderSky(256, 256);
        }
        if (iDebugObjectLog == 1)
        {
            WriteLogHeader("OBJECT.LOG");
        }
        Log("GENERAL.LOG", "MainLoop() Speed monitor");
        PrepareFrameRate();
        SpeedMonitor55CC7();
        SaveFrameTimingStateUnconditional();
        Log("GENERAL.LOG", "MainLoop() Play last redbook track");
        if ((iMainLoopFrame1E9F78 & 0xF) == 0xF)
        {
            RedbookFrame();
        }
        Log("GENERAL.LOG", "MainLoop() Read input");
        ReadMovementKeys();
        ReadModifierKeys();

#if defined(_DEBUG)
        Log("GENERAL.LOG", "CAMSTAGE frame=%d input angle=(%d,%d,%d) pos=(%d,%d,%d) camAngle=(%d,%d,%d)",
            iMainLoopFrame1E9F78,
            pvPlayerObject->recAngle.iX, pvPlayerObject->recAngle.iY, pvPlayerObject->recAngle.iZ,
            pvPlayerObject->recPosition.iX, pvPlayerObject->recPosition.iY, pvPlayerObject->recPosition.iZ,
            recCameraState1DE95C.recSceneState.recAngle.iX, recCameraState1DE95C.recSceneState.recAngle.iY,
            recCameraState1DE95C.recSceneState.recAngle.iZ);
#endif
        Log(
            "GENERAL.LOG",
            "MainLoop() Building map list (%d,%d,%d)",
            recCameraState1DE95C.recSceneState.recPosition.iX >> 8,
            recCameraState1DE95C.recSceneState.recPosition.iY >> 8,
            recCameraState1DE95C.recSceneState.recPosition.iZ >> 8);
        PostProcessObjects();
        RemapQueuedObjects();
        BuildMapChainAtPosition(
            recCameraState1DE95C.recSceneState.recPosition.iX >> 8,
            recCameraState1DE95C.recSceneState.recPosition.iZ >> 8,
            recCameraState1DE95C.recSceneState.recAngle.iY);
#if defined(_DEBUG)
        Log("GENERAL.LOG", "CAMSTAGE frame=%d mapchain angle=(%d,%d,%d) pos=(%d,%d,%d) camAngle=(%d,%d,%d)",
            iMainLoopFrame1E9F78,
            pvPlayerObject->recAngle.iX, pvPlayerObject->recAngle.iY, pvPlayerObject->recAngle.iZ,
            pvPlayerObject->recPosition.iX, pvPlayerObject->recPosition.iY, pvPlayerObject->recPosition.iZ,
            recCameraState1DE95C.recSceneState.recAngle.iX, recCameraState1DE95C.recSceneState.recAngle.iY,
            recCameraState1DE95C.recSceneState.recAngle.iZ);
#endif
        Log("GENERAL.LOG", "MainLoop() New Scene");
        NewScene();
#if defined(_DEBUG)
        Log("GENERAL.LOG", "CAMSTAGE frame=%d newscene angle=(%d,%d,%d) pos=(%d,%d,%d) camAngle=(%d,%d,%d)",
            iMainLoopFrame1E9F78,
            pvPlayerObject->recAngle.iX, pvPlayerObject->recAngle.iY, pvPlayerObject->recAngle.iZ,
            pvPlayerObject->recPosition.iX, pvPlayerObject->recPosition.iY, pvPlayerObject->recPosition.iZ,
            recCameraState1DE95C.recSceneState.recAngle.iX, recCameraState1DE95C.recSceneState.recAngle.iY,
            recCameraState1DE95C.recSceneState.recAngle.iZ);
#endif
        Log("GENERAL.LOG", "MainLoop() Family system update");
        MapFamilyFrame();
#if defined(_DEBUG)
        Log("GENERAL.LOG", "CAMSTAGE frame=%d family angle=(%d,%d,%d) pos=(%d,%d,%d) camAngle=(%d,%d,%d)",
            iMainLoopFrame1E9F78,
            pvPlayerObject->recAngle.iX, pvPlayerObject->recAngle.iY, pvPlayerObject->recAngle.iZ,
            pvPlayerObject->recPosition.iX, pvPlayerObject->recPosition.iY, pvPlayerObject->recPosition.iZ,
            recCameraState1DE95C.recSceneState.recAngle.iX, recCameraState1DE95C.recSceneState.recAngle.iY,
            recCameraState1DE95C.recSceneState.recAngle.iZ);
#endif
        Log("GENERAL.LOG", "MainLoop() Group system update");
        UpdateGroupSystem9C878();
        Log("GENERAL.LOG", "MainLoop() Maintain 3D manager");
        Maintain3DManager5365E();
        Log("GENERAL.LOG", "MainLoop() Render map lists");
        RenderMapList();
#if defined(_DEBUG)
        Log("GENERAL.LOG", "CAMSTAGE frame=%d render angle=(%d,%d,%d) pos=(%d,%d,%d) camAngle=(%d,%d,%d) glideAngle=(%d,%d,%d)",
            iMainLoopFrame1E9F78,
            pvPlayerObject->recAngle.iX, pvPlayerObject->recAngle.iY, pvPlayerObject->recAngle.iZ,
            pvPlayerObject->recPosition.iX, pvPlayerObject->recPosition.iY, pvPlayerObject->recPosition.iZ,
            recCameraState1DE95C.recSceneState.recAngle.iX, recCameraState1DE95C.recSceneState.recAngle.iY,
            recCameraState1DE95C.recSceneState.recAngle.iZ,
            i3dfxCameraAngleX2C21EC, i3dfxCameraAngleY2CA274, i3dfxCameraAngleZ2CA264);
#endif
        recXngineAngle1DD8C8 = recCameraState1DE95C.recSceneState.recAngle;
        Log("GENERAL.LOG", "MainLoop() Rope system");
        RopeSystem();
        Log("GENERAL.LOG", "MainLoop() Shell system");
        ShellSystem();
        Log("GENERAL.LOG", "MainLoop() Object system");
        ObjectSystem();
#if defined(_DEBUG)
        Log("GENERAL.LOG", "CAMSTAGE frame=%d objectsys angle=(%d,%d,%d) pos=(%d,%d,%d) camAngle=(%d,%d,%d)",
            iMainLoopFrame1E9F78,
            pvPlayerObject->recAngle.iX, pvPlayerObject->recAngle.iY, pvPlayerObject->recAngle.iZ,
            pvPlayerObject->recPosition.iX, pvPlayerObject->recPosition.iY, pvPlayerObject->recPosition.iZ,
            recCameraState1DE95C.recSceneState.recAngle.iX, recCameraState1DE95C.recSceneState.recAngle.iY,
            recCameraState1DE95C.recSceneState.recAngle.iZ);
#endif
        iPlayerDefendInterval1DE9D8 += recFrameRateState1A461C.iFrameStep;
        if (dwUnknown1A1DDB != 0)
        {
            RunGroupAnchorCommand9CD26((unsigned char)dwUnknown1A1DDB);
        }
        Log("GENERAL.LOG", "MainLoop() Code object system");
        RunCodeChainRecords83BFA();
#if defined(_DEBUG)
        Log("GENERAL.LOG", "CAMSTAGE frame=%d codesys angle=(%d,%d,%d) pos=(%d,%d,%d) camAngle=(%d,%d,%d)",
            iMainLoopFrame1E9F78,
            pvPlayerObject->recAngle.iX, pvPlayerObject->recAngle.iY, pvPlayerObject->recAngle.iZ,
            pvPlayerObject->recPosition.iX, pvPlayerObject->recPosition.iY, pvPlayerObject->recPosition.iZ,
            recCameraState1DE95C.recSceneState.recAngle.iX, recCameraState1DE95C.recSceneState.recAngle.iY,
            recCameraState1DE95C.recSceneState.recAngle.iZ);
#endif
        if (iDebugDisplayNodeMap != 0 && iNodePutMode1A5A46 == 0)
        {
            DisplayNodeMap7E244();
        }
        if (iDebugDisplayMarkers != 0)
        {
            DisplayMarkersA9646();
        }
        Log("GENERAL.LOG", "MainLoop() Effects system");
        UpdateEffects();
        Log("GENERAL.LOG", "MainLoop() Rain drop system");
        RainSystemFrame();
        Log("GENERAL.LOG", "MainLoop() Render scene");
        RenderScene();
        Log("GENERAL.LOG", "MainLoop() Compass");
        CompassSystem();
        Log("GENERAL.LOG", "MainLoop() Candle");
        CandleSystemFrame6755C();
        ScrollWindowFrame();
        CyrusWalkModeFrame();
        CyrusAutoDefendFrame();
        CandleFrame677E8();
#if defined(_DEBUG)
        Log("GENERAL.LOG", "CAMSTAGE frame=%d cyrus angle=(%d,%d,%d) pos=(%d,%d,%d) camAngle=(%d,%d,%d)",
            iMainLoopFrame1E9F78,
            pvPlayerObject->recAngle.iX, pvPlayerObject->recAngle.iY, pvPlayerObject->recAngle.iZ,
            pvPlayerObject->recPosition.iX, pvPlayerObject->recPosition.iY, pvPlayerObject->recPosition.iZ,
            recCameraState1DE95C.recSceneState.recAngle.iX, recCameraState1DE95C.recSceneState.recAngle.iY,
            recCameraState1DE95C.recSceneState.recAngle.iZ);
#endif
        Log("GENERAL.LOG", "MainLoop() Item system");
        ItemSystem();
        if (pvMainloopSplashBitmap1E9F60 != NULL)
        {
            PushTextState(pvRedSelFont, 1, 0, NULL);
            SetPalette(6);
            pvTextBuffer2006A0 = NULL;
            BlitBitmap(
                (short)(dwMainloopSplash1X1E9F50 >> 16),
                (short)(dwMainloopSavedDisableText1E9F44 >> 16),
                pvMainloopSplashBitmap1E9F60);
            if (pvMainloopSplashBitmap21E9F70 != NULL)
            {
                BlitBitmap(
                    (short)(dwMainloopSplash2X1E9F4C >> 16),
                    (short)(dwMainloopSplash2Y1E9F48 >> 16),
                    pvMainloopSplashBitmap21E9F70);
            }
            SetPalette(iPaletteNumber1A6E82);
            PopTextState();
            pvMainloopSplashBitmap1E9F60 = NULL;
            pvMainloopSplashBitmap21E9F70 = NULL;
        }
        Log("GENERAL.LOG", "MainLoop() Dialogue system");
        DialogueSystem9AEC7();
        InventoryQuickKeys();
        ShowLogBookScreen();
        Log("GENERAL.LOG", "MainLoop() RTX system");
        UpdateRtxChain87231();
        if (recKeyboardData2055C0.rgKeyState[59] != 0 && recKeyboardData2055C0.rgKeyState[56] != 0)
        {
            recKeyboardData2055C0.rgKeyState[59] = 0;
            SaveScreenShot();
        }
        ScreenshotPost55776();
        if (recScreenGeometry2006DC.iHeight != 640)
        {
            if (bConsoleFont1A5B08 == 0)
            {
                PushTextState(data_LowFont->pvNextFont, iTextColorIndex1A5B3C, 0, pvConsoleTextBuffer1A5B1C);
            }
            else
            {
                PushTextState(pvTextFont1A2DCD, iTextColorIndex1A5B3C, 0, pvConsoleTextBuffer1A5B1C);
            }
            SetTextShadowOffset(1, 1);
        }
        else
        {
            if (bConsoleFont1A5B08 == 0)
            {
                PushTextState(data_LowFont, iTextColorIndex1A5B3C, 0, pvConsoleTextBuffer1A5B1C);
            }
            else
            {
                PushTextState(data_LowFont->pvNextFont, iTextColorIndex1A5B3C, 0, pvConsoleTextBuffer1A5B1C);
            }
            SetTextShadowOffset(2, 2);
        }
        if (bFxLightFlag1A5B7C != 0)
        {
            if (bFxLightFlag1A5B7C == 2)
            {
                if (recMapSystemState1A37AE.iTotalLights != 0)
                {
                    for (iGridIndex = 1; iGridIndex < iMapGridNextFree; ++iGridIndex)
                    {
                        pvGrid = rgpvMapGridChain[iGridIndex];
                        if (pvGrid != NULL)
                        {
                            pvRtxLightRecord1A6F41 = pvGrid->pvLightChainHead;
                            if (pvRtxLightRecord1A6F41 != NULL)
                            {
                                break;
                            }
                        }
                    }
                }
                else
                {
                    pvRtxLightRecord1A6F41 = NULL;
                }
                bFxLightFlag1A5B7C = 1;
            }
            if (pvRtxLightRecord1A6F41 != NULL)
            {
                DebugPrint5E89E(
                    "LIGHTCOO: %d %d %d, INTENSITY: %d, RADIUS: %d RGB: %d %d %d",
                    pvRtxLightRecord1A6F41->recPosition.iX,
                    pvRtxLightRecord1A6F41->recPosition.iY,
                    pvRtxLightRecord1A6F41->recPosition.iZ,
                    pvRtxLightRecord1A6F41->wIntensity,
                    pvRtxLightRecord1A6F41->wRadius,
                    pvRtxLightRecord1A6F41->recColor.wRed,
                    pvRtxLightRecord1A6F41->recColor.wGreen,
                    pvRtxLightRecord1A6F41->recColor.wBlue);
                DebugPrint5E89E("LIGHTSCRIPTH: %s", (char *)&pvRtxLightRecord1A6F41->bUnknown1E);
            }
            else
            {
                DebugPrint5E89E("THIS WORLD HAS NO LIGHTS!!");
            }
            DebugPrint5E89E("TOTAL LIGHTS: %d", recMapSystemState1A37AE.iTotalLights);
            LightSystemB7640();
        }
        if (perhaps_bConsoleActive1A1E0B != 0)
        {
            int iSavedDisableText = iSystemDisableText;
            iSystemDisableText = 0;
            PrintTextAtCursor("Frames %d per second\n", recFrameTimingState1EEBF4.iFrameRatePublished);
            iSystemDisableText = iSavedDisableText;
        }
        else if (iDebugFinalVersion == 0 && iSystemDisableDebugText == 0)
        {
            DebugPrint5E89E(
                "Frames %d per second, divisor %d, frame passed %d, passed2 %d, mainloop frame %d, ticks passed %d",
                recFrameTimingState1EEBF4.iFrameRatePublished,
                recFrameTimingState1EEBF4.iFrameStepPublished,
                recFrameRateState1A461C.iFrameStep,
                recFrameRateState1A461C.iUnknown4,
                iMainLoopFrame1E9F78,
                recFrameTimingState1EEBF4.iFrameIntervalRemainder);
            PrintTextAtCursor(
                "World (%d,%d,%d)-(%d,%d,%d) Player (%d,%d,%d)-(%d,%d,%d) health %d, torch %d, left %d, lc %d, psd %d\n",
                recCameraState1DE95C.recSceneState.recPosition.iX >> 8,
                recCameraState1DE95C.recSceneState.recPosition.iY >> 8,
                recCameraState1DE95C.recSceneState.recPosition.iZ >> 8,
                recCameraState1DE95C.recSceneState.recAngle.iX,
                recCameraState1DE95C.recSceneState.recAngle.iY,
                recCameraState1DE95C.recSceneState.recAngle.iZ,
                pvPlayerObject->recPosition.iX >> 8,
                pvPlayerObject->recPosition.iY >> 8,
                pvPlayerObject->recPosition.iZ >> 8,
                pvPlayerObject->recAngle.iX,
                pvPlayerObject->recAngle.iY,
                pvPlayerObject->recAngle.iZ,
                pvPlayerObject->pvFamily->rgFlag[3],
                pvPlayerObject->bTorchBurn,
                pvPlayerObject->bTorchBurnLeft,
                *(int *)&pvPlayerObject->bMoveFlag1CD,
                iPlayerState1DE9FC);
            iPlayerControlResult = PlayerControl();
            PrintTextAtCursor(
                "camera_force_reset %d, cameraExecutingScript() %d, cameraLockout() %d, playerControl() %d\n",
                dwCameraModeChanged1A3831,
                CameraScriptActive(),
                CameraModeIsActive(),
                iPlayerControlResult);
            DebugPrint5E89E(
                "have runes %d %d %d, active item %d",
                HaveItem(pvPlayerObject, 15),
                HaveItem(pvPlayerObject, 16),
                HaveItem(pvPlayerObject, 17),
                ActiveItem(pvPlayerObject));
            PrintDebugTextLines();
            if ((recDebugQuoteFlags1A1D63.iPlayerFlags & 1) != 0)
            {
                RtxPrintMessage(
                    "%04d:|1%s|5frame %d/%d, manager %d-%d, real %d, f%d j%d e%d",
                    dwQuoteSeed1AF228,
                    rgAnimationNames1A4290[pvPlayerObject->pvAiAnimation->iCurrentAnimation],
                    pvPlayerObject->pvAiAnimation->iCurrentAnimation,
                    pvPlayerObject->pvAiAnimation->iProgramCounter,
                    pvPlayerObject->wCharacterAnimationHandle,
                    pvPlayerObject->wCharacterAnimationFrame,
                    pvPlayerObject->pvAiAnimation->bFramesPlayed,
                    pvPlayerObject->bFallFlag,
                    pvPlayerObject->bJumpState,
                    pvPlayerObject->bWeaponState);
            }
            if ((recDebugQuoteFlags1A1D63.iPlayerFlags & 2) != 0)
            {
                int iSavedDisableText2 = iSystemDisableText;
                iSystemDisableText = 0;
                iSystemDisableText = iSavedDisableText2;
            }
            if ((recDebugQuoteFlags1A1D63.iObjectFlags & 1) != 0)
            {
                RtxPrintMessage(
                    "%04d:|1%s|5frame %d/%d, manager %d-%d, real %d, f%d j%d e%d",
                    dwQuoteSeed1AF228,
                    rgAnimationNames1A4290[pvDebugMonitorObject1A642A->pvAiAnimation->iCurrentAnimation],
                    pvDebugMonitorObject1A642A->pvAiAnimation->iCurrentAnimation,
                    pvDebugMonitorObject1A642A->pvAiAnimation->iProgramCounter,
                    pvDebugMonitorObject1A642A->wCharacterAnimationHandle,
                    pvDebugMonitorObject1A642A->wCharacterAnimationFrame,
                    pvDebugMonitorObject1A642A->pvAiAnimation->bFramesPlayed,
                    pvDebugMonitorObject1A642A->bFallFlag,
                    pvDebugMonitorObject1A642A->bJumpState,
                    pvDebugMonitorObject1A642A->bWeaponState);
            }
            if ((recDebugQuoteFlags1A1D63.iObjectFlags & 2) != 0)
            {
                int iSavedDisableText3 = iSystemDisableText;
                iSystemDisableText = 0;
                iSystemDisableText = iSavedDisableText3;
            }
            if (pvDebugMonitorObject1A642A != NULL)
            {
                int iSavedDisableText4 = iSystemDisableText;
                iSystemDisableText = 0;
                PrintTextAtCursor(
                    "Monitor object: status %d, static %d, position (%d,%d,%d), angle (%d,%d,%d) last collide %d, health %d\n",
                    pvDebugMonitorObject1A642A->bDead,
                    pvDebugMonitorObject1A642A->b3DArtObject,
                    pvDebugMonitorObject1A642A->recPosition.iX >> 8,
                    pvDebugMonitorObject1A642A->recPosition.iY >> 8,
                    pvDebugMonitorObject1A642A->recPosition.iZ >> 8,
                    pvDebugMonitorObject1A642A->recAngle.iX,
                    pvDebugMonitorObject1A642A->recAngle.iY,
                    pvDebugMonitorObject1A642A->recAngle.iZ,
                    *(int *)&pvDebugMonitorObject1A642A->bMoveFlag1CD,
                    pvDebugMonitorObject1A642A->pvFamily->rgFlag[3]);
                pvLocation = FindObjectLocation3ACFF(pvDebugMonitorObject1A642A, 0);
                PrintTextAtCursor("Monitor object: Location 0 (%d,%d,%d)\n", pvLocation->iX >> 8, pvLocation->iY >> 8, pvLocation->iZ >> 8);
                iSystemDisableText = iSavedDisableText4;
            }
        }
        PopTextState();
        if (iDebugFinalVersion != 0 && recKeyboardData2055C0.rgKeyState[59] != 0)
        {
            SaveFrameTimingState();
            recKeyboardData2055C0.rgKeyState[59] = 0;
            sprintf(strLoadGamePrompt, "Redguard v%s\nBuild %s\nSaveGame v%s\nConsole v%s", strVersion, strBuildNumber, strSaveGameVersion, strConsoleVersion);
            ShowMessageBox(0x140, 0xA0, strLoadGamePrompt, NULL, "OK");
            RestoreFrameTimingState();
        }
        if (bDebugTestMaps != 0)
        {
            PushTextState(pvRedSelFont, 1, 0, NULL);
            iSystemDisableText = 0;
            sprintf(strLoadGamePrompt, "(%d-%d) %d", perhaps_TestMapCycleCount1A1E6B, recWorldLoadState1A3F58.iWorldNumber, dwTestMapCountdown1E9F20);
            PrintCenteredText(320, 20, 0, strLoadGamePrompt);
            PopTextState();
        }
        ShowWorldMapScreen23EEA();
        if (recShowItemRequest1FA3C8.wRequestFlag != 0)
        {
            ShowItemModel(0, recShowItemRequest1FA3C8.iSectionIndex, 0, recShowItemRequest1FA3C8.recTarget.iX, recShowItemRequest1FA3C8.recTarget.iY);
            recShowItemRequest1FA3C8.wRequestFlag = 0;
        }
        if (iFadeValue != 0 && iSystemStartFade != 0 && iMainLoopFrame1E9F78 > 1)
        {
            iFadeValue += ((recFrameRateState1A461C.iFrameStepMeasured | 1) * 12);
            if (iFadeValue >= 0)
            {
                iFadeValue = 0;
                SetFadeValue(pvXnginePaletteBuffer1A3659);
                PushText(pvRedSelFont, 0, 1, strTextBuffer200CB8);
            }
            Set3dfxTextState(pvXnginePaletteBuffer1A3659, iFadeValue);
            recFrameRateState1A461C.iForcedFrameCount = 12;
        }
        if (recKeyboardData2055C0.rgKeyState[1] != 0)
        {
            dwMainloopMenuRequest1E9F30 = 1;
        }
        else
        {
            dwMainloopMenuRequest1E9F30 = TranslateMenuRequest();
        }
        if (recKeyboardData2055C0.rgKeyState[67] != 0)
        {
            dwMainloopDebugRequest1E9F34 = 1;
            recKeyboardData2055C0.rgKeyState[67] = 0;
        }
        DrawMemoryMonitorGraph();
        if (dwMainloopMenuRequest1E9F30 != 0 || dwMainloopDebugRequest1E9F34 != 0 || dwMainloopInventoryRequest1E9F3C != 0)
        {
            RefreshVideo(0);
        }
        else if (dwMenuFlag1E9F74 != MAIN_STATE_LOAD_SAVED_GAME)
        {
            RefreshVideo(1);
        }
        if (dwMenuFlag1E9F74 == MAIN_STATE_WALK_MAP)
        {
            return MAIN_STATE_WALK_MAP;
        }
        Log("GENERAL.LOG", "MainLoop() Frame lock");
        if ((iDebugFinalVersion == 0 && iNodePutMode1A5A46 == 0) || dwCheatYeahbaby1F29E0 != 0)
        {
            FrameLock555B7();
        }
        if (bKeyboardDataFlag1A79AB != 0)
        {
            break;
        }
#if defined(_DEBUG)
        Log("GENERAL.LOG",
            "CAMSTAGE frame=%d endframe angle=(%d,%d,%d) pos=(%d,%d,%d) camAngle=(%d,%d,%d) keys left=%d right=%d forward=%d backward=%d cameraAngleKey=%d mode=%d modeAngles=(%d,%d,%d) glideMove=%d sn=%d playerState=%d",
            iMainLoopFrame1E9F78,
            pvPlayerObject->recAngle.iX, pvPlayerObject->recAngle.iY, pvPlayerObject->recAngle.iZ,
            pvPlayerObject->recPosition.iX, pvPlayerObject->recPosition.iY, pvPlayerObject->recPosition.iZ,
            recCameraState1DE95C.recSceneState.recAngle.iX, recCameraState1DE95C.recSceneState.recAngle.iY,
            recCameraState1DE95C.recSceneState.recAngle.iZ,
            recControlKeys1AF260.iLeft, recControlKeys1AF260.iRight, recControlKeys1AF260.iForward,
            recControlKeys1AF260.iBackward, recControlKeys1AF260.iCommandKeyCState,
            iCameraMode1DE93C,
            recCameraState1DE95C.pvMode->angles.iX, recCameraState1DE95C.pvMode->angles.iY,
            recCameraState1DE95C.pvMode->angles.iZ,
            bCameraGlideMoveActive1A36D6, iSn, iPlayerState1DE9FC);
#endif
        Log("GENERAL.LOG", "MainLoop() Fade up stuff");
        if (bDebugTestMaps != 0 && recKeyboardData2055C0.rgKeyState[25] == 0)
        {
            dwTestMapTickBase1E9F1C = (int)Dos_GetTimerTick();
            --dwTestMapCountdown1E9F20;
            if (recKeyboardData2055C0.rgKeyState[49] != 0)
            {
                while (recKeyboardData2055C0.rgKeyState[49] != 0)
                {
#if defined(PORTED)
                        Keyboard_Pump();
                        delay(1);
#endif
                    ;
                }
                dwTestMapCountdown1E9F20 = 0;
            }
            if (dwTestMapCountdown1E9F20 == 0)
            {
                while (1)
                {
                    if (rgTestMapWorldList1A4070[++dwTestMapListIndex1E9F18] >> 24 == -2)
                    {
                        dwTestMapListIndex1E9F18 = 0;
                        ++perhaps_TestMapCycleCount1A1E6B;
                    }
                    if (rgTestMapWorldList1A4070[dwTestMapListIndex1E9F18] >> 24 == -1)
                    {
                        recWorldLoadState1A3F58.iNextWorldNumber = 0;
                        bDebugTestMaps = FALSE;
                        goto TestMapRequestLoad;
                    }
                    if (rgWorldData1E05B8[rgTestMapWorldList1A4070[dwTestMapListIndex1E9F18] >> 24].strMapName != NULL)
                    {
                        break;
                    }
                    if (dwTestMapListIndex1E9F18 >= 99)
                    {
                        goto TestMapRequestLoad;
                    }
                }
                recWorldLoadState1A3F58.iNextWorldNumber = rgTestMapWorldList1A4070[dwTestMapListIndex1E9F18] >> 24;
TestMapRequestLoad:
                recWorldLoadState1A3F58.iNextMarkerNumber = 0;
                recWorldLoadState1A3F58.iNextLoadFlags = 0;
                LockoutPlayer(pvPlayerObject, 0);
                dwCheatDrevil1F29CC = 1;
            }
        }
        Log("GENERAL.LOG", "MainLoop() Load world");
        if (recWorldLoadState1A3F58.iNextWorldNumber != -1)
        {
            iDebugSoftwareInterrupt = iSavedSoftwareInterrupt;
            return recWorldLoadState1A3F58.iNextWorldNumber;
        }
        if (pvPlayerObject->bFallFlag != 0)
        {
            iUnknown1DEA24 += recFrameRateState1A461C.iFrameStep;
            if (iUnknown1DEA24 > iGamePlayerFallDeadTime)
            {
                goto PlayerFallDead;
            }
        }
        else
        {
            iUnknown1DEA24 = 0;
        }
        if (iPlayerFlag1A38B1 != 0)
        {
            if (pvPlayerObject->pvFamily->rgFlag[105] == 1 && perhaps_iPlayerDeathMode1DEA14 == 2)
            {
                if (perhaps_iPlayerDeathFrameCount1A38B9 > 12)
                {
                    goto PlayerFallDead;
                }
            }
            else if (pvPlayerObject->pvAiAnimation->iCurrentAnimation == perhaps_iPlayerDeathAnimationGroup1A38B5)
            {
                iAnimationFinished = FALSE;
                if (perhaps_iPlayerDeathAnimationGroup1A38B5 == 13 && (unsigned char)pvPlayerObject->pvAiAnimation->bFramesPlayed >= pvPlayerObject->pvAiAnimation->iProgramCounter)
                {
                    iAnimationFinished = TRUE;
                }
                if (perhaps_iPlayerDeathAnimationGroup1A38B5 == 74 && (unsigned char)pvPlayerObject->pvAiAnimation->bFramesPlayed >= pvPlayerObject->pvAiAnimation->iProgramCounter)
                {
                    iAnimationFinished = TRUE;
                }
                if (perhaps_iPlayerDeathAnimationGroup1A38B5 != 74 && perhaps_iPlayerDeathAnimationGroup1A38B5 != 13 && (unsigned char)pvPlayerObject->pvAiAnimation->bFramesPlayed != pvPlayerObject->pvAiAnimation->iProgramCounter)
                {
                    iAnimationFinished = TRUE;
                }
                if (iAnimationFinished != 0)
                {
PlayerFallDead:
                    ProcessScene();
                    RenderScene();
                    return MAIN_STATE_LOAD_LAST_GAME;
                }
            }
        }
        if (iGameWon1A38BD != 0)
        {
            return MAIN_STATE_MAIN_MENU;
        }
        if (dwMainloopExitState1E9F7C != 0)
        {
            return dwMainloopExitState1E9F7C;
        }
        Log("GENERAL.LOG", "MainLoop() Teleport");
        if (iPlayerState1A3885 == 1)
        {
            iPlayerState1A3885 = 0;
            pvPlayerObject->recPosition.iX = recUnknownTriple1DEA34.iUnknown0;
            pvPlayerObject->recPosition.iY = recUnknownTriple1DEA34.iUnknown4;
            pvPlayerObject->recPosition.iZ = recUnknownTriple1DEA34.iUnknown8;
            pvPlayerObject->recAngle.iY = iPlayerState1A3889 & 0x7FF;
            pvPlayerObject->iPositionX3 = recUnknownTriple1DEA34.iUnknown0;
            pvPlayerObject->iPositionY3 = recUnknownTriple1DEA34.iUnknown4;
            pvPlayerObject->iPositionZ3 = recUnknownTriple1DEA34.iUnknown8;
            iSn = 1;
            recCameraState1DE95C.recSceneState.recPosition.iX = pvPlayerObject->recPosition.iX;
            recCameraState1DE95C.recSceneState.recPosition.iY = pvPlayerObject->recPosition.iY;
            recCameraState1DE95C.recSceneState.recPosition.iZ = pvPlayerObject->recPosition.iZ;
            rec3dfxCameraPosition2CA268.recPosition.fltX = (float)pvPlayerObject->recPosition.iX;
            rec3dfxCameraPosition2CA268.recPosition.fltY = (float)pvPlayerObject->recPosition.iY;
            rec3dfxCameraPosition2CA268.recPosition.fltZ = (float)pvPlayerObject->recPosition.iZ;
            recCameraState1DE95C.recPosition.iX = pvPlayerObject->recPosition.iX;
            recCameraState1DE95C.recPosition.iY = pvPlayerObject->recPosition.iY;
            recCameraState1DE95C.recPosition.iZ = pvPlayerObject->recPosition.iZ;
        }
        Log("GENERAL.LOG", "MainLoop() End of mainloop");
        if (iPlayerPushPending1A38C9 != 0)
        {
            ApplyPlayerPush43041();
        }
        if (iPlayerPopPending1A38D1 != 0)
        {
            ApplyPlayerPop42FD4();
        }
    }
    perhaps_bExitFlag1A4067 = 0;
    SetGraphicsFlag();
    recMenuAmbientSHL81A6FF2.recColor.iRed = 256;
    recMenuAmbientSHL81A6FF2.recColor.iGreen = 256;
    recMenuAmbientSHL81A6FF2.recColor.iBlue = 256;
    iDebugSoftwareInterrupt = iSavedSoftwareInterrupt;
    return MAIN_STATE_EXIT;
}

// Address: 0x001A4067
int perhaps_bExitFlag1A4067;

// Address: 0x001A406B
int iUnknown1A406B;

// Address: 0x000525EE
int Close3DManager(void)
{
    LOG_INCOMPLETE_FUNCTION()

    if (b3DManagerOpen1A404B != FALSE && i3DManagerDummyManager == 0)
    {
        return FreeObjectBufferMemory();
    }

    return 0;
}


// Address: 0x0005378C
// Address: 0x0005378C
int FlushCachedObjects()
{
    LOG_INCOMPLETE_FUNCTION()

    int iFlushedCount = 0;
    int iResult;
    ObjectInfo *pObjectInfo;
    int i;

    if (i3DManagerDummyManager == 1)
    {
        return 0;
    }

    iResult = FlushFmanBuildLists();

    if (i3DManagerCacheObjects == 0 || ppObjectInfo1A3FB7 == NULL)
    {
        return iResult;
    }

    for (i = 1; i < rec3DManagerSettings1A3FA7.iMaxObjects; i++)
    {
        pObjectInfo = ppObjectInfo1A3FB7[i];

        if (pObjectInfo->iType != 0 && pObjectInfo->iUserHandle > 0 && pObjectInfo->iLock == 0)
        {
            pObjectInfo->iUsedTimer = 0;
            SaveFrameTimingState();
            RemoveFmanObject(pObjectInfo->iUserHandle);
            RestoreFrameTimingState();
            iFlushedCount++;

            if (GetObjectManagerError() != 0)
            {
                dwSourceCodeLineNumber = __LINE__;
                strcpy(strSourceCodeFile, "3dobjman.c");
                SysExit(45);
            }

            pObjectInfo->iUserHandle = -1;
            pObjectInfo->iUsedTimer = 0;
            pObjectInfo->iUsed = 0;
        }
    }

    if (iFlushedCount != 0)
    {
        Get3DManager1A6ECB_B9A83();
    }

    iResult = GetObjectManagerError();

    if (iResult != 0)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "3dobjman.c");

        return SysExit(45);
    }

    return iResult;
}

// Address: 0x00053A4A
// Address: 0x00053A4A
void MarkObjectInfoHandleUsed(int iHandle)
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectInfo *pvObjectInfo;

    if (i3DManagerCacheObjects == 0 || ppObjectInfo1A3FB7 == NULL)
    {
        return;
    }

    if (iHandle < 1 || iHandle > rec3DManagerSettings1A3FA7.iMaxObjects)
    {
        return;
    }

    pvObjectInfo = ppObjectInfo1A3FB7[iHandle];

    if (pvObjectInfo->iType == 0 || pvObjectInfo->iUserHandle < 1)
    {
        return;
    }

    pvObjectInfo->iUsed = TRUE;

    if (pvObjectInfo->iType == 2)
    {
        MarkObjectInfoHandleUsed(pvObjectInfo->iParentHandle);
    }
}

// Address: 0x0005261C
// Address: 0x0005261C
int ManLoad3dObject(char *strFileName)
{
    LOG_INCOMPLETE_FUNCTION()

    char *strArtPath;
    int iObjectIndex;
    ObjectInfo *pObjectInfo;
    int iError;

    b3DManagerLoadedUncompressed1A3FEB = FALSE;

    strcpy(strArtPath1A3FE7, MakeArtPath(strFileName));
    ChangeFileExtension(strArtPath1A3FE7, "3DC");
    strArtPath = strArtPath1A3FE7;

    if (FileExists(strArtPath1A3FE7) == FALSE)
    {
        ChangeFileExtension(strArtPath1A3FE7, "3D");

        if (FileExists(strArtPath1A3FE7) == FALSE)
        {
            strFileAccessError = strArtPath1A3FE7;
            dwSourceCodeLineNumber = __LINE__;
            strcpy(strSourceCodeFile, "3dobjman.c");
            SysExit(33);
        }

        b3DManagerLoadedUncompressed1A3FEB = TRUE;
    }

    iObjectIndex = FindCacheObject(strArtPath);

    if (iObjectIndex != 0)
    {
        return iObjectIndex;
    }

    if (i3DManagerDummyManager == 1)
    {
        i3DManagerLoadedObjects1A3FDF++;

        if (i3DManagerLoadedObjects1A3FDF > i3DManagerHighestObjectIndex1A404F)
        {
            i3DManagerHighestObjectIndex1A404F = i3DManagerLoadedObjects1A3FDF;
            recMapSystemState1A37AE.iUnknown1A37F6 = i3DManagerLoadedObjects1A3FDF;
        }

        AddCacheObject(strArtPath, i3DManagerLoadedObjects1A3FDF);

        return i3DManagerLoadedObjects1A3FDF;
    }

    if (i3DManagerCacheObjects == 1)
    {
        i3DManagerCacheIndex1A3FBF++;
        iObjectIndex = i3DManagerCacheIndex1A3FBF;
    }
    else
    {
        iObjectIndex = _Om_Add_3D_File(strArtPath);

        if (iObjectIndex == 0)
        {
            strFileAccessError = strArtPath;
            LogObjectErrors(ppObjectInfo1A3FB7[0]);
            dwSourceCodeLineNumber = __LINE__;
            strcpy(strSourceCodeFile, "3dobjman.c");
            SysExit(39);
        }

        if (GetObjectManagerError() != 0)
        {
            strFileAccessError = strArtPath;
            LogObjectErrors(ppObjectInfo1A3FB7[iObjectIndex]);
            dwSourceCodeLineNumber = __LINE__;
            strcpy(strSourceCodeFile, "3dobjman.c");
            SysExit(45);
        }
    }

    if (iObjectIndex > i3DManagerHighestObjectIndex1A404F)
    {
        i3DManagerHighestObjectIndex1A404F = iObjectIndex;
        recMapSystemState1A37AE.iUnknown1A37F6 = iObjectIndex;
        recMapSystemState1A37AE.iUnknown1A381A += Get3DManager1A6ECB_B9AE7();
    }

    AddCacheObject(strArtPath, iObjectIndex);

    if (i3DManagerCacheObjects != 0 && b3DManagerLoadedUncompressed1A3FEB != FALSE)
    {
        pObjectInfo = ppObjectInfo1A3FB7[iObjectIndex];
        pObjectInfo->iUserHandle = _Om_Add_3D_File(pObjectInfo->strFileName);

        if (pObjectInfo->iUserHandle == 0)
        {
            strFileAccessError = strArtPath;
            LogObjectErrors(ppObjectInfo1A3FB7[iObjectIndex]);
            dwSourceCodeLineNumber = __LINE__;
            strcpy(strSourceCodeFile, "3dobjman.c");
            SysExit(39);
        }

        if (GetObjectManagerError() != 0)
        {
            strFileAccessError = strArtPath;
            LogObjectErrors(ppObjectInfo1A3FB7[iObjectIndex]);
            dwSourceCodeLineNumber = __LINE__;
            strcpy(strSourceCodeFile, "3dobjman.c");
            SysExit(45);
        }

        pObjectInfo->iLock = 1;
        Log("GENERAL.LOG", "ManLoad3dObject( %s ) Loaded to user handle %d", strArtPath, pObjectInfo->iUserHandle);
    }

    iError = GetObjectManagerError();
    Log("GENERAL.LOG", "Man3dLoadObject( %s ) Error status: %s", strArtPath, strObjectManagerOrErrorDescription[iError]);
    Log("GENERAL.LOG", "Man3dLoadObject( %s ) Finished, object handle is %d", strArtPath, iObjectIndex);

    return iObjectIndex;
}

// Address: 0x001A3FB7
ObjectInfo **ppObjectInfo1A3FB7;

// Address: 0x001A3FBB
int b3DManagerNewObjectLock1A3FBB;

// Address: 0x001A3FDB
void *pv3DManagerObjectData1A3FDB;

// Address: 0x001A3FDF
int i3DManagerLoadedObjects1A3FDF;

// Address: 0x001A3FBF
int i3DManagerCacheIndex1A3FBF;

// Address: 0x001A3FEB
int b3DManagerLoadedUncompressed1A3FEB;

// Address: 0x001A404F
int i3DManagerHighestObjectIndex1A404F;

// Address: 0x001E9EE0
int b3DManagerObjectNewlyLoaded1E9EE0;

// Address: 0x0017EA5A
static char strs3DManagerErrorFileName[10] = "# ERROR #";

// Address: 0x001A3FE3
char *str3DManagerErrorFileName1A3FE3 = strs3DManagerErrorFileName;

// Address: 0x0017EA64
static char rgstr3DManagerArtPath[140];

// Address: 0x001A3FE7
char *strArtPath1A3FE7 = rgstr3DManagerArtPath;

// Address: 0x0017EEA7
static char rgstr3DManagerVirtualObjectFile[130];

// Address: 0x000521C2
// Address: 0x000521C2
int Open3DManagerData(int iMaxObjects)
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectInfo *pRecord;
    int i;
    int iError;

    b3DManagerOpen1A404B = TRUE;
    i3DManagerHighestObjectIndex1A404F = 1;
    rec3DManagerSettings1A3FA7.iMaxObjects = iMaxObjects;
    b3DManagerObjectNewlyLoaded1E9EE0 = FALSE;

    if (i3DManagerDummyManager == 1)
    {
        i3DManagerLoadedObjects1A3FDF = 0;
    }
    else
    {
        i3DManagerCacheIndex1A3FBF = 0;
    }

    if (i3DManagerCacheObjects == 1)
    {
        ppObjectInfo1A3FB7 = (ObjectInfo **)AllocateMemory(sizeof(ObjectInfo *) * (iMaxObjects + 1));
        memset(ppObjectInfo1A3FB7, 0, sizeof(ObjectInfo *) * (iMaxObjects + 1));

        for (i = 0; i < iMaxObjects; i++)
        {
            pRecord = (ObjectInfo *)AllocateMemory(sizeof(ObjectInfo));
            memset(pRecord, 0, sizeof(ObjectInfo));
            pRecord->strFileName = NULL;
            pRecord->iLock = (unsigned char)b3DManagerNewObjectLock1A3FBB;
            pRecord->iUserHandle = -1;
            ppObjectInfo1A3FB7[i] = pRecord;
        }

        pRecord = ppObjectInfo1A3FB7[0];
        pRecord->strFileName = (char *)AllocateMemory(strlen("UNUSED") + 1);
        strcpy(pRecord->strFileName, "UNUSED");
    }

    iError = GetObjectManagerError();

    if (iError != 0)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "3dobjman.c");
        return SysExit(45);
    }

    return iError;
}

// Address: 0x00052961
// Address: 0x00052961
int Man3dLoadVirtual(char *strFileName, int iVirtualTexture, int iFaces)
{
    LOG_INCOMPLETE_FUNCTION()

    char *strArtPath;
    ObjectInfo *pRecord;
    FmanObjectData *pObjectData;
    int iObjectIndex;
    int i;

    Log("GENERAL.LOG", "Man3dLoadVirtual( %s, %d, %d ) Adding virtual object", strFileName, iVirtualTexture, iFaces);

    strcpy(strArtPath1A3FE7, MakeArtPath(strFileName));
    ChangeFileExtension(strArtPath1A3FE7, "3DC");
    strArtPath = strArtPath1A3FE7;

    if (FileExists(strArtPath1A3FE7) == FALSE)
    {
        strFileAccessError = strArtPath1A3FE7;
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "3dobjman.c");
        SysExit(33);
    }

    if (GetResourceObjectFrameCount(strArtPath) > 1)
    {
        strcpy(rgstr3DManagerVirtualObjectFile, strArtPath);

        iObjectIndex = FindCacheObject(strArtPath);

        if (iObjectIndex == 0)
        {
            iObjectIndex = ManLoad3dObject(rgstr3DManagerVirtualObjectFile);

            if (b3DManagerLoadedUncompressed1A3FEB != FALSE)
            {
                strFileAccessError = strArtPath;
                dwSourceCodeLineNumber = __LINE__;
                strcpy(strSourceCodeFile, "3dobjman.c");
                SysExit(57);
            }
        }

        pRecord = ppObjectInfo1A3FB7[iObjectIndex];

        if (pRecord == NULL || pRecord->iType == 2)
        {
            strFileAccessError = strArtPath;
            dwSourceCodeLineNumber = __LINE__;
            strcpy(strSourceCodeFile, "3dobjman.c");
            SysExit(53);
        }

        for (i = 1; i < rec3DManagerSettings1A3FA7.iMaxObjects; i++)
        {
            pRecord = ppObjectInfo1A3FB7[i];

            if (pRecord != NULL && pRecord->iType == 2
                && pRecord->iParentHandle == iObjectIndex
                && (unsigned short)pRecord->iVirtualTexture >> 7 == iVirtualTexture)
            {
                pRecord->iInstance++;
                return i;
            }
        }

        if (i3DManagerDummyManager == 1)
        {
            i3DManagerLoadedObjects1A3FDF++;

            if (i3DManagerLoadedObjects1A3FDF > i3DManagerHighestObjectIndex1A404F)
            {
                i3DManagerHighestObjectIndex1A404F = i3DManagerLoadedObjects1A3FDF;
                recMapSystemState1A37AE.iUnknown1A37F6 = i3DManagerLoadedObjects1A3FDF;
            }

            AddCacheVirtualObject(iObjectIndex, i3DManagerLoadedObjects1A3FDF, iVirtualTexture, iFaces);

            return i3DManagerLoadedObjects1A3FDF;
        }

        i3DManagerCacheIndex1A3FBF++;

        if (i3DManagerCacheIndex1A3FBF > i3DManagerHighestObjectIndex1A404F)
        {
            i3DManagerHighestObjectIndex1A404F = i3DManagerCacheIndex1A3FBF;
            recMapSystemState1A37AE.iUnknown1A37F6 = i3DManagerCacheIndex1A3FBF;
            recMapSystemState1A37AE.iUnknown1A381A += Get3DManager1A6ECB_B9AE7();
        }

        AddCacheVirtualObject(iObjectIndex, i3DManagerCacheIndex1A3FBF, iVirtualTexture, iFaces);

        if (i3DManagerCacheObjects == 0)
        {
            GetCacheHandle(i3DManagerCacheIndex1A3FBF);
        }

        if (iCheckFacesCommandLineParameter != 0)
        {
            pObjectData = GetObjectDataByHandle(GetCacheHandle(i3DManagerCacheIndex1A3FBF));

            if (pObjectData == NULL)
            {
                dwSourceCodeLineNumber = __LINE__;
                strcpy(strSourceCodeFile, "3dobjman.c");
                SysExit(54);
            }

            if (pObjectData->iNumberOfFaces != iFaces)
            {
                dwSourceCodeLineNumber = __LINE__;
                strcpy(strSourceCodeFile, "3dobjman.c");
                SysExit(49);
            }
        }

        return i3DManagerCacheIndex1A3FBF;
    }

    strFileAccessError = strArtPath;
    dwSourceCodeLineNumber = __LINE__;
    strcpy(strSourceCodeFile, "3dobjman.c");
    SysExit(50);

    return 0;
}

// Address: 0x00052C9D
// Address: 0x00052C9D
void *Man3dBuildFrame(int iObjectIndex, int iFrame)
{
    LOG_INCOMPLETE_FUNCTION()

    int iUserHandle;
    FmanBuildRecord *pBuildRecord;
    int iError = 0;

    if (i3DManagerDummyManager == 1)
    {
        return pv3DManagerObjectData1A3FDB;
    }

    iUserHandle = GetCacheHandle(iObjectIndex);

    if (iUserHandle < 1 || iFrame == -1)
    {
        return NULL;
    }

    pBuildRecord = BuildFmanFrame(iUserHandle, iFrame);

    if (pBuildRecord != NULL)
    {
        iError = GetObjectManagerError();

        if (iError == 0)
        {
            return pBuildRecord;
        }
    }

    if (iError != 0)
    {
        ErrorLog("Man3dBuildFrame( %d, %d ) Bad user handle %d from file %s",
            iObjectIndex, iFrame, iUserHandle, Get3DManagerObjectFileName(iObjectIndex));
        LogObjectErrors(ppObjectInfo1A3FB7[iUserHandle]);
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "3dobjman.c");
        SysExit(40);
    }

    return NULL;
}

// Address: 0x00052E85
// Address: 0x00052E85
void AddCacheObject(char *strFileName, int iObjectIndex)
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectInfo *pRecord;

    if (iObjectIndex > rec3DManagerSettings1A3FA7.iMaxObjects)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "3dobjman.c");
        SysExit(52);
        return;
    }

    if (i3DManagerCacheObjects == 0 || ppObjectInfo1A3FB7 == NULL)
    {
        return;
    }

    if (iObjectIndex < 1)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "3dobjman.c");
        SysExit(56);
        return;
    }

    pRecord = ppObjectInfo1A3FB7[iObjectIndex];

    if (pRecord == NULL)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "3dobjman.c");
        SysExit(116);
        return;
    }

    if (pRecord->strFileName != NULL)
    {
        FreeMemory(pRecord->strFileName);
    }

    pRecord->strFileName = (char *)AllocateMemory(strlen(strFileName) + 1);
    strcpy(pRecord->strFileName, strFileName);
    pRecord->iInstance++;
    pRecord->iUsedTimer = 0;
    pRecord->iUserHandle = -1;
    pRecord->iUsed = 0;
    pRecord->iLock = (unsigned char)b3DManagerNewObjectLock1A3FBB;
    pRecord->iType = 1;

    Log("GENERAL.LOG", "AddCacheObject( %s, %d ) Added cached object", strFileName, iObjectIndex);
}

// Address: 0x00052FD5
// Address: 0x00052FD5
ObjectInfo *AddCacheVirtualObject(int iParentHandle, int iObjectIndex, int iVirtualTexture, int iFaces)
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectInfo *pRecord;

    if (iObjectIndex > rec3DManagerSettings1A3FA7.iMaxObjects)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "3dobjman.c");
        SysExit(52);
        return NULL;
    }

    if (i3DManagerCacheObjects == 0 || ppObjectInfo1A3FB7 == NULL)
    {
        return NULL;
    }

    if (iObjectIndex < 1)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "3dobjman.c");
        SysExit(56);
        return NULL;
    }

    pRecord = ppObjectInfo1A3FB7[iObjectIndex];
    pRecord->iInstance++;
    pRecord->iUsedTimer = 0;
    pRecord->iParentHandle = (short)iParentHandle;
    pRecord->iUserHandle = -1;
    pRecord->iUsed = 0;
    pRecord->iLock = (unsigned char)b3DManagerNewObjectLock1A3FBB;
    pRecord->iVirtualTexture = (short)((iVirtualTexture & 0x1FF) << 7);
    pRecord->iFaces = iFaces;
    pRecord->iType = 2;

    pRecord = ppObjectInfo1A3FB7[iParentHandle];
    pRecord->iLock = 1;

    return pRecord;
}

// Address: 0x000530E7
// Address: 0x000530E7
int GetCacheHandle(int iObjectIndex)
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectInfo *pObjectInfo;
    int iParentHandle;
    int iNewlyLoaded;
    unsigned short *pwTextures;
    unsigned short *pwTexture;
    int iTextureBase;
    int i;

    iNewlyLoaded = 0;
    b3DManagerObjectNewlyLoaded1E9EE0 = 0;

    if (iObjectIndex > rec3DManagerSettings1A3FA7.iMaxObjects)
    {
        ErrorLog("GetCacheHandle( %d ) Out of range handle %d, total handles %d", iObjectIndex, iObjectIndex, rec3DManagerSettings1A3FA7.iMaxObjects);
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "3dobjman.c");
        SysExit(42);
    }

    if (i3DManagerCacheObjects == 0 || ppObjectInfo1A3FB7 == NULL)
    {
        return iObjectIndex;
    }

    if (iObjectIndex < 1)
    {
        ErrorLog("GetCacheHandle( %d ) Out of range handle %d, total handles %d", iObjectIndex, iObjectIndex, rec3DManagerSettings1A3FA7.iMaxObjects);
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "3dobjman.c");
        SysExit(56);

        return iObjectIndex;
    }

    pObjectInfo = ppObjectInfo1A3FB7[iObjectIndex];

    if (pObjectInfo == NULL)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "3dobjman.c");
        SysExit(116);
    }

    if (pObjectInfo->iType == 2)
    {
        iParentHandle = GetCacheHandle(pObjectInfo->iParentHandle);

        if (iParentHandle < 1)
        {
            strFileAccessError = Get3DManagerObjectFileName(iObjectIndex);
            ErrorLog("GetCacheHandle( %d ) Virtual parent does not exist", iObjectIndex);
            LogObjectErrors(pObjectInfo);
            dwSourceCodeLineNumber = __LINE__;
            strcpy(strSourceCodeFile, "3dobjman.c");
            SysExit(55);
        }

        iNewlyLoaded = b3DManagerObjectNewlyLoaded1E9EE0;
    }

    if (i3DManagerDummyManager == 1)
    {
        pObjectInfo->iUserHandle = iObjectIndex;

        return iObjectIndex;
    }

    if (pObjectInfo->iType == 2)
    {
        if (pObjectInfo->iUserHandle < 1)
        {
            pObjectInfo->iUserHandle = ObjmanCreateVirtual(iParentHandle);

            if (pObjectInfo->iUserHandle == 0)
            {
                strFileAccessError = Get3DManagerObjectFileName(iObjectIndex);
                ErrorLog("GetCacheHandle( %d ) Error creating virtual object", iObjectIndex);
                LogObjectErrors(pObjectInfo);
                dwSourceCodeLineNumber = __LINE__;
                strcpy(strSourceCodeFile, "3dobjman.c");
                SysExit(49);
            }

            iNewlyLoaded = 1;
        }

        if (iNewlyLoaded == 1)
        {
            SaveFrameTimingState();
            pwTextures = GetTextureArray(pObjectInfo->iUserHandle);

            if (pwTextures == NULL)
            {
                ErrorLog("GetCacheHandle( %d ) Retrieve texture array", iObjectIndex);
                LogObjectErrors(ppObjectInfo1A3FB7[iObjectIndex]);
                dwSourceCodeLineNumber = __LINE__;
                strcpy(strSourceCodeFile, "3dobjman.c");
                SysExit(51);
            }

            pwTexture = pwTextures;

            for (i = 0; i < pObjectInfo->iFaces; i++)
            {
                iTextureBase = *pwTexture;

                if ((iTextureBase >> 7) < 2)
                {
                    pwTexture++;
                }
                else
                {
                    iTextureBase &= 0x7F;
                    iTextureBase |= pObjectInfo->iVirtualTexture;
                    *pwTexture = iTextureBase;
                    pwTexture++;
                }
            }

            SetTextureArray(pObjectInfo->iUserHandle, pwTextures);
            RestoreFrameTimingState();
        }
    }
    else if (pObjectInfo->iUserHandle < 1)
    {
        SaveFrameTimingState();
        pObjectInfo->iUserHandle = _Om_Add_3D_File(pObjectInfo->strFileName);

        if (pObjectInfo->iUserHandle == 0)
        {
            ErrorLog("GetCacheHandle( %d ) Error loading object", iObjectIndex);
            LogObjectErrors(pObjectInfo);
            strFileAccessError = pObjectInfo->strFileName;
            dwSourceCodeLineNumber = __LINE__;
            strcpy(strSourceCodeFile, "3dobjman.c");
            SysExit(39);
        }

        b3DManagerObjectNewlyLoaded1E9EE0 = 1;
        RestoreFrameTimingState();
    }

    return pObjectInfo->iUserHandle;
}

// Address: 0x000534A0
// Address: 0x000534A0
char *Get3DManagerObjectFileName(int iObjectIndex)
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectInfo *pRecord;

    if (iObjectIndex > rec3DManagerSettings1A3FA7.iMaxObjects)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "3dobjman.c");
        SysExit(42);
    }

    if (i3DManagerCacheObjects == 0 || ppObjectInfo1A3FB7 == NULL)
    {
        return str3DManagerDummyObjectFile1A3FD7;
    }

    if (iObjectIndex < 1)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "3dobjman.c");
        SysExit(56);
    }

    pRecord = ppObjectInfo1A3FB7[iObjectIndex];

    if (pRecord == NULL)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "3dobjman.c");
        SysExit(116);
    }

    if (pRecord->iType == 2)
    {
        return Get3DManagerObjectFileName(pRecord->iParentHandle);
    }

    if (pRecord->strFileName != NULL)
    {
        return pRecord->strFileName;
    }

    return str3DManagerErrorFileName1A3FE3;
}

// Address: 0x000535A6
// Address: 0x000535A6
int FindCacheObject(char *strFilePath)
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectInfo *pRecord;
    int i;

    if (i3DManagerCacheObjects == 0 || ppObjectInfo1A3FB7 == NULL)
    {
        return 0;
    }

    for (i = 1; ; i++)
    {
        if (i >= rec3DManagerSettings1A3FA7.iMaxObjects)
        {
            return 0;
        }

        pRecord = ppObjectInfo1A3FB7[i];

        if (pRecord != NULL && pRecord->iType != 2 && pRecord->strFileName != NULL
            && stricmp(pRecord->strFileName, strFilePath) == 0)
        {
            break;
        }
    }

    pRecord->iInstance++;

    return i;
}

// Address: 0x00053B42
// Address: 0x00053B42
int LogObjectErrors(ObjectInfo *pObjectInfo)
{
    LOG_INCOMPLETE_FUNCTION()

    PushLogMode(1);

    if (pObjectInfo->iType == 2)
    {
        Log("ERROR.LOG", "Virtual Object:\n");
    }
    else
    {
        Log("ERROR.LOG", "Cache Object:\n");
    }

    Log("ERROR.LOG", "type %d", pObjectInfo->iType);
    Log("ERROR.LOG", "filename %s", pObjectInfo->strFileName);
    Log("ERROR.LOG", "lock %d", pObjectInfo->iLock);
    Log("ERROR.LOG", "used %d", pObjectInfo->iUsed);
    Log("ERROR.LOG", "user_handle %d", pObjectInfo->iUserHandle);
    Log("ERROR.LOG", "used_timer %d", pObjectInfo->iUsedTimer);
    Log("ERROR.LOG", "instance %d", pObjectInfo->iInstance);
    Log("ERROR.LOG", "parent_handle %d", pObjectInfo->iParentHandle);
    Log("ERROR.LOG", "virtual_texture %d", (unsigned short)pObjectInfo->iVirtualTexture);
    Log("ERROR.LOG", "faces %d", pObjectInfo->iFaces);

    if (pObjectInfo->iType == 2)
    {
        Log("ERROR.LOG", "Parent Object:\n");
        Log("ERROR.LOG", "type %d", pObjectInfo->iType);
        Log("ERROR.LOG", "filename %s", pObjectInfo->strFileName);
        Log("ERROR.LOG", "lock %d", pObjectInfo->iLock);
        Log("ERROR.LOG", "used %d", pObjectInfo->iUsed);
        Log("ERROR.LOG", "user_handle %d", pObjectInfo->iUserHandle);
        Log("ERROR.LOG", "used_timer %d", pObjectInfo->iUsedTimer);
        Log("ERROR.LOG", "instance %d", pObjectInfo->iInstance);
        Log("ERROR.LOG", "parent_handle %d", pObjectInfo->iParentHandle);
        Log("ERROR.LOG", "virtual_texture %d", (unsigned short)pObjectInfo->iVirtualTexture);
        Log("ERROR.LOG", "faces %d", pObjectInfo->iFaces);
    }

    return PopLogMode();
}

// Address: 0x000538CB
// Address: 0x000538CB
void CloseObjectCache()
{
    LOG_INCOMPLETE_FUNCTION()

    int iFlushedCount = 0;
    ObjectInfo *pObjectInfo;
    int i;

    if (i3DManagerDummyManager == 1)
    {
        return;
    }

    FlushFmanBuildLists();

    if (i3DManagerCacheObjects == 0 || ppObjectInfo1A3FB7 == NULL)
    {
        return;
    }

    for (i = 1; i < rec3DManagerSettings1A3FA7.iMaxObjects; i++)
    {
        pObjectInfo = ppObjectInfo1A3FB7[i];

        if (pObjectInfo->iType != 0 && pObjectInfo->iUserHandle > 0)
        {
            RemoveFmanObject(pObjectInfo->iUserHandle);

            if (GetObjectManagerError() != 0)
            {
                dwSourceCodeLineNumber = __LINE__;
                strcpy(strSourceCodeFile, "3dobjman.c");
                SysExit(45);
            }

            pObjectInfo->iUserHandle = -1;
            pObjectInfo->iUsedTimer = 0;
            pObjectInfo->iUsed = 0;
        }
    }

    if (iFlushedCount != 0)
    {
        Get3DManager1A6ECB_B9A83();
    }

    if (GetObjectManagerError() != 0)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "3dobjman.c");
        SysExit(45);
    }
}

// Address: 0x0005251A
void Close3DManagerData()
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectInfo *pRecord;
    int iObject;

    if (b3DManagerOpen1A404B != FALSE)
    {
        b3DManagerOpen1A404B = FALSE;
        CloseObjectCache();
        if (ppObjectInfo1A3FB7 != NULL)
        {
            for (iObject = 0; iObject < rec3DManagerSettings1A3FA7.iMaxObjects; iObject++)
            {
                pRecord = ppObjectInfo1A3FB7[iObject];
                if (pRecord != NULL)
                {
                    if (pRecord->strFileName != NULL)
                    {
                        FreeMemory(pRecord->strFileName);
                    }
                    FreeMemory(pRecord);
                }
            }
            FreeMemory(ppObjectInfo1A3FB7);
            ppObjectInfo1A3FB7 = NULL;
        }
        b3DManagerNewObjectLock1A3FBB = 0;
        if (pv3DManagerObjectData1A3FDB != NULL)
        {
            CloseOpenedResourceSubBlock(pv3DManagerObjectData1A3FDB);
        }
        pv3DManagerObjectData1A3FDB = NULL;
        i3DManagerLoadedObjects1A3FDF = 0;
    }
}

// Address: 0x00055943
// Address: 0x00055943
int PushConsoleTextState(int iColorIndex)
{
    LOG_INCOMPLETE_FUNCTION()

    if (recScreenGeometry2006DC.iHeight != 640)
    {
        if (bConsoleFont1A5B08 == 0)
        {
            PushTextState(data_LowFont->pvNextFont, rgbTextColorIndex1B9C24[iColorIndex], 0, pvConsoleTextBuffer1A5B1C);
        }
        else
        {
            PushTextState(pvTextFont1A2DCD, rgbTextColorIndex1B9C24[iColorIndex], 0, pvConsoleTextBuffer1A5B1C);
        }

        return SetTextShadowOffset(1, 1);
    }

    if (bConsoleFont1A5B08 == 0)
    {
        PushTextState(data_LowFont, rgbTextColorIndex1B9C24[iColorIndex], 0, pvConsoleTextBuffer1A5B1C);
    }
    else
    {
        PushTextState(data_LowFont->pvNextFont, rgbTextColorIndex1B9C24[iColorIndex], 0, pvConsoleTextBuffer1A5B1C);
    }

    return SetTextShadowOffset(2, 2);
}

// Address: 0x001A405F
int iScreenShotNumber;

// Address: 0x001A4063
int iUnknown1A4063;

// Address: 0x001E9F48
int dwMainloopSplash2Y1E9F48;

// Address: 0x001E9F4C
int dwMainloopSplash2X1E9F4C;

// Address: 0x001E9F50
int dwMainloopSplash1X1E9F50;

// Address: 0x001E9F54
int dwGxaFrameX1E9F54;

// Address: 0x001E9F5C
int iUnknown1E9F5C;

// Address: 0x0005365E
void Maintain3DManager5365E()
{
    LOG_INCOMPLETE_FUNCTION()

    int iObjectIndex;
    int iRemovedObjects = 0;

    if (i3DManagerCacheObjects != 0 && ppObjectInfo1A3FB7 != NULL && i3DManagerDummyManager != 1)
    {
        for (iObjectIndex = 1; iObjectIndex < rec3DManagerSettings1A3FA7.iMaxObjects; ++iObjectIndex)
        {
            struct ObjectInfo *pvObjectInfo = ppObjectInfo1A3FB7[iObjectIndex];

            if (pvObjectInfo->iType != 0 && pvObjectInfo->iLock == 0 && pvObjectInfo->iUserHandle > 0)
            {
                if (pvObjectInfo->iUsed != 0)
                {
                    pvObjectInfo->iUsedTimer = 0;
                    --pvObjectInfo->iUsed;
                }
                else
                {
                    ++pvObjectInfo->iUsedTimer;
                    if (pvObjectInfo->iUsedTimer > rec3DManagerSettings1A3FA7.iCacheLifetime)
                    {
                        SaveFrameTimingState();
                        RemoveFmanObject(pvObjectInfo->iUserHandle);
                        RestoreFrameTimingState();
                        ++iRemovedObjects;
                        pvObjectInfo->iUserHandle = -1;
                        pvObjectInfo->iUsedTimer = 0;
                    }
                }
            }
        }

        if (iRemovedObjects != 0)
        {
            Get3DManager1A6ECB_B9A83();
        }

        if (GetObjectManagerError() != 0)
        {
            dwSourceCodeLineNumber = __LINE__;
            strcpy(strSourceCodeFile, "3dobjman.c");
            SysExit(39);
        }
    }
}


// Address: 0x000B9B09
int DrawObjectAnimationFrame(struct ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    return AddAnimationFrame(pvObject->pvAnimationBlock, 0);
}
