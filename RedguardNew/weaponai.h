#ifndef WEAPONAI_H
#define WEAPONAI_H

#include "object.h"

#ifdef __cplusplus
extern "C" {
#endif


// Address: 0x000B4B21
int HasPositionBlock(ObjectRecord *pvObject);

// Address: 0x000B4B6A
int SetAnimationPositionFromPositionBlock(ObjectRecord *pvObject);

// Address: 0x000B505D
void EnsureObjectPositionBlock(ObjectRecord *pvObject);

// Address: 0x000B50B8
void RestorePositionBlockScriptRunState(ObjectRecord *pvObject);

// Address: 0x000B5138
void SavePositionBlockScriptRunState(ObjectRecord *pvObject);

// Address: 0x000B51BF
void ClearPositionBlockScriptRunState(ObjectRecord *pvObject);

#ifdef __cplusplus
}
#endif

#endif
