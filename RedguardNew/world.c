
#include "redguard.h"
#include "disk.h"
#include "fileio.h"
#include "ini.h"
#include "log.h"
#include "main.h"
#include "memory.h"
#include "mprintf.h"
#include "parse.h"
#include "savegame.h"
#include "world.h"
#include <windows.h>
#include <io.h>

#include "3dlib.h"
#include "3dobjman.h"
#include "3dfx.h"
#include "andyvid.h"
#include "camera.h"
#include "candle.h"
#include "collide.h"
#include "compass.h"
#include "console.h"
#include "control.h"
#include "flags.h"
#include "fxtex.h"
#include "heapman.h"
#include "item.h"
#include "keyboard.h"
#include "logbook.h"
#include "map.h"
#include "mapfam.h"
#include "mnuinv.h"
#include "mnumain.h"
#include "node.h"
#include "physics.h"
#include "player.h"
#include "pvolist.h"
#include "rai.h"
#include "rain.h"
#include "rope.h"
#include "shell.h"
#include "rtx.h"
#include "session.h"
#include "smacker.h"
#include "sky.h"
#include "speed.h"
#include "system.h"
#include "task.h"
#include "transfer.h"
#include "usermark.h"
#include "xngine.h"
#include "WatcomEmulation.h"
#include "sys/stat.h"
#include "direct.h"
#include "KeyboardEmulation.h"

// Address: 0x001A3F70
static char strsWorldFileNameBuffer[128];
char *strFileName = strsWorldFileNameBuffer;

// Address: 0x001A3F6C
static char strsWorldIniBuffer[128];
char *strSystemWorldIni = strsWorldIniBuffer;

// Address: 0x001A3F74
int iWorldFlag1A3F74 = 1;

// Address: 0x001A3F58
WorldLoadState1A3F58 recWorldLoadState1A3F58 = { 0, -1, -1, 0, 0 };

// Address: 0x001A3F80
void *pvBarBuffer1A3F80;

// Address: 0x001A3F84
LoadingBarRect1A3F84 recLoadingBarRect1A3F84 = { 16, 448, 608, 16 };

// Address: 0x001A3F94
int bBarBufferActive1A3F94;

// Address: 0x001A3F98
int iLoadingBarMode1A3F98 = 5;

// Address: 0x001A3F78
ObjectRecord **pvWorldFlaggedObjectTable1A3F78;

// Address: 0x001A3F7C
int iWorldFlaggedObjectCount1A3F7C;

// Address: 0x0017DFC0
char strWorldAiPath17DFC0[130];

// Address: 0x001E05B8
WorldData rgWorldData1E05B8[WORLD_COUNT];

// Address: 0x001E059C
int iBarLastStep1E059C;

// Address: 0x001E05A0
int iBarLastWidth1E05A0;

// Address: 0x001E05A4
int iFlashBitmapIndex1E05A4;

// Address: 0x001E05A8
int bTempSaveGameLoaded1E05A8;

// Address: 0x001E05B0
int iBarLastPercent1E05B0;

// Address: 0x001E05B4
int iLoadMapMarkerNumber1E05B4;

// Address: 0x001AF204
MapCenterRecord recMapCenter1AF204;

// Address: 0x001AF22C
int16_t wMapScreenRequest1AF22C;

static char strWorldIniKey17E4AD[130];
static char strWorldName117E854[130];
static char strWorldName217E8D6[130];

// Address: 0x0017E982
static const double dblFullPercent17E982 = 100.0;

// Address: 0x001A1A00
static unsigned char rgbPalette1A1A00[768] = {
    0, 0, 0, 63, 0, 63, 63, 0, 63, 63, 0, 63, 63, 0, 63, 63,
    0, 63, 63, 0, 63, 63, 0, 63, 63, 0, 63, 63, 0, 63, 63, 0,
    63, 63, 0, 63, 63, 0, 63, 63, 0, 63, 63, 0, 63, 63, 0, 63,
    33, 49, 45, 25, 45, 38, 16, 41, 31, 8, 37, 23, 7, 34, 21, 7,
    31, 20, 6, 29, 18, 6, 26, 16, 5, 23, 14, 4, 20, 13, 4, 17,
    11, 3, 14, 9, 3, 12, 7, 2, 9, 6, 1, 6, 4, 1, 3, 2,
    57, 44, 35, 54, 38, 31, 49, 37, 34, 51, 33, 29, 49, 32, 25, 47,
    32, 27, 50, 28, 23, 45, 28, 23, 49, 23, 19, 45, 26, 19, 43, 24,
    18, 40, 22, 15, 41, 21, 13, 37, 22, 13, 38, 18, 12, 35, 20, 12,
    54, 56, 40, 38, 53, 27, 23, 49, 14, 8, 45, 1, 8, 42, 1, 7,
    38, 1, 6, 35, 1, 6, 31, 1, 5, 28, 1, 5, 25, 1, 4, 21,
    0, 3, 18, 0, 3, 14, 0, 2, 11, 0, 2, 7, 0, 1, 4, 0,
    33, 18, 14, 33, 17, 11, 30, 18, 12, 30, 15, 11, 29, 14, 9, 25,
    13, 10, 26, 11, 7, 24, 11, 6, 22, 11, 8, 20, 10, 8, 18, 10,
    6, 20, 8, 5, 15, 7, 6, 16, 6, 4, 12, 6, 6, 10, 6, 6,
    63, 61, 25, 60, 59, 11, 58, 61, 0, 57, 57, 0, 51, 51, 0, 47,
    46, 0, 43, 41, 0, 39, 36, 0, 35, 31, 0, 31, 26, 1, 28, 24,
    2, 24, 20, 1, 18, 15, 1, 13, 11, 1, 8, 7, 1, 4, 4, 1,
    46, 29, 20, 43, 24, 14, 41, 18, 7, 39, 13, 1, 36, 12, 1, 33,
    11, 1, 30, 10, 1, 27, 9, 0, 24, 8, 0, 21, 7, 0, 18, 6,
    0, 15, 5, 0, 12, 4, 0, 9, 3, 0, 6, 2, 0, 3, 1, 0,
    63, 63, 46, 63, 60, 34, 63, 56, 22, 63, 53, 10, 60, 47, 9, 56,
    41, 8, 52, 36, 7, 49, 30, 6, 45, 24, 5, 40, 23, 5, 31, 18,
    3, 26, 15, 3, 20, 11, 3, 15, 8, 2, 9, 5, 2, 6, 3, 2,
    63, 50, 44, 61, 47, 39, 55, 41, 33, 49, 36, 27, 46, 33, 22, 43,
    31, 20, 40, 29, 19, 36, 27, 18, 34, 25, 16, 30, 23, 14, 27, 21,
    13, 24, 19, 13, 21, 17, 11, 16, 13, 9, 11, 10, 7, 6, 6, 5,
    57, 33, 33, 56, 24, 23, 55, 14, 13, 54, 5, 4, 50, 5, 3, 46,
    4, 3, 41, 4, 3, 37, 4, 3, 33, 3, 2, 29, 3, 2, 24, 3,
    2, 20, 2, 2, 16, 2, 2, 11, 2, 1, 7, 1, 1, 3, 1, 1,
    63, 63, 63, 60, 60, 60, 55, 55, 55, 50, 50, 50, 45, 45, 45, 40,
    40, 40, 37, 37, 37, 33, 33, 33, 30, 30, 30, 27, 27, 27, 22, 22,
    22, 18, 18, 18, 14, 14, 14, 10, 10, 10, 5, 5, 5, 2, 2, 2,
    26, 37, 58, 23, 31, 60, 20, 24, 62, 18, 18, 63, 12, 12, 63, 6,
    6, 63, 1, 1, 61, 1, 1, 55, 1, 1, 48, 1, 1, 42, 1, 1,
    35, 1, 1, 29, 1, 1, 22, 1, 1, 16, 0, 0, 10, 0, 0, 3,
    47, 22, 29, 45, 15, 24, 42, 9, 19, 39, 3, 14, 36, 3, 13, 33,
    3, 12, 30, 3, 11, 27, 2, 10, 24, 2, 9, 21, 2, 8, 18, 2,
    6, 15, 1, 5, 12, 1, 4, 9, 1, 3, 6, 1, 2, 3, 1, 1,
    33, 56, 63, 22, 53, 63, 11, 49, 63, 0, 46, 63, 0, 42, 58, 0,
    39, 53, 0, 35, 48, 0, 31, 43, 0, 28, 38, 0, 24, 34, 0, 21,
    29, 0, 17, 24, 0, 14, 19, 0, 10, 14, 0, 6, 9, 0, 3, 4,
    63, 63, 49, 63, 58, 42, 63, 53, 35, 63, 51, 31, 63, 48, 28, 63,
    43, 20, 58, 38, 12, 54, 32, 10, 51, 26, 8, 47, 21, 6, 44, 15,
    4, 38, 6, 2, 32, 5, 2, 26, 4, 2, 20, 4, 1, 13, 3, 1,
    49, 53, 63, 45, 49, 58, 41, 44, 53, 37, 39, 47, 34, 36, 44, 31,
    33, 40, 28, 30, 36, 25, 27, 33, 23, 24, 29, 20, 21, 26, 17, 18,
    22, 14, 15, 19, 11, 12, 15, 8, 9, 12, 5, 6, 8, 63, 63, 63
};

