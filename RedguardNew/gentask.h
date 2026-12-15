#ifndef GENTASK_H
#define GENTASK_H

#include "object.h"

#ifdef __cplusplus
extern "C" {
#endif


// Address: 0x001A391E
extern int16_t perhaps_wPlayerLoadFlag1A391E;

// Address: 0x001A4DC9
extern struct BitmapEntry *pBitmapEntryGameBitmapChain1A4DC9;

// Address: 0x001A4DCD
extern struct BitmapEntry *pBitmapEntryGameBitmapFrame1A4DCD;

// Address: 0x001A4DD1
extern struct BitmapEntry *pBitmapEntryGameBitmapFrame21A4DD1;

// Address: 0x0004A46B
intptr_t viewgxa(struct ObjectRecord *pvObject, char *strFileName, int iFrame, int iFrames);

// Address: 0x0004A554
intptr_t animategxa(struct ObjectRecord *pvObject, char *strFileName, int iFrame, int iFrameDelay, int iFrames);

// Address: 0x0004A6C3
intptr_t playeronscape(struct ObjectRecord *pvObject);

// Address: 0x0004A6F9
intptr_t mainloopexit(struct ObjectRecord *pvObject, int iExitState);

// Address: 0x0004A7C0
intptr_t playeroffset(struct ObjectRecord *pvObject, int iOffsetX, int iOffsetY, int iOffsetZ);

// Address: 0x0004A843
intptr_t playeroffsettask(struct ObjectRecord *pvObject, int iOffsetX, int iOffsetY, int iOffsetZ);

// Address: 0x0004A9D5
int *GetMapPositionBlock(ObjectRecord *pvObject);

// Address: 0x0004AA30
int *GetMapTargetPositionBlock(ObjectRecord *pvObject);

// Address: 0x0004AAE9
intptr_t showbitmap(struct ObjectRecord *pvObject, int iLayer, int iFrame);

// Address: 0x0004ACCB
int SelectGameBitmapFrameSlot();

// Address: 0x0004AD4A
intptr_t unshowbitmap(struct ObjectRecord *pvObject, int iLayer);

// Address: 0x00045038
intptr_t playerdistance(struct ObjectRecord *pvObject);

// Address: 0x000451C5
intptr_t acurateplayerdistance(struct ObjectRecord *pvObject);

// Address: 0x0004530A
intptr_t playerfacing(struct ObjectRecord *pvObject, short iAngle, int iTolerance);

// Address: 0x00045378
intptr_t playerarc(struct ObjectRecord *pvObject, short iAngle, int iTolerance);

// Address: 0x00045473
intptr_t playerlooking(struct ObjectRecord *pvObject, int iTolerance);

// Address: 0x0004550D
intptr_t playertilt(struct ObjectRecord *pvObject, int iAngle, int iSpeed, int iFrameDivide);

// Address: 0x000457E6
intptr_t playertiltrevx(struct ObjectRecord *pvObject, short iAngle, int iSpeed, int iFrameDivide);

// Address: 0x00045AB3
intptr_t playerarctan(struct ObjectRecord *pvObject);

// Address: 0x00046867
intptr_t resurrect(struct ObjectRecord *pvObject);

// Address: 0x0004B265
intptr_t inrectangle(struct ObjectRecord *pvObject, int iRectX1, int iRectZ1, int iRectX2, int iRectZ2);

// Address: 0x0004B306
intptr_t incircle(struct ObjectRecord *pvObject, int iCenterX, int iCenterZ, int iRadius);

// Address: 0x0004B3EA
struct ObjectRecord *loadstatic(struct ObjectRecord *pvObject, char *strName);

// Address: 0x0004B422
struct ObjectRecord *unloadstatic(struct ObjectRecord *pvObject);

// Address: 0x000468F1
intptr_t movetolocation(struct ObjectRecord *pvObject, int iLocation, int iFrames);

// Address: 0x00046A6E
intptr_t wandertolocation(struct ObjectRecord *pvObject, int iLocation, int iFrames);

// Address: 0x00046C18
intptr_t movetomarker(struct ObjectRecord *pvObject, int iMarker, int iFrames);

// Address: 0x00049C06
intptr_t moveaboveme(struct ObjectRecord *pvTargetObject, int iOffsetX, int iOffsetY, int iOffsetZ, int iAngle);

// Address: 0x00049D4F
intptr_t moveplayeraboveme(struct ObjectRecord *pvObject, int iOffsetX, int iOffsetY, int iOffsetZ, int iAngle);

// Address: 0x0004B138
intptr_t pointat(struct ObjectRecord *pvObject);

// Address: 0x0004B452
intptr_t collideplayerweapon(struct ObjectRecord *pvObject, int iOffsetX, int iOffsetY, int iOffsetZ, int iRadius);

#ifdef __cplusplus
}
#endif

#endif
// Address: 0x0004AC22
struct BitmapEntry *GetGameBitmap4AC22();

