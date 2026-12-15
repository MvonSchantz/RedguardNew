

#include "redguard.h"
#include "andyvid.h"
#include "3dfx.h"
#include "fileio.h"
#include "fx.h"
#include "fxtex.h"
#include "ini.h"
#include "log.h"
#include "main.h"
#include "memory.h"
#include "system.h"

#include <string.h>
#include <glide.h>

#include "3dlib.h"
#include "3dobjman.h"
#include "camera.h"
#include "candle.h"
#include "collide.h"
#include "compass.h"
#include "console.h"
#include "control.h"
#include "credits.h"
#include "debug.h"
#include "disk.h"
#include "flags.h"
#include "heapman.h"
#include "item.h"
#include "logbook.h"
#include "map.h"
#include "mnuinv.h"
#include "mnumain.h"
#include "mprintf.h"
#include "parse.h"
#include "particle.h"
#include "physics.h"
#include "player.h"
#include "rai.h"
#include "rope.h"
#include "rtx.h"
#include "savegame.h"
#include "session.h"
#include "sky.h"
#include "smacker.h"
#include "speed.h"
#include "tables.h"
#include "task.h"
#include "transfer.h"
#include "usermark.h"
#include "world.h"
#include "xngine.h"
#include "WatcomEmulation.h"
#include "windows.h"
#include "io.h"
#include "sys/stat.h"
#include "direct.h"

#include "bsfile5.h"
#include "video.h"

// Address: 0x00200DB8
static char strsFormattedBuffers[FORMATTED_BUFFER_COUNT][FORMATTED_BUFFER_LENGTH];

// Address: 0x001A6FD6
char *strFormattedBuffer[FORMATTED_BUFFER_COUNT] = {
    strsFormattedBuffers[0],
    strsFormattedBuffers[1],
    strsFormattedBuffers[2],
    strsFormattedBuffers[3]
};

// Address: 0x001A32FC
int iVideoSystemType1A32FC;

// Address: 0x001A3304
int iVideoXResolution1A3304;

// Address: 0x001A3308
int iVideoYResolution1A3308;

// Address: 0x001A3310
int dwVesaVersion1A3310;

// Address: 0x001A3320
int bVbeOpen1A3320;

// Address: 0x001A3324
char *strVbeNotify1A3324;

// Address: 0x001A3329
unsigned char bLinearRefresh1A3329;

// Address: 0x002006F4
void *pvLinearAddress2006F4;

// Address: 0x001A6EBA
unsigned char b3dfxOpen1A6EBA;

// Address: 0x001A6EB6
float fltMaxAlpha1A6EB6 = 255.0f;

// Address: 0x001A6E65
FloatPointXY recScreenScale1A6E65 = { 1.0f, 1.0f };

// Address: 0x001A6E7D
int i3dfxTextState1A6E7D;

// Address: 0x001A6E86
char *pv3dfxDrawTarget1A6E86;

// Address: 0x002006DC
ScreenGeometry2006DC recScreenGeometry2006DC;

// Address: 0x00200718
int i3dfxFlatTexture200718;

// Address: 0x0020072C
int i3dfxTableIndex20072C;

// Address: 0x001A6E82
int iPaletteNumber1A6E82;

// Address: 0x001A6E8E
int dwSkyMode1A6E8E;

// Address: 0x001A6EFD
SceneFogColor1A6EFD recSceneFogColor1A6EFD = { { 128.0f, 128.0f, 128.0f } };


// Address: 0x002006F8
ThreedfxTextScalePair2006F8 rec3dfxTextScalePair2006F8;

// Address: 0x00200A58
char bVideoFlag200A58;

// Address: 0x001AF284
static FontBlock *rgpvFontCache[FONT_CACHE_COUNT];

// Address: 0x000B9D00
int OpenFontSystem(void)
{
    LOG_INCOMPLETE_FUNCTION()

    unsigned char rgbColorTable[PALETTE_COLOR_COUNT * 3];
    int iResolution;

    Log("GENERAL.LOG", "OpenXngine() Initialize the engine");

    if (b3dfxOpen1A6EBA == 0)
    {
        SetDosVideoMode(0x13);
        iResolution = ReadIniFileInt("SYSTEM.INI", "3DFX", "resolution");
        b3dfxOpen1A6EBA = (unsigned char)Open3Dfx(0, iResolution);

        if (b3dfxOpen1A6EBA == 0)
        {
            b3dfxOpen1A6EBA = (unsigned char)Open3Dfx(0, GR_RESOLUTION_640x480);
        }

        if (b3dfxOpen1A6EBA == 0)
        {
            return FALSE;
        }

        recScreenGeometry2006DC.iHeight = rec3dfxBoardSize1A7DE8.iWidth;
        recScreenGeometry2006DC.iWidth = rec3dfxBoardSize1A7DE8.iHeight;
        recScreenScale1A6E65.fltX = (float)recScreenGeometry2006DC.iHeight / THREEDFX_REFERENCE_WIDTH;
        recScreenScale1A6E65.fltY = (float)recScreenGeometry2006DC.iWidth / THREEDFX_REFERENCE_HEIGHT;
        iVideoMode1A3300 = 12;
        SetBufferSwapInterval(1);
        Set3dfxPath(".\\");
        SetTexturePath(".\\");
        SetHazeParameters(0);
        SetSkyParameters(0);
        SetDrawWindowParameters(0.0f, 0.0f, 0, 0);
        SetTextScale(rec3dfxTextScalePair2006F8.iTextScaleA, rec3dfxTextScalePair2006F8.iTextScaleB);
        Log("GENERAL.LOG", "OpenXngine() Initialize texture system");
        SetScreenGeometry(0, 0, (float)recScreenGeometry2006DC.iHeight, (float)recScreenGeometry2006DC.iWidth,
            THREEDFX_GEOMETRY_SCALE);
        ClearTextureList();
        Set3dfxTableValue(i3dfxTableIndex20072C);
        iTextureListValid1A8144 = 1;
        bTextureWarningState1A8140 = FALSE;
        iTextureState1A813C = 1;
        i3dfxTextState1A6E7D = 0;
        LoadColorTable(MakeArtPath("REDGUARD.COL"), 0, 1);
        memset(rgbColorTable, 0, sizeof(rgbColorTable));
        LoadPalette(rgbColorTable, 3);
        SetPalette(1);
        iTextureListValid1A8144 = 0;

        if (iDebugFinalVersion != 0)
        {
            i3dfxFlatTexture200718 = -1;
        }
        else
        {
            char strFlatTextureName[] = "aiflat.bsi";
            i3dfxFlatTexture200718 = LoadTexture(strFlatTextureName, 0);
        }

        iTextureListValid1A8144 = 1;
    }

    bVbeOpen1A3320 = 1;
    pv3dfxDrawTarget1A6E86 = NULL;

    return TRUE;
}

// Address: 0x0002822A
FontBlock *OpenFont(char *strFileName)
{
    LOG_INCOMPLETE_FUNCTION()

    FontBlock fontBlock;
    FontBlock *pvFont;
    unsigned char *pvGlyph;
    FILE *file;
    int iGlyph;
    int iSlot;
    int iFirstCharacter;

    Log("GENERAL.LOG", "OpenFont( %s ) Loading a GX font", strFileName);
    memset(&fontBlock, 0, sizeof(FontBlock));
    file = fopenRedguard(strFileName, "rb");

    if (file == NULL)
    {
        Log("GENERAL.LOG", "OpenFont( %s ) Finished, Error opening file", strFileName);
        strFileAccessError = strFileName;
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "system.c");
        SysExit(16);

        return NULL;
    }

    if (FindChunkSize("FNHD", file) == 0)
    {
        Log("GENERAL.LOG", "OpenFont( %s ) Finished, couldn't find the FNHD chunk", strFileName);
        CloseFile(file);

        return NULL;
    }

    ReadBlock(fontBlock.rgbHeader, FONT_HEADER_SIZE, file);
    fontBlock.wColorFlag = ReadFileShort(file);
    fontBlock.wType = ReadFileShort(file);
    fontBlock.wUnknown36 = ReadFileShort(file);
    fontBlock.recShift.wX = ReadFileShort(file);
    fontBlock.recShift.wY = ReadFileShort(file);
    fontBlock.wMaxWidth = ReadFileShort(file);
    fontBlock.wLineHeight = ReadFileShort(file);
    fontBlock.wFirstCharacter = ReadFileShort(file);
    fontBlock.wGlyphCount = ReadFileShort(file);
    fontBlock.recScale.wX = ReadFileShort(file);
    fontBlock.recScale.wY = ReadFileShort(file);
    fontBlock.wPaletteFlag = ReadFileShort(file);

    if (fontBlock.wPaletteFlag == 0
        || (Log("GENERAL.LOG", "OpenFont( %s ) Allocating a palette", strFileName),
            fontBlock.pvPalette = AllocateMemory(FONT_PALETTE_SIZE),
            ReadChunk("FPAL", (char *)fontBlock.pvPalette, file) != 0)
        || ReadChunk("BPAL", (char *)fontBlock.pvPalette, file) != 0)
    {
        if (fontBlock.wGlyphCount > FONT_GLYPH_COUNT_MAX)
        {
            fontBlock.wGlyphCount = FONT_GLYPH_COUNT_MAX;
        }

        if (FindChunkSize("FBMP", file) == 0)
        {
            Log("GENERAL.LOG", "OpenFont( %s ) Finished, FBMP chunk not found", strFileName);

            if (fontBlock.wPaletteFlag != 0)
            {
                FreeMemory(fontBlock.pvPalette);
            }

            CloseFile(file);

            return NULL;
        }

        for (iGlyph = 0; iGlyph < fontBlock.wGlyphCount; iGlyph++)
        {
            fontBlock.rgwGlyphData[iGlyph] = ReadFileShort(file);
            fontBlock.rgwGlyphX[iGlyph] = ReadFileShort(file);
            fontBlock.rgwGlyphY[iGlyph] = ReadFileShort(file);
            fontBlock.rgwGlyphWidth[iGlyph] = ReadFileShort(file);
            fontBlock.rgwGlyphHeight[iGlyph] = ReadFileShort(file);
            fontBlock.wColorFlag = (int16_t)(unsigned char)bVideoFlag200A58;
            fontBlock.recScale.wX = 255;
            fontBlock.recScale.wY = 255;
            pvGlyph = AllocateMemory((size_t)(fontBlock.rgwGlyphWidth[iGlyph] * fontBlock.rgwGlyphHeight[iGlyph]));
            ReadBlock((char *)pvGlyph, (size_t)(fontBlock.rgwGlyphWidth[iGlyph]
                * fontBlock.rgwGlyphHeight[iGlyph]), file);
            AddFontGlyphTexture(pvGlyph, &fontBlock, iGlyph, strFileName);
            FreeMemory(pvGlyph);
            fontBlock.rgwGlyphX[iGlyph] += fontBlock.recShift.wX;
            fontBlock.rgwGlyphY[iGlyph] += fontBlock.recShift.wY;
        }

        CloseFile(file);
        fontBlock.bValid = 1;
        fontBlock.dwUnknown1 = 0;
        iFirstCharacter = fontBlock.wFirstCharacter;
        fontBlock.bParenHeight = (char)fontBlock.rgwGlyphHeight[40 - iFirstCharacter];
        fontBlock.bCapHeight = (char)fontBlock.rgwGlyphY[65 - iFirstCharacter];
        fontBlock.bLowerHeight = (char)fontBlock.rgwGlyphY[97 - iFirstCharacter];
        fontBlock.bAscent = (char)(fontBlock.rgwGlyphHeight[97 - iFirstCharacter] + fontBlock.bLowerHeight);
        fontBlock.bDescent = (char)(fontBlock.rgwGlyphHeight[121 - iFirstCharacter]
            + fontBlock.rgwGlyphY[121 - iFirstCharacter]);
        fontBlock.bLineHeight = (char)(fontBlock.bAscent + 2);
        fontBlock.wMaxWidth = fontBlock.rgwGlyphWidth[87 - iFirstCharacter];

        pvFont = AllocateMemory(sizeof(FontBlock));
        memcpy(pvFont, &fontBlock, sizeof(FontBlock));
        Log("GENERAL.LOG", "OpenFont( %s ) Finished", strFileName);

        if (iFontCacheCount >= FONT_CACHE_COUNT)
        {
            for (iSlot = 0; iSlot < FONT_CACHE_COUNT; iSlot++)
            {
                if (rgpvFontCache[iSlot] == NULL)
                {
                    rgpvFontCache[iSlot] = pvFont;

                    return pvFont;
                }
            }
        }
        else
        {
            rgpvFontCache[iFontCacheCount++] = pvFont;
        }

        return pvFont;
    }

    Log("GENERAL.LOG", "OpenFont( %s ) Finished, couldn't find a palette", strFileName);
    CloseFile(file);
    FreeMemory(fontBlock.pvPalette);

    return NULL;
}

// Address: 0x0002880C
int CloseFonts(void)
{
    LOG_INCOMPLETE_FUNCTION()

    int iFont;

    for (iFont = 0; iFont < iFontCacheCount; iFont++)
    {
        if (rgpvFontCache[iFont] != NULL)
        {
            FreeFont(rgpvFontCache[iFont]);
        }
    }

    iFontCacheCount = 0;

    return iFont;
}

// Address: 0x0002886B
void FreeFont(FontBlock *pvFont)
{
    LOG_INCOMPLETE_FUNCTION()

    int iSlot;
    int iGlyph;

    if (pvFont == NULL)
    {
        return;
    }

    for (iSlot = 0; iSlot < iFontCacheCount; iSlot++)
    {
        if (rgpvFontCache[iSlot] == pvFont)
        {
            rgpvFontCache[iSlot] = NULL;
        }
    }

    if (pvFont->wPaletteFlag != 0)
    {
        FreeMemory(pvFont->pvPalette);
        pvFont->pvPalette = NULL;
        pvFont->wPaletteFlag = 0;
    }

    for (iGlyph = 0; iGlyph < pvFont->wGlyphCount; iGlyph++)
    {
        if (pvFont->rgiGlyphTexture[iGlyph] != -1)
        {
            DeleteTexture(pvFont->rgiGlyphTexture[iGlyph]);
        }
    }

    FreeMemory(pvFont);
}

