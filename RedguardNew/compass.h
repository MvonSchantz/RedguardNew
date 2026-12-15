#ifndef COMPASS_H
#define COMPASS_H

#include "system.h"

#ifdef __cplusplus
extern "C" {
#endif



// Address: 0x001A4D8A
typedef struct SystemCompassPosition1A4D8A
{
    int iXco;  // 0x00
    int iYco;  // 0x04
} SystemCompassPosition1A4D8A;

extern SystemCompassPosition1A4D8A recSystemCompassPosition1A4D8A;


// Address: 0x001A4D82
extern BitmapEntry *pvCompassChain1A4D82;

// Address: 0x001A4D86
extern int bCompassSystemOpen1A4D86;

// Address: 0x0006733B
void CloseCompassSystem(void);

// Address: 0x00067300
struct BitmapEntry *OpenCompassSystem(char *strFileName);

// Address: 0x00067377
void CompassSystem();

#ifdef __cplusplus
}
#endif

#endif

