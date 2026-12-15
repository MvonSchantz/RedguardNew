#ifndef FLATOBJ_H
#define FLATOBJ_H

#ifdef __cplusplus
extern "C" {
#endif


#include "object.h"

// Address: 0x00085339
// Address: 0x00085339
FlatBlock *GetFlatBlock(ObjectRecord *pvObject);

// Address: 0x00085151
// Address: 0x00085151
intptr_t flat(ObjectRecord *pvObject, int16_t wTextureBits);

// Address: 0x000851C4
// Address: 0x000851C4
intptr_t FlatLikeStatic(ObjectRecord *pvObject, int16_t wTextureBits);

// Address: 0x00085232
// Address: 0x00085232
intptr_t FlatOff(ObjectRecord *pvObject);

// Address: 0x00085283
// Address: 0x00085283
intptr_t FlatOffset(ObjectRecord *pvObject, int16_t wOffsetX, int16_t wOffsetZ, int16_t wOffsetY);

// Address: 0x000852DA
// Address: 0x000852DA
intptr_t FlatStop(ObjectRecord *pvObject);

// Address: 0x00084F59
// Address: 0x00084F59
void UpdateFlatAnimation(ObjectRecord *pvObject);

#ifdef __cplusplus
}
#endif

#endif
