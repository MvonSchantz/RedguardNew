
#include "redguard.h"
#include "surface.h"

#include "memory.h"

#include "fx.h"

#include "parse.h"

#include "system.h"

#include "object.h"

#include "combat.h"

#include "player.h"

#include "fileio.h"
#include "log.h"

// Address: 0x001A6E0A
int bStandsOnLava1A6E0A;

// Address: 0x001A6E0E
const char *rgstrSurfaceKeyNames1A6E0E[] = {
    "UNKNOWN", "WATER", "DEEPWATER", "SCAPEWATER", "SCAPEDEEPWATER", "LAVA", "SAND",
    "WOOD", "TILE", "SCAPE", "ROCK", "GLOOP", NULL
};

// Address: 0x001FA7B8
int rgiSurfaceShadeIndex1FA7B8[64];

// Address: 0x001A6E46
int16_t *pvSurfaceSoundArray1A6E46;

// Address: 0x001A6E4A
int iSurfaceSoundCount1A6E4A;

// Address: 0x001A6E4E
int iPerhapsSurfaceReadIsPlayer1A6E4E;

// Address: 0x000B61D5
void OpenSurfaceSound()
{
    LOG_INCOMPLETE_FUNCTION()

    char *strSection;
    char *strKey;
    char *strValue;
    char *strToken;
    int16_t *pwSurfaceRow;
    int i;
    int j;
    int k;
    int iSurfaceIndex;
    int bIsHeader;

    CloseSurfaceSound();

    i = 1;
    iSurfaceSoundCount1A6E4A = 1;
    while (rgstrSurfaceKeyNames1A6E0E[i] != NULL)
    {
        iSurfaceSoundCount1A6E4A++;
        i++;
    }

    pvSurfaceSoundArray1A6E46 = (int16_t *)AllocateMemory(iSurfaceSoundCount1A6E4A << 9);
    pwSurfaceRow = pvSurfaceSoundArray1A6E46;
    for (i = 0; i < iSurfaceSoundCount1A6E4A; i++)
    {
        for (j = 0; j < SURFACE_SOUND_ENTRY_COUNT; j++)
        {
            *pwSurfaceRow++ = (int16_t)j;
        }
    }

    if (ParseOpenFile("SURFACE.INI") != NULL)
    {
        for (k = 0; k < iSurfaceSoundCount1A6E4A; k++)
        {
            pwSurfaceRow = &pvSurfaceSoundArray1A6E46[SURFACE_SOUND_ENTRY_COUNT * k];
            for (strSection = ParseFindSection((char *)rgstrSurfaceKeyNames1A6E0E[k]); strSection != NULL;
                 strSection = ParseFindNextSection(strSection, (char *)rgstrSurfaceKeyNames1A6E0E[k]))
            {
                for (bIsHeader = ParseIsSectionHeader(strSection); bIsHeader == FALSE;
                     bIsHeader = ParseIsSectionHeader(strSection))
                {
                    strKey = ParseReadKey(strSection);
                    if (strKey == NULL || strKey[0] == 0 || isdigit((unsigned char)strKey[0]) == FALSE)
                    {
                        dwSourceCodeLineNumber = __LINE__;
                        strcpy(strSourceCodeFile, "surface.c");
                        SysExit(175);
                    }

                    iSurfaceIndex = atoi(strKey);
                    if (iSurfaceIndex >= 0x100)
                    {
                        dwSourceCodeLineNumber = __LINE__;
                        strcpy(strSourceCodeFile, "surface.c");
                        SysExit(176);
                    }

                    strValue = ParseReadValue(strSection);
                    strToken = ParseReadKey(strValue);
                    if (strToken == NULL || strToken[0] == 0)
                    {
                        dwSourceCodeLineNumber = __LINE__;
                        strcpy(strSourceCodeFile, "surface.c");
                        SysExit(175);
                    }

                    if (strToken[0] == '=')
                    {
                        strValue = ParseReadValue(strValue);
                        strToken = ParseReadKey(strValue);
                        if (strToken == NULL || strToken[0] == 0)
                        {
                            dwSourceCodeLineNumber = __LINE__;
                            strcpy(strSourceCodeFile, "surface.c");
                            SysExit(175);
                        }
                    }

                    if (isdigit((unsigned char)strToken[0]) == FALSE)
                    {
                        dwSourceCodeLineNumber = __LINE__;
                        strcpy(strSourceCodeFile, "surface.c");
                        SysExit(175);
                    }

                    pwSurfaceRow[iSurfaceIndex] = (int16_t)atoi(strToken);
                    strSection = ParseNextLine(strValue);
                }
            }
        }
    }
}

