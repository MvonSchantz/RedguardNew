
#include "redguard.h"
#include "3dfx.h"
#include "fxtex.h"
#include "glide.h"
#include "glideext.h"

#include <fcntl.h>
#include <float.h>
#include <io.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "3dobjman.h"
#include "andyvid.h"
#include "camera.h"
#include "candle.h"
#include "collide.h"
#include "compass.h"
#include "console.h"
#include "control.h"
#include "disk.h"
#include "DosEmulation.h"
#include "fileio.h"
#include "flags.h"
#include "heapman.h"
#include "ini.h"
#include "item.h"
#include "log.h"
#include "logbook.h"
#include "main.h"
#include "memory.h"
#include "mnuinv.h"
#include "mnumain.h"
#include "mprintf.h"
#include "parse.h"
#include "physics.h"
#include "player.h"
#include "rai.h"
#include "rope.h"
#include "rtx.h"
#include "savegame.h"
#include "session.h"
#include "smacker.h"
#include "speed.h"
#include "system.h"
#include "task.h"
#include "transfer.h"
#include "usermark.h"
#include "world.h"
#include "xngine.h"
#include "WatcomEmulation.h"
#include "windows.h"
#include "sys/stat.h"
#include "direct.h"

// Address: 0x00226BE4
PaletteBlock rgPaletteBlocks226BE4[PALETTE_BLOCK_COUNT + 1];

// Address: 0x001A7E04
char str3dfxPath1A7E04[THREEDFX_PATH_SIZE];

// Address: 0x001A800C
char str3dfxArtPath1A800C[THREEDFX_PATH_SIZE];

// Address: 0x001A812C
// Address: 0x001A8130
// Address: 0x001A8134
// Address: 0x001A8138
int dw3dfxDrawWindowActive1A812C;
float flt3dfxDrawWindowScale1A8130;
int dw3dfxDrawWindowAngleBase1A8134;
int dw3dfxDrawWindowAngleScale1A8138;

void *pv3dfxTextureBlock1A810C;
void *pv3dfxTextureBlock2A8110;
int dw3dfxTextureWidth1A8114;
int dw3dfxTextureHeight1A8118;
int dw3dfxTextureSize1A811C;

// Address: 0x00226B58
ScapeTextureFileHeader recScapeTextureFileHeader226B58;

const float rgfltTextureAngle1D9080[THREEDFX_SCAPE_HAZE_SOURCE_COUNT] = {
    0.0f, 40.0f, 40.0f, 40.0f,
    80.0f, 80.0f, 80.0f, 120.0f,
    120.0f, 120.0f, 160.0f, 160.0f,
    160.0f, 200.0f, 200.0f, 200.0f,
    240.0f, 240.0f, 240.0f, 280.0f,
    280.0f, 320.0f, 320.0f, 320.0f,
    360.0f, 360.0f, 400.0f, 400.0f,
    400.0f, 440.0f, 440.0f, 480.0f,
    480.0f, 480.0f, 520.0f, 520.0f,
    560.0f, 560.0f, 600.0f, 600.0f,
    600.0f, 640.0f, 640.0f, 680.0f,
    680.0f, 720.0f, 720.0f, 760.0f,
    760.0f, 800.0f, 800.0f, 840.0f,
    840.0f, 880.0f, 880.0f, 920.0f,
    920.0f, 960.0f, 1000.0f, 1000.0f,
    1040.0f, 1040.0f, 1080.0f, 1120.0f,
    1120.0f, 1160.0f, 1160.0f, 1200.0f,
    1240.0f, 1240.0f, 1280.0f, 1320.0f,
    1320.0f, 1360.0f, 1400.0f, 1440.0f,
    1440.0f, 1480.0f, 1520.0f, 1560.0f,
    1600.0f, 1600.0f, 1640.0f, 1680.0f,
    1720.0f, 1760.0f, 1800.0f, 1840.0f,
    1880.0f, 1920.0f, 1960.0f, 2000.0f,
    2040.0f, 2080.0f, 2120.0f, 2200.0f,
    2240.0f, 2280.0f, 2320.0f, 2400.0f,
    2440.0f, 2520.0f, 2560.0f, 2640.0f,
    2680.0f, 2760.0f, 2840.0f, 2920.0f,
    3000.0f, 3080.0f, 3160.0f, 3240.0f,
    3360.0f, 3440.0f, 3560.0f, 3680.0f,
    3800.0f, 3960.0f, 4080.0f, 4280.0f,
    4440.0f, 4680.0f, 4920.0f, 5200.0f,
    5560.0f, 6040.0f, 6680.0f, 7760.0f
};
float rgfltScapeHaze211068[THREEDFX_SCAPE_HAZE_TABLE_COUNT];

int rgiScapeTextureRecord211268[THREEDFX_SCAPE_TEXTURE_COUNT];
float rgfltScapeTextureCornerOffset211368[THREEDFX_SCAPE_TEXTURE_CORNER_OFFSET_COUNT];

ScapeCellRecord rgrecScapeCell211428[THREEDFX_SCAPE_CELL_COUNT];
int rgiScapeCellFlag20FE58[THREEDFX_SCAPE_CELL_COUNT];

// Address: 0x001A8128
int bScapeHazeActive1A8128;

// Address: 0x001A7DCC
void *(*pfnAllocateMemory1A7DCC)(size_t size) = AllocateMemory;

// Address: 0x001A7DD0
void (*pfnFreeMemory1A7DD0)(void *ptr) = FreeMemory;

// Address: 0x001A7DE8
ThreedfxBoardSize1A7DE8 rec3dfxBoardSize1A7DE8 = { 639, 479, 640, 480 };

// Address: 0x001A7DE0
ThreedfxClipOrigin1A7DE0 rec3dfxClipOrigin1A7DE0;

// Address: 0x001A7DD8
int iBufferSwapInterval1A7DD8;

// Address: 0x001A7F04
char strResourceObjectName1A7F04[256];

// Address: 0x001A8004
int dwSubBlockAllocatedSize1A8004;

// Address: 0x001A8008
int dwUvTripleCount1A8008;

// Address: 0x0024A9EC
ThreedfxTextScale24A9EC rec3dfxTextScale24A9EC;

// Address: 0x002BF8EC
float flt3dfxDepthNear2BF8EC;

// Address: 0x002BF8E8
float flt3dfxDepthFar2BF8E8;

int dw3dfxRenderCounter2BF8F0;
int dw3dfxRenderCounter2BF8F4;
int dw3dfxRenderCounter2BF8F8;
int dw3dfxRenderCounter2BF8FC;

// Address: 0x002BF9D0
int dw3dfxHazeMode2BF9D0;

// Address: 0x002BF9CC
int dw3dfxSkyMode2BF9CC;

// Address: 0x0024A9C8
ThreedfxHazeParameters24A9C8 rec3dfxHazeParameters24A9C8;

// Address: 0x0024A9F8
ThreedfxSkyParameters24A9F8 rec3dfxSkyParameters24A9F8;

// Address: 0x001A8120
CameraPositionCache1A8120 recCameraPositionCache1A8120;

// Address: 0x0020FE28
ThreedfxDrawCorner20FE28 rgrec3dfxDrawCorner20FE28[THREEDFX_DRAW_CORNER_COUNT];

ThreedfxDrawRecord243564 rgrec3dfxClipRecordBlock242E80[THREEDFX_CLIP_RECORD_BLOCK_SLOTS];
ThreedfxDrawRecord243564 *rgrec3dfxDrawRecord242EA4 = &rgrec3dfxClipRecordBlock242E80[THREEDFX_CLIP_RECORD_SLACK_SLOTS];
ThreedfxDrawRecord243564 *rgrec3dfxDrawRecord243564 = &rgrec3dfxClipRecordBlock242E80[THREEDFX_CLIP_RECORD_STRIDE + THREEDFX_CLIP_RECORD_SLACK_SLOTS];

// Address: 0x002C21E8
ThreedfxDrawRecord243564 *prec3dfxDrawRecord2C21E8;

// Address: 0x0024AA5C
ScapeCellRecord *rgprec3dfxScapeCellCorner24AA5C[THREEDFX_SCAPE_TRIANGLE_VERTEX_COUNT];

// Address: 0x0024AA68
int i3dfxPalette24AA68;

// Address: 0x001A7DDC
int i3dfxResolution1A7DDC;


// Address: 0x001A7DD4
int i3dfxClearColor1A7DD4;

// Address: 0x002CA278
int i3dfxSwapCounter2CA278;

float flt3dfxColor255CB4;
float flt3dfxColor255CB8;
float flt3dfxColor255CBC;

// Address: 0x0022ABE8
ThreedfxColor22ABE8 rec3dfxColor22ABE8;

// Address: 0x0024AA6C
float flt3dfxDrawValue24AA6C;

ThreedfxDrawRecord243564 *prec3dfxClipRecord2BF9E0;
ThreedfxDrawRecord243564 *prec3dfxClipScratchRecord2BF9DC;

// Address: 0x002BF9E4
float rgflt3dfxAngleTable2BF9E4[THREEDFX_ANGLE_TABLE_SIZE];

// Address: 0x001A7E00
float *rgflt3dfxCosTable1A7E00 = rgflt3dfxAngleTable2BF9E4 + THREEDFX_ANGLE_TABLE_COS_OFFSET;


// Address: 0x0024AA40
int i3dfxOriginX24AA40;

// Address: 0x0024AA44
int i3dfxOriginY24AA44;

// Address: 0x0024AA4C
float flt3dfxWidth24AA4C;

// Address: 0x0024AA50
float flt3dfxHeight24AA50;

// Address: 0x0024AA54
float flt3dfxAspect24AA54;

// Address: 0x0024AA58
float flt3dfxInvScale24AA58;

// Address: 0x002C21F0
float flt3dfxAspect2C21F0;

// Address: 0x002C21F4
int dw3dfxRenderCounter2C21F4;

// Address: 0x002C21F8
float flt3dfxCenterX2C21F8;

// Address: 0x002C21FC
float flt3dfxCenterY2C21FC;

// Address: 0x002C2200
float flt3dfxHeightOverWidth2C2200;

// Address: 0x002C2204
int dw3dfxRenderCounter2C2204;

// Address: 0x002C222C
float rgflt3dfxScreenMatrix2C222C[9];

// Address: 0x002C2250
int dw3dfxDrawQueueCount2C2250;

AnimationRecord *rg3dfxDrawQueue2C2254[THREEDFX_DRAW_QUEUE_CAPACITY];
FloatPoint rgrec3dfxDrawQueuePosition2C4254[THREEDFX_DRAW_QUEUE_CAPACITY];

// Address: 0x002CA254
int dw3dfxRenderCounter2CA254;

// Address: 0x002CA258
float flt3dfxHalfWidth2CA258;

// Address: 0x002CA25C
float flt3dfxHalfHeight2CA25C;

// Address: 0x002CA260
int dw3dfxDrawnTextureCount2CA260;

// Address: 0x0024AA48
ThreedfxPlaneBuilderFn pv3dfxPlaneBuilder24AA48;

// Address: 0x0024AA70
int dwFpuControlWord24AA70;

int rgdw3dfxReciprocalSqrtTable243C00[THREEDFX_SQRT_INDEX_COUNT];

// Address: 0x00244000
float rgflt3dfxAsinTable244000[THREEDFX_ASIN_SAMPLE_COUNT];

// Address: 0x00246000
int rgdw3dfxSqrtTable246000[THREEDFX_SQRT_INDEX_COUNT];

// Address: 0x00246400
float rgflt3dfxAcosTable246400[THREEDFX_ASIN_SAMPLE_COUNT];

// Address: 0x00248400
int rg3dfxRowWordTable248400[THREEDFX_ROW_TABLE_SIZE];

// Address: 0x002496C0
int rg3dfxRowDwordTable2496C0[THREEDFX_ROW_TABLE_SIZE];

// Address: 0x00200750
int rg3dfxTextureRowTable200750[THREEDFX_TEXTURE_ROW_TABLE_SIZE];

int iLightOn255C7C;

// Address: 0x00255C8C
ThreedfxLight255C8C rec3dfxLight255C8C;

FloatColor rec3dfxOverrideColor255C80;
FloatPoint rec3dfxLightDirection255CA4;
int dw3dfxOverrideColorFlag255CB0;

// Address: 0x0022ABF4
FloatColor rec3dfxFadeColor22ABF4;

int *pvPaletteColorSource1A7DF8;
int dwPaletteColorIndex1A7DFC;

ThreedfxDrawBlockRecord rg3dfxDrawBlock22AC00[THREEDFX_DRAW_BLOCK_RECORD_COUNT];
float flt3dfxColor255CC0;
float flt3dfxColor255CC4;
float flt3dfxColor255CC8;
float flt3dfxValue255CCC;
int i3dfxDrawBlockRecordIndex255CD0;
char b3dfxBlockFlag1A7CCC;

AnimationRecord rg3dfxTableEntries255CD8[THREEDFX_TABLE_ENTRY_COUNT];
ThreedfxTableRecord27CCD8 rgrec3dfxTableRecord27CCD8[THREEDFX_TABLE_ENTRY_COUNT];
ThreedfxTableVertices28CCD8 rg3dfxTableVertices28CCD8[THREEDFX_TABLE_ENTRY_COUNT];
ThreedfxTableRecord298CD8 rgrec3dfxTableRecord298CD8[THREEDFX_TABLE_ENTRY_COUNT];
ThreedfxTableRecord29CCD8 rgrec3dfxTableRecord29CCD8[THREEDFX_TABLE_ENTRY_COUNT];
ThreedfxTableTriplePointers2A8CD8 rgrec3dfxTableTriplePointers2A8CD8[THREEDFX_TABLE_ENTRY_COUNT];
ThreedfxTableRecord2ACCD8 rgrec3dfxTableRecord2ACCD8[THREEDFX_TABLE_ENTRY_COUNT];
ThreedfxTableUvPairs2B74D8 rg3dfxTableUvPairs2B74D8[THREEDFX_TABLE_ENTRY_COUNT];
ThreedfxStateBlock2BF4D8 rec3dfxStateBlock2BF4D8;

// Address: 0x000DD724
void SetBufferSwapInterval(int iInterval)
{
    LOG_INCOMPLETE_FUNCTION()

    iBufferSwapInterval1A7DD8 = iInterval;
}

// Address: 0x000E1804
void Set3dfxPath(char *strPath)
{
    LOG_INCOMPLETE_FUNCTION()

    int iLength = (int)strlen(strPath);

    strcpy(str3dfxPath1A7E04, strPath);

    if (iLength == 0 || str3dfxPath1A7E04[iLength - 1] != '\\')
    {
        str3dfxPath1A7E04[iLength] = '\\';
        str3dfxPath1A7E04[iLength + 1] = '\0';
    }
}

// Address: 0x000E5F24
void SetTextScale(int iScaleX, int iScaleY)
{
    LOG_INCOMPLETE_FUNCTION()

    rec3dfxTextScale24A9EC.recScale.iY = iScaleY;
    rec3dfxTextScale24A9EC.recScale.iX = iScaleX;
}

// Address: 0x000E3C1C
void SetScreenGeometry(int iOriginX, int iOriginY, float fWidth, float fHeight, float fScale)
{
    LOG_INCOMPLETE_FUNCTION()

    flt3dfxWidth24AA4C = fWidth - (float)iOriginX;
    flt3dfxHeight24AA50 = fHeight - (float)iOriginY;
    flt3dfxAspect2C21F0 = flt3dfxWidth24AA4C / flt3dfxHeight24AA50;
    i3dfxOriginX24AA40 = iOriginX;
    i3dfxOriginY24AA44 = iOriginY;
    flt3dfxHalfWidth2CA258 = flt3dfxWidth24AA4C * 0.5f;
    flt3dfxCenterX2C21F8 = flt3dfxHalfWidth2CA258 + (float)iOriginX;
    flt3dfxHalfHeight2CA25C = 0.5f * flt3dfxHeight24AA50;
    flt3dfxCenterY2C21FC = flt3dfxHalfHeight2CA25C + (float)iOriginY;
    flt3dfxInvScale24AA58 = 1.0f / fScale;
    flt3dfxHeightOverWidth2C2200 = flt3dfxHeight24AA50 / flt3dfxWidth24AA4C;
    flt3dfxAspect24AA54 = flt3dfxAspect2C21F0 / fScale;
}

// Address: 0x000E1DBC
int LoadColorTable(char *strFileName, int iOffset, int iPalette)
{
    LOG_INCOMPLETE_FUNCTION()

    char strFilePath[0x100];
    ByteColor recColor;
    int iFile;
    int iColor;

    sprintf(strFilePath, "%s%s", str3dfxArtPath1A800C, strFileName);
    iFile = watcom_open(strFilePath, O_BINARY);

    if (iFile == -1)
    {
        return 0;
    }

    _lseek(iFile, iOffset + 8, SEEK_SET);

    iColor = 0;

    do
    {
        _read(iFile, &recColor.bRed, 3);
        iColor++;
        rgPaletteBlocks226BE4[iPalette].rgDwords[iColor] = ((int32_t)recColor.bRed << 16)
            | ((int32_t)recColor.bGreen << 8) | (int32_t)recColor.bBlue;
    }
    while (iColor != PALETTE_COLOR_COUNT);

    _close(iFile);

    return -1;
}

// Address: 0x000E1E78
int LoadPalette(unsigned char *rgbColors, unsigned char iPalette)
{
    LOG_INCOMPLETE_FUNCTION()

    int iColor = 0;
    int iColorValue = 0;

    while (iColor != PALETTE_COLOR_COUNT)
    {
        iColorValue = ((int32_t)rgbColors[0] << 16) | ((int32_t)rgbColors[1] << 8) | (int32_t)rgbColors[2];
        rgbColors += 3;
        iColor++;
        rgPaletteBlocks226BE4[iPalette].rgDwords[iColor] = iColorValue;
    }

    return iColorValue;
}

// Address: 0x000E1EC0
void SetPalette(int iPalette)
{
    LOG_INCOMPLETE_FUNCTION()

    grTexDownloadTable(GR_TMU0, GR_TEXTABLE_PALETTE, &rgPaletteBlocks226BE4[iPalette].rgDwords[1]);
    i3dfxPalette24AA68 = iPalette;
}

// Address: 0x000E1EE4
int GetPaletteEntry(int iColor)
{
    LOG_INCOMPLETE_FUNCTION()

    return rgPaletteBlocks226BE4[i3dfxPalette24AA68].rgDwords[iColor + 1];
}

// Address: 0x000DD704
// Address: 0x000DD704
float Set3dfxColor(float fRed, float fGreen, float fBlue)
{
    LOG_INCOMPLETE_FUNCTION()

    flt3dfxColor255CB4 = fRed;
    flt3dfxColor255CB8 = fGreen;
    flt3dfxColor255CBC = fBlue;

    return fBlue;
}

// Address: 0x000DD6AC
// Address: 0x000DD6AC
void Set3dfxClearColor(float fRed, float fGreen, float fBlue)
{
    LOG_INCOMPLETE_FUNCTION()

    i3dfxClearColor1A7DD4 = (int)fRed << 16 | (int)fGreen << 8 | (int)fBlue;
}

// Address: 0x000DC33C
// Address: 0x000DC33C
void Set3dfxFogColor(float fRed, float fGreen, float fBlue)
{
    LOG_INCOMPLETE_FUNCTION()

    grFogColorValue((int)fRed << 16 | (int)fGreen << 8 | (int)fBlue | THREEDFX_FOG_ALPHA);
}

// Address: 0x000DCAC8
// Address: 0x000DCAC8
void DrawTextureStripLine(float fColumnTopLimit, float fColumnBottomLimit, float fX, float fY, unsigned char *bText)
{
    LOG_INCOMPLETE_FUNCTION()

    GrVertex recStripStart;
    GrVertex recStripStartQuad;
    GrVertex recColumnNear;
    GrVertex recColumnScratch;
    GrVertex recColumnFar;
    GrVertex recColumnClipped;
    float fLineOffset;
    float fColumnAdvance;
    int iLineOffset;
    int iColumnAdvance;

    PrepareTextureSource(rg3dfxDrawBlock22AC00[i3dfxDrawBlockRecordIndex255CD0].iTextureIndex, 0, GR_CHROMAKEY_ENABLE);

    fLineOffset = rg3dfxDrawBlock22AC00[i3dfxDrawBlockRecordIndex255CD0].fltLineOffset;
    iLineOffset = (int)fLineOffset;

    if (fY + (float)iLineOffset < (float)rec3dfxClipOrigin1A7DE0.recPosition.iY || fY >= (float)rec3dfxBoardSize1A7DE8.iHeightMinusOne)
    {
        return;
    }

    recStripStart.x = fX;
    recStripStart.y = fY;
    recStripStart.r = flt3dfxColor255CC4;
    recStripStart.g = flt3dfxColor255CC8;
    recStripStart.b = flt3dfxValue255CCC;
    recStripStart.a = 255.0f;
    recStripStart.oow = 1.0f;

    recStripStartQuad = recStripStart;
    recStripStartQuad.y = recStripStartQuad.y + (float)iLineOffset;

    recColumnNear.x = flt3dfxColor255CC4;
    recColumnNear.y = flt3dfxColor255CC8;
    recColumnNear.z = flt3dfxValue255CCC;
    recColumnNear.g = 255.0f;
    recColumnNear.b = 1.0f;

    recColumnFar = recColumnNear;

    grDepthMask(FALSE);
    grDepthBufferFunction(GR_CMP_ALWAYS);
    grConstantColorValue((int)flt3dfxColor255CC0 << 24 | i3dfxClearColor1A7DD4);

    if (flt3dfxColor255CC0 < 254.0f)
    {
        grAlphaBlendFunction(GR_BLEND_SRC_ALPHA, GR_BLEND_ONE_MINUS_SRC_ALPHA, GR_BLEND_ONE, GR_BLEND_ZERO);
    }
    else
    {
        grAlphaBlendFunction(GR_BLEND_ONE, GR_BLEND_ZERO, GR_BLEND_ONE, GR_BLEND_ZERO);
    }

    grTexFilterMode(GR_TMU0, GR_TEXTUREFILTER_POINT_SAMPLED, GR_TEXTUREFILTER_POINT_SAMPLED);

    while (*bText != 0)
    {
        if (*bText < 33)
        {
            recColumnNear.x = recColumnNear.x + rg3dfxDrawBlock22AC00[i3dfxDrawBlockRecordIndex255CD0].fltAnimationOffset;
            recColumnFar.x = recColumnFar.x + rg3dfxDrawBlock22AC00[i3dfxDrawBlockRecordIndex255CD0].fltAnimationOffset;
        }
        else
        {
            fColumnAdvance = rg3dfxDrawBlock22AC00[i3dfxDrawBlockRecordIndex255CD0].rgfltColumnAdvance[*bText - 33];
            iColumnAdvance = (int)fColumnAdvance;

            recColumnScratch = recColumnNear;
            recColumnScratch.x = recColumnScratch.x + (float)iColumnAdvance;

            recColumnClipped = recColumnFar;
            recColumnClipped.x = recColumnScratch.x;

            if (recColumnScratch.x >= fColumnTopLimit)
            {
                if (recColumnNear.x < fColumnBottomLimit)
                {
                    recColumnNear.tmuvtx[0].sow = rg3dfxDrawBlock22AC00[i3dfxDrawBlockRecordIndex255CD0].rgfltColumnSow[*bText - 33];
                    recColumnNear.tmuvtx[0].tow = rg3dfxDrawBlock22AC00[i3dfxDrawBlockRecordIndex255CD0].rgfltColumnTow[*bText - 33];

                    recColumnScratch.tmuvtx[0].tow = recColumnNear.tmuvtx[0].tow;
                    recColumnScratch.tmuvtx[0].sow = recColumnNear.tmuvtx[0].sow + (float)iColumnAdvance;

                    recColumnClipped.tmuvtx[0].sow = recColumnScratch.tmuvtx[0].sow;
                    recColumnFar.tmuvtx[0].sow = recColumnNear.tmuvtx[0].sow;
                    recColumnClipped.tmuvtx[0].tow = (float)rec3dfxBoardSize1A7DE8.iHeightMinusOne + recColumnNear.tmuvtx[0].tow;
                    recColumnFar.tmuvtx[0].tow = recColumnClipped.tmuvtx[0].tow;

                    if (recColumnNear.x < fColumnTopLimit)
                    {
                        recColumnNear.tmuvtx[0].sow = (recColumnNear.x - fColumnTopLimit) / (recColumnNear.x - recColumnScratch.x) * (recColumnScratch.tmuvtx[0].sow - recColumnNear.tmuvtx[0].sow) + recColumnNear.tmuvtx[0].sow;
                        recColumnFar.tmuvtx[0].sow = recColumnNear.tmuvtx[0].sow;
                        recColumnNear.x = fColumnTopLimit;
                        recColumnFar.x = fColumnTopLimit;
                    }

                    if (recColumnNear.y < (float)iLineOffset)
                    {
                        recColumnNear.tmuvtx[0].tow = (recColumnNear.y - (float)iLineOffset) / (recColumnNear.y - recColumnFar.y) * (recColumnFar.tmuvtx[0].tow - recColumnNear.tmuvtx[0].tow) + recColumnNear.tmuvtx[0].tow;
                        recColumnScratch.tmuvtx[0].tow = recColumnNear.tmuvtx[0].tow;
                        recColumnNear.y = (float)iLineOffset;
                        recColumnScratch.y = (float)iLineOffset;
                    }

                    if (recColumnScratch.x > fColumnBottomLimit)
                    {
                        recColumnScratch.tmuvtx[0].sow = (recColumnScratch.x - fColumnBottomLimit) / (recColumnScratch.x - recColumnNear.x) * (recColumnNear.tmuvtx[0].sow - recColumnScratch.tmuvtx[0].sow) + recColumnScratch.tmuvtx[0].sow;
                        recColumnClipped.tmuvtx[0].sow = recColumnScratch.tmuvtx[0].sow;
                        recColumnClipped.x = fColumnBottomLimit;
                        recColumnScratch.x = fColumnBottomLimit;
                    }

                    if (recColumnFar.y > (float)rec3dfxClipOrigin1A7DE0.recPosition.iX)
                    {
                        recColumnFar.tmuvtx[0].tow = (recColumnFar.y - (float)rec3dfxClipOrigin1A7DE0.recPosition.iX) / (recColumnFar.y - recColumnNear.y) * (recColumnNear.tmuvtx[0].tow - recColumnFar.tmuvtx[0].tow) + recColumnFar.tmuvtx[0].tow;
                        recColumnClipped.tmuvtx[0].tow = recColumnFar.tmuvtx[0].tow;
                        recColumnFar.y = (float)rec3dfxClipOrigin1A7DE0.recPosition.iX;
                        recColumnClipped.y = (float)rec3dfxClipOrigin1A7DE0.recPosition.iX;
                    }

                    grDrawTriangle(&recColumnNear, &recColumnScratch, &recColumnFar);
                    grDrawTriangle(&recColumnFar, &recColumnScratch, &recColumnClipped);
                }
            }

            recColumnNear = recColumnScratch;
            recColumnNear.x = recColumnNear.x + 1.0f;
            recColumnFar = recColumnClipped;
            recColumnFar.x = recColumnFar.x + 1.0f;
        }

        ++bText;
    }

    grTexFilterMode(GR_TMU0, GR_TEXTUREFILTER_BILINEAR, GR_TEXTUREFILTER_BILINEAR);
    grDepthMask(TRUE);
    grDepthBufferFunction(GR_CMP_LESS);
}

// Address: 0x000DD910
// Address: 0x000DD910
void SetAdditiveDrawState(void)
{
    LOG_INCOMPLETE_FUNCTION()

    grChromakeyMode(GR_CHROMAKEY_DISABLE);
    guColorCombineFunction(GR_COLORCOMBINE_ITRGB);
    grDepthMask(FALSE);
    grDepthBufferFunction(GR_CMP_ALWAYS);
    guAlphaSource(GR_ALPHASOURCE_ITERATED_ALPHA);
    grAlphaBlendFunction(GR_BLEND_SRC_ALPHA, GR_BLEND_ONE_MINUS_SRC_ALPHA, GR_BLEND_ONE, GR_BLEND_ZERO);
}

// Address: 0x000DD948
// Address: 0x000DD948
void SetOpaqueDrawState(void)
{
    LOG_INCOMPLETE_FUNCTION()

    guColorCombineFunction(GR_COLORCOMBINE_TEXTURE_TIMES_ITRGB);
    grDepthMask(TRUE);
    grDepthBufferFunction(GR_CMP_LESS);
    guAlphaSource(GR_ALPHASOURCE_CC_ALPHA);
    grAlphaBlendFunction(GR_BLEND_ONE, GR_BLEND_ZERO, GR_BLEND_ONE, GR_BLEND_ZERO);
}

// Address: 0x000DD978
// Address: 0x000DD978
void DrawScreenPoint(float fX, float fY, float fAlpha)
{
    LOG_INCOMPLETE_FUNCTION()

    GrVertex recPoint;

    recPoint.x = fX;
    recPoint.y = fY;
    recPoint.r = flt3dfxColor255CB4;
    recPoint.g = flt3dfxColor255CB8;
    recPoint.b = flt3dfxColor255CBC;
    recPoint.a = fAlpha;
    recPoint.oow = 1.0f;
    grDrawPoint(&recPoint);
}

// Address: 0x000DD9C8
// Address: 0x000DD9C8
void DrawCurveSegment(FloatPoint *aCurvePoints, int iValue1, int iValue2, int iPointBytes, float fAlpha)
{
    LOG_INCOMPLETE_FUNCTION()

    (void)iValue1;
    (void)iValue2;
    (void)iPointBytes;

    float fXSpan;
    float fYSpan;
    float fSpan;
    float fStep;
    float fStepSquared;
    double fStepCubed;
    FloatPointXY recCurvePosition;
    float fParameter;
    float fXFirstStep;
    float fYFirstStep;
    float fXSecondStep;
    float fYSecondStep;
    float fXThirdStep;
    float fYThirdStep;
    IntPointXY recPointPosition;
    IntPointXY recLastPointPosition;

    fXSpan = (aCurvePoints[1].fltX > aCurvePoints[2].fltX)
        ? aCurvePoints[1].fltX - aCurvePoints[2].fltX
        : aCurvePoints[2].fltX - aCurvePoints[1].fltX;
    fYSpan = (aCurvePoints[1].fltY <= aCurvePoints[2].fltY)
        ? aCurvePoints[2].fltY - aCurvePoints[1].fltY
        : aCurvePoints[1].fltY - aCurvePoints[2].fltY;
    fSpan = (fXSpan <= fYSpan) ? fYSpan : fXSpan;
    fStep = (float)(1.0f / (fSpan * 2.0));
    fStepSquared = fStep * fStep;
    fStepCubed = (double)fStepSquared * fStep;
    recCurvePosition.fltX = aCurvePoints[1].fltX;
    recCurvePosition.fltY = aCurvePoints[1].fltY;
    fXThirdStep = (float)((3.0 * (aCurvePoints[3].fltX - aCurvePoints[0].fltX)
        + 9.0 * (aCurvePoints[1].fltX - aCurvePoints[2].fltX)) * fStepCubed);
    fYThirdStep = (float)((3.0 * (aCurvePoints[3].fltY - aCurvePoints[0].fltY)
        + 9.0 * (aCurvePoints[1].fltY - aCurvePoints[2].fltY)) * fStepCubed);
    fXSecondStep = (float)((4.0 * aCurvePoints[2].fltX + 2.0 * aCurvePoints[0].fltX
        - 5.0 * aCurvePoints[1].fltX - aCurvePoints[3].fltX) * fStepSquared + fXThirdStep);
    fYSecondStep = (float)((2.0 * aCurvePoints[0].fltY + 4.0 * aCurvePoints[2].fltY
        - 5.0 * aCurvePoints[1].fltY - aCurvePoints[3].fltY) * fStepSquared + fYThirdStep);
    fXFirstStep = (float)((aCurvePoints[0].fltX - (5.0 * aCurvePoints[2].fltX + aCurvePoints[3].fltX) * 0.5
        + 2.0 * aCurvePoints[2].fltX) * fStepSquared
        + (3.0 * (aCurvePoints[1].fltX - aCurvePoints[2].fltX)
        + (aCurvePoints[3].fltX - aCurvePoints[0].fltX)) * fStepCubed * 0.5
        + (aCurvePoints[2].fltX - aCurvePoints[0].fltX) * fStep * 0.5);
    fYFirstStep = (float)((aCurvePoints[0].fltY - (5.0 * aCurvePoints[2].fltY + aCurvePoints[3].fltY) * 0.5
        + 2.0 * aCurvePoints[2].fltY) * fStepSquared
        + (3.0 * (aCurvePoints[1].fltY - aCurvePoints[2].fltY)
        + (aCurvePoints[3].fltY - aCurvePoints[0].fltY)) * fStepCubed * 0.5
        + (aCurvePoints[2].fltY - aCurvePoints[0].fltY) * fStep * 0.5);
    recLastPointPosition.iX = 0;
    recLastPointPosition.iY = 0;
    fParameter = 0.0f;

    while (fParameter < 1.0f)
    {
        recPointPosition.iX = (int)recCurvePosition.fltX;
        recPointPosition.iY = (int)recCurvePosition.fltY;
        if (recLastPointPosition.iX != recPointPosition.iX || recLastPointPosition.iY != recPointPosition.iY)
        {
            recLastPointPosition.iX = recPointPosition.iX;
            recLastPointPosition.iY = recPointPosition.iY;
            if (recPointPosition.iX >= rec3dfxClipOrigin1A7DE0.recPosition.iX
                && recPointPosition.iX < rec3dfxBoardSize1A7DE8.iWidthMinusOne
                && recPointPosition.iY >= rec3dfxClipOrigin1A7DE0.recPosition.iY
                && recPointPosition.iY < rec3dfxBoardSize1A7DE8.iHeightMinusOne)
            {
                DrawScreenPoint((float)recPointPosition.iX, (float)recPointPosition.iY, fAlpha);
            }
        }
        recCurvePosition.fltX += fXFirstStep;
        recCurvePosition.fltY += fYFirstStep;
        fXFirstStep += fXSecondStep;
        fYFirstStep += fYSecondStep;
        fXSecondStep += fXThirdStep;
        fYSecondStep += fYThirdStep;
        fParameter += fStep;
    }
}