// Address: 0x001A4073
char rgbyTestMapOrder1A4073[297] = { 0, 1, 2, -1 };

// Address: 0x00055BF4
// Address: 0x00055BF4
void ReadTestMapOrder()
{
    LOG_INCOMPLETE_FUNCTION()

    char *strMapOrder;
    int iOrderLength;
    int iOrderIndex;
    int iCharacterIndex;

    rgbyTestMapOrder1A4073[0] = (char)-1;
    strMapOrder = ReadIniFileString("WORLD.INI", "WORLD", "test_map_order");

    if (strMapOrder != NULL)
    {
        iOrderLength = (int)strlen(strMapOrder);

        for (iCharacterIndex = 0; iCharacterIndex < iOrderLength; iCharacterIndex++)
        {
            if (strMapOrder[iCharacterIndex] == ',')
            {
                strMapOrder[iCharacterIndex] = 0;
            }
        }

        iCharacterIndex = 0;
        iOrderIndex = 0;
        while (iCharacterIndex < iOrderLength)
        {
            rgbyTestMapOrder1A4073[iOrderIndex] = (char)atoi_(&strMapOrder[iCharacterIndex]);
            iOrderIndex++;
            rgbyTestMapOrder1A4073[iOrderIndex] = (char)-1;

            if (iOrderIndex == 296)
            {
                break;
            }

            iCharacterIndex += (int)strlen(&strMapOrder[iCharacterIndex]) + 1;
        }
    }

}