// Address: 0x000B6496
void CloseSurfaceSound()
{
    LOG_INCOMPLETE_FUNCTION()

    if (pvSurfaceSoundArray1A6E46 != NULL)
    {
        FreeMemory(pvSurfaceSoundArray1A6E46);
    }
    iSurfaceSoundCount1A6E4A = 0;
    pvSurfaceSoundArray1A6E46 = NULL;
}

// Address: 0x000B64D2
// Address: 0x000B64D2
int GetSurfaceSoundNumber(struct ObjectRecord *pvObject, int iSoundNumber)
{
    LOG_INCOMPLETE_FUNCTION()

    if (pvObject->bDeepWaterState != 0 && pvSurfaceSoundArray1A6E46 != NULL
        && (unsigned char)pvObject->bDeepWaterState <= iSurfaceSoundCount1A6E4A)
    {
        return pvSurfaceSoundArray1A6E46[(unsigned char)pvObject->bDeepWaterState * 256 + iSoundNumber];
    }

    return iSoundNumber;
}

// Address: 0x001A6E06
unsigned char *pvSurfaceShadeTable1A6E06;

// Address: 0x001A6E42
SurfaceRecord *pvSurfaceRecordTable1A6E42;

// Address: 0x000B66FC
int FindSurfaceKeyIndex(char *strKey)
{
    LOG_INCOMPLETE_FUNCTION()

    int i;

    for (i = 0; rgstrSurfaceKeyNames1A6E0E[i] != NULL; i++)
    {
        if (stricmp(strKey, (char *)rgstrSurfaceKeyNames1A6E0E[i]) == 0)
        {
            return i;
        }
    }

    dwSourceCodeLineNumber = __LINE__;
    strcpy(strSourceCodeFile, "surface.c");
    SysExit(172);

    return 0;
}

// Address: 0x000B5E07
void OpenSurfaceSystem()
{
    LOG_INCOMPLETE_FUNCTION()

    char *strLine;
    char *strToken;
    char *strKey;
    SurfaceRecord *pRecord;
    int iShadeStartRow;
    int iShadeValue;
    int iRow;
    int iColumn;
    int iSurfaceCount;
    int iSurfaceIndex;
    int iColorIndex;
    int bIsHeader;

    CloseSurfaceSystem();

    pvSurfaceShadeTable1A6E06 = (unsigned char *)AllocateMemory(SURFACE_SHADE_TABLE_SIZE);
    memset(pvSurfaceShadeTable1A6E06, 0, SURFACE_SHADE_TABLE_SIZE);

    memset(rgiSurfaceShadeIndex1FA7B8, 0, sizeof(rgiSurfaceShadeIndex1FA7B8));
    rgiSurfaceShadeIndex1FA7B8[0] = -1;
    rgiSurfaceShadeIndex1FA7B8[5] = 28013;
    rgiSurfaceShadeIndex1FA7B8[6] = -2;
    rgiSurfaceShadeIndex1FA7B8[7] = 8224;
    rgiSurfaceShadeIndex1FA7B8[30] = 32896;
    rgiSurfaceShadeIndex1FA7B8[31] = -3;
    rgiSurfaceShadeIndex1FA7B8[32] = 16448;
    rgiSurfaceShadeIndex1FA7B8[52] = -2;

    iShadeStartRow = 255;
    for (iColumn = 0; iColumn < 256; iColumn++)
    {
        iShadeValue = 2;
        for (iRow = iShadeStartRow; iRow < 256; iRow++)
        {
            pvSurfaceShadeTable1A6E06[256 * iRow + iColumn] = (unsigned char)iShadeValue;
            iShadeValue += 2;
            if (iShadeValue > 255)
            {
                iShadeValue = 255;
            }
        }
        iShadeStartRow--;
    }

    if (ParseOpenFile("SURFACE.INI") == NULL)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "surface.c");
        SysExit(170);
    }

    strLine = ParseFindSection("surfaces");
    if (strLine == NULL)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "surface.c");
        SysExit(174);
    }

    iSurfaceCount = 0;
    for (bIsHeader = ParseIsSectionHeader(strLine); bIsHeader == FALSE;
         bIsHeader = ParseIsSectionHeader(strLine))
    {
        if (isdigit((unsigned char)strLine[0]) != FALSE)
        {
            iSurfaceCount++;
        }
        strLine = ParseNextListItem(strLine);
    }

    strLine = ParseFindSection("surfaces");
    pvSurfaceRecordTable1A6E42 = (SurfaceRecord *)AllocateMemory(sizeof(SurfaceRecord) * (iSurfaceCount + 1));
    pRecord = pvSurfaceRecordTable1A6E42;
    memset(pvSurfaceRecordTable1A6E42, 0, sizeof(SurfaceRecord) * (iSurfaceCount + 1));

    while (ParseIsSectionHeader(strLine) == FALSE)
    {
        strToken = ParseReadToken(strLine);
        strLine = ParseNextListItem(strLine);
        if (strToken == NULL || strToken[0] == 0)
        {
            dwSourceCodeLineNumber = __LINE__;
            strcpy(strSourceCodeFile, "surface.c");
            SysExit(171);
        }

        iSurfaceIndex = atoi(strToken);
        if (iSurfaceIndex >= 0x200)
        {
            dwSourceCodeLineNumber = __LINE__;
            strcpy(strSourceCodeFile, "surface.c");
            SysExit(173);
        }

        strToken = ParseReadToken(strLine);
        strLine = ParseNextListItem(strLine);
        if (strToken == NULL || strToken[0] == 0)
        {
            dwSourceCodeLineNumber = __LINE__;
            strcpy(strSourceCodeFile, "surface.c");
            SysExit(171);
        }

        iColorIndex = atoi(strToken);
        if (iColorIndex >= 0x80)
        {
            dwSourceCodeLineNumber = __LINE__;
            strcpy(strSourceCodeFile, "surface.c");
            SysExit(173);
        }

        strKey = ParseReadKey(strLine);
        strLine = ParseNextLine(strLine);
        if (strKey == NULL || strKey[0] == 0)
        {
            dwSourceCodeLineNumber = __LINE__;
            strcpy(strSourceCodeFile, "surface.c");
            SysExit(171);
        }

        pRecord->bKeyIndex = (int8_t)FindSurfaceKeyIndex(strKey);
        pRecord->wSurfaceAndColor = (int16_t)(((unsigned short)iSurfaceIndex << 7) | (unsigned short)iColorIndex);
        pRecord++;
    }
}

