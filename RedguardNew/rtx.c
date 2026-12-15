
#include "redguard.h"
#include "andyvid.h"
#include "bsfile5.h"
#include "cheats.h"
#include "console.h"
#include "keyboard.h"
#include "main.h"
#include "memory.h"
#include "parse.h"
#include "rtx.h"

#include "3dobjman.h"
#include "camera.h"
#include "candle.h"
#include "collide.h"
#include "compass.h"
#include "control.h"
#include "debug.h"
#include "disk.h"
#include "fileio.h"
#include "flags.h"
#include "fxlights.h"
#include "fxtex.h"
#include "heapman.h"
#include "ini.h"
#include "item.h"
#include "log.h"
#include "logbook.h"
#include "mnuinv.h"
#include "mnumain.h"
#include "mprintf.h"
#include "node.h"
#include "nodegen.h"
#include "nodeput.h"
#include "physics.h"
#include "player.h"
#include "pvolist.h"
#include "rai.h"
#include "rope.h"
#include "savegame.h"
#include "script.h"
#include "session.h"
#include "smacker.h"
#include "sky.h"
#include "speed.h"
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

#include "3dfx.h"

#include "3dlib.h"
#include "anchor.h"
#include "animate.h"
#include "combat.h"
#include "credits.h"
#include "library.h"
#include "map.h"
#include "mapfam.h"
#include "mouse.h"
#include "obj_sys.h"
#include "object.h"
#include "obtask.h"
#include "rain.h"
#include "rope.h"
#include "saveobj.h"
#include "vector.h"

#include <glide.h>

#define RTX_FORMAT_BUFFER_LENGTH 0x400

#define RTX_TEXT_SCREEN_FRAMES 24

#define RTX_TEXTURE_QUAD_DEPTH 255.0f

#define CONSOLE_TEXT_RESOLUTION 640
#define CONSOLE_TEXT_MARGIN 8
#define CONSOLE_TEXT_COLUMN_ORIGIN 24
#define CONSOLE_CURSOR_OFFSET 4
#define CONSOLE_CURSOR_CHARACTER '|'
#define CONSOLE_ESCAPE_CHARACTER '|'
#define CONSOLE_SPACE_CHARACTER 32
#define CONSOLE_NO_CURSOR (-99)

#define CONSOLE_SCREEN_LIMIT_MAX 300

#define RTX_PRINT_PORT_COUNT 8

#define RTX_FORMAT_INDENT_WIDTH 18

#define CONSOLE_TEXT_COLOR_FLAG 1

static int RtxConsoleTextHeight(void);
static int RtxPrintConsoleText(int iX, int iY, const char *strFormat, ...);
static int RtxPrintConsoleLine(int iX, int iY, int iCharacterIndex, int iColorFlag, int iUnused, const char *strFormat, ...);
static int RtxUpdateRows(void);
static int RtxRefreshOverlay(void);

static int ShowObjectRecord(struct ObjectRecord *pvObject);  // Address: 0x00091404
static void RtxPrintScriptStatements(struct ObjectRecord *pvObject, char *pScript);  // Address: 0x00092270
static void LogObjectRecord(struct ObjectRecord *pvObject, char *strFileName);  // Address: 0x000914E1
static int ComputeRecordChecksum(unsigned char *pvRecord, unsigned int iSize);  // Address: 0x00095E73
static int ShowRopeRecord(struct RopeRecord *pvRope);  // Address: 0x00092C22
static int ShowMarkerReport(void);  // Address: 0x00096166
static char *FormatByteSize(unsigned int dwSize);  // Address: 0x0009637A
static int PrintNodeRoutes(struct NodeMapRecord *pvNodeMap, int iNodeIndex);  // Address: 0x000978C9
static int LogNodeRecord(int iMapId, int iNodeIndex, char *strFileName);  // Address: 0x00097A07
static int ShowCombatRecord(struct ObjectRecord *pvObject);  // Address: 0x000963FF
static int ShowSizeReport(struct ObjectRecord *pvObject);  // Address: 0x00096A6A

static char *RtxPrintFormattedLineToFile(FILE *file, char *strFormat, ...);  // Address: 0x0008FA9A
static int PrintTextToPrinter(char *strText, int iPort);  // Address: 0x0008F18F
static int FindAvailablePrinter();  // Address: 0x0008F231
static int ReadPrinterStatus(int iPort);  // Address: 0x0008F299

#define RTX_NAME_BUFFER_LENGTH 0x82
#define RTX_OPEN_FILE_CLEAR_LENGTH 0x80

#define RTX_ENTRY_COUNT 20

int iRtxScriptBlockNameIndex1A460C;
char *rgstrRtxScriptBlockNames1A4610[1];

// Address: 0x001A5AC6
static char strsSystemRtxFilenameBuffer[RTX_NAME_BUFFER_LENGTH];
char *strSystemRtxFilename = strsSystemRtxFilenameBuffer;

// Address: 0x001A5ACA
static char strsRtxOpenFileBuffer[RTX_NAME_BUFFER_LENGTH];
char *strRtxOpenFile = strsRtxOpenFileBuffer;

// Address: 0x0018870C
static char strsRtxUnknownBuffer1A5B20[RTX_NAME_BUFFER_LENGTH];

// Address: 0x0018C433
static char strsRtxObjectCommandText18C433[130];

int bRtxOpen1A5ACE;
int dwRtxUnknown1A5AD2;
RtxEntry *pvRtxChain1A5AD6;
RtxChunk *pvRtxChunkList1A5ADA;
int16_t wRtxUnknown1A5ADE;

int bConsoleOpenRequest1A5AE4 = TRUE;
int dwConsoleScreenLimit1A5AEC;
int perhaps_bConsoleSettingsLoaded1A5B18;
int dwConsoleEditColorIndex1A5B24 = 14;
int dwConsoleReportColorIndex1A5B28 = 6;
int dwConsoleScreenColorIndex1A5B2C = 1;
int dwConsolePaperColorIndex1A5B30 = 6;

// Address: 0x001A5B1C
char *pvConsoleTextBuffer1A5B1C = (char *)rgbShadowPalette201DB8;

// Address: 0x001A5B20
char *pvRtxUnknown1A5B20 = strsRtxUnknownBuffer1A5B20;

int dwConsoleErrorColor1A5B34;
int dwConsoleRegularColor1A5B38 = 1;

// Address: 0x001A5B3C
int iTextColorIndex1A5B3C = 2;

int bConsoleFont1A5B08;
int iRtxMaxVisibleRows1A5B14;
int perhaps_iRtxTopRow1A5B0C;
int perhaps_iRtxVisibleRows1A5B10;
int perhaps_dwRtxMessageRow1A5B04;
int perhaps_bRtxKeyRead1A5B40;

int iRtxTextOffset1A5AE8 = 0x1e000;
int perhaps_bRtxMessagesAllocated1A5AE0;
int bRtxTextMode1A5B44;
int bRtxTextScreenShown1A5B48;

int iRtxMessageIndex1A5AF0;
int iRtxMessageIndex1A5AF4;
int iRtxMessageIndex1A5AF8;
RtxMessageRowColumn1A5AFC recRtxMessageRowColumn1A5AFC;

// Address: 0x001A5B4C
int bRtxTextScreenActive1A5B4C;

// Address: 0x001A5B50
int iRtxOverlayCountdown1A5B50;

// Address: 0x001A5B68
int perhaps_iRtxOverlayTextOffset1A5B68;

// Address: 0x001A5B74
int bRtxModeSwitchRunning1A5B74;

// Address: 0x001A5B78
int perhaps_iRtxScriptLogRunOnce1A5B78;

// Address: 0x001A5B86
char *strRtxScriptNameFilter1A5B86 = (char *)"";

// Address: 0x001A5B58
char *ptrRtxHexValue1A5B58;

// Address: 0x001A5B5C
static char *ptrRtxLastHexAddress1A5B5C;

// Address: 0x00189503
static char rgstrRtxEvalBuffer[130];

// Address: 0x001A6179
static char *strRtxEvalBuffer1A6179 = rgstrRtxEvalBuffer;

// Address: 0x0018D430
#define RTX_HEX_LINE_LENGTH 0x82

#define RTX_HEX_LINE_CLEAR_LENGTH 0x80

#define RTX_POKE_PREFIX_LENGTH 7
#define RTX_POKE_ADDRESS_LENGTH 8
#define RTX_POKE_ADDRESS_FIELD_LENGTH 10
#define RTX_POKE_BYTE_DIGITS_LENGTH 2
#define RTX_POKE_BYTE_FIELD_LENGTH 3

// Address: 0x0018D430
static char strRtxHexLine18D430[RTX_HEX_LINE_LENGTH];

// Address: 0x0018BC37
static char rgstrRtxVariablePattern18BC37[RTX_HEX_LINE_LENGTH];

// Address: 0x0018BD2A
static char rgstrRtxFlagTypeText18BD2A[RTX_HEX_LINE_LENGTH];

// Address: 0x0018BE2D
static char rgstrRtxFlagPattern18BE2D[RTX_HEX_LINE_LENGTH];

// Address: 0x0018F70E
static char rgstrRtxTestSavedReport18F70E[RTX_HEX_LINE_LENGTH];

// Address: 0x0018F8E3
static char rgstrRtxTest3SavedReport18F8E3[RTX_HEX_LINE_LENGTH];

// Address: 0x0018FBF0
static char rgstrRtxWalkFileName18FBF0[RTX_HEX_LINE_LENGTH];

// Address: 0x001A5B7C
char bFxLightFlag1A5B7C;

// Address: 0x001A5B8A
void *pvRtxAutomaticallySelectedObjectAddress;

// Address: 0x001A5B8E
static struct RopeRecord *pvSelectedRope1A5B8E;

// Address: 0x001A5B64
RtxDebugFlag *pvRtxDebugFlagList1A5B64;

// Address: 0x001A5F76
static RtxVariableRecord rgRtxVariableTable1A5F76[1] =
{
    { 'd', NULL, NULL }
};

// Address: 0x001A5F89
static const char *rgstrRtxAttributeName1A5F89[] =
{
    "attr_active",
    "attr_collide",
    "attr_strength",
    "attr_health",
    "attr_armor",
    "attr_movement",
    "attr_weight",
    "attr_user_flag",
    "attr_forward_speed",
    "attr_backward_speed",
    "attr_side_speed",
    "attr_step_type",
    "attr_forward_walk",
    "attr_backward_walk",
    "attr_combat",
    "attr_turn_speed",
    "attr_fight_lunge_speed",
    "attr_fight_forward_speed",
    "attr_fight_backward_speed",
    "attr_fight_forward_walk",
    "attr_fight_backward_walk",
    "attr_fight_turn_speed",
    "attr_fight_turn_accel",
    "attr_weapon",
    "attr_player_align",
    "attr_master",
    "attr_slave",
    "attr_slave_type",
    "attr_rotation",
    "attr_group",
    "attr_user",
    "attr_jump_time",
    "attr_jump_height",
    "attr_no_slave_rot",
    "attr_sheath_frame",
    "attr_draw_frame",
    "attr_ignore_own_matrix",
    "attr_stop_y_rotate",
    "attr_stop_x_rotate",
    "attr_stop_z_rotate",
    "attr_stop_x_move",
    "attr_stop_y_move",
    "attr_stop_z_move",
    "attr_always_sync",
    "attr_panic_group",
    "attr_camera_move",
    "attr_camera_pan_type",
    "attr_camera_target_offset_x",
    "attr_camera_target_offset_y",
    "attr_camera_target_offset_z",
    "attr_camera_offset_x",
    "attr_camera_offset_y",
    "attr_camera_offset_z",
    "attr_camera_distance",
    "attr_dialog_y",
    "attr_no_collide",
    "attr_no_sphere_object",
    "attr_mass",
    "attr_aggression",
    "attr_combat_defense",
    "attr_attack",
    "attr_defend",
    "attr_attack_skill",
    "attr_defense_skill",
    "attr_combat_allies",
    "attr_combat_alignment",
    "attr_combat_group",
    "attr_weapon_type",
    "attr_armor_type",
    "attr_death_type",
    "attr_attack_single",
    "attr_attack_double",
    "attr_attack_triple",
    "attr_attack_thrust",
    "attr_attack_lunge",
    "attr_attack_low",
    "attr_attack_jump_up",
    "attr_attack_jump_forward",
    "attr_attack_disarm",
    "attr_defend_low",
    "attr_defend_right",
    "attr_defend_left",
    "attr_defend_high",
    "attr_fight_circle_speed",
    "attr_fight_circle_delta_angle",
    "attr_num_taunts",
    "attr_hit_sound",
    "attr_chatty",
    "attr_twitch",
    "attr_stick_to_surface",
    "attr_node_idle",
    "attr_node_climbs",
    "attr_node_jumps",
    "attr_node_run",
    "attr_node_in_use",
    "attr_node_ignore_in_sight",
    "attr_damage",
    "attr_npc",
    "attr_bounce_power",
    "attr_bounce_move",
    "attr_bounce_turn",
    "attr_boat_rock_align",
    "attr_v_weapon",
    "attr_light_frame",
    "attr_unlight_frame",
    "attr_player_type",
    "attr_special_activate",
    "attr_fall_hold",
    "attr_fall_damage",
    "attr_zap_anim",
    "attr_holding_weapon",
    "attr_reload_type",
    "attr_no_continue",
    "attr_short_mapping",
    "attr_no_view_manage",
    "attr_reserved_weight",
    "attr_no_node_combat",
    "attr_lock_pos",
    "attr_woman",
    "attr_reserved_collide",
    "attr_invulnerable",
    "attr_combat_ignore_in_sight",
    "attr_non_moving",
    NULL,
};


// Address: 0x001A5B60
int iRtxHexLines1A5B60 = 16;

// Address: 0x001A5B6C
int bRtxConsolePaper1A5B6C = 1;

// Address: 0x001A5B70
int dwConsoleColor1A5B70;

char bRtxShowTexture1A5B7D;
int iRtxShowTextureIndex1A5B7E;

// Address: 0x001F323C
int iLastRtxLabel1F323C;

// Address: 0x001A5B92
RtxCommand incomplete_rgRtxCommand1A5B92[] =
{
    { "?", "commands", RtxCommandsCommand },
    { "sh", "show", RtxShowCommand },
    { "g", "get", RtxGetCommand },
    { "s", "set", RtxSetCommand },
    { "gf", "getflag", RtxGetFlagCommand },
    { "sf", "setflag", RtxSetFlagCommand },
    { "con", "console", RtxConsoleCommand },
    { "lpt", "print", RtxPrintCommand },
    { "o", "object", RtxObjectCommand },
    { "x", "hex", RtxHexCommand },
    { "r", "recover", RtxRecoverCommand },
    { "b", "break", RtxBreakCommand },
    { "l", "load", RtxLoadCommand },
    { "p", "poke", RtxPokeCommand },
    { "pl", "logplayer", RtxLogPlayerCommand },
    { "ml", "logmonitor", RtxLogMonitorCommand },
    { "sm", "setmarker", RtxSetMarkerCommand },
    { "gm", "getmarker", RtxGetMarkerCommand },
    { "snm", "setnetmark", RtxSetNetMarkCommand },
    { "gnm", "getnetmark", RtxGetNetMarkCommand },
    { "op", "openputnode", RtxOpenPutNodeCommand },
    { "sp", "saveputnode", RtxSavePutNodeCommand },
    { "cp", "closeputnode", RtxClosePutNodeCommand },
    { "rp", "rope", RtxRopeCommand },
    { "rs", "restart", RtxRestartCommand },
    { "t", "test", RtxTestCommand },
    { "t2", "test2", RtxTest2Command },
    { "t3", "test3", RtxTest3Command },
    { "i", "item", RtxItemCommand },
    { "gmm", "getmapmarker", RtxGetMapMarkerCommand },
    { "pd", "playerdist", RtxPlayerDistCommand },
    { "cd", "cameradist", RtxCameraDistCommand },
    { "w", "walk", RtxWalkCommand },
    { "rd", "render", RtxRenderCommand },
    { "n", "node", RtxNodeCommand },
    { "sn", "scene", RtxSceneCommand },
    { "sc", "script", RtxScriptCommand },
    { "lf", "fxlightflag", RtxFxLightFlagCommand },
    { "sl", "fxsavelights", RtxFxSaveLightsCommand },
    { "fxl", "fxtexturelist", RtxFxTextureListCommand },
    { "fxsh", "fxshowtexture", RtxFxShowTextureCommand },
    { "fxgl", "fxgolight", RtxFxGoLightCommand },
    { "fxsel", "fxselect", RtxFxSelectCommand },
    { "fxer", "fxeditred", RtxFxEditRedCommand },
    { "fxeg", "fxeditgreen", RtxFxEditGreenCommand },
    { "fxeb", "fxeditblue", RtxFxEditBlueCommand },
    { "fxerad", "fxeditradius", RtxFxEditRadiusCommand },
    { "sang", "fxsunangle", RtxFxSunAngleCommand },
    { "sskew", "fxsunskew", RtxFxSunSkewCommand },
    { "sscale", "fxsunscale", RtxFxSunScaleCommand },
    { "sred", "fxsunred", RtxFxSunRedCommand },
    { "sgre", "fxsungreen", RtxFxSunGreenCommand },
    { "sblu", "fxsunblue", RtxFxSunBlueCommand },
    { "sbri", "fxsunbrightness", RtxFxSunBrightnessCommand },
    { "sired", "fxsunimgred", RtxFxSunImageRedCommand },
    { "sigre", "fxsunimggreen", RtxFxSunImageGreenCommand },
    { "siblu", "fxsunimgblue", RtxFxSunImageBlueCommand },
    { "skysc", "fxskyscale", RtxFxSkyScaleCommand },
    { "skyl", "fxskylevel", RtxFxSkyLevelCommand },
    { "skysp", "fxskyspeed", RtxFxSkySpeedCommand },
    { "fred", "fxfogred", RtxFxFogRedCommand },
    { "fgre", "fxfoggreen", RtxFxFogGreenCommand },
    { "fblu", "fxfogblue", RtxFxFogBlueCommand },
    { "ared", "fxambientred", RtxFxAmbientRedCommand },
    { "agre", "fxambientgreen", RtxFxAmbientGreenCommand },
    { "ablu", "fxambientblue", RtxFxAmbientBlueCommand },
    { "wamp", "fxwaveamp", RtxFxWaveAmpCommand },
    { "wsp", "fxwavespeed", RtxFxWaveSpeedCommand },
    { "wfrq", "fxwavefreq", RtxFxWaveFreqCommand },
    { "fxlm", "fxlightmove", RtxFxLightMoveCommand },
    { "fxis", "fxincstep", RtxFxIncStepCommand },
    { "fxmx", "fxmanualx", RtxFxManualXCommand },
    { "fxmy", "fxmanualy", RtxFxManualYCommand },
    { "fxmz", "fxmanualz", RtxFxManualZCommand },
    { "fxsn", "fxscriptname", RtxFxScriptNameCommand },
    { "pvoi", "pvotreeinfo", RtxPvoTreeInfoCommand },
    { "pvoa", "pvoaddpatch", RtxPvoAddPatchCommand },
    { "pvod", "pvodeletepatch", RtxPvoDeletePatchCommand },
    { "pvo", "pvoonoff", RtxPvoOnOffCommand },
    { "pvos", "pvopatchsave", RtxPvoPatchSaveCommand },
    { "pvol", "pvotreeload", RtxPvoTreeReloadCommand },
    { "dl", "delay", RtxDelayCommand },
    { NULL, NULL, NULL },
};

// Address: 0x0018B66C
static const double dblRtxMegabyteFactor18B66C = 1.0 / 1048576.0;

// Address: 0x001F3240
static char strRtxFormatBuffer[RTX_FORMAT_BUFFER_LENGTH];

// Address: 0x001A5B54
char *strRtxFormatBufferPointer = strRtxFormatBuffer;

// Address: 0x001F3D40
unsigned char bRtxMessageNew[RTX_MESSAGE_COUNT];

// Address: 0x001F3940
#pragma pack(push, 1)
typedef struct incomplete_perhaps_RtxMessageRow
{
    int8_t bRow;  // 0x00
    int8_t bColumn;  // 0x01
} incomplete_perhaps_RtxMessageRow;
#pragma pack(pop)

RECORD_SIZE_CHECK(RtxMessageRowSizeCheck, incomplete_perhaps_RtxMessageRow, 2, 2);

static incomplete_perhaps_RtxMessageRow rgRtxMessageRow1F3940[RTX_MESSAGE_COUNT];

// Address: 0x001F3F40
void *strsRtxMessages[RTX_MESSAGE_COUNT];

// Address: 0x000892E7
void RtxClearMessageRows(void)
{
    LOG_INCOMPLETE_FUNCTION()

    int i;

    for (i = 0; i < RTX_MESSAGE_COUNT; i++)
    {
        rgRtxMessageRow1F3940[i].bRow = -1;
        rgRtxMessageRow1F3940[i].bColumn = 0;
    }
}

static int RtxAppendFormatBuffer(void)
{
    LOG_INCOMPLETE_FUNCTION()

    int iIndex;

    if (++iRtxMessageIndex1A5AF8 >= RTX_MESSAGE_COUNT)
    {
        iRtxMessageIndex1A5AF8 = 0;
    }

    if (iRtxMessageIndex1A5AF8 == iRtxMessageIndex1A5AF0 && ++iRtxMessageIndex1A5AF0 >= RTX_MESSAGE_COUNT)
    {
        iRtxMessageIndex1A5AF0 = 0;
    }

    if (iRtxMessageIndex1A5AF8 == iRtxMessageIndex1A5AF4 && ++iRtxMessageIndex1A5AF4 >= RTX_MESSAGE_COUNT)
    {
        iRtxMessageIndex1A5AF4 = 0;
    }

    recRtxMessageRowColumn1A5AFC.iRow = iRtxMessageIndex1A5AF8;
    recRtxMessageRowColumn1A5AFC.iColumn = 0;

    memset(strsRtxMessages[iRtxMessageIndex1A5AF8], 0, RTX_MESSAGE_LENGTH);
    strRtxFormatBuffer[RTX_MESSAGE_LENGTH] = 0;
    strcpy((char *)strsRtxMessages[iRtxMessageIndex1A5AF8], strRtxFormatBuffer);
    bRtxMessageNew[iRtxMessageIndex1A5AF8] = 1;

    iIndex = iRtxMessageIndex1A5AF8;

    return iIndex;
}

// Address: 0x0008B273
void RtxPrintf(char *strFormat, ...)
{
    LOG_INCOMPLETE_FUNCTION()

    va_list arguments;

    va_start(arguments, strFormat);
    memset(strRtxFormatBuffer, 0, RTX_FORMAT_BUFFER_LENGTH);
    vsprintf(strRtxFormatBuffer, strFormat, arguments);
    va_end(arguments);

    RtxAppendFormatBuffer();

    if (bRtxTextMode1A5B44 != FALSE)
    {
        RtxRefreshOverlay();
    }
    else
    {
        if (bRtxTextScreenActive1A5B4C == FALSE)
        {
            RtxSetPendingMode();
            iConsoleTextScreenRequest1A6185 = 1;
        }

        iRtxOverlayCountdown1A5B50 = RTX_TEXT_SCREEN_FRAMES;
    }
}

// Address: 0x0008B3C8
int RtxPrintMessage(const char *strFormat, ...)
{
    LOG_INCOMPLETE_FUNCTION()

    va_list arguments;
    int iResult;

    va_start(arguments, strFormat);
    memset(strRtxFormatBuffer, 0, RTX_FORMAT_BUFFER_LENGTH);
    vsprintf(strRtxFormatBuffer, strFormat, arguments);
    va_end(arguments);

    iResult = RtxAppendFormatBuffer();

    if (bRtxTextMode1A5B44 != FALSE)
    {
        iResult = RtxRefreshOverlay();
    }

    return iResult;
}

// Address: 0x0008B4E4
int RtxAdvanceMessageRing(void)
{
    LOG_INCOMPLETE_FUNCTION()

    iRtxMessageIndex1A5AF8++;

    if (iRtxMessageIndex1A5AF8 >= RTX_MESSAGE_COUNT)
    {
        iRtxMessageIndex1A5AF8 = 0;
    }

    if (iRtxMessageIndex1A5AF8 == iRtxMessageIndex1A5AF0 && ++iRtxMessageIndex1A5AF0 >= RTX_MESSAGE_COUNT)
    {
        iRtxMessageIndex1A5AF0 = 0;
    }

    if (iRtxMessageIndex1A5AF8 == iRtxMessageIndex1A5AF4 && ++iRtxMessageIndex1A5AF4 >= RTX_MESSAGE_COUNT)
    {
        iRtxMessageIndex1A5AF4 = 0;
    }

    recRtxMessageRowColumn1A5AFC.iRow = iRtxMessageIndex1A5AF8;
    recRtxMessageRowColumn1A5AFC.iColumn = 0;
    bRtxMessageNew[iRtxMessageIndex1A5AF8] = 0;
    memset(strsRtxMessages[iRtxMessageIndex1A5AF8], 0, RTX_MESSAGE_LENGTH);
    *(char *)strsRtxMessages[iRtxMessageIndex1A5AF8] = ' ';
    perhaps_dwRtxMessageRow1A5B04 = recRtxMessageRowColumn1A5AFC.iRow;

    int iResult = RtxUpdateRows();

    if (bRtxTextMode1A5B44 != FALSE)
    {
        return RtxRefreshOverlay();
    }

    return iResult;
}

// Address: 0x00088D84
void RtxRestoreMode(void)
{
    LOG_INCOMPLETE_FUNCTION()

    bConsoleTakeoverRequest1A6181 = FALSE;
    iRtxOverlayCountdown1A5B50 = 0;

    if (bRtxTextMode1A5B44 != FALSE && bRtxModeSwitchRunning1A5B74 == FALSE)
    {
        bRtxModeSwitchRunning1A5B74 = TRUE;
        bConsoleTakeoverRequest1A6181 = FALSE;
        iConsoleTextScreenRequest1A6185 = 0;

        iRtxTextOffset1A5AE8 = RTX_RESTORE_FRAME_BUDGET;

        while (iRtxTextOffset1A5AE8 < RTX_RESTORE_FRAME_BUDGET)
        {
            PrepareFrameRate();
            iRtxTextOffset1A5AE8 += (RTX_RESTORE_FRAME_STEP * recFrameTimingState1EEBF4.iFrameStepPublished) >> 8;
            RtxRefreshOverlay();
        }

        bRtxTextScreenShown1A5B48 = FALSE;
        bRtxTextMode1A5B44 = FALSE;
        perhaps_iRtxOverlayTextOffset1A5B68 = -1;

        if (bRtxTextScreenActive1A5B4C == FALSE)
        {
            SetStartupPalette();
            RestoreFrameTimingState();
        }

        bRtxTextScreenActive1A5B4C = FALSE;
        bRtxModeSwitchRunning1A5B74 = FALSE;
    }
}

// Address: 0x00088E5C
void RtxShowConsoleText()
{
    LOG_INCOMPLETE_FUNCTION()

    bRtxModeSwitchRunning1A5B74 = TRUE;
    iRtxTextOffset1A5AE8 = 0;
    bRtxModeSwitchRunning1A5B74 = FALSE;
}

// Address: 0x00088E8F
void RtxHideConsoleText()
{
    LOG_INCOMPLETE_FUNCTION()

    bRtxModeSwitchRunning1A5B74 = TRUE;

    iRtxTextOffset1A5AE8 = RTX_RESTORE_FRAME_BUDGET;

    while (iRtxTextOffset1A5AE8 < RTX_RESTORE_FRAME_BUDGET)
    {
        PrepareFrameRate();
        iRtxTextOffset1A5AE8 += (RTX_RESTORE_FRAME_STEP * recFrameTimingState1EEBF4.iFrameStepPublished) >> 8;
        RtxRefreshOverlay();
    }

    bRtxModeSwitchRunning1A5B74 = FALSE;

}

// Address: 0x00088A32
void RtxSetPendingMode(void)
{
    LOG_INCOMPLETE_FUNCTION()

    if (bRtxModeSwitchRunning1A5B74 != FALSE || bRtxTextScreenActive1A5B4C != FALSE)
    {
        bConsoleTakeoverRequest1A6181 = FALSE;
        iConsoleTextScreenRequest1A6185 = 0;
    }
    else if (iVideoMode1A3300 == -1)
    {
        bRtxTextMode1A5B44 = FALSE;
        perhaps_iRtxOverlayTextOffset1A5B68 = -1;
        bConsoleTakeoverRequest1A6181 = FALSE;
        iConsoleTextScreenRequest1A6185 = 0;
    }
    else
    {
        bConsoleTakeoverRequest1A6181 = TRUE;
        iRtxOverlayCountdown1A5B50 = 0;
        iConsoleTextScreenRequest1A6185 = recKeyboardData2055C0.rgKeyState[56] != 0;
    }
}

// Address: 0x00088AD6
void RtxApplyMode(void)
{
    LOG_INCOMPLETE_FUNCTION()

    int iKey;

    bConsoleTakeoverRequest1A6181 = FALSE;

    if (bRtxModeSwitchRunning1A5B74 == FALSE && bRtxTextScreenActive1A5B4C == FALSE)
    {
        if (iVideoMode1A3300 == -1)
        {
            bRtxTextMode1A5B44 = FALSE;
            perhaps_iRtxOverlayTextOffset1A5B68 = -1;
        }
        else
        {
            bRtxTextScreenActive1A5B4C = iConsoleTextScreenRequest1A6185;

            if (bRtxTextScreenActive1A5B4C == FALSE)
            {
                iRtxOverlayCountdown1A5B50 = 0;
            }

            bRtxTextScreenShown1A5B48 = FALSE;

            if (bRtxTextMode1A5B44 == FALSE)
            {
                bRtxTextMode1A5B44 = TRUE;
                perhaps_iRtxOverlayTextOffset1A5B68 = -1;
                SetDebugPalette();
                iRtxTextOffset1A5AE8 = 0;
                RtxAdvanceMessageRing();
            }

            if (bRtxTextScreenActive1A5B4C != FALSE)
            {
                SetStartupPalette();
            }
            else
            {
                SaveFrameTimingState();

                for (;;)
                {
                    iKey = RtxConsoleKey();

                    if (iKey == -1)
                    {
                        break;
                    }

                    UpdateFrameRateMeter();
                    RtxRefreshOverlay();
                }

                RtxRestoreMode();
            }
        }
    }
}

// Address: 0x00089408
int CloseRtxDebugFlags(void)
{
    LOG_INCOMPLETE_FUNCTION()

    RtxDebugFlag *pvFlag = pvRtxDebugFlagList1A5B64;
    RtxDebugFlag *pNext;
    int iResult;

    while (pvFlag != NULL)
    {
        pNext = pvFlag->pNext;

        if (pvFlag->strName != NULL)
        {
            FreeMemory(pvFlag->strName);
        }

        FreeMemory(pvFlag);
        pvFlag = pNext;
    }

    iResult = CloseFlagEquateTable();
    pvRtxDebugFlagList1A5B64 = NULL;

    return iResult;
}

// Address: 0x00089139
int FreeRtxMessages(void)
{
    LOG_INCOMPLETE_FUNCTION()

    int iResult = 0;
    int i;

    if (perhaps_bRtxMessagesAllocated1A5AE0 == TRUE)
    {
        for (i = 0; i < RTX_MESSAGE_COUNT; i++)
        {
            FreeMemory(strsRtxMessages[i]);
        }

        iResult = CloseRtxDebugFlags();
    }

    perhaps_bRtxMessagesAllocated1A5AE0 = FALSE;

    return iResult;
}

// Address: 0x00088BBC
int RtxRefresh(void)
{
    LOG_INCOMPLETE_FUNCTION()

    if (bRtxModeSwitchRunning1A5B74 != FALSE)
    {
        return 0;
    }

    if (bRtxTextScreenActive1A5B4C == FALSE)
    {
        return 0;
    }

    if (bRtxTextScreenShown1A5B48 != FALSE || bRtxTextMode1A5B44 == FALSE)
    {
        return 0;
    }

    if (recKeyboardData2055C0.rgKeyState[DEBUG_INTERRUPT_REQUEST_KEY_INDEX] != FALSE || bKeyboardDataFlag1A79AB != FALSE)
    {
        recKeyboardData2055C0.rgKeyState[DEBUG_INTERRUPT_REQUEST_KEY_INDEX] = FALSE;
        bKeyboardDataFlag1A79AB = FALSE;

        RtxRestoreMode();

        return 0;
    }

    if (iRtxOverlayCountdown1A5B50 != 0)
    {
        iRtxOverlayCountdown1A5B50 -= recFrameRateState1A461C.iFrameStep;

        if (iRtxOverlayCountdown1A5B50 <= 0)
        {
            RtxRestoreMode();

            return 0;
        }
    }

    RtxRefreshOverlay();

    return 1;
}

// Address: 0x00088C86
// Address: 0x00088C86
int RtxSetLogging(int bEnable)
{
    LOG_INCOMPLETE_FUNCTION()

    int iResult = bEnable;

    bConsoleTakeoverRequest1A6181 = FALSE;

    if (bRtxModeSwitchRunning1A5B74 == FALSE)
    {
        if (iVideoMode1A3300 == -1)
        {
            bRtxTextMode1A5B44 = FALSE;
            perhaps_iRtxOverlayTextOffset1A5B68 = -1;
        }
        else if (bRtxTextMode1A5B44 == TRUE && bEnable == 0)
        {
            RtxRestoreMode();
        }
        else if (bEnable == 1 && bRtxTextMode1A5B44 == FALSE)
        {
            bRtxTextScreenShown1A5B48 = TRUE;
            bRtxTextScreenActive1A5B4C = FALSE;
            iRtxOverlayCountdown1A5B50 = 0;
            bRtxTextMode1A5B44 = TRUE;
            perhaps_iRtxOverlayTextOffset1A5B68 = -1;
            SetDebugPalette();
            iRtxTextOffset1A5AE8 = 0;
            iResult = RtxUpdateRows();
        }
        else
        {
            bRtxTextScreenShown1A5B48 = TRUE;
            bRtxTextScreenActive1A5B4C = FALSE;
            iRtxOverlayCountdown1A5B50 = 0;
        }

        SaveFrameTimingState();
        BindTextures();
        iRtxTextOffset1A5AE8 = 0;
        iResult = RtxRefreshOverlay();
    }

    return iResult;
}

// Address: 0x00088942
void RtxRefreshChain(void)
{
    LOG_INCOMPLETE_FUNCTION()

    RtxEntry *pvEntry = pvRtxChain1A5AD6;

    while (pvEntry != NULL)
    {
        RtxResetEntry(pvEntry);
        pvEntry = pvEntry->pNext;
    }
}

// Address: 0x00088979
// Address: 0x00088979
void RtxResetEntry(RtxEntry *pvEntry)
{
    LOG_INCOMPLETE_FUNCTION()

    if (pvEntry != NULL)
    {
        if (pvEntry->strText != NULL)
        {
            FreeMemory(pvEntry->strText);
            pvEntry->strText = NULL;
        }

        if (pvEntry->wSoundHandle != -1 && GetSoundStatus(pvEntry->wSoundHandle) == SMP_PLAYING)
        {
            StopSoundHandle(pvEntry->wSoundHandle);
        }

        if (pvEntry->pvSoundEffect != NULL)
        {
            StopSoundEffect(pvEntry->pvSoundEffect);
            pvEntry->pvSoundEffect = NULL;
        }

        pvEntry->bInUse = 0;
        pvEntry->wSoundHandle = -1;
        pvEntry->iLabel = 0;
    }
}

static void PushRtxConsoleTextState(int iColorFlag)
{
    LOG_INCOMPLETE_FUNCTION()

    if (recScreenGeometry2006DC.iHeight < CONSOLE_TEXT_RESOLUTION)
    {
        if (bConsoleFont1A5B08 == 0)
        {
            PushTextState(data_LowFont->pvNextFont, iColorFlag, FALSE, pvConsoleTextBuffer1A5B1C);
        }
        else
        {
            PushTextState(pvTextFont1A2DCD, iColorFlag, FALSE, pvConsoleTextBuffer1A5B1C);
        }
    }
    else
    {
        if (bConsoleFont1A5B08 == 0)
        {
            PushTextState(data_LowFont, iColorFlag, FALSE, pvConsoleTextBuffer1A5B1C);
        }
        else
        {
            PushTextState(data_LowFont->pvNextFont, iColorFlag, FALSE, pvConsoleTextBuffer1A5B1C);
        }
    }
}

static void SetConsoleTextShadowOffset(void)
{
    LOG_INCOMPLETE_FUNCTION()

    int iOffset = 1;

    if (recScreenGeometry2006DC.iHeight >= CONSOLE_TEXT_RESOLUTION)
    {
        iOffset = 2;
    }

    SetTextShadowOffset(iOffset, iOffset);
}

static int ConsoleTextTabStop(void)
{
    LOG_INCOMPLETE_FUNCTION()

    return (recScreenGeometry2006DC.iHeight - recScreenGeometry2006DC.iHeight / 8) / 8;
}

// Address: 0x00089C42
// Address: 0x00089C42
static int RtxConsoleTextHeight(void)
{
    LOG_INCOMPLETE_FUNCTION()

    int iRowHeight;

    PushRtxConsoleTextState(CONSOLE_TEXT_COLOR_FLAG);
    SetConsoleTextShadowOffset();
    iRowHeight = pvTextFont2006A4->wLineHeight;
    PopTextState();

    return iRowHeight;
}

// Address: 0x0008A1A8
// Address: 0x0008A1A8
static int RtxPrintConsoleText(int iX, int iY, const char *strFormat, ...)
{
    LOG_INCOMPLETE_FUNCTION()

    va_list arguments;
    char *pvDest = strRtxFormatBufferPointer;
    int iLineOriginX = iX;
    int bFixedWidth = 0;
    int iWideWidth;
    int iDigitWidth;
    int iGlyph;

    va_start(arguments, strFormat);
    vsprintf(pvDest, strFormat, arguments);
    va_end(arguments);

    PushRtxConsoleTextState(FALSE);

    iWideWidth = GetTextWidth("RedGuard");
    iDigitWidth = GetTextWidth("0");

    while (*pvDest != '\0')
    {
        if (iY >= recScreenGeometry2006DC.iWidth || iY < 0)
        {
            iY = recScreenGeometry2006DC.iWidth;
            break;
        }

        if (*pvDest == CONSOLE_ESCAPE_CHARACTER)
        {
            pvDest++;

            if (*pvDest == CONSOLE_ESCAPE_CHARACTER)
            {
                bFixedWidth = (bFixedWidth + 1) & 1;
            }
            else
            {
                iX = ClampTextX(CONSOLE_TEXT_COLUMN_ORIGIN) + (*pvDest - '0') * iWideWidth;
            }
        }
        else if (*pvDest == '\n')
        {
            iX = iLineOriginX;

            if (bFixedWidth == 1)
            {
                iX += 2 * iDigitWidth;
            }
            else
            {
                iX += 2 * pvTextFont2006A4->rgwGlyphWidth[CONSOLE_SPACE_CHARACTER - pvTextFont2006A4->wFirstCharacter] + 2;
            }

            iY += pvTextFont2006A4->wLineHeight;

            if (iY >= recScreenGeometry2006DC.iWidth)
            {
                break;
            }
        }
        else if (*pvDest == '\t')
        {
            iX += (ConsoleTextTabStop() + iX) % ConsoleTextTabStop();
        }
        else
        {
            iGlyph = (unsigned char)*pvDest - pvTextFont2006A4->wFirstCharacter;

            if (pvTextFont2006A4->rgwGlyphData[iGlyph] != 0)
            {
                if (iX + pvTextFont2006A4->rgwGlyphWidth[iGlyph] > recScreenGeometry2006DC.iHeight)
                {
                    iX = iLineOriginX;
                    iY += pvTextFont2006A4->wLineHeight;

                    if (iY >= recScreenGeometry2006DC.iWidth)
                    {
                        break;
                    }
                }

                DrawGlyph(iX, iY, (unsigned char)*pvDest);

                if (bFixedWidth == 1)
                {
                    iX += iDigitWidth;
                }
                else
                {
                    iX += pvTextFont2006A4->rgwGlyphWidth[iGlyph] + 1;
                }
            }
        }

        pvDest++;
    }

    PopTextState();
    recTextCursor2026BC.iX = iX;
    recTextCursor2026BC.iY = iY;

    return iY + pvTextFont2006A4->wLineHeight;
}

// Address: 0x00089D19
// Address: 0x00089D19
static int RtxPrintConsoleLine(int iX, int iY, int iCharacterIndex, int iColorFlag, int iUnused, const char *strFormat, ...)
{
    LOG_INCOMPLETE_FUNCTION()

    va_list arguments;
    char *pvDest = strRtxFormatBufferPointer;
    int iLineOriginX = iX;
    int iCharacterCount = -2;
    int bFixedWidth = 0;
    int iColor = (unsigned char)bVideoFlag200A47;
    int iWideWidth;
    int iDigitWidth;
    int iGlyph;

    (void)iUnused;

    va_start(arguments, strFormat);
    vsprintf(pvDest, strFormat, arguments);
    va_end(arguments);

    PushRtxConsoleTextState(iColorFlag);
    SetConsoleTextShadowOffset();

    iColor = (unsigned char)bVideoFlag200A47;
    iWideWidth = GetTextWidth("RedGuard");
    iDigitWidth = GetTextWidth("0");
    SetTextDrawColor();

    while (*pvDest != '\0')
    {
        if (iY >= recScreenGeometry2006DC.iWidth || iY < 0)
        {
            iY = recScreenGeometry2006DC.iWidth;
            break;
        }

        if (*pvDest == CONSOLE_ESCAPE_CHARACTER)
        {
            pvDest++;

            if (*pvDest == CONSOLE_ESCAPE_CHARACTER)
            {
                bFixedWidth = (bFixedWidth + 1) & 1;
            }
            else if (*pvDest == 'e')
            {
                bVideoFlag200A47 = (unsigned char)dwConsoleErrorColor1A5B34;
                iColor = (unsigned char)bVideoFlag200A47;
            }
            else if (*pvDest == 'r')
            {
                bVideoFlag200A47 = (unsigned char)dwConsoleRegularColor1A5B38;
                iColor = (unsigned char)bVideoFlag200A47;
            }
            else if (*pvDest == 's')
            {
                bVideoFlag200A47 = (unsigned char)iTextColorIndex1A5B3C;
                iColor = (unsigned char)bVideoFlag200A47;
            }
            else if (*pvDest == 'c')
            {
                bVideoFlag200A47 = (unsigned char)dwConsoleColor1A5B70;
                iColor = (unsigned char)bVideoFlag200A47;
            }
            else
            {
                iX = ClampTextX(CONSOLE_TEXT_COLUMN_ORIGIN) + (*pvDest - '0') * iWideWidth;
            }
        }
        else if (*pvDest == '\n')
        {
            iX = iLineOriginX;

            if (bFixedWidth == 1)
            {
                iX += 2 * iDigitWidth;
            }
            else
            {
                iX += 2 * pvTextFont2006A4->rgwGlyphWidth[CONSOLE_SPACE_CHARACTER - pvTextFont2006A4->wFirstCharacter] + 2;
            }

            iY += pvTextFont2006A4->wLineHeight;

            if (iY >= recScreenGeometry2006DC.iWidth)
            {
                break;
            }
        }
        else if (*pvDest == '\t')
        {
            iX += (ConsoleTextTabStop() + iX) % ConsoleTextTabStop();
        }
        else
        {
            iGlyph = (unsigned char)*pvDest - pvTextFont2006A4->wFirstCharacter;

            if (pvTextFont2006A4->rgwGlyphData[iGlyph] != 0)
            {
                if (iX + pvTextFont2006A4->rgwGlyphWidth[iGlyph] > recScreenGeometry2006DC.iHeight)
                {
                    iX = iLineOriginX;
                    iY += pvTextFont2006A4->wLineHeight;

                    if (iY >= recScreenGeometry2006DC.iWidth)
                    {
                        break;
                    }
                }

                if (iCharacterCount == iCharacterIndex && (perhaps_iConsoleCursorBlink1A466C & 1) != 0)
                {
                    bVideoFlag200A47 = (unsigned char)dwConsoleRegularColor1A5B38;
                    DrawGlyph(iX, iY - ClampTextY(CONSOLE_CURSOR_OFFSET), CONSOLE_CURSOR_CHARACTER);
                    DrawGlyph(iX, iY + ClampTextY(CONSOLE_CURSOR_OFFSET), CONSOLE_CURSOR_CHARACTER);
                    bVideoFlag200A47 = (unsigned char)iColor;
                }

                DrawGlyph(iX, iY, (unsigned char)*pvDest);

                if (bFixedWidth == 1)
                {
                    iX += iDigitWidth;
                }
                else
                {
                    iX += pvTextFont2006A4->rgwGlyphWidth[iGlyph] + 1;
                }
            }
        }

        pvDest++;
        iCharacterCount++;
    }

    if (iCharacterCount == iCharacterIndex && (perhaps_iConsoleCursorBlink1A466C & 1) != 0)
    {
        bVideoFlag200A47 = (unsigned char)dwConsoleRegularColor1A5B38;
        DrawGlyph(iX, iY - ClampTextY(CONSOLE_CURSOR_OFFSET), CONSOLE_CURSOR_CHARACTER);
        DrawGlyph(iX, iY + ClampTextY(CONSOLE_CURSOR_OFFSET), CONSOLE_CURSOR_CHARACTER);
        bVideoFlag200A47 = (unsigned char)iColor;
    }

    PopTextState();
    recTextCursor2026BC.iX = iX;
    recTextCursor2026BC.iY = iY;
    ResetTextDrawColor();

    return iY + pvTextFont2006A4->wLineHeight;
}

// Address: 0x00089A00
// Address: 0x00089A00
static int RtxUpdateRows(void)
{
    LOG_INCOMPLETE_FUNCTION()

    int iTextOffset = iRtxTextOffset1A5AE8 >> 8;
    int iRow;
    int iY;
    int bDrawnCursorRow = FALSE;

    if (iTextOffset != 0)
    {
        return iTextOffset;
    }

    if (iTextOffset < 0)
    {
        iTextOffset = 0;
    }

    iY = RtxPrintConsoleText(ClampTextX(CONSOLE_TEXT_MARGIN), ClampTextY(iTextOffset + CONSOLE_TEXT_MARGIN), "\n\n");
    iRow = iRtxMessageIndex1A5AF4;
    iY = RtxPrintConsoleText(recTextCursor2026BC.iX, recTextCursor2026BC.iY, "\n");
    perhaps_iRtxVisibleRows1A5B10 = 0;

    for (;;)
    {
        recTextCursor2026BC.iY = recScreenGeometry2006DC.iWidth;

        if (iY >= recScreenGeometry2006DC.iWidth
            || (iRow == recRtxMessageRowColumn1A5AFC.iRow
                && recScreenGeometry2006DC.iWidth - iY < pvTextFont2006A4->wLineHeight))
        {
            if (bDrawnCursorRow == TRUE)
            {
                break;
            }

            if (++iRtxMessageIndex1A5AF4 >= RTX_MESSAGE_COUNT)
            {
                iRtxMessageIndex1A5AF4 = 0;
            }

            iTextOffset = iRtxTextOffset1A5AE8 >> 8;

            if (iTextOffset < 0)
            {
                iTextOffset = 0;
            }

            iY = RtxPrintConsoleText(ClampTextX(CONSOLE_TEXT_MARGIN), ClampTextY(iTextOffset + CONSOLE_TEXT_MARGIN), "\n\n");
            iRow = iRtxMessageIndex1A5AF4;
            iY = RtxPrintConsoleText(recTextCursor2026BC.iX, recTextCursor2026BC.iY, "");
        }
        else if (iRow < 0)
        {
            iRow = RTX_MESSAGE_COUNT - 1;
        }

        perhaps_iRtxVisibleRows1A5B10++;

        if (*(char *)strsRtxMessages[iRow] != '\0')
        {
            if (bRtxMessageNew[iRow] == 0)
            {
                iY = RtxPrintConsoleText(ClampTextX(CONSOLE_TEXT_MARGIN), iY, "> %s", (char *)strsRtxMessages[iRow]);
            }
            else
            {
                iY = RtxPrintConsoleText(ClampTextX(CONSOLE_TEXT_MARGIN), iY, "  %s", (char *)strsRtxMessages[iRow]);
            }

            if (recRtxMessageRowColumn1A5AFC.iRow == iRow)
            {
                bDrawnCursorRow = TRUE;
            }
        }

        if (iRow == iRtxMessageIndex1A5AF8)
        {
            break;
        }

        if (++iRow >= RTX_MESSAGE_COUNT)
        {
            iRow = 0;
        }
    }

    perhaps_iRtxTopRow1A5B0C = iRow;

    if (perhaps_iRtxVisibleRows1A5B10 > iRtxMaxVisibleRows1A5B14)
    {
        iRtxMaxVisibleRows1A5B14 = perhaps_iRtxVisibleRows1A5B10;
    }

    return perhaps_iRtxVisibleRows1A5B10;
}

static void RtxDrawOverlayFrame(int iTextOffset, int *piRow)
{
    LOG_INCOMPLETE_FUNCTION()

    int iY;
    int iWidth;
    int iPaperHeight = pvPaperGxaBitmap1AF220->wHeight;

    if (bRtxConsolePaper1A5B6C != 0)
    {
        if (bRtxTextScreenActive1A5B4C != FALSE)
        {
            iY = ClampTextY(iTextOffset) + 3 * RtxConsoleTextHeight();
            iWidth = recScreenGeometry2006DC.iWidth - iY;

            if (iWidth > 0 && iY >= 0 && iY < recScreenGeometry2006DC.iWidth)
            {
                nop_B8C97(recScreenGeometry2006DC.iHeight, iWidth,
                    pv3dfxDrawTarget1A6E86 + iY * recScreenGeometry2006DC.iHeight, dwConsoleColor1A5B70);
            }

            *piRow = iY;
        }
        else
        {
            iWidth = recScreenGeometry2006DC.iWidth - ClampTextY(iTextOffset);

            if (iWidth > 0)
            {
                BlitScaledBitmap(0, (int16_t)ClampTextY(iTextOffset), pvPaperGxaBitmap1AF220->wWidth, pvPaperGxaBitmap1AF220->wHeight,
                    256, 3 * RtxConsoleTextHeight(), 0, pvPaperGxaBitmap1AF220->rgpiBitmapData);

                iWidth -= 3 * RtxConsoleTextHeight();
                iY = recScreenGeometry2006DC.iWidth - iWidth;

                if (iWidth > 0 && iY >= 0 && iY < recScreenGeometry2006DC.iWidth)
                {
                    nop_B8C97(recScreenGeometry2006DC.iHeight, iWidth,
                        pv3dfxDrawTarget1A6E86 + iY * recScreenGeometry2006DC.iHeight, dwConsoleColor1A5B70);
                }

                pvPaperGxaBitmap1AF220->wHeight = (int16_t)iPaperHeight;
            }
        }
    }
    else if (bRtxTextScreenActive1A5B4C != FALSE)
    {
        iY = ClampTextY(iTextOffset) + 3 * RtxConsoleTextHeight();
        iWidth = recScreenGeometry2006DC.iWidth - iY;

        if (iWidth > 0 && iY >= 0 && iY < recScreenGeometry2006DC.iWidth)
        {
            BlitBitmap(0, (int16_t)iY, pvPaperGxaBitmap1AF220);
        }

        *piRow = iY;
    }
    else
    {
        BlitBitmap(0, (int16_t)iTextOffset, pvPaperGxaBitmap1AF220);
    }
}

// Address: 0x00089468
// Address: 0x00089468
static int RtxRefreshOverlay(void)
{
    LOG_INCOMPLETE_FUNCTION()

    int iTextOffset = iRtxTextOffset1A5AE8 >> 8;
    int bDrawnCursorRow = FALSE;
    int iHeaderColor = dwConsoleErrorColor1A5B34;
    int iRow;
    int iY;

    if (bRtxTextMode1A5B44 == FALSE || iVideoMode1A3300 == -1)
    {
        return RtxUpdateRows();
    }

    if (iTextOffset < 0)
    {
        iTextOffset = 0;
    }

    perhaps_iRtxOverlayTextOffset1A5B68 = iTextOffset;
    ClearRenderBuffer(2);

    if (bRtxConsolePaper1A5B6C != 0)
    {
        iHeaderColor = dwConsoleColor1A5B70;
    }

    RtxDrawOverlayFrame(iTextOffset, &iRow);

    if (bRtxTextScreenActive1A5B4C == FALSE)
    {
        iY = RtxPrintConsoleLine(ClampTextX(CONSOLE_TEXT_MARGIN), ClampTextY(iTextOffset + CONSOLE_TEXT_MARGIN), CONSOLE_NO_CURSOR,
            iHeaderColor, -2, "RedGuard Development Console, Version %s", strConsoleVersion);
        iY = RtxPrintConsoleLine(ClampTextX(CONSOLE_TEXT_MARGIN), iY, CONSOLE_NO_CURSOR, iHeaderColor, -2,
            "Used Memory %d, Manager Heap %d, Texture Heap %d\n", dwUsedMemoryNow, rec3DManagerSettings1A3FA7.iHeapKBytes,
            iXngineTextureKbytes);
        DrawConsoleRule(iY);
        iY = RtxPrintConsoleLine(recTextCursor2026BC.iX, recTextCursor2026BC.iY, CONSOLE_NO_CURSOR, -2, dwConsoleErrorColor1A5B34, "\n");
    }
    else
    {
        iY = iRow;
    }

    iRow = iRtxMessageIndex1A5AF4;
    perhaps_iRtxVisibleRows1A5B10 = 0;

    for (;;)
    {
        recTextCursor2026BC.iY = recScreenGeometry2006DC.iWidth;

        if (iY >= recScreenGeometry2006DC.iWidth
            || (iRow == recRtxMessageRowColumn1A5AFC.iRow
                && recScreenGeometry2006DC.iWidth - iY < pvTextFont2006A4->wLineHeight))
        {
            if (bDrawnCursorRow == FALSE && iRtxTextOffset1A5AE8 == 0)
            {
                if (++iRtxMessageIndex1A5AF4 >= RTX_MESSAGE_COUNT)
                {
                    iRtxMessageIndex1A5AF4 = 0;
                }
            }

            break;
        }

        if (iRow < 0)
        {
            iRow = RTX_MESSAGE_COUNT - 1;
        }

        perhaps_iRtxVisibleRows1A5B10++;

        if (*(char *)strsRtxMessages[iRow] != '\0')
        {
            int bErrorRow = bRtxMessageNew[iRow] == 0
                || (bRtxMessageNew[iRow] == 2 && recRtxMessageRowColumn1A5AFC.iRow == iRow);

            if (iRow == recRtxMessageRowColumn1A5AFC.iRow)
            {
                iY = RtxPrintConsoleLine(ClampTextX(CONSOLE_TEXT_MARGIN), iY, recRtxMessageRowColumn1A5AFC.iColumn,
                    bErrorRow ? dwConsoleErrorColor1A5B34 : dwConsoleRegularColor1A5B38, iRow,
                    bErrorRow ? "> %s" : "  %s", (char *)strsRtxMessages[iRow]);
                bDrawnCursorRow = TRUE;
            }
            else
            {
                iY = RtxPrintConsoleLine(ClampTextX(CONSOLE_TEXT_MARGIN), iY, CONSOLE_NO_CURSOR,
                    bErrorRow ? dwConsoleErrorColor1A5B34 : dwConsoleRegularColor1A5B38, iRow,
                    bErrorRow ? "> %s" : "  %s", (char *)strsRtxMessages[iRow]);
            }
        }

        if (iRow == iRtxMessageIndex1A5AF8)
        {
            break;
        }

        if (++iRow >= RTX_MESSAGE_COUNT)
        {
            iRow = 0;
        }
    }

    perhaps_iRtxTopRow1A5B0C = iRow;

    if (perhaps_iRtxVisibleRows1A5B10 > iRtxMaxVisibleRows1A5B14)
    {
        iRtxMaxVisibleRows1A5B14 = perhaps_iRtxVisibleRows1A5B10;
    }

    if (bRtxShowTexture1A5B7D != 0)
    {
        DrawTextureQuad(iRtxShowTextureIndex1A5B7E, 0, 370.0f, 112.0f,
            (float)(rec3dfxTextureList2CA2C4.rgRecords[iRtxShowTextureIndex1A5B7E].dwTextureHeight + 370),
            (float)(rec3dfxTextureList2CA2C4.rgRecords[iRtxShowTextureIndex1A5B7E].dwTextureWidth + 112),
            RTX_TEXTURE_QUAD_DEPTH, GR_TEXTUREFILTER_BILINEAR);
    }

    if (bRtxModeSwitchRunning1A5B74 != FALSE || bRtxTextScreenActive1A5B4C == FALSE)
    {
        RefreshVideo(FALSE);
    }

    return 0;
}

// Address: 0x0008ADB5
void RtxRefreshConsoleLine(int iLength)
{
    LOG_INCOMPLETE_FUNCTION()

    (void)iLength;
}

// Address: 0x0009187C
int RtxConsolePoke(void)
{
    LOG_INCOMPLETE_FUNCTION()

    char *strPokeAddress = "0x00000000";
    char *strNormalized;
    char *strLine;
    int iCharWidth;
    int iColumns;
    int iSlots;
    int iSlot;
    int iResult;

    (void)strPokeAddress;

    strNormalized = ParseNormalizeString((char *)strsRtxMessages[recRtxMessageRowColumn1A5AFC.iRow] + 2);

    PushRtxConsoleTextState(FALSE);
    iCharWidth = GetTextWidth("0");
    iColumns = (recScreenGeometry2006DC.iHeight - GetTextWidth("    00000000: ")) / iCharWidth;

    PopTextState();

    iSlots = iColumns / 4;

    recRtxMessageRowColumn1A5AFC.iRow = iRtxMessageIndex1A5AF8;
    bRtxMessageNew[iRtxMessageIndex1A5AF8] = 0;
    memset(strsRtxMessages[iRtxMessageIndex1A5AF8], 0, RTX_MESSAGE_LENGTH);
    perhaps_dwRtxMessageRow1A5B04 = recRtxMessageRowColumn1A5AFC.iRow;

    strLine = (char *)strsRtxMessages[recRtxMessageRowColumn1A5AFC.iRow];

    strcpy(strLine, "poke 0x");

    memcpy(strLine + RTX_POKE_PREFIX_LENGTH, strNormalized, RTX_POKE_ADDRESS_LENGTH);
    strcat(strLine, ",");
    strNormalized += RTX_POKE_ADDRESS_FIELD_LENGTH;

    for (iSlot = 1; iSlot < iSlots; iSlot++)
    {
        strcat(strLine, "0x");
        strncat(strLine, strNormalized, RTX_POKE_BYTE_DIGITS_LENGTH);
        strcat(strLine, ",");
        strNormalized += RTX_POKE_BYTE_FIELD_LENGTH;
    }

    strcat(strLine, "0x");
    strncat(strLine, strNormalized, RTX_POKE_BYTE_DIGITS_LENGTH);

    recRtxMessageRowColumn1A5AFC.iColumn = (int)strlen(strLine) - 1;
    iResult = RtxUpdateRows();

    if (bRtxTextMode1A5B44 != FALSE)
    {
        return RtxRefreshOverlay();
    }

    return iResult;
}

// Address: 0x000915CF
void RtxHexCommand(char *strValue)
{
    LOG_INCOMPLETE_FUNCTION()

    char *strLine = strRtxHexLine18D430;
    char *strToken;
    char *pvAddress;
    char *pvStart;
    int iCharWidth;
    int iColumns;
    int iBytes;
    int iLine;
    int iByte;
    unsigned char bCharacter;

    strToken = ParseReadToken(strValue);

    if (strToken[0] == 0)
    {
        pvAddress = ptrRtxHexValue1A5B58;
    }
    else if (strcmp(strToken, "last") == 0)
    {
        pvAddress = ptrRtxLastHexAddress1A5B5C;
    }
    else
    {
        pvAddress = (char *)EvaluateValue(strToken);
    }

    ptrRtxLastHexAddress1A5B5C = ptrRtxHexValue1A5B58;

    if (pvAddress == NULL)
    {
        RtxPrintMessage("Missing parameter");
        return;
    }

    PushRtxConsoleTextState(FALSE);

    iCharWidth = GetTextWidth("0");
    iColumns = (recScreenGeometry2006DC.iHeight - GetTextWidth("    WWWWWWWW: ")) / iCharWidth;
    iBytes = iColumns / 4;

    for (iLine = 0; iLine < iRtxHexLines1A5B60; iLine++)
    {
        memset(strLine, 0, RTX_HEX_LINE_CLEAR_LENGTH);
        strcpy(strLine, "||");
        strcat(strLine, FormattedString("%08x: ", (unsigned int)(uintptr_t)pvAddress));

        pvStart = pvAddress;

        for (iByte = 0; iByte < iBytes; iByte++)
        {
            strcat(strLine, FormattedString("%02x ", (unsigned char)*pvAddress++));
        }

        pvAddress = pvStart;

        for (iByte = 0; iByte < iBytes; iByte++)
        {
            bCharacter = (unsigned char)*pvAddress;

            if (bCharacter >= 0x20 && bCharacter < 0x78
                && pvTextFont2006A4->rgwGlyphData[bCharacter - pvTextFont2006A4->wFirstCharacter] != 0)
            {
                strcat(strLine, FormattedString("%c", bCharacter));
            }
            else
            {
                strcat(strLine, ".");
            }

            pvAddress++;
        }

        RtxPrintMessage("%s", strLine);
        bRtxMessageNew[iRtxMessageIndex1A5AF8] = 2;
    }

    PopTextState();

    ptrRtxHexValue1A5B58 = pvAddress;
}

// Address: 0x00092CEF
// Address: 0x00092CEF
void RtxPvoAddPatchCommand(char *strValue)
{
    LOG_INCOMPLETE_FUNCTION()

    int iAddAnswer;

    (void)strValue;

    if (recPvoListState1A7386.bPvoListOpen == FALSE)
    {
        RtxPrintMessage("No PVOTree loaded.");
        return;
    }

    bPvoPatchFlag204988 = TRUE;
    RtxHideConsoleText();
    RunObjectPickLoop();
    bPvoPatchFlag204988 = FALSE;
    RtxShowConsoleText();

    if (pvCursorSegmentRecord1A424C == NULL)
    {
        RtxPrintMessage("No object selected.");
        return;
    }

    iAddAnswer = AddPvoPatchForPickedObject(pvCursorSegmentRecord1A424C);

    switch (iAddAnswer)
    {
        case 0:
        {
            RtxPrintMessage("Object added to PVO.");
            break;
        }
        case 1:
        {
            RtxPrintMessage("Object not part of PVO.");
            break;
        }
        case 2:
        {
            RtxPrintMessage("This object already in list.");
            break;
        }
        case 3:
        {
            RtxPrintMessage("PVO Patch List full.");
            break;
        }
    }
}

// Address: 0x00092DDD
// Address: 0x00092DDD
void RtxPvoDeletePatchCommand(char *strValue)
{
    LOG_INCOMPLETE_FUNCTION()

    int iDeleteAnswer;

    (void)strValue;

    if (recPvoListState1A7386.bPvoListOpen == FALSE)
    {
        RtxPrintMessage("No PVO loaded.");
        return;
    }

    RtxHideConsoleText();
    RunObjectPickLoop();
    RtxShowConsoleText();

    if (pvCursorSegmentRecord1A424C == NULL)
    {
        RtxPrintMessage("No object selected.");
        return;
    }

    iDeleteAnswer = DeletePvoPatchForPickedObject(pvCursorSegmentRecord1A424C);

    switch (iDeleteAnswer)
    {
        case 0:
        {
            RtxPrintMessage("Object removed from PVO.");
            break;
        }
        case 1:
        {
            RtxPrintMessage("Object not part of PVO.");
            break;
        }
        case 2:
        {
            RtxPrintMessage("Object not in patch.");
            break;
        }
        case 3:
        {
            RtxPrintMessage("PVO Patch List empty.");
            break;
        }
    }
}

#define KEY_ESCAPE 1
#define KEY_BACKSPACE 14
#define KEY_TAB 15
#define KEY_ENTER 28
#define KEY_CONSOLE_HOME 71
#define KEY_CONSOLE_UP 72
#define KEY_CONSOLE_PAGEUP 73
#define KEY_CONSOLE_LEFT 75
#define KEY_CONSOLE_RIGHT 77
#define KEY_CONSOLE_END 79
#define KEY_CONSOLE_DOWN 80
#define KEY_CONSOLE_PAGEDOWN 81
#define KEY_CONSOLE_DELETE 83
#define KEY_CONSOLE_EXIT 88

// Address: 0x0008A490
int RtxConsoleKey(void)
{
    LOG_INCOMPLETE_FUNCTION()

    char strTail[RTX_MESSAGE_LENGTH];
    char *pvTail;
    int iLength;
    int iKey;
    int i;

    iKey = ReadScanCode(ReadKeyboardState());

    if (iKey == KEY_CONSOLE_EXIT)
    {
        return -1;
    }

    if (iKey == 0)
    {
        perhaps_bRtxKeyRead1A5B40 = 0;

        return 0;
    }

    perhaps_bRtxKeyRead1A5B40 = 1;
    memset(strTail, 0, RTX_MESSAGE_LENGTH);

    switch (iKey)
    {
    case KEY_ESCAPE:
        bKeyboardDataFlag1A79AB = FALSE;
        recKeyboardData2055C0.rgKeyState[1] = 0;

        return -1;

    case KEY_BACKSPACE:
        if (recRtxMessageRowColumn1A5AFC.iColumn != 0 && bRtxMessageNew[recRtxMessageRowColumn1A5AFC.iRow] == 0)
        {
            if (strlen((char *)strsRtxMessages[recRtxMessageRowColumn1A5AFC.iRow]) == 1)
            {
                recRtxMessageRowColumn1A5AFC.iColumn = 0;
                *(char *)strsRtxMessages[recRtxMessageRowColumn1A5AFC.iRow] = ' ';
            }
            else
            {
                if (strlen((char *)strsRtxMessages[recRtxMessageRowColumn1A5AFC.iRow]) == (size_t)recRtxMessageRowColumn1A5AFC.iColumn)
                {
                    *(char *)(recRtxMessageRowColumn1A5AFC.iColumn + (char *)strsRtxMessages[recRtxMessageRowColumn1A5AFC.iRow] - 1) = 0;
                }
                else
                {
                    strcpy((char *)(recRtxMessageRowColumn1A5AFC.iColumn + (char *)strsRtxMessages[recRtxMessageRowColumn1A5AFC.iRow] - 1),
                           (char *)(recRtxMessageRowColumn1A5AFC.iColumn + (char *)strsRtxMessages[recRtxMessageRowColumn1A5AFC.iRow]));
                }

                --recRtxMessageRowColumn1A5AFC.iColumn;
            }
        }

        return 0;

    case KEY_TAB:
        if (bRtxMessageNew[recRtxMessageRowColumn1A5AFC.iRow] != 0)
        {
            return 0;
        }

        i = perhaps_dwRtxMessageRow1A5B04;

        for (;;)
        {
            if (--i < 0)
            {
                i = 512;
            }

            if (i == iRtxMessageIndex1A5AF0)
            {
                break;
            }

            if (bRtxMessageNew[i] == 0)
            {
                perhaps_dwRtxMessageRow1A5B04 = i;
                strcpy((char *)strsRtxMessages[recRtxMessageRowColumn1A5AFC.iRow], (char *)strsRtxMessages[i]);
                recRtxMessageRowColumn1A5AFC.iColumn = (int)strlen((char *)strsRtxMessages[recRtxMessageRowColumn1A5AFC.iRow]);

                return 0;
            }
        }

        strcpy((char *)strsRtxMessages[recRtxMessageRowColumn1A5AFC.iRow], " ");
        recRtxMessageRowColumn1A5AFC.iColumn = 0;
        perhaps_dwRtxMessageRow1A5B04 = recRtxMessageRowColumn1A5AFC.iRow;

        return 0;

    case KEY_ENTER:
        if (bRtxMessageNew[recRtxMessageRowColumn1A5AFC.iRow] == 2)
        {
            RtxConsolePoke();

            return 0;
        }

        if (bRtxMessageNew[recRtxMessageRowColumn1A5AFC.iRow] == 0)
        {
            RunRtxCheatCommand();
            RtxAdvanceMessageRing();

            return 0;
        }

        pvTail = (char *)strsRtxMessages[recRtxMessageRowColumn1A5AFC.iRow] + recRtxMessageRowColumn1A5AFC.iColumn;

        for (i = recRtxMessageRowColumn1A5AFC.iColumn; i > 0; --i)
        {
            if (*pvTail <= 32)
            {
                ++pvTail;

                break;
            }

            --pvTail;
        }

        if (*pvTail == '0' && tolower(pvTail[1]) == 'x')
        {
            RtxAdvanceMessageRing();
            ptrRtxHexValue1A5B58 = (char *)EvaluateValue(pvTail);
            RtxPrintMessage("hex 0x%p", ptrRtxHexValue1A5B58);
            strcpy(strRtxEvalBuffer1A6179, " \n ");
            RtxHexCommand(strRtxEvalBuffer1A6179);
            RtxAdvanceMessageRing();

            return 0;
        }

        if (recRtxMessageRowColumn1A5AFC.iRow == iRtxMessageIndex1A5AF8)
        {
            return 0;
        }

        if (++recRtxMessageRowColumn1A5AFC.iRow >= 512)
        {
            recRtxMessageRowColumn1A5AFC.iRow = 0;
        }

        iLength = (int)strlen((char *)strsRtxMessages[recRtxMessageRowColumn1A5AFC.iRow]);

        if (iLength < recRtxMessageRowColumn1A5AFC.iColumn)
        {
            recRtxMessageRowColumn1A5AFC.iColumn = iLength - 1;
        }

        if (recRtxMessageRowColumn1A5AFC.iColumn < 0)
        {
            recRtxMessageRowColumn1A5AFC.iColumn = 0;
        }

        RtxRefreshConsoleLine(iLength);

        return 0;

    case KEY_CONSOLE_HOME:
        if (recRtxMessageRowColumn1A5AFC.iColumn != 0)
        {
            recRtxMessageRowColumn1A5AFC.iColumn = 0;
        }
        else
        {
            iRtxMessageIndex1A5AF4 = iRtxMessageIndex1A5AF0;
            recRtxMessageRowColumn1A5AFC.iRow = iRtxMessageIndex1A5AF0;
            iLength = (int)strlen((char *)strsRtxMessages[iRtxMessageIndex1A5AF0]);

            if (iLength < recRtxMessageRowColumn1A5AFC.iColumn)
            {
                recRtxMessageRowColumn1A5AFC.iColumn = iLength - 1;
            }

            if (recRtxMessageRowColumn1A5AFC.iColumn < 0)
            {
                recRtxMessageRowColumn1A5AFC.iColumn = 0;
            }

            RtxUpdateRows();
        }

        return 0;

    case KEY_CONSOLE_UP:
        if (recRtxMessageRowColumn1A5AFC.iRow != iRtxMessageIndex1A5AF0)
        {
            if (recRtxMessageRowColumn1A5AFC.iRow == iRtxMessageIndex1A5AF4 && --iRtxMessageIndex1A5AF4 < 0)
            {
                iRtxMessageIndex1A5AF4 = 511;
            }

            if (--recRtxMessageRowColumn1A5AFC.iRow < 0)
            {
                recRtxMessageRowColumn1A5AFC.iRow = 511;
            }

            iLength = (int)strlen((char *)strsRtxMessages[recRtxMessageRowColumn1A5AFC.iRow]);

            if (iLength < recRtxMessageRowColumn1A5AFC.iColumn)
            {
                recRtxMessageRowColumn1A5AFC.iColumn = iLength - 1;
            }

            if (recRtxMessageRowColumn1A5AFC.iColumn < 0)
            {
                recRtxMessageRowColumn1A5AFC.iColumn = 0;
            }

            RtxRefreshConsoleLine(iLength);
        }

        return 0;

    case KEY_CONSOLE_PAGEUP:
        i = iRtxMessageIndex1A5AF4;

        while (iRtxMessageIndex1A5AF4 != iRtxMessageIndex1A5AF0 && perhaps_iRtxTopRow1A5B0C != i)
        {
            if (--iRtxMessageIndex1A5AF4 < 0)
            {
                iRtxMessageIndex1A5AF4 = 511;
            }

            if (--recRtxMessageRowColumn1A5AFC.iRow < 0)
            {
                recRtxMessageRowColumn1A5AFC.iRow = 511;
            }

            RtxUpdateRows();
        }

        iLength = (int)strlen((char *)strsRtxMessages[recRtxMessageRowColumn1A5AFC.iRow]);

        if (iLength < recRtxMessageRowColumn1A5AFC.iColumn)
        {
            recRtxMessageRowColumn1A5AFC.iColumn = iLength - 1;
        }

        if (recRtxMessageRowColumn1A5AFC.iColumn < 0)
        {
            recRtxMessageRowColumn1A5AFC.iColumn = 0;
        }

        RtxRefreshConsoleLine(iLength);

        return 0;

    case KEY_CONSOLE_LEFT:
        if (recRtxMessageRowColumn1A5AFC.iColumn > 0)
        {
            --recRtxMessageRowColumn1A5AFC.iColumn;
        }

        RtxRefreshConsoleLine(recRtxMessageRowColumn1A5AFC.iColumn);

        return 0;

    case KEY_CONSOLE_RIGHT:
        iLength = (int)strlen((char *)strsRtxMessages[recRtxMessageRowColumn1A5AFC.iRow]);

        if ((size_t)iLength > (size_t)recRtxMessageRowColumn1A5AFC.iColumn)
        {
            ++recRtxMessageRowColumn1A5AFC.iColumn;
        }

        RtxRefreshConsoleLine(iLength);

        return 0;

    case KEY_CONSOLE_END:
        if ((int)strlen((char *)strsRtxMessages[recRtxMessageRowColumn1A5AFC.iRow]) - 1 == recRtxMessageRowColumn1A5AFC.iColumn)
        {
            recRtxMessageRowColumn1A5AFC.iRow = iRtxMessageIndex1A5AF8;
            RtxUpdateRows();
        }
        else
        {
            recRtxMessageRowColumn1A5AFC.iColumn = (int)strlen((char *)strsRtxMessages[recRtxMessageRowColumn1A5AFC.iRow]) - 1;
        }

        return 0;

    case KEY_CONSOLE_DOWN:
        if (recRtxMessageRowColumn1A5AFC.iRow == iRtxMessageIndex1A5AF8)
        {
            return 0;
        }

        if (++recRtxMessageRowColumn1A5AFC.iRow >= 512)
        {
            recRtxMessageRowColumn1A5AFC.iRow = 0;
        }

        iLength = (int)strlen((char *)strsRtxMessages[recRtxMessageRowColumn1A5AFC.iRow]);

        if (iLength < recRtxMessageRowColumn1A5AFC.iColumn)
        {
            recRtxMessageRowColumn1A5AFC.iColumn = iLength - 1;
        }

        if (recRtxMessageRowColumn1A5AFC.iColumn < 0)
        {
            recRtxMessageRowColumn1A5AFC.iColumn = 0;
        }

        RtxRefreshConsoleLine(iLength);

        return 0;

    case KEY_CONSOLE_PAGEDOWN:
        iRtxMessageIndex1A5AF4 += perhaps_iRtxVisibleRows1A5B10 - 1;

        if (--iRtxMessageIndex1A5AF4 < 0)
        {
            iRtxMessageIndex1A5AF4 = 511;
        }

        for (i = 2; i < perhaps_iRtxVisibleRows1A5B10 && recRtxMessageRowColumn1A5AFC.iRow != iRtxMessageIndex1A5AF8; ++i)
        {
            if (++recRtxMessageRowColumn1A5AFC.iRow >= 512)
            {
                recRtxMessageRowColumn1A5AFC.iRow = 0;
            }
        }

        iLength = (int)strlen((char *)strsRtxMessages[recRtxMessageRowColumn1A5AFC.iRow]);

        if (iLength < recRtxMessageRowColumn1A5AFC.iColumn)
        {
            recRtxMessageRowColumn1A5AFC.iColumn = iLength - 1;
        }

        if (recRtxMessageRowColumn1A5AFC.iColumn < 0)
        {
            recRtxMessageRowColumn1A5AFC.iColumn = 0;
        }

        RtxRefreshConsoleLine(RtxUpdateRows());

        return 0;

    case KEY_CONSOLE_DELETE:
        if ((int)strlen((char *)strsRtxMessages[recRtxMessageRowColumn1A5AFC.iRow]) != recRtxMessageRowColumn1A5AFC.iColumn && bRtxMessageNew[recRtxMessageRowColumn1A5AFC.iRow] == 0)
        {
            if (strlen((char *)strsRtxMessages[recRtxMessageRowColumn1A5AFC.iRow]) > 1)
            {
                strcpy((char *)(recRtxMessageRowColumn1A5AFC.iColumn + (char *)strsRtxMessages[recRtxMessageRowColumn1A5AFC.iRow]),
                       (char *)(recRtxMessageRowColumn1A5AFC.iColumn + (char *)strsRtxMessages[recRtxMessageRowColumn1A5AFC.iRow] + 1));
            }
            else
            {
                recRtxMessageRowColumn1A5AFC.iColumn = 0;
                *(char *)strsRtxMessages[recRtxMessageRowColumn1A5AFC.iRow] = ' ';
            }
        }

        return 0;

    default:
        if (bRtxMessageNew[recRtxMessageRowColumn1A5AFC.iRow] == 0)
        {
            iKey = TranslateScanCode(iKey) & 0xFF;

            if (iKey < 0x20)
            {
                return iKey;
            }

            if (strlen((char *)strsRtxMessages[recRtxMessageRowColumn1A5AFC.iRow]) >= 0x64)
            {
                return 0;
            }

            strcpy(strTail, (char *)(recRtxMessageRowColumn1A5AFC.iColumn + (char *)strsRtxMessages[recRtxMessageRowColumn1A5AFC.iRow]));
            *(char *)(recRtxMessageRowColumn1A5AFC.iColumn + (char *)strsRtxMessages[recRtxMessageRowColumn1A5AFC.iRow]) = (char)iKey;
            *(char *)(recRtxMessageRowColumn1A5AFC.iColumn + (char *)strsRtxMessages[recRtxMessageRowColumn1A5AFC.iRow] + 1) = 0;

            if (*strTail != 0)
            {
                strcat((char *)strsRtxMessages[recRtxMessageRowColumn1A5AFC.iRow], strTail);
            }

            strTail[100] = 0;

            if (recRtxMessageRowColumn1A5AFC.iColumn < 100)
            {
                ++recRtxMessageRowColumn1A5AFC.iColumn;
            }
        }

        return 0;
    }
}

// Address: 0x00086F82
void OpenRtx(char *strFileName)
{
    LOG_INCOMPLETE_FUNCTION()

    RtxEntry *pvEntry;
    int i;

    Log("GENERAL.LOG", "OpenRtx(%s) Entry", strFileName);
    CloseRtx();
    if (strFileName != NULL && *strFileName != 0)
    {
        strcpy(strRtxOpenFile, strFileName);
        bRtxOpen1A5ACE = TRUE;
        pvRtxChunkList1A5ADA = ReadChunkFile(strFileName);
        for (i = 0; i < RTX_ENTRY_COUNT; ++i)
        {
            pvEntry = (RtxEntry *)AllocateMemory(sizeof(RtxEntry));
            pvEntry->pNext = pvRtxChain1A5AD6;
            pvRtxChain1A5AD6 = pvEntry;
            pvEntry->strText = NULL;
            pvEntry->pvSoundEffect = NULL;
            pvEntry->wSoundHandle = -1;
            pvEntry->bUnknown4 = 0;
            pvEntry->bInUse = FALSE;
        }
        Log("GENERAL.LOG", "OpenRtx(%s) Exit", strFileName);
    }
}

// Address: 0x00087076
void CloseRtx()
{
    LOG_INCOMPLETE_FUNCTION()

    RtxEntry *pvEntry;
    RtxEntry *pvNextEntry;
    RtxChunk *pChunk;
    RtxChunk *pNextChunk;

    Log("GENERAL.LOG", "CloseRtx() Entry");
    RtxRefreshChain();
    for (pvEntry = pvRtxChain1A5AD6; pvEntry != NULL; pvEntry = pvNextEntry)
    {
        pvNextEntry = pvEntry->pNext;
        FreeMemory(pvEntry);
    }
    for (pChunk = pvRtxChunkList1A5ADA; pChunk != NULL; pChunk = pNextChunk)
    {
        pNextChunk = pChunk->pNext;
        FreeMemory(pChunk);
    }
    memset(strRtxOpenFile, 0, RTX_OPEN_FILE_CLEAR_LENGTH);
    dwRtxUnknown1A5AD2 = 0;
    pvRtxChain1A5AD6 = NULL;
    bRtxOpen1A5ACE = FALSE;
    pvRtxChunkList1A5ADA = NULL;
    Log("GENERAL.LOG", "CloseRtx() Exit");
}

// Address: 0x00087368
RtxEntry *GetRtx(int iLabel)
{
    LOG_INCOMPLETE_FUNCTION()

    char strLabel[5] = "";
    RtxEntry *pvEntry;
    FILE *file;
    int bSoundFlag;
    int iLength;

    Log("GENERAL.LOG", "GetRtx( %d ) Entry", iLabel);

    if (bRtxOpen1A5ACE == FALSE)
    {
        Log("GENERAL.LOG", "GetRtx( %d ) Exit, rtx system closed", iLabel);
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "rtx.c");
        SysExit(145);
        return NULL;
    }

    for (pvEntry = pvRtxChain1A5AD6; pvEntry != NULL; pvEntry = pvEntry->pNext)
    {
        if (pvEntry->iLabel == iLabel)
        {
            pvEntry->bInUse = TRUE;
            pvEntry->iFrameCountdown = 8;
            return pvEntry;
        }
    }

    for (pvEntry = pvRtxChain1A5AD6; pvEntry != NULL && pvEntry->bInUse != FALSE; pvEntry = pvEntry->pNext)
    {
    }

    if (pvEntry == NULL)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "rtx.c");
        SysExit(147);
    }

    strLabel[3] = (char)tolower((iLabel >> 24) & 0xFF);
    strLabel[2] = (char)tolower((iLabel >> 16) & 0xFF);
    strLabel[1] = (char)tolower((iLabel >> 8) & 0xFF);
    strLabel[0] = (char)tolower(iLabel & 0xFF);

    Log("GENERAL.LOG", "GetRtx( %d ) Opening the RTX file %s", iLabel, strRtxOpenFile);

    file = fopenRedguard(strRtxOpenFile, "rb");

    if (file == NULL)
    {
        strcpy(strSourceCodeFile, strRtxOpenFile);
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "rtx.c");
        SysExit(146);
        return NULL;
    }

    Log("GENERAL.LOG", "GetRtx( %d ) Finding RTX chunk \"%s\"", iLabel, strLabel);

    if (FindRtxChunk(strLabel, file) == 0)
    {
        strLastLabelUsed = (char *)AllocateMemory(5);
        memset(strLastLabelUsed, 0, 5);
        memcpy(strLastLabelUsed, &iLabel, 4);
        CloseFile(file);
        Log("GENERAL.LOG", "GetRtx( %d ) Exit, RTX found", iLabel);
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "rtx.c");
        SysExit(144);
        return NULL;
    }

    Log("GENERAL.LOG", "GetRtx( %d ) Loading RTX chunk", iLabel);

    fgetc(file);
    bSoundFlag = fgetc(file);
    pvEntry->iLabel = iLabel;
    pvEntry->wSoundHandle = -1;
    pvEntry->bUnknown4 = 0;
    pvEntry->bInUse = TRUE;
    pvEntry->iFrameCountdown = 8;
    iLength = ReadFileInt(file);

    if (pvEntry->strText != NULL)
    {
        FreeMemory(pvEntry->strText);
    }

    pvEntry->strText = (char *)AllocateMemory(iLength + 1);
    memset(pvEntry->strText, 0, iLength + 1);
    ReadBlock(pvEntry->strText, iLength, file);

    if (pvEntry->pvSoundEffect != NULL)
    {
        StopSoundEffect(pvEntry->pvSoundEffect);
        pvEntry->wSoundHandle = -1;
    }

    if (bSoundFlag != 0)
    {
        pvEntry->pvSoundEffect = OpenRtxSample(file, iSystemFidelity);

        if (pvEntry->pvSoundEffect != NULL)
        {
            SetFirstSoundEffectHandle(0);
            pvEntry->wSoundHandle = (int16_t)StartSoundEffect(pvEntry->pvSoundEffect, 0, 0, SOUND_EFFECT_CENTER_PAN);
            SetFirstSoundEffectHandle(SOUND_EFFECT_SEARCH_START_INDEX);
        }
    }
    else
    {
        pvEntry->pvSoundEffect = NULL;
    }

    CloseFile(file);
    Log("GENERAL.LOG", "GetRtx( %d ) Exit, RTX found", iLabel);

    return pvEntry;
}

// Address: 0x0008713F
int FindRtxChunk(char *strLabel, FILE *file)
{
    LOG_INCOMPLETE_FUNCTION()

    RtxChunk *pChunk;

    Log("GENERAL.LOG", "FindRtxChunk( %s, %p ) Entry", strLabel, file);

    pChunk = pvRtxChunkList1A5ADA;

    while (TRUE)
    {
        if (pChunk == NULL)
        {
            Log("GENERAL.LOG", "FindRtxChunk( %s, %p ) Exit, chunk not found", strLabel, file);
            return FALSE;
        }

        if (stricmp(strLabel, pChunk->strTag) == 0)
        {
            break;
        }

        pChunk = pChunk->pNext;
    }

    Log("GENERAL.LOG", "FindRtxChunk( %s, %p ) Exit, found at position %d", strLabel, file, pChunk->iPosition09);

    if (fseek(file, pChunk->iPosition09, SEEK_SET) != 0)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "rtx.c");
        SysExit(149);
    }

    return pChunk->iValue0D;
}

// Address: 0x00087727
RtxEntry *GetRtxEntryWithSound(int iLabel)
{
    LOG_INCOMPLETE_FUNCTION()

    RtxEntry *pvEntry;

    pvEntry = GetRtx(iLabel);
    if (pvEntry == NULL)
    {
        return NULL;
    }

    iLastRtxLabel1F323C = pvEntry->iLabel;

    if (pvEntry->pvSoundEffect == NULL || pvEntry->wSoundHandle != -1)
    {
        return pvEntry;
    }

    SetFirstSoundEffectHandle(0);
    pvEntry->wSoundHandle = (int16_t)StartSoundEffect(pvEntry->pvSoundEffect, 0, 0, SOUND_EFFECT_CENTER_PAN);
    SetFirstSoundEffectHandle(SOUND_EFFECT_SEARCH_START_INDEX);

    return pvEntry;
}

// Address: 0x000877BC
// Address: 0x000877BC
static int GetRtxSoundEffectLengthMs(SOUNDEFFECT *pvSoundEffect)
{
    LOG_INCOMPLETE_FUNCTION()

    int iBits = 16;
    int iChannels = 1;

    switch (pvSoundEffect->Format)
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

        case DIG_F_STEREO_16:
            iBits = 16;
            iChannels = 2;
            break;
    }

    return (pvSoundEffect->Length << 8) / (iChannels * (iBits >> 3) * pvSoundEffect->Rate);
}

// Address: 0x00087881
SOUNDEFFECT *OpenRtxSample(FILE *file, int iFidelity)
{
    LOG_INCOMPLETE_FUNCTION()

    SOUNDEFFECT *pvSoundEffect;
    short *pwData;
    char *pbData;
    char *pvData;
    int iRemaining;

    Log("GENERAL.LOG", "OpenRtxSample( %p, %d ) Entry", file, iFidelity);

    if (bSoundSystemStarted1A76A8 == FALSE)
    {
        Log("GENERAL.LOG", "OpenRtxSample( %p, %d ) Exit, sound system closed", file, iFidelity);
        return NULL;
    }


    pvSoundEffect = (SOUNDEFFECT *)AllocateMemoryChecked(sizeof(SOUNDEFFECT), iFidelity);
    memset(pvSoundEffect, 0, sizeof(SOUNDEFFECT));
    ReadBlock((char *)pvSoundEffect, 0x1A, file);
    fgetc(file);

    switch (iFidelity)
    {
        case 0:

            pvData = (char *)AIL_mem_alloc_lock((U32)pvSoundEffect->Length);
            pvSoundEffect->pvData = pvData;
            ReadBlock(pvData, (size_t)pvSoundEffect->Length, file);
            break;

        case 1:
            if (pvSoundEffect->Format == DIG_F_STEREO_16)
            {

                pwData = (short *)AIL_mem_alloc_lock((U32)(pvSoundEffect->Length / 2));
                pvSoundEffect->pvData = (char *)pwData;
                iRemaining = pvSoundEffect->Length;

                do
                {
                    *pwData++ = ReadFileShort(file);
                    *pwData++ = ReadFileShort(file);
                    iRemaining -= 4;

                    if (iRemaining <= 0)
                    {
                        break;
                    }

                    ReadFileInt(file);
                    iRemaining -= 4;
                } while (iRemaining > 0);

                pvSoundEffect->Length /= 2;
                pvSoundEffect->Rate /= 2;
            }
            else if (pvSoundEffect->Format == DIG_F_MONO_16)
            {

                pwData = (short *)AIL_mem_alloc_lock((U32)(pvSoundEffect->Length / 2));
                pvSoundEffect->pvData = (char *)pwData;
                iRemaining = pvSoundEffect->Length;

                do
                {
                    *pwData++ = ReadFileShort(file);
                    iRemaining -= 2;

                    if (iRemaining <= 0)
                    {
                        break;
                    }

                    ReadFileShort(file);
                    iRemaining -= 2;
                } while (iRemaining > 0);

                pvSoundEffect->Length /= 2;
                pvSoundEffect->Rate /= 2;
            }
            else
            {
                goto RAW;
            }
            break;

        case 2:
            if (pvSoundEffect->Format == DIG_F_STEREO_16)
            {

                pbData = (char *)AIL_mem_alloc_lock((U32)(pvSoundEffect->Length / 2));
                pvSoundEffect->pvData = pbData;
                iRemaining = pvSoundEffect->Length;

                do
                {
                    *pbData++ = (char)((unsigned short)ReadFileShort(file) >> 8);
                    *pbData++ = (char)((unsigned short)ReadFileShort(file) >> 8);
                    iRemaining -= 4;
                } while (iRemaining > 0);

                pvSoundEffect->Length /= 2;
                pvSoundEffect->Format = DIG_F_STEREO_8;
            }
            else if (pvSoundEffect->Format == DIG_F_MONO_16)
            {

                pbData = (char *)AIL_mem_alloc_lock((U32)(pvSoundEffect->Length / 2));
                pvSoundEffect->pvData = pbData;
                iRemaining = pvSoundEffect->Length;

                do
                {
                    *pbData++ = (char)((unsigned short)ReadFileShort(file) >> 8);
                    iRemaining -= 2;
                } while (iRemaining > 0);

                pvSoundEffect->Length /= 2;
                pvSoundEffect->Format = DIG_F_MONO_8;
            }
            else
            {
                goto RAW;
            }
            break;

        case 3:
            if (pvSoundEffect->Format == DIG_F_STEREO_16)
            {

                pbData = (char *)AIL_mem_alloc_lock((U32)(pvSoundEffect->Length / 4));
                pvSoundEffect->pvData = pbData;
                iRemaining = pvSoundEffect->Length;

                do
                {
                    *pbData++ = (char)((unsigned short)ReadFileShort(file) >> 8);
                    *pbData++ = (char)((unsigned short)ReadFileShort(file) >> 8);
                    iRemaining -= 4;

                    if (iRemaining <= 0)
                    {
                        break;
                    }

                    ReadFileInt(file);
                    iRemaining -= 4;
                } while (iRemaining > 0);

                pvSoundEffect->Length /= 4;
                pvSoundEffect->Rate /= 2;
                pvSoundEffect->Format = DIG_F_STEREO_8;
            }
            else if (pvSoundEffect->Format == DIG_F_MONO_16)
            {

                pbData = (char *)AIL_mem_alloc_lock((U32)(pvSoundEffect->Length / 4));
                pvSoundEffect->pvData = pbData;
                iRemaining = pvSoundEffect->Length;

                do
                {
                    *pbData++ = (char)((unsigned short)ReadFileShort(file) >> 8);
                    iRemaining -= 2;

                    if (iRemaining <= 0)
                    {
                        break;
                    }

                    ReadFileShort(file);
                    iRemaining -= 2;
                } while (iRemaining > 0);

                pvSoundEffect->Length /= 4;
                pvSoundEffect->Rate /= 2;
                pvSoundEffect->Format = DIG_F_MONO_8;
            }
            else if (pvSoundEffect->Format == DIG_F_STEREO_8)
            {

                pbData = (char *)AIL_mem_alloc_lock((U32)(pvSoundEffect->Length / 2));
                pvSoundEffect->pvData = pbData;
                iRemaining = pvSoundEffect->Length;

                do
                {
                    *pbData++ = (char)fgetc(file);
                    *pbData++ = (char)fgetc(file);
                    iRemaining -= 2;

                    if (iRemaining <= 0)
                    {
                        break;
                    }

                    ReadFileShort(file);
                    iRemaining -= 2;
                } while (iRemaining > 0);

                pvSoundEffect->Length /= 2;
                pvSoundEffect->Rate /= 2;
            }
            else
            {

                pbData = (char *)AIL_mem_alloc_lock((U32)(pvSoundEffect->Length / 2));
                pvSoundEffect->pvData = pbData;
                iRemaining = pvSoundEffect->Length;

                do
                {
                    *pbData++ = (char)fgetc(file);
                    iRemaining -= 1;

                    if (iRemaining <= 0)
                    {
                        break;
                    }

                    fgetc(file);
                    iRemaining -= 1;
                } while (iRemaining > 0);

                pvSoundEffect->Length /= 2;
                pvSoundEffect->Rate /= 2;
            }
            break;

        case 4:
            if (pvSoundEffect->Format == DIG_F_STEREO_16)
            {

                pbData = (char *)AIL_mem_alloc_lock((U32)(pvSoundEffect->Length / 8));
                pvSoundEffect->pvData = pbData;
                iRemaining = pvSoundEffect->Length;

                do
                {
                    *pbData++ = (char)((unsigned short)ReadFileShort(file) >> 8);
                    ReadFileShort(file);
                    iRemaining -= 4;

                    if (iRemaining <= 0)
                    {
                        break;
                    }

                    ReadFileInt(file);
                    iRemaining -= 4;
                } while (iRemaining > 0);

                pvSoundEffect->Length /= 8;
                pvSoundEffect->Rate /= 2;
                pvSoundEffect->Format = DIG_F_MONO_8;
            }
            else if (pvSoundEffect->Format == DIG_F_MONO_16)
            {

                pbData = (char *)AIL_mem_alloc_lock((U32)(pvSoundEffect->Length / 4));
                pvSoundEffect->pvData = pbData;
                iRemaining = pvSoundEffect->Length;

                do
                {
                    *pbData++ = (char)((unsigned short)ReadFileShort(file) >> 8);
                    iRemaining -= 2;

                    if (iRemaining <= 0)
                    {
                        break;
                    }

                    ReadFileShort(file);
                    iRemaining -= 2;
                } while (iRemaining > 0);

                pvSoundEffect->Length /= 4;
                pvSoundEffect->Rate /= 2;
                pvSoundEffect->Format = DIG_F_MONO_8;
            }
            else if (pvSoundEffect->Format == DIG_F_STEREO_8)
            {

                pbData = (char *)AIL_mem_alloc_lock((U32)(pvSoundEffect->Length / 4));
                pvSoundEffect->pvData = pbData;
                iRemaining = pvSoundEffect->Length;

                do
                {
                    *pbData++ = (char)fgetc(file);
                    fgetc(file);
                    iRemaining -= 2;

                    if (iRemaining <= 0)
                    {
                        break;
                    }

                    ReadFileShort(file);
                    iRemaining -= 2;
                } while (iRemaining > 0);

                pvSoundEffect->Length /= 4;
                pvSoundEffect->Rate /= 2;
                pvSoundEffect->Format = DIG_F_MONO_8;
            }
            else
            {

                pbData = (char *)AIL_mem_alloc_lock((U32)(pvSoundEffect->Length / 2));
                pvSoundEffect->pvData = pbData;
                iRemaining = pvSoundEffect->Length;

                do
                {
                    *pbData++ = (char)fgetc(file);
                    iRemaining -= 1;

                    if (iRemaining <= 0)
                    {
                        break;
                    }

                    fgetc(file);
                    iRemaining -= 1;
                } while (iRemaining > 0);

                pvSoundEffect->Length /= 2;
                pvSoundEffect->Rate /= 2;
            }
            break;

        default:
        RAW:

            pvData = (char *)AIL_mem_alloc_lock((U32)pvSoundEffect->Length);
            pvSoundEffect->pvData = pvData;
            ReadBlock(pvData, (size_t)pvSoundEffect->Length, file);
            break;
    }

    pvSoundEffect->LengthMs = GetRtxSoundEffectLengthMs(pvSoundEffect);
    Log("GENERAL.LOG", "OpenRtxSample( %p, %d ) Exit, sound opened at %p", file, iFidelity, pvSoundEffect);

    return pvSoundEffect;
}

// Address: 0x000C1038
const char *SelectString(int bCondition, const char *strTrue, const char *strFalse)
{
    LOG_INCOMPLETE_FUNCTION()

    if (bCondition == 0)
    {
        return strFalse;
    }

    return strTrue;
}

// Address: 0x0008B5D0
void RtxShowCommand(char *strValue)
{
    LOG_INCOMPLETE_FUNCTION()

    PcCapsStructure *caps = &gsPcCapsStructure;
    char *strKey = ParseReadKey(strValue);

    if (strcmp(strKey, "all") == 0)
    {
        RtxShowCommand("memory");
        RtxShowCommand("world");
        RtxShowCommand("video");
        RtxShowCommand("objects");
        RtxShowCommand("player");
        RtxShowCommand("xngine");
        RtxShowCommand("ai");
        RtxShowCommand("3d");
        RtxShowCommand("library");

        return;
    }

    if (strcmp(strKey, "rain") == 0)
    {
        if (bRainSystemOpen1A6FAF == 0)
        {
            RtxPrintMessage("Rain system is closed.\n");

            return;
        }

        RtxPrintMessage("Rain system open with %d entries, model 0x%p.", iRainDropCount200CB4, pvRainDropSubBlock200CA4);
        RtxPrintMessage(
            "Total of %d used entries, start %d (%d), end %d, (%d).",
            iRainSpawnedCount200CA8,
            iRainStartPlaneSHL8200CAC >> 8,
            iRainStartPlaneSHL8200CAC,
            iRainEndPlaneSHL8200CB0 >> 8,
            iRainEndPlaneSHL8200CB0);

        if (iRainSpawnedCount200CA8 == 0)
        {
            return;
        }

        RtxPrintMessage("Fisrt used entry:");

        RainDropRecord *pvRainDrop = pvRainDropArray1A6FAB;
        int iEntry = 0;
        while (iEntry < iRainDropCount200CB4 && pvRainDrop->bActive == 0)
        {
            ++pvRainDrop;
            ++iEntry;
        }

        if (iEntry == iRainDropCount200CB4)
        {
            RtxPrintMessage("ERROR! Can't find any active entries");

            return;
        }

        RtxPrintMessage(
            "Entry %d at (%d,%d,%d), speed %d",
            iEntry,
            pvRainDrop->recPosition.iX >> 8,
            pvRainDrop->recPosition.iY >> 8,
            pvRainDrop->recPosition.iZ >> 8,
            pvRainDrop->iVelocity);

        return;
    }

    if (strcmp(strKey, "marker") == 0)
    {
        char *strMarkerKey = ParseReadKey(ParseReadValue(strValue));

        if (strMarkerKey == NULL || *strMarkerKey == 0)
        {
            ShowMarkerReport();

            return;
        }

        if (strcmp(strMarkerKey, "flats") != 0)
        {
            RtxPrintMessage("Unknown marker command");

            return;
        }

        if (iDebugDisplayMarkers != 0)
        {
            iDebugDisplayMarkers = 0;
            RtxPrintMessage("Marker display disabled");
        }
        else
        {
            iDebugDisplayMarkers = 1;
            RtxPrintMessage("Marker display enabled");
        }

        return;
    }

    if (strcmp(strKey, "remap") == 0)
    {
        if (iMapRemapQueueCount == 0)
        {
            RtxPrintMessage("No objects found in remap list");

            return;
        }

        RtxPrintMessage("Remap object list\n");

        for (int i = 0; i < iMapRemapQueueCount; ++i)
        {
            if (rgpvMapRemapQueue[i] != NULL)
            {
                ShowObjectRecord(rgpvMapRemapQueue[i]);
            }
        }

        RtxPrintMessage("\nTotal of %d objects found.", iMapRemapQueueCount);

        return;
    }

    if (strcmp(strKey, "free") == 0)
    {
        RtxPrintMessage("Largest free block|4%s", FormatByteSize(GetLargestFreeBlock()));
        RtxPrintMessage("Using near heap|4%s", FormatByteSize((unsigned int)_memavl()));
        RtxPrintMessage("Using max near heap|4%s", FormatByteSize((unsigned int)_memmax()));
        RtxPrintMessage("Manager using|4%s", FormatByteSize(dw3DManagerHeapBytes1E9EE4));

        return;
    }

    if (strcmp(strKey, "memory") == 0)
    {
        RtxPrintMessage("Memory Information:");
        RtxPrintMessage("Free memory on startup|3%d bytes.", dwFreeMemoryOnStartup);
        RtxPrintMessage("Free memory now|3%d bytes.", dwFreeMemoryNow);
        RtxPrintMessage("Used memory now|3%d bytes.", dwUsedMemoryNow);
        RtxPrintMessage("Peak memory used|3%d bytes.", dwPeakMemoryUsed);
        RtxPrintMessage("\nReported by DPMI on startup:");
        RtxPrintMessage("Max unlocked|3%d bytes.", recDpmiMemoryStatistics205150.dwMaxUnlockedBytesOnStartup);
        RtxPrintMessage("Max lockable|3%d bytes.", recDpmiMemoryStatistics205150.dwMaxLocableBytesOnStartup);
        RtxPrintMessage("Total linear|3%d bytes.", recDpmiMemoryStatistics205150.dwTotalLinearBytesOnStartup);
        RtxPrintMessage("Free linear|3%d bytes.", recDpmiMemoryStatistics205150.dwFreeLinearBytesOnStartup);
        RtxPrintMessage("Total physical|3%d bytes.", recDpmiMemoryStatistics205150.dwTotalPhysicalBytesOnStartup);
        RtxPrintMessage("Physical free|3%d bytes.", recDpmiMemoryStatistics205150.dwPhysicalFreeBytesOnStartup);
        RtxPrintMessage("Total free|3%d bytes.", recDpmiMemoryStatistics205150.dwTotalFreeBytesOnStartup);
        RtxPrintMessage("Free virtual|3%d bytes.", recDpmiMemoryStatistics205150.dwFreeVirtualBytesOnStartup);

        if (iHeapManagerMode1A7704 == 0)
        {
            RtxPrintMessage("Configure the heap manager for more detailed information.");

            return;
        }

        RtxPrintMessage("\nManagement mode|2%d", iHeapManagerMode1A7704);
        RtxPrintMessage("Memory used|2%d bytes", dwUsedMemoryNow);
        RtxPrintMessage("Total allocations|2%d", dwTotalAllocations);
        RtxPrintMessage("Total frees|2%d", dwTotalFrees);
        RtxPrintMessage("Free heap pointers|2%d", iHeapPointerCount);
        RtxPrintMessage("Max heap pointers|2%d", iHeapPointerCapacity);
        RtxPrintMessage("Max memory used|2%d bytes", dwPeakMemoryUsed);
        RtxPrintMessage("Max allocations|2%d bytes", dwMaxAllocations);
        RtxPrintMessage("Max frees|2%d bytes", dwMaxFrees);

        return;
    }

    if (strcmp(strKey, "world") == 0)
    {
        WorldData *recWorld = &rgWorldData1E05B8[recWorldLoadState1A3F58.iWorldNumber];

        RtxPrintMessage("World Information:");
        RtxPrintMessage("Map_file|2%s", recWorld->strMapName);
        RtxPrintMessage("World_file|2%s", recWorld->strWorld);
        RtxPrintMessage("Redbook_track|2%d", recWorld->iRedbook);
        RtxPrintMessage("Palette|2%s", recWorld->strPalette);
        RtxPrintMessage("Shade|2%d", recWorld->iSunAngle);
        RtxPrintMessage("Haze|2%d", recWorld->iSunSkew);
        RtxPrintMessage("Sky|2%s", recWorld->strSkyfx);
        RtxPrintMessage("Background|2%d", (unsigned char)recWorld->bSkySpeed);
        RtxPrintMessage("Sun pos|2(%d,%d,%d)", recWorld->recSunColor.iRed, recWorld->recSunColor.iGreen, recWorld->recSunColor.iBlue);
        RtxPrintMessage("Sun light|2%d", *(int *)((char *)&recWorld->recSunColor.iBlue + 2) >> 16);
        RtxPrintMessage("Ambient light|2%d", *(int *)&recWorld->recSunColor.wAlpha >> 16);
        RtxPrintMessage(
            "Tint|2(%d,%d,%d)",
            *(int *)&recWorld->wAmbientFx >> 16,
            *(int *)&recWorld->recAmbientRgb.wRed >> 16,
            *(int *)&recWorld->recAmbientRgb.wGreen >> 16);
        RtxPrintMessage("Node file[0]|2%s", recWorld->rgstrNodeMap[0]);
        RtxPrintMessage("Fog RGB:|2%d %d %d", recWorld->recFogColor.iRed, recWorld->recFogColor.iGreen, recWorld->recFogColor.iBlue);
        RtxPrintMessage("Image RGB:|2%d %d %d", recWorld->recSunImageColor.iRed, recWorld->recSunImageColor.iGreen, recWorld->recSunImageColor.iBlue);
        RtxPrintMessage("Sun Scale:|2%d", *(int *)((char *)&recWorld->recSunImageColor.iBlue + 2) >> 16);
        RtxPrintMessage("Scape Shift:|2%d", *(int *)&recWorld->wSunScale >> 16);
        RtxPrintMessage("Sun Image 0:|2%d", (unsigned char)recWorld->strSunImage[0]);
        RtxPrintMessage("Sun Image 1:|2%d", (unsigned char)recWorld->strSunImage[1]);
        RtxPrintMessage("Sun Image 2:|2%d", (unsigned char)recWorld->strSunImage[2]);
        RtxPrintMessage("Sun Image 3:|2%d", (unsigned char)recWorld->strSunImage[3]);
        RtxPrintMessage("Sun Image 4:|2%d", (unsigned char)recWorld->strSunImage[4]);
        RtxPrintMessage("Sun Image 5:|2%d", (unsigned char)recWorld->strSunImage[5]);
        RtxPrintMessage("Sun Image 6:|2%d", (unsigned char)recWorld->strSunImage[6]);
        RtxPrintMessage("Sun Image 7:|2%d", (unsigned char)recWorld->strSunImage[7]);
        RtxPrintMessage("Sun Image 8:|2%d", (unsigned char)recWorld->strSunImage[8]);
        RtxPrintMessage("Sun Image 9:|2%d", (unsigned char)recWorld->strSunImage[9]);
        RtxPrintMessage("Sun Image 10:|2%d", (unsigned char)recWorld->strSunImage[10]);
        RtxPrintMessage("Sun Image 11:|2%d", (unsigned char)recWorld->strSunImage[11]);
        RtxPrintMessage("Sun Image 12:|2%d", (unsigned char)recWorld->strSunImage[12]);
        RtxPrintMessage("Sun Angle:|2%d", recWorld->iSunAngle);
        RtxPrintMessage("Sun Skew:|2%d", recWorld->iSunSkew);
        RtxPrintMessage("Sun RGB:|2%d", recWorld->recSunColor.iRed);
        RtxPrintMessage("Sky Scale:|2%d", recWorld->iSkyScale);
        RtxPrintMessage("Sky Level:|2%d", recWorld->iSkyLevel);
        RtxPrintMessage("Sky Speed:|2%d", (unsigned char)recWorld->bSkySpeed);
        RtxPrintMessage("Wave Amp:|2%d", recWorld->rgfltWave[0]);
        RtxPrintMessage("Wave Speed:|2%d", recWorld->rgfltWave[1]);
        RtxPrintMessage("Wave Freq:|2%d", recWorld->rgfltWave[2]);

        return;
    }

    if (strcmp(strKey, "video") == 0)
    {
        RtxPrintMessage("Video sub-system information:");
        RtxPrintMessage("System|2%d", iVideoSystemType1A32FC);
        RtxPrintMessage("Mode|2%d", iVideoMode1A3300);
        RtxPrintMessage("X resolution|2%d", iVideoXResolution1A3304);
        RtxPrintMessage("Y resolution|2%d", iVideoYResolution1A3308);
        RtxPrintMessage("Vesa version|2%d.%d", dwVesaVersion1A3310 >> 8, (unsigned char)dwVesaVersion1A3310);
        RtxPrintMessage("Linear Refresh|2%d", bLinearRefresh1A3329);
        RtxPrintMessage("Linear Address|2%p", pvLinearAddress2006F4);
        RtxPrintMessage("VBE open|2%d", bVbeOpen1A3320);
        RtxPrintMessage("VBE notify|2%s", strVbeNotify1A3324);

        return;
    }

    if (strcmp(strKey, "objects") == 0)
    {
        RtxPrintMessage("Object system information:");
        RtxPrintMessage("Objects|2%d|3%d bytes", recMapSystemState1A37AE.iTotalObjects, recMapSystemState1A37AE.iTotalObjectBytes);
        RtxPrintMessage("Statics|2%d|3%d bytes", recMapSystemState1A37AE.iTotalStatics, recMapSystemState1A37AE.iTotalStaticBytes);
        RtxPrintMessage("Lights|2%d|3%d bytes", recMapSystemState1A37AE.iTotalLights, recMapSystemState1A37AE.iTotalLightBytes);
        RtxPrintMessage("Flats|2%d|3%d bytes", recMapSystemState1A37AE.iTotalFlats, recMapSystemState1A37AE.iTotalFlatBytes);
        RtxPrintMessage("Codes|2%d|3%d bytes", recMapSystemState1A37AE.iTotalCodes, recMapSystemState1A37AE.iTotalCodeBytes);
        RtxPrintMessage("Light objects|2%d|3%d bytes", recMapSystemState1A37AE.iLightBlockCount1A37EA, recMapSystemState1A37AE.iLightBlockBytes1A380E);
        RtxPrintMessage("Flat objects|2%d|3%d bytes", recMapSystemState1A37AE.iFlatBlockCount1A37EE, recMapSystemState1A37AE.iFlatBlockBytes1A3812);
        RtxPrintMessage("3d models|2%d|3%d bytes", recMapSystemState1A37AE.iUnknown1A37F2, recMapSystemState1A37AE.iUnknown1A3816);
        RtxPrintMessage("Managed models|2%d|3%d bytes", recMapSystemState1A37AE.iUnknown1A37F6, recMapSystemState1A37AE.iUnknown1A381A);

        return;
    }

    if (strcmp(strKey, "player") == 0)
    {
        CombatRecord *pvCombat = pvPlayerObject->pvCombat;
        int bHoldingWeapon = (int)IsHoldingWeapon(pvPlayerObject);

        RtxPrintMessage("Player information");
        RtxPrintMessage(
            "Position|3(%d,%d,%d)\n|3(%d,%d,%d)",
            pvPlayerObject->recPosition.iX,
            pvPlayerObject->recPosition.iY,
            pvPlayerObject->recPosition.iZ,
            pvPlayerObject->recPosition.iX >> 8,
            pvPlayerObject->recPosition.iY >> 8,
            pvPlayerObject->recPosition.iZ >> 8);
        RtxPrintMessage(
            "Angle|3(%d,%d,%d)",
            pvPlayerObject->recAngle.iX,
            pvPlayerObject->recAngle.iY,
            pvPlayerObject->recAngle.iZ);
        RtxPrintMessage("Under block number|3%d",
                        GetUnderBlockNumber(pvPlayerObject->recPosition.iX >> 8, pvPlayerObject->recPosition.iZ >> 8));
        RtxPrintMessage(
            "Anim group.frame.real|3%d.%d.%d",
            pvPlayerObject->pvAiAnimation->iCurrentAnimation,
            pvPlayerObject->pvAiAnimation->iProgramCounter,
            pvPlayerObject->pvAiAnimation->bFramesPlayed);
        RtxPrintMessage(
            "Anim handle.frame|3%d.%d",
            pvPlayerObject->wCharacterAnimationHandle,
            pvPlayerObject->wCharacterAnimationFrame);
        RtxPrintMessage("Anim stop time|3%d", GetAnimationStopTime(pvPlayerObject));
        RtxPrintMessage("Group name|3%s", rgAnimationNames1A4290[pvPlayerObject->pvAiAnimation->iCurrentAnimation]);

        if (pvPlayerObject->pvAiAnimation->iNextAnimation != -1)
        {
            RtxPrintMessage("Group next|3%s", rgAnimationNames1A4290[pvPlayerObject->pvAiAnimation->iNextAnimation]);
        }

        RtxPrintMessage(
            "Combat line|3(%d,%d,%d)\n|3(%d,%d,%d)",
            pvCombat->recLineBot1C.iX,
            pvCombat->recLineBot1C.iY,
            pvCombat->recLineBot1C.iZ,
            pvCombat->recLineTop10.iX,
            pvCombat->recLineTop10.iY,
            pvCombat->recLineTop10.iZ);
        RtxPrintMessage(
            "Combat length|3%d",
            Distance(
                pvCombat->recLineBot1C.iX - pvCombat->recLineTop10.iX,
                pvCombat->recLineBot1C.iY - pvCombat->recLineTop10.iY,
                pvCombat->recLineBot1C.iZ - pvCombat->recLineTop10.iZ));
        RtxPrintMessage("Combat delay|3%d", pvCombat->iCombatDelay);
        RtxPrintMessage("Push count|3%d", iUnknown1EFC04);
        RtxPrintMessage(
            "Weapon %d, Item selected %p, Holding %d, hand %d",
            pvPlayerObject->pvFamily->rgFlag[0x17],
            pvActiveItem1A4211,
            bHoldingWeapon,
            pvPlayerObject->bTorchItemKey);
        RtxPrintMessage(
            "Hand pos (%d,%d,%d) Hand angle (%d,%d,%d)",
            pvPlayerObject->recSpawnPosition201.iX,
            pvPlayerObject->recSpawnPosition201.iY,
            pvPlayerObject->recSpawnPosition201.iZ,
            pvPlayerObject->recSpawnAngles20D.iX,
            pvPlayerObject->recSpawnAngles20D.iY,
            pvPlayerObject->recSpawnAngles20D.iZ);
        RtxPrintMessage(
            "Fall %d, jump %d, slide %d, extra %d, left %d, right %d",
            pvPlayerObject->bFallFlag,
            pvPlayerObject->bJumpState,
            pvPlayerObject->bSlideFlag,
            pvPlayerObject->bWeaponState,
            iUnknown1A4D1F,
            iUnknown1A4D23);

        return;
    }

    if (strcmp(strKey, "xngine") == 0)
    {
        RtxPrintMessage(
            "Camera position|2(%d,%d,%d)",
            recCameraState1DE95C.recSceneState.recPosition.iX >> 8,
            recCameraState1DE95C.recSceneState.recPosition.iY >> 8,
            recCameraState1DE95C.recSceneState.recPosition.iZ >> 8);
        RtxPrintMessage(
            "Camera angle|2(%d,%d,%d)",
            recCameraState1DE95C.recSceneState.recAngle.iX,
            recCameraState1DE95C.recSceneState.recAngle.iY,
            recCameraState1DE95C.recSceneState.recAngle.iZ);
        RtxPrintMessage(
            "Sun pos|2(%d,%d,%d)",
            recXngineSunDirection1A365D.iX,
            recXngineSunDirection1A365D.iY,
            recXngineSunDirection1A365D.iZ);
        RtxPrintMessage("Sun light|2%d", iXngineSunBrightness1A3669);
        RtxPrintMessage("game detail|2%d", iXngineGameDetail);
        RtxPrintMessage("Screen res|2%d", iXngineResolution1A367A);
        RtxPrintMessage("Texture heap|2%d", iXngineTextureKbytes);
        RtxPrintMessage("Scape active|2%d", (unsigned char)bWorldSystemOpen1A3671);
        RtxPrintMessage("Screen scale|2%d", iXngineScreenScale);
        RtxPrintMessage("Haze depth|2%d", iXngineHazeThicknessFromBackPlane);
        RtxPrintMessage("Clip xsize|2%d", iRenderHalfWidth1DD8B8);
        RtxPrintMessage("Clip ysize|2%d", iRenderHalfHeight1DD8C4);
        RtxPrintMessage("Perspective x|2%d", iRenderWidth1DD8B0);
        RtxPrintMessage("Perspective y|2%d", iRenderHeight1DD8B4);
        RtxPrintMessage("Ambient light|2%d", iXngineAmbientLight);
        RtxPrintMessage("Front plane|2%d", recXngineClipPlanes2009F0.iFrontPlaneSHL8);
        RtxPrintMessage("Back plane|2%d", recXngineClipPlanes2009F0.iBackPlaneSHL8);
        RtxPrintMessage("Haze depth|2%d", iXngineHazeThicknessFromBackPlane);
        RtxPrintMessage("Back colour|2%d", perhaps_bXngineHazeBackColour200A4A);
        RtxPrintMessage("Text Scale1|2%d", rec3dfxTextScalePair2006F8.iTextScaleA);
        RtxPrintMessage("Text Scale2|2%d", rec3dfxTextScalePair2006F8.iTextScaleB);
        RtxPrintMessage("Animation Scale1|2%d", rec3dfxTextScalePair2006F8.iAnimTextScaleA);
        RtxPrintMessage("Animation Scale2|2%d", rec3dfxTextScalePair2006F8.iAnimTextScaleB);

        return;
    }

    if (strcmp(strKey, "ai") == 0)
    {
        TaskScriptRecord1A2103 *pvScriptRecord = pvTaskScriptChain1A2103;

        if (pvScriptRecord == NULL)
        {
            RtxPrintMessage("No AI files loaded");

            return;
        }

        while (pvScriptRecord != NULL)
        {
            RtxPrintMessage(
                "(%d)%s|3script %p|5hook %p",
                pvScriptRecord->iUseCount,
                pvScriptRecord->strName,
                pvScriptRecord->pvScript,
                pvScriptRecord->pvOffset10);
            pvScriptRecord = pvScriptRecord->pNext;
        }

        return;
    }

    if (strcmp(strKey, "3d") == 0)
    {
        ResourceObjectBlockRecord *pvResourceBlock = pvGameResourceObjectBlock1A4D60;

        if (pvResourceBlock == NULL)
        {
            RtxPrintMessage("No rob files loaded");

            return;
        }

        RtxPrintMessage("ROB model heap:");

        while (pvResourceBlock != NULL)
        {
            if (pvResourceBlock->bRecordState == 2)
            {
                RtxPrintMessage("%s|2Managed|4faces %d|6frames %d", pvResourceBlock->strName, pvResourceBlock->iFaceCount, pvResourceBlock->iFrameCount);
            }
            else
            {
                RtxPrintMessage(
                    "%s|2header %p|4faces %d|6frames %d",
                    pvResourceBlock->strName,
                    &pvResourceBlock->recSubBlock,
                    pvResourceBlock->iFaceCount,
                    pvResourceBlock->iFrameCount);
            }

            pvResourceBlock = pvResourceBlock->pNext;
        }

        return;
    }

    if (strcmp(strKey, "library") == 0)
    {
        if (pLibraryRecord1A6196 == NULL || bLibraryOpen1A619E == 0)
        {
            RtxPrintMessage("The library is closed, or has no object information.");

            return;
        }

        RtxPrintMessage("The library holds information on %d objects:", iLibraryObjectCount1A619A);

        int iObject = 0;
        LibraryRecord *pvLibraryRecord = pLibraryRecord1A6196;
        while (pvLibraryRecord != NULL)
        {
            char *strScriptName = GetScriptName(pvLibraryRecord->pvObject->pvScript);
            char *strScriptFile = GetUppercaseFileNameAndExtension(strScriptName);

            RtxPrintMessage(
                "Object %d:|2\"%s\"|4id %d|5at 0x%p|7\"%s\"",
                iObject,
                pvLibraryRecord->strName,
                pvLibraryRecord->wSortKey,
                pvLibraryRecord->pvObject,
                strScriptFile);

            pvLibraryRecord = pvLibraryRecord->pNext;
            ++iObject;
        }

        return;
    }

    if (strcmp(strKey, "registry") == 0)
    {
        int iEntryCount = 0;
        tRegistryBlock *pvRegistryEntry = pvRegistryChain;
        while (pvRegistryEntry != NULL)
        {
            ++iEntryCount;
            pvRegistryEntry = pvRegistryEntry->pNext;
        }

        RtxPrintMessage("Registry contains %d entries with %d hits.", iEntryCount, iRegistryHits);
        RtxPrintMessage("%d 32-bit buffers are open with %d hits\n", i32BitBufferCount, i32BitBufferHits);
        RtxPrintMessage("%d files open", GetOpenFileCount());

        if (iDiskSystemFlags == 0)
        {
            RtxPrintMessage("The registry is not open.");

            return;
        }

        for (tRegistryBlock *pvArchive = pvRegistryChain; pvArchive != NULL; pvArchive = pvArchive->pNext)
        {
            RtxPrintMessage("Registry Archive %s|5%s", pvArchive->strArchivePath, pvArchive->strFileSpec);
        }

        return;
    }

    if (strcmp(strKey, "grid") == 0)
    {
        RtxPrintMessage("Total map system grids %d", iMapGridCount);

        char *strGridKey = ParseReadKey(ParseReadValue(strValue));

        if (strGridKey == NULL || *strGridKey == 0)
        {
            RtxPrintMessage("Use additional grid number to display individual grid contents, or use 'all'");

            return;
        }

        if (stricmp(strGridKey, "all") == 0)
        {
            PushLogMode(1);
            WriteLogHeader("GRID.LOG");

            int iObjectTotal = 0;
            int iGridTotal = 0;
            int iStaticTotal = 0;
            int iLightTotal = 0;
            int iFlatTotal = 0;
            int iCodeTotal = 0;

            for (int iGrid = 1; iGrid < iMapGridCount; ++iGrid)
            {
                MapGridRecord *pvGrid = rgpvMapGridChain[iGrid];

                if (pvGrid == NULL)
                {
                    continue;
                }

                ++iGridTotal;

                int iGridObjects = 0;
                ObjectRecord *pvGridObject = pvGrid->pvObjectChainHead;
                while (pvGridObject != NULL)
                {
                    if (iGridObjects == 0)
                    {
                        RtxPrintMessage("\nGrid number %d", iGrid);
                        Log("GRID.LOG", "\nGrid number %d", iGrid);
                    }

                    ShowObjectRecord(pvGridObject);
                    LogObjectRecord(pvGridObject, "GRID.LOG");

                    int iFlatChecksum = ComputeRecordChecksum((unsigned char *)pvGridObject->pvFlat, 20);
                    int iLightChecksum = ComputeRecordChecksum((unsigned char *)pvGridObject->pvLight, 41);
                    RtxPrintMessage("Checksums, flat %d, light %d", iFlatChecksum, iLightChecksum);
                    Log("GRID.LOG", "Checksums, flat %d, light %d", iFlatChecksum, iLightChecksum);

                    if (iFlatChecksum != 0)
                    {
                        FlatBlock *pvFlat = pvGridObject->pvFlat;
                        RtxPrintMessage("flat.enabled %d", pvFlat->bFlatOn);
                        Log("GRID.LOG", "flat.enabled %d", pvFlat->bFlatOn);
                        RtxPrintMessage("flat.idle_time %d", pvFlat->bFlatOffFrames);
                        Log("GRID.LOG", "flat.idle_time %d", pvFlat->bFlatOffFrames);
                        RtxPrintMessage("flat.offset.vx %d", pvFlat->recOffset.wX);
                        Log("GRID.LOG", "flat.offset.vx %d", pvFlat->recOffset.wX);
                        RtxPrintMessage("flat.offset.vy %d", pvFlat->recOffset.wY);
                        Log("GRID.LOG", "flat.offset.vy %d", pvFlat->recOffset.wY);
                        RtxPrintMessage("flat.offset.vz %d", pvFlat->recOffset.wZ);
                        Log("GRID.LOG", "flat.offset.vz %d", pvFlat->recOffset.wZ);
                        RtxPrintMessage("flat.texture %d", pvFlat->wTextureBits);
                        Log("GRID.LOG", "flat.texture %d", pvFlat->wTextureBits);
                        RtxPrintMessage("flat.frame %d", pvFlat->wCharacterAnimationFrame);
                        Log("GRID.LOG", "flat.frame %d", pvFlat->wCharacterAnimationFrame);
                        RtxPrintMessage("flat.end_frame %d", pvFlat->wAnimationEndFrame);
                        Log("GRID.LOG", "flat.end_frame %d", pvFlat->wAnimationEndFrame);
                        RtxPrintMessage("flat.start_frame %d", pvFlat->wAnimationStartFrame);
                        Log("GRID.LOG", "flat.start_frame %d", pvFlat->wAnimationStartFrame);
                        RtxPrintMessage("flat.speed %d", pvFlat->bAnimationSpeed);
                        Log("GRID.LOG", "flat.speed %d", pvFlat->bAnimationSpeed);
                        RtxPrintMessage("flat.repeat %d", pvFlat->bAnimationLoopFlag);
                        Log("GRID.LOG", "flat.repeat %d", pvFlat->bAnimationLoopFlag);
                    }

                    if (iLightChecksum != 0)
                    {
                        LightBlock *pvLight = pvGridObject->pvLight;
                        RtxPrintMessage("light.locked %d", pvLight->bLightOnRequest);
                        Log("GRID.LOG", "light.locked %d", pvLight->bLightOnRequest);
                        RtxPrintMessage("light.enabled %d", pvLight->bLightOn);
                        Log("GRID.LOG", "light.enabled %d", pvLight->bLightOn);
                        RtxPrintMessage("light.idle_time %d", pvLight->bLightOffFrames);
                        Log("GRID.LOG", "light.idle_time %d", pvLight->bLightOffFrames);
                        RtxPrintMessage("light.offset.vx %d", pvLight->recOffset.wX);
                        Log("GRID.LOG", "light.offset.vx %d", pvLight->recOffset.wX);
                        RtxPrintMessage("light.offset.vy %d", pvLight->recOffset.wY);
                        Log("GRID.LOG", "light.offset.vy %d", pvLight->recOffset.wY);
                        RtxPrintMessage("light.offset.vz %d", pvLight->recOffset.wZ);
                        Log("GRID.LOG", "light.offset.vz %d", pvLight->recOffset.wZ);
                        RtxPrintMessage("light.start_intensity %d", pvLight->wIntensity);
                        Log("GRID.LOG", "light.start_intensity %d", pvLight->wIntensity);
                        RtxPrintMessage("light.intensity %d", pvLight->wIntensityTarget);
                        Log("GRID.LOG", "light.intensity %d", pvLight->wIntensityTarget);
                        RtxPrintMessage("light.start_radius %d", pvLight->wRadius);
                        Log("GRID.LOG", "light.start_radius %d", pvLight->wRadius);
                        RtxPrintMessage("light.radius %d", pvLight->wRadiusTarget);
                        Log("GRID.LOG", "light.radius %d", pvLight->wRadiusTarget);
                        RtxPrintMessage("light.flicker_range %d", pvLight->wFlickerAmount);
                        Log("GRID.LOG", "light.flicker_range %d", pvLight->wFlickerAmount);
                        RtxPrintMessage("light.flicker_count %d", pvLight->wFlickerTimer);
                        Log("GRID.LOG", "light.flicker_count %d", pvLight->wFlickerTimer);
                        RtxPrintMessage("light.flicker_speed %d", pvLight->wFlickerInterval);
                        Log("GRID.LOG", "light.flicker_speed %d", pvLight->wFlickerInterval);
                        RtxPrintMessage("light.radius_range %d", pvLight->wSizeAmount);
                        Log("GRID.LOG", "light.radius_range %d", pvLight->wSizeAmount);
                        RtxPrintMessage("light.radius_count %d", pvLight->wSizeTimer);
                        Log("GRID.LOG", "light.radius_count %d", pvLight->wSizeTimer);
                        RtxPrintMessage("light.radius_speed %d", pvLight->wSizeInterval);
                        Log("GRID.LOG", "light.radius_speed %d", pvLight->wSizeInterval);
                    }

                    pvGridObject = pvGridObject->pNext;
                    ++iGridObjects;
                    ++iObjectTotal;
                }

                for (MapLightRecord *pvLightEntry = pvGrid->pvLightChainHead; pvLightEntry != NULL; pvLightEntry = pvLightEntry->pNext)
                {
                    ++iLightTotal;
                }

                for (MapStaticRecord *pvStaticEntry = pvGrid->pvStaticChainHead; pvStaticEntry != NULL; pvStaticEntry = pvStaticEntry->pNext)
                {
                    ++iStaticTotal;
                }

                for (MapFlatRecord *pvFlatEntry = pvGrid->pvFlatChainHead; pvFlatEntry != NULL; pvFlatEntry = pvFlatEntry->pNext)
                {
                    ++iFlatTotal;
                }

                for (CodeRecord *pvCodeEntry = pvGrid->pvCodeChainHead; pvCodeEntry != NULL; pvCodeEntry = pvCodeEntry->pNext)
                {
                    ++iCodeTotal;
                }

                if (iGridObjects != 0)
                {
                    RtxPrintMessage("Total of %d objects found in grid %d", iGridObjects, iGrid);
                    Log("GRID.LOG", "Total of %d objects found in grid %d", iGridObjects, iGrid);
                }
            }

            RtxPrintMessage(
                "\nTotal of %d objects found in %d grids\n%d statics, %d lights, %d flats, %d code objects",
                iObjectTotal,
                iGridTotal,
                iStaticTotal,
                iLightTotal,
                iFlatTotal,
                iCodeTotal);
            Log(
                "GRID.LOG",
                "\nTotal of %d objects found in %d grids\n%d statics, %d lights, %d flats, %d code objects",
                iObjectTotal,
                iGridTotal,
                iStaticTotal,
                iLightTotal,
                iFlatTotal,
                iCodeTotal);
            PopLogMode();

            return;
        }

        int iGridNumber = atoi(strGridKey);
        MapGridRecord *pvGrid = NULL;

        if (iGridNumber < iMapGridCount && iGridNumber > 0)
        {
            pvGrid = rgpvMapGridChain[iGridNumber];
        }

        if (pvGrid == NULL)
        {
            RtxPrintMessage("Grid %d does not exist", iGridNumber);

            return;
        }

        int iGridObjects = 0;
        ObjectRecord *pvGridObject = pvGrid->pvObjectChainHead;
        while (pvGridObject != NULL)
        {
            ShowObjectRecord(pvGridObject);
            pvGridObject = pvGridObject->pNext;
            ++iGridObjects;
        }

        if (iGridObjects != 0)
        {
            RtxPrintMessage("Total of %d objects found in grid %d", iGridObjects, iGridNumber);
        }
        else
        {
            RtxPrintMessage("Grid does not contain any objects");
        }

        return;
    }

    if (stricmp(strKey, "map") == 0)
    {
        PushLogMode(1);
        WriteLogHeader("GRID.LOG");

        int iObjectTotal = 0;
        int iGridTotal = 0;

        for (int iGrid = 1; iGrid < iMapGridCount; ++iGrid)
        {
            MapGridRecord *pvGrid = rgpvMapGridChain[iGrid];

            if (pvGrid == NULL)
            {
                continue;
            }

            ++iGridTotal;

            int iGridObjects = 0;
            ObjectRecord *pvGridObject = pvGrid->pvObjectChainHead;
            while (pvGridObject != NULL)
            {
                if (iGridObjects == 0)
                {
                    RtxPrintMessage("\nGrid number %d", iGrid);
                    Log("GRID.LOG", "\nGrid number %d", iGrid);
                }

                ShowObjectRecord(pvGridObject);
                LogObjectRecord(pvGridObject, "GRID.LOG");
                pvGridObject = pvGridObject->pNext;
                ++iGridObjects;
                ++iObjectTotal;
            }

            if (iGridObjects != 0)
            {
                RtxPrintMessage("Total of %d objects found in grid %d", iGridObjects, iGrid);
                Log("GRID.LOG", "Total of %d objects found in grid %d", iGridObjects, iGrid);
            }
        }

        RtxPrintMessage("\nTotal of %d objects found in %d grids", iObjectTotal, iGridTotal);
        Log("GRID.LOG", "\nTotal of %d objects found in %d grids", iObjectTotal, iGridTotal);
        PopLogMode();

        return;
    }

    if (strcmp(strKey, "sound") == 0)
    {
        RtxPrintMessage(
            "Sound System Information, version %s\n_____________________________________________________\n",
            GetSoundLibraryVersionString());

        if (bSoundSystemStarted1A76A8 == 0)
        {
            RtxPrintMessage("The sound system is not open.");

            return;
        }

        RtxPrintMessage("Master volume|2%d", iSystemVolume);
        RtxPrintMessage("Available handles|2%d", iSoundVoiceCount1A76C4);
        RtxPrintMessage("Loaded SFX|2%d", iSoundEffectCount1A76B4);
        RtxPrintMessage("Redbook Audio|2%s", SelectString(bRedbookSystem1A7770, "Closed", "Open"));
        RtxPrintMessage("Sound radius|2%d", recSystemSoundDistance1A3920.iSoundRadius);
        RtxPrintMessage("Sound divisor|2%d", recSystemSoundDistance1A3920.iSoundDivisor);

        return;
    }

    if (strcmp(strKey, "group") == 0)
    {
        RtxPrintMessage("Group System Information\n_____________________________________________________\n");

        if (bGroupSystemOpen1A6221 == 0)
        {
            RtxPrintMessage("The group system is closed.");

            return;
        }

        char *strGroupKey = ParseReadKey(ParseReadValue(strValue));

        if (*strGroupKey == 0)
        {
            RtxPrintMessage("Missing group number (1-255).");

            return;
        }

        int iGroupNumber = (int)EvaluateValue(strGroupKey);

        if (iGroupNumber < 1 || iGroupNumber > 255)
        {
            RtxPrintMessage("Bad group number, valid range is 1-255.");

            return;
        }

        RtxPrintMessage("Group anchor %d, group members:\n", (unsigned char)rgbGroupAnchorFlag1F6F3C[iGroupNumber]);

        GroupMemberRecord *pvMember = ppGroupAnchorChain1F6B3C[iGroupNumber];

        if (pvMember == NULL)
        {
            RtxPrintMessage("None.");

            return;
        }

        int iMember = 0;
        while (pvMember != NULL)
        {
            RtxPrintMessage("\nMember %d, anchor %d:", iMember, pvMember->bAnchorIndex);
            ShowObjectRecord(pvMember->pvObject);
            pvMember = pvMember->pNext;
            ++iMember;
        }

        RtxPrintMessage("Total of %d member(s) found.", iMember);

        return;
    }

    if (strcmp(strKey, "user") == 0)
    {
        RtxPrintMessage("User System Information\n_____________________________________________________\n");

        if (bGroupSystemOpen1A6221 == 0)
        {
            RtxPrintMessage("The user system is closed.");

            return;
        }

        char *strUserKey = ParseReadKey(ParseReadValue(strValue));

        if (*strUserKey == 0)
        {
            RtxPrintMessage("Missing user number (1-255).");

            return;
        }

        int iUserNumber = (int)EvaluateValue(strUserKey);

        if (iUserNumber < 1 || iUserNumber > 255)
        {
            RtxPrintMessage("Bad user number, valid range is 1-255.");

            return;
        }

        RtxPrintMessage("User group anchor %d, group members:\n", (unsigned char)rgbUserGroupAnchorFlag1F6A3C[iUserNumber]);

        GroupMemberRecord *pvMember = ppUserGroupAnchorChain1F663C[iUserNumber];

        if (pvMember == NULL)
        {
            RtxPrintMessage("None.");

            return;
        }

        int iMember = 0;
        while (pvMember != NULL)
        {
            RtxPrintMessage("\nMember %d, anchor %d:", iMember, pvMember->bAnchorIndex);
            ShowObjectRecord(pvMember->pvObject);
            pvMember = pvMember->pNext;
            ++iMember;
        }

        RtxPrintMessage("Total of %d member(s) found.", iMember);

        return;
    }

    if (strcmp(strKey, "active") == 0)
    {
        RtxPrintMessage("Active Object Chain\n_____________________________________________________\n");

        for (ObjectRecord *pvObject = pvActiveObjectChain1A3741; pvObject != NULL; pvObject = pvObject->pNext)
        {
            ShowObjectRecord(pvObject);
        }

        return;
    }

    if (strcmp(strKey, "list") == 0)
    {
        RtxPrintMessage("List Object Chain\n_____________________________________________________\n");

        for (ObjectRecord *pvObject = recMapSystemState1A37AE.pvMapChainHead; pvObject != NULL; pvObject = pvObject->pLast)
        {
            ShowObjectRecord(pvObject);
        }

        return;
    }

    if (strcmp(strKey, "activelist") == 0)
    {
        RtxPrintMessage("Active List Object Chain\n_____________________________________________________\n");

        for (ObjectRecord *pvObject = pvActiveObjectChain1A3741; pvObject != NULL; pvObject = pvObject->pLast)
        {
            ShowObjectRecord(pvObject);
        }

        return;
    }

    if (strcmp(strKey, "manager") == 0)
    {
        char *str3DManagerVersion = GetObjectManagerVersionString();

        RtxPrintMessage(
            "3D Manager Information, version %s\n_____________________________________________________\n",
            str3DManagerVersion + 1);
        RtxPrintMessage("Workspace|2%dK", rec3DManagerSettings1A3FA7.iBufferKBytes);
        RtxPrintMessage("Heap|2%dK", rec3DManagerSettings1A3FA7.iHeapKBytes);
        RtxPrintMessage("Max objects|2%d", rec3DManagerSettings1A3FA7.iMaxObjects);

        if (i3DManagerCacheObjects != 1)
        {
            RtxPrintMessage("Cache|2Off");
            RtxPrintMessage("Can not report on cache entries if object caching is disabled.");

            return;
        }

        RtxPrintMessage("Cache|2On");
        RtxPrintMessage("Cache lifetime|2%d", rec3DManagerSettings1A3FA7.iCacheLifetime);
        RtxPrintMessage("Cache lock|2%d", b3DManagerNewObjectLock1A3FBB);

        int iVirtualCount = 0;
        int iRealCount = 0;
#if defined(PORTED)
        int iObjectIndex = 0;
#else
        int iObjectIndex;
#endif

        if (ppObjectInfo1A3FB7 == NULL)
        {
            return;
        }

        char *strHandleKey = ParseReadKey(ParseReadValue(strValue));

        if (strHandleKey != NULL && *strHandleKey != 0)
        {
            int iHandle = atoi(strHandleKey);

            if (iHandle < 1 || iHandle > rec3DManagerSettings1A3FA7.iMaxObjects)
            {
                RtxPrintMessage("Argument not a valid handle, valid handle range 1 to %d", rec3DManagerSettings1A3FA7.iMaxObjects);

                return;
            }

            ObjectInfo *pvObjectInfo = ppObjectInfo1A3FB7[iHandle];

            if (pvObjectInfo->iType == 0)
            {
                return;
            }

            if (pvObjectInfo->iType == 2)
            {
                ObjectInfo *pvParent = ppObjectInfo1A3FB7[pvObjectInfo->iParentHandle];

                RtxPrintMessage(
                    "\nVirtual animation with handle %d using texture set %d",
                    iObjectIndex,
                    (int)(unsigned short)pvObjectInfo->iVirtualTexture >> 7);
                RtxPrintMessage("Parent file %s with handle %d", pvParent->strFileName, pvObjectInfo->iParentHandle);
                RtxPrintMessage("Faces|2%d", pvObjectInfo->iFaces);
            }
            else
            {
                RtxPrintMessage("\nManaged animation file %s with handle %d", pvObjectInfo->strFileName, iObjectIndex);
            }

            RtxPrintMessage("Instances|2%d", pvObjectInfo->iInstance);
            RtxPrintMessage("Flush time|2%d", pvObjectInfo->iUsedTimer);
            RtxPrintMessage("User handle|2%d", pvObjectInfo->iUserHandle);
            RtxPrintMessage("Used flag|2%d", pvObjectInfo->iUsed);
            RtxPrintMessage("Locked|2%s", SelectString(pvObjectInfo->iLock, "Yes", "No"));

            return;
        }

        for (iObjectIndex = 1; iObjectIndex < rec3DManagerSettings1A3FA7.iMaxObjects; ++iObjectIndex)
        {
            ObjectInfo *pvObjectInfo = ppObjectInfo1A3FB7[iObjectIndex];

            if (pvObjectInfo->iType == 0)
            {
                continue;
            }

            if (pvObjectInfo->iType == 2)
            {
                ObjectInfo *pvParent = ppObjectInfo1A3FB7[pvObjectInfo->iParentHandle];

                RtxPrintMessage(
                    "\nVirtual animation with handle %d using texture set %d",
                    iObjectIndex,
                    (int)(unsigned short)pvObjectInfo->iVirtualTexture >> 7);
                RtxPrintMessage("Parent file %s with handle %d", pvParent->strFileName, pvObjectInfo->iParentHandle);
                RtxPrintMessage("Faces|2%d", pvObjectInfo->iFaces);
                ++iVirtualCount;
            }
            else
            {
                RtxPrintMessage("\nManaged animation file %s with handle %d", pvObjectInfo->strFileName, iObjectIndex);
                ++iRealCount;
            }

            RtxPrintMessage("Instances|2%d", pvObjectInfo->iInstance);
            RtxPrintMessage("Flush time|2%d", pvObjectInfo->iUsedTimer);
            RtxPrintMessage("User handle|2%d", pvObjectInfo->iUserHandle);
            RtxPrintMessage("Used flag|2%d", pvObjectInfo->iUsed);
            RtxPrintMessage("Locked|2%s", SelectString(pvObjectInfo->iLock, "Yes", "No"));
        }

        if (iVirtualCount + iRealCount != 0)
        {
            RtxPrintMessage("\nTotal of %d real, %d virtual cached object(s) found.", iRealCount, iVirtualCount);
        }
        else
        {
            RtxPrintMessage("\nNo cached objects to report.");
        }

        return;
    }

    if (strcmp(strKey, "machine") == 0)
    {
        RtxPrintMessage("Machine Information\n_____________________________________________________");
        RtxPrintMessage("Detection by RedGuard, Version %s, (build %s)\n", strVersion, strBuildNumber);
        RtxPrintMessage("Cpu|2%s", caps->strCpuReport);
        RtxPrintMessage("Speed under OS|2%d MHZ", caps->iMeasuredSpeedMhz);
        RtxPrintMessage("Coprocessor|2%s", SelectString(caps->bBiosCoprocessor, "Detected", "Not detected"));
        RtxPrintMessage("Memory free|2%.1f mb", (double)caps->dwDpmiLinearBlockBase * dblRtxMegabyteFactor18B66C);
        RtxPrintMessage("Virtual free|2%.1f mb", (double)caps->dwDpmiLinearGranularity * dblRtxMegabyteFactor18B66C);
        RtxPrintMessage("Usable free|2%.1f mb", (double)caps->dwDpmiUsableFreeBytes * dblRtxMegabyteFactor18B66C);
        RtxPrintMessage("DOS version|2%d.%02d", (unsigned char)caps->wDosVersion, (unsigned char)(caps->wDosVersion >> 8));
        RtxPrintMessage("Windows|2%s", caps->strOperatingSystem);
        RtxPrintMessage("DPMI services|2%s", SelectString(caps->bDpmiPresent, "Detected", "Not detected"));

        if (caps->bDpmiPresent != 0)
        {
            RtxPrintMessage("DPMI version|2%d.%02d", caps->bDpmiMajorVersion, caps->bDpmiMinorVersion);
        }

        RtxPrintMessage("Current path|2%s", caps->strCurrentDirectory);
        RtxPrintMessage("Hard disks|2%d", caps->bFixedDriveCount);
        RtxPrintMessage("Floppy disks|2%d", caps->bFloppyPresentCount);
        RtxPrintMessage(
            "Status|2a:%02xh b:%02xh hdd0:%02xh hdd1:%02xh",
            caps->rgReserved2[0],
            caps->rgReserved2[1],
            caps->bVerifyStatusDrive80,
            caps->bVerifyStatusDrive81);
        RtxPrintMessage("Vga card|2%s", SelectString(caps->bNoPs2Mouse, "Found", "Not found"));
        RtxPrintMessage("Svga card|2%s", caps->strSvgaReport);
        RtxPrintMessage("Serial ports|2%d", caps->bSerialPortCount);
        RtxPrintMessage("Parallel ports|2%d", caps->bFloppyDriveCount);
        RtxPrintMessage("Game port|2%s", SelectString(caps->bJoystickPresent, "Found", "Not found"));
        RtxPrintMessage("Joystick|2%d", caps->bJoystickState);
        RtxPrintMessage("Caps lock|2%s", SelectString(caps->bCapsLockFlag, "On", "Off"));
        RtxPrintMessage("Num lock|2%s", SelectString(caps->bNumLockFlag, "On", "Off"));
        RtxPrintMessage("Scroll lock|2%s", SelectString(caps->bScrollLockFlag, "On", "Off"));
        RtxPrintMessage("Mouse driver|2%s", SelectString(caps->bMouseDriverPresent, "Found", "Not found"));
        RtxPrintMessage("Driver release|2%s", SelectString(caps->bMouseDriverPresentAgain, "Ok", "Not possible"));
        RtxPrintMessage("Timer vector|2%d", caps->dwInt8Offset);
        RtxPrintMessage("Keyboard vector|2%d", caps->dwInt9Offset);
        RtxPrintMessage("Network|2%s", SelectString(caps->bNetworkRedirectorPresent, "Detected", "Not detected"));
        RtxPrintMessage("Video system|2%s", SelectString(iVideoSystemType1A32FC, "GFXP", "GX386"));
        RtxPrintMessage("Video mode|2%d", iVideoMode1A3300);
        RtxPrintMessage("Video X res|2%d", iVideoXResolution1A3304);
        RtxPrintMessage("Video Y res|2%d", iVideoYResolution1A3308);
        RtxPrintMessage("VESA version|2%d.%d", dwVesaVersion1A3310 >> 8, (unsigned char)dwVesaVersion1A3310);
        RtxPrintMessage("Linear Refresh|2%d", bLinearRefresh1A3329);
        RtxPrintMessage("Linear Address|2%p", pvLinearAddress2006F4);
        RtxPrintMessage("VBE open|2%d", bVbeOpen1A3320);
        RtxPrintMessage("VBE notify|2%s", strVbeNotify1A3324);

        return;
    }

    RtxPrintMessage("Missing argument:");
    RtxPrintMessage("show memory");
    RtxPrintMessage("show world");
    RtxPrintMessage("show video");
    RtxPrintMessage("show objects");
    RtxPrintMessage("show player");
    RtxPrintMessage("show xngine");
    RtxPrintMessage("show ai");
    RtxPrintMessage("show 3d");
    RtxPrintMessage("show library");
    RtxPrintMessage("show registry");
    RtxPrintMessage("show machine");
    RtxPrintMessage("show manager");
    RtxPrintMessage("show sound");
    RtxPrintMessage("show group <group number>");
    RtxPrintMessage("show user <user-group number>");
    RtxPrintMessage("show active");
    RtxPrintMessage("show grid [<grid number>||all]");
    RtxPrintMessage("show all");
    RtxPrintMessage("show remap");
    RtxPrintMessage("show marker [flats]");
}

// Address: 0x00043ED6
int EvaluateHexValue(char *strValue)
{
    LOG_INCOMPLETE_FUNCTION()

    int iValue = 0;
    char *pbDigit = strValue + 2;
    int iDigit;

    if (strValue[0] != '0' || tolower((unsigned char)strValue[1]) != 'x')
    {
        return 0;
    }

    while (isxdigit((unsigned char)pbDigit[0]) != 0)
    {
        iDigit = tolower(pbDigit[0]);

        if (iDigit > '9')
        {
            iValue |= iDigit - 'a' + 10;
        }
        else
        {
            iValue |= iDigit - '0';
        }

        pbDigit++;

        if (isxdigit((unsigned char)pbDigit[0]) == 0)
        {
            break;
        }

        iValue *= 16;
    }

    return iValue;
}

// Address: 0x00043E5D
int EvaluateBinaryValue(char *strValue)
{
    LOG_INCOMPLETE_FUNCTION()

    int iValue = 0;
    char *pbBit = strValue + 1;

    if (strValue[0] != '%')
    {
        return 0;
    }

    while (pbBit[0] == '0' || pbBit[0] == '1')
    {
        if (pbBit[0] == '1')
        {
            iValue |= 1;
        }

        pbBit++;

        if (pbBit[0] != '0' && pbBit[0] != '1')
        {
            break;
        }

        iValue *= 2;
    }

    return iValue;
}

// Address: 0x00043F88
int EvaluateQuotedString(char *strValue)
{
    LOG_INCOMPLETE_FUNCTION()

    unsigned char *pbCharacter = (unsigned char *)strValue + 1;
    int iFirst = *pbCharacter++;
    int iSecond = *pbCharacter++;
    int iThird = *pbCharacter++;
    int iFourth = *pbCharacter;

    return iFirst | (iSecond << 8) | (iThird << 16) | (iFourth << 24);
}

// Address: 0x00091BB9
intptr_t EvaluateValue(char *strValue)
{
    LOG_INCOMPLETE_FUNCTION()

    RtxVariableRecord *pVariable = rgRtxVariableTable1A5F76;
    RtxDebugFlag *pvFlag = pvRtxDebugFlagList1A5B64;
    int iMatched = 0;
    int iEquate;

    if (strValue[0] == '0' && tolower((unsigned char)strValue[1]) == 'x')
    {
        return EvaluateHexValue(strValue);
    }

    if (strValue[0] == '-' || (strValue[0] >= '0' && strValue[0] <= '9'))
    {
        return atoi(strValue);
    }

    if (strValue[0] == '%')
    {
        return EvaluateBinaryValue(strValue);
    }

    if (strValue[0] == '"')
    {
        return EvaluateQuotedString(strValue);
    }

    for (iEquate = 0; iEquate < FLAG_EQUATE_COUNT && rgFlagEquate1DED70[iEquate].strName != NULL; iEquate++)
    {
        if (strlen(strValue) == strlen(rgFlagEquate1DED70[iEquate].strName)
            && strcmp(strValue, rgFlagEquate1DED70[iEquate].strName) == 0)
        {
            return rgFlagEquate1DED70[iEquate].iValue;
        }
    }

    while (pVariable->strName != NULL)
    {
        if (strcmp(pVariable->strName, strValue) == 0)
        {
            switch (pVariable->bType)
            {
            case 'B':
            case 'D':
            case 'W':
            case 'd':
            case 's':
                return *(int *)pVariable->pvValue;

            case 'b':
                return *(unsigned char *)pVariable->pvValue;

            case 'w':
                return *(int16_t *)pVariable->pvValue;

            case 'v':
                return (intptr_t)pVariable->pvValue;
            }

            ++iMatched;
        }

        pVariable++;
    }

    while (pvFlag != NULL)
    {
        if (strcmp(pvFlag->strName, strValue) == 0)
        {
            return recFlagSystemState1A38E4.rgpiNames[pvFlag->iIndex];
        }

        pvFlag = pvFlag->pNext;
    }

    RtxPrintMessage("Unknown equate, variable or flag. Substituting the value '1'");

    return 1;
}

// Address: 0x00189634
static char strConsoleVersionFile[4] = "000";

// Address: 0x00088F70
void OpenConsoleSystem(void)
{
    LOG_INCOMPLETE_FUNCTION()

    int i;
    int iPreferences;
    char *strMessage;

    if (bConsoleOpenRequest1A5AE4 == FALSE)
    {
        return;
    }

    if (perhaps_bRtxMessagesAllocated1A5AE0 != TRUE)
    {
        for (i = 0; i < RTX_MESSAGE_COUNT; i++)
        {
            strsRtxMessages[i] = (void *)AllocateMemory(RTX_MESSAGE_LENGTH);
            memset(strsRtxMessages[i], 0, RTX_MESSAGE_LENGTH);
        }
    }

    perhaps_bRtxMessagesAllocated1A5AE0 = TRUE;
    RtxClearMessageRows();
    bConsoleOpenRequest1A5AE4 = FALSE;
    memset(bRtxMessageNew, 0, RTX_MESSAGE_COUNT);
    iRtxMessageIndex1A5AF4 = 0;
    iRtxMessageIndex1A5AF0 = 0;
    iRtxMessageIndex1A5AF8 = 3;
    recRtxMessageRowColumn1A5AFC.iRow = 3;
    recRtxMessageRowColumn1A5AFC.iColumn = 0;
    perhaps_iRtxOverlayTextOffset1A5B68 = -1;
    bRtxConsolePaper1A5B6C = 0;
    dwConsoleColor1A5B70 = 0;
    dwConsoleScreenLimit1A5AEC = 0;
    iRtxMaxVisibleRows1A5B14 = 0;

    strcpy((char *)strsRtxMessages[0], "RedGuard Console");
    bRtxMessageNew[0] = 1;

    strMessage = FormattedString("Available %d history lines of %d characters", 0, 0);
    strcpy((char *)strsRtxMessages[1], strMessage);
    bRtxMessageNew[1] = 1;

    iPreferences = LoadConsolePreferences();
    if (iPreferences == 1)
    {
        strcpy((char *)strsRtxMessages[2], "User Settings Loaded.");
    }
    else if (iPreferences != 0)
    {
        strcpy((char *)strsRtxMessages[2], "Old CPF Version, Using Standard Settings.");
    }
    else
    {
        strcpy((char *)strsRtxMessages[2], "Using Standard Settings.");
        SaveStandardConsoleSettings();
    }

    bRtxMessageNew[2] = 1;

    strMessage = FormattedString("Ready using %d bytes", 0);
    strcpy((char *)strsRtxMessages[3], strMessage);
    bRtxMessageNew[3] = 1;

    LoadDebugFlags();
}

// Address: 0x00089195
int LoadConsolePreferences(void)
{
    LOG_INCOMPLETE_FUNCTION()

    FILE *file;

    if (perhaps_bConsoleSettingsLoaded1A5B18 == TRUE)
    {
        return 1;
    }

    file = fopenRedguard("REDGUARD.CPF", "rb");
    if (file == 0)
    {
        perhaps_bConsoleSettingsLoaded1A5B18 = FALSE;
        return 0;
    }

    ReadBlock(strConsoleVersionFile, 3, file);
    if (strcmp(strConsoleVersionFile, strConsoleVersion) != 0)
    {
        CloseFile(file);
        return -1;
    }

    bConsoleFont1A5B08 = ReadFileInt(file);
    if (ReadFileInt(file) == 0)
    {
        pvConsoleTextBuffer1A5B1C = 0;
    }

    dwConsoleEditColorIndex1A5B24 = ReadFileInt(file);
    dwConsoleReportColorIndex1A5B28 = ReadFileInt(file);
    dwConsoleScreenColorIndex1A5B2C = ReadFileInt(file);
    dwConsolePaperColorIndex1A5B30 = ReadFileInt(file);
    iRtxHexLines1A5B60 = ReadFileInt(file);
    if (iRtxHexLines1A5B60 < 1)
    {
        iRtxHexLines1A5B60 = 1;
    }

    bRtxConsolePaper1A5B6C = ReadFileInt(file);
    dwConsoleColor1A5B70 = fgetc(file);
    dwConsoleScreenLimit1A5AEC = ReadFileInt(file);
    CloseFile(file);
    perhaps_bConsoleSettingsLoaded1A5B18 = TRUE;

    return 1;
}

// Address: 0x00088EED
void SaveStandardConsoleSettings(void)
{
    LOG_INCOMPLETE_FUNCTION()

    bConsoleFont1A5B08 = 0;
    pvConsoleTextBuffer1A5B1C = 0;
    dwConsoleEditColorIndex1A5B24 = 0;
    dwConsoleReportColorIndex1A5B28 = 13;
    dwConsoleScreenColorIndex1A5B2C = 9;
    dwConsolePaperColorIndex1A5B30 = 0;
    iRtxHexLines1A5B60 = 16;
    bRtxConsolePaper1A5B6C = 0;
    dwConsoleColor1A5B70 = 0;
    dwConsoleScreenLimit1A5AEC = 0;
    iRtxMaxVisibleRows1A5B14 = 0;
}

// Address: 0x00089332
int LoadDebugFlags(void)
{
    LOG_INCOMPLETE_FUNCTION()

    RtxDebugFlag *pvFlag;
    char *strName;
    char *strLine;
    int iIndex = 0;

    CloseRtxDebugFlags();
    ReadFlagEquates("SOUP386\\SOUP386.DEF");
    ParseOpenFile("SOUP386\\SOUP386.DEF");

    strLine = ParseFindSection("flags");
    while (strLine[0] != '[' && strLine[0] != 0)
    {
        pvFlag = (RtxDebugFlag *)AllocateMemory(sizeof(RtxDebugFlag));
        pvFlag->iIndex = iIndex;
        iIndex++;

        strLine = ParseReadValue(strLine);
        strName = ParseReadKey(strLine);
        pvFlag->strName = (char *)AllocateMemory(strlen(strName) + 1);
        strcpy(pvFlag->strName, strName);

        pvFlag->pNext = pvRtxDebugFlagList1A5B64;
        pvRtxDebugFlagList1A5B64 = pvFlag;

        strLine = ParseNextLine(strLine);
    }

    ParseCloseFile();

    return CloseFlagEquateTable();
}



// Address: 0x00087231
struct RtxEntry *UpdateRtxChain87231()
{
    LOG_INCOMPLETE_FUNCTION()

    struct RtxEntry *pvRtx = NULL;

    if (bRtxOpen1A5ACE != 0)
    {
        for (pvRtx = pvRtxChain1A5AD6; pvRtx != NULL; pvRtx = pvRtx->pNext)
        {
            UpdateRtxEntry87271(pvRtx);
        }
    }

    return pvRtx;
}

// Address: 0x00087271
void UpdateRtxEntry87271(struct RtxEntry *pvRtx)
{
    LOG_INCOMPLETE_FUNCTION()

    if (pvRtx->pvSoundEffect == NULL)
    {
        pvRtx->wSoundHandle = -1;
    }

    if (pvRtx->wSoundHandle != -1)
    {
        if (GetSoundStatus(pvRtx->wSoundHandle) == 4)
        {
            return;
        }

        pvRtx->wSoundHandle = -1;
    }

    if (pvRtx->bInUse != 0)
    {
        pvRtx->bInUse = 0;
        pvRtx->iFrameCountdown = 8;
    }
    else if (pvRtx->iFrameCountdown >= recFrameRateState1A461C.iFrameStep)
    {
        pvRtx->iFrameCountdown -= recFrameRateState1A461C.iFrameStep;
    }
    else
    {
        pvRtx->iFrameCountdown = 0;

        if (pvRtx->strText != NULL)
        {
            FreeMemory(pvRtx->strText);
        }

        pvRtx->strText = NULL;

        if (pvRtx->pvSoundEffect != NULL)
        {
            StopSoundEffect(pvRtx->pvSoundEffect);
        }

        pvRtx->pvSoundEffect = NULL;
        pvRtx->bInUse = 0;
        pvRtx->wSoundHandle = -1;
        pvRtx->iLabel = 0;
    }
}

// Address: 0x00091404
static int ShowObjectRecord(struct ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    char *strScriptName = NULL;

    if (pvObject->pvScript != NULL)
    {
        strScriptName = GetScriptName(pvObject->pvScript);
    }

    if (pvObject->pvNameBlock != NULL)
    {
        if (strScriptName != NULL)
        {
            return RtxPrintMessage("Object \"%s\"(id %d) at 0x%p using \"%s\"", pvObject->pvNameBlock,
                                   pvObject->iId, pvObject, strScriptName);
        }

        return RtxPrintMessage("Object \"%s\"(id %d) at 0x%p no script attached", pvObject->pvNameBlock,
                               pvObject->iId, pvObject);
    }

    if (strScriptName != NULL)
    {
        return RtxPrintMessage("Unnamed object (id %d) at 0x%p using \"%s\"", pvObject->iId, pvObject,
                               strScriptName);
    }

    return RtxPrintMessage("Unnamed object (id %d) at 0x%p no script attached", pvObject->iId, pvObject);
}

// Address: 0x000914E1
static void LogObjectRecord(struct ObjectRecord *pvObject, char *strFileName)
{
    LOG_INCOMPLETE_FUNCTION()

    char *strScriptName = NULL;

    if (pvObject->pvScript != NULL)
    {
        strScriptName = GetScriptName(pvObject->pvScript);
    }

    if (pvObject->pvNameBlock != NULL)
    {
        if (strScriptName != NULL)
        {
            Log(strFileName, "Object \"%s\"(id %d) at 0x%p using \"%s\"", pvObject->pvNameBlock,
                pvObject->iId, pvObject, strScriptName);
            return;
        }

        Log(strFileName, "Object \"%s\"(id %d) at 0x%p no script attached", pvObject->pvNameBlock,
            pvObject->iId, pvObject);
        return;
    }

    if (strScriptName != NULL)
    {
        Log(strFileName, "Unnamed object (id %d) at 0x%p using \"%s\"", pvObject->iId, pvObject,
            strScriptName);
        return;
    }

    Log(strFileName, "Unnamed object (id %d) at 0x%p no script attached", pvObject->iId, pvObject);
}

// Address: 0x00095E73
static int ComputeRecordChecksum(unsigned char *pvRecord, unsigned int iSize)
{
    LOG_INCOMPLETE_FUNCTION()

    unsigned char *pvRecordByte = pvRecord;
    int iChecksum = 0;
    unsigned int iIndex;

    if (pvRecord == NULL)
    {
        return 0;
    }

    for (iIndex = 0; iIndex < iSize; ++iIndex)
    {
        iChecksum += *pvRecordByte;
        ++pvRecordByte;
    }

    return iChecksum;
}

// Address: 0x00096166
static int ShowMarkerReport()
{
    LOG_INCOMPLETE_FUNCTION()

    char *pvMarkerFlagBlock = pvRaiChain1A6406->pvMarkerFlagBlock;
    MapMarkerRecord *pvMarker = (MapMarkerRecord *)pvRaiChain1A6406->pvMarkerBlock;
    int iMarker = 0;

    if (bRaiSystemOpen1A640A == 0)
    {
        return RtxPrintMessage("Can't display marker information in BS-Edit mode");
    }

    for (; iMarker < pvRaiChain1A6406->iMarkerCount; ++iMarker)
    {
        if (*pvMarkerFlagBlock != 0)
        {
            RtxPrintMessage("Marker %d|3(%d,%d,%d)|6(%d,%d,%d)", iMarker,
                            pvMarker->recPosition.iX << 8, pvMarker->recPosition.iY << 8,
                            pvMarker->recPosition.iZ << 8, pvMarker->recPosition.iX,
                            pvMarker->recPosition.iY, pvMarker->recPosition.iZ);
        }

        ++pvMarkerFlagBlock;
        ++pvMarker;
    }

    return iMarker;
}

#define RTX_BYTE_SIZE_TEXT_LENGTH 64

#define BYTE_SIZE_FRACTION_MEASURE 104857

// Address: 0x001F4740
static char strRtxByteSizeText1F4740[RTX_BYTE_SIZE_TEXT_LENGTH];

// Address: 0x0009637A
static char *FormatByteSize(unsigned int dwSize)
{
    LOG_INCOMPLETE_FUNCTION()

    unsigned int dwMegaBytes = 0;
    unsigned int dwMegaFraction = 0;

    memset(strRtxByteSizeText1F4740, 0, RTX_BYTE_SIZE_TEXT_LENGTH);

    if (dwSize > 0)
    {
        dwMegaBytes = dwSize >> 20;
        dwMegaFraction = (dwSize & 0xFFFFF) / BYTE_SIZE_FRACTION_MEASURE;
    }

    sprintf(strRtxByteSizeText1F4740, "%d bytes, (%d.%d Mb)", dwSize, dwMegaBytes, dwMegaFraction);

    return strRtxByteSizeText1F4740;
}

// Address: 0x000963FF
static int ShowCombatRecord(struct ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    RtxPrintMessage("list|40x%p", pvObject->pvCombat->pNext);
    RtxPrintMessage("object|40x%p", pvObject->pvCombat->pvObject);
    RtxPrintMessage("opp|40x%p", pvObject->pvCombat->pvTargetObject);
    RtxPrintMessage("id|4%d", pvObject->pvCombat->iSerial);
    RtxPrintMessage("line_top|4(%d,%d,%d)", pvObject->pvCombat->recLineTop10.iX,
                    pvObject->pvCombat->recLineTop10.iY,
                    pvObject->pvCombat->recLineTop10.iZ);
    RtxPrintMessage("line_bot|4(%d,%d,%d)", pvObject->pvCombat->recLineBot1C.iX,
                    pvObject->pvCombat->recLineBot1C.iY,
                    pvObject->pvCombat->recLineBot1C.iZ);
    RtxPrintMessage("lastGoodPos|4(%d,%d,%d)", pvObject->pvCombat->recLastGoodPos28.iX,
                    pvObject->pvCombat->recLastGoodPos28.iY,
                    pvObject->pvCombat->recLastGoodPos28.iZ);
    RtxPrintMessage("*data|40x%p", pvObject->pvCombat->pvData34);
    RtxPrintMessage("move|4%d", pvObject->pvCombat->iCombatMode);
    RtxPrintMessage("minRange|4%d", pvObject->pvCombat->iAttackMinRange);
    RtxPrintMessage("maxRange|4%d", pvObject->pvCombat->iAttackMaxRange);
    RtxPrintMessage("idealRange|4%d", pvObject->pvCombat->iIdealRange);
    RtxPrintMessage("curAttack|4%d", pvObject->pvCombat->iCurrentAttackSlot);
    RtxPrintMessage("curDefend|4%d", pvObject->pvCombat->iDefendIndex);
    RtxPrintMessage("curAnim|4%d", pvObject->pvCombat->iCombatCurrentAnimation);
    RtxPrintMessage("mass|4%d", pvObject->pvCombat->iMass);
    RtxPrintMessage("strength|4%d", pvObject->pvCombat->iStrength);
    RtxPrintMessage("armor|4%d", pvObject->pvCombat->iArmor);
    RtxPrintMessage("vVertex|4%d", pvObject->pvCombat->wAttackVertexIndex);
    RtxPrintMessage("vSize|4%d", pvObject->pvCombat->iCombatSphereSize);
    RtxPrintMessage("fsphere_object|40x%p", pvObject->pvCombat->pvFightSphere);
    RtxPrintMessage("dsphere_object|40x%p", pvObject->pvCombat->pvDefendSphere);
    RtxPrintMessage("stamina|4%d", pvObject->pvCombat->iStamina);
    RtxPrintMessage("deadPanicGroup|4%d", pvObject->pvCombat->iDeadPanicGroup);
    RtxPrintMessage("counter|4%d", pvObject->pvCombat->iCombatTargetHitCount);
    RtxPrintMessage("engaged|4%d", pvObject->pvCombat->iAttackedByArmedAttacker);
    RtxPrintMessage("numTaunts|4%d", pvObject->pvCombat->iTauntCount);
    RtxPrintMessage("inAction|4%d", pvObject->pvCombat->iCombatAnimationState);
    RtxPrintMessage("curAction|4%d", pvObject->pvCombat->iCurrentAttackDataIndex);
    RtxPrintMessage("weapon|4%d", pvObject->pvCombat->iWeapon);
    RtxPrintMessage("delay|4%d", pvObject->pvCombat->iCombatDelay);
    RtxPrintMessage("alignment|4%d", pvObject->pvCombat->iAlignment);
    RtxPrintMessage("attackSkill|4%d", pvObject->pvCombat->iAttackSkill);
    RtxPrintMessage("defenseSkill|4%d", pvObject->pvCombat->iDefenseSkill);
    RtxPrintMessage("aggression|4%d", pvObject->pvCombat->iAggression);
    RtxPrintMessage("defensiveness|4%d", pvObject->pvCombat->iDefensiveness);
    RtxPrintMessage("allied|4%d", pvObject->pvCombat->iAllied);
    RtxPrintMessage("group|4%d", pvObject->pvCombat->iCombatGroup);
    RtxPrintMessage("taunting|4%d", pvObject->pvCombat->bDialogLineInUse);
    RtxPrintMessage("curTaunt|4%d", pvObject->pvCombat->iDialogLineIndex);
    RtxPrintMessage("tauntRtx|40x%p", pvObject->pvCombat->pvDialogRtxEntry);
    RtxPrintMessage("chattiness|4%d", pvObject->pvCombat->iChattiness);
    RtxPrintMessage("twitchiness|4%d", pvObject->pvCombat->iTwitchiness);
    RtxPrintMessage("testCollisions|4%d", pvObject->pvCombat->bDialogFlags & 3);
    RtxPrintMessage("fighting|4%d", ((pvObject->pvCombat->bDialogFlags << 5) & 0xFF) >> 7);
    RtxPrintMessage("successfulDefend|4%d", ((pvObject->pvCombat->bDialogFlags << 4) & 0xFF) >> 7);
    RtxPrintMessage("defended|4%d", ((pvObject->pvCombat->bDialogFlags << 3) & 0xFF) >> 7);
    RtxPrintMessage("tested|4%d", ((pvObject->pvCombat->bDialogFlags << 2) & 0xFF) >> 7);
    RtxPrintMessage("pad|4%d", pvObject->pvCombat->bDialogFlags >> 7);
    RtxPrintMessage("compass_last|4%d", pvObject->pvCombat->iCompassLast18E);
    RtxPrintMessage("compass_move|4%d", pvObject->pvCombat->iCompassMove192);
    RtxPrintMessage("compass_count|4%d", pvObject->pvCombat->iCompassCount196);

    return RtxPrintMessage("in_sight_counter|4%d", pvObject->pvCombat->iInSightCounter);
}

// Address: 0x00096A6A
static int ShowSizeReport(struct ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    RtxPrintMessage("Current size information:");
    RtxPrintMessage("size.orientation|4%d", pvObject->recSize.bSphereAxis);
    RtxPrintMessage("size.size.vx|4%d", pvObject->recSize.recRadius.iX);
    RtxPrintMessage("size.size.vy|4%d", pvObject->recSize.recRadius.iY);
    RtxPrintMessage("size.size.vz|4%d", pvObject->recSize.recRadius.iZ);
    RtxPrintMessage("size.pos.vx|4%d", pvObject->recSize.recCenter.iX);
    RtxPrintMessage("size.pos.vy|4%d", pvObject->recSize.recCenter.iY);
    RtxPrintMessage("size.pos.vz|4%d", pvObject->recSize.recCenter.iZ);
    RtxPrintMessage("size.psize.vx|4%d", pvObject->recSize.recMax.iX);
    RtxPrintMessage("size.psize.vy|4%d", pvObject->recSize.recMax.iY);
    RtxPrintMessage("size.psize.vz|4%d", pvObject->recSize.recMax.iZ);
    RtxPrintMessage("size.msize.vx|4%d", pvObject->recSize.recMin.iX);
    RtxPrintMessage("size.msize.vy|4%d", pvObject->recSize.recMin.iY);
    RtxPrintMessage("size.msize.vz|4%d", pvObject->recSize.recMin.iZ);

    if (pvObject->pvCombat == NULL)
    {
        return RtxPrintMessage("\nNo combat size onformation for this object");
    }

    RtxPrintMessage("\nNormal size information:");
    RtxPrintMessage("nsize.orientation|4%d", pvObject->pvCombat->recObjectSize.bSphereAxis);
    RtxPrintMessage("nsize.size.vx|4%d", pvObject->pvCombat->recObjectSize.recRadius.iX);
    RtxPrintMessage("nsize.size.vy|4%d", pvObject->pvCombat->recObjectSize.recRadius.iY);
    RtxPrintMessage("nsize.size.vz|4%d", pvObject->pvCombat->recObjectSize.recRadius.iZ);
    RtxPrintMessage("nsize.pos.vx|4%d", pvObject->pvCombat->recObjectSize.recCenter.iX);
    RtxPrintMessage("nsize.pos.vy|4%d", pvObject->pvCombat->recObjectSize.recCenter.iY);
    RtxPrintMessage("nsize.pos.vz|4%d", pvObject->pvCombat->recObjectSize.recCenter.iZ);
    RtxPrintMessage("nsize.psize.vx|4%d", pvObject->pvCombat->recObjectSize.recMax.iX);
    RtxPrintMessage("nsize.psize.vy|4%d", pvObject->pvCombat->recObjectSize.recMax.iY);
    RtxPrintMessage("nsize.psize.vz|4%d", pvObject->pvCombat->recObjectSize.recMax.iZ);
    RtxPrintMessage("nsize.msize.vx|4%d", pvObject->pvCombat->recObjectSize.recMin.iX);
    RtxPrintMessage("nsize.msize.vy|4%d", pvObject->pvCombat->recObjectSize.recMin.iY);
    RtxPrintMessage("nsize.msize.vz|4%d", pvObject->pvCombat->recObjectSize.recMin.iZ);

    RtxPrintMessage("\nCombat size information:");
    RtxPrintMessage("fsize.orientation|4%d", pvObject->pvCombat->recFightSize.bSphereAxis);
    RtxPrintMessage("fsize.size.vx|4%d", pvObject->pvCombat->recFightSize.recRadius.iX);
    RtxPrintMessage("fsize.size.vy|4%d", pvObject->pvCombat->recFightSize.recRadius.iY);
    RtxPrintMessage("fsize.size.vz|4%d", pvObject->pvCombat->recFightSize.recRadius.iZ);
    RtxPrintMessage("fsize.pos.vx|4%d", pvObject->pvCombat->recFightSize.recCenter.iX);
    RtxPrintMessage("fsize.pos.vy|4%d", pvObject->pvCombat->recFightSize.recCenter.iY);
    RtxPrintMessage("fsize.pos.vz|4%d", pvObject->pvCombat->recFightSize.recCenter.iZ);
    RtxPrintMessage("fsize.psize.vx|4%d", pvObject->pvCombat->recFightSize.recMax.iX);
    RtxPrintMessage("fsize.psize.vy|4%d", pvObject->pvCombat->recFightSize.recMax.iY);
    RtxPrintMessage("fsize.psize.vz|4%d", pvObject->pvCombat->recFightSize.recMax.iZ);
    RtxPrintMessage("fsize.msize.vx|4%d", pvObject->pvCombat->recFightSize.recMin.iX);
    RtxPrintMessage("fsize.msize.vy|4%d", pvObject->pvCombat->recFightSize.recMin.iY);
    RtxPrintMessage("fsize.msize.vz|4%d", pvObject->pvCombat->recFightSize.recMin.iZ);

    RtxPrintMessage("\nDead size information:");
    RtxPrintMessage("dsize.orientation|4%d", pvObject->pvCombat->recDefendSize.bSphereAxis);
    RtxPrintMessage("dsize.size.vx|4%d", pvObject->pvCombat->recDefendSize.recRadius.iX);
    RtxPrintMessage("dsize.size.vy|4%d", pvObject->pvCombat->recDefendSize.recRadius.iY);
    RtxPrintMessage("dsize.size.vz|4%d", pvObject->pvCombat->recDefendSize.recRadius.iZ);
    RtxPrintMessage("dsize.pos.vx|4%d", pvObject->pvCombat->recDefendSize.recCenter.iX);
    RtxPrintMessage("dsize.pos.vy|4%d", pvObject->pvCombat->recDefendSize.recCenter.iY);
    RtxPrintMessage("dsize.pos.vz|4%d", pvObject->pvCombat->recDefendSize.recCenter.iZ);
    RtxPrintMessage("dsize.psize.vx|4%d", pvObject->pvCombat->recDefendSize.recMax.iX);
    RtxPrintMessage("dsize.psize.vy|4%d", pvObject->pvCombat->recDefendSize.recMax.iY);
    RtxPrintMessage("dsize.psize.vz|4%d", pvObject->pvCombat->recDefendSize.recMax.iZ);
    RtxPrintMessage("dsize.msize.vx|4%d", pvObject->pvCombat->recDefendSize.recMin.iX);
    RtxPrintMessage("dsize.msize.vy|4%d", pvObject->pvCombat->recDefendSize.recMin.iY);

    return RtxPrintMessage("dsize.msize.vz|4%d", pvObject->pvCombat->recDefendSize.recMin.iZ);
}


// Address: 0x0008E603
// Address: 0x0008E603
void RtxCommandsCommand(char *strValue)
{
    LOG_INCOMPLETE_FUNCTION()

    RtxCommand *pCommand;

    (void)strValue;

    pCommand = incomplete_rgRtxCommand1A5B92;
    RtxPrintMessage("Console Commands:");

    while (pCommand->strShortName != NULL)
    {
        RtxPrintMessage("%s|2or|3%s", pCommand->strFullName, pCommand->strShortName);
        ++pCommand;
    }
}

// Address: 0x0008E65C
void RtxGetCommand(char *strValue)
{
    LOG_INCOMPLETE_FUNCTION()

    char *strPattern;
    RtxVariableRecord *recVariable;
    int iFoundCount;
    void *pvVariable;
    char bType;
    IntPoint recVertex;
    IntPoint *precVertex;
    FontBlock *pvFontBlock;
    struct BitmapEntry *pvBitmapEntry;

    strPattern = ParseReadToken(strValue);
    recVariable = rgRtxVariableTable1A5F76;
    iFoundCount = 0;

    while (recVariable->strName != NULL && strPattern[0] != 0)
    {
        if (MatchWildcardString(recVariable->strName, strPattern) == 1)
        {
            pvVariable = *(void **)recVariable->pvValue;
            bType = recVariable->bType;

            if (bType == 'b')
            {
                RtxPrintMessage("ubyte|1%s = %d", recVariable->strName, (int)*(unsigned char *)recVariable->pvValue);
            }
            else if (bType == 'w')
            {
                RtxPrintMessage("word|1%s = %d", recVariable->strName, (int)*(uint16_t *)recVariable->pvValue);
            }
            else if (bType == 'd')
            {
                RtxPrintMessage("dword|1%s = %d", recVariable->strName, *(int *)recVariable->pvValue);
            }
            else if (bType == 'v')
            {
                recVertex = *(IntPoint *)recVariable->pvValue;
                RtxPrintMessage("VERTEX|1%s.vx = %d,\n|1%s.vy = %d\n|1%s.vz = %d",
                                 recVariable->strName, recVertex.iX,
                                 recVariable->strName, recVertex.iY,
                                 recVariable->strName, recVertex.iZ);
            }
            else if (bType == 'V')
            {
                precVertex = (IntPoint *)pvVariable;

                if (precVertex != NULL)
                {
                    RtxPrintMessage("VERTEX|1%s->vx = %d,\n|1%s->vy = %d\n|1%s->vz = %d",
                                    recVariable->strName, precVertex->iX,
                                    recVariable->strName, precVertex->iY,
                                    recVariable->strName, precVertex->iZ);
                }
                else
                {
                    RtxPrintMessage("VERTEX|1*%s = NULL", recVariable->strName);
                }
            }
            else if (bType == 's' || bType == 'S')
            {
                if (pvVariable != NULL)
                {
                    RtxPrintMessage("ubyte|1*%s = 0x%p, \"%s\"", recVariable->strName, pvVariable, (char *)pvVariable);
                }
                else
                {
                    RtxPrintMessage("ubyte|1*%s = NULL", recVariable->strName);
                }
            }
            else if (bType == 'B')
            {
                if (pvVariable != NULL)
                {
                    RtxPrintMessage("ubyte|1*%s = 0x%p", recVariable->strName, pvVariable);
                }
                else
                {
                    RtxPrintMessage("ubyte|1*%s = NULL", recVariable->strName);
                }
            }
            else if (bType == 'D')
            {
                if (pvVariable != NULL)
                {
                    RtxPrintMessage("dword|1*%s = 0x%p", recVariable->strName, pvVariable);
                }
                else
                {
                    RtxPrintMessage("dword|1*%s = NULL", recVariable->strName);
                }
            }
            else if (bType == 'W')
            {
                if (pvVariable != NULL)
                {
                    RtxPrintMessage("word|1*%s = 0x%p", recVariable->strName, pvVariable);
                }
                else
                {
                    RtxPrintMessage("word|1*%s = NULL", recVariable->strName);
                }
            }
            else if (bType == 'F')
            {
                pvFontBlock = (FontBlock *)pvVariable;

                if (pvFontBlock != NULL)
                {
                    RtxPrintMessage("FONT|1*%s = 0x%p, type %d, ansi %d, chars %d, pal 0x%p",
                                    recVariable->strName, pvFontBlock,
                                    pvFontBlock->wType, pvFontBlock->wFirstCharacter,
                                    pvFontBlock->wGlyphCount, pvFontBlock->wPaletteFlag);
                }
                else
                {
                    RtxPrintMessage("FONT|1*%s = NULL", recVariable->strName);
                }
            }
            else if (bType == 'M')
            {
                pvBitmapEntry = (struct BitmapEntry *)pvVariable;

                if (pvBitmapEntry != NULL)
                {
                    RtxPrintMessage("BITMAP|1*%s = 0x%p, images %d, pal 0x%p",
                                    recVariable->strName, pvBitmapEntry, pvBitmapEntry->iTotalBitmaps, pvBitmapEntry);
                }
                else
                {
                    RtxPrintMessage("BITMAP|1*%s = NULL", recVariable->strName);
                }
            }
            else if (bType == 'O')
            {
                if (pvVariable != NULL)
                {
                    RtxPrintMessage("OBJECT|1*%s = 0x%p", recVariable->strName, recVariable->pvValue);
                    ShowObjectRecord((struct ObjectRecord *)pvVariable);
                }
                else
                {
                    RtxPrintMessage("OBJECT|1*%s = NULL", recVariable->strName);
                }
            }
            else
            {
                RtxPrintMessage("Internal error !");
            }

            iFoundCount++;
        }

        recVariable++;
    }

    if (iFoundCount != 0)
    {
        RtxPrintMessage("%d variable(s) found", iFoundCount);
        return;
    }

    RtxPrintMessage("Variable %s not found", strPattern);
}

// Address: 0x0008EADE
void RtxSetCommand(char *strValue)
{
    LOG_INCOMPLETE_FUNCTION()

    char *strSource;
    char *strPattern;
    RtxVariableRecord *recVariable;
    int iSetCount;
    int iValueCount;
    int iValueIndex;
    int rgValues[13];
    char bType;

    strSource = strValue;
    strValue = ParseReadToken(strValue);
    recVariable = rgRtxVariableTable1A5F76;
    iSetCount = 0;
    iValueCount = 0;
    strPattern = rgstrRtxVariablePattern18BC37;

    if (strValue[0] == 0)
    {
        RtxPrintMessage("Variable not found");
        return;
    }

    strcpy(strPattern, strValue);

    for (iValueIndex = 0; iValueIndex < 10; iValueIndex++)
    {
        strSource = ParseNextListItem(strSource);
        strValue = ParseReadToken(strSource);

        if (strValue[0] == 0)
        {
            break;
        }

        rgValues[iValueCount] = (int)EvaluateValue(strValue);
        iValueCount++;
    }

    if (iValueCount == 0)
    {
        RtxPrintMessage("Missing parameter");
        return;
    }

    while (recVariable->strName != NULL)
    {
        if (MatchWildcardString(recVariable->strName, strPattern) == 1)
        {
            bType = recVariable->bType;

            if (bType == 'b')
            {
                *(char *)recVariable->pvValue = (char)rgValues[0];
            }
            else if (bType == 'w')
            {
                *(int16_t *)recVariable->pvValue = (int16_t)rgValues[0];
            }
            else if (bType == 'v')
            {
                if (iValueCount < 3)
                {
                    RtxPrintMessage("Missing parameter");
                    return;
                }

                *(int *)recVariable->pvValue = rgValues[0];
                *((int *)recVariable->pvValue + 1) = rgValues[1];
                *((int *)recVariable->pvValue + 2) = rgValues[2];
            }
            else if (bType == 'B' || bType == 'D' || bType == 'W' || bType == 'd' || bType == 's')
            {
                *(int *)recVariable->pvValue = rgValues[0];
            }
            else
            {
                RtxPrintMessage("Internal error !");
            }

            iSetCount++;
        }

        recVariable++;
    }

    if (iSetCount != 0)
    {
        RtxPrintMessage("%d variable(s) set", iSetCount);
        return;
    }

    RtxPrintMessage("Variable %s not found", strValue);
}

// Address: 0x0008ECF4
void RtxGetFlagCommand(char *strValue)
{
    LOG_INCOMPLETE_FUNCTION()

    char *strPattern;
    RtxDebugFlag *recFlag;
    int bType;
    int iFoundCount;
    char *strTypeText;

    strPattern = ParseReadToken(strValue);
    recFlag = pvRtxDebugFlagList1A5B64;
    iFoundCount = 0;
    strTypeText = rgstrRtxFlagTypeText18BD2A;

    if (strPattern[0] == 0)
    {
        RtxPrintMessage("Flag not found");
        return;
    }

    while (recFlag != NULL)
    {
        if (MatchWildcardString(recFlag->strName, strPattern) == 1)
        {
            bType = recFlagSystemState1A38E4.rgbTypes[recFlag->iIndex];

            if ((bType & 0xF) == 0)
            {
                strcpy(strTypeText, "bool|1");
            }
            else
            {
                switch (bType & 0xF)
                {
                    case 1:
                    {
                        strcpy(strTypeText, "flipflop|1");
                        break;
                    }
                    case 2:
                    {
                        strcpy(strTypeText, "counter|1");
                        break;
                    }
                    case 3:
                    {
                        strcpy(strTypeText, "number|1");
                        break;
                    }
                }
            }

            if ((bType & 0x10) != 0)
            {
                RtxPrintMessage("%s%s|3value %d|5set", strTypeText, recFlag->strName,
                                recFlagSystemState1A38E4.rgpiNames[recFlag->iIndex]);
            }
            else
            {
                RtxPrintMessage("%s%s|3value %d|5unset", strTypeText, recFlag->strName,
                                recFlagSystemState1A38E4.rgpiNames[recFlag->iIndex]);
            }

            iFoundCount++;
        }

        recFlag = recFlag->pNext;
    }

    if (iFoundCount != 0)
    {
        RtxPrintMessage("%d flag(s) found", iFoundCount);
        return;
    }

    RtxPrintMessage("Flag %s not found", strPattern);
}

// Address: 0x0008EE87
void RtxSetFlagCommand(char *strValue)
{
    LOG_INCOMPLETE_FUNCTION()

    char *strSource;
    char *strPattern;
    RtxDebugFlag *recFlag;
    int iSetCount;
    int iValueCount;
    int iValueIndex;
    int rgValues[2];

    strSource = strValue;
    strValue = ParseReadToken(strValue);
    recFlag = pvRtxDebugFlagList1A5B64;
    iSetCount = 0;
    iValueCount = 0;
    strPattern = rgstrRtxFlagPattern18BE2D;

    if (strValue[0] == 0)
    {
        RtxPrintMessage("Flag not found");
        return;
    }

    strcpy(strPattern, strValue);

    for (iValueIndex = 0; iValueIndex < 10; iValueIndex++)
    {
        strSource = ParseNextListItem(strSource);
        strValue = ParseReadToken(strSource);

        if (strValue[0] == 0)
        {
            break;
        }

        rgValues[iValueCount] = (int)EvaluateValue(strValue);
        iValueCount++;
    }

    if (iValueCount == 0)
    {
        RtxPrintMessage("Missing parameter");
        return;
    }

    if (iValueCount > 2)
    {
        RtxPrintMessage("Too many parameters");
        return;
    }

    while (recFlag != NULL)
    {
        if (MatchWildcardString(recFlag->strName, strPattern) == 1)
        {
            iSetCount++;

            if (iValueCount > 1)
            {
                if (rgValues[1] != 0)
                {
                    recFlagSystemState1A38E4.rgbTypes[recFlag->iIndex] |= 0x10;
                }
                else
                {
                    recFlagSystemState1A38E4.rgbTypes[recFlag->iIndex] ^= 0xEF;
                }
            }

            recFlagSystemState1A38E4.rgpiNames[recFlag->iIndex] = rgValues[0];
        }

        recFlag = recFlag->pNext;
    }

    if (iSetCount != 0)
    {
        RtxPrintMessage("%d flag(s) set", iSetCount);
        return;
    }

    RtxPrintMessage("Flag %s not found", strValue);
}

// Address: 0x0008F31C
void RtxConsoleCommand(char *strValue)
{
    LOG_INCOMPLETE_FUNCTION()

    char *strSource;
    char *strToken;
    int iIndex;
    int iLimit;
    FILE *file;

    strSource = strValue;
    strToken = ParseReadToken(strSource);

    if (strcmp(strToken, "clear") == 0)
    {
        RtxHideConsoleText();

        for (iIndex = 0; iIndex < RTX_MESSAGE_COUNT; iIndex++)
        {
            FreeMemory(strsRtxMessages[iIndex]);
            strsRtxMessages[iIndex] = NULL;
        }

        bConsoleOpenRequest1A5AE4 = TRUE;
        OpenConsoleSystem();
        RtxShowConsoleText();
        recRtxMessageRowColumn1A5AFC.iRow--;
        return;
    }

    if (strcmp(strToken, "font") == 0)
    {
        bConsoleFont1A5B08 = (bConsoleFont1A5B08 + 1) & 1;
        return;
    }

    if (strcmp(strToken, "shadow") == 0)
    {
        if (pvConsoleTextBuffer1A5B1C == NULL)
        {
            pvConsoleTextBuffer1A5B1C = (char *)rgbShadowPalette201DB8;
        }
        else
        {
            pvConsoleTextBuffer1A5B1C = NULL;
        }
        return;
    }

    if (strcmp(strToken, "write") == 0)
    {
        file = fopenRedguard("CONSOLE.LOG", "wb");

        if (file == NULL)
        {
            RtxPrintMessage("Error creating file CONSOLE.LOG");
            return;
        }

        iIndex = iRtxMessageIndex1A5AF0;

        while (iIndex != iRtxMessageIndex1A5AF8)
        {
            if (bRtxMessageNew[iIndex] == 0)
            {
                RtxPrintFormattedLineToFile(file, "> %s", strsRtxMessages[iIndex]);
            }
            else
            {
                RtxPrintFormattedLineToFile(file, "  %s", strsRtxMessages[iIndex]);
            }

            fputc('\n', file);
            iIndex++;

            if (iIndex >= RTX_MESSAGE_COUNT)
            {
                iIndex = 0;
            }
        }

        CloseFile(file);
        RtxPrintMessage("Console written to file CONSOLE.LOG");
        return;
    }

    if (strcmp(strToken, "save") == 0)
    {
        file = fopenRedguard("REDGUARD.CPF", "wb");

        if (file == NULL)
        {
            RtxPrintMessage("Error creating the file REDGUARD.CPF, preferences not saved");
            return;
        }

        WriteBlock(strConsoleVersion, 3, file);
        WriteFileInt(bConsoleFont1A5B08, file);

        if (pvConsoleTextBuffer1A5B1C != NULL)
        {
            WriteFileInt(1, file);
        }
        else
        {
            WriteFileInt(0, file);
        }

        WriteFileInt(dwConsoleEditColorIndex1A5B24, file);
        WriteFileInt(dwConsoleReportColorIndex1A5B28, file);
        WriteFileInt(dwConsoleScreenColorIndex1A5B2C, file);
        WriteFileInt(dwConsolePaperColorIndex1A5B30, file);
        WriteFileInt(iRtxHexLines1A5B60, file);
        WriteFileInt(bRtxConsolePaper1A5B6C, file);
        fputc(dwConsoleColor1A5B70, file);
        WriteFileInt(dwConsoleScreenLimit1A5AEC, file);
        CloseFile(file);
        RtxPrintMessage("Console preferences saved");
        return;
    }

    if (strcmp(strToken, "col0") == 0)
    {
        dwConsoleEditColorIndex1A5B24 = (dwConsoleEditColorIndex1A5B24 + 1) & 0xF;
        dwConsoleErrorColor1A5B34 = rgbTextColorIndex1B9C24[dwConsoleEditColorIndex1A5B24];
        RtxPrintMessage("Edit colour set to %d.", dwConsoleEditColorIndex1A5B24);
        return;
    }

    if (strcmp(strToken, "col1") == 0)
    {
        dwConsoleReportColorIndex1A5B28 = (dwConsoleReportColorIndex1A5B28 + 1) & 0xF;
        dwConsoleRegularColor1A5B38 = rgbTextColorIndex1B9C24[dwConsoleReportColorIndex1A5B28];
        RtxPrintMessage("Report colour set to %d.", dwConsoleReportColorIndex1A5B28);
        return;
    }

    if (strcmp(strToken, "col2") == 0)
    {
        dwConsoleScreenColorIndex1A5B2C = (dwConsoleScreenColorIndex1A5B2C + 1) & 0xF;
        iTextColorIndex1A5B3C = rgbTextColorIndex1B9C24[dwConsoleScreenColorIndex1A5B2C];
        RtxPrintMessage("|sOn screen colour set to %d.", dwConsoleScreenColorIndex1A5B2C);
        return;
    }

    if (strcmp(strToken, "col3") == 0)
    {
        if (bRtxConsolePaper1A5B6C == 0)
        {
            RtxPrintMessage("Can't change the background colour unless the console paper is turned off");
            return;
        }

        dwConsolePaperColorIndex1A5B30 = (dwConsolePaperColorIndex1A5B30 + 1) & 0xF;
        dwConsoleColor1A5B70 = rgbTextColorIndex1B9C24[dwConsolePaperColorIndex1A5B30];
        RtxPrintMessage("|sPaper colour set to %d.", dwConsolePaperColorIndex1A5B30);
        return;
    }

    if (strcmp(strToken, "hex") == 0)
    {
        strSource = ParseNextListItem(strSource);
        strToken = ParseReadToken(strSource);
        iRtxHexLines1A5B60 = (int)EvaluateValue(strToken);
        RtxPrintMessage("Hex display set to %d lines", iRtxHexLines1A5B60);
        return;
    }

    if (strcmp(strToken, "limit") == 0)
    {
        strSource = ParseNextListItem(strSource);
        strToken = ParseReadToken(strSource);

        if ((strToken != NULL) && (*strToken > ' ') && (*strToken < 'x'))
        {
            iLimit = (int)EvaluateValue(strToken);

            if ((iLimit < 0) || (iLimit > CONSOLE_SCREEN_LIMIT_MAX))
            {
                RtxPrintMessage("Bad limit, range is 0 to 300");
                return;
            }

            if ((iLimit << 8) == dwConsoleScreenLimit1A5AEC)
            {
                RtxPrintMessage("Limit not changed, same as old setting");
                return;
            }
        }
        else
        {
            RtxPrintMessage("Limit reset to 0");
            iLimit = 0;
            iRtxMaxVisibleRows1A5B14 = 0;
        }

        RtxPrintMessage("Limit set to %d", iLimit);
        dwConsoleScreenLimit1A5AEC = iLimit << 8;
        iRtxMaxVisibleRows1A5B14 = 0;
        RtxHideConsoleText();
        RtxShowConsoleText();
        return;
    }

    if (strcmp(strToken, "paper") == 0)
    {
        if (bRtxConsolePaper1A5B6C != 0)
        {
            bRtxConsolePaper1A5B6C = 0;
            RtxPrintMessage("Console background paper turned on");
        }
        else
        {
            bRtxConsolePaper1A5B6C = 1;
            RtxPrintMessage("Console background paper turned off");
        }
        return;
    }

    if (strcmp(strToken, "show") == 0)
    {
        RtxPrintMessage("Version|3%s", strConsoleVersion);
        RtxPrintMessage("Font|3%d", bConsoleFont1A5B08);
        RtxPrintMessage("Shadow|3%d", pvConsoleTextBuffer1A5B1C);
        RtxPrintMessage("Edit colour|3|e%d", dwConsoleEditColorIndex1A5B24);
        RtxPrintMessage("Report colour|3|r%d", dwConsoleReportColorIndex1A5B28);
        RtxPrintMessage("Screen colour|3|s%d", dwConsoleScreenColorIndex1A5B2C);

        if (bRtxConsolePaper1A5B6C != 0)
        {
            RtxPrintMessage("Paper colour|3%d", dwConsolePaperColorIndex1A5B30);
        }
        else
        {
            RtxPrintMessage("Paper colour|3|c%d", dwConsolePaperColorIndex1A5B30);
        }

        RtxPrintMessage("Hex lines|3%d", iRtxHexLines1A5B60);
        RtxPrintMessage("Paper|3%d", bRtxConsolePaper1A5B6C);
        RtxPrintMessage("Clear colour|3%d", dwConsoleColor1A5B70);
        RtxPrintMessage("Screen limit|3%d", dwConsoleScreenLimit1A5AEC >> 8);
        return;
    }

    RtxPrintMessage("Missing argument:");
    RtxPrintMessage("console clear");
    RtxPrintMessage("console write");
    RtxPrintMessage("console font");
    RtxPrintMessage("console shadow");
    RtxPrintMessage("console save");
    RtxPrintMessage("console col0|3|e(edit color)");
    RtxPrintMessage("console col1|3|r(report color)");
    RtxPrintMessage("console col2|3|s(on screen colour)");
    RtxPrintMessage("console col3|3|c(paper colour)");
    RtxPrintMessage("console hex,?");
    RtxPrintMessage("console limit,?");
    RtxPrintMessage("console paper");
    RtxPrintMessage("console show");
}

// Address: 0x0008FA9A
static char *RtxPrintFormattedLineToFile(FILE *file, char *strFormat, ...)
{
    LOG_INCOMPLETE_FUNCTION()

    int iColumn;
    int iIndentWidth;
    int iIndentStop;
    char *pvDest;
    va_list arguments;

    iColumn = 0;
    pvDest = strRtxFormatBufferPointer;

    va_start(arguments, strFormat);
    vsprintf(pvDest, strFormat, arguments);
    va_end(arguments);

    iIndentWidth = RTX_FORMAT_INDENT_WIDTH;

    while (*pvDest != '\0')
    {
        if (*pvDest == CONSOLE_ESCAPE_CHARACTER)
        {
            pvDest++;
            iIndentStop = iIndentWidth * (*pvDest - '0');

            while (iColumn < iIndentStop)
            {
                fputc(CONSOLE_SPACE_CHARACTER, file);
                iColumn++;
            }
        }
        else
        {
            if (*pvDest == '\n')
            {
                iColumn = 0;
            }
            else
            {
                iColumn++;
            }

            fputc((unsigned char)*pvDest, file);
        }

        pvDest++;
    }

    return pvDest;
}

// Address: 0x0008F011
void RtxPrintCommand(char *strValue)
{
    LOG_INCOMPLETE_FUNCTION()

    char *strSource;
    char *strToken;
    int iMessageIndex;
    int iPort;
    int iStatus;

    strSource = strValue;
    strToken = ParseReadToken(strSource);

    if (strcmp(strToken, "page") == 0)
    {
        iMessageIndex = iRtxMessageIndex1A5AF4;
    }
    else if (strcmp(strToken, "all") == 0)
    {
        iMessageIndex = iRtxMessageIndex1A5AF0;
    }
    else
    {
        RtxPrintMessage("Missing argument:");
        RtxPrintMessage("print page");
        RtxPrintMessage("print all");
        return;
    }

    iPort = FindAvailablePrinter();

    if (iPort == -1)
    {
        RtxPrintMessage("No available printers, printer may be busy");
        return;
    }

    iStatus = PrintTextToPrinter("Redguard Console Report\n\n", iPort);

    if ((iStatus != 0) && (iStatus != 4))
    {
        if (iStatus == 3)
        {
            RtxPrintMessage("The printer is out of paper");
            return;
        }
        else
        {
            RtxPrintMessage("Error outputting to printer");
            return;
        }
    }

    while (TRUE)
    {
        if (iMessageIndex == iRtxMessageIndex1A5AF8)
        {
            _bios_printer(_PRINTER_WRITE, iPort, '\f');
            _bios_printer(_PRINTER_WRITE, iPort, '\n');
            return;
        }

        iStatus = PrintTextToPrinter((char *)strsRtxMessages[iMessageIndex], iPort);

        if ((iStatus == 0) || (iStatus == 4))
        {
            iMessageIndex++;

            if (iMessageIndex >= RTX_MESSAGE_COUNT)
            {
                iMessageIndex = 0;
            }
        }
        else if (iStatus == 3)
        {
            RtxPrintMessage("The printer is out of paper");
            return;
        }
        else
        {
            RtxPrintMessage("Error outputting to printer");
            return;
        }
    }
}

// Address: 0x0008F18F
static int PrintTextToPrinter(char *strText, int iPort)
{
    LOG_INCOMPLETE_FUNCTION()

    int iStatus;

    iStatus = ReadPrinterStatus(iPort);

    if ((iStatus == 1) || (iStatus == 2) || (iStatus == 3))
    {
        return iStatus;
    }

    while (*strText != '\0')
    {
        _bios_printer(_PRINTER_WRITE, iPort, (unsigned char)*strText);

        if (*strText == '\n')
        {
            _bios_printer(_PRINTER_WRITE, iPort, '\n');
        }

        strText++;
    }

    _bios_printer(_PRINTER_WRITE, iPort, '\n');
    _bios_printer(_PRINTER_WRITE, iPort, '\n');

    return 0;
}

// Address: 0x0008F231
static int FindAvailablePrinter()
{
    LOG_INCOMPLETE_FUNCTION()

    int iPort;

    for (iPort = 0; iPort < RTX_PRINT_PORT_COUNT; iPort++)
    {
        if (((_bios_printer(_PRINTER_INIT, iPort, 0) & DOS_PRINTER_STATUS_ACKNOWLEDGE) != 0)
            && ((_bios_printer(_PRINTER_STATUS, iPort, 0) & DOS_PRINTER_STATUS_TIMEOUT) != 0))
        {
            return iPort;
        }
    }

    return -1;
}

// Address: 0x0008F299
static int ReadPrinterStatus(int iPort)
{
    LOG_INCOMPLETE_FUNCTION()

    int bStatus;

    bStatus = _bios_printer(_PRINTER_STATUS, iPort, 0);

    if ((bStatus & DOS_PRINTER_STATUS_ACKNOWLEDGE) == 0)
    {
        return 1;
    }

    if ((bStatus & DOS_PRINTER_STATUS_NOT_ENABLED) != 0)
    {
        return 2;
    }

    if ((bStatus & DOS_PRINTER_STATUS_OUT_OF_PAPER) != 0)
    {
        return 3;
    }

    if ((bStatus & DOS_PRINTER_STATUS_TIMEOUT) != 0)
    {
        return 0;
    }

    return 4;
}

// Address: 0x0008FB62
// Address: 0x0008FB62
void RtxObjectCommand(char *strValue)
{
    char *strToken = ParseReadToken(strValue);
    char *strKey;
    char *strName;
    char *strUppercaseName;
    char *strAttributeText = strsRtxObjectCommandText18C433;
    struct LibraryRecord *pvLibraryRecord = pLibraryRecord1A6196;
    struct ObjectRecord *pvObject;
    struct ObjectRecord *pvWalkObject;
    struct ObjectRecord *pvFoundObject = NULL;
    struct ObjectRecord *pvNearestObject = NULL;
    struct ObjectRecord *pvLastMatchedObject = NULL;
    struct AiAnimationRecord *pvAiAnimation;
    struct CombatRecord *pvCombatRecord;
    struct VcollideEntry *pvVcollideEntry;
    struct IntPoint *recLocationPosition;
    unsigned char *pbAttribute;
    intptr_t *piLocalEntry;
    char **ppStringEntry;
    int iVariableIndex = 0;
    int iAttributeIndex;
    int iLoopIndex;
    int iNearestDistance = 999999;
    int iDistance;
    int iValue;
    int iCount;
    int iFamilyId;

    (void)strAttributeText;
    (void)pvLibraryRecord;

    LOG_INCOMPLETE_FUNCTION()

    if (strcmp(strToken, "select") == 0)
    {
        RtxHideConsoleText();
        pvRtxAutomaticallySelectedObjectAddress = SelectMapObjectByMouse();
        strcpy(pvRtxUnknown1A5B20, strCursorScriptName1A4254);
        RtxShowConsoleText();

        if (pvRtxAutomaticallySelectedObjectAddress == NULL)
        {
            RtxPrintMessage("No object selected");
            return;
        }

        RtxPrintMessage("Object Selected:");
        ShowObjectRecord((struct ObjectRecord *)pvRtxAutomaticallySelectedObjectAddress);
        return;
    }

    if (strcmp(strToken, "closest") == 0)
    {
        for (pvWalkObject = recMapSystemState1A37AE.pvMapChainHead; pvWalkObject != NULL; pvWalkObject = pvWalkObject->pLast)
        {
            if (pvWalkObject != pvPlayerObject)
            {
                iDistance = Distance(pvPlayerObject->recPosition.iX - pvWalkObject->recPosition.iX,
                                     pvPlayerObject->recPosition.iY - pvWalkObject->recPosition.iY,
                                     pvPlayerObject->recPosition.iZ - pvWalkObject->recPosition.iZ) >> 8;

                if (iDistance < iNearestDistance)
                {
                    iNearestDistance = iDistance;
                    pvNearestObject = pvWalkObject;
                }
            }
        }

        if (pvNearestObject != NULL)
        {
            RtxPrintMessage("Object selected %d units from the player:", iNearestDistance);
            pvRtxAutomaticallySelectedObjectAddress = pvNearestObject;
            ShowObjectRecord(pvNearestObject);
            return;
        }

        RtxPrintMessage("No objects found within %d units of the player, console object unchanged", iNearestDistance);
        return;
    }

    if (strcmp(strToken, "player") == 0)
    {
        if (pvPlayerObject == NULL)
        {
            RtxPrintMessage("Can't select the player until the player object is created");
            return;
        }

        pvRtxAutomaticallySelectedObjectAddress = pvPlayerObject;
        strName = GetScriptName(pvPlayerObject->pvScript);
        strUppercaseName = GetUppercaseFileNameAndExtension(strName);
        strcpy(pvRtxUnknown1A5B20, strUppercaseName);
        RtxPrintMessage("Object Selected:");
        ShowObjectRecord(pvPlayerObject);
        return;
    }

    if (strcmp(strToken, "master") == 0)
    {
        strValue = ParseReadValue(strValue);
        strKey = ParseReadKey(strValue);

        if (strKey == NULL || strKey[0] == 0)
        {
            RtxPrintMessage("Missing master number.");
            return;
        }

        iValue = (int)EvaluateValue(strKey);

        if (iValue < 1 || iValue > 255 || pvFamilyMasterTable1F6080[iValue] == NULL)
        {
            RtxPrintMessage("%d is not a valid master object.");
            return;
        }

        pvRtxAutomaticallySelectedObjectAddress = pvFamilyMasterTable1F6080[iValue];
        strName = GetScriptName(pvFamilyMasterTable1F6080[iValue]->pvScript);
        strUppercaseName = GetUppercaseFileNameAndExtension(strName);
        strcpy(pvRtxUnknown1A5B20, strUppercaseName);
        RtxPrintMessage("Object Selected:");
        ShowObjectRecord((struct ObjectRecord *)pvRtxAutomaticallySelectedObjectAddress);
        return;
    }

    if (strcmp(strToken, "die") == 0)
    {
        RtxHideConsoleText();
        iCount = KillMapObjectsByMouse();
        RtxShowConsoleText();
        RtxPrintMessage("%d objects killed", iCount);
        return;
    }

    if (strcmp(strToken, "zap") == 0)
    {
        if (strToken[0] != 0 && pvRtxAutomaticallySelectedObjectAddress == NULL)
        {
            RtxPrintMessage("No object selected, use 'object select'");
            return;
        }

        strValue = ParseReadValue(strValue);
        strKey = ParseReadKey(strValue);

        if (strKey != NULL && strKey[0] != 0)
        {
            RtxPrintMessage("Missing argument, add a negative or positive zap amount.");
            return;
        }

        pvObject = (struct ObjectRecord *)pvRtxAutomaticallySelectedObjectAddress;
        ShowObjectRecord(pvObject);
        iValue = atoi(strKey);
        zapobject(pvObject, iValue);
        RtxPrintMessage("Object zapped with %d.", iValue);
        return;
    }

    if (strcmp(strToken, "anim") == 0)
    {
        if (strToken[0] != 0 && pvRtxAutomaticallySelectedObjectAddress == NULL)
        {
            RtxPrintMessage("No object selected, use 'object select'");
            return;
        }

        pvObject = (struct ObjectRecord *)pvRtxAutomaticallySelectedObjectAddress;
        pvAiAnimation = pvObject->pvAiAnimation;
        RtxPrintMessage("Animation Frame %d out of %d", pvAiAnimation->iProgramCounter,
                        pvAiAnimation->rgpAnimationGroup[pvAiAnimation->iCurrentAnimation]->iFrameCount);
        return;
    }

    if (strcmp(strToken, "attr") == 0)
    {
        if (strToken[0] != 0 && pvRtxAutomaticallySelectedObjectAddress == NULL)
        {
            RtxPrintMessage("No object selected, use 'object select'");
            return;
        }

        pvObject = (struct ObjectRecord *)pvRtxAutomaticallySelectedObjectAddress;
        ShowObjectRecord(pvObject);
        strValue = ParseReadValue(strValue);
        strKey = ParseReadKey(strValue);

        if (strKey == NULL || strKey[0] == 0)
        {
            RtxPrintMessage("Attribute Information:");

            if (pvObject->pvFamily == NULL)
            {
                RtxPrintMessage("Object has no attributes");
                return;
            }

            for (iAttributeIndex = 0; rgstrRtxAttributeName1A5F89[iAttributeIndex] != NULL; iAttributeIndex++)
            {
                RtxPrintMessage("%s = %d", rgstrRtxAttributeName1A5F89[iAttributeIndex],
                                pvObject->pvFamily->rgFlag[iAttributeIndex]);
            }

            RtxPrintMessage("Total of %d attributes found", iAttributeIndex);
            return;
        }

        if (pvObject->pvFamily == NULL)
        {
            RtxPrintMessage("Object has no attributes, creating attribute set defaulted to 0 values");
            pvObject->pvFamily = (FamilyRecord *)AllocateMemory(FAMILY_RECORD_SIZE);
            memset(pvObject->pvFamily, 0, FAMILY_RECORD_SIZE);
        }

        for (iAttributeIndex = 0;; iAttributeIndex++)
        {
            if (rgstrRtxAttributeName1A5F89[iAttributeIndex] == NULL)
            {
                RtxPrintMessage("Attribute %s is not a defined attribute.");
                RtxPrintMessage("Use \"object attr\" to display all legal attribute names");
                return;
            }

            if (strcmp(strKey, rgstrRtxAttributeName1A5F89[iAttributeIndex]) == 0)
            {
                break;
            }
        }

        strValue = ParseReadValue(strValue);
        strKey = ParseReadKey(strValue);

        if (strcmp(strKey, ",") == 0 || strcmp(strKey, "=") == 0)
        {
            strValue = ParseReadValue(strValue);
            strKey = ParseReadKey(strValue);
        }

        pbAttribute = &pvObject->pvFamily->rgFlag[iAttributeIndex];
        *pbAttribute = (unsigned char)EvaluateValue(strKey);
        RtxPrintMessage("%s = %d", rgstrRtxAttributeName1A5F89[iAttributeIndex], *pbAttribute);
        return;
    }

    if (strcmp(strToken, "coord") == 0 || strcmp(strToken, "quick") == 0)
    {
        if (pvRtxAutomaticallySelectedObjectAddress == NULL)
        {
            RtxPrintMessage("No object selected, use 'object select'");
            return;
        }

        pvObject = (struct ObjectRecord *)pvRtxAutomaticallySelectedObjectAddress;
        ShowObjectRecord(pvObject);

        if (strcmp(strToken, "quick") == 0)
        {
            RtxPrintMessage("\nQuick info:");
            RtxPrintMessage("grid %d, active %d, hide %d, dead %d, static %d, hand item %d, weapon drawn %d, torch %d",
                            pvObject->iMapGridIndex, pvObject->bActive, pvObject->bHidden, pvObject->bDead,
                            pvObject->b3DArtObject, pvObject->bTorchItemKey, pvObject->bWeaponDrawn, pvObject->bTorchBurn);

            RtxPrintMessage("fall %d, jump %d, extra/time %d/%d, slide %d, origin %d",
                            pvObject->bFallFlag, pvObject->bJumpState, pvObject->bWeaponState, pvObject->bWeaponStateNext,
                            pvObject->iJumpTargetY1C2);
        }

        RtxPrintMessage("\nCo-ordinates:");
        RtxPrintMessage("Position|2(%d, %d, %d)|5(%d, %d, %d)",
                        pvObject->recPosition.iX, pvObject->recPosition.iY, pvObject->recPosition.iZ,
                        pvObject->recPosition.iX >> 8, pvObject->recPosition.iY >> 8, pvObject->recPosition.iZ >> 8);
        RtxPrintMessage("Start pos|2(%d, %d, %d)|5(%d, %d, %d)",
                        pvObject->recLocation.iX, pvObject->recLocation.iY, pvObject->recLocation.iZ,
                        pvObject->recLocation.iX >> 8, pvObject->recLocation.iY >> 8, pvObject->recLocation.iZ >> 8);
        RtxPrintMessage("Slave pos|2(%d, %d, %d)|5(%d, %d, %d)",
                        pvObject->iPositionX2, pvObject->iPositionY2, pvObject->iPositionZ2,
                        pvObject->iPositionX2 >> 8, pvObject->iPositionY2 >> 8, pvObject->iPositionZ2 >> 8);
        RtxPrintMessage("Angle|2(%d, %d, %d)", pvObject->recAngle.iX, pvObject->recAngle.iY, pvObject->recAngle.iZ);
        RtxPrintMessage("Start angle|2(%d, %d, %d)", pvObject->recStartAngle.iX, pvObject->recStartAngle.iY, pvObject->recStartAngle.iZ);
        RtxPrintMessage("Slave angle|2(%d, %d, %d)", pvObject->recAngle2.iX, pvObject->recAngle2.iY, pvObject->recAngle2.iZ);
        return;
    }

    if (strcmp(strToken, "monitor") == 0)
    {
        if (pvRtxAutomaticallySelectedObjectAddress == NULL)
        {
            RtxPrintMessage("No object selected, use 'object select'");
            return;
        }

        pvObject = (struct ObjectRecord *)pvRtxAutomaticallySelectedObjectAddress;

        if (pvObject == pvDebugMonitorObject1A642A)
        {
            pvDebugMonitorObject1A642A = NULL;
            RtxPrintMessage("Object monitor disabled");
            return;
        }

        RtxPrintMessage("Monitor object set to:");
        ShowObjectRecord(pvObject);
        pvDebugMonitorObject1A642A = pvObject;
        return;
    }

    if (strcmp(strToken, "combat") == 0)
    {
        if (strToken[0] != 0 && pvRtxAutomaticallySelectedObjectAddress == NULL)
        {
            RtxPrintMessage("No object selected, use 'object select'");
            return;
        }

        pvObject = (struct ObjectRecord *)pvRtxAutomaticallySelectedObjectAddress;
        ShowObjectRecord(pvObject);

        if (pvObject->pvCombat == NULL)
        {
            RtxPrintMessage("Object is not combat capable");
            return;
        }

        RtxPrintMessage("\nCombat:");
        ShowCombatRecord(pvObject);
        return;
    }

    if (strcmp(strToken, "size") == 0)
    {
        if (pvRtxAutomaticallySelectedObjectAddress == NULL)
        {
            RtxPrintMessage("No object selected, use 'object select'");
            return;
        }

        pvObject = (struct ObjectRecord *)pvRtxAutomaticallySelectedObjectAddress;
        ShowObjectRecord(pvObject);
        ShowSizeReport(pvObject);
        return;
    }

    if (strcmp(strToken, "vcollide") == 0)
    {
        if (strToken[0] != 0 && pvRtxAutomaticallySelectedObjectAddress == NULL)
        {
            RtxPrintMessage("No object selected, use 'object select'");
            return;
        }

        pvObject = (struct ObjectRecord *)pvRtxAutomaticallySelectedObjectAddress;
        ShowObjectRecord(pvObject);
        pvVcollideEntry = pvObject->pvVcollideEntries;

        if (pvVcollideEntry == NULL)
        {
            RtxPrintMessage("\nObject has no vcollide spheres");
            return;
        }

        RtxPrintMessage("\nObject has %d vcollide spheres:", pvObject->iVSphereCount);

        for (iLoopIndex = 0; iLoopIndex < pvObject->iVSphereCount; iLoopIndex++)
        {
            RtxPrintMessage("Sphere %d|2vertex %d|4radius %d", iLoopIndex, pvVcollideEntry->wVertexIndex, pvVcollideEntry->iSize);
            pvVcollideEntry++;
        }

        return;
    }

    if (strcmp(strToken, "general") == 0)
    {
        if (strToken[0] != 0 && pvRtxAutomaticallySelectedObjectAddress == NULL)
        {
            RtxPrintMessage("No object selected, use 'object select'");
            return;
        }

        pvObject = (struct ObjectRecord *)pvRtxAutomaticallySelectedObjectAddress;
        ShowObjectRecord(pvObject);
        RtxPrintMessage("\nGeneral:");

        while (rgObjectVariableTable1A5015[iVariableIndex].strName != NULL)
        {
            iVariableIndex++;
        }

        for (iLoopIndex = 0; iLoopIndex < iVariableIndex; iLoopIndex++)
        {
            RtxPrintMessage("%s", FormatObjectVariableReport(pvObject, iLoopIndex));
        }

        if (pvObject->b3DArtObject == 0 && pvObject->pvAiAnimation != NULL)
        {
            pvAiAnimation = pvObject->pvAiAnimation;
            RtxPrintMessage("\nAnimation:");
            RtxPrintMessage("Anim group.frame.real|3%d.%d.%d", pvAiAnimation->iCurrentAnimation,
                            pvAiAnimation->iProgramCounter, pvAiAnimation->bFramesPlayed);
            RtxPrintMessage("Anim handle.frame|3%d.%d", pvObject->wCharacterAnimationHandle, pvObject->wCharacterAnimationFrame);

            if (pvAiAnimation->iCurrentAnimation != -1)
            {
                RtxPrintMessage("Group name|3%s", rgAnimationNames1A4290[pvAiAnimation->iCurrentAnimation]);
            }

            if (pvAiAnimation->iNextAnimation != -1)
            {
                RtxPrintMessage("Group next|3%s", rgAnimationNames1A4290[pvAiAnimation->iNextAnimation]);
            }
        }

        if (pvObject->pvCombat != NULL)
        {
            pvCombatRecord = pvObject->pvCombat;
            RtxPrintMessage("\nCombat:");
            RtxPrintMessage("Combat line|3(%d,%d,%d)\n|3(%d,%d,%d)",
                            pvCombatRecord->recLineBot1C.iX, pvCombatRecord->recLineBot1C.iY, pvCombatRecord->recLineBot1C.iZ,
                            pvCombatRecord->recLineTop10.iX, pvCombatRecord->recLineTop10.iY, pvCombatRecord->recLineTop10.iZ);
            RtxPrintMessage("Combat length|3%d",
                            Distance(pvCombatRecord->recLineBot1C.iX - pvCombatRecord->recLineTop10.iX,
                                     pvCombatRecord->recLineBot1C.iY - pvCombatRecord->recLineTop10.iY,
                                     pvCombatRecord->recLineBot1C.iZ - pvCombatRecord->recLineTop10.iZ));
            RtxPrintMessage("Combat delay|3%d", pvCombatRecord->iCombatDelay);
        }

        return;
    }

    if (strcmp(strToken, "goto") == 0)
    {
        if (pvRtxAutomaticallySelectedObjectAddress == NULL)
        {
            RtxPrintMessage("No object selected, use 'object select'");
            return;
        }

        RtxPrintMessage("Moving player to object:");
        pvObject = (struct ObjectRecord *)pvRtxAutomaticallySelectedObjectAddress;
        ShowObjectRecord(pvObject);
        pvPlayerObject->recPosition = pvObject->recPosition;
        return;
    }

    if (strcmp(strToken, "locals") == 0)
    {
        if (strToken[0] != 0 && pvRtxAutomaticallySelectedObjectAddress == NULL)
        {
            RtxPrintMessage("No object selected, use 'object select'");
            return;
        }

        pvObject = (struct ObjectRecord *)pvRtxAutomaticallySelectedObjectAddress;
        ShowObjectRecord(pvObject);
        RtxPrintMessage("Local Variable Information:");
        RtxPrintMessage("Local index %d, run time locals %d, (run time list 0x%p",
                        pvObject->iScriptStackOffset, pvObject->bRuntimeLocalCount, pvObject->pvRuntimeLocalList);

        if (pvObject->iScriptStackOffset == -1 || pvObject->iScriptStackOffset == 0)
        {
            RtxPrintMessage("Object %p has no local variables", pvObject);
            return;
        }

#if defined(PORTED)
        piLocalEntry = (intptr_t *)((char *)pvTaskScriptStack1A2107 + (pvObject->iScriptStackOffset / (int)sizeof(intptr_t)) * (int)sizeof(intptr_t));
#else
        piLocalEntry = (int *)((char *)pvTaskScriptStack1A2107 + 4 * (pvObject->iScriptStackOffset / 4));
#endif
        iCount = (int)*piLocalEntry++;
        iLoopIndex = 0;
        RtxPrintMessage("Object %p has %d local variables:\n", pvObject, iCount);

        while (iCount-- > 0)
        {
            RtxPrintMessage("Local %d|2= %d", iLoopIndex, *piLocalEntry);
            iLoopIndex++;
            piLocalEntry++;
        }

        return;
    }

    if (strcmp(strToken, "locations") == 0)
    {
        if (pvRtxAutomaticallySelectedObjectAddress == NULL)
        {
            RtxPrintMessage("No object selected, use 'object select'");
            return;
        }

        pvObject = (struct ObjectRecord *)pvRtxAutomaticallySelectedObjectAddress;
        ShowObjectRecord(pvObject);

        if (pvObject->pvLocation == NULL || (iCount = pvObject->pvLocation->iCount) == 0)
        {
            RtxPrintMessage("No locations found");
            return;
        }

        RtxPrintMessage("Location Information:");

        for (iLoopIndex = 0; iLoopIndex < iCount; iLoopIndex++)
        {
            recLocationPosition = FindObjectLocation3ACFF(pvObject, iLoopIndex);
            RtxPrintMessage("Location %d|2(%d, %d, %d)|5(%d, %d, %d)",
                            iLoopIndex,
                            recLocationPosition->iX, recLocationPosition->iY, recLocationPosition->iZ,
                            recLocationPosition->iX >> 8, recLocationPosition->iY >> 8, recLocationPosition->iZ >> 8);
        }

        RtxPrintMessage("%d location(s) found.", iCount);
        return;
    }

    if (strcmp(strToken, "matrix") == 0)
    {
        if (pvRtxAutomaticallySelectedObjectAddress == NULL)
        {
            RtxPrintMessage("No object selected, use 'object select'");
            return;
        }

        pvObject = (struct ObjectRecord *)pvRtxAutomaticallySelectedObjectAddress;
        ShowObjectRecord(pvObject);
        RtxPrintMessage("Matrix Information:");
        RtxPrintMessage("Left|2Up|4Heading");

#pragma warning(push)
#pragma warning(disable : 4477)
        RtxPrintMessage("%d,|2%d,|4%d", pvObject->recAnimation.rgfltMatrix2C[2], pvObject->recAnimation.rgfltMatrix2C[1], pvObject->recAnimation.rgfltMatrix2C[0]);
        RtxPrintMessage("%d,|2%d,|4%d", pvObject->recAnimation.rgfltMatrix2C[5], pvObject->recAnimation.rgfltMatrix2C[4], pvObject->recAnimation.rgfltMatrix2C[3]);
        RtxPrintMessage("%d,|2%d,|4%d", pvObject->recAnimation.rgfltMatrix2C[8], pvObject->recAnimation.rgfltMatrix2C[7], pvObject->recAnimation.rgfltMatrix2C[6]);
#pragma warning(pop)
        return;
    }

    if (strcmp(strToken, "strings") == 0)
    {
        if (pvRtxAutomaticallySelectedObjectAddress == NULL)
        {
            RtxPrintMessage("No object selected, use 'object select'");
            return;
        }

        pvObject = (struct ObjectRecord *)pvRtxAutomaticallySelectedObjectAddress;
        ShowObjectRecord(pvObject);
        RtxPrintMessage("Strings Information:");

        if (pvObject->iRecordStackOffset == -1 || pvObject->iScriptStackOffset == -1)
        {
            RtxPrintMessage("Object %p has no strings", pvObject);
            return;
        }

#if defined(PORTED)
        ppStringEntry = (char **)&pvTaskRecordStack1A210F[pvObject->iRecordStackOffset / (int)sizeof(intptr_t)];
        iCount = (int)((intptr_t *)((char *)pvTaskScriptStack1A2107 + (pvObject->iScriptStackOffset / (int)sizeof(intptr_t)) * (int)sizeof(intptr_t)))[1];
#else
        ppStringEntry = (char **)&pvTaskRecordStack1A210F[pvObject->iRecordStackOffset / 4];
        iCount = ((int *)pvTaskScriptStack1A2107)[pvObject->iScriptStackOffset / 4 + 1];
#endif
        iLoopIndex = 0;
        RtxPrintMessage("Object %p has %d strings:\n", pvObject, iCount);

        while (iCount-- > 0)
        {
            RtxPrintMessage("String %d|2= %s", iLoopIndex, *ppStringEntry);
            iLoopIndex++;
            ppStringEntry++;
        }

        return;
    }

    if (strcmp(strToken, "script") == 0)
    {
        if (pvRtxAutomaticallySelectedObjectAddress == NULL)
        {
            RtxPrintMessage("No object selected, use 'object select'");
            return;
        }

        pvObject = (struct ObjectRecord *)pvRtxAutomaticallySelectedObjectAddress;
        ShowObjectRecord(pvObject);
        RtxPrintMessage("Script Information");
        RtxPrintScriptStatements(pvObject, pvObject->pvScript);
        return;
    }

    if (strcmp(strToken, "family") == 0)
    {
        if (strToken[0] != 0 && pvRtxAutomaticallySelectedObjectAddress == NULL)
        {
            RtxPrintMessage("No object selected, use 'object select'");
            return;
        }

        pvObject = (struct ObjectRecord *)pvRtxAutomaticallySelectedObjectAddress;
        ShowObjectRecord(pvObject);
        RtxPrintMessage("Family Information:\n", pvObject);
        RtxPrintMessage("Master %d, Slave %d, Group %d, User %d",
                        pvObject->pvFamily->Flags.bMasterId, pvObject->pvFamily->Flags.bSlaveId,
                        pvObject->pvFamily->Flags.bGroupIndex, pvObject->pvFamily->Flags.bUserIndex);

        if (pvObject->pvFamily->Flags.bMasterId != 0)
        {
            iFamilyId = pvObject->pvFamily->Flags.bMasterId;
            RtxPrintMessage("Object|1Master(%d) position (%d,%d,%d) angle (%d,%d,%d)",
                            iFamilyId,
                            rgFamilyMapPosition1F4880[iFamilyId].recPosition.iX >> 8,
                            rgFamilyMapPosition1F4880[iFamilyId].recPosition.iY >> 8,
                            rgFamilyMapPosition1F4880[iFamilyId].recPosition.iZ >> 8,
                            rgFamilyMapFlags1F5480[iFamilyId].recAngle.iX,
                            rgFamilyMapFlags1F5480[iFamilyId].recAngle.iY,
                            rgFamilyMapFlags1F5480[iFamilyId].recAngle.iZ);
        }

        if (pvObject->pvFamily->Flags.bSlaveId != 0)
        {
            iFamilyId = pvObject->pvFamily->Flags.bSlaveId;
            RtxPrintMessage("Master|1Master(%d) position (%d,%d,%d) angle (%d,%d,%d)",
                            iFamilyId,
                            rgFamilyMapPosition1F4880[iFamilyId].recPosition.iX >> 8,
                            rgFamilyMapPosition1F4880[iFamilyId].recPosition.iY >> 8,
                            rgFamilyMapPosition1F4880[iFamilyId].recPosition.iZ >> 8,
                            rgFamilyMapFlags1F5480[iFamilyId].recAngle.iX,
                            rgFamilyMapFlags1F5480[iFamilyId].recAngle.iY,
                            rgFamilyMapFlags1F5480[iFamilyId].recAngle.iZ);
        }

        return;
    }

    if (strcmp(strToken, "search") == 0)
    {
        strValue = ParseReadValue(strValue);
        strKey = ParseReadKey(strValue);
        pvWalkObject = BuildEntireMap();
        iCount = 0;

        while (pvWalkObject != NULL)
        {
            strName = GetScriptName(pvWalkObject->pvScript);
            strUppercaseName = GetUppercaseFileNameAndExtension(strName);

            if (MatchWildcardString(strUppercaseName, strKey) == 1)
            {
                iCount++;
                ShowObjectRecord(pvWalkObject);
                pvLastMatchedObject = pvWalkObject;
            }

            pvWalkObject = pvWalkObject->pLast;
        }

        pwMapGridRemapActiveCell1A3796 = NULL;

        if (iCount == 0)
        {
            RtxPrintMessage("No objects found.");
            return;
        }

        if (iCount > 1)
        {
            RtxPrintMessage("%d object(s) found.", iCount);
            return;
        }

        RtxPrintMessage("One object found, this object has been automatically selected");
        pvRtxAutomaticallySelectedObjectAddress = pvLastMatchedObject;
        strName = GetScriptName(pvLastMatchedObject->pvScript);
        strUppercaseName = GetUppercaseFileNameAndExtension(strName);
        strcpy(pvRtxUnknown1A5B20, strUppercaseName);
        return;
    }

    if (strToken[0] == 0)
    {
        RtxPrintMessage("Missing argument:");
        RtxPrintMessage("object select");
        RtxPrintMessage("object master <master number to select>");
        RtxPrintMessage("object search <ai script to search for>");
        RtxPrintMessage("object general");
        RtxPrintMessage("object quick");
        RtxPrintMessage("object coord");
        RtxPrintMessage("object monitor");
        RtxPrintMessage("object matrix");
        RtxPrintMessage("object locals");
        RtxPrintMessage("object locations");
        RtxPrintMessage("object strings");
        RtxPrintMessage("object script");
        RtxPrintMessage("object family");
        RtxPrintMessage("object zap <amount>");
        RtxPrintMessage("object <address to select>");
        RtxPrintMessage("object \"<name of object>\"");
        RtxPrintMessage("object player");
        RtxPrintMessage("object attr");
        RtxPrintMessage("object attr name = value");
        RtxPrintMessage("object goto");
        RtxPrintMessage("object die");
        RtxPrintMessage("object combat");
        RtxPrintMessage("object vcollide");
        RtxPrintMessage("object closest");
        return;
    }

    if (strToken[0] == '"')
    {
        strToken[strlen(strToken) - 1] = 0;
        pvFoundObject = FindObjectByName(strToken + 1);

        if (pvFoundObject == NULL)
        {
            RtxPrintMessage("No object, equate or variable named %s can be found by the librarian.", strToken);
            RtxPrintMessage("Object selection unchanged");
            return;
        }
    }
    else
    {
        pvFoundObject = (struct ObjectRecord *)EvaluateValue(strToken);

        if (pvFoundObject == (struct ObjectRecord *)1)
        {
            RtxPrintMessage("No such object can be found by the librarain.");
            RtxPrintMessage("Object selection unchanged");
            return;
        }
    }

    pvRtxAutomaticallySelectedObjectAddress = pvFoundObject;
    strName = GetScriptName(pvFoundObject->pvScript);
    strUppercaseName = GetUppercaseFileNameAndExtension(strName);
    strcpy(pvRtxUnknown1A5B20, strUppercaseName);
    RtxPrintMessage("Object Selected:");
    ShowObjectRecord(pvFoundObject);
}

// Address: 0x00091E9C
// Address: 0x00091E9C
void RtxRecoverCommand(char *strValue)
{
    LOG_INCOMPLETE_FUNCTION()

    (void)strValue;

    if (recSystemExitState1A1E6F.iStage == -1)
    {
        RtxPrintMessage("No errors to recover from");
    }
    else if (recSystemExitState1A1E6F.iStage != 0)
    {
        RtxPrintMessage("Suspected bad system integrity, recover not possible");
    }
    else
    {
        iDebugAttemptRecover = TRUE;
        bKeyboardDataFlag1A79AB = TRUE;
    }
}

// Address: 0x00091EF9
// Address: 0x00091EF9
void RtxBreakCommand(char *strValue)
{
    LOG_INCOMPLETE_FUNCTION()

    (void)strValue;

    RtxRestoreMode();
    bKeyboardDataFlag1A79AB = FALSE;
    iDebugConsoleError = 0;
    iDebugAttemptRecover = 0;
    iDebugSoftwareInterrupt = 0;
    SysExit(141);
}

// Address: 0x00091F42
// Address: 0x00091F42
void RtxLoadCommand(char *strValue)
{
    LOG_INCOMPLETE_FUNCTION()

    char *strSource;
    char *strKey;

    strSource = strValue;
    strKey = ParseReadKey(strSource);

    if (strKey == NULL || *strKey == '\0')
    {
        RtxPrintMessage("Syntax Error: load MAP NUMBER[,MARKER][,ANGLE]");
        return;
    }

    recWorldLoadState1A3F58.iNextWorldNumber = (int)EvaluateValue(strKey);
    recWorldLoadState1A3F58.iNextMarkerNumber = 0;
    recWorldLoadState1A3F58.iNextLoadFlags = 0;

    strSource = ParseNextListItem(strSource);
    strKey = ParseReadToken(strSource);

    if (strKey != NULL && *strKey != '\0')
    {
        recWorldLoadState1A3F58.iNextMarkerNumber = (int)EvaluateValue(strKey);

        strSource = ParseNextListItem(strSource);
        strKey = ParseReadToken(strSource);

        if (strKey != NULL && *strKey != '\0')
        {
            recWorldLoadState1A3F58.iNextLoadFlags = (int)EvaluateValue(strKey);
        }
    }

    bKeyboardDataFlag1A79AB = TRUE;

    if (bFxLightFlag1A5B7C != 0)
    {
        bFxLightFlag1A5B7C = 2;
    }
}

// Address: 0x0018D520
static char strRtxPokeAddress18D520[] = "0x00000000";

// Address: 0x00091AD3
// Address: 0x00091AD3
void RtxPokeCommand(char *strValue)
{
    LOG_INCOMPLETE_FUNCTION()

    char *strSource;
    char *strToken;
    int iAddress;
    int iItemValue;
    int iSavedHexLines;

    strSource = strValue;
    strToken = ParseReadToken(strSource);
    iAddress = (int)EvaluateValue(strToken);
    sprintf(strRtxPokeAddress18D520 + 2, "%08x", iAddress);

    if (iAddress == 1)
    {
        RtxPrintMessage("Illegal address");
        return;
    }

    while (TRUE)
    {
        strSource = ParseNextListItem(strSource);
        strToken = ParseReadToken(strSource);

        if (strToken == NULL || *strToken == '\0')
        {
            break;
        }

        iItemValue = (int)EvaluateValue(strToken);

        if (iItemValue > 255 || iItemValue < -128)
        {
            RtxPrintMessage("Illegal value: %s", strToken);
            return;
        }
    }

    RtxAdvanceMessageRing();
    iSavedHexLines = iRtxHexLines1A5B60;
    iRtxHexLines1A5B60 = 1;
    RtxHexCommand(strRtxPokeAddress18D520);
    iRtxHexLines1A5B60 = iSavedHexLines;
}

// Address: 0x00092034
// Address: 0x00092034
void RtxLogPlayerCommand(char *strValue)
{
    LOG_INCOMPLETE_FUNCTION()

    char *strKey;

    strKey = ParseReadKey(strValue);

    if (strcmp(strKey, "off") == 0)
    {
        RtxPrintMessage("Player logging turned off");
        recDebugQuoteFlags1A1D63.iPlayerFlags = 0;
    }
    else if (strcmp(strKey, "console") == 0)
    {
        if ((recDebugQuoteFlags1A1D63.iPlayerFlags & 1) != 0)
        {
            recDebugQuoteFlags1A1D63.iPlayerFlags &= ~1;
            RtxPrintMessage("Player console logging turned off");
        }
        else
        {
            recDebugQuoteFlags1A1D63.iPlayerFlags |= 1;
            RtxPrintMessage("Player console logging turned on");
        }
    }
    else if (strcmp(strKey, "screen") == 0)
    {
        if ((recDebugQuoteFlags1A1D63.iPlayerFlags & 2) != 0)
        {
            recDebugQuoteFlags1A1D63.iPlayerFlags &= ~2;
            RtxPrintMessage("Player screen logging turned off");
        }
        else
        {
            recDebugQuoteFlags1A1D63.iPlayerFlags |= 2;
            RtxPrintMessage("Player screen logging turned on");
        }
    }
    else
    {
        RtxPrintMessage("Missing argument:");
        RtxPrintMessage("logplayer off");
        RtxPrintMessage("logplayer console");
        RtxPrintMessage("logplayer screen");
    }
}

// Address: 0x00092152
// Address: 0x00092152
void RtxLogMonitorCommand(char *strValue)
{
    LOG_INCOMPLETE_FUNCTION()

    char *strKey;

    strKey = ParseReadKey(strValue);

    if (strcmp(strKey, "off") == 0)
    {
        RtxPrintMessage("Monitor object logging turned off");
        recDebugQuoteFlags1A1D63.iObjectFlags = 0;
    }
    else if (strcmp(strKey, "console") == 0)
    {
        if ((recDebugQuoteFlags1A1D63.iObjectFlags & 1) != 0)
        {
            recDebugQuoteFlags1A1D63.iObjectFlags &= ~1;
            RtxPrintMessage("Monitor object console logging turned off");
        }
        else
        {
            recDebugQuoteFlags1A1D63.iObjectFlags |= 1;
            RtxPrintMessage("Monitor object console logging turned on");
        }
    }
    else if (strcmp(strKey, "screen") == 0)
    {
        if ((recDebugQuoteFlags1A1D63.iObjectFlags & 2) != 0)
        {
            recDebugQuoteFlags1A1D63.iObjectFlags &= ~2;
            RtxPrintMessage("Monitor object screen logging turned off");
        }
        else
        {
            recDebugQuoteFlags1A1D63.iObjectFlags |= 2;
            RtxPrintMessage("Monitor object screen logging turned on");
        }
    }
    else
    {
        RtxPrintMessage("Missing argument:");
        RtxPrintMessage("logmonitor off");
        RtxPrintMessage("logmonitor console");
        RtxPrintMessage("logmonitor screen");
    }
}

// Address: 0x00092270
// Address: 0x00092270
static void RtxPrintScriptStatements(struct ObjectRecord *pvObject, char *pScript)
{
    LOG_INCOMPLETE_FUNCTION()

    ScriptLabelRecord *pvLabelRecord;
    ScriptLabelRecord *pvNextLabelRecord;

    pvLabelRecord = pvScriptLabelList1A32C1;
    while (pvLabelRecord != NULL)
    {
        pvNextLabelRecord = pvLabelRecord->pNext;
        FreeMemory(pvLabelRecord);
        pvLabelRecord = pvNextLabelRecord;
    }
    pvScriptLabelList1A32C1 = NULL;

    if (strScriptReportBuffer1A32C5 == NULL)
    {
        strScriptReportBuffer1A32C5 = AllocateMemory(SCRIPT_REPORT_BUFFER_SIZE);
    }

    pvScriptDisassembleObject1A32C9 = pvObject;
    iScriptPipeDepth1A32CD = 0;
    memset(strScriptLabelBuffer1A32D1, 0, SCRIPT_LABEL_NAME_BUFFER_SIZE);
    iScriptLabelCount1A32D5 = 0;
    bScriptDisassembleDone1A32D9 = FALSE;

    while (bScriptDisassembleDone1A32D9 == FALSE)
    {
        memset(strScriptReportBuffer1A32C5, 0, SCRIPT_REPORT_BUFFER_SIZE);
        pScript = DisassembleScriptStatement(pScript);
        RtxPrintMessage(strScriptReportBuffer1A32C5);
    }
}

// Address: 0x0009233F
void RtxSetMarkerCommand(char *strValue)
{
    LOG_INCOMPLETE_FUNCTION()

    int iMarker;

    strValue = ParseReadKey(strValue);
    iMarker = (int)EvaluateValue(strValue);

    if (bSessionOpen1A4DEA == FALSE)
    {
        RtxPrintMessage("The current session is closed, user-markers may not be accessed");
        return;
    }

    if (WriteUserMarker("REDGUARD.MRK", iMarker) != FALSE)
    {
        RtxPrintMessage("User marker %d in world %d set Ok", iMarker, recWorldLoadState1A3F58.iWorldNumber);
        return;
    }

    RtxPrintMessage("Error setting user marker %d", iMarker);
}

// Address: 0x000923C5
void RtxGetMarkerCommand(char *strValue)
{
    LOG_INCOMPLETE_FUNCTION()

    int iMarker;

    strValue = ParseReadKey(strValue);
    iMarker = (int)EvaluateValue(strValue);

    if (bSessionOpen1A4DEA == FALSE)
    {
        RtxPrintMessage("The current session is closed, user-markers may not be accessed");
        return;
    }

    if (ReadUserMarker("REDGUARD.MRK", iMarker) != 0)
    {
        RtxPrintMessage("User marker %d in world %d retreived Ok", iMarker, recWorldLoadState1A3F58.iWorldNumber);
        return;
    }

    RtxPrintMessage("Error getting user marker %d, or marker not set", iMarker);
}

// Address: 0x000924C6
void RtxSetNetMarkCommand(char *strValue)
{
    LOG_INCOMPLETE_FUNCTION()

    int iMarker;

    strValue = ParseReadKey(strValue);
    iMarker = (int)EvaluateValue(strValue);

    if (bSessionOpen1A4DEA == FALSE)
    {
        RtxPrintMessage("The current session is closed, user-markers may not be accessed");
        return;
    }

    if (strDebugNetworkMarkerFile[0] == '\0')
    {
        RtxPrintMessage("To use net markers you must specify the path and filename in SYSTEM.IN [debug]");
        return;
    }

    if (WriteUserMarker(strDebugNetworkMarkerFile, iMarker) != FALSE)
    {
        RtxPrintMessage("Net marker %d in world %d set Ok", iMarker, recWorldLoadState1A3F58.iWorldNumber);
        return;
    }

    RtxPrintMessage("Error setting net marker %d in file %s", iMarker, strDebugNetworkMarkerFile);
}

// Address: 0x0009256C
void RtxGetNetMarkCommand(char *strValue)
{
    LOG_INCOMPLETE_FUNCTION()

    int iMarker;

    strValue = ParseReadKey(strValue);
    iMarker = (int)EvaluateValue(strValue);

    if (bSessionOpen1A4DEA == FALSE)
    {
        RtxPrintMessage("The current session is closed, user-markers may not be accessed");
        return;
    }

    if (strDebugNetworkMarkerFile[0] == '\0')
    {
        RtxPrintMessage("To use net markers you must specify the path and filename in SYSTEM.IN [debug]");
        return;
    }

    if (ReadUserMarker(strDebugNetworkMarkerFile, iMarker) != 0)
    {
        RtxPrintMessage("Net marker %d in world %d retreived Ok", iMarker, recWorldLoadState1A3F58.iWorldNumber);
        return;
    }

    RtxPrintMessage("Error getting net marker %d from file %s, or marker not set", iMarker, strDebugNetworkMarkerFile);
}

// Address: 0x00092612
void RtxOpenPutNodeCommand(char *strValue)
{
    LOG_INCOMPLETE_FUNCTION()

    char *strFileName;

    strFileName = ParseReadKey(strValue);

    if (strFileName != NULL && *strFileName != 0)
    {
        OpenPutNode(strFileName);
    }
    else
    {
        OpenPutNode(NULL);
    }

    RtxPrintMessage("Putnode system opened, %d putnodes open.", iNodeMarkerCount1A5A42);
}

// Address: 0x000926B0
void RtxSavePutNodeCommand(char *strValue)
{
    LOG_INCOMPLETE_FUNCTION()

    char *strFileName;
#if defined(PORTED)
    int iSavedNodes = 0;
#else
    int iSavedNodes;
#endif

    strFileName = ParseReadKey(strValue);

    if (iNodePutMode1A5A46 != FALSE)
    {
        if (strFileName != NULL && *strFileName != 0)
        {
            iSavedNodes = SavePutNode(strFileName);
        }
        else
        {
            if (pvNodePutFileName[0] == '\0')
            {
                RtxPrintMessage("You must supply a filename as none was specified when opened.");
                return;
            }

            iSavedNodes = SavePutNode(NULL);
        }
    }
    else
    {
        RtxPrintMessage("Putnode system not open.");
    }

    if (iSavedNodes != 0)
    {
        RtxPrintMessage("%d putnodes saved to \"%s\".", iNodeMarkerCount1A5A42, pvNodePutFileName);
        return;
    }

    RtxPrintMessage("Error saving file \"%s\", try a different filename.", pvNodePutFileName);
}

// Address: 0x0009266A
void RtxClosePutNodeCommand(char *strValue)
{
    LOG_INCOMPLETE_FUNCTION()

    (void)strValue;

    if (iNodePutMode1A5A46 == FALSE)
    {
        RtxPrintMessage("Putnode system not open.");
        return;
    }

    ClosePutNode();
    RtxPrintMessage("Putnode system closed.");
}

// Address: 0x00092763
void RtxRopeCommand(char *strValue)
{
    RopeRecord *pvRope;
    GateRecord *pvGate;
    char *strToken = ParseReadToken(strValue);
    int iGateCount = 0;

    LOG_INCOMPLETE_FUNCTION()

    if (strcmp(strToken, "heap") == 0)
    {
        pvRope = pvRopeChain1A41D3;
        if (pvRope == NULL)
        {
            RtxPrintMessage("The rope heap is empty.");
            return;
        }

        while (pvRope != NULL)
        {
            ShowRopeRecord(pvRope);
            RtxPrintMessage("\nList|2= 0x%p", pvRope->pvMapChainNext);
            RtxPrintMessage("Next|2= 0x%p", pvRope->pNext);
            RtxPrintMessage("Prev|2= 0x%p", pvRope->pPrev);
            RtxPrintMessage("Type|2= %d", pvRope->bRopeFlag);
            RtxPrintMessage("Stat|2= 0x%p", pvRope->pvAnimation);
            RtxPrintMessage("Swing|2= %d", pvRope->iRopeData);
            RtxPrintMessage("Direction|2= %d", pvRope->bRopeJumpDirection);
            RtxPrintMessage("Speed|2= %d", pvRope->iRopeSpeed);
            RtxPrintMessage("Length|2= %d", pvRope->iSegmentCount);
            RtxPrintMessage("Link size|2= %d", pvRope->iRopeRadius);
            RtxPrintMessage("Active|2= %d", pvRope->iRopeBuildMarker);
            RtxPrintMessage("Attach|2= 0x%p", pvRope->pvGateChainHead);
            RtxPrintMessage("Current swing|2= %d", pvRope->iRopeGateSpeed);
            RtxPrintMessage("Current speed|2= %d", pvRope->iGatePhaseRate);
            RtxPrintMessage("Last swing|2= %d", pvRope->iRunningRopeAngle);
            RtxPrintMessage("Waiting swing|2= %d", pvRope->iRopeGateSpeedBalance);
            RtxPrintMessage("Swing add|2= %d", pvRope->iGateOffset);
            RtxPrintMessage("Swing index|2= %d\n", pvRope->iGatePhase);
            pvRope = pvRope->pNext;
        }
        return;
    }

    if (strcmp(strToken, "select") == 0)
    {
        RtxHideConsoleText();
        pvSelectedRope1A5B8E = SelectRopeByMouse();
        RtxShowConsoleText();
        if (pvSelectedRope1A5B8E == NULL)
        {
            RtxPrintMessage("No rope selected");
            return;
        }

        RtxPrintMessage("Rope Selected:");
        ShowRopeRecord(pvSelectedRope1A5B8E);
        return;
    }

    if (pvSelectedRope1A5B8E == NULL)
    {
        RtxPrintMessage("No rope selected");
        return;
    }

    if (strcmp(strToken, "general") != 0)
    {
        RtxPrintMessage("Missing argument:");
        RtxPrintMessage("rope heap");
        RtxPrintMessage("rope select");
        RtxPrintMessage("rope general");
        return;
    }

    ShowRopeRecord(pvSelectedRope1A5B8E);
    RtxPrintMessage("\nList|2= 0x%p", pvSelectedRope1A5B8E->pvMapChainNext);
    RtxPrintMessage("Next|2= 0x%p", pvSelectedRope1A5B8E->pNext);
    RtxPrintMessage("Prev|2= 0x%p", pvSelectedRope1A5B8E->pPrev);
    RtxPrintMessage("Type|2= %d", pvSelectedRope1A5B8E->bRopeFlag);
    RtxPrintMessage("Stat|2= 0x%p", pvSelectedRope1A5B8E->pvAnimation);
    RtxPrintMessage("Swing|2= %d", pvSelectedRope1A5B8E->iRopeData);
    RtxPrintMessage("Direction|2= %d", pvSelectedRope1A5B8E->bRopeJumpDirection);
    RtxPrintMessage("Speed|2= %d", pvSelectedRope1A5B8E->iRopeSpeed);
    RtxPrintMessage("Length|2= %d", pvSelectedRope1A5B8E->iSegmentCount);
    RtxPrintMessage("Link size|2= %d", pvSelectedRope1A5B8E->iRopeRadius);
    RtxPrintMessage("Active|2= %d", pvSelectedRope1A5B8E->iRopeBuildMarker);
    RtxPrintMessage("Attach|2= 0x%p", pvSelectedRope1A5B8E->pvGateChainHead);
    RtxPrintMessage("Current swing|2= %d", pvSelectedRope1A5B8E->iRopeGateSpeed);
    RtxPrintMessage("Current speed|2= %d", pvSelectedRope1A5B8E->iGatePhaseRate);
    RtxPrintMessage("Last swing|2= %d", pvSelectedRope1A5B8E->iRunningRopeAngle);
    RtxPrintMessage("Waiting swing|2= %d", pvSelectedRope1A5B8E->iRopeGateSpeedBalance);
    RtxPrintMessage("Swing add|2= %d", pvSelectedRope1A5B8E->iGateOffset);
    RtxPrintMessage("Swing index|2= %d\n", pvSelectedRope1A5B8E->iGatePhase);

    pvGate = pvSelectedRope1A5B8E->pvGateChainHead;
    if (pvGate == NULL)
    {
        RtxPrintMessage("No attached objects.");
    }
    else
    {
        RtxPrintMessage("Attached Objects:");
        while (pvGate != NULL)
        {
            ShowObjectRecord(pvGate->pvObject);
            RtxPrintMessage("Link|2= %d", pvGate->iSegmentIndex);
            pvGate = pvGate->pNext;
            iGateCount++;
        }
        RtxPrintMessage("\nTotal of %d object(s) found.", iGateCount);
    }
}

// Address: 0x00092C22
static int ShowRopeRecord(struct RopeRecord *pvRope)
{
    GateRecord *pvGate;
    int iGateCount = 0;

    LOG_INCOMPLETE_FUNCTION()

    if (pvRope == NULL)
    {
        return 0;
    }

    for (pvGate = pvRope->pvGateChainHead; pvGate != NULL; pvGate = pvGate->pNext)
    {
        iGateCount++;
    }

    RtxPrintMessage("Rope Index %d, %d objects attached", pvRope->bRopeId, iGateCount);
    return RtxPrintMessage("Position (%d,%d,%d), y-angle %d", pvRope->recPosition.iX >> 8,
                           pvRope->recPosition.iY >> 8, pvRope->recPosition.iZ >> 8, pvRope->iAngleY);
}

// Address: 0x0009308E
void RtxRestartCommand(char *strValue)
{
    char *strKey = ParseReadKey(strValue);

    int iVideoMode = iVideoMode1A3300;

    LOG_INCOMPLETE_FUNCTION()

    (void)iVideoMode;

#if defined(PORTED)
    if (strKey != NULL && strKey[0] != 0)
#else
    if (strKey != NULL || strKey[0] != 0)
#endif
    {
        if (strcmp(strKey, "video") == 0)
        {
            RtxHideConsoleText();
            ReadPalette6(rgbStartupPalette201FB8);
            SetScreenPalette(rgbStartupPalette201FB8);
            RtxShowConsoleText();
            return;
        }

        if (strcmp(strKey, "xngine") == 0)
        {
            RtxHideConsoleText();
            RestartXngine();
            RtxShowConsoleText();
            return;
        }
    }

    RtxPrintMessage("Missing argument:");
    RtxPrintMessage("restart video");
    RtxPrintMessage("restart xngine");
}

// Address: 0x0009576E
void RtxTestCommand(char *strValue)
{
    ObjectRecord recObject;
    ObjectRecord *pvMapChain;
    CombatRecord *pvCombat;
    CodeRecord *pvCode;
    ObjectRecord **ppvObjectTable;
    CombatRecord **ppvCombatTable;
    CodeRecord **ppvCodeTable;
    FILE *file;
    int iVariableCount;
    int iVariableIndex;
    char *strReportText;
    char *strSavedReport = rgstrRtxTestSavedReport18F70E;

    int iVideoMode = iVideoMode1A3300;
    char *strCommandKey = ParseReadKey(strValue);
    void *pvPlayerScript = pvPlayerObject->pvScript;

    LOG_INCOMPLETE_FUNCTION()

    (void)iVideoMode;
    (void)strCommandKey;
    (void)pvPlayerScript;

#if defined(PORTED)
    memcpy((char *)&recObject, (char *)pvPlayerObject, sizeof(ObjectRecord));
#else
    memcpy((char *)&recObject, (char *)pvPlayerObject, sizeof(SavedObjectRecord));
#endif

    BuildEntireMap();

    pvMapChain = recMapSystemState1A37AE.pvMapChainHead;
    pvSavedObjectTable1A63EE = (ObjectRecord **)AllocateMemory(sizeof(ObjectRecord *) * (recMapSystemState1A37AE.iTotalObjects + 1));
    ppvObjectTable = pvSavedObjectTable1A63EE;
    while (pvMapChain != NULL)
    {
        *ppvObjectTable = pvMapChain;
        ppvObjectTable++;
        pvMapChain = pvMapChain->pLast;
    }
    *ppvObjectTable = NULL;

    pvSavedCombatTable1A63F2 = (CombatRecord **)AllocateMemory(sizeof(CombatRecord *) * (iCombatSerialCounter1A4E3D + 1));
    ppvCombatTable = pvSavedCombatTable1A63F2;
    for (pvCombat = pvCombatChainHead1A4E2D; pvCombat != NULL; pvCombat = pvCombat->pNext)
    {
        *ppvCombatTable = pvCombat;
        ppvCombatTable++;
    }
    *ppvCombatTable = NULL;

    pvCode = recMapSystemState1A37AE.pvCodeChainHead;
    pvSavedCodeTable1A63F6 = (CodeRecord **)AllocateMemory(sizeof(CodeRecord *) * (recMapSystemState1A37AE.iTotalCodes + 1));
    ppvCodeTable = pvSavedCodeTable1A63F6;
    while (pvCode != NULL)
    {
        *ppvCodeTable = pvCode;
        ppvCodeTable++;
        pvCode = pvCode->pLast;
    }
    *ppvCodeTable = NULL;

    Log("GENERAL.LOG", "Writing out player...");
    RtxPrintMessage("Writing out player...");
    file = fopenRedguard("OBJECT.SAV", "wb");
    if (file == NULL)
    {
        RtxPrintMessage("Can't write out test file");
        return;
    }
    PutSaveObject(pvPlayerObject, file);
    CloseFile(file);

    Log("GENERAL.LOG", "Reading in player...");
    RtxPrintMessage("Reading in player...");
    file = fopenRedguard("OBJECT.SAV", "rb");
    if (file == NULL)
    {
        RtxPrintMessage("Can't read in test file");
        return;
    }
    pvPlayerObject = GetSaveObject(file);
    CloseFile(file);

    PushLogMode(TRUE);

    iVariableCount = 0;
    while (rgObjectVariableTable1A5015[iVariableCount].strName != NULL)
    {
        iVariableCount++;
    }

    for (iVariableIndex = 1; iVariableIndex < iVariableCount; iVariableIndex++)
    {
        strReportText = FormatObjectVariableReport(pvPlayerObject, iVariableIndex);
        strcpy(strSavedReport, strReportText);
        strReportText = FormatObjectVariableReport(&recObject, iVariableIndex);
        if (stricmp(strReportText, strSavedReport) != 0)
        {
            RtxPrintMessage("Different:\n%s\n%s", strSavedReport, strReportText);
            Log("GENERAL.LOG", "ConsoleTest( %p ) Different:\n%s\n%s", strValue, strSavedReport, strReportText);
        }
    }

    if (memcmp((char *)pvPlayerObject->pvCombat, (char *)recObject.pvCombat, sizeof(CombatRecord)) != 0)
    {
        RtxPrintMessage("Combat structures different.");
        Log("GENERAL.LOG", "Combat structures different");
    }

    PopLogMode();

#if defined(PORTED)
    if (memcmp((char *)&recObject, (char *)pvPlayerObject, sizeof(ObjectRecord)) == 0)
#else
    if (memcmp((char *)&recObject, (char *)pvPlayerObject, sizeof(SavedObjectRecord)) == 0)
#endif
    {
        RtxPrintMessage("The Same !");
    }
    else
    {
        RtxPrintMessage("Fail !");
    }
}

// Address: 0x00095DFB
void RtxTest2Command(char *strValue)
{
    LOG_INCOMPLETE_FUNCTION()

    (void)strValue;

    unlink("GRID1.LOG");
    unlink("GRID2.LOG");
    RtxShowCommand("grid all");
    rename("GRID.LOG", "GRID1.LOG");
    SaveGame(0, "Console test 2...");
    LoadSavedGame(0, 1);
    RtxShowCommand("grid all");
    rename("GRID.LOG", "GRID2.LOG");
}

// Address: 0x00095A9C
void RtxTest3Command(char *strValue)
{
    ObjectRecord recObject;
    ObjectRecord *pvMapChain;
    CombatRecord *pvCombat;
    CodeRecord *pvCode;
    ObjectRecord **ppvObjectTable;
    CombatRecord **ppvCombatTable;
    CodeRecord **ppvCodeTable;
    FILE *file;
    int iVariableCount;
    int iVariableIndex;
    char *strReportText;
    char *strSavedReport = rgstrRtxTest3SavedReport18F8E3;

    int iVideoMode = iVideoMode1A3300;
    char *strCommandKey = ParseReadKey(strValue);
    void *pvPlayerScript = pvPlayerObject->pvScript;

    LOG_INCOMPLETE_FUNCTION()

    (void)iVideoMode;
    (void)strCommandKey;
    (void)pvPlayerScript;

#if defined(PORTED)
    memcpy((char *)&recObject, (char *)pvDebugMonitorObject1A642A, sizeof(ObjectRecord));
#else
    memcpy((char *)&recObject, (char *)pvDebugMonitorObject1A642A, sizeof(SavedObjectRecord));
#endif

    BuildEntireMap();
    pwMapGridRemapActiveCell1A3796 = NULL;

    pvMapChain = recMapSystemState1A37AE.pvMapChainHead;
    pvSavedObjectTable1A63EE = (ObjectRecord **)AllocateMemory(sizeof(ObjectRecord *) * (recMapSystemState1A37AE.iTotalObjects + 1));
    ppvObjectTable = pvSavedObjectTable1A63EE;
    while (pvMapChain != NULL)
    {
        *ppvObjectTable = pvMapChain;
        ppvObjectTable++;
        pvMapChain = pvMapChain->pLast;
    }
    *ppvObjectTable = NULL;

    pvSavedCombatTable1A63F2 = (CombatRecord **)AllocateMemory(sizeof(CombatRecord *) * (iCombatSerialCounter1A4E3D + 1));
    ppvCombatTable = pvSavedCombatTable1A63F2;
    for (pvCombat = pvCombatChainHead1A4E2D; pvCombat != NULL; pvCombat = pvCombat->pNext)
    {
        *ppvCombatTable = pvCombat;
        ppvCombatTable++;
    }
    *ppvCombatTable = NULL;

    pvCode = recMapSystemState1A37AE.pvCodeChainHead;
    pvSavedCodeTable1A63F6 = (CodeRecord **)AllocateMemory(sizeof(CodeRecord *) * (recMapSystemState1A37AE.iTotalCodes + 1));
    ppvCodeTable = pvSavedCodeTable1A63F6;
    while (pvCode != NULL)
    {
        *ppvCodeTable = pvCode;
        ppvCodeTable++;
        pvCode = pvCode->pLast;
    }
    *ppvCodeTable = NULL;

    Log("GENERAL.LOG", "Writing out monitor_object...");
    RtxPrintMessage("Writing out monitor_object...");
    file = fopenRedguard("OBJECT.SAV", "wb");
    if (file == NULL)
    {
        RtxPrintMessage("Can't write out test file");
        return;
    }
    PutSaveObject(pvDebugMonitorObject1A642A, file);
    CloseFile(file);

    Log("GENERAL.LOG", "Reading in monitor_object...");
    RtxPrintMessage("Reading in monitor_object...");
    file = fopenRedguard("OBJECT.SAV", "rb");
    if (file == NULL)
    {
        RtxPrintMessage("Can't read in test file");
        return;
    }
    pvDebugMonitorObject1A642A = GetSaveObject(file);
    CloseFile(file);

    BuildMapChainAtPosition(recCameraState1DE95C.recSceneState.recPosition.iX >> 8,
                            recCameraState1DE95C.recSceneState.recPosition.iZ >> 8,
                            recCameraState1DE95C.recSceneState.recAngle.iY);

    PushLogMode(TRUE);

    iVariableCount = 0;
    while (rgObjectVariableTable1A5015[iVariableCount].strName != NULL)
    {
        iVariableCount++;
    }

    for (iVariableIndex = 1; iVariableIndex < iVariableCount; iVariableIndex++)
    {
        strReportText = FormatObjectVariableReport(pvDebugMonitorObject1A642A, iVariableIndex);
        strcpy(strSavedReport, strReportText);
        strReportText = FormatObjectVariableReport(&recObject, iVariableIndex);
        if (stricmp(strReportText, strSavedReport) != 0)
        {
            RtxPrintMessage("Different:\n%s\n%s", strSavedReport, strReportText);
            Log("GENERAL.LOG", "ConsoleTest( %p ) Different:\n%s\n%s", strValue, strSavedReport, strReportText);
        }
    }

    if (recObject.pvCombat != NULL
        && memcmp((char *)pvDebugMonitorObject1A642A->pvCombat, (char *)recObject.pvCombat, sizeof(CombatRecord)) != 0)
    {
        RtxPrintMessage("Combat structures different.");
        Log("GENERAL.LOG", "Combat structures different");
    }

    PopLogMode();

#if defined(PORTED)
    if (memcmp((char *)&recObject, (char *)pvDebugMonitorObject1A642A, sizeof(ObjectRecord)) == 0)
#else
    if (memcmp((char *)&recObject, (char *)pvDebugMonitorObject1A642A, sizeof(SavedObjectRecord)) == 0)
#endif
    {
        RtxPrintMessage("The Same !");
    }
    else
    {
        RtxPrintMessage("Fail !");
    }
}

// Address: 0x000931AB
void RtxItemCommand(char *strValue)
{
    ItemRecord *pvItem;
    int iItemKey;
    int iItemCount;
    int iDropCount;
    char *strKey;
    char *strNextItem;

    LOG_INCOMPLETE_FUNCTION()

    strKey = ParseReadToken(strValue);
    if (strcmp(strKey, "player") == 0)
    {
        pvItem = pvItemChain1A41FD;
        iItemCount = 0;
        while (pvItem != NULL)
        {
            if (pvItem->iPlayerTotal != 0)
            {
                RtxPrintMessage("id|3%d", pvItem->iItemNumber);
                RtxPrintMessage("type|3%d", pvItem->iType);
                RtxPrintMessage("flags|3%d", pvItem->iFlags);
                RtxPrintMessage("hide|3%d", pvItem->bHide);
                RtxPrintMessage("total|3%d", pvItem->iTotal);
                RtxPrintMessage("player_max|3%d", pvItem->iPlayerMax);
                RtxPrintMessage("player_total|3%d", pvItem->iPlayerTotal);
                RtxPrintMessage("use_script[8]|3%d", pvItem->strUseScriptName[8]);
                RtxPrintMessage("use_counter|3%d", pvItem->iUseCount);
                RtxPrintMessage("script_instances|3%d", pvItem->iScriptInstanceNumber);
                RtxPrintMessage("hand_type|3%d", pvItem->bHandType);
                RtxPrintMessage("hand_length|3%d", pvItem->iModelLength);
                RtxPrintMessage("fspheres|3%d", (int)((intptr_t)pvItem->pvWeaponSphereChain >> 16));
                RtxPrintMessage("stack_flag|3%d", pvItem->bPushed);
                RtxPrintMessage("stack_player_total|3%d", pvItem->iPushedPlayerTotal);
                RtxPrintMessage("\n");
                iItemCount++;
            }
            pvItem = pvItem->pNext;
        }
        if (iItemCount != 0)
        {
            RtxPrintMessage("%d player item(s) found", iItemCount);
        }
        else
        {
            RtxPrintMessage("Player has no items");
        }
    }
    else if (strcmp(strKey, "show") == 0)
    {
        strNextItem = ParseNextListItem(strValue);
        strKey = ParseReadToken(strNextItem);
        if (strKey != NULL && strKey[0] != 0)
        {
            iItemKey = (int)EvaluateValue(strKey);
            pvItem = Finditem(iItemKey);
            if (pvItem != NULL)
            {
                RtxPrintMessage("id|3%d", pvItem->iItemNumber);
                RtxPrintMessage("type|3%d", pvItem->iType);
                RtxPrintMessage("flags|3%d", pvItem->iFlags);
                RtxPrintMessage("hide|3%d", pvItem->bHide);
                RtxPrintMessage("total|3%d", pvItem->iTotal);
                RtxPrintMessage("player_max|3%d", pvItem->iPlayerMax);
                RtxPrintMessage("player_total|3%d", pvItem->iPlayerTotal);
                RtxPrintMessage("use_script[8]|3%d", pvItem->strUseScriptName[8]);
                RtxPrintMessage("use_counter|3%d", pvItem->iUseCount);
                RtxPrintMessage("script_instances|3%d", pvItem->iScriptInstanceNumber);
                RtxPrintMessage("hand_type|3%d", pvItem->bHandType);
                RtxPrintMessage("hand_length|3%d", pvItem->iModelLength);
                RtxPrintMessage("fspheres|3%d", (int)((intptr_t)pvItem->pvWeaponSphereChain >> 16));
                RtxPrintMessage("stack_flag|3%d", pvItem->bPushed);
                RtxPrintMessage("stack_player_total|3%d", pvItem->iPushedPlayerTotal);
                RtxPrintMessage("\n");
            }
            else
            {
                RtxPrintMessage("No such item with ID %d found", iItemKey);
            }
        }
        else
        {
            pvItem = pvItemChain1A41FD;
            iItemCount = 0;
            while (pvItem != NULL)
            {
                RtxPrintMessage("id|3%d", pvItem->iItemNumber);
                RtxPrintMessage("type|3%d", pvItem->iType);
                RtxPrintMessage("flags|3%d", pvItem->iFlags);
                RtxPrintMessage("hide|3%d", pvItem->bHide);
                RtxPrintMessage("total|3%d", pvItem->iTotal);
                RtxPrintMessage("player_max|3%d", pvItem->iPlayerMax);
                RtxPrintMessage("player_total|3%d", pvItem->iPlayerTotal);
                RtxPrintMessage("use_script[8]|3%d", pvItem->strUseScriptName[8]);
                RtxPrintMessage("use_counter|3%d", pvItem->iUseCount);
                RtxPrintMessage("script_instances|3%d", pvItem->iScriptInstanceNumber);
                RtxPrintMessage("hand_type|3%d", pvItem->bHandType);
                RtxPrintMessage("hand_length|3%d", pvItem->iModelLength);
                RtxPrintMessage("fspheres|3%d", (int)((intptr_t)pvItem->pvWeaponSphereChain >> 16));
                RtxPrintMessage("stack_flag|3%d", pvItem->bPushed);
                RtxPrintMessage("stack_player_total|3%d", pvItem->iPushedPlayerTotal);
                RtxPrintMessage("\n");
                iItemCount++;
                pvItem = pvItem->pNext;
            }
            if (iItemCount != 0)
            {
                RtxPrintMessage("Total of %d item(s) found", iItemCount);
            }
            else
            {
                RtxPrintMessage("No items found");
            }
        }
    }
    else if (strcmp(strKey, "add") == 0)
    {
        strNextItem = ParseNextListItem(strValue);
        strKey = ParseReadToken(strNextItem);
        if (strKey != NULL && strKey[0] != 0)
        {
            iItemKey = (int)EvaluateValue(strKey);
            if (Finditem(iItemKey) != NULL)
            {
                AddItem(pvPlayerObject, iItemKey, 1);
                RtxPrintMessage("Item %d added", iItemKey);
            }
            else
            {
                RtxPrintMessage("No such item with ID %d found", iItemKey);
            }
        }
        else
        {
            RtxPrintMessage("No item ID specified");
        }
    }
    else if (strcmp(strKey, "sub") == 0)
    {
        strNextItem = ParseNextListItem(strValue);
        strKey = ParseReadToken(strNextItem);
        if (strKey != NULL && strKey[0] != 0)
        {
            iItemKey = (int)EvaluateValue(strKey);
            if (Finditem(iItemKey) != NULL)
            {
                subitem(pvPlayerObject, iItemKey, 1);
                RtxPrintMessage("Item %d taken away", iItemKey);
            }
            else
            {
                RtxPrintMessage("No such item with ID %d found", iItemKey);
            }
        }
        else
        {
            RtxPrintMessage("No item ID specified");
        }
    }
    else if (strcmp(strKey, "drop") == 0)
    {
        strNextItem = ParseNextListItem(strValue);
        strKey = ParseReadToken(strNextItem);
        if (strKey != NULL && strKey[0] != 0)
        {
            iItemKey = (int)EvaluateValue(strKey);
            if (Finditem(iItemKey) != NULL)
            {
                strNextItem = ParseNextListItem(strNextItem);
                strKey = ParseReadKey(strNextItem);
                if (strKey != NULL && strKey[0] != 0)
                {
                    iDropCount = (int)EvaluateValue(strKey);
                    DropItem(pvPlayerObject, iItemKey, iDropCount);
                    RtxPrintMessage("%d dropped from item %d", iDropCount, iItemKey);
                }
                else
                {
                    RtxPrintMessage("No amount specified");
                }
            }
            else
            {
                RtxPrintMessage("No such item with ID %d found", iItemKey);
            }
        }
        else
        {
            RtxPrintMessage("No item ID specified");
        }
    }
    else
    {
        RtxPrintMessage("Missing argument:");
        RtxPrintMessage("item show[,<id>]");
        RtxPrintMessage("item player");
        RtxPrintMessage("item add,<id>");
        RtxPrintMessage("item sub,<id>");
        RtxPrintMessage("item drop,<id>,<amount>");
    }
}

// Address: 0x0009244B
void RtxGetMapMarkerCommand(char *strValue)
{
    LOG_INCOMPLETE_FUNCTION()

    int iMarker;

    strValue = ParseReadKey(strValue);
    iMarker = (int)EvaluateValue(strValue);

    if (bSessionOpen1A4DEA == FALSE)
    {
        RtxPrintMessage("The current session is closed, user-markers may not be accessed");
        return;
    }

    if (MovePlayerToMapMarker(iMarker) != FALSE)
    {
        RtxPrintMessage("Map marker %d retreived Ok", iMarker);
        return;
    }

    RtxPrintMessage("Marker %d is not defined in the world.", iMarker);
}

// Address: 0x00095EDE
void RtxPlayerDistCommand(char *strValue)
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectRecord *pvSelectedObject;
    int iDistance;

    (void)strValue;

    if (pvRtxAutomaticallySelectedObjectAddress == NULL)
    {
        RtxPrintMessage("No object selected, use 'object select'");
        return;
    }

    pvSelectedObject = (ObjectRecord *)pvRtxAutomaticallySelectedObjectAddress;

    ShowObjectRecord(pvSelectedObject);
    ShowObjectRecord(pvPlayerObject);

    iDistance = Distance(pvSelectedObject->recPosition.iX - pvPlayerObject->recPosition.iX,
                         pvSelectedObject->recPosition.iY - pvPlayerObject->recPosition.iY,
                         pvSelectedObject->recPosition.iZ - pvPlayerObject->recPosition.iZ);

    RtxPrintMessage("Distance between these two objects is %d, (%d units)", iDistance, iDistance >> 8);
}

// Address: 0x00095F94
void RtxCameraDistCommand(char *strValue)
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectRecord *pvSelectedObject;
    int iDistance;

    (void)strValue;

    if (pvRtxAutomaticallySelectedObjectAddress == NULL)
    {
        RtxPrintMessage("No object selected, use 'object select'");
        return;
    }

    pvSelectedObject = (ObjectRecord *)pvRtxAutomaticallySelectedObjectAddress;

    ShowObjectRecord(pvSelectedObject);
    ShowObjectRecord(pvCameraObject1A3839);

    iDistance = Distance(pvSelectedObject->recPosition.iX - pvCameraObject1A3839->recPosition.iX,
                         pvSelectedObject->recPosition.iY - pvCameraObject1A3839->recPosition.iY,
                         pvSelectedObject->recPosition.iZ - pvCameraObject1A3839->recPosition.iZ);

    RtxPrintMessage("Distance between these two objects is %d, (%d units)", iDistance, iDistance >> 8);
}

// Address: 0x0009604A
void RtxWalkCommand(char *strValue)
{
    char *strFileName = ParseReadKey(strValue);
    char *strPutFileName = rgstrRtxWalkFileName18FBF0;
    int iSavedNodes;

    LOG_INCOMPLETE_FUNCTION()

    if (iNodePutMode1A5A46 != FALSE)
    {
        if (pvNodePutFileName[0] == 0)
        {
            RtxPrintMessage("You must supply a PUT filename as none has been specified.");
            return;
        }

        if (strFileName != NULL && strFileName[0] != 0)
        {
            iSavedNodes = SavePutNode(strFileName);
            strcpy(strPutFileName, strFileName);
        }
        else
        {
            iSavedNodes = SavePutNode(NULL);
            strcpy(strPutFileName, pvNodePutFileName);
        }

        if (iSavedNodes == 0)
        {
            RtxPrintMessage("Error saving file \"%s\", try a different filename.", pvNodePutFileName);
            return;
        }
    }
    else
    {
        if (strFileName == NULL || strFileName[0] == 0)
        {
            RtxPrintMessage("Putnode system not open, you must supply a PUT filename.");
            return;
        }

        OpenPutNode(strFileName);
        strcpy(strPutFileName, strFileName);
    }

    if (iNodeMarkerCount1A5A42 <= 1)
    {
        RtxPrintMessage("Can not create a walk map from fewer than 2 PUT nodes.");
        return;
    }

    RtxRestoreMode();
    bWalkCommandLineParameter = TRUE;
    LoadWalkMap(strPutFileName);
    SysExit(0);
}

// Address: 0x00096222
void RtxRenderCommand(char *strValue)
{
    char *strKey;

    LOG_INCOMPLETE_FUNCTION()

    strKey = ParseReadKey(strValue);
    if (strKey != NULL && strKey[0] != 0)
    {
        if (strcmp(strKey, "on") == 0)
        {
            RtxPrintMessage("XnGine Render turned on");
            perhaps_bConsoleActive1A1E0B = FALSE;
        }
        else if (strcmp(strKey, "off") == 0)
        {
            RtxPrintMessage("XnGine Render turned off");
            perhaps_bConsoleActive1A1E0B = TRUE;
        }
        else if (strcmp(strKey, "static") == 0)
        {
            if (bStaticRenderActive1A1E47 != 0)
            {
                RtxPrintMessage("static Render turned off");
                bStaticRenderActive1A1E47 = FALSE;
            }
            else
            {
                RtxPrintMessage("static Render turned on");
                bStaticRenderActive1A1E47 = TRUE;
            }
            pwMapGridRemapActiveCell1A3796 = NULL;
        }
        else
        {
            RtxPrintMessage("Unknown argument:");
            RtxPrintMessage("render on");
            RtxPrintMessage("render off");
            RtxPrintMessage("render static");
        }
    }
    else
    {
        RtxPrintMessage("Missing argument:");
        RtxPrintMessage("render on");
        RtxPrintMessage("render off");
    }
}

// Address: 0x00097071
void RtxNodeCommand(char *strValue)
{
    char *strKey = ParseReadKey(strValue);
    NodeMapRecord *pvNodeMap = pNodeMapChain1A4F3F;
    NodeRecord *pvNode;

    LOG_INCOMPLETE_FUNCTION()

    if (pvNodeMap == NULL)
    {
        RtxPrintMessage("No node maps loaded.");
        return;
    }

    if (strKey != NULL && strKey[0] != 0)
    {
        if (strcmp(strKey, "monitor") == 0)
        {
            if (pvDebugMonitorObject1A642A == NULL)
            {
                RtxPrintMessage("No monitor object");
                return;
            }

            strValue = ParseReadValue(strValue);
            strKey = ParseReadKey(strValue);

            if (strKey == NULL || strKey[0] == 0)
            {
                iDebugDisplayMonitorNodeMarkers = (iDebugDisplayMonitorNodeMarkers + 1) & 1;
                if (iDebugDisplayMonitorNodeMarkers != FALSE)
                {
                    RtxPrintMessage("Monitor node marker display enabled");
                }
                else
                {
                    RtxPrintMessage("Monitor node marker display disabled");
                }
                return;
            }

            if (strcmp(strKey, "dnode") == 0)
            {
                if (pvDebugMonitorObject1A642A->iDestinationNodeIndex == -1 || pvDebugMonitorObject1A642A->pvNodeMap == NULL)
                {
                    RtxPrintMessage("Monitor object has no destination node or valid node map");
                    return;
                }

                pvNode = pvDebugMonitorObject1A642A->pvNodeMap->rgpvNodes[pvDebugMonitorObject1A642A->iDestinationNodeIndex];

                RtxPrintMessage("Monitor object dnode %d at (%d,%d,%d) distance %d with %d routes:",
                    pvDebugMonitorObject1A642A->iDestinationNodeIndex,
                    (int)(unsigned short)pvNode->recPosition.wX - (pvDebugMonitorObject1A642A->recPosition.iX >> 8),
                    pvNode->recPosition.wY - (pvDebugMonitorObject1A642A->recPosition.iY >> 8),
                    (int)(unsigned short)pvNode->recPosition.wZ - (pvDebugMonitorObject1A642A->recPosition.iZ >> 8),
                    Distance((int)(unsigned short)pvNode->recPosition.wX - (pvDebugMonitorObject1A642A->recPosition.iX >> 8),
                             pvNode->recPosition.wY - (pvDebugMonitorObject1A642A->recPosition.iY >> 8),
                             (int)(unsigned short)pvNode->recPosition.wZ - (pvDebugMonitorObject1A642A->recPosition.iZ >> 8)),
                    pvNode->bRouteCount);

                PrintNodeRoutes(pvDebugMonitorObject1A642A->pvNodeMap, pvDebugMonitorObject1A642A->iDestinationNodeIndex);
                return;
            }

            if (strcmp(strKey, "node") == 0)
            {
                if (pvDebugMonitorObject1A642A->iNodeIndex == -1 || pvDebugMonitorObject1A642A->pvNodeMap == NULL)
                {
                    RtxPrintMessage("Monitor object is not at a node or node map");
                    return;
                }

                pvNode = pvDebugMonitorObject1A642A->pvNodeMap->rgpvNodes[pvDebugMonitorObject1A642A->iNodeIndex];

                RtxPrintMessage("Monitor object node %d at (%d,%d,%d) with %d routes:",
                    pvDebugMonitorObject1A642A->iNodeIndex,
                    (int)(unsigned short)pvNode->recPosition.wX - (pvDebugMonitorObject1A642A->recPosition.iX >> 8),
                    pvNode->recPosition.wY - (pvDebugMonitorObject1A642A->recPosition.iY >> 8),
                    (int)(unsigned short)pvNode->recPosition.wZ - (pvDebugMonitorObject1A642A->recPosition.iZ >> 8),
                    Distance((int)(unsigned short)pvNode->recPosition.wX - (pvDebugMonitorObject1A642A->recPosition.iX >> 8),
                             pvNode->recPosition.wY - (pvDebugMonitorObject1A642A->recPosition.iY >> 8),
                             (int)(unsigned short)pvNode->recPosition.wZ - (pvDebugMonitorObject1A642A->recPosition.iZ >> 8)),
                    pvNode->bRouteCount);

                PrintNodeRoutes(pvDebugMonitorObject1A642A->pvNodeMap, pvDebugMonitorObject1A642A->iNodeIndex);
                return;
            }

            if (strcmp(strKey, "log") == 0)
            {
                iDebugDisplayMonitorNodeLogs = (iDebugDisplayMonitorNodeLogs + 1) & 1;
                if (iDebugDisplayMonitorNodeLogs != FALSE)
                {
                    RtxPrintMessage("Monitor object node logs enabled");
                }
                else
                {
                    RtxPrintMessage("Monitor object node logs disabled");
                }
                return;
            }

            RtxPrintMessage("Unknown monitor node command:");
            RtxPrintMessage("node monitor");
            RtxPrintMessage("node monitor dnode");
            RtxPrintMessage("node monitor node");
            RtxPrintMessage("node monitor log");
            return;
        }

        if (strcmp(strKey, "monitor") == 0)
        {
            if (pvDebugMonitorObject1A642A == NULL)
            {
                RtxPrintMessage("No monitor object");
                return;
            }

            iDebugDisplayMonitorNodeMarkers = (iDebugDisplayMonitorNodeMarkers + 1) & 1;
            if (iDebugDisplayMonitorNodeMarkers != FALSE)
            {
                RtxPrintMessage("Monitor node marker display enabled");
            }
            else
            {
                RtxPrintMessage("Monitor node marker display disabled");
            }
            return;
        }

        if (strcmp(strKey, "shownode") == 0)
        {
            iDebugDisplayNodes = (iDebugDisplayNodes + 1) & 1;
            if (iDebugDisplayNodes != FALSE)
            {
                RtxPrintMessage("Object node marker display enabled");
            }
            else
            {
                RtxPrintMessage("Object node marker display disabled");
            }
            return;
        }

        if (strcmp(strKey, "showmap") == 0)
        {
            iDebugDisplayNodeMap = (iDebugDisplayNodeMap + 1) & 1;
            if (iDebugDisplayNodeMap != FALSE)
            {
                RtxPrintMessage("Node map display enabled");
            }
            else
            {
                RtxPrintMessage("Node map display disabled");
            }
            return;
        }

        if (strcmp(strKey, "player") == 0)
        {
            iDebugDisplayPlayerNode1A1E37 = (iDebugDisplayPlayerNode1A1E37 + 1) & 1;
            if (iDebugDisplayPlayerNode1A1E37 != FALSE)
            {
                RtxPrintMessage("Player node and route display enabled");
            }
            else
            {
                RtxPrintMessage("Player node and route display disabled");
            }
            return;
        }

        if (strcmp(strKey, "maps") == 0)
        {
            int iMapCount;

            RtxPrintMessage("Node map information\n");

            iMapCount = 0;
            while (pvNodeMap != NULL)
            {
                RtxPrintMessage("Node map %d, ID %d, %d ndoes at (%d,%d,%d) radius %d",
                                iMapCount,
                                pvNodeMap->iId,
                                pvNodeMap->iNodeCount,
                                pvNodeMap->recPosition.iX,
                                pvNodeMap->recPosition.iY,
                                pvNodeMap->recPosition.iZ,
                                pvNodeMap->iRadius);
                pvNodeMap = pvNodeMap->pNext;
                iMapCount++;
            }

            RtxPrintMessage("\nTotal of %d node maps found", iMapCount);
            return;
        }

        if (strcmp(strKey, "log") == 0)
        {
            int iMapId;
            int iNodeNumber;

            strValue = ParseReadValue(strValue);
            strKey = ParseReadKey(strValue);
            if (strKey == NULL || strKey[0] == 0 || isdigit((unsigned char)strKey[0]) == FALSE)
            {
                RtxPrintMessage("Missing or invalid node map ID");
                return;
            }
            iMapId = atoi_(strKey);

            strValue = ParseReadValue(strValue);
            strKey = ParseReadKey(strValue);
            if (strKey == NULL || strKey[0] == 0 || isdigit((unsigned char)strKey[0]) == FALSE)
            {
                RtxPrintMessage("Missing or invalid node number");
                return;
            }
            iNodeNumber = atoi_(strKey);

            LogNodeRecord(iMapId, iNodeNumber, "NODE.LOG");
            return;
        }

        if (strcmp(strKey, "inuse") == 0)
        {
            unsigned char rgNodeTagCount[256];
            int iMapCount;
            int iBadNodeCount;
            int i;

            RtxPrintMessage("Node map in-use information\n");

            iMapCount = 0;
            iBadNodeCount = iMapCount;
            for (i = 0; i < 0xFF; i++)
            {
                rgNodeTagCount[i] = 0;
            }

            while (pvNodeMap != NULL)
            {
                for (i = 0; i < pvNodeMap->iNodeCount; i++)
                {
                    pvNode = pvNodeMap->rgpvNodes[i];
                    rgNodeTagCount[pvNode->bTag]++;
                }
                pvNodeMap = pvNodeMap->pNext;
                iMapCount++;
            }

            for (i = 1; i < 0xFF; i++)
            {
                if (rgNodeTagCount[i] > 1)
                {
                    RtxPrintMessage("Object with ID %d has %d in-use nodes", i, rgNodeTagCount[i]);
                    iBadNodeCount++;
                }
            }

            if (iBadNodeCount == 0)
            {
                RtxPrintMessage("Total of %d node maps searched, no bad in-use nodes found", iMapCount);
            }
            else
            {
                RtxPrintMessage("\nTotal of %d node maps searched, %d bad in-use nodes found", iMapCount, iBadNodeCount);
            }
            return;
        }

        if (strcmp(strKey, "sweep") == 0)
        {
            ClearNodeMapTags7E764();
            RtxPrintMessage("All node maps cleaned.\n");
            return;
        }
    }

    RtxPrintMessage("Missing argument:");
    RtxPrintMessage("node maps");
    RtxPrintMessage("node log <id> <node>");
    RtxPrintMessage("node inuse");
    RtxPrintMessage("node monitor [dnode] [node] [log]");
    RtxPrintMessage("node showinuse");
    RtxPrintMessage("node shownode");
    RtxPrintMessage("node showmap");
    RtxPrintMessage("node player");
    RtxPrintMessage("node sweep");
}

// Address: 0x000978C9
static int PrintNodeRoutes(NodeMapRecord *pvNodeMap, int iNodeIndex)
{
    NodeRecord *pvNode;
    NodeRecord *pvRouteNode;
    int iRouteIndex;

    LOG_INCOMPLETE_FUNCTION()

    if (pvNodeMap == NULL)
    {
        return RtxPrintMessage("No such nodemap");
    }

    if (iNodeIndex < 0 || iNodeIndex > pvNodeMap->iNodeCount)
    {
        return RtxPrintMessage("Out of range node");
    }

    pvNode = pvNodeMap->rgpvNodes[iNodeIndex];

    for (iRouteIndex = 0; iRouteIndex < pvNode->bRouteCount; iRouteIndex++)
    {
        pvRouteNode = pvNodeMap->rgpvNodes[pvNode->rgRoutes[iRouteIndex].iNodeIndex];

        RtxPrintMessage("Route %d|1Node %d|2(%d,%d,%d)|3distance %d",
                        iRouteIndex,
                        pvNode->rgRoutes[iRouteIndex].iNodeIndex,
                        (int)(unsigned short)pvRouteNode->recPosition.wX,
                        pvRouteNode->recPosition.wY,
                        (int)(unsigned short)pvRouteNode->recPosition.wZ,
                        Distance((int)(unsigned short)pvRouteNode->recPosition.wX - (unsigned short)pvNode->recPosition.wX,
                                 pvRouteNode->recPosition.wY - pvNode->recPosition.wY,
                                 (int)(unsigned short)pvRouteNode->recPosition.wZ - (unsigned short)pvNode->recPosition.wZ));
    }

    return pvNode->bRouteCount;
}

// Address: 0x00097A07
static int LogNodeRecord(int iMapId, int iNodeIndex, char *strFileName)
{
    NodeMapRecord *pvNodeMap;
    NodeMapRecord *pvMap;
    NodeRecord *pvNode;
    NodeRecord *pvRouteNode;
    int iRouteIndex;

    LOG_INCOMPLETE_FUNCTION()

    pvNodeMap = NULL;
    for (pvMap = pNodeMapChain1A4F3F; pvMap != NULL; pvMap = pvMap->pNext)
    {
        if (pvMap->iId == iMapId)
        {
            pvNodeMap = pvMap;
            break;
        }
    }

    if (pvNodeMap == NULL)
    {
        return RtxPrintMessage("No such nodemap");
    }

    if (iNodeIndex < 0 || iNodeIndex > pvNodeMap->iNodeCount)
    {
        return RtxPrintMessage("Out of range node");
    }

    PushLogMode(1);

    pvNode = pvNodeMap->rgpvNodes[iNodeIndex];

    Log(strFileName, "\nNode %d at (%d,%d,%d) with %d routes:",
        iNodeIndex,
        (int)(unsigned short)pvNode->recPosition.wX,
        pvNode->recPosition.wY,
        (int)(unsigned short)pvNode->recPosition.wZ,
        pvNode->bRouteCount);

    for (iRouteIndex = 0; iRouteIndex < pvNode->bRouteCount; iRouteIndex++)
    {
        pvRouteNode = pvNodeMap->rgpvNodes[pvNode->rgRoutes[iRouteIndex].iNodeIndex];

        Log(strFileName, "Route %d\tNode %d\t(%d,%d,%d)\tdistance %d\tcost %d",
            iRouteIndex,
            pvNode->rgRoutes[iRouteIndex].iNodeIndex,
            (int)(unsigned short)pvRouteNode->recPosition.wX,
            pvRouteNode->recPosition.wY,
            (int)(unsigned short)pvRouteNode->recPosition.wZ,
            Distance((int)(unsigned short)pvRouteNode->recPosition.wX - (unsigned short)pvNode->recPosition.wX,
                     pvRouteNode->recPosition.wY - pvNode->recPosition.wY,
                     (int)(unsigned short)pvRouteNode->recPosition.wZ - (unsigned short)pvNode->recPosition.wZ),
            (unsigned short)pvNode->rgRoutes[iRouteIndex].wRouteDistance);
    }

    PopLogMode();

    return RtxPrintMessage("Node logged to %s", strFileName);
}

// Address: 0x00092CBF
void RtxSceneCommand(char *strValue)
{
    int iScenePickFlag = 0;

    LOG_INCOMPLETE_FUNCTION()

    (void)iScenePickFlag;
    (void)strValue;

    RtxHideConsoleText();
    RunScenePickLoop();
    RtxShowConsoleText();
}

// Address: 0x00097BE9
void RtxScriptCommand(char *strValue)
{
    char *strKey = ParseReadKey(strValue);
    char *strScriptName;

    LOG_INCOMPLETE_FUNCTION()

    if (strKey != NULL && strKey[0] != 0)
    {
        if (strcmp(strKey, "log") == 0)
        {
            RtxPrintMessage("Script log written");
            WriteLogHeader("SCRIPT.LOG");
            perhaps_iRtxScriptLogRunOnce1A5B78 = TRUE;
            bKeyboardDataFlag1A79AB = TRUE;
            return;
        }

        if (strcmp(strKey, "disable") == 0)
        {
            strValue = ParseReadValue(strValue);
            strScriptName = ParseReadKey(strValue);
            if (strScriptName != NULL && strScriptName[0] != 0)
            {
                strcpy(strRtxScriptNameFilter1A5B86, GetUppercaseFileName(strScriptName));
                strupr(strRtxScriptNameFilter1A5B86);
                if (strRtxScriptNameFilter1A5B86[0] != 0 && strlen(strRtxScriptNameFilter1A5B86) <= 8)
                {
                    RtxPrintMessage("Script %s is disabled", strRtxScriptNameFilter1A5B86);
                }
                else
                {
                    RtxPrintMessage("Bad filename specified");
                    memset(strRtxScriptNameFilter1A5B86, 0, 0x80);
                    RtxPrintMessage("Script disable is off");
                }
            }
            else
            {
                memset(strRtxScriptNameFilter1A5B86, 0, 0x80);
                RtxPrintMessage("Script disable is off");
            }

            return;
        }

        if (strcmp(strKey, "block") == 0)
        {
            if (rgstrRtxScriptBlockNames1A4610[iRtxScriptBlockNameIndex1A460C] == NULL)
            {
                RtxPrintMessage("End of block list");
                return;
            }

            RtxPrintMessage("Block removed from %s", rgstrRtxScriptBlockNames1A4610[iRtxScriptBlockNameIndex1A460C]);
            iRtxScriptBlockNameIndex1A460C++;
            return;
        }
    }

    RtxPrintMessage("Missing argument:");
    RtxPrintMessage("script log");
    RtxPrintMessage("script disable [<script name>]");
    RtxPrintMessage("script block");
}

// Address: 0x00093B0E
void RtxFxLightFlagCommand(char *strValue)
{
    LOG_INCOMPLETE_FUNCTION()

    (void)strValue;

    if (bFxLightFlag1A5B7C != 0)
    {
        if (pvRtxLightRecord1A6F41 != NULL)
        {
            pvRtxLightRecord1A6F41 = NULL;
        }
        else
        {
            bFxLightFlag1A5B7C = 2;
            pvRtxLightRecord1A6F41 = recMapSystemState1A37AE.pvLightChainHead;
        }
    }
    else
    {
        bFxLightFlag1A5B7C = 2;
        RtxPrintMessage("FX Light Controls ON ver. 1.23:");
        RtxPrintMessage(" ");
        RtxPrintMessage("J|2Next Light");
        RtxPrintMessage("K|2Previous Light");
        RtxPrintMessage("T|2X++");
        RtxPrintMessage("R|2X--");
        RtxPrintMessage("G|2Y++");
        RtxPrintMessage("F|2Y--");
        RtxPrintMessage("B|2Z++");
        RtxPrintMessage("V|2Z--");
        RtxPrintMessage("Y|2Light Clipping On/Off");
        RtxPrintMessage("0|2Light On/Off");
        RtxPrintMessage("Q|2Radius++");
        RtxPrintMessage("W|2Radius--");
        RtxPrintMessage("1|2Red++");
        RtxPrintMessage("2|2Red--");
        RtxPrintMessage("3|2Green++");
        RtxPrintMessage("4|2Green--");
        RtxPrintMessage("5|2Blue++");
        RtxPrintMessage("6|2Blue--");
        RtxPrintMessage("7(+ALT)(+SHIFT)|2Red 0(255)(-255)");
        RtxPrintMessage("8(+ALT)(+SHIFT)|2Green 0(255)(-255)");
        RtxPrintMessage("9(+ALT)(+SHIFT)|2Blue 0(255)(-255)");
        RtxPrintMessage("Z|2Add a New Light To World");
        RtxPrintMessage("A|2Add a Clone Light To World");
        RtxPrintMessage("X|2Remove the Selected Light From World");
        LoadLightFileFromWorldNumber(recWorldLoadState1A3F58.iWorldNumber);
        if (recMapSystemState1A37AE.pvLightChainHead != NULL)
        {
            pvRtxLightRecord1A6F41 = recMapSystemState1A37AE.pvLightChainHead;
        }
        else
        {
            pvRtxLightRecord1A6F41 = NULL;
            RtxPrintMessage(" ");
            RtxPrintMessage("There Are NO Lights in this World");
        }
    }
}

// Address: 0x000939B2
void RtxFxSaveLightsCommand(char *strValue)
{
    LOG_INCOMPLETE_FUNCTION()

    char strLightPath[12];
    char strLightExtension[8];
    char strFileName[20];
    char strWorldNumber[8];
    FILE *file;
    MapGridRecord *pvGrid;
    MapLightRecord *pvLight;
    int iGrid;
#if defined(PORTED)
    SavedMapLightRecord recSavedLight;
#endif

    (void)strValue;

    strcpy(strLightPath, "maps\\world");
    strcpy(strLightExtension, ".lgt");

    if (recMapSystemState1A37AE.iTotalLights == 0)
    {
        return;
    }

    strcpy(strFileName, strLightPath);
    _itoa(recWorldLoadState1A3F58.iWorldNumber, strWorldNumber, 10);
    strcat(strFileName, strWorldNumber);
    strcat(strFileName, strLightExtension);
    file = fopenRedguard(strFileName, "wb");

    if (file == NULL)
    {
        RtxPrintMessage("Error creating Light File: %s", strFileName);
        return;
    }

    fwrite("v10", 1, 4, file);
    fwrite(&recMapSystemState1A37AE.iTotalLights, 4, 1, file);

    for (iGrid = 1; iGrid < iMapGridNextFree; ++iGrid)
    {
        pvGrid = rgpvMapGridChain[iGrid];

        if (pvGrid == NULL)
        {
            RtxPrintMessage("Found Empty Grid Address at Index: %d", iGrid);
        }
        else
        {
            for (pvLight = pvGrid->pvLightChainHead; pvLight != NULL; pvLight = pvLight->pNext)
            {
#if defined(PORTED)
                recSavedLight.dwNext = (int32_t)(intptr_t)pvLight->pNext;
                recSavedLight.dwWorldNumber = (int32_t)pvLight->ptrLastChain;
                recSavedLight.recPosition.iX = pvLight->recPosition.iX;
                recSavedLight.recPosition.iY = pvLight->recPosition.iY;
                recSavedLight.recPosition.iZ = pvLight->recPosition.iZ;
                recSavedLight.wRadius = pvLight->wRadius;
                recSavedLight.wIntensity = pvLight->wIntensity;
                recSavedLight.recColor.wRed = pvLight->recColor.wRed;
                recSavedLight.recColor.wGreen = pvLight->recColor.wGreen;
                recSavedLight.recColor.wBlue = pvLight->recColor.wBlue;
                recSavedLight.bUnknown1E = pvLight->bUnknown1E;
                recSavedLight.bLightKeepFlag = pvLight->bLightKeepFlag;
                recSavedLight.dwUnknown20 = pvLight->iUnknown20;
                recSavedLight.dwUnknown24 = pvLight->iUnknown24;
                recSavedLight.wUnknown28 = pvLight->wUnknown28;
                fwrite(&recSavedLight, sizeof(SavedMapLightRecord), 1, file);
#else
                fwrite(pvLight, 0x2A, 1, file);
#endif
            }
        }
    }

    RtxPrintMessage("Saving Light File: %s", strFileName);
    CloseFile(file);
}

// Address: 0x00093D0F
void RtxFxTextureListCommand(char *strValue)
{
    LOG_INCOMPLETE_FUNCTION()

    char strTextureName[20];
    int iStartIndex;
    int iTextureIndex;

    strValue = ParseReadKey(strValue);

    if (strValue == NULL || strValue[0] == 0)
    {
        RtxPrintMessage("Syntax Error: fxtexturelist [Starting Texture Number]");
        return;
    }

    iStartIndex = (int)EvaluateValue(strValue);

    if (iStartIndex < rec3dfxTextureList2CA2C4.dwCount)
    {
        if (iStartIndex < 0)
        {
            iStartIndex = 0;
        }
    }
    else if (rec3dfxTextureList2CA2C4.dwCount - 40 >= 0)
    {
        iStartIndex = rec3dfxTextureList2CA2C4.dwCount - 40;
    }
    else
    {
        iStartIndex = 0;
    }

    RtxPrintMessage("Total Number of Textures Loaded: %d", rec3dfxTextureList2CA2C4.dwCount);
    RtxPrintMessage(" ");

    for (iTextureIndex = iStartIndex; iStartIndex + 40 > iTextureIndex && iTextureIndex < rec3dfxTextureList2CA2C4.dwCount; ++iTextureIndex)
    {
        if (rec3dfxTextureList2CA2C4.rgRecords[iTextureIndex].dwReferenceCount != 0)
        {
            WriteTextureNameFromHash(strTextureName, rec3dfxTextureList2CA2C4.rgRecords[iTextureIndex].dwOffset28);
            strTextureName[6] = 0;
            RtxPrintMessage("%d: %s|2%d", iTextureIndex, strTextureName, rec3dfxTextureList2CA2C4.rgRecords[iTextureIndex].dwReferenceCount);
        }
        else
        {
            strTextureName[0] = 0;
            RtxPrintMessage("%d:", iTextureIndex);
        }
    }

    RtxPrintMessage(" ");
}

// Address: 0x00093E4D
void RtxFxShowTextureCommand(char *strValue)
{
    LOG_INCOMPLETE_FUNCTION()

    char strTextureName[20];
    int iTextureNumber;

    strValue = ParseReadKey(strValue);

    if (strValue == NULL || strValue[0] == 0)
    {
        bRtxShowTexture1A5B7D = FALSE;
        RtxPrintMessage("Syntax Error: fxshowtexture [Texture Number]");
        RtxPrintMessage("Turning Plot Flag OFF");
        return;
    }

    iTextureNumber = (int)EvaluateValue(strValue);

    if (iTextureNumber >= rec3dfxTextureList2CA2C4.dwCount)
    {
        RtxPrintMessage("Number to HIGH, Setting to Last Texture in List.");
        RtxPrintMessage(" ");
        iTextureNumber = rec3dfxTextureList2CA2C4.dwCount - 1;
    }
    else if (iTextureNumber < 0)
    {
        RtxPrintMessage("Number to LOW, Setting to First Texture in List.");
        RtxPrintMessage(" ");
        iTextureNumber = 0;
    }

    if (rec3dfxTextureList2CA2C4.rgRecords[iTextureNumber].dwReferenceCount == 0)
    {
        RtxPrintMessage("This Texture is NOT used.");
        RtxPrintMessage(" ");
        return;
    }

    RtxPrintMessage(" ");
    RtxPrintMessage("Texture Number: %d", iTextureNumber);
    WriteTextureNameFromHash(strTextureName, rec3dfxTextureList2CA2C4.rgRecords[iTextureNumber].dwOffset28);
    strTextureName[6] = 0;
    RtxPrintMessage("Texture Name: %s", strTextureName);
    RtxPrintMessage("Texture Count: %d", rec3dfxTextureList2CA2C4.rgRecords[iTextureNumber].dwReferenceCount);
    RtxPrintMessage("Texture Width: %d", rec3dfxTextureList2CA2C4.rgRecords[iTextureNumber].dwTextureHeight);
    RtxPrintMessage("Texture Height: %d", rec3dfxTextureList2CA2C4.rgRecords[iTextureNumber].dwTextureWidth);
    RtxPrintMessage("Texture Frame: %d", rec3dfxTextureList2CA2C4.rgRecords[iTextureNumber].dwAnimationFrame);
    RtxPrintMessage("Texture Scale: %f", rec3dfxTextureList2CA2C4.rgRecords[iTextureNumber].fltTextureScale);
    RtxPrintMessage("Texture FrameCount: %d", rec3dfxTextureList2CA2C4.rgRecords[iTextureNumber].dwChainCount);
    RtxPrintMessage(" ");
    bRtxShowTexture1A5B7D = TRUE;
    iRtxShowTextureIndex1A5B7E = iTextureNumber;
}

// Address: 0x0009403F
void RtxFxGoLightCommand(char *strValue)
{
    LOG_INCOMPLETE_FUNCTION()

    MapGridRecord *pvGrid;
    MapLightRecord *pvLight;
    int iLightIndex;
    int iLightNumber;
    int iGrid;

    strValue = ParseReadKey(strValue);
    iLightIndex = 0;
    pvLight = NULL;

    if (recMapSystemState1A37AE.iTotalLights == 0)
    {
        RtxPrintMessage("There are NO lights in this world.");
        RtxPrintMessage("Use lf Command to add lights first.");
        RtxPrintMessage(" ");
        return;
    }

    if (bFxLightFlag1A5B7C == 0)
    {
        RtxPrintMessage("Use lf Command to turn Light Flag ON First.");
        RtxPrintMessage(" ");
        return;
    }

    if (strValue == NULL || strValue[0] == 0)
    {
        RtxPrintMessage("Syntax Error: fxgolight [Light Number]");
        RtxPrintMessage("There are %d Lights in the World", recMapSystemState1A37AE.iTotalLights);
        return;
    }

    iLightNumber = (int)EvaluateValue(strValue);

    if (iLightNumber >= recMapSystemState1A37AE.iTotalLights)
    {
        RtxPrintMessage("Number to HIGH, Setting to Last Light in List.");
        RtxPrintMessage(" ");
        iLightNumber = recMapSystemState1A37AE.iTotalLights - 1;
    }
    else if (recMapSystemState1A37AE.iTotalLights < 0)
    {
        RtxPrintMessage("Number to LOW, Setting to First Light in List.");
        RtxPrintMessage(" ");
        iLightNumber = 0;
    }

    for (iGrid = 1; iGrid < iMapGridNextFree; ++iGrid)
    {
        pvGrid = rgpvMapGridChain[iGrid];

        if (pvGrid != NULL)
        {
            pvLight = pvGrid->pvLightChainHead;

            while (pvLight != NULL)
            {
                if (iLightIndex == iLightNumber)
                {
                    goto FoundLight;
                }
                pvLight = pvLight->pNext;
                ++iLightIndex;
            }
        }
    }

FoundLight:
    pvPlayerObject->recPosition.iX = pvLight->recPosition.iX << 8;
    pvPlayerObject->recPosition.iY = pvLight->recPosition.iY << 8;
    pvPlayerObject->recPosition.iZ = pvLight->recPosition.iZ << 8;
    SetCameraScenePosition(pvPlayerObject->recPosition.iX, pvPlayerObject->recPosition.iY, pvPlayerObject->recPosition.iZ);
    pvRtxLightRecord1A6F41 = pvLight;
    RtxPrintMessage("X: %d Y: %d Z: %d",
                    pvPlayerObject->recPosition.iX >> 8,
                    pvPlayerObject->recPosition.iY >> 8,
                    pvPlayerObject->recPosition.iZ >> 8);
    ClearNodeTags(pvPlayerObject);
}

// Address: 0x00094281
void PickLightUnderMouse()
{
    LOG_INCOMPLETE_FUNCTION()

    AnimationRecord **ppvSegmentRecord;
    MapLightRecord *pvLight = recMapSystemState1A37AE.pvLightChainHead;
    int iTextColor;

    iTextColor = FindTextColor(0, 0, 0);
    PushTextState(pvTextFont1A2DCD, iTextColor, FALSE, NULL);
    iSystemDisableText = 0;
    OpenMousePointerBitmaps();

    while (TRUE)
    {
        nop_B9F2F();
        PrepareFrameRate();
        ReadMousePosition();
        ProcessScene();
        RenderScene();
        ppvSegmentRecord = PerhapsAnimationRecordUnderScreenPosition(iMouseX, iMouseY);
        if (bMouseLeftReleaseEdge1A3288 != 0 && ppvSegmentRecord != NULL)
        {
            if (IsAnimationRecordOnTextureRecord(ppvSegmentRecord, i3dfxFlatTexture200718) != 0)
            {
                while (pvLight != NULL)
                {
                    if ((float)pvLight->recPosition.iX == (*ppvSegmentRecord)->recPosition.fltX &&
                        (float)pvLight->recPosition.iY == (*ppvSegmentRecord)->recPosition.fltY &&
                        (float)pvLight->recPosition.iZ == (*ppvSegmentRecord)->recPosition.fltZ)
                    {
                        pvRtxLightRecord1A6F41 = pvLight;
                        break;
                    }
                    pvLight = (MapLightRecord *)pvLight->ptrLastChain;
                }
            }
        }
        DrawMouseCursor();
        DrawCursorObjectPanel();
        if (bKeyboardDataFlag1A79AB != 0)
        {
            break;
        }
        if (dwSkyMode1A6E8E == 1)
        {
            RefreshVideo(0);
            RenderSky(256, 256);
        }
        else
        {
            RefreshVideo(1);
        }
    }

    ReleaseMousePointerBitmapTable();
    PopTextState();
    bKeyboardDataFlag1A79AB = 0;
}

// Address: 0x000943D9
void RtxFxSelectCommand(char *strValue)
{
    MapLightRecord *pvOldSelected;

    LOG_INCOMPLETE_FUNCTION()

    (void)strValue;

    pvOldSelected = pvRtxLightRecord1A6F41;
    RtxHideConsoleText();
    PickLightUnderMouse();
    RtxShowConsoleText();
    if (pvOldSelected == pvRtxLightRecord1A6F41)
    {
        RtxPrintMessage("No New Light Selected");
    }
    else
    {
        RtxPrintMessage("Selected New Light");
    }
}

// Address: 0x00094430
void RtxFxEditRedCommand(char *strValue)
{
    int iValue;

    LOG_INCOMPLETE_FUNCTION()

    strValue = ParseReadKey(strValue);
    if (pvRtxLightRecord1A6F41 == NULL)
    {
        RtxPrintMessage("There is NO Selected Light.");
        RtxPrintMessage("Use lf Command to select a light first.");
        RtxPrintMessage(" ");
        return;
    }

    if (strValue == NULL || strValue[0] == 0)
    {
        RtxPrintMessage("Syntax Error: fxeditred [Red Value]");
        return;
    }

    iValue = (int)EvaluateValue(strValue);
    if (iValue < -255)
    {
        iValue = -255;
    }
    if (iValue > 255)
    {
        iValue = 255;
    }
    pvRtxLightRecord1A6F41->recColor.wRed = (int16_t)iValue;
    RtxPrintMessage("Red Set To: %d", iValue);
}

// Address: 0x000944F2
void RtxFxEditGreenCommand(char *strValue)
{
    int iValue;

    LOG_INCOMPLETE_FUNCTION()

    strValue = ParseReadKey(strValue);
    if (pvRtxLightRecord1A6F41 == NULL)
    {
        RtxPrintMessage("There is NO Selected Light.");
        RtxPrintMessage("Use lf Command to select a light first.");
        RtxPrintMessage(" ");
        return;
    }

    if (strValue == NULL || strValue[0] == 0)
    {
        RtxPrintMessage("Syntax Error: fxeditgreen [Green Value]");
        return;
    }

    iValue = (int)EvaluateValue(strValue);
    if (iValue < -255)
    {
        iValue = -255;
    }
    if (iValue > 255)
    {
        iValue = 255;
    }
    pvRtxLightRecord1A6F41->recColor.wGreen = (int16_t)iValue;
    RtxPrintMessage("Green Set To: %d", iValue);
}

// Address: 0x000945B4
void RtxFxEditBlueCommand(char *strValue)
{
    int iValue;

    LOG_INCOMPLETE_FUNCTION()

    strValue = ParseReadKey(strValue);
    if (pvRtxLightRecord1A6F41 == NULL)
    {
        RtxPrintMessage("There is NO Selected Light.");
        RtxPrintMessage("Use lf Command to select a light first.");
        RtxPrintMessage(" ");
        return;
    }

    if (strValue == NULL || strValue[0] == 0)
    {
        RtxPrintMessage("Syntax Error: fxeditblue [Blue Value]");
        return;
    }

    iValue = (int)EvaluateValue(strValue);
    if (iValue < -255)
    {
        iValue = -255;
    }
    if (iValue > 255)
    {
        iValue = 255;
    }
    pvRtxLightRecord1A6F41->recColor.wBlue = (int16_t)iValue;
    RtxPrintMessage("Blue Set To: %d", iValue);
}

// Address: 0x00094676
void RtxFxEditRadiusCommand(char *strValue)
{
    int iValue;

    LOG_INCOMPLETE_FUNCTION()

    strValue = ParseReadKey(strValue);
    if (pvRtxLightRecord1A6F41 == NULL)
    {
        RtxPrintMessage("There is NO Selected Light.");
        RtxPrintMessage("Use lf Command to select a light first.");
        RtxPrintMessage(" ");
        return;
    }

    if (strValue == NULL || strValue[0] == 0)
    {
        RtxPrintMessage("Syntax Error: fxeditradius [Radius Value]");
        return;
    }

    iValue = (int)EvaluateValue(strValue);
    if (iValue < 0)
    {
        iValue = 0;
    }
    pvRtxLightRecord1A6F41->wRadius = (int16_t)iValue;
    RtxPrintMessage("Radius Set To: %d", iValue);
}

// Address: 0x00094725
void RtxFxSunAngleCommand(char *strValue)
{
    LOG_INCOMPLETE_FUNCTION()

    int iAngle;

    strValue = ParseReadKey(strValue);

    if (strValue == NULL || strValue[0] == 0)
    {
        RtxPrintMessage("Syntax Error: fxsunangle [SunAngle Value]");
        return;
    }

    iAngle = (int)EvaluateValue(strValue);

    if (iAngle < 0)
    {
        iAngle = 0;
    }

    if (iAngle > 2048)
    {
        iAngle = 2048;
    }

    recXngineSunAngle1A6F0D.iAngle = iAngle;
    rgWorldData1E05B8[recWorldLoadState1A3F58.iWorldNumber].iSunAngle = recXngineSunAngle1A6F0D.iAngle;

    RtxPrintMessage("SunAngle Set To: %d", iAngle);
}

// Address: 0x000947C0
void RtxFxSunSkewCommand(char *strValue)
{
    LOG_INCOMPLETE_FUNCTION()

    int iSkew;

    strValue = ParseReadKey(strValue);

    if (strValue == NULL || strValue[0] == 0)
    {
        RtxPrintMessage("Syntax Error: fxsunskew [SunSkew Value]");
        return;
    }

    iSkew = (int)EvaluateValue(strValue);

    if (iSkew < 0)
    {
        iSkew = 0;
    }

    if (iSkew > 2048)
    {
        iSkew = 2048;
    }

    rgWorldData1E05B8[recWorldLoadState1A3F58.iWorldNumber].iSunSkew = iSkew;
    recXngineSunAngle1A6F0D.iSkew = rgWorldData1E05B8[recWorldLoadState1A3F58.iWorldNumber].iSunSkew;

    RtxPrintMessage("SunSkew Set To: %d", iSkew);
}

// Address: 0x0009485B
void RtxFxSunScaleCommand(char *strValue)
{
    LOG_INCOMPLETE_FUNCTION()

    int iScale;

    strValue = ParseReadKey(strValue);

    if (strValue == NULL || strValue[0] == 0)
    {
        RtxPrintMessage("Syntax Error: fxsunscale [SunScale Value]");
        return;
    }

    iScale = (int)EvaluateValue(strValue);
    recXngineSunAngle1A6F0D.fScale = (float)iScale;

    rgWorldData1E05B8[recWorldLoadState1A3F58.iWorldNumber].wSunScale =
        (int)(recXngineSunAngle1A6F0D.fScale * 100.0f);

    RtxPrintMessage("SunScale Set To: %d", iScale);
}

// Address: 0x000948F2
void RtxFxSunRedCommand(char *strValue)
{
    LOG_INCOMPLETE_FUNCTION()

    int iRed;

    strValue = ParseReadKey(strValue);

    if (strValue == NULL || strValue[0] == 0)
    {
        RtxPrintMessage("Syntax Error: fxsunred [Sun Red Value]");
        return;
    }

    iRed = (int)EvaluateValue(strValue);

    if (iRed < -255)
    {
        iRed = -255;
    }

    if (iRed > 255)
    {
        iRed = 255;
    }

    rgWorldData1E05B8[recWorldLoadState1A3F58.iWorldNumber].recSunColor.iRed = iRed;
    recXngineSunColor1A6F29.recColor.fltRed =
        (float)rgWorldData1E05B8[recWorldLoadState1A3F58.iWorldNumber].recSunColor.iRed;

    RtxPrintMessage("Sun Red Set To: %d", iRed);
}

// Address: 0x00094997
void RtxFxSunGreenCommand(char *strValue)
{
    LOG_INCOMPLETE_FUNCTION()

    int iGreen;

    strValue = ParseReadKey(strValue);

    if (strValue == NULL || strValue[0] == 0)
    {
        RtxPrintMessage("Syntax Error: fxsungreen [Sun Green Value]");
        return;
    }

    iGreen = (int)EvaluateValue(strValue);

    if (iGreen < -255)
    {
        iGreen = -255;
    }

    if (iGreen > 255)
    {
        iGreen = 255;
    }

    rgWorldData1E05B8[recWorldLoadState1A3F58.iWorldNumber].recSunColor.iGreen = iGreen;
    recXngineSunColor1A6F29.recColor.fltGreen =
        (float)rgWorldData1E05B8[recWorldLoadState1A3F58.iWorldNumber].recSunColor.iGreen;

    RtxPrintMessage("Sun Green Set To: %d", iGreen);
}

// Address: 0x00094A3C
void RtxFxSunBlueCommand(char *strValue)
{
    LOG_INCOMPLETE_FUNCTION()

    int iBlue;

    strValue = ParseReadKey(strValue);

    if (strValue == NULL || strValue[0] == 0)
    {
        RtxPrintMessage("Syntax Error: fxsunblue [Sun Blue Value]");
        return;
    }

    iBlue = (int)EvaluateValue(strValue);

    if (iBlue < -255)
    {
        iBlue = -255;
    }

    if (iBlue > 255)
    {
        iBlue = 255;
    }

    rgWorldData1E05B8[recWorldLoadState1A3F58.iWorldNumber].recSunColor.iBlue = iBlue;
    recXngineSunColor1A6F29.recColor.fltBlue =
        (float)rgWorldData1E05B8[recWorldLoadState1A3F58.iWorldNumber].recSunColor.iBlue;

    RtxPrintMessage("Sun Blue Set To: %d", iBlue);
}

// Address: 0x00094AE1
void RtxFxSunBrightnessCommand(char *strValue)
{
    LOG_INCOMPLETE_FUNCTION()

    int iBrightness;

    strValue = ParseReadKey(strValue);

    if (strValue == NULL || strValue[0] == 0)
    {
        RtxPrintMessage("Syntax Error: fxsunbrightness [Sun Brightness Value]");
        return;
    }

    iBrightness = (int)EvaluateValue(strValue);
    rgWorldData1E05B8[recWorldLoadState1A3F58.iWorldNumber].recSunColor.wAlpha = iBrightness;
    iXngineSunBrightness1A3669 = rgWorldData1E05B8[recWorldLoadState1A3F58.iWorldNumber].recSunColor.wAlpha;

    RtxPrintMessage("Sun Brightness Set To: %d", iBrightness);
}

// Address: 0x00094B62
void RtxFxSunImageRedCommand(char *strValue)
{
    LOG_INCOMPLETE_FUNCTION()

    int iRed;

    strValue = ParseReadKey(strValue);

    if (strValue == NULL || strValue[0] == 0)
    {
        RtxPrintMessage("Syntax Error: fxsunimgred [Sun ImgRed Value]");
        return;
    }

    iRed = (int)EvaluateValue(strValue);

    if (iRed < -255)
    {
        iRed = -255;
    }

    if (iRed > 255)
    {
        iRed = 255;
    }

    rgWorldData1E05B8[recWorldLoadState1A3F58.iWorldNumber].recSunImageColor.iRed = iRed;
    recXngineSunImageColor1A6F35.recColor.fltRed =
        (float)rgWorldData1E05B8[recWorldLoadState1A3F58.iWorldNumber].recSunImageColor.iRed;

    RtxPrintMessage("Sun Img Red Set To: %d", iRed);
}

// Address: 0x00094C07
void RtxFxSunImageGreenCommand(char *strValue)
{
    LOG_INCOMPLETE_FUNCTION()

    int iGreen;

    strValue = ParseReadKey(strValue);

    if (strValue == NULL || strValue[0] == 0)
    {
        RtxPrintMessage("Syntax Error: fxsunimggreen [Sun ImgGreen Value]");
        return;
    }

    iGreen = (int)EvaluateValue(strValue);

    if (iGreen < -255)
    {
        iGreen = -255;
    }

    if (iGreen > 255)
    {
        iGreen = 255;
    }

    rgWorldData1E05B8[recWorldLoadState1A3F58.iWorldNumber].recSunImageColor.iGreen = iGreen;
    recXngineSunImageColor1A6F35.recColor.fltGreen =
        (float)rgWorldData1E05B8[recWorldLoadState1A3F58.iWorldNumber].recSunImageColor.iGreen;

    RtxPrintMessage("Sun Img Green Set To: %d", iGreen);
}

// Address: 0x00094CAC
void RtxFxSunImageBlueCommand(char *strValue)
{
    LOG_INCOMPLETE_FUNCTION()

    int iBlue;

    strValue = ParseReadKey(strValue);

    if (strValue == NULL || strValue[0] == 0)
    {
        RtxPrintMessage("Syntax Error: fxsunimgblue [Sun ImgBlue Value]");
        return;
    }

    iBlue = (int)EvaluateValue(strValue);

    if (iBlue < -255)
    {
        iBlue = -255;
    }

    if (iBlue > 255)
    {
        iBlue = 255;
    }

    rgWorldData1E05B8[recWorldLoadState1A3F58.iWorldNumber].recSunImageColor.iBlue = iBlue;
    recXngineSunImageColor1A6F35.recColor.fltBlue =
        (float)rgWorldData1E05B8[recWorldLoadState1A3F58.iWorldNumber].recSunImageColor.iBlue;

    RtxPrintMessage("Sun Img Blue Set To: %d", iBlue);
}

// Address: 0x00094D51
void RtxFxSkyScaleCommand(char *strValue)
{
    LOG_INCOMPLETE_FUNCTION()

    int iScale;

    strValue = ParseReadKey(strValue);

    if (strValue == NULL || strValue[0] == 0)
    {
        RtxPrintMessage("Syntax Error: fxskyscale [Sky Scale Value]");
        return;
    }

    iScale = (int)EvaluateValue(strValue);
    rgWorldData1E05B8[recWorldLoadState1A3F58.iWorldNumber].iSkyScale = iScale;
    fltSkyScale1A6F21 = (float)rgWorldData1E05B8[recWorldLoadState1A3F58.iWorldNumber].iSkyScale;

    RtxPrintMessage("Sky Scale Set To: %d", iScale);
}

// Address: 0x00094DD6
void RtxFxSkyLevelCommand(char *strValue)
{
    LOG_INCOMPLETE_FUNCTION()

    int iLevel;

    strValue = ParseReadKey(strValue);

    if (strValue == NULL || strValue[0] == 0)
    {
        RtxPrintMessage("Syntax Error: fxskylevel [Sky Level Value]");
        return;
    }

    iLevel = (int)EvaluateValue(strValue);
    rgWorldData1E05B8[recWorldLoadState1A3F58.iWorldNumber].iSkyLevel = iLevel;
    fltSkyLevel1A6F19 = (float)rgWorldData1E05B8[recWorldLoadState1A3F58.iWorldNumber].iSkyLevel;
    SetSkyHeight(fltSkyLevel1A6F19);

    RtxPrintMessage("Sky Level Set To: %d", iLevel);
}

// Address: 0x00094E66
void RtxFxSkySpeedCommand(char *strValue)
{
    LOG_INCOMPLETE_FUNCTION()

    int iSpeed;

    strValue = ParseReadKey(strValue);

    if (strValue != NULL && strValue[0] != 0)
    {
        iSpeed = (int)EvaluateValue(strValue);
        fltSkySpeed1A6F1D = (float)iSpeed * 0.0625f;
        rgWorldData1E05B8[recWorldLoadState1A3F58.iWorldNumber].bSkySpeed = (char)iSpeed;
        RtxPrintMessage("Sky Speed Set To: %d", iSpeed);
        SetSkyRotation(rand_() & 0x7FF, fltSkySpeed1A6F1D);
    }
    else
    {
        RtxPrintMessage("Syntax Error: fxskyspeed [Sky Speed Value]");
    }
}

// Address: 0x00094EFD
void RtxFxFogRedCommand(char *strValue)
{
    LOG_INCOMPLETE_FUNCTION()

    int iRed;

    strValue = ParseReadKey(strValue);

    if (strValue == NULL || strValue[0] == 0)
    {
        RtxPrintMessage("Syntax Error: fxfogred [Fog Red Value]");
        return;
    }

    iRed = (int)EvaluateValue(strValue);

    if (iRed < -255)
    {
        iRed = -255;
    }

    if (iRed > 255)
    {
        iRed = 255;
    }

    rgWorldData1E05B8[recWorldLoadState1A3F58.iWorldNumber].recFogColor.iRed = iRed;
    recSceneFogColor1A6EFD.recColor.fltRed =
        (float)rgWorldData1E05B8[recWorldLoadState1A3F58.iWorldNumber].recFogColor.iRed;

    RtxPrintMessage("Fog Red Set To: %d", iRed);
}

// Address: 0x00094FA2
void RtxFxFogGreenCommand(char *strValue)
{
    LOG_INCOMPLETE_FUNCTION()

    int iGreen;

    strValue = ParseReadKey(strValue);

    if (strValue == NULL || strValue[0] == 0)
    {
        RtxPrintMessage("Syntax Error: fxfoggreen [Fog Green Value]");
        return;
    }

    iGreen = (int)EvaluateValue(strValue);

    if (iGreen < -255)
    {
        iGreen = -255;
    }

    if (iGreen > 255)
    {
        iGreen = 255;
    }

    rgWorldData1E05B8[recWorldLoadState1A3F58.iWorldNumber].recFogColor.iGreen = iGreen;
    recSceneFogColor1A6EFD.recColor.fltGreen =
        (float)rgWorldData1E05B8[recWorldLoadState1A3F58.iWorldNumber].recFogColor.iGreen;

    RtxPrintMessage("Fog Green Set To: %d", iGreen);
}

// Address: 0x00095047
void RtxFxFogBlueCommand(char *strValue)
{
    LOG_INCOMPLETE_FUNCTION()

    int iBlue;

    strValue = ParseReadKey(strValue);

    if (strValue == NULL || strValue[0] == 0)
    {
        RtxPrintMessage("Syntax Error: fxfogblue [Fog Blue Value]");
        return;
    }

    iBlue = (int)EvaluateValue(strValue);

    if (iBlue < -255)
    {
        iBlue = -255;
    }

    if (iBlue > 255)
    {
        iBlue = 255;
    }

    rgWorldData1E05B8[recWorldLoadState1A3F58.iWorldNumber].recFogColor.iBlue = iBlue;
    recSceneFogColor1A6EFD.recColor.fltBlue =
        (float)rgWorldData1E05B8[recWorldLoadState1A3F58.iWorldNumber].recFogColor.iBlue;

    RtxPrintMessage("Fog Blue Set To: %d", iBlue);
}

// Address: 0x000950EC
void RtxFxAmbientRedCommand(char *strValue)
{
    LOG_INCOMPLETE_FUNCTION()

    int iRed;

    strValue = ParseReadKey(strValue);

    if (strValue == NULL || strValue[0] == 0)
    {
        RtxPrintMessage("Syntax Error: fxambientred [Amb Red Value]");
        return;
    }

    iRed = (int)EvaluateValue(strValue);

    if (iRed < -255)
    {
        iRed = -255;
    }

    if (iRed > 255)
    {
        iRed = 255;
    }

    rgWorldData1E05B8[recWorldLoadState1A3F58.iWorldNumber].recAmbientRgb.wRed = iRed;
    recMenuAmbientColor1A6EF1.recColor.fltRed =
        (float)rgWorldData1E05B8[recWorldLoadState1A3F58.iWorldNumber].recAmbientRgb.wRed;

    RtxPrintMessage("Ambient Red Set To: %d", iRed);
}

// Address: 0x00095193
void RtxFxAmbientGreenCommand(char *strValue)
{
    LOG_INCOMPLETE_FUNCTION()

    int iGreen;

    strValue = ParseReadKey(strValue);

    if (strValue == NULL || strValue[0] == 0)
    {
        RtxPrintMessage("Syntax Error: fxambientgreen [Amb Green Value]");
        return;
    }

    iGreen = (int)EvaluateValue(strValue);

    if (iGreen < -255)
    {
        iGreen = -255;
    }

    if (iGreen > 255)
    {
        iGreen = 255;
    }

    rgWorldData1E05B8[recWorldLoadState1A3F58.iWorldNumber].recAmbientRgb.wGreen = iGreen;
    recMenuAmbientColor1A6EF1.recColor.fltGreen =
        (float)rgWorldData1E05B8[recWorldLoadState1A3F58.iWorldNumber].recAmbientRgb.wGreen;

    RtxPrintMessage("Ambient Green Set To: %d", iGreen);
}

// Address: 0x0009523A
void RtxFxAmbientBlueCommand(char *strValue)
{
    LOG_INCOMPLETE_FUNCTION()

    int iBlue;

    strValue = ParseReadKey(strValue);

    if (strValue == NULL || strValue[0] == 0)
    {
        RtxPrintMessage("Syntax Error: fxambientblue [Amb Blue Value]");
        return;
    }

    iBlue = (int)EvaluateValue(strValue);

    if (iBlue < -255)
    {
        iBlue = -255;
    }

    if (iBlue > 255)
    {
        iBlue = 255;
    }

    rgWorldData1E05B8[recWorldLoadState1A3F58.iWorldNumber].recAmbientRgb.wBlue = iBlue;
    recMenuAmbientColor1A6EF1.recColor.fltBlue =
        (float)rgWorldData1E05B8[recWorldLoadState1A3F58.iWorldNumber].recAmbientRgb.wBlue;

    RtxPrintMessage("Ambient Blue Set To: %d", iBlue);
}

// Address: 0x000952E1
void RtxFxWaveAmpCommand(char *strValue)
{
    LOG_INCOMPLETE_FUNCTION()

    int iWaveAmplitude;

    strValue = ParseReadKey(strValue);

    if (strValue == NULL || strValue[0] == 0)
    {
        RtxPrintMessage("Syntax Error: fxwaveamp [Wave Amp Value]");
        return;
    }

    iWaveAmplitude = (int)EvaluateValue(strValue);
    rgWorldData1E05B8[recWorldLoadState1A3F58.iWorldNumber].rgfltWave[0] = (float)iWaveAmplitude;
    recXngineScapeWave1A6EE1.fWaveAmplitude = rgWorldData1E05B8[recWorldLoadState1A3F58.iWorldNumber].rgfltWave[0];

    RtxPrintMessage("Wave Amp Set To: %d", iWaveAmplitude);
}

// Address: 0x00095360
void RtxFxWaveSpeedCommand(char *strValue)
{
    LOG_INCOMPLETE_FUNCTION()

    int iWaveSpeed;

    strValue = ParseReadKey(strValue);

    if (strValue == NULL || strValue[0] == 0)
    {
        RtxPrintMessage("Syntax Error: fxwavespeed [Wave Speed Value]");
        return;
    }

    iWaveSpeed = (int)EvaluateValue(strValue);
    rgWorldData1E05B8[recWorldLoadState1A3F58.iWorldNumber].rgfltWave[1] = (float)iWaveSpeed;
    recXngineScapeWave1A6EE1.fWaveSpeed = rgWorldData1E05B8[recWorldLoadState1A3F58.iWorldNumber].rgfltWave[1];

    RtxPrintMessage("Wave Speed Set To: %d", iWaveSpeed);
}

// Address: 0x000953DF
void RtxFxWaveFreqCommand(char *strValue)
{
    LOG_INCOMPLETE_FUNCTION()

    int iWaveFrequency;

    strValue = ParseReadKey(strValue);

    if (strValue == NULL || strValue[0] == 0)
    {
        RtxPrintMessage("Syntax Error: fxwavefreq [Wave Freq Value]");
        return;
    }

    iWaveFrequency = (int)EvaluateValue(strValue);
    rgWorldData1E05B8[recWorldLoadState1A3F58.iWorldNumber].rgfltWave[2] = (float)iWaveFrequency;
    recXngineScapeWave1A6EE1.fWaveFrequency = rgWorldData1E05B8[recWorldLoadState1A3F58.iWorldNumber].rgfltWave[2];

    RtxPrintMessage("Wave Freq Set To: %d", iWaveFrequency);
}

// Address: 0x0009545E
void RtxFxLightMoveCommand(char *strValue)
{
    LOG_INCOMPLETE_FUNCTION()

    strValue = ParseReadKey(strValue);

    if (strValue == NULL || strValue[0] == 0)
    {
        RtxPrintMessage("Syntax Error: fxlightmove [Light Move Value]");
        return;
    }

    iRtxLightMoveStep1A6E75 = (int)EvaluateValue(strValue);

    RtxPrintMessage("Light Move Set To: %d", iRtxLightMoveStep1A6E75);
}

// Address: 0x000954C6
void RtxFxIncStepCommand(char *strValue)
{
    LOG_INCOMPLETE_FUNCTION()

    strValue = ParseReadKey(strValue);

    if (strValue == NULL || strValue[0] == 0)
    {
        RtxPrintMessage("Syntax Error: fxincstep [Incremental Step Value]");
        return;
    }

    iRtxLightEditStep1A6E79 = (int)EvaluateValue(strValue);

    RtxPrintMessage("Increment Step Set To: %d", iRtxLightEditStep1A6E79);
}

// Address: 0x0009552E
void RtxFxManualXCommand(char *strValue)
{
    LOG_INCOMPLETE_FUNCTION()

    int iPosition;

    strValue = ParseReadKey(strValue);

    if (pvRtxLightRecord1A6F41 == NULL || bFxLightFlag1A5B7C == 0)
    {
        RtxPrintMessage("Make Sure World Has Lights and activate the lf Command");
        return;
    }

    if (strValue == NULL || strValue[0] == 0)
    {
        RtxPrintMessage("Syntax Error: fxmanualx [New X]");
        return;
    }

    iPosition = (int)EvaluateValue(strValue);
    pvRtxLightRecord1A6F41->recPosition.iX = iPosition;

    RtxPrintMessage("New Light X: %d", iPosition);
}

// Address: 0x000955BE
void RtxFxManualYCommand(char *strValue)
{
    LOG_INCOMPLETE_FUNCTION()

    int iPosition;

    strValue = ParseReadKey(strValue);

    if (pvRtxLightRecord1A6F41 == NULL || bFxLightFlag1A5B7C == 0)
    {
        RtxPrintMessage("Make Sure World Has Lights and activate the lf Command");
        return;
    }

    if (strValue == NULL || strValue[0] == 0)
    {
        RtxPrintMessage("Syntax Error: fxmanualy [New Y]");
        return;
    }

    iPosition = (int)EvaluateValue(strValue);
    pvRtxLightRecord1A6F41->recPosition.iY = iPosition;

    RtxPrintMessage("New Light Y: %d", iPosition);
}

// Address: 0x0009564E
void RtxFxManualZCommand(char *strValue)
{
    LOG_INCOMPLETE_FUNCTION()

    int iPosition;

    strValue = ParseReadKey(strValue);

    if (pvRtxLightRecord1A6F41 == NULL || bFxLightFlag1A5B7C == 0)
    {
        RtxPrintMessage("Make Sure World Has Lights and activate the lf Command");
        return;
    }

    if (strValue == NULL || strValue[0] == 0)
    {
        RtxPrintMessage("Syntax Error: fxmanualz [New Z]");
        return;
    }

    iPosition = (int)EvaluateValue(strValue);
    pvRtxLightRecord1A6F41->recPosition.iZ = iPosition;

    RtxPrintMessage("New Light Z: %d", iPosition);
}

// Address: 0x000956DE
void RtxFxScriptNameCommand(char *strValue)
{
    LOG_INCOMPLETE_FUNCTION()

    char *strScriptName;

    strScriptName = ParseReadKey(strValue);

    if (pvRtxLightRecord1A6F41 == NULL || bFxLightFlag1A5B7C == 0)
    {
        RtxPrintMessage("Make Sure World Has Lights and activate the lf Command");
        return;
    }

    if (strScriptName == NULL || strScriptName[0] == 0)
    {
        RtxPrintMessage("Syntax Error: fxscriptname [Name of script file]");
        return;
    }

    strScriptName[8] = 0;
    strcpy((char *)&pvRtxLightRecord1A6F41->bUnknown1E, strScriptName);

    RtxPrintMessage("Add Script File: %s", strScriptName);
}

// Address: 0x00092FEB
void RtxPvoTreeInfoCommand(char *strValue)
{
    LOG_INCOMPLETE_FUNCTION()

    (void)strValue;

    if (recPvoListState1A7386.bPvoListOpen == FALSE)
    {
        RtxPrintMessage("No PVO loaded.");
        return;
    }

    RtxPrintMessage("Version: %d", recPvoListState1A7386.bPvoListOpen);
    RtxPrintMessage("Nodes//Mem: %d//%d", recPvoListState1A7386.iTreeRecordCount, iPvoTreeBlockSize20498C);
    RtxPrintMessage("Lists//Mem: %d//%d", recPvoListState1A7386.iPatchListRecordCount, iPvoPatchListSize204990);
    RtxPrintMessage("Master List: %d", recPvoListState1A7386.iMapListRecordCount);
    RtxPrintMessage("Patches: %d", recPvoListState1A7386.iPatchRecordCount);
}

// Address: 0x00092EB9
void RtxPvoOnOffCommand(char *strValue)
{
    LOG_INCOMPLETE_FUNCTION()

    (void)strValue;

    if (recPvoListState1A7386.bPvoListOpen == FALSE)
    {
        RtxPrintMessage("No PVO loaded.");
        return;
    }

    bPvoPatchFlag204988 ^= 1;

    if (bPvoPatchFlag204988 != FALSE)
    {
        RtxPrintMessage("PVO off");
        return;
    }

    RtxPrintMessage("PVO on");
}

// Address: 0x00092F1A
void RtxPvoPatchSaveCommand(char *strValue)
{
    LOG_INCOMPLETE_FUNCTION()

    (void)strValue;

    if (recPvoListState1A7386.bPvoListOpen == FALSE)
    {
        RtxPrintMessage("No PVO loaded.");
        return;
    }

    if (bPvoListModified204984 == FALSE)
    {
        RtxPrintMessage("No patches to save.");
        return;
    }

    RebuildPvoPatchBlockAfterSave();
    RtxPrintMessage("Patches saved.");
}

// Address: 0x00092F80
void RtxPvoTreeReloadCommand(char *strValue)
{
    LOG_INCOMPLETE_FUNCTION()

    char *strFileName;

    if (recPvoListState1A7386.bPvoListOpen == FALSE)
    {
        RtxPrintMessage("No PVO loaded.");
        return;
    }

    strFileName = ParseReadKey(strValue);

    if (strFileName != NULL && *strFileName != 0)
    {
        LoadPvoPatchFile(strFileName);
        return;
    }

    RtxPrintMessage("Syntax Error: pvol pvofile name");
}

// Address: 0x00097DD0
void RtxDelayCommand(char *strValue)
{
    char *strKey = ParseReadKey(strValue);

    LOG_INCOMPLETE_FUNCTION()

    if (strKey != NULL && strKey[0] != 0)
    {
        milliseconds = atoi_(strKey);
        if (milliseconds == 0)
        {
            RtxPrintMessage("Delay disabled");
            milliseconds = 0;
        }
        else
        {
            RtxPrintMessage("Delay of %d is enabled", milliseconds);
        }
    }
    else
    {
        RtxPrintMessage("Delay disabled");
        milliseconds = 0;
    }
}

