
#include "redguard.h"
#include "andyvid.h"
#include "3dlib.h"
#include "fileio.h"
#include "fxtex.h"
#include "log.h"
#include "memory.h"
#include "system.h"

#include <fcntl.h>
#include <io.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "3dfx.h"
#include "WatcomEmulation.h"

// Address: 0x001A6FE6
FxFlags1A6FE6 recFxFlags1A6FE6;

// Address: 0x001A814C
char str3dfxTexturePath1A814C[FXTEX_PATH_SIZE];

// Address: 0x001A8148
int b3dfxTexturePathState1A8148;

// Address: 0x001A8144
int iTextureListValid1A8144;

// Address: 0x001A813C
int iTextureState1A813C;

// Address: 0x001A824C
int iTextureGroup1A824C = FXTEX_STATE_DEFAULT;

// Address: 0x001A8140
int bTextureWarningState1A8140 = TRUE;

// Address: 0x001A8250
FXTEX_MESSAGE_PRINT pfn3dfxMessagePrint1A8250;

// Address: 0x003311A8
int dwTextureFlags3311A8;

// Address: 0x003311AC
TextureCounters3311AC recTextureCounters3311AC;

// Address: 0x002CA27C
TextureCounters2CA27C recTextureCounters2CA27C;

// Address: 0x002CA294
FxTexColor2CA294 recFxTexColor2CA294;

// Address: 0x002CA2A4
float flt3dfxColor2CA2A4;

// Address: 0x002CA2C4
ThreedfxTextureList rec3dfxTextureList2CA2C4;

// Address: 0x00205DE4
ThreedfxTextureBindTables rec3dfxTextureBindTables205DE4;

// Address: 0x0024A9E8
int dw3dfxCurrentTexture24A9E8;

// Address: 0x0024A9F4
int dw3dfxAnimationFrame24A9F4;

// Address: 0x0024A980
int rgdw3dfxTextureCache24A980[FXTEX_SIZE_CLASS_COUNT];

// Address: 0x001A8254
FXTEX_TEXTURE_UPLOAD pfn3dfxTextureUpload1A8254;

// Address: 0x000E7D0C
void SetTexturePath(char *strPath)
{
    LOG_INCOMPLETE_FUNCTION()

    int iLength = (int)strlen(strPath);

    strcpy(str3dfxTexturePath1A814C, strPath);

    if (iLength == 0 || str3dfxTexturePath1A814C[iLength - 1] != '\\')
    {
        str3dfxTexturePath1A814C[iLength] = '\\';
        str3dfxTexturePath1A814C[iLength + 1] = '\0';
    }
}

// Address: 0x000E75D8
int LoadTexture(char *strTextureName, int iFlags)
{
    LOG_INCOMPLETE_FUNCTION()

    return AcquireTexture(TextureNameHash(strTextureName), iFlags);
}

// Address: 0x000E5F30
void SetTextureChainWeight(int iTexture, int iChainWeight)
{
    LOG_INCOMPLETE_FUNCTION()

    rec3dfxTextureList2CA2C4.rgRecords[iTexture].dwOffset20 = iChainWeight;
}

// Address: 0x000E72A0
void SetTextureFormat(int iTexture, int iFormat)
{
    LOG_INCOMPLETE_FUNCTION()

    int iFrame;

    iFrame = 0;
    if (rec3dfxTextureList2CA2C4.rgRecords[iTexture].dwChainCount > 0)
    {
        do
        {
            rec3dfxTextureList2CA2C4.rgRecords[iTexture + iFrame].tSourceInfo.format = iFormat;
            rec3dfxTextureList2CA2C4.rgRecords[iTexture + iFrame].iTextureFormat = iFormat;
            iFrame++;
        } while (iFrame < rec3dfxTextureList2CA2C4.rgRecords[iTexture].dwChainCount);
    }
}

// Address: 0x001A8258
static const char rgchTextureNameAlphabet1A8258[FXTEX_NAME_ALPHABET_SIZE] = "0123456789abcdefghijklmnopqrstuvwxyz~_#%";

// Address: 0x000E5720
int TextureNameHash(char *strTextureName)
{
    LOG_INCOMPLETE_FUNCTION()

    char *pchName = strTextureName;
    int iHash = 0;
    int iNameLength = 0;
    int iCharacter;
    char chCharacter;

    for (;;)
    {
        chCharacter = (char)tolower((unsigned char)*pchName);
        *pchName = chCharacter;

        if (chCharacter == '\0' || chCharacter == '.')
        {
            break;
        }

        iCharacter = 0;
        if (*pchName != rgchTextureNameAlphabet1A8258[0])
        {
            do
            {
                ++iCharacter;
            } while (iCharacter < FXTEX_NAME_ALPHABET_SIZE && *pchName != rgchTextureNameAlphabet1A8258[iCharacter]);
        }

        if (iCharacter == FXTEX_NAME_ALPHABET_SIZE)
        {
            break;
        }

        ++pchName;
        ++iNameLength;
        iHash = iCharacter + FXTEX_NAME_ALPHABET_SIZE * iHash;
    }

    while (iNameLength < FXTEX_NAME_LENGTH)
    {
        ++iNameLength;
        iHash = FXTEX_NAME_ALPHABET_SIZE * iHash + (FXTEX_NAME_ALPHABET_SIZE - 1);
    }

    return iHash;
}

// Address: 0x000BE36F
// Address: 0x000BE36F
int LoadFlatPaletteTexture(int iFlatColor)
{
    LOG_INCOMPLETE_FUNCTION()

    char strTextureName[20];
    int iTexture;
    FlatPaletteColorRecord *pvPaletteColor;

    int dwLoadedTextureCount = recTextureCounters3311AC.dwCounter0;
    (void)dwLoadedTextureCount;

    SetTextScale(1, 1);

    BuildFlatTextureName(strTextureName, (int16_t)iFlatColor);
    iTexture = (short)LoadTexture(strTextureName, 0);

    pvPaletteColor = FindFlatPaletteColorRecord(iFlatColor);
    if (pvPaletteColor != NULL && (pvPaletteColor->bFlags & 0x80) != 0)
    {
        SetTextureFormat(iTexture, 2);
    }

    SetTextScale(rec3dfxTextScalePair2006F8.iTextScaleA, rec3dfxTextScalePair2006F8.iTextScaleB);

    BindTextures();

    return iTexture;
}

// Address: 0x000BE3FF
// Address: 0x000BE3FF
char *BuildFlatTextureName(char *strTextureName, int16_t wFlatColor)
{
    LOG_INCOMPLETE_FUNCTION()

    int iTextureNumber = ((int)wFlatColor & 0xFF80) >> 7;
    int iSubNumber = wFlatColor & 0x7F;

    sprintf(strTextureName, "%03d%03d.bsi", iTextureNumber, iSubNumber);
    strTextureName[0] += 17;

    return strTextureName;
}

// Address: 0x000BE455
int IsAnimationRecordOnTextureRecord(struct AnimationRecord **ppvSegmentRecord, unsigned int dwTextureRecord)
{
    LOG_INCOMPLETE_FUNCTION()

    AnimationRecord *pvAnimationRecord = *ppvSegmentRecord;

    if ((pvAnimationRecord->iFlags & ANIMATION_FLAG_ANIMATION_FRAME) == 0)
    {
        return FALSE;
    }

    return pvAnimationRecord->pvSubBlock->pvTextureRecordList->dwTextureRecord == dwTextureRecord;
}

// Address: 0x000BE4A0
int FindTextureIndexByNumber(int iTextureNumber, int iSubNumber)
{
    LOG_INCOMPLETE_FUNCTION()

    char strTextureName[16];
    TextureListRecord *pvRecord = &rec3dfxTextureList2CA2C4.rgRecords[1];
    int iHash;
    int i;

    sprintf(strTextureName, "%03d%03d", iTextureNumber, iSubNumber);
    strTextureName[0] += 17;
    iHash = TextureNameHash(strTextureName);

    for (i = 1; i < rec3dfxTextureList2CA2C4.dwCount && pvRecord->dwOffset28 != iHash; i++)
    {
        pvRecord++;
    }

    if (i >= rec3dfxTextureList2CA2C4.dwCount)
    {
        return 0;
    }

    return i;
}

// Address: 0x000BCF4A
int GetTextureSizeClass(uint16_t wWidth, uint16_t wHeight, int16_t *pwHeightClass, int16_t *pwWidthClass)
{
    LOG_INCOMPLETE_FUNCTION()

    int16_t wWidthClass = 0;
    int16_t wHeightClass = 0;
    uint16_t wSize = wWidth;

    if (wWidth > FXTEX_SIZE_CLASS_MAX_SIZE)
    {
        wWidthClass = FXTEX_MAX_SIZE_CLASS;
    }
    else
    {
        while (wSize != 0)
        {
            ++wWidthClass;
            wSize >>= 1;
        }
    }

    wSize = wHeight;
    if (wHeight > FXTEX_SIZE_CLASS_MAX_SIZE)
    {
        wHeightClass = FXTEX_MAX_SIZE_CLASS;
    }
    else
    {
        while (wSize != 0)
        {
            ++wHeightClass;
            wSize >>= 1;
        }
    }

    *pwWidthClass = wWidthClass;
    *pwHeightClass = wHeightClass;

    return wHeightClass;
}

// Address: 0x000E56D8
// Address: 0x000E56D8
void WriteTextureNameFromHash(char *strTextureName, unsigned int dwHash)
{
    LOG_INCOMPLETE_FUNCTION()

    unsigned int dwDivisor = FXTEX_NAME_RADIX_POWER;
    int iCharacter;

    for (iCharacter = 0; iCharacter < FXTEX_NAME_LENGTH; ++iCharacter)
    {
        strTextureName[iCharacter] = rgchTextureNameAlphabet1A8258[dwHash / dwDivisor];
        dwHash %= dwDivisor;
        dwDivisor /= FXTEX_NAME_ALPHABET_SIZE;
    }

    strTextureName[FXTEX_NAME_LENGTH] = FXTEX_NAME_PAD_CHARACTER;
}

// Address: 0x000E58A4
// Address: 0x000E58A4
void BuildTextureGroupName(char *strGroupName, unsigned int dwHash)
{
    LOG_INCOMPLETE_FUNCTION()

    char strGroupNumber[FXTEX_GROUP_NUMBER_SIZE];
    char strMessage[FXTEX_MESSAGE_SIZE];

    WriteTextureNameFromHash(strGroupNumber, dwHash);
    strGroupNumber[FXTEX_GROUP_DIGITS] = '\0';
    strGroupNumber[0] -= FXTEX_GROUP_DIGIT_BASE;
    sprintf(strGroupName, "texbsi.%s", strGroupNumber);

    if (bTextureWarningState1A8140)
    {
        sprintf(strMessage, "Autoloading texture group '%s'.", strGroupName);

        if (pfn3dfxMessagePrint1A8250 != NULL)
        {
            pfn3dfxMessagePrint1A8250(strMessage, 1);
        }
        else
        {
            printf("%s\n", strMessage);
        }
    }
}

