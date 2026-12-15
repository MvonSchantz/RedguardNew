#ifndef RAIN_H
#define RAIN_H

#ifdef __cplusplus
extern "C" {
#endif


struct ResourceSubBlock;

#pragma pack(push, 1)
typedef struct RainDropRecord
{
    int bActive;  // 0x00
    IntPoint recPosition;  // 0x04
    int iVelocity;  // 0x10
    float rgfltMatrix[9];  // 0x14
} RainDropRecord;
#pragma pack(pop)
RECORD_SIZE_CHECK(RainDropRecordSizeCheck, RainDropRecord, 56, 56);

// Address: 0x001A6FAB
extern RainDropRecord *pvRainDropArray1A6FAB;

// Address: 0x001A6FAF
extern int bRainSystemOpen1A6FAF;

// Address: 0x00200CB4
extern int iRainDropCount200CB4;

// Address: 0x00200CA8
extern int iRainSpawnedCount200CA8;

// Address: 0x001A6FBF
extern int iRainDelay1A6FBF;

// Address: 0x00200CA0
extern int iRainUnknown200CA0;

// Address: 0x00200CA4
extern struct ResourceSubBlock *pvRainDropSubBlock200CA4;

extern int iRainStartPlaneSHL8200CAC;
extern int iRainEndPlaneSHL8200CB0;

// Address: 0x000BF5FB
void OpenRainSystem(int iRainDrops, int iRainStart, int iRainEnd);

// Address: 0x000BF6A4
void CloseRainSystem(void);

// Address: 0x000BF6FD
void FillRainSystemDrops();

// Address: 0x000BF928
void RainSystemFrame();

// Address: 0x000BFADD
int IsRainDropInRainSphere(RainDropRecord *pvRainDrop);

// Address: 0x000BF84C
void DrawRainDrops();

#ifdef __cplusplus
}
#endif

#endif

