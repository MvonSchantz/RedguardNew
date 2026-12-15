
#include "redguard.h"
#include "session.h"

#include "3dlib.h"
#include "3dobjman.h"
#include "andyvid.h"
#include "animate.h"
#include "anchor.h"
#include "camera.h"
#include "candle.h"
#include "codeobj.h"
#include "collide.h"
#include "compass.h"
#include "console.h"
#include "control.h"
#include "debug.h"
#include "disk.h"
#include "effects.h"
#include "fileio.h"
#include "flags.h"
#include "fx.h"
#include "fxtex.h"
#include "heapman.h"
#include "ini.h"
#include "item.h"
#include "library.h"
#include "log.h"
#include "logbook.h"
#include "main.h"
#include "map.h"
#include "mapfam.h"
#include "memory.h"
#include "message.h"
#include "mnuinv.h"
#include "mnumain.h"
#include "mprintf.h"
#include "node.h"
#include "object.h"
#include "parse.h"
#include "particle.h"
#include "physics.h"
#include "player.h"
#include "rai.h"
#include "rain.h"
#include "rope.h"
#include "rtx.h"
#include "savegame.h"
#include "shell.h"
#include "sky.h"
#include "smacker.h"
#include "speed.h"
#include "surface.h"
#include "system.h"
#include "task.h"
#include "transfer.h"
#include "usermark.h"
#include "world.h"
#include "xngine.h"
#include "WatcomEmulation.h"
#include "windows.h"
#include "io.h"
#include "sys/stat.h"
#include "direct.h"

// Address: 0x001A4DE6
int bGameOpen1A4DE6;

// Address: 0x001A4DEA
int bSessionOpen1A4DEA;

// Address: 0x000678CE
int OpenGame(void)
{
    LOG_INCOMPLETE_FUNCTION()

    Log("GENERAL.LOG", "OpenGame() Entry");

    CloseGame();

    Log("GENERAL.LOG", "OpenGame() Opening RTX system");
    OpenRtx(strSystemRtxFilename);

    Log("GENERAL.LOG", "OpenGame() Opening global flag system");
    OpenFlagSystem("SOUP386\\SOUP386.DEF");

    Log("GENERAL.LOG", "OpenGame() Opening item system");
    OpenItemSystem();

    Log("GENERAL.LOG", "OpenGame() Deleting temp games");
    DelTempGames();

    recWorldLoadState1A3F58.iWorldNumber = -1;
    recWorldLoadState1A3F58.iNextWorldNumber = -1;

    Log("GENERAL.LOG", "OpenGame() Loading moview names");
    LoadMovieNames();
    DeleteLogBookFile();

    recPlayerHealth1DEA2C.iHealth = 100;
    iPlayerState1A3891 = 0;
    iPlayerState1A3871 = 0;
    iPlayerState1A3875 = 0;
    iPlayerState1A3879 = 0;
    iPlayerState1A387D = 0;
    iPlayerState1A3881 = 0;
    iPlayerState1A3885 = 0;
    iPlayerState1A3889 = 0;
    iPlayerState1A38A1 = 0;
    iPlayerState1A388D = 0;
    bPlayerBActive1A3869 = 0;
    bLoadedSavedGame1E9EDC = 0;
    perhaps_bHudFlipFlag1F004C = 0;
    perhaps_iHudFrameIndex1F0054 = -1;
    perhaps_iHudFrameIndex1F0050 = -1;

    memset(rgWorldMapLoaded1E04FC, 0, 0xA0);

    bGameOpen1A4DE6 = TRUE;

    return Log("GENERAL.LOG", "OpenGame() Exit");
}

// Address: 0x00067A6B
int CloseGame(void)
{
    LOG_INCOMPLETE_FUNCTION()

    Log("GENERAL.LOG", "CloseGame() Entry");

    if (bGameOpen1A4DE6 == FALSE)
    {
        return Log("GENERAL.LOG", "CloseGame() Exit, game is already closed");
    }

    Log("GENERAL.LOG", "CloseGame() Description element of temp savegame");

    if (recSaveGamePreview1A3967.strText != NULL)
    {
        FreeMemory(recSaveGamePreview1A3967.strText);
        recSaveGamePreview1A3967.strText = NULL;
    }

    Log("GENERAL.LOG", "CloseGame() Closing session");
    CloseSession();

    Log("GENERAL.LOG", "CloseGame() Closing item system");
    CloseItemSystem();

    Log("GENERAL.LOG", "CloseGame() Closing global flag system");
    CloseFlagSystem();

    Log("GENERAL.LOG", "CloseGame() Closing RTX system");
    CloseRtx();

    bGameOpen1A4DE6 = FALSE;
    recWorldLoadState1A3F58.iWorldNumber = -1;
    pvPlayerObject = NULL;

    return Log("GENERAL.LOG", "CloseGame() Exit");
}

