
#include "redguard.h"
#include "3dobjman.h"
#include "andyvid.h"
#include "bsfile5.h"
#include "camera.h"
#include "candle.h"
#include "cheats.h"
#include "collide.h"
#include "combat.h"
#include "compass.h"
#include "console.h"
#include "control.h"
#include "disk.h"
#include "err.h"
#include "fileio.h"
#include "flags.h"
#include "gentask.h"
#include "fxtex.h"
#include "heapman.h"
#include "ini.h"
#include "item.h"
#include "log.h"
#include "logbook.h"
#include "main.h"
#include "map.h"
#include "memory.h"
#include "message.h"
#include "mnuinv.h"
#include "mnumain.h"
#include "parse.h"
#include "physics.h"
#include "player.h"
#include "rai.h"
#include "rope.h"
#include "rtx.h"
#include "savegame.h"
#include "session.h"
#include "shell.h"
#include "smacker.h"
#include "codeobj.h"
#include "speed.h"
#include "system.h"
#include "tables.h"
#include "task.h"
#include "transfer.h"

#include "vector.h"
#include "usermark.h"
#include "world.h"
#include "xngine.h"

#include <conio.h>

#include <time.h>

#include <windows.h>

#include "WatcomEmulation.h"

#include "mss.h"

#if defined(PORTED)
#include "mss_extension.h"

#include "Iso9660Emulation.h"
#endif

#include "MCGA.h"

#include <io.h>
#include <sys/stat.h>
#include <direct.h>

#include "mprintf.h"

#include "keyboard.h"
#include "video.h"
#include "nodegen.h"
#include "mouse.h"
#include "idebug.h"
#include "debug.h"
#include "3dfx.h"
#include "glideext.h"

#if defined(PORTED)
static unsigned int dwCdRomDiscHandle;

#define CD_IMAGE_CANDIDATE_COUNT 3
static const char *rgstrCdImageNames[CD_IMAGE_CANDIDATE_COUNT] = { "RedguardCD2.cue", "game.ins",
                                                                   "REDGUARD.ins" };

static void OpenCdRomEmulation()
{
    char rgDriveLetter[2] = { 0 };
    char rgModulePath[MAX_PATH];
    char rgSearchDirectoryList[2][MAX_PATH];
    char rgCandidatePath[MAX_PATH];
    wchar_t rgCandidatePathWide[MAX_PATH];
    char *strAnimationDrive = ReadIniFileString("SYSTEM.INI", "SYSTEM", "animation_drive");
    int iNameIndex;
    int iSearchDirectoryIndex;

    if (strAnimationDrive != NULL && strAnimationDrive[0] != '\0')
    {
        rgDriveLetter[0] = strAnimationDrive[0];
    }

    Iso9660_Initialize();

    rgSearchDirectoryList[0][0] = '\0';
    rgSearchDirectoryList[1][0] = '\0';
    if (GetModuleFileNameA(NULL, rgModulePath, sizeof(rgModulePath)) > 0)
    {
        char *strLastSeparator = strrchr(rgModulePath, '\\');
        if (strLastSeparator != NULL)
        {
            *strLastSeparator = '\0';
            snprintf(rgSearchDirectoryList[0], sizeof(rgSearchDirectoryList[0]), "%s\\", rgModulePath);
            strLastSeparator = strrchr(rgModulePath, '\\');
            if (strLastSeparator != NULL)
            {
                *strLastSeparator = '\0';
                snprintf(rgSearchDirectoryList[1], sizeof(rgSearchDirectoryList[1]), "%s\\", rgModulePath);
            }
        }
    }

    for (iNameIndex = 0; iNameIndex < CD_IMAGE_CANDIDATE_COUNT; iNameIndex++)
    {
        for (iSearchDirectoryIndex = 0; iSearchDirectoryIndex < 2; iSearchDirectoryIndex++)
        {
            if (rgSearchDirectoryList[iSearchDirectoryIndex][0] == '\0')
            {
                continue;
            }

            snprintf(rgCandidatePath, sizeof(rgCandidatePath), "%s%s",
                     rgSearchDirectoryList[iSearchDirectoryIndex], rgstrCdImageNames[iNameIndex]);
            if (_access(rgCandidatePath, 0) != 0)
            {
                continue;
            }

            mbstowcs(rgCandidatePathWide, rgCandidatePath, MAX_PATH);
            rgCandidatePathWide[MAX_PATH - 1] = L'\0';
            dwCdRomDiscHandle = Iso9660_RegisterImage(rgCandidatePathWide,
                                                      (rgDriveLetter[0] != '\0') ? rgDriveLetter : NULL);
            if (dwCdRomDiscHandle != 0)
            {
                return;
            }
        }
    }
}

static void CloseCdRomEmulation()
{
    Iso9660_Shutdown();
    dwCdRomDiscHandle = 0;
}
#endif


int iAsmStructureSize = 783;
int iCStructureSize = 783;

// Address: 0x001A1D3F
int iSystemFidelity;

// Address: 0x001A1D43
int perhaps_iCameraAngleBankMode1A1D43;

// Address: 0x001A1D93
int iSystemSound;

// Address: 0x001A1DA3
int iSystemStartFade = 1;

// Address: 0x001A1DF3
int iDebugFinalVersion;

// Address: 0x001A1DB3
int iObjsCommandLineParameter;

// Address: 0x001A1D27
int bWalkCommandLineParameter;

// Address: 0x001A1D2B
int iRecoverCommandLineParameter;

// Address: 0x001A1DFB
int iStartWorldNumber;

// Address: 0x001A1DFF
int iStartMarkerNumber;

// Address: 0x001A1E3B
int bDebugTestMaps;

// Address: 0x001A1D6B
int iSystemDisableText = 1;

// Address: 0x001A1D6F
int iSystemDisableDebugText;

// Address: 0x001A1D08
BitmapEntry *pvStartupBitmap1A1D08;

// Address: 0x001A1D16
int iUnknown1A1D16;

SystemLoadFlags1A1D1A recSystemLoadFlags1A1D1A = { TRUE, TRUE, TRUE, TRUE, TRUE };  // Address: 0x001A1D1A
int iSystemFloatingPointPhysics = 1;  // Address: 0x001A1D2F
int iDebugMemoryManager = 1;  // Address: 0x001A1D33
int iDebugDisplayMasters;  // Address: 0x001A1D37
int iDebugDisplaySlaves;  // Address: 0x001A1D3B
int iScreenLinearInterlace;  // Address: 0x001A1D47
int iDebugDisplayEdges;  // Address: 0x001A1D4F
int iScreenUseUvbLib;  // Address: 0x001A1D5F
int iDebugIgnoreErrors;  // Address: 0x001A1D73
int iDebugMapLog;  // Address: 0x001A1D7B
int iCyrusPolyPushUnits = 4;  // Address: 0x001A1D7F
int iDebugDisableFamily;  // Address: 0x001A1D83
int iDebugDisableSlaves;  // Address: 0x001A1D87
int iDebugDisableMasterSlaves;  // Address: 0x001A1D8B
int iDebugFamilyLog;  // Address: 0x001A1D8F
int i3DManagerCacheObjects = 1;  // Address: 0x001A1D97
int iDebugScriptLog;  // Address: 0x001A1D9B
int iDebugShowManager;  // Address: 0x001A1D9F
int iCyrusAutoGrab;  // Address: 0x001A1DA7
int iDebugDisplayNodeMap;  // Address: 0x001A1DAB
int iDebugObjectSystemLog;  // Address: 0x001A1DB7
int iDebugConvertStaticAngles;  // Address: 0x001A1DBB
int iSystemMaxActiveObjects = 32;  // Address: 0x001A1DBF
int iSystemMaxEffects = 32;  // Address: 0x001A1DC3
int iDebugDefChecksum = 1;  // Address: 0x001A1DC7
int iCheckFacesCommandLineParameter;  // Address: 0x001A1DCB
int iUnknown1A1DCF;  // Address: 0x001A1DCF
int iDebugRenderLog;  // Address: 0x001A1DDF
int iGameSwimDepth = 40;  // Address: 0x001A1DD3
int iGameRtxPickupOverrideTime = 36;  // Address: 0x001A1DD7
int iGamePlayerDeadTime;  // Address: 0x001A1DE3
int iGamePlayerFallDeadTime;  // Address: 0x001A1DE7
int iSystemMaxRemapObjects = 32;  // Address: 0x001A1DEB
int iDebugDisplayNodes = 1;  // Address: 0x001A1DEF
int iDebugDisplayMarkers;  // Address: 0x001A1DF7
int i3DManagerInViewEnabled;  // Address: 0x001A1E03
int iSystemPreValidate;  // Address: 0x001A1E07
int iSystemMaxParticles = 200;  // Address: 0x001A1E1B
int iSystemDisableEffects;  // Address: 0x001A1E1F
int iGameLineupDistance = 32768;  // Address: 0x001A1E23
int perhaps_dwFreeCameraMode1A1E27;  // Address: 0x001A1E27
int iMiscNodeTimer = 36;  // Address: 0x001A1E2B
int iNomCommandLineParameterIsNotZero;  // Address: 0x001A1E33
int iDebugDisplayPlayerNode1A1E37;  // Address: 0x001A1E37
int iOldLgtCommandLineParameter;  // Address: 0x001A1E3F
int iF3DCommandLineParameterIsZero;  // Address: 0x001A1E43
int bStaticRenderActive1A1E47 = TRUE;  // Address: 0x001A1E47
int iDebugDisplayMonitorNodeMarkers;  // Address: 0x001A1E4B
int iDebugDisplayMonitorNodeLogs;  // Address: 0x001A1E4F
int iGameDialogRadius = 512;  // Address: 0x001A1E57
int perhaps_iEdgeBuildDebugMarker1A1E5B;  // Address: 0x001A1E5B
int iDebugMemoryMonitor;  // Address: 0x001A1E5F
int iGameCombatSphereScale = 230;  // Address: 0x001A1E63
int iTrackCommandLineParameterIsNotZero;  // Address: 0x001A1E67
int iNoraiCommandLineParameterIsNotZero;  // Address: 0x001A1DAF

// Address: 0x00160021
int iDebugTaskDebug;

char *strsCommandLineSwitchTable[50] = {
    "?", "help", "nodrive", "nocpu", "nosound", "nosvga", "lock", "logs",
    "ol", "usevbe", "novbe", "lres", "mres", "hres", "q", "ie", "dm", "norai",
    "walk", "recover", "vcomment", "novcomment", "ver", "it", "objs", "info",
    "convert", "checkrgm", "cson", "csoff", "checkfaces", "slog", "mxa", "lf",
    "npl", "idebug", "w", "fv", "nfv", "nom", "pe", "rlog", "testmaps",
    "oldlgt", "f3d", "outside", "pvod", "pvom", "track", 0
};

char *strsCommandLineDescriptionTable[50] = {
    "", "",
    "disable startup drive checks",
    "disable cpu id and speed checks",
    "disable all sound",
    "disable svga tests, (svga will still work)",
    "lock out windows until game exit",
    "force error file logging",
    "force object system file logging",
    "force UNIVBE library loading",
    "disable UNIVBE library loading",
    "force low res (320x200)",
    "force medium res (320x400)",
    "force high res (640x480)",
    "force 'quiet' mode",
    "ignore none fatal errors",
    "force use of dummy object manager",
    "ignore RAI maps and load BS-Edit maps only",
    "generate walk map from .PUT file",
    "recover a crashed or incompleted walk",
    "force writing of version comments",
    "force no writing of version comments",
    "display version and build info",
    "<filename>,[<chunk name>] test RIFF files for integrity",
    "output a file (OBJECTS.TXT) of objects and their positions",
    "display startup information",
    "convert old BS-Edit angles to new angles",
    "scans RGM files for uncompiled scripts and missing files",
    "force SOUP386.DEF checksum on",
    "force SOUP386.DEF checksum off",
    "compare 3D against 3DC object faces of virtual objects",
    "open and write player surface log, (needs .CFG path)",
    "Show max number of anim groups for this executable",
    "Starts the Game with the FX Light Flag On",
    "Starts the Game with PreLighting Off",
    "enable IPX debugging log",
    "[world number [marker]] load specific world number",
    "force final version flag to on",
    "force final version flag to off",
    "no object mapping, (for walk maps)",
    "pause on DOS error reporting",
    "turn first frame render log on",
    "test load all the game maps",
    "ignore LGT in RGM files, use LGT files instead",
    "run 3d manager in fast mode",
    "generate PVOList outside",
    "debug PVOList",
    "merge PVOList and patches",
    "enable object system memory tracking",
    0
};

// Address: 0x0017416F
static char strCommandLineHelpBuffer[130];

// Address: 0x001A1E6B
int perhaps_TestMapCycleCount1A1E6B;

// Address: 0x001A1E6F
SystemExitState1A1E6F recSystemExitState1A1E6F;

// Address: 0x001A1D4B
int iDebugConsoleError;

// Address: 0x001A1D53
int iDebugAttemptRecover;

// Address: 0x001A1D57
int iDebugSoftwareInterrupt;

// Address: 0x001A1D5B
int iDebugSoftwareBreak;

// Address: 0x001A1D10
BitmapEntry *perhaps_pvChain1A1D10;

// Address: 0x001A1D0C
char *strVersionComments = "Fixed camera reset bug, (see leaving the catacombs).\n";

// Address: 0x00173C30
char strLastVersionNumber[VERSION_NUMBER_SIZE];

// Address: 0x00173CB2
char strVersionNumber[VERSION_NUMBER_SIZE];

// Address: 0x002055C0
KeyboardData2055C0 recKeyboardData2055C0;

// Address: 0x00022B66
int SysExit(int iErrorNo)
{
    LOG_INCOMPLETE_FUNCTION()

    int iResult = 0;
    int iStatus = 0;

    recSystemExitState1A1E6F.iCounter++;
    iDebugEnableLogs = 1;
    Close3DManager();

    if (recSystemExitState1A1E6F.iStage == -1)
    {
        recSystemExitState1A1E6F.iStage = 0;

        if (iErrorNo != 0 && iErrorNo != 141 && iVideoMode1A3300 != -1 && iDebugConsoleError == 1)
        {
            iStatus = 0;
            PrintErrorToTextScreen(iErrorNo, NULL);

            if (iDebugAttemptRecover != 0)
            {
                recSystemExitState1A1E6F.iStage = -1;
                recSystemExitState1A1E6F.iCounter = -1;
                bKeyboardDataFlag1A79AB = FALSE;

                return iResult;
            }
        }
    }

    perhaps_bExitFlag1A4067 = FALSE;

    if (recSystemExitState1A1E6F.iStage == 0)
    {
        Log("EXIT.LOG", "SysExit( %d ) Closing 32-bit disk system", iErrorNo);
        recSystemExitState1A1E6F.iStage++;
        CloseDiskSystem();
    }

    if (recSystemExitState1A1E6F.iStage == 1)
    {
        recSystemExitState1A1E6F.iStage = 2;
        Log("EXIT.LOG", "SysExit( %d ) Deinitializing the combat system", iErrorNo);
        DeinitializeCombatSystem();
        Log("EXIT.LOG", "SysExit( %d ) Deinitializing the menu system", iErrorNo);
        DeinitializeMenuSystem();
        Log("EXIT.LOG", "SysExit( %d ) Closing the XnGine", iErrorNo);
        CloseXnGine();
        Log("EXIT.LOG", "SysExit( %d ) Closing the video system", iErrorNo);
        CloseVideoSystem();

        SetDosVideoMode(3);

        if (perhaps_pvChain1A1D10 != NULL)
        {
            FreeLinkedChain(perhaps_pvChain1A1D10);
        }

        perhaps_pvChain1A1D10 = NULL;

        if (pvXnginePaletteBuffer1A3659 != NULL)
        {
            FreeMemory(pvXnginePaletteBuffer1A3659);
            pvXnginePaletteBuffer1A3659 = NULL;
        }

        FreeLevelData();
    }

    if (recSystemExitState1A1E6F.iStage == 2)
    {
        recSystemExitState1A1E6F.iStage = 3;
        Log("EXIT.LOG", "SysExit( %d ) Closing the sound system", iErrorNo);
        CloseSoundSystem();
        Log("EXIT.LOG", "SysExit( %d ) Closing the redbook audio system", iErrorNo);
        CloseRedbookAudioSystem();
#if defined(PORTED)
        Log("EXIT.LOG", "SysExit( %d ) Closing the CD image emulation", iErrorNo);
        CloseCdRomEmulation();
#endif
    }

    if (recSystemExitState1A1E6F.iStage == 3)
    {
        recSystemExitState1A1E6F.iStage = 4;
        Log("EXIT.LOG", "SysExit( %d ) Restoring DOS keyboard interrupt", iErrorNo);
        RestoreKeyboardInterrupt();
    }

    if (recSystemExitState1A1E6F.iStage == 4)
    {
        recSystemExitState1A1E6F.iStage = 5;
        Log("EXIT.LOG", "SysExit( %d ) Closing the heap manager", iErrorNo);
        CloseHeapManager();
    }

    if (recSystemExitState1A1E6F.iStage == 5)
    {
        recSystemExitState1A1E6F.iStage = 6;
        Log("EXIT.LOG", "SysExit( %d ) Unlocking Windows", iErrorNo);
        UnlockWindows();
    }

    Log("EXIT.LOG", "SysExit( %d ) Closing the debug system", iErrorNo);
    CloseDebugSystem();
    Log("EXIT.LOG", "SysExit( %d ) Closing the IPX gateway", iErrorNo);
    CloseIpxGateway();
    FreeRtxMessages();
    ParseCloseFile();
    CloseCheats();
    CloseFonts();

    if (pbNormalizedString != NULL)
    {
        FreeMemory(pbNormalizedString);
    }

    if (iErrorNo != -99)
    {
        printf("RedGuard version %s [build %s]\nCopyright (c)1996-98 Bethesda Softworks, All Rights Reserved.\n\n", strVersion, strBuildNumber);
    }

    if (iErrorNo <= 0)
    {
        if (iErrorNo != -99)
        {
            PrintExitText();
        }
    }
    else
    {
        iStatus = 0;
        PrintError(iErrorNo, 0);
    }

    if (recSystemExitState1A1E6F.iCounter != 0)
    {
        printf("\nAmbiguous system exit multiple re-entrant.\nSystem exited %d times.\n", recSystemExitState1A1E6F.iCounter);
    }

    if (iErrorNo == 165)
    {
        fprintf(&fSomeFilePerhapsTheLog, "%s\n", GetExitText());
        fflush(&fSomeFilePerhapsTheLog);
    }

    printf("\n");
    Log("EXIT.LOG", "SysExit( %d ) Exiting back to DOS", iErrorNo);

    exit(iErrorNo);

    return iStatus;
}

// Address: 0x00022EE6
void ReportErrorAndExit(int iErrorCode, const char *strOriginalSourceCodeFile, int iLineNumber)
{
    LOG_INCOMPLETE_FUNCTION()

    ResetConsole();
    CloseSoundSystem();
    CloseRedbookAudioSystem();
#if defined(PORTED)
    CloseCdRomEmulation();
#endif
    RestoreKeyboardInterrupt();
    printf("RedGuard version %s [build %s]\nCopyright (c)1996-98 Bethesda Softworks, All Rights Reserved.\n\n",
            strVersion, strBuildNumber);

    if (iErrorCode == -1)
    {
        printf("\nAn error occured while attempting to initialize the GX system. This could\n"
                "be due to missing files in the FONTS and SYSTEM directories. Check that all\n"
                "files belonging to the GX system exist, and can be accessed.");
    }
    else if (iErrorCode != 0)
    {
        ResetConsole();
        printf("In %s at line %d\n", strOriginalSourceCodeFile, iLineNumber);
        PrintError(iErrorCode, NULL);
    }
    else
    {
        printf("Quote of the day, \"Life is a bannana\".\n");
    }

    exit(iErrorCode);
}

