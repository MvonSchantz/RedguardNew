#ifndef OBJ_BLD_H
#define OBJ_BLD_H

#ifdef __cplusplus
extern "C" {
#endif


#include "obj_fman.h"

// Address: 0x000F0E6A
struct FmanBuildRecord *BuildFmanFrame(int iHandle, int iFrame);

// Address: 0x000F0F7F
struct FmanBuildRecord *BuildFmanFrameRecord(struct Fman3DStr *pObject, int iFrame);

// Address: 0x000F10A2
FmanVertex *BuildFmanFrameVertices(struct Fman3DStr *pObject, int iFrame);

// Address: 0x000F1370
FmanNormal *BuildFmanFrameNormals(struct Fman3DStr *pObject, int iFrame);

// Address: 0x000F0D81
struct FmanBuildEntry *CreateFmanBuildList(int iArrayLength);

// Address: 0x000F153F
FmanVertex *GetFmanFrameVertex(int iHandle, int iFrame, int iVertex);

#ifdef __cplusplus
}
#endif

#endif