// Address: 0x00067B7D
void OpenSession()
{
    LOG_INCOMPLETE_FUNCTION()

    Log("GENERAL.LOG", "OpenSession() Entry");

    if (iTrackCommandLineParameterIsNotZero != FALSE)
    {
        OpenTrackLog();
    }

    if (rec3DManagerSettings1A3FA7.iMaxObjects < 10)
    {
        rec3DManagerSettings1A3FA7.iMaxObjects = 10;
    }

    if (rec3DManagerSettings1A3FA7.iBufferKBytes < 100)
    {
        rec3DManagerSettings1A3FA7.iBufferKBytes = 100;
    }

    if (rec3DManagerSettings1A3FA7.iHeapKBytes < 500)
    {
        rec3DManagerSettings1A3FA7.iHeapKBytes = 500;
    }

    Log("GENERAL.LOG", "OpenSession() Opening animation manager");
    Open3DManagerData(rec3DManagerSettings1A3FA7.iMaxObjects);

    Log("GENERAL.LOG", "OpenSession() Opening animation system");
    OpenAnimationSystem();

    Log("GENERAL.LOG", "OpenSession() Opening task system");
    OpenTaskSystem("SOUP386\\SOUP386.DEF");

    Log("GENERAL.LOG", "OpenSession() Opening object library");
    OpenObjectLibrary();

    Log("GENERAL.LOG", "OpenSession() Opening object system");
    OpenObjectSystem(iSystemMaxActiveObjects);

    Log("GENERAL.LOG", "OpenSession() Opening code system");
    OpenCodeSystem();

    Log("GENERAL.LOG", "OpenSession() Opening map system");
    OpenMapSystem(1000);

    Log("GENERAL.LOG", "OpenSession() Opening compass");
    OpenCompassSystem("SYSTEM\\COMPASS2.GXA");

    Log("GENERAL.LOG", "OpenSession() Opening candle");
    OpenCandleSystem("SYSTEM\\SNUFF.GXA");

    Log("GENERAL.LOG", "OpenSession() Opening node system");
    OpenNodeSystem();

    Log("GENERAL.LOG", "OpenSession() Opening family mapper");
    OpenFamilyMapper();

    Log("GENERAL.LOG", "OpenSession() Opening family system");
    OpenFamilySystem();

    Log("GENERAL.LOG", "OpenSession() Opening messaging system");
    OpenMessagingSystem(8);

    Log("GENERAL.LOG", "OpenSession() Opening group system");
    OpenGroupSystem();

    Log("GENERAL.LOG", "OpenSession() Opening shell system");
    OpenShellSystem();

    Log("GENERAL.LOG", "OpenSession() Opening effects system");
    OpenEffectsSystem(iSystemMaxEffects);

    Log("GENERAL.LOG", "OpenSession() Opening particle effects system");
    OpenParticleEffectsSystem(iSystemMaxParticles);

    Log("GENERAL.LOG", "OpenSession() Opening surface system");
    OpenSurfaceSystem();

    Log("GENERAL.LOG", "OpenSession() Opening surface sound");
    OpenSurfaceSound();

    Log("GENERAL.LOG", "OpenSession() Resetting map system");
    ResetMapSystem();

    bLoadedSavedGame1E9EDC = FALSE;
    bSessionOpen1A4DEA = TRUE;

    Log("GENERAL.LOG", "OpenSession() Exit");
}

