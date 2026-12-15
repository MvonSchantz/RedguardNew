#ifndef EXTRA_H
#define EXTRA_H

#ifdef __cplusplus
extern "C" {
#endif


// Address: 0x000B4D33
intptr_t offset(struct ObjectRecord *pvObject, int iOffsetX, int iOffsetY, int iOffsetZ);

// Address: 0x000B4F62
void unoffset(struct ObjectRecord *pvObject);

#ifdef __cplusplus
}
#endif

#endif
