
#include "redguard.h"
#include "3dfx.h"
#include "credits.h"
#include "map.h"

// Address: 0x001A6F41
MapLightRecord *pvRtxLightRecord1A6F41;

// Address: 0x001A6E75
int iRtxLightMoveStep1A6E75 = 1;

// Address: 0x001A6E79
int iRtxLightEditStep1A6E79 = 1;

// Address: 0x001A6F45
unsigned char bRtxLightRadiusLive1A6F45 = 1;

// Address: 0x001A6F46
int iRtxLightDepthFlag1A6F46 = THREEDFX_FILL_FLAG_DEPTH_ALWAYS;

// Address: 0x001A6F4A
int iRtxLightRadiusSave1A6F4A;

// Address: 0x001A6F4E
int iTorchLightTextureIndex1A6F4E;