// Address: 0x00023A91
int HandleDebugSoftwareInterrupt(void)
{
    LOG_INCOMPLETE_FUNCTION()

    int iResult = 0;

    if (iDebugSoftwareInterrupt == 0)
    {
        return iResult;
    }

    if (recKeyboardData2055C0.rgKeyState[29] != 0 && recKeyboardData2055C0.rgKeyState[56] != 0 && recKeyboardData2055C0.rgKeyState[46] != 0)
    {
        __debugbreak();
    }

    if (dwDosErrorCode != 0)
    {
        if (iVideoMode1A3300 != -1)
        {
            iDebugConsoleError = 1;
        }

        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "main.c");
        iResult = SysExit(142);
    }

    if (bRtxTextScreenActive1A5B4C != FALSE)
    {
        if (bRtxTextMode1A5B44 != FALSE && (recKeyboardData2055C0.rgKeyState[DEBUG_INTERRUPT_REQUEST_KEY_INDEX] != FALSE || bKeyboardDataFlag1A79AB != FALSE))
        {
            RtxRestoreMode();
            bKeyboardDataFlag1A79AB = FALSE;
            recKeyboardData2055C0.rgKeyState[DEBUG_INTERRUPT_REQUEST_KEY_INDEX] = FALSE;
        }
    }
    else if ((bRtxTextScreenShown1A5B48 == TRUE || bRtxTextMode1A5B44 == FALSE) && iVideoMode1A3300 != -1 && recKeyboardData2055C0.rgKeyState[DEBUG_INTERRUPT_REQUEST_KEY_INDEX] != FALSE)
    {
        recKeyboardData2055C0.rgKeyState[DEBUG_INTERRUPT_REQUEST_KEY_INDEX] = FALSE;

        if (bRtxTextScreenShown1A5B48 == TRUE)
        {
            RtxRestoreMode();
            return iResult;
        }

        if (perhaps_bExitFlag1A4067 == TRUE)
        {
            RtxSetPendingMode();
            return iResult;
        }

        bConsoleTakeoverRequest1A6181 = FALSE;
        iConsoleTextScreenRequest1A6185 = 0;
        iRtxOverlayCountdown1A5B50 = 0;

        RtxApplyMode();
        return iResult;
    }
    else if (iDebugSoftwareBreak == 1 && perhaps_bExitFlag1A4067 == FALSE && bKeyboardDataFlag1A79AB != FALSE)
    {
        bKeyboardDataFlag1A79AB = FALSE;
        iDebugConsoleError = 0;
        iDebugAttemptRecover = 0;
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "main.c");

        return SysExit(141);
    }

    return iResult;
}

// Address: 0x00020000
int main(int argc, char *argv[], char *envp[])
{
    LOG_INCOMPLETE_FUNCTION()


#if defined(PORTED)
    char logPath[MAX_PATH];
    strcpy(logPath, argv[0]);
    char* exePos = strstr(logPath, "RedguardNew.exe");
    strcpy(exePos, "BITMAP.LOG");
    remove(logPath);
    strcpy(exePos, "ERROR.LOG");
    remove(logPath);
    strcpy(exePos, "EXIT.LOG");
    remove(logPath);
    strcpy(exePos, "GENERAL.LOG");
    remove(logPath);
    strcpy(exePos, "MENU.LOG");
    remove(logPath);
    strcpy(exePos, "SAVEFILE.LOG");
    remove(logPath);
    strcpy(exePos, "STARTUP.LOG");
    remove(logPath);
    strcpy(exePos, "TESTMAPS.LOG");
    remove(logPath);
    strcpy(exePos, "TESTMAPS.LOG");
    remove(logPath);
    strcpy(exePos, "SCROBJ.LOG");
    remove(logPath);
    strcpy(exePos, "KEYBOARD.LOG");
    remove(logPath);
#endif


    int iState = MAIN_STATE_START;
    int bRunning = TRUE;
    char *strConsoleVer;
    char *strSaveGameVer;
    char *strSoundLibraryVer;
    char *strAnimationDrive;

    (void)envp;

    InitializeErrorSystem(4);
    bStartupFlag1BB3BC = 0;

    if (iAsmStructureSize != iCStructureSize)
    {
        printf("Assembly and C object structure size are different.\nAsm\t%d bytes\nC\t%d bytes", iAsmStructureSize, iCStructureSize);
        exit(1);
    }

    if (ParseCommandLine(argc, argv, strsCommandLineSwitchTable) == 0)
    {
        ShowCommandLineHelp();
        printf("Unknown command line switch: \"%s\".\n", strsCommandLineSwitches[recCommandLineCounts2050FC.iSwitchCount]);
        exit(0);
    }

    if (CheckForCommandLineParameter("mxa") != NULL)
    {
        printf("\nMax animation groups in this version %d.\n", 169);
        exit(0);
    }

    if (CheckForCommandLineParameter("ver") != NULL)
    {
        strConsoleVer = strConsoleVersion;
        strSaveGameVer = strSaveGameVersion;
        strSoundLibraryVer = GetSoundLibraryVersionString();
        printf(
            "RedGuard Version Information\n"
            "==============================================================================\n"
            "Game version             %s\n"
            "Game build               %s\n"
            "Watcom32 version         %s\n"
            "Sound library version    %s\n"
            "Save game version        %s\n"
            "Console version          %s0\n"
            "\n",
            strVersion,
            strBuildNumber,
            "2.91",
            strSoundLibraryVer,
            strSaveGameVer,
            strConsoleVer);
        exit(0);
    }

    if (CheckForCommandLineParameter("lf") != NULL)
    {
        bFxLightFlag1A5B7C = 2;
    }

    if (CheckForCommandLineParameter("?") != NULL || CheckForCommandLineParameter("help") != NULL)
    {
        ShowCommandLineHelp();
        exit(0);
    }

    if (CheckForCommandLineParameter("it") != NULL)
    {
        if (recCommandLineCounts2050FC.iArgumentCount < 1)
        {
            printf("\nYou must supply a filename, (wildcards allowed), for testing.\n");
            exit(1);
        }

        if (recCommandLineCounts2050FC.iArgumentCount > 2)
        {
            printf("\nToo many arguments !\n");
            exit(1);
        }

        if (recCommandLineCounts2050FC.iArgumentCount == 2)
        {
            exit(TestRiffFiles(strsCommandLineArguments[1], strsCommandLineArguments[2]));
        }

        exit(TestRiffFile(strsCommandLineArguments[1]));
    }

    bPreLighting1A6F6A = CheckForCommandLineParameter("npl") == NULL;

    if (SetProgramDirectory() == 0)
    {
        printf("\nCritical Disk Error, RedGuard can not run.\n");
        exit(1);
    }

    SysStart();
    Log("GENERAL.LOG", "main( %d, %p ) Opening the main menu", argc, argv);
    OpenMainMenu();
    OpenScrollWindow();

    if (CheckMenuSystem() == FALSE)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "main.c");
        SysExit(115);
    }

    Log("GENERAL.LOG", "main( %d, %p ) Opening the inventory menu", argc, argv);
    OpenInventoryMenu();

    if (CheckMenuSystem() == FALSE)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "main.c");
        SysExit(115);
    }

    if (CheckForCommandLineParameter("objs") != NULL)
    {
        iObjsCommandLineParameter = 1;
    }

    if (CheckForCommandLineParameter("walk") != NULL)
    {
        bWalkCommandLineParameter = TRUE;
        iRecoverCommandLineParameter = 0;
    }

    if (CheckForCommandLineParameter("recover") != NULL)
    {
        iRecoverCommandLineParameter = 1;
        bWalkCommandLineParameter = TRUE;
    }

    if (iDebugEnableLogs == 3 || iDebugEnableLogs == 5)
    {
        RtxSetLogging(TRUE);
    }
    else if (iDebugEnableLogs > 1)
    {
        RtxSetLogging(FALSE);
    }

#if defined(PORTED)
    OpenCdRomEmulation();
#endif

    if (iSystemSound)
    {
        Log("GENERAL.LOG", "Initializing sound system");
        ShowLoadingMessage("Loading Sound");
        AIL_startup_stack();
        AIL_set_preference(DIG_MIXER_CHANNELS, 24);
        SetSoundCallback(HandleSoundSystemError);
        iFastSound1A76CC = ReadIniFileInt("system.ini", "system", "fast_sound");
        InitializeSoundCard();

#if defined(PORTED)
        if (AIL_EXT_redbook_register_track_image(dwCdRomDiscHandle) == 1)
        {
            AIL_EXT_redbook_set_emulation(EXT_REDBOOK_IMAGE);
        }
#endif

        if (ReadIniFileInt("system.ini", "system", "redbook"))
        {
            if (bRedbookSystem1A7770 == FALSE)
            {
                strAnimationDrive = ReadIniFileString("SYSTEM.INI", "SYSTEM", "animation_drive");

                if (strAnimationDrive != NULL)
                {
                    Log("GENERAL.LOG", "Opening redbook on drive %c.", (unsigned char)*strAnimationDrive);
                    iRedbookResult1A776C = AIL_redbook_open_drive(*strAnimationDrive);
                    Log("GENERAL.LOG", "Redbook returned %X.", iRedbookResult1A776C);

                    if (iRedbookResult1A776C != NULL)
                    {
                        bRedbookSystem1A7770 = TRUE;
                    }

                    Log("GENERAL.LOG", "Redbook system %d.", bRedbookSystem1A7770);
                }
            }

            SetRedbookVolume(ReadIniFileInt("system.ini", "system", "redbook_volume"));
        }

        Log("GENERAL.LOG", "Opening sound effects");
        OpenSoundEffects("SOUND\\MAIN.SFX", iSystemFidelity);
    }

    if (dwSoundFlag205144 == NULL || iSystemSound == 0)
    {
        dwDialogFlags = 0x10000;
    }

    InitializeSmackerSystem();
    Log("GENERAL.LOG", "Entering the mainloop");

    if (bWalkCommandLineParameter == TRUE)
    {
        OpenGame();
        LoadMap(iStartWorldNumber, iStartMarkerNumber, 0);
        LoadWalkMap(strsCommandLineArguments[1]);
    }

    bRunning = TRUE;

    while (bRunning)
    {
        switch (iState)
        {
        case MAIN_STATE_MAIN_MENU:
            iState = ShowMainMenu(2);
            dwMenuFlag1E9F74 = 0;
            break;

        case MAIN_STATE_START:
            OpenGame();
            iState = 0;

            if (iDebugFinalVersion)
            {
                if (HasAutoSave() != 0)
                {
                    iSystemStartFade = 1;
                    iState = ShowMainMenu(1);
                }
                else
                {
                    iWorldFlag1A3F74 = 1;

                    if (ReadIniFileInt("MENU.INI", "GENERAL", "ignore_autosave"))
                    {
                        Log("GENERAL.LOG", "Loading the map");
                        LoadMap(iStartWorldNumber, iStartMarkerNumber, 0);
                    }
                    else
                    {
                        SetStartupFade(-1);
                        PlayMenuMovie(0, 0, 1);
                        Set3dfxTextState(0, -256);
                        Log("GENERAL.LOG", "Loading the map");
                        LoadMap(iStartWorldNumber, iStartMarkerNumber, 1024);
                        DrawSword(pvPlayerObject);
                    }
                }
            }
            else
            {
                iWorldFlag1A3F74 = 1;
                Log("GENERAL.LOG", "Loading the map");
                LoadMap(iStartWorldNumber, iStartMarkerNumber, 0);
            }

            break;

        case MAIN_STATE_WALK_MAP:
            ReportMachine();
            FreeWalkMapChain();
            RtxRefreshChain();
            ClearDialogLines();
            StopAllSoundHandles();
            LockoutPlayer(pvPlayerObject, 0);
            RefreshPlayer();
            OpenGame();
            PlayMenuMovie(0, 0, 1);
            Set3dfxTextState(0, -256);
            Log("GENERAL.LOG", "Loading the map");
            iWorldFlag1A3F74 = 1;
            LoadMap(0, 0, 1024);
            DrawSword(pvPlayerObject);
            iState = 0;
            dwMenuFlag1E9F74 = 0;
            break;

        case MAIN_STATE_LOAD_SAVED_GAME:
            iWorldFlag1A3F74 = 0;
            LoadSavedGame(iSavedGameSlotToLoad, 1);
            iSystemStartFade = (iScreenResolutionB != 1 && iScreenResolutionB != -1);
            iSavedGameSlotToLoad = 0;
            dwMenuFlag1E9F74 = 0;
            iState = 0;
            break;

        case MAIN_STATE_LOAD_LAST_GAME:
            if (iSavedGameSlot == -1)
            {
                iState = ShowMainMenu(3);
            }
            else
            {
                strcpy(strLoadGamePrompt, "Load Last Game?\n");

                if (pvSaveGameText1A6DBF == NULL)
                {
                    dwSourceCodeLineNumber = __LINE__;
                    strcpy(strSourceCodeFile, "main.c");
                    SysExit(116);
                }

                BreakTextLines(pvSaveGameText1A6DBF, pvSavedGameText1A398F, 13, '\n');
                strcat(strLoadGamePrompt, pvSaveGameText1A6DBF);

                if (ShowMessageBox(320, 160, strLoadGamePrompt, "Yes", "No") == 0)
                {
                    iState = ShowMainMenu(3);
                }
                else
                {
                    if (iScreenResolution != 1)
                    {
                        SwitchScreenMode(1);
                        iScreenResolutionB = ReadIniFileInt("SYSTEM.INI", "screen", "resolution");
                    }

                    iSavedGameSlotToLoad = iSavedGameSlot;
                    iState = MAIN_STATE_LOAD_SAVED_GAME;
                }

                iPlayerFlag1A38B1 = 0;
                iSystemStartFade = 0;
                dwMenuFlag1E9F74 = 0;
            }

            break;

        case MAIN_STATE_EXIT:
            bRunning = FALSE;
            dwMenuFlag1E9F74 = 0;
            break;

        default:
            Log("GENERAL.LOG", "main() Checking for movie play");

            if (iMovieNumber1A64AA != -1)
            {
                PlayMenuMovie(0, iMovieNumber1A64AA, 1);
            }

            Log("GENERAL.LOG", "main() saving temp game");
            LogTestMapMessage("Saving TSG for world %d, world name %s", recWorldLoadState1A3F58.iWorldNumber, strFileName);
            memset(strFileName, 0, 0x80);
            strcpy(strFileName, rgWorldData1E05B8[recWorldLoadState1A3F58.iWorldNumber].strMapName);
            ChangeFileExtension(strFileName, "TSG");
            SaveFrameTimingStateUnconditional();
            SaveGameINT(strFileName, "RedGuard In-Game Reference Map");
            RestoreFrameTimingStateUnconditional();
            iWorldFlag1A3F74 = 1;
            Log("GENERAL.LOG", "main() loading map");
            LogTestMapMessage("Loading world %d", recWorldLoadState1A3F58.iNextWorldNumber);
            LoadMap(recWorldLoadState1A3F58.iNextWorldNumber, recWorldLoadState1A3F58.iNextMarkerNumber, recWorldLoadState1A3F58.iNextLoadFlags);
            iState = 0;
            Log("GENERAL.LOG", "main() done");
            break;
        }

        if (iState == 0)
        {
            dwMenuFlag1E9F74 = 0;
#if defined(PERFORMANCE_TEST)
            gxBeginPerformanceProfile("glideprofile.txt");
#endif
            iState = MainLoop();
#if defined(PERFORMANCE_TEST)
            gxStopPerformanceProfile();
#endif

            if (iState != MAIN_STATE_LOAD_LAST_GAME)
            {
                FadeSceneToBlack();
            }
        }

        iSystemStartFade = 1;
    }

    StopSound();
    SetRedbookVolume(255);
    CloseMainMenu();
    CloseInventoryMenu();
    CloseScrollWindow();
    iDebugSoftwareBreak = 0;
    iDebugEnableLogs = 1;
    WriteLogHeader("EXIT.LOG");
    Log("EXIT.LOG", "main( %d, %p ) Beginning exit sequence", argc, argv);
    Log("EXIT.LOG", "main( %d, %p ) Closing session", argc, argv);
    bKeyboardDataFlag1A79AB = FALSE;
    CloseSession();
    Log("EXIT.LOG", "main( %d, %p ) Closing game", argc, argv);
    CloseGame();
    Log("EXIT.LOG", "main( %d, %p ) Richards crap !", argc, argv);
    CloseErrorSystem();
    CloseXnGine();
    SetDosVideoMode(3);
    Log("EXIT.LOG", "main( %d, %p ) Exiting system", argc, argv);
    dwSourceCodeLineNumber = __LINE__;
    strcpy(strSourceCodeFile, "main.c");

    return SysExit(0);
}

static void SetFontSelfPointer(FontBlock *pvFont)
{
    LOG_INCOMPLETE_FUNCTION()

    pvFont->pvNextFont = pvFont;
}

static void SetFontScale(FontBlock *pvFont, int iScaleX, int iScaleY)
{
    LOG_INCOMPLETE_FUNCTION()

    pvFont->recScale.wX = (int16_t)iScaleX;
    pvFont->recScale.wY = (int16_t)iScaleY;
}