// Address: 0x000292F7
// Address: 0x000292F7
void BlitRotatedBitmapClipped(int iX, int iY, int iAngle, struct BitmapEntry *pvBitmap)
{
    LOG_INCOMPLETE_FUNCTION()

    int iSin = rgaiSinTable[iAngle];
    int iCos = rgaiSinTable[(iAngle + 512) & (SIN_TABLE_SIZE - 1)];
    int iHalfWidth = pvBitmap->wWidth / 2;
    int iHalfHeight = pvBitmap->wHeight / 2;
    char *pvSource = (char *)pvBitmap->rgpiBitmapData;
    char *pvBufferEnd = pv3dfxDrawTarget1A6E86 + recScreenGeometry2006DC.iTotalBytes;
    IntPointXY recStart;
    recStart.iX = iX - ((iCos * iHalfWidth - iSin * iHalfHeight) >> 16);
    recStart.iY = iY - ((iSin * iHalfWidth + iCos * iHalfHeight) >> 16);
    char *pvRowStart = pv3dfxDrawTarget1A6E86 +
        recScreenGeometry2006DC.iBytesPerPixel * recStart.iX + recScreenGeometry2006DC.iRowBytes * recStart.iY;
    int iRowStartX = recStart.iX;
    int iRowCarryTotal = 0;
    int iColumnCarryTotal = 0;
    int iPixelX;
    int iRowCarry;
    int iColumnCarry;
    char *pvPixel;
    int iColumnCount;
    int iRowCount;

    for (iRowCount = pvBitmap->wHeight; --iRowCount != -1;)
    {
        pvPixel = pvRowStart;
        iColumnCarry = 0;
        iRowCarry = 0;
        iPixelX = iRowStartX;

        for (iColumnCount = pvBitmap->wWidth; --iColumnCount != -1;)
        {
            iRowCarry += iSin;
            iColumnCarry += iCos;

            if (iRowCarry < 0)
            {
                pvPixel -= recScreenGeometry2006DC.iRowBytes;
                iRowCarry &= 0xFFFF;
            }
            else if (iRowCarry > 0xFFFF)
            {
                pvPixel += recScreenGeometry2006DC.iRowBytes;
                iRowCarry &= 0xFFFF;
            }

            if (iColumnCarry < 0)
            {
                pvPixel -= recScreenGeometry2006DC.iBytesPerPixel;
                iColumnCarry &= 0xFFFF;
                --iPixelX;
            }
            else if (iColumnCarry > 0xFFFF)
            {
                pvPixel += recScreenGeometry2006DC.iBytesPerPixel;
                iColumnCarry &= 0xFFFF;
                ++iPixelX;
            }

            if (*pvSource != 0 && iPixelX >= 0 && iPixelX < recScreenGeometry2006DC.iHeight &&
                pvPixel > pv3dfxDrawTarget1A6E86 && pvPixel < pvBufferEnd)
            {
                if (recScreenGeometry2006DC.iHeight - 1 > iPixelX)
                {
                    pvPixel[1] = *pvSource;
                }
                pvPixel[0] = *pvSource;
            }

            pvSource++;
        }

        iColumnCarryTotal -= iSin;
        iRowCarryTotal += iCos;

        if (iRowCarryTotal < 0)
        {
            pvRowStart -= recScreenGeometry2006DC.iRowBytes;
            iRowCarryTotal &= 0xFFFF;
        }
        else if (iRowCarryTotal > 0xFFFF)
        {
            pvRowStart += recScreenGeometry2006DC.iRowBytes;
            iRowCarryTotal &= 0xFFFF;
        }

        if (iColumnCarryTotal < 0)
        {
            pvRowStart -= recScreenGeometry2006DC.iBytesPerPixel;
            iColumnCarryTotal &= 0xFFFF;
            --iRowStartX;
        }
        else if (iColumnCarryTotal > 0xFFFF)
        {
            pvRowStart += recScreenGeometry2006DC.iBytesPerPixel;
            iColumnCarryTotal &= 0xFFFF;
            ++iRowStartX;
        }
    }
}

// Address: 0x00029592
// Address: 0x00029592
void BlitRotatedBitmap(int iX, int iY, int iAngle, struct BitmapEntry *pvBitmap)
{
    LOG_INCOMPLETE_FUNCTION()

    int iSin = rgaiSinTable[iAngle];
    int iCos = rgaiSinTable[(iAngle + 512) & (SIN_TABLE_SIZE - 1)];
    int iHalfWidth = pvBitmap->wWidth / 2;
    int iHalfHeight = pvBitmap->wHeight / 2;
    char *pvSource = (char *)pvBitmap->rgpiBitmapData;
    IntPointXY recStart;
    recStart.iX = iX - ((iCos * iHalfWidth - iSin * iHalfHeight) >> 16);
    recStart.iY = iY - ((iSin * iHalfWidth + iCos * iHalfHeight) >> 16);
    char *pvRowStart = pv3dfxDrawTarget1A6E86 +
        recScreenGeometry2006DC.iBytesPerPixel * recStart.iX + recScreenGeometry2006DC.iRowBytes * recStart.iY;
    int iRowStartX = recStart.iX;
    int iRowCarryTotal = 0;
    int iColumnCarryTotal = 0;
    int iPixelX;
    int iRowCarry;
    int iColumnCarry;
    char *pvPixel;
    int iColumnCount;
    int iRowCount;

    for (iRowCount = pvBitmap->wHeight; --iRowCount != -1;)
    {
        pvPixel = pvRowStart;
        iColumnCarry = 0;
        iRowCarry = 0;
        iPixelX = iRowStartX;

        for (iColumnCount = pvBitmap->wWidth; --iColumnCount != -1;)
        {
            iRowCarry += iSin;
            iColumnCarry += iCos;

            if (iRowCarry < 0)
            {
                pvPixel -= recScreenGeometry2006DC.iRowBytes;
                iRowCarry &= 0xFFFF;
            }
            else if (iRowCarry > 0xFFFF)
            {
                pvPixel += recScreenGeometry2006DC.iRowBytes;
                iRowCarry &= 0xFFFF;
            }

            if (iColumnCarry < 0)
            {
                pvPixel -= recScreenGeometry2006DC.iBytesPerPixel;
                iColumnCarry &= 0xFFFF;
                --iPixelX;
            }
            else if (iColumnCarry > 0xFFFF)
            {
                pvPixel += recScreenGeometry2006DC.iBytesPerPixel;
                iColumnCarry &= 0xFFFF;
                ++iPixelX;
            }

            if (*pvSource != 0 && iPixelX >= 0 && iPixelX < recScreenGeometry2006DC.iHeight)
            {
                if (recScreenGeometry2006DC.iHeight - 1 > iPixelX)
                {
                    pvPixel[1] = *pvSource;
                }
                pvPixel[0] = *pvSource;
            }

            pvSource++;
        }

        iColumnCarryTotal -= iSin;
        iRowCarryTotal += iCos;

        if (iRowCarryTotal < 0)
        {
            pvRowStart -= recScreenGeometry2006DC.iRowBytes;
            iRowCarryTotal &= 0xFFFF;
        }
        else if (iRowCarryTotal > 0xFFFF)
        {
            pvRowStart += recScreenGeometry2006DC.iRowBytes;
            iRowCarryTotal &= 0xFFFF;
        }

        if (iColumnCarryTotal < 0)
        {
            pvRowStart -= recScreenGeometry2006DC.iBytesPerPixel;
            iColumnCarryTotal &= 0xFFFF;
            --iRowStartX;
        }
        else if (iColumnCarryTotal > 0xFFFF)
        {
            pvRowStart += recScreenGeometry2006DC.iBytesPerPixel;
            iColumnCarryTotal &= 0xFFFF;
            ++iRowStartX;
        }
    }
}

// Address: 0x00029808
// Address: 0x00029808
void BlitRotatedScaledBitmap(int iX, int iY, int iAngle, int iScale, struct BitmapEntry *pvBitmap)
{
    LOG_INCOMPLETE_FUNCTION()

    int iSin = rgaiSinTable[iAngle];
    int iCos = rgaiSinTable[(iAngle + 512) & (SIN_TABLE_SIZE - 1)];
    int iHalfWidthScaled = ((pvBitmap->wWidth / 2) << 8) / iScale;
    int iHalfHeightScaled = ((pvBitmap->wHeight / 2) << 8) / iScale;
    char *pvSourceRow = (char *)pvBitmap->rgpiBitmapData;
    char *pvSourceRowEnd = pvSourceRow + pvBitmap->wWidth;
    char *pvSourceEnd = pvSourceRow + pvBitmap->wWidth * pvBitmap->wHeight;
    IntPointXY recStart;
    recStart.iX = iX - ((iCos * iHalfWidthScaled - iSin * iHalfHeightScaled) >> 16);
    recStart.iY = iY - ((iSin * iHalfWidthScaled + iCos * iHalfHeightScaled) >> 16);
    char *pvRowStart = pv3dfxDrawTarget1A6E86 +
        recScreenGeometry2006DC.iBytesPerPixel * recStart.iX + recScreenGeometry2006DC.iRowBytes * recStart.iY;
    int iRowStartX = recStart.iX;
    int iRowScale = 0;
    int iColumnScale = 0;
    int iRowCarryTotal = 0;
    int iColumnCarryTotal = 0;
    int iPixelX;
    int iRowCarry;
    int iColumnCarry;
    char *pvSource;
    char *pvPixel;

    for (;;)
    {
        do
        {
            pvPixel = pvRowStart;
            iColumnScale = 0;
            iColumnCarry = 0;
            iRowCarry = 0;
            pvSource = pvSourceRow;
            iPixelX = iRowStartX;

            for (;;)
            {
                do
                {
                    iRowCarry += iSin;
                    iColumnCarry += iCos;

                    if (iRowCarry < 0)
                    {
                        pvPixel -= recScreenGeometry2006DC.iRowBytes;
                        iRowCarry &= 0xFFFF;
                    }
                    else if (iRowCarry > 0xFFFF)
                    {
                        pvPixel += recScreenGeometry2006DC.iRowBytes;
                        iRowCarry &= 0xFFFF;
                    }

                    if (iColumnCarry < 0)
                    {
                        pvPixel -= recScreenGeometry2006DC.iBytesPerPixel;
                        iColumnCarry &= 0xFFFF;
                        --iPixelX;
                    }
                    else if (iColumnCarry > 0xFFFF)
                    {
                        pvPixel += recScreenGeometry2006DC.iBytesPerPixel;
                        iColumnCarry &= 0xFFFF;
                        ++iPixelX;
                    }

                    if (*pvSource != 0 && iPixelX >= 0 && iPixelX < recScreenGeometry2006DC.iHeight)
                    {
                        if (recScreenGeometry2006DC.iHeight - 1 > iPixelX)
                        {
                            pvPixel[1] = *pvSource;
                        }
                        pvPixel[0] = *pvSource;
                    }

                    iColumnScale += iScale;
                } while (iColumnScale <= 255);

                pvSource += iColumnScale >> 8;

                if (pvSource >= pvSourceRowEnd)
                {
                    break;
                }

                iColumnScale &= 0xFF;
            }

            iColumnCarryTotal -= iSin;
            iRowCarryTotal += iCos;

            if (iRowCarryTotal < 0)
            {
                pvRowStart -= recScreenGeometry2006DC.iRowBytes;
                iRowCarryTotal &= 0xFFFF;
            }
            else if (iRowCarryTotal > 0xFFFF)
            {
                pvRowStart += recScreenGeometry2006DC.iRowBytes;
                iRowCarryTotal &= 0xFFFF;
            }

            if (iColumnCarryTotal < 0)
            {
                pvRowStart -= recScreenGeometry2006DC.iBytesPerPixel;
                iColumnCarryTotal &= 0xFFFF;
                --iRowStartX;
            }
            else if (iColumnCarryTotal > 0xFFFF)
            {
                pvRowStart += recScreenGeometry2006DC.iBytesPerPixel;
                iColumnCarryTotal &= 0xFFFF;
                ++iRowStartX;
            }

            iRowScale += iScale;
        } while (iRowScale <= 255);

        pvSourceRow += (iRowScale >> 8) * pvBitmap->wWidth;

        if (pvSourceRow >= pvSourceEnd)
        {
            break;
        }

        pvSourceRowEnd = pvSourceRow + pvBitmap->wWidth;
        iRowScale &= 0xFF;
    }
}

// Address: 0x00029B0D
// Address: 0x00029B0D
void BlitRotatedScaledBitmapClipped(int iX, int iY, int iAngle, int iScale, struct BitmapEntry *pvBitmap)
{
    LOG_INCOMPLETE_FUNCTION()

    int iSin = rgaiSinTable[iAngle];
    int iCos = rgaiSinTable[(iAngle + 512) & (SIN_TABLE_SIZE - 1)];
    int iHalfWidthScaled = ((pvBitmap->wWidth / 2) << 8) / iScale;
    int iHalfHeightScaled = ((pvBitmap->wHeight / 2) << 8) / iScale;
    char *pvSourceRow = (char *)pvBitmap->rgpiBitmapData;
    char *pvSourceRowEnd = pvSourceRow + pvBitmap->wWidth;
    char *pvSourceEnd = pvSourceRow + pvBitmap->wWidth * pvBitmap->wHeight;
    char *pvBufferEnd = pv3dfxDrawTarget1A6E86 + recScreenGeometry2006DC.iTotalBytes;
    IntPointXY recStart;
    recStart.iX = iX - ((iCos * iHalfWidthScaled - iSin * iHalfHeightScaled) >> 16);
    recStart.iY = iY - ((iSin * iHalfWidthScaled + iCos * iHalfHeightScaled) >> 16);
    char *pvRowStart = pv3dfxDrawTarget1A6E86 +
        recScreenGeometry2006DC.iBytesPerPixel * recStart.iX + recScreenGeometry2006DC.iRowBytes * recStart.iY;
    int iRowStartX = recStart.iX;
    int iRowScale = 0;
    int iColumnScale = 0;
    int iRowCarryTotal = 0;
    int iColumnCarryTotal = 0;
    int iPixelX;
    int iRowCarry;
    int iColumnCarry;
    char *pvSource;
    char *pvPixel;

    for (;;)
    {
        do
        {
            pvPixel = pvRowStart;
            iColumnScale = 0;
            iColumnCarry = 0;
            iRowCarry = 0;
            pvSource = pvSourceRow;
            iPixelX = iRowStartX;

            for (;;)
            {
                do
                {
                    iRowCarry += iSin;
                    iColumnCarry += iCos;

                    if (iRowCarry < 0)
                    {
                        pvPixel -= recScreenGeometry2006DC.iRowBytes;
                        iRowCarry &= 0xFFFF;
                    }
                    else if (iRowCarry > 0xFFFF)
                    {
                        pvPixel += recScreenGeometry2006DC.iRowBytes;
                        iRowCarry &= 0xFFFF;
                    }

                    if (iColumnCarry < 0)
                    {
                        pvPixel -= recScreenGeometry2006DC.iBytesPerPixel;
                        iColumnCarry &= 0xFFFF;
                        --iPixelX;
                    }
                    else if (iColumnCarry > 0xFFFF)
                    {
                        pvPixel += recScreenGeometry2006DC.iBytesPerPixel;
                        iColumnCarry &= 0xFFFF;
                        ++iPixelX;
                    }

                    if (*pvSource != 0 && iPixelX >= 0 && iPixelX < recScreenGeometry2006DC.iHeight &&
                        pvPixel > pv3dfxDrawTarget1A6E86 && pvPixel < pvBufferEnd)
                    {
                        if (recScreenGeometry2006DC.iHeight - 1 > iPixelX)
                        {
                            pvPixel[1] = *pvSource;
                        }
                        pvPixel[0] = *pvSource;
                    }

                    iColumnScale += iScale;
                } while (iColumnScale <= 255);

                pvSource += iColumnScale >> 8;

                if (pvSource >= pvSourceRowEnd)
                {
                    break;
                }

                iColumnScale &= 0xFF;
            }

            iColumnCarryTotal -= iSin;
            iRowCarryTotal += iCos;

            if (iRowCarryTotal < 0)
            {
                pvRowStart -= recScreenGeometry2006DC.iRowBytes;
                iRowCarryTotal &= 0xFFFF;
            }
            else if (iRowCarryTotal > 0xFFFF)
            {
                pvRowStart += recScreenGeometry2006DC.iRowBytes;
                iRowCarryTotal &= 0xFFFF;
            }

            if (iColumnCarryTotal < 0)
            {
                pvRowStart -= recScreenGeometry2006DC.iBytesPerPixel;
                iColumnCarryTotal &= 0xFFFF;
                --iRowStartX;
            }
            else if (iColumnCarryTotal > 0xFFFF)
            {
                pvRowStart += recScreenGeometry2006DC.iBytesPerPixel;
                iColumnCarryTotal &= 0xFFFF;
                ++iRowStartX;
            }

            iRowScale += iScale;
        } while (iRowScale <= 255);

        pvSourceRow += (iRowScale >> 8) * pvBitmap->wWidth;

        if (pvSourceRow >= pvSourceEnd)
        {
            break;
        }

        pvSourceRowEnd = pvSourceRow + pvBitmap->wWidth;
        iRowScale &= 0xFF;
    }
}