// Address: 0x000E5784
// Address: 0x000E5784
int BuildTextureFileName(char *strFileName, unsigned int dwHash)
{
    LOG_INCOMPLETE_FUNCTION()

    char strWarning[FXTEX_MESSAGE_SIZE];
    struct find_t recFindData;
    char strPattern[FXTEX_PATTERN_SIZE];
    char *strWildcard;
    int iFound;

    WriteTextureNameFromHash(strPattern, dwHash);
    strWildcard = strchr(strPattern, FXTEX_NAME_PAD_CHARACTER);
    strcpy(strWildcard, FXTEX_WILDCARD_TAIL);
    sprintf(strFileName, "%s%s", str3dfxTexturePath1A814C, strPattern);
    iFound = _dos_findfirst(strFileName, 0, &recFindData);

    if (iFound == 0)
    {
        sprintf(strFileName, "%s%s", str3dfxTexturePath1A814C, recFindData.name);
    }

    _dos_findclose(&recFindData);

    if (iFound != 0 && bTextureWarningState1A8140)
    {
        sprintf(strWarning, "Warning: Could not find match for texture '%s'!", strFileName);

        if (pfn3dfxMessagePrint1A8250 != NULL)
        {
            pfn3dfxMessagePrint1A8250(strWarning, 1);
        }
        else
        {
            printf("%s\n", strWarning);
        }
    }

    return iFound != 0 ? FALSE : TRUE;
}

// Address: 0x000E56D0
// Address: 0x000E56D0
FXTEX_MESSAGE_PRINT SetTextureMessagePrint(FXTEX_MESSAGE_PRINT pfnMessagePrint)
{
    LOG_INCOMPLETE_FUNCTION()

    pfn3dfxMessagePrint1A8250 = pfnMessagePrint;

    return pfnMessagePrint;
}

// Address: 0x000E5948
// Address: 0x000E5948
void BuildTextureColumns(TextureFileHeader *ptHeader, unsigned char *rgbData, int iChain, unsigned char *rgbScratch)
{
    LOG_INCOMPLETE_FUNCTION()

    int iColumnLength = ptHeader->wColumnLength;
    int iColumnCount = ptHeader->wColumnCount;
    int iColumnStart = iChain * iColumnCount;
    int iColumnEnd = iColumnStart + iColumnCount;
    int iPosition;
    int iColumn = 0;
    unsigned char bWritten;
    unsigned char bRunCount;
    int *pdwColumnOffset;

    if (ptHeader->wCompressionMode == FXTEX_COMPRESSION_RAW)
    {
        memcpy(rgbScratch, rgbData + iChain * iColumnLength * iColumnCount, (size_t)iColumnLength * iColumnCount);
    }
    else if (ptHeader->wCompressionMode == FXTEX_COMPRESSION_COLUMN_TABLE
            || ptHeader->wCompressionMode == FXTEX_COMPRESSION_RUN_LENGTH_TABLE)
    {
        if (iColumnStart < iColumnEnd)
        {
            pdwColumnOffset = (int *)(rgbData + 4 * iColumnStart);

            do
            {
                iPosition = *pdwColumnOffset;

                if (ptHeader->wCompressionMode == FXTEX_COMPRESSION_COLUMN_TABLE || iPosition > 0)
                {
                    memcpy(&rgbScratch[iColumn * iColumnLength], rgbData + iPosition, (size_t)iColumnLength);
                }
                else
                {
                    iPosition &= 0x7FFFFFFF;
                    bWritten = 0;

                    do
                    {
                        bRunCount = rgbData[iPosition];

                        if ((bRunCount & 0x80) != 0)
                        {
                            memset(&rgbScratch[iColumn * iColumnLength + bWritten], rgbData[iPosition + 1],
                                    bRunCount & 0x7F);
                            iPosition += 2;
                            bRunCount &= 0x7F;
                        }
                        else
                        {
                            memcpy(&rgbScratch[iColumn * iColumnLength + bWritten], rgbData + iPosition + 1,
                                    (size_t)bRunCount);
                            iPosition += bRunCount + 1;
                        }

                        bWritten = (unsigned char)(bWritten + bRunCount);
                    } while (bWritten < iColumnLength);
                }

                ++pdwColumnOffset;
                ++iColumnStart;
                ++iColumn;
            } while (iColumnStart < iColumnEnd);
        }
    }
}

// Address: 0x000E5F48
// Address: 0x000E5F48
void SetupTextureRecordSize(TextureListRecord *pRecord, int iColumnLength, int iColumnCount)
{
    LOG_INCOMPLETE_FUNCTION()

    int iHeight = iColumnLength;
    int iWidth = iColumnCount;
    int iMaxSize;
    int iRatio;
    int iTexelCount;
    int iTexelMultiplier;
    double fScaleS;
    double fScaleT;

    if (iHeight <= 1)
    {
        iHeight = 1;
    }
    else if (iHeight <= 2)
    {
        iHeight = 2;
    }
    else if (iHeight <= 4)
    {
        iHeight = 4;
    }
    else if (iHeight <= 8)
    {
        iHeight = 8;
    }
    else if (iHeight <= 16)
    {
        iHeight = 16;
    }
    else if (iHeight <= 32)
    {
        iHeight = 32;
    }
    else if (iHeight <= 64)
    {
        iHeight = 64;
    }
    else if (iHeight <= 128)
    {
        iHeight = 128;
    }
    else
    {
        iHeight = 256;
    }

    if (iWidth <= 1)
    {
        iWidth = 1;
    }
    else if (iWidth <= 2)
    {
        iWidth = 2;
    }
    else if (iWidth <= 4)
    {
        iWidth = 4;
    }
    else if (iWidth <= 8)
    {
        iWidth = 8;
    }
    else if (iWidth <= 16)
    {
        iWidth = 16;
    }
    else if (iWidth <= 32)
    {
        iWidth = 32;
    }
    else if (iWidth <= 64)
    {
        iWidth = 64;
    }
    else if (iWidth <= 128)
    {
        iWidth = 128;
    }
    else
    {
        iWidth = 256;
    }

    pRecord->dwSourceRowStep = 1;
    pRecord->dwSourceColumnStep = 1;

    if (iHeight == 128)
    {
        iHeight = 128 / rec3dfxTextScale24A9EC.recScale.iY;
        pRecord->dwSourceRowStep = rec3dfxTextScale24A9EC.recScale.iY;
    }
    else if (iHeight == 256)
    {
        iHeight = 256 / rec3dfxTextScale24A9EC.recScale.iX;
        pRecord->dwSourceRowStep = rec3dfxTextScale24A9EC.recScale.iX;
    }

    if (iWidth == 128)
    {
        iWidth = 128 / rec3dfxTextScale24A9EC.recScale.iY;
        pRecord->dwSourceColumnStep = rec3dfxTextScale24A9EC.recScale.iY;
    }
    else if (iWidth == 256)
    {
        iWidth = 256 / rec3dfxTextScale24A9EC.recScale.iX;
        pRecord->dwSourceColumnStep = rec3dfxTextScale24A9EC.recScale.iX;
    }

    if (iHeight < iWidth)
    {
        iMaxSize = iWidth;
    }
    else
    {
        iMaxSize = iHeight;
    }

    switch (iMaxSize)
    {
    case 256:
        pRecord->iLodClass = GR_LOD_256;
        break;

    case 128:
        pRecord->iLodClass = GR_LOD_128;
        break;

    case 64:
        pRecord->iLodClass = GR_LOD_64;
        break;

    case 32:
        pRecord->iLodClass = GR_LOD_32;
        break;

    case 16:
        pRecord->iLodClass = GR_LOD_16;
        break;

    case 8:
        pRecord->iLodClass = GR_LOD_8;
        break;

    case 4:
        pRecord->iLodClass = GR_LOD_4;
        break;

    case 2:
        pRecord->iLodClass = GR_LOD_2;
        break;

    case 1:
        pRecord->iLodClass = GR_LOD_1;
        break;

    default:
        break;
    }

    pRecord->fltScaleS = 1.0f;
    pRecord->fltScaleT = 1.0f;

    if (iHeight < iWidth)
    {
        iRatio = iWidth / iHeight;

        switch (iRatio)
        {
        case 1:
            pRecord->fltScaleS = 1.0f;
            pRecord->iAspectRatio = GR_ASPECT_1x1;
            break;

        case 2:
            pRecord->fltScaleS = 0.5f;
            pRecord->iAspectRatio = GR_ASPECT_1x2;
            break;

        case 4:
            pRecord->fltScaleS = 0.25f;
            pRecord->iAspectRatio = GR_ASPECT_1x4;
            break;

        case 8:
            pRecord->fltScaleS = 0.125f;
            pRecord->iAspectRatio = GR_ASPECT_1x8;
            break;

        case 16:
        case 32:
        case 64:
        case 128:
        case 256:
            pRecord->fltScaleS = 0.125f;
            pRecord->iAspectRatio = GR_ASPECT_1x8;
            iHeight = iWidth / 8;
            break;

        default:
            break;
        }
    }
    else
    {
        iRatio = iHeight / iWidth;

        switch (iRatio)
        {
        case 1:
            pRecord->fltScaleT = 1.0f;
            pRecord->iAspectRatio = GR_ASPECT_1x1;
            break;

        case 2:
            pRecord->fltScaleT = 0.5f;
            pRecord->iAspectRatio = GR_ASPECT_2x1;
            break;

        case 4:
            pRecord->fltScaleT = 0.25f;
            pRecord->iAspectRatio = GR_ASPECT_4x1;
            break;

        case 8:
            pRecord->fltScaleT = 0.125f;
            pRecord->iAspectRatio = GR_ASPECT_8x1;
            break;

        case 16:
        case 32:
        case 64:
        case 128:
        case 256:
            pRecord->fltScaleT = 0.125f;
            pRecord->iAspectRatio = GR_ASPECT_8x1;
            iWidth = iHeight / 8;
            break;

        default:
            break;
        }
    }

    pRecord->dwTextureHeight = iHeight;
    pRecord->dwTextureWidth = iWidth;
    pRecord->dwSourceHeight = iColumnLength;
    pRecord->dwSourceWidth = iColumnCount;

    if (dwTextureFlags3311A8 != 0)
    {
        pRecord->iTextureFormat = FXTEX_TEXTURE_FORMAT_16BIT;
    }
    else
    {
        pRecord->iTextureFormat = FXTEX_TEXTURE_FORMAT_8BIT;
    }

    if (dwTextureFlags3311A8 != 0)
    {
        iTexelMultiplier = 2;
    }
    else
    {
        iTexelMultiplier = 1;
    }

    iTexelCount = iTexelMultiplier * iWidth * iHeight;
    pRecord->dwSizeClass = iTexelCount;

    switch (iTexelCount)
    {
    case 1:
    case 2:
    case 4:
    case 8:
        pRecord->dwSizeClass = 3;
        break;

    case 16:
        pRecord->dwSizeClass = 4;
        break;

    case 32:
        pRecord->dwSizeClass = 5;
        break;

    case 64:
        pRecord->dwSizeClass = 6;
        break;

    case 128:
        pRecord->dwSizeClass = 7;
        break;

    case 256:
        pRecord->dwSizeClass = 8;
        break;

    case 512:
        pRecord->dwSizeClass = 9;
        break;

    case 1024:
        pRecord->dwSizeClass = 10;
        break;

    case 2048:
        pRecord->dwSizeClass = 11;
        break;

    case 4096:
        pRecord->dwSizeClass = 12;
        break;

    case 8192:
        pRecord->dwSizeClass = 13;
        break;

    case 16384:
        pRecord->dwSizeClass = 14;
        break;

    case 32768:
        pRecord->dwSizeClass = 15;
        break;

    case 65536:
        pRecord->dwSizeClass = 16;
        break;

    case 131072:
        pRecord->dwSizeClass = 17;
        break;

    default:
        break;
    }

    pRecord->dwTextureAddress = -1;
    pRecord->dwAnimationFrame = -1;

    fScaleS = (double)(pRecord->dwSourceHeight / pRecord->dwSourceRowStep) / (double)pRecord->dwTextureHeight
            * FXTEX_TEXTURE_SCALE / (double)pRecord->dwSourceHeight;
    fScaleT = FXTEX_TEXTURE_SCALE * ((double)(pRecord->dwSourceWidth / pRecord->dwSourceColumnStep)
            / (double)pRecord->dwTextureWidth) / (double)pRecord->dwSourceWidth;
    pRecord->fltScaleS = (float)(fScaleS * pRecord->fltScaleS);
    pRecord->fltScaleT = (float)(fScaleT * pRecord->fltScaleT);
}