// Address: 0x00020BAA
int SysStart(void)
{
    LOG_INCOMPLETE_FUNCTION()

    int bVerbose = CheckForCommandLineParameter("info") != 0;
    char *strValue;
    PcCapsStructure *pvCaps;
    int iResolution;
    int iSoundDistance;
    int iIdebug;
    int i;

    if (bVerbose)
    {
        printf("Opening heap manager...\n");
    }

    OpenHeapManager(0, 0);
    iDebugFinalVersion = ReadIniFileInt("SYSTEM.INI", "debug", "final_version");
    InitializeFrameTimingState();

    strValue = ReadIniFileString("SYSTEM.INI", "camera", "glide_x");
    if (strValue != NULL)
    {
        recCameraGlidePosition1A36BA.fltX = (float)strtod(strValue, NULL);
    }

    strValue = ReadIniFileString("SYSTEM.INI", "camera", "glide_y");
    if (strValue != NULL)
    {
        recCameraGlidePosition1A36BA.fltY = (float)strtod(strValue, NULL);
    }

    strValue = ReadIniFileString("SYSTEM.INI", "camera", "glide_z");
    if (strValue != NULL)
    {
        recCameraGlidePosition1A36BA.fltZ = (float)strtod(strValue, NULL);
    }

    strValue = ReadIniFileString("SYSTEM.INI", "camera", "glide_angle_x");
    if (strValue != NULL)
    {
        recCameraGlideAngles1A36CA.fltX = (float)strtod(strValue, NULL);
    }

    strValue = ReadIniFileString("SYSTEM.INI", "camera", "glide_angle_y");
    if (strValue != NULL)
    {
        recCameraGlideAngles1A36CA.fltY = (float)strtod(strValue, NULL);
    }

    strValue = ReadIniFileString("SYSTEM.INI", "camera", "glide_angle_z");
    if (strValue != NULL)
    {
        recCameraGlideAngles1A36CA.fltZ = (float)strtod(strValue, NULL);
    }

    strValue = ReadIniFileString("SYSTEM.INI", "camera", "cam_prox_up");
    if (strValue != NULL)
    {
        fCameraProxUp = (float)strtod(strValue, NULL);
    }

    if (CheckForCommandLineParameter("fv"))
    {
        iDebugFinalVersion = 1;
    }
    else if (CheckForCommandLineParameter("nfv"))
    {
        iDebugFinalVersion = 0;
    }

    if (CheckForCommandLineParameter("testmaps"))
    {
        bDebugTestMaps = TRUE;
        ReadTestMapOrder();
    }

    iDebugMemoryManager = ReadIniFileInt("SYSTEM.INI", "debug", "memory_manager");
    if (iDebugMemoryManager != iHeapManagerMode1A7704)
    {
        OpenHeapManager(iDebugMemoryManager, 2000);
    }

    WriteVersionComments();
    ResetKeyboardShiftFlags();

    iCyrusWalkMode = ReadIniFileInt("SYSTEM.INI", "CYRUS", "WALK_MODE");
    iCyrusAutoDefend = (int16_t)ReadIniFileInt("SYSTEM.INI", "CYRUS", "AUTO_DEFEND");
    iCyrusSheathSwordDelay = ReadIniFileInt("SYSTEM.INI", "CYRUS", "SHEATH_SWORD_DELAY");
    if (iCyrusSheathSwordDelay == 0)
    {
        iCyrusSheathSwordDelay = 6;
    }

    if (strPathFXART[0] == 0)
    {
        strcpy(strPathFXART, "FXART\\");
    }

    if (strPathSOUP386[0] == 0)
    {
        strcpy(strPathSOUP386, "SOUP386\\");
    }

    if (strPathSAVEGAME[0] == 0)
    {
        strcpy(strPathSAVEGAME, "SAVEGAME");
    }

    if (bVerbose)
    {
        printf("Opening 32-bit file system...\n");
    }

    OpenDiskSystem(0);

    if (FileExists("SYSTEM.INI") == 0)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "main.c");
        SysExit(166);
    }

    if (FileExists("COMBAT.INI") == 0)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "main.c");
        SysExit(167);
    }

    if (FileExists("WORLD.INI") == 0)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "main.c");
        SysExit(169);
    }

    if (FileExists("SURFACE.INI") == 0)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "main.c");
        SysExit(170);
    }

    iScreenUseUvbLib = ReadIniFileInt("SYSTEM.INI", "screen", "use_uvblib");
    if (CheckForCommandLineParameter("usevbe"))
    {
        iScreenUseUvbLib = 1;
    }
    else if (CheckForCommandLineParameter("novbe"))
    {
        iScreenUseUvbLib = 0;
    }

    if (bVerbose)
    {
        printf("Opening startup log...\n");
    }

    iDebugEnableLogs = ReadIniFileInt("SYSTEM.INI", "debug", "enable_logs");

    iIdebug = ReadIniFileInt("SYSTEM.INI", "debug", "idebug");
    if (CheckForCommandLineParameter("idebug") || iIdebug != 0)
    {
        incomplete_OpenIpxGateway(iIdebug, ReadIniFileInt("SYSTEM.INI", "debug", "idebug_refresh"));
    }

    if (CheckForCommandLineParameter("logs"))
    {
        iDebugEnableLogs = 1;
    }

    PushLogMode(1);
    WriteLogHeader("STARTUP.LOG");
    WriteLogHeader("GENERAL.LOG");
    WriteLogHeader("ERROR.LOG");
    WriteLogHeader("SAVEFILE.LOG");
    WriteLogHeader("TESTMAPS.LOG");

    strValue = ReadIniFileString("SYSTEM.INI", "3dfx", "text_scale");
    if (strValue != NULL)
    {
        rec3dfxTextScalePair2006F8.iTextScaleA = GuardAndParseTrueFalseValue(strValue);
        rec3dfxTextScalePair2006F8.iTextScaleB = GuardAndParseTrueFalseValue(ParseNextListItem(strValue));
    }
    else
    {
        rec3dfxTextScalePair2006F8.iTextScaleA = 4;
        rec3dfxTextScalePair2006F8.iTextScaleB = 2;
    }

    strValue = ReadIniFileString("SYSTEM.INI", "3dfx", "anim_text_scale");
    if (strValue != NULL)
    {
        rec3dfxTextScalePair2006F8.iAnimTextScaleA = GuardAndParseTrueFalseValue(strValue);
        rec3dfxTextScalePair2006F8.iAnimTextScaleB = GuardAndParseTrueFalseValue(ParseNextListItem(strValue));
    }
    else
    {
        rec3dfxTextScalePair2006F8.iAnimTextScaleA = 2;
        rec3dfxTextScalePair2006F8.iAnimTextScaleB = 1;
    }

    if (bVerbose)
    {
        printf("Getting information about this PC...\n");
    }

    Log("STARTUP.LOG", "SysStart() Getting PC caps structure");

    if (CheckForCommandLineParameter("nodrive"))
    {
        recSystemDisableChecks1A7CAC.iDriveCheck = 1;
    }
    else
    {
        recSystemDisableChecks1A7CAC.iDriveCheck = ReadIniFileInt("SYSTEM.INI", "system", "disable_drive_check");
    }

    if (CheckForCommandLineParameter("nocpu"))
    {
        recSystemDisableChecks1A7CAC.iCpuCheck = 1;
    }
    else
    {
        recSystemDisableChecks1A7CAC.iCpuCheck = ReadIniFileInt("SYSTEM.INI", "system", "disable_cpu_check");
    }

    if (CheckForCommandLineParameter("nosvga"))
    {
        recSystemDisableChecks1A7CAC.iSvgaCheck = 1;
    }
    else
    {
        recSystemDisableChecks1A7CAC.iSvgaCheck = ReadIniFileInt("SYSTEM.INI", "system", "disable_svga_check");
    }

    pvCaps = GetPcCapsStructure(NULL);

    Log("STARTUP.LOG", "SysStart() Initializing the cheat system");
    LoadCheats();

    if (bVerbose)
    {
        printf("Initializing mouse...\n");
    }

    Log("STARTUP.LOG", "SysStart() Initializing the mouse");
    if (DetectMouse() == 0)
    {
        if (bVerbose)
        {
            printf("\nCan't find a DOS mouse driver.\n");
        }

        exit(1);
    }

    if (bVerbose)
    {
        printf("Initializing joystick...\n");
    }

    Log("STARTUP.LOG", "SysStart() Resetting joystick");
    if (pvCaps->bJoystickState != 0)
    {
        bJoystickFlag1A20E3 = TRUE;
        ResetJoystickCenter();
    }

    if (bVerbose)
    {
        printf("Opening keyboard system...\n");
    }

    Log("STARTUP.LOG", "SysStart() Taking over keyboard interupt");

    TakeOverKeyboardInterrupt(KEYBOARD_FLAG_TIMER_HANDLER | 1);

    if (iDebugFinalVersion)
    {
        bFinalVersion1A79B4 = -1;
    }

    if (bVerbose)
    {
        printf("Opening disk system...\n");
    }

    _harderr(incomplete_HandleHardError);

    if (bVerbose)
    {
        printf("Opening fonts...\n");
    }

    if (OpenFontSystem() == FALSE)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "main.c");
        SysExit(17);
    }

    bVideoFlag200A58 = 0;

    Log("STARTUP.LOG", "SysStart() Opening fonts");
    pvRedSelFont = OpenFont("FONTS\\REDSEL.FNT");
    if (pvRedSelFont == NULL)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "main.c");
        SysExit(12);
    }

    SetFontSelfPointer(pvRedSelFont);

    strValue = ReadIniFileString("SYSTEM.INI", "3dfx", "font_sel");
    if (strValue != NULL)
    {
        SetFontScale(pvRedSelFont, GuardAndParseTrueFalseValue(strValue),
            GuardAndParseTrueFalseValue(ParseNextListItem(strValue)));
    }

    pvNormFont1A2DD5 = AllocateMemory(sizeof(FontBlock));
    memcpy(pvNormFont1A2DD5, pvRedSelFont, sizeof(FontBlock));
    strValue = ReadIniFileString("SYSTEM.INI", "3dfx", "font_norm");
    if (strValue != NULL)
    {
        SetFontScale(pvNormFont1A2DD5, GuardAndParseTrueFalseValue(strValue),
            GuardAndParseTrueFalseValue(ParseNextListItem(strValue)));
    }

    SetFontSelfPointer(pvNormFont1A2DD5);

    pvUsedFont1A2DD9 = AllocateMemory(sizeof(FontBlock));
    memcpy(pvUsedFont1A2DD9, pvRedSelFont, sizeof(FontBlock));
    strValue = ReadIniFileString("SYSTEM.INI", "3dfx", "font_used");
    if (strValue != NULL)
    {
        SetFontScale(pvUsedFont1A2DD9, GuardAndParseTrueFalseValue(strValue),
            GuardAndParseTrueFalseValue(ParseNextListItem(strValue)));
    }

    SetFontSelfPointer(pvUsedFont1A2DD9);

    pvFont1A2DE1 = AllocateMemory(sizeof(FontBlock));
    memcpy(pvFont1A2DE1, pvRedSelFont, sizeof(FontBlock));
    SetFontScale(pvFont1A2DE1, 255, 180);
    SetFontSelfPointer(pvFont1A2DE1);

    bVideoFlag200A58 = -95;

    data_LowFont = OpenFont(ReadIniFileString("SYSTEM.INI", "system", "gui_low_font"));
    if (data_LowFont == NULL)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "main.c");
        SysExit(12);
    }

    SetFontSelfPointer(data_LowFont);
    SetFontScale(data_LowFont, 255, 255);

    pvTextFont1A2DCD = AllocateMemory(sizeof(FontBlock));
    memcpy(pvTextFont1A2DCD, data_LowFont, sizeof(FontBlock));
    SetFontSelfPointer(pvTextFont1A2DCD);

    BindTextures();
    PushText(pvRedSelFont, 0, 2, NULL);

    if (bVerbose)
    {
        printf("Initializing tables...\n");
    }

    Log("STARTUP.LOG", "SysStart() Generating tables");
    GenerateTables();
    GenerateDivideTable();

    Log("STARTUP.LOG", "SysStart() Reading general options from system ini");
    if (bVerbose)
    {
        printf("Opening SYSTEM.INI options...\n");
    }

    iCyrusTurnSpeed = ReadIniFileInt("SYSTEM.INI", "cyrus", "turn_speed");
    iCyrusTurnMaxSpeed = ReadIniFileInt("SYSTEM.INI", "cyrus", "turn_max_speed");
    cCyrusMouseTurn = ReadIniFileInt("SYSTEM.INI", "cyrus", "mouse_turn");
    iCyrusJoyTolerance = ReadIniFileInt("SYSTEM.INI", "cyrus", "joy_tolerance");
    iCyrusPolyPushUnits = ReadIniFileInt("SYSTEM.INI", "cyrus", "poly_push_units");
    iMiscCyrusDefendInterval = ReadIniFileInt("COMBAT.INI", "misc", "cyrus_defend_interval");
    if (iCyrusPolyPushUnits < 4)
    {
        iCyrusPolyPushUnits = 4;
    }

    iCyrusAutoGrab = ReadIniFileInt("SYSTEM.INI", "cyrus", "auto_grab");
    iSystemPreValidate = ReadIniFileInt("SYSTEM.INI", "system", "pre_validate");
    recSystemPostCollideHeights1A36F2.iPostCollideHeight = ReadIniFileInt("SYSTEM.INI", "system", "post_collide_height");
    recSystemPostCollideHeights1A36F2.iHPostCollideHeight = ReadIniFileInt("SYSTEM.INI", "system", "hpost_collide_height");

    if (CheckForCommandLineParameter("nosound"))
    {
        iSystemSound = 0;
    }
    else
    {
        iSystemSound = ReadIniFileInt("SYSTEM.INI", "system", "sound");
    }

    iResolution = ReadIniFileInt("SYSTEM.INI", "screen", "resolution");
    if (iResolution > 4)
    {
        iResolution = 0;
    }

    if (CheckForCommandLineParameter("lres"))
    {
        iResolution = 0;
    }
    else if (CheckForCommandLineParameter("hres"))
    {
        iResolution = 1;
    }
    else if (CheckForCommandLineParameter("mres"))
    {
        iResolution = 2;
    }

    iScreenResolution = iResolution;
    recFxFlags1A6FE6.dwFlag8 = 0;
    recFxFlags1A6FE6.dwFlag4 = 0;
    recFxFlags1A6FE6.dwFlag0 = 0;

    iXngineAmbientLight = ReadIniFileInt("SYSTEM.INI", "xngine", "ambient_light");
    iXngineScreenScale = ReadIniFileInt("SYSTEM.INI", "xngine", "screen_scale");
    if (iXngineScreenScale < 128)
    {
        iXngineScreenScale = 128;
    }

    recXngineSkyMoveDisable1A6E92.iSkyDisable = ReadIniFileInt("system.ini", "xngine", "sky_disable");
    recXngineSkyMoveDisable1A6E92.iSkyMove = ReadIniFileInt("system.ini", "xngine", "sky_move");
    recXngineSkyRotate1A6E9E.iXRotateTemp = ReadIniFileInt("system.ini", "xngine", "sky_xrotate");
    recXngineSkyRotate1A6E9E.iXRotate = recXngineSkyRotate1A6E9E.iXRotateTemp;
    recXngineSkyRotate1A6E9E.iYRotateTemp = ReadIniFileInt("system.ini", "xngine", "sky_yrotate");
    recXngineSkyRotate1A6E9E.iYRotate = recXngineSkyRotate1A6E9E.iYRotateTemp;
    if (recXngineSkyRotate1A6E9E.iXRotate == 0)
    {
        recXngineSkyRotate1A6E9E.iXRotate = 3;
    }

    if (recXngineSkyRotate1A6E9E.iYRotate == 0)
    {
        recXngineSkyRotate1A6E9E.iYRotate = 63;
    }

    iSystemVolume = ReadIniFileInt("system.ini", "system", "volume");
    recSystemFrameRateSettings1A4648.iUseSmoothFps = ReadIniFileInt("system.ini", "system", "use_smooth_fps");
    recSystemFrameRateSettings1A4648.iUseSmoothDivisor = ReadIniFileInt("system.ini", "system", "use_smooth_divisor");
    recSystemFrameRateSettings1A4648.iNormalFrameRate = ReadIniFileInt("system.ini", "system", "normal_frame_rate");
    if (recSystemFrameRateSettings1A4648.iNormalFrameRate == 0)
    {
        recSystemFrameRateSettings1A4648.iNormalFrameRate = 12;
    }

    recSystemFrameRateSettings1A4648.iNormalFrameRate <<= 8;

    recSystemFrameRateSettings1A4648.iMinFrameRate = ReadIniFileInt("SYSTEM.INI", "system", "min_frame_rate");
    recSystemFrameRateSettings1A4648.iMaxFrameRate = ReadIniFileInt("SYSTEM.INI", "system", "max_frame_rate");
    if (recSystemFrameRateSettings1A4648.iMaxFrameRate == 0)
    {
        recSystemFrameRateSettings1A4648.iMaxFrameRate = 36;
    }

    recSystemJump1A4CF2.iJumpTime = ReadIniFileInt("SYSTEM.INI", "system", "jump_time");
    if (recSystemJump1A4CF2.iJumpTime <= 0)
    {
        recSystemJump1A4CF2.iJumpTime = 6;
    }

    recSystemJump1A4CF2.iJumpHeight = ReadIniFileInt("SYSTEM.INI", "system", "jump_height");
    if (recSystemJump1A4CF2.iJumpHeight <= 0)
    {
        recSystemJump1A4CF2.iJumpHeight = 80;
    }

    recSystemJump1A4CF2.iJumpHeight <<= 8;

    recSystemCompassPosition1A4D8A.iXco = ReadIniFileInt("SYSTEM.INI", "system", "compass_xco");
    recSystemCompassPosition1A4D8A.iYco = ReadIniFileInt("SYSTEM.INI", "system", "compass_yco");
    recSystemCandlePosition1A4DC1.iXco = ReadIniFileInt("SYSTEM.INI", "system", "candle_xco");
    recSystemCandlePosition1A4DC1.iYco = ReadIniFileInt("SYSTEM.INI", "system", "candle_yco");
    recSystemPickup1A4225.iXco = ReadIniFileInt("SYSTEM.INI", "system", "pickup_xco");
    recSystemPickup1A4225.iYco = ReadIniFileInt("SYSTEM.INI", "system", "pickup_yco");
    recSystemPickup1A4225.iTextYco = ReadIniFileInt("SYSTEM.INI", "system", "pickup_text_yco");
    iDebugMemoryMonitor = ReadIniFileInt("SYSTEM.INI", "debug", "memory_monitor");
    iDebugObjectLog = ReadIniFileInt("SYSTEM.INI", "debug", "object_log");
    iDebugObjectSystemLog = ReadIniFileInt("SYSTEM.INI", "debug", "object_system_log");
    iDebugDisplayMasters = ReadIniFileInt("SYSTEM.INI", "debug", "display_masters");
    iDebugDisplaySlaves = ReadIniFileInt("SYSTEM.INI", "debug", "display_slaves");
    iDebugDisplayEdges = ReadIniFileInt("SYSTEM.INI", "debug", "display_edges");
    iDebugDisplayNodeMap = ReadIniFileInt("SYSTEM.INI", "debug", "display_node_map");
    iDebugDisplayNodes = ReadIniFileInt("SYSTEM.INI", "debug", "display_nodes");
    iDebugDisplayMarkers = ReadIniFileInt("SYSTEM.INI", "debug", "display_markers");
    iDebugRenderLog = ReadIniFileInt("SYSTEM.INI", "debug", "render_log");
    if (CheckForCommandLineParameter("rlog"))
    {
        iDebugRenderLog = 1;
    }

    strValue = ReadIniFileString("SYSTEM.INI", "system", "game_bitmap");
    if (strValue != NULL)
    {
        strcpy(strSystemGameBitmap, strValue);
    }
    else
    {
        memset(strSystemGameBitmap, 0, 0x80);
    }

    recSystemGameBounds1F003C.iXco1 = ReadIniFileInt("SYSTEM.INI", "system", "game_xco1");
    recSystemGameBounds1F003C.iXco2 = ReadIniFileInt("SYSTEM.INI", "system", "game_xco2");
    recSystemGameBounds1F003C.iYco1 = ReadIniFileInt("SYSTEM.INI", "system", "game_yco1");
    recSystemGameBounds1F003C.iYco2 = ReadIniFileInt("SYSTEM.INI", "system", "game_yco2");

    strValue = ReadIniFileString("SYSTEM.INI", "debug", "network_marker_file");
    if (strValue != NULL && strValue[0] != 0)
    {
        strcpy(strDebugNetworkMarkerFile, strValue);
        ChangeFileExtension(strDebugNetworkMarkerFile, "MRK");
    }

    iXngineGameDetail = ReadIniFileInt("SYSTEM.INI", "xngine", "game_detail");
    iSystemStandingHeight = ReadIniFileInt("SYSTEM.INI", "system", "standing_height") << 8;

    if (CheckForCommandLineParameter("q"))
    {
        iSystemDisableDebugText = 1;
        iSystemDisableText = 1;
    }
    else
    {
        iSystemDisableText = ReadIniFileInt("SYSTEM.INI", "system", "disable_text");
        iSystemDisableDebugText = ReadIniFileInt("SYSTEM.INI", "system", "disable_debug_text");
    }

    iSoundDistance = ReadIniFileInt("SYSTEM.INI", "system", "sound_distance");
    recSystemSoundDistance1A3920.iSoundRadius = (9216 * iSoundDistance) >> 8;
    recSystemSoundDistance1A3920.iSoundDivisor = 0x10000 / (recSystemSoundDistance1A3920.iSoundRadius >> 7);

    iSystemSlideRange = ReadIniFileInt("SYSTEM.INI", "system", "slide_range");
    recSystemLoadFlags1A1D1A.cStaticsLoad = (unsigned char)ReadIniFileInt("SYSTEM.INI", "system", "statics_load");
    recSystemLoadFlags1A1D1A.cObjectsLoad = (unsigned char)ReadIniFileInt("SYSTEM.INI", "system", "objects_load");
    recSystemLoadFlags1A1D1A.cFlatsLoad = (unsigned char)ReadIniFileInt("SYSTEM.INI", "system", "flats_load");
    recSystemLoadFlags1A1D1A.cLightsLoad = (unsigned char)ReadIniFileInt("SYSTEM.INI", "system", "lights_load");
    recSystemLoadFlags1A1D1A.cRopesLoad = (unsigned char)ReadIniFileInt("SYSTEM.INI", "system", "ropes_load");
    recSystemTaskAnimation1F29BC.iTaskSystem = ReadIniFileInt("SYSTEM.INI", "system", "task_system");
    recSystemTaskAnimation1F29BC.iAnimationSystem = ReadIniFileInt("SYSTEM.INI", "system", "animation_system");
    iF3DCommandLineParameterIsZero = CheckForCommandLineParameter("f3d") == NULL;

    rec3DManagerSettings1A3FA7.iBufferKBytes = ReadIniFileInt("SYSTEM.INI", "3dmanager", "buffer_kbytes");
    rec3DManagerSettings1A3FA7.iHeapKBytes = ReadIniFileInt("SYSTEM.INI", "3dmanager", "heap_kbytes");
    rec3DManagerSettings1A3FA7.iMaxObjects = ReadIniFileInt("SYSTEM.INI", "3dmanager", "max_objects");
    if (CheckForCommandLineParameter("dm"))
    {
        i3DManagerDummyManager = 1;
    }
    else
    {
        i3DManagerDummyManager = ReadIniFileInt("SYSTEM.INI", "3dmanager", "dummy_manager");
    }

    i3DManagerInViewEnabled = ReadIniFileInt("SYSTEM.INI", "3dmanager", "in_view_enabled");
    iDebugNodeMarker = ReadIniFileInt("SYSTEM.INI", "debug", "node_marker");
    iDebugTaskDebug = ReadIniFileInt("SYSTEM.INI", "debug", "task_debug");

    if (CheckForCommandLineParameter("cson"))
    {
        iDebugDefChecksum = 1;
    }
    else if (CheckForCommandLineParameter("csoff"))
    {
        iDebugDefChecksum = 0;
    }
    else
    {
        iDebugDefChecksum = ReadIniFileInt("SYSTEM.INI", "debug", "def_checksum");
    }

    iSystemStartFade = ReadIniFileInt("SYSTEM.INI", "system", "start_fade");
    iSystemFloatingPointPhysics = ReadIniFileInt("SYSTEM.INI", "system", "floating_point_physics");

    iCyrusTapTime = ReadIniFileInt("SYSTEM.INI", "cyrus", "tap_time");
    if (iCyrusTapTime == 0)
    {
        iCyrusTapTime = 3;
    }

    recCyrusSmoothPost1A3761.iMin = ReadIniFileInt("SYSTEM.INI", "cyrus", "smooth_post_min") << 8;
    if (recCyrusSmoothPost1A3761.iMin < 64)
    {
        recCyrusSmoothPost1A3761.iMin = 64;
    }

    recCyrusSmoothPost1A3761.iMax = ReadIniFileInt("SYSTEM.INI", "cyrus", "smooth_post_max") << 8;

    if (recCyrusSmoothPost1A3761.iMax > 10240)
    {
        recCyrusSmoothPost1A3761.iMin = 10240;
    }

    recCyrusSmoothPost1A3761.iDivisor = ReadIniFileInt("SYSTEM.INI", "cyrus", "smooth_post_divisor");
    if (recCyrusSmoothPost1A3761.iDivisor < 2)
    {
        recCyrusSmoothPost1A3761.iDivisor = 2;
    }

    strValue = ReadIniFileString("SYSTEM.INI", "debug", "monitor_object");
    if (strValue != NULL)
    {
        strcpy(strDebugMonitorObject, strValue);
    }
    else
    {
        strDebugMonitorObject[0] = 0;
    }

    iScreenLinearCopyMode = ReadIniFileInt("SYSTEM.INI", "screen", "linear_copy_mode");
    iScreenLinearInterlace = ReadIniFileInt("SYSTEM.INI", "screen", "linear_interlace");
    iSystemFidelity = ReadIniFileInt("SYSTEM.INI", "system", "fidelity");

    strValue = ReadIniFileString("SYSTEM.INI", "system", "rtx_filename");
    if (strValue != NULL)
    {
        strcpy(strSystemRtxFilename, strValue);
    }

    iSystemSphereObjectScale = ReadIniFileInt("SYSTEM.INI", "system", "sphere_object_scale");
    if (iSystemSphereObjectScale < 1)
    {
        iSystemSphereObjectScale = 256;
    }

    iXngineTextureKbytes = ReadIniFileInt("SYSTEM.INI", "xngine", "texture_kbytes") << 10;
    if (iXngineTextureKbytes < 0x100000)
    {
        iXngineTextureKbytes = 0x100000;
    }

    iDebugConsoleError = ReadIniFileInt("SYSTEM.INI", "debug", "console_error");

    strValue = ReadIniFileString("SYSTEM.INI", "system", "world_ini");
    if (strValue == NULL)
    {
        strValue = "SYSTEM.INI";
    }

    strcpy(strSystemWorldIni, strValue);

    strValue = ReadIniFileString("SYSTEM.INI", "system", "item_ini");
    if (strValue == NULL)
    {
        strValue = "SYSTEM.INI";
    }

    strcpy(strSystemItemIni, strValue);

    iDebugAttemptRecover = ReadIniFileInt("SYSTEM.INI", "debug", "attempt_recover");
    if (iDebugAttemptRecover)
    {
        iDebugConsoleError = 1;
    }

    iDebugSoftwareInterrupt = ReadIniFileInt("SYSTEM.INI", "debug", "software_interrupt");
    iDebugSoftwareBreak = ReadIniFileInt("SYSTEM.INI", "debug", "software_break");

    if (CheckForCommandLineParameter("ie"))
    {
        iDebugIgnoreErrors = 1;
    }
    else
    {
        iDebugIgnoreErrors = ReadIniFileInt("SYSTEM.INI", "debug", "ignore_errors");
    }

    iDebugMapLog = ReadIniFileInt("SYSTEM.INI", "debug", "map_log");
    iSystemArchiveFileFirst = ReadIniFileInt("SYSTEM.INI", "system", "archive_file_first");
    b3DfxFlag1A82C8 = TRUE;
    iDebugDisableFamily = ReadIniFileInt("SYSTEM.INI", "debug", "disable_family");
    iDebugDisableSlaves = ReadIniFileInt("SYSTEM.INI", "debug", "disable_slaves");
    iDebugDisableMasterSlaves = ReadIniFileInt("SYSTEM.INI", "debug", "disable_master_slaves");
    iDebugFamilyLog = ReadIniFileInt("SYSTEM.INI", "debug", "family_log");
    i3DManagerCacheObjects = ReadIniFileInt("SYSTEM.INI", "3dmanager", "cache_objects");
    rec3DManagerSettings1A3FA7.iCacheLifetime = ReadIniFileInt("SYSTEM.INI", "3dmanager", "cache_lifetime");
    iDebugScriptLog = ReadIniFileInt("SYSTEM.INI", "debug", "script_log");
    iDebugShowManager = ReadIniFileInt("SYSTEM.INI", "debug", "show_manager");
    iMiscNodeTimer = ReadIniFileInt("COMBAT.INI", "misc", "node_timer");

    iGameCombatSphereScale = ReadIniFileInt("SYSTEM.INI", "game", "combat_sphere_scale");
    if (iGameCombatSphereScale == 0)
    {
        iGameCombatSphereScale = 230;
    }

    iGameDialogRadius = ReadIniFileInt("SYSTEM.INI", "game", "dialog_radius");
    iGamePlayerFallDeadTime = ReadIniFileInt("SYSTEM.INI", "game", "player_fall_dead_time");
    if (iGamePlayerFallDeadTime < 3)
    {
        iGamePlayerFallDeadTime = 3;
    }

    iGamePlayerFallDeadTime *= 12;
    iGamePlayerDeadTime = 12 * ReadIniFileInt("SYSTEM.INI", "game", "player_dead_time");
    iGameRtxPickupOverrideTime = ReadIniFileInt("SYSTEM.INI", "game", "rtx_pickup_override_time");
    recGameFallSlideHurt1A4D2F.iFallDeathHeight = ReadIniFileInt("SYSTEM.INI", "game", "fall_death_height") << 8;
    recGameFallSlideHurt1A4D2F.iFallHurtHeight = ReadIniFileInt("SYSTEM.INI", "game", "fall_hurt_height") << 8;
    recGameFallSlideHurt1A4D2F.iFallHurtZap = ReadIniFileInt("SYSTEM.INI", "game", "fall_hurt_zap");
    recGameFallSlideHurt1A4D2F.iFallBounceHeight = ReadIniFileInt("SYSTEM.INI", "game", "fall_bounce_height") << 8;
    recGameFallSlideHurt1A4D2F.iSlideHurtHeight = ReadIniFileInt("SYSTEM.INI", "game", "slide_hurt_height") << 8;
    recGameFallSlideHurt1A4D2F.iSlideHurtZap = ReadIniFileInt("SYSTEM.INI", "game", "slide_hurt_zap");
    iGameRopeJumpAdd = ReadIniFileInt("SYSTEM.INI", "game", "rope_jump_add") << 8;
    iGameRopeAttachAngle = ReadIniFileInt("SYSTEM.INI", "game", "rope_attach_angle") & 0x3FF;
    if (iGameRopeAttachAngle == 0)
    {
        iGameRopeAttachAngle = 256;
    }

    iGameSlideSpeed = ReadIniFileInt("SYSTEM.INI", "game", "slide_speed");
    if (iGameSlideSpeed < 8)
    {
        iGameSlideSpeed = 8;
    }

    iGameLineupDistance = ReadIniFileInt("SYSTEM.INI", "game", "lineup_distance") << 8;

    iSoundDistance = ReadIniFileInt("SYSTEM.INI", "system", "sound_distance");
    iSystemSoundDinstanceC = (9216 * iSoundDistance) >> 8;
    iSystemSoundDinstanceD = 0x10000 / (iSystemSoundDinstanceC >> 7);

    iGameSwimDepth = ReadIniFileInt("SYSTEM.INI", "game", "swim_depth");
    if (iGameSwimDepth == 0)
    {
        iGameSwimDepth = 40;
    }

    if (CheckForCommandLineParameter("convert"))
    {
        iDebugConvertStaticAngles = 1;
    }
    else
    {
        iDebugConvertStaticAngles = ReadIniFileInt("SYSTEM.INI", "debug", "convert_static_angles");
    }

    if (iDebugConvertStaticAngles)
    {
        i3DManagerDummyManager = 1;
    }

    iSystemMaxActiveObjects = ReadIniFileInt("SYSTEM.INI", "system", "max_active_objects");
    if (iSystemMaxActiveObjects < 10)
    {
        iSystemMaxActiveObjects = 10;
    }

    iSystemMaxEffects = ReadIniFileInt("SYSTEM.INI", "system", "max_effects");
    if (iSystemMaxEffects < 0)
    {
        iSystemMaxEffects = 0;
    }

    iSystemDisableEffects = ReadIniFileInt("SYSTEM.INI", "system", "disable_effects");
    iSystemMaxParticles = ReadIniFileInt("SYSTEM.INI", "system", "max_particles");
    iSystemMaxRemapObjects = ReadIniFileInt("SYSTEM.INI", "system", "max_remap_objects");
    if (iSystemMaxRemapObjects < 32)
    {
        iSystemMaxRemapObjects = 32;
    }

    iTrackCommandLineParameterIsNotZero = CheckForCommandLineParameter("track") != 0;
    iNoraiCommandLineParameterIsNotZero = CheckForCommandLineParameter("norai") != 0;
    if (CheckForCommandLineParameter("checkfaces"))
    {
        iCheckFacesCommandLineParameter = 1;
    }

    iNomCommandLineParameterIsNotZero = CheckForCommandLineParameter("nom") != 0;
    if (CheckForCommandLineParameter("oldlgt"))
    {
        iOldLgtCommandLineParameter = 1;
    }

    for (i = 0; i < FLAG_EQUATE_COUNT; i++)
    {
        rgFlagEquate1DED70[i].strName = NULL;
    }

    if (bVerbose)
    {
        printf("Opening debugging system...\n");
    }

    OpenDebugSystem();

    if (bVerbose)
    {
        printf("Initializing the console...\n");
    }

    OpenConsoleSystem();

    if (bVerbose)
    {
        printf("Initializing graphics system...\n");
    }

    SetGraphicsFlag();

    if (ReadIniFileInt("MENU.INI", "GENERAL", "hi_res_menu"))
    {
        iScreenResolutionB = iScreenResolution;
        iScreenResolution = 1;
    }

    if (iScreenResolution == 1)
    {
        Log("STARTUP.LOG", "SysStart() Opening the video sub-system at 640x480");
        OpenVideoSubsystem(12);
        Log("STARTUP.LOG", "SysStart() Opening the XnGine at 640x480");
        OpenXngine(12, MakeArtPath("REDGUARD.COL"));
    }
    else if (iScreenResolution == 2)
    {
        Log("STARTUP.LOG", "SysStart() Opening the video sub-system at 320x400");
        OpenVideoSubsystem(4097);
        Log("STARTUP.LOG", "SysStart() Opening the XnGine at 320x400");
        OpenXngine(4097, MakeArtPath("REDGUARD.COL"));
    }
    else
    {
        Log("STARTUP.LOG", "SysStart() Opening the video sub-system at 320x200");
        OpenVideoSubsystem(0);
        Log("STARTUP.LOG", "SysStart() Opening the XnGine at 320x200");
        OpenXngine(0, MakeArtPath("REDGUARD.COL"));
    }

    ReportMachine();
    if (CheckMenuSystem() == 0)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "main.c");
        SysExit(115);
    }

    if (bVerbose)
    {
        printf("Opening world settings...\n");
    }

    Log("STARTUP.LOG", "SysStart() Reading in the world list from system ini");
    ReadWorldList();

    if (iDebugFinalVersion)
    {
        iStartWorldNumber = 0;
        iStartMarkerNumber = 0;
    }

    if (CheckForCommandLineParameter("w") && recCommandLineCounts2050FC.iArgumentCount != 0)
    {
        iStartWorldNumber = FindWorldNumberByName(strsCommandLineArguments[1]);
        if (iStartWorldNumber == -1)
        {
            printf("No such world in switch -w\n");
            exit(1);
        }

        if (recCommandLineCounts2050FC.iArgumentCount > 1)
        {
            iStartMarkerNumber = atoi(strsCommandLineArguments[2]);
        }
    }

    Log("STARTUP.LOG", "SysStart() Opening the menu data");
    OpenMenuData();

    Log("STARTUP.LOG", "SysStart() Opening the combat data");
    ShowLoadingMessage("Initializing Combat");
    OpenCombatSystem();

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

    Open3DManager(rec3DManagerSettings1A3FA7.iMaxObjects, rec3DManagerSettings1A3FA7.iHeapKBytes << 10, rec3DManagerSettings1A3FA7.iBufferKBytes << 10);

    Log("STARTUP.LOG", "main() Startup completed.");
    return PopLogMode();
}