// Address: 0x0002CA13
// Address: 0x0002CA13
void DrawColorIndexPanelFrame(int iX, int iY, int iWidth, int iHeight)
{
    LOG_INCOMPLETE_FUNCTION()

    DrawColorIndexLine(iX, iY, iX + iWidth - 1, iY, rgbTextColorIndex1B9C24[2]);
    DrawColorIndexLine(iX + iWidth - 1, iY + iHeight - 2, iX + iWidth - 1, iY + 1, rgbTextColorIndex1B9C24[4]);
    DrawColorIndexLine(iX, iY + iHeight - 1, iX + iWidth - 1, iY + iHeight - 1, rgbTextColorIndex1B9C24[4]);
    DrawColorIndexLine(iX, iY + iHeight - 2, iX, iY + 1, rgbTextColorIndex1B9C24[2]);
    DrawColorIndexPoint(iX + iWidth - 1, iY, rgbTextColorIndex1B9C24[3], rgbTextColorIndex1B9C24[3]);
    DrawColorIndexPoint(iX, iY + iHeight - 1, rgbTextColorIndex1B9C24[3], rgbTextColorIndex1B9C24[3]);
}

// Address: 0x0002C8E7
// Address: 0x0002C8E7
void DrawColorIndexRectangleFrame(int iX, int iY, int iWidth, int iHeight, unsigned char bColorIndex)
{
    LOG_INCOMPLETE_FUNCTION()

    int iBottomY = iY + iHeight - 1;

    DrawColorIndexLine(iX, iY, iX + iWidth - 1, iY, bColorIndex);
    DrawColorIndexVerticalLine(iX + iWidth - 1, iY, iY + 1, iHeight - 2, bColorIndex);
    DrawColorIndexLine(iX, iBottomY, iX + iWidth - 1, iBottomY, bColorIndex);
    DrawColorIndexVerticalLine(iX, iY, iY + 1, iHeight - 2, bColorIndex);
}

// Address: 0x0002C84F
// Address: 0x0002C84F
void DrawColorIndexFilledPanel(int iX, int iY, int iWidth, int iHeight, unsigned char bColorIndex)
{
    LOG_INCOMPLETE_FUNCTION()

    DrawColorIndexQuad(iX + 1, iHeight - 2, iY + 1, iWidth - 2, bColorIndex);
    DrawColorIndexPanelFrame(iX, iY, iWidth, iHeight);
}

// Address: 0x001A84FC
void *pvVideoPointer1A84FC = rgbPaletteBuffer3315C8;

// Address: 0x00200A38
int16_t wCircleCenterX200A38;

// Address: 0x00200A46
int bVideoFlag200A46;

// Address: 0x00200A47
int bVideoFlag200A47;

// Address: 0x002006D4
int iScreenLinearCopyMode;

// Address: 0x001A6FFE
TextStateRecord *pvTextStateChain1A6FFE;

// Address: 0x001A7002
int iTextStateDepth1A7002;

// Address: 0x001A6EAE
IntPointXY recTextShadow1A6EAE = { 2, 2 };

// Address: 0x002026BC
IntPointYX recTextCursor2026BC;

// Address: 0x002006A8
int b3dfxTextClip2006A8;

// Address: 0x002006AC
int bTextLowercase2006AC;

// Address: 0x002006B0
int bTextUppercase2006B0;

// Address: 0x001A6FCE
int iTextClipWidth1A6FCE;

// Address: 0x001A6FD2
int iTextLineCount1A6FD2;

// Address: 0x00201DB8
unsigned char rgbShadowPalette201DB8[256];

// Address: 0x002022B8
unsigned char rgbShadowPalette2022B8[256];

// Address: 0x000B8B68
void FadeSceneToBlack(void)
{
    LOG_INCOMPLETE_FUNCTION()

    if (i3dfxTextState1A6E7D == FALSE)
    {
        int iFadeValue = 0;

        while (iFadeValue > -256)
        {
            PrepareFrameRate();
            SetupSceneFog();
            ProcessScene();
            RenderScene();

            iFadeValue -= 24 * recFrameRateState1A461C.iFrameStepMeasured;

            Set3dfxTextState(0, iFadeValue);
            RefreshVideo(1);
        }
    }
}

// Address: 0x000B8BE1
// Address: 0x000B8BE1
void SetStartupFade(int iDirection)
{
    LOG_INCOMPLETE_FUNCTION()

    int iFadeValue;
    int iFadeStep;

    if (iDirection >= 0)
    {
        iFadeValue = -256;
    }
    else
    {
        iFadeValue = 0;
    }

    iFadeStep = 12 * iDirection;

    if (pvStartupBitmap1A1D08 == NULL)
    {
        return;
    }

    PrepareFrameRate();
    SetPalette(5);

    while (iFadeValue >= -256 && iFadeValue <= 0)
    {
        PrepareFrameRate();

        if (iFadeValue >= -256)
        {
            BlitBitmap(0, 0, (struct BitmapEntry *)pvStartupBitmap1A1D08);
        }

        iFadeValue += iFadeStep * recFrameRateState1A461C.iFrameStepMeasured;
        Set3dfxTextState(0, iFadeValue);
        RefreshVideo(0);
    }

    if (iFadeStep < 0)
    {
        FreeWalkMapChain();
    }

    SetPalette(iPaletteNumber1A6E82);
}

// Address: 0x000B8B21
// Address: 0x000B8B21
int Set3dfxTextState(void *pvUnused, int iFadeValue)
{
    LOG_INCOMPLETE_FUNCTION()

    int iTextState = -iFadeValue;

    if (iTextState < 0)
    {
        iTextState = 0;
    }

    if (iTextState > 256)
    {
        iTextState = 256;
    }

    i3dfxTextState1A6E7D = iTextState;
    return iTextState;
}

#define BITMAP_QUAD_DEPTH 255.0f

// Address: 0x000BD2F5
// Address: 0x000BD2F5
void BlitBitmap(int16_t iX, int16_t iY, struct BitmapEntry *pvBitmap)
{
    LOG_INCOMPLETE_FUNCTION()

    int iTile;
    IntPointXY recTile;
    int iTileWidth;
    int iTileHeight;

    if (pvBitmap->rgpiBitmapData[0] != -1 && pvBitmap->rgpiBitmapData[1] == -1 && pvBitmap->rgpiBitmapData[3] == -1)
    {
        DrawTextureQuad(pvBitmap->rgpiBitmapData[0], 0,
            (float)iX * recScreenScale1A6E65.fltX,
            (float)iY * recScreenScale1A6E65.fltY,
            (float)(pvBitmap->wWidth + iX) * recScreenScale1A6E65.fltX,
            (float)(pvBitmap->wHeight + iY) * recScreenScale1A6E65.fltY,
            BITMAP_QUAD_DEPTH, GR_TEXTUREFILTER_BILINEAR);

        return;
    }

    for (iTile = 0; iTile < 6; iTile++)
    {
        if (pvBitmap->rgpiBitmapData[iTile] == -1)
        {
            continue;
        }

        if (iTile >= 3)
        {
            recTile.iY = iY + 256;
            iTileHeight = pvBitmap->wHeight - 256;
        }
        else
        {
            recTile.iY = iY;

            if (pvBitmap->wHeight <= 256)
            {
                iTileHeight = pvBitmap->wHeight;
            }
            else
            {
                iTileHeight = 256;
            }
        }

        switch (iTile)
        {
            case 0:
            case 3:
                recTile.iX = iX;

                if (pvBitmap->wWidth <= 256)
                {
                    iTileWidth = pvBitmap->wWidth;
                }
                else
                {
                    iTileWidth = 256;
                }
                break;

            case 1:
            case 4:
                recTile.iX = iX + 256;

                if (pvBitmap->wWidth <= 512)
                {
                    iTileWidth = pvBitmap->wWidth - 256;
                }
                else
                {
                    iTileWidth = 256;
                }
                break;

            case 2:
            case 5:
                recTile.iX = iX + 512;
                iTileWidth = pvBitmap->wWidth - 512;
                break;

            default:
                iTileWidth = 0;
                break;
        }

        DrawTextureQuad(pvBitmap->rgpiBitmapData[iTile], 0,
            (float)recTile.iX * recScreenScale1A6E65.fltX,
            (float)recTile.iY * recScreenScale1A6E65.fltY,
            (float)(iTileWidth + recTile.iX) * recScreenScale1A6E65.fltX,
            (float)(iTileHeight + recTile.iY) * recScreenScale1A6E65.fltY,
            BITMAP_QUAD_DEPTH, GR_TEXTUREFILTER_BILINEAR);
    }
}

// Address: 0x000BD5E0
// Address: 0x000BD5E0
void BlitScaledBitmapTiles(int16_t iX, int16_t iY, int *rgpiBitmapData, float fScaleX, float fScaleY, int iWidth, int iHeight)
{
    LOG_INCOMPLETE_FUNCTION()

    int iTile;
    int iTexture;

    UnsignedWordPointXY recTile;
    uint16_t uiDrawWidth;
    uint16_t uiDrawHeight;

    int iTileWidth = (int)(fScaleX * 256.0f);
    int iTileHeight = (int)(fScaleY * 256.0f);
    int iScaledWidth = (int)((float)iWidth * fScaleX);
    int iScaledHeight = (int)((float)iHeight * fScaleY);

    if (rgpiBitmapData[0] != -1 && rgpiBitmapData[1] == -1 && rgpiBitmapData[3] == -1)
    {
        if (pv3dfxDrawTarget1A6E86 == pv3dfxSurfaceBuffer1A331C)
        {
            DrawTextureQuad(rgpiBitmapData[0], 0,
                (float)iX * recScreenScale1A6E65.fltX,
                (float)iY * recScreenScale1A6E65.fltY,
                (float)(iScaledWidth + iX) * recScreenScale1A6E65.fltX,
                (float)(iScaledHeight + iY) * recScreenScale1A6E65.fltY,
                BITMAP_QUAD_DEPTH, GR_TEXTUREFILTER_BILINEAR);
        }
        else
        {
            DrawScaledTexture(rgpiBitmapData[0], iX, iY, iScaledWidth, iScaledHeight,
                SCALED_TEXTURE_DRAW_MODE, SCALED_TEXTURE_DRAW_FLAG);
        }

        return;
    }

    for (iTile = 0; iTile < 6; iTile++)
    {
        iTexture = rgpiBitmapData[iTile];

        if (iTexture == -1)
        {
            continue;
        }

        if (iTile >= 3)
        {
            recTile.wY = (uint16_t)(iY + iTileHeight);
            uiDrawHeight = (uint16_t)(iScaledHeight - iTileHeight);
        }
        else
        {
            recTile.wY = (uint16_t)iY;

            if (iHeight > 256)
            {
                uiDrawHeight = (uint16_t)iTileHeight;
            }
            else
            {
                uiDrawHeight = (uint16_t)iScaledHeight;
            }
        }

        switch (iTile)
        {
            case 0:
            case 3:
                recTile.wX = (uint16_t)iX;

                if (iWidth > 256)
                {
                    uiDrawWidth = (uint16_t)iTileWidth;
                }
                else
                {
                    uiDrawWidth = (uint16_t)iScaledWidth;
                }
                break;

            case 1:
            case 4:
                recTile.wX = (uint16_t)(iX + iTileWidth);

                if (iWidth > 512)
                {
                    uiDrawWidth = (uint16_t)(iScaledWidth - iTileWidth);
                }
                else
                {
                    uiDrawWidth = (uint16_t)iTileWidth;
                }
                break;

            default:
                recTile.wX = (uint16_t)(iX + 2 * iTileWidth);
                uiDrawWidth = (uint16_t)(iScaledWidth - 2 * iTileWidth);
                break;
        }

        if (pv3dfxDrawTarget1A6E86 != NULL)
        {
            DrawScaledTexture(iTexture, recTile.wX, recTile.wY, uiDrawWidth, uiDrawHeight,
                SCALED_TEXTURE_DRAW_MODE, SCALED_TEXTURE_DRAW_FLAG);
        }
        else
        {
            DrawTextureQuad(iTexture, 0,
                (float)recTile.wX * recScreenScale1A6E65.fltX,
                (float)recTile.wY * recScreenScale1A6E65.fltY,
                (float)(uiDrawWidth + recTile.wX) * recScreenScale1A6E65.fltX,
                (float)(uiDrawHeight + recTile.wY) * recScreenScale1A6E65.fltY,
                BITMAP_QUAD_DEPTH, GR_TEXTUREFILTER_BILINEAR);
        }
    }
}

// Address: 0x000BD8B9
// Address: 0x000BD8B9
void BlitScaledBitmap(int16_t iX, int16_t iY, int iSourceWidth, int iSourceHeight, int iWidth, int iHeight, int iUnused, int *rgpiBitmapData)
{
    LOG_INCOMPLETE_FUNCTION()

    (void)iUnused;

    BlitScaledBitmapTiles(iX, iY, rgpiBitmapData,
        (float)iSourceWidth / (float)iWidth,
        (float)iSourceHeight / (float)iHeight,
        iWidth, iHeight);
}

// Address: 0x000BD552
// Address: 0x000BD552
void DrawScaledTexture(int iTexture, int iX, int iY, int iWidth, int iHeight, int iDrawMode, int iDrawFlag)
{
    LOG_INCOMPLETE_FUNCTION()

    ScaledTextureDraw recDraw;
    TextureListRecord *pRecord = &rec3dfxTextureList2CA2C4.rgRecords[iTexture];

    recDraw.pvTextureData = pRecord->tSourceInfo.data;
    recDraw.recPosition.iX = iX;
    recDraw.recPosition.iY = iY;
    recDraw.iWidth = iWidth;
    recDraw.iHeight = iHeight;
    recDraw.iTextureHeight = pRecord->dwTextureHeight;
    recDraw.iTextureWidth = pRecord->dwTextureWidth;
    recDraw.iDrawFlag = iDrawFlag;
    recDraw.iDrawMode = iDrawMode;

    BlitScaledTexture(&recDraw, pv3dfxDrawTarget1A6E86, rec3dfxBoardSize1A7DE8.iWidth,
        rec3dfxBoardSize1A7DE8.iHeight);
}

// Address: 0x000B86B5
// Address: 0x000B86B5
void DrawScreenPointClamped(int iX, int iY, int iAlpha, int iValue3)
{
    LOG_INCOMPLETE_FUNCTION()

    (void)iValue3;

    if (iX >= 0 && (recScreenGeometry2006DC.iHeight - 1) >= iX &&
        iY >= 0 && (recScreenGeometry2006DC.iWidth - 1) >= iY)
    {
        DrawScreenPoint((float)iX * recScreenScale1A6E65.fltX, (float)iY * recScreenScale1A6E65.fltY,
            (float)iAlpha);
    }
}

// Address: 0x000B8C97
// Address: 0x000B8C97
void nop_B8C97(int iValue0, int iValue1, char *pvValue2, int iValue3)
{
    LOG_INCOMPLETE_FUNCTION()

    (void)iValue0;
    (void)iValue1;
    (void)pvValue2;
    (void)iValue3;
}

// Address: 0x000B8CB4
// Address: 0x000B8CB4
int GetUnderBlockNumber(int iPositionX, int iPositionZ)
{
    LOG_INCOMPLETE_FUNCTION()

    (void)iPositionX;
    (void)iPositionZ;

    return 0;
}

