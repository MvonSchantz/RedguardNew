#ifndef MAIN_H
#define MAIN_H

#include "system.h"

#include "control.h"
#include "keyboard.h"

#include "mss.h"

// Address: 0x002057E0
#pragma pack(push, 1)
typedef struct PcCapsStructure
{
    int iCpuType;  // 0x00
    int iStandardSpeedMhz;  // 0x04
    int iMeasuredSpeedMhz;  // 0x08
    unsigned char bMathCoprocessor;  // 0x0C
    unsigned char bBiosCoprocessor;  // 0x0D
    int dwDpmiLinearBlockBase;  // 0x0E
    int dwDpmiLinearGranularity;  // 0x12
    int dwDpmiUsableFreeBytes;  // 0x16
    unsigned char bOperatingSystemType;  // 0x1A
    unsigned short wDosVersion;  // 0x1B
    unsigned char bDpmiPresent;  // 0x1D
    unsigned char bDpmiMajorVersion;  // 0x1E
    unsigned char bDpmiMinorVersion;  // 0x1F
    unsigned char bCountryCode;  // 0x20
    unsigned char rgReserved2[2];  // 0x21
    unsigned char bVerifyStatusDrive80;  // 0x23
    unsigned char bVerifyStatusDrive81;  // 0x24
    unsigned char rgReserved3;  // 0x25
    unsigned char bFloppyDrivePresent;  // 0x26
    unsigned char bTwoFloppyDrives;  // 0x27
    unsigned char rgDrivePresent[23];  // 0x28
    unsigned char bCurrentDrive;  // 0x3F
    char strCurrentDirectory[144];  // 0x40
    unsigned char bFixedDriveCount;  // 0xD0
    unsigned char bFloppyPresentCount;  // 0xD1
    unsigned char bNoPs2Mouse;  // 0xD2
    unsigned char bSvgaType;  // 0xD3
    unsigned char bSerialPortCount;  // 0xD4
    unsigned char bJoystickPresent;  // 0xD5
    unsigned char bJoystickState;  // 0xD6
    unsigned char bFloppyDriveCount;  // 0xD7
    unsigned char bDateDay;  // 0xD8
    unsigned char bDateMonth;  // 0xD9
    unsigned short wDateYear;  // 0xDA
    unsigned char bDateWeekday;  // 0xDC
    unsigned char bTimeSecond;  // 0xDD
    unsigned char bTimeMinute;  // 0xDE
    unsigned char bTimeHour;  // 0xDF
    unsigned char bCapsLockFlag;  // 0xE0, 0x40
    unsigned char bNumLockFlag;  // 0xE1, 0x20
    unsigned char bScrollLockFlag;  // 0xE2, 0x10
    unsigned char bMouseDriverPresent;  // 0xE3
    unsigned char bMouseDriverPresentAgain;  // 0xE4
    int dwInt9Offset;  // 0xE5
    unsigned short wInt9Segment;  // 0xE9
    int dwInt8Offset;  // 0xEB
    unsigned short wInt8Segment;  // 0xEF
    unsigned short rgwRealModeVectors[5];  // 0xF1
    unsigned char bNetworkRedirectorPresent;  // 0xFB
    char strCpuReport[64];  // 0xFC
    char strSvgaReport[64];  // 0x13C
    char strOperatingSystem[64];  // 0x17C
} PcCapsStructure;
#pragma pack(pop)

#pragma pack(push, 1)
typedef struct SOUNDEFFECT
{
    int Format;  // 0x00
    int Flags;  // 0x04
    int Rate;  // 0x08
    unsigned char Volume;  // 0x0C
    signed char LoopCount;  // 0x0D
    int LoopStart;  // 0x0E
    int LoopEnd;  // 0x12
    int Length;  // 0x16
    char *pvData;  // 0x1A
    int LengthMs;  // 0x1E
} SOUNDEFFECT;
#pragma pack(pop)
RECORD_SIZE_CHECK(SoundEffectRecordSizeCheck, SOUNDEFFECT, 0x22, 0x26);