#define VERSION_RULE_LINE "________________________________________________________________________________"
#define VERSION_COMMENT_BUFFER_SIZE 0x2000

#define HARD_ERROR_RETRY 1
#define HARD_ERROR_IGNORE 2
#define HARD_ERROR_ABORT 3

// Address: 0x00023A23
static int IsVersionCommentInFile(void)
{
    LOG_INCOMPLETE_FUNCTION()

    char strCommentHeader[200];

    strcpy(strCommentHeader, "RedGuard Comments for Version ");
    strcat(strCommentHeader, strVersion);

    return FindStringInFile("REDGUARD.VTX", strCommentHeader, strlen(strCommentHeader)) >= 0;
}

// Address: 0x00023715
void WriteVersionComments(void)
{
    LOG_INCOMPLETE_FUNCTION()

    char *strComments = 0;
    char *strCommentStart;
    char *strWrappedComments;
    int iVersionCompare;
    FILE *file;

    if (iDebugFinalVersion != 0 || CheckForCommandLineParameter("novcomment") != 0)
    {
        return;
    }

    memset(strLastVersionNumber, 0, VERSION_NUMBER_SIZE);
    strcpy(strVersionNumber, strVersion);

    file = fopenRedguard("REDGUARD.VER", "rb");

    if (file != NULL)
    {
        ReadBlock(strLastVersionNumber, (size_t)FileSize(file), file);
        CloseFile(file);
    }

    iVersionCompare = CompareVersionNumbers(strVersionNumber, strLastVersionNumber);

    if (IsVersionCommentInFile() != 0 && CheckForCommandLineParameter("vcomment") == 0 && iVersionCompare <= 0)
    {
        if (iVersionCompare < 0)
        {
            ResetConsole();
            ClearConsole(7);
            SetConsoleTextCursorPosition(0, 0);
            printf("RedGuard version %s [build %s]\nCopyright (c)1996-98 Bethesda Softworks, All Rights Reserved.\n\n", strVersion, strBuildNumber);
            printf("Version Information.\n" VERSION_RULE_LINE "\n");
            printf("This is an older version of the game than the last that was run\non this machine. Version comments are not available.\n");
        }
    }
    else
    {
        strComments = AllocateMemory(VERSION_COMMENT_BUFFER_SIZE);
        memset(strComments, 0, VERSION_COMMENT_BUFFER_SIZE);
        ResetConsole();
        ClearConsole(7);
        printf("RedGuard version %s [build %s]\nCopyright (c)1996-98 Bethesda Softworks, All Rights Reserved.\n\n", strVersion, strBuildNumber);
        printf("Version Information.\n" VERSION_RULE_LINE "\n");
        sprintf(strComments, "\n\n" VERSION_RULE_LINE "\nRedGuard Comments for Version %s, (build %s)\n\n", strVersion, strBuildNumber);
        strWrappedComments = ParseWrapText(strVersionComments, 80, 4, 0);
        strCommentStart = &strComments[strlen(strComments)];
        strcat(strComments, strWrappedComments);
        ConsolePrintf("%s", strCommentStart);

        if (IsVersionCommentInFile() == 0)
        {
            if (FileExists("REDGUARD.VTX") != 0)
            {
                file = fopenRedguard("REDGUARD.VTX", "rb+");

                if (file != NULL)
                {
                    fseek(file, 0, SEEK_END);
                    WriteBlock(strComments, strlen(strComments), file);
                    CloseFile(file);
                }
            }
            else
            {
                file = fopenRedguard("REDGUARD.VTX", "wb");

                if (file != NULL)
                {
                    WriteBlock(strComments, strlen(strComments), file);
                    CloseFile(file);
                }
            }
        }

        SetConsoleTextCursorPosition((char)(iConsoleWidth - 11), (char)(iConsoleHeight - 1));
        printf("<Continue>");
        fflush(stdout);
        getch();
        ClearConsole(7);
        SetConsoleTextCursorPosition(0, 0);

        if (iVersionCompare > 0)
        {
            file = fopenRedguard("REDGUARD.VER", "wb");

            if (file != NULL)
            {
                WriteBlock(strVersionNumber, strlen(strVersionNumber), file);
                CloseFile(file);
            }
        }
    }

    if (strComments != NULL)
    {
        FreeMemory(strComments);
    }
}

// Address: 0x00022F89
int incomplete_HandleHardError(unsigned int uDeviceError, unsigned int uErrorCode, unsigned int *puDeviceHeader)
{
    LOG_INCOMPLETE_FUNCTION()

    (void)uDeviceError;
    (void)uErrorCode;
    (void)puDeviceHeader;

    if (iHardErrorRetryCount1A204F == -1)
    {
        return HARD_ERROR_RETRY;
    }

    if (iHardErrorRetryCount1A204F == 0)
    {
        return HARD_ERROR_ABORT;
    }

    iHardErrorRetryCount1A204F--;

    return HARD_ERROR_RETRY;
}

// Address: 0x00020DCD
void ResetKeyboardShiftFlags(void)
{
    LOG_INCOMPLETE_FUNCTION()

    struct DosRegisters recRegisters;

    memset(&recRegisters, 0, sizeof(recRegisters));
    Dos_SetBiosShiftFlags((unsigned char)(Dos_GetBiosShiftFlags() & ~DOS_SHIFT_FLAG_INSERT));
    Dos_Interrupt(9, &recRegisters, &recRegisters, NULL);
    Sleep(KEYBOARD_SETTLE_DELAY);

    memset(&recRegisters, 0, sizeof(recRegisters));
    Dos_SetBiosShiftFlags((unsigned char)(Dos_GetBiosShiftFlags() & ~DOS_SHIFT_FLAG_CAPS_LOCK));
    Dos_Interrupt(9, &recRegisters, &recRegisters, NULL);
    Sleep(KEYBOARD_SETTLE_DELAY);
}

// Address: 0x00023D7C
int ShowCommandLineHelp(void)
{
    LOG_INCOMPLETE_FUNCTION()

    int i = 2;
    int iLines = 6;

    printf("RedGuard version %s [build %s]\nCopyright (c)1996-98 Bethesda Softworks, All Rights Reserved.\n\n", strVersion, strBuildNumber);
    printf("Command line arguments must be preceded with a '-' or '/'\nAll switches override corresponding system.ini settings\n\n");

    while (strsCommandLineSwitchTable[i] != NULL)
    {
        if (iLines > 23)
        {
            printf("<Continue>");
            fflush(stdout);
            getch();
            printf("\r          \r");
            iLines = 0;
        }

        strcpy(strCommandLineHelpBuffer, "-");
        strcat(strCommandLineHelpBuffer, strsCommandLineSwitchTable[i]);
        strcat(strCommandLineHelpBuffer, "             ");
        strCommandLineHelpBuffer[13] = 0;
        strcat(strCommandLineHelpBuffer, strsCommandLineDescriptionTable[i]);
        strcat(strCommandLineHelpBuffer, "                                                                    ");
        strCommandLineHelpBuffer[80] = 0;
        printf("%s", strCommandLineHelpBuffer);
        iLines++;
        i++;
    }

    return printf("\n");
}

// Address: 0x0002335D
// Address: 0x0002335D
int GetLimitedRandomNumber(int iLimit)
{
    LOG_INCOMPLETE_FUNCTION()

    int iRandom = rand_();

    if (iLimit <= 2)
    {
        iRandom &= 1;
    }
    else if (iLimit <= 4)
    {
        iRandom &= 3;
    }
    else if (iLimit <= 8)
    {
        iRandom &= 7;
    }
    else if (iLimit <= 0x10)
    {
        iRandom &= 0xF;
    }
    else if (iLimit <= 0x20)
    {
        iRandom &= 0x1F;
    }
    else if (iLimit <= 0x40)
    {
        iRandom &= 0x3F;
    }
    else if (iLimit <= 0x80)
    {
        iRandom &= 0x7F;
    }
    else if (iLimit <= 0x100)
    {
        iRandom &= 0xFF;
    }
    else if (iLimit <= 0x200)
    {
        iRandom &= 0x1FF;
    }
    else if (iLimit <= 0x400)
    {
        iRandom &= 0x3FF;
    }
    else if (iLimit <= 0x800)
    {
        iRandom &= 0x7FF;
    }
    else if (iLimit <= 0x1000)
    {
        iRandom &= 0xFFF;
    }
    else if (iLimit <= 0x2000)
    {
        iRandom &= 0x1FFF;
    }
    else if (iLimit <= 0x4000)
    {
        iRandom &= 0x3FFF;
    }

    while (iRandom >= iLimit)
    {
        iRandom -= iLimit;
    }

    return iRandom;
}