// Address: 0x000B8D7C
// Address: 0x000B8D7C
void DrawColorIndexQuad(int iX, int iHeight, int iY, int iWidth, unsigned char bColorIndex)
{
    LOG_INCOMPLETE_FUNCTION()

    SetAdditiveDrawState();
    Set3dfxColorIndex(bColorIndex);
    DrawColorQuad((float)iX * recScreenScale1A6E65.fltX, (float)iY * recScreenScale1A6E65.fltY,
        (float)(iX + iWidth) * recScreenScale1A6E65.fltX, (float)(iHeight + iY) * recScreenScale1A6E65.fltY,
        255.0f);
    SetOpaqueDrawState();
}

#define COLOR_INDEX_LINE_ALPHA 255.0f

// Address: 0x000B8E06
// Address: 0x000B8E06
void DrawColorIndexLine(int iX0, int iY1, int iX1, int iY0, unsigned char bColorIndex)
{
    LOG_INCOMPLETE_FUNCTION()

    SetAdditiveDrawState();
    Set3dfxColorIndex(bColorIndex);
    DrawClippedLine((float)iX0 * recScreenScale1A6E65.fltX, (float)iY0 * recScreenScale1A6E65.fltY,
        (float)iX1 * recScreenScale1A6E65.fltX, (float)iY1 * recScreenScale1A6E65.fltY,
        COLOR_INDEX_LINE_ALPHA);
    SetOpaqueDrawState();
}

// Address: 0x000B8EAA
// Address: 0x000B8EAA
void DrawShadowQuad(int iX, int iHeight, int iY, int iWidth, unsigned char *rgbShadowPalette)
{
    LOG_INCOMPLETE_FUNCTION()

    (void)rgbShadowPalette;

    SetAdditiveDrawState();
    Set3dfxColor(10.0f, 10.0f, 10.0f);
    DrawColorQuad((float)iX * recScreenScale1A6E65.fltX, (float)iY * recScreenScale1A6E65.fltY,
        (float)(iX + iWidth) * recScreenScale1A6E65.fltX, (float)(iHeight + iY) * recScreenScale1A6E65.fltY,
        180.0f);
    SetOpaqueDrawState();
}

// Address: 0x000B8F3E
// Address: 0x000B8F3E
void DrawColorIndexVerticalLine(int iX, int iValue1, int iY, int iHeight, unsigned char bColorIndex)
{
    LOG_INCOMPLETE_FUNCTION()

    (void)iValue1;

    SetAdditiveDrawState();
    Set3dfxColorIndex(bColorIndex);
    DrawScreenVerticalLine((float)iX * recScreenScale1A6E65.fltX, (float)iY * recScreenScale1A6E65.fltY,
        (float)(iY + iHeight) * recScreenScale1A6E65.fltY, COLOR_INDEX_LINE_ALPHA);
    SetOpaqueDrawState();
}

// Address: 0x000BC83E
// Address: 0x000BC83E
void DrawColorIndexPoint(int iX, int iY, unsigned char bColorIndex, int iValue3)
{
    LOG_INCOMPLETE_FUNCTION()

    (void)iValue3;

    if (iX >= 0 && iY >= 0 && iX < TEXT_LAYOUT_WIDTH && iY < TEXT_LAYOUT_HEIGHT)
    {
        SetAdditiveDrawState();
        Set3dfxColorIndex(bColorIndex);
        DrawScreenPoint((float)iX * recScreenScale1A6E65.fltX, (float)iY * recScreenScale1A6E65.fltY,
            fltMaxAlpha1A6EB6);
        SetOpaqueDrawState();
    }
}

// Address: 0x000B9F2F
// Address: 0x000B9F2F
void nop_B9F2F()
{
    LOG_INCOMPLETE_FUNCTION()
}

// Address: 0x000B9F6A
// Address: 0x000B9F6A
int ClampTextX(int iX)
{
    LOG_INCOMPLETE_FUNCTION()

    if (iX < 0)
    {
        iX = 0;
    }
    else if ((float)recScreenGeometry2006DC.iHeight < (float)iX * recScreenScale1A6E65.fltX)
    {
        iX = (int)((float)recScreenGeometry2006DC.iHeight / recScreenScale1A6E65.fltX);
    }

    return iX;
}

// Address: 0x000B9FC6
// Address: 0x000B9FC6
int ClampTextY(int iY)
{
    LOG_INCOMPLETE_FUNCTION()

    if (iY < 0)
    {
        iY = 0;
    }
    else if ((float)recScreenGeometry2006DC.iWidth < (float)iY * recScreenScale1A6E65.fltY)
    {
        iY = (int)((float)recScreenGeometry2006DC.iWidth / recScreenScale1A6E65.fltY);
    }

    return iY;
}

// Address: 0x000BA327
// Address: 0x000BA327
void Set3dfxColorIndex(unsigned char bColor)
{
    LOG_INCOMPLETE_FUNCTION()

    int iEntry = GetPaletteEntry(bColor);

    Set3dfxColor((float)((iEntry >> 16) & 0xFF), (float)((iEntry >> 8) & 0xFF), (float)(iEntry & 0xFF));
}

#define CONSOLE_RULE_ALPHA 255.0f

// Address: 0x000BBB68
// Address: 0x000BBB68
void DrawConsoleRule(int iY)
{
    LOG_INCOMPLETE_FUNCTION()

    SetAdditiveDrawState();
    Set3dfxColorIndex((unsigned char)dwConsoleRegularColor1A5B38);
    DrawScreenLine(0.0f, (float)iY * recScreenScale1A6E65.fltY, (float)(recScreenGeometry2006DC.iHeight - 1), CONSOLE_RULE_ALPHA);
    SetOpaqueDrawState();
}

// Address: 0x00200C54
#pragma pack(push, 1)
typedef struct ScaledTextureBlitState
{
    ScaledTextureDraw *pvDraw;  // 0x00
    void *pvTextureData;  // 0x04
    IntPointXY recDraw;  // 0x08
    int iXEnd;  // 0x10
    int iYEnd;  // 0x14
    int iWidth;  // 0x18
    int iHeight;  // 0x1C
    int iTextureHeight;  // 0x20
    int iTextureWidth;  // 0x24
    IntPointXY recSource;  // 0x28
    char *pvDrawTarget;  // 0x30
    int iBoardWidth;  // 0x34
    int iBoardHeight;  // 0x38
    int iDrawFlag;  // 0x3C
    int iDrawMode;  // 0x40
} ScaledTextureBlitState;
#pragma pack(pop)

RECORD_SIZE_CHECK(ScaledTextureBlitStateSizeCheck, ScaledTextureBlitState, 0x44, 0x50);

// Address: 0x00200C54
static ScaledTextureBlitState recScaledTextureBlitState200C54;

// Address: 0x000BE9A0
// Address: 0x000BE9A0
void BlitScaledTexture(ScaledTextureDraw *pvDraw, char *pvDrawTarget, int iBoardWidth, int iBoardHeight)
{
    LOG_INCOMPLETE_FUNCTION()

    ScaledTextureBlitState *pState = &recScaledTextureBlitState200C54;
    unsigned char *pvSource;
    unsigned char *pvDestination;
    unsigned char bDrawFlag;
    int iSourceStep;
    int iDrawStep;
    int iSize;
    int iRow;
    int iColumn;
    int iTexel;

    pState->pvDraw = pvDraw;
    pState->pvDrawTarget = pvDrawTarget;
    pState->iBoardWidth = iBoardWidth;
    pState->iBoardHeight = iBoardHeight;
    pState->pvTextureData = pvDraw->pvTextureData;
    pState->recDraw.iX = pvDraw->recPosition.iX;
    pState->recDraw.iY = pvDraw->recPosition.iY;
    pState->iWidth = pvDraw->iWidth;
    pState->iHeight = pvDraw->iHeight;
    pState->iTextureHeight = pvDraw->iTextureHeight;
    pState->iTextureWidth = pvDraw->iTextureWidth;
    pState->iDrawFlag = pvDraw->iDrawFlag;
    pState->iDrawMode = pvDraw->iDrawMode;
    pState->iXEnd = pState->recDraw.iX + pState->iWidth;
    pState->iYEnd = pState->recDraw.iY + pState->iHeight;
    pState->recSource.iY = 0;
    pState->recSource.iX = 0;

    if (pState->recDraw.iX < 0)
    {
        pState->recSource.iX = -pState->recDraw.iX;
        pState->recDraw.iX = 0;
    }

    if (pState->recDraw.iY < 0)
    {
        pState->recSource.iY = -pState->recDraw.iY;
        pState->recDraw.iY = 0;
    }

    if (pState->recDraw.iX >= iBoardWidth)
    {
        pState->recSource.iX = pState->recDraw.iX;
        pState->recDraw.iX = iBoardWidth - 1;
        pState->recSource.iX -= pState->recDraw.iX;
    }

    if (pState->recDraw.iY >= iBoardHeight)
    {
        pState->recSource.iY = pState->recDraw.iY;
        pState->recDraw.iY = iBoardHeight - 1;
        pState->recSource.iY -= pState->recDraw.iY;
    }

    if (pState->iXEnd < 0)
    {
        pState->iXEnd = 0;
    }

    if (pState->iYEnd < 0)
    {
        pState->iYEnd = 0;
    }

    if (pState->iXEnd >= iBoardWidth)
    {
        pState->iXEnd = iBoardWidth;
    }

    if (pState->iYEnd >= iBoardHeight)
    {
        pState->iYEnd = iBoardHeight;
    }

    iSize = pState->iXEnd - pState->recDraw.iX;
    if (iSize == 0)
    {
        return;
    }

    if (iSize < 0)
    {
        iSize = -iSize;
    }

    pState->iWidth = iSize;

    iSize = pState->iYEnd - pState->recDraw.iY;
    if (iSize == 0)
    {
        return;
    }

    if (iSize < 0)
    {
        iSize = -iSize;
    }

    pState->iHeight = iSize;

    pvSource = (unsigned char *)pState->pvTextureData + pState->recSource.iY * pState->iTextureHeight
        + pState->recSource.iX;
    pState->pvDrawTarget = (char *)((unsigned char *)pState->pvDrawTarget
        + pState->recDraw.iY * iBoardWidth + pState->recDraw.iX);
    pvDestination = (unsigned char *)pState->pvDrawTarget;

    bDrawFlag = (unsigned char)pState->iDrawFlag;
    iDrawStep = iBoardWidth - pState->iWidth;
    iSourceStep = pState->iTextureHeight - pState->iWidth;

    if ((pState->iDrawMode & 4) != 0)
    {
        for (iRow = 0; iRow < pState->iHeight; ++iRow)
        {
            for (iColumn = 0; iColumn < (pState->iWidth & 3); ++iColumn)
            {
                if (pvSource[iColumn] != 0)
                {
                    *pvDestination = (unsigned char)((pvSource[iColumn] & 0xF) + bDrawFlag);
                }

                ++pvDestination;
            }

            pvSource += pState->iWidth & 3;

            for (iColumn = 0; iColumn < (pState->iWidth >> 2); ++iColumn)
            {
                for (iTexel = 0; iTexel < 4; ++iTexel)
                {
                    if (pvSource[iTexel] != 0)
                    {
                        *pvDestination = (unsigned char)((pvSource[iTexel] & 0xF) + bDrawFlag);
                    }

                    ++pvDestination;
                }

                pvSource += 4;
            }

            pvDestination += iDrawStep;
            pvSource += iSourceStep;
        }
    }
    else if ((pState->iDrawMode & 2) != 0)
    {
        for (iRow = 0; iRow < pState->iHeight; ++iRow)
        {
            for (iColumn = 0; iColumn < (pState->iWidth & 3); ++iColumn)
            {
                if (pvSource[iColumn] != 0)
                {
                    *pvDestination = (unsigned char)(*pvDestination + bDrawFlag);
                }

                ++pvDestination;
            }

            pvSource += pState->iWidth & 3;

            for (iColumn = 0; iColumn < (pState->iWidth >> 2); ++iColumn)
            {
                for (iTexel = 0; iTexel < 4; ++iTexel)
                {
                    if (pvSource[iTexel] != 0)
                    {
                        *pvDestination = (unsigned char)(*pvDestination + bDrawFlag);
                    }

                    ++pvDestination;
                }

                pvSource += 4;
            }

            pvDestination += iDrawStep;
            pvSource += iSourceStep;
        }
    }
    else if ((pState->iDrawMode & 1) != 0)
    {
        for (iRow = 0; iRow < pState->iHeight; ++iRow)
        {
            for (iColumn = 0; iColumn < (pState->iWidth & 3); ++iColumn)
            {
                if (pvSource[iColumn] != 0)
                {
                    *pvDestination = (unsigned char)(pvSource[iColumn] + bDrawFlag);
                }

                ++pvDestination;
            }

            pvSource += pState->iWidth & 3;

            for (iColumn = 0; iColumn < (pState->iWidth >> 2); ++iColumn)
            {
                for (iTexel = 0; iTexel < 4; ++iTexel)
                {
                    if (pvSource[iTexel] != 0)
                    {
                        *pvDestination = (unsigned char)(pvSource[iTexel] + bDrawFlag);
                    }

                    ++pvDestination;
                }

                pvSource += 4;
            }

            pvDestination += iDrawStep;
            pvSource += iSourceStep;
        }
    }
    else if (pState->iDrawFlag != 0)
    {
        for (iRow = 0; iRow < pState->iHeight; ++iRow)
        {
            for (iColumn = 0; iColumn < (pState->iWidth & 3); ++iColumn)
            {
                if (pvSource[iColumn] != 0)
                {
                    *pvDestination = pvSource[iColumn];
                }

                ++pvDestination;
            }

            pvSource += pState->iWidth & 3;

            for (iColumn = 0; iColumn < (pState->iWidth >> 2); ++iColumn)
            {
                for (iTexel = 0; iTexel < 4; ++iTexel)
                {
                    if (pvSource[iTexel] != 0)
                    {
                        *pvDestination = pvSource[iTexel];
                    }

                    ++pvDestination;
                }

                pvSource += 4;
            }

            pvDestination += iDrawStep;
            pvSource += iSourceStep;
        }
    }
    else
    {
        for (iRow = 0; iRow < pState->iHeight; ++iRow)
        {
            memcpy(pvDestination, pvSource, (size_t)pState->iWidth);

            pvSource += iSourceStep;
            pvDestination += iDrawStep;
        }
    }
}

// Address: 0x000C0AB1
// Address: 0x000C0AB1
char *PushTextState(FontBlock *pvFont, int iColorFlag, int iDrawFlag, char *strText)
{
    LOG_INCOMPLETE_FUNCTION()

    TextStateRecord *pvState;

    if (iTextStateDepth1A7002 < TEXT_STATE_DEPTH_MAX)
    {
        pvState = (TextStateRecord *)AllocateMemory(sizeof(TextStateRecord));

        pvState->pNext = pvTextStateChain1A6FFE;
        pvTextStateChain1A6FFE = pvState;
        pvState->pvFont = pvTextFont2006A4;
        pvState->bColorFlag = (char)bVideoFlag200A47;
        pvState->bDrawFlag = (char)bVideoFlag200A46;
        pvState->strText = pvTextBuffer2006A0;
        pvState->recShadow.iX = recTextShadow1A6EAE.iX;
        pvState->recShadow.iY = recTextShadow1A6EAE.iY;
        pvState->bTextDisabled = (char)iSystemDisableText;
        pvState->recText.iX = recTextCursor2026BC.iX;
        pvState->recText.iY = recTextCursor2026BC.iY;
        pvState->iUppercaseFlag = bTextUppercase2006B0;
        pvState->iLowercaseFlag = bTextLowercase2006AC;
        pvState->iScreenClipFlag = b3dfxTextClip2006A8;
        iTextStateDepth1A7002++;
    }

    bVideoFlag200A47 = iColorFlag;
    bVideoFlag200A46 = iDrawFlag;
    pvTextFont2006A4 = pvFont;
    pvTextBuffer2006A0 = strText;

    return strText;
}