// Address: 0x000E65E4
// Address: 0x000E65E4
int TakeTextureFromFile(int iFile, int iRecordSize)
{
    LOG_INCOMPLETE_FUNCTION()

    unsigned char rgbColorMap[FXTEX_COLOR_MAP_SIZE];
    unsigned short rgwAlphaColors[FXTEX_ALPHA_COLOR_COUNT];
    unsigned char rgbImageHeader[FXTEX_IMAGE_HEADER_SIZE];
#if defined(PORTED)
    TextureFileHeader tHeader = {0};
#else
    TextureFileHeader tHeader;
#endif
    unsigned int dwChunkTag;
    unsigned int dwChunkSize;
    unsigned char *pvData = NULL;
    unsigned char *pvScratch;
    char *pvTextureMemory;
    TextureListRecord *pRecord;
    int iEndFound = FALSE;
    int iRecordIndex = 0;
    int iScanIndex;
    int iFreeRun;
    int iRunIndex;
    int iChainCount;
    int iStartRecord;
    int iChain;
    int iUploadRecord;
    int iReleaseIndex;
    int iSizeClass;
    int iColor;
    IntColor recColor;
    float fScale;

    for (;;)
    {
        _read(iFile, &dwChunkTag, (int)sizeof(dwChunkTag));
        _read(iFile, &dwChunkSize, (int)sizeof(dwChunkSize));
        dwChunkSize = _byteswap_ulong(dwChunkSize);

        switch (dwChunkTag)
        {
        case FXTEX_CHUNK_TAG_FILE:
        case FXTEX_CHUNK_TAG_TABLE:
            _lseek(iFile, (int)dwChunkSize, SEEK_CUR);
            break;

        case FXTEX_CHUNK_TAG_ALPHA_COLORS:
            _read(iFile, rgwAlphaColors, (int)dwChunkSize);
            break;

        case FXTEX_CHUNK_TAG_COLOR_MAP:
            _read(iFile, rgbColorMap, (int)dwChunkSize);
            break;

        case FXTEX_CHUNK_TAG_HEADER:
            _read(iFile, &tHeader, (int)dwChunkSize);
            break;

        case FXTEX_CHUNK_TAG_IMAGE_HEADER:
            _read(iFile, rgbImageHeader, (int)dwChunkSize);
            break;

        case FXTEX_CHUNK_TAG_DATA:
            pvData = (unsigned char *)pfnAllocateMemory1A7DCC((size_t)dwChunkSize);

            if (pvData == NULL)
            {
                return -1;
            }

            _read(iFile, pvData, (int)dwChunkSize);
            break;

        case FXTEX_CHUNK_TAG_END:
            iEndFound = TRUE;
            break;

        default:
            if (pvData != NULL)
            {
                pfnFreeMemory1A7DD0(pvData);
            }

            return -1;
        }

        iRecordSize -= (int)dwChunkSize + 8;

        if (iRecordSize <= 0 || iEndFound)
        {
            break;
        }
    }

    if (pvData == NULL)
    {
        return -1;
    }

    if (!iEndFound || tHeader.wColumnLength > FXTEX_MAX_TEXTURE_SIZE || tHeader.wColumnCount > FXTEX_MAX_TEXTURE_SIZE)
    {
        pfnFreeMemory1A7DD0(pvData);
        return -1;
    }

    iChainCount = tHeader.wChainCount;

    if (rec3dfxTextureList2CA2C4.dwCount > 0)
    {
        iScanIndex = 0;

        do
        {
            iFreeRun = rec3dfxTextureList2CA2C4.rgRecords[iScanIndex].dwReferenceCount;

            if (iFreeRun == 0)
            {
                for (iRunIndex = iScanIndex; iFreeRun < iChainCount
                        && rec3dfxTextureList2CA2C4.rgRecords[iRunIndex].dwReferenceCount == 0;
                        ++iRunIndex)
                {
                    ++iFreeRun;
                }

                if (iFreeRun == iChainCount)
                {
                    break;
                }
            }

            ++iRecordIndex;
            ++iScanIndex;
        } while (iRecordIndex < rec3dfxTextureList2CA2C4.dwCount);
    }

    if (iRecordIndex == FXTEX_RECORD_COUNT)
    {
        pfnFreeMemory1A7DD0(pvData);
        return -1;
    }

    pvScratch = (unsigned char *)pfnAllocateMemory1A7DCC(FXTEX_COLUMN_SCRATCH_SIZE);

    if (pvScratch == NULL)
    {
        pfnFreeMemory1A7DD0(pvData);
        return -1;
    }

    iStartRecord = iRecordIndex;
    pRecord = &rec3dfxTextureList2CA2C4.rgRecords[iRecordIndex];

    if (tHeader.wScale == 0)
    {
        tHeader.wScale = FXTEX_DEFAULT_TEXTURE_SCALE;
    }

    fScale = (float)((double)tHeader.wScale * FXTEX_TEXTURE_SCALE_DIVISOR);

    pRecord->dwChainCount = iChainCount;
    pRecord->dwReferenceCount = 1;
    pRecord->dwAnimationTimer = 0;
    pRecord->dwGroupMask = 0;
    pRecord->dwTextureIndex = -1;
    pRecord->dwAnimationStep = (int)((double)tHeader.wFrameCount * FXTEX_ANIMATION_FRAME_TIME
            * FXTEX_ANIMATION_FRAME_STEP);
    pRecord->dwOffset20 = 0;
    pRecord->dwOffset72 = tHeader.wOffset0;
    pRecord->fltTextureScale = fScale;
    pRecord->dwOffset76 = tHeader.wOffset2;

    if (pRecord->dwAnimationStep == 0)
    {
        pRecord->dwAnimationStep = 1;
    }

    for (iChain = 1; iChain < iChainCount; ++iChain)
    {
        pRecord[iChain].dwChainCount = -1;
        pRecord[iChain].dwReferenceCount = 1;
        pRecord[iChain].dwAnimationStep = -1;
        pRecord[iChain].dwAnimationTimer = -1;
        pRecord[iChain].dwGroupMask = 0;
        pRecord[iChain].dwTextureIndex = -1;
        pRecord[iChain].dwOffset72 = tHeader.wOffset0;
        pRecord[iChain].dwOffset20 = 0;
        pRecord[iChain].fltTextureScale = fScale;
        pRecord[iChain].dwOffset76 = tHeader.wOffset2;
    }

    if (dwTextureFlags3311A8 != 0)
    {
        iColor = (int)rgwAlphaColors[0];
        recColor.iRed = iColor & 0xF800;
        recColor.iGreen = iColor & 0x7C0;
        recColor.iBlue = iColor & 0x3E;

        pRecord->dwChromakeyValue = (((recColor.iRed >> 13) | (recColor.iRed >> 8)) << 16)
                                  | (((recColor.iGreen >> 8) | (recColor.iGreen >> 3)) << 8)
                                  | ((4 * recColor.iBlue) >> 5)
                                  | (4 * recColor.iBlue);
    }
    else
    {
        pRecord->dwChromakeyValue = rgPaletteBlocks226BE4[i3dfxPalette24AA68].rgDwords[1];
    }

    iChain = 0;
    pRecord = &rec3dfxTextureList2CA2C4.rgRecords[iRecordIndex];

    while (iChain < iChainCount)
    {
        SetupTextureRecordSize(pRecord, tHeader.wColumnLength, tHeader.wColumnCount);

        pRecord->tSourceInfo.smallLod = pRecord->iLodClass;
        pRecord->tSourceInfo.largeLod = pRecord->iLodClass;
        pRecord->tSourceInfo.aspectRatio = pRecord->iAspectRatio;
        pRecord->tSourceInfo.format = pRecord->iTextureFormat;
        iSizeClass = (char)pRecord->dwSizeClass;
        pvTextureMemory = (char *)pfnAllocateMemory1A7DCC((size_t)(1 << iSizeClass));
        pRecord->tSourceInfo.data = pvTextureMemory;

        if (pvTextureMemory == NULL)
        {
            if (iRecordIndex > iStartRecord)
            {
                for (iReleaseIndex = iStartRecord; iReleaseIndex < iRecordIndex; ++iReleaseIndex)
                {
                    pfnFreeMemory1A7DD0(rec3dfxTextureList2CA2C4.rgRecords[iReleaseIndex].tSourceInfo.data);
                }
            }

            pfnFreeMemory1A7DD0(pvData);
            pfnFreeMemory1A7DD0(pvScratch);
            return -1;
        }

        BuildTextureColumns(&tHeader, pvData, iChain, pvScratch);
        iUploadRecord = iRecordIndex;
        ++iRecordIndex;
        pfn3dfxTextureUpload1A8254(pRecord, -1, rgwAlphaColors, pvScratch);
        ++recTextureCounters3311AC.dwCounter0;
        recTextureCounters3311AC.dwCounter8 += 1 << (char)rec3dfxTextureList2CA2C4.rgRecords[iUploadRecord].dwSizeClass;
        pRecord = &rec3dfxTextureList2CA2C4.rgRecords[iRecordIndex];
        ++iChain;
    }

    if (iRecordIndex >= rec3dfxTextureList2CA2C4.dwCount)
    {
        rec3dfxTextureList2CA2C4.dwCount = iRecordIndex;
    }

    pfnFreeMemory1A7DD0(pvData);
    pfnFreeMemory1A7DD0(pvScratch);
    b3dfxTexturePathState1A8148 = TRUE;

    return iStartRecord;
}