// Address: 0x00067E52
void CloseSession(void)
{
    LOG_INCOMPLETE_FUNCTION()

    if (bSessionOpen1A4DEA != FALSE)
    {
        ClearMapFlags();
        RtxRefreshChain();
        ClearDialogLines();

        Log("GENERAL.LOG", "CloseSession() Closing the PreLight Free List");
        LogTestMapMessage("CloseSession() Closing the PreLight Free List");
        Close_PreLight_List();

        Log("GENERAL.LOG", "CloseSession() Closing the bar_buffer if active");
        LogTestMapMessage("CloseSession() Closing the bar_buffer if active");
        if (bBarBufferActive1A3F94 != FALSE && pvBarBuffer1A3F80 != NULL)
        {
            FreeMemory(pvBarBuffer1A3F80);
            pvBarBuffer1A3F80 = NULL;
            bBarBufferActive1A3F94 = FALSE;
        }

        Log("GENERAL.LOG", "CloseSession() Closing the rain system");
        LogTestMapMessage("CloseSession() Closing the rain system");
        CloseRainSystem();

        Log("GENERAL.LOG", "CloseSession() Closing surface sound");
        LogTestMapMessage("CloseSession() Closing surface sound");
        CloseSurfaceSound();

        Log("GENERAL.LOG", "CloseSession() Closing the surface system");
        LogTestMapMessage("CloseSession() Closing the surface system");
        CloseSurfaceSystem();

        Log("GENERAL.LOG", "CloseSession() Closing the particle effects system");
        LogTestMapMessage("CloseSession() Closing the particle effects system");
        CloseParticleEffectsSystem();

        Log("GENERAL.LOG", "CloseSession() Closing the effects system");
        LogTestMapMessage("CloseSession() Closing the effects system");
        CloseEffectsSystem();

        Log("GENERAL.LOG", "CloseSession() Closing shell system");
        LogTestMapMessage("CloseSession() Closing shell system");
        CloseShellSystem();

        Log("GENERAL.LOG", "CloseSession() Closing group system");
        LogTestMapMessage("CloseSession() Closing group system");
        CloseGroupSystem();

        Log("GENERAL.LOG", "CloseSession() Closing messaging system");
        LogTestMapMessage("CloseSession() Closing messaging system");
        CloseMessagingSystem();

        Log("GENERAL.LOG", "CloseSession() Closing family system");
        LogTestMapMessage("CloseSession() Closing family system");
        CloseFamilySystem();

        Log("GENERAL.LOG", "CloseSession() Closing family mapping system");
        LogTestMapMessage("CloseSession() Closing family mapping system");
        CloseFamilyMapper();

        Log("GENERAL.LOG", "CloseSession() Closing node system");
        LogTestMapMessage("CloseSession() Closing node system");
        CloseNodeSystem();

        Log("GENERAL.LOG", "CloseSession() Closing candle display system");
        LogTestMapMessage("CloseSession() Closing candle display system");
        CloseCandleSystem();

        Log("GENERAL.LOG", "CloseSession() Closing compass system");
        LogTestMapMessage("CloseSession() Closing compass system");
        CloseCompassSystem();

        Log("GENERAL.LOG", "CloseSession() Closing sky system");
        LogTestMapMessage("CloseSession() Closing sky system");
        CloseSkySystem();

        Log("GENERAL.LOG", "CloseSession() Closing rope system");
        LogTestMapMessage("CloseSession() Closing rope system");
        CloseRopeSystem();

        Log("GENERAL.LOG", "CloseSession() Closing mapping system");
        LogTestMapMessage("CloseSession() Closing mapping system");
        CloseMapSystem();

        Log("GENERAL.LOG", "CloseSession() Closing tasking system");
        LogTestMapMessage("CloseSession() Closing tasking system");
        CloseTaskSystem();

        Log("GENERAL.LOG", "CloseSession() Closing code object system");
        LogTestMapMessage("CloseSession() Closing code object system");
        CloseCodeSystem();

        Log("GENERAL.LOG", "CloseSession() Closing object system");
        LogTestMapMessage("CloseSession() Closing object system");
        CloseObjectSystem();
        pvPlayerObject = NULL;

        Log("GENERAL.LOG", "CloseSession() Closing object library system");
        LogTestMapMessage("CloseSession() Closing object library system");
        CloseObjectLibrary();

        Log("GENERAL.LOG", "CloseSession() Closing animation system");
        LogTestMapMessage("CloseSession() Closing animation system");
        CloseAnimationSystem();

        Log("GENERAL.LOG", "CloseSession() Closing game 3d library system");
        LogTestMapMessage("CloseSession() Closing game 3d library system");
        CloseGameROB();

        Log("GENERAL.LOG", "CloseSession() Closing world system");
        LogTestMapMessage("CloseSession() Closing world system");
        if (bWorldSystemOpen1A3671 != FALSE)
        {
            CloseWorldSystem();
        }

        Log("GENERAL.LOG", "CloseSession() Closing 3d manager");
        LogTestMapMessage("CloseSession() Closing 3d manager");
        FlushCachedObjects();
        Close3DManagerData();

        Log("GENERAL.LOG", "CloseSession() Deleting default texture group");
        LogTestMapMessage("CloseSession() Deleting default texture group");
        ClearTextureGroup(31);

        Log("GENERAL.LOG", "CloseSession() Closing RAI system");
        LogTestMapMessage("CloseSession() Closing RAI system");
        CloseRaiSystem();

        StopAllSoundHandles();
        bSessionOpen1A4DEA = FALSE;
        CloseTrackChain();

        Log("GENERAL.LOG", "CloseSession() Exit, session is now closed");
        LogTestMapMessage("CloseSession() Complete");
    }
}