// Address: 0x000DDE24
// Address: 0x000DDE24
void DrawCurve(FloatPoint *aWorldPoints, int iPointCount, int iClosedFlag, int iValue4, float fAlpha)
{
    LOG_INCOMPLETE_FUNCTION()

    (void)iValue4;

    FloatPoint recScreenPoints[4];
    int iSegmentCount;
    int iSegmentIndex;
    int iWorldPointIndex;
    int iScreenPointIndex;
    FloatPoint recCameraVector;
    float fDepthScale;

    iSegmentCount = iPointCount;
    if (iClosedFlag == 0)
    {
        iSegmentCount = iPointCount - 3;
    }

    for (iSegmentIndex = 0; iSegmentIndex < iSegmentCount; iSegmentIndex++)
    {
        for (iScreenPointIndex = 0; iScreenPointIndex < 4; iScreenPointIndex++)
        {
            iWorldPointIndex = (iSegmentIndex + iScreenPointIndex) % iPointCount;
            recCameraVector.fltX = aWorldPoints[iWorldPointIndex].fltX - rec3dfxCameraPosition2CA268.recPosition.fltX;
            recCameraVector.fltY = aWorldPoints[iWorldPointIndex].fltY - rec3dfxCameraPosition2CA268.recPosition.fltY;
            recCameraVector.fltZ = aWorldPoints[iWorldPointIndex].fltZ - rec3dfxCameraPosition2CA268.recPosition.fltZ;
            recScreenPoints[iScreenPointIndex].fltX = recCameraVector.fltX * rgflt3dfxCameraMatrix2C2208[0]
                + recCameraVector.fltY * rgflt3dfxCameraMatrix2C2208[1] + recCameraVector.fltZ * rgflt3dfxCameraMatrix2C2208[2];
            recScreenPoints[iScreenPointIndex].fltY = recCameraVector.fltX * rgflt3dfxCameraMatrix2C2208[3]
                + recCameraVector.fltY * rgflt3dfxCameraMatrix2C2208[4] + recCameraVector.fltZ * rgflt3dfxCameraMatrix2C2208[5];
            recScreenPoints[iScreenPointIndex].fltZ = recCameraVector.fltX * rgflt3dfxCameraMatrix2C2208[6]
                + recCameraVector.fltY * rgflt3dfxCameraMatrix2C2208[7] + recCameraVector.fltZ * rgflt3dfxCameraMatrix2C2208[8];
            if (recScreenPoints[iScreenPointIndex].fltZ < 1.0f)
            {
                return;
            }
            fDepthScale = (float)(2.0 / recScreenPoints[iScreenPointIndex].fltZ);
            recScreenPoints[iScreenPointIndex].fltX = flt3dfxCenterX2C21F8
                + (recScreenPoints[iScreenPointIndex].fltX * flt3dfxHalfWidth2CA258 * fDepthScale
                * flt3dfxHeightOverWidth2C2200);
            recScreenPoints[iScreenPointIndex].fltY = flt3dfxCenterY2C21FC
                + (fDepthScale * (recScreenPoints[iScreenPointIndex].fltY * flt3dfxHalfHeight2CA25C));
        }
        DrawCurveSegment(recScreenPoints, iSegmentCount, iSegmentIndex + 1, sizeof(recScreenPoints), fAlpha);
    }
}

// Address: 0x000DED60
// Address: 0x000DED60
void DrawClippedWorldLine(int iValue1, int iValue2, int iValue3, int iValue4, float fWorldX0, float fWorldY0,
    float fWorldZ0, float fWorldX1, float fWorldY1, float fWorldZ1, int iAlpha)
{
    LOG_INCOMPLETE_FUNCTION()

    (void)iValue1;
    (void)iValue2;
    (void)iValue3;
    (void)iValue4;

    GrVertex recLineStart;
    GrVertex recLineEnd;
    FloatPoint recCameraVector0;
    FloatPoint recCameraVector1;
    float fScreenX0;
    float fScreenY0;
    float fScreenX1;
    float fScreenY1;
    float fDepth0;
    float fDepth1;
    float fScale0;
    float fScale1;
    float fXSpan;
    float fYSpan;
    float fInvXSpan;
    float fDepthSpan;
    float fSlopeYOverX;
    float fSlopeXOverY;
    FloatPointXY recClipMin;
    FloatPointXY recClipMax;
    FloatPointXY recEdgeMin;
    FloatPointXY recEdgeMax;
    float fMoved;

    recCameraVector0.fltX = fWorldX0 - rec3dfxCameraPosition2CA268.recPosition.fltX;
    recCameraVector0.fltY = fWorldY0 - rec3dfxCameraPosition2CA268.recPosition.fltY;
    recCameraVector0.fltZ = fWorldZ0 - rec3dfxCameraPosition2CA268.recPosition.fltZ;
    recCameraVector1.fltX = fWorldX1 - rec3dfxCameraPosition2CA268.recPosition.fltX;
    recCameraVector1.fltY = fWorldY1 - rec3dfxCameraPosition2CA268.recPosition.fltY;
    recCameraVector1.fltZ = fWorldZ1 - rec3dfxCameraPosition2CA268.recPosition.fltZ;
    fScreenX0 = recCameraVector0.fltX * rgflt3dfxCameraMatrix2C2208[0] + recCameraVector0.fltY * rgflt3dfxCameraMatrix2C2208[1]
        + recCameraVector0.fltZ * rgflt3dfxCameraMatrix2C2208[2];
    fScreenY0 = recCameraVector0.fltX * rgflt3dfxCameraMatrix2C2208[3] + recCameraVector0.fltY * rgflt3dfxCameraMatrix2C2208[4]
        + recCameraVector0.fltZ * rgflt3dfxCameraMatrix2C2208[5];
    fDepth0 = recCameraVector0.fltX * rgflt3dfxCameraMatrix2C2208[6] + recCameraVector0.fltY * rgflt3dfxCameraMatrix2C2208[7]
        + recCameraVector0.fltZ * rgflt3dfxCameraMatrix2C2208[8];
    fScreenX1 = recCameraVector1.fltX * rgflt3dfxCameraMatrix2C2208[0] + recCameraVector1.fltY * rgflt3dfxCameraMatrix2C2208[1]
        + recCameraVector1.fltZ * rgflt3dfxCameraMatrix2C2208[2];
    fScreenY1 = recCameraVector1.fltX * rgflt3dfxCameraMatrix2C2208[3] + recCameraVector1.fltY * rgflt3dfxCameraMatrix2C2208[4]
        + recCameraVector1.fltZ * rgflt3dfxCameraMatrix2C2208[5];
    fDepth1 = recCameraVector1.fltX * rgflt3dfxCameraMatrix2C2208[6] + recCameraVector1.fltY * rgflt3dfxCameraMatrix2C2208[7]
        + recCameraVector1.fltZ * rgflt3dfxCameraMatrix2C2208[8];

    if (fDepth0 > 1.0f && fDepth1 > 1.0f)
    {
        fScale0 = (float)(2.0 / fDepth0);
        fScale1 = (float)(2.0 / fDepth1);
        fScreenX0 = fScreenX0 * flt3dfxHalfWidth2CA258 * fScale0 * flt3dfxHeightOverWidth2C2200 + flt3dfxCenterX2C21F8;
        fScreenY0 = fScale0 * (fScreenY0 * flt3dfxHalfHeight2CA25C) + flt3dfxCenterY2C21FC;
        fScreenX1 = fScreenX1 * flt3dfxHalfWidth2CA258 * fScale1 * flt3dfxHeightOverWidth2C2200 + flt3dfxCenterX2C21F8;
        fScreenY1 = fScale1 * (fScreenY1 * flt3dfxHalfHeight2CA25C) + flt3dfxCenterY2C21FC;

        recClipMin.fltY = (float)rec3dfxClipOrigin1A7DE0.recPosition.iY;
        if (fScreenY0 >= recClipMin.fltY || fScreenY1 >= recClipMin.fltY)
        {
            recClipMax.fltY = (float)rec3dfxBoardSize1A7DE8.iHeightMinusOne;
            if (fScreenY0 <= recClipMax.fltY || fScreenY1 <= recClipMax.fltY)
            {
                recClipMin.fltX = (float)rec3dfxClipOrigin1A7DE0.recPosition.iX;
                if (fScreenX0 >= recClipMin.fltX || fScreenX1 >= recClipMin.fltX)
                {
                    recClipMax.fltX = (float)rec3dfxBoardSize1A7DE8.iWidthMinusOne;
                    if (fScreenX0 <= recClipMax.fltX || fScreenX1 <= recClipMax.fltX)
                    {
                        fXSpan = fScreenX1 - fScreenX0;
                        fYSpan = fScreenY1 - fScreenY0;
                        fInvXSpan = 1.0f / fXSpan;
                        fDepthSpan = fDepth1 - fDepth0;
                        fSlopeYOverX = fYSpan * fInvXSpan;
                        fSlopeXOverY = fXSpan / fYSpan;

                        recEdgeMin.fltX = (float)rec3dfxClipOrigin1A7DE0.recPosition.iX;
                        if (fScreenX0 < recEdgeMin.fltX)
                        {
                            fMoved = recEdgeMin.fltX - fScreenX0;
                            fScreenX0 = recEdgeMin.fltX;
                            fScreenY0 = fSlopeYOverX * fMoved + fScreenY0;
                            fDepth0 = fMoved * (fDepthSpan * fInvXSpan) + fDepth0;
                        }
                        recEdgeMin.fltX = (float)rec3dfxClipOrigin1A7DE0.recPosition.iX;
                        if (fScreenX1 < recEdgeMin.fltX)
                        {
                            fMoved = recEdgeMin.fltX - fScreenX1;
                            fScreenX1 = recEdgeMin.fltX;
                            fScreenY1 = fSlopeYOverX * fMoved + fScreenY1;
                            fDepth1 = fMoved * (fDepthSpan / fXSpan) + fDepth1;
                        }
                        recEdgeMin.fltY = (float)rec3dfxClipOrigin1A7DE0.recPosition.iY;
                        if (fScreenY0 < recEdgeMin.fltY)
                        {
                            fMoved = recEdgeMin.fltY - fScreenY0;
                            fScreenY0 = recEdgeMin.fltY;
                            fScreenX0 = fSlopeXOverY * fMoved + fScreenX0;
                            fDepth0 = fMoved * (fDepthSpan / fYSpan) + fDepth0;
                        }
                        recEdgeMin.fltY = (float)rec3dfxClipOrigin1A7DE0.recPosition.iY;
                        if (fScreenY1 < recEdgeMin.fltY)
                        {
                            fMoved = recEdgeMin.fltY - fScreenY1;
                            fScreenY1 = recEdgeMin.fltY;
                            fScreenX1 = fSlopeXOverY * fMoved + fScreenX1;
                            fDepth1 = fMoved * (fDepthSpan / fYSpan) + fDepth1;
                        }
                        recEdgeMax.fltX = (float)rec3dfxBoardSize1A7DE8.iWidthMinusOne;
                        if (fScreenX0 > recEdgeMax.fltX)
                        {
                            fMoved = recEdgeMax.fltX - fScreenX0;
                            fScreenX0 = recEdgeMax.fltX;
                            fScreenY0 = fSlopeYOverX * fMoved + fScreenY0;
                            fDepth0 = fMoved * (fDepthSpan / fXSpan) + fDepth0;
                        }
                        recEdgeMax.fltX = (float)rec3dfxBoardSize1A7DE8.iWidthMinusOne;
                        if (fScreenX1 > recEdgeMax.fltX)
                        {
                            fMoved = recEdgeMax.fltX - fScreenX1;
                            fScreenX1 = recEdgeMax.fltX;
                            fScreenY1 = fSlopeYOverX * fMoved + fScreenY1;
                            fDepth1 = fMoved * (fDepthSpan / fXSpan) + fDepth1;
                        }
                        recEdgeMax.fltY = (float)rec3dfxBoardSize1A7DE8.iHeightMinusOne;
                        if (fScreenY0 > recEdgeMax.fltY)
                        {
                            fMoved = recEdgeMax.fltY - fScreenY0;
                            fScreenY0 = recEdgeMax.fltY;
                            fScreenX0 = fSlopeXOverY * fMoved + fScreenX0;
                            fDepth0 = fMoved * (fDepthSpan / fYSpan) + fDepth0;
                        }
                        recEdgeMax.fltY = (float)rec3dfxBoardSize1A7DE8.iHeightMinusOne;
                        if (fScreenY1 > recEdgeMax.fltY)
                        {
                            fMoved = recEdgeMax.fltY - fScreenY1;
                            fScreenY1 = recEdgeMax.fltY;
                            fScreenX1 = fSlopeXOverY * fMoved + fScreenX1;
                            fDepth1 = fMoved * (fDepthSpan / fYSpan) + fDepth1;
                        }

                        recLineStart.x = fScreenX0;
                        recLineStart.y = fScreenY0;
                        recLineStart.r = flt3dfxColor255CB4;
                        recLineStart.g = flt3dfxColor255CB8;
                        recLineStart.b = flt3dfxColor255CBC;
                        *(int *)&recLineStart.a = iAlpha;
                        recLineStart.oow = 1.0f / fDepth0;
                        recLineEnd.x = fScreenX1;
                        recLineEnd.y = fScreenY1;
                        recLineEnd.r = flt3dfxColor255CB4;
                        recLineEnd.g = flt3dfxColor255CB8;
                        recLineEnd.b = flt3dfxColor255CBC;
                        *(int *)&recLineEnd.a = iAlpha;
                        recLineEnd.oow = 1.0f / fDepth1;
                        grDrawLine(&recLineStart, &recLineEnd);
                    }
                }
            }
        }
    }
}

// Address: 0x000DF5B8
// Address: 0x000DF5B8
void DrawColorQuad(float fX0, float fY0, float fX1, float fY1, float fAlpha)
{
    LOG_INCOMPLETE_FUNCTION()

    GrVertex recCornerNear;
    GrVertex recCornerRight;
    GrVertex recCornerBelow;
    GrVertex recCornerFar;
    float fSaved;
    float fWidthMinusOne;
    float fHeightMinusOne;

    if (fY1 < fY0)
    {
        fSaved = fY0;
        fY0 = fY1;
        fY1 = fSaved;
        fSaved = fX0;
        fX0 = fX1;
        fX1 = fSaved;
    }

    if (fX1 >= 0.0f && (float)rec3dfxBoardSize1A7DE8.iWidthMinusOne >= fX0
        && fY1 >= 0.0f && (float)rec3dfxBoardSize1A7DE8.iHeightMinusOne >= fY0)
    {
        if (fX0 < 0.0f)
        {
            fX0 = 0.0f;
        }

        if (fY0 < 0.0f)
        {
            fY0 = 0.0f;
        }

        fWidthMinusOne = (float)rec3dfxBoardSize1A7DE8.iWidthMinusOne;
        if (fX1 > fWidthMinusOne)
        {
            fX1 = fWidthMinusOne;
        }

        fHeightMinusOne = (float)rec3dfxBoardSize1A7DE8.iHeightMinusOne;
        if (fY1 > fHeightMinusOne)
        {
            fY1 = fHeightMinusOne;
        }

        recCornerNear.x = fX0;
        recCornerNear.y = fY0;
        recCornerNear.z = 0.0f;
        recCornerNear.r = flt3dfxColor255CB4;
        recCornerNear.g = flt3dfxColor255CB8;
        recCornerNear.b = flt3dfxColor255CBC;
        recCornerNear.ooz = 0.0f;
        recCornerNear.a = fAlpha;
        recCornerNear.oow = 1.0f;

        recCornerRight = recCornerNear;
        recCornerRight.x = fX1 + 1.0f;

        recCornerBelow = recCornerNear;
        recCornerBelow.y = fY1 + 1.0f;

        recCornerFar = recCornerBelow;
        recCornerFar.x = fX1 + 1.0f;

        grDrawTriangle(&recCornerNear, &recCornerRight, &recCornerBelow);
        grDrawTriangle(&recCornerBelow, &recCornerRight, &recCornerFar);
    }
}

// Address: 0x000DD72C
// Address: 0x000DD72C
void Swap3dfxBuffers(int iClearFlag)
{
    LOG_INCOMPLETE_FUNCTION()

    grBufferSwap(iBufferSwapInterval1A7DD8);

    if (iClearFlag != 0)
    {
        grBufferClear(i3dfxClearColor1A7DD4, 0, 0xFFFF);
    }

    i3dfxSwapCounter2CA278++;
}

// Address: 0x000DD768
// Address: 0x000DD768
void Clear3dfxScreen()
{
    LOG_INCOMPLETE_FUNCTION()

    grBufferClear(i3dfxClearColor1A7DD4, 0, 0xFFFF);
}

// Address: 0x000DD780
// Address: 0x000DD780
char *Capture3dfxScreen()
{
    LOG_INCOMPLETE_FUNCTION()

    char *pvBuffer;
    GrLfbInfo_t lfbInfo;
    int *pvSource;
    int *pvDestination;
    int iRow;
    int iColumn;
    int iWidth = rec3dfxBoardSize1A7DE8.iWidth;

    pvBuffer = pfnAllocateMemory1A7DCC(2 * rec3dfxBoardSize1A7DE8.iHeight * iWidth);
    iRow = 0;

    lfbInfo.size = (int)sizeof(GrLfbInfo_t);
    grLfbLock(GR_LFB_READ_ONLY, GR_BUFFER_BACKBUFFER, GR_LFBWRITEMODE_565, GR_ORIGIN_UPPER_LEFT, FXFALSE, &lfbInfo);

    pvSource = (int *)lfbInfo.lfbPtr;
    pvDestination = (int *)pvBuffer;
    if (rec3dfxBoardSize1A7DE8.iHeight > 0)
    {
        do
        {
            for (iColumn = 0; iColumn < iWidth >> 1; iColumn++)
            {
                pvDestination[iColumn] = pvSource[iColumn];
            }

            iRow++;
            pvDestination += iWidth >> 1;
            pvSource += rg3dfxRowDwordTable2496C0[1];
        } while (iRow < rec3dfxBoardSize1A7DE8.iHeight);
    }

    rec3dfxBoardSize1A7DE8.iWidth = iWidth;
    grLfbUnlock(GR_LFB_READ_ONLY, GR_BUFFER_BACKBUFFER);

    return pvBuffer;
}

// Address: 0x000DD840
// Address: 0x000DD840
void Restore3dfxScreen(char *pvBuffer, int bFree)
{
    LOG_INCOMPLETE_FUNCTION()

    GrLfbInfo_t lfbInfo;
    int *pvSource;
    int *pvDestination;
    int iRow;
    int iColumn;
    int iWidth = rec3dfxBoardSize1A7DE8.iWidth;

    lfbInfo.size = (int)sizeof(GrLfbInfo_t);
    grLfbLock(GR_LFB_WRITE_ONLY, GR_BUFFER_BACKBUFFER, GR_LFBWRITEMODE_565, GR_ORIGIN_UPPER_LEFT, FXFALSE, &lfbInfo);

    pvSource = (int *)pvBuffer;
    pvDestination = (int *)lfbInfo.lfbPtr;
    iRow = 0;
    if (rec3dfxBoardSize1A7DE8.iHeight > 0)
    {
        do
        {
            iWidth = rec3dfxBoardSize1A7DE8.iWidth;
            for (iColumn = 0; iColumn < iWidth >> 1; iColumn++)
            {
                pvDestination[iColumn] = pvSource[iColumn];
            }

            iRow++;
            pvDestination += rg3dfxRowWordTable248400[1] >> 1;
            pvSource += iWidth >> 1;
            rec3dfxBoardSize1A7DE8.iWidth = iWidth;
        } while (iRow < rec3dfxBoardSize1A7DE8.iHeight);
    }

    grLfbUnlock(GR_LFB_WRITE_ONLY, GR_BUFFER_BACKBUFFER);

    if (bFree != 0)
    {
        pfnFreeMemory1A7DD0(pvBuffer);
    }
}

// Address: 0x000DF8C8
// Address: 0x000DF8C8
int Write3dfxScreenShot(char *strFileName)
{
    LOG_INCOMPLETE_FUNCTION()

    BitmapFileHeader recFileHeader;
    GrLfbInfo_t lfbInfo;
    char *pvPixelData;
    char *pvPixel;
    int *pvRowPixels;
    int iPixelPair;
    int iFile;
    int iRow;
    int iColumn;

    pvPixelData = (char *)pfnAllocateMemory1A7DCC(3 * rec3dfxBoardSize1A7DE8.iWidth * rec3dfxBoardSize1A7DE8.iHeight);
    if (pvPixelData == NULL)
    {
        return FXFALSE;
    }

    iFile = _open(strFileName, O_WRONLY | O_CREAT | O_TRUNC | O_BINARY, _S_IREAD | _S_IWRITE);
    if (iFile == -1)
    {
        pfnFreeMemory1A7DD0(pvPixelData);
        return FXFALSE;
    }

    recFileHeader.wType = BITMAP_FILE_TYPE;
    recFileHeader.iFileSize = 3 * rec3dfxBoardSize1A7DE8.iWidth * rec3dfxBoardSize1A7DE8.iHeight + BITMAP_FILE_HEADER_SIZE;
    recFileHeader.wReserved1 = 0;
    recFileHeader.wReserved2 = 0;
    recFileHeader.iOffsetToPixelData = BITMAP_FILE_HEADER_SIZE;
    recFileHeader.iInformationHeaderSize = BITMAP_INFORMATION_HEADER_SIZE;
    recFileHeader.iWidth = rec3dfxBoardSize1A7DE8.iWidth;
    recFileHeader.iHeight = rec3dfxBoardSize1A7DE8.iHeight;
    recFileHeader.wPlanes = BITMAP_PLANES;
    recFileHeader.wBitsPerPixel = BITMAP_BITS_PER_PIXEL;
    recFileHeader.iCompression = 0;
    recFileHeader.iPixelDataSize = 3 * rec3dfxBoardSize1A7DE8.iWidth * rec3dfxBoardSize1A7DE8.iHeight;
    recFileHeader.iXPixelsPerMeter = 0;
    recFileHeader.iYPixelsPerMeter = 0;
    recFileHeader.iNumberOfColors = 0;
    recFileHeader.iImportantColors = 0;
    _write(iFile, &recFileHeader, sizeof(recFileHeader));

    lfbInfo.size = (int)sizeof(GrLfbInfo_t);
    grLfbLock(GR_LFB_READ_ONLY, GR_BUFFER_FRONTBUFFER, GR_LFBWRITEMODE_565, GR_ORIGIN_UPPER_LEFT, FXFALSE, &lfbInfo);

    iRow = 0;
    pvPixel = pvPixelData;
    if (rec3dfxBoardSize1A7DE8.iHeight > 0)
    {
        do
        {
            pvRowPixels = (int *)((char *)lfbInfo.lfbPtr + 4 * rg3dfxRowDwordTable2496C0[rec3dfxBoardSize1A7DE8.iHeight - 1 - iRow]);
            for (iColumn = 0; iColumn < rec3dfxBoardSize1A7DE8.iWidth >> 1; iColumn++)
            {
                iPixelPair = *pvRowPixels;

                *pvPixel = (char)(((iPixelPair & 0x1F) << 3) | ((iPixelPair & 0x1C) >> 2));
                pvPixel[1] = (char)(((iPixelPair & 0x7E0) >> 3) | ((iPixelPair & 0x600) >> 9));
                pvPixel[2] = (char)(((iPixelPair & 0xF800) >> 8) | ((iPixelPair & 0xE000) >> 13));
                pvPixel[3] = (char)(((iPixelPair & 0x1F0000) >> 13) | ((iPixelPair & 0x1C0000) >> 18));
                pvPixel[4] = (char)(((iPixelPair & 0x7E00000) >> 19) | ((iPixelPair & 0x6000000) >> 25));
                pvPixel[5] = (char)(((iPixelPair & 0xF8000000) >> 24) | ((iPixelPair & 0xE0000000) >> 29));

                pvPixel += 6;
                pvRowPixels++;
            }

            iRow++;
        } while (iRow < rec3dfxBoardSize1A7DE8.iHeight);
    }

    grLfbUnlock(GR_LFB_READ_ONLY, GR_BUFFER_FRONTBUFFER);

    _write(iFile, pvPixelData, 3 * rec3dfxBoardSize1A7DE8.iWidth * rec3dfxBoardSize1A7DE8.iHeight);
    _close(iFile);
    pfnFreeMemory1A7DD0(pvPixelData);

    return FXTRUE;
}

// Address: 0x000E867C
// Address: 0x000E867C
void DrawTextureQuad(int iTexture, int iTextureRecord, float fX0, float fY0, float fX1, float fY1, float fAlpha, GrChromakeyMode_t iChromakeyMode)
{
    LOG_INCOMPLETE_FUNCTION()

    GrVertex recCornerNear;
    GrVertex recCornerRight;
    GrVertex recCornerFar;
    GrVertex recCornerBelow;
    float fSaved;
    FloatPointXY recClip;
    recClip.fltX = (float)rec3dfxClipOrigin1A7DE0.recPosition.iX;
    recClip.fltY = (float)rec3dfxClipOrigin1A7DE0.recPosition.iY;
    FloatPointXY recMax;
    recMax.fltX = (float)rec3dfxBoardSize1A7DE8.iWidthMinusOne + 1.0f;
    recMax.fltY = (float)rec3dfxBoardSize1A7DE8.iHeightMinusOne + 1.0f;
    float fTexHeight;
    float fTexWidth;

    if (fX1 < fX0)
    {
        fSaved = fX0;
        fX0 = fX1;
        fX1 = fSaved;
    }

    if (fY1 < fY0)
    {
        fSaved = fY0;
        fY0 = fY1;
        fY1 = fSaved;
    }

    if (fX1 < recClip.fltX || recMax.fltX < fX0 || fY1 < recClip.fltY || recMax.fltY < fY0)
    {
        return;
    }

    PrepareTextureSource(iTexture, iTextureRecord, iChromakeyMode);

    fTexHeight = (float)rec3dfxTextureList2CA2C4.rgRecords[iTexture].dwSourceHeight * rec3dfxTextureList2CA2C4.rgRecords[iTexture].fltScaleS;
    fTexWidth = (float)rec3dfxTextureList2CA2C4.rgRecords[iTexture].dwSourceWidth * rec3dfxTextureList2CA2C4.rgRecords[iTexture].fltScaleT;

    recCornerNear.x = fX0;
    recCornerNear.y = fY0;
    recCornerNear.z = 0.0f;
    recCornerNear.r = recFxTexColor2CA294.recColor.fltRed;
    recCornerNear.g = recFxTexColor2CA294.recColor.fltGreen;
    recCornerNear.b = recFxTexColor2CA294.recColor.fltBlue;
    recCornerNear.ooz = 0.0f;
    recCornerNear.a = flt3dfxColor2CA2A4;
    recCornerNear.oow = 1.0f;
    recCornerNear.tmuvtx[0].sow = 0.0f;
    recCornerNear.tmuvtx[0].tow = 0.0f;

    recCornerRight = recCornerNear;
    recCornerRight.x = fX1;
    recCornerRight.tmuvtx[0].sow = fTexHeight;

    recCornerFar = recCornerRight;
    recCornerFar.y = fY1;
    recCornerFar.tmuvtx[0].tow = fTexWidth;

    recCornerBelow = recCornerNear;
    recCornerBelow.y = fY1;
    recCornerBelow.tmuvtx[0].tow = fTexWidth;

    if (fX0 < recClip.fltX)
    {
        recCornerNear.tmuvtx[0].sow = (fX0 - recClip.fltX) / (fX0 - fX1) * fTexHeight;
        recCornerBelow.tmuvtx[0].sow = recCornerNear.tmuvtx[0].sow;
        recCornerNear.x = recClip.fltX;
        recCornerBelow.x = recClip.fltX;
    }

    if (fY0 < recClip.fltY)
    {
        recCornerNear.tmuvtx[0].tow = (fY0 - recClip.fltY) / (fY0 - fY1) * (fTexWidth - recCornerNear.tmuvtx[0].tow) + recCornerNear.tmuvtx[0].tow;
        recCornerRight.tmuvtx[0].tow = recCornerNear.tmuvtx[0].tow;
        recCornerNear.y = recClip.fltY;
        recCornerRight.y = recClip.fltY;
    }

    if (fX1 > recMax.fltX)
    {
        recCornerRight.tmuvtx[0].sow = (fX1 - recMax.fltX) / (fX1 - recCornerNear.x) * (recCornerNear.tmuvtx[0].sow - recCornerRight.tmuvtx[0].sow) + recCornerRight.tmuvtx[0].sow;
        recCornerFar.tmuvtx[0].sow = recCornerRight.tmuvtx[0].sow;
        recCornerRight.x = recMax.fltX;
        recCornerFar.x = recMax.fltX;
    }

    if (fY1 > recMax.fltY)
    {
        recCornerBelow.tmuvtx[0].tow = (fY1 - recMax.fltY) / (fY1 - recCornerNear.y) * (recCornerNear.tmuvtx[0].tow - recCornerBelow.tmuvtx[0].tow) + recCornerBelow.tmuvtx[0].tow;
        recCornerFar.tmuvtx[0].tow = recCornerBelow.tmuvtx[0].tow;
        recCornerBelow.y = recMax.fltY;
        recCornerFar.y = recMax.fltY;
    }

    
    if (iChromakeyMode != 0)
    {
        grTexFilterMode(GR_TMU0, GR_TEXTUREFILTER_POINT_SAMPLED, GR_TEXTUREFILTER_POINT_SAMPLED);
    }

    grDepthMask(FALSE);
    grDepthBufferFunction(GR_CMP_ALWAYS);
    grConstantColorValue(i3dfxClearColor1A7DD4 | ((int)fAlpha << 24));

    if (fAlpha < 254.0f)
    {
        grAlphaBlendFunction(GR_BLEND_SRC_ALPHA, GR_BLEND_ONE_MINUS_SRC_ALPHA, GR_BLEND_ONE, GR_BLEND_ZERO);
    }
    else
    {
        grAlphaBlendFunction(GR_BLEND_ONE, GR_BLEND_ZERO, GR_BLEND_ONE, GR_BLEND_ZERO);
    }
    
    grDrawTriangle(&recCornerNear, &recCornerRight, &recCornerBelow);
    grDrawTriangle(&recCornerBelow, &recCornerRight, &recCornerFar);

    grDepthMask(TRUE);
    grDepthBufferFunction(GR_CMP_LESS);
    grTexFilterMode(GR_TMU0, GR_TEXTUREFILTER_BILINEAR, GR_TEXTUREFILTER_BILINEAR);
}

// Address: 0x000E78C0
// Address: 0x000E78C0
int PrepareTextureSource(int iTexture, int iFrame, int iChromakeyMode)
{
    LOG_INCOMPLETE_FUNCTION()

    int iResult;
    int iTimerTick;
    int iBindRecord;
    int iSizeClass;
    int iRecord;
    int iHead;
    int iChainRecord;
    int iTail;
    int iTextureIndex;
    int iPrev;
    int iHeadEntry;
    ThreedfxTextureSizeClass *ptSizeClass;

    if (iChromakeyMode != 0)
    {
        grChromakeyMode(GR_CHROMAKEY_ENABLE);
        grChromakeyValue(rec3dfxTextureList2CA2C4.rgRecords[iTexture].dwChromakeyValue);
    }
    else
    {
        grChromakeyMode(GR_CHROMAKEY_DISABLE);
    }

    iResult = FXTEX_RECORD_SIZE * iTexture;

    if (iFrame == -1)
    {
        iFrame = 0;

        if (rec3dfxTextureList2CA2C4.rgRecords[iTexture].dwChainCount > 1)
        {
            iTimerTick = (int)Dos_GetTimerTick();

            if (iTimerTick >= rec3dfxTextureList2CA2C4.rgRecords[iTexture].dwAnimationTimer
                || rec3dfxTextureList2CA2C4.rgRecords[iTexture].dwAnimationFrame == -1)
            {
                rec3dfxTextureList2CA2C4.rgRecords[iTexture].dwAnimationFrame++;
                rec3dfxTextureList2CA2C4.rgRecords[iTexture].dwAnimationTimer = rec3dfxTextureList2CA2C4.rgRecords[iTexture].dwAnimationStep + iTimerTick;

                if (rec3dfxTextureList2CA2C4.rgRecords[iTexture].dwAnimationFrame >= rec3dfxTextureList2CA2C4.rgRecords[iTexture].dwChainCount)
                {
                    rec3dfxTextureList2CA2C4.rgRecords[iTexture].dwAnimationFrame = 0;
                }

                recTextureCounters2CA27C.dwCounter0++;
            }

            iFrame = rec3dfxTextureList2CA2C4.rgRecords[iTexture].dwAnimationFrame;
        }
    }

    if (iTexture != dw3dfxCurrentTexture24A9E8 || iFrame != dw3dfxAnimationFrame24A9F4)
    {
        dw3dfxCurrentTexture24A9E8 = iTexture;
        iBindRecord = iTexture + iFrame;
        rec3dfxTextureList2CA2C4.rgRecords[iTexture].dwAnimationFrame = iFrame;
        iSizeClass = rec3dfxTextureList2CA2C4.rgRecords[iTexture + iFrame].dwSizeClass;
        iRecord = iTexture + iFrame;
        dw3dfxAnimationFrame24A9F4 = iFrame;
        ptSizeClass = &rec3dfxTextureBindTables205DE4.rgSizeClass[iSizeClass + 1];

        if (rec3dfxTextureList2CA2C4.rgRecords[iRecord].dwTextureAddress == -1)
        {
            iHead = ptSizeClass->dwHead;
            iChainRecord = rec3dfxTextureBindTables205DE4.rgChain[iHead].dwRecord;
            rec3dfxTextureList2CA2C4.rgRecords[iRecord].dwTextureAddress = rec3dfxTextureList2CA2C4.rgRecords[iChainRecord].dwTextureAddress;
            rec3dfxTextureList2CA2C4.rgRecords[iRecord].dwTextureIndex = rec3dfxTextureList2CA2C4.rgRecords[iChainRecord].dwTextureIndex;
            rec3dfxTextureList2CA2C4.rgRecords[iChainRecord].dwTextureAddress = -1;
            rec3dfxTextureList2CA2C4.rgRecords[iChainRecord].dwTextureIndex = -1;
            rec3dfxTextureBindTables205DE4.rgChain[iHead].dwRecord = iBindRecord;

            if (ptSizeClass->dwCount > 1)
            {
                rec3dfxTextureBindTables205DE4.rgChain[rec3dfxTextureBindTables205DE4.rgChain[iHead].dwNext].dwPrev = -1;
                ptSizeClass->dwHead = rec3dfxTextureBindTables205DE4.rgChain[iHead].dwNext;
                iTail = ptSizeClass->dwTail;
                rec3dfxTextureBindTables205DE4.rgChain[iHead].dwNext = -1;
                rec3dfxTextureBindTables205DE4.rgChain[iHead].dwPrev = iTail;
                rec3dfxTextureBindTables205DE4.rgChain[iTail].dwNext = iHead;
                ptSizeClass->dwTail = iHead;
            }

            grTexDownloadMipMap(0, (FxU32)rec3dfxTextureList2CA2C4.rgRecords[iBindRecord].dwTextureAddress, FXTEX_EVEN_ODD_BOTH, &rec3dfxTextureList2CA2C4.rgRecords[iBindRecord].tSourceInfo);
            rgdw3dfxTextureCache24A980[iSizeClass]++;
            recTextureCounters3311AC.dwCounter4++;
        }
        else
        {
            iTextureIndex = rec3dfxTextureList2CA2C4.rgRecords[iRecord].dwTextureIndex;

            if (ptSizeClass->dwCount > 1 && iTextureIndex != ptSizeClass->dwTail)
            {
                iPrev = rec3dfxTextureBindTables205DE4.rgChain[iTextureIndex].dwPrev;

                if (iPrev != -1)
                {
                    rec3dfxTextureBindTables205DE4.rgChain[iPrev].dwNext = rec3dfxTextureBindTables205DE4.rgChain[iTextureIndex].dwNext;
                }

                if (rec3dfxTextureBindTables205DE4.rgChain[iTextureIndex].dwNext != -1)
                {
                    rec3dfxTextureBindTables205DE4.rgChain[rec3dfxTextureBindTables205DE4.rgChain[iTextureIndex].dwNext].dwPrev = rec3dfxTextureBindTables205DE4.rgChain[iTextureIndex].dwPrev;
                }

                iHeadEntry = ptSizeClass->dwHead;

                if (iTextureIndex == iHeadEntry)
                {
                    ptSizeClass->dwHead = rec3dfxTextureBindTables205DE4.rgChain[iHeadEntry].dwNext;
                }

                rec3dfxTextureBindTables205DE4.rgChain[iTextureIndex].dwPrev = ptSizeClass->dwTail;
                iTail = ptSizeClass->dwTail;
                rec3dfxTextureBindTables205DE4.rgChain[iTextureIndex].dwNext = -1;
                ptSizeClass->dwTail = iTextureIndex;
                rec3dfxTextureBindTables205DE4.rgChain[iTail].dwNext = iTextureIndex;
            }
        }

        grTexSource(0, (FxU32)rec3dfxTextureList2CA2C4.rgRecords[iBindRecord].dwTextureAddress, FXTEX_EVEN_ODD_BOTH, &rec3dfxTextureList2CA2C4.rgRecords[iBindRecord].tSourceInfo);
        recTextureCounters2CA27C.dwCounter4++;
    }

    return iResult;
}