// Address: 0x000C0BD3
// Address: 0x000C0BD3
int SetTextShadowOffset(int iX, int iY)
{
    LOG_INCOMPLETE_FUNCTION()

    recTextShadow1A6EAE.iX = iX;
    recTextShadow1A6EAE.iY = iY;

    return iY;
}

// Address: 0x000BBA62
// Address: 0x000BBA62
int ReadPalette6(unsigned char *rgbPalette)
{
    LOG_INCOMPLETE_FUNCTION()

    int iColor;
    int iResult = 0;
    int iEntry;

    for (iColor = 0; iColor < PALETTE_COLOR_COUNT; iColor++)
    {
        iResult = iColor;
        iEntry = GetPaletteEntry(iColor);
        *rgbPalette = (unsigned char)((iEntry >> 18) & PALETTE_COLOR_BITS);
        rgbPalette[1] = (unsigned char)((iEntry >> 10) & PALETTE_COLOR_BITS);
        rgbPalette[2] = (unsigned char)((iEntry >> 2) & PALETTE_COLOR_BITS);
        rgbPalette += 3;
    }

    return iResult;
}

// Address: 0x000BFEAB
// Address: 0x000BFEAB
void PrintText(int iX, int iY, char *strFormat, ...)
{
    LOG_INCOMPLETE_FUNCTION()

    va_list arguments;
    char *strBuffer = strFormattedBuffer[0];

    va_start(arguments, strFormat);
    vsprintf(strBuffer, strFormat, arguments);
    va_end(arguments);

    if (iSystemDisableText == 0)
    {
        PrintTextAt(iX, iY, strBuffer);
    }
}

// Address: 0x000BFE38
// Address: 0x000BFE38
void PrintTextRight(int iX, int iY, char *strFormat, ...)
{
    LOG_INCOMPLETE_FUNCTION()

    va_list arguments;
    char *strBuffer = strFormattedBuffer[0];

    va_start(arguments, strFormat);
    vsprintf(strBuffer, strFormat, arguments);
    va_end(arguments);

    if (iSystemDisableText == 0)
    {
        PrintTextAt(iX - GetTextWidth(strBuffer), iY, strBuffer);
    }
}

// Address: 0x000BA27F
// Address: 0x000BA27F
void RefreshVideo(int iMode)
{
    LOG_INCOMPLETE_FUNCTION()

    HandleDebugSoftwareInterrupt();
    RtxRefresh();

    if (bConsoleTakeoverRequest1A6181 == TRUE)
    {
        RtxApplyMode();
    }

    if (i3dfxTextState1A6E7D != 0)
    {
        SetAdditiveDrawState();
        Set3dfxColor(0.0f, 0.0f, 0.0f);
        DrawColorQuad(0.0f, 0.0f, (float)recScreenGeometry2006DC.iHeight, (float)recScreenGeometry2006DC.iWidth,
            (float)i3dfxTextState1A6E7D);
        SetOpaqueDrawState();
    }

    PrintDebugTextLines();
    Swap3dfxBuffers(iMode);
    recTextCursor2026BC.iX = 0;
    recTextCursor2026BC.iY = 0;
    iTextLineCount1A6FD2 = 0;
}

// Address: 0x000C0C3B
// Address: 0x000C0C3B
TextStateRecord *PopTextState()
{
    LOG_INCOMPLETE_FUNCTION()

    TextStateRecord *pvState = pvTextStateChain1A6FFE;

    if (pvState != NULL)
    {
        pvTextStateChain1A6FFE = pvState->pNext;
        pvTextFont2006A4 = pvState->pvFont;
        bVideoFlag200A47 = pvState->bColorFlag;
        bVideoFlag200A46 = pvState->bDrawFlag;
        pvTextBuffer2006A0 = pvState->strText;
        recTextShadow1A6EAE.iX = pvState->recShadow.iX;
        recTextShadow1A6EAE.iY = pvState->recShadow.iY;
        iSystemDisableText = (unsigned char)pvState->bTextDisabled;
        recTextCursor2026BC.iX = pvState->recText.iX;
        recTextCursor2026BC.iY = pvState->recText.iY;
        bTextUppercase2006B0 = pvState->iUppercaseFlag;
        bTextLowercase2006AC = pvState->iLowercaseFlag;
        b3dfxTextClip2006A8 = pvState->iScreenClipFlag;
        iTextStateDepth1A7002--;
        FreeMemory(pvState);
    }

    return pvState;
}

// Address: 0x000C0353
// Address: 0x000C0353
void *MakeShadowPalettes(unsigned char *rgbPalette)
{
    LOG_INCOMPLETE_FUNCTION()

    void *pvSavedPalette = pvVideoPointer1A84FC;
    int iColor;
    IntColor recColor;

    pvVideoPointer1A84FC = rgbPalette;
    recPaletteWrite3319C6.wFreeCount = 0;
    recPaletteWrite3319C6.wWriteOffset = PALETTE_RGB_SIZE;

    for (iColor = 0; iColor < PALETTE_COLOR_COUNT; iColor++)
    {
        recColor.iRed = rgbPalette[3 * iColor];
        recColor.iGreen = rgbPalette[3 * iColor + 1];
        recColor.iBlue = rgbPalette[3 * iColor + 2];

        rgbShadowPalette201DB8[iColor] = (unsigned char)FindTextColor((192 * recColor.iRed) >> 8, (192 * recColor.iGreen) >> 8, (192 * recColor.iBlue) >> 8);
        strTextBuffer200CB8[iColor] = (char)FindTextColor(recColor.iRed >> 1, recColor.iGreen >> 1, recColor.iBlue >> 1);
        rgbShadowPalette2022B8[iColor] = (unsigned char)FindTextColor(recColor.iRed >> 2, recColor.iGreen >> 2, recColor.iBlue >> 2);
    }

    pvVideoPointer1A84FC = pvSavedPalette;

    return pvSavedPalette;
}

// Address: 0x000BA022
// Address: 0x000BA022
void SetDebugPalette(void)
{
    LOG_INCOMPLETE_FUNCTION()

    iPaletteNumber1A6E82 = 1;
    SetPalette(1);
}

// Address: 0x000B9F44
// Address: 0x000B9F44
void SetStartupPalette(void)
{
    LOG_INCOMPLETE_FUNCTION()

    iPaletteNumber1A6E82 = 0;
    SetPalette(0);
}

// Address: 0x000C0112
// Address: 0x000C0112
int GetGlyphIndex(char *strCharacter)
{
    LOG_INCOMPLETE_FUNCTION()

    int iCharacter = (unsigned char)*strCharacter;

    if (bTextLowercase2006AC != 0)
    {
        iCharacter = tolower(iCharacter);
    }
    else if (bTextUppercase2006B0 != 0)
    {
        iCharacter = toupper(iCharacter);
    }

    return iCharacter - pvTextFont2006A4->wFirstCharacter;
}

// Address: 0x000C0177
// Address: 0x000C0177
void PrintFormattedText(int iX, int iY, char *strFormat, ...)
{
    LOG_INCOMPLETE_FUNCTION()

    va_list arguments;
    char *strBuffer = strFormattedBuffer[0];
    char *strLine;
    FontBlock *pvSavedFont = pvTextFont2006A4;
    int iOriginX = iX;
    int iWidth;
    int iHeight;
    int iGlyph;

    if (b3dfxTextClip2006A8 != 0)
    {
        iWidth = recScreenGeometry2006DC.iHeight;
        iHeight = recScreenGeometry2006DC.iWidth;

        if (recScreenGeometry2006DC.iHeight < TEXT_LAYOUT_WIDTH && pvTextFont2006A4->pvNextFont != NULL)
        {
            pvTextFont2006A4 = pvTextFont2006A4->pvNextFont;
        }
    }
    else
    {
        iWidth = TEXT_LAYOUT_WIDTH;
        iHeight = TEXT_LAYOUT_HEIGHT;
    }

    va_start(arguments, strFormat);
    vsprintf(strBuffer, strFormat, arguments);
    va_end(arguments);

    SetTextDrawColor();
    strLine = strBuffer;

    while (*strLine != '\0')
    {
        if (*strLine == '\n')
        {
            iX = iOriginX;
            iY += pvTextFont2006A4->wLineHeight;

            if (iY >= iHeight)
            {
                break;
            }
        }
        else if (*strLine == '\t')
        {
            iX += (iWidth / 8 + iX) % (iWidth / 8);
        }
        else
        {
            iGlyph = GetGlyphIndex(strLine);

            if (pvTextFont2006A4->rgwGlyphData[iGlyph] != 0)
            {
                if (iX + pvTextFont2006A4->rgwGlyphWidth[iGlyph] > iWidth)
                {
                    iX = iOriginX;
                    iY += pvTextFont2006A4->wLineHeight;

                    if (iY >= iHeight)
                    {
                        break;
                    }
                }

                DrawGlyph(iX, iY, (unsigned char)*strLine);
                iX += pvTextFont2006A4->rgwGlyphWidth[iGlyph] + 1;

                if (iGlyph == 0)
                {
                    iX += pvTextFont2006A4->rgwGlyphWidth[1];
                }
            }
        }

        strLine++;
    }

    recTextCursor2026BC.iX = iX;
    recTextCursor2026BC.iY = iY;
    pvTextFont2006A4 = pvSavedFont;
    ResetTextDrawColor();
}

// Address: 0x000C08DE
// Address: 0x000C08DE
int GetTextWidth(char *strFormat, ...)
{
    LOG_INCOMPLETE_FUNCTION()

    va_list arguments;
    char *strBuffer;
    char *strLine;
    int iLineWidth = 0;
    int iWidth = 0;
    int iGlyph;

    if (strFormat == NULL)
    {
        return 0;
    }

    strBuffer = (char *)AllocateMemory(FORMATTED_BUFFER_LENGTH);
    strLine = strBuffer;
    memset(strBuffer, 0, FORMATTED_BUFFER_LENGTH);

    va_start(arguments, strFormat);
    vsprintf(strBuffer, strFormat, arguments);
    va_end(arguments);

    while (*strLine != '\0')
    {
        if (*strLine == '\n')
        {
            if (iLineWidth > iWidth)
            {
                iWidth = iLineWidth;
            }

            iLineWidth = 0;
        }

        iGlyph = GetGlyphIndex(strLine);

        if (pvTextFont2006A4->rgwGlyphData[iGlyph] != 0)
        {
            iLineWidth += pvTextFont2006A4->rgwGlyphWidth[iGlyph] + 1;

            if (iGlyph == 0)
            {
                iLineWidth += pvTextFont2006A4->rgwGlyphWidth[1];
            }
        }

        strLine++;
    }

    if (iLineWidth > iWidth)
    {
        iWidth = iLineWidth;
    }

    FreeMemory(strBuffer);

    return iWidth;
}

// Address: 0x000BFF0F
// Address: 0x000BFF0F
void PrintTextAt(int iX, int iY, char *strFormat, ...)
{
    LOG_INCOMPLETE_FUNCTION()

    va_list arguments;
    char *strBuffer = strFormattedBuffer[0];
    char *strLine;
    FontBlock *pvSavedFont = pvTextFont2006A4;
    int iOriginX = iX;
    int iWidth;
    int iHeight;
    int iTabStop;
    int iGlyph;

    if (iSystemDisableText != 0)
    {
        return;
    }

    if (iTextClipWidth1A6FCE != 0)
    {
        iWidth = iTextClipWidth1A6FCE;
        iHeight = TEXT_LAYOUT_WIDTH;
    }
    else if (b3dfxTextClip2006A8 != 0)
    {
        iWidth = recScreenGeometry2006DC.iHeight;
        iHeight = recScreenGeometry2006DC.iWidth;

        if (recScreenGeometry2006DC.iHeight < TEXT_LAYOUT_WIDTH && pvTextFont2006A4->pvNextFont != NULL)
        {
            pvTextFont2006A4 = pvTextFont2006A4->pvNextFont;
        }
    }
    else
    {
        iWidth = TEXT_LAYOUT_WIDTH;
        iHeight = TEXT_LAYOUT_HEIGHT;
    }

    va_start(arguments, strFormat);
    vsprintf(strBuffer, strFormat, arguments);
    va_end(arguments);

    SetTextDrawColor();
    strLine = strBuffer;

    while (*strLine != '\0')
    {
        if (*strLine == '\n')
        {
            iX = iOriginX;
            iY += pvTextFont2006A4->wLineHeight;

            if (iY >= iHeight)
            {
                break;
            }
        }
        else if (*strLine == '\t')
        {
            iTabStop = iWidth / 8;
            iX += (iTabStop + iX) % iTabStop;
        }
        else
        {
            iGlyph = GetGlyphIndex(strLine);

            if (pvTextFont2006A4->rgwGlyphData[iGlyph] != 0)
            {
                if (iX + pvTextFont2006A4->rgwGlyphWidth[iGlyph] > iWidth)
                {
                    iX = iOriginX;
                    iY += pvTextFont2006A4->wLineHeight;

                    if (iY >= iHeight)
                    {
                        break;
                    }
                }

                DrawGlyph(iX, iY, (unsigned char)*strLine);
                iX += pvTextFont2006A4->rgwGlyphWidth[iGlyph] + 1;

                if (iGlyph == 0)
                {
                    iX += pvTextFont2006A4->rgwGlyphWidth[1];
                }
            }
        }

        strLine++;
    }

    recTextCursor2026BC.iX = iX;
    recTextCursor2026BC.iY = iY;
    pvTextFont2006A4 = pvSavedFont;
    ResetTextDrawColor();
}

// Address: 0x000BA4A9
void SetTextDrawColor(void)
{
    LOG_INCOMPLETE_FUNCTION()

    int iColor;

    if (pvTextFont2006A4->wColorFlag != 0)
    {
        iColor = GetPaletteEntry((unsigned char)bVideoFlag200A47);
        recFxTexColor2CA294.recColor.fltRed = (float)((iColor >> 16) & 0xFF);
        recFxTexColor2CA294.recColor.fltGreen = (float)((iColor >> 8) & 0xFF);
        recFxTexColor2CA294.recColor.fltBlue = (float)(iColor & 0xFF);
        flt3dfxColor2CA2A4 = (float)pvTextFont2006A4->recScale.wX;
    }
    else
    {
        flt3dfxColor2CA2A4 = (float)pvTextFont2006A4->recScale.wX;
        recFxTexColor2CA294.recColor.fltBlue = flt3dfxColor2CA2A4;
        recFxTexColor2CA294.recColor.fltGreen = flt3dfxColor2CA2A4;
        recFxTexColor2CA294.recColor.fltRed = flt3dfxColor2CA2A4;
    }
}

// Address: 0x000BA04B
void ResetTextDrawColor(void)
{
    LOG_INCOMPLETE_FUNCTION()

    recFxTexColor2CA294.recColor.fltRed = FXTEX_MAX_COLOR;
    recFxTexColor2CA294.recColor.fltGreen = FXTEX_MAX_COLOR;
    recFxTexColor2CA294.recColor.fltBlue = FXTEX_MAX_COLOR;
    flt3dfxColor2CA2A4 = FXTEX_MAX_COLOR;
}