// Address: 0x0005088B
void ReadWorldList(void)
{
    LOG_INCOMPLETE_FUNCTION()

    char *strValue;
    int iWorldCount = 0;
    int i;
    int j;
    int k;

    if (strSystemWorldIni[0] == 0 || FileExists(strSystemWorldIni) == 0)
    {
        SysExit(77);
    }

    iStartWorldNumber = ReadIniFileInt(strSystemWorldIni, "world", "start_world");
    iStartMarkerNumber = ReadIniFileInt(strSystemWorldIni, "world", "start_marker");

    memset(rgWorldData1E05B8, 0, sizeof(rgWorldData1E05B8));

    for (i = 0; i < WORLD_COUNT; i++)
    {
        memset(&rgWorldData1E05B8[i], 0, sizeof(WorldData));

        rgWorldData1E05B8[i].iRedbook = -1;
        rgWorldData1E05B8[i].recSunImageColor.iRed = 255;
        rgWorldData1E05B8[i].recSunImageColor.iGreen = 255;
        rgWorldData1E05B8[i].recSunImageColor.iBlue = 200;
        rgWorldData1E05B8[i].wSunScale = 12800;
        rgWorldData1E05B8[i].recSunColor.iRed = 128;
        rgWorldData1E05B8[i].recSunColor.iGreen = 128;
        rgWorldData1E05B8[i].recSunColor.iBlue = 100;
        rgWorldData1E05B8[i].recSunColor.wAlpha = 128;
        rgWorldData1E05B8[i].iSkyScale = 2000;
        rgWorldData1E05B8[i].iSkyLevel = -3500;
        rgWorldData1E05B8[i].wAmbientFx = 128;
        rgWorldData1E05B8[i].recAmbientRgb.wRed = 128;
        rgWorldData1E05B8[i].recAmbientRgb.wGreen = 128;
        rgWorldData1E05B8[i].recAmbientRgb.wBlue = 128;

        strValue = ReadIniFileIndexedString(strSystemWorldIni, "world", "world_map", i);
        if (strValue != NULL)
        {
            iWorldCount++;

            rgWorldData1E05B8[i].strMapName = AllocateMemory(strlen(strValue) + 1);
            strcpy(rgWorldData1E05B8[i].strMapName, strValue);

            sprintf(strLoadGamePrompt, "Loading Map %d", i);
            ShowLoadingMessage(strLoadGamePrompt);

            strValue = ReadIniFileIndexedString(strSystemWorldIni, "world", "world_world", i);
            if (strValue != NULL)
            {
                rgWorldData1E05B8[i].strWorld = AllocateMemory(strlen(strValue) + 1);
                strcpy(rgWorldData1E05B8[i].strWorld, strValue);
            }
            else
            {
                rgWorldData1E05B8[i].strWorld = NULL;
            }

            strValue = ReadIniFileIndexedString(strSystemWorldIni, "world", "world_palette", i);
            if (strValue != NULL)
            {
                rgWorldData1E05B8[i].strPalette = AllocateMemory(strlen(strValue) + 1);
                strcpy(rgWorldData1E05B8[i].strPalette, strValue);
            }
            else
            {
                rgWorldData1E05B8[i].strPalette = NULL;
            }

            strValue = ReadIniFileIndexedString(strSystemWorldIni, "world", "world_redbook", i);
            if (strValue != NULL)
            {
                rgWorldData1E05B8[i].iRedbook = GuardAndParseTrueFalseValue(strValue);
            }
            else
            {
                rgWorldData1E05B8[i].iRedbook = -1;
            }

            strValue = ReadIniFileIndexedString(strSystemWorldIni, "world", "world_back_plane", i);
            if (strValue != NULL)
            {
                rgWorldData1E05B8[i].iBackPlane = GuardAndParseTrueFalseValue(strValue) << 8;
            }
            else
            {
                rgWorldData1E05B8[i].iBackPlane = 0;
            }

            rgWorldData1E05B8[i].iRainDelay = ReadIniFileIndexedInt(strSystemWorldIni, "world", "world_rain_delay", i);
            rgWorldData1E05B8[i].iRainDrops = ReadIniFileIndexedInt(strSystemWorldIni, "world", "world_rain_drops", i);
            rgWorldData1E05B8[i].iRainStart = ReadIniFileIndexedInt(strSystemWorldIni, "world", "world_rain_start", i);
            rgWorldData1E05B8[i].iRainEnd = ReadIniFileIndexedInt(strSystemWorldIni, "world", "world_rain_end", i);

            for (j = 0; j < WORLD_RAIN_SPHERE_COUNT; j++)
            {
                strcpy(strWorldIniKey17E4AD, "world_rain_sphere");
                strcat(strWorldIniKey17E4AD, FormattedString("%d", j + 1));
                strValue = ReadIniFileIndexedString(strSystemWorldIni, "world", strWorldIniKey17E4AD, i);
                if (strValue != NULL)
                {
                    rgWorldData1E05B8[i].rgiRainSphere[j].iX = GuardAndParseTrueFalseValue(strValue) << 8;
                    strValue = ParseNextListItem(strValue);
                    rgWorldData1E05B8[i].rgiRainSphere[j].iY = GuardAndParseTrueFalseValue(strValue) << 8;
                    strValue = ParseNextListItem(strValue);
                    rgWorldData1E05B8[i].rgiRainSphere[j].iZ = GuardAndParseTrueFalseValue(strValue) << 8;
                    strValue = ParseNextListItem(strValue);
                    rgWorldData1E05B8[i].rgiRainSphereScale[j] = GuardAndParseTrueFalseValue(strValue) << 8;
                }
                else
                {
                    rgWorldData1E05B8[i].rgiRainSphereScale[j] = 0;
                }
            }

            rgWorldData1E05B8[i].iCompass = ReadIniFileIndexedInt(strSystemWorldIni, "world", "world_compass", i);
            rgWorldData1E05B8[i].iSunAngle = ReadIniFileIndexedInt(strSystemWorldIni, "world", "world_sunangle", i);
            rgWorldData1E05B8[i].iSunSkew = ReadIniFileIndexedInt(strSystemWorldIni, "world", "world_sunskew", i);

            rgWorldData1E05B8[i].wSunScale = (int16_t)ReadIniFileIndexedInt(strSystemWorldIni, "world", "world_sunscale", i);
            if (rgWorldData1E05B8[i].wSunScale == 0)
            {
                rgWorldData1E05B8[i].wSunScale = 12800;
            }

            strValue = ReadIniFileIndexedString(strSystemWorldIni, "world", "world_sunimgrgb", i);
            if (strValue != NULL)
            {
                rgWorldData1E05B8[i].recSunImageColor.iRed = GuardAndParseTrueFalseValue(strValue);
                strValue = ParseNextListItem(strValue);
                rgWorldData1E05B8[i].recSunImageColor.iGreen = GuardAndParseTrueFalseValue(strValue);
                strValue = ParseNextListItem(strValue);
                rgWorldData1E05B8[i].recSunImageColor.iBlue = GuardAndParseTrueFalseValue(strValue);
#if defined(_DEBUG)
                Log("GENERAL.LOG", "SUNIMGPARSED world %d red %d green %d blue %d", i,
                    rgWorldData1E05B8[i].recSunImageColor.iRed, rgWorldData1E05B8[i].recSunImageColor.iGreen,
                    rgWorldData1E05B8[i].recSunImageColor.iBlue);
#endif
            }
            else
            {
                rgWorldData1E05B8[i].recSunImageColor.iRed = 255;
                rgWorldData1E05B8[i].recSunImageColor.iGreen = 255;
                rgWorldData1E05B8[i].recSunImageColor.iBlue = 200;
            }

            strValue = ReadIniFileIndexedString(strSystemWorldIni, "world", "world_sunimg", i);
            if (strValue != NULL)
            {
                strncpy(rgWorldData1E05B8[i].strSunImage, strValue, WORLD_SUN_IMAGE_SIZE - 1);
            }
            else
            {
                rgWorldData1E05B8[i].strSunImage[0] = 0;
            }

            strValue = ReadIniFileIndexedString(strSystemWorldIni, "world", "world_sunrgb", i);
            if (strValue != NULL)
            {
                rgWorldData1E05B8[i].recSunColor.iRed = GuardAndParseTrueFalseValue(strValue);
                strValue = ParseNextListItem(strValue);
                rgWorldData1E05B8[i].recSunColor.iGreen = GuardAndParseTrueFalseValue(strValue);
                strValue = ParseNextListItem(strValue);
                rgWorldData1E05B8[i].recSunColor.iBlue = GuardAndParseTrueFalseValue(strValue);
                strValue = ParseNextListItem(strValue);
                rgWorldData1E05B8[i].recSunColor.wAlpha = (int16_t)GuardAndParseTrueFalseValue(strValue);
            }
            else
            {
                rgWorldData1E05B8[i].recSunColor.iRed = 128;
                rgWorldData1E05B8[i].recSunColor.iGreen = 128;
                rgWorldData1E05B8[i].recSunColor.iBlue = 100;
                rgWorldData1E05B8[i].recSunColor.wAlpha = 128;
            }

            strValue = ReadIniFileIndexedString(strSystemWorldIni, "world", "world_skyfx", i);
            if (strValue != NULL)
            {
                rgWorldData1E05B8[i].strSkyfx = AllocateMemory(strlen(strValue) + 1);
                strcpy(rgWorldData1E05B8[i].strSkyfx, strValue);
            }
            else
            {
                rgWorldData1E05B8[i].strSkyfx = NULL;
            }

            rgWorldData1E05B8[i].iSkyScale = ReadIniFileIndexedInt(strSystemWorldIni, "world", "world_skyscale", i);
            if (rgWorldData1E05B8[i].iSkyScale == 0)
            {
                rgWorldData1E05B8[i].iSkyScale = 2000;
            }

            rgWorldData1E05B8[i].iSkyLevel = ReadIniFileIndexedInt(strSystemWorldIni, "world", "world_skylevel", i);
            if (rgWorldData1E05B8[i].iSkyLevel == 0)
            {
                rgWorldData1E05B8[i].iSkyLevel = -3500;
            }

            rgWorldData1E05B8[i].bSkySpeed = (char)ReadIniFileIndexedInt(strSystemWorldIni, "world", "world_skyspeed", i);

            rgWorldData1E05B8[i].wAmbientFx = (int16_t)ReadIniFileIndexedInt(strSystemWorldIni, "world", "world_ambientfx", i);
            if (rgWorldData1E05B8[i].wAmbientFx == 0)
            {
                rgWorldData1E05B8[i].wAmbientFx = 128;
            }

            strValue = ReadIniFileIndexedString(strSystemWorldIni, "world", "world_ambientrgb", i);
            if (strValue != NULL)
            {
                rgWorldData1E05B8[i].recAmbientRgb.wRed = (int16_t)GuardAndParseTrueFalseValue(strValue);
                strValue = ParseNextListItem(strValue);
                rgWorldData1E05B8[i].recAmbientRgb.wGreen = (int16_t)GuardAndParseTrueFalseValue(strValue);
                strValue = ParseNextListItem(strValue);
                rgWorldData1E05B8[i].recAmbientRgb.wBlue = (int16_t)GuardAndParseTrueFalseValue(strValue);
            }
            else
            {
                rgWorldData1E05B8[i].recAmbientRgb.wRed = 128;
                rgWorldData1E05B8[i].recAmbientRgb.wGreen = 128;
                rgWorldData1E05B8[i].recAmbientRgb.wBlue = 128;
            }

            strValue = ReadIniFileIndexedString(strSystemWorldIni, "world", "world_fogrgb", i);
            if (strValue != NULL)
            {
                rgWorldData1E05B8[i].recFogColor.iRed = GuardAndParseTrueFalseValue(strValue);
                strValue = ParseNextListItem(strValue);
                rgWorldData1E05B8[i].recFogColor.iGreen = GuardAndParseTrueFalseValue(strValue);
                strValue = ParseNextListItem(strValue);
                rgWorldData1E05B8[i].recFogColor.iBlue = GuardAndParseTrueFalseValue(strValue);
            }
            else
            {
                rgWorldData1E05B8[i].recFogColor.iRed = 0;
                rgWorldData1E05B8[i].recFogColor.iGreen = 0;
                rgWorldData1E05B8[i].recFogColor.iBlue = 0;
            }

            rgWorldData1E05B8[i].wScapeShift = (int16_t)ReadIniFileIndexedInt(strSystemWorldIni, "world", "world_scapeshift", i);

            strValue = ReadIniFileIndexedString(strSystemWorldIni, "world", "world_wave", i);
            if (strValue != NULL)
            {
                rgWorldData1E05B8[i].rgfltWave[0] = (float)GuardAndParseTrueFalseValue(strValue);
                strValue = ParseNextListItem(strValue);
                rgWorldData1E05B8[i].rgfltWave[1] = (float)GuardAndParseTrueFalseValue(strValue);
                strValue = ParseNextListItem(strValue);
                rgWorldData1E05B8[i].rgfltWave[2] = (float)GuardAndParseTrueFalseValue(strValue);

                ParseNextListItem(strValue);
            }
            else
            {
                rgWorldData1E05B8[i].rgfltWave[0] = 0.0f;
                rgWorldData1E05B8[i].rgfltWave[1] = 0.0f;
                rgWorldData1E05B8[i].rgfltWave[2] = 0.0f;
            }

            strValue = ReadIniFileIndexedString(strSystemWorldIni, "world", "world_flash_filename", i);
            if (strValue != NULL)
            {
                rgWorldData1E05B8[i].strFlashFilename = AllocateMemory(strlen(strValue) + 1);
                strcpy(rgWorldData1E05B8[i].strFlashFilename, strValue);
            }
            else
            {
                rgWorldData1E05B8[i].strFlashFilename = NULL;
            }

            for (k = 0; k < WORLD_NODE_MAP_COUNT; k++)
            {
                strcpy(strWorldIniKey17E4AD, "world_node_map");
                strcat(strWorldIniKey17E4AD, FormattedString("%d", k + 1));
                strValue = ReadIniFileIndexedString(strSystemWorldIni, "world", strWorldIniKey17E4AD, i);
                if (strValue != NULL)
                {
                    rgWorldData1E05B8[i].rgstrNodeMap[k] = AllocateMemory(strlen(strValue) + 1);
                    strcpy(rgWorldData1E05B8[i].rgstrNodeMap[k], strValue);
                }
                else
                {
                    rgWorldData1E05B8[i].rgstrNodeMap[k] = NULL;
                }
            }
        }
        else
        {
            rgWorldData1E05B8[i].strMapName = NULL;
            rgWorldData1E05B8[i].strWorld = NULL;
            rgWorldData1E05B8[i].strPalette = NULL;
            rgWorldData1E05B8[i].iRedbook = -1;
            rgWorldData1E05B8[i].iBackPlane = 0;
            rgWorldData1E05B8[i].iRainDelay = 0;
            rgWorldData1E05B8[i].iRainDrops = 0;
            rgWorldData1E05B8[i].iRainStart = 0;
            rgWorldData1E05B8[i].iRainEnd = 0;
            rgWorldData1E05B8[i].iCompass = 0;
        }
    }

    if (iWorldCount == 0)
    {
        SysExit(78);
    }

    recWorldLoadState1A3F58.bListLoaded = 1;
}

