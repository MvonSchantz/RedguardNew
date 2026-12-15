#ifndef FLAGS_H
#define FLAGS_H

#ifdef __cplusplus
extern "C" {
#endif


#define FLAG_TYPE_BOOL 0
#define FLAG_TYPE_FLIPFLOP 1
#define FLAG_TYPE_COUNTER 2
#define FLAG_TYPE_NUMBER 3

// Address: 0x00043230
int OpenFlagSystem(char *strFileName);

// Address: 0x00043441
void CloseFlagSystem(void);

// Address: 0x0004349C
void SetFlagEntry(int iIndex, int iType, int iValue);

#define FLAG_TYPE_MASK 7
#define FLAG_SET_MARKER 0x10

// Address: 0x000434E5
int SetFlag(int iIndex);

// Address: 0x000436B5
int TestFlag(int iIndex);

// Address: 0x0004377F
void ResetFlag(int iIndex);

#define FLAG_EQUATE_COUNT 500

// Address: 0x001DED70
#pragma pack(push, 1)
typedef struct FlagEquate
{
    char * strName;  // 0x00
    int iValue;  // 0x04
} FlagEquate;
#pragma pack(pop)

RECORD_SIZE_CHECK(FlagEquateSizeCheck, FlagEquate, 8, 12);

// Address: 0x001DED70
extern FlagEquate rgFlagEquate1DED70[FLAG_EQUATE_COUNT];

// Address: 0x001A38E0
extern int bFlagEquateTableOpen1A38E0;

// Address: 0x001A38F0
extern int dwFlagEquateCount1A38F0;

// Address: 0x000439A9
int CloseFlagEquateTable(void);

// Address: 0x000437AF
void ReadFlagEquates(char *strFileName);

// Address: 0x00043A3B
char *ReadAutoFlagEquates(char *strLine);

// Address: 0x00043C46
int EvaluateEquateValue(char *strValue);

#pragma pack(push, 1)
typedef struct FlagSystemState1A38E4
{
    int * rgpiNames;  // 0x00
    unsigned char * rgbTypes;  // 0x04
    int iCount;  // 0x08
} FlagSystemState1A38E4;
#pragma pack(pop)

RECORD_SIZE_CHECK(FlagSystemStateSizeCheck, FlagSystemState1A38E4, 12, 20);

// Address: 0x001A38E4
extern FlagSystemState1A38E4 recFlagSystemState1A38E4;


#ifdef __cplusplus
}
#endif

#endif
