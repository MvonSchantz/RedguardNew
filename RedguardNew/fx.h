#ifndef FX_H
#define FX_H

#ifdef __cplusplus
extern "C" {
#endif


#include "object.h"
#include "effects.h"

// Address: 0x000BB949
EffectRecord *AddFlatEffect(ObjectRecord *pvObject, int iPositionX, int iPositionY, int iPositionZ,
                            int iPositionJitter, int iFlatColor, int iAnimationSpeed);

// Address: 0x000B84B5
void DrawFlatEffect(EffectRecord *pvRecord, int iFlatScale);

// Address: 0x000BAA26
void Pre_Light_Entire_World();

// Address: 0x000BAE37
void Close_PreLight_List();

// Address: 0x000BBBDA
intptr_t FlatAnimate(ObjectRecord *pvObject, int16_t wTextureBits, unsigned char bAnimationLoopFlag, unsigned char bAnimationSpeed);

// Address: 0x000BBCDC
intptr_t FlatSetTexture(ObjectRecord *pvObject, int iTextureNumber, int iUnused, int iSubNumber);

// Address: 0x000BBF0C
int ReadWorldSurfaceCellAtPoint(int iPositionX, int iPositionZ);

// Address: 0x000BBF62
int ReadWorldSurfaceCellAtPointInWater(int iPositionX, int iPositionZ);

// Address: 0x00200714
extern int iPreLightListCount200714;

// Address: 0x0020071C
extern void **pvPreLightList20071C;

extern int iUnknown1A6E6D;

extern int iUnknown1A6E71;

// Address: 0x000BC8BB
void DrawObjectFlatBC8BB(struct ObjectRecord *pvObject);

// Address: 0x000C6986
intptr_t fxphase(ObjectRecord *pvObject, int iColorStartRed, int iColorStartGreen, int iColorStartBlue,
            int iColorEndRed, int iColorEndGreen, int iColorEndBlue, int iFrames);

// Address: 0x000C6B8B
intptr_t fxflickeronoff(ObjectRecord *pvObject, int iRandomLimit);

// Address: 0x000C6BEA
intptr_t fxflickerdim(ObjectRecord *pvObject, int iDropAmount);

// Address: 0x000C6CA8
intptr_t fxlightsize(ObjectRecord *pvObject, int16_t wSizeAmount, int16_t wSizeInterval);

#ifdef __cplusplus
}
#endif

#endif