// Address: 0x00051A15
int FindWorldNumberByName(char *strName)
{
    LOG_INCOMPLETE_FUNCTION()

    int iWorldCount;
    int i;

    if (strName == NULL || *strName == 0)
    {
        return -1;
    }

    if (isdigit((unsigned char)*strName))
    {
        return atoi(strName);
    }

    iWorldCount = CountIniFileIndexedKeys("WORLD.INI", "world");

    strcpy(strWorldName117E854, GetUppercaseFileName(strName));

    for (i = 0; ; i++)
    {
        if (i >= iWorldCount)
        {
            return -1;
        }

        char *strMapName = ReadIniFileIndexedString("WORLD.INI", "world", "world_map", i);
        if (strMapName != NULL)
        {
            strcpy(strWorldName217E8D6, GetUppercaseFileName(strMapName));
            if (stricmp(strWorldName117E854, strWorldName217E8D6) == 0)
            {
                break;
            }
        }
    }

    return i;
}

// Address: 0x001E04FC
int rgWorldMapLoaded1E04FC[40];

// Address: 0x00050734
char *DelTempGames(void)
{
    LOG_INCOMPLETE_FUNCTION()

    char *strFoundFile;

    StartFileSearch("MAPS\\*.TSG");

    for (;;)
    {
        strFoundFile = NextFileName();

        if (strFoundFile == 0)
        {
            break;
        }

        SetFileAttributesA(strFoundFile, FILE_ATTRIBUTE_NORMAL);

        PushLogMode(1);
        Log("SAVEFILE.LOG", "DelTempGames() deleting %s", strFoundFile);
        PopLogMode();

        watcom_unlink(strFoundFile);
    }

    return (char *)memset(strFileName, 0, 0x80);
}

// Address: 0x0017E2F2
static char strsWorldBuffer17E2F2[130];

// Address: 0x000502F9
void LoadMap(int iWorldNumber, int iMarkerNumber, int iFlags)
{
    LOG_INCOMPLETE_FUNCTION()

    char *strMapNameBuffer = strsWorldBuffer17E2F2;
    unsigned char bPlayerHealthByte;
    MapMarkerRecord *pvMarker;
    MapCenterRecord recPosition;

    (void)strMapNameBuffer;

    bPlayerHealthByte = (unsigned char)recPlayerHealth1DEA2C.iHealth;

    Log("GENERAL.LOG", "LoadMap( %d, %d, %d ) Loading world", iWorldNumber, iMarkerNumber, iFlags);

    SaveFrameTimingState();

    recWorldLoadState1A3F58.iNextWorldNumber = -1;
    pwMapGridRemapActiveCell1A3796 = NULL;
    recMapSystemState1A37AE.pvMapChainHead = NULL;
    recMapSystemState1A37AE.pvStaticChainHead = NULL;
    recMapSystemState1A37AE.pvLightChainHead = NULL;
    recMapSystemState1A37AE.pvFlatChainHead = NULL;

    SetMapCenter();

    CloseSession();
    OpenWorld(iWorldNumber);

    memset(strFileName, 0, 0x80);
    strcpy(strFileName, rgWorldData1E05B8[recWorldLoadState1A3F58.iWorldNumber].strMapName);
    ChangeFileExtension(strFileName, "TSG");

    PushLogMode(1);
    Log("SAVEFILE.LOG", "LoadMap( %d, %d, %d ) Attemping to load %s", iWorldNumber, iMarkerNumber, iFlags, strFileName);
    PopLogMode();

    if (FileExists(strFileName) != 0)
    {
        PushLogMode(1);
        Log("SAVEFILE.LOG", "LoadMap( %d, %d, %d ) TSG found", iWorldNumber, iMarkerNumber, iFlags);
        PopLogMode();

        bTempSaveGameLoaded1E05A8 = TRUE;

        pvMarker = GetMapMarker(iMarkerNumber);
        rec3dfxCameraPosition2CA268.recPosition.fltX = (float)pvMarker->recPosition.iX;
        rec3dfxCameraPosition2CA268.recPosition.fltY = (float)pvMarker->recPosition.iY;
        rec3dfxCameraPosition2CA268.recPosition.fltZ = (float)pvMarker->recPosition.iZ;
        if (bWorldSystemOpen1A3671 != 0)
        {
            ResetCameraPositionCache();
        }
        OpenPlayers(pvMarker->recPosition.iX, pvMarker->recPosition.iY, pvMarker->recPosition.iZ, iFlags & 0x7FF);
        OpenCamera();

        recPosition.recPosition.iX = pvPlayerObject->recPosition.iX;
        recPosition.recPosition.iY = pvPlayerObject->recPosition.iY;
        recPosition.recPosition.iZ = pvPlayerObject->recPosition.iZ;

        LoadGame(strFileName, 0);

        ClearCameraRecordFields(pvCameraObject1A3839);
        pvCameraObject1A3839->bObjectFlags = 0;

        if (pvPlayerObject->pvGateRecord != NULL)
        {
            ReleaseGateRecord(pvPlayerObject);
            pvPlayerObject->bUnknown1B0 = 0;
        }

        GetMapMarker(iMarkerNumber);

        iLoadMapMarkerNumber1E05B4 = iMarkerNumber;

        pvPlayerObjectA->recPosition.iX = recPosition.recPosition.iX;
        pvPlayerObjectA->recPosition.iY = recPosition.recPosition.iY;
        pvPlayerObjectA->recPosition.iZ = recPosition.recPosition.iZ;
        pvPlayerObjectA->iPositionX3 = recPosition.recPosition.iX;
        pvPlayerObjectA->iPositionY3 = recPosition.recPosition.iY;
        pvPlayerObjectA->iPositionZ3 = recPosition.recPosition.iZ;
        pvPlayerObjectA->recAngle.iY = iFlags & 0x7FF;

        pvCameraObject1A3839->recPosition.iX = recPosition.recPosition.iX;
        pvCameraObject1A3839->recPosition.iY = recPosition.recPosition.iY;
        pvCameraObject1A3839->recPosition.iZ = recPosition.recPosition.iZ;
        pvCameraObject1A3839->iPositionX3 = recPosition.recPosition.iX;
        pvCameraObject1A3839->iPositionY3 = recPosition.recPosition.iY;
        pvCameraObject1A3839->iPositionZ3 = recPosition.recPosition.iZ;

        pvPlayerObjectB->recPosition.iX = recPosition.recPosition.iX;
        pvPlayerObjectB->recPosition.iY = recPosition.recPosition.iY;
        pvPlayerObjectB->recPosition.iZ = recPosition.recPosition.iZ;
        pvPlayerObjectB->iPositionX3 = recPosition.recPosition.iX;
        pvPlayerObjectB->iPositionY3 = recPosition.recPosition.iY;
        pvPlayerObjectB->iPositionZ3 = recPosition.recPosition.iZ;
        pvPlayerObjectB->recAngle.iY = iFlags & 0x7FF;

        pvPlayerObjectB->pvFamily->Flags.bHealth = (unsigned char)recPlayerHealth1DEA2C.iHealth;
        pvPlayerObjectA->pvFamily->Flags.bHealth = (unsigned char)recPlayerHealth1DEA2C.iHealth;

        bSceneTransition1A419C = 1;

        ResetPlayerObject(pvPlayerObjectA);
        ResetPlayerObject(pvPlayerObjectB);

        pvPlayerObjectB->pvFamily->Flags.bFlag2C = 0;
    }
    else
    {
        PushLogMode(1);
        Log("SAVEFILE.LOG", "LoadMap( %d, %d, %d ) TSG not found", iWorldNumber, iMarkerNumber, iFlags);
        PopLogMode();

        bTempSaveGameLoaded1E05A8 = FALSE;

        pvMarker = GetMapMarker(iMarkerNumber);
        rec3dfxCameraPosition2CA268.recPosition.fltX = (float)pvMarker->recPosition.iX;
        rec3dfxCameraPosition2CA268.recPosition.fltY = (float)pvMarker->recPosition.iY;
        rec3dfxCameraPosition2CA268.recPosition.fltZ = (float)pvMarker->recPosition.iZ;
        if (bWorldSystemOpen1A3671 != 0)
        {
            ResetCameraPositionCache();
        }
        OpenPlayers(pvMarker->recPosition.iX, pvMarker->recPosition.iY, pvMarker->recPosition.iZ, iFlags & 0x7FF);
        OpenCamera();

        bSceneTransition1A419C = 0;
    }

    recPlayerHealth1DEA2C.iHealth = (int)bPlayerHealthByte;
    pvPlayerObject->pvFamily->Flags.bHealth = (unsigned char)recPlayerHealth1DEA2C.iHealth;

    SetMapCenter();

    if (rgWorldData1E05B8[recWorldLoadState1A3F58.iWorldNumber].strSkyfx == NULL)
    {
        CloseSkySystem();
    }
    else
    {
        OpenSkySystem(rgWorldData1E05B8[recWorldLoadState1A3F58.iWorldNumber].strSkyfx);
    }

    rgWorldMapLoaded1E04FC[iWorldNumber] = 1;

    RestoreFrameTimingState();

    Log("GENERAL.LOG", "LoadMap( %d, %d, %d ) Finished", iWorldNumber, iMarkerNumber, iFlags);
}

