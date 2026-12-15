#ifndef LIGHTOBJ_H
#define LIGHTOBJ_H

#ifdef __cplusplus
extern "C" {
#endif


#include "object.h"

// Address: 0x0008485B
// Address: 0x0008485B
LightBlock *GetLightBlock(ObjectRecord *pvObject);

// Address: 0x0008455D
// Address: 0x0008455D
intptr_t Light(ObjectRecord *pvObject, int16_t wRadius, int16_t wIntensity);

// Address: 0x000845C5
// Address: 0x000845C5
intptr_t LightRadius(ObjectRecord *pvObject, int16_t wRadius);

// Address: 0x0008461B
// Address: 0x0008461B
intptr_t LightIntensity(ObjectRecord *pvObject, int16_t wIntensity);

// Address: 0x00084671
// Address: 0x00084671
intptr_t LightOff(ObjectRecord *pvObject);

// Address: 0x000846CE
// Address: 0x000846CE
intptr_t LightOffset(ObjectRecord *pvObject, int16_t wOffsetX, int16_t wOffsetY, int16_t wOffsetZ);

// Address: 0x0008471E
// Address: 0x0008471E
intptr_t LightFlicker(ObjectRecord *pvObject, int16_t wFlickerAmount, int16_t wFlickerInterval);

// Address: 0x0008476C
// Address: 0x0008476C
intptr_t FlickerLight(ObjectRecord *pvObject, int16_t wFlickerAmount);

// Address: 0x0008479D
// Address: 0x0008479D
intptr_t LightFlickerOff(ObjectRecord *pvObject);

// Address: 0x000847D5
// Address: 0x000847D5
intptr_t LightSize(ObjectRecord *pvObject, int16_t wSizeAmount, int16_t wSizeInterval);

// Address: 0x00084823
// Address: 0x00084823
intptr_t LightSizeOff(ObjectRecord *pvObject);

// Address: 0x00084314
// Address: 0x00084314
void UpdateLightAnimation(ObjectRecord *pvObject);

// Address: 0x0008446F
void DrawCodeRecordLight8446F(struct ObjectRecord *pvObject);

#ifdef __cplusplus
}
#endif

#endif