// Address: 0x000E7690
// Address: 0x000E7690
int OpenTextureLibrary(char *strLibraryName, int iGroupBit)
{
    LOG_INCOMPLETE_FUNCTION()

    char strFileName[FXTEX_PATH_SIZE];
    unsigned char rgbRecordHeader[FXTEX_LIBRARY_HEADER_SIZE];
    int iRecordOffset;
    int iGroupBitMask = 1 << iGroupBit;
    int iFile;
    int iRecord;
    int iHash;
    int iIndex;

    sprintf(strFileName, "%s%s", str3dfxTexturePath1A814C, strLibraryName);
    iFile = _open(strFileName, O_BINARY);

    if (iFile == -1)
    {
        return FALSE;
    }

    _read(iFile, rgbRecordHeader, FXTEX_LIBRARY_HEADER_SIZE);

    for (;;)
    {
        _read(iFile, &iRecordOffset, (int)sizeof(iRecordOffset));
        iHash = TextureNameHash((char *)rgbRecordHeader);

        for (iRecord = 0; iRecord < rec3dfxTextureList2CA2C4.dwCount; ++iRecord)
        {
            if (iHash == rec3dfxTextureList2CA2C4.rgRecords[iRecord].dwOffset28
                && rec3dfxTextureList2CA2C4.rgRecords[iRecord].dwReferenceCount != 0)
            {
                ++rec3dfxTextureList2CA2C4.rgRecords[iRecord].dwReferenceCount;
                rec3dfxTextureList2CA2C4.rgRecords[iRecord].dwGroupMask |= iGroupBitMask;
                break;
            }
        }

        if (iRecord == rec3dfxTextureList2CA2C4.dwCount)
        {
            iIndex = TakeTextureFromFile(iFile, iRecordOffset);

            if (iIndex == -1)
            {
                _close(iFile);
                return FALSE;
            }

            rec3dfxTextureList2CA2C4.rgRecords[iIndex].dwGroupMask = iGroupBitMask;
            rec3dfxTextureList2CA2C4.rgRecords[iIndex].dwOffset28 = iHash;
        }
        else
        {
            _lseek(iFile, iRecordOffset, SEEK_CUR);
        }

        _read(iFile, rgbRecordHeader, FXTEX_LIBRARY_HEADER_SIZE);

        if (rgbRecordHeader[0] == 0)
        {
            _close(iFile);
            return -1;
        }
    }
}

// Address: 0x000E75E0
int AcquireTexture(int iHash, int iFlags)
{
    LOG_INCOMPLETE_FUNCTION()

    char strFileName[FXTEX_PATH_SIZE];
    int iRecord;
    int iFile;
    int iIndex;

    for (iRecord = 0; iRecord < rec3dfxTextureList2CA2C4.dwCount; ++iRecord)
    {
        if (iHash == rec3dfxTextureList2CA2C4.rgRecords[iRecord].dwOffset28)
        {
            ++rec3dfxTextureList2CA2C4.rgRecords[iRecord].dwReferenceCount;
            return iRecord;
        }
    }

    if (iTextureListValid1A8144)
    {
        BuildTextureGroupName(strFileName, (unsigned int)iHash);
        OpenTextureLibrary(strFileName, iTextureGroup1A824C);

        for (iRecord = 0; iRecord < rec3dfxTextureList2CA2C4.dwCount; ++iRecord)
        {
            if (iHash == rec3dfxTextureList2CA2C4.rgRecords[iRecord].dwOffset28)
            {
                ++rec3dfxTextureList2CA2C4.rgRecords[iRecord].dwReferenceCount;
                return iRecord;
            }
        }
    }

    if (!BuildTextureFileName(strFileName, (unsigned int)iHash))
    {
        return -1;
    }

    iFile = _open(strFileName, O_BINARY);

    if (iFile == -1)
    {
        return -1;
    }

    _lseek(iFile, iFlags, SEEK_SET);
    iIndex = TakeTextureFromFile(iFile, _filelength(iFile) - iFlags);
    _close(iFile);

    if (iIndex != -1)
    {
        rec3dfxTextureList2CA2C4.rgRecords[iIndex].dwOffset28 = iHash;
    }

    return iIndex;
}

// Address: 0x000E7D68
int ResetTextureSystem(int iFlags)
{
    LOG_INCOMPLETE_FUNCTION()

    dwTextureFlags3311A8 = iFlags;
    str3dfxTexturePath1A814C[0] = '\0';
    memset(&rec3dfxTextureList2CA2C4, 0, FXTEX_LIST_SIZE);

    if (iFlags == 0)
    {
        pfn3dfxTextureUpload1A8254 = TextureUpload8Bit;
    }
    else if (iFlags == 1)
    {
        pfn3dfxTextureUpload1A8254 = TextureUploadAlpha16Bit;
    }

    recTextureCounters3311AC.dwCounter0 = 0;
    recTextureCounters3311AC.dwCounter8 = 0;
    recTextureCounters3311AC.dwCounter4 = 0;
    recTextureCounters2CA27C.dwCounter0 = 0;
    recTextureCounters2CA27C.dwCounter4 = 0;
    recTextureCounters2CA27C.dwCounter8 = 0;
    memset(rgdw3dfxTextureCache24A980, 0, FXTEX_CACHE_SIZE);
    recFxTexColor2CA294.recColor.fltRed = FXTEX_MAX_COLOR;
    recFxTexColor2CA294.recColor.fltGreen = FXTEX_MAX_COLOR;
    recFxTexColor2CA294.recColor.fltBlue = FXTEX_MAX_COLOR;
    flt3dfxColor2CA2A4 = FXTEX_MAX_COLOR;
    iTextureGroup1A824C = FXTEX_STATE_DEFAULT;
    b3dfxTexturePathState1A8148 = FALSE;

    return 0;
}

// Address: 0x000E5B24
void TextureUpload8Bit(void *pvTextureInfo, int iHeight, unsigned short *rgwAlphaColors, unsigned char *rgbSource)
{
    LOG_INCOMPLETE_FUNCTION()

    TextureListRecord *pRecord = (TextureListRecord *)pvTextureInfo;
    unsigned char *pvDestination;
    int iSourceHeight;
    int iColumnCount;
    int iColumn;
    int iRow;
    int iClearRow;
    int iClearColumn;

    (void)rgwAlphaColors;

    pvDestination = (unsigned char *)pRecord->tSourceInfo.data;
    iSourceHeight = iHeight;

    if (iHeight == -1)
    {
        iSourceHeight = pRecord->dwSourceHeight;
    }

    iColumnCount = pRecord->dwSourceWidth / pRecord->dwSourceColumnStep;
    recTextureCounters2CA27C.dwCounter8 += iColumnCount
            * (pRecord->dwTextureHeight - pRecord->dwSourceHeight / pRecord->dwSourceRowStep);
    recTextureCounters2CA27C.dwCounter8 += pRecord->dwTextureHeight
            * (pRecord->dwTextureWidth - iColumnCount);

    for (iColumn = 0; iColumn < pRecord->dwSourceWidth; iColumn += pRecord->dwSourceColumnStep)
    {
        for (iRow = 0; iRow < pRecord->dwSourceHeight; iRow += pRecord->dwSourceRowStep)
        {
            *pvDestination = rgbSource[iRow];
            ++pvDestination;
        }

        for (iClearRow = iRow / pRecord->dwSourceRowStep; iClearRow < pRecord->dwTextureHeight; ++iClearRow)
        {
            *pvDestination = 0;
            ++pvDestination;
        }

        rgbSource += iSourceHeight * pRecord->dwSourceColumnStep;
    }

    for (iClearColumn = iColumn / pRecord->dwSourceColumnStep; iClearColumn < pRecord->dwTextureWidth;
            ++iClearColumn)
    {
        memset(pvDestination, 0, (size_t)pRecord->dwTextureHeight);
        pvDestination += pRecord->dwTextureHeight;
    }
}

// Address: 0x000E5BE8
void TextureUploadAlpha16Bit(void *pvTextureInfo, int iHeight, unsigned short *rgwAlphaColors, unsigned char *rgbSource)
{
    LOG_INCOMPLETE_FUNCTION()

    TextureListRecord *pRecord = (TextureListRecord *)pvTextureInfo;
    unsigned short *pwDestination;
    int iSourceHeight;
    int iColumnCount;
    int iColumn;
    int iRow;
    int iClearRow;
    int iClearColumn;

    pwDestination = (unsigned short *)pRecord->tSourceInfo.data;
    iSourceHeight = iHeight;

    if (iHeight == -1)
    {
        iSourceHeight = pRecord->dwSourceHeight;
    }

    iColumnCount = pRecord->dwSourceWidth / pRecord->dwSourceColumnStep;
    recTextureCounters2CA27C.dwCounter8 += iColumnCount
            * (pRecord->dwTextureHeight - pRecord->dwSourceHeight / pRecord->dwSourceRowStep);
    recTextureCounters2CA27C.dwCounter8 += pRecord->dwTextureHeight
            * (pRecord->dwTextureWidth - iColumnCount);

    for (iColumn = 0; iColumn < pRecord->dwSourceWidth; iColumn += pRecord->dwSourceColumnStep)
    {
        for (iRow = 0; iRow < pRecord->dwSourceHeight; iRow += pRecord->dwSourceRowStep)
        {
            *pwDestination = (unsigned short)((rgwAlphaColors[rgbSource[iRow] >> 1] >> 1)
                    | FXTEX_ALPHA_OPAQUE);
            ++pwDestination;
        }

        for (iClearRow = iRow / pRecord->dwSourceRowStep; iClearRow < pRecord->dwTextureHeight; ++iClearRow)
        {
            *pwDestination = 0;
            ++pwDestination;
        }

        rgbSource += iSourceHeight * pRecord->dwSourceColumnStep;
    }

    for (iClearColumn = iColumn / pRecord->dwSourceColumnStep; iClearColumn < pRecord->dwTextureWidth;
            ++iClearColumn)
    {
        memset(pwDestination, 0, 2 * (size_t)pRecord->dwTextureHeight);
        pwDestination += pRecord->dwTextureHeight;
    }
}

// Address: 0x000E5D14
void TextureUploadIndexedAlpha16Bit(void *pvTextureInfo, int iHeight, unsigned char *rgbSource, unsigned short *rgwAlphaColors)
{
    LOG_INCOMPLETE_FUNCTION()

    TextureListRecord *pRecord = (TextureListRecord *)pvTextureInfo;
    unsigned short *pwDestination;
    int iSourceHeight;
    int iColumnCount;
    int iColumn;
    int iRow;
    int iClearRow;
    int iClearColumn;

    pwDestination = (unsigned short *)pRecord->tSourceInfo.data;
    iSourceHeight = iHeight;

    if (iHeight == -1)
    {
        iSourceHeight = pRecord->dwSourceHeight;
    }

    iColumnCount = pRecord->dwSourceWidth / pRecord->dwSourceColumnStep;
    recTextureCounters2CA27C.dwCounter8 += iColumnCount
            * (pRecord->dwTextureHeight - pRecord->dwSourceHeight / pRecord->dwSourceRowStep);
    recTextureCounters2CA27C.dwCounter8 += pRecord->dwTextureHeight
            * (pRecord->dwTextureWidth - iColumnCount);

    for (iColumn = 0; iColumn < pRecord->dwSourceWidth; iColumn += pRecord->dwSourceColumnStep)
    {
        for (iRow = 0; iRow < pRecord->dwSourceHeight; iRow += pRecord->dwSourceRowStep)
        {
            *pwDestination = (unsigned short)(rgwAlphaColors[rgbSource[iRow]] | FXTEX_ALPHA_OPAQUE);
            ++pwDestination;
        }

        for (iClearRow = iRow / pRecord->dwSourceRowStep; iClearRow < pRecord->dwTextureHeight; ++iClearRow)
        {
            *pwDestination = 0;
            ++pwDestination;
        }

        rgbSource += iSourceHeight * pRecord->dwSourceColumnStep;
    }

    for (iClearColumn = iColumn / pRecord->dwSourceColumnStep; iClearColumn < pRecord->dwTextureWidth;
            ++iClearColumn)
    {
        memset(pwDestination, 0, 2 * (size_t)pRecord->dwTextureHeight);
        pwDestination += pRecord->dwTextureHeight;
    }
}

