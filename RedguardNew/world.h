#ifndef WORLD_H
#define WORLD_H

#include "object.h"

#ifdef __cplusplus
extern "C" {
#endif


#define WORLD_COUNT 99

#define WORLD_NODE_MAP_COUNT 32

#define WORLD_RAIN_SPHERE_COUNT 8

#define WORLD_SUN_IMAGE_SIZE 13

// Address: 0x001E05B8
#pragma pack(push, 1)
typedef struct WorldData
{
    char * strMapName;  // 0x00
    char * strWorld;  // 0x04
    int iRedbook;  // 0x08
    char * strPalette;  // 0x0C
    int iSunAngle;  // 0x10
    int iSunSkew;  // 0x14
    char * strSkyfx;  // 0x18
    int iSkyScale;  // 0x1C
    int iSkyLevel;  // 0x20
    char bSkySpeed;  // 0x24
    IntColorAlpha recSunColor;  // 0x25
    int16_t wAmbientFx;  // 0x33
    WordColor recAmbientRgb;  // 0x35
    char *rgstrNodeMap[WORLD_NODE_MAP_COUNT];  // 0x3B
    int iCompass;  // 0xBB
    char * strFlashFilename;  // 0xBF
    int iBackPlane;  // 0xC3
    IntColor recFogColor;  // 0xC7
    IntColor recSunImageColor;  // 0xD3
    int16_t wSunScale;  // 0xDF
    int16_t wScapeShift;  // 0xE1
    char strSunImage[WORLD_SUN_IMAGE_SIZE];  // 0xE3
    float rgfltWave[3];  // 0xF0
    int iRainDelay;  // 0xFC
    int iRainDrops;  // 0x100
    int iRainStart;  // 0x104
    int iRainEnd;  // 0x108
    IntPoint rgiRainSphere[WORLD_RAIN_SPHERE_COUNT];  // 0x10C
    int rgiRainSphereScale[WORLD_RAIN_SPHERE_COUNT];  // 0x16C
} WorldData;
#pragma pack(pop)

RECORD_SIZE_CHECK(WorldDataSizeCheck, WorldData, 396, 544);

// Address: 0x001E05B8
extern WorldData rgWorldData1E05B8[WORLD_COUNT];

// Address: 0x001A3F58
typedef struct WorldLoadState1A3F58
{
    int bListLoaded;  // 0x00
    int iWorldNumber;  // 0x04
    int iNextWorldNumber;  // 0x08
    int iNextMarkerNumber;  // 0x0C
    int iNextLoadFlags;  // 0x10
} WorldLoadState1A3F58;

extern WorldLoadState1A3F58 recWorldLoadState1A3F58;

// Address: 0x001A3F84
typedef struct LoadingBarRect1A3F84
{
    IntPointXY recPosition;  // 0x00
    int iWidth;  // 0x08
    int iHeight;  // 0x0C
} LoadingBarRect1A3F84;

extern LoadingBarRect1A3F84 recLoadingBarRect1A3F84;

// Address: 0x001E059C
extern int iBarLastStep1E059C;

// Address: 0x001E05A0
extern int iBarLastWidth1E05A0;

// Address: 0x001E05A4
extern int iFlashBitmapIndex1E05A4;

// Address: 0x001E05B0
extern int iBarLastPercent1E05B0;

// Address: 0x001A3F74
extern int iWorldFlag1A3F74;

// Address: 0x001A3F70
extern char *strFileName;

// Address: 0x001A3F6C
extern char *strSystemWorldIni;

// Address: 0x001A4073
extern char rgbyTestMapOrder1A4073[297];

// Address: 0x00055BF4
void ReadTestMapOrder();

// Address: 0x0005088B
void ReadWorldList(void);

// Address: 0x00051A15
int FindWorldNumberByName(char *strName);

// Address: 0x00050734
char *DelTempGames(void);

// Address: 0x000502F9
void LoadMap(int iWorldNumber, int iMarkerNumber, int iFlags);

// Address: 0x0004FA5C
void OpenWorld(int iWorldNumber);

// Address: 0x00051800
void WorldFlashFile(int iWorldNumber);

// Address: 0x00051BC4
void OpenLoadingBar(int iOriginX, int iOriginY, int iWidth, int iHeight);

// Address: 0x00051CEB
void DrawLoadingBar(int iTotalSteps, int iCurrentStep);

// Address: 0x00051B10
void CloseLoadingBar(int bFadeOut, float fPercent);

// Address: 0x000517AE
void FadeInLoadingScreen();

#define MAP_CENTER_WORLD_X 13008896
#define MAP_CENTER_WORLD_Z 7942144
#define MAP_CENTER_ISLAND_X -1664000
#define MAP_CENTER_ISLAND_Z 11648000

// Address: 0x001AF204
typedef struct MapCenterRecord
{
    IntPoint recPosition;  // 0x00
} MapCenterRecord;

extern MapCenterRecord recMapCenter1AF204;

// Address: 0x00024209
void SetMapCenter();

#define MAP_SCREEN_KEY_INDEX 3
#define MAP_SCREEN_MAP_ITEM 83
#define MAP_SCREEN_LAYOUT_HEIGHT 480
#define MAP_SCREEN_CELL_SIZE 256
#define MAP_SCREEN_CELL_EXTENT 65535.0
#define MAP_SCREEN_CELL_COUNT 0x10000
#define MAP_SCREEN_FRAME_DELAY 100
#define MAP_SCREEN_WORLD6_NUMBER 6
#define MAP_SCREEN_WORLD6_SCALE_X 0.82f
#define MAP_SCREEN_WORLD6_SCALE_Z 0.53f
#define MAP_SCREEN_WORLD6_OFFSET_X -86
#define MAP_SCREEN_WORLD6_OFFSET_Z 26
#define MAP_SCREEN_SCALE_X 0.88f
#define MAP_SCREEN_SCALE_Z 1.0f
#define MAP_SCREEN_OFFSET_X 101
#define MAP_SCREEN_OFFSET_Z -27

// Address: 0x001AF22C
extern int16_t wMapScreenRequest1AF22C;

// Address: 0x00023EEA
void ShowWorldMapScreen23EEA();

// Address: 0x001E05A8
extern int bTempSaveGameLoaded1E05A8;

// Address: 0x001E05B4
extern int iLoadMapMarkerNumber1E05B4;

// Address: 0x001E04FC
extern int rgWorldMapLoaded1E04FC[40];

// Address: 0x000515FE
int FreeLevelData(void);




// Address: 0x000E32C8
void CloseWorldSystem(void);

// Address: 0x001A3F80
extern void *pvBarBuffer1A3F80;

// Address: 0x001A3F94
extern int bBarBufferActive1A3F94;

// Address: 0x001A3F98
extern int iLoadingBarMode1A3F98;

// Address: 0x001A3F78
extern ObjectRecord **pvWorldFlaggedObjectTable1A3F78;

// Address: 0x001A3F7C
extern int iWorldFlaggedObjectCount1A3F7C;

// Address: 0x0017DFC0
extern char strWorldAiPath17DFC0[130];

// Address: 0x001E0364
extern int iUnknown1E0364;

// Address: 0x001E05AC
extern int iUnknown1E05AC;

#ifdef __cplusplus
}
#endif

#endif
// Address: 0x00051F8F
void InitWorld51F8F();

