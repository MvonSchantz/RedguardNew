#ifndef OBJMAN3D_H
#define OBJMAN3D_H

#ifdef __cplusplus
extern "C" {
#endif


#include "redguard.h"

// Address: 0x0005231E
int Open3DManager(int iMaxObjects, int iHeapBytes, int iBufferBytes);

// Address: 0x000539E6
int GetFileSizeByName(char *strFileName);

// Address: 0x000B9AA5
int Set3DManagerFlags(int iBits, int bSet);

// Address: 0x000B9A83
int Get3DManager1A6ECB_B9A83();

// Address: 0x000B9AE7
int Get3DManager1A6ECB_B9AE7();

// Address: 0x001A3FA7
typedef struct ThreeDManagerSettings1A3FA7
{
    int iBufferKBytes;  // 0x00
    int iHeapKBytes;  // 0x04
    int iMaxObjects;  // 0x08
    int iCacheLifetime;  // 0x0C
} ThreeDManagerSettings1A3FA7;

extern ThreeDManagerSettings1A3FA7 rec3DManagerSettings1A3FA7;  // Address: 0x001A3FA7
extern int i3DManagerDummyManager;  // Address: 0x001A3FD3
extern char *str3DManagerDummyObjectFile1A3FD7;  // Address: 0x001A3FD7

// Address: 0x001A3FC7
extern IntPoint recZeroPosition1A3FC7;

// Address: 0x000521C2
#pragma pack(push, 1)
typedef struct ObjectInfo
{
    unsigned char iType;  // 0x00
    char *strFileName;  // 0x01
    unsigned char iLock;  // 0x05
    unsigned char iUsed;  // 0x06
    short iUserHandle;  // 0x07
    short iUsedTimer;  // 0x09
    short iInstance;  // 0x0B
    short iParentHandle;  // 0x0D
    short iVirtualTexture;  // 0x0F
    int iFaces;  // 0x11
} ObjectInfo;
#pragma pack(pop)
RECORD_SIZE_CHECK(ObjectInfoSizeCheck, ObjectInfo, 21, 25);

extern int dw3DManager1A6ECB;  // Address: 0x001A6ECB
extern int dw3DManagerFlags1A6ED3;  // Address: 0x001A6ED3
extern int dw3DManagerHeapBytes1E9EE4;  // Address: 0x001E9EE4

// Address: 0x00053E15
int MainLoop();

// Address: 0x001E9F78
extern int iMainLoopFrame1E9F78;

// Address: 0x001A406F
extern int iScreenResolutionB;

// Address: 0x001A4070
extern int rgTestMapWorldList1A4070[27];

extern int dwTestMapListIndex1E9F18;  // Address: 0x001E9F18
extern int dwTestMapTickBase1E9F1C;  // Address: 0x001E9F1C
extern int dwTestMapCountdown1E9F20;  // Address: 0x001E9F20
extern int dwMainloopMenuRequest1E9F30;  // Address: 0x001E9F30
extern int dwMainloopDebugRequest1E9F34;  // Address: 0x001E9F34
extern int dwMainloopInventoryRequest1E9F3C;  // Address: 0x001E9F3C
extern int dwMainloopSavedDisableText1E9F44;  // Address: 0x001E9F44
extern int iFadeValue;  // Address: 0x001E9F58
extern struct BitmapEntry *pvMainloopSplashBitmap1E9F60;  // Address: 0x001E9F60
extern struct BitmapEntry *pvMainloopSplashBitmap21E9F70;  // Address: 0x001E9F70
extern int dwMainloopExitState1E9F7C;  // Address: 0x001E9F7C
extern int bSceneTransition1A419C;  // Address: 0x001A419C
extern int iFrameStepAccumulator1A41A0;  // Address: 0x001A41A0
extern int milliseconds;  // Address: 0x001A41A4
extern int dwFrameLockActive1A41A8;  // Address: 0x001A41A8
extern struct ObjectRecord *pvDebugMonitorObject1A642A;  // Address: 0x001A642A

// Address: 0x000525EE
int Close3DManager(void);

extern int perhaps_bExitFlag1A4067;

// Address: 0x001A406B
extern int iUnknown1A406B;

// Address: 0x001A404B
extern int b3DManagerOpen1A404B;

// Address: 0x001A3FBF
extern int i3DManagerCacheIndex1A3FBF;

// Address: 0x001A3FE7
extern char *strArtPath1A3FE7;

// Address: 0x001A3FE3
extern char *str3DManagerErrorFileName1A3FE3;

// Address: 0x001A3FEB
extern int b3DManagerLoadedUncompressed1A3FEB;

// Address: 0x001A404F
extern int i3DManagerHighestObjectIndex1A404F;

// Address: 0x001E9EE0
extern int b3DManagerObjectNewlyLoaded1E9EE0;



// Address: 0x0005378C
int FlushCachedObjects();

// Address: 0x00053A4A
void MarkObjectInfoHandleUsed(int iHandle);

// Address: 0x0005261C
int ManLoad3dObject(char *strFileName);

// Address: 0x000521C2
int Open3DManagerData(int iMaxObjects);

// Address: 0x00052961
int Man3dLoadVirtual(char *strFileName, int iVirtualTexture, int iFaces);

// Address: 0x00052C9D
void *Man3dBuildFrame(int iObjectIndex, int iFrame);

// Address: 0x00052E85
void AddCacheObject(char *strFileName, int iObjectIndex);

// Address: 0x00052FD5
ObjectInfo *AddCacheVirtualObject(int iParentHandle, int iObjectIndex, int iVirtualTexture, int iFaces);

// Address: 0x000530E7
int GetCacheHandle(int iObjectIndex);

// Address: 0x000534A0
char *Get3DManagerObjectFileName(int iObjectIndex);

// Address: 0x000535A6
int FindCacheObject(char *strFilePath);

// Address: 0x00053B42
int LogObjectErrors(ObjectInfo *pObjectInfo);

// Address: 0x001A3FB7
extern ObjectInfo **ppObjectInfo1A3FB7;

// Address: 0x001A3FBB
extern int b3DManagerNewObjectLock1A3FBB;

// Address: 0x001A3FDB
extern void *pv3DManagerObjectData1A3FDB;

// Address: 0x001A3FDF
extern int i3DManagerLoadedObjects1A3FDF;

// Address: 0x000538CB
void CloseObjectCache();

// Address: 0x0005251A
void Close3DManagerData();

// Address: 0x00055943
int PushConsoleTextState(int iColorIndex);

// Address: 0x001A405F
extern int iScreenShotNumber;

// Address: 0x001A4063
extern int iUnknown1A4063;

// Address: 0x001E9F48
extern int dwMainloopSplash2Y1E9F48;

// Address: 0x001E9F4C
extern int dwMainloopSplash2X1E9F4C;

// Address: 0x001E9F50
extern int dwMainloopSplash1X1E9F50;

// Address: 0x001E9F54
extern int dwGxaFrameX1E9F54;

// Address: 0x001E9F5C
extern int iUnknown1E9F5C;

// Address: 0x0005365E
void Maintain3DManager5365E();

// Address: 0x000B9B09
int DrawObjectAnimationFrame(struct ObjectRecord *pvObject);

#ifdef __cplusplus
}
#endif

#endif