#ifdef __cplusplus
extern "C" {
#endif


#define MAIN_STATE_LOAD_LAST_GAME 5000
#define MAIN_STATE_EXIT 5001
#define MAIN_STATE_MAIN_MENU 5002
#define MAIN_STATE_START 6000
#define MAIN_STATE_WALK_MAP 6001
#define MAIN_STATE_LOAD_SAVED_GAME 6002

// Address: 0x00023A91
int HandleDebugSoftwareInterrupt(void);

// Address: 0x00023D7C
int ShowCommandLineHelp(void);

// Address: 0x0002335D
int GetLimitedRandomNumber(int iLimit);

// Address: 0x00023483
TextStateRecord *ReportMachine(void);

// Address: 0x0002362A
TextStateRecord *ShowLoadingMessage(char *strMessage);

// Address: 0x000235F8
void FreeWalkMapChain(void);

// Address: 0x00022B19
int HandleSoundSystemError(int iErrorNumber);

// Address: 0x00020BAA
int SysStart(void);

// Address: 0x001A1E6F
typedef struct SystemExitState1A1E6F
{
    int iStage;  // 0x00
    int iCounter;  // 0x04
} SystemExitState1A1E6F;

extern SystemExitState1A1E6F recSystemExitState1A1E6F;

// Address: 0x001A1D4B
extern int iDebugConsoleError;

// Address: 0x001A1D53
extern int iDebugAttemptRecover;

// Address: 0x001A1D57
extern int iDebugSoftwareInterrupt;

// Address: 0x001A1D5B
extern int iDebugSoftwareBreak;

// Address: 0x001A1D10
extern BitmapEntry *perhaps_pvChain1A1D10;

// Address: 0x001A1D16
extern int iUnknown1A1D16;

#define KEY_STATE_SCAN_COUNT 140

// Address: 0x002055C0
#pragma pack(push, 1)
typedef struct KeyboardData2055C0
{
    short rgKeyState[KEY_STATE_COUNT];  // 0x000
    int16_t wUnknown0FE;  // 0x0FE
    InputState2056C0 recInputState;  // 0x100
} KeyboardData2055C0;
#pragma pack(pop)

RECORD_SIZE_CHECK(KeyboardData2055C0SizeCheck, KeyboardData2055C0, 0x130, 0x130);

extern KeyboardData2055C0 recKeyboardData2055C0;

#define DEBUG_INTERRUPT_REQUEST_KEY_INDEX 88

extern int iAsmStructureSize;
extern int iCStructureSize;

// Address: 0x001A1D3F
extern int iSystemFidelity;

// Address: 0x001A1D43
extern int perhaps_iCameraAngleBankMode1A1D43;

// Address: 0x001A1D93
extern int iSystemSound;

// Address: 0x001A1DA3
extern int iSystemStartFade;

// Address: 0x001A1DF3
extern int iDebugFinalVersion;

// Address: 0x001A1DB3
extern int iObjsCommandLineParameter;

// Address: 0x001A1D27
extern int bWalkCommandLineParameter;

// Address: 0x001A1D2B
extern int iRecoverCommandLineParameter;

extern int iStartWorldNumber;
extern int iStartMarkerNumber;

// Address: 0x001A1E3B
extern int bDebugTestMaps;

// Address: 0x001A1E6B
extern int perhaps_TestMapCycleCount1A1E6B;

// Address: 0x001A1D6B
extern int iSystemDisableText;

// Address: 0x001A1D6F
extern int iSystemDisableDebugText;

// Address: 0x001A1D08
extern BitmapEntry *pvStartupBitmap1A1D08;

// Address: 0x001A1EBF
extern char *strsCommandLineSwitchTable[];

// Address: 0x001A1F87
extern char *strsCommandLineDescriptionTable[];

#define VERSION_NUMBER_SIZE 0x80

// Address: 0x001A1D0C
extern char *strVersionComments;

// Address: 0x00173CB2
extern char strVersionNumber[VERSION_NUMBER_SIZE];

// Address: 0x00173C30
extern char strLastVersionNumber[VERSION_NUMBER_SIZE];

// Address: 0x00023715
void WriteVersionComments(void);

// Address: 0x00022F89
int incomplete_HandleHardError(unsigned int uDeviceError, unsigned int uErrorCode, unsigned int *puDeviceHeader);

#define KEYBOARD_SETTLE_DELAY 100

// Address: 0x00020DCD
void ResetKeyboardShiftFlags(void);

// Address: 0x001A1D1A
typedef struct SystemLoadFlags1A1D1A
{
    unsigned char cStaticsLoad;  // 0x00
    unsigned char cFlatsLoad;  // 0x01
    unsigned char cObjectsLoad;  // 0x02
    unsigned char cLightsLoad;  // 0x03
    unsigned char cRopesLoad;  // 0x04
} SystemLoadFlags1A1D1A;

extern SystemLoadFlags1A1D1A recSystemLoadFlags1A1D1A;
extern int iSystemFloatingPointPhysics;  // Address: 0x001A1D2F
extern int iDebugMemoryManager;  // Address: 0x001A1D33
extern int iDebugDisplayMasters;  // Address: 0x001A1D37
extern int iDebugDisplaySlaves;  // Address: 0x001A1D3B
extern int iScreenLinearInterlace;  // Address: 0x001A1D47
extern int iDebugDisplayEdges;  // Address: 0x001A1D4F
extern int iScreenUseUvbLib;  // Address: 0x001A1D5F
extern int iDebugIgnoreErrors;  // Address: 0x001A1D73
extern int iDebugMapLog;  // Address: 0x001A1D7B
extern int iCyrusPolyPushUnits;  // Address: 0x001A1D7F
extern int iDebugDisableFamily;  // Address: 0x001A1D83
extern int iDebugDisableSlaves;  // Address: 0x001A1D87
extern int iDebugDisableMasterSlaves;  // Address: 0x001A1D8B
extern int iDebugFamilyLog;  // Address: 0x001A1D8F
extern int i3DManagerCacheObjects;  // Address: 0x001A1D97
extern int iDebugScriptLog;  // Address: 0x001A1D9B
extern int iDebugShowManager;  // Address: 0x001A1D9F
extern int iCyrusAutoGrab;  // Address: 0x001A1DA7
extern int iDebugDisplayNodeMap;  // Address: 0x001A1DAB
extern int iDebugObjectSystemLog;  // Address: 0x001A1DB7
extern int iDebugConvertStaticAngles;  // Address: 0x001A1DBB
extern int iSystemMaxActiveObjects;  // Address: 0x001A1DBF
extern int iSystemMaxEffects;  // Address: 0x001A1DC3
extern int iDebugDefChecksum;  // Address: 0x001A1DC7
extern int iCheckFacesCommandLineParameter;  // Address: 0x001A1DCB
extern int iUnknown1A1DCF;  // Address: 0x001A1DCF
extern int iDebugRenderLog;  // Address: 0x001A1DDF
extern int iGameSwimDepth;  // Address: 0x001A1DD3
extern int iGameRtxPickupOverrideTime;  // Address: 0x001A1DD7
extern int iGamePlayerDeadTime;  // Address: 0x001A1DE3
extern int iGamePlayerFallDeadTime;  // Address: 0x001A1DE7
extern int iSystemMaxRemapObjects;  // Address: 0x001A1DEB
extern int iDebugDisplayNodes;  // Address: 0x001A1DEF
extern int iDebugDisplayMarkers;  // Address: 0x001A1DF7
extern int i3DManagerInViewEnabled;  // Address: 0x001A1E03
extern int iSystemPreValidate;  // Address: 0x001A1E07
extern int iSystemMaxParticles;  // Address: 0x001A1E1B
extern int iSystemDisableEffects;  // Address: 0x001A1E1F
extern int iGameLineupDistance;  // Address: 0x001A1E23
extern int perhaps_dwFreeCameraMode1A1E27;  // Address: 0x001A1E27
extern int iMiscNodeTimer;  // Address: 0x001A1E2B
extern int iNomCommandLineParameterIsNotZero;  // Address: 0x001A1E33
extern int iDebugDisplayPlayerNode1A1E37;  // Address: 0x001A1E37
extern int iOldLgtCommandLineParameter;  // Address: 0x001A1E3F
extern int iF3DCommandLineParameterIsZero;  // Address: 0x001A1E43
extern int bStaticRenderActive1A1E47;  // Address: 0x001A1E47
extern int iDebugDisplayMonitorNodeMarkers;  // Address: 0x001A1E4B
extern int iDebugDisplayMonitorNodeLogs;  // Address: 0x001A1E4F
extern int iGameDialogRadius;  // Address: 0x001A1E57
extern int perhaps_iEdgeBuildDebugMarker1A1E5B;  // Address: 0x001A1E5B
extern int iDebugMemoryMonitor;  // Address: 0x001A1E5F
extern int iGameCombatSphereScale;  // Address: 0x001A1E63
extern int iTrackCommandLineParameterIsNotZero;  // Address: 0x001A1E67
extern int iNoraiCommandLineParameterIsNotZero;  // Address: 0x001A1DAF
extern int iDebugTaskDebug;  // Address: 0x00160021

// Address: 0x00049712
void LockoutPlayer(void *pvPlayerObjectArgument, short iFlags);

// Address: 0x0004977A
int16_t GetPlayerLockoutFlag();

// Address: 0x00077AFD
int RefreshPlayer(void);

// Address: 0x000C94A0
void StopAllSoundHandles(void);


// Address: 0x000C9A18
void SetSoundCallback(int (*pfnCallback)(int iErrorNumber));

// Address: 0x000C84C0
void InitializeSoundCard(void);

// Address: 0x000C87B0
void OpenSoundEffects(char *strFileName, int iFidelity);

// Address: 0x000C8708
void FreeSoundEffects(void);

// Address: 0x000D4F64
int StopSound(void);

// Address: 0x000C9A20
char *GetSoundLibraryVersionString(void);

// Address: 0x000D4D40
int SetRedbookVolume(int iVolume);

// Address: 0x000D4CF0
int GetRedbookTrack(void);

// Address: 0x001A7774
extern int iRedbookTrack;

// Address: 0x000D4D84
int PlayRedbookTrack(int iTrack);

// Address: 0x000D4FA8
int PauseRedbook(void);

// Address: 0x000D4FEC
int ResumeRedbook(void);

// Address: 0x0004715D
intptr_t flatsound(intptr_t pvStampOwner, int iEffectNumber, int iVolumeOffset, int iRateOffset);

// Address: 0x000C8EF0
int GetSoundEffectHandle(int iEffectNumber, int iRateOffset, int iVolumeOffset, int iPan);

#define SOUND_HANDLE_COUNT 16
#define SOUND_HANDLE_LAST_INDEX 16
#define SOUND_HANDLE_USER_DATA_MASK 7
#define SOUND_HANDLE_USER_DATA_COUNT 8
#define SOUND_HANDLE_RESET_USER_DATA_COUNT 7

// Address: 0x000C9438
int SetSampleHandleUserData(int iHandle, int iUserDataIndex, intptr_t iValue);

// Address: 0x000C946C
int GetSampleHandleUserData(int iHandle, int iUserDataIndex);

// Address: 0x000C8778
void StopSoundEffect(SOUNDEFFECT *pEffect);

// Address: 0x000C9160
int GetSoundStatus(int iHandle);

// Address: 0x000C93A0
int StopSoundHandle(int iHandle);

#define SOUND_EFFECT_MIN_RATE 512
#define SOUND_EFFECT_MAX_RATE 44000
#define SOUND_VOLUME_MAX 127
#define SOUND_EFFECT_LOOP_FOREVER -1
#define SOUND_EFFECT_CENTER_PAN 64

// Address: 0x000C91F8
int StartSoundEffect(SOUNDEFFECT *pEffect, int iRateOffset, int iVolumeOffset, int iPan);

// Address: 0x000C9A10
int SetFirstSoundEffectHandle(int iIndex);

// Address: 0x000301B6
#define SOUND_EFFECT_SEARCH_START_INDEX 6

// Address: 0x000C90C0
void SetSamplePan(int iHandle, int iPan);

// Address: 0x000C910C
void SetSampleVolume(int iHandle, int iVolume);

// Address: 0x00046DAB
int GetSoundPan(int *piPosition);

// Address: 0x00046E5D
intptr_t sound(ObjectRecord *pvObject, int iEffectNumber, int iVolumeBase, int iRateOffset);

// Address: 0x00046F0A
intptr_t ambientsound(ObjectRecord *pvObject, int iEffectNumber, int iVolumeBase, int iRateOffset);

// Address: 0x00047021
intptr_t ambientrtx(ObjectRecord *pvObject, int iLabel, int iVolumeBase);

// Address: 0x00047864
int GetSoundVolume(int *piPosition, int iVolumeBase);

// Address: 0x000C91A4
int CountReadySampleHandles(void);

// Address: 0x000CA388
int TestRiffFile(char *strFileName);

// Address: 0x000CA90C
int TestRiffFiles(char *strFileSpec, char *strChunkName);

// Address: 0x000D83F4
PcCapsStructure* GetPcCapsStructure(PcCapsStructure* strBlock);

// Address: 0x000D8418
PcCapsStructure* BuildPcCapsStructure(PcCapsStructure* strBlock, int iAllocationFlags);

// Address: 0x002057E0
extern PcCapsStructure gsPcCapsStructure;

// Address: 0x000EF860
void InstallHardErrorHandler(int (*pfnHandler)(unsigned int uDeviceError, unsigned int uErrorCode, unsigned int *puDeviceHeader));

// Address: 0x000EF8C8
void RestoreHardErrorHandler(void);

// Address: 0x000EFAA0
int IsDriveReady(int iDrive);

// Address: 0x000EFCF0
int GetFreeSpaceOnDrive(int iDrive);

// Address: 0x001A854C
extern int bHardErrorHandlerInstalled;

// Address: 0x00331AC0
#pragma pack(push,1)
typedef struct SavedHardErrorVector331AC0
{
    uintptr_t ptrOffset;  // 0x00
    unsigned short wSegment;  // 0x04
} SavedHardErrorVector331AC0;
#pragma pack(pop)

extern SavedHardErrorVector331AC0 recSavedHardErrorVector331AC0;

// Address: 0x001A8550
extern int dwHardErrorFlag1A8550;

// Address: 0x001A76C0
extern char *strSoundLibraryVersion;

// Address: 0x00205144
extern HDIGDRIVER dwSoundFlag205144;

// Address: 0x001A76CC
extern int iFastSound1A76CC;

// Address: 0x001A7770
extern int bRedbookSystem1A7770;

// Address: 0x001A776C
extern HREDBOOK iRedbookResult1A776C;

// Address: 0x001A76BC
extern int (*pfnSoundSystemCallback1A76BC)(int iErrorNumber);

// Address: 0x001A76A8
extern int bSoundSystemStarted1A76A8;

// Address: 0x001A76AC
extern int bNoMidi1A76AC;

// Address: 0x001A76B0
extern SOUNDEFFECT **rgpSoundEffects1A76B0;

// Address: 0x001A76B4
extern int iSoundEffectCount1A76B4;

// Address: 0x001A76C4
extern int iSoundVoiceCount1A76C4;

// Address: 0x001A76C8
extern int iFirstSoundEffectHandle1A76C8;

// Address: 0x00205104
extern HSAMPLE rgSampleHandles205104[16];

// Address: 0x00205148
extern HMDIDRIVER dwMdiDriver205148;

// Address: 0x001BB3BC
extern int bStartupFlag1BB3BC;

// Address: 0x00201FB8
extern unsigned char rgbStartupPalette201FB8[768];

// Address: 0x001A204F
extern int iHardErrorRetryCount1A204F;


// Address: 0x001A3920
typedef struct SystemSoundDistance1A3920
{
    int iSoundRadius;  // 0x00
    int iSoundDivisor;  // 0x04
} SystemSoundDistance1A3920;

extern SystemSoundDistance1A3920 recSystemSoundDistance1A3920;

extern int iSystemSoundDinstanceC;  // Address: 0x001DD8D4
extern int iSystemSoundDinstanceD;  // Address: 0x001DD8C0

extern int iSystemVolume;  // Address: 0x001A76B8
extern int bFinalVersion1A79B4;  // Address: 0x001A79B4
// Address: 0x001A7CAC
typedef struct SystemDisableChecks1A7CAC
{
    int iDriveCheck;  // 0x00
    int iCpuCheck;  // 0x04
    int iSvgaCheck;  // 0x08
} SystemDisableChecks1A7CAC;

extern SystemDisableChecks1A7CAC recSystemDisableChecks1A7CAC;
extern int b3DfxFlag1A82C8;  // Address: 0x001A82C8
extern int iSystemArchiveFileFirst;  // Address: 0x001A82CC

// Address: 0x000C85F4
int CloseSoundSystem(void);

// Address: 0x000D4C64
void CloseRedbookAudioSystem(void);

// Address: 0x000D8DB4
int UnlockWindows(void);

void SetDosVideoMode(int iMode);

// Address: 0x003F0190
void SetVgaPaletteBlack(void);

// Address: 0x003F0544
void SetVgaBorderColour(int iColour);

extern FILE fSomeFilePerhapsTheLog;

// Address: 0x001A1DDB
extern int dwUnknown1A1DDB;

// Address: 0x001A1E0B
extern int perhaps_bConsoleActive1A1E0B;

// Address: 0x001A1E0F
extern int iUnknown1A1E0F;

// Address: 0x001A1E13
extern int iUnknown1A1E13;

// Address: 0x001A1EB7
extern int iUnknown1A1EB7;

// Address: 0x001A1D63
typedef struct DebugQuoteFlags1A1D63
{
    int iPlayerFlags;  // 0x00
    int iObjectFlags;  // 0x04
} DebugQuoteFlags1A1D63;

// Address: 0x001A1D63
extern DebugQuoteFlags1A1D63 recDebugQuoteFlags1A1D63;

#ifdef __cplusplus
}
#endif

#endif

// Address: 0x000D4F1C
int RedbookFrame();