static void SetMapCenterFromPlayer()
{
    LOG_INCOMPLETE_FUNCTION()

    recMapCenter1AF204.recPosition.iX = pvPlayerObject->recPosition.iX;
    recMapCenter1AF204.recPosition.iY = pvPlayerObject->recPosition.iY;
    recMapCenter1AF204.recPosition.iZ = pvPlayerObject->recPosition.iZ;
}

static void SetMapCenterFromConstant(int iPositionX, int iPositionZ)
{
    LOG_INCOMPLETE_FUNCTION()

    recMapCenter1AF204.recPosition.iX = iPositionX;
    recMapCenter1AF204.recPosition.iZ = iPositionZ;
}

// Address: 0x00024209
void SetMapCenter()
{
    LOG_INCOMPLETE_FUNCTION()

    unsigned int uWorldNumber = (unsigned int)recWorldLoadState1A3F58.iWorldNumber;

    if (pvPlayerObject == NULL || recWorldLoadState1A3F58.iWorldNumber == -1)
    {
        SetMapCenterFromConstant(MAP_CENTER_WORLD_X, MAP_CENTER_WORLD_Z);
        return;
    }

    if (uWorldNumber >= 7)
    {
        if (uWorldNumber > 7)
        {
            if (uWorldNumber >= 0x1B)
            {
                if (uWorldNumber > 0x1C && recWorldLoadState1A3F58.iWorldNumber != 30)
                {
                    return;
                }
                SetMapCenterFromPlayer();
                return;
            }
            if (recWorldLoadState1A3F58.iWorldNumber != 14)
            {
                return;
            }
        }
        SetMapCenterFromConstant(MAP_CENTER_ISLAND_X, MAP_CENTER_ISLAND_Z);
        return;
    }

    if (recWorldLoadState1A3F58.iWorldNumber == 0)
    {
        SetMapCenterFromConstant(MAP_CENTER_WORLD_X, MAP_CENTER_WORLD_Z);
        return;
    }

    if (uWorldNumber <= 1 || recWorldLoadState1A3F58.iWorldNumber == 6)
    {
        SetMapCenterFromPlayer();
    }
}

// Address: 0x00023EEA
void ShowWorldMapScreen23EEA()
{
    LOG_INCOMPLETE_FUNCTION()

    int iSavedScreenResolution;
    struct BitmapEntry *pvMapBitmap;
    struct BitmapEntry *pvCrossBitmap;
    FloatPointXZ recCrossScale;
    IntPointXZ recCrossOffset;
    FloatPointXZ recCrossPosition;
    IntPointXZ recCrossPixel;
    int iCrossFrame;

    iSavedScreenResolution = -1;

    if (recKeyboardData2055C0.rgKeyState[rgInventoryKeys1A6DCD[MAP_SCREEN_KEY_INDEX]] == 0 && wMapScreenRequest1AF22C == 0)
    {
        return;
    }

    wMapScreenRequest1AF22C = 0;

    if (HaveItem(NULL, MAP_SCREEN_MAP_ITEM) == 0)
    {
        return;
    }

    if (GetPlayerLockoutFlag() == 1)
    {
        return;
    }

    if (pvPlayerObject->pvFamily->Flags.bPlayerSheathed == 1)
    {
        return;
    }

    SaveFrameTimingState();
    SetMapCenter();

    if (recWorldLoadState1A3F58.iWorldNumber == MAP_SCREEN_WORLD6_NUMBER)
    {
        recCrossScale.fltX = MAP_SCREEN_WORLD6_SCALE_X;
        recCrossScale.fltZ = MAP_SCREEN_WORLD6_SCALE_Z;
        recCrossOffset.iX = MAP_SCREEN_WORLD6_OFFSET_X;
        recCrossOffset.iZ = MAP_SCREEN_WORLD6_OFFSET_Z;
    }
    else
    {
        recCrossScale.fltX = MAP_SCREEN_SCALE_X;
        recCrossScale.fltZ = MAP_SCREEN_SCALE_Z;
        recCrossOffset.iX = MAP_SCREEN_OFFSET_X;
        recCrossOffset.iZ = MAP_SCREEN_OFFSET_Z;
    }

    if (wMenuHiRes1F9C12 != 0 && iScreenResolution != 1)
    {
        iSavedScreenResolution = iScreenResolution;
        SwitchScreenMode(1);
    }

    PushTextState(pvFont1A2DDD, 1, 0, NULL);
    iSystemDisableText = 0;

    pvMapBitmap = OpenBitmap("SYSTEM\\MAPMAP.GXA", rgbStartupPalette201FB8);
    pvCrossBitmap = OpenBitmap("SYSTEM\\CROSS.GXA", rgbStartupPalette201FB8);

    BindTextures();

    LoadPalette(rgbStartupPalette201FB8, 5);
    SetPalette(5);

    BlitBitmap(0, (int16_t)((MAP_SCREEN_LAYOUT_HEIGHT - pvMapBitmap->wHeight) >> 1), pvMapBitmap);

    recCrossPosition.fltX = (float)((recMapCenter1AF204.recPosition.iX / MAP_SCREEN_CELL_SIZE)
                      * ((double)pvMapBitmap->wWidth / MAP_SCREEN_CELL_EXTENT)
                      * recCrossScale.fltX);
    recCrossPixel.iX = (int)recCrossPosition.fltX;

    recCrossPosition.fltZ = (float)((MAP_SCREEN_CELL_COUNT - (recMapCenter1AF204.recPosition.iZ / MAP_SCREEN_CELL_SIZE))
                      * ((double)pvMapBitmap->wWidth / MAP_SCREEN_CELL_EXTENT)
                      * recCrossScale.fltZ);
    recCrossPixel.iZ = (int)recCrossPosition.fltZ;

    PopTextState();
    RefreshVideo(0);

    BlitBitmap(0, (int16_t)((MAP_SCREEN_LAYOUT_HEIGHT - pvMapBitmap->wHeight) >> 1), pvMapBitmap);

    for (iCrossFrame = 0; iCrossFrame < pvCrossBitmap->iTotalBitmaps; iCrossFrame++)
    {
        BlitBitmap(0, (int16_t)((MAP_SCREEN_LAYOUT_HEIGHT - pvMapBitmap->wHeight) >> 1), pvMapBitmap);
        BlitBitmap((int16_t)(recCrossPixel.iX + recCrossOffset.iX), (int16_t)(recCrossPixel.iZ + recCrossOffset.iZ), pvCrossBitmap->rgpChainEntries[iCrossFrame]);

        RefreshVideo(0);

        Sleep(MAP_SCREEN_FRAME_DELAY);
    }

    while (recKeyboardData2055C0.rgKeyState[rgInventoryKeys1A6DCD[MAP_SCREEN_KEY_INDEX]] != 0)
    {
#if defined(PORTED)
            Keyboard_Pump();
            delay(1);
#endif
        ;
    }

    WaitForKeyOrButton();

    while ((recKeyboardData2055C0.rgKeyState[rgInventoryKeys1A6DCD[MAP_SCREEN_KEY_INDEX]] | recKeyboardData2055C0.rgKeyState[1]) != 0)
    {
#if defined(PORTED)
            Keyboard_Pump();
            delay(1);
#endif
        ;
    }

    bKeyboardDataFlag1A79AB = 0;

    FreeLinkedChain(pvMapBitmap);
    FreeLinkedChain(pvCrossBitmap);

    BindTextures();

    if (wMenuHiRes1F9C12 != 0)
    {
        if (iSavedScreenResolution != -1)
        {
            SwitchScreenMode(iSavedScreenResolution);
        }
    }

    SetScreenPalette(pvXnginePaletteBuffer1A3659);
    RestoreFrameTimingState();
}

