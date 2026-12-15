#ifndef FXLIGHTS_H
#define FXLIGHTS_H

#ifdef __cplusplus
extern "C" {
#endif


#include "redguard.h"

#pragma pack(push, 1)
typedef struct IncompleteLightRecord
{
    struct IncompleteLightRecord *pvNextRecord;  // 0x00
    intptr_t ptrLastChain;  // 0x04
    IntPoint recPosition;  // 0x08
    int16_t wRadius;  // 0x14, 0x1900
    int16_t wIntensity;  // 0x16
    WordColor recColor;  // 0x18
} IncompleteLightRecord;
#pragma pack(pop)

RECORD_SIZE_CHECK(IncompleteLightRecordSizeCheck, IncompleteLightRecord, 0x1E, 38);

// Address: 0x002009F8
extern IncompleteLightRecord recEffectDrawLight2009F8;

// Address: 0x000BB039
int PushLightRecord(IncompleteLightRecord *pvLightRecord, int iMode);

// Address: 0x000B7640
void LightSystemB7640();

// Address: 0x000B8FE5
void LoadLightFileFromWorldNumber(int iWorldNumber);

#ifdef __cplusplus
}
#endif

#endif