// Address: 0x000E5E2C
void TextureUpload16Bit(void *pvTextureInfo, int iHeight, unsigned short *rgwSource, unsigned short *rgwAlphaColors)
{
    LOG_INCOMPLETE_FUNCTION()

    TextureListRecord *pRecord = (TextureListRecord *)pvTextureInfo;
    unsigned short *pwDestination;
    int iSourceHeight;
    int iColumnCount;
    int iColumn;
    int iRow;
    int iClearRow;
    int iClearColumn;

    (void)rgwAlphaColors;

    pwDestination = (unsigned short *)pRecord->tSourceInfo.data;
    iSourceHeight = iHeight;

    if (iHeight == -1)
    {
        iSourceHeight = pRecord->dwSourceHeight;
    }

    iColumnCount = pRecord->dwSourceWidth / pRecord->dwSourceColumnStep;
    recTextureCounters2CA27C.dwCounter8 += iColumnCount
            * (pRecord->dwTextureHeight - pRecord->dwSourceHeight / pRecord->dwSourceRowStep);
    recTextureCounters2CA27C.dwCounter8 += pRecord->dwTextureHeight
            * (pRecord->dwTextureWidth - iColumnCount);

    for (iColumn = 0; iColumn < pRecord->dwSourceWidth; iColumn += pRecord->dwSourceColumnStep)
    {
        for (iRow = 0; iRow < pRecord->dwSourceHeight; iRow += pRecord->dwSourceRowStep)
        {
            *pwDestination = (unsigned short)(rgwSource[iRow] | FXTEX_ALPHA_OPAQUE);
            ++pwDestination;
        }

        for (iClearRow = iRow / pRecord->dwSourceRowStep; iClearRow < pRecord->dwTextureHeight; ++iClearRow)
        {
            *pwDestination = 0;
            ++pwDestination;
        }

        rgwSource += iSourceHeight * pRecord->dwSourceColumnStep;
    }

    for (iClearColumn = iColumn / pRecord->dwSourceColumnStep; iClearColumn < pRecord->dwTextureWidth;
            ++iClearColumn)
    {
        memset(pwDestination, 0, 2 * (size_t)pRecord->dwTextureHeight);
        pwDestination += pRecord->dwTextureHeight;
    }
}

// Address: 0x000E6C54
int AcquireTextureRecord(int iHeightClass, int iWidthClass, int iFlags)
{
    LOG_INCOMPLETE_FUNCTION()

    TextureListRecord *pRecord;
    int iRecordIndex;
    int iHeight;
    int iWidth;
    int iRatio;
    int iTexelMultiplier;
    int dwTexelCount;
    int iMaxSize;
    GrLOD_t iLodClass;
    double fScaleS;
    double fScaleT;
    char *pvTextureMemory;

    if (iHeightClass > FXTEX_MAX_SIZE_CLASS || iWidthClass > FXTEX_MAX_SIZE_CLASS)
    {
        return -1;
    }

    iRecordIndex = 0;
    while (iRecordIndex < rec3dfxTextureList2CA2C4.dwCount
            && rec3dfxTextureList2CA2C4.rgRecords[iRecordIndex].dwReferenceCount != 0)
    {
        iRecordIndex++;
    }

    if (iRecordIndex == rec3dfxTextureList2CA2C4.dwCount)
    {
        rec3dfxTextureList2CA2C4.dwCount++;
    }

    pRecord = &rec3dfxTextureList2CA2C4.rgRecords[iRecordIndex];

#if defined(_DEBUG)
    if (iRecordIndex < rec3dfxTextureList2CA2C4.dwCount
        && pRecord->dwOffset28 > FXTEX_RECORD_STATE_ACQUIRED)
    {
        Log("GENERAL.LOG",
            "ACQ rec=%d prevname=%d prevclass=%d prevrefs=%d classh=%d classw=%d listcount=%d",
            iRecordIndex, pRecord->dwOffset28, pRecord->dwSizeClass, pRecord->dwReferenceCount,
            iHeightClass, iWidthClass, rec3dfxTextureList2CA2C4.dwCount);
    }
#endif

    iHeight = 1 << iHeightClass;
    iWidth = 1 << iWidthClass;

    pRecord->fltTextureScale = 1.0f;
    pRecord->fltScaleS = 1.0f;
    pRecord->fltScaleT = 1.0f;

    if (iHeight < iWidth)
    {
        iRatio = iWidth / iHeight;

        switch (iRatio)
        {
        case 1:
            pRecord->fltScaleS = 1.0f;
            pRecord->iAspectRatio = GR_ASPECT_1x1;
            break;

        case 2:
            pRecord->fltScaleS = 0.5f;
            pRecord->iAspectRatio = GR_ASPECT_1x2;
            break;

        case 4:
            pRecord->fltScaleS = 0.25f;
            pRecord->iAspectRatio = GR_ASPECT_1x4;
            break;

        case 8:
            pRecord->fltScaleS = 0.125f;
            pRecord->iAspectRatio = GR_ASPECT_1x8;
            break;

        case 16:
        case 32:
        case 64:
        case 128:
        case 256:
            pRecord->fltScaleS = 0.125f;
            pRecord->iAspectRatio = GR_ASPECT_1x8;
            iHeight = iWidth / 8;
            break;

        default:
            break;
        }
    }
    else
    {
        iRatio = iHeight / iWidth;

        switch (iRatio)
        {
        case 1:
            pRecord->fltScaleT = 1.0f;
            pRecord->iAspectRatio = GR_ASPECT_1x1;
            break;

        case 2:
            pRecord->fltScaleT = 0.5f;
            pRecord->iAspectRatio = GR_ASPECT_2x1;
            break;

        case 4:
            pRecord->fltScaleT = 0.25f;
            pRecord->iAspectRatio = GR_ASPECT_4x1;
            break;

        case 8:
            pRecord->fltScaleT = 0.125f;
            pRecord->iAspectRatio = GR_ASPECT_8x1;
            break;

        case 16:
        case 32:
        case 64:
        case 128:
        case 256:
            pRecord->fltScaleT = 0.125f;
            pRecord->iAspectRatio = GR_ASPECT_8x1;
            iWidth = iHeight / 8;
            break;

        default:
            break;
        }
    }

    pRecord->dwReferenceCount = 1;
    pRecord->dwTextureHeight = iHeight;
    pRecord->dwTextureWidth = iWidth;

    if (iFlags != 0)
    {
        iTexelMultiplier = 2;
    }
    else
    {
        iTexelMultiplier = 1;
    }

    dwTexelCount = iTexelMultiplier * iWidth * iHeight;
    pRecord->dwSizeClass = dwTexelCount;

    switch (dwTexelCount)
    {
    case 1:
    case 2:
    case 4:
    case 8:
        pRecord->dwSizeClass = 3;
        break;

    case 16:
        pRecord->dwSizeClass = 4;
        break;

    case 32:
        pRecord->dwSizeClass = 5;
        break;

    case 64:
        pRecord->dwSizeClass = 6;
        break;

    case 128:
        pRecord->dwSizeClass = 7;
        break;

    case 256:
        pRecord->dwSizeClass = 8;
        break;

    case 512:
        pRecord->dwSizeClass = 9;
        break;

    case 1024:
        pRecord->dwSizeClass = 10;
        break;

    case 2048:
        pRecord->dwSizeClass = 11;
        break;

    case 4096:
        pRecord->dwSizeClass = 12;
        break;

    case 8192:
        pRecord->dwSizeClass = 13;
        break;

    case 16384:
        pRecord->dwSizeClass = 14;
        break;

    case 32768:
        pRecord->dwSizeClass = 15;
        break;

    case 65536:
        pRecord->dwSizeClass = 16;
        break;

    case 131072:
        pRecord->dwSizeClass = 17;
        break;

    default:
        break;
    }

    pRecord->dwOffset20 = 0;
    pRecord->dwTextureAddress = -1;
    pRecord->dwOffset28 = FXTEX_RECORD_STATE_ACQUIRED;
    pRecord->dwGroupMask = 0;
    pRecord->dwAnimationFrame = -1;
    pRecord->dwChainCount = 1;
    pRecord->dwAnimationStep = 0;
    pRecord->dwAnimationTimer = 0;
    pRecord->dwTextureIndex = -1;

    if (iFlags != 0)
    {
        pRecord->dwChromakeyValue = 0;
    }
    else
    {
        pRecord->dwChromakeyValue = rgPaletteBlocks226BE4[i3dfxPalette24AA68].rgDwords[1];
    }

    pRecord->dwSourceRowStep = 1;
    pRecord->dwSourceColumnStep = 1;
    pRecord->dwSourceWidth = iWidth;
    pRecord->dwSourceHeight = iHeight;

    if (iHeight >= iWidth)
    {
        iMaxSize = iHeight;
    }
    else
    {
        iMaxSize = iWidth;
    }

    switch (iMaxSize)
    {
    case 256:
        iLodClass = GR_LOD_256;
        break;

    case 128:
        iLodClass = GR_LOD_128;
        break;

    case 64:
        iLodClass = GR_LOD_64;
        break;

    case 32:
        iLodClass = GR_LOD_32;
        break;

    case 16:
        iLodClass = GR_LOD_16;
        break;

    case 8:
        iLodClass = GR_LOD_8;
        break;

    case 4:
        iLodClass = GR_LOD_4;
        break;

    case 2:
        iLodClass = GR_LOD_2;
        break;

    case 1:
        iLodClass = GR_LOD_1;
        break;

    default:
        iLodClass = pRecord->iLodClass;
        break;
    }

    pRecord->iLodClass = iLodClass;

    if (iFlags != 0)
    {
        pRecord->iTextureFormat = FXTEX_TEXTURE_FORMAT_16BIT;
    }
    else
    {
        pRecord->iTextureFormat = FXTEX_TEXTURE_FORMAT_8BIT;
    }

    pRecord->tSourceInfo.smallLod = pRecord->iLodClass;
    pRecord->tSourceInfo.largeLod = pRecord->iLodClass;
    pRecord->tSourceInfo.aspectRatio = pRecord->iAspectRatio;
    pRecord->tSourceInfo.format = pRecord->iTextureFormat;

    fScaleS = (double)(pRecord->dwSourceHeight / pRecord->dwSourceRowStep) / (double)pRecord->dwTextureHeight
            * FXTEX_TEXTURE_SCALE / (double)pRecord->dwSourceHeight;
    fScaleT = FXTEX_TEXTURE_SCALE * ((double)(pRecord->dwSourceWidth / pRecord->dwSourceColumnStep)
            / (double)pRecord->dwTextureWidth) / (double)pRecord->dwSourceWidth;
    pRecord->fltScaleS = (float)(fScaleS * pRecord->fltScaleS);
    pRecord->fltScaleT = (float)(fScaleT * pRecord->fltScaleT);

    pvTextureMemory = (char *)pfnAllocateMemory1A7DCC((size_t)(1 << pRecord->dwSizeClass));
    pRecord->tSourceInfo.data = pvTextureMemory;

    if (pvTextureMemory == NULL)
    {
        return -1;
    }

    b3dfxTexturePathState1A8148 = TRUE;
    recTextureCounters3311AC.dwCounter8 += 1 << pRecord->dwSizeClass;
    recTextureCounters3311AC.dwCounter0++;
    return iRecordIndex;
}