// Address: 0x0004FA5C
void OpenWorld(int iWorldNumber)
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectRecord *pvMapChainHead;
    ObjectRecord **ppvFlaggedObject;
    int i;

    Log("GENERAL.LOG", "OpenWorld( %d ) Opening a world", iWorldNumber);

    if (iWorldNumber < 0 || iWorldNumber > 99 || rgWorldData1E05B8[iWorldNumber].strMapName == NULL)
    {
        ErrorLog("Bad world number %d, (range 0 to %d)", iWorldNumber, 99);
        SysExit(76);
    }

    recWorldLoadState1A3F58.iWorldNumber = iWorldNumber;
    iSn = 1;
    bCameraGlideMoveActive1A36D6 = 0;
    WorldFlashFile(iWorldNumber);

    if (rgWorldData1E05B8[iWorldNumber].iRedbook != -1 && GetRedbookTrack() != rgWorldData1E05B8[iWorldNumber].iRedbook)
    {
        StopSound();
    }

    Log("GENERAL.LOG", "OpenWorld( %d ) Loading palette, haze and shaders", iWorldNumber);

    recMenuAmbientSHL81A6FF2.recColor.iRed = 256;
    recMenuAmbientSHL81A6FF2.recColor.iGreen = 256;
    recMenuAmbientSHL81A6FF2.recColor.iBlue = 256;

    if (rgWorldData1E05B8[iWorldNumber].strPalette != NULL)
    {
        if (pvXnginePaletteBuffer1A3659 != NULL)
        {
            FreeMemory(pvXnginePaletteBuffer1A3659);
            pvXnginePaletteBuffer1A3659 = NULL;
        }

        pvXnginePaletteBuffer1A3659 = LoadColFile(MakeArtPath(rgWorldData1E05B8[iWorldNumber].strPalette), pvXnginePaletteBuffer1A3659);
    }

    LoadHazeTables(rgWorldData1E05B8[iWorldNumber].iSunSkew);
    SetScreenPalette(pvXnginePaletteBuffer1A3659);

    recXngineSunAngle1A6F0D.iAngle = rgWorldData1E05B8[iWorldNumber].iSunAngle;
    recXngineSunAngle1A6F0D.iSkew = rgWorldData1E05B8[iWorldNumber].iSunSkew;
    recXngineSunAngle1A6F0D.fScale = (float)rgWorldData1E05B8[iWorldNumber].wSunScale / 100.0f;

    recXngineSunColor1A6F29.recColor.fltRed = (float)rgWorldData1E05B8[iWorldNumber].recSunColor.iRed;
    recXngineSunColor1A6F29.recColor.fltGreen = (float)rgWorldData1E05B8[iWorldNumber].recSunColor.iGreen;
    recXngineSunColor1A6F29.recColor.fltBlue = (float)rgWorldData1E05B8[iWorldNumber].recSunColor.iBlue;

    recXngineSunDirection1A365D.iX = (int)(rgflt3dfxAngleTable2BF9E4[recXngineSunAngle1A6F0D.iAngle] * 16000.0f);
    recXngineSunDirection1A365D.iY = (int)(rgflt3dfxCosTable1A7E00[recXngineSunAngle1A6F0D.iAngle] * 16000.0f);
    recXngineSunDirection1A365D.iZ = (int)(rgflt3dfxAngleTable2BF9E4[recXngineSunAngle1A6F0D.iSkew] * 16000.0f);

    SetLightDirection((float)recXngineSunDirection1A365D.iX, (float)recXngineSunDirection1A365D.iY, (float)recXngineSunDirection1A365D.iZ,
                      recXngineSunColor1A6F29.recColor.fltRed, recXngineSunColor1A6F29.recColor.fltGreen, recXngineSunColor1A6F29.recColor.fltBlue);

    recXngineSunImageColor1A6F35.recColor.fltRed = (float)rgWorldData1E05B8[iWorldNumber].recSunImageColor.iRed;
    recXngineSunImageColor1A6F35.recColor.fltGreen = (float)rgWorldData1E05B8[iWorldNumber].recSunImageColor.iGreen;
    recXngineSunImageColor1A6F35.recColor.fltBlue = (float)rgWorldData1E05B8[iWorldNumber].recSunImageColor.iBlue;
#if defined(_DEBUG)
    Log("GENERAL.LOG", "SUNIMGOPEN world %d record %d %d %d globals %d %d %d", iWorldNumber,
        rgWorldData1E05B8[iWorldNumber].recSunImageColor.iRed, rgWorldData1E05B8[iWorldNumber].recSunImageColor.iGreen,
        rgWorldData1E05B8[iWorldNumber].recSunImageColor.iBlue,
        (int)recXngineSunImageColor1A6F35.recColor.fltRed, (int)recXngineSunImageColor1A6F35.recColor.fltGreen,
        (int)recXngineSunImageColor1A6F35.recColor.fltBlue);
#endif

    fltSkyScale1A6F21 = (float)rgWorldData1E05B8[iWorldNumber].iSkyScale;
    fltSkyLevel1A6F19 = (float)rgWorldData1E05B8[iWorldNumber].iSkyLevel;
    fltSkySpeed1A6F1D = (float)rgWorldData1E05B8[iWorldNumber].bSkySpeed * 0.0625f;

    recSceneFogColor1A6EFD.recColor.fltRed = (float)rgWorldData1E05B8[iWorldNumber].recFogColor.iRed;
    recSceneFogColor1A6EFD.recColor.fltGreen = (float)rgWorldData1E05B8[iWorldNumber].recFogColor.iGreen;
    recSceneFogColor1A6EFD.recColor.fltBlue = (float)rgWorldData1E05B8[iWorldNumber].recFogColor.iBlue;

    recMenuAmbientColor1A6EF1.recColor.fltRed = (float)rgWorldData1E05B8[iWorldNumber].recAmbientRgb.wRed;
    recMenuAmbientColor1A6EF1.recColor.fltGreen = (float)rgWorldData1E05B8[iWorldNumber].recAmbientRgb.wGreen;
    recMenuAmbientColor1A6EF1.recColor.fltBlue = (float)rgWorldData1E05B8[iWorldNumber].recAmbientRgb.wBlue;
    Set3dfxAmbientColor(recMenuAmbientColor1A6EF1.recColor.fltRed, recMenuAmbientColor1A6EF1.recColor.fltGreen, recMenuAmbientColor1A6EF1.recColor.fltBlue);

    recXngineScapeWave1A6EE1.fWaveAmplitude = rgWorldData1E05B8[iWorldNumber].rgfltWave[0];
    recXngineScapeWave1A6EE1.fWaveSpeed = rgWorldData1E05B8[iWorldNumber].rgfltWave[1];
    recXngineScapeWave1A6EE1.fWaveFrequency = rgWorldData1E05B8[iWorldNumber].rgfltWave[2];
    recXngineScapeWave1A6EE1.fScapeShift = (float)rgWorldData1E05B8[iWorldNumber].wScapeShift;

    iXngineSunBrightness1A3669 = rgWorldData1E05B8[iWorldNumber].recSunColor.wAlpha;
    iXngineAmbientLight = rgWorldData1E05B8[iWorldNumber].wAmbientFx;

    strcpy(strGameRobPath1A641E, MakeArtPath(rgWorldData1E05B8[recWorldLoadState1A3F58.iWorldNumber].strMapName));
    ChangeFileExtension(strGameRobPath1A641E, "ROB");

    Log("GENERAL.LOG", "OpenWorld( %d ) Opening the game ROB", iWorldNumber);

    DrawLoadingBar(100, 1);
    OpenFlatP(rgWorldData1E05B8[recWorldLoadState1A3F58.iWorldNumber].strMapName);
    DrawLoadingBar(100, 2);
    OpenGameROB(strGameRobPath1A641E);

    if (i3DManagerDummyManager == 1)
    {
        pv3DManagerObjectData1A3FDB = GetResourceSubBlockByName(MakeArtPath(str3DManagerDummyObjectFile1A3FD7));
    }

    Log("GENERAL.LOG", "OpenWorld( %d ) Opening a new session", iWorldNumber);
    OpenSession();

    Log("GENERAL.LOG", "OpenWorld( %d ) Opening the rope system", iWorldNumber);
    OpenRopeSystem(MakeArtPath("ROPELINK.3D"));

    Log("GENERAL.LOG", "OpenWorld( %d ) Opening RAI map file", iWorldNumber);
    OpenRaiSystem();
    OpenRAI(rgWorldData1E05B8[recWorldLoadState1A3F58.iWorldNumber].strMapName, recWorldLoadState1A3F58.iWorldNumber);
    OpenItemSystemModels();

    if (rgWorldData1E05B8[recWorldLoadState1A3F58.iWorldNumber].iRainDrops != 0)
    {
        OpenRainSystem(rgWorldData1E05B8[recWorldLoadState1A3F58.iWorldNumber].iRainDrops,
                       rgWorldData1E05B8[recWorldLoadState1A3F58.iWorldNumber].iRainStart,
                       rgWorldData1E05B8[recWorldLoadState1A3F58.iWorldNumber].iRainEnd);
    }

    if (dwRaiCounter1F8290 == 0)
    {
        for (i = 0; i < WORLD_NODE_MAP_COUNT; i++)
        {
            if (rgWorldData1E05B8[iWorldNumber].rgstrNodeMap[i] != NULL)
            {
                OpenNOO(rgWorldData1E05B8[iWorldNumber].rgstrNodeMap[i], NULL);
            }
        }
    }

    iLoadingBarMode1A3F98 = 1;

    if (rgWorldData1E05B8[recWorldLoadState1A3F58.iWorldNumber].strWorld != NULL)
    {
        OpenScapeTextureRecords();
        OpenScapeTextureBlocks(rgWorldData1E05B8[recWorldLoadState1A3F58.iWorldNumber].strWorld);
        bWorldSystemOpen1A3671 = 1;
    }
    else
    {
        bWorldSystemOpen1A3671 = 0;
    }

    Log("GENERAL.LOG", "OpenWorld( %d ) Playing redbook track", iWorldNumber);

    if (rgWorldData1E05B8[iWorldNumber].iRedbook > 0 && GetRedbookTrack() != rgWorldData1E05B8[iWorldNumber].iRedbook)
    {
        PlayRedbookTrack(rgWorldData1E05B8[iWorldNumber].iRedbook);
        SetRedbookVolume(ReadIniFileInt("SYSTEM.INI", "system", "redbook_volume"));
    }

    recXngineClipPlanes2009F0.iFrontPlaneSHL8 = atoi_(ReadIniFileString("system.ini", "xngine", "front_plane")) << 8;
    recXngineClipPlanes2009F0.iBackPlaneSHL8 = atoi_(ReadIniFileString("system.ini", "xngine", "back_plane")) << 8;
    iXngineHazeThicknessFromBackPlane = (recXngineClipPlanes2009F0.iBackPlaneSHL8 >> 8) - atoi_(ReadIniFileString("system.ini", "xngine", "haze_depth"));

    if (rgWorldData1E05B8[iWorldNumber].iBackPlane != 0)
    {
        recXngineClipPlanes2009F0.iBackPlaneSHL8 = rgWorldData1E05B8[iWorldNumber].iBackPlane;
    }

    Log("GENERAL.LOG", "OpenWorld( %d ) Setting up the sky system", iWorldNumber);
    Log("GENERAL.LOG", "OpenWorld( %d ) Mapping family objects", iWorldNumber);

    if (iDebugDisableFamily == 0)
    {
        MapFamily();
    }

    if (iDebugFinalVersion == 0 && FindRaiRecordByName("DEBUG") != NULL)
    {
        OpenShell(NULL, "DEBUG");
    }

    if (FindRaiRecordByName("COMMON") != NULL)
    {
        OpenShell(NULL, "COMMON");
    }

    strcpy(strWorldAiPath17DFC0, strPathSOUP386);
    strcat(strWorldAiPath17DFC0, GetUppercaseFileNameAndExtension(rgWorldData1E05B8[recWorldLoadState1A3F58.iWorldNumber].strMapName));
    ChangeFileExtension(strWorldAiPath17DFC0, "AI");

    if (FindRaiRecordByName(strWorldAiPath17DFC0) != NULL)
    {
        OpenShell(NULL, strWorldAiPath17DFC0);
    }

    ReleaseUnreferencedTextures();

    if (pvWorldFlaggedObjectTable1A3F78 != NULL)
    {
        FreeMemory(pvWorldFlaggedObjectTable1A3F78);
        pvWorldFlaggedObjectTable1A3F78 = NULL;
    }

    if (recPvoListState1A7386.bPvoListOpen != 0)
    {
        BuildMapChainFromGridChains();
        CountMapChains();

        pvMapChainHead = recMapSystemState1A37AE.pvMapChainHead;
        iWorldFlaggedObjectCount1A3F7C = iMapFlaggedObjectCount1DE29C;

        if (iWorldFlaggedObjectCount1A3F7C != 0)
        {
            ppvFlaggedObject = (ObjectRecord **)AllocateMemory(sizeof(ObjectRecord *) * iWorldFlaggedObjectCount1A3F7C);
            pvWorldFlaggedObjectTable1A3F78 = ppvFlaggedObject;

            if (ppvFlaggedObject == NULL)
            {
                dwSourceCodeLineNumber = __LINE__;
                strcpy(strSourceCodeFile, "world.c");
                SysExit(2);
            }

            while (pvMapChainHead != NULL)
            {
                if (pvMapChainHead->pvFamily->Flags.bFlag7A != 0)
                {
                    *ppvFlaggedObject = pvMapChainHead;
                    ppvFlaggedObject++;
                }

                pvMapChainHead = pvMapChainHead->pLast;
            }
        }
    }

    iSn = 1;
}

