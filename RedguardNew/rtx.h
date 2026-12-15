#ifndef RTX_H
#define RTX_H

#include "redguard.h"
#include "logbook.h"
#include "main.h"

#ifdef __cplusplus
extern "C" {
#endif


#define RTX_MESSAGE_COUNT 512

#define RTX_MESSAGE_LENGTH 101

#pragma pack(push, 1)

// Address: 0x001A5AD6
typedef struct RtxEntry
{
    struct RtxEntry * pNext;  // 0x00
    char bUnknown4;  // 0x04
    char bInUse;  // 0x05
    int iFrameCountdown;  // 0x06
    int iLabel;  // 0x0A
    SOUNDEFFECT *pvSoundEffect;  // 0x0E
    int16_t wSoundHandle;  // 0x12
    char * strText;  // 0x14
} RtxEntry;

#pragma pack(pop)

RECORD_SIZE_CHECK(RtxEntrySizeCheck, RtxEntry, 24, 36);


#pragma pack(push, 1)
typedef struct RtxDebugFlag
{
    struct RtxDebugFlag * pNext;  // 0x00
    char * strName;  // 0x04
    int iIndex;  // 0x08
} RtxDebugFlag;
#pragma pack(pop)

RECORD_SIZE_CHECK(RtxDebugFlagSizeCheck, RtxDebugFlag, 12, 20);

#pragma pack(push, 1)
typedef struct RtxVariableRecord
{
    char bType;  // 0x00
    char * strName;  // 0x01
    void * pvValue;  // 0x05
} RtxVariableRecord;
#pragma pack(pop)

RECORD_SIZE_CHECK(RtxVariableRecordSizeCheck, RtxVariableRecord, 9, 17);

// Address: 0x001A5B64
extern RtxDebugFlag *pvRtxDebugFlagList1A5B64;

extern int bRtxTextScreenActive1A5B4C;
extern int iRtxOverlayCountdown1A5B50;
extern int perhaps_iRtxOverlayTextOffset1A5B68;
extern int bRtxModeSwitchRunning1A5B74;

// Address: 0x001A5B78
extern int perhaps_iRtxScriptLogRunOnce1A5B78;

// Address: 0x001A5B86
extern char *strRtxScriptNameFilter1A5B86;

// Address: 0x001A460C
extern int iRtxScriptBlockNameIndex1A460C;

// Address: 0x001A4610
extern char *rgstrRtxScriptBlockNames1A4610[1];

// Address: 0x001A5B8A
extern void *pvRtxAutomaticallySelectedObjectAddress;

// Address: 0x001A5B70
extern int dwConsoleColor1A5B70;

// Address: 0x001A5AC6
extern char *strSystemRtxFilename;

// Address: 0x0008B3C8
int RtxPrintMessage(const char *strFormat, ...);

#define RTX_RESTORE_FRAME_BUDGET 0x1e000

#define RTX_RESTORE_FRAME_STEP 0x3000

// Address: 0x00088D84
void RtxRestoreMode(void);

// Address: 0x00088E5C
void RtxShowConsoleText();

// Address: 0x00088E8F
void RtxHideConsoleText();

// Address: 0x00088A32
void RtxSetPendingMode(void);

// Address: 0x00088AD6
void RtxApplyMode(void);

// Address: 0x00088BBC
int RtxRefresh(void);

// Address: 0x0008B273
void RtxPrintf(char *strFormat, ...);

// Address: 0x0008B4E4
int RtxAdvanceMessageRing(void);

// Address: 0x00089408
int CloseRtxDebugFlags(void);

// Address: 0x00089139
int FreeRtxMessages(void);

// Address: 0x00088C86
int RtxSetLogging(int bEnable);

// Address: 0x00088942
void RtxRefreshChain(void);

// Address: 0x00088979
void RtxResetEntry(RtxEntry *pvEntry);

// Address: 0x0008ADB5
void RtxRefreshConsoleLine(int iLength);

// Address: 0x0008A490
int RtxConsoleKey(void);

// Address: 0x0009187C
int RtxConsolePoke(void);

// Address: 0x000892E7
void RtxClearMessageRows(void);

// Address: 0x001A5B7C
extern char bFxLightFlag1A5B7C;

// Address: 0x001F3F40
extern void *strsRtxMessages[];

// Address: 0x001F3D40
extern unsigned char bRtxMessageNew[];

// Address: 0x001A5AFC
typedef struct RtxMessageRowColumn1A5AFC
{
    int iRow;  // 0x00
    int iColumn;  // 0x04
} RtxMessageRowColumn1A5AFC;

// Address: 0x001A5B58
extern char *ptrRtxHexValue1A5B58;

// Address: 0x001A5ACA
extern char *strRtxOpenFile;

extern int bRtxOpen1A5ACE;
extern int dwRtxUnknown1A5AD2;
extern RtxEntry *pvRtxChain1A5AD6;
extern RtxChunk *pvRtxChunkList1A5ADA;

extern int iRtxMessageIndex1A5AF0;
extern int iRtxMessageIndex1A5AF4;
extern int iRtxMessageIndex1A5AF8;

extern RtxMessageRowColumn1A5AFC recRtxMessageRowColumn1A5AFC;

extern int perhaps_bRtxKeyRead1A5B40;
extern int perhaps_iRtxVisibleRows1A5B10;
extern int perhaps_iRtxTopRow1A5B0C;
extern int perhaps_dwRtxMessageRow1A5B04;

extern int bConsoleFont1A5B08;
extern int iRtxMaxVisibleRows1A5B14;
extern char *pvConsoleTextBuffer1A5B1C;
extern int16_t wRtxUnknown1A5ADE;
extern char *pvRtxUnknown1A5B20;

extern int bConsoleOpenRequest1A5AE4;
extern int dwConsoleScreenLimit1A5AEC;
extern int perhaps_bConsoleSettingsLoaded1A5B18;
extern int dwConsoleEditColorIndex1A5B24;
extern int dwConsoleReportColorIndex1A5B28;
extern int dwConsoleScreenColorIndex1A5B2C;
extern int dwConsolePaperColorIndex1A5B30;

extern int dwConsoleErrorColor1A5B34;
extern int dwConsoleRegularColor1A5B38;

// Address: 0x001A5B3C
extern int iTextColorIndex1A5B3C;

extern int iRtxTextOffset1A5AE8;
extern int perhaps_bRtxMessagesAllocated1A5AE0;
extern int bRtxTextMode1A5B44;
extern int bRtxTextScreenShown1A5B48;

typedef void (*RTX_COMMAND_HANDLER)(char *strValue);

// Address: 0x001A5B92
typedef struct RtxCommand
{
    char *strShortName;  // 0x00
    char *strFullName;  // 0x04
    RTX_COMMAND_HANDLER pvHandler;  // 0x08
} RtxCommand;

RECORD_SIZE_CHECK(RtxCommandSizeCheck, RtxCommand, 12, 24);

// Address: 0x001A5B92
extern RtxCommand incomplete_rgRtxCommand1A5B92[];
// Address: 0x0008E603
void RtxCommandsCommand(char *strValue);

// Address: 0x0008E65C
void RtxGetCommand(char *strValue);

// Address: 0x0008EADE
void RtxSetCommand(char *strValue);

// Address: 0x0008ECF4
void RtxGetFlagCommand(char *strValue);

// Address: 0x0008EE87
void RtxSetFlagCommand(char *strValue);

// Address: 0x0008F31C
void RtxConsoleCommand(char *strValue);

// Address: 0x0008F011
void RtxPrintCommand(char *strValue);

// Address: 0x0008FB62
void RtxObjectCommand(char *strValue);

// Address: 0x00091E9C
void RtxRecoverCommand(char *strValue);

// Address: 0x00091EF9
void RtxBreakCommand(char *strValue);

// Address: 0x00091F42
void RtxLoadCommand(char *strValue);

// Address: 0x00091AD3
void RtxPokeCommand(char *strValue);

// Address: 0x00092034
void RtxLogPlayerCommand(char *strValue);

// Address: 0x00092152
void RtxLogMonitorCommand(char *strValue);

// Address: 0x0009233F
void RtxSetMarkerCommand(char *strValue);

// Address: 0x000923C5
void RtxGetMarkerCommand(char *strValue);

// Address: 0x000924C6
void RtxSetNetMarkCommand(char *strValue);

// Address: 0x0009256C
void RtxGetNetMarkCommand(char *strValue);

// Address: 0x00092612
void RtxOpenPutNodeCommand(char *strValue);

// Address: 0x000926B0
void RtxSavePutNodeCommand(char *strValue);

// Address: 0x0009266A
void RtxClosePutNodeCommand(char *strValue);

// Address: 0x00092763
void RtxRopeCommand(char *strValue);

// Address: 0x0009308E
void RtxRestartCommand(char *strValue);

// Address: 0x0009576E
void RtxTestCommand(char *strValue);

// Address: 0x00095DFB
void RtxTest2Command(char *strValue);

// Address: 0x00095A9C
void RtxTest3Command(char *strValue);

// Address: 0x000931AB
void RtxItemCommand(char *strValue);

// Address: 0x0009244B
void RtxGetMapMarkerCommand(char *strValue);

// Address: 0x00095EDE
void RtxPlayerDistCommand(char *strValue);

// Address: 0x00095F94
void RtxCameraDistCommand(char *strValue);

// Address: 0x0009604A
void RtxWalkCommand(char *strValue);

// Address: 0x00096222
void RtxRenderCommand(char *strValue);

// Address: 0x00097071
void RtxNodeCommand(char *strValue);

// Address: 0x00092CBF
void RtxSceneCommand(char *strValue);

// Address: 0x00097BE9
void RtxScriptCommand(char *strValue);

// Address: 0x00093B0E
void RtxFxLightFlagCommand(char *strValue);

// Address: 0x000939B2
void RtxFxSaveLightsCommand(char *strValue);

// Address: 0x00093D0F
void RtxFxTextureListCommand(char *strValue);

// Address: 0x00093E4D
void RtxFxShowTextureCommand(char *strValue);

// Address: 0x0009403F
void RtxFxGoLightCommand(char *strValue);

// Address: 0x00094281
void PickLightUnderMouse();

// Address: 0x000943D9
void RtxFxSelectCommand(char *strValue);

// Address: 0x00094430
void RtxFxEditRedCommand(char *strValue);

// Address: 0x000944F2
void RtxFxEditGreenCommand(char *strValue);

// Address: 0x000945B4
void RtxFxEditBlueCommand(char *strValue);

// Address: 0x00094676
void RtxFxEditRadiusCommand(char *strValue);

// Address: 0x00094725
void RtxFxSunAngleCommand(char *strValue);

// Address: 0x000947C0
void RtxFxSunSkewCommand(char *strValue);

// Address: 0x0009485B
void RtxFxSunScaleCommand(char *strValue);

// Address: 0x000948F2
void RtxFxSunRedCommand(char *strValue);

// Address: 0x00094997
void RtxFxSunGreenCommand(char *strValue);

// Address: 0x00094A3C
void RtxFxSunBlueCommand(char *strValue);

// Address: 0x00094AE1
void RtxFxSunBrightnessCommand(char *strValue);

// Address: 0x00094B62
void RtxFxSunImageRedCommand(char *strValue);

// Address: 0x00094C07
void RtxFxSunImageGreenCommand(char *strValue);

// Address: 0x00094CAC
void RtxFxSunImageBlueCommand(char *strValue);

// Address: 0x00094D51
void RtxFxSkyScaleCommand(char *strValue);

// Address: 0x00094DD6
void RtxFxSkyLevelCommand(char *strValue);

// Address: 0x00094E66
void RtxFxSkySpeedCommand(char *strValue);

// Address: 0x00094EFD
void RtxFxFogRedCommand(char *strValue);

// Address: 0x00094FA2
void RtxFxFogGreenCommand(char *strValue);

// Address: 0x00095047
void RtxFxFogBlueCommand(char *strValue);

// Address: 0x000950EC
void RtxFxAmbientRedCommand(char *strValue);

// Address: 0x00095193
void RtxFxAmbientGreenCommand(char *strValue);

// Address: 0x0009523A
void RtxFxAmbientBlueCommand(char *strValue);

// Address: 0x000952E1
void RtxFxWaveAmpCommand(char *strValue);

// Address: 0x00095360
void RtxFxWaveSpeedCommand(char *strValue);

// Address: 0x000953DF
void RtxFxWaveFreqCommand(char *strValue);

// Address: 0x0009545E
void RtxFxLightMoveCommand(char *strValue);

// Address: 0x000954C6
void RtxFxIncStepCommand(char *strValue);

// Address: 0x0009552E
void RtxFxManualXCommand(char *strValue);

// Address: 0x000955BE
void RtxFxManualYCommand(char *strValue);

// Address: 0x0009564E
void RtxFxManualZCommand(char *strValue);

// Address: 0x000956DE
void RtxFxScriptNameCommand(char *strValue);

// Address: 0x00092FEB
void RtxPvoTreeInfoCommand(char *strValue);

// Address: 0x00092EB9
void RtxPvoOnOffCommand(char *strValue);

// Address: 0x00092F1A
void RtxPvoPatchSaveCommand(char *strValue);

// Address: 0x00092F80
void RtxPvoTreeReloadCommand(char *strValue);

// Address: 0x00097DD0
void RtxDelayCommand(char *strValue);


// Address: 0x000C1038
const char *SelectString(int bCondition, const char *strTrue, const char *strFalse);

// Address: 0x0008B5D0
void RtxShowCommand(char *strValue);

// Address: 0x000915CF
void RtxHexCommand(char *strValue);

// Address: 0x00092CEF
void RtxPvoAddPatchCommand(char *strValue);

// Address: 0x00092DDD
void RtxPvoDeletePatchCommand(char *strValue);

// Address: 0x00086F82
void OpenRtx(char *strFileName);

// Address: 0x00087076
void CloseRtx();

// Address: 0x00087368
RtxEntry *GetRtx(int iLabel);

// Address: 0x00087727
RtxEntry *GetRtxEntryWithSound(int iLabel);

// Address: 0x0008713F
int FindRtxChunk(char *strLabel, FILE *file);

// Address: 0x00087881
SOUNDEFFECT *OpenRtxSample(FILE *file, int iFidelity);

// Address: 0x00091BB9
intptr_t EvaluateValue(char *strValue);

// Address: 0x00043ED6
int EvaluateHexValue(char *strValue);

// Address: 0x00043E5D
int EvaluateBinaryValue(char *strValue);

// Address: 0x00043F88
int EvaluateQuotedString(char *strValue);

// Address: 0x00088F70
void OpenConsoleSystem(void);

// Address: 0x00089195
int LoadConsolePreferences(void);

// Address: 0x00088EED
void SaveStandardConsoleSettings(void);

// Address: 0x00089332
int LoadDebugFlags(void);


#ifdef __cplusplus
}
#endif

#endif
// Address: 0x00087231
struct RtxEntry *UpdateRtxChain87231();

// Address: 0x00087271
void UpdateRtxEntry87271(struct RtxEntry *pvRtx);