// Address: 0x000E7318
int SetupTextureTile(int iRecordIndex, int iSourceHeight, int iHeight, int iSourceWidth, unsigned char *rgbSource, unsigned short *rgwAlphaColors, int iFormat)
{
    LOG_INCOMPLETE_FUNCTION()

    TextureListRecord *pRecord = &rec3dfxTextureList2CA2C4.rgRecords[iRecordIndex];
    int iChromakeyValue;
    double fScaleT;

    if (iSourceHeight > pRecord->dwTextureHeight || iSourceWidth > pRecord->dwTextureWidth)
    {
        return 0;
    }

    pRecord->fltTextureScale = 1.0f;
    pRecord->fltScaleS = 1.0f;
    pRecord->fltScaleT = 1.0f;
    pRecord->dwSourceWidth = iSourceWidth;
    pRecord->dwSourceHeight = iSourceHeight;

    switch (pRecord->iAspectRatio)
    {
    case 0:
        pRecord->fltScaleT = 0.125f;
        break;

    case 1:
        pRecord->fltScaleT = 0.25f;
        break;

    case 2:
        pRecord->fltScaleT = 0.5f;
        break;

    case 4:
        pRecord->fltScaleS = 0.5f;
        break;

    case 5:
        pRecord->fltScaleS = 0.25f;
        break;

    case 6:
        pRecord->fltScaleS = 0.125f;
        break;

    default:
        break;
    }

    if (iFormat == 3)
    {
        iChromakeyValue = 0;
    }
    else if (iFormat != 0)
    {
        int iColor = (int)*rgwAlphaColors;
        IntColor recColor;
        recColor.iRed = iColor & 0xF800;
        recColor.iGreen = iColor & 0x7C0;
        recColor.iBlue = iColor & 0x3E;

        iChromakeyValue = (((recColor.iRed >> 13) | (recColor.iRed >> 8)) << 16)
                        | (((recColor.iGreen >> 8) | (recColor.iGreen >> 3)) << 8)
                        | ((4 * recColor.iBlue) >> 5)
                        | (4 * recColor.iBlue);
    }
    else
    {
        iChromakeyValue = rgPaletteBlocks226BE4[i3dfxPalette24AA68].rgDwords[1];
    }

    rec3dfxTextureList2CA2C4.rgRecords[rec3dfxTextureList2CA2C4.dwCount].dwChromakeyValue = iChromakeyValue;

    fScaleT = FXTEX_TEXTURE_SCALE * ((double)(pRecord->dwSourceWidth / pRecord->dwSourceColumnStep) / (double)pRecord->dwTextureWidth)
            / (double)pRecord->dwSourceWidth * pRecord->fltScaleT;
    pRecord->fltScaleS = (float)((double)(pRecord->dwSourceHeight / pRecord->dwSourceRowStep) / (double)pRecord->dwTextureHeight
            * FXTEX_TEXTURE_SCALE / (double)pRecord->dwSourceHeight * pRecord->fltScaleS);
    pRecord->fltScaleT = (float)fScaleT;

    switch (iFormat)
    {
    case 0:
        TextureUpload8Bit(pRecord, iHeight, rgwAlphaColors, rgbSource);
        break;

    case 1:
        TextureUploadAlpha16Bit(pRecord, iHeight, rgwAlphaColors, rgbSource);
        break;

    case 2:
        TextureUploadIndexedAlpha16Bit(pRecord, iHeight, rgbSource, rgwAlphaColors);
        break;

    case 3:
        TextureUpload16Bit(pRecord, iHeight, (unsigned short *)rgbSource, rgwAlphaColors);
        break;

    default:
        break;
    }

    if (pRecord->dwTextureAddress != -1)
    {
        grTexDownloadMipMap(0, (FxU32)pRecord->dwTextureAddress, FXTEX_EVEN_ODD_BOTH, &pRecord->tSourceInfo);
    }

    return -1;
}

// Address: 0x000E7C30
// Address: 0x000E7C30
void *GetTextureRecordTextureData(int iRecord)
{
    LOG_INCOMPLETE_FUNCTION()

    return rec3dfxTextureList2CA2C4.rgRecords[iRecord].tSourceInfo.data;
}

// Address: 0x000E7C58
// Address: 0x000E7C58
float GetTextureRecordScaleS(int iRecord)
{
    LOG_INCOMPLETE_FUNCTION()

    return rec3dfxTextureList2CA2C4.rgRecords[iRecord].fltScaleS;
}

// Address: 0x000E7C6C
// Address: 0x000E7C6C
float GetTextureRecordScaleT(int iRecord)
{
    LOG_INCOMPLETE_FUNCTION()

    return rec3dfxTextureList2CA2C4.rgRecords[iRecord].fltScaleT;
}

// Address: 0x000E7C80
// Address: 0x000E7C80
int GetTextureRecordSourceHeight(int iRecord)
{
    LOG_INCOMPLETE_FUNCTION()

    return rec3dfxTextureList2CA2C4.rgRecords[iRecord].dwSourceHeight;
}

// Address: 0x000E7C94
// Address: 0x000E7C94
int GetTextureRecordSourceWidth(int iRecord)
{
    LOG_INCOMPLETE_FUNCTION()

    return rec3dfxTextureList2CA2C4.rgRecords[iRecord].dwSourceWidth;
}

// Address: 0x000BD918
void AddFontGlyphTexture(void *pvGlyph, FontBlock *pvFont, int iGlyph, char *strFontName)
{
    LOG_INCOMPLETE_FUNCTION()

    char rgbGlyphMask[FXTEX_GLYPH_MASK_SIZE];
    char strTextureName[16];
    int iNameLength;
    int iNameHash;
    int iRecordIndex;
    int iPixelCount;
    int16_t wWidthClass;
    int16_t wHeightClass;
    unsigned short wGlyphWidth;
    unsigned short wGlyphHeight;
    unsigned char *pvSource;
    unsigned char *pvTarget;

    strcpy(strTextureName, GetUppercaseFileName(strFontName));
    iNameLength = (int)strlen(strTextureName);
    if (iNameLength > FXTEX_NAME_LENGTH)
    {
        iNameLength = FXTEX_NAME_LENGTH;
    }
    strTextureName[iNameLength] = '\0';
    strTextureName[iNameLength - 1] = 'A';
    iNameHash = TextureNameHash(strTextureName);

    wGlyphWidth = (unsigned short)pvFont->rgwGlyphWidth[iGlyph];
    wGlyphHeight = (unsigned short)pvFont->rgwGlyphHeight[iGlyph];
    GetTextureSizeClass(wGlyphWidth, wGlyphHeight, &wHeightClass, &wWidthClass);
    iRecordIndex = AcquireTextureRecord(wWidthClass, wHeightClass, 0);
    rec3dfxTextureList2CA2C4.rgRecords[iRecordIndex].dwOffset28 = iNameHash + (unsigned short)iGlyph;
    if (iRecordIndex == -1)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "fxtex.c");
        SysExit(12);
    }

    pvFont->rgiGlyphTexture[iGlyph] = iRecordIndex;

    if (bVideoFlag200A58 != 0)
    {
        pvSource = (unsigned char *)pvGlyph;
        pvTarget = (unsigned char *)rgbGlyphMask;
        iPixelCount = wGlyphWidth * wGlyphHeight;
        while (--iPixelCount != -1)
        {
            if (*pvSource != 0)
            {
                *pvTarget = (unsigned char)bVideoFlag200A58;
            }
            else
            {
                *pvTarget = 0;
            }
            pvTarget++;
            pvSource++;
        }

        SetupTextureTile(pvFont->rgiGlyphTexture[iGlyph], wGlyphWidth, wGlyphWidth, wGlyphHeight,
            (unsigned char *)rgbGlyphMask, NULL, 0);
    }
    else
    {
        SetupTextureTile(pvFont->rgiGlyphTexture[iGlyph], wGlyphWidth, wGlyphWidth, wGlyphHeight,
            (unsigned char *)pvGlyph, NULL, 0);
    }
}

// Address: 0x000BE30C
// Address: 0x000BE30C
void ReleaseUnreferencedTextures(void)
{
    LOG_INCOMPLETE_FUNCTION()

    TextureListRecord *pRecord;
    int i;
#if defined(_DEBUG)
    int iReleased = 0;
#endif

    for (i = 0; i < rec3dfxTextureList2CA2C4.dwCount; i++)
    {
        pRecord = &rec3dfxTextureList2CA2C4.rgRecords[i];
        if (pRecord->dwReferenceCount == 1 && pRecord->dwGroupMask != 0)
        {
            ReleaseTexture(i);
#if defined(_DEBUG)
            iReleased++;
#endif
        }
    }

#if defined(_DEBUG)
    Log("GENERAL.LOG", "SWEEP listcount=%d released=%d", rec3dfxTextureList2CA2C4.dwCount, iReleased);
#endif

    BindTextures();
}

// Address: 0x000E7FC4
// Address: 0x000E7FC4
int DeleteTexture(int iRecord)
{
    LOG_INCOMPLETE_FUNCTION()

    TextureListRecord *pBaseRecord = &rec3dfxTextureList2CA2C4.rgRecords[iRecord];
    TextureListRecord *pChainRecord;
    int iChainCount;
    int i;

#if defined(_DEBUG)
    Log("GENERAL.LOG", "DEL rec=%d refs=%d chain=%d state=%d class=%d block=%d listcount=%d",
        iRecord, pBaseRecord->dwReferenceCount, pBaseRecord->dwChainCount, pBaseRecord->dwOffset28,
        pBaseRecord->dwSizeClass, pBaseRecord->tSourceInfo.data != NULL ? 1 : 0,
        rec3dfxTextureList2CA2C4.dwCount);
#endif

    if (pBaseRecord->dwReferenceCount <= 0)
    {
        if (bTextureWarningState1A8140 != FALSE)
        {
            printf("Warning: Attempt to delete invalid texture! (Tex:%d)\n", iRecord);
        }

        return 0;
    }

    iChainCount = pBaseRecord->dwChainCount;
    for (i = 0; i < iChainCount; i++)
    {
        pChainRecord = &rec3dfxTextureList2CA2C4.rgRecords[iRecord + i];
        pfnFreeMemory1A7DD0(pChainRecord->tSourceInfo.data);
        recTextureCounters3311AC.dwCounter0--;
        recTextureCounters3311AC.dwCounter8 -= 1 << (unsigned char)pChainRecord->dwSizeClass;
        memset(pChainRecord, 0, FXTEX_RECORD_SIZE);
        pBaseRecord->dwOffset28 = -1;
        b3dfxTexturePathState1A8148 = TRUE;
    }

    return -1;
}