// Address: 0x000BFBBF
// Address: 0x000BFBBF
FontBlock *PrintTextAtCursor(char *strFormat, ...)
{
    LOG_INCOMPLETE_FUNCTION()

    va_list arguments;
    char *strBuffer = strFormattedBuffer[0];
    char *strLine;
    FontBlock *pvSavedFont = pvTextFont2006A4;
    IntPointXY recCursor;
    recCursor.iX = recTextCursor2026BC.iX;
    recCursor.iY = recTextCursor2026BC.iY;
    int iOriginX = iTextLineCount1A6FD2;
    int iWidth;
    int iHeight;
    int iTabStop;
    int iGlyph;

    if (iSystemDisableText != 0)
    {
        return pvSavedFont;
    }

    if (b3dfxTextClip2006A8 != 0)
    {
        iWidth = recScreenGeometry2006DC.iHeight;
        iHeight = recScreenGeometry2006DC.iWidth;

        if (recScreenGeometry2006DC.iHeight < TEXT_LAYOUT_WIDTH && pvTextFont2006A4->pvNextFont != NULL)
        {
            pvTextFont2006A4 = pvTextFont2006A4->pvNextFont;
        }
    }
    else
    {
        iWidth = TEXT_LAYOUT_WIDTH;
        iHeight = TEXT_LAYOUT_HEIGHT;
    }

    va_start(arguments, strFormat);
    vsprintf(strBuffer, strFormat, arguments);
    va_end(arguments);

    strLine = strBuffer;

    while (*strLine != '\0')
    {
        if (*strLine == '\n')
        {
            recCursor.iX = iOriginX;
            recCursor.iY += pvTextFont2006A4->wLineHeight;
        }
        else if (*strLine == '\t')
        {
            iTabStop = iWidth / 8;
            recCursor.iX += (iTabStop + recCursor.iX) % iTabStop;
        }
        else
        {
            iGlyph = GetGlyphIndex(strLine);

            if (pvTextFont2006A4->rgwGlyphData[iGlyph] != 0)
            {
                if (recCursor.iX + pvTextFont2006A4->rgwGlyphWidth[iGlyph] > iWidth)
                {
                    recCursor.iX = iOriginX;
                    recCursor.iY += pvTextFont2006A4->wLineHeight;
                }

                DrawGlyph(recCursor.iX, recCursor.iY, (unsigned char)*strLine);
                recCursor.iX += pvTextFont2006A4->rgwGlyphWidth[iGlyph] + 1;

                if (iGlyph == 0)
                {
                    recCursor.iX += pvTextFont2006A4->rgwGlyphWidth[1];
                }

                if (pvTextFont2006A4 == pvRedSelFont && *strLine == ' ')
                {
                    recCursor.iX += 4;
                }
            }
        }

        strLine++;
    }

    recTextCursor2026BC.iX = recCursor.iX;
    recTextCursor2026BC.iY = recCursor.iY;
    pvTextFont2006A4 = pvSavedFont;

    return pvSavedFont;
}

// Address: 0x000BDE12
// Address: 0x000BDE12
void DrawGlyph(int iX, int iY, int iCharacter)
{
    LOG_INCOMPLETE_FUNCTION()

    FontBlock *pvFont = pvTextFont2006A4;
    int iGlyph = iCharacter - pvTextFont2006A4->wFirstCharacter;
    IntPointXY recScale;
    recScale.iX = 0;
    recScale.iY = 1;
    IntPointXY recGlyph;
    FxTexColor2CA294 recSavedColor;
    float fltSavedColor;

    if (pvTextFont2006A4 == NULL || pvFont->bValid == 0 || pvFont->rgwGlyphData[iGlyph] == 0)
    {
        return;
    }

    recGlyph.iX = pvFont->rgwGlyphX[iGlyph] + iX;
    recGlyph.iY = pvFont->rgwGlyphY[iGlyph] + iY;

    if (pv3dfxDrawTarget1A6E86 != NULL)
    {
        if (pvFont->recScale.wY < 40)
        {
            recScale.iX = 4;
            recScale.iY = 144;
        }
        else if (pvFont->recScale.wY < 100)
        {
            recScale.iX = 2;
            recScale.iY = 4;
        }
        else if (pvFont->recScale.wY < 200)
        {
            recScale.iX = 1;
            recScale.iY = 5;
        }

        if (pvTextBuffer2006A0 != NULL && recScale.iX != 2)
        {
            DrawScaledTexture(pvFont->rgiGlyphTexture[iGlyph],
                (int)((recTextShadow1A6EAE.iX + recGlyph.iX) * recScreenScale1A6E65.fltX),
                (int)((recTextShadow1A6EAE.iY + recGlyph.iY) * recScreenScale1A6E65.fltY),
                (int)(pvFont->rgwGlyphWidth[iGlyph] * recScreenScale1A6E65.fltX),
                (int)(pvFont->rgwGlyphHeight[iGlyph] * recScreenScale1A6E65.fltY),
                2, 5);
        }

        DrawScaledTexture(pvFont->rgiGlyphTexture[iGlyph], recGlyph.iX, recGlyph.iY,
            pvFont->rgwGlyphWidth[iGlyph], pvFont->rgwGlyphHeight[iGlyph], recScale.iX, recScale.iY);

        return;
    }

    if (pvTextBuffer2006A0 != NULL)
    {
        recSavedColor = recFxTexColor2CA294;
        fltSavedColor = flt3dfxColor2CA2A4;
        flt3dfxColor2CA2A4 = 0.0f;
        recFxTexColor2CA294.recColor.fltBlue = 0.0f;
        recFxTexColor2CA294.recColor.fltGreen = 0.0f;
        recFxTexColor2CA294.recColor.fltRed = 0.0f;

        DrawTextureQuad(pvFont->rgiGlyphTexture[iGlyph], 0,
            (float)(recTextShadow1A6EAE.iX + recGlyph.iX) * recScreenScale1A6E65.fltX,
            (float)(recTextShadow1A6EAE.iY + recGlyph.iY) * recScreenScale1A6E65.fltY,
            (float)(pvFont->rgwGlyphWidth[iGlyph] + recTextShadow1A6EAE.iX + recGlyph.iX) * recScreenScale1A6E65.fltX,
            (float)(pvFont->rgwGlyphHeight[iGlyph] + recTextShadow1A6EAE.iY + recGlyph.iY) * recScreenScale1A6E65.fltY,
            (float)((200 * pvFont->recScale.wX) >> 8), GR_TEXTUREFILTER_BILINEAR);

        recFxTexColor2CA294 = recSavedColor;
        flt3dfxColor2CA2A4 = fltSavedColor;
    }

    DrawTextureQuad(pvFont->rgiGlyphTexture[iGlyph], 0,
        (float)recGlyph.iX * recScreenScale1A6E65.fltX,
        (float)recGlyph.iY * recScreenScale1A6E65.fltY,
        (float)(pvFont->rgwGlyphWidth[iGlyph] + recGlyph.iX) * recScreenScale1A6E65.fltX,
        (float)(pvFont->rgwGlyphHeight[iGlyph] + recGlyph.iY) * recScreenScale1A6E65.fltY,
        (float)pvFont->recScale.wY, GR_TEXTUREFILTER_BILINEAR);
}

// Address: 0x000B8BCC
void SetGraphicsFlag(void)
{
    LOG_INCOMPLETE_FUNCTION()

}

// Address: 0x000C0BFE
char *PushText(FontBlock *pvFont, int iMode, int iFlags, char *strText)
{
    LOG_INCOMPLETE_FUNCTION()

    bVideoFlag200A47 = iMode;
    bVideoFlag200A46 = iFlags;
    pvTextFont2006A4 = pvFont;
    pvTextBuffer2006A0 = strText;

    return pvTextBuffer2006A0;
}

// Address: 0x000B89F8
void CloseVideoSystem(void)
{
    LOG_INCOMPLETE_FUNCTION()

    // Address: 0x000B89F8
}

// Address: 0x000B8A0D
// Address: 0x000B8A0D
void RotatePositionByMatrix(int *piPositionX, int *piPositionY, int *piPositionZ, float *rgfMatrix)
{
    LOG_INCOMPLETE_FUNCTION()

    FloatPoint recPosition;
    FloatPoint recRotated;

    recPosition.fltX = (float)*piPositionX;
    recPosition.fltY = (float)*piPositionY;
    recPosition.fltZ = (float)*piPositionZ;

    recRotated.fltX = recPosition.fltX * rgfMatrix[0] + recPosition.fltY * rgfMatrix[3] + recPosition.fltZ * rgfMatrix[6];
    recRotated.fltY = recPosition.fltX * rgfMatrix[1] + recPosition.fltY * rgfMatrix[4] + recPosition.fltZ * rgfMatrix[7];
    recRotated.fltZ = recPosition.fltX * rgfMatrix[2] + recPosition.fltY * rgfMatrix[5] + recPosition.fltZ * rgfMatrix[8];

    *piPositionX = (int)recRotated.fltX;
    *piPositionY = (int)recRotated.fltY;
    *piPositionZ = (int)recRotated.fltZ;
}

// Address: 0x000B8FCB
void nop_B8FCB(int iBytes)
{
    LOG_INCOMPLETE_FUNCTION()

    // Address: 0x000B8FCB
    (void)iBytes;
}

// Address: 0x002006A0
char *pvTextBuffer2006A0;

// Address: 0x002006A4
FontBlock *pvTextFont2006A4;

// Address: 0x00200CB8
char strTextBuffer200CB8[0x400];

// Address: 0x000B8AD7
void FadeIn(void *pvBuffer)
{
    LOG_INCOMPLETE_FUNCTION()

    Log("GENERAL.LOG", "FadeIn() Start");
    SetFadeValue((unsigned char *)pvBuffer);
    Log("GENERAL.LOG", "FadeIn() Finished");
}

// Address: 0x001FFEC4
FogLevelRecord rgFogLevelTable1FFEC4[FOG_LEVEL_COUNT];

// Address: 0x001FFFC4
unsigned char rgbFogColors1FFFC4[256];

// Address: 0x001B9C24
unsigned char rgbTextColorIndex1B9C24[19];

// Address: 0x000C0622
// Address: 0x000C0622
void SetFadeValue(unsigned char *rgbPalette)
{
    LOG_INCOMPLETE_FUNCTION()

    unsigned char rgbFadedPalette[PALETTE_RGB_SIZE];
    int iByte;
    IntColor recColor;

    for (iByte = 0; iByte < PALETTE_RGB_SIZE; iByte += 3)
    {
        recColor.iRed = ((int)rgbPalette[iByte] + recFxFlags1A6FE6.dwFlag0) * recMenuAmbientSHL81A6FF2.recColor.iRed >> 8;
        recColor.iGreen = ((int)rgbPalette[iByte + 1] + recFxFlags1A6FE6.dwFlag4) * recMenuAmbientSHL81A6FF2.recColor.iGreen >> 8;
        recColor.iBlue = ((int)rgbPalette[iByte + 2] + recFxFlags1A6FE6.dwFlag8) * recMenuAmbientSHL81A6FF2.recColor.iBlue >> 8;

        if (recColor.iRed < 0)
        {
            recColor.iRed = 0;
        }
        else if (recColor.iRed > PALETTE_COLOR_BITS)
        {
            recColor.iRed = PALETTE_COLOR_BITS;
        }

        if (recColor.iBlue < 0)
        {
            recColor.iBlue = 0;
        }
        else if (recColor.iBlue > PALETTE_COLOR_BITS)
        {
            recColor.iBlue = PALETTE_COLOR_BITS;
        }

        if (recColor.iGreen < 0)
        {
            recColor.iGreen = 0;
        }
        else if (recColor.iGreen > PALETTE_COLOR_BITS)
        {
            recColor.iGreen = PALETTE_COLOR_BITS;
        }

        rgbFadedPalette[iByte] = (unsigned char)recColor.iRed;
        rgbFadedPalette[iByte + 1] = (unsigned char)recColor.iGreen;
        rgbFadedPalette[iByte + 2] = (unsigned char)recColor.iBlue;
    }

    SetScreenPalette(rgbFadedPalette);
    BuildTextColorIndex();
    MakeShadowPalettes(rgbFadedPalette);
    LoadConsolePreferences();
    dwConsoleErrorColor1A5B34 = rgbTextColorIndex1B9C24[dwConsoleEditColorIndex1A5B24];
    dwConsoleRegularColor1A5B38 = rgbTextColorIndex1B9C24[dwConsoleReportColorIndex1A5B28];
    iTextColorIndex1A5B3C = rgbTextColorIndex1B9C24[dwConsoleScreenColorIndex1A5B2C];
    SetFullPaletteBuffer(pvXnginePaletteBuffer1A3659);
}

// Address: 0x000C0484
// Address: 0x000C0484
unsigned char *LoadColFile(char *strFileName, unsigned char *rgbPalette)
{
    LOG_INCOMPLETE_FUNCTION()

    int iRest;
    int iByte;
    FILE *file;

    Log("GENERAL.LOG", "LoadColFile( %s, %p ) Opening palette file", strFileName, rgbPalette);

    if (rgbPalette == NULL)
    {
        rgbPalette = (unsigned char *)AllocateMemory(PALETTE_RGB_SIZE);
    }

    memset(rgbPalette, 0, PALETTE_RGB_SIZE);

    file = fopenRedguard(strFileName, "rb");

    if (file == NULL)
    {
        strFileAccessError = strFileName;
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "andyvid.c");
        SysExit(14);
    }

    Log("GENERAL.LOG", "LoadColFile( %s, %p ) File length is %d bytes", strFileName, rgbPalette, FileSize(file));

    if (FileSize(file) > PALETTE_RGB_SIZE)
    {
        fseek(file, 8, 0);
        iRest = FileSize(file) - 8;

        for (iByte = 0; iByte < iRest; iByte++)
        {
            rgbPalette[iByte] = (unsigned char)(fgetc(file) >> 2);
        }
    }
    else
    {
        ReadBlock((char *)rgbPalette, (size_t)FileSize(file), file);
    }

    CloseFile(file);
    Log("GENERAL.LOG", "LoadColFile( %s, %p ) Finished", strFileName, rgbPalette);

    return rgbPalette;
}

// Address: 0x000BBAEB
// Address: 0x000BBAEB
void SetScreenPalette(unsigned char *rgbPalette)
{
    LOG_INCOMPLETE_FUNCTION()

    unsigned char rgbBoardPalette[PALETTE_RGB_SIZE];
    int iByte;

    for (iByte = 0; iByte < PALETTE_RGB_SIZE; iByte++)
    {
        rgbBoardPalette[iByte] = (unsigned char)(rgbPalette[iByte] << 2);
    }

    rgbBoardPalette[0] = 0;
    rgbBoardPalette[1] = 0;
    rgbBoardPalette[2] = 0;

    LoadPalette(rgbBoardPalette, (unsigned char)iPaletteNumber1A6E82);
    SetPalette(iPaletteNumber1A6E82);
}

// Address: 0x000C05E5
// Address: 0x000C05E5
void SetFullPaletteBuffer(unsigned char *rgbPalette)
{
    LOG_INCOMPLETE_FUNCTION()

    pvVideoPointer1A84FC = rgbPalette;
    recPaletteWrite3319C6.wFreeCount = 0;
    recPaletteWrite3319C6.wWriteOffset = PALETTE_RGB_SIZE;
    wPaletteOverflowCount1A84F8 = 0;
}