// Address: 0x000B6781
// Address: 0x000B6781
int FindSurfaceKeyIndexBySurfaceColor(int iSurfaceAndColor)
{
    LOG_INCOMPLETE_FUNCTION()

    SurfaceRecord *pvRecord = pvSurfaceRecordTable1A6E42;

    while (pvRecord->wSurfaceAndColor != 0)
    {
        if ((unsigned int)(unsigned short)pvRecord->wSurfaceAndColor == (unsigned int)iSurfaceAndColor)
        {
            return (unsigned char)pvRecord->bKeyIndex;
        }
        pvRecord++;
    }

    return 0;
}

// Address: 0x000B6186
void CloseSurfaceSystem()
{
    LOG_INCOMPLETE_FUNCTION()

    if (pvSurfaceShadeTable1A6E06 != NULL)
    {
        FreeMemory(pvSurfaceShadeTable1A6E06);
    }
    if (pvSurfaceRecordTable1A6E42 != NULL)
    {
        FreeMemory(pvSurfaceRecordTable1A6E42);
    }
    pvSurfaceRecordTable1A6E42 = NULL;
    pvSurfaceShadeTable1A6E06 = NULL;
}

// Address: 0x001FA8C4
int dwInWater1FA8C4;

// Address: 0x001FA8C0
int iSurfaceState1FA8C0;

// Address: 0x001FA8B8
int iSurfaceIndex1FA8B8;

// Address: 0x001FA8BC
int iSurfaceQuadrant1FA8BC;

// Address: 0x000B67DC
// Address: 0x000B67DC
int ReadSurfaceAtPoint(int iPositionX, int iPositionZ)
{
    LOG_INCOMPLETE_FUNCTION()

    int iShade = ReadSurfaceShadeAtPoint(iPositionX, iPositionZ);

    if (iShade == 0)
    {
        return 0;
    }

    if (iShade == 256)
    {
        iSurfaceState1FA8C0 = 4;
    }
    else
    {
        iSurfaceState1FA8C0 = 3;
    }

    return iShade;
}