// Address: 0x00023483
TextStateRecord *ReportMachine(void)
{
    LOG_INCOMPLETE_FUNCTION()

    FreeWalkMapChain();

    pvStartupBitmap1A1D08 = OpenBitmap("SYSTEM\\STARTUP2.GXA", rgbStartupPalette201FB8);
    pvVideoPointer1A84FC = rgbStartupPalette201FB8;
    bVideoFlag200A46 = 0;
    bVideoFlag200A47 = 1;
    Log("GENERAL.LOG", "ReportMachine() Making shadow palettes");
    MakeShadowPalettes(rgbStartupPalette201FB8);
    PushTextState(pvRedSelFont, 1, 0, NULL);
    Log("GENERAL.LOG", "ReportMachine() Binding textures");
    BindTextures();
    Log("GENERAL.LOG", "ReportMachine() Loading palette");
    LoadPalette(rgbStartupPalette201FB8, (unsigned char)iPaletteNumber1A6E82);
    Log("GENERAL.LOG", "ReportMachine() Setting palette");
    SetPalette(iPaletteNumber1A6E82);
    LoadPalette(rgbStartupPalette201FB8, 5);
    SetStartupFade(1);

    if (ReadIniFileInt("SYSTEM.INI", "system", "report_machine"))
    {
        Log("GENERAL.LOG", "ReportMachine() Reporting PC's hardware specification");
        RtxSetLogging(iSystemDisableDebugText == 0 ? 1 : 0);
        RunCheatCommand("show machine");
        Log("GENERAL.LOG", "ReportMachine() Finished");
    }

    Log("GENERAL.LOG", "ReportMachine() Poping text");

    return PopTextState();
}

// Address: 0x0002362A
TextStateRecord *ShowLoadingMessage(char *strMessage)
{
    LOG_INCOMPLETE_FUNCTION()

    if (pvStartupBitmap1A1D08 != NULL)
    {
        BlitBitmap(0, 0, (struct BitmapEntry *)pvStartupBitmap1A1D08);
        PushTextState(pvTextFont1A2DCD, 1, 0, NULL);
        iSystemDisableText = 0;
        SetTextShadowOffset(1, 1);
        pvVideoPointer1A84FC = rgbStartupPalette201FB8;
        ReadPalette6(rgbStartupPalette201FB8);
        bVideoFlag200A47 = FindTextColor(32, 32, 32);
        PrintText(10, 467, "Version %s.%s", strVersion, strBuildNumber);
        bVideoFlag200A47 = FindTextColor(50, 0, 0);
        PrintTextRight(630, 467, "%s", strMessage);

#if defined(_DEBUG)
        {
            static int iBoardStateExportNumber = 0;
            int iBoardStateExportMode = ReadIniFileInt("SYSTEM.INI", "system", "export_board_state");
            char strStateFileName[64];
            char strFirstTextureFileName[64];
            char strSecondTextureFileName[64];

            if (iBoardStateExportMode != 0 && iBoardStateExportNumber < 24)
            {
                sprintf(strStateFileName, "boardstate%02d.txt", iBoardStateExportNumber);
                if (iBoardStateExportMode == 1)
                {
                    sprintf(strFirstTextureFileName, "boardtex0_%02d.raw", iBoardStateExportNumber);
                    sprintf(strSecondTextureFileName, "boardtex1_%02d.raw", iBoardStateExportNumber);
                    gxExportBoardState(strStateFileName, strFirstTextureFileName, strSecondTextureFileName, FXTRUE);
                }
                else
                {
                    sprintf(strFirstTextureFileName, "boardtex0_%02d.png", iBoardStateExportNumber);
                    sprintf(strSecondTextureFileName, "boardtex1_%02d.png", iBoardStateExportNumber);
                    gxExportBoardState(strStateFileName, strFirstTextureFileName, strSecondTextureFileName, FXFALSE);
                }
                iBoardStateExportNumber++;
            }
        }
#endif

        RefreshVideo(0);

        return PopTextState();
    }

    return 0;
}

// Address: 0x000235F8
void FreeWalkMapChain(void)
{
    LOG_INCOMPLETE_FUNCTION()

    if (pvStartupBitmap1A1D08 != NULL)
    {
        FreeLinkedChain(pvStartupBitmap1A1D08);
        pvStartupBitmap1A1D08 = NULL;
    }
}

// Address: 0x00022B19
int HandleSoundSystemError(int iErrorNumber)
{
    LOG_INCOMPLETE_FUNCTION()

    if (iErrorNumber == 1)
    {
        iErrorNumber = 112;
    }
    else if (iErrorNumber == 2)
    {
        iErrorNumber = 113;
    }
    else if (iErrorNumber == 3)
    {
        iErrorNumber = 114;
    }

    return SysExit(iErrorNumber);
}

char *strSoundLibraryVersion = "1.03";

// Address: 0x00205144
HDIGDRIVER dwSoundFlag205144;

// Address: 0x001A76CC
int iFastSound1A76CC;

// Address: 0x001A7770
int bRedbookSystem1A7770;

// Address: 0x001A776C
HREDBOOK iRedbookResult1A776C;

// Address: 0x001A76BC
int (*pfnSoundSystemCallback1A76BC)(int iErrorNumber) = (int (*)(int iErrorNumber))exit;

// Address: 0x001A76A8
int bSoundSystemStarted1A76A8;

// Address: 0x001A76AC
int bNoMidi1A76AC = TRUE;

// Address: 0x001A76B0
SOUNDEFFECT **rgpSoundEffects1A76B0;

// Address: 0x001A76B4
int iSoundEffectCount1A76B4;

// Address: 0x001A76C4
int iSoundVoiceCount1A76C4;

// Address: 0x001A76C8
int iFirstSoundEffectHandle1A76C8;

// Address: 0x00205104
HSAMPLE rgSampleHandles205104[16];

// Address: 0x00205148
HMDIDRIVER dwMdiDriver205148;

// Address: 0x001BB3BC
int bStartupFlag1BB3BC;

// Address: 0x00201FB8
unsigned char rgbStartupPalette201FB8[768];

// Address: 0x001A204F
int iHardErrorRetryCount1A204F;

// Address: 0x001A3920
SystemSoundDistance1A3920 recSystemSoundDistance1A3920 = { 9216, 910 };

// Address: 0x001DD8D4
int iSystemSoundDinstanceC;

// Address: 0x001DD8C0
int iSystemSoundDinstanceD;

// Address: 0x001A76B8
int iSystemVolume = 256;

// Address: 0x001A79B4
int bFinalVersion1A79B4 = 1;

// Address: 0x001A7CAC
SystemDisableChecks1A7CAC recSystemDisableChecks1A7CAC;

// Address: 0x001A82CC
int iSystemArchiveFileFirst = 1;

// Address: 0x000C9A20
char *GetSoundLibraryVersionString(void)
{
    LOG_INCOMPLETE_FUNCTION()

    return strSoundLibraryVersion;
}

// Address: 0x00049712
void LockoutPlayer(void *pvPlayerObjectArgument, short iFlags)
{
    LOG_INCOMPLETE_FUNCTION()

    (void)pvPlayerObjectArgument;

    perhaps_wPlayerLoadFlag1A391E = iFlags;
    strMenuSelectionText[0] = '\0';

    if (iFlags == 1)
    {
        SetAttribute(pvPlayerObject, 117, TRUE);
    }
    else
    {
        SetAttribute(pvPlayerObject, 117, FALSE);
        ClearMapFlags();
        perhaps_dwItemFlag1EA9E8 = FALSE;
    }
}

// Address: 0x0004977A
int16_t GetPlayerLockoutFlag()
{
    LOG_INCOMPLETE_FUNCTION()

    return perhaps_wPlayerLoadFlag1A391E;
}

// Address: 0x00077AFD
int RefreshPlayer(void)
{
    LOG_INCOMPLETE_FUNCTION()

    CloseMessagingSystem();

    return OpenMessagingSystem(MESSAGE_STACK_DEPTH);
}

// Address: 0x000C94A0
void StopAllSoundHandles(void)
{
    LOG_INCOMPLETE_FUNCTION()

    if (bSoundSystemStarted1A76A8 != FALSE)
    {
        for (int iHandle = 0; iHandle < SOUND_HANDLE_COUNT; iHandle++)
        {
            StopSoundHandle(iHandle);
        }
    }
}

// Address: 0x000C9A18
void SetSoundCallback(int (*pfnCallback)(int iErrorNumber))
{
    LOG_INCOMPLETE_FUNCTION()

    pfnSoundSystemCallback1A76BC = pfnCallback;
}

// Address: 0x000C84C0
void InitializeSoundCard(void)
{
    LOG_INCOMPLETE_FUNCTION()

    HSAMPLE hSample;
    S32 iInstallResult;
    int iSampleHandle;

    CloseSoundSystem();
    AIL_startup_stack();
    AIL_set_driver_directory("SOUND");
    AIL_set_preference(DIG_USE_STEREO, TRUE);
    AIL_set_preference(DIG_HARDWARE_SAMPLE_RATE, 22050);
    AIL_set_preference(DIG_USE_16_BITS, TRUE);

    if (iFastSound1A76CC == FALSE)
    {
        AIL_set_preference(DIG_SS_LOCK, TRUE);
        AIL_set_preference(DIG_LATENCY, 50);
        AIL_set_preference(DIG_SERVICE_RATE, 250);
    }

    iInstallResult = AIL_install_DIG_INI(&dwSoundFlag205144);

    if (iInstallResult == AIL_NO_INI_FILE)
    {
        AIL_shutdown();
        return;
    }

    if (iInstallResult == AIL_INIT_FAILURE)
    {
        AIL_shutdown();
        pfnSoundSystemCallback1A76BC(1);
    }

    if (bNoMidi1A76AC == FALSE)
    {
        iInstallResult = AIL_install_MDI_INI(&dwMdiDriver205148);

        if (iInstallResult == AIL_NO_INI_FILE)
        {
            AIL_shutdown();
            return;
        }

        if (iInstallResult == AIL_INIT_FAILURE)
        {
            AIL_shutdown();
            pfnSoundSystemCallback1A76BC(2);
        }
    }

    iSampleHandle = 0;
    iSoundVoiceCount1A76C4 = 0;

    do
    {
        hSample = AIL_allocate_sample_handle(dwSoundFlag205144);
        rgSampleHandles205104[iSampleHandle] = hSample;

        if (hSample != NULL)
        {
            AIL_init_sample(hSample);
        }

        iSampleHandle++;
        iSoundVoiceCount1A76C4++;
    } while (iSampleHandle != 16);

    bSoundSystemStarted1A76A8 = TRUE;
}

// Address: 0x000C8E94
static int GetSoundEffectLengthMs(SOUNDEFFECT *pEffect)
{
    LOG_INCOMPLETE_FUNCTION()

    int iBits;
    int iChannels;

    switch (pEffect->Format)
    {
    case DIG_F_MONO_8:
        iBits = 8;
        iChannels = 1;
        break;

    case DIG_F_MONO_16:
        iBits = 16;
        iChannels = 1;
        break;

    case DIG_F_STEREO_8:
        iBits = 8;
        iChannels = 2;
        break;

    default:
        iBits = 16;
        iChannels = 2;
        break;
    }

    return (pEffect->Length << 8) / (iChannels * (iBits >> 3) * pEffect->Rate);
}

// Address: 0x000C8708
void FreeSoundEffects(void)
{
    LOG_INCOMPLETE_FUNCTION()

    SOUNDEFFECT **ppEffect;
    SOUNDEFFECT *pEffect;
    int iEffectIndex;

    if (rgpSoundEffects1A76B0 != NULL)
    {
        ppEffect = rgpSoundEffects1A76B0;

        for (iEffectIndex = 0; iEffectIndex < iSoundEffectCount1A76B4; iEffectIndex++)
        {
            pEffect = *ppEffect;

            if (pEffect != NULL)
            {
                if (pEffect->pvData != NULL)
                {
                    AIL_mem_free_lock(pEffect->pvData);
                }

                FreeMemoryChecked(pEffect);
            }

            ppEffect++;
        }

        FreeMemoryChecked(rgpSoundEffects1A76B0);
    }

    rgpSoundEffects1A76B0 = NULL;
    iSoundEffectCount1A76B4 = 0;
}

// Address: 0x000C87B0
void OpenSoundEffects(char *strFileName, int iFidelity)
{
    LOG_INCOMPLETE_FUNCTION()

    FILE *file;
    SOUNDEFFECT **ppEffect;
    SOUNDEFFECT *pEffect;
    short *pwData;
    char *pbData;
    char *pvData;
    int iRemaining;
    int iEffectIndex;

    if (bSoundSystemStarted1A76A8 == FALSE)
    {
        return;
    }

    FreeSoundEffects();

    file = fopenRedguard(strFileName, "rb");

    if (file == NULL)
    {
        pfnSoundSystemCallback1A76BC(3);
    }

    if (FindChunkSize("FXHD", file) == 0)
    {
        pfnSoundSystemCallback1A76BC(3);
    }


    fseek(file, 32, SEEK_CUR);
    iSoundEffectCount1A76B4 = ReadFileInt(file);


    rgpSoundEffects1A76B0 = (SOUNDEFFECT **)AllocateMemoryChecked(sizeof(SOUNDEFFECT *) * (size_t)iSoundEffectCount1A76B4, 0);
    ppEffect = rgpSoundEffects1A76B0;
    memset(rgpSoundEffects1A76B0, 0, sizeof(SOUNDEFFECT *) * (size_t)iSoundEffectCount1A76B4);

    if (FindChunkSize("FXDT", file) == 0)
    {
        pfnSoundSystemCallback1A76BC(3);
    }

    iEffectIndex = 0;

    if (iSoundEffectCount1A76B4 > 0)
    {
        do
        {

            pEffect = (SOUNDEFFECT *)AllocateMemoryChecked(sizeof(SOUNDEFFECT), 0);
            memset(pEffect, 0, sizeof(SOUNDEFFECT));
            ReadBlock((char *)pEffect, 0x1A, file);
            fgetc(file);


            switch (iFidelity)
            {
            case 1:
                if (pEffect->Format == DIG_F_STEREO_16)
                {

                    pwData = (short *)AIL_mem_alloc_lock((U32)(pEffect->Length / 2));
                    pEffect->pvData = (char *)pwData;
                    iRemaining = pEffect->Length;

                    do
                    {
                        *pwData++ = ReadFileShort(file);
                        *pwData++ = ReadFileShort(file);
                        iRemaining -= 4;

                        if (iRemaining <= 0)
                        {
                            break;
                        }

                        iRemaining -= 4;
                        ReadFileInt(file);
                    } while (iRemaining > 0);

                    pEffect->Length /= 2;
                    pEffect->Rate /= 2;
                }
                else if (pEffect->Format == DIG_F_MONO_16)
                {

                    pwData = (short *)AIL_mem_alloc_lock((U32)(pEffect->Length / 2));
                    pEffect->pvData = (char *)pwData;
                    iRemaining = pEffect->Length;

                    do
                    {
                        *pwData++ = ReadFileShort(file);
                        iRemaining -= 2;

                        if (iRemaining <= 0)
                        {
                            break;
                        }

                        iRemaining -= 2;
                        ReadFileShort(file);
                    } while (iRemaining > 0);

                    pEffect->Length /= 2;
                    pEffect->Rate /= 2;
                }
                else
                {
                    goto RAW;
                }
                break;

            case 2:
                if (pEffect->Format == DIG_F_STEREO_16)
                {

                    pbData = (char *)AIL_mem_alloc_lock((U32)(pEffect->Length / 2));
                    pEffect->pvData = pbData;
                    iRemaining = pEffect->Length;

                    do
                    {
                        *pbData++ = (char)((unsigned short)ReadFileShort(file) >> 8);
                        *pbData++ = (char)((unsigned short)ReadFileShort(file) >> 8);
                        iRemaining -= 4;
                    } while (iRemaining > 0);

                    pEffect->Format = DIG_F_STEREO_8;
                    pEffect->Length /= 2;
                }
                else if (pEffect->Format == DIG_F_MONO_16)
                {

                    pbData = (char *)AIL_mem_alloc_lock((U32)(pEffect->Length / 2));
                    pEffect->pvData = pbData;
                    iRemaining = pEffect->Length;

                    do
                    {
                        *pbData++ = (char)((unsigned short)ReadFileShort(file) >> 8);
                        iRemaining -= 2;
                    } while (iRemaining > 0);

                    pEffect->Format = DIG_F_MONO_8;
                    pEffect->Length /= 2;
                }
                else
                {
                    goto RAW;
                }
                break;

            case 3:
                if (pEffect->Format == DIG_F_STEREO_16)
                {

                    pbData = (char *)AIL_mem_alloc_lock((U32)(pEffect->Length / 4));
                    pEffect->pvData = pbData;
                    iRemaining = pEffect->Length;

                    do
                    {
                        *pbData++ = (char)((unsigned short)ReadFileShort(file) >> 8);
                        *pbData++ = (char)((unsigned short)ReadFileShort(file) >> 8);
                        iRemaining -= 4;

                        if (iRemaining <= 0)
                        {
                            break;
                        }

                        iRemaining -= 4;
                        ReadFileInt(file);
                    } while (iRemaining > 0);

                    pEffect->Length /= 4;
                    pEffect->Rate /= 2;
                    pEffect->Format = DIG_F_STEREO_8;
                }
                else if (pEffect->Format == DIG_F_MONO_16)
                {

                    pbData = (char *)AIL_mem_alloc_lock((U32)(pEffect->Length / 4));
                    pEffect->pvData = pbData;
                    iRemaining = pEffect->Length;

                    do
                    {
                        *pbData++ = (char)((unsigned short)ReadFileShort(file) >> 8);
                        iRemaining -= 2;

                        if (iRemaining <= 0)
                        {
                            break;
                        }

                        iRemaining -= 2;
                        ReadFileShort(file);
                    } while (iRemaining > 0);

                    pEffect->Length /= 4;
                    pEffect->Rate /= 2;
                    pEffect->Format = DIG_F_MONO_8;
                }
                else if (pEffect->Format == DIG_F_STEREO_8)
                {

                    pbData = (char *)AIL_mem_alloc_lock((U32)(pEffect->Length / 2));
                    pEffect->pvData = pbData;
                    iRemaining = pEffect->Length;

                    do
                    {
                        *pbData++ = (char)fgetc(file);
                        *pbData++ = (char)fgetc(file);
                        iRemaining -= 2;

                        if (iRemaining <= 0)
                        {
                            break;
                        }

                        iRemaining -= 2;
                        ReadFileShort(file);
                    } while (iRemaining > 0);

                    pEffect->Length /= 2;
                    pEffect->Rate /= 2;
                }
                else
                {

                    pbData = (char *)AIL_mem_alloc_lock((U32)(pEffect->Length / 2));
                    pEffect->pvData = pbData;
                    iRemaining = pEffect->Length;

                    do
                    {
                        *pbData++ = (char)fgetc(file);
                        iRemaining -= 1;

                        if (iRemaining <= 0)
                        {
                            break;
                        }

                        iRemaining -= 1;
                        fgetc(file);
                    } while (iRemaining > 0);

                    pEffect->Length /= 2;
                    pEffect->Rate /= 2;
                }
                break;

            case 4:
                if (pEffect->Format == DIG_F_STEREO_16)
                {

                    pbData = (char *)AIL_mem_alloc_lock((U32)(pEffect->Length / 8));
                    pEffect->pvData = pbData;
                    iRemaining = pEffect->Length;

                    do
                    {
                        *pbData++ = (char)((unsigned short)ReadFileShort(file) >> 8);
                        iRemaining -= 4;
                        ReadFileShort(file);

                        if (iRemaining <= 0)
                        {
                            break;
                        }

                        iRemaining -= 4;
                        ReadFileInt(file);
                    } while (iRemaining > 0);

                    pEffect->Length /= 8;
                    pEffect->Rate /= 2;
                    pEffect->Format = DIG_F_MONO_8;
                }
                else if (pEffect->Format == DIG_F_MONO_16)
                {

                    pbData = (char *)AIL_mem_alloc_lock((U32)(pEffect->Length / 4));
                    pEffect->pvData = pbData;
                    iRemaining = pEffect->Length;

                    do
                    {
                        *pbData++ = (char)((unsigned short)ReadFileShort(file) >> 8);
                        iRemaining -= 2;

                        if (iRemaining <= 0)
                        {
                            break;
                        }

                        iRemaining -= 2;
                        ReadFileShort(file);
                    } while (iRemaining > 0);

                    pEffect->Length /= 4;
                    pEffect->Rate /= 2;
                    pEffect->Format = DIG_F_MONO_8;
                }
                else if (pEffect->Format == DIG_F_STEREO_8)
                {

                    pbData = (char *)AIL_mem_alloc_lock((U32)(pEffect->Length / 4));
                    pEffect->pvData = pbData;
                    iRemaining = pEffect->Length;

                    do
                    {
                        *pbData++ = (char)fgetc(file);
                        iRemaining -= 2;
                        fgetc(file);

                        if (iRemaining <= 0)
                        {
                            break;
                        }

                        iRemaining -= 2;
                        ReadFileShort(file);
                    } while (iRemaining > 0);

                    pEffect->Length /= 4;
                    pEffect->Rate /= 2;
                    pEffect->Format = DIG_F_MONO_8;
                }
                else
                {

                    pbData = (char *)AIL_mem_alloc_lock((U32)(pEffect->Length / 2));
                    pEffect->pvData = pbData;
                    iRemaining = pEffect->Length;

                    do
                    {
                        *pbData++ = (char)fgetc(file);
                        iRemaining -= 1;

                        if (iRemaining <= 0)
                        {
                            break;
                        }

                        iRemaining -= 1;
                        fgetc(file);
                    } while (iRemaining > 0);

                    pEffect->Length /= 2;
                    pEffect->Rate /= 2;
                }
                break;

            default:
                goto RAW;
            }

            goto CONVERTED;

        RAW:
            pvData = (char *)AIL_mem_alloc_lock((U32)pEffect->Length);
            pEffect->pvData = pvData;
            ReadBlock(pvData, (size_t)pEffect->Length, file);

        CONVERTED:
            pEffect->LengthMs = GetSoundEffectLengthMs(pEffect);
            *ppEffect = pEffect;
            ppEffect++;
            iEffectIndex++;
        } while (iEffectIndex < iSoundEffectCount1A76B4);
    }

    CloseFile(file);
}

