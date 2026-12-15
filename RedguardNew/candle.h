#ifndef CANDLE_H
#define CANDLE_H

#ifdef __cplusplus
extern "C" {
#endif



// Address: 0x001A4DC1
typedef struct SystemCandlePosition1A4DC1
{
    int iXco;  // 0x00
    int iYco;  // 0x04
} SystemCandlePosition1A4DC1;

extern SystemCandlePosition1A4DC1 recSystemCandlePosition1A4DC1;


// Address: 0x001A4DAD
extern struct BitmapEntry *pBitmapEntryCandle1A4DAD;

// Address: 0x001A4DB1
extern int bCandleOpen1A4DB1;

// Address: 0x001A4DB5
extern int iCandleLevel1A4DB5;

// Address: 0x001A4DB9
extern int iCandleLevelFrame1A4DB9;

// Address: 0x0006745F
int OpenCandleSystem(char *strFileName);

// Address: 0x000674E5
void CloseCandleSystem(void);

// Address: 0x0006785A
int CycleCandleModeKey();

// Address: 0x0006755C
void CandleSystemFrame6755C();

// Address: 0x000677E8
void CandleFrame677E8();

#ifdef __cplusplus
}
#endif

#endif

