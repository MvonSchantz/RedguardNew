#ifndef TABLES_H
#define TABLES_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif


#define SIN_TABLE_SIZE 2048

#define SIN_ANGLE_COUNT (SIN_TABLE_SIZE / 2)

#define ATAN_TABLE_SIZE 1025

#define ATAN_SLOPE_COUNT 513

#define DIVIDE_TABLE_SIZE 4096

// Address: 0x001B064C
extern int32_t rgaiDivideTable[DIVIDE_TABLE_SIZE];

// Address: 0x001B464C
extern int32_t rgaiSinTable[SIN_TABLE_SIZE];

// Address: 0x001B664C
extern int32_t rgaiSinTableShifted[SIN_TABLE_SIZE];

// Address: 0x001B864C
extern int32_t rgaiAtanTable[ATAN_TABLE_SIZE];

// Address: 0x0002B133
void GenerateTables();

// Address: 0x0002B0D6
void GenerateDivideTable();

#ifdef __cplusplus
}
#endif

#endif