// Address: 0x000D4F64
int StopSound(void)
{
    LOG_INCOMPLETE_FUNCTION()

    int dwStatus;

    if (bRedbookSystem1A7770 == FALSE)
    {
        return FALSE;
    }

    dwStatus = (int)AIL_redbook_status(iRedbookResult1A776C);
    if (dwStatus != REDBOOK_ERROR && dwStatus != REDBOOK_STOPPED)
    {
        dwStatus = (int)AIL_redbook_stop(iRedbookResult1A776C);
    }

    return dwStatus;
}

// Address: 0x000D4D40
int SetRedbookVolume(int iVolume)
{
    LOG_INCOMPLETE_FUNCTION()

    if (bRedbookSystem1A7770 != TRUE)
    {
        return FALSE;
    }

    if (iVolume > 255)
    {
        iVolume = 255;
    }
    else if (iVolume < 0)
    {
        iVolume = 0;
    }

    AIL_redbook_set_volume(iRedbookResult1A776C, iVolume / 2);
    return TRUE;
}

// Address: 0x000D4CF0
// Address: 0x000D4CF0
int GetRedbookTrack(void)
{
    LOG_INCOMPLETE_FUNCTION()

    if (bRedbookSystem1A7770 != TRUE)
    {
        return 0;
    }

    return (int)AIL_redbook_track(iRedbookResult1A776C);
}

// Address: 0x001A7774
int iRedbookTrack;

// Address: 0x000D4D84
int PlayRedbookTrack(int iTrack)
{
    LOG_INCOMPLETE_FUNCTION()

    unsigned int dwStatus;
    unsigned int dwTrackCount;
    unsigned int dwStartMilliSeconds;
    unsigned int dwEndMilliSeconds;

    if (bRedbookSystem1A7770 != TRUE)
    {
        return FALSE;
    }

    dwStatus = AIL_redbook_status(iRedbookResult1A776C);
    if (dwStatus == 0)
    {
        return (int)dwStatus;
    }

    if (dwStatus != 3)
    {
        dwStatus = AIL_redbook_status(iRedbookResult1A776C);
        if (dwStatus != 0 && dwStatus != 3)
        {
            AIL_redbook_stop(iRedbookResult1A776C);
        }
    }

    dwTrackCount = AIL_redbook_tracks(iRedbookResult1A776C);
    if (iTrack >= 1 && iTrack <= (int)dwTrackCount)
    {
        iRedbookTrack = iTrack;
        AIL_redbook_track_info(iRedbookResult1A776C, (unsigned int)iTrack, &dwStartMilliSeconds, &dwEndMilliSeconds);
        return (int)AIL_redbook_play(iRedbookResult1A776C, dwStartMilliSeconds, dwEndMilliSeconds);
    }

    return FALSE;
}

// Address: 0x000D4FA8
int PauseRedbook(void)
{
    LOG_INCOMPLETE_FUNCTION()

    unsigned int dwStatus;

    if (bRedbookSystem1A7770 != TRUE)
    {
        return FALSE;
    }

    dwStatus = AIL_redbook_status(iRedbookResult1A776C);
    if (dwStatus == 1)
    {
        return (int)AIL_redbook_pause(iRedbookResult1A776C);
    }

    return (int)dwStatus;
}

// Address: 0x000D4FEC
int ResumeRedbook(void)
{
    LOG_INCOMPLETE_FUNCTION()

    unsigned int dwStatus;

    if (bRedbookSystem1A7770 != TRUE)
    {
        return FALSE;
    }

    dwStatus = AIL_redbook_status(iRedbookResult1A776C);
    if (dwStatus == 2)
    {
        return (int)AIL_redbook_resume(iRedbookResult1A776C);
    }

    return (int)dwStatus;
}

// Address: 0x00046DAB
// Address: 0x00046DAB
int GetSoundPan(int *piPosition)
{
    LOG_INCOMPLETE_FUNCTION()

    int iAngle;

    iAngle = (AngleFromPositionDelta(piPosition[0] - recCameraState1DE95C.recSceneState.recPosition.iX,
        piPosition[2] - recCameraState1DE95C.recSceneState.recPosition.iZ)
        - recCameraState1DE95C.recSceneState.recAngle.iY) & 0x7FF;

    if (iAngle < 0x200)
    {
        return (iAngle >> 3) + SOUND_EFFECT_CENTER_PAN;
    }
    if (iAngle < 1024)
    {
        return (((1024 - iAngle) & 0x1FF) >> 3) + SOUND_EFFECT_CENTER_PAN;
    }
    if (iAngle < 1536)
    {
        return (-((iAngle - 1024) >> 3)) + SOUND_EFFECT_CENTER_PAN;
    }
    return (-(((2048 - iAngle) & 0x1FF) >> 3)) + SOUND_EFFECT_CENTER_PAN;
}

// Address: 0x00046E5D
// Address: 0x00046E5D
intptr_t sound(ObjectRecord *pvObject, int iEffectNumber, int iVolumeBase, int iRateOffset)
{
    LOG_INCOMPLETE_FUNCTION()

    int *piPosition;
    int iPan;
    int iVolumeOffset;
    int iHandle;

    piPosition = GetMapPositionBlock(pvObject);
    iPan = GetSoundPan(piPosition);
    iVolumeOffset = GetSoundVolume(piPosition, iVolumeBase);
    iHandle = GetSoundEffectHandle(iEffectNumber, iRateOffset, iVolumeOffset, iPan);
    SetSampleVolume(iHandle, iVolumeOffset);

    if (bShellOpen1A6448 != FALSE)
    {
        SetSampleHandleUserData(iHandle, 0, ptrShellSoundOwner1A6440);
    }
    else if (perhaps_bCodeObjectSoundStampFlag1A5A22 != FALSE)
    {
        SetSampleHandleUserData(iHandle, 0, (intptr_t) pvRunningCodeRecord1A5A1E);
    }
    else
    {
        SetSampleHandleUserData(iHandle, 0, (intptr_t) pvObject);
    }

    return FALSE;
}

// Address: 0x00046F0A
// Address: 0x00046F0A
intptr_t ambientsound(ObjectRecord *pvObject, int iEffectNumber, int iVolumeBase, int iRateOffset)
{
    LOG_INCOMPLETE_FUNCTION()

    int *piPosition;
    int iPan;
    int iVolumeOffset;

    if (iScriptRunFramesElapsed == 0 || bSceneTransition1A419C != FALSE)
    {
        ptrScriptRunHandle16000C = -1;
    }

    piPosition = GetMapPositionBlock(pvObject);
    iPan = GetSoundPan(piPosition);
    iVolumeOffset = GetSoundVolume(piPosition, iVolumeBase);

    if (iVolumeOffset == 0 || pvObject->bDead != FALSE)
    {
        StopSoundHandle((int)ptrScriptRunHandle16000C);
        return FALSE;
    }

    if (GetSoundStatus((int)ptrScriptRunHandle16000C) == SMP_DONE)
    {
        ptrScriptRunHandle16000C = GetSoundEffectHandle(iEffectNumber, iRateOffset, iVolumeOffset, iPan);

        if (bShellOpen1A6448 != FALSE)
        {
            SetSampleHandleUserData((int)ptrScriptRunHandle16000C, 0, ptrShellSoundOwner1A6440);
        }
        else if (perhaps_bCodeObjectSoundStampFlag1A5A22 != FALSE)
        {
            SetSampleHandleUserData((int)ptrScriptRunHandle16000C, 0, (intptr_t) pvRunningCodeRecord1A5A1E);
        }
        else
        {
            SetSampleHandleUserData((int)ptrScriptRunHandle16000C, 0, (intptr_t) pvObject);
        }
    }

    SetSampleVolume((int)ptrScriptRunHandle16000C, iVolumeOffset);
    SetSamplePan((int)ptrScriptRunHandle16000C, iPan);

    return TRUE;
}

// Address: 0x00047021
// Address: 0x00047021
intptr_t ambientrtx(ObjectRecord *pvObject, int iLabel, int iVolumeBase)
{
    LOG_INCOMPLETE_FUNCTION()

    RtxEntry *pRtxEntry;
    int *piPosition;
    int iPan;
    int iVolume;

    if (bSceneTransition1A419C != FALSE || iScriptRunFramesElapsed == 0)
    {
        GetRtxEntryWithSound(iLabel);
    }

    pRtxEntry = GetRtx(iLabel);

    if (pRtxEntry == NULL)
    {
        return FALSE;
    }

    ptrScriptRunHandle16000C = pRtxEntry->wSoundHandle;

    piPosition = GetMapPositionBlock(pvObject);
    iPan = GetSoundPan(piPosition);
    iVolume = GetSoundVolume(piPosition, iVolumeBase);

    if (iVolume == 0 || pvObject->bDead != FALSE)
    {
        StopSoundHandle((int)ptrScriptRunHandle16000C);
        return FALSE;
    }

    if (bSceneTransition1A419C != FALSE || GetSoundStatus((int)ptrScriptRunHandle16000C) == SMP_DONE)
    {
        return FALSE;
    }

    SetSampleVolume((int)ptrScriptRunHandle16000C, iVolume);
    SetSamplePan((int)ptrScriptRunHandle16000C, iPan);

    if (bShellOpen1A6448 != FALSE)
    {
        SetSampleHandleUserData((int)ptrScriptRunHandle16000C, 0, ptrShellSoundOwner1A6440);
    }
    else if (perhaps_bCodeObjectSoundStampFlag1A5A22 != FALSE)
    {
        SetSampleHandleUserData((int)ptrScriptRunHandle16000C, 0, (intptr_t) pvRunningCodeRecord1A5A1E);
    }
    else
    {
        SetSampleHandleUserData((int)ptrScriptRunHandle16000C, 0, (intptr_t) pvObject);
    }

    return TRUE;
}

// Address: 0x0004715D
// Address: 0x0004715D
intptr_t flatsound(intptr_t pvStampOwner, int iEffectNumber, int iVolumeOffset, int iRateOffset)
{
    LOG_INCOMPLETE_FUNCTION()

    int iHandle = GetSoundEffectHandle(iEffectNumber, iRateOffset, iVolumeOffset, SOUND_EFFECT_CENTER_PAN);

    if (bShellOpen1A6448 != FALSE)
    {
        SetSampleHandleUserData(iHandle, 0, ptrShellSoundOwner1A6440);
    }
    else if (perhaps_bCodeObjectSoundStampFlag1A5A22 != FALSE)
    {
        SetSampleHandleUserData(iHandle, 0, (intptr_t) pvRunningCodeRecord1A5A1E);
    }
    else
    {
        SetSampleHandleUserData(iHandle, 0, pvStampOwner);
    }

    return FALSE;
}

// Address: 0x00047864
// Address: 0x00047864
int GetSoundVolume(int *piPosition, int iVolumeBase)
{
    LOG_INCOMPLETE_FUNCTION()

    int iDistance;
    int iAttenuation;
    int iVolume;

    iDistance = Distance(piPosition[0] - recCameraState1DE95C.recSceneState.recPosition.iX,
        piPosition[1] - recCameraState1DE95C.recSceneState.recPosition.iY,
        piPosition[2] - recCameraState1DE95C.recSceneState.recPosition.iZ) >> 8;

    if (iDistance > iSystemSoundDinstanceC)
    {
        return 0;
    }

    iAttenuation = (iSystemSoundDinstanceD * iDistance) >> 16;
    if (iAttenuation > SOUND_VOLUME_MAX)
    {
        iAttenuation = SOUND_VOLUME_MAX;
    }
    else if (iAttenuation < 0)
    {
        iAttenuation = 0;
    }

    iVolume = iVolumeBase + SOUND_VOLUME_MAX - iAttenuation;
    if (iVolume > SOUND_VOLUME_MAX)
    {
        return SOUND_VOLUME_MAX;
    }
    if (iVolume < 0)
    {
        return 0;
    }

    return iVolume;
}

// Address: 0x000C8EF0
// Address: 0x000C8EF0
int GetSoundEffectHandle(int iEffectNumber, int iRateOffset, int iVolumeOffset, int iPan)
{
    LOG_INCOMPLETE_FUNCTION()

    if (bSoundSystemStarted1A76A8 == FALSE || iEffectNumber < 0 || iEffectNumber >= iSoundEffectCount1A76B4)
    {
        return -1;
    }

    SOUNDEFFECT *pEffect = rgpSoundEffects1A76B0[iEffectNumber];

    if (pEffect == NULL)
    {
        return -1;
    }

    int iHandle = StartSoundEffect(pEffect, iRateOffset, iVolumeOffset, iPan);


    SetSampleHandleUserData(iHandle, SOUND_HANDLE_USER_DATA_COUNT - 1, iEffectNumber);

    return iHandle;
}

// Address: 0x000C9438
int SetSampleHandleUserData(int iHandle, int iUserDataIndex, intptr_t iValue)
{
    LOG_INCOMPLETE_FUNCTION()

    int iResult = iHandle;

    if (bSoundSystemStarted1A76A8 != FALSE && iResult >= 0 && iResult <= SOUND_HANDLE_LAST_INDEX)
    {
        iResult <<= 2;
        HSAMPLE hSample = rgSampleHandles205104[iResult >> 2];

        if (hSample != NULL)
        {
            AIL_set_sample_user_data(hSample, (U32)(iUserDataIndex & SOUND_HANDLE_USER_DATA_MASK), iValue);
        }
    }

    return iResult;
}

// Address: 0x000C946C
int GetSampleHandleUserData(int iHandle, int iUserDataIndex)
{
    LOG_INCOMPLETE_FUNCTION()

    if (bSoundSystemStarted1A76A8 != FALSE && iHandle >= 0 && iHandle <= SOUND_HANDLE_LAST_INDEX)
    {
        HSAMPLE hSample = rgSampleHandles205104[iHandle];

        if (hSample != NULL)
        {
            return (int)AIL_sample_user_data(hSample, (U32)(iUserDataIndex & SOUND_HANDLE_USER_DATA_MASK));
        }
    }

    return 0;
}

// Address: 0x000C8778
// Address: 0x000C8778
void StopSoundEffect(SOUNDEFFECT *pEffect)
{
    LOG_INCOMPLETE_FUNCTION()

    if (pEffect != NULL)
    {
        if (pEffect->pvData != NULL)
        {
            AIL_mem_free_lock(pEffect->pvData);
        }

        FreeMemoryChecked(pEffect);
    }
}

// Address: 0x000C9160
// Address: 0x000C9160
int GetSoundStatus(int iHandle)
{
    LOG_INCOMPLETE_FUNCTION()

    if (bSoundSystemStarted1A76A8 == FALSE)
    {
        return SMP_DONE;
    }

    if (iHandle >= 0 && iHandle <= SOUND_HANDLE_LAST_INDEX)
    {
        HSAMPLE hSample = rgSampleHandles205104[iHandle];

        if (hSample != NULL)
        {
            return (int)AIL_sample_status(hSample);
        }
    }

    return SMP_DONE;
}

// Address: 0x000C93A0
int StopSoundHandle(int iHandle)
{
    LOG_INCOMPLETE_FUNCTION()

    int iResult = iHandle;
    int iIndex = iHandle;

    if (bSoundSystemStarted1A76A8 != FALSE)
    {
        if (iResult >= 0 && iResult <= SOUND_HANDLE_LAST_INDEX)
        {
            iResult <<= 2;
            HSAMPLE hSample = rgSampleHandles205104[iResult >> 2];

            if (hSample != NULL)
            {
                iResult = (int)AIL_sample_status(hSample);

                if (iResult == SMP_PLAYING || iResult == SMP_STOPPED)
                {
                    for (int iUserData = 0; iUserData < SOUND_HANDLE_RESET_USER_DATA_COUNT; iUserData++)
                    {
                        SetSampleHandleUserData(iIndex, iUserData, 0);
                    }

                    AIL_end_sample(rgSampleHandles205104[iIndex]);
                    AIL_init_sample(rgSampleHandles205104[iIndex]);

                    return iResult;
                }
            }
        }
    }

    return iResult;
}

// Address: 0x000C91F8
int StartSoundEffect(SOUNDEFFECT *pEffect, int iRateOffset, int iVolumeOffset, int iPan)
{
    LOG_INCOMPLETE_FUNCTION()

    int iHandleIndex = iFirstSoundEffectHandle1A76C8;
    int iRate;
    int iVolume;

    if (pEffect == NULL)
    {
        return -1;
    }

    if (bSoundSystemStarted1A76A8 == FALSE)
    {
        return -1;
    }

    if (iHandleIndex >= SOUND_HANDLE_COUNT)
    {
        return -1;
    }


    while (rgSampleHandles205104[iHandleIndex] == NULL
        || AIL_sample_status(rgSampleHandles205104[iHandleIndex]) != SMP_DONE)
    {
        iHandleIndex++;

        if (iHandleIndex >= SOUND_HANDLE_COUNT)
        {
            return -1;
        }
    }

    AIL_init_sample(rgSampleHandles205104[iHandleIndex]);
    AIL_set_sample_type(rgSampleHandles205104[iHandleIndex], pEffect->Format, (U32)pEffect->Flags);
    AIL_set_sample_address(rgSampleHandles205104[iHandleIndex], pEffect->pvData, (U32)pEffect->Length);


    iRate = pEffect->Rate + iRateOffset;

    if (iRate < SOUND_EFFECT_MIN_RATE)
    {
        iRate = SOUND_EFFECT_MIN_RATE;
    }

    if (iRate > SOUND_EFFECT_MAX_RATE)
    {
        iRate = SOUND_EFFECT_MAX_RATE;
    }

    AIL_set_sample_playback_rate(rgSampleHandles205104[iHandleIndex], iRate);
    AIL_set_sample_pan(rgSampleHandles205104[iHandleIndex], iPan);


    if (pEffect->LoopCount != 0)
    {
        if (pEffect->LoopCount == SOUND_EFFECT_LOOP_FOREVER)
        {
            AIL_set_sample_loop_count(rgSampleHandles205104[iHandleIndex], 0);
        }
        else
        {
            AIL_set_sample_loop_count(rgSampleHandles205104[iHandleIndex], pEffect->LoopCount);
        }

        AIL_set_sample_loop_block(rgSampleHandles205104[iHandleIndex], pEffect->LoopStart, pEffect->LoopEnd);
    }

    AIL_start_sample(rgSampleHandles205104[iHandleIndex]);


    iVolume = iVolumeOffset + pEffect->Volume;

    if (iVolume < 0)
    {
        iVolume = 0;
    }

    if (iVolume > SOUND_VOLUME_MAX)
    {
        iVolume = SOUND_VOLUME_MAX;
    }

    AIL_set_sample_volume(rgSampleHandles205104[iHandleIndex], (iSystemVolume * iVolume) >> 8);

    for (int iUserData = 0; iUserData < SOUND_HANDLE_RESET_USER_DATA_COUNT; iUserData++)
    {
        SetSampleHandleUserData(iHandleIndex, iUserData, 0);
    }

    return iHandleIndex;
}