// Address: 0x00051800
// Address: 0x00051800
void WorldFlashFile(int iWorldNumber)
{
    LOG_INCOMPLETE_FUNCTION()

    BitmapEntry *ptrChain;

    Log("GENERAL.LOG", "WorldFlashFile( %d ) Entry", iWorldNumber);

    if (iWorldFlag1A3F74 == 0)
    {
        OpenLoadingBar(32, 448, 576, 6);
        DrawLoadingBar(100, 0);
        return;
    }

    SetStartupFade(-1);
    ClearScreenWithColor(0);
    RefreshVideo(1);
    ClearScreenWithColor(0);
    if (iScreenResolution != 1 && ReadIniFileInt("MENU.INI", "GENERAL", "hi_res_menu") != 0)
    {
        iScreenResolutionB = iScreenResolution;
        SwitchScreenMode(1);
    }

    if (rgWorldData1E05B8[iWorldNumber].strFlashFilename == NULL)
    {
        SetFadeValue(rgbPalette1A1A00);
        PushConsoleTextState(1);
        iSystemDisableDebugText = 0;
        iSystemDisableText = 0;
        PrintTextAtCursor("<Insert Screen Effect Here !>\nLoading world %d...\n", iWorldNumber);
        RefreshVideo(1);
        PopTextState();
        return;
    }

    ptrChain = OpenBitmap(rgWorldData1E05B8[iWorldNumber].strFlashFilename, rgbStartupPalette201FB8);
    if (ptrChain == NULL)
    {
        SysExit(202);
    }

    if (ptrChain->iTotalBitmaps > 1)
    {
        iFlashBitmapIndex1E05A4 = GetLimitedRandomNumber(ptrChain->iTotalBitmaps);
    }
    else
    {
        iFlashBitmapIndex1E05A4 = 0;
    }

    BindTextures();
    LoadPalette(rgbStartupPalette201FB8, 2);
    SetPalette(2);
    BlitBitmap(0, 0, ptrChain->rgpChainEntries[iFlashBitmapIndex1E05A4]);
    SetPalette(iPaletteNumber1A6E82);
    OpenLoadingBar(32, 448, 576, 6);
    RefreshVideo(0);
    DrawLoadingBar(100, 0);
    FadeInLoadingScreen();
    FreeLinkedChain(ptrChain);
    BindTextures();
    Log("GENERAL.LOG", "WorldFlashFile( %d ) Finished", iWorldNumber);
}

// Address: 0x00051BC4
// Address: 0x00051BC4
void OpenLoadingBar(int iOriginX, int iOriginY, int iWidth, int iHeight)
{
    LOG_INCOMPLETE_FUNCTION()

    CloseLoadingBar(0, 0.0f);

    recLoadingBarRect1A3F84.recPosition.iX = iOriginX;
    if (recLoadingBarRect1A3F84.recPosition.iX < 0)
    {
        recLoadingBarRect1A3F84.recPosition.iX = 0;
    }
    else if (recLoadingBarRect1A3F84.recPosition.iX >= 608)
    {
        recLoadingBarRect1A3F84.recPosition.iX = 608;
    }

    recLoadingBarRect1A3F84.recPosition.iY = iOriginY;
    if (recLoadingBarRect1A3F84.recPosition.iY < 0)
    {
        recLoadingBarRect1A3F84.recPosition.iY = 0;
    }
    else if (recLoadingBarRect1A3F84.recPosition.iY >= 464)
    {
        recLoadingBarRect1A3F84.recPosition.iY = 464;
    }

    recLoadingBarRect1A3F84.iHeight = iHeight;
    if (recLoadingBarRect1A3F84.iHeight + recLoadingBarRect1A3F84.recPosition.iY > 472)
    {
        recLoadingBarRect1A3F84.iHeight = 472 - recLoadingBarRect1A3F84.recPosition.iY;
    }

    recLoadingBarRect1A3F84.iWidth = iWidth;
    if (recLoadingBarRect1A3F84.iWidth + recLoadingBarRect1A3F84.recPosition.iX > 632)
    {
        recLoadingBarRect1A3F84.iWidth = 632 - recLoadingBarRect1A3F84.recPosition.iX;
    }

    pvBarBuffer1A3F80 = Capture3dfxScreen();
    bBarBufferActive1A3F94 = TRUE;
    iBarLastStep1E059C = -1;
    iBarLastWidth1E05A0 = -1;
    iBarLastPercent1E05B0 = 0;
    iLoadingBarMode1A3F98 = 5;
}