// Address: 0x000B68A5
// Address: 0x000B68A5
int ReadSurfaceShadeAtPoint(int iPositionX, int iPositionZ)
{
    LOG_INCOMPLETE_FUNCTION()

    int iSurfaceCell;
    int iSurfaceIndex;
    int iSurfaceQuadrant;
    int iShadeIndex;
    int iShadeColumn;
    int iShadeRow;
    int iShade;

    if (dwInWater1FA8C4 != FALSE)
    {
        iSurfaceCell = ReadWorldSurfaceCellAtPointInWater(iPositionX, iPositionZ);
    }
    else
    {
        iSurfaceCell = ReadWorldSurfaceCellAtPoint(iPositionX, iPositionZ);
    }

    iSurfaceIndex = iSurfaceCell & 0x3F;
    iSurfaceQuadrant = (iSurfaceCell >> 6) & 3;
    iSurfaceIndex1FA8B8 = iSurfaceIndex;
    iSurfaceQuadrant1FA8BC = iSurfaceQuadrant;

    iSurfaceState1FA8C0 = FindSurfaceKeyIndexBySurfaceColor((302 << 7) | iSurfaceIndex);

    iShadeIndex = rgiSurfaceShadeIndex1FA7B8[iSurfaceIndex];
    if (iShadeIndex == 0)
    {
        return 0;
    }
    if (iShadeIndex == -1)
    {
        return 256;
    }

    int iPointColumn = (iPositionX >> 1) & 0x7F;
    int iPointRow = 0x7F - ((iPositionZ >> 1) & 0x7F);

    switch (iSurfaceQuadrant)
    {
        case 1:
            iShadeRow = iPointColumn;
            iShadeColumn = 0x7F - iPointRow;
            break;
        case 2:
            iShadeRow = 0x7F - iPointRow;
            iShadeColumn = 0x7F - iPointColumn;
            break;
        case 3:
            iShadeRow = 0x7F - iPointColumn;
            iShadeColumn = iPointRow;
            break;
        default:
            iShadeRow = iPointRow;
            iShadeColumn = iPointColumn;
            break;
    }

    if (iShadeIndex == -2)
    {
        if (iShadeColumn >= 100)
        {
            return 256;
        }
        if (iShadeColumn > 28)
        {
            return ((iShadeColumn - 28) * 455) >> 7;
        }
        iSurfaceState1FA8C0 = 6;
        return 0;
    }

    if (iShadeIndex == -3)
    {
        if (iShadeColumn > 4)
        {
            return 256;
        }
        iSurfaceState1FA8C0 = 10;
        return 0;
    }

    iShade = pvSurfaceShadeTable1A6E06[iShadeIndex + iShadeColumn + (iShadeRow << 8)];

    if (iSurfaceIndex1FA8B8 == 32 || iSurfaceIndex1FA8B8 == 31)
    {
        if (iShade != 0)
        {
            return 256;
        }
        iSurfaceState1FA8C0 = 10;
        return 0;
    }

    if (iShade == 0 && (iSurfaceState1FA8C0 == 1 || iSurfaceState1FA8C0 == 2))
    {
        iSurfaceState1FA8C0 = 6;
    }

    return iShade;
}

// Address: 0x000B654E
// Address: 0x000B654E
int ReadObjectSurfaceState(ObjectRecord *pvObject, IncompleteSurfaceUnderBlock *pvSurfaceBlock)
{
    LOG_INCOMPLETE_FUNCTION()

    if (pvObject->bJumpState != FALSE
        || IsObjectHitOrJumping(pvObject) != FALSE
        || (pvObject == pvPlayerObject && iPerhapsPlayerLineupResult1A38C5 != FALSE))
    {
        return 0;
    }

    iPerhapsSurfaceReadIsPlayer1A6E4E = pvObject == pvPlayerObject;

    switch (pvSurfaceBlock->bSurfaceReadClass)
    {
        case SURFACE_READ_CLASS_MEASURED_HEIGHT:
            if (IsInAir(pvObject) != FALSE)
            {
                return FindSurfaceKeyIndexBySurfaceColor((int)(unsigned short)pvSurfaceBlock->wSurfaceColorKey);
            }
            pvObject->bDeepWaterState = (unsigned char)FindSurfaceKeyIndexBySurfaceColor((int)(unsigned short)pvSurfaceBlock->wSurfaceColorKey);
            break;

        case SURFACE_READ_CLASS_OBJECT_POSITION:
            dwInWater1FA8C4 = (IsInWater(pvObject) != FALSE);
            ReadSurfaceAtPoint(pvObject->recPosition.iX >> 8, pvObject->recPosition.iZ >> 8);
            if (IsInAir(pvObject) != FALSE)
            {
                return iSurfaceState1FA8C0;
            }
            pvObject->bDeepWaterState = (unsigned char)iSurfaceState1FA8C0;
            break;

        default:
            if (IsInAir(pvObject) != FALSE)
            {
                return 0;
            }
            pvObject->bDeepWaterState = 0;
            break;
    }

    bStandsOnLava1A6E0A = pvObject->bDeepWaterState == 5 || pvObject->bDeepWaterState == 11;

    return pvObject->bDeepWaterState;
}

