#ifndef REDGUARD_H
#define REDGUARD_H

#ifdef __cplusplus
extern "C" {
#endif


#include <stddef.h>
#include <stdint.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "rgport.h"




#define WATCOM_POINTER(fieldType, fieldName) \
    union \
    { \
        uintptr_t u; \
        fieldType p; \
    } fieldName

#define RECORD_SIZE(iOriginalSize, iExpandedSize) \
    ((iOriginalSize) + ((int)sizeof(void *) - 4) * (((iExpandedSize) - (iOriginalSize)) / 4))

#if defined(__cplusplus)
#define RECORD_SIZE_CHECK(checkName, recordType, iOriginalSize, iExpandedSize) \
    static_assert(sizeof(recordType) == (iOriginalSize) + ((int)sizeof(void *) - 4) * (((iExpandedSize) - (iOriginalSize)) / 4), \
                  "recovered record size does not match the original layout and the pointer count")
#else
#define RECORD_SIZE_CHECK(checkName, recordType, iOriginalSize, iExpandedSize) \
    typedef char checkName[(sizeof(recordType) == (iOriginalSize) + ((int)sizeof(void *) - 4) * (((iExpandedSize) - (iOriginalSize)) / 4)) * 2]
#endif

typedef struct FloatPoint
{
    float fltX;
    float fltY;
    float fltZ;
} FloatPoint;
RECORD_SIZE_CHECK(FloatPointSizeCheck, FloatPoint, 12, 12);

typedef struct IntPoint
{
    int iX;
    int iY;
    int iZ;
} IntPoint;
RECORD_SIZE_CHECK(IntPointSizeCheck, IntPoint, 12, 12);

typedef struct ShortPoint
{
    int16_t wX;
    int16_t wY;
    int16_t wZ;
} ShortPoint;
RECORD_SIZE_CHECK(ShortPointSizeCheck, ShortPoint, 6, 6);

typedef struct SignedBytePoint
{
    signed char bX;
    signed char bY;
    signed char bZ;
} SignedBytePoint;
RECORD_SIZE_CHECK(SignedBytePointSizeCheck, SignedBytePoint, 3, 3);

typedef struct UnsignedBytePoint
{
    unsigned char bX;
    unsigned char bY;
    unsigned char bZ;
} UnsignedBytePoint;
RECORD_SIZE_CHECK(UnsignedBytePointSizeCheck, UnsignedBytePoint, 3, 3);

typedef struct FloatPointXZ
{
    float fltX;
    float fltZ;
} FloatPointXZ;
RECORD_SIZE_CHECK(FloatPointXZSizeCheck, FloatPointXZ, 8, 8);

typedef struct IntPointXZ
{
    int iX;
    int iZ;
} IntPointXZ;
RECORD_SIZE_CHECK(IntPointXZSizeCheck, IntPointXZ, 8, 8);

typedef struct FloatPointZX
{
    float fltZ;
    float fltX;
} FloatPointZX;
RECORD_SIZE_CHECK(FloatPointZXSizeCheck, FloatPointZX, 8, 8);

typedef struct IntPointZX
{
    int iZ;
    int iX;
} IntPointZX;
RECORD_SIZE_CHECK(IntPointZXSizeCheck, IntPointZX, 8, 8);

typedef struct IntPointYZ
{
    int iY;
    int iZ;
} IntPointYZ;
RECORD_SIZE_CHECK(IntPointYZSizeCheck, IntPointYZ, 8, 8);

typedef struct FloatPointXY
{
    float fltX;
    float fltY;
} FloatPointXY;
RECORD_SIZE_CHECK(FloatPointXYSizeCheck, FloatPointXY, 8, 8);

typedef struct IntPointXY
{
    int iX;
    int iY;
} IntPointXY;
RECORD_SIZE_CHECK(IntPointXYSizeCheck, IntPointXY, 8, 8);

typedef struct ShortPointXY
{
    int16_t wX;
    int16_t wY;
} ShortPointXY;
RECORD_SIZE_CHECK(ShortPointXYSizeCheck, ShortPointXY, 4, 4);

typedef struct UnsignedWordPointXY
{
    uint16_t wX;
    uint16_t wY;
} UnsignedWordPointXY;
RECORD_SIZE_CHECK(UnsignedWordPointXYSizeCheck, UnsignedWordPointXY, 4, 4);

typedef struct FloatPointUV
{
    float fltU;
    float fltV;
} FloatPointUV;
RECORD_SIZE_CHECK(FloatPointUVSizeCheck, FloatPointUV, 8, 8);

typedef struct ShortPointUV
{
    int16_t wU;
    int16_t wV;
} ShortPointUV;
RECORD_SIZE_CHECK(ShortPointUVSizeCheck, ShortPointUV, 4, 4);

typedef struct FloatPointUVW
{
    float fltU;
    float fltV;
    float fltW;
} FloatPointUVW;
RECORD_SIZE_CHECK(FloatPointUVWSizeCheck, FloatPointUVW, 12, 12);

typedef struct IntPointYX
{
    int iY;
    int iX;
} IntPointYX;
RECORD_SIZE_CHECK(IntPointYXSizeCheck, IntPointYX, 8, 8);

typedef struct IntPointZXY
{
    int iZ;
    int iX;
    int iY;
} IntPointZXY;
RECORD_SIZE_CHECK(IntPointZXYSizeCheck, IntPointZXY, 12, 12);

typedef struct IntPointZYX
{
    int iZ;
    int iY;
    int iX;
} IntPointZYX;
RECORD_SIZE_CHECK(IntPointZYXSizeCheck, IntPointZYX, 12, 12);

typedef struct DoublePoint
{
    double fltX;
    double fltY;
    double fltZ;
} DoublePoint;
RECORD_SIZE_CHECK(DoublePointSizeCheck, DoublePoint, 24, 24);

typedef struct DoublePointXZ
{
    double fltX;
    double fltZ;
} DoublePointXZ;
RECORD_SIZE_CHECK(DoublePointXZSizeCheck, DoublePointXZ, 16, 16);

typedef struct FloatColor
{
    float fltRed;
    float fltGreen;
    float fltBlue;
} FloatColor;
RECORD_SIZE_CHECK(FloatColorSizeCheck, FloatColor, 12, 12);

typedef struct IntColor
{
    int iRed;
    int iGreen;
    int iBlue;
} IntColor;
RECORD_SIZE_CHECK(IntColorSizeCheck, IntColor, 12, 12);

#pragma pack(push, 1)
typedef struct IntColorAlpha
{
    int iRed;
    int iGreen;
    int iBlue;
    int16_t wAlpha;
} IntColorAlpha;
#pragma pack(pop)
RECORD_SIZE_CHECK(IntColorAlphaSizeCheck, IntColorAlpha, 14, 14);

typedef struct ByteColor
{
    unsigned char bRed;
    unsigned char bGreen;
    unsigned char bBlue;
} ByteColor;
RECORD_SIZE_CHECK(ByteColorSizeCheck, ByteColor, 3, 3);

typedef struct WordColor
{
    int16_t wRed;
    int16_t wGreen;
    int16_t wBlue;
} WordColor;
RECORD_SIZE_CHECK(WordColorSizeCheck, WordColor, 6, 6);

typedef struct WordColorRGBA
{
    int16_t wRed;
    int16_t wGreen;
    int16_t wBlue;
    int16_t wAlpha;
} WordColorRGBA;
RECORD_SIZE_CHECK(WordColorRGBASizeCheck, WordColorRGBA, 8, 8);

#ifndef TRUE
#define TRUE 1
#endif

#ifndef FALSE
#define FALSE 0
#endif

// Address: 0x00022B66
int SysExit(int iErrorNo);

// Address: 0x00022EE6
void ReportErrorAndExit(int iErrorCode, const char *strOriginalSourceCodeFile, int iLineNumber);

#ifdef __cplusplus
}
#endif

#endif
