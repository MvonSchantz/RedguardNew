#ifndef PIPES_H
#define PIPES_H

#ifdef __cplusplus
extern "C" {
#endif


#define PIPE_OBJECT_COUNT 64

struct ObjectRecord;

// Address: 0x001A5ABC
extern int iPipeObjectCount1A5ABC;

// Address: 0x001F3138
extern struct ObjectRecord *rgpvPipeObjectList1F3138[PIPE_OBJECT_COUNT];

// Address: 0x000868A0
struct ObjectRecord **pipemygroup(struct ObjectRecord *pvObject);

// Address: 0x00086963
struct ObjectRecord **pipegroup(struct ObjectRecord *pvObject, int iGroup);

// Address: 0x00086A16
struct ObjectRecord **pipeuser(struct ObjectRecord *pvObject, int iUserGroup);

// Address: 0x00086AC9
struct ObjectRecord **pipeslaves(struct ObjectRecord *pvObject);

// Address: 0x00086B3D
void AppendFamilyObjectsToPipeList(struct ObjectRecord *pvObject);

// Address: 0x00086CA9
struct ObjectRecord **pipemasters(struct ObjectRecord *pvObject);

// Address: 0x00086D62
struct ObjectRecord **pipearoundme(struct ObjectRecord *pvObject, int iDistance);

// Address: 0x00086E33
struct ObjectRecord **pipearoundpos(struct ObjectRecord *pvObject, int iX, int iY, int iZ, int iDistance);

// Address: 0x00086EE9
struct ObjectRecord **pipehidden(struct ObjectRecord *pvObject);

#ifdef __cplusplus
}
#endif

#endif