// Address: 0x000E7E1C
void ClearTextureList(void)
{
    LOG_INCOMPLETE_FUNCTION()

    int iRecordIndex;

    for (iRecordIndex = 0; iRecordIndex < rec3dfxTextureList2CA2C4.dwCount; iRecordIndex++)
    {
        if (rec3dfxTextureList2CA2C4.rgRecords[iRecordIndex].tSourceInfo.data != NULL)
        {
            pfnFreeMemory1A7DD0(rec3dfxTextureList2CA2C4.rgRecords[iRecordIndex].tSourceInfo.data);
        }
    }

#if defined(_DEBUG)
    Log("GENERAL.LOG", "CLEAR listcount=%d", rec3dfxTextureList2CA2C4.dwCount);
#endif

    memset(&rec3dfxTextureList2CA2C4, 0, FXTEX_LIST_SIZE);
    Clear3dfxBlockDC398();
    recTextureCounters3311AC.dwCounter0 = 0;
    recTextureCounters3311AC.dwCounter8 = 0;
    recTextureCounters2CA27C.dwCounter0 = 0;
    recTextureCounters3311AC.dwCounter4 = 0;
    recTextureCounters2CA27C.dwCounter4 = 0;
    recTextureCounters2CA27C.dwCounter8 = 0;
    b3dfxTexturePathState1A8148 = TRUE;
    memset(rgdw3dfxTextureCache24A980, 0, FXTEX_CACHE_SIZE);
}

// Address: 0x000E7EB0
// Address: 0x000E7EB0
int ReleaseTexture(int iRecord)
{
    LOG_INCOMPLETE_FUNCTION()

    TextureListRecord *pBaseRecord = &rec3dfxTextureList2CA2C4.rgRecords[iRecord];
    TextureListRecord *pChainRecord;
    int iChainCount;
    int i;

#if defined(_DEBUG)
    Log("GENERAL.LOG", "REL rec=%d refs=%d chain=%d state=%d class=%d block=%d listcount=%d",
        iRecord, pBaseRecord->dwReferenceCount, pBaseRecord->dwChainCount, pBaseRecord->dwOffset28,
        pBaseRecord->dwSizeClass, pBaseRecord->tSourceInfo.data != NULL ? 1 : 0,
        rec3dfxTextureList2CA2C4.dwCount);
#endif

    if (pBaseRecord->dwReferenceCount <= 0)
    {
        return 0;
    }

    pBaseRecord->dwReferenceCount--;
    if (pBaseRecord->dwReferenceCount < 2)
    {
        pBaseRecord->dwReferenceCount = 0;
    }

    if (pBaseRecord->dwReferenceCount != 0)
    {
        return 0;
    }

    iChainCount = pBaseRecord->dwChainCount;
    if (iChainCount > 0)
    {
        for (i = 0; i < iChainCount; i++)
        {
            pChainRecord = &rec3dfxTextureList2CA2C4.rgRecords[iRecord + i];
            pfnFreeMemory1A7DD0(pChainRecord->tSourceInfo.data);
            recTextureCounters3311AC.dwCounter0--;
            recTextureCounters3311AC.dwCounter8 -= 1 << (unsigned char)pChainRecord->dwSizeClass;
            memset(pChainRecord, 0, FXTEX_RECORD_SIZE);
            pBaseRecord->dwOffset28 = -1;
        }
    }

    b3dfxTexturePathState1A8148 = TRUE;
    return -1;
}

// Address: 0x000E80B8
void BindTextures(void)
{
    LOG_INCOMPLETE_FUNCTION()

    TextureSizeClassWeight rgSizeWeights[FXTEX_SIZE_CLASS_COUNT];
    ThreedfxTextureSizeClass *ptSizeClass;
    TextureListRecord *ptRecord;
    float fTotal;
    float fAvailable;
    float fWeight;
    int iSizeClass;
    int iBestClass;
    int iRecordIndex;
    int iNextRecord;
    int iChainCount;
    int iTextureIndex;
    int iTextureBytes;
    FxU32 iTextureAddress;
    FxU32 iMemoryEnd;
    int iDownloadCount;
    int iDownloaded;
    int bDownload;

    if (b3dfxTexturePathState1A8148 == FALSE)
    {
        return;
    }

    b3dfxTexturePathState1A8148 = FALSE;
    dw3dfxCurrentTexture24A9E8 = -1;
    dw3dfxAnimationFrame24A9F4 = -1;

    for (iSizeClass = 0; iSizeClass < FXTEX_SIZE_CLASS_COUNT; iSizeClass++)
    {
        ptSizeClass = &rec3dfxTextureBindTables205DE4.rgSizeClass[iSizeClass + 1];
        ptSizeClass->dwHead = -1;
        ptSizeClass->dwTail = -1;
        rgSizeWeights[iSizeClass].fChainCount = 0.0f;
        ptSizeClass->dwCount = 0;
        rgSizeWeights[iSizeClass].fShare = 0.0f;
    }

    fTotal = 0.0f;

    for (iRecordIndex = 0; iRecordIndex < rec3dfxTextureList2CA2C4.dwCount; iRecordIndex++)
    {
        ptRecord = &rec3dfxTextureList2CA2C4.rgRecords[iRecordIndex];

        if (ptRecord->dwReferenceCount != 0)
        {
            ptRecord->dwAnimationFrame = -1;
            ptRecord->dwTextureIndex = -1;
            iChainCount = ptRecord->dwChainCount;
            ptRecord->dwTextureAddress = -1;

            if (iChainCount != -1)
            {
                rgSizeWeights[ptRecord->dwSizeClass].fShare += 1.0f;

                if (ptRecord->dwOffset20 != 0)
                {
                    rgSizeWeights[ptRecord->dwSizeClass].fChainCount += 1.0f;
                }

                fTotal += (float)(1 << (int)(unsigned char)ptRecord->dwSizeClass);
            }
        }
    }

#if defined(MODERN_WINDOWS) && defined(GLIDE_TEXTURE_MEMORY_MB)
    fAvailable = (float)(GLIDE_TEXTURE_MEMORY_MB * 1024 * 1024);
#else
    fAvailable = (float)(grTexMaxAddress(0) - grTexMinAddress(0));
#endif

    for (iSizeClass = 0; iSizeClass < FXTEX_SIZE_CLASS_COUNT; iSizeClass++)
    {
        rgSizeWeights[iSizeClass].fShare
            = (float)((int)rgSizeWeights[iSizeClass].fShare << iSizeClass) / fTotal;
    }

    AdjustTextureSizeClassWeights(rgSizeWeights);

    for (iSizeClass = 0; iSizeClass < FXTEX_SIZE_CLASS_COUNT; iSizeClass++)
    {
        fWeight = rgSizeWeights[iSizeClass].fShare * fAvailable / (float)(1 << iSizeClass);
        rgSizeWeights[iSizeClass].fShare = fWeight;

        if (fWeight < 0.0f)
        {
            fWeight = 1.0f;
        }

        if (fWeight < rgSizeWeights[iSizeClass].fChainCount)
        {
            fWeight = rgSizeWeights[iSizeClass].fChainCount;
        }

        rgSizeWeights[iSizeClass].fShare = (float)(int)(fWeight + 0.5);
    }

    fTotal = 0.0f;

    for (iSizeClass = 0; iSizeClass < FXTEX_SIZE_CLASS_COUNT; iSizeClass++)
    {
        fTotal += (float)(1 << iSizeClass) * rgSizeWeights[iSizeClass].fShare;
    }

    while (fTotal >= fAvailable)
    {
        iBestClass = 0;

        for (iRecordIndex = 1; iRecordIndex < FXTEX_SIZE_CLASS_COUNT; iRecordIndex++)
        {
            if (rgSizeWeights[iRecordIndex].fShare > rgSizeWeights[iBestClass].fShare)
            {
                iBestClass = iRecordIndex;
            }
        }

        rgSizeWeights[iBestClass].fShare += -1.0;
        fTotal -= (float)(1 << iBestClass);
    }

    iTextureAddress = grTexMinAddress(0);
    iMemoryEnd = grTexMinAddress(0) + FXTEX_TEXTURE_MEMORY_SIZE;
    iTextureIndex = 0;

    for (iSizeClass = 0; iSizeClass < FXTEX_SIZE_CLASS_COUNT; iSizeClass++)
    {
        if (rgSizeWeights[iSizeClass].fShare < 1.0f)
        {
            continue;
        }

        iRecordIndex = 0;

        while (rec3dfxTextureList2CA2C4.rgRecords[iRecordIndex].dwReferenceCount == 0
            || rec3dfxTextureList2CA2C4.rgRecords[iRecordIndex].dwSizeClass != iSizeClass)
        {
            iRecordIndex++;
        }

        iDownloadCount = (int)rgSizeWeights[iSizeClass].fShare;

        if (iDownloadCount <= 0)
        {
            continue;
        }

        iTextureBytes = 1 << iSizeClass;
        iDownloaded = 0;

        for (;;)
        {
            ptRecord = &rec3dfxTextureList2CA2C4.rgRecords[iRecordIndex];

            bDownload = iTextureAddress >= iMemoryEnd
                || iTextureAddress + iTextureBytes < iMemoryEnd;

            if (bDownload == FALSE)
            {
                iTextureAddress = iMemoryEnd;
            }
            else
            {
                ptSizeClass = &rec3dfxTextureBindTables205DE4.rgSizeClass[iSizeClass + 1];
                grTexDownloadMipMap(0, iTextureAddress, FXTEX_EVEN_ODD_BOTH, &ptRecord->tSourceInfo);
                ptRecord->dwAnimationFrame = 0;
                ptRecord->dwTextureAddress = (FxU32)iTextureAddress;
                ptRecord->dwTextureIndex = iTextureIndex;
                rec3dfxTextureBindTables205DE4.rgChain[iTextureIndex].dwNext = -1;
                rec3dfxTextureBindTables205DE4.rgChain[iTextureIndex].dwPrev = ptSizeClass->dwTail;
                rec3dfxTextureBindTables205DE4.rgChain[iTextureIndex].dwRecord = iRecordIndex;

                if (ptSizeClass->dwHead == -1)
                {
                    ptSizeClass->dwHead = iTextureIndex;
                }
                else
                {
                    rec3dfxTextureBindTables205DE4.rgChain[ptSizeClass->dwTail].dwNext = iTextureIndex;
                }

                ptSizeClass->dwTail = iTextureIndex;
                ptSizeClass->dwCount++;
                iTextureIndex++;
                iTextureAddress += iTextureBytes;
            }

            iNextRecord = iRecordIndex + 1;

            while (iNextRecord < rec3dfxTextureList2CA2C4.dwCount
                && (rec3dfxTextureList2CA2C4.rgRecords[iNextRecord].dwReferenceCount == 0
                    || rec3dfxTextureList2CA2C4.rgRecords[iNextRecord].dwSizeClass != iSizeClass))
            {
                iNextRecord++;
            }

            if (iNextRecord >= rec3dfxTextureList2CA2C4.dwCount)
            {
                break;
            }

            iRecordIndex = iNextRecord;
            iDownloaded++;

            if (iDownloaded >= iDownloadCount)
            {
                break;
            }
        }
    }
}

// Address: 0x000E7818
// Address: 0x000E7818
int ClearTextureGroup(int iGroup)
{
    LOG_INCOMPLETE_FUNCTION()

    int iMask = (int)(1u << (unsigned char)iGroup);
    int iLeftAlone = 0;
    int iRecord;

    for (iRecord = 0; iRecord < rec3dfxTextureList2CA2C4.dwCount; iRecord++)
    {
        if (rec3dfxTextureList2CA2C4.rgRecords[iRecord].dwReferenceCount != 0 &&
            (iMask & rec3dfxTextureList2CA2C4.rgRecords[iRecord].dwGroupMask) != 0)
        {
            int bLastGroup = (rec3dfxTextureList2CA2C4.rgRecords[iRecord].dwGroupMask & ~iMask) == 0;

            rec3dfxTextureList2CA2C4.rgRecords[iRecord].dwGroupMask &= ~iMask;

            if (bLastGroup)
            {
                rec3dfxTextureList2CA2C4.rgRecords[iRecord].dwReferenceCount = 1;
            }

            if (ReleaseTexture(iRecord) == 0)
            {
                iLeftAlone++;
            }
        }
    }

    return iLeftAlone;
}

