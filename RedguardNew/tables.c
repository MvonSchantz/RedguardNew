
#include "redguard.h"
#include "tables.h"

#include <math.h>

// Address: 0x001B064C
int32_t rgaiDivideTable[DIVIDE_TABLE_SIZE];

// Address: 0x001B464C
int32_t rgaiSinTable[SIN_TABLE_SIZE];

// Address: 0x001B664C
int32_t rgaiSinTableShifted[SIN_TABLE_SIZE];

// Address: 0x001B864C
int32_t rgaiAtanTable[ATAN_TABLE_SIZE];

// Address: 0x0002B133
void GenerateTables()
{
    LOG_INCOMPLETE_FUNCTION()

    int iAngle;
    int iSlope;

    for (iAngle = 0; iAngle < SIN_ANGLE_COUNT; iAngle++)
    {
        rgaiSinTable[iAngle] = (int32_t)(sin((double)iAngle * 3.141592654 * 0.0009765625) * 65536.0);
        rgaiSinTable[(SIN_TABLE_SIZE - iAngle) & (SIN_TABLE_SIZE - 1)] = -rgaiSinTable[iAngle];
        rgaiSinTableShifted[iAngle] = rgaiSinTable[iAngle] >> 8;
    }

    for (iSlope = 0; iSlope < ATAN_SLOPE_COUNT; iSlope++)
    {
        rgaiAtanTable[iSlope] = (int32_t)(atan((double)iSlope * 0.001953125) * 65536.0 / 3.141592654);
        rgaiAtanTable[iSlope] >>= 6;
    }
}

// Address: 0x0002B0D6
void GenerateDivideTable()
{
    LOG_INCOMPLETE_FUNCTION()

    int iDivisor;

    rgaiDivideTable[0] = 0;

    for (iDivisor = 1; iDivisor < DIVIDE_TABLE_SIZE; iDivisor++)
    {
        rgaiDivideTable[iDivisor] = (int32_t)(0x8000u / (uint32_t)iDivisor);
    }

    rgaiDivideTable[128] = 256;
}