// Address: 0x0002D0DD
// Address: 0x0002D0DD
void BuildTextColorIndex(void)
{
    LOG_INCOMPLETE_FUNCTION()

    pvVideoPointer1A84FC = rgbPaletteBuffer3315C8;
    recPaletteWrite3319C6.wFreeCount = 0;
    recPaletteWrite3319C6.wWriteOffset = PALETTE_RGB_SIZE;
    wPaletteOverflowCount1A84F8 = 0;
    ReadPalette6((unsigned char *)pvVideoPointer1A84FC);

    rgbTextColorIndex1B9C24[0] = 0;
    rgbTextColorIndex1B9C24[1] = (unsigned char)FindTextColor(0x3E, 0x3E, 0x3E);
    rgbTextColorIndex1B9C24[2] = (unsigned char)FindTextColor(0x2A, 0x2A, 0x2A);
    rgbTextColorIndex1B9C24[3] = (unsigned char)FindTextColor(0x20, 0x20, 0x20);
    rgbTextColorIndex1B9C24[4] = (unsigned char)FindTextColor(0x16, 0x16, 0x16);
    rgbTextColorIndex1B9C24[5] = (unsigned char)FindTextColor(0x0C, 0x0C, 0x0C);
    rgbTextColorIndex1B9C24[6] = (unsigned char)FindTextColor(0x20, 0x33, 0x3F);
    rgbTextColorIndex1B9C24[7] = (unsigned char)FindTextColor(0x13, 0x21, 0x2C);
    rgbTextColorIndex1B9C24[8] = (unsigned char)FindTextColor(0x0A, 0x11, 0x1A);
    rgbTextColorIndex1B9C24[9] = (unsigned char)FindTextColor(0x35, 0x03, 0x17);
    rgbTextColorIndex1B9C24[10] = (unsigned char)FindTextColor(0x31, 0x00, 0x00);
    rgbTextColorIndex1B9C24[11] = (unsigned char)FindTextColor(0x3C, 0x00, 0x00);
    rgbTextColorIndex1B9C24[12] = (unsigned char)FindTextColor(0x00, 0x1E, 0x00);
    rgbTextColorIndex1B9C24[13] = (unsigned char)FindTextColor(0x00, 0x2A, 0x00);
    rgbTextColorIndex1B9C24[14] = (unsigned char)FindTextColor(0x00, 0x00, 0x00);
    rgbTextColorIndex1B9C24[15] = (unsigned char)FindTextColor(0x18, 0x00, 0x1C);
    rgbTextColorIndex1B9C24[16] = (unsigned char)FindTextColor(0x3F, 0x3D, 0x3D);
    rgbTextColorIndex1B9C24[17] = (unsigned char)FindTextColor(0x3B, 0x34, 0x34);
    rgbTextColorIndex1B9C24[18] = (unsigned char)FindTextColor(0x25, 0x22, 0x22);
}

// Address: 0x002009D4
char *pvHazeBlockEnd2009D4;

// Address: 0x000507E4
// Address: 0x000507E4
void LoadHazeTables(int iSunSkew)
{
    LOG_INCOMPLETE_FUNCTION()

    char *strArtPath;
    char *pvBuffer;
    FILE *file;

    strArtPath = MakeArtPath("HAZE.000");

    if (pvHazeBlockEnd2009D4 == NULL)
    {
        BuildFogTables(iSunSkew);
        return;
    }

    sprintf(strArtPath + 11, "%03d", iSunSkew);

    pvBuffer = pvHazeBlockEnd2009D4 - 16128;

    file = fopenRedguard(strArtPath, "rb");
    if (file == NULL)
    {
        strFileAccessError = strArtPath;
        SysExit(83);
    }

    ReadBlock(pvBuffer, FileSize(file), file);
    CloseFile(file);
}

// Address: 0x000B9289
// Address: 0x000B9289
void BuildFogTables(int iUnused)
{
    LOG_INCOMPLETE_FUNCTION()

    char strFogFile[128];
    char *pListItem;
    int iLevel;
    int iFogValue;
    int iEndLevel;
    int iIndex;

    (void)iUnused;

    for (iIndex = 0; iIndex < FOG_LEVEL_COUNT; iIndex++)
    {
        rgFogLevelTable1FFEC4[iIndex].bFogLevel = 0;
    }

    sprintf(strFogFile, "fxart\\fog%d.ini", recWorldLoadState1A3F58.iWorldNumber);
    pListItem = ParseOpenFile(strFogFile);

    if (pListItem == NULL)
    {
        pListItem = ParseOpenFile("fxart\\fog.ini");
    }

    if (pListItem != NULL)
    {
        iLevel = GuardAndParseTrueFalseValue(pListItem);

        do
        {
            pListItem = ParseNextListItem(pListItem);

            if (pListItem != NULL)
            {
                iFogValue = GuardAndParseTrueFalseValue(pListItem);
                pListItem = ParseNextListItem(pListItem);
            }
            else
            {
                iFogValue = 0;
            }

            if (pListItem != NULL)
            {
                iEndLevel = GuardAndParseTrueFalseValue(pListItem);
            }
            else
            {
                iEndLevel = 63;
            }

            while (iLevel < iEndLevel)
            {
                rgFogLevelTable1FFEC4[iLevel].bFogLevel = (unsigned char)iFogValue;
                iLevel++;
            }
        } while (iLevel < 63);

        ParseCloseFile();
    }

    for (iIndex = 0; iIndex < 128; iIndex++)
    {
        rgbFogColors1FFFC4[iIndex] = 0;
    }

    for (iIndex = 128; iIndex < 250; iIndex++)
    {
        rgbFogColors1FFFC4[iIndex] = (unsigned char)(2 * (iIndex - 128));
    }

    for (iIndex = 250; iIndex < 256; iIndex++)
    {
        rgbFogColors1FFFC4[iIndex] = 0xFF;
        iIndex++;
    }
}

// Address: 0x000BA3A9
// Address: 0x000BA3A9
void SetIniTextScale(int iUnused)
{
    LOG_INCOMPLETE_FUNCTION()

    (void)iUnused;

    SetTextScale(rec3dfxTextScalePair2006F8.iTextScaleA, rec3dfxTextScalePair2006F8.iTextScaleB);
}

// Address: 0x000BA3D3
// Address: 0x000BA3D3
void SetChromakeyValuesFromSubBlock(ResourceSubBlock *pvSubBlock)
{
    LOG_INCOMPLETE_FUNCTION()

    ResourceTextureRecord *pvTextureRecord;
    FlatPaletteColorRecord *pPaletteColor;
    unsigned char *pbTextureData;
    int iTextureRecord;
    int iPreviousTextureRecord;
    int iTextureRecordCount;

    iPreviousTextureRecord = 0;
    iTextureRecordCount = pvSubBlock->iTextureRecordCount;
    pvTextureRecord = pvSubBlock->pvTextureRecordList;

    while (--iTextureRecordCount != -1)
    {
        iTextureRecord = (int)pvTextureRecord->dwTextureRecord;

        if ((iTextureRecord & 0x80000000) == 0 && iTextureRecord != iPreviousTextureRecord)
        {
            pPaletteColor = FindFlatPaletteColorRecord(GetTextureRecordPaletteColorKey(iTextureRecord) & 0xFFFF);

            if (pPaletteColor != NULL && (pPaletteColor->bFlags & 2) != 0)
            {
                pbTextureData = (unsigned char *)GetTextureRecordTextureData(iTextureRecord);
                rec3dfxTextureList2CA2C4.rgRecords[iTextureRecord].dwChromakeyValue = GetPaletteEntry(*pbTextureData);
            }

            iPreviousTextureRecord = iTextureRecord;
        }

        pvTextureRecord = (ResourceTextureRecord *)((char *)pvTextureRecord + TEXTURE_RECORD_HEADER_SIZE
                                                   + sizeof(ResourceFrameRecord) * pvTextureRecord->bFrameCount);
    }
}

// Address: 0x000BA862
// Address: 0x000BA862
int GetTextureRecordPaletteColorKey(int iTextureRecord)
{
    LOG_INCOMPLETE_FUNCTION()

    char strColorIndex[4];
    char strPaletteIndex[7];
    unsigned int dwHash;
    int iColorKey;

    if (iTextureRecord < 0)
    {
        return 0;
    }

    dwHash = rec3dfxTextureList2CA2C4.rgRecords[iTextureRecord].dwOffset28;
    WriteTextureNameFromHash(strPaletteIndex, dwHash);

    strColorIndex[0] = strPaletteIndex[3];
    strColorIndex[1] = strPaletteIndex[4];
    strColorIndex[2] = strPaletteIndex[5];
    strPaletteIndex[3] = '\0';
    strPaletteIndex[0] = (char)(toupper((unsigned char)strPaletteIndex[0]) - 0x11);
    strColorIndex[3] = '\0';

    iColorKey = atoi_(strPaletteIndex) << 7;
    iColorKey |= atoi_(strColorIndex) & 0x7F;

    return iColorKey;
}

// Address: 0x000AB7E5
// Address: 0x000AB7E5
void FadeToBlack(int iDirection)
{
    LOG_INCOMPLETE_FUNCTION()

    MenuPageRecord *pvPage = rgMenuPages;
    int iFadeValue;
    int iPage;

    if (iDirection >= 0)
    {
        iFadeValue = -256;
    }
    else
    {
        iFadeValue = 0;
    }

    iDirection *= 12;

    if (iSystemStartFade == 1)
    {
        dwSkyMode1A6E8E = 0;
        PrepareFrameRate();

        while (iFadeValue >= -256 && iFadeValue <= 0)
        {
            PrepareFrameRate();

            if (recFrameRateState1A461C.iFrameStepMeasured != 0)
            {
                SetupSceneFog();
                ClearRenderCounters();

                for (iPage = 0; iPage < MENU_PAGE_COUNT; iPage++)
                {
                    if (rgMenuPages[iPage].pvAnimationSubBlock == NULL)
                    {
                        continue;
                    }

                    pvPage = &rgMenuPages[iPage];

                    if (pvPage->pvAnimationSubBlock == NULL)
                    {
                        continue;
                    }

                    if (pvPage->iSlider < pvPage->pvAnimationSubBlock->iBlockCount)
                    {
                        DrawAnimationFrame(&pvPage->recAnimation, pvPage->iSlider);
                    }
                    else
                    {
                        DrawAnimationFrame(&pvPage->recAnimation, pvPage->pvAnimationSubBlock->iBlockCount - 1);
                    }
                }

                FlushRenderBuffer(2);
                iFadeValue += recFrameRateState1A461C.iFrameStepMeasured * iDirection;
                Set3dfxTextState(0, iFadeValue);
                RefreshVideo(1);
            }
        }
    }
}

// Address: 0x000BA570
// Address: 0x000BA570
char *Init3dfxSurface(int iMode, int iFlags)
{
    LOG_INCOMPLETE_FUNCTION()

    (void)iMode;
    (void)iFlags;

    recScreenGeometry2006DC.iBytesPerPixel = 1;
    recScreenGeometry2006DC.iRowBytes = recScreenGeometry2006DC.iBytesPerPixel * recScreenGeometry2006DC.iHeight;
    recScreenGeometry2006DC.iTotalBytes = recScreenGeometry2006DC.iHeight * recScreenGeometry2006DC.iWidth;
    rec3dfxClipOrigin1A7DE0.recPosition.iY = 0;
    rec3dfxClipOrigin1A7DE0.recPosition.iX = rec3dfxClipOrigin1A7DE0.recPosition.iY;
    rec3dfxBoardSize1A7DE8.iWidthMinusOne = recScreenGeometry2006DC.iHeight - 1;
    rec3dfxBoardSize1A7DE8.iHeightMinusOne = recScreenGeometry2006DC.iWidth - 1;
    pv3dfxScreenBuffer1A3318 = pv3dfxSurfaceBuffer1A331C;
    pv3dfxDrawBuffer1A3314 = pv3dfxScreenBuffer1A3318;
    pv3dfxDrawTarget1A6E86 = pv3dfxDrawBuffer1A3314;

    return pv3dfxDrawBuffer1A3314;
}

// Address: 0x000C0D05
// Address: 0x000C0D05
int SaveStartupPalette()
{
    LOG_INCOMPLETE_FUNCTION()

    return ReadPalette6(rgbStartupPalette201FB8);
}

// Address: 0x000C0D24
// Address: 0x000C0D24
void RestoreStartupPalette()
{
    LOG_INCOMPLETE_FUNCTION()

    SetScreenPalette(rgbStartupPalette201FB8);
}

// Address: 0x000B7A6B
// Address: 0x000B7A6B
int SetupSceneFog(void)
{
    LOG_INCOMPLETE_FUNCTION()

    float fFar;
    float fNear;

    iUnknown1A6E71 = 0;
    iUnknown1A6E6D = iUnknown1A6E71;

    Set3dfxClearColor(recSceneFogColor1A6EFD.recColor.fltRed, recSceneFogColor1A6EFD.recColor.fltGreen, recSceneFogColor1A6EFD.recColor.fltBlue);
    Set3dfxFogColor(recSceneFogColor1A6EFD.recColor.fltRed, recSceneFogColor1A6EFD.recColor.fltGreen, recSceneFogColor1A6EFD.recColor.fltBlue);

    if (dwSkyMode1A6E8E != FALSE)
    {
        SetFog(THREEDFX_FOG_MODE_FOG_LEVELS, rgbFogColors1FFFC4, 0, 0, 0.0f, 0.0f);
        SetPalette(3);
        SetDepthRange(1.0f, 65535.0f);
        ClearRenderBuffer(0);

        fFar = (float)(recXngineClipPlanes2009F0.iBackPlaneSHL8 >> 8);
        fNear = (float)(recXngineClipPlanes2009F0.iFrontPlaneSHL8 >> 8);
        SetDepthRange(fNear, fFar);

        SetPalette(iPaletteNumber1A6E82);
    }
    else
    {
        ClearRenderBuffer(2);
    }

    return SetFog(THREEDFX_FOG_MODE_FOG_LEVELS, (unsigned char *)rgFogLevelTable1FFEC4, 0, 0, 0.0f, 0.0f);
}