// Address: 0x000C9A10
int SetFirstSoundEffectHandle(int iIndex)
{
    LOG_INCOMPLETE_FUNCTION()

    iFirstSoundEffectHandle1A76C8 = iIndex;
    return iIndex;
}

// Address: 0x000C90C0
// Address: 0x000C90C0
void SetSamplePan(int iHandle, int iPan)
{
    LOG_INCOMPLETE_FUNCTION()

    if (bSoundSystemStarted1A76A8 != FALSE && iHandle >= 0 && iHandle <= SOUND_HANDLE_LAST_INDEX
        && rgSampleHandles205104[iHandle] != NULL
        && AIL_sample_status(rgSampleHandles205104[iHandle]) != SMP_DONE)
    {
        AIL_set_sample_pan(rgSampleHandles205104[iHandle], iPan);
    }
}

// Address: 0x000C910C
// Address: 0x000C910C
void SetSampleVolume(int iHandle, int iVolume)
{
    LOG_INCOMPLETE_FUNCTION()

    if (bSoundSystemStarted1A76A8 != FALSE && iHandle >= 0 && iHandle <= SOUND_HANDLE_LAST_INDEX
        && rgSampleHandles205104[iHandle] != NULL
        && AIL_sample_status(rgSampleHandles205104[iHandle]) != SMP_DONE)
    {
        AIL_set_sample_volume(rgSampleHandles205104[iHandle], (iSystemVolume * iVolume) >> 8);
    }

}

// Address: 0x000C91A4
int CountReadySampleHandles(void)
{
    LOG_INCOMPLETE_FUNCTION()

    int iCount = 0;

    if (bSoundSystemStarted1A76A8 == FALSE)
    {
        return 0;
    }

    for (int iHandleIndex = iFirstSoundEffectHandle1A76C8; iHandleIndex < SOUND_HANDLE_COUNT; iHandleIndex++)
    {
        if (rgSampleHandles205104[iHandleIndex] != NULL
            && AIL_sample_status(rgSampleHandles205104[iHandleIndex]) == SMP_DONE)
        {
            iCount++;
        }
    }

    return iCount;
}

// Address: 0x001A777C
static char bQuietTestFlag1A777C;

// Address: 0x001952D4
static char rgstrTestChunkBuffer1952D4[132];

// Address: 0x00195954
static char rgstrTestChunkName195954[5];

// Address: 0x000CA388
int TestRiffFile(char *strFileName)
{
    LOG_INCOMPLETE_FUNCTION()

    char *strFoundFile;
    FILE *file;
    int iChunkSize;
    int iTestedCount = 0;

    if (bQuietTestFlag1A777C == FALSE)
    {
        printf("\nTesting RIFF integrity.\n");
    }

    StartFileSearch(strFileName);

    for (;;)
    {
        strFoundFile = NextFileName();
        if (strFoundFile == NULL)
        {
            break;
        }

        iTestedCount++;

        if (bQuietTestFlag1A777C == FALSE)
        {
            printf("\nTesting file %s.", strFoundFile);
            fflush(stdout);
        }

        file = OpenDiskFile(strFoundFile, "rb");
        if (file == NULL)
        {
            if (bQuietTestFlag1A777C == FALSE)
            {
                printf("\n \xfe Error opening file !\n");
            }

            return 0;
        }

        memset(rgstrTestChunkBuffer1952D4, 0, 128);

        for (;;)
        {
            ReadBlock(rgstrTestChunkBuffer1952D4, 4, file);

            if (stricmp(rgstrTestChunkBuffer1952D4, "END ") == 0)
            {
                break;
            }

            iChunkSize = ReadBigEndianInt(file);

            if (feof(file))
            {
                CloseFile(file);

                if (bQuietTestFlag1A777C == FALSE)
                {
                    printf("\n \xfe Next chunk can not be accessed.\n");
                    printf("\nTotal of %d file(s) tested with errors\n", iTestedCount);
                }

                return 0;
            }

            if (bQuietTestFlag1A777C == FALSE)
            {
                printf("\n \xfe \"%s\" (%d bytes) ", rgstrTestChunkBuffer1952D4, iChunkSize);

                if (strcmp(rgstrTestChunkBuffer1952D4, "BMHD") == 0)
                {
                    printf("header chunk");
                }
                else if (strcmp(rgstrTestChunkBuffer1952D4, "GXSA") == 0)
                {
                    printf("GX standard chunk");
                }
                else if (strcmp(rgstrTestChunkBuffer1952D4, "GXSI") == 0)
                {
                    printf("GX icon chunk");
                }
                else if (strcmp(rgstrTestChunkBuffer1952D4, "GXSF") == 0)
                {
                    printf("GX font chunk");
                }
                else if (strcmp(rgstrTestChunkBuffer1952D4, "GXSE") == 0)
                {
                    printf("GX extended chunk");
                }
                else if (strcmp(rgstrTestChunkBuffer1952D4, "BPAL") == 0)
                {
                    printf("palette chunk");
                }
                else if (strcmp(rgstrTestChunkBuffer1952D4, "BDLT") == 0)
                {
                    printf("delta chunk");
                }
                else if (strcmp(rgstrTestChunkBuffer1952D4, "BBMP") == 0)
                {
                    printf("bitmap data chunk");
                }
                else if (strcmp(rgstrTestChunkBuffer1952D4, "EXHD") == 0)
                {
                    printf("extended information chunk");
                }
                else if (strcmp(rgstrTestChunkBuffer1952D4, "FORM") == 0)
                {
                    printf("form data chunk");
                }
                else if (strcmp(rgstrTestChunkBuffer1952D4, "ENDF") == 0)
                {
                    printf("form end chunk");
                }
                else if (strcmp(rgstrTestChunkBuffer1952D4, "END ") == 0)
                {
                    printf("end of file marker");
                }
                else if (strcmp(rgstrTestChunkBuffer1952D4, "FPAL") == 0)
                {
                    printf("font file palette");
                }
                else if (strcmp(rgstrTestChunkBuffer1952D4, "FBMP") == 0)
                {
                    printf("font file data");
                }
                else if (strcmp(rgstrTestChunkBuffer1952D4, "FNHD") == 0)
                {
                    printf("font file header");
                }
                else if (strcmp(rgstrTestChunkBuffer1952D4, "FXHD") == 0)
                {
                    printf("sound FX file header");
                }
                else if (strcmp(rgstrTestChunkBuffer1952D4, "FXDT") == 0)
                {
                    printf("sound FX data");
                }
                else if (strcmp(rgstrTestChunkBuffer1952D4, "BACK") == 0)
                {
                    printf("backup data");
                }
                else if (strcmp(rgstrTestChunkBuffer1952D4, "RDAT") == 0)
                {
                    printf("repeat conversion data");
                }
                else if (strcmp(rgstrTestChunkBuffer1952D4, "INFO") == 0)
                {
                    printf("information chunk");
                }
                else if (strcmp(rgstrTestChunkBuffer1952D4, "MPHD") == 0)
                {
                    printf("map header chunk");
                }
                else if (strcmp(rgstrTestChunkBuffer1952D4, "MPDT") == 0)
                {
                    printf("map data chunk");
                }
                else if (strcmp(rgstrTestChunkBuffer1952D4, "MPAT") == 0)
                {
                    printf("map block attributes chunk");
                }
                else if (strcmp(rgstrTestChunkBuffer1952D4, "MPED") == 0)
                {
                    printf("map edit settings chunk");
                }
                else if (strcmp(rgstrTestChunkBuffer1952D4, "MPMK") == 0)
                {
                    printf("map marker chunk");
                }
                else if (strcmp(rgstrTestChunkBuffer1952D4, "AIHD") == 0)
                {
                    printf("soup386 ai header chunk");
                }
                else if (strcmp(rgstrTestChunkBuffer1952D4, "AIAT") == 0)
                {
                    printf("soup386 ai attribute chunk");
                }
                else if (strcmp(rgstrTestChunkBuffer1952D4, "AIHK") == 0)
                {
                    printf("soup386 ai hook chunk");
                }
                else if (strcmp(rgstrTestChunkBuffer1952D4, "AISC") == 0)
                {
                    printf("soup386 ai script chunk");
                }
                else if (strcmp(rgstrTestChunkBuffer1952D4, "AIAN") == 0)
                {
                    printf("soup386 ai animation chunk");
                }
                else if (strcmp(rgstrTestChunkBuffer1952D4, "AILC") == 0)
                {
                    printf("soup386 ai location chunk");
                }
                else if (strcmp(rgstrTestChunkBuffer1952D4, "AIEX") == 0)
                {
                    printf("soup386 ai extra data chunk");
                }
                else if (strcmp(rgstrTestChunkBuffer1952D4, "SVGM") == 0)
                {
                    printf("save game header chunk");
                }
                else if (strcmp(rgstrTestChunkBuffer1952D4, "SVGF") == 0)
                {
                    printf("save game global flags chunk");
                }
                else if (strcmp(rgstrTestChunkBuffer1952D4, "SVWD") == 0)
                {
                    printf("save game world chunk");
                }
                else if (strcmp(rgstrTestChunkBuffer1952D4, "SVOB") == 0)
                {
                    printf("save game object chunk");
                }
                else if (strcmp(rgstrTestChunkBuffer1952D4, "SVPL") == 0)
                {
                    printf("save game player chunk");
                }
            }

            fseek(file, iChunkSize, SEEK_CUR);
        }

        CloseFile(file);

        if (bQuietTestFlag1A777C == FALSE)
        {
            printf("\nNo errors found in %s.\n", strFoundFile);
        }
    }

    if (iTestedCount != 0)
    {
        if (bQuietTestFlag1A777C == FALSE)
        {
            printf("\nTotal of %d file(s) tested without error\n", iTestedCount);
        }

        return TRUE;
    }

    if (bQuietTestFlag1A777C == FALSE)
    {
        printf("\nNo files found matching %s, or file access error occured.\n", strFileName);
    }

    return FALSE;
}

// Address: 0x000CA90C
int TestRiffFiles(char *strFileSpec, char *strChunkName)
{
    LOG_INCOMPLETE_FUNCTION()

    char *strFoundFile;
    FILE *file;
    int iChunkSize;
    int iTestedCount = 0;

    memset(rgstrTestChunkName195954, 0, 5);
    memcpy(rgstrTestChunkName195954, strChunkName, 4);

    if (bQuietTestFlag1A777C == FALSE)
    {
        printf("\nTesting RIFF chunk \"%s\".\n", rgstrTestChunkName195954);
        fflush(stdout);
    }

    StartFileSearch(strFileSpec);

    for (;;)
    {
        strFoundFile = NextFileName();
        if (strFoundFile == NULL)
        {
            break;
        }

        iTestedCount++;

        if (bQuietTestFlag1A777C == FALSE)
        {
            printf("\nScanning file %s.", strFoundFile);
            fflush(stdout);
        }

        file = OpenDiskFile(strFoundFile, "rb");
        if (file == NULL)
        {
            if (bQuietTestFlag1A777C == FALSE)
            {
                printf("\n \xfe Error opening file !\n");
            }

            return 0;
        }

        iChunkSize = FindChunkSize(rgstrTestChunkName195954, file);
        if (iChunkSize == 0)
        {
            CloseFile(file);

            if (bQuietTestFlag1A777C == FALSE)
            {
                printf("\n \xfe Chunk \"%s\" not found.\n", rgstrTestChunkName195954);
                printf("\nTotal of %d file(s) tested with errors\n", iTestedCount);
            }

            return 0;
        }

        if (bQuietTestFlag1A777C == FALSE)
        {
            printf("\n \xfe Chunk \"%s\" found, %d bytes.\n", rgstrTestChunkName195954, iChunkSize);
        }

        CloseFile(file);
    }

    if (iTestedCount != 0)
    {
        if (bQuietTestFlag1A777C == FALSE)
        {
            printf("\nTotal of %d file(s) tested without error\n", iTestedCount);
        }

        return TRUE;
    }

    if (bQuietTestFlag1A777C == FALSE)
    {
        printf("\nNo files found matching %s, or file access error occured.\n", strFileSpec);
    }

    return FALSE;
}

typedef char PcCapsStructureSizeCheck[(sizeof(PcCapsStructure) == 0x1BC) ? 1 : -1];

// Address: 0x002057E0
PcCapsStructure gsPcCapsStructure;

// Address: 0x001A7BD8
static const char *const rgstrCpuNames[18] =
{
    "UNKNOWN", "UNKNOWN", "UNKNOWN", "UNKNOWN", "UNKNOWN", "UNKNOWN",
    "80286", "80386", "80486", "PENTIUM CLONE", "PENTIUM MMX CLONE",
    "INTEL PENTIUM", "INTEL MMX PENTIUM", "PENTIUM PRO", "MMX PENTIUM PRO",
    "PENTIUM II", "MMX PENTIUM II",
    0
};

// Address: 0x001A7BC4
static const char *const rgstrOperatingSystemNames[6] =
{
    "NOT RUNNING", "WINDOWS 2.00", "WINDOWS 3.11 STANDARD",
    "WINDOWS 3.11 ENHANCED", "WINDOWS 95/NT", "UNKNOWN"
};

// Address: 0x001A7C1C
static const int rgaiSpeedUnknown[] = { 0 };

// Address: 0x001A7C20
static const int rgaiSpeedI386[] = { 20, 25, 33, 40, 0 };

// Address: 0x001A7C34
static const int rgaiSpeedI486[] = { 25, 33, 66, 75, 80, 90, 100, 110, 120, 133, 0 };

// Address: 0x001A7C60
static const int rgaiSpeedPentium[] =
{
    60, 75, 90, 120, 133, 150, 166, 200, 233, 266, 300, 333, 366, 400, 450, 500, 0
};

typedef struct SvgaVendorModel
{
    const char *strVendor;  // 0x00
    const char *strModel;  // 0x04
} SvgaVendorModel;

RECORD_SIZE_CHECK(SvgaVendorModelSizeCheck, SvgaVendorModel, 8, 16);

// Address: 0x001A79DC
static const SvgaVendorModel rgSvgaSignature1A79DC[] =
{
    { "UNKNOWN", 0 },
    { "ATI TECHNOLOGIES", "MACH32" },
    { "ATI TECHNOLOGIES", 0 },
    { "CHIPS", 0 },
    { "GENOA", 0 },
    { "WESTERN DIGITAL", 0 },
    { "TRIDENT", 0 },
    { "TSENG", "SPEEDSTAR 24" },
    { "TSENG", "SPEEDSTAR" },
    { "TSENG", 0 },
    { "VIDEO SEVEN", 0 },
    { "HEADLAND", "VRAM II" },
    { "HEADLAND", 0 },
    { "OAK VGA BIOS", "VGA67" },
    { "OAK VGA BIOS", "VGA87" },
    { "OAK VGA BIOS", 0 },
    { "S3", "FAHRENHEIT 1280" },
    { "S3", "STEALTH VRAM" },
    { "S3", "86C928" },
    { "S3", "86C801" },
    { "S3", 0 },
    { "VIRGE", 0 },
    { "NCR", 0 },
    { "CIRRUS", "GRD540X" },
    { "CIRRUS", "/542X" },
    { "CIRRUS", 0 },
    { "MATROX", "MILLENIUM" },
    { "MATROX", "RAGE" },
    { "MATROX", "MGA" },
    { "MATROX", 0 },
    { 0, 0 }
};

// Address: 0x001A7AD4
// Address: 0x001A7AD8
static const SvgaVendorModel rgSvgaReport1A7AD4[] =
{
    { "GENERIC SVGA", "GENERIC SGVA" },
    { "ATI TECHNOLOGIES", "ATI MACH 32" },
    { "ATI TECHNOLOGIES", "ATI 18800/28800/MACH 8" },
    { "CHIPS AND TECHNOLOGIES", "CHIPS 45X/CHIPS 852" },
    { "GENOA", "GENOA 5000/GVGA" },
    { "WESTERN DIGITAL", "WD 90CXX/PVGA 1A" },
    { "TRIDENT", "TRIDENT 8X00/9X00/9420" },
    { "TSENG LABS", "SPEEDSTAR 24" },
    { "TSENG LABS", "SPEEDSTAR" },
    { "TSENG LABS", "S24/ET-4000/ET-3000/W32" },
    { "VIDEO SEVEN", "VIDEO7 VEGA/V71.3/V74" },
    { "HEADLAND", "VRAM II" },
    { "HEADLAND", "HEADLAND 20X/21X" },
    { "OAK TECHNOLOGIES", "OAK 067" },
    { "OAK TECHNOLOGIES", "OAK087" },
    { "OAK TECHNOLOGIES", "OAK 037/077/0107" },
    { "S3 INCORPERATED", "FAHRENHEIT 1280" },
    { "S3 INCORPERATED", "STEALTH VRAM" },
    { "S3 INCORPERATED", "86C928" },
    { "S3 INCORPERATED", "86C801" },
    { "S3 INCORPERATED", "S3 8XX/9XX" },
    { "S3 INCORPERATED", "VIRGE 3D/3D2000/3D3000" },
    { "NCR", "NCR 77C22/77C22E/77C22EP" },
    { "CIRRUS LOGIC", "CIRRUS 540X" },
    { "CIRRUS LOGIC", "CIRRUS 542X" },
    { "CIRRUS LOGIC", "CIRRUS 5600" },
    { "MATROX", "MILLENIUM" },
    { "MATROX", "RAGE" },
    { "MATROX", "MGA" },
    { "MATROX", "RAGE 3D" }
};

// Address: 0x001A7CA4
static char strDrivePath[4] = { '?', ':', '\\', 0 };

// Address: 0x0020599C
static struct stat gsDriveStatus;

// Address: 0x001A854C
int bHardErrorHandlerInstalled;

// Address: 0x00331AC0
SavedHardErrorVector331AC0 recSavedHardErrorVector331AC0;

// Address: 0x001A8550
int dwHardErrorFlag1A8550;

// Address: 0x000D8CB0
static int ScanVideoRomSignature(const char *strSignature)
{
    LOG_INCOMPLETE_FUNCTION()

    return Dos_ScanVideoRom(strSignature);
}

// Address: 0x000D8C50
static int DetectSvgaType(void)
{
    LOG_INCOMPLETE_FUNCTION()

    int iType;

    for (iType = 1; ; iType++)
    {
        if (rgSvgaSignature1A79DC[iType].strVendor == NULL)
        {
            break;
        }

        if (ScanVideoRomSignature(rgSvgaSignature1A79DC[iType].strVendor) != 0)
        {
            while (rgSvgaSignature1A79DC[iType].strVendor != NULL)
            {
                const char *strModel = rgSvgaSignature1A79DC[iType].strModel;
                if (strModel == NULL)
                {
                    return iType;
                }

                if (ScanVideoRomSignature(strModel) != 0)
                {
                    return iType;
                }

                iType++;
            }
        }
    }

    return 0;
}

// Address: 0x000D8B70
static int GetMeasuredSpeedMhz(int iCpuType)
{
    LOG_INCOMPLETE_FUNCTION()

    float fTicks;
    float fSpeed;

    fTicks = (float)_CPU_ticks(iCpuType);

    if (iCpuType == 6)
    {
        fSpeed = (fTicks * 1749.997314453125f) / 12.0f;
    }
    else if (iCpuType == 7)
    {
        fSpeed = (fTicks * 1312.498046875f) / 16.0f;
    }
    else if (iCpuType == 8)
    {
        fSpeed = (fTicks * 694.21380615234375f) / 33.0f;
    }
    else
    {
        fSpeed = ((800.0f / 378.787872314453125f) * 838.09649658203125f * fTicks) / 66.0f;
    }

    return (int)(((double)fSpeed + 0.5) * 68.0) / 100;
}

// Address: 0x000D83F0
static int PcCapsHardErrorHandler(unsigned int uDeviceError, unsigned int uErrorCode, unsigned int *puDeviceHeader)
{
    LOG_INCOMPLETE_FUNCTION()

    (void)uDeviceError;
    (void)uErrorCode;
    (void)puDeviceHeader;

    return 0;
}