// Address: 0x00051CEB
// Address: 0x00051CEB
void DrawLoadingBar(int iTotalSteps, int iCurrentStep)
{
    LOG_INCOMPLETE_FUNCTION()

    int iSavedDisableText = iSystemDisableText;
    float fPercent = 0.0f;
    int iBarWidth = 0;

    if (bBarBufferActive1A3F94 == 0 || iTotalSteps <= 1 || pvBarBuffer1A3F80 == NULL)
    {
        return;
    }

    if (iCurrentStep == iBarLastStep1E059C)
    {
        return;
    }

    if (iCurrentStep < 0)
    {
        iCurrentStep = 0;
    }
    else if (iCurrentStep > iTotalSteps)
    {
        iCurrentStep = iTotalSteps;
    }

    if (iCurrentStep == iTotalSteps)
    {
        iBarWidth = recLoadingBarRect1A3F84.iWidth;
        fPercent = 100.0f;
    }

    if (iCurrentStep <= 0)
    {
        iBarWidth = 0;
    }
    else
    {
        fPercent = (float)(dblFullPercent17E982 / iTotalSteps * iCurrentStep);
        iBarWidth = (int)(recLoadingBarRect1A3F84.iWidth / dblFullPercent17E982 * fPercent);
        if (iBarWidth == iBarLastWidth1E05A0)
        {
            return;
        }
    }

    if ((int)fPercent >= 100 && iCurrentStep != 100)
    {
        return;
    }

    if ((int)fPercent <= iBarLastPercent1E05B0)
    {
        return;
    }

    iBarLastStep1E059C = iCurrentStep;
    iBarLastWidth1E05A0 = iBarWidth;
    iBarLastPercent1E05B0 = (int)fPercent;
    Restore3dfxScreen(pvBarBuffer1A3F80, 0);
    SetPalette(1);
    SaveStartupPalette();
    SetFullPaletteBuffer(rgbStartupPalette201FB8);
    bVideoFlag200A47 = (unsigned char)FindTextColor(0x3f, 0, 0);
    bVideoFlag200A46 = 0;
    pvTextBuffer2006A0 = strTextBuffer200CB8;
    SetTextShadowOffset(1, 1);
    DrawShadowQuad(ClampTextX(recLoadingBarRect1A3F84.recPosition.iX), recLoadingBarRect1A3F84.iHeight,
        ClampTextY(recLoadingBarRect1A3F84.recPosition.iY), recLoadingBarRect1A3F84.iWidth, rgbShadowPalette201DB8);
    if (iBarWidth > 0)
    {
        DrawColorIndexQuad(ClampTextX(recLoadingBarRect1A3F84.recPosition.iX), recLoadingBarRect1A3F84.iHeight,
            ClampTextY(recLoadingBarRect1A3F84.recPosition.iY), iBarWidth, (unsigned char)bVideoFlag200A47);
    }
    iSystemDisableText = 0;
    pvTextFont2006A4 = pvFont1A2DE1;
    if (bDebugTestMaps != 0)
    {
        PrintTextAt(recLoadingBarRect1A3F84.recPosition.iX, recLoadingBarRect1A3F84.recPosition.iY + 3, "(%d-%d) %d%%",
            perhaps_TestMapCycleCount1A1E6B, recWorldLoadState1A3F58.iWorldNumber, (int)fPercent);
    }
    else
    {
        PrintTextAt(recLoadingBarRect1A3F84.recPosition.iX, recLoadingBarRect1A3F84.recPosition.iY + 3, "%d%%", (int)fPercent);
    }
    SetPalette(iPaletteNumber1A6E82);
    RefreshVideo(1);
    if ((int)fPercent == 100)
    {
        CloseLoadingBar(iBarWidth, fPercent);
    }
    iSystemDisableText = iSavedDisableText;
}

// Address: 0x00051B10
// Address: 0x00051B10
void CloseLoadingBar(int bFadeOut, float fPercent)
{
    LOG_INCOMPLETE_FUNCTION()

    int iFadeValue = 0;

    (void)fPercent;

    if (iWorldFlag1A3F74 == 0)
    {
        Set3dfxTextState(0, 0);
    }
    else if (bFadeOut != 0 && iSystemStartFade == 1)
    {
        while (iFadeValue > -256)
        {
            PrepareFrameRate();
            Restore3dfxScreen(pvBarBuffer1A3F80, 0);
            iFadeValue = iFadeValue - 12 * recFrameRateState1A461C.iFrameStepMeasured;
            Set3dfxTextState(0, iFadeValue);
            RefreshVideo(1);
        }
    }

    if (bBarBufferActive1A3F94 != 0 && pvBarBuffer1A3F80 != NULL)
    {
        FreeMemory(pvBarBuffer1A3F80);
    }

    pvBarBuffer1A3F80 = NULL;
    bBarBufferActive1A3F94 = 0;
}

// Address: 0x000517AE
// Address: 0x000517AE
void FadeInLoadingScreen()
{
    LOG_INCOMPLETE_FUNCTION()

    int iFadeValue = -256;

    while (iFadeValue <= 0)
    {
        PrepareFrameRate();
        Restore3dfxScreen(pvBarBuffer1A3F80, 0);
        iFadeValue = iFadeValue + 12 * recFrameRateState1A461C.iFrameStepMeasured;
        Set3dfxTextState(0, iFadeValue);
        RefreshVideo(0);
    }
}

// Address: 0x000515FE
int FreeLevelData(void)
{
    LOG_INCOMPLETE_FUNCTION()

    int iResult = 0;
    int i;
    int j;

    if (recWorldLoadState1A3F58.bListLoaded != 0)
    {
        for (i = 0; i < WORLD_COUNT; i++)
        {
            if (rgWorldData1E05B8[i].strMapName != NULL)
            {
                FreeMemory(rgWorldData1E05B8[i].strMapName);
            }

            rgWorldData1E05B8[i].strMapName = NULL;

            if (rgWorldData1E05B8[i].strWorld != NULL)
            {
                FreeMemory(rgWorldData1E05B8[i].strWorld);
            }

            rgWorldData1E05B8[i].strWorld = NULL;

            if (rgWorldData1E05B8[i].strPalette != NULL)
            {
                FreeMemory(rgWorldData1E05B8[i].strPalette);
            }

            rgWorldData1E05B8[i].strPalette = NULL;

            if (rgWorldData1E05B8[i].strSkyfx != NULL)
            {
                FreeMemory(rgWorldData1E05B8[i].strSkyfx);
            }

            rgWorldData1E05B8[i].strSkyfx = NULL;

            if (rgWorldData1E05B8[i].strFlashFilename != NULL)
            {
                FreeMemory(rgWorldData1E05B8[i].strFlashFilename);
            }

            rgWorldData1E05B8[i].strFlashFilename = NULL;

            for (j = 0; j < WORLD_NODE_MAP_COUNT; j++)
            {
                if (rgWorldData1E05B8[i].rgstrNodeMap[j] != NULL)
                {
                    FreeMemory(rgWorldData1E05B8[i].rgstrNodeMap[j]);
                }

                rgWorldData1E05B8[i].rgstrNodeMap[j] = NULL;
            }

            iResult = i;
        }

        recWorldLoadState1A3F58.bListLoaded = 0;
    }

    return iResult;
}


// Address: 0x000E32C8
void CloseWorldSystem()
{
    LOG_INCOMPLETE_FUNCTION()

    if (pv3dfxTextureBlock1A810C != NULL)
    {
        pfnFreeMemory1A7DD0(pv3dfxTextureBlock1A810C);
    }
    if (pv3dfxTextureBlock2A8110 != NULL)
    {
        pfnFreeMemory1A7DD0(pv3dfxTextureBlock2A8110);
    }
    pv3dfxTextureBlock2A8110 = NULL;
    dw3dfxTextureWidth1A8114 = 0;
    dw3dfxTextureHeight1A8118 = 0;
    dw3dfxTextureSize1A811C = 0;
    pv3dfxTextureBlock1A810C = NULL;
}

// Address: 0x001E0364
int iUnknown1E0364;

// Address: 0x001E05AC
int iUnknown1E05AC;

// Address: 0x00051F8F
void InitWorld51F8F()
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectRecord *pvObject;
    ObjectRecord **ppObjectList;
    ObjectRecord **ppCursor;

    recMapSystemState1A37AE.bEntireMapBuilt = FALSE;
    BuildEntireMap();
    CountMapChains();

    pvObject = recMapSystemState1A37AE.pvMapChainHead;
    ppObjectList = (ObjectRecord **)AllocateMemory(sizeof(ObjectRecord *) * (iMapChainObjectCount1DE298 + 1));
    ppCursor = ppObjectList;

    while (pvObject != NULL)
    {
        *ppCursor++ = pvObject;
        pvObject = pvObject->pLast;
    }
    *ppCursor = NULL;

    ppCursor = ppObjectList;

    while (1)
    {
        pvObject = *ppCursor++;

        if (pvObject == NULL)
        {
            break;
        }

        if (IsSlave(pvObject) == FALSE && pvObject->pvFamily->Flags.bFlag01 >= 6)
        {
            RestoreObjectAfterWorldLoad6387D(pvObject);
        }
    }

    FreeMemory(ppObjectList);
}