// Address: 0x000BCFCF
int BuildBitmapTiles(char *pvBitmapData, struct BitmapEntry *pvEntry, uint16_t wHeight, uint16_t wWidth, char *strFileName)
{
    LOG_INCOMPLETE_FUNCTION()

    char strTextureName[16];
    char *pvTileBlock;
    char *pvTileData;
    char *pvTileSource;
    int iTextureIndex;
    uint16_t wTileWidth;
    uint16_t wTileHeight;
    uint16_t wRowHeight;
    uint16_t wRowSkip;
    int iNameLength;
    uint16_t wRemainingWidth;
    int iRecordIndex;
    int16_t wWidthClass;
    int16_t wHeightClass;
    char bDrawTile = TRUE;
    int i;

    pvEntry->rgpiBitmapData = (int *)AllocateMemory(BITMAP_DATA_SLOT_COUNT * (int)sizeof(int));

    strcpy(strTextureName, GetUppercaseFileName(strFileName));
    iNameLength = (int)strlen(strTextureName);
    if (iNameLength > FXTEX_NAME_LENGTH)
    {
        iNameLength = FXTEX_NAME_LENGTH;
    }
    strTextureName[iNameLength] = '\0';
    strTextureName[iNameLength - 1] = 'A';
    iTextureIndex = TextureNameHash(strTextureName);

    for (i = 0; i < BITMAP_DATA_SLOT_COUNT; i++)
    {
        switch (i)
        {
        case 1:
            if (wWidth <= BITMAP_TILE_SIZE)
            {
                bDrawTile = FALSE;
            }
            break;

        case 2:
            if (wWidth <= 2 * BITMAP_TILE_SIZE)
            {
                bDrawTile = FALSE;
            }
            break;

        case 3:
            if (wHeight <= BITMAP_TILE_SIZE)
            {
                bDrawTile = FALSE;
            }
            break;

        case 4:
            if (wHeight <= BITMAP_TILE_SIZE || wWidth <= BITMAP_TILE_SIZE)
            {
                bDrawTile = FALSE;
            }
            break;

        case 5:
            if (wHeight <= BITMAP_TILE_SIZE || wWidth <= 2 * BITMAP_TILE_SIZE)
            {
                bDrawTile = FALSE;
            }
            break;

        default:
            break;
        }

        if (bDrawTile)
        {
            wTileHeight = wHeight;
            pvTileSource = pvBitmapData;

            if (i <= 2)
            {
                if (wTileHeight > BITMAP_TILE_SIZE)
                {
                    wTileHeight = BITMAP_TILE_SIZE;
                }
            }
            else
            {
                wTileHeight -= BITMAP_TILE_SIZE;
                pvTileSource += BITMAP_TILE_SIZE * wWidth;
            }

            switch (i)
            {
            case 0:
            case 3:
                if (wWidth <= BITMAP_TILE_SIZE)
                {
                    wTileWidth = wWidth;
                    wRowSkip = 0;
                }
                else
                {
                    wTileWidth = BITMAP_TILE_SIZE;
                    wRowSkip = (uint16_t)(wWidth - BITMAP_TILE_SIZE);
                }
                break;

            case 1:
            case 4:
                pvTileSource += BITMAP_TILE_SIZE;
                wRemainingWidth = (uint16_t)(wWidth - BITMAP_TILE_SIZE);
                if (wRemainingWidth <= BITMAP_TILE_SIZE)
                {
                    wRemainingWidth = 0;
                }
                else
                {
                    wRemainingWidth = (uint16_t)(wRemainingWidth - BITMAP_TILE_SIZE);
                }
                wTileWidth = (uint16_t)(wWidth - wRemainingWidth - BITMAP_TILE_SIZE);
                wRowSkip = (uint16_t)(wRemainingWidth + BITMAP_TILE_SIZE);
                break;

            case 2:
            case 5:
                pvTileSource += 2 * BITMAP_TILE_SIZE;
                wTileWidth = (uint16_t)(wWidth - 2 * BITMAP_TILE_SIZE);
                wRowSkip = 2 * BITMAP_TILE_SIZE;
                break;

            default:
                break;
            }

            wRowHeight = wTileHeight;
            pvTileBlock = (char *)AllocateMemory(wTileWidth * wRowHeight);
            pvTileData = pvTileBlock;
            GetTextureSizeClass(wTileWidth, wRowHeight, &wHeightClass, &wWidthClass);

            while (--wTileHeight != 0xFFFF)
            {
                memcpy(pvTileData, pvTileSource, wTileWidth);
                pvTileData += wTileWidth;
                pvTileSource += wTileWidth + wRowSkip;
            }

            iRecordIndex = AcquireTextureRecord(wWidthClass, wHeightClass, 0);
            pvEntry->rgpiBitmapData[i] = (unsigned short)iRecordIndex;
            SetupTextureTile(iRecordIndex, wTileWidth, wTileWidth, wRowHeight, (unsigned char *)pvTileBlock, NULL, 0);
            rec3dfxTextureList2CA2C4.rgRecords[(unsigned short)iRecordIndex].dwOffset28 = iTextureIndex;
            iTextureIndex++;

#if defined(_DEBUG)
            if (i == 0)
            {
                unsigned char *pvTileBytes = (unsigned char *)pvTileBlock;
                unsigned char *pvBlockBytes = (unsigned char *)rec3dfxTextureList2CA2C4.rgRecords[iRecordIndex].tSourceInfo.data;
                int iBlockWidth = (int)rec3dfxTextureList2CA2C4.rgRecords[iRecordIndex].dwTextureWidth;
                int iBlockHeight = (int)rec3dfxTextureList2CA2C4.rgRecords[iRecordIndex].dwTextureHeight;
                int iTileSize = (int)wTileWidth * (int)wRowHeight;
                int iBlockSize = iBlockWidth * iBlockHeight;
                int iTileOffset = 4184;
                int iBlockOffset = 4184;
                int iTileSum = 0;
                int iBlockSum = 0;
                int iTileByte0 = -1;
                int iTileByte1 = -1;
                int iTileByte2 = -1;
                int iBlockByte0 = -1;
                int iBlockByte1 = -1;
                int iBlockByte2 = -1;
                int iSum;

                if (iTileSize - 3 < iTileOffset)
                {
                    iTileOffset = iTileSize - 3;
                }

                if (iBlockSize - 3 < iBlockOffset)
                {
                    iBlockOffset = iBlockSize - 3;
                }

                if (iTileOffset < 0)
                {
                    iTileOffset = 0;
                }

                if (iBlockOffset < 0)
                {
                    iBlockOffset = 0;
                }

                for (iSum = 0; iSum < iTileSize; iSum++)
                {
                    iTileSum += pvTileBytes[iSum];
                }

                if (iTileSize >= 3)
                {
                    iTileByte0 = pvTileBytes[iTileOffset];
                    iTileByte1 = pvTileBytes[iTileOffset + 1];
                    iTileByte2 = pvTileBytes[iTileOffset + 2];
                }

                if (pvBlockBytes != NULL)
                {
                    for (iSum = 0; iSum < iBlockSize; iSum++)
                    {
                        iBlockSum += pvBlockBytes[iSum];
                    }

                    if (iBlockSize >= 3)
                    {
                        iBlockByte0 = pvBlockBytes[iBlockOffset];
                        iBlockByte1 = pvBlockBytes[iBlockOffset + 1];
                        iBlockByte2 = pvBlockBytes[iBlockOffset + 2];
                    }
                }

                Log("GENERAL.LOG",
                    "TILE %s tilew=%d rowh=%d classw=%d classh=%d rec=%d tilesize=%d tilesum=%d "
                    "blockw=%d blockh=%d blocksum=%d off=%d,%d tile=%d,%d,%d block=%d,%d,%d",
                    strTextureName, wTileWidth, wRowHeight, wWidthClass, wHeightClass, iRecordIndex,
                    iTileSize, iTileSum, iBlockWidth, iBlockHeight, iBlockSum,
                    iTileOffset, iBlockOffset,
                    iTileByte0, iTileByte1, iTileByte2,
                    iBlockByte0, iBlockByte1, iBlockByte2);
            }
#endif

            FreeMemory(pvTileBlock);
        }
        else
        {
            pvEntry->rgpiBitmapData[i] = -1;
        }

        bDrawTile = TRUE;
    }

    return i;
}

// Address: 0x000B806D
void AdjustTextureSizeClassWeights(TextureSizeClassWeight *rgSizeWeights)
{
    LOG_INCOMPLETE_FUNCTION()

    if (rgSizeWeights[16].fShare > 0.06 && rgSizeWeights[4].fShare != 0.0f)
    {
        rgSizeWeights[4].fShare += 0.04f;
        rgSizeWeights[16].fShare += -0.04f;
    }

    if (rgSizeWeights[14].fShare > 0.06 && rgSizeWeights[6].fShare != 0.0f)
    {
        rgSizeWeights[6].fShare += 0.04f;
        rgSizeWeights[14].fShare += -0.04f;
    }

    if (rgSizeWeights[14].fShare > 0.06 && rgSizeWeights[7].fShare != 0.0f)
    {
        rgSizeWeights[7].fShare += 0.04f;
        rgSizeWeights[14].fShare += -0.04f;
    }

    if (rgSizeWeights[16].fShare > 0.04 && rgSizeWeights[10].fShare != 0.0f)
    {
        rgSizeWeights[10].fShare += 0.02f;
        rgSizeWeights[16].fShare += -0.02f;
    }

    if (rgSizeWeights[16].fShare > 0.04 && rgSizeWeights[11].fShare != 0.0f)
    {
        rgSizeWeights[11].fShare += 0.02f;
        rgSizeWeights[16].fShare += -0.02f;
    }
}

// Address: 0x000BFDB7
// Address: 0x000BFDB7
void PrintCenteredText(int iX, int iY, int iWidth, char *strFormat, ...)
{
    LOG_INCOMPLETE_FUNCTION()

    va_list arguments;
    char *strBuffer = strFormattedBuffer[0];

    va_start(arguments, strFormat);
    vsprintf(strBuffer, strFormat, arguments);
    va_end(arguments);

    if (iSystemDisableText == 0)
    {
        iX += (iWidth - GetTextWidth(strBuffer)) / 2;
        PrintTextAt(iX, iY, strBuffer);
    }
}



// Address: 0x000B8223
// Address: 0x000B8223
int DrawEffectFlatB8223(int iX, int iY, int iTextureIndex, int iZ, int iAnimationFrame, int iFlags, int iScaleTimes256)
{
    LOG_INCOMPLETE_FUNCTION()

    return FillDrawTableEntryDB614(iTextureIndex, iAnimationFrame, (float)iX, (float)iY, (float)iZ,
        (float)iXngineAmbientLight, (float)iScaleTimes256 * 0.00390625f, 140.0f, 1.0f,
        iFlags | THREEDFX_FILL_FLAG_NO_DEPTH_WRITE);
}

// Address: 0x000B829A
// Address: 0x000B829A
int ShowMarkerB829A(int iX, int iY, unsigned short usMarkerMode, int iZ, int iAnimationFrame, int iFlags, int iScaleTimes256)
{
    LOG_INCOMPLETE_FUNCTION()

    if (usMarkerMode == 0xFFFF)
    {
        return usMarkerMode;
    }

    return FillDrawTableEntryDB614(usMarkerMode, iAnimationFrame, (float)iX, (float)iY, (float)iZ,
        (float)iXngineAmbientLight, (float)iScaleTimes256 * 0.00390625f, 255.0f, 1.0f, iFlags);
}

// Address: 0x000B831D
int16_t DrawMapFlatB831D(struct MapFlatRecord *pvFlat)
{
    LOG_INCOMPLETE_FUNCTION()

    FlatPaletteColorRecord *pvPaletteColor;
    float fAlpha = 255.0f;
    int iDrawFlags = 1;
    int iBrightness = iXngineAmbientLight;
    int16_t wFlatColor = pvFlat->wFlatColor;

    if (wFlatColor != -1)
    {
        pvPaletteColor = FindFlatPaletteColorRecord((unsigned short)pvFlat->wFlatColor);
        if (pvPaletteColor != NULL)
        {
            fAlpha = (float)(pvPaletteColor->bScale + 1);
            iDrawFlags = pvPaletteColor->bFlags | 1;
            if (fAlpha < 254.0f)
            {
                iBrightness = 255;
            }
        }

        FillDrawTableEntryDB614((unsigned short)pvFlat->wTextureIndex, -1, (float)pvFlat->recPosition.iX, (float)pvFlat->recPosition.iY, (float)pvFlat->recPosition.iZ,
            (float)iBrightness, 1.0f, fAlpha, 1.0f, iDrawFlags);
    }

    return wFlatColor;
}

// Address: 0x000B8405
// Address: 0x000B8405
void DrawTorchLightFlat(int iX, int iY, int iZ)
{
    LOG_INCOMPLETE_FUNCTION()

    FlatPaletteColorRecord *pvPaletteColor;
    float fAlpha = 255.0f;
    int iDrawFlags = THREEDFX_FILL_FLAG_DOUBLE_HEIGHT_DOWN;

    if (iTorchLightTextureIndex1A6F4E != -1)
    {
        pvPaletteColor = FindFlatPaletteColorRecord(iTorchLightTextureIndex1A6F4E);
        if (pvPaletteColor != NULL)
        {
            fAlpha = (float)(pvPaletteColor->bScale + 1);
            iDrawFlags = pvPaletteColor->bFlags | THREEDFX_FILL_FLAG_DOUBLE_HEIGHT_DOWN;
        }

        FillDrawTableEntryDB614(iTorchLightTextureIndex1A6F4E, -1, (float)iX, (float)iY, (float)iZ,
            255.0f, 1.0f, fAlpha, 1.0f, iDrawFlags);
    }
}

// Address: 0x000B85CC
// Address: 0x000B85CC
void DrawParticleFlatB85CC(struct IncompleteParticleRecord *pvParticle, int iPositionX, int iPositionY, int iPositionZ)
{
    LOG_INCOMPLETE_FUNCTION()

    FlatPaletteColorRecord *pvPaletteColor;
    float fAlpha = 255.0f;
    int iDrawFlags = 1;

    if (pvParticle->wFlatColor != -1)
    {
        if (pvParticle->wTextureIndex == 0)
        {
            pvParticle->wTextureIndex = (int16_t)LoadFlatPaletteTexture((unsigned short)pvParticle->wFlatColor);
        }

        pvPaletteColor = FindFlatPaletteColorRecord((unsigned short)pvParticle->wFlatColor);
        if (pvPaletteColor != NULL)
        {
            fAlpha = (float)(pvPaletteColor->bScale + 1);
            iDrawFlags |= pvPaletteColor->bFlags;
        }

        FillDrawTableEntryDB614((unsigned short)pvParticle->wTextureIndex, -1, (float)iPositionX, (float)iPositionY, (float)iPositionZ,
            255.0f, 1.0f, fAlpha, 1.0f, iDrawFlags);
    }
}

// Address: 0x000B8723
void PlotScreenCirclePointsB8723(int16_t iOffsetX, int16_t iOffsetY)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPointXY recCenter;
    recCenter.iX = wCircleCenterX200A38;
    recCenter.iY = recSkyRotation200A3A.wOffset0;

    SetAdditiveDrawState();
    Set3dfxColorIndex((unsigned char)dwConsoleRegularColor1A5B38);

    DrawScreenPointClamped(recCenter.iX + iOffsetX, recCenter.iY + iOffsetY, 255, recCenter.iX);
    DrawScreenPointClamped(recCenter.iX + iOffsetX, recCenter.iY - iOffsetY, 255, recCenter.iX);
    DrawScreenPointClamped(recCenter.iX - iOffsetX, recCenter.iY + iOffsetY, 255, recCenter.iX);
    DrawScreenPointClamped(recCenter.iX - iOffsetX, recCenter.iY - iOffsetY, 255, recCenter.iX);
    DrawScreenPointClamped(recCenter.iX + iOffsetY, recCenter.iY + iOffsetX, 255, recCenter.iX);
    DrawScreenPointClamped(recCenter.iX - iOffsetY, recCenter.iY + iOffsetX, 255, recCenter.iX);
    DrawScreenPointClamped(recCenter.iX + iOffsetY, recCenter.iY - iOffsetX, 255, recCenter.iX);
    DrawScreenPointClamped(recCenter.iX - iOffsetY, recCenter.iY - iOffsetX, 255, recCenter.iX);

    SetOpaqueDrawState();
}

// Address: 0x000B8899
int DrawScreenCircleB8899(int16_t iCenterX, int16_t iCenterY, int16_t iRadius)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPointXY recAxis;
    int iXStep;
    int iXYStep;
    int iDecision;

    wCircleCenterX200A38 = iCenterX;
    recSkyRotation200A3A.wOffset0 = iCenterY;

    recAxis.iX = 0;
    recAxis.iY = iRadius;

    iXStep = 3;
    iXYStep = 5 - 2 * iRadius;
    iDecision = 1 - iRadius;

    PlotScreenCirclePointsB8723((int16_t)recAxis.iX, (int16_t)recAxis.iY);

    while (recAxis.iY > recAxis.iX)
    {
        if (iDecision >= 0)
        {
            iDecision += iXYStep;
            iXStep += 2;
            iXYStep += 4;
            ++recAxis.iX;
            --recAxis.iY;
        }
        else
        {
            iDecision += iXStep;
            iXStep += 2;
            iXYStep += 2;
            ++recAxis.iX;
        }

        PlotScreenCirclePointsB8723((int16_t)recAxis.iX, (int16_t)recAxis.iY);
    }

    return recAxis.iY;
}

// Address: 0x001A7006
InkColors1A7006 recInkColors1A7006 = { 1, 0, 1 };