// Address: 0x000DD330
int Open3Dfx(int iFlags, int iResolution)
{
    LOG_INCOMPLETE_FUNCTION()

    GrHwConfiguration hwHardwareConfig;
    GrLfbInfo_t lfbInfo;
    int iRow;
    int iRowOffset;

    i3dfxResolution1A7DDC = iResolution;

    switch (iResolution)
    {
        case GR_RESOLUTION_512x384:
            rec3dfxBoardSize1A7DE8.iHeight = 384;
            rec3dfxBoardSize1A7DE8.iWidth = 512;
            break;
        case GR_RESOLUTION_640x480:
            rec3dfxBoardSize1A7DE8.iHeight = 480;
            rec3dfxBoardSize1A7DE8.iWidth = 640;
            break;
        case GR_RESOLUTION_800x600:
            rec3dfxBoardSize1A7DE8.iHeight = 600;
            rec3dfxBoardSize1A7DE8.iWidth = 800;
            break;
        case GR_RESOLUTION_960x720:
            rec3dfxBoardSize1A7DE8.iHeight = 720;
            rec3dfxBoardSize1A7DE8.iWidth = 960;
            break;
        case GR_RESOLUTION_1024x768:
            rec3dfxBoardSize1A7DE8.iHeight = 768;
            rec3dfxBoardSize1A7DE8.iWidth = 1024;
            break;
        case GR_RESOLUTION_1280x1024:
            rec3dfxBoardSize1A7DE8.iHeight = 1024;
            rec3dfxBoardSize1A7DE8.iWidth = 1280;
            break;
        case GR_RESOLUTION_1600x1200:
            rec3dfxBoardSize1A7DE8.iHeight = 1280;
            rec3dfxBoardSize1A7DE8.iWidth = 1600;
            break;
        default:
            break;
    }

    rec3dfxBoardSize1A7DE8.iWidthMinusOne = rec3dfxBoardSize1A7DE8.iWidth - 1;
    rec3dfxBoardSize1A7DE8.iHeightMinusOne = rec3dfxBoardSize1A7DE8.iHeight - 1;

    grGlideInit();

    if (grSstQueryHardware(&hwHardwareConfig) != FXTRUE)
    {
        return 0;
    }

    if (hwHardwareConfig.num_sst == 0)
    {
        return 0;
    }

    grSstSelect(0);

#if defined(PORTED)
    gxSetWindowMode(FALSE);
	gxSetWindowTitle(L"RedguardNew for Windows");
    gxSetResolutionMode(GX_RESOLUTION_HIGH);
    gxSetHighResolutionScaling(3);
#endif

    if (grSstWinOpen(0, iResolution, GR_REFRESH_60Hz, GR_COLORFORMAT_ARGB, GR_ORIGIN_UPPER_LEFT, 2, 1) != FXTRUE)
    {
        return 0;
    }

    ResetTextureSystem(iFlags);

    str3dfxArtPath1A800C[0] = '\0';
    memset(&rgPaletteBlocks226BE4[0].rgDwords[1], 0, PALETTE_TABLE_SIZE);

    Generate3dfxMathTables();

    rec3dfxColor22ABE8.recColor.fltRed = THREEDFX_MAX_COLOR;
    rec3dfxColor22ABE8.recColor.fltGreen = THREEDFX_MAX_COLOR;
    rec3dfxColor22ABE8.recColor.fltBlue = THREEDFX_MAX_COLOR;

    SetLightDirection(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
    Clear3dfxBlockDC398();
    Build3dfxTablesDB258();

    grRenderBuffer(GR_BUFFER_BACKBUFFER);
    grDepthBufferMode(GR_DEPTHBUFFER_WBUFFER);
    grDepthBufferFunction(GR_CMP_LESS);
    grDepthMask(FXTRUE);
    grTexClampMode(GR_TMU0, GR_TEXTURECLAMP_WRAP, GR_TEXTURECLAMP_WRAP);
    grTexMipMapMode(GR_TMU0, GR_MIPMAP_DISABLE, FXFALSE);
    grTexFilterMode(GR_TMU0, GR_TEXTUREFILTER_BILINEAR, GR_TEXTUREFILTER_BILINEAR);
    guTexCombineFunction(GR_TMU0, GR_TEXTURECOMBINE_DECAL);
    guColorCombineFunction(GR_COLORCOMBINE_TEXTURE_TIMES_ITRGB);
    guAlphaSource(GR_ALPHASOURCE_CC_ALPHA);
    grDitherMode(GR_DITHER_4x4);
    grFogMode(GR_FOG_DISABLE);

    SetScreenGeometry(0, 0, (float)rec3dfxBoardSize1A7DE8.iWidth, (float)rec3dfxBoardSize1A7DE8.iHeight, THREEDFX_BOARD_GEOMETRY_SCALE);
    SetDepthRange(THREEDFX_MIN_DEPTH, THREEDFX_PLANE_FAR);

    flt3dfxColor255CB4 = THREEDFX_MAX_COLOR;
    flt3dfxColor255CB8 = THREEDFX_MAX_COLOR;
    flt3dfxColor255CBC = THREEDFX_MAX_COLOR;
    flt3dfxDrawValue24AA6C = rgflt3dfxCosTable1A7E00[THREEDFX_COS_TABLE_DRAW_INDEX];
    rec3dfxTextScale24A9EC.recScale.iX = 1;
    rec3dfxTextScale24A9EC.recScale.iY = 1;
    i3dfxClearColor1A7DD4 = 0;

    SetFog(THREEDFX_FOG_MODE_DISABLE, 0, 1, 0, 0.0f, 0.0f);
    SetHazeParameters(0);
    SetSkyParameters(0);

    lfbInfo.size = (int)sizeof(GrLfbInfo_t);
    grLfbLock(GR_LFB_WRITE_ONLY, GR_BUFFER_BACKBUFFER, GR_LFBWRITEMODE_565, GR_ORIGIN_UPPER_LEFT, FXFALSE, &lfbInfo);
    iRowOffset = 0;
    for (iRow = 0; iRow < THREEDFX_ROW_TABLE_SIZE; iRow++)
    {
        rg3dfxRowWordTable248400[iRow] = iRowOffset >> 1;
        iRowOffset += (int)lfbInfo.strideInBytes;
    }
    grLfbUnlock(GR_LFB_WRITE_ONLY, GR_BUFFER_BACKBUFFER);

    lfbInfo.size = (int)sizeof(GrLfbInfo_t);
    grLfbLock(GR_LFB_READ_ONLY, GR_BUFFER_BACKBUFFER, GR_LFBWRITEMODE_565, GR_ORIGIN_UPPER_LEFT, FXFALSE, &lfbInfo);
    iRowOffset = 0;
    for (iRow = 0; iRow < THREEDFX_ROW_TABLE_SIZE; iRow++)
    {
        rg3dfxRowDwordTable2496C0[iRow] = iRowOffset >> 2;
        iRowOffset += (int)lfbInfo.strideInBytes;
    }
    grLfbUnlock(GR_LFB_READ_ONLY, GR_BUFFER_BACKBUFFER);

    grBufferSwap(iBufferSwapInterval1A7DD8);
    grBufferClear(i3dfxClearColor1A7DD4, 0, 0xFFFF);
    i3dfxSwapCounter2CA278++;
    grBufferSwap(iBufferSwapInterval1A7DD8);
    grBufferClear(i3dfxClearColor1A7DD4, 0, 0xFFFF);
    i3dfxSwapCounter2CA278 = 0;
    iTextureState1A813C = 0;

    return -1;
}

int FloatBits(double fltValue)
{
    LOG_INCOMPLETE_FUNCTION()

    union
    {
        float fltSingle;
        int dwBits;
    } uFloat;

    uFloat.fltSingle = (float)fltValue;

    return uFloat.dwBits;
}

float FloatFromBits(int dwValue)
{
    LOG_INCOMPLETE_FUNCTION()

    union
    {
        float fltSingle;
        int dwBits;
    } uFloat;

    uFloat.dwBits = dwValue;

    return uFloat.fltSingle;
}

float ReciprocalSqrt(float fltValue)
{
    LOG_INCOMPLETE_FUNCTION()

    int dwValue = FloatBits(fltValue);
    int iExponent = (dwValue >> 23) - 127;
    int iMantissa = dwValue & THREEDFX_SQRT_MANTISSA_MASK;

    if ((iExponent & 1) != 0)
    {
        iMantissa |= 0x800000;
    }

    int iTable = rgdw3dfxReciprocalSqrtTable243C00[iMantissa >> 16];

    if (iTable != 0)
    {
        return FloatFromBits((((253 - iExponent) >> 1) << 23) | iTable);
    }

    return FloatFromBits(((254 - iExponent) >> 1) << 23);
}

// Address: 0x000E087C
void Generate3dfxMathTables(void)
{
    LOG_INCOMPLETE_FUNCTION()

    int iIndex;
    int iStep;
    union
    {
        int dwBits;
        float fltValue;
    } uArgument;

    _fpreset();
    dwFpuControlWord24AA70 = (int)(_control87(0, 0) & 0xFFFF);
    dwFpuControlWord24AA70 &= 0xFFFFFCFF;
#ifdef _M_IX86
    _control87((unsigned int)dwFpuControlWord24AA70 | _PC_24 | _DN_FLUSH, _MCW_EM | _MCW_IC | _MCW_RC | _MCW_PC | _MCW_DN);
#else
    _control87((unsigned int)dwFpuControlWord24AA70 | _DN_FLUSH, _MCW_EM | _MCW_RC | _MCW_DN);
#endif

    iStep = 0;
    for (iIndex = 0; iIndex != THREEDFX_SQRT_TABLE_COUNT; iIndex++)
    {
        uArgument.dwBits = iStep | THREEDFX_FLOAT_ONE_BITS;
        rgdw3dfxSqrtTable246000[iIndex] = FloatBits(sqrt((double)uArgument.fltValue)) & THREEDFX_SQRT_MANTISSA_MASK;
        uArgument.dwBits = iStep | THREEDFX_FLOAT_TWO_BITS;
        rgdw3dfxSqrtTable246000[iIndex + THREEDFX_SQRT_TABLE_COUNT] = FloatBits(sqrt((double)uArgument.fltValue)) & THREEDFX_SQRT_MANTISSA_MASK;
        iStep += THREEDFX_SQRT_STEP_BITS;
    }

    iStep = 0;
    for (iIndex = 0; iIndex != THREEDFX_SQRT_TABLE_COUNT; iIndex++)
    {
        uArgument.dwBits = iStep | THREEDFX_FLOAT_ONE_BITS;
        rgdw3dfxReciprocalSqrtTable243C00[iIndex] = FloatBits(1.0 / sqrt((double)uArgument.fltValue)) & THREEDFX_SQRT_MANTISSA_MASK;
        uArgument.dwBits = iStep | THREEDFX_FLOAT_TWO_BITS;
        rgdw3dfxReciprocalSqrtTable243C00[iIndex + THREEDFX_SQRT_TABLE_COUNT] = FloatBits(1.0 / sqrt((double)uArgument.fltValue)) & THREEDFX_SQRT_MANTISSA_MASK;
        iStep += THREEDFX_SQRT_STEP_BITS;
    }

    for (iIndex = 0; iIndex < THREEDFX_SINE_SAMPLE_COUNT; iIndex++)
    {
        rgflt3dfxAngleTable2BF9E4[iIndex] = (float)sin((double)iIndex * THREEDFX_TWO_PI * THREEDFX_ANGLE_RECIPROCAL);
    }

    for (iIndex = 0; iIndex < THREEDFX_ASIN_SAMPLE_COUNT; iIndex++)
    {
        double fltAngle = (double)iIndex * THREEDFX_HALF_CIRCLE_RECIPROCAL + THREEDFX_MINUS_ONE;

        rgflt3dfxAsinTable244000[iIndex] = (float)asin(fltAngle);
        rgflt3dfxAcosTable246400[iIndex] = (float)acos(fltAngle);
    }
}

// Address: 0x000DFCC8
void SetLightDirection(float fX, float fY, float fZ, float fRed, float fGreen, float fBlue)
{
    LOG_INCOMPLETE_FUNCTION()

    if (fX == 0.0f && fY == 0.0f && fZ == 0.0f)
    {
        iLightOn255C7C = 0;
    }
    else
    {
        double fltScale = 1.0 / sqrt((double)fX * fX + (double)fY * fY + (double)fZ * fZ);

        rec3dfxLight255C8C.recColor.fltRed = fRed;
        rec3dfxLight255C8C.recColor.fltGreen = fGreen;
        iLightOn255C7C = 1;
        rec3dfxLight255C8C.recColor.fltBlue = fBlue;
        rec3dfxLight255C8C.recDirection.fltX = (float)(fX * fltScale);
        rec3dfxLight255C8C.recDirection.fltY = (float)(fY * fltScale);
        rec3dfxLight255C8C.recDirection.fltZ = (float)(fltScale * fZ);
    }
}

// Address: 0x000DFD78
// Address: 0x000DFD78
void ResetStartupLight(void)
{
    LOG_INCOMPLETE_FUNCTION()

    rec3dfxColor22ABE8.recColor.fltRed = 255.0f;
    rec3dfxColor22ABE8.recColor.fltGreen = 255.0f;
    rec3dfxColor22ABE8.recColor.fltBlue = 255.0f;
    SetLightDirection(0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
}

// Address: 0x000DFCA8
// Address: 0x000DFCA8
void Set3dfxAmbientColor(float fRed, float fGreen, float fBlue)
{
    LOG_INCOMPLETE_FUNCTION()

    rec3dfxColor22ABE8.recColor.fltRed = fRed;
    rec3dfxColor22ABE8.recColor.fltGreen = fGreen;
    rec3dfxColor22ABE8.recColor.fltBlue = fBlue;
}

// Address: 0x000DC398
void Clear3dfxBlockDC398(void)
{
    LOG_INCOMPLETE_FUNCTION()

    memset(rg3dfxDrawBlock22AC00, 0, sizeof rg3dfxDrawBlock22AC00);
    flt3dfxColor255CC4 = THREEDFX_MAX_COLOR;
    flt3dfxColor255CC8 = THREEDFX_MAX_COLOR;
    flt3dfxValue255CCC = THREEDFX_MAX_COLOR;
    flt3dfxColor255CC0 = THREEDFX_MAX_COLOR;
    b3dfxBlockFlag1A7CCC = 0;
    i3dfxDrawBlockRecordIndex255CD0 = 0;
}

// Address: 0x000E1EF8
// Address: 0x000E1EF8
void OpenScapeTextureRecords()
{
    LOG_INCOMPLETE_FUNCTION()

    char strTextureName[36];
    int iAngle;
    int iTexture;
    int iResult;

    for (iAngle = 0; iAngle < THREEDFX_SCAPE_HAZE_SOURCE_COUNT; ++iAngle)
    {
        rgfltScapeHaze211068[iAngle] = (float)-fabs(rgfltTextureAngle1D9080[iAngle]);
    }

    OpenTextureLibrary("texbsi.302", iTextureGroup1A824C);

    for (iTexture = 0; iTexture < THREEDFX_SCAPE_TEXTURE_COUNT; ++iTexture)
    {
        sprintf(strTextureName, "D02%03d.BSI", iTexture);
        iResult = AcquireTexture(TextureNameHash(strTextureName), 0);
        rgiScapeTextureRecord211268[iTexture] = iResult;

        if (iResult == -1)
        {
            rgiScapeTextureRecord211268[iTexture] = iTexture | THREEDFX_SCAPE_TEXTURE_FAILURE_FLAGS;
        }

    }

    rgfltScapeTextureCornerOffset211368[1] = THREEDFX_SCAPE_TEXTURE_CORNER_OFFSET_NEAR;
    rgfltScapeTextureCornerOffset211368[4] = THREEDFX_SCAPE_TEXTURE_CORNER_OFFSET_NEAR;
    rgfltScapeTextureCornerOffset211368[5] = THREEDFX_SCAPE_TEXTURE_CORNER_OFFSET_FAR;
    rgfltScapeTextureCornerOffset211368[8] = THREEDFX_SCAPE_TEXTURE_CORNER_OFFSET_FAR;
    rgfltScapeTextureCornerOffset211368[9] = THREEDFX_SCAPE_TEXTURE_CORNER_OFFSET_FAR;
    rgfltScapeTextureCornerOffset211368[2] = THREEDFX_SCAPE_TEXTURE_CORNER_OFFSET_NEAR;
    rgfltScapeTextureCornerOffset211368[3] = THREEDFX_SCAPE_TEXTURE_CORNER_OFFSET_NEAR;
    rgfltScapeTextureCornerOffset211368[6] = THREEDFX_SCAPE_TEXTURE_CORNER_OFFSET_FAR;
    rgfltScapeTextureCornerOffset211368[7] = THREEDFX_SCAPE_TEXTURE_CORNER_OFFSET_NEAR;
    rgfltScapeTextureCornerOffset211368[10] = THREEDFX_SCAPE_TEXTURE_CORNER_OFFSET_FAR;
    rgfltScapeTextureCornerOffset211368[11] = THREEDFX_SCAPE_TEXTURE_CORNER_OFFSET_FAR;
    rgfltScapeTextureCornerOffset211368[12] = THREEDFX_SCAPE_TEXTURE_CORNER_OFFSET_FAR;
    rgfltScapeTextureCornerOffset211368[13] = THREEDFX_SCAPE_TEXTURE_CORNER_OFFSET_NEAR;
    rgfltScapeTextureCornerOffset211368[16] = THREEDFX_SCAPE_TEXTURE_CORNER_OFFSET_NEAR;
    rgfltScapeTextureCornerOffset211368[17] = THREEDFX_SCAPE_TEXTURE_CORNER_OFFSET_NEAR;
    rgfltScapeTextureCornerOffset211368[20] = THREEDFX_SCAPE_TEXTURE_CORNER_OFFSET_NEAR;
    rgfltScapeTextureCornerOffset211368[21] = THREEDFX_SCAPE_TEXTURE_CORNER_OFFSET_FAR;
    rgfltScapeTextureCornerOffset211368[14] = THREEDFX_SCAPE_TEXTURE_CORNER_OFFSET_FAR;
    rgfltScapeTextureCornerOffset211368[15] = THREEDFX_SCAPE_TEXTURE_CORNER_OFFSET_NEAR;
    rgfltScapeTextureCornerOffset211368[18] = THREEDFX_SCAPE_TEXTURE_CORNER_OFFSET_FAR;
    rgfltScapeTextureCornerOffset211368[19] = THREEDFX_SCAPE_TEXTURE_CORNER_OFFSET_FAR;
    rgfltScapeTextureCornerOffset211368[22] = THREEDFX_SCAPE_TEXTURE_CORNER_OFFSET_NEAR;
    rgfltScapeTextureCornerOffset211368[23] = THREEDFX_SCAPE_TEXTURE_CORNER_OFFSET_FAR;
    rgfltScapeTextureCornerOffset211368[24] = THREEDFX_SCAPE_TEXTURE_CORNER_OFFSET_FAR;
    rgfltScapeTextureCornerOffset211368[25] = THREEDFX_SCAPE_TEXTURE_CORNER_OFFSET_FAR;
    rgfltScapeTextureCornerOffset211368[28] = THREEDFX_SCAPE_TEXTURE_CORNER_OFFSET_FAR;
    rgfltScapeTextureCornerOffset211368[29] = THREEDFX_SCAPE_TEXTURE_CORNER_OFFSET_NEAR;
    rgfltScapeTextureCornerOffset211368[32] = THREEDFX_SCAPE_TEXTURE_CORNER_OFFSET_NEAR;
    rgfltScapeTextureCornerOffset211368[33] = THREEDFX_SCAPE_TEXTURE_CORNER_OFFSET_NEAR;
    rgfltScapeTextureCornerOffset211368[26] = THREEDFX_SCAPE_TEXTURE_CORNER_OFFSET_FAR;
    rgfltScapeTextureCornerOffset211368[27] = THREEDFX_SCAPE_TEXTURE_CORNER_OFFSET_FAR;
    rgfltScapeTextureCornerOffset211368[30] = THREEDFX_SCAPE_TEXTURE_CORNER_OFFSET_NEAR;
    rgfltScapeTextureCornerOffset211368[31] = THREEDFX_SCAPE_TEXTURE_CORNER_OFFSET_FAR;
    rgfltScapeTextureCornerOffset211368[34] = THREEDFX_SCAPE_TEXTURE_CORNER_OFFSET_NEAR;
    rgfltScapeTextureCornerOffset211368[35] = THREEDFX_SCAPE_TEXTURE_CORNER_OFFSET_NEAR;
    rgfltScapeTextureCornerOffset211368[36] = THREEDFX_SCAPE_TEXTURE_CORNER_OFFSET_NEAR;
    rgfltScapeTextureCornerOffset211368[37] = THREEDFX_SCAPE_TEXTURE_CORNER_OFFSET_FAR;
    rgfltScapeTextureCornerOffset211368[40] = THREEDFX_SCAPE_TEXTURE_CORNER_OFFSET_FAR;
    rgfltScapeTextureCornerOffset211368[41] = THREEDFX_SCAPE_TEXTURE_CORNER_OFFSET_FAR;
    rgfltScapeTextureCornerOffset211368[44] = THREEDFX_SCAPE_TEXTURE_CORNER_OFFSET_FAR;
    rgfltScapeTextureCornerOffset211368[45] = THREEDFX_SCAPE_TEXTURE_CORNER_OFFSET_NEAR;
    rgfltScapeTextureCornerOffset211368[38] = THREEDFX_SCAPE_TEXTURE_CORNER_OFFSET_NEAR;
    rgfltScapeTextureCornerOffset211368[39] = THREEDFX_SCAPE_TEXTURE_CORNER_OFFSET_FAR;
    rgfltScapeTextureCornerOffset211368[42] = THREEDFX_SCAPE_TEXTURE_CORNER_OFFSET_NEAR;
    rgfltScapeTextureCornerOffset211368[43] = THREEDFX_SCAPE_TEXTURE_CORNER_OFFSET_NEAR;
    rgfltScapeTextureCornerOffset211368[46] = THREEDFX_SCAPE_TEXTURE_CORNER_OFFSET_FAR;
    rgfltScapeTextureCornerOffset211368[47] = THREEDFX_SCAPE_TEXTURE_CORNER_OFFSET_NEAR;
    rgfltScapeTextureCornerOffset211368[0] = THREEDFX_SCAPE_TEXTURE_CORNER_OFFSET_NEAR;
}

// Address: 0x000E20B4
// Address: 0x000E20B4
void SetScapeHaze(float fHaze)
{
    LOG_INCOMPLETE_FUNCTION()

    int iAngle;

    bScapeHazeActive1A8128 = fHaze != 0.0f;

    for (iAngle = 0; iAngle < THREEDFX_SCAPE_HAZE_SOURCE_COUNT; ++iAngle)
    {
        rgfltScapeHaze211068[iAngle] = (float)(fHaze - fabs(rgfltTextureAngle1D9080[iAngle]));
    }
}

// Address: 0x000E2110
// Address: 0x000E2110
int OpenScapeTextureBlocks(char *strWorld)
{
    LOG_INCOMPLETE_FUNCTION()

    int rgBlockIndex[THREEDFX_SCAPE_TEXTURE_INDEX_SIZE / (int)sizeof(int)];
    unsigned char rgbRecordHeader[THREEDFX_SCAPE_TEXTURE_RECORD_SIZE + 2];
    unsigned char rgbRow[THREEDFX_TEXTURE_BLOCK_SIZE];
    int iFile;
    int iBlocks;
    int iBlock;
    int iXOffset;
    int iYOffset;
    int iRow;
    int iRowEnd;
    int iIndex;

    iFile = watcom_open(strWorld, O_BINARY);

    if (iFile == -1)
    {
        return 0;
    }

    _read(iFile, &recScapeTextureFileHeader226B58, THREEDFX_SCAPE_TEXTURE_HEADER_SIZE);

    if (recScapeTextureFileHeader226B58.iRecordType != THREEDFX_SCAPE_TEXTURE_RECORD_TYPE
        || recScapeTextureFileHeader226B58.iRecordCount != THREEDFX_SCAPE_TEXTURE_RECORD_COUNT)
    {
        return 0;
    }

    dw3dfxTextureWidth1A8114 = recScapeTextureFileHeader226B58.recBlocks.iX << 7;
    dw3dfxTextureHeight1A8118 = recScapeTextureFileHeader226B58.recBlocks.iY << 7;
    dw3dfxTextureSize1A811C = dw3dfxTextureHeight1A8118 * dw3dfxTextureWidth1A8114;

    pv3dfxTextureBlock1A810C = AllocateMemory(dw3dfxTextureSize1A811C + dw3dfxTextureWidth1A8114);

    if (pv3dfxTextureBlock1A810C == NULL)
    {
        return 0;
    }

    pv3dfxTextureBlock2A8110 = AllocateMemory(dw3dfxTextureSize1A811C + dw3dfxTextureWidth1A8114);

    if (pv3dfxTextureBlock2A8110 == NULL)
    {
        return 0;
    }

    iBlocks = recScapeTextureFileHeader226B58.recBlocks.iY * recScapeTextureFileHeader226B58.recBlocks.iX;

    _read(iFile, rgBlockIndex, iBlocks * (int)sizeof(int));
    _read(iFile, rgBlockIndex, THREEDFX_SCAPE_TEXTURE_INDEX_SIZE);

    iXOffset = 0;
    iYOffset = 0;

    for (iBlock = 0; iBlock < iBlocks; ++iBlock)
    {
        _read(iFile, rgbRecordHeader, THREEDFX_SCAPE_TEXTURE_RECORD_SIZE);

        iRow = iYOffset;
        iRowEnd = iYOffset + THREEDFX_TEXTURE_BLOCK_SIZE;

        do
        {
            _read(iFile, rgbRow, THREEDFX_TEXTURE_BLOCK_SIZE);

            for (iIndex = 0; iIndex < THREEDFX_TEXTURE_BLOCK_SIZE; ++iIndex)
            {
                rgbRow[iIndex] &= 0x7F;
            }

            memcpy((unsigned char *)pv3dfxTextureBlock1A810C + dw3dfxTextureSize1A811C + iXOffset
                   - dw3dfxTextureWidth1A8114 * iRow, rgbRow, THREEDFX_TEXTURE_BLOCK_SIZE);
            iRow++;
        }
        while (iRow != iRowEnd);

        for (iIndex = 0; iIndex < THREEDFX_TEXTURE_BLOCK_SIZE; ++iIndex)
        {
            _read(iFile, rgbRow, THREEDFX_TEXTURE_BLOCK_SIZE);
        }

        iRow = iYOffset;
        iRowEnd = iYOffset + THREEDFX_TEXTURE_BLOCK_SIZE;

        do
        {
            _read(iFile, rgbRow, THREEDFX_TEXTURE_BLOCK_SIZE);

            memcpy((unsigned char *)pv3dfxTextureBlock2A8110 + dw3dfxTextureSize1A811C + iXOffset
                   - dw3dfxTextureWidth1A8114 * iRow, rgbRow, THREEDFX_TEXTURE_BLOCK_SIZE);
            iRow++;
        }
        while (iRow != iRowEnd);

        for (iIndex = 0; iIndex < THREEDFX_TEXTURE_BLOCK_SIZE; ++iIndex)
        {
            _read(iFile, rgbRow, THREEDFX_TEXTURE_BLOCK_SIZE);
        }

        iXOffset += THREEDFX_TEXTURE_BLOCK_SIZE;

        if (iXOffset == dw3dfxTextureWidth1A8114)
        {
            iXOffset = 0;
            iYOffset += THREEDFX_TEXTURE_BLOCK_SIZE;
        }
    }

    _close(iFile);

    return -1;
}

// Address: 0x000DB258
void Build3dfxTablesDB258(void)
{
    LOG_INCOMPLETE_FUNCTION()

    int iEntry;

    rec3dfxStateBlock2BF4D8.dwOffset00 = 0;
    rec3dfxStateBlock2BF4D8.dwOffset04 = 0;
    rec3dfxStateBlock2BF4D8.fltOffset08 = THREEDFX_TABLE_Z_VALUE;

    for (iEntry = 0; iEntry < THREEDFX_TABLE_ENTRY_COUNT; iEntry++)
    {
        ThreedfxTableRecord27CCD8 *pvRecord = &rgrec3dfxTableRecord27CCD8[iEntry];
        ThreedfxTableRecord29CCD8 *pvTriples = &rgrec3dfxTableRecord29CCD8[iEntry];
        ThreedfxTableVertices28CCD8 *pvVertices = &rg3dfxTableVertices28CCD8[iEntry];
        ThreedfxTableUvPairs2B74D8 *pvUvPairs = &rg3dfxTableUvPairs2B74D8[iEntry];

        rg3dfxTableEntries255CD8[iEntry].pvSubBlock = (ResourceSubBlock *)pvRecord;
        pvRecord->iVertexCount = 4;
        pvRecord->iBlockCount = 1;
        pvRecord->iTextureRecordCount = 1;
        pvRecord->iFrameRecordCount = 4;
        pvRecord->pvBlockList = &rgrec3dfxTableRecord298CD8[iEntry];
        pvRecord->pvVertexList = pvVertices;
        pvRecord->pvNormalList = &rec3dfxStateBlock2BF4D8;
        pvRecord->pvTextureRecordList = &rgrec3dfxTableRecord2ACCD8[iEntry];
        pvRecord->pvUvTripleList = pvTriples;
        pvRecord->pvUvSlotList = &rgrec3dfxTableTriplePointers2A8CD8[iEntry];

        rgrec3dfxTableTriplePointers2A8CD8[iEntry].rgpTriples[0] = &pvTriples->rgTriples[0];
        rgrec3dfxTableTriplePointers2A8CD8[iEntry].rgpTriples[1] = &pvTriples->rgTriples[1];
        rgrec3dfxTableTriplePointers2A8CD8[iEntry].rgpTriples[2] = &pvTriples->rgTriples[2];
        rgrec3dfxTableTriplePointers2A8CD8[iEntry].rgpTriples[3] = &pvTriples->rgTriples[3];

        pvTriples->rgTriples[0].iOffset00 = 0;
        pvTriples->rgTriples[0].iOffset04 = 0;
        pvTriples->rgTriples[1].iOffset00 = 0;
        pvTriples->rgTriples[0].fltOffset08 = THREEDFX_TABLE_Z_VALUE;
        pvTriples->rgTriples[1].fltOffset08 = THREEDFX_TABLE_Z_VALUE;
        pvTriples->rgTriples[1].iOffset04 = 0;
        pvTriples->rgTriples[2].iOffset00 = 0;
        pvTriples->rgTriples[2].iOffset04 = 0;
        pvTriples->rgTriples[3].iOffset00 = 0;
        pvTriples->rgTriples[2].fltOffset08 = THREEDFX_TABLE_Z_VALUE;
        pvTriples->rgTriples[3].fltOffset08 = THREEDFX_TABLE_Z_VALUE;
        pvTriples->rgTriples[3].iOffset04 = 0;

        rgrec3dfxTableRecord298CD8[iEntry].pvVertices = pvVertices;
        rgrec3dfxTableRecord298CD8[iEntry].pvStateBlock = &rec3dfxStateBlock2BF4D8;

        rgrec3dfxTableRecord2ACCD8[iEntry].rgFrameRecords[1].dwVertexIndex = 1;
        rgrec3dfxTableRecord2ACCD8[iEntry].recTextureRecord.bFrameCount = 4;
        rgrec3dfxTableRecord2ACCD8[iEntry].rgFrameRecords[2].dwVertexIndex = 2;
        rgrec3dfxTableRecord2ACCD8[iEntry].rgFrameRecords[3].dwVertexIndex = 3;
        rgrec3dfxTableRecord2ACCD8[iEntry].rgFrameRecords[0].dwVertexIndex = 0;
        rgrec3dfxTableRecord2ACCD8[iEntry].rgFrameRecords[0].pvUvPair = (float *)&pvUvPairs->rgPairs[0];
        rgrec3dfxTableRecord2ACCD8[iEntry].rgFrameRecords[1].pvUvPair = (float *)&pvUvPairs->rgPairs[1];
        rgrec3dfxTableRecord2ACCD8[iEntry].rgFrameRecords[2].pvUvPair = (float *)&pvUvPairs->rgPairs[2];
        rgrec3dfxTableRecord2ACCD8[iEntry].rgFrameRecords[3].pvUvPair = (float *)&pvUvPairs->rgPairs[3];
    }
}

// Address: 0x000D9280
void SetDepthRange(float fNear, float fFar)
{
    LOG_INCOMPLETE_FUNCTION()

    if (fNear < THREEDFX_MIN_DEPTH)
    {
        fNear = (float)THREEDFX_MIN_DEPTH;
    }

    if (fFar > THREEDFX_MAX_DEPTH)
    {
        fFar = (float)THREEDFX_MAX_DEPTH;
    }

    flt3dfxDepthNear2BF8EC = fNear;
    flt3dfxDepthFar2BF8E8 = fFar;
}

// Address: 0x000DC220
int SetFog(int iMode, unsigned char *rgbFogSource, int iUnused,
    short iUnused2, float fStart, float fEnd)
{
    LOG_INCOMPLETE_FUNCTION()

    GrFog_t rgbFogTable[THREEDFX_FOG_TABLE_COUNT];
    GrFog_t rgbFogRamp[THREEDFX_FOG_TABLE_COUNT];
    float fStep;
    int iIndex;
    int iValue;

    (void)iUnused;
    (void)iUnused2;

    switch (iMode)
    {
        case THREEDFX_FOG_MODE_DISABLE:
            grFogMode(GR_FOG_DISABLE);
            break;

        case THREEDFX_FOG_MODE_KEEP_TABLE:
            grFogMode(GR_FOG_WITH_TABLE);
            break;

        case THREEDFX_FOG_MODE_BUILD_RAMP:
            grFogMode(GR_FOG_WITH_TABLE);
            fStep = (fEnd - fStart) * THREEDFX_FOG_RAMP_STEP;
            iIndex = 0;
            do
            {
                iValue = (int)fStart;
                if (iValue > THREEDFX_FOG_MAX_VALUE)
                {
                    iValue = THREEDFX_FOG_MAX_VALUE;
                }
                else if (iValue < 0)
                {
                    iValue = 0;
                }

                ++iIndex;
                fStart += fStep;
                rgbFogRamp[iIndex - 1] = (GrFog_t)iValue;
            } while (iIndex < THREEDFX_FOG_TABLE_COUNT);
            grFogTable(rgbFogRamp);
            break;

        case THREEDFX_FOG_MODE_FOG_LEVELS:
            grFogMode(GR_FOG_WITH_TABLE);
            for (iIndex = 0; iIndex < THREEDFX_FOG_TABLE_COUNT; iIndex++)
            {
                iValue = (int)*rgbFogSource;
                if (iValue > THREEDFX_FOG_MAX_VALUE)
                {
                    iValue = THREEDFX_FOG_MAX_VALUE;
                }
                else if (iValue < 0)
                {
                    iValue = 0;
                }

                rgbFogTable[iIndex] = (GrFog_t)iValue;
                rgbFogSource += 4;
            }
            grFogTable(rgbFogTable);
            break;
    }

    return iMode;
}

// Address: 0x000E381C
void SetDrawWindowParameters(float fActive, float fScale, int iAngleBase, int iAngleScale)
{
    LOG_INCOMPLETE_FUNCTION()

    flt3dfxDrawWindowScale1A8130 = fScale;
    dw3dfxDrawWindowAngleBase1A8134 = iAngleBase;
    dw3dfxDrawWindowActive1A812C = (int)fActive;
    dw3dfxDrawWindowAngleScale1A8138 = iAngleScale;
}

// Address: 0x000E9AA0
void SetHazeParameters(int iMode)
{
    LOG_INCOMPLETE_FUNCTION()

    dw3dfxHazeMode2BF9D0 = iMode;
    rec3dfxHazeParameters24A9C8.fHeight = 0.0f;
    rec3dfxHazeParameters24A9C8.fAlpha = THREEDFX_MAX_COLOR;
    rec3dfxHazeParameters24A9C8.fFar = THREEDFX_PLANE_FAR;
    rec3dfxHazeParameters24A9C8.recColor.fltRed = THREEDFX_MAX_COLOR;
    rec3dfxHazeParameters24A9C8.recColor.fltGreen = THREEDFX_MAX_COLOR;
    rec3dfxHazeParameters24A9C8.recColor.fltBlue = THREEDFX_MAX_COLOR;
    rec3dfxHazeParameters24A9C8.iTexture = 0;
    rec3dfxHazeParameters24A9C8.iAnimationFrame = 0;
}

// Address: 0x000E4A9C
// Address: 0x000E4A9C
struct AnimationRecord **FindNearestCollisionUnderScreenRay(float fScreenX, float fScreenY, float fMaxDistance)
{
    LOG_INCOMPLETE_FUNCTION()

    ThreedfxCameraPosition2CA268 recCameraPosition;
    FloatPoint recPositionEnd;
    CollisionList *pvList;
    float *pfHitPosition;
    float fInvHalfWidth;
    FloatPoint recRayVector;
    FloatPoint recHitDelta;
    float fHitDistance;
    float fBestDistance;
    struct AnimationRecord *pvBestRecord;
    int iQueueEntry;
    int iHitIndex;

    fInvHalfWidth = 1.0f / flt3dfxHalfWidth2CA258;
    recRayVector.fltY = (fScreenY - flt3dfxCenterY2C21FC) * fInvHalfWidth * fMaxDistance;
    recRayVector.fltX = fMaxDistance * (fInvHalfWidth * (fScreenX - flt3dfxCenterX2C21F8));
    recRayVector.fltZ = flt3dfxInvScale24AA58 * fMaxDistance;
    pvBestRecord = NULL;
    recCameraPosition = rec3dfxCameraPosition2CA268;
    fBestDistance = fMaxDistance * fMaxDistance;
    recPositionEnd.fltX = recRayVector.fltY * rgflt3dfxCameraMatrix2C2208[3] + recRayVector.fltX * rgflt3dfxCameraMatrix2C2208[0]
        + rec3dfxCameraPosition2CA268.recPosition.fltX + recRayVector.fltZ * rgflt3dfxCameraMatrix2C2208[6];
    recPositionEnd.fltY = recRayVector.fltX * rgflt3dfxCameraMatrix2C2208[1] + rec3dfxCameraPosition2CA268.recPosition.fltY
        + recRayVector.fltY * rgflt3dfxCameraMatrix2C2208[4] + recRayVector.fltZ * rgflt3dfxCameraMatrix2C2208[7];
    recPositionEnd.fltZ = recRayVector.fltX * rgflt3dfxCameraMatrix2C2208[2] + rec3dfxCameraPosition2CA268.recPosition.fltZ
        + recRayVector.fltY * rgflt3dfxCameraMatrix2C2208[5] + recRayVector.fltZ * rgflt3dfxCameraMatrix2C2208[8];

    for (iQueueEntry = 0; iQueueEntry < dw3dfxDrawQueueCount2C2250; iQueueEntry++)
    {
        pvList = CollisionRayQuery((CollisionBlockRecord *)rg3dfxDrawQueue2C2254[iQueueEntry],
            (float *)&recCameraPosition, (float *)&recPositionEnd, 0);
        if (pvList != NULL && pvList != (CollisionList *)-1)
        {
            for (iHitIndex = 0; iHitIndex < pvList->iHitCount; iHitIndex++)
            {
                pfHitPosition = (float *)&pvList->rgEntry[iHitIndex];
                recHitDelta.fltY = pfHitPosition[1] - rec3dfxCameraPosition2CA268.recPosition.fltY;
                recHitDelta.fltX = pfHitPosition[0] - rec3dfxCameraPosition2CA268.recPosition.fltX;
                recHitDelta.fltZ = pfHitPosition[2] - rec3dfxCameraPosition2CA268.recPosition.fltZ;
                fHitDistance = recHitDelta.fltY * recHitDelta.fltY + recHitDelta.fltX * recHitDelta.fltX + recHitDelta.fltZ * recHitDelta.fltZ;
                if (fHitDistance < fBestDistance)
                {
                    pvBestRecord = rg3dfxDrawQueue2C2254[iQueueEntry];
                    fBestDistance = fHitDistance;
                }
            }
        }
    }

    pv3dfxPickedRecord24AA38 = pvBestRecord;

    return &pv3dfxPickedRecord24AA38;
}

// Address: 0x000E4C90
void SetSkyParameters(int iMode)
{
    LOG_INCOMPLETE_FUNCTION()

    dw3dfxSkyMode2BF9CC = iMode;
    rec3dfxSkyParameters24A9F8.recPan.fltX = 0.0f;
    rec3dfxSkyParameters24A9F8.recPan.fltZ = 0.0f;
    rec3dfxSkyParameters24A9F8.recColor.fltRed = THREEDFX_MAX_COLOR;
    rec3dfxSkyParameters24A9F8.recColor.fltGreen = THREEDFX_MAX_COLOR;
    rec3dfxSkyParameters24A9F8.recColor.fltBlue = THREEDFX_MAX_COLOR;
    rec3dfxSkyParameters24A9F8.iRotationIndex = 0;
    rec3dfxSkyParameters24A9F8.fRotationSpeed = 0.0f;
    rec3dfxSkyParameters24A9F8.fFar = THREEDFX_PLANE_FAR;
    rec3dfxSkyParameters24A9F8.iTexture = 0;
    rec3dfxSkyParameters24A9F8.iLastTick = 0;
    rec3dfxSkyParameters24A9F8.fHeight = THREEDFX_SKY_HEIGHT;
    rec3dfxSkyParameters24A9F8.iExtent = THREEDFX_SKY_EXTENT;
}

// Address: 0x000E4D0C
void SetSkyHeight(float fHeight)
{
    LOG_INCOMPLETE_FUNCTION()

    rec3dfxSkyParameters24A9F8.fHeight = fHeight;
}

// Address: 0x000E4D18
void SetSkyExtent(float fExtent)
{
    LOG_INCOMPLETE_FUNCTION()

    rec3dfxSkyParameters24A9F8.iExtent = (int)fExtent;
}

// Address: 0x000E4D4C
void SetSkyTexture(int iTexture, int iAnimationFrame)
{
    LOG_INCOMPLETE_FUNCTION()

    rec3dfxSkyParameters24A9F8.iAnimationFrame = iAnimationFrame;
    rec3dfxSkyParameters24A9F8.iTexture = iTexture;
}

// Address: 0x000E4D58
void SetSkyRotation(int iRotationIndex, float fRotationSpeed)
{
    LOG_INCOMPLETE_FUNCTION()

    rec3dfxSkyParameters24A9F8.iRotationIndex = iRotationIndex;
    rec3dfxSkyParameters24A9F8.fRotationSpeed = fRotationSpeed;
}

// Address: 0x000E4D6C
void SetSkyFar(float fFar)
{
    LOG_INCOMPLETE_FUNCTION()

    rec3dfxSkyParameters24A9F8.fFar = fFar;
}

// Address: 0x000E4D78
void SetSkyTilt(int iTiltIndex)
{
    LOG_INCOMPLETE_FUNCTION()

    rec3dfxSkyParameters24A9F8.iTiltIndex = iTiltIndex & 0x7FF;
}

// Address: 0x000E243C
void ResetCameraPositionCache(void)
{
    LOG_INCOMPLETE_FUNCTION()

    recCameraPositionCache1A8120.recCell.iX = -1;
    recCameraPositionCache1A8120.recCell.iZ = -1;
    UpdateCameraSystems();
}

// Address: 0x000E2458
void UpdateCameraSystems()
{
    LOG_INCOMPLETE_FUNCTION()

    FloatPointXZ recScaledCell;
    recScaledCell.fltX = (float)(rec3dfxCameraPosition2CA268.recPosition.fltX * THREEDFX_SCAPE_CELL_RECIPROCAL);
    recScaledCell.fltZ = (float)(rec3dfxCameraPosition2CA268.recPosition.fltZ * THREEDFX_SCAPE_CELL_RECIPROCAL);

    IntPointXZ recCell;
#if defined(PORTED)
    recCell.iX = (int)nearbyintf(recScaledCell.fltX);
    recCell.iZ = (int)nearbyintf(recScaledCell.fltZ);
#else
    recCell.iX = (int)recScaledCell.fltX;
    recCell.iZ = (int)recScaledCell.fltZ;
#endif

    if (recCell.iX != recCameraPositionCache1A8120.recCell.iX || recCell.iZ != recCameraPositionCache1A8120.recCell.iZ)
    {
        recCameraPositionCache1A8120.recCell.iX = recCell.iX;
        recCameraPositionCache1A8120.recCell.iZ = recCell.iZ;
        BuildScapeGrid();
        UpdateScapeCellNormals(TRUE);
        UpdateScapeCellLightNormals(TRUE);
        UpdateScapeCellColors(TRUE);
    }
}

// Address: 0x000E24E8
void BuildScapeGrid()
{
    LOG_INCOMPLETE_FUNCTION()

    int iCellXEnd = recCameraPositionCache1A8120.recCell.iX + 17;
    int iCellXStart = recCameraPositionCache1A8120.recCell.iX - 17;
    int iCellZStart = recCameraPositionCache1A8120.recCell.iZ - 17;
    int iCellZEnd = iCellZStart + THREEDFX_SCAPE_GRID_COUNT;

    unsigned char *pubFirstBlock = (unsigned char *)pv3dfxTextureBlock1A810C;
    unsigned char *pubSecondBlock = (unsigned char *)pv3dfxTextureBlock2A8110;

    int iSourceRow = iCellZStart * dw3dfxTextureWidth1A8114;

    for (int iCellZ = iCellZStart; iCellZ < iCellZEnd; iCellZ++)
    {
        int iCellIndex = (iCellZ - iCellZStart) * THREEDFX_SCAPE_GRID_COUNT;

        for (int iCellX = iCellXStart; iCellX < iCellXEnd; iCellX++)
        {
            ScapeCellRecord *precCell = &rgrecScapeCell211428[iCellIndex];
            int iSourceIndex = iSourceRow + iCellX;
#if defined(PORTED)
            if (iSourceIndex > dw3dfxTextureSize1A811C + dw3dfxTextureWidth1A8114 - 1)
            {
                iSourceIndex = dw3dfxTextureSize1A811C + dw3dfxTextureWidth1A8114 - 1;
            }
            if (iSourceIndex < 0)
            {
                iSourceIndex = 0;
            }
#endif

            precCell->fPositionX = (float)((double)iCellX * THREEDFX_SCAPE_CELL_SIZE);
            precCell->fPositionZ = (float)((double)iCellZ * THREEDFX_SCAPE_CELL_SIZE);
            precCell->fHaze = rgfltScapeHaze211068[pubFirstBlock[iSourceIndex]];
            precCell->iColorIndex = pubSecondBlock[iSourceIndex];
            iCellIndex++;
        }

        iSourceRow += dw3dfxTextureWidth1A8114;
    }
}

// Address: 0x000E25FC
void UpdateScapeCellNormals(int iForceAllCells)
{
    LOG_INCOMPLETE_FUNCTION()

    for (int iRow = 1; iRow < THREEDFX_SCAPE_GRID_COUNT; iRow++)
    {
        int iCellIndex = iRow * THREEDFX_SCAPE_GRID_COUNT;

        for (int iColumn = 0; iColumn < THREEDFX_SCAPE_GRID_COUNT - 1; iColumn++)
        {
            if (iForceAllCells || rgiScapeCellFlag20FE58[iCellIndex] != 0)
            {
                ScapeCellRecord *precCell = &rgrecScapeCell211428[iCellIndex];
                ScapeCellRecord *precUpperCell = precCell - THREEDFX_SCAPE_GRID_COUNT;
                ScapeCellRecord *precUpperRightCell = precUpperCell + 1;
                ScapeCellRecord *precRightCell = precCell + 1;

                float fEdgeZ = precUpperCell->fPositionZ - precCell->fPositionZ;
                float fEdgeHaze = precUpperCell->fHaze - precCell->fHaze;
                float fEdgeX = precUpperCell->fPositionX - precCell->fPositionX;
                float fRightZ = precUpperRightCell->fPositionZ - precUpperCell->fPositionZ;
                float fRightHaze = precUpperRightCell->fHaze - precUpperCell->fHaze;
                float fRightX = precUpperRightCell->fPositionX - precUpperCell->fPositionX;

                precCell->fNormalZ = fEdgeHaze * fRightZ - fEdgeZ * fRightHaze;
                precCell->fNormalHaze = fEdgeZ * fRightX - fEdgeX * fRightZ;
                precCell->fNormalX = fEdgeX * fRightHaze - fEdgeHaze * fRightX;

                float fLength2 = precCell->fNormalX * precCell->fNormalX
                    + precCell->fNormalHaze * precCell->fNormalHaze
                    + precCell->fNormalZ * precCell->fNormalZ;
                float fScale = ReciprocalSqrt(fLength2);
                precCell->fNormalX *= fScale;
                precCell->fNormalHaze *= fScale;
                precCell->fNormalZ *= fScale;

                fEdgeZ = precUpperRightCell->fPositionZ - precCell->fPositionZ;
                fEdgeHaze = precUpperRightCell->fHaze - precCell->fHaze;
                fEdgeX = precUpperRightCell->fPositionX - precCell->fPositionX;
                fRightZ = precRightCell->fPositionZ - precUpperRightCell->fPositionZ;
                fRightHaze = precRightCell->fHaze - precUpperRightCell->fHaze;
                fRightX = precRightCell->fPositionX - precUpperRightCell->fPositionX;

                precCell->fSecondNormalZ = fEdgeHaze * fRightZ - fEdgeZ * fRightHaze;
                precCell->fSecondNormalHaze = fEdgeZ * fRightX - fEdgeX * fRightZ;
                precCell->fSecondNormalX = fEdgeX * fRightHaze - fEdgeHaze * fRightX;

                fLength2 = precCell->fSecondNormalX * precCell->fSecondNormalX
                    + precCell->fSecondNormalHaze * precCell->fSecondNormalHaze
                    + precCell->fSecondNormalZ * precCell->fSecondNormalZ;
                fScale = ReciprocalSqrt(fLength2);
                precCell->fSecondNormalX *= fScale;
                precCell->fSecondNormalHaze *= fScale;
                precCell->fSecondNormalZ *= fScale;
            }

            iCellIndex++;
        }
    }
}

// Address: 0x000E29F0
void UpdateScapeCellLightNormals(int iForceAllCells)
{
    LOG_INCOMPLETE_FUNCTION()

    for (int iRow = 1; iRow < THREEDFX_SCAPE_GRID_COUNT - 1; iRow++)
    {
        int iCellIndex = iRow * THREEDFX_SCAPE_GRID_COUNT + 1;

        for (int iColumn = 0; iColumn < THREEDFX_SCAPE_GRID_COUNT - 1; iColumn++)
        {
            if (iForceAllCells || rgiScapeCellFlag20FE58[iCellIndex] != 0)
            {
                ScapeCellRecord *precCell = &rgrecScapeCell211428[iCellIndex];
                ScapeCellRecord *precLowerLeftCell = precCell + THREEDFX_SCAPE_GRID_COUNT - 1;
                ScapeCellRecord *precLowerRightCell = precLowerLeftCell + 1;
                ScapeCellRecord *precLeftCell = precCell - 1;

                precCell->fLightX = precLowerLeftCell->fNormalX + precLowerLeftCell->fSecondNormalX
                    + precCell->fNormalZ
                    + precLeftCell->fSecondNormalZ
                    + precCell->fNormalX + precCell->fSecondNormalX;
                precCell->fLightHaze = precLowerLeftCell->fNormalHaze + precLowerLeftCell->fSecondNormalHaze
                    + precLowerRightCell->fNormalHaze
                    + precLeftCell->fSecondNormalHaze
                    + precCell->fNormalHaze + precCell->fSecondNormalHaze;
                precCell->fLightZ = precLowerLeftCell->fNormalZ + precLowerLeftCell->fSecondNormalZ
                    + precLowerRightCell->fNormalZ + precLowerRightCell->fNormalX
                    + precLeftCell->fSecondNormalX
                    + precCell->fSecondNormalZ;

                float fLength2 = precCell->fLightX * precCell->fLightX
                    + precCell->fLightHaze * precCell->fLightHaze
                    + precCell->fLightZ * precCell->fLightZ;
                float fScale = ReciprocalSqrt(fLength2);
                precCell->fLightX *= fScale;
                precCell->fLightHaze *= fScale;
                precCell->fLightZ *= fScale;
            }

            iCellIndex++;
        }
    }
}

// Address: 0x000E2CEC
void UpdateScapeCellColors(int iForceAllCells)
{
    LOG_INCOMPLETE_FUNCTION()

    for (int iRow = 1; iRow < THREEDFX_SCAPE_GRID_COUNT - 1; iRow++)
    {
        int iCellIndex = iRow * THREEDFX_SCAPE_GRID_COUNT + 1;

        for (int iColumn = 0; iColumn < THREEDFX_SCAPE_GRID_COUNT - 1; iColumn++)
        {
            if (iForceAllCells || rgiScapeCellFlag20FE58[iCellIndex] != 0)
            {
                LightScapeCellColor(&rgrecScapeCell211428[iCellIndex].recColor.fltRed,
                    &rgrecScapeCell211428[iCellIndex].fLightX);
            }

            iCellIndex++;
        }
    }
}

// Address: 0x000E0560
void LightScapeCellColor(float *pfColor, float *pfLightNormal)
{
    LOG_INCOMPLETE_FUNCTION()

    pfColor[0] = rec3dfxColor22ABE8.recColor.fltRed;
    pfColor[1] = rec3dfxColor22ABE8.recColor.fltGreen;
    pfColor[2] = rec3dfxColor22ABE8.recColor.fltBlue;

    if (iLightOn255C7C != 0)
    {
        float fDotProduct = rec3dfxLight255C8C.recDirection.fltX * pfLightNormal[0]
            + rec3dfxLight255C8C.recDirection.fltY * pfLightNormal[1]
            + rec3dfxLight255C8C.recDirection.fltZ * pfLightNormal[2];

        if (fDotProduct < 0.0f)
        {
            fDotProduct = -fDotProduct;
            pfColor[0] = fDotProduct * rec3dfxLight255C8C.recColor.fltRed + pfColor[0];
            pfColor[1] = fDotProduct * rec3dfxLight255C8C.recColor.fltGreen + pfColor[1];
            pfColor[2] = fDotProduct * rec3dfxLight255C8C.recColor.fltBlue + pfColor[2];
        }
    }

    for (int iColorPart = 0; iColorPart < THREEDFX_COLOR_PART_COUNT; iColorPart++)
    {
        if (pfColor[iColorPart] < 0.0f)
        {
            pfColor[iColorPart] = 0.0f;
        }

        if (pfColor[iColorPart] > THREEDFX_MAX_COLOR)
        {
            pfColor[iColorPart] = THREEDFX_MAX_COLOR;
        }
    }
}

// Address: 0x000E1950
void Set3dfxTableValue(int iIndex)
{
    LOG_INCOMPLETE_FUNCTION()

    flt3dfxDrawValue24AA6C = rgflt3dfxCosTable1A7E00[iIndex];
}

// Address: 0x001A82C8
int b3DfxFlag1A82C8 = TRUE;

// Address: 0x00170679
const int rgdwPaletteLuminance170679[PALETTE_LUMINANCE_ENTRY_COUNT] =
{
          0,   19661,   39322,   58983,   78644,   98305,  117966,  137627,
     157288,  176949,  196610,  216271,  235932,  255593,  275254,  294915,
     314576,  334237,  353898,  373559,  393220,  412881,  432542,  452203,
     471864,  491525,  511186,  530847,  550508,  570169,  589830,  609491,
     629152,  648813,  668474,  688135,  707796,  727457,  747118,  766779,
     786440,  806101,  825762,  845423,  865084,  884745,  904406,  924067,
     943728,  963389,  983050, 1002711, 1022372, 1042033, 1061694, 1081355,
    1101016, 1120677, 1140338, 1159999, 1179660, 1199321, 1218982, 1238643,

          0,   38666,   77332,  115998,  154664,  193330,  231996,  270662,
     309328,  347994,  386660,  425326,  463992,  502658,  541324,  579990,
     618656,  657322,  695988,  734654,  773320,  811986,  850652,  889318,
     927984,  966650, 1005316, 1043982, 1082648, 1121314, 1159980, 1198646,
    1237312, 1275978, 1314644, 1353310, 1391976, 1430642, 1469308, 1507974,
    1546640, 1585306, 1623972, 1662638, 1701304, 1739970, 1778636, 1817302,
    1855968, 1894634, 1933300, 1971966, 2010632, 2049298, 2087964, 2126630,
    2165296, 2203962, 2242628, 2281294, 2319960, 2358626, 2397292, 2435958,

          0,    7209,   14418,   21627,   28836,   36045,   43254,   50463,
      57672,   64881,   72090,   79299,   86508,   93717,  100926,  108135,
     115344,  122553,  129762,  136971,  144180,  151389,  158598,  165807,
     173016,  180225,  187434,  194643,  201852,  209061,  216270,  223479,
     230688,  237897,  245106,  252315,  259524,  266733,  273942,  281151,
     288360,  295569,  302778,  309987,  317196,  324405,  331614,  338823,
     346032,  353241,  360450,  367659,  374868,  382077,  389286,  396495,
     403704,  410913,  418122,  425331,  432540,  439749,  446958,  454167,

          0,       0,       0,       0,       0,       0,       0,       0
};

// Address: 0x00170979
PaletteSearchState170979 recPaletteSearch170979;

// Address: 0x003315C8
unsigned char rgbPaletteBuffer3315C8[PALETTE_RGB_SIZE];

// Address: 0x003319C6
PaletteWriteState3319C6 recPaletteWrite3319C6;

// Address: 0x001A84F8
int16_t wPaletteOverflowCount1A84F8;

// Address: 0x003F0672
int PaletteColorLuminance(int iUnused, int iBlue, int iGreen, int iRed)
{
    LOG_INCOMPLETE_FUNCTION()

    (void)iUnused;

    return rgdwPaletteLuminance170679[iRed + PALETTE_LUMINANCE_GREEN_OFFSET]
        + rgdwPaletteLuminance170679[iGreen + PALETTE_LUMINANCE_RED_OFFSET]
        + rgdwPaletteLuminance170679[iBlue + PALETTE_LUMINANCE_BLUE_OFFSET];
}

// Address: 0x003F080E
// Address: 0x003F080E
int FindClosestPaletteColor(int iBlue, int iGreen, int iRed, unsigned char *rgbPalette)
{
    LOG_INCOMPLETE_FUNCTION()

    unsigned char *pColor;
    ByteColor recEntryColor;
    int iColorIndex;
    int iDifference;
    unsigned char bGraySum;

    recPaletteSearch170979.recColor.bRed = (unsigned char)(iRed & PALETTE_COLOR_BITS);
    recPaletteSearch170979.recColor.bGreen = (unsigned char)(iGreen & PALETTE_COLOR_BITS);
    recPaletteSearch170979.recColor.bBlue = (unsigned char)(iBlue & PALETTE_COLOR_BITS);
    recPaletteSearch170979.rgbPalette = rgbPalette;
    recPaletteSearch170979.iBestDifference = PALETTE_SEARCH_NONE_SUM;
    recPaletteSearch170979.iBestIndex = PALETTE_SEARCH_NONE_SUM;

    pColor = rgbPalette + 3;
    iColorIndex = 1;
    do
    {
        recEntryColor.bRed = pColor[0];
        recEntryColor.bGreen = pColor[1];
        recEntryColor.bBlue = pColor[2];
        pColor += 3;

        if (recEntryColor.bRed == recPaletteSearch170979.recColor.bRed
            && recEntryColor.bGreen == recPaletteSearch170979.recColor.bGreen
            && recEntryColor.bBlue == recPaletteSearch170979.recColor.bBlue)
        {
            recPaletteSearch170979.iResult = recEntryColor.bBlue;
            return (int)(uint8_t)recPaletteSearch170979.iResult;
        }

        bGraySum = (unsigned char)(recEntryColor.bRed + recEntryColor.bGreen + recEntryColor.bBlue);
        if (bGraySum != PALETTE_GRAY_SUM)
        {
            iDifference = abs((int)recPaletteSearch170979.recColor.bRed - (int)recEntryColor.bRed)
                + abs((int)recPaletteSearch170979.recColor.bGreen - (int)recEntryColor.bGreen)
                + abs((int)recPaletteSearch170979.recColor.bBlue - (int)recEntryColor.bBlue);
            if (iDifference <= recPaletteSearch170979.iBestDifference)
            {
                recPaletteSearch170979.iBestDifference = iDifference;
                recPaletteSearch170979.iBestIndex = iColorIndex;
            }
        }

        iColorIndex++;
    } while (iColorIndex < recPaletteSearch170979.iColorCount);

    recPaletteSearch170979.iResult = recPaletteSearch170979.iBestIndex;
    return (int)(uint8_t)recPaletteSearch170979.iResult;
}

// Address: 0x003F09FA
// Address: 0x003F09FA
int FindPaletteColor(int iColorCount, int iBlue, int iGreen, int iRed,
    unsigned char *rgbPalette, int iFreeCount)
{
    LOG_INCOMPLETE_FUNCTION()

    unsigned char *pColor;
    ByteColor recEntryColor;
    unsigned char bGraySum;
    int iColorIndex;
    int iDifference;
    int iRedDifference;
    int iGreenDifference;
    int iBlueDifference;

    recPaletteSearch170979.iColorCount = iColorCount;
    recPaletteSearch170979.iFreeCount = iFreeCount;
    recPaletteSearch170979.recColor.bRed = (unsigned char)(iRed & PALETTE_COLOR_BITS);
    recPaletteSearch170979.recColor.bGreen = (unsigned char)(iGreen & PALETTE_COLOR_BITS);
    recPaletteSearch170979.recColor.bBlue = (unsigned char)(iBlue & PALETTE_COLOR_BITS);
    recPaletteSearch170979.rgbPalette = rgbPalette;
    recPaletteSearch170979.iReferenceLuminance = PaletteColorLuminance(iColorCount,
        recPaletteSearch170979.recColor.bBlue, recPaletteSearch170979.recColor.bGreen, recPaletteSearch170979.recColor.bRed);
    recPaletteSearch170979.iBestDifference = PALETTE_SEARCH_NONE_LUMINANCE;
    recPaletteSearch170979.iBestIndex = PALETTE_SEARCH_NONE_LUMINANCE;

    pColor = rgbPalette + 3;
    iColorIndex = 1;
    do
    {
        recEntryColor.bRed = pColor[0];
        recEntryColor.bGreen = pColor[1];
        recEntryColor.bBlue = pColor[2];
        pColor += 3;

        if (recEntryColor.bRed == recPaletteSearch170979.recColor.bRed
            && recEntryColor.bGreen == recPaletteSearch170979.recColor.bGreen
            && recEntryColor.bBlue == recPaletteSearch170979.recColor.bBlue)
        {
            recPaletteSearch170979.iResult = iColorIndex;
            return (int)(uint16_t)recPaletteSearch170979.iResult;
        }

        bGraySum = (unsigned char)(recEntryColor.bRed + recEntryColor.bGreen + recEntryColor.bBlue);
        if (bGraySum != PALETTE_GRAY_SUM)
        {
            iRedDifference = abs((int)recPaletteSearch170979.recColor.bRed - (int)recEntryColor.bRed);
            iGreenDifference = abs((int)recPaletteSearch170979.recColor.bGreen - (int)recEntryColor.bGreen);
            iBlueDifference = abs((int)recPaletteSearch170979.recColor.bBlue - (int)recEntryColor.bBlue);

            if (iRedDifference <= PALETTE_SEARCH_TOLERANCE
                && iGreenDifference <= PALETTE_SEARCH_TOLERANCE
                && iBlueDifference <= PALETTE_SEARCH_TOLERANCE)
            {
                iDifference = abs(PaletteColorLuminance(iBlueDifference, recEntryColor.bBlue, recEntryColor.bGreen,
                    recEntryColor.bRed) - recPaletteSearch170979.iReferenceLuminance);
                if (iDifference <= recPaletteSearch170979.iBestDifference)
                {
                    recPaletteSearch170979.iBestDifference = iDifference;
                    recPaletteSearch170979.iBestIndex = iColorIndex;
                }
            }
        }

        iColorIndex++;
    } while (iColorIndex < recPaletteSearch170979.iColorCount);

    if (recPaletteSearch170979.iBestDifference > PALETTE_SEARCH_MAX_DIFFERENCE
        || recPaletteSearch170979.iBestIndex == PALETTE_SEARCH_NONE_LUMINANCE)
    {
        recPaletteSearch170979.iResult = FindClosestPaletteColor(
            recPaletteSearch170979.recColor.bBlue, recPaletteSearch170979.recColor.bGreen,
            recPaletteSearch170979.recColor.bRed, rgbPalette);
    }
    else
    {
        recPaletteSearch170979.iResult = recPaletteSearch170979.iBestIndex;
    }

    return (int)(uint16_t)recPaletteSearch170979.iResult;
}

// Address: 0x003F068F
// Address: 0x003F068F
int FindOrAddPaletteColor(int iColorCount, int iBlue, int iGreen, int iRed,
    unsigned char *rgbPalette, int iFreeCount)
{
    LOG_INCOMPLETE_FUNCTION()

    unsigned char *pColor;
    ByteColor recEntryColor;
    unsigned char bGraySum;
    int iColorIndex;
    int iDifference;
    int iRedDifference;
    int iGreenDifference;
    int iBlueDifference;

    recPaletteSearch170979.iColorCount = iColorCount;
    recPaletteSearch170979.iFreeCount = iFreeCount;
    recPaletteSearch170979.recColor.bRed = (unsigned char)(iRed & PALETTE_COLOR_BITS);
    recPaletteSearch170979.recColor.bGreen = (unsigned char)(iGreen & PALETTE_COLOR_BITS);
    recPaletteSearch170979.recColor.bBlue = (unsigned char)(iBlue & PALETTE_COLOR_BITS);
    recPaletteSearch170979.rgbPalette = rgbPalette;
    recPaletteSearch170979.iReferenceLuminance = PaletteColorLuminance(iColorCount,
        recPaletteSearch170979.recColor.bBlue, recPaletteSearch170979.recColor.bGreen, recPaletteSearch170979.recColor.bRed);
    recPaletteSearch170979.iBestDifference = PALETTE_SEARCH_NONE_LUMINANCE;
    recPaletteSearch170979.iBestIndex = PALETTE_SEARCH_NONE_LUMINANCE;

    pColor = rgbPalette + 3;
    iColorIndex = 1;
    do
    {
        recEntryColor.bRed = pColor[0];
        recEntryColor.bGreen = pColor[1];
        recEntryColor.bBlue = pColor[2];
        pColor += 3;

        if (recEntryColor.bRed == recPaletteSearch170979.recColor.bRed
            && recEntryColor.bGreen == recPaletteSearch170979.recColor.bGreen
            && recEntryColor.bBlue == recPaletteSearch170979.recColor.bBlue)
        {
            recPaletteSearch170979.iResult = iColorIndex;
            return (int)(uint16_t)recPaletteSearch170979.iResult;
        }

        bGraySum = (unsigned char)(recEntryColor.bRed + recEntryColor.bGreen + recEntryColor.bBlue);
        if (bGraySum != PALETTE_GRAY_SUM)
        {
            iRedDifference = abs((int)recPaletteSearch170979.recColor.bRed - (int)recEntryColor.bRed);
            iGreenDifference = abs((int)recPaletteSearch170979.recColor.bGreen - (int)recEntryColor.bGreen);
            iBlueDifference = abs((int)recPaletteSearch170979.recColor.bBlue - (int)recEntryColor.bBlue);

            if (iRedDifference <= PALETTE_SEARCH_TOLERANCE
                && iGreenDifference <= PALETTE_SEARCH_TOLERANCE
                && iBlueDifference <= PALETTE_SEARCH_TOLERANCE)
            {
                iDifference = abs(PaletteColorLuminance(iBlueDifference, recEntryColor.bBlue, recEntryColor.bGreen,
                    recEntryColor.bRed) - recPaletteSearch170979.iReferenceLuminance);
                if (iDifference <= recPaletteSearch170979.iBestDifference)
                {
                    recPaletteSearch170979.iBestDifference = iDifference;
                    recPaletteSearch170979.iBestIndex = iColorIndex;
                }
            }
        }

        iColorIndex++;
    } while (iColorIndex < recPaletteSearch170979.iColorCount);

    if (recPaletteSearch170979.iBestDifference > PALETTE_SEARCH_MAX_DIFFERENCE
        || recPaletteSearch170979.iBestIndex == PALETTE_SEARCH_NONE_LUMINANCE)
    {
        if (recPaletteSearch170979.iFreeCount > 0)
        {
            pColor = rgbPalette + iColorCount * 3;
            pColor[0] = recPaletteSearch170979.recColor.bRed;
            pColor[1] = recPaletteSearch170979.recColor.bGreen;
            pColor[2] = recPaletteSearch170979.recColor.bBlue;
            recPaletteSearch170979.iResult = iColorCount | PALETTE_ADDED_COLOR_FLAG;
        }
        else
        {
            recPaletteSearch170979.iResult = FindClosestPaletteColor(
                recPaletteSearch170979.recColor.bBlue, recPaletteSearch170979.recColor.bGreen,
                recPaletteSearch170979.recColor.bRed, rgbPalette);
        }
    }
    else
    {
        recPaletteSearch170979.iResult = recPaletteSearch170979.iBestIndex;
    }

    return (int)(uint16_t)recPaletteSearch170979.iResult;
}

// Address: 0x000EB640
int InitPaletteColors(unsigned char *rgbPaletteBuffer)
{
    LOG_INCOMPLETE_FUNCTION()

    int iByte;

    if (rgbPaletteBuffer != NULL)
    {
        pvVideoPointer1A84FC = rgbPaletteBuffer;
    }
    else
    {
        pvVideoPointer1A84FC = rgbPaletteBuffer3315C8;
    }

    for (iByte = 3; iByte < PALETTE_RGB_SIZE; iByte++)
    {
        ((unsigned char *)pvVideoPointer1A84FC)[iByte] = PALETTE_COLOR_BITS;
    }

    recPaletteWrite3319C6.wFreeCount = PALETTE_FREE_COUNT;
    recPaletteWrite3319C6.wWriteOffset = PALETTE_WRITE_START;
    wPaletteOverflowCount1A84F8 = 0;

    return iByte;
}

// Address: 0x000EB694
// Address: 0x000EB694
int AddPaletteColor(int iRed, int iGreen, int iBlue)
{
    LOG_INCOMPLETE_FUNCTION()

    ByteColor recColor;
    recColor.bRed = (unsigned char)(iRed & PALETTE_COLOR_BITS);
    recColor.bGreen = (unsigned char)(iGreen & PALETTE_COLOR_BITS);
    recColor.bBlue = (unsigned char)(iBlue & PALETTE_COLOR_BITS);
    unsigned char *pColor;

    if (recColor.bBlue + recColor.bRed + recColor.bGreen != PALETTE_GRAY_SUM)
    {
        if (recPaletteWrite3319C6.wFreeCount > 0)
        {
            pColor = (unsigned char *)pvVideoPointer1A84FC + recPaletteWrite3319C6.wWriteOffset;
            pColor[0] = recColor.bRed;
            pColor[1] = recColor.bGreen;
            pColor[2] = recColor.bBlue;
            recPaletteWrite3319C6.wFreeCount--;
            recPaletteWrite3319C6.wWriteOffset += 3;
        }
        else
        {
            wPaletteOverflowCount1A84F8++;
        }
    }

    return (int)recColor.bRed;
}

// Address: 0x000EB728
// Address: 0x000EB728
void AddPaletteColorsUnchecked(unsigned char *rgbColors, int16_t wColorCount)
{
    LOG_INCOMPLETE_FUNCTION()

    unsigned char *pColor = (unsigned char *)pvVideoPointer1A84FC + recPaletteWrite3319C6.wWriteOffset;
    ByteColor recColor;
    int iColor;

    for (iColor = 0; iColor < wColorCount; iColor++)
    {
        recColor.bRed = (unsigned char)(rgbColors[0] & PALETTE_COLOR_BITS);
        recColor.bGreen = (unsigned char)(rgbColors[1] & PALETTE_COLOR_BITS);
        recColor.bBlue = (unsigned char)(rgbColors[2] & PALETTE_COLOR_BITS);
        rgbColors += 3;

        if (recPaletteWrite3319C6.wFreeCount > 0)
        {
            if (recColor.bRed + recColor.bGreen + recColor.bBlue != PALETTE_GRAY_SUM)
            {
                pColor[0] = recColor.bRed;
                pColor[1] = recColor.bGreen;
                pColor[2] = recColor.bBlue;
                pColor += 3;
                recPaletteWrite3319C6.wFreeCount--;
                recPaletteWrite3319C6.wWriteOffset += 3;
            }
        }
        else
        {
            wPaletteOverflowCount1A84F8++;
        }
    }
}

// Address: 0x000EB8BC
int IsPaletteColorPresent(int iRed, int iGreen, int iBlue)
{
    LOG_INCOMPLETE_FUNCTION()

    unsigned char *pColor = (unsigned char *)pvVideoPointer1A84FC;
    int iOffset;

    for (iOffset = 0; iOffset < recPaletteWrite3319C6.wWriteOffset; iOffset += 3)
    {
        if (pColor[iOffset] == (unsigned char)iRed
            && pColor[iOffset + 1] == (unsigned char)iGreen
            && pColor[iOffset + 2] == (unsigned char)iBlue)
        {
            return TRUE;
        }
    }

    return FALSE;
}

// Address: 0x000EB7D0
int AddPaletteColors(unsigned char *rgbColors, int iColorCount)
{
    LOG_INCOMPLETE_FUNCTION()

    ByteColor recColor;
    unsigned char *pColor;
    int iColor;

    pColor = (unsigned char *)pvVideoPointer1A84FC + recPaletteWrite3319C6.wWriteOffset;

    for (iColor = 0; iColor < iColorCount; iColor++)
    {
        recColor.bRed = (unsigned char)(rgbColors[0] & PALETTE_COLOR_BITS);
        recColor.bGreen = (unsigned char)(rgbColors[1] & PALETTE_COLOR_BITS);
        recColor.bBlue = (unsigned char)(rgbColors[2] & PALETTE_COLOR_BITS);
        rgbColors += 3;

        if (recColor.bGreen + recColor.bRed + recColor.bBlue == PALETTE_GRAY_SUM)
        {
            continue;
        }

        if (IsPaletteColorPresent(recColor.bRed, recColor.bGreen, recColor.bBlue) != FALSE)
        {
            continue;
        }

        if (recPaletteWrite3319C6.wFreeCount > 0)
        {
            pColor[0] = recColor.bRed;
            pColor[1] = recColor.bGreen;
            pColor[2] = recColor.bBlue;
            pColor += 3;
            recPaletteWrite3319C6.wFreeCount--;
            recPaletteWrite3319C6.wWriteOffset += 3;
        }
        else
        {
            wPaletteOverflowCount1A84F8++;
        }
    }

    return iColorCount;
}

// Address: 0x000EBED8
int FindTextColor(int iRed, int iGreen, int iBlue)
{
    LOG_INCOMPLETE_FUNCTION()

    return FindPaletteColor(recPaletteWrite3319C6.wWriteOffset / 3, iBlue, iGreen, iRed,
        (unsigned char *)pvVideoPointer1A84FC, recPaletteWrite3319C6.wFreeCount);
}

// Address: 0x002C2208
float rgflt3dfxCameraMatrix2C2208[9];

// Address: 0x002CA268
ThreedfxCameraPosition2CA268 rec3dfxCameraPosition2CA268;

// Address: 0x002C21EC
int i3dfxCameraAngleX2C21EC;

// Address: 0x002CA274
int i3dfxCameraAngleY2CA274;

// Address: 0x002CA264
int i3dfxCameraAngleZ2CA264;

// Address: 0x0024AA38
struct AnimationRecord *pv3dfxPickedRecord24AA38;

// Address: 0x0024AA3C
int dw3dfxUnsortedQueueCount24AA3C;

// Address: 0x00255CD4
int dw3dfxTableEntryCount255CD4;

ThreedfxSceneLight24AC7C rgrec3dfxSceneLight24AC7C[THREEDFX_LIGHT_CAPACITY];
int dw3dfxLightCount24AC78;
int dw3dfxLightCountInRange24AA74;
int rg3dfxLightIndexList24AA78[THREEDFX_LIGHT_CAPACITY];
int dw3dfxPushedLightCount2BF9D8;

// Address: 0x000E09E0
int BuildCameraMatrix(int iAngleX, int iAngleY, int iAngleZ, float *rgMatrix)
{
    LOG_INCOMPLETE_FUNCTION()

    int iAngleXMasked = iAngleX & 0x7FF;
    int iAngleYMasked = iAngleY & 0x7FF;
    int iAngleZMasked = iAngleZ & 0x7FF;
    float fltSinX = rgflt3dfxAngleTable2BF9E4[iAngleXMasked];
    float fltCosX = rgflt3dfxCosTable1A7E00[iAngleXMasked];
    float fltSinY = rgflt3dfxAngleTable2BF9E4[iAngleYMasked];
    float fltCosY = rgflt3dfxCosTable1A7E00[iAngleYMasked];
    float fltSinZ = rgflt3dfxAngleTable2BF9E4[iAngleZMasked];
    float fltCosZ = rgflt3dfxCosTable1A7E00[iAngleZMasked];
    float fltSinXCosY = fltSinX * fltCosY;
    float fltSinYCosZ = fltSinY * fltCosZ;
    float fltSinZSinY = fltSinZ * fltSinY;

    rgMatrix[1] = -fltSinZ * fltCosX;
    rgMatrix[4] = fltCosZ * fltCosX;
    rgMatrix[6] = fltCosX * fltSinY;
    rgMatrix[7] = fltSinX;
    rgMatrix[8] = fltCosX * fltCosY;
    rgMatrix[2] = fltSinZ * fltSinXCosY - fltSinYCosZ;
    rgMatrix[5] = -fltSinZSinY - fltCosZ * fltSinXCosY;
    rgMatrix[0] = fltCosZ * fltCosY + fltSinX * fltSinZSinY;
    rgMatrix[3] = fltSinZ * fltCosY - fltSinX * fltSinYCosZ;

    return *(int *)&fltSinX;
}

// Address: 0x000DFDA4
void ClearRenderCounters(void)
{
    LOG_INCOMPLETE_FUNCTION()

    dw3dfxPushedLightCount2BF9D8 = 0;
    dw3dfxLightCount24AC78 = 0;
}

// Address: 0x000DFDB8
int PushSceneLight(float fX, float fY, float fZ, float fRed, float fGreen, float fBlue, float fRadius)
{
    LOG_INCOMPLETE_FUNCTION()

    int iLightIndex = dw3dfxLightCount24AC78;
    ThreedfxSceneLight24AC7C *pLight = &rgrec3dfxSceneLight24AC7C[iLightIndex];
    float fRadiusSquared = fRadius * fRadius;

    pLight->recWorld.fltX = fX;
    pLight->recWorld.fltY = fY;
    pLight->recWorld.fltZ = fZ;
    pLight->recColor.fltRed = fRed;
    pLight->recColor.fltGreen = fGreen;
    pLight->recColor.fltBlue = fBlue;
    pLight->fReachRadiusSquared24 = fRadiusSquared;
    pLight->fAttenScale28 = (fRadius + fRadius * 2.0f + fRadiusSquared) * 0.00390625f;
    ++dw3dfxLightCount24AC78;
    dw3dfxPushedLightCount2BF9D8 = dw3dfxLightCount24AC78;

    return iLightIndex * 11;
}

// Address: 0x000E00A0
int CalculateFadeColor(float fFade, int iColor)
{
    LOG_INCOMPLETE_FUNCTION()

    int iDrawColor = iColor;

    dw3dfxOverrideColorFlag255CB0 = FALSE;

    if (iColor < 0)
    {
        dw3dfxOverrideColorFlag255CB0 = TRUE;
        rec3dfxOverrideColor255C80.fltRed = (float)((iColor & 0x00FF0000) >> 16);
        rec3dfxOverrideColor255C80.fltGreen = (float)((iColor & 0x0000FF00) >> 8);
        rec3dfxOverrideColor255C80.fltBlue = (float)(unsigned char)iColor;
        iDrawColor = (unsigned char)iColor;
    }

    rec3dfxFadeColor22ABF4.fltRed = rec3dfxColor22ABE8.recColor.fltRed + fFade;
    rec3dfxFadeColor22ABF4.fltGreen = rec3dfxColor22ABE8.recColor.fltGreen + fFade;
    rec3dfxFadeColor22ABF4.fltBlue = rec3dfxColor22ABE8.recColor.fltBlue + fFade;

    return iDrawColor;
}

// Address: 0x000DFF0C
void PrepareAnimationLights(struct AnimationRecord *pvRecord)
{
    LOG_INCOMPLETE_FUNCTION()

    dw3dfxLightCountInRange24AA74 = 0;

    if (iLightOn255C7C != 0)
    {
        rec3dfxLightDirection255CA4.fltX = rec3dfxLight255C8C.recDirection.fltX * pvRecord->rgfltMatrix2C[0]
            + rec3dfxLight255C8C.recDirection.fltY * pvRecord->rgfltMatrix2C[3]
            + rec3dfxLight255C8C.recDirection.fltZ * pvRecord->rgfltMatrix2C[6];
        rec3dfxLightDirection255CA4.fltY = rec3dfxLight255C8C.recDirection.fltX * pvRecord->rgfltMatrix2C[1]
            + rec3dfxLight255C8C.recDirection.fltY * pvRecord->rgfltMatrix2C[4]
            + rec3dfxLight255C8C.recDirection.fltZ * pvRecord->rgfltMatrix2C[7];
        rec3dfxLightDirection255CA4.fltZ = rec3dfxLight255C8C.recDirection.fltX * pvRecord->rgfltMatrix2C[2]
            + rec3dfxLight255C8C.recDirection.fltY * pvRecord->rgfltMatrix2C[5]
            + rec3dfxLight255C8C.recDirection.fltZ * pvRecord->rgfltMatrix2C[8];
    }

    float fRadiusSquared = pvRecord->pvSubBlock->fRadius * pvRecord->pvSubBlock->fRadius;

    for (int iLight = 0; iLight < dw3dfxLightCount24AC78; ++iLight)
    {
        ThreedfxSceneLight24AC7C *pLight = &rgrec3dfxSceneLight24AC7C[iLight];
        FloatPoint recLightDelta;
        recLightDelta.fltX = pLight->recWorld.fltX - pvRecord->recPosition.fltX;
        recLightDelta.fltY = pLight->recWorld.fltY - pvRecord->recPosition.fltY;
        recLightDelta.fltZ = pLight->recWorld.fltZ - pvRecord->recPosition.fltZ;

        if (recLightDelta.fltX * recLightDelta.fltX + recLightDelta.fltY * recLightDelta.fltY + recLightDelta.fltZ * recLightDelta.fltZ - fRadiusSquared <= pLight->fReachRadiusSquared24)
        {
            rg3dfxLightIndexList24AA78[dw3dfxLightCountInRange24AA74] = iLight;

            pLight->recObject.fltX = recLightDelta.fltX * pvRecord->rgfltMatrix2C[0]
                + recLightDelta.fltY * pvRecord->rgfltMatrix2C[3]
                + recLightDelta.fltZ * pvRecord->rgfltMatrix2C[6];
            pLight->recObject.fltY = recLightDelta.fltX * pvRecord->rgfltMatrix2C[1]
                + recLightDelta.fltY * pvRecord->rgfltMatrix2C[4]
                + recLightDelta.fltZ * pvRecord->rgfltMatrix2C[7];
            pLight->recObject.fltZ = recLightDelta.fltX * pvRecord->rgfltMatrix2C[2]
                + recLightDelta.fltY * pvRecord->rgfltMatrix2C[5]
                + recLightDelta.fltZ * pvRecord->rgfltMatrix2C[8];
            ++dw3dfxLightCountInRange24AA74;
        }
    }
}

// Address: 0x000E06C0
int PlaneLightingFill(struct AnimationRecord *pvRecord)
{
    LOG_INCOMPLETE_FUNCTION()

    ResourceSubBlock *pvSubBlock;
    ResourceTextureRecord *pvTextureRecord;
    ResourceFrameRecord *pvFrameRecord;
    ResourceUvTriple **pvNormalSourceList;
    int *pvPackedColorList;
    FloatColor recColor;
    int iTextureEntry;
    int iCorner;
    int iColorIndex;

    if (pvRecord == NULL)
    {
        return FALSE;
    }

    if (pvRecord->pvPackedColorList != NULL)
    {
        pvPackedColorList = pvRecord->pvPackedColorList;
        pvRecord->pvPackedColorList = NULL;
    }
    else
    {
        pvPackedColorList = (int *)pfnAllocateMemory1A7DCC(4 * pvRecord->pvSubBlock->iFrameRecordCount);

        if (pvPackedColorList == NULL)
        {
            return FALSE;
        }
    }

    pvSubBlock = pvRecord->pvSubBlock;
    pvRecord->pvPositionList = pvSubBlock->pvBlockList->pvVertices;
    pvRecord->pvNormalList = pvSubBlock->pvBlockList->pvNormals;
    pvRecord->pvNormalSourceList = pvSubBlock->pvUvSlotList;

    pvTextureRecord = pvSubBlock->pvTextureRecordList;
    pvNormalSourceList = pvRecord->pvNormalSourceList;

    PrepareAnimationLights(pvRecord);

    iColorIndex = 0;

    for (iTextureEntry = 0; iTextureEntry < pvSubBlock->iTextureRecordCount; ++iTextureEntry)
    {
        CalculateFadeColor((float)pvTextureRecord->bFadeAmount, (int)pvTextureRecord->dwTextureRecord);

        pvFrameRecord = (ResourceFrameRecord *)((char *)pvTextureRecord + TEXTURE_RECORD_HEADER_SIZE);

        for (iCorner = 0; iCorner < pvTextureRecord->bFrameCount; ++iCorner)
        {
            CalculateRecordColor(&recColor,
                (FloatPoint *)&pvRecord->pvPositionList[pvFrameRecord->dwVertexIndex],
                (FloatPoint *)*pvNormalSourceList++);

            pvPackedColorList[iColorIndex] = ((int)recColor.fltRed << 16)
                | ((int)recColor.fltGreen << 8)
                | (int)recColor.fltBlue;
            ++iColorIndex;

            pvFrameRecord = (ResourceFrameRecord *)((char *)pvFrameRecord + sizeof(ResourceFrameRecord));
        }

        pvTextureRecord = (ResourceTextureRecord *)((char *)pvTextureRecord + TEXTURE_RECORD_HEADER_SIZE
                                                   + sizeof(ResourceFrameRecord) * pvTextureRecord->bFrameCount);
    }

    pvRecord->pvPackedColorList = pvPackedColorList;
    return TRUE;
}

// Address: 0x000E0150
void CalculateRecordColor(FloatColor *pColor, FloatPoint *pPosition, FloatPoint *pNormal)
{
    LOG_INCOMPLETE_FUNCTION()

    if (pvPaletteColorSource1A7DF8 != NULL)
    {
        int dwPackedColor = pvPaletteColorSource1A7DF8[dwPaletteColorIndex1A7DFC];

        pColor->fltRed = (float)((dwPackedColor >> 16) & 0xFF);
        pColor->fltGreen = (float)((dwPackedColor >> 8) & 0xFF);
        pColor->fltBlue = (float)(dwPackedColor & 0xFF);
        ++dwPaletteColorIndex1A7DFC;
    }
    else
    {
        pColor->fltRed = rec3dfxFadeColor22ABF4.fltRed;
        pColor->fltGreen = rec3dfxFadeColor22ABF4.fltGreen;
        pColor->fltBlue = rec3dfxFadeColor22ABF4.fltBlue;
    }

    if (iLightOn255C7C != 0)
    {
        if (pvPaletteColorSource1A7DF8 == NULL)
        {
            float fLightDot = rec3dfxLightDirection255CA4.fltX * pNormal->fltX
                + rec3dfxLightDirection255CA4.fltY * pNormal->fltY
                + rec3dfxLightDirection255CA4.fltZ * pNormal->fltZ;

            if (fLightDot < 0.0f)
            {
                float fLightSpill = -fLightDot;
                pColor->fltRed = rec3dfxLight255C8C.recColor.fltRed * fLightSpill + pColor->fltRed;
                pColor->fltGreen = rec3dfxLight255C8C.recColor.fltGreen * fLightSpill + pColor->fltGreen;
                pColor->fltBlue = rec3dfxLight255C8C.recColor.fltBlue * fLightSpill + pColor->fltBlue;
            }
        }
    }

    for (int iLight = 0; iLight < dw3dfxLightCountInRange24AA74; ++iLight)
    {
        ThreedfxSceneLight24AC7C *pLight = &rgrec3dfxSceneLight24AC7C[rg3dfxLightIndexList24AA78[iLight]];
        FloatPoint recDelta;
        recDelta.fltX = pPosition->fltX - pLight->recObject.fltX;
        recDelta.fltY = pPosition->fltY - pLight->recObject.fltY;
        recDelta.fltZ = pPosition->fltZ - pLight->recObject.fltZ;
        float fDistanceSquared = recDelta.fltX * recDelta.fltX + recDelta.fltY * recDelta.fltY + recDelta.fltZ * recDelta.fltZ;
        float fInvDistance = ReciprocalSqrt(fDistanceSquared);
        FloatPoint recScaledDelta;
        recScaledDelta.fltX = recDelta.fltX * fInvDistance;
        recScaledDelta.fltY = recDelta.fltY * fInvDistance;
        recScaledDelta.fltZ = recDelta.fltZ * fInvDistance;
        float fNormalDot = recScaledDelta.fltX * pNormal->fltX + recScaledDelta.fltY * pNormal->fltY + recScaledDelta.fltZ * pNormal->fltZ;

        if (fNormalDot < 0.0f)
        {
            int dwDistanceBits = FloatBits(fDistanceSquared);
            int dwExponent = (dwDistanceBits >> 23) - 127;
            int dwMantissa = dwDistanceBits & THREEDFX_SQRT_MANTISSA_MASK;

            if ((dwExponent & 1) != 0)
            {
                dwMantissa |= 0x800000;
            }

            short wSqrtExponent = (short)dwExponent;
            float fDistance = FloatFromBits((((wSqrtExponent >> 1) + 127) << 23)
                | rgdw3dfxSqrtTable246000[dwMantissa >> 16]);
            float fAtten = pLight->fAttenScale28 / (fDistance * 2.0f + fDistanceSquared + fDistance);

            if (fAtten >= 0.0f)
            {
                float fLightSpill = -fNormalDot * fAtten;
                pColor->fltRed = pLight->recColor.fltRed * fLightSpill + pColor->fltRed;
                pColor->fltGreen = pLight->recColor.fltGreen * fLightSpill + pColor->fltGreen;
                pColor->fltBlue = pLight->recColor.fltBlue * fLightSpill + pColor->fltBlue;
            }
        }
    }

    if (pColor->fltRed >= 0.0)
    {
        if (pColor->fltRed > 255.0)
        {
            pColor->fltRed = 255.0f;
        }
    }
    else
    {
        pColor->fltRed = 0.0f;
    }

    if (pColor->fltGreen >= 0.0)
    {
        if (pColor->fltGreen > 255.0)
        {
            pColor->fltGreen = 255.0f;
        }
    }
    else
    {
        pColor->fltGreen = 0.0f;
    }

    if (pColor->fltBlue >= 0.0)
    {
        if (pColor->fltBlue > 255.0)
        {
            pColor->fltBlue = 255.0f;
        }
    }
    else
    {
        pColor->fltBlue = 0.0f;
    }

    if (dw3dfxOverrideColorFlag255CB0 != 0)
    {
        if (pvPaletteColorSource1A7DF8 == NULL)
        {
            pColor->fltRed = pColor->fltRed * rec3dfxOverrideColor255C80.fltRed * 0.00390625f;
            pColor->fltGreen = pColor->fltGreen * rec3dfxOverrideColor255C80.fltGreen * 0.00390625f;
            pColor->fltBlue = pColor->fltBlue * rec3dfxOverrideColor255C80.fltBlue * 0.00390625f;
        }
    }
}

// Address: 0x000B7EA1
// Address: 0x000B7EA1
int FlushRenderBuffer(int iFlags)
{
    LOG_INCOMPLETE_FUNCTION()

    (void)iFlags;

    FlushDrawQueue(1);
    return 0;
}

// Address: 0x000B8954
// Address: 0x000B8954
int ClearScreenWithColor(int iColor)
{
    LOG_INCOMPLETE_FUNCTION()

    int iSavedColor;

    iSavedColor = i3dfxClearColor1A7DD4;
    i3dfxClearColor1A7DD4 = iColor;
    Clear3dfxScreen();
    i3dfxClearColor1A7DD4 = iSavedColor;

    return iSavedColor;
}

// Address: 0x000E3E54
// Address: 0x000E3E54
void FlushDrawQueue(int iFlags)
{
    LOG_INCOMPLETE_FUNCTION()

    AnimationRecord *pvRecord;
    AnimationRecord *pswapRecord;
    ResourceSubBlock *pvSubBlock;
    ResourceTextureRecord *pvTextureRecord;
    ResourceFrameRecord *pvFrameRecord;
    ResourceVertex *pvVertex;
    ResourceNormal *pvNormal;
    ResourceUvTriple **pvNormalSourceList;
    FloatPoint recswapPosition;
    FloatPoint recEyeDelta;
    float rgfltPlaneMatrix[9];
    float *pQueuePosition;
    float fAlpha;
    FloatPoint recDelta;
    float fPlaneTest;
    int iQueueEntry;
    int iTailEntry;
    int iScanEntry;
    int iSortedCount;
    int iRecordFlags;
    int iFrame;
    int iChromakeyMode;
    int iCount;
    int iTextureEntry;
    int iPaletteOffset;

    if (iTextureState1A813C != 0 && dw3dfxUnsortedQueueCount24AA3C != 0)
    {
        iTailEntry = dw3dfxDrawQueueCount2C2250 - 1;
        iSortedCount = iTailEntry - dw3dfxUnsortedQueueCount24AA3C;

        while (iTailEntry != 0 && IsAnimationRecordUnsorted(rg3dfxDrawQueue2C2254[iTailEntry]) != 0)
        {
            --iTailEntry;
        }

        for (iQueueEntry = 0; iQueueEntry < iSortedCount; ++iQueueEntry)
        {
            if (IsAnimationRecordUnsorted(rg3dfxDrawQueue2C2254[iQueueEntry]) != 0)
            {
                recswapPosition = rgrec3dfxDrawQueuePosition2C4254[iQueueEntry];
                pswapRecord = rg3dfxDrawQueue2C2254[iQueueEntry];
                rg3dfxDrawQueue2C2254[iQueueEntry] = rg3dfxDrawQueue2C2254[iTailEntry];
                rgrec3dfxDrawQueuePosition2C4254[iQueueEntry] = rgrec3dfxDrawQueuePosition2C4254[iTailEntry];
                rg3dfxDrawQueue2C2254[iTailEntry] = pswapRecord;
                rgrec3dfxDrawQueuePosition2C4254[iTailEntry] = recswapPosition;

                if (--iTailEntry != 0)
                {
                    iScanEntry = iTailEntry;
                    while (iScanEntry != 0 && IsAnimationRecordUnsorted(rg3dfxDrawQueue2C2254[iScanEntry]) != 0)
                    {
                        --iScanEntry;
                        --iTailEntry;
                    }
                }
            }
        }
    }

    for (iQueueEntry = 0; iQueueEntry < dw3dfxDrawQueueCount2C2250; ++iQueueEntry)
    {
        pvRecord = rg3dfxDrawQueue2C2254[iQueueEntry];
        pvSubBlock = pvRecord->pvSubBlock;
        pvTextureRecord = pvSubBlock->pvTextureRecordList;
        pvNormal = pvRecord->pvNormalList;
        pvNormalSourceList = pvRecord->pvNormalSourceList;
        pQueuePosition = (float *)&rgrec3dfxDrawQueuePosition2C4254[iQueueEntry];
        iRecordFlags = pvRecord->iFlags;

        ++dw3dfxDrawnTextureCount2CA260;
        dw3dfxRenderCounter2C2204 += pvSubBlock->iTextureRecordCount;
        dw3dfxRenderCounter2CA254 += pvSubBlock->iFrameRecordCount;

        iFrame = -1;
        if ((iRecordFlags & ANIMATION_FLAG_ANIMATION_FRAME) != 0)
        {
            iFrame = pvRecord->iAnimationFrame78;
        }

        if ((iRecordFlags & ANIMATION_FLAG_POINT_SAMPLED_FILTER) != 0)
        {
            grTexFilterMode(GR_TMU0, GR_TEXTUREFILTER_POINT_SAMPLED, GR_TEXTUREFILTER_POINT_SAMPLED);
        }
        else
        {
            grTexFilterMode(GR_TMU0, GR_TEXTUREFILTER_BILINEAR, GR_TEXTUREFILTER_BILINEAR);
        }

        iChromakeyMode = (iRecordFlags & ANIMATION_FLAG_CHROMAKEY) != 0;

        if ((iRecordFlags & ANIMATION_FLAG_CONSTANT_COLOR) != 0)
        {
            guAlphaSource(GR_ALPHASOURCE_TEXTURE_ALPHA);
            grAlphaBlendFunction(GR_BLEND_SRC_ALPHA, GR_BLEND_ONE_MINUS_SRC_ALPHA, GR_BLEND_ONE, GR_BLEND_ZERO);
            grChromakeyMode(GR_CHROMAKEY_DISABLE);
            guColorCombineFunction(GR_COLORCOMBINE_CCRGB);
            grConstantColorValue(pvRecord->iConstantColor84);
        }
        else
        {
            fAlpha = pvRecord->fltFrameRate;
            guAlphaSource(GR_ALPHASOURCE_CC_ALPHA);
            grConstantColorValue(i3dfxClearColor1A7DD4 | ((int)fAlpha << 24));

            if (fAlpha < 254.0f)
            {
                grAlphaBlendFunction(GR_BLEND_SRC_ALPHA, GR_BLEND_ONE_MINUS_SRC_ALPHA, GR_BLEND_ONE, GR_BLEND_ZERO);
            }
            else
            {
                grAlphaBlendFunction(GR_BLEND_ONE, GR_BLEND_ZERO, GR_BLEND_ONE, GR_BLEND_ZERO);
            }
        }

        if (pvRecord->iVisibilityResult80 != 0)
        {
            pv3dfxPlaneBuilder24AA48 = BuildClippedPlaneRecords;
        }
        else
        {
            pv3dfxPlaneBuilder24AA48 = BuildPlaneRecords;
        }

        grDepthMask((iRecordFlags & ANIMATION_FLAG_NO_DEPTH_WRITE) != 0 ? FALSE : TRUE);
        grDepthBufferFunction((iRecordFlags & ANIMATION_FLAG_DEPTH_ALWAYS) != 0 ? GR_CMP_ALWAYS : GR_CMP_LESS);

        rgfltPlaneMatrix[0] = rgflt3dfxScreenMatrix2C222C[0] * pvRecord->rgfltMatrix2C[0]
            + rgflt3dfxScreenMatrix2C222C[1] * pvRecord->rgfltMatrix2C[3]
            + rgflt3dfxScreenMatrix2C222C[2] * pvRecord->rgfltMatrix2C[6];
        rgfltPlaneMatrix[1] = rgflt3dfxScreenMatrix2C222C[0] * pvRecord->rgfltMatrix2C[1]
            + rgflt3dfxScreenMatrix2C222C[1] * pvRecord->rgfltMatrix2C[4]
            + rgflt3dfxScreenMatrix2C222C[2] * pvRecord->rgfltMatrix2C[7];
        rgfltPlaneMatrix[2] = rgflt3dfxScreenMatrix2C222C[0] * pvRecord->rgfltMatrix2C[2]
            + rgflt3dfxScreenMatrix2C222C[1] * pvRecord->rgfltMatrix2C[5]
            + rgflt3dfxScreenMatrix2C222C[2] * pvRecord->rgfltMatrix2C[8];
        rgfltPlaneMatrix[3] = rgflt3dfxScreenMatrix2C222C[3] * pvRecord->rgfltMatrix2C[0]
            + rgflt3dfxScreenMatrix2C222C[4] * pvRecord->rgfltMatrix2C[3]
            + rgflt3dfxScreenMatrix2C222C[5] * pvRecord->rgfltMatrix2C[6];
        rgfltPlaneMatrix[4] = rgflt3dfxScreenMatrix2C222C[3] * pvRecord->rgfltMatrix2C[1]
            + rgflt3dfxScreenMatrix2C222C[4] * pvRecord->rgfltMatrix2C[4]
            + rgflt3dfxScreenMatrix2C222C[5] * pvRecord->rgfltMatrix2C[7];
        rgfltPlaneMatrix[5] = rgflt3dfxScreenMatrix2C222C[3] * pvRecord->rgfltMatrix2C[2]
            + rgflt3dfxScreenMatrix2C222C[4] * pvRecord->rgfltMatrix2C[5]
            + rgflt3dfxScreenMatrix2C222C[5] * pvRecord->rgfltMatrix2C[8];
        rgfltPlaneMatrix[6] = rgflt3dfxScreenMatrix2C222C[6] * pvRecord->rgfltMatrix2C[0]
            + rgflt3dfxScreenMatrix2C222C[7] * pvRecord->rgfltMatrix2C[3]
            + rgflt3dfxScreenMatrix2C222C[8] * pvRecord->rgfltMatrix2C[6];
        rgfltPlaneMatrix[7] = rgflt3dfxScreenMatrix2C222C[6] * pvRecord->rgfltMatrix2C[1]
            + rgflt3dfxScreenMatrix2C222C[7] * pvRecord->rgfltMatrix2C[4]
            + rgflt3dfxScreenMatrix2C222C[8] * pvRecord->rgfltMatrix2C[7];
        rgfltPlaneMatrix[8] = rgflt3dfxScreenMatrix2C222C[6] * pvRecord->rgfltMatrix2C[2]
            + rgflt3dfxScreenMatrix2C222C[7] * pvRecord->rgfltMatrix2C[5]
            + rgflt3dfxScreenMatrix2C222C[8] * pvRecord->rgfltMatrix2C[8];

        recDelta.fltX = rec3dfxCameraPosition2CA268.recPosition.fltX - pvRecord->recPosition.fltX;
        recDelta.fltY = rec3dfxCameraPosition2CA268.recPosition.fltY - pvRecord->recPosition.fltY;
        recDelta.fltZ = rec3dfxCameraPosition2CA268.recPosition.fltZ - pvRecord->recPosition.fltZ;
        recEyeDelta.fltX = (*pvRecord->pMatrix)[0] * recDelta.fltX + (*pvRecord->pMatrix)[3] * recDelta.fltY + (*pvRecord->pMatrix)[6] * recDelta.fltZ;
        recEyeDelta.fltY = (*pvRecord->pMatrix)[1] * recDelta.fltX + (*pvRecord->pMatrix)[4] * recDelta.fltY + (*pvRecord->pMatrix)[7] * recDelta.fltZ;
        recEyeDelta.fltZ = (*pvRecord->pMatrix)[2] * recDelta.fltX + (*pvRecord->pMatrix)[5] * recDelta.fltY + (*pvRecord->pMatrix)[8] * recDelta.fltZ;

        if ((iRecordFlags & ANIMATION_FLAG_ANIMATION_FRAME) != 0)
        {
            dwPaletteColorIndex1A7DFC = 0;
            pvPaletteColorSource1A7DF8 = NULL;

            if ((iRecordFlags & ANIMATION_FLAG_CONSTANT_COLOR) != 0)
            {
                rec3dfxLightDirection255CA4.fltX = 0.0f;
                rec3dfxLightDirection255CA4.fltY = 0.0f;
                rec3dfxLightDirection255CA4.fltZ = 0.0f;
                dw3dfxLightCountInRange24AA74 = 0;
            }
            else
            {
                guColorCombineFunction(GR_COLORCOMBINE_TEXTURE_TIMES_ITRGB);
                PrepareAnimationLights(pvRecord);
                CalculateFadeColor((float)pvTextureRecord->bFadeAmount, (int)pvTextureRecord->dwTextureRecord);
            }

            iCount = pv3dfxPlaneBuilder24AA48(pvRecord->pvNormalSourceList, pvRecord->pvPositionList, pvTextureRecord, rgfltPlaneMatrix, pQueuePosition);
            if (iCount >= 3)
            {
                PrepareTextureSource((int)pvTextureRecord->dwTextureRecord, iFrame, iChromakeyMode);
                DrawPlaneRecords(iCount);
            }
        }
        else if ((iRecordFlags & ANIMATION_FLAG_CONSTANT_COLOR) != 0)
        {
            dwPaletteColorIndex1A7DFC = 0;
            dw3dfxLightCountInRange24AA74 = 0;
            rec3dfxLightDirection255CA4.fltX = 0.0f;
            rec3dfxLightDirection255CA4.fltY = 0.0f;
            rec3dfxLightDirection255CA4.fltZ = 0.0f;
            pvPaletteColorSource1A7DF8 = NULL;

            for (iTextureEntry = 0; iTextureEntry < pvSubBlock->iTextureRecordCount; ++iTextureEntry)
            {
                pvFrameRecord = (ResourceFrameRecord *)((char *)pvTextureRecord + TEXTURE_RECORD_HEADER_SIZE);
                pvVertex = &pvRecord->pvPositionList[pvFrameRecord->dwVertexIndex];
                fPlaneTest = (pvVertex->fltX - recEyeDelta.fltX) * pvNormal->fltX
                    + (pvVertex->fltY - recEyeDelta.fltY) * pvNormal->fltY
                    + (pvVertex->fltZ - recEyeDelta.fltZ) * pvNormal->fltZ;

                if (fPlaneTest < 0.0f)
                {
                    iCount = pv3dfxPlaneBuilder24AA48(pvNormalSourceList, pvRecord->pvPositionList, pvTextureRecord, rgfltPlaneMatrix, pQueuePosition);
                    if (iCount >= 3)
                    {
                        if ((pvTextureRecord->dwTextureRecord & 0x80000000) == 0)
                        {
                            PrepareTextureSource((int)pvTextureRecord->dwTextureRecord, iFrame, iChromakeyMode);
                        }
                        DrawPlaneRecords(iCount);
                    }
                }

                ++pvNormal;
                pvNormalSourceList += pvTextureRecord->bFrameCount;
                pvTextureRecord = (ResourceTextureRecord *)((char *)pvTextureRecord + TEXTURE_RECORD_HEADER_SIZE
                                                           + sizeof(ResourceFrameRecord) * pvTextureRecord->bFrameCount);
            }
        }
        else
        {
            pvPaletteColorSource1A7DF8 = pvRecord->pvPackedColorList;
            dwPaletteColorIndex1A7DFC = 0;
            PrepareAnimationLights(pvRecord);
            iPaletteOffset = 0;

            for (iTextureEntry = 0; iTextureEntry < pvSubBlock->iTextureRecordCount; ++iTextureEntry)
            {
                pvFrameRecord = (ResourceFrameRecord *)((char *)pvTextureRecord + TEXTURE_RECORD_HEADER_SIZE);
                pvVertex = &pvRecord->pvPositionList[pvFrameRecord->dwVertexIndex];
                fPlaneTest = (pvVertex->fltX - recEyeDelta.fltX) * pvNormal->fltX
                    + (pvVertex->fltY - recEyeDelta.fltY) * pvNormal->fltY
                    + (pvVertex->fltZ - recEyeDelta.fltZ) * pvNormal->fltZ;

                if (fPlaneTest < 0.0f)
                {
                    CalculateFadeColor((float)pvTextureRecord->bFadeAmount, (int)pvTextureRecord->dwTextureRecord);

                    if ((pvTextureRecord->dwTextureRecord & 0x80000000) != 0)
                    {
                        grChromakeyMode(GR_CHROMAKEY_DISABLE);
                        guColorCombineFunction(GR_COLORCOMBINE_ITRGB);
                    }
                    else
                    {
                        guColorCombineFunction(GR_COLORCOMBINE_TEXTURE_TIMES_ITRGB);
                    }

                    iCount = pv3dfxPlaneBuilder24AA48(pvNormalSourceList, pvRecord->pvPositionList, pvTextureRecord, rgfltPlaneMatrix, pQueuePosition);
                    if (iCount >= 3)
                    {
                        if ((pvTextureRecord->dwTextureRecord & 0x80000000) == 0)
                        {
                            PrepareTextureSource((int)pvTextureRecord->dwTextureRecord, iFrame, iChromakeyMode);
                        }
                        DrawPlaneRecords(iCount);
                    }
                }

                if (pvRecord->pvPackedColorList != NULL)
                {
                    iPaletteOffset += pvTextureRecord->bFrameCount;
                    pvPaletteColorSource1A7DF8 = pvRecord->pvPackedColorList + iPaletteOffset;
                    dwPaletteColorIndex1A7DFC = 0;
                }

                ++pvNormal;
                pvNormalSourceList += pvTextureRecord->bFrameCount;
                pvTextureRecord = (ResourceTextureRecord *)((char *)pvTextureRecord + TEXTURE_RECORD_HEADER_SIZE
                                                           + sizeof(ResourceFrameRecord) * pvTextureRecord->bFrameCount);
            }
        }
    }

    guColorCombineFunction(GR_COLORCOMBINE_TEXTURE_TIMES_ITRGB);
    guAlphaSource(GR_ALPHASOURCE_CC_ALPHA);
    grDepthBufferFunction(GR_CMP_LESS);
    grDepthMask(TRUE);
    grTexFilterMode(GR_TMU0, GR_TEXTUREFILTER_BILINEAR, GR_TEXTUREFILTER_BILINEAR);

    if ((iFlags & 1) == 0)
    {
        DrawHazePlane();
    }

    dwPaletteColorIndex1A7DFC = 0;
    pvPaletteColorSource1A7DF8 = NULL;
}

// Address: 0x000D9A50
int BuildClippedPlaneRecords(ResourceUvTriple **pvNormalSourceList, ResourceVertex *pvPositionList, struct ResourceTextureRecord *pvTextureRecord, float rgfltMatrix[9], float *pScreenPosition)
{
    LOG_INCOMPLETE_FUNCTION()

    int iClipCode = 0;
    int iClipAnd = THREEDFX_CLIP_PLANES;
    int iFrame = 0;
    int iRecordOffset = 0;

    prec3dfxDrawRecord2C21E8 = rgrec3dfxDrawRecord243564;

    ResourceFrameRecord *pvFrameRecord = (ResourceFrameRecord *)((char *)pvTextureRecord + TEXTURE_RECORD_HEADER_SIZE);

    for (iFrame = 0; iFrame < pvTextureRecord->bFrameCount; iFrame++)
    {
        ResourceVertex *pVertex = &pvPositionList[pvFrameRecord->dwVertexIndex];
        ThreedfxDrawRecord243564 *precRecord = (ThreedfxDrawRecord243564 *)((char *)prec3dfxDrawRecord2C21E8 + iRecordOffset);

        precRecord->recScreen.fltX = rgfltMatrix[0] * pVertex->fltX + pScreenPosition[0] + rgfltMatrix[1] * pVertex->fltY + rgfltMatrix[2] * pVertex->fltZ;
        precRecord->recScreen.fltY = rgfltMatrix[3] * pVertex->fltX + pScreenPosition[1] + rgfltMatrix[4] * pVertex->fltY + rgfltMatrix[5] * pVertex->fltZ;
        precRecord->recScreen.fltZ = rgfltMatrix[6] * pVertex->fltX + pScreenPosition[2] + rgfltMatrix[7] * pVertex->fltY + rgfltMatrix[8] * pVertex->fltZ;

        int iFrameClipCode = ClipScreenRecord(precRecord);
        iClipCode |= iFrameClipCode;
        precRecord->iClipCode = iFrameClipCode;
        iClipAnd &= iFrameClipCode;

        pvFrameRecord = (ResourceFrameRecord *)((char *)pvFrameRecord + sizeof(ResourceFrameRecord));
        iRecordOffset += THREEDFX_DRAW_RECORD_SIZE;
    }

    if (iClipAnd != 0)
    {
        return 0;
    }

    iRecordOffset = 0;
    pvFrameRecord = (ResourceFrameRecord *)((char *)pvTextureRecord + TEXTURE_RECORD_HEADER_SIZE);

    for (iFrame = 0; iFrame < pvTextureRecord->bFrameCount; iFrame++)
    {
        ResourceVertex *pVertex = &pvPositionList[pvFrameRecord->dwVertexIndex];
        ThreedfxDrawRecord243564 *precRecord = (ThreedfxDrawRecord243564 *)((char *)prec3dfxDrawRecord2C21E8 + iRecordOffset);

        precRecord->recWorld.fltX = pvFrameRecord->pvUvPair[0];
        precRecord->recWorld.fltZ = pvFrameRecord->pvUvPair[1];
        CalculateRecordColor(&precRecord->recColor, (FloatPoint *)pVertex, (FloatPoint *)*pvNormalSourceList++);

        pvFrameRecord = (ResourceFrameRecord *)((char *)pvFrameRecord + sizeof(ResourceFrameRecord));
        iRecordOffset += THREEDFX_DRAW_RECORD_SIZE;
    }

    if (iClipCode == 0)
    {
        return pvTextureRecord->bFrameCount;
    }

    int iCount = ClipPlaneRecords(iClipCode, iClipAnd, pvTextureRecord->bFrameCount);
    prec3dfxDrawRecord2C21E8 = prec3dfxClipRecord2BF9E0;

    return iCount;
}

// Address: 0x000D9BE8
int BuildPlaneRecords(ResourceUvTriple **pvNormalSourceList, ResourceVertex *pvPositionList, struct ResourceTextureRecord *pvTextureRecord, float rgfltMatrix[9], float *pScreenPosition)
{
    LOG_INCOMPLETE_FUNCTION()

    int iFrame = 0;
    int iRecordOffset = 0;

    prec3dfxDrawRecord2C21E8 = rgrec3dfxDrawRecord243564;

    ResourceFrameRecord *pvFrameRecord = (ResourceFrameRecord *)((char *)pvTextureRecord + TEXTURE_RECORD_HEADER_SIZE);

    while (iFrame < pvTextureRecord->bFrameCount)
    {
        ResourceVertex *pVertex = &pvPositionList[pvFrameRecord->dwVertexIndex];
        ThreedfxDrawRecord243564 *precRecord = (ThreedfxDrawRecord243564 *)((char *)prec3dfxDrawRecord2C21E8 + iRecordOffset);

        precRecord->recScreen.fltX = rgfltMatrix[0] * pVertex->fltX + pScreenPosition[0] + rgfltMatrix[1] * pVertex->fltY + rgfltMatrix[2] * pVertex->fltZ;
        precRecord->recScreen.fltY = rgfltMatrix[3] * pVertex->fltX + pScreenPosition[1] + rgfltMatrix[4] * pVertex->fltY + rgfltMatrix[5] * pVertex->fltZ;
        precRecord->recScreen.fltZ = rgfltMatrix[6] * pVertex->fltX + pScreenPosition[2] + rgfltMatrix[7] * pVertex->fltY + rgfltMatrix[8] * pVertex->fltZ;
        precRecord->recWorld.fltX = pvFrameRecord->pvUvPair[0];
        precRecord->recWorld.fltZ = pvFrameRecord->pvUvPair[1];
        CalculateRecordColor(&precRecord->recColor, (FloatPoint *)pVertex, (FloatPoint *)*pvNormalSourceList++);

        pvFrameRecord = (ResourceFrameRecord *)((char *)pvFrameRecord + sizeof(ResourceFrameRecord));
        iRecordOffset += THREEDFX_DRAW_RECORD_SIZE;
        iFrame++;
    }

    return iFrame;
}

// Address: 0x000E9CB8
void DrawHazePlane()
{
    LOG_INCOMPLETE_FUNCTION()

    DoublePointXZ recCamera;
    float fFar;
    float fHeight;
    double fWorldX0;
    double fWorldX1;
    double fWorldZ0;
    double fWorldZ1;

    if (dw3dfxHazeMode2BF9D0 == 0)
    {
        return;
    }

    fFar = flt3dfxDepthFar2BF8E8;
    SetDepthRange(THREEDFX_MIN_DEPTH, rec3dfxHazeParameters24A9C8.fFar);

    recCamera.fltX = (double)rec3dfxCameraPosition2CA268.recPosition.fltX * THREEDFX_HAZE_WORLD_SCALE;
    recCamera.fltZ = THREEDFX_HAZE_WORLD_SCALE * (double)rec3dfxCameraPosition2CA268.recPosition.fltZ;
    fWorldX0 = recCamera.fltX - THREEDFX_HAZE_WORLD_EXTENT;
    fWorldZ0 = -THREEDFX_HAZE_WORLD_EXTENT - recCamera.fltZ;
    fWorldX1 = THREEDFX_HAZE_WORLD_EXTENT + recCamera.fltX;
    fWorldZ1 = THREEDFX_HAZE_WORLD_EXTENT - recCamera.fltZ;

    rgrec3dfxDrawCorner20FE28[0].recPosition.fltX = -THREEDFX_HAZE_CORNER_EXTENT;
    rgrec3dfxDrawCorner20FE28[0].recPosition.fltZ = THREEDFX_HAZE_CORNER_EXTENT;
    rgrec3dfxDrawCorner20FE28[1].recPosition.fltX = THREEDFX_HAZE_CORNER_EXTENT;
    rgrec3dfxDrawCorner20FE28[1].recPosition.fltZ = THREEDFX_HAZE_CORNER_EXTENT;
    rgrec3dfxDrawCorner20FE28[2].recPosition.fltX = THREEDFX_HAZE_CORNER_EXTENT;
    rgrec3dfxDrawCorner20FE28[2].recPosition.fltZ = -THREEDFX_HAZE_CORNER_EXTENT;
    rgrec3dfxDrawCorner20FE28[3].recPosition.fltX = -THREEDFX_HAZE_CORNER_EXTENT;
    rgrec3dfxDrawCorner20FE28[3].recPosition.fltZ = -THREEDFX_HAZE_CORNER_EXTENT;

    fHeight = rec3dfxHazeParameters24A9C8.fHeight - rec3dfxCameraPosition2CA268.recPosition.fltY;
    rgrec3dfxDrawCorner20FE28[0].recPosition.fltY = fHeight;
    prec3dfxDrawRecord2C21E8 = rgrec3dfxDrawRecord243564;
    rgrec3dfxDrawCorner20FE28[1].recPosition.fltY = rgrec3dfxDrawCorner20FE28[0].recPosition.fltY;
    rgrec3dfxDrawCorner20FE28[2].recPosition.fltY = rgrec3dfxDrawCorner20FE28[0].recPosition.fltY;

    rgrec3dfxDrawRecord243564[0].recWorld.fltX = (float)fWorldX0;
    rgrec3dfxDrawRecord243564[1].recWorld.fltX = (float)fWorldX1;
    rgrec3dfxDrawCorner20FE28[3].recPosition.fltY = rgrec3dfxDrawCorner20FE28[0].recPosition.fltY;
    rgrec3dfxDrawRecord243564[2].recWorld.fltX = rgrec3dfxDrawRecord243564[1].recWorld.fltX;
    rgrec3dfxDrawRecord243564[0].recWorld.fltZ = (float)fWorldZ0;
    rgrec3dfxDrawRecord243564[1].recWorld.fltZ = (float)fWorldZ0;
    rgrec3dfxDrawRecord243564[3].recWorld.fltX = rgrec3dfxDrawRecord243564[0].recWorld.fltX;
    rgrec3dfxDrawRecord243564[2].recWorld.fltZ = (float)fWorldZ1;
    rgrec3dfxDrawRecord243564[3].recWorld.fltZ = (float)fWorldZ1;

    DrawHazePlaneCorners();

    SetDepthRange(THREEDFX_MIN_DEPTH, fFar);
}

// Address: 0x000E9B38
void DrawHazePlaneCorners()
{
    LOG_INCOMPLETE_FUNCTION()

    int iClipAnd = THREEDFX_CLIP_PLANES;
    int iClipOr = 0;
    int iCorner;
    int iCount;

    for (iCorner = 0; iCorner < THREEDFX_DRAW_RECORD_COUNT; iCorner++)
    {
        ThreedfxDrawRecord243564 *precRecord = prec3dfxDrawRecord2C21E8 + iCorner;

        precRecord->recScreen.fltX = rgflt3dfxScreenMatrix2C222C[0] * rgrec3dfxDrawCorner20FE28[iCorner].recPosition.fltX
            + rgflt3dfxScreenMatrix2C222C[1] * rgrec3dfxDrawCorner20FE28[iCorner].recPosition.fltY
            + rgflt3dfxScreenMatrix2C222C[2] * rgrec3dfxDrawCorner20FE28[iCorner].recPosition.fltZ;
        precRecord->recScreen.fltY = rgflt3dfxScreenMatrix2C222C[3] * rgrec3dfxDrawCorner20FE28[iCorner].recPosition.fltX
            + rgflt3dfxScreenMatrix2C222C[4] * rgrec3dfxDrawCorner20FE28[iCorner].recPosition.fltY
            + rgflt3dfxScreenMatrix2C222C[5] * rgrec3dfxDrawCorner20FE28[iCorner].recPosition.fltZ;
        precRecord->recColor.fltRed = rec3dfxHazeParameters24A9C8.recColor.fltRed;
        precRecord->recColor.fltGreen = rec3dfxHazeParameters24A9C8.recColor.fltGreen;
        precRecord->recColor.fltBlue = rec3dfxHazeParameters24A9C8.recColor.fltBlue;

        precRecord->recScreen.fltZ = rgflt3dfxScreenMatrix2C222C[6] * rgrec3dfxDrawCorner20FE28[iCorner].recPosition.fltX
            + rgflt3dfxScreenMatrix2C222C[7] * rgrec3dfxDrawCorner20FE28[iCorner].recPosition.fltY
            + rgflt3dfxScreenMatrix2C222C[8] * rgrec3dfxDrawCorner20FE28[iCorner].recPosition.fltZ;

        int iClipCode = ClipScreenRecord(precRecord);
        iClipOr |= iClipCode;
        iClipAnd &= iClipCode;
        precRecord->iClipCode = iClipCode;
    }

    if (iClipAnd != 0)
    {
        return;
    }

    iCount = ClipPlaneRecords(iClipOr, iClipAnd, THREEDFX_DRAW_RECORD_COUNT);
    prec3dfxDrawRecord2C21E8 = prec3dfxClipRecord2BF9E0;
    if (iCount < 3)
    {
        return;
    }

    PrepareTextureSource(rec3dfxHazeParameters24A9C8.iTexture, rec3dfxHazeParameters24A9C8.iAnimationFrame, 0);
    grConstantColorValue((int)rec3dfxHazeParameters24A9C8.fAlpha << 24 | i3dfxClearColor1A7DD4);

    if (rec3dfxHazeParameters24A9C8.fAlpha < 254.0)
    {
        grAlphaBlendFunction(GR_BLEND_SRC_ALPHA, GR_BLEND_ONE_MINUS_SRC_ALPHA, GR_BLEND_ONE, GR_BLEND_ZERO);
    }
    else
    {
        grAlphaBlendFunction(GR_BLEND_ONE, GR_BLEND_ZERO, GR_BLEND_ONE, GR_BLEND_ZERO);
    }

    DrawPlaneRecords(iCount);
}

// Address: 0x000E3CE8
void ClearRenderBuffer(int iFlags)
{
    LOG_INCOMPLETE_FUNCTION()

    if ((iFlags & 1) != 0)
    {
        grColorMask(0, 0);
        grBufferClear(0, 0, 0xFFFF);
        grColorMask(1, 1);
    }

    rgflt3dfxScreenMatrix2C222C[0] = rgflt3dfxCameraMatrix2C2208[0] * flt3dfxInvScale24AA58;
    rgflt3dfxScreenMatrix2C222C[1] = rgflt3dfxCameraMatrix2C2208[1] * flt3dfxInvScale24AA58;
    rgflt3dfxScreenMatrix2C222C[2] = rgflt3dfxCameraMatrix2C2208[2] * flt3dfxInvScale24AA58;
    rgflt3dfxScreenMatrix2C222C[3] = rgflt3dfxCameraMatrix2C2208[3] * flt3dfxAspect24AA54;
    rgflt3dfxScreenMatrix2C222C[4] = rgflt3dfxCameraMatrix2C2208[4] * flt3dfxAspect24AA54;
    rgflt3dfxScreenMatrix2C222C[5] = rgflt3dfxCameraMatrix2C2208[5] * flt3dfxAspect24AA54;
    rgflt3dfxScreenMatrix2C222C[6] = rgflt3dfxCameraMatrix2C2208[6];
    rgflt3dfxScreenMatrix2C222C[7] = rgflt3dfxCameraMatrix2C2208[7];
    rgflt3dfxScreenMatrix2C222C[8] = rgflt3dfxCameraMatrix2C2208[8];

    dw3dfxDrawQueueCount2C2250 = 0;
    dw3dfxLightCount24AC78 = 0;
    dw3dfxPushedLightCount2BF9D8 = 0;
    dw3dfxTableEntryCount255CD4 = 0;
    dw3dfxDrawnTextureCount2CA260 = 0;
    dw3dfxRenderCounter2C2204 = 0;
    dw3dfxRenderCounter2CA254 = 0;
    dw3dfxRenderCounter2C21F4 = 0;
    dw3dfxRenderCounter2BF8F8 = 0;
    dw3dfxRenderCounter2BF8F4 = 0;
    dw3dfxRenderCounter2BF8F0 = 0;
    dw3dfxRenderCounter2BF8FC = 0;
    dw3dfxUnsortedQueueCount24AA3C = 0;

    if ((iFlags & 2) == 0)
    {
        DrawSkyPlane();
    }
}

// Address: 0x000E4EB0
void DrawSkyPlane(void)
{
    LOG_INCOMPLETE_FUNCTION()

    static const float rgflt3dfxSkyCornerExtent[THREEDFX_DRAW_CORNER_COUNT][2] = {
        { -THREEDFX_SKY_CORNER_EXTENT, THREEDFX_SKY_CORNER_EXTENT },
        { THREEDFX_SKY_CORNER_EXTENT, THREEDFX_SKY_CORNER_EXTENT },
        { THREEDFX_SKY_CORNER_EXTENT, -THREEDFX_SKY_CORNER_EXTENT },
        { -THREEDFX_SKY_CORNER_EXTENT, -THREEDFX_SKY_CORNER_EXTENT }
    };
    static const float rgflt3dfxSkyTiltExtent[THREEDFX_DRAW_CORNER_COUNT][2] = {
        { -THREEDFX_SKY_TILT_EXTENT, THREEDFX_SKY_TILT_EXTENT },
        { THREEDFX_SKY_TILT_EXTENT, THREEDFX_SKY_TILT_EXTENT },
        { THREEDFX_SKY_TILT_EXTENT, -THREEDFX_SKY_TILT_EXTENT },
        { -THREEDFX_SKY_TILT_EXTENT, -THREEDFX_SKY_TILT_EXTENT }
    };
    float rgflt3dfxTiltMatrix[9] = { 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f };
    float fFar;
    float fAngle;
    float fAngleSin;
    float fAngleCos;
    float fTiltSin;
    float fTiltCos;
    FloatPoint recTilted;
    float fRotatedX;
    float fHeight;
    DoublePointXZ recCamera;
    double fExtent;
    double fWorldX0;
    double fWorldX1;
    double fWorldZ0;
    double fWorldZ1;
    int iTicks;
    int iTiltIndex;
    int iCorner;

    if (dw3dfxSkyMode2BF9CC == 0)
    {
        return;
    }

    fFar = flt3dfxDepthFar2BF8E8;
    SetDepthRange(THREEDFX_MIN_DEPTH, rec3dfxSkyParameters24A9F8.fFar);

    if ((int)Dos_GetTimerTick() != rec3dfxSkyParameters24A9F8.iLastTick)
    {
        iTicks = (int)Dos_GetTimerTick() - rec3dfxSkyParameters24A9F8.iLastTick;
        if (iTicks > THREEDFX_SKY_MAX_TICKS)
        {
            iTicks = THREEDFX_SKY_MAX_TICKS;
        }

        while (--iTicks != -1)
        {
            rec3dfxSkyParameters24A9F8.recPan.fltX = rec3dfxSkyParameters24A9F8.fRotationSpeed * rgflt3dfxAngleTable2BF9E4[rec3dfxSkyParameters24A9F8.iRotationIndex] + rec3dfxSkyParameters24A9F8.recPan.fltX;
            rec3dfxSkyParameters24A9F8.recPan.fltZ = rec3dfxSkyParameters24A9F8.fRotationSpeed * rgflt3dfxCosTable1A7E00[rec3dfxSkyParameters24A9F8.iRotationIndex] + rec3dfxSkyParameters24A9F8.recPan.fltZ;

            if (rec3dfxSkyParameters24A9F8.recPan.fltX < THREEDFX_SKY_PAN_WRAP)
            {
                if (rec3dfxSkyParameters24A9F8.recPan.fltX <= -THREEDFX_SKY_PAN_WRAP)
                {
                    rec3dfxSkyParameters24A9F8.recPan.fltX += THREEDFX_SKY_PAN_WRAP;
                }
            }
            else
            {
                rec3dfxSkyParameters24A9F8.recPan.fltX -= THREEDFX_SKY_PAN_WRAP;
            }

            if (rec3dfxSkyParameters24A9F8.recPan.fltZ < THREEDFX_SKY_PAN_WRAP)
            {
                if (rec3dfxSkyParameters24A9F8.recPan.fltZ <= -THREEDFX_SKY_PAN_WRAP)
                {
                    rec3dfxSkyParameters24A9F8.recPan.fltZ += THREEDFX_SKY_PAN_WRAP;
                }
            }
            else
            {
                rec3dfxSkyParameters24A9F8.recPan.fltZ -= THREEDFX_SKY_PAN_WRAP;
            }
        }

        rec3dfxSkyParameters24A9F8.iLastTick = (int)Dos_GetTimerTick();
    }

    for (iCorner = 0; iCorner < THREEDFX_DRAW_CORNER_COUNT; iCorner++)
    {
        rgrec3dfxDrawCorner20FE28[iCorner].recPosition.fltX = rgflt3dfxSkyCornerExtent[iCorner][0];
        rgrec3dfxDrawCorner20FE28[iCorner].recPosition.fltY = 0.0f;
        rgrec3dfxDrawCorner20FE28[iCorner].recPosition.fltZ = rgflt3dfxSkyCornerExtent[iCorner][1];
    }

    iTiltIndex = rec3dfxSkyParameters24A9F8.iTiltIndex;
    if (iTiltIndex != 0)
    {
        fAngle = (float)atan2(rgflt3dfxCameraMatrix2C2208[8], rgflt3dfxCameraMatrix2C2208[6]);
        fAngleSin = (float)sin(fAngle);
        fAngleCos = (float)cos(fAngle);
        fTiltSin = rgflt3dfxAngleTable2BF9E4[iTiltIndex];
        fTiltCos = rgflt3dfxCosTable1A7E00[iTiltIndex];

        rgflt3dfxTiltMatrix[0] = fAngleCos - 0.0f * fAngleSin;
        rgflt3dfxTiltMatrix[1] = 0.0f * fAngleCos - 0.0f * fAngleSin;
        rgflt3dfxTiltMatrix[2] = 0.0f * fAngleCos - fAngleSin;
        rgflt3dfxTiltMatrix[6] = 0.0f * fAngleCos + fAngleSin;
        rgflt3dfxTiltMatrix[7] = 0.0f * fAngleSin + 0.0f * fAngleCos;
        rgflt3dfxTiltMatrix[8] = fAngleCos + 0.0f * fAngleSin;
        rgflt3dfxTiltMatrix[3] = rgflt3dfxTiltMatrix[6] * fTiltSin + 0.0f * fTiltCos;
        rgflt3dfxTiltMatrix[4] = rgflt3dfxTiltMatrix[7] * fTiltSin + fTiltCos;
        rgflt3dfxTiltMatrix[5] = 0.0f * fTiltCos + rgflt3dfxTiltMatrix[8] * fTiltSin;

        fAngle = -fAngle;
        fAngleSin = (float)sin(fAngle);
        fAngleCos = (float)cos(fAngle);

        recTilted.fltZ = rgflt3dfxTiltMatrix[6] * fTiltCos - 0.0f * fTiltSin;
        fRotatedX = rgflt3dfxTiltMatrix[0] * fAngleCos - recTilted.fltZ * fAngleSin;
        rgflt3dfxTiltMatrix[6] = recTilted.fltZ * fAngleCos + rgflt3dfxTiltMatrix[0] * fAngleSin;
        rgflt3dfxTiltMatrix[0] = fRotatedX;

        recTilted.fltY = rgflt3dfxTiltMatrix[7] * fTiltCos - fTiltSin;
        fRotatedX = rgflt3dfxTiltMatrix[1] * fAngleCos - recTilted.fltY * fAngleSin;
        rgflt3dfxTiltMatrix[7] = recTilted.fltY * fAngleCos + rgflt3dfxTiltMatrix[1] * fAngleSin;
        rgflt3dfxTiltMatrix[1] = fRotatedX;

        recTilted.fltX = rgflt3dfxTiltMatrix[8] * fTiltCos - 0.0f * fTiltSin;
        fRotatedX = rgflt3dfxTiltMatrix[2] * fAngleCos - recTilted.fltX * fAngleSin;
        rgflt3dfxTiltMatrix[8] = recTilted.fltX * fAngleCos + rgflt3dfxTiltMatrix[2] * fAngleSin;
        rgflt3dfxTiltMatrix[2] = fRotatedX;

        for (iCorner = 0; iCorner < THREEDFX_DRAW_CORNER_COUNT; iCorner++)
        {
            rgrec3dfxDrawCorner20FE28[iCorner].recPosition.fltX = rgflt3dfxTiltMatrix[0] * rgflt3dfxSkyTiltExtent[iCorner][0]
                + 0.0f * rgflt3dfxTiltMatrix[1] + rgflt3dfxTiltMatrix[2] * rgflt3dfxSkyTiltExtent[iCorner][1];
            rgrec3dfxDrawCorner20FE28[iCorner].recPosition.fltY = rgflt3dfxTiltMatrix[3] * rgflt3dfxSkyTiltExtent[iCorner][0]
                + 0.0f * rgflt3dfxTiltMatrix[4] + rgflt3dfxTiltMatrix[5] * rgflt3dfxSkyTiltExtent[iCorner][1];
            rgrec3dfxDrawCorner20FE28[iCorner].recPosition.fltZ = rgflt3dfxTiltMatrix[6] * rgflt3dfxSkyTiltExtent[iCorner][0]
                + 0.0f * rgflt3dfxTiltMatrix[7] + rgflt3dfxTiltMatrix[8] * rgflt3dfxSkyTiltExtent[iCorner][1];
        }
    }

    fHeight = rec3dfxSkyParameters24A9F8.fHeight - rec3dfxCameraPosition2CA268.recPosition.fltY;
    rgrec3dfxDrawCorner20FE28[0].recPosition.fltY += fHeight;
    rgrec3dfxDrawCorner20FE28[1].recPosition.fltY += fHeight;
    rgrec3dfxDrawCorner20FE28[2].recPosition.fltY += fHeight;
    rgrec3dfxDrawCorner20FE28[3].recPosition.fltY += fHeight;

    if ((rec3dfxSkyParameters24A9F8.dwFlags & 1) != 0)
    {
        guAlphaSource(GR_ALPHASOURCE_TEXTURE_ALPHA);
        grAlphaBlendFunction(GR_BLEND_SRC_ALPHA, GR_BLEND_ONE_MINUS_SRC_ALPHA, GR_BLEND_ONE, GR_BLEND_ZERO);
        grChromakeyMode(GR_CHROMAKEY_DISABLE);
        guColorCombineFunction(GR_COLORCOMBINE_CCRGB);
        grConstantColorValue((int)rec3dfxSkyParameters24A9F8.recColor.fltBlue | ((int)rec3dfxSkyParameters24A9F8.recColor.fltGreen << 8) | ((int)rec3dfxSkyParameters24A9F8.recColor.fltRed << 16));
    }
    else
    {
        grAlphaBlendFunction(GR_BLEND_ONE, GR_BLEND_ZERO, GR_BLEND_ONE, GR_BLEND_ZERO);
    }

    grDepthBufferFunction(GR_CMP_ALWAYS);
    grDepthMask(FALSE);

    recCamera.fltX = (double)rec3dfxCameraPosition2CA268.recPosition.fltX * THREEDFX_SKY_WORLD_SCALE;
    recCamera.fltZ = THREEDFX_SKY_WORLD_SCALE * (double)rec3dfxCameraPosition2CA268.recPosition.fltZ;
    fExtent = (double)rec3dfxSkyParameters24A9F8.iExtent;
    fWorldX0 = recCamera.fltX - fExtent + (double)rec3dfxSkyParameters24A9F8.recPan.fltX;
    fWorldZ0 = -fExtent + (double)rec3dfxSkyParameters24A9F8.recPan.fltZ - recCamera.fltZ;
    fWorldX1 = fExtent + (double)rec3dfxSkyParameters24A9F8.recPan.fltX + recCamera.fltX;
    fWorldZ1 = (double)rec3dfxSkyParameters24A9F8.recPan.fltZ + fExtent - recCamera.fltZ;

    rgrec3dfxDrawRecord243564[0].recWorld.fltX = (float)fWorldX0;
    rgrec3dfxDrawRecord243564[0].recWorld.fltZ = (float)fWorldZ0;
    rgrec3dfxDrawRecord243564[1].recWorld.fltX = (float)fWorldX1;
    rgrec3dfxDrawRecord243564[1].recWorld.fltZ = (float)fWorldZ0;
    rgrec3dfxDrawRecord243564[2].recWorld.fltX = (float)fWorldX1;
    rgrec3dfxDrawRecord243564[2].recWorld.fltZ = (float)fWorldZ1;
    prec3dfxDrawRecord2C21E8 = rgrec3dfxDrawRecord243564;
    rgrec3dfxDrawRecord243564[3].recWorld.fltX = (float)fWorldX0;
    rgrec3dfxDrawRecord243564[3].recWorld.fltZ = (float)fWorldZ1;

    DrawPlaneCorners();

    guColorCombineFunction(GR_COLORCOMBINE_TEXTURE_TIMES_ITRGB);
    grAlphaBlendFunction(GR_BLEND_ONE, GR_BLEND_ZERO, GR_BLEND_ONE, GR_BLEND_ZERO);
    guAlphaSource(GR_ALPHASOURCE_CC_ALPHA);
    grDepthBufferFunction(GR_CMP_LESS);
    grDepthMask(TRUE);
    SetDepthRange(THREEDFX_MIN_DEPTH, fFar);
}

// Address: 0x000D92D0
int ClipScreenRecord(ThreedfxDrawRecord243564 *precRecord)
{
    LOG_INCOMPLETE_FUNCTION()

    int iClipCode = 0;

    if (precRecord->recScreen.fltZ < flt3dfxDepthNear2BF8EC)
    {
        iClipCode |= THREEDFX_CLIP_NEAR;
    }

    if (precRecord->recScreen.fltZ > flt3dfxDepthFar2BF8E8)
    {
        iClipCode |= THREEDFX_CLIP_FAR;
    }

    if (-precRecord->recScreen.fltZ > precRecord->recScreen.fltX)
    {
        iClipCode |= THREEDFX_CLIP_LEFT;
    }

    if (precRecord->recScreen.fltX > precRecord->recScreen.fltZ)
    {
        iClipCode |= THREEDFX_CLIP_RIGHT;
    }

    if (-precRecord->recScreen.fltZ > precRecord->recScreen.fltY)
    {
        iClipCode |= THREEDFX_CLIP_BOTTOM;
    }

    if (precRecord->recScreen.fltY > precRecord->recScreen.fltZ)
    {
        iClipCode |= THREEDFX_CLIP_TOP;
    }

    return iClipCode;
}

// Address: 0x000D933C
int ClipRecordToNearPlane(ThreedfxDrawRecord243564 *psrcRecord, ThreedfxDrawRecord243564 *psrcOtherRecord, ThreedfxDrawRecord243564 *pdstRecord)
{
    LOG_INCOMPLETE_FUNCTION()

    float fFactor = (psrcRecord->recScreen.fltZ - flt3dfxDepthNear2BF8EC) / (psrcRecord->recScreen.fltZ - psrcOtherRecord->recScreen.fltZ);

    pdstRecord->recScreen.fltX = (psrcOtherRecord->recScreen.fltX - psrcRecord->recScreen.fltX) * fFactor + psrcRecord->recScreen.fltX;
    pdstRecord->recScreen.fltY = (psrcOtherRecord->recScreen.fltY - psrcRecord->recScreen.fltY) * fFactor + psrcRecord->recScreen.fltY;
    pdstRecord->recScreen.fltZ = flt3dfxDepthNear2BF8EC;
    pdstRecord->recColor.fltRed = (psrcOtherRecord->recColor.fltRed - psrcRecord->recColor.fltRed) * fFactor + psrcRecord->recColor.fltRed;
    pdstRecord->recColor.fltGreen = (psrcOtherRecord->recColor.fltGreen - psrcRecord->recColor.fltGreen) * fFactor + psrcRecord->recColor.fltGreen;
    pdstRecord->recColor.fltBlue = (psrcOtherRecord->recColor.fltBlue - psrcRecord->recColor.fltBlue) * fFactor + psrcRecord->recColor.fltBlue;
    pdstRecord->recWorld.fltX = (psrcOtherRecord->recWorld.fltX - psrcRecord->recWorld.fltX) * fFactor + psrcRecord->recWorld.fltX;
    pdstRecord->recWorld.fltZ = (psrcOtherRecord->recWorld.fltZ - psrcRecord->recWorld.fltZ) * fFactor + psrcRecord->recWorld.fltZ;

    int iClipCode = ClipScreenRecord(pdstRecord);
    pdstRecord->iClipCode = iClipCode;
    return iClipCode;
}

// Address: 0x000D93CC
int ClipRecordToFarPlane(ThreedfxDrawRecord243564 *psrcRecord, ThreedfxDrawRecord243564 *psrcOtherRecord, ThreedfxDrawRecord243564 *pdstRecord)
{
    LOG_INCOMPLETE_FUNCTION()

    float fFactor = (psrcRecord->recScreen.fltZ - flt3dfxDepthFar2BF8E8) / (psrcRecord->recScreen.fltZ - psrcOtherRecord->recScreen.fltZ);

    pdstRecord->recScreen.fltX = (psrcOtherRecord->recScreen.fltX - psrcRecord->recScreen.fltX) * fFactor + psrcRecord->recScreen.fltX;
    pdstRecord->recScreen.fltY = (psrcOtherRecord->recScreen.fltY - psrcRecord->recScreen.fltY) * fFactor + psrcRecord->recScreen.fltY;
    pdstRecord->recScreen.fltZ = flt3dfxDepthFar2BF8E8;
    pdstRecord->recColor.fltRed = (psrcOtherRecord->recColor.fltRed - psrcRecord->recColor.fltRed) * fFactor + psrcRecord->recColor.fltRed;
    pdstRecord->recColor.fltGreen = (psrcOtherRecord->recColor.fltGreen - psrcRecord->recColor.fltGreen) * fFactor + psrcRecord->recColor.fltGreen;
    pdstRecord->recColor.fltBlue = (psrcOtherRecord->recColor.fltBlue - psrcRecord->recColor.fltBlue) * fFactor + psrcRecord->recColor.fltBlue;
    pdstRecord->recWorld.fltX = (psrcOtherRecord->recWorld.fltX - psrcRecord->recWorld.fltX) * fFactor + psrcRecord->recWorld.fltX;
    pdstRecord->recWorld.fltZ = (psrcOtherRecord->recWorld.fltZ - psrcRecord->recWorld.fltZ) * fFactor + psrcRecord->recWorld.fltZ;

    int iClipCode = ClipScreenRecord(pdstRecord);
    pdstRecord->iClipCode = iClipCode;
    return iClipCode;
}

// Address: 0x000D945C
int ClipRecordToLeftPlane(ThreedfxDrawRecord243564 *psrcRecord, ThreedfxDrawRecord243564 *psrcOtherRecord, ThreedfxDrawRecord243564 *pdstRecord)
{
    LOG_INCOMPLETE_FUNCTION()

    float fScreenSum = psrcRecord->recScreen.fltX + psrcRecord->recScreen.fltZ;
    float fFactor = fScreenSum / (fScreenSum - (psrcOtherRecord->recScreen.fltX + psrcOtherRecord->recScreen.fltZ));

    pdstRecord->recScreen.fltX = (psrcOtherRecord->recScreen.fltX - psrcRecord->recScreen.fltX) * fFactor + psrcRecord->recScreen.fltX;
    pdstRecord->recScreen.fltZ = -pdstRecord->recScreen.fltX;
    pdstRecord->recScreen.fltY = (psrcOtherRecord->recScreen.fltY - psrcRecord->recScreen.fltY) * fFactor + psrcRecord->recScreen.fltY;
    pdstRecord->recColor.fltRed = (psrcOtherRecord->recColor.fltRed - psrcRecord->recColor.fltRed) * fFactor + psrcRecord->recColor.fltRed;
    pdstRecord->recColor.fltGreen = (psrcOtherRecord->recColor.fltGreen - psrcRecord->recColor.fltGreen) * fFactor + psrcRecord->recColor.fltGreen;
    pdstRecord->recColor.fltBlue = (psrcOtherRecord->recColor.fltBlue - psrcRecord->recColor.fltBlue) * fFactor + psrcRecord->recColor.fltBlue;
    pdstRecord->recWorld.fltX = (psrcOtherRecord->recWorld.fltX - psrcRecord->recWorld.fltX) * fFactor + psrcRecord->recWorld.fltX;
    pdstRecord->recWorld.fltZ = (psrcOtherRecord->recWorld.fltZ - psrcRecord->recWorld.fltZ) * fFactor + psrcRecord->recWorld.fltZ;

    int iClipCode = ClipScreenRecord(pdstRecord);
    pdstRecord->iClipCode = iClipCode;
    return iClipCode;
}

// Address: 0x000D94EC
int ClipRecordToRightPlane(ThreedfxDrawRecord243564 *psrcRecord, ThreedfxDrawRecord243564 *psrcOtherRecord, ThreedfxDrawRecord243564 *pdstRecord)
{
    LOG_INCOMPLETE_FUNCTION()

    float fScreenDifference = psrcRecord->recScreen.fltX - psrcRecord->recScreen.fltZ;
    float fFactor = fScreenDifference / (fScreenDifference - (psrcOtherRecord->recScreen.fltX - psrcOtherRecord->recScreen.fltZ));

    pdstRecord->recScreen.fltX = (psrcOtherRecord->recScreen.fltX - psrcRecord->recScreen.fltX) * fFactor + psrcRecord->recScreen.fltX;
    pdstRecord->recScreen.fltZ = pdstRecord->recScreen.fltX;
    pdstRecord->recScreen.fltY = (psrcOtherRecord->recScreen.fltY - psrcRecord->recScreen.fltY) * fFactor + psrcRecord->recScreen.fltY;
    pdstRecord->recColor.fltRed = (psrcOtherRecord->recColor.fltRed - psrcRecord->recColor.fltRed) * fFactor + psrcRecord->recColor.fltRed;
    pdstRecord->recColor.fltGreen = (psrcOtherRecord->recColor.fltGreen - psrcRecord->recColor.fltGreen) * fFactor + psrcRecord->recColor.fltGreen;
    pdstRecord->recColor.fltBlue = (psrcOtherRecord->recColor.fltBlue - psrcRecord->recColor.fltBlue) * fFactor + psrcRecord->recColor.fltBlue;
    pdstRecord->recWorld.fltX = (psrcOtherRecord->recWorld.fltX - psrcRecord->recWorld.fltX) * fFactor + psrcRecord->recWorld.fltX;
    pdstRecord->recWorld.fltZ = (psrcOtherRecord->recWorld.fltZ - psrcRecord->recWorld.fltZ) * fFactor + psrcRecord->recWorld.fltZ;

    int iClipCode = ClipScreenRecord(pdstRecord);
    pdstRecord->iClipCode = iClipCode;
    return iClipCode;
}

// Address: 0x000D9578
int ClipRecordToBottomPlane(ThreedfxDrawRecord243564 *psrcRecord, ThreedfxDrawRecord243564 *psrcOtherRecord, ThreedfxDrawRecord243564 *pdstRecord)
{
    LOG_INCOMPLETE_FUNCTION()

    float fScreenSum = psrcRecord->recScreen.fltY + psrcRecord->recScreen.fltZ;
    float fFactor = fScreenSum / (fScreenSum - (psrcOtherRecord->recScreen.fltY + psrcOtherRecord->recScreen.fltZ));

    pdstRecord->recScreen.fltX = (psrcOtherRecord->recScreen.fltX - psrcRecord->recScreen.fltX) * fFactor + psrcRecord->recScreen.fltX;
    float fScreenY = (psrcOtherRecord->recScreen.fltY - psrcRecord->recScreen.fltY) * fFactor + psrcRecord->recScreen.fltY;
    pdstRecord->recScreen.fltY = fScreenY;
    pdstRecord->recScreen.fltZ = -fScreenY;
    pdstRecord->recColor.fltRed = (psrcOtherRecord->recColor.fltRed - psrcRecord->recColor.fltRed) * fFactor + psrcRecord->recColor.fltRed;
    pdstRecord->recColor.fltGreen = (psrcOtherRecord->recColor.fltGreen - psrcRecord->recColor.fltGreen) * fFactor + psrcRecord->recColor.fltGreen;
    pdstRecord->recColor.fltBlue = (psrcOtherRecord->recColor.fltBlue - psrcRecord->recColor.fltBlue) * fFactor + psrcRecord->recColor.fltBlue;
    pdstRecord->recWorld.fltX = (psrcOtherRecord->recWorld.fltX - psrcRecord->recWorld.fltX) * fFactor + psrcRecord->recWorld.fltX;
    pdstRecord->recWorld.fltZ = (psrcOtherRecord->recWorld.fltZ - psrcRecord->recWorld.fltZ) * fFactor + psrcRecord->recWorld.fltZ;

    int iClipCode = ClipScreenRecord(pdstRecord);
    pdstRecord->iClipCode = iClipCode;
    return iClipCode;
}

// Address: 0x000D9604
int ClipRecordToTopPlane(ThreedfxDrawRecord243564 *psrcRecord, ThreedfxDrawRecord243564 *psrcOtherRecord, ThreedfxDrawRecord243564 *pdstRecord)
{
    LOG_INCOMPLETE_FUNCTION()

    float fScreenDifference = psrcRecord->recScreen.fltY - psrcRecord->recScreen.fltZ;
    float fFactor = fScreenDifference / (fScreenDifference - (psrcOtherRecord->recScreen.fltY - psrcOtherRecord->recScreen.fltZ));

    pdstRecord->recScreen.fltX = (psrcOtherRecord->recScreen.fltX - psrcRecord->recScreen.fltX) * fFactor + psrcRecord->recScreen.fltX;
    float fScreenY = (psrcOtherRecord->recScreen.fltY - psrcRecord->recScreen.fltY) * fFactor + psrcRecord->recScreen.fltY;
    pdstRecord->recScreen.fltY = fScreenY;
    pdstRecord->recScreen.fltZ = fScreenY;
    pdstRecord->recColor.fltRed = (psrcOtherRecord->recColor.fltRed - psrcRecord->recColor.fltRed) * fFactor + psrcRecord->recColor.fltRed;
    pdstRecord->recColor.fltGreen = (psrcOtherRecord->recColor.fltGreen - psrcRecord->recColor.fltGreen) * fFactor + psrcRecord->recColor.fltGreen;
    pdstRecord->recColor.fltBlue = (psrcOtherRecord->recColor.fltBlue - psrcRecord->recColor.fltBlue) * fFactor + psrcRecord->recColor.fltBlue;
    pdstRecord->recWorld.fltX = (psrcOtherRecord->recWorld.fltX - psrcRecord->recWorld.fltX) * fFactor + psrcRecord->recWorld.fltX;
    pdstRecord->recWorld.fltZ = (psrcOtherRecord->recWorld.fltZ - psrcRecord->recWorld.fltZ) * fFactor + psrcRecord->recWorld.fltZ;

    int iClipCode = ClipScreenRecord(pdstRecord);
    pdstRecord->iClipCode = iClipCode;
    return iClipCode;
}

// Address: 0x000D9690
int ClipPlaneRecordsToPlane(int *piClipCode, int *piClipAnd, ThreedfxClipPlaneFn pfnClipPlane, int iCount, int iPlaneBit)
{
    LOG_INCOMPLETE_FUNCTION()

    ThreedfxDrawRecord243564 *psrcRecord = prec3dfxClipRecord2BF9E0;
    ThreedfxDrawRecord243564 *pdstRecord = prec3dfxClipScratchRecord2BF9DC;
    int iOutCount = 0;
    int iCorner;

    *piClipCode = 0;
    *piClipAnd = THREEDFX_CLIP_ALL;

    psrcRecord[iCount] = psrcRecord[0];
    psrcRecord[-1] = psrcRecord[iCount - 1];

    if (iCount > 0)
    {
        for (iCorner = 0; iCorner < iCount; iCorner++)
        {
            if ((iPlaneBit & psrcRecord[iCorner].iClipCode) != 0)
            {
                if ((iPlaneBit & psrcRecord[iCorner - 1].iClipCode) == 0)
                {
                    pfnClipPlane(psrcRecord + iCorner, psrcRecord + iCorner - 1, pdstRecord + iOutCount);
                    *piClipCode |= pdstRecord[iOutCount].iClipCode;
                    *piClipAnd &= pdstRecord[iOutCount].iClipCode;
                    ++iOutCount;
                }

                if ((iPlaneBit & psrcRecord[iCorner + 1].iClipCode) == 0)
                {
                    pfnClipPlane(psrcRecord + iCorner, psrcRecord + iCorner + 1, pdstRecord + iOutCount);
                    *piClipCode |= pdstRecord[iOutCount].iClipCode;
                    *piClipAnd &= pdstRecord[iOutCount].iClipCode;
                    ++iOutCount;
                }
            }
            else
            {
                pdstRecord[iOutCount] = psrcRecord[iCorner];
                *piClipCode |= pdstRecord[iOutCount].iClipCode;
                *piClipAnd &= pdstRecord[iOutCount].iClipCode;
                ++iOutCount;
            }
        }
    }

    return iOutCount;
}

// Address: 0x000D9824
int ClipPlaneRecords(int iClipCode, int iClipAnd, int iCount)
{
    LOG_INCOMPLETE_FUNCTION()

    ThreedfxDrawRecord243564 *pswapRecord;

    prec3dfxClipRecord2BF9E0 = rgrec3dfxDrawRecord243564;
    prec3dfxClipScratchRecord2BF9DC = rgrec3dfxDrawRecord242EA4;

    if ((iClipCode & THREEDFX_CLIP_NEAR) != 0)
    {
        iCount = ClipPlaneRecordsToPlane(&iClipCode, &iClipAnd, ClipRecordToNearPlane, iCount, THREEDFX_CLIP_NEAR);
        pswapRecord = prec3dfxClipRecord2BF9E0;
        prec3dfxClipRecord2BF9E0 = prec3dfxClipScratchRecord2BF9DC;
        prec3dfxClipScratchRecord2BF9DC = pswapRecord;
        if (iClipCode == 0)
        {
            return iCount;
        }

        if (iClipAnd != 0)
        {
            return 0;
        }
    }

    if ((iClipCode & THREEDFX_CLIP_FAR) != 0)
    {
        iCount = ClipPlaneRecordsToPlane(&iClipCode, &iClipAnd, ClipRecordToFarPlane, iCount, THREEDFX_CLIP_FAR);
        pswapRecord = prec3dfxClipRecord2BF9E0;
        prec3dfxClipRecord2BF9E0 = prec3dfxClipScratchRecord2BF9DC;
        prec3dfxClipScratchRecord2BF9DC = pswapRecord;
        if (iClipCode == 0)
        {
            return iCount;
        }

        if (iClipAnd != 0)
        {
            return 0;
        }
    }

    if ((iClipCode & THREEDFX_CLIP_LEFT) != 0)
    {
        iCount = ClipPlaneRecordsToPlane(&iClipCode, &iClipAnd, ClipRecordToLeftPlane, iCount, THREEDFX_CLIP_LEFT);
        pswapRecord = prec3dfxClipRecord2BF9E0;
        prec3dfxClipRecord2BF9E0 = prec3dfxClipScratchRecord2BF9DC;
        prec3dfxClipScratchRecord2BF9DC = pswapRecord;
        if (iClipCode == 0)
        {
            return iCount;
        }

        if (iClipAnd != 0)
        {
            return 0;
        }
    }

    if ((iClipCode & THREEDFX_CLIP_RIGHT) != 0)
    {
        iCount = ClipPlaneRecordsToPlane(&iClipCode, &iClipAnd, ClipRecordToRightPlane, iCount, THREEDFX_CLIP_RIGHT);
        pswapRecord = prec3dfxClipRecord2BF9E0;
        prec3dfxClipRecord2BF9E0 = prec3dfxClipScratchRecord2BF9DC;
        prec3dfxClipScratchRecord2BF9DC = pswapRecord;
        if (iClipCode == 0)
        {
            return iCount;
        }

        if (iClipAnd != 0)
        {
            return 0;
        }
    }

    if ((iClipCode & THREEDFX_CLIP_BOTTOM) != 0)
    {
        iCount = ClipPlaneRecordsToPlane(&iClipCode, &iClipAnd, ClipRecordToBottomPlane, iCount, THREEDFX_CLIP_BOTTOM);
        pswapRecord = prec3dfxClipRecord2BF9E0;
        prec3dfxClipRecord2BF9E0 = prec3dfxClipScratchRecord2BF9DC;
        prec3dfxClipScratchRecord2BF9DC = pswapRecord;
        if (iClipCode == 0)
        {
            return iCount;
        }

        if (iClipAnd != 0)
        {
            return 0;
        }
    }

    if ((iClipCode & THREEDFX_CLIP_TOP) != 0)
    {
        iCount = ClipPlaneRecordsToPlane(&iClipCode, &iClipAnd, ClipRecordToTopPlane, iCount, THREEDFX_CLIP_TOP);
        pswapRecord = prec3dfxClipRecord2BF9E0;
        prec3dfxClipRecord2BF9E0 = prec3dfxClipScratchRecord2BF9DC;
        prec3dfxClipScratchRecord2BF9DC = pswapRecord;
        if (iClipCode == 0)
        {
            return iCount;
        }

        if (iClipAnd != 0)
        {
            return 0;
        }
    }

    return iCount;
}

// Address: 0x000D9CBC
// Address: 0x000D9CBC
int CalculateViewFrustumVisibility(float *pPosition, float fExtentX, float fExtentY, float fRadius)
{
    LOG_INCOMPLETE_FUNCTION()

    float fDepthMin;
    float fDepthMax;
    float fViewMin;
    float fViewMax;
    float fExtent;
    float fSphereMin;
    float fSphereMax;
    int iCrossedPlanes;

    iCrossedPlanes = 0;

    fDepthMax = pPosition[2] + fRadius;
    fDepthMin = pPosition[2] - fRadius;

    if (fDepthMax <= flt3dfxDepthNear2BF8EC || fDepthMin >= flt3dfxDepthFar2BF8E8)
    {
        return -1;
    }

    if (fDepthMin < flt3dfxDepthNear2BF8EC)
    {
        iCrossedPlanes |= THREEDFX_CLIP_NEAR;
    }

    if (fDepthMax > flt3dfxDepthFar2BF8E8)
    {
        iCrossedPlanes |= THREEDFX_CLIP_FAR;
    }

    fViewMin = -pPosition[2];
    fViewMax = pPosition[2];

    fExtent = (float)(fExtentX * THREEDFX_VIEW_CONE_EXTENT_SCALE);
    fSphereMax = pPosition[0] + fExtent;
    fSphereMin = pPosition[0] - fExtent;

    if (fSphereMax <= fViewMin || fSphereMin >= fViewMax)
    {
        return -1;
    }

    if (fSphereMin < fViewMin)
    {
        iCrossedPlanes |= THREEDFX_CLIP_LEFT;
    }

    if (fSphereMax > fViewMax)
    {
        iCrossedPlanes |= THREEDFX_CLIP_RIGHT;
    }

    fExtent = (float)(fExtentY * THREEDFX_VIEW_CONE_EXTENT_SCALE);
    fSphereMax = pPosition[1] + fExtent;
    fSphereMin = pPosition[1] - fExtent;

    if (fSphereMax <= fViewMin || fSphereMin >= fViewMax)
    {
        return -1;
    }

    if (fSphereMin < fViewMin)
    {
        iCrossedPlanes |= THREEDFX_CLIP_BOTTOM;
    }

    if (fSphereMax > fViewMax)
    {
        iCrossedPlanes |= THREEDFX_CLIP_TOP;
    }

    return iCrossedPlanes;
}

// Address: 0x000E4D84
void DrawPlaneCorners(void)
{
    LOG_INCOMPLETE_FUNCTION()

    int iClipAnd = THREEDFX_CLIP_PLANES;
    int iClipOr = 0;
    int iCorner;
    int iCount;

    for (iCorner = 0; iCorner < THREEDFX_DRAW_RECORD_COUNT; iCorner++)
    {
        ThreedfxDrawRecord243564 *precRecord = prec3dfxDrawRecord2C21E8 + iCorner;

        precRecord->recScreen.fltX = rgflt3dfxScreenMatrix2C222C[0] * rgrec3dfxDrawCorner20FE28[iCorner].recPosition.fltX
            + rgflt3dfxScreenMatrix2C222C[1] * rgrec3dfxDrawCorner20FE28[iCorner].recPosition.fltY
            + rgflt3dfxScreenMatrix2C222C[2] * rgrec3dfxDrawCorner20FE28[iCorner].recPosition.fltZ;
        precRecord->recScreen.fltY = rgflt3dfxScreenMatrix2C222C[3] * rgrec3dfxDrawCorner20FE28[iCorner].recPosition.fltX
            + rgflt3dfxScreenMatrix2C222C[4] * rgrec3dfxDrawCorner20FE28[iCorner].recPosition.fltY
            + rgflt3dfxScreenMatrix2C222C[5] * rgrec3dfxDrawCorner20FE28[iCorner].recPosition.fltZ;
        precRecord->recScreen.fltZ = rgflt3dfxScreenMatrix2C222C[6] * rgrec3dfxDrawCorner20FE28[iCorner].recPosition.fltX
            + rgflt3dfxScreenMatrix2C222C[7] * rgrec3dfxDrawCorner20FE28[iCorner].recPosition.fltY
            + rgflt3dfxScreenMatrix2C222C[8] * rgrec3dfxDrawCorner20FE28[iCorner].recPosition.fltZ;
        precRecord->recColor.fltRed = rec3dfxSkyParameters24A9F8.recColor.fltRed;
        precRecord->recColor.fltGreen = rec3dfxSkyParameters24A9F8.recColor.fltGreen;
        precRecord->recColor.fltBlue = rec3dfxSkyParameters24A9F8.recColor.fltBlue;

        int iClipCode = ClipScreenRecord(precRecord);
        iClipOr |= iClipCode;
        iClipAnd &= iClipCode;
        precRecord->iClipCode = iClipCode;
    }

    if (iClipAnd != 0)
    {
        return;
    }

    iCount = ClipPlaneRecords(iClipOr, iClipAnd, THREEDFX_DRAW_RECORD_COUNT);
    prec3dfxDrawRecord2C21E8 = prec3dfxClipRecord2BF9E0;
    if (iCount < 3)
    {
        return;
    }

    PrepareTextureSource(rec3dfxSkyParameters24A9F8.iTexture, rec3dfxSkyParameters24A9F8.iAnimationFrame, 0);
    DrawPlaneRecords(iCount);
}

// Address: 0x000E486C
void DrawPlaneRecords(int iCount)
{
    LOG_INCOMPLETE_FUNCTION()

    GrVertex rgrecPlaneVertex[3];
    float fReciprocalDepth;
    int iRecord;

    fReciprocalDepth = 1.0f / prec3dfxDrawRecord2C21E8->recScreen.fltZ;
    rgrecPlaneVertex[0].x = prec3dfxDrawRecord2C21E8->recScreen.fltX * flt3dfxHalfWidth2CA258 * fReciprocalDepth + flt3dfxCenterX2C21F8 + THREEDFX_SCREEN_EDGE_BIAS;
    rgrecPlaneVertex[0].y = prec3dfxDrawRecord2C21E8->recScreen.fltY * flt3dfxHalfHeight2CA25C * fReciprocalDepth + flt3dfxCenterY2C21FC + THREEDFX_SCREEN_EDGE_BIAS;
    rgrecPlaneVertex[0].r = prec3dfxDrawRecord2C21E8->recColor.fltRed;
    rgrecPlaneVertex[0].g = prec3dfxDrawRecord2C21E8->recColor.fltGreen;
    rgrecPlaneVertex[0].b = prec3dfxDrawRecord2C21E8->recColor.fltBlue;
    rgrecPlaneVertex[0].a = 255.0;
    rgrecPlaneVertex[0].oow = fReciprocalDepth;
    rgrecPlaneVertex[0].tmuvtx[0].sow = prec3dfxDrawRecord2C21E8->recWorld.fltX * fReciprocalDepth;
    rgrecPlaneVertex[0].tmuvtx[0].tow = prec3dfxDrawRecord2C21E8->recWorld.fltZ * fReciprocalDepth;

    fReciprocalDepth = 1.0f / prec3dfxDrawRecord2C21E8[1].recScreen.fltZ;
    rgrecPlaneVertex[1].x = prec3dfxDrawRecord2C21E8[1].recScreen.fltX * flt3dfxHalfWidth2CA258 * fReciprocalDepth + flt3dfxCenterX2C21F8 + THREEDFX_SCREEN_EDGE_BIAS;
    rgrecPlaneVertex[1].y = prec3dfxDrawRecord2C21E8[1].recScreen.fltY * flt3dfxHalfHeight2CA25C * fReciprocalDepth + flt3dfxCenterY2C21FC + THREEDFX_SCREEN_EDGE_BIAS;
    rgrecPlaneVertex[1].r = prec3dfxDrawRecord2C21E8[1].recColor.fltRed;
    rgrecPlaneVertex[1].g = prec3dfxDrawRecord2C21E8[1].recColor.fltGreen;
    rgrecPlaneVertex[1].b = prec3dfxDrawRecord2C21E8[1].recColor.fltBlue;
    rgrecPlaneVertex[1].a = 255.0;
    rgrecPlaneVertex[1].oow = fReciprocalDepth;
    rgrecPlaneVertex[1].tmuvtx[0].sow = prec3dfxDrawRecord2C21E8[1].recWorld.fltX * fReciprocalDepth;
    rgrecPlaneVertex[1].tmuvtx[0].tow = prec3dfxDrawRecord2C21E8[1].recWorld.fltZ * fReciprocalDepth;

    if (iCount > 2)
    {
        for (iRecord = 2; iRecord < iCount; iRecord++)
        {
            fReciprocalDepth = 1.0f / prec3dfxDrawRecord2C21E8[iRecord].recScreen.fltZ;
            rgrecPlaneVertex[2].x = prec3dfxDrawRecord2C21E8[iRecord].recScreen.fltX * flt3dfxHalfWidth2CA258 * fReciprocalDepth + flt3dfxCenterX2C21F8 + THREEDFX_SCREEN_EDGE_BIAS;
            rgrecPlaneVertex[2].y = prec3dfxDrawRecord2C21E8[iRecord].recScreen.fltY * flt3dfxHalfHeight2CA25C * fReciprocalDepth + flt3dfxCenterY2C21FC + THREEDFX_SCREEN_EDGE_BIAS;
            rgrecPlaneVertex[2].r = prec3dfxDrawRecord2C21E8[iRecord].recColor.fltRed;
            rgrecPlaneVertex[2].g = prec3dfxDrawRecord2C21E8[iRecord].recColor.fltGreen;
            rgrecPlaneVertex[2].b = prec3dfxDrawRecord2C21E8[iRecord].recColor.fltBlue;
            rgrecPlaneVertex[2].a = 255.0;
            rgrecPlaneVertex[2].oow = fReciprocalDepth;
            rgrecPlaneVertex[2].tmuvtx[0].sow = prec3dfxDrawRecord2C21E8[iRecord].recWorld.fltX * fReciprocalDepth;
            rgrecPlaneVertex[2].tmuvtx[0].tow = prec3dfxDrawRecord2C21E8[iRecord].recWorld.fltZ * fReciprocalDepth;

            grDrawTriangle(&rgrecPlaneVertex[0], &rgrecPlaneVertex[1], &rgrecPlaneVertex[2]);
            rgrecPlaneVertex[1] = rgrecPlaneVertex[2];
        }
    }
}

// Address: 0x000DD69C
void Close3dfxBoard(void)
{
    LOG_INCOMPLETE_FUNCTION()

    grGlideShutdown();
    ClearTextureList();
}

// Address: 0x000DE870
// Address: 0x000DE870
void DrawClippedLine(float fX0, float fY0, float fX1, float fY1, float fAlpha)
{
    LOG_INCOMPLETE_FUNCTION()

    GrVertex recLineStart;
    GrVertex recLineEnd;
    FloatPointXY recClip;
    recClip.fltX = (float)rec3dfxClipOrigin1A7DE0.recPosition.iX;
    recClip.fltY = (float)rec3dfxClipOrigin1A7DE0.recPosition.iY;
    float fWidth;
    float fHeight;
    float fSlopeXOverY;
    float fSlopeYOverX;
    float fMoved;

    if (fY0 >= (float)rec3dfxClipOrigin1A7DE0.recPosition.iY || fY1 >= (float)rec3dfxClipOrigin1A7DE0.recPosition.iY)
    {
        if (fY0 <= (float)rec3dfxBoardSize1A7DE8.iHeightMinusOne || fY1 <= (float)rec3dfxBoardSize1A7DE8.iHeightMinusOne)
        {
            if (fX0 >= (float)rec3dfxClipOrigin1A7DE0.recPosition.iX || fX1 >= (float)rec3dfxClipOrigin1A7DE0.recPosition.iX)
            {
                if (fX0 <= (float)rec3dfxBoardSize1A7DE8.iWidthMinusOne || fX1 <= (float)rec3dfxBoardSize1A7DE8.iWidthMinusOne)
                {
                    fSlopeXOverY = (fX1 - fX0) / (fY1 - fY0);

                    rec3dfxBoardSize1A7DE8.iWidthMinusOne = (int)((float)rec3dfxBoardSize1A7DE8.iWidthMinusOne + 1.0);
                    rec3dfxBoardSize1A7DE8.iHeightMinusOne = (int)((float)rec3dfxBoardSize1A7DE8.iHeightMinusOne + 1.0);
                    fWidth = (float)rec3dfxBoardSize1A7DE8.iWidthMinusOne;
                    fHeight = (float)rec3dfxBoardSize1A7DE8.iHeightMinusOne;
                    fSlopeYOverX = (fY1 - fY0) / (fX1 - fX0);

                    if (fX0 < recClip.fltX)
                    {
                        fMoved = fSlopeYOverX * (recClip.fltX - fX0) + fY0;
                        fX0 = recClip.fltX;
                        fY0 = fMoved;
                    }

                    if (fX1 < recClip.fltX)
                    {
                        fMoved = fSlopeYOverX * (recClip.fltX - fX1) + fY1;
                        fX1 = recClip.fltX;
                        fY1 = fMoved;
                    }

                    if (fY0 < recClip.fltY)
                    {
                        fMoved = fSlopeXOverY * (recClip.fltY - fY0) + fX0;
                        fY0 = recClip.fltY;
                        fX0 = fMoved;
                    }

                    if (fY1 < recClip.fltY)
                    {
                        fMoved = fSlopeXOverY * (recClip.fltY - fY1) + fX1;
                        fY1 = recClip.fltY;
                        fX1 = fMoved;
                    }

                    if (fX0 > fWidth)
                    {
                        fMoved = fSlopeYOverX * (fWidth - fX0) + fY0;
                        fX0 = fWidth;
                        fY0 = fMoved;
                    }

                    if (fX1 > fWidth)
                    {
                        fMoved = fSlopeYOverX * (fWidth - fX1) + fY1;
                        fX1 = fWidth;
                        fY1 = fMoved;
                    }

                    if (fY0 > fHeight)
                    {
                        fMoved = fSlopeXOverY * (fHeight - fY0) + fX0;
                        fY0 = fHeight;
                        fX0 = fMoved;
                    }

                    if (fY1 > fHeight)
                    {
                        fMoved = fSlopeXOverY * (fHeight - fY1) + fX1;
                        fY1 = fHeight;
                        fX1 = fMoved;
                    }

                    recLineStart.x = fX0;
                    recLineStart.y = fY0;
                    recLineStart.r = flt3dfxColor255CB4;
                    recLineStart.g = flt3dfxColor255CB8;
                    recLineStart.b = flt3dfxColor255CBC;
                    recLineStart.a = fAlpha;
                    recLineStart.oow = 1.0f;

                    recLineEnd.x = fX1;
                    recLineEnd.y = fY1;
                    recLineEnd.r = flt3dfxColor255CB4;
                    recLineEnd.g = flt3dfxColor255CB8;
                    recLineEnd.b = flt3dfxColor255CBC;
                    recLineEnd.a = fAlpha;
                    recLineEnd.oow = 1.0f;

                    grDrawLine(&recLineStart, &recLineEnd);

                    rec3dfxBoardSize1A7DE8.iWidthMinusOne = (int)((float)rec3dfxBoardSize1A7DE8.iWidthMinusOne - 1.0);
                    rec3dfxBoardSize1A7DE8.iHeightMinusOne = (int)((float)rec3dfxBoardSize1A7DE8.iHeightMinusOne - 1.0);
                }
            }
        }
    }
}

// Address: 0x000DED18
// Address: 0x000DED18
void DrawScreenLine(float fX0, float fY, float fX1, float fAlpha)
{
    LOG_INCOMPLETE_FUNCTION()

    DrawClippedLine(fX0, fY, fX1, fY, fAlpha);
}

// Address: 0x000DED34
// Address: 0x000DED34
void DrawScreenVerticalLine(float fX, float fY0, float fY1, float fAlpha)
{
    LOG_INCOMPLETE_FUNCTION()

    fX += 1.0f;
    DrawClippedLine(fX, fY0, fX, fY1, fAlpha);
}

// Address: 0x000E384C
void SetupScapeCells()
{
    LOG_INCOMPLETE_FUNCTION()

    int iTextureWidth = dw3dfxTextureWidth1A8114;
    int iTextureWidthHalf = iTextureWidth >> 1;
    int iTextureHeightHalf = dw3dfxTextureHeight1A8118 >> 1;

    int iAngleOffset = dw3dfxDrawWindowAngleBase1A8134 * Dos_GetBiosLightPenPosition();
    float fHeightSubtract = flt3dfxDrawWindowScale1A8130 * 0.5f;

    memset(rgiScapeCellFlag20FE58, 0, sizeof rgiScapeCellFlag20FE58);

    unsigned char *pubTextureBlock = (unsigned char *)pv3dfxTextureBlock1A810C;
    int iTextureColumn = recCameraPositionCache1A8120.recCell.iX - 16;

    for (int iRow = 1; iRow < THREEDFX_SCAPE_GRID_COUNT - 1; iRow++)
    {
        ScapeCellRecord *precScapeCell = &rgrecScapeCell211428[iRow * THREEDFX_SCAPE_GRID_COUNT + 1];
        ScapeCellRecord *precScapeCellLeft = precScapeCell - 1;
        ScapeCellRecord *precScapeCellNextRow = &rgrecScapeCell211428[(iRow + 1) * THREEDFX_SCAPE_GRID_COUNT];
        ScapeCellRecord *precScapeCellNextRowRight = precScapeCellNextRow + 1;
        unsigned char *pbScapeCellFlag = (unsigned char *)&rgiScapeCellFlag20FE58[iRow * THREEDFX_SCAPE_GRID_COUNT + 1];
        unsigned char *pbScapeCellFlagEnd = (unsigned char *)&rgiScapeCellFlag20FE58[iRow * THREEDFX_SCAPE_GRID_COUNT
                                                                                  + THREEDFX_SCAPE_GRID_COUNT - 1];

        unsigned char *pubTexture = pubTextureBlock + iTextureWidth
                                             * (iRow + recCameraPositionCache1A8120.recCell.iZ - 17) + iTextureColumn;
#if defined(PORTED)
        int iTextureRowIndex = iTextureWidth * (iRow + recCameraPositionCache1A8120.recCell.iZ - 17);
#endif
        int iHeightTerm = iRow + recCameraPositionCache1A8120.recCell.iZ - 17 - iTextureHeightHalf;
        int iHeightTermSquared = iHeightTerm * iHeightTerm;
        int iColumnTerm = recCameraPositionCache1A8120.recCell.iX - 16 - iTextureWidthHalf;

        do
        {
            int iColorIndex = precScapeCell->iColorIndex & THREEDFX_SCAPE_TEXTURE_INDEX_MASK;

            if (iColorIndex == 0 || iColorIndex == 30 || iColorIndex == 31)
            {
                iColorIndex = precScapeCellLeft->iColorIndex & THREEDFX_SCAPE_TEXTURE_INDEX_MASK;

                if (iColorIndex == 0 || iColorIndex == 31 || iColorIndex == 30 || iColorIndex == 5)
                {
                    iColorIndex = precScapeCellNextRowRight->iColorIndex & THREEDFX_SCAPE_TEXTURE_INDEX_MASK;

                    if (iColorIndex == 0 || iColorIndex == 31 || iColorIndex == 30 || iColorIndex == 5)
                    {
                        iColorIndex = precScapeCellNextRow->iColorIndex & THREEDFX_SCAPE_TEXTURE_INDEX_MASK;

                        if (iColorIndex == 0 || iColorIndex == 31 || iColorIndex == 30 || iColorIndex == 5)
                        {
                            int iCosIndex = (iAngleOffset
                                             + dw3dfxDrawWindowAngleScale1A8138
                                               * (iColumnTerm * iColumnTerm + iHeightTermSquared))
                                            & 0x7FF;

#if defined(PORTED)
                            int iTextureIndex = iTextureRowIndex + iColumnTerm + iTextureWidthHalf;

                            if (iTextureIndex > dw3dfxTextureSize1A811C + dw3dfxTextureWidth1A8114 - 1)
                            {
                                iTextureIndex = dw3dfxTextureSize1A811C + dw3dfxTextureWidth1A8114 - 1;
                            }
                            if (iTextureIndex < 0)
                            {
                                iTextureIndex = 0;
                            }
                            precScapeCell->fHaze = rgflt3dfxCosTable1A7E00[iCosIndex] * flt3dfxDrawWindowScale1A8130
                                                 + rgfltScapeHaze211068[pubTextureBlock[iTextureIndex]] - fHeightSubtract;
#else
                            precScapeCell->fHaze = rgflt3dfxCosTable1A7E00[iCosIndex] * flt3dfxDrawWindowScale1A8130
                                                 + rgfltScapeHaze211068[pubTexture[0]] - fHeightSubtract;
#endif

                            pbScapeCellFlag[0] |= 3;
                            pbScapeCellFlag[-4] |= 3;
                            pbScapeCellFlag[132] |= 3;
                            pbScapeCellFlag[-136] |= 2;
                            pbScapeCellFlag[4] |= 2;
                        }
                    }
                }
            }

            precScapeCell++;
            precScapeCellLeft++;
            precScapeCellNextRow++;
            precScapeCellNextRowRight++;
            pubTexture++;
            iColumnTerm++;
            pbScapeCellFlag += sizeof(int);
        } while (pbScapeCellFlag != pbScapeCellFlagEnd);
    }

    UpdateScapeCellNormals(0);
    UpdateScapeCellLightNormals(0);
    UpdateScapeCellColors(0);
}

// Address: 0x000E2D8C
void ProjectScapeCellPositions()
{
    LOG_INCOMPLETE_FUNCTION()

    int iGridRow;
    int iGridColumn;
    ScapeCellRecord *precCell;
    float fPositionX;
    float fPositionHaze;
    float fPositionZ;

    for (iGridRow = 1; iGridRow < THREEDFX_SCAPE_GRID_COUNT - 1; iGridRow++)
    {
        for (iGridColumn = 1; iGridColumn < THREEDFX_SCAPE_GRID_COUNT - 1; iGridColumn++)
        {
            precCell = &rgrecScapeCell211428[THREEDFX_SCAPE_GRID_COUNT * iGridRow + iGridColumn];
            fPositionX = precCell->fPositionX - rec3dfxCameraPosition2CA268.recPosition.fltX;
            fPositionHaze = precCell->fHaze - rec3dfxCameraPosition2CA268.recPosition.fltY;
            fPositionZ = precCell->fPositionZ - rec3dfxCameraPosition2CA268.recPosition.fltZ;
            precCell->fProjectedPositionX = rgflt3dfxScreenMatrix2C222C[0] * fPositionX
                                          + rgflt3dfxScreenMatrix2C222C[1] * fPositionHaze
                                          + rgflt3dfxScreenMatrix2C222C[2] * fPositionZ;
            precCell->fProjectedPositionHaze = rgflt3dfxScreenMatrix2C222C[3] * fPositionX
                                             + rgflt3dfxScreenMatrix2C222C[4] * fPositionHaze
                                             + rgflt3dfxScreenMatrix2C222C[5] * fPositionZ;
            precCell->fProjectedPositionZ = rgflt3dfxScreenMatrix2C222C[6] * fPositionX
                                          + rgflt3dfxScreenMatrix2C222C[7] * fPositionHaze
                                          + rgflt3dfxScreenMatrix2C222C[8] * fPositionZ;
        }
    }
}

// Address: 0x000E2E80
void CullScapeCellPlanes()
{
    LOG_INCOMPLETE_FUNCTION()

    ScapeCellRecord *precRowBehind;
    ScapeCellRecord *precCellRow;
    ScapeCellRecord *precGridEnd;
    ScapeCellRecord *precCell;
    float fPositionX;
    float fPositionHaze;
    float fPositionZ;
    int iTexture;
    int iQuadrant;
    int iColumn;

    precRowBehind = &rgrecScapeCell211428[THREEDFX_SCAPE_GRID_COUNT];
    precCellRow = &rgrecScapeCell211428[2 * THREEDFX_SCAPE_GRID_COUNT];
    precGridEnd = &rgrecScapeCell211428[THREEDFX_SCAPE_GRID_COUNT * (THREEDFX_SCAPE_GRID_COUNT - 2)];

    do
    {
        rgprec3dfxScapeCellCorner24AA5C[0] = precCellRow + 1;
        rgprec3dfxScapeCellCorner24AA5C[1] = precRowBehind + 1;

        for (iColumn = 1; iColumn < THREEDFX_SCAPE_GRID_COUNT - 2; iColumn++)
        {
            precCell = rgprec3dfxScapeCellCorner24AA5C[0];
            iTexture = rgiScapeTextureRecord211268[precCell->iColorIndex & THREEDFX_SCAPE_TEXTURE_INDEX_MASK];
            fPositionX = precCell->fPositionX - rec3dfxCameraPosition2CA268.recPosition.fltX;
            fPositionHaze = precCell->fHaze - rec3dfxCameraPosition2CA268.recPosition.fltY;
            fPositionZ = precCell->fPositionZ - rec3dfxCameraPosition2CA268.recPosition.fltZ;
            iQuadrant = (precCell->iColorIndex >> THREEDFX_SCAPE_QUADRANT_SHIFT) & THREEDFX_SCAPE_QUADRANT_MASK;
            rgprec3dfxScapeCellCorner24AA5C[2] = &precRowBehind[iColumn + 1];

            if (fPositionHaze * precCell->fNormalHaze + fPositionX * precCell->fNormalZ + fPositionZ * precCell->fNormalX < 0.0f)
            {
                DrawScapeCellTriangle(iTexture, iQuadrant, THREEDFX_SCAPE_FIRST_PLANE_CORNER_X, THREEDFX_SCAPE_FIRST_PLANE_CORNER_Z);
            }

            rgprec3dfxScapeCellCorner24AA5C[1] = &precCellRow[iColumn + 1];

            if (fPositionHaze * precCell->fSecondNormalHaze + fPositionX * precCell->fSecondNormalZ + fPositionZ * precCell->fSecondNormalX < 0.0f)
            {
                DrawScapeCellTriangle(iTexture, iQuadrant, THREEDFX_SCAPE_SECOND_PLANE_CORNER_X, THREEDFX_SCAPE_SECOND_PLANE_CORNER_Z);
            }

            rgprec3dfxScapeCellCorner24AA5C[0] = rgprec3dfxScapeCellCorner24AA5C[1];
            rgprec3dfxScapeCellCorner24AA5C[1] = rgprec3dfxScapeCellCorner24AA5C[2];
        }

        precRowBehind += THREEDFX_SCAPE_GRID_COUNT;
        precCellRow += THREEDFX_SCAPE_GRID_COUNT;
    } while (precRowBehind != precGridEnd);
}

// Address: 0x000E3070
void DrawScapeCellTriangle(int iTexture, int iQuadrant, int iCornerXIndex, int iCornerZIndex)
{
    LOG_INCOMPLETE_FUNCTION()

    ScapeCellRecord *precCorner;
    ThreedfxDrawRecord243564 *precRecord;
    float *pfCornerOffsetX;
    float *pfCornerOffsetZ;
    int iCornerOffsetIndexX;
    int iCornerOffsetIndexZ;
    int iClipAnd = THREEDFX_CLIP_PLANES;
    int iClipOr = 0;
    int iClipCode;
    int iVertex;
    int iCount;

    prec3dfxDrawRecord2C21E8 = rgrec3dfxDrawRecord243564;
#if defined(PORTED)
    iCornerOffsetIndexX = THREEDFX_SCAPE_QUADRANT_CORNER_COUNT * iQuadrant + iCornerXIndex;
    iCornerOffsetIndexZ = THREEDFX_SCAPE_QUADRANT_CORNER_COUNT * iQuadrant + iCornerZIndex;
#else
    iCornerOffsetIndexX = THREEDFX_SCAPE_QUADRANT_CORNER_COUNT * iQuadrant + iCornerXIndex
        - THREEDFX_SCAPE_CORNER_COUNT;
    iCornerOffsetIndexZ = THREEDFX_SCAPE_QUADRANT_CORNER_COUNT * iQuadrant + iCornerZIndex
        - THREEDFX_SCAPE_CORNER_COUNT;
#endif
    pfCornerOffsetX = &rgfltScapeTextureCornerOffset211368[iCornerOffsetIndexX];
    pfCornerOffsetZ = &rgfltScapeTextureCornerOffset211368[iCornerOffsetIndexZ];
    precRecord = prec3dfxDrawRecord2C21E8;
    iVertex = 0;
    do
    {
        precCorner = rgprec3dfxScapeCellCorner24AA5C[iVertex];
        precRecord->recScreen.fltX = precCorner->fProjectedPositionX;
        precRecord->recScreen.fltY = precCorner->fProjectedPositionHaze;
        precRecord->recScreen.fltZ = precCorner->fProjectedPositionZ;
        precRecord->recColor.fltRed = precCorner->recColor.fltRed;
        precRecord->recColor.fltGreen = precCorner->recColor.fltGreen;
        precRecord->recColor.fltBlue = precCorner->recColor.fltBlue;
        precRecord->recWorld.fltX = *pfCornerOffsetX;
        precRecord->recWorld.fltZ = *pfCornerOffsetZ;

        iClipCode = ClipScreenRecord(precRecord);
        iClipOr |= iClipCode;
        precRecord->iClipCode = iClipCode;
        iClipAnd &= iClipCode;
        pfCornerOffsetX += THREEDFX_SCAPE_CORNER_OFFSET_STRIDE;
        pfCornerOffsetZ += THREEDFX_SCAPE_CORNER_OFFSET_STRIDE;
        ++precRecord;
        ++iVertex;
    } while (iVertex != THREEDFX_SCAPE_TRIANGLE_VERTEX_COUNT);

    iCount = THREEDFX_SCAPE_TRIANGLE_VERTEX_COUNT;

    if (iClipAnd != 0)
    {
        return;
    }

    if (iClipOr == 0
        || ((iCount = ClipPlaneRecords(iClipOr, iClipAnd, THREEDFX_SCAPE_TRIANGLE_VERTEX_COUNT)),
            prec3dfxDrawRecord2C21E8 = prec3dfxClipRecord2BF9E0,
            iCount >= THREEDFX_SCAPE_TRIANGLE_VERTEX_COUNT))
    {
        PrepareTextureSource(iTexture, -1, 0);
        DrawPlaneRecords(iCount);
    }
}

// Address: 0x000E3E00
void SetDepthBiasMode(int iMode)
{
    LOG_INCOMPLETE_FUNCTION()

    switch (iMode)
    {
        case 0:
            grDepthBiasLevel((short)iMode);
            break;

        case 1:
            grDepthBiasLevel((short)-10);
            break;

        case 2:
            grDepthBiasLevel((short)10);
            break;
    }
}

// Address: 0x000E3010
void SetBoardBlendState()
{
    LOG_INCOMPLETE_FUNCTION()

    if (dw3dfxDrawWindowActive1A812C != 0)
    {
        SetupScapeCells();
    }

    if (bScapeHazeActive1A8128 != 0)
    {
        SetDepthBiasMode(2);
    }

    grAlphaBlendFunction(GR_BLEND_ONE, GR_BLEND_ZERO, GR_BLEND_ONE, GR_BLEND_ZERO);
    guColorCombineFunction(GR_COLORCOMBINE_TEXTURE_TIMES_ITRGB);
    grConstantColorValue(i3dfxClearColor1A7DD4);

    ProjectScapeCellPositions();
    CullScapeCellPlanes();

    SetDepthBiasMode(0);

}

// Address: 0x000DB614
int FillDrawTableEntryDB614(int iTextureIndex, int iAnimationFrame, float fX, float fY, float fZ, float fBrightness, float fScale, float fAlpha, float fUvScale, int iFlags)
{
    LOG_INCOMPLETE_FUNCTION()

    TextureListRecord *pvTextureRecord = &rec3dfxTextureList2CA2C4.rgRecords[iTextureIndex];
    AnimationRecord *pvEntry = &rg3dfxTableEntries255CD8[dw3dfxTableEntryCount255CD4];
    ThreedfxTableRecord27CCD8 *pvRecord27 = &rgrec3dfxTableRecord27CCD8[dw3dfxTableEntryCount255CD4];
    ThreedfxTableRecord2ACCD8 *pvRecord2A = &rgrec3dfxTableRecord2ACCD8[dw3dfxTableEntryCount255CD4];
    ThreedfxTableVertices28CCD8 *pvVertices = &rg3dfxTableVertices28CCD8[dw3dfxTableEntryCount255CD4];
    ThreedfxTableUvPairs2B74D8 *pvUvPairs = &rg3dfxTableUvPairs2B74D8[dw3dfxTableEntryCount255CD4];
    float fSourceHeight = (float)pvTextureRecord->dwSourceHeight;
    float fSourceWidth = (float)pvTextureRecord->dwSourceWidth;
    float fUvU = pvTextureRecord->fltScaleS * fSourceHeight * fUvScale;
    float fUvV = fUvScale * (pvTextureRecord->fltScaleT * fSourceWidth);
    float fHalfHeight;
    float fHalfWidth;
    float fScaleProduct;
    float fVertexU;
    float fVertexV;

    pvEntry->recPosition.fltX = fX;
    pvEntry->recPosition.fltY = fY;
    pvEntry->recPosition.fltZ = fZ;

    pvEntry->fltFrameRate = fAlpha;
    pvEntry->iFlags = ANIMATION_FLAG_POINT_SAMPLED_FILTER | ANIMATION_FLAG_CHROMAKEY | ANIMATION_FLAG_ANIMATION_FRAME;
    pvEntry->iAnimationFrame78 = iAnimationFrame;

    pvEntry->rgfltMatrix2C[0] = rgflt3dfxCameraMatrix2C2208[0];
    pvEntry->rgfltMatrix2C[1] = rgflt3dfxCameraMatrix2C2208[3];
    pvEntry->rgfltMatrix2C[2] = rgflt3dfxCameraMatrix2C2208[6];
    pvEntry->rgfltMatrix2C[3] = rgflt3dfxCameraMatrix2C2208[1];
    pvEntry->rgfltMatrix2C[4] = rgflt3dfxCameraMatrix2C2208[4];
    pvEntry->rgfltMatrix2C[5] = rgflt3dfxCameraMatrix2C2208[7];
    pvEntry->rgfltMatrix2C[6] = rgflt3dfxCameraMatrix2C2208[2];
    pvEntry->rgfltMatrix2C[7] = rgflt3dfxCameraMatrix2C2208[5];
    pvEntry->rgfltMatrix2C[8] = rgflt3dfxCameraMatrix2C2208[8];

    if ((iFlags & THREEDFX_FILL_FLAG_NORMALIZE_MATRIX_ROWS) != 0)
    {
        float fRowLengthA = (float)sqrt((double)(pvEntry->rgfltMatrix2C[2] * pvEntry->rgfltMatrix2C[2]
            + pvEntry->rgfltMatrix2C[0] * pvEntry->rgfltMatrix2C[0]));
        float fRowLengthB = (float)sqrt((double)(pvEntry->rgfltMatrix2C[6] * pvEntry->rgfltMatrix2C[6]
            + pvEntry->rgfltMatrix2C[8] * pvEntry->rgfltMatrix2C[8]));
        float fRowReciprocalA = 1.0f / fRowLengthA;
        float fRowReciprocalB = 1.0f / fRowLengthB;

        pvEntry->rgfltMatrix2C[3] = 0.0f;
        pvEntry->rgfltMatrix2C[4] = 1.0f;
        pvEntry->rgfltMatrix2C[5] = 0.0f;
        pvEntry->rgfltMatrix2C[1] = 0.0f;
        pvEntry->rgfltMatrix2C[7] = 0.0f;
        pvEntry->rgfltMatrix2C[0] *= fRowReciprocalA;
        pvEntry->rgfltMatrix2C[2] *= fRowReciprocalA;
        pvEntry->rgfltMatrix2C[6] *= fRowReciprocalB;
        pvEntry->rgfltMatrix2C[8] *= fRowReciprocalB;
    }

    int dwSizeBits = FloatBits(fSourceHeight * fSourceHeight + fSourceWidth * fSourceWidth);
    int dwExponent = (dwSizeBits >> 23) - 127;
    int dwMantissa = dwSizeBits & THREEDFX_SQRT_MANTISSA_MASK;

    if ((dwExponent & 1) != 0)
    {
        dwMantissa |= 0x800000;
    }

    short wSqrtExponent = (short)dwExponent;
    float fSqrtSize = (float)(0.5 * FloatFromBits((((wSqrtExponent >> 1) + 127) << 23)
        | rgdw3dfxSqrtTable246000[dwMantissa >> 16]));

    fScaleProduct = pvTextureRecord->fltTextureScale * fScale;

    fHalfHeight = (float)(fSourceHeight * 0.5);
    fHalfWidth = (float)(fSourceWidth * 0.5);

    pvRecord27->fRadius = fScale * (fSqrtSize * pvTextureRecord->fltTextureScale);
    pvRecord2A->recTextureRecord.bFadeAmount = (unsigned char)(int)fBrightness;

    fVertexU = fScaleProduct * fHalfHeight;
    fVertexV = fScaleProduct * fHalfWidth;

    if ((iFlags & THREEDFX_FILL_FLAG_MIRROR_U) != 0)
    {
        fVertexU = -fVertexU;
    }

    if ((iFlags & THREEDFX_FILL_FLAG_MIRROR_V) != 0)
    {
        fVertexV = -fVertexV;
    }

    pvRecord2A->recTextureRecord.dwTextureRecord = (unsigned int)iTextureIndex;

    if ((iFlags & THREEDFX_FILL_FLAG_CENTERED_PLANE) != 0)
    {
        pvVertices->rgVertices[0].fltX = -fVertexU;
        pvVertices->rgVertices[0].fltY = -fVertexV;
        pvVertices->rgVertices[0].fltZ = 0.0f;
        pvVertices->rgVertices[1].fltX = fVertexU;
        pvVertices->rgVertices[1].fltY = -fVertexV;
        pvVertices->rgVertices[1].fltZ = 0.0f;
        pvVertices->rgVertices[2].fltX = fVertexU;
        pvVertices->rgVertices[2].fltY = fVertexV;
        pvVertices->rgVertices[2].fltZ = 0.0f;
        pvVertices->rgVertices[3].fltX = -fVertexU;
        pvVertices->rgVertices[3].fltY = fVertexV;
        pvVertices->rgVertices[3].fltZ = 0.0f;
    }

    if ((iFlags & THREEDFX_FILL_FLAG_DOUBLE_HEIGHT_UP) != 0)
    {
        pvVertices->rgVertices[0].fltX = -fVertexU;
        pvVertices->rgVertices[0].fltY = 0.0f;
        pvVertices->rgVertices[0].fltZ = 0.0f;
        pvVertices->rgVertices[1].fltX = fVertexU;
        pvVertices->rgVertices[1].fltY = 0.0f;
        pvVertices->rgVertices[1].fltZ = 0.0f;
        pvVertices->rgVertices[2].fltX = fVertexU;
        pvVertices->rgVertices[2].fltY = fVertexV + fVertexV;
        pvVertices->rgVertices[2].fltZ = 0.0f;
        pvVertices->rgVertices[3].fltX = -fVertexU;
        pvVertices->rgVertices[3].fltY = fVertexV + fVertexV;
        pvVertices->rgVertices[3].fltZ = 0.0f;
    }

    if ((iFlags & THREEDFX_FILL_FLAG_DOUBLE_HEIGHT_DOWN) != 0)
    {
        pvVertices->rgVertices[0].fltX = -fVertexU;
        pvVertices->rgVertices[0].fltY = -fVertexV - fVertexV;
        pvVertices->rgVertices[0].fltZ = 0.0f;
        pvVertices->rgVertices[1].fltX = fVertexU;
        pvVertices->rgVertices[1].fltY = -fVertexV - fVertexV;
        pvVertices->rgVertices[1].fltZ = 0.0f;
        pvVertices->rgVertices[2].fltX = fVertexU;
        pvVertices->rgVertices[2].fltY = 0.0f;
        pvVertices->rgVertices[2].fltZ = 0.0f;
        pvVertices->rgVertices[3].fltX = -fVertexU;
        pvVertices->rgVertices[3].fltY = 0.0f;
        pvVertices->rgVertices[3].fltZ = 0.0f;
    }

    if ((iFlags & THREEDFX_FILL_FLAG_DOUBLE_WIDTH_RIGHT) != 0)
    {
        pvVertices->rgVertices[0].fltX = 0.0f;
        pvVertices->rgVertices[0].fltY = -fVertexV;
        pvVertices->rgVertices[0].fltZ = 0.0f;
        pvVertices->rgVertices[1].fltX = fVertexU + fVertexU;
        pvVertices->rgVertices[1].fltY = -fVertexV;
        pvVertices->rgVertices[1].fltZ = 0.0f;
        pvVertices->rgVertices[2].fltX = fVertexU + fVertexU;
        pvVertices->rgVertices[2].fltY = fVertexV;
        pvVertices->rgVertices[2].fltZ = 0.0f;
        pvVertices->rgVertices[3].fltX = 0.0f;
        pvVertices->rgVertices[3].fltY = fVertexV;
        pvVertices->rgVertices[3].fltZ = 0.0f;
    }

    if ((iFlags & THREEDFX_FILL_FLAG_DOUBLE_WIDTH_LEFT) != 0)
    {
        pvVertices->rgVertices[0].fltX = -fVertexU - fVertexU;
        pvVertices->rgVertices[0].fltY = -fVertexV;
        pvVertices->rgVertices[0].fltZ = 0.0f;
        pvVertices->rgVertices[1].fltX = 0.0f;
        pvVertices->rgVertices[1].fltY = -fVertexV;
        pvVertices->rgVertices[1].fltZ = 0.0f;
        pvVertices->rgVertices[2].fltX = 0.0f;
        pvVertices->rgVertices[2].fltY = fVertexV;
        pvVertices->rgVertices[2].fltZ = 0.0f;
        pvVertices->rgVertices[3].fltX = -fVertexU - fVertexU;
        pvVertices->rgVertices[3].fltY = fVertexV;
        pvVertices->rgVertices[3].fltZ = 0.0f;
    }

    if ((iFlags & THREEDFX_FILL_FLAG_CONSTANT_COLOR) != 0)
    {
        pvEntry->fltFrameRate = 255.0f;
        pvEntry->iFlags = ANIMATION_FLAG_CONSTANT_COLOR | ANIMATION_FLAG_ANIMATION_FRAME;
        pvEntry->iConstantColor84 = ((int)fBrightness << 16) | ((int)fAlpha << 8) | (int)fUvScale;
#if defined(_DEBUG)
        Log("GENERAL.LOG", "CONSTANTCOLOR entry %d texture %d brightness %d alpha %d uvscale %d packed %X",
            dw3dfxTableEntryCount255CD4, iTextureIndex, (int)fBrightness, (int)fAlpha, (int)fUvScale,
            pvEntry->iConstantColor84);
#endif
        fUvU = pvTextureRecord->fltScaleS * fHalfHeight * 2.0f;
        fUvV = 2.0f * (pvTextureRecord->fltScaleT * fHalfWidth);
        pvRecord2A->recTextureRecord.bFadeAmount = -1;
    }

    if ((iFlags & THREEDFX_FILL_FLAG_DEPTH_ALWAYS) != 0)
    {
        pvEntry->iFlags |= ANIMATION_FLAG_DEPTH_ALWAYS;
    }

    if ((iFlags & THREEDFX_FILL_FLAG_NO_DEPTH_WRITE) != 0)
    {
        pvEntry->iFlags |= ANIMATION_FLAG_NO_DEPTH_WRITE;
    }

    pvUvPairs->rgPairs[0].fltU = 0.0f;
    pvUvPairs->rgPairs[0].fltV = 0.0f;
    pvUvPairs->rgPairs[1].fltU = fUvU;
    pvUvPairs->rgPairs[1].fltV = 0.0f;
    pvUvPairs->rgPairs[2].fltU = fUvU;
    pvUvPairs->rgPairs[2].fltV = fUvV;
    pvUvPairs->rgPairs[3].fltU = 0.0f;
    pvUvPairs->rgPairs[3].fltV = fUvV;

    if (AddAnimationFrame(pvEntry, 0) == 0)
    {
        return -1;
    }

    return dw3dfxTableEntryCount255CD4++;
}
