#ifndef COLLIDE2_H
#define COLLIDE2_H

#include "object.h"

#ifdef __cplusplus
extern "C" {
#endif


// Address: 0x001A4D47
typedef struct Collide2MeasureState1A4D47
{
    // 0x00
    int iLandMark;
    // 0x04
    // 0x1B2
    int iSlideMark;
    // 0x08
    int iMeasureGuard;
} Collide2MeasureState1A4D47;

extern Collide2MeasureState1A4D47 recCollide2MeasureState1A4D47;

extern int iUnknown1A4D17;
extern int iUnknown1A4D1B;

// Address: 0x00065096
void MarkSurfaceSlopeUnder(ObjectRecord *pvObject);

// Address: 0x00062021
void CollideUnder(ObjectRecord *pvObject);


// Address: 0x00062AE5
void MeasureObjectSlide(ObjectRecord *pvObject);

// Address: 0x00062E0C
int MeasureObjectJumpState(ObjectRecord *pvObject);

// Address: 0x000631D9
void PolyPushCharacter(ObjectRecord *pvObject);

// Address: 0x0006610E
void PushCharacterOutOfGeometry(ObjectRecord *pvObject, int iSphereSize);

#ifdef __cplusplus
}
#endif

#endif