// Address: 0x000BDAF8
// Address: 0x000BDAF8
void OpenTextFonts()
{
    LOG_INCOMPLETE_FUNCTION()

    FontBlock *pvNormalFont;
    FontBlock *pvFontBlock;

    if (pvTextFont1A2DE5 != NULL)
    {
        return;
    }

    bVideoFlag200A58 = 0;

    pvNormalFont = OpenFont("FONTS\\FONTNORM.FNT");
    if (pvNormalFont == NULL)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "fxtex.c");
        SysExit(12);
    }

    pvTextFont1A2DE5 = pvNormalFont;
    pvTextFont1A2DE5->recScale.wX = pvNormFont1A2DD5->recScale.wX;
    pvTextFont1A2DE5->recScale.wY = 140;

    pvTextFont1A2DE5->pvNextFont = OpenFont("FONTS\\FONTNORS.FNT");
    if (pvTextFont1A2DE5->pvNextFont == NULL)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "fxtex.c");
        SysExit(12);
    }

    pvTextFont1A2DE5->pvNextFont->recScale.wX = pvNormFont1A2DD5->recScale.wX;
    pvTextFont1A2DE5->pvNextFont->recScale.wY = pvNormFont1A2DD5->recScale.wY;

    pvFontBlock = AllocateMemory(sizeof(FontBlock));
    if (pvFontBlock == NULL)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "fxtex.c");
        SysExit(12);
    }

    memcpy(pvFontBlock, pvNormalFont, sizeof(FontBlock));
    pvLargeTextFont1A2DE9 = pvFontBlock;
    pvLargeTextFont1A2DE9->pvNextFont = pvLargeTextFont1A2DE9;
    pvLargeTextFont1A2DE9->recScale.wX = pvUsedFont1A2DD9->recScale.wX;
    pvLargeTextFont1A2DE9->recScale.wY = 50;

    pvFontBlock = AllocateMemory(sizeof(FontBlock));
    if (pvFontBlock == NULL)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "fxtex.c");
        SysExit(12);
    }

    memcpy(pvFontBlock, pvNormalFont, sizeof(FontBlock));
    pvSmallTextFont1A2DF1 = pvFontBlock;
    pvSmallTextFont1A2DF1->pvNextFont = pvSmallTextFont1A2DF1;
    pvSmallTextFont1A2DF1->recScale.wX = pvFont1A2DDD->recScale.wX;
    pvSmallTextFont1A2DF1->recScale.wY = 20;

    pvFontBlock = OpenFont("FONTS\\FONTSEL.FNT");
    if (pvFontBlock == NULL)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "fxtex.c");
        SysExit(12);
    }

    pvSelTextFont1A2DED = pvFontBlock;
    pvSelTextFont1A2DED->recScale.wX = pvRedSelFont->recScale.wX;
    pvSelTextFont1A2DED->recScale.wY = pvRedSelFont->recScale.wY;

    pvSelTextFont1A2DED->pvNextFont = OpenFont("FONTS\\FONTSELS.FNT");
    if (pvSelTextFont1A2DED->pvNextFont == NULL)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "fxtex.c");
        SysExit(12);
    }

    pvSelTextFont1A2DED->pvNextFont->recScale.wX = pvRedSelFont->recScale.wX;
    pvSelTextFont1A2DED->pvNextFont->recScale.wY = pvRedSelFont->recScale.wY;
}

// Address: 0x000BDD8A
// Address: 0x000BDD8A
void CloseTextFonts()
{
    LOG_INCOMPLETE_FUNCTION()

    if (pvTextFont1A2DE5 != NULL)
    {
        FreeFont(pvTextFont1A2DE5->pvNextFont);
        FreeFont(pvTextFont1A2DE5);
        pvTextFont1A2DE5 = NULL;
        FreeMemory(pvLargeTextFont1A2DE9);
        pvLargeTextFont1A2DE9 = NULL;
        FreeFont(pvSelTextFont1A2DED->pvNextFont);
        FreeFont(pvSelTextFont1A2DED);
        pvSelTextFont1A2DED = NULL;
        FreeMemory(pvSmallTextFont1A2DF1);
        pvSmallTextFont1A2DF1 = NULL;
    }
}

// Address: 0x000E9A70
// Address: 0x000E9A70
void DownloadTextureMipMap(int iRecord)
{
    LOG_INCOMPLETE_FUNCTION()

    TextureListRecord *pRecord = &rec3dfxTextureList2CA2C4.rgRecords[iRecord];

    if (pRecord->dwTextureAddress != -1)
    {
        grTexDownloadMipMap(0, (FxU32)pRecord->dwTextureAddress, FXTEX_EVEN_ODD_BOTH, &pRecord->tSourceInfo);
    }
}

// Address: 0x000E9540
// Address: 0x000E9540
int ResizeTextureRecordFormat(int iRecord, int iFormat)
{
    LOG_INCOMPLETE_FUNCTION()

    TextureListRecord *pRecord = &rec3dfxTextureList2CA2C4.rgRecords[iRecord];
    char *pvTextureMemory;
    int dwSizeClass;
    int dwByteCount;
    int iByteMultiplier;

    if (pRecord->dwReferenceCount <= 0)
    {
        return FALSE;
    }

    if (iFormat == pRecord->iTextureFormat)
    {
        return TRUE;
    }

    if (iFormat == FXTEX_TEXTURE_FORMAT_8BIT)
    {
        iByteMultiplier = 1;
    }
    else
    {
        iByteMultiplier = 2;
    }

    dwSizeClass = pRecord->dwSizeClass;
    dwByteCount = iByteMultiplier * pRecord->dwTextureHeight * pRecord->dwTextureWidth;
    pRecord->dwSizeClass = dwByteCount;

    switch (dwByteCount)
    {
    case 1:
    case 2:
    case 4:
    case 8:
        pRecord->dwSizeClass = 3;
        break;

    case 16:
        pRecord->dwSizeClass = 4;
        break;

    case 32:
        pRecord->dwSizeClass = 5;
        break;

    case 64:
        pRecord->dwSizeClass = 6;
        break;

    case 128:
        pRecord->dwSizeClass = 7;
        break;

    case 256:
        pRecord->dwSizeClass = 8;
        break;

    case 512:
        pRecord->dwSizeClass = 9;
        break;

    case 1024:
        pRecord->dwSizeClass = 10;
        break;

    case 2048:
        pRecord->dwSizeClass = 11;
        break;

    case 4096:
        pRecord->dwSizeClass = 12;
        break;

    case 8192:
        pRecord->dwSizeClass = 13;
        break;

    case 16384:
        pRecord->dwSizeClass = 14;
        break;

    case 32768:
        pRecord->dwSizeClass = 15;
        break;

    case 65536:
        pRecord->dwSizeClass = 16;
        break;

    case 131072:
        pRecord->dwSizeClass = 17;
        break;

    default:
        break;
    }

    if (dwSizeClass < pRecord->dwSizeClass)
    {
        pfnFreeMemory1A7DD0(pRecord->tSourceInfo.data);
        pvTextureMemory = (char *)pfnAllocateMemory1A7DCC((size_t)(1 << (unsigned char)pRecord->dwSizeClass));
        pRecord->tSourceInfo.data = pvTextureMemory;

        if (pvTextureMemory == NULL)
        {
            memset(pRecord, 0, FXTEX_RECORD_SIZE);
            pRecord->dwOffset28 = -1;
            return FALSE;
        }
    }

    SetTextureFormat(iRecord, iFormat);
    b3dfxTexturePathState1A8148 = TRUE;
    return TRUE;
}

// Address: 0x000E9794
// Address: 0x000E9794
void UploadTextureRecordSource(int iMode, int iRecord, int iX, int iY, int iSourceHeight, int iSourceWidth)
{
    LOG_INCOMPLETE_FUNCTION()

    TextureListRecord *pRecord = &rec3dfxTextureList2CA2C4.rgRecords[iRecord];
    GrLfbInfo_t recLockInfo;
    int *pvDestination;
    int *pvSource;
    int *pvRowSource;
    double fScaleS;
    double fScaleT;
    float fRowCount;
    float fRowStep;
    int iRemainingHeight;
    int iSourceRows;

    (void)iY;

    if (pRecord->dwReferenceCount <= 0)
    {
        return;
    }

    iRemainingHeight = pRecord->dwTextureHeight - iSourceHeight;

    if (iRemainingHeight < 0)
    {
        return;
    }

    if (iSourceWidth > pRecord->dwTextureWidth)
    {
        return;
    }

    if (pRecord->iTextureFormat != GR_TEXFMT_RGB_565)
    {
        return;
    }

    iSourceRows = (iSourceHeight + 1) / 2;
    pvDestination = (int *)pRecord->tSourceInfo.data;
    recLockInfo.size = (int)sizeof(GrLfbInfo_t);

    if (iMode != 0)
    {
        grLfbLock(GR_LFB_READ_ONLY, GR_BUFFER_BACKBUFFER, GR_LFBWRITEMODE_565, GR_ORIGIN_UPPER_LEFT, FXFALSE, &recLockInfo);
    }
    else
    {
        grLfbLock(GR_LFB_READ_ONLY, GR_BUFFER_FRONTBUFFER, GR_LFBWRITEMODE_565, GR_ORIGIN_UPPER_LEFT, FXFALSE, &recLockInfo);
    }

    pvSource = (int *)recLockInfo.lfbPtr + iX / 2;

    for (fRowCount = (float)iSourceWidth; fRowCount != 0.0f; fRowCount += -1.0f)
    {
        pvRowSource = pvSource;

        for (fRowStep = (float)iSourceRows; fRowStep != 0.0f; fRowStep += -1.0f)
        {
            *pvDestination++ = *pvRowSource++;
        }

        pvDestination += iRemainingHeight / 2;
        pvSource += rg3dfxRowDwordTable2496C0[1];
    }

    if (iMode != 0)
    {
        grLfbUnlock(GR_LFB_READ_ONLY, GR_BUFFER_BACKBUFFER);
    }
    else
    {
        grLfbUnlock(GR_LFB_READ_ONLY, GR_BUFFER_FRONTBUFFER);
    }

    pRecord->dwSourceHeight = 2 * iSourceRows;
    pRecord->dwSourceWidth = iSourceWidth;

    fScaleS = (double)(pRecord->dwSourceHeight / pRecord->dwSourceRowStep) / (double)pRecord->dwTextureHeight
            * FXTEX_TEXTURE_SCALE / (double)pRecord->dwSourceHeight;
    fScaleT = FXTEX_TEXTURE_SCALE * ((double)(pRecord->dwSourceWidth / pRecord->dwSourceColumnStep)
            / (double)pRecord->dwTextureWidth) / (double)pRecord->dwSourceWidth;
    pRecord->fltScaleS = (float)(fScaleS * pRecord->fltScaleS);
    pRecord->fltScaleT = (float)(fScaleT * pRecord->fltScaleT);
}