// Address: 0x000EF860
void InstallHardErrorHandler(int (*pfnHandler)(unsigned int uDeviceError, unsigned int uErrorCode, unsigned int *puDeviceHeader))
{
    LOG_INCOMPLETE_FUNCTION()

    void *pvVector;

    if (bHardErrorHandlerInstalled != FALSE)
    {
        _dos_setvect(0x24, (void *)(uintptr_t)(((uintptr_t)recSavedHardErrorVector331AC0.wSegment << 16) | recSavedHardErrorVector331AC0.ptrOffset));
        bHardErrorHandlerInstalled = FALSE;
    }

    pvVector = _dos_getvect(0x24);
    recSavedHardErrorVector331AC0.ptrOffset = (uintptr_t)pvVector;
    recSavedHardErrorVector331AC0.wSegment = 0;

    _harderr(pfnHandler);

    bHardErrorHandlerInstalled = TRUE;
    dwHardErrorFlag1A8550 = 0;
}

// Address: 0x000EF8C8
void RestoreHardErrorHandler(void)
{
    LOG_INCOMPLETE_FUNCTION()

    if (bHardErrorHandlerInstalled != FALSE)
    {
        _dos_setvect(0x24, (void *)(uintptr_t)(((uintptr_t)recSavedHardErrorVector331AC0.wSegment << 16) | recSavedHardErrorVector331AC0.ptrOffset));
        bHardErrorHandlerInstalled = FALSE;
    }
}

// Address: 0x000EF8F8
static int DriveProbeHardErrorHandler(unsigned int uDeviceError, unsigned int uErrorCode, unsigned int *puDeviceHeader)
{
    LOG_INCOMPLETE_FUNCTION()

    (void)uDeviceError;
    (void)uErrorCode;
    (void)puDeviceHeader;

    dwHardErrorFlag1A8550 = TRUE;

    return FALSE;
}

// Address: 0x000EFAA0
int IsDriveReady(int iDrive)
{
    LOG_INCOMPLETE_FUNCTION()

    struct stat recDriveStatus;

    RestoreHardErrorHandler();

    recSavedHardErrorVector331AC0.ptrOffset = (uintptr_t)_dos_getvect(0x24);
    recSavedHardErrorVector331AC0.wSegment = 0;

    strDrivePath[0] = (char)('A' + iDrive);

    _harderr(DriveProbeHardErrorHandler);

    bHardErrorHandlerInstalled = TRUE;
    dwHardErrorFlag1A8550 = FALSE;

    watcom_stat(strDrivePath, &recDriveStatus);

    if (bHardErrorHandlerInstalled != FALSE)
    {
        _dos_setvect(0x24, (void *)(uintptr_t)(((uintptr_t)recSavedHardErrorVector331AC0.wSegment << 16) | recSavedHardErrorVector331AC0.ptrOffset));
        bHardErrorHandlerInstalled = FALSE;
    }

    return dwHardErrorFlag1A8550 == FALSE;
}

// Address: 0x000EFCF0
int GetFreeSpaceOnDrive(int iDrive)
{
    LOG_INCOMPLETE_FUNCTION()

    struct _diskfree_t recDiskFree;

    if (IsDriveReady(iDrive) == FALSE)
    {
        return 0;
    }

    if (_dos_getdiskfree((unsigned int)iDrive, &recDiskFree) != 0)
    {
        return 0;
    }

    return (int)recDiskFree.avail_clusters * (int)recDiskFree.sectors_per_cluster * (int)recDiskFree.bytes_per_sector;
}

// Address: 0x000D83F4
PcCapsStructure *GetPcCapsStructure(PcCapsStructure* strBlock)
{
    LOG_INCOMPLETE_FUNCTION()

    InstallHardErrorHandler(PcCapsHardErrorHandler);
    strBlock = BuildPcCapsStructure(strBlock, 0);
    RestoreHardErrorHandler();

    return strBlock;
}

// Address: 0x000D8418
PcCapsStructure* BuildPcCapsStructure(PcCapsStructure* strBlock, int iAllocationFlags)
{
    LOG_INCOMPLETE_FUNCTION()

    PcCapsStructure *caps;
    struct dpmi_meminfo_t *pdpmiInfo;
    struct diskinfo_t *pdiskInfo;
    struct dosdate_t *pdate;
    struct dostime_t *ptime;
    union REGS regs;
    union REGS regsRedirector;
    struct SREGS segregs;
    struct SREGS segregsRedirector;
    const int *piSpeed;
    void *pvVector;
    unsigned short wEquipment;
    unsigned char bBiosFlags;
    unsigned int uDrives;
    int iPrevious;
    int iIndex;

    pdpmiInfo = (struct dpmi_meminfo_t *)AllocateMemoryChecked(sizeof(struct dpmi_meminfo_t), iAllocationFlags);
    pdiskInfo = (struct diskinfo_t *)AllocateMemoryChecked(sizeof(struct diskinfo_t), iAllocationFlags);
    pdate = (struct dosdate_t *)AllocateMemoryChecked(sizeof(struct dosdate_t), iAllocationFlags);
    ptime = (struct dostime_t *)AllocateMemoryChecked(sizeof(struct dostime_t), iAllocationFlags);

    caps = (strBlock != NULL ? strBlock : &gsPcCapsStructure);

    memset(caps, 0, sizeof(PcCapsStructure));
    memset(pdiskInfo, 0, sizeof(struct diskinfo_t));
    pdiskInfo->head = 0;
    pdiskInfo->track = 1;
    pdiskInfo->sector = 1;
    pdiskInfo->nsectors = 1;

    if (recSystemDisableChecks1A7CAC.iCpuCheck == 1)
    {
        sprintf(caps->strCpuReport, "CPU TEST DISABLED");
    }
    else
    {
        caps->iCpuType = _CPU_type();
        caps->bMathCoprocessor = (unsigned char)_CPU_coprocessor();
        caps->iMeasuredSpeedMhz = GetMeasuredSpeedMhz(caps->iCpuType);

        if (caps->iCpuType == 7)
        {
            piSpeed = rgaiSpeedI386;
        }
        else if (caps->iCpuType == 8)
        {
            piSpeed = rgaiSpeedI486;
        }
        else if (caps->iCpuType <= 8)
        {
            piSpeed = rgaiSpeedUnknown;
        }
        else
        {
            piSpeed = rgaiSpeedPentium;
        }

        caps->iStandardSpeedMhz = caps->iMeasuredSpeedMhz;
        iPrevious = piSpeed[0];
        if (iPrevious != 0)
        {
            const int *piCurrent = piSpeed;

            for (;;)
            {
                int iMeasured = caps->iMeasuredSpeedMhz;
                int iCurrent = *piCurrent;

                if (iMeasured < iCurrent)
                {
                    if (abs(iMeasured - iPrevious) < abs(iMeasured - iCurrent))
                    {
                        caps->iStandardSpeedMhz = iPrevious;
                    }
                    else
                    {
                        caps->iStandardSpeedMhz = iCurrent;
                    }

                    break;
                }

                iPrevious = *piCurrent;
                piCurrent++;

                if (*piCurrent == 0)
                {
                    break;
                }
            }
        }

        sprintf(caps->strCpuReport, "%s %d MHZ", rgstrCpuNames[caps->iCpuType], caps->iStandardSpeedMhz);
    }

    memset(&segregs, 0, sizeof(struct SREGS));
    memset(&regs, 0, sizeof(union REGS));
    regs.w.ax = 0x3000;
    intdos(&regs, &regs);
    caps->wDosVersion = regs.w.ax;

    segread(&segregs);
    regs.x.eax = 0x1600;
    int386x(0x2f, &regs, &regs, &segregs);
    if (regs.h.al != 0)
    {
        if (regs.h.al == 1 || regs.h.al == 0xFF)
        {
            caps->bOperatingSystemType = 1;
        }
        else if (regs.h.al == 0x50)
        {
            caps->bOperatingSystemType = 2;
        }
        else
        {
            caps->bOperatingSystemType = 3;
        }

        if ((unsigned char)caps->wDosVersion >= 7)
        {
            caps->bOperatingSystemType = 4;
        }
    }

    strcpy(caps->strOperatingSystem, rgstrOperatingSystemNames[caps->bOperatingSystemType]);

    segread(&segregs);
    regs.x.eax = 0x0400;
    int386x(0x31, &regs, &regs, &segregs);
    if (regs.x.cflag != 0)
    {
        caps->bDpmiPresent = 0;
    }
    else
    {
        caps->bDpmiPresent = 1;
        caps->bDpmiMajorVersion = regs.h.ah;
        caps->bDpmiMinorVersion = regs.h.al;
    }

    if (caps->bDpmiPresent == 1)
    {
        regs.x.eax = 0x0500;
        memset(&segregs, 0, sizeof(struct SREGS));
        segregs.es = 0;
        regs.x.edi = FP_UINT(pdpmiInfo);
        int386x(0x31, &regs, &regs, &segregs);

        caps->dwDpmiLinearBlockBase = pdpmiInfo->dwRealModeEntryAddress << 12;
        if (pdpmiInfo->dwRealModeEntryInfo != -1)
        {
            caps->dwDpmiLinearGranularity = pdpmiInfo->dwRealModeEntryInfo << 12;
        }

        FreeMemoryChecked(pdpmiInfo);
    }

    wEquipment = _bios_equiplist();
    caps->bBiosCoprocessor = (unsigned char)((wEquipment & 0x0002) != 0);
    caps->bSerialPortCount = (unsigned char)((wEquipment >> 9) & 7);
    caps->bFloppyDriveCount = (unsigned char)((wEquipment >> 14) & 3);

    segread(&segregs);
    regs.x.eax = 0;
    int386x(0x33, &regs, &regs, &segregs);
    if (regs.x.eax != 0)
    {
        caps->bMouseDriverPresent = 1;
    }

    segread(&segregs);
    regs.x.eax = 0;
    int386x(0x33, &regs, &regs, &segregs);
    if (regs.x.eax != 0)
    {
        caps->bMouseDriverPresentAgain = 1;
    }

    pvVector = _dos_getvect(8);
    caps->dwInt8Offset = (int)FP_OFF(pvVector);
    caps->wInt8Segment = FP_SEG(pvVector);

    pvVector = _dos_getvect(9);
    caps->dwInt9Offset = (int)FP_OFF(pvVector);
    caps->wInt9Segment = FP_SEG(pvVector);

    segread(&segregs);
    regs.w.ax = 0x3305;
    int386x(0x21, &regs, &regs, &segregs);
    caps->bFloppyPresentCount = 0;
    caps->bCountryCode = regs.h.dl;

    if (!recSystemDisableChecks1A7CAC.iDriveCheck)
    {
        for (iIndex = 0; iIndex < 2; iIndex++)
        {
            pdiskInfo->drive = (unsigned int)iIndex;
            _bios_disk(_DISK_RESET, pdiskInfo);

            segread(&segregs);
            regs.w.ax = 0x1500;
            regs.w.dx = (unsigned short)iIndex;
            int386x(0x13, &regs, &regs, &segregs);
            if (regs.h.ah != 0)
            {
                caps->bFloppyPresentCount++;
            }
        }
    }

    segread(&segregs);
    regs.w.ax = 0x1A00;
    int386x(0x16, &regs, &regs, &segregs);
    if ((regs.h.al & 1) != 0)
    {
        caps->bNoPs2Mouse = 0;
    }
    else
    {
        caps->bNoPs2Mouse = 1;
        if (recSystemDisableChecks1A7CAC.iSvgaCheck)
        {
            strcpy(caps->strSvgaReport, "SVGA TEST DISABLED");
        }
        else
        {
            caps->bSvgaType = (unsigned char)DetectSvgaType();
            strcpy(caps->strSvgaReport, rgSvgaReport1A7AD4[caps->bSvgaType].strVendor);
            strcat(caps->strSvgaReport, ", ");
            strcat(caps->strSvgaReport, rgSvgaReport1A7AD4[caps->bSvgaType].strModel);
        }
    }

    pdiskInfo->drive = 0x80;
    caps->bVerifyStatusDrive80 = (unsigned char)(_bios_disk(_DISK_VERIFY, pdiskInfo) >> 8);
    pdiskInfo->drive = 0x81;
    caps->bVerifyStatusDrive81 = (unsigned char)(_bios_disk(_DISK_VERIFY, pdiskInfo) >> 8);

    getcwd(caps->strCurrentDirectory, sizeof(caps->strCurrentDirectory));
    caps->bCurrentDrive = (unsigned char)(toupper(caps->strCurrentDirectory[0]) - 64);
    _dos_setdrive(caps->bCurrentDrive, &uDrives);

    caps->bFixedDriveCount = 0;
    if (!recSystemDisableChecks1A7CAC.iDriveCheck)
    {
        caps->bTwoFloppyDrives = 0;
        caps->bFloppyDrivePresent = (unsigned char)(caps->bFloppyPresentCount != 0);

        for (iIndex = 3; iIndex < 26; iIndex++)
        {
            caps->rgDrivePresent[iIndex - 3] = 0;
            strDrivePath[0] = (char)(iIndex + 64);
            if (watcom_stat(strDrivePath, &gsDriveStatus) != -1)
            {
                caps->rgDrivePresent[iIndex - 3] = 1;
                caps->bFixedDriveCount++;
            }
        }
    }

    FreeMemoryChecked(pdiskInfo);
    _dos_gettime(ptime);
    _dos_getdate(pdate);
    caps->bDateDay = pdate->day;
    caps->bDateMonth = pdate->month;
    caps->wDateYear = pdate->year;
    caps->bDateWeekday = pdate->dayofweek;
    caps->bTimeSecond = ptime->second;
    caps->bTimeMinute = ptime->minute;
    caps->bTimeHour = ptime->hour;
    FreeMemoryChecked(ptime);
    FreeMemoryChecked(pdate);

    bBiosFlags = Dos_GetBiosShiftFlags();
    caps->bCapsLockFlag = (unsigned char)(bBiosFlags & 0x40);
    caps->bNumLockFlag = (unsigned char)(bBiosFlags & 0x20);
    caps->bScrollLockFlag = (unsigned char)(bBiosFlags & 0x10);
    caps->bJoystickPresent = 0;
    caps->bJoystickState = 0;

    segread(&segregs);
    regs.w.ax = 0x8400;
    regs.w.dx = 1;
    int386x(0x15, &regs, &regs, &segregs);
    if (regs.x.cflag == 0)
    {
        caps->bJoystickPresent = 1;
        if (regs.x.eax | regs.x.ecx)
        {
            caps->bJoystickState |= 1;
        }

        if ((unsigned short)regs.w.dx | regs.x.esi)
        {
            caps->bJoystickState |= 2;
        }
    }

    caps->rgwRealModeVectors[0] = Dos_GetRealModeVector(0);
    caps->rgwRealModeVectors[1] = Dos_GetRealModeVector(1);
    caps->rgwRealModeVectors[2] = Dos_GetRealModeVector(2);
    caps->rgwRealModeVectors[3] = Dos_GetRealModeVector(3);
    caps->rgwRealModeVectors[4] = Dos_GetRealModeVector(4);

    segread(&segregsRedirector);
    regsRedirector.w.ax = 0x7A00;
    int386x(0x2f, &regsRedirector, &regsRedirector, &segregsRedirector);
    caps->bNetworkRedirectorPresent = (unsigned char)(regsRedirector.h.al == 0xFF);

    return caps;
}

// Address: 0x001A8310
FILE fSomeFilePerhapsTheLog;

// Address: 0x000C85F4
// Address: 0x000C85F4
int CloseSoundSystem(void)
{
    LOG_INCOMPLETE_FUNCTION()

    int iSampleHandle = 0;

    if (bSoundSystemStarted1A76A8 != FALSE)
    {
        for (iSampleHandle = 0; iSampleHandle < SOUND_HANDLE_COUNT; iSampleHandle++)
        {
            StopSoundHandle(iSampleHandle);
        }

        AIL_shutdown();
        FreeSoundEffects();

        bSoundSystemStarted1A76A8 = FALSE;
    }
    else
    {
        for (iSampleHandle = 0; iSampleHandle < SOUND_HANDLE_COUNT; iSampleHandle++)
        {
            rgSampleHandles205104[iSampleHandle] = NULL;
        }
    }

    return iSampleHandle;
}

// Address: 0x000D4C64
// Address: 0x000D4C64
void CloseRedbookAudioSystem(void)
{
    LOG_INCOMPLETE_FUNCTION()

    unsigned int dwStatus;

    if (bRedbookSystem1A7770 == TRUE)
    {
        dwStatus = AIL_redbook_status(iRedbookResult1A776C);
        if (dwStatus != 0 && dwStatus != 3)
        {
            AIL_redbook_stop(iRedbookResult1A776C);
        }

        AIL_redbook_close(iRedbookResult1A776C);
    }

    iRedbookResult1A776C = NULL;
    bRedbookSystem1A7770 = FALSE;
    iRedbookTrack = 0;

#if defined(PORTED)
    AIL_EXT_redbook_close_emulation();
#endif
}

// Address: 0x000D8DB4
int UnlockWindows(void)
{
    LOG_INCOMPLETE_FUNCTION()

    return 0;
}

// Address: 0x00022CB8
void SetDosVideoMode(int iMode)
{
    LOG_INCOMPLETE_FUNCTION()

    (void)iMode;
}

#define VGA_PALETTE_INDEX_PORT_ADDRESS   0x3C8
#define VGA_PALETTE_DATA_PORT_ADDRESS    0x3C9
#define VGA_INPUT_STATUS_1_PORT_ADDRESS  0x3DA
#define VGA_INPUT_STATUS_1_RETRACE_BIT   0x08
#define VGA_PALETTE_ENTRY_COUNT          0x100
#define VGA_SET_BORDER_COLOUR_FUNCTION   0x1001
#define VGA_VIDEO_INTERRUPT_NUMBER       0x10

// Address: 0x003F0544
// Address: 0x003F0544
void SetVgaBorderColour(int iColour)
{
    LOG_INCOMPLETE_FUNCTION()

#if defined(PORTED)
    MCGA_SetBorderColor((iColour >> 8) & 0xFF);
#else
    union REGS recRegs;

    recRegs.x.eax = VGA_SET_BORDER_COLOUR_FUNCTION;
    recRegs.x.ebx = (uintptr_t)iColour;
    int386(VGA_VIDEO_INTERRUPT_NUMBER, &recRegs, &recRegs);
#endif
}

// Address: 0x003F0190
// Address: 0x003F0190
void SetVgaPaletteBlack()
{
    LOG_INCOMPLETE_FUNCTION()

#if defined(PORTED)
    MCGA_BlackoutPalette();
    SetVgaBorderColour(VGA_PALETTE_ENTRY_COUNT);
#else
    unsigned short wEntryCount = VGA_PALETTE_ENTRY_COUNT;

    outp(VGA_PALETTE_INDEX_PORT_ADDRESS, 0);

    while ((inp(VGA_INPUT_STATUS_1_PORT_ADDRESS) & VGA_INPUT_STATUS_1_RETRACE_BIT) != 0)
    {
    }

    while ((inp(VGA_INPUT_STATUS_1_PORT_ADDRESS) & VGA_INPUT_STATUS_1_RETRACE_BIT) == 0)
    {
    }

    while (wEntryCount != 0)
    {
        outp(VGA_PALETTE_INDEX_PORT_ADDRESS, VGA_PALETTE_ENTRY_COUNT - wEntryCount);

        outp(VGA_PALETTE_DATA_PORT_ADDRESS, 0);
        outp(VGA_PALETTE_DATA_PORT_ADDRESS, 0);
        outp(VGA_PALETTE_DATA_PORT_ADDRESS, 0);
        wEntryCount--;
    }

    SetVgaBorderColour(VGA_PALETTE_ENTRY_COUNT);
#endif
}


// Address: 0x000D4F1C
// Address: 0x000D4F1C
int RedbookFrame()
{
    LOG_INCOMPLETE_FUNCTION()

    unsigned int dwCurrentTrack;

    if (bRedbookSystem1A7770 != TRUE || iRedbookTrack == 0)
    {
        return FALSE;
    }

    dwCurrentTrack = AIL_redbook_track(iRedbookResult1A776C);
    if (dwCurrentTrack == (unsigned int)iRedbookTrack)
    {
        return TRUE;
    }

    return PlayRedbookTrack(iRedbookTrack);
}

// Address: 0x001A1DDB
int dwUnknown1A1DDB;

// Address: 0x001A1E0B
int perhaps_bConsoleActive1A1E0B;

// Address: 0x001A1E0F
int iUnknown1A1E0F;

// Address: 0x001A1E13
int iUnknown1A1E13;

// Address: 0x001A1EB7
int iUnknown1A1EB7;

// Address: 0x001A1D63
DebugQuoteFlags1A1D63 recDebugQuoteFlags1A1D63;

