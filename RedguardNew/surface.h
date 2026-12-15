#ifndef SURFACE_H
#define SURFACE_H

#include "object.h"
#include "task.h"

#ifdef __cplusplus
extern "C" {
#endif


struct ObjectRecord;

// Address: 0x000B5E24
#define SURFACE_SHADE_TABLE_SIZE 0x10000

// Address: 0x000B624C
#define SURFACE_SOUND_ENTRY_COUNT 256

#define SURFACE_READ_CLASS_MEASURED_HEIGHT 32
#define SURFACE_READ_CLASS_OBJECT_POSITION 64
#define SURFACE_READ_CLASS_NONE 0

// Address: 0x001A6E0A
extern int bStandsOnLava1A6E0A;

// Address: 0x001A6E0E
extern const char *rgstrSurfaceKeyNames1A6E0E[];

// Address: 0x001FA7B8
extern int rgiSurfaceShadeIndex1FA7B8[64];

// Address: 0x001A6E46
extern int16_t *pvSurfaceSoundArray1A6E46;

// Address: 0x001A6E4A
extern int iSurfaceSoundCount1A6E4A;

// Address: 0x000B61D5
void OpenSurfaceSound();

// Address: 0x000B6496
void CloseSurfaceSound(void);

// Address: 0x000B64D2
int GetSurfaceSoundNumber(struct ObjectRecord *pvObject, int iSoundNumber);

#pragma pack(push, 1)
typedef struct SurfaceRecord
{
    int16_t wSurfaceAndColor;  // 0x00
    int8_t bKeyIndex;  // 0x02
} SurfaceRecord;
#pragma pack(pop)

RECORD_SIZE_CHECK(SurfaceRecordSizeCheck, SurfaceRecord, 0x03, 3);

// Address: 0x001A6E06
extern unsigned char *pvSurfaceShadeTable1A6E06;

// Address: 0x001A6E42
extern SurfaceRecord *pvSurfaceRecordTable1A6E42;

// Address: 0x000B66FC
int FindSurfaceKeyIndex(char *strKey);

// Address: 0x000B6781
int FindSurfaceKeyIndexBySurfaceColor(int iSurfaceAndColor);

// Address: 0x000B5E07
void OpenSurfaceSystem();

// Address: 0x000B6186
void CloseSurfaceSystem(void);

// Address: 0x001FA8C4
extern int dwInWater1FA8C4;

// Address: 0x001FA8C0
extern int iSurfaceState1FA8C0;

// Address: 0x000B67DC
int ReadSurfaceAtPoint(int iPositionX, int iPositionZ);

// Address: 0x000B68A5
int ReadSurfaceShadeAtPoint(int iPositionX, int iPositionZ);

// Address: 0x001A6E4E
extern int iPerhapsSurfaceReadIsPlayer1A6E4E;

// Address: 0x000B654E
int ReadObjectSurfaceState(ObjectRecord *pvObject, IncompleteSurfaceUnderBlock *pvSurfaceBlock);

// Address: 0x000B6ABF
#define SURFACE_CONFIG_REGISTRY_SLOT_COUNT 512

// Address: 0x000B6ABF
#define SURFACE_CONFIG_SEARCH_SPEC_SIZE 128

// Address: 0x001A6DFE
extern char **ppSurfaceConfigRegistry1A6DFE;

// Address: 0x000B6CD9
int FindConfigFileTextureNumber(char *strFileName);

// Address: 0x000B6C62
void FreeSurfaceConfigRegistry();

// Address: 0x000B6ABF
char *BuildSurfaceConfigRegistry(char *strDirectory);

#ifdef __cplusplus
}
#endif

#endif
