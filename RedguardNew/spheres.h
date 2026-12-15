#ifndef SPHERES_H
#define SPHERES_H

#include "redguard.h"

#ifdef __cplusplus
extern "C" {
#endif


struct ObjectRecord;
struct RopeRecord;

#define SPHERE_LIST_MAX 128

// Address: 0x001A4E8E
extern int iGateIndex;

// Address: 0x001A4E66
extern int iSphereListCount1A4E66;

// Address: 0x001F0598
extern int iDragonBreathFireballDelay1F0598;

#define DRAGON_BREATH_FLAME_RANDOM_LIMIT_BASE 4096

#define DRAGON_BREATH_FIREBALL_MIN_DISTANCE 102400

#define DRAGON_BREATH_FIREBALL_DELAY_LIMIT 32
#define DRAGON_BREATH_FIREBALL_DELAY_BASE 12

#pragma pack(push, 1)
typedef struct SphereListEntry
{
    struct SphereListEntry *pNext;  // 0x00
    unsigned char bSolid;  // 0x04
    IntPoint recPosition;  // 0x05
    int iRadius;  // 0x11
} SphereListEntry;
#pragma pack(pop)
RECORD_SIZE_CHECK(SphereListEntrySizeCheck, SphereListEntry, 21, 25);

// Address: 0x00077E3E
SphereListEntry *BuildObjectSphereList(struct ObjectRecord *pvObject, int iListNumber);

// Address: 0x000782A5
SphereListEntry *BuildRopeGateSphereList(struct RopeRecord *pvRope, int iListNumber);

// Address: 0x00078AC7
int TestSpherePairForClearGate(SphereListEntry *pvObjectSphereList, int iSphereIndex,
    SphereListEntry *pvRopeGateSphereList, int iGateSlot);

// Address: 0x00078B68
int TestSphereAgainstSegment(SphereListEntry *pvObjectSphereList, int iSphereIndex,
    IntPoint *precPointStart, IntPoint *precPointEnd);

// Address: 0x00078E3C
int TestObjectSphereListAgainstSegment(struct ObjectRecord *pvObject, IntPoint *precPointStart,
    IntPoint *precPointEnd);

// Address: 0x00078D15
int TestSphereListsForClearGate(SphereListEntry *pvObjectSphereList, int iObjectSphereCount,
    SphereListEntry *pvRopeGateSphereList, int iRopeGateCount);

// Address: 0x00078C80
int RopeGateIsClear(struct ObjectRecord *pvObject, struct RopeRecord *pvRope);

// Address: 0x0007918D
int ClearSpheres7918D();

// Address: 0x00077B21
intptr_t dragonbreathtask(struct ObjectRecord *pvObject);

#ifdef __cplusplus
}
#endif

#endif