// Address: 0x001A6DFE
char **ppSurfaceConfigRegistry1A6DFE;

// Address: 0x0019423F
static char strsSurfaceConfigSearchSpec19423F[SURFACE_CONFIG_SEARCH_SPEC_SIZE];

// Address: 0x000B6CD9
int FindConfigFileTextureNumber(char *strFileName)
{
    LOG_INCOMPLETE_FUNCTION()

    FILE *file = fopenRedguard(strFileName, "rb");
    char *pvText;
    char *pvTextStart;
    int iFileSize;
    int iTextureNumber;

    if (file == NULL)
    {
        return 0;
    }

    iFileSize = FileSize(file);
    pvText = AllocateMemory(iFileSize + 1);
    pvTextStart = pvText;
    ReadBlock(pvTextStart, iFileSize, file);
    CloseFile(file);
    pvTextStart[iFileSize] = '\0';

    while (*pvText != '\0')
    {
        if (strnicmp(pvText, "texture.", 8) == 0)
        {
            iTextureNumber = atoi(pvText + 8);
            FreeMemory(pvTextStart);
            return iTextureNumber;
        }

        pvText++;
    }

    FreeMemory(pvTextStart);

    return 0;
}

// Address: 0x000B6C62
void FreeSurfaceConfigRegistry()
{
    LOG_INCOMPLETE_FUNCTION()

    char **ppRegistry = ppSurfaceConfigRegistry1A6DFE;
    int iSlot;
    char *strEntry;

    if (ppRegistry != NULL)
    {
        for (iSlot = 0; iSlot < SURFACE_CONFIG_REGISTRY_SLOT_COUNT; iSlot++)
        {
            strEntry = ppRegistry[iSlot];
            if (strEntry != NULL)
            {
                FreeMemory(strEntry);
            }
        }

        FreeMemory(ppRegistry);
    }

    ppSurfaceConfigRegistry1A6DFE = NULL;
}

// Address: 0x000B6ABF
char *BuildSurfaceConfigRegistry(char *strDirectory)
{
    LOG_INCOMPLETE_FUNCTION()

    char *strsFileName;
    char **ppSlot;
    char *strEntry;
    char *strNewEntry;

    PushLogMode(TRUE);
    WriteLogHeader("SURFACE.LOG");

    FreeSurfaceConfigRegistry(PopLogMode());

    ppSurfaceConfigRegistry1A6DFE = AllocateMemory(sizeof(char *) * SURFACE_CONFIG_REGISTRY_SLOT_COUNT);
    memset(ppSurfaceConfigRegistry1A6DFE, 0, sizeof(char *) * SURFACE_CONFIG_REGISTRY_SLOT_COUNT);
    memset(strsSurfaceConfigSearchSpec19423F, 0, SURFACE_CONFIG_SEARCH_SPEC_SIZE);
    strcpy(strsSurfaceConfigSearchSpec19423F, strDirectory);
    if (strsSurfaceConfigSearchSpec19423F[strlen(strsSurfaceConfigSearchSpec19423F) - 1] != '\\')
    {
        strcat(strsSurfaceConfigSearchSpec19423F, "\\");
    }
    strcat(strsSurfaceConfigSearchSpec19423F, "*.CFG");
    StartFileSearch(strsSurfaceConfigSearchSpec19423F);

    while (TRUE)
    {
        strsFileName = NextFileName();
        if (strsFileName == NULL)
        {
            break;
        }

        ppSlot = &ppSurfaceConfigRegistry1A6DFE[FindConfigFileTextureNumber(strsFileName)];
        strEntry = *ppSlot;
        if (strEntry == NULL)
        {
            strNewEntry = AllocateMemory(strlen(strsFileName) + 1);
            memset(strNewEntry, 0, strlen(strsFileName) + 1);
            strcpy(strNewEntry, strsFileName);
            *ppSlot = strNewEntry;
        }
        else
        {
            recGxaCompressState.wCodeBits = (uint16_t)(strlen(strEntry) + strlen(strsFileName) + 3);
            strNewEntry = AllocateMemory(recGxaCompressState.wCodeBits);
            memset(strNewEntry, 0, recGxaCompressState.wCodeBits);
            strcpy(strNewEntry, strEntry);
            strcat(strNewEntry, ", ");
            strcat(strNewEntry, strsFileName);
            FreeMemory(strEntry);
            *ppSlot = strNewEntry;
        }
    }

    return strsFileName;
}
