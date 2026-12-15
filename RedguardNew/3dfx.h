#ifndef THREEDFX_H
#define THREEDFX_H

#include "redguard.h"

#include <stdint.h>
#include <stddef.h>

#include "glide.h"
#include "3dlib.h"

#ifdef __cplusplus
extern "C" {
#endif


#define THREEDFX_PATH_SIZE 256

#define THREEDFX_REFERENCE_WIDTH 640.0f
#define THREEDFX_REFERENCE_HEIGHT 480.0f

#define THREEDFX_GEOMETRY_SCALE 0.788f

#define THREEDFX_BOARD_GEOMETRY_SCALE 0.668f

#define THREEDFX_MAX_COLOR 255.0f

#define THREEDFX_COLOR_PART_COUNT 3

#define THREEDFX_COS_TABLE_DRAW_INDEX 384

#define THREEDFX_MIN_DEPTH 1.0
#define THREEDFX_MAX_DEPTH 65000.0

#define THREEDFX_FOG_MODE_DISABLE 0x0
#define THREEDFX_FOG_MODE_KEEP_TABLE 0x1
#define THREEDFX_FOG_MODE_BUILD_RAMP 0x2
#define THREEDFX_FOG_MODE_FOG_LEVELS 0x3

#define THREEDFX_FOG_TABLE_COUNT 64
#define THREEDFX_FOG_RAMP_STEP 0.015625f
#define THREEDFX_FOG_MAX_VALUE 255

#define THREEDFX_FOG_ALPHA 0xFF000000

#define THREEDFX_SKY_HEIGHT 1024.0f
#define THREEDFX_SKY_EXTENT 1500

#define THREEDFX_PLANE_FAR 65000.0f

#define THREEDFX_SKY_MAX_TICKS 36

#define THREEDFX_SKY_PAN_WRAP 256.0

#define THREEDFX_SCAPE_CELL_SIZE 256.0
#define THREEDFX_SCAPE_CELL_RECIPROCAL 0.00390625

#define THREEDFX_SKY_WORLD_SCALE 0.009

#define THREEDFX_SKY_CORNER_EXTENT 65536.0f
#define THREEDFX_SKY_TILT_EXTENT 65000.0f

#define THREEDFX_HAZE_CORNER_EXTENT 65000.0f
#define THREEDFX_HAZE_WORLD_SCALE 0.5
#define THREEDFX_HAZE_WORLD_EXTENT 32000.0f

#define THREEDFX_DRAW_CORNER_COUNT 4
#define THREEDFX_DRAW_RECORD_COUNT 4
#define THREEDFX_CLIP_RECORD_CAPACITY 47

#define THREEDFX_CLIP_RECORD_STRIDE 48
#define THREEDFX_CLIP_RECORD_SLACK_SLOTS 1
#define THREEDFX_CLIP_RECORD_BLOCK_SLOTS (2 * THREEDFX_CLIP_RECORD_STRIDE + THREEDFX_CLIP_RECORD_SLACK_SLOTS)

#define THREEDFX_DRAW_RECORD_SIZE 36

#define THREEDFX_SCREEN_EDGE_BIAS 786432.0f

#define THREEDFX_VIEW_CONE_EXTENT_SCALE 1.415

#define THREEDFX_CLIP_NEAR 0x01
#define THREEDFX_CLIP_FAR 0x02
#define THREEDFX_CLIP_LEFT 0x04
#define THREEDFX_CLIP_RIGHT 0x08
#define THREEDFX_CLIP_TOP 0x10
#define THREEDFX_CLIP_BOTTOM 0x20

#define THREEDFX_CLIP_PLANES 0x3F
#define THREEDFX_CLIP_ALL 0x7F

#define PALETTE_BLOCK_SIZE 1024
#define PALETTE_BLOCK_COUNT 16
#define PALETTE_COLOR_COUNT 256
#define PALETTE_COLOR_OFFSET 4

#define PALETTE_RGB_SIZE (PALETTE_COLOR_COUNT * 3)

#define PALETTE_TABLE_SIZE (PALETTE_BLOCK_COUNT * PALETTE_BLOCK_SIZE)

#define PALETTE_CLEAR_SLACK 4

#pragma pack(push, 1)
typedef struct PaletteBlock
{
    int32_t rgDwords[PALETTE_COLOR_COUNT];  // 0x00
} PaletteBlock;
#pragma pack(pop)

RECORD_SIZE_CHECK(PaletteBlockSizeCheck, PaletteBlock, PALETTE_BLOCK_SIZE, PALETTE_BLOCK_SIZE);

// Address: 0x00226BE4
extern PaletteBlock rgPaletteBlocks226BE4[PALETTE_BLOCK_COUNT + 1];

#define PALETTE_COLOR_BITS 0x3F
#define PALETTE_GRAY_SUM 189
#define PALETTE_FREE_COUNT 255
#define PALETTE_WRITE_START 3

// Address: 0x003319C6
#pragma pack(push, 1)

typedef struct PaletteWriteState3319C6
{
    int16_t wUnknown0;  // 0x00
    int16_t wWriteOffset;  // 0x02
    int16_t wFreeCount;  // 0x04
} PaletteWriteState3319C6;

extern PaletteWriteState3319C6 recPaletteWrite3319C6;

// Address: 0x001A84F8
extern int16_t wPaletteOverflowCount1A84F8;

// Address: 0x003315C8
extern unsigned char rgbPaletteBuffer3315C8[PALETTE_RGB_SIZE];

#define PALETTE_LUMINANCE_TABLE_COUNT 192

#define PALETTE_LUMINANCE_SLACK_COUNT 8
#define PALETTE_LUMINANCE_ENTRY_COUNT (PALETTE_LUMINANCE_TABLE_COUNT + PALETTE_LUMINANCE_SLACK_COUNT)

#define PALETTE_LUMINANCE_GREEN_OFFSET 0
#define PALETTE_LUMINANCE_RED_OFFSET 64
#define PALETTE_LUMINANCE_BLUE_OFFSET 128
#define PALETTE_LUMINANCE_RED_WEIGHT 38666
#define PALETTE_LUMINANCE_GREEN_WEIGHT 19661
#define PALETTE_LUMINANCE_BLUE_WEIGHT 7209
#define PALETTE_SEARCH_TOLERANCE 8
#define PALETTE_SEARCH_MAX_DIFFERENCE 24
#define PALETTE_SEARCH_NONE_LUMINANCE 9999
#define PALETTE_SEARCH_NONE_SUM 999

#define PALETTE_ADDED_COLOR_FLAG 0x200

// Address: 0x00170679
extern const int rgdwPaletteLuminance170679[PALETTE_LUMINANCE_ENTRY_COUNT];

// Address: 0x00170979
typedef struct PaletteSearchState170979
{
    int iColorCount;  // 0x00
    int iFreeCount;  // 0x04
    unsigned char * rgbPalette;  // 0x08
    int iReferenceLuminance;  // 0x0C
    int iBestDifference;  // 0x10
    int iBestIndex;  // 0x14
    int iResult;  // 0x18
    ByteColor recColor;  // 0x1C
} PaletteSearchState170979;

#pragma pack(pop)

RECORD_SIZE_CHECK(PaletteWriteStateSizeCheck, PaletteWriteState3319C6, 6, 6);
RECORD_SIZE_CHECK(PaletteSearchStateSizeCheck, PaletteSearchState170979, 31, 35);

extern PaletteSearchState170979 recPaletteSearch170979;

// Address: 0x001A7E04
extern char str3dfxPath1A7E04[THREEDFX_PATH_SIZE];

// Address: 0x001A800C
extern char str3dfxArtPath1A800C[THREEDFX_PATH_SIZE];

// Address: 0x001A7DE8
typedef struct ThreedfxBoardSize1A7DE8
{
    int iWidthMinusOne;  // 0x00
    int iHeightMinusOne;  // 0x04
    int iWidth;  // 0x08
    int iHeight;  // 0x0C
} ThreedfxBoardSize1A7DE8;

extern ThreedfxBoardSize1A7DE8 rec3dfxBoardSize1A7DE8;

#define BITMAP_FILE_HEADER_SIZE 54
#define BITMAP_FILE_TYPE 0x4D42
#define BITMAP_INFORMATION_HEADER_SIZE 40
#define BITMAP_PLANES 1
#define BITMAP_BITS_PER_PIXEL 24

#pragma pack(push, 1)
typedef struct BitmapFileHeader
{
    uint16_t wType;  // 0x00
    int32_t iFileSize;  // 0x02
    uint16_t wReserved1;  // 0x06
    uint16_t wReserved2;  // 0x08
    int32_t iOffsetToPixelData;  // 0x0A
    int32_t iInformationHeaderSize;  // 0x0E
    int32_t iWidth;  // 0x12
    int32_t iHeight;  // 0x16
    uint16_t wPlanes;  // 0x1A
    uint16_t wBitsPerPixel;  // 0x1C
    int32_t iCompression;  // 0x1E
    int32_t iPixelDataSize;  // 0x22
    int32_t iXPixelsPerMeter;  // 0x26
    int32_t iYPixelsPerMeter;  // 0x2A
    int32_t iNumberOfColors;  // 0x2E
    int32_t iImportantColors;  // 0x32
} BitmapFileHeader;
#pragma pack(pop)

RECORD_SIZE_CHECK(BitmapFileHeaderSizeCheck, BitmapFileHeader, BITMAP_FILE_HEADER_SIZE, BITMAP_FILE_HEADER_SIZE);

// Address: 0x001A7DE0
typedef struct ThreedfxClipOrigin1A7DE0
{
    IntPointXY recPosition;  // 0x00
} ThreedfxClipOrigin1A7DE0;

extern ThreedfxClipOrigin1A7DE0 rec3dfxClipOrigin1A7DE0;

// Address: 0x001A7DCC
extern void *(*pfnAllocateMemory1A7DCC)(size_t size);

// Address: 0x001A7DD0
extern void (*pfnFreeMemory1A7DD0)(void *ptr);

// Address: 0x001A7DD8
extern int iBufferSwapInterval1A7DD8;

// Address: 0x001A7F04
extern char strResourceObjectName1A7F04[256];

// Address: 0x001A8004
extern int dwSubBlockAllocatedSize1A8004;

// Address: 0x001A8008
extern int dwUvTripleCount1A8008;

// Address: 0x0024A9EC
typedef struct ThreedfxTextScale24A9EC
{
    IntPointYX recScale;  // 0x00
} ThreedfxTextScale24A9EC;

extern ThreedfxTextScale24A9EC rec3dfxTextScale24A9EC;

extern float flt3dfxDepthNear2BF8EC;
extern float flt3dfxDepthFar2BF8E8;

// Address: 0x002BF9D0
// Address: 0x002BF9CC
extern int dw3dfxHazeMode2BF9D0;
extern int dw3dfxSkyMode2BF9CC;

// Address: 0x0024AA68
extern int i3dfxPalette24AA68;

// Address: 0x0024AA54
// Address: 0x0024AA58
// Address: 0x002C21F0
// Address: 0x002C2200
extern int i3dfxOriginX24AA40;
extern int i3dfxOriginY24AA44;
extern float flt3dfxWidth24AA4C;
extern float flt3dfxHeight24AA50;
extern float flt3dfxAspect24AA54;
extern float flt3dfxInvScale24AA58;
extern float flt3dfxAspect2C21F0;
extern float flt3dfxCenterX2C21F8;
extern float flt3dfxCenterY2C21FC;
extern float flt3dfxHeightOverWidth2C2200;
extern float flt3dfxHalfWidth2CA258;
extern float flt3dfxHalfHeight2CA25C;

// Address: 0x002C222C
extern float rgflt3dfxScreenMatrix2C222C[9];

// Address: 0x002C2250
// Address: 0x0024AA3C
// Address: 0x002CA260
// Address: 0x00255CD4
// Address: 0x002C2204
// Address: 0x002CA254
extern int dw3dfxDrawQueueCount2C2250;
extern int dw3dfxUnsortedQueueCount24AA3C;
extern int dw3dfxDrawnTextureCount2CA260;
extern int dw3dfxTableEntryCount255CD4;
extern int dw3dfxRenderCounter2C21F4;
extern int dw3dfxRenderCounter2C2204;
extern int dw3dfxRenderCounter2CA254;
extern int dw3dfxRenderCounter2BF8F0;
extern int dw3dfxRenderCounter2BF8F4;
extern int dw3dfxRenderCounter2BF8F8;
extern int dw3dfxRenderCounter2BF8FC;

#define THREEDFX_DRAW_QUEUE_CAPACITY 2048
extern struct AnimationRecord *rg3dfxDrawQueue2C2254[THREEDFX_DRAW_QUEUE_CAPACITY];
extern FloatPoint rgrec3dfxDrawQueuePosition2C4254[THREEDFX_DRAW_QUEUE_CAPACITY];

extern int *pvPaletteColorSource1A7DF8;
extern int dwPaletteColorIndex1A7DFC;

// Address: 0x000DD724
void SetBufferSwapInterval(int iInterval);

// Address: 0x000E1804
void Set3dfxPath(char *strPath);

// Address: 0x000E5F24
void SetTextScale(int iScaleX, int iScaleY);

// Address: 0x000E3C1C
void SetScreenGeometry(int iOriginX, int iOriginY, float fWidth, float fHeight, float fScale);

// Address: 0x000E1DBC
int LoadColorTable(char *strFileName, int iOffset, int iPalette);

// Address: 0x000E1E78
int LoadPalette(unsigned char *rgbColors, unsigned char iPalette);

// Address: 0x000E1EC0
void SetPalette(int iPalette);

// Address: 0x000E1EE4
int GetPaletteEntry(int iColor);

// Address: 0x000E867C
void DrawTextureQuad(int iTexture, int iTextureRecord, float fX0, float fY0, float fX1, float fY1, float fDepth, GrChromakeyMode_t iFilterMode);

// Address: 0x000E78C0
int PrepareTextureSource(int iTexture, int iFrame, int iChromakeyMode);

// Address: 0x001A7DDC
// Address: 0x001A7DE8
// Address: 0x001A7DD4
// Address: 0x002CA278
// Address: 0x0024AA6C
// Address: 0x001A7E00
extern int i3dfxResolution1A7DDC;
extern int i3dfxClearColor1A7DD4;
extern int i3dfxSwapCounter2CA278;
extern float flt3dfxColor255CB4;
extern float flt3dfxColor255CB8;
extern float flt3dfxColor255CBC;
extern float flt3dfxDrawValue24AA6C;
extern float *rgflt3dfxCosTable1A7E00;

// Address: 0x000DD704
float Set3dfxColor(float fRed, float fGreen, float fBlue);

// Address: 0x000DC33C
void Set3dfxFogColor(float fRed, float fGreen, float fBlue);

// Address: 0x000DCAC8
void DrawTextureStripLine(float fColumnTopLimit, float fColumnBottomLimit, float fX, float fY, unsigned char *bText);

// Address: 0x000DD6AC
void Set3dfxClearColor(float fRed, float fGreen, float fBlue);

// Address: 0x000DD910
void SetAdditiveDrawState(void);

// Address: 0x000DD948
void SetOpaqueDrawState(void);

// Address: 0x000DD978
void DrawScreenPoint(float fX, float fY, float fAlpha);

// Address: 0x000DD9C8
void DrawCurveSegment(FloatPoint *aCurvePoints, int iValue1, int iValue2, int iPointBytes, float fAlpha);

// Address: 0x000DDE24
void DrawCurve(FloatPoint *aWorldPoints, int iPointCount, int iClosedFlag, int iValue4, float fAlpha);

// Address: 0x000DED60
void DrawClippedWorldLine(int iValue1, int iValue2, int iValue3, int iValue4, float fWorldX0, float fWorldY0,
    float fWorldZ0, float fWorldX1, float fWorldY1, float fWorldZ1, int iAlpha);

// Address: 0x000DF5B8
void DrawColorQuad(float fX0, float fY0, float fX1, float fY1, float fAlpha);

// Address: 0x000DE870
void DrawClippedLine(float fX0, float fY0, float fX1, float fY1, float fAlpha);

// Address: 0x000DED18
void DrawScreenLine(float fX0, float fY, float fX1, float fAlpha);

// Address: 0x000DED34
void DrawScreenVerticalLine(float fX, float fY0, float fY1, float fAlpha);

// Address: 0x000DD72C
void Swap3dfxBuffers(int iClearFlag);

// Address: 0x000DD768
void Clear3dfxScreen();

// Address: 0x000DD780
char *Capture3dfxScreen();

// Address: 0x000DD840
void Restore3dfxScreen(char *pvBuffer, int bFree);

// Address: 0x000DF8C8
int Write3dfxScreenShot(char *strFileName);

// Address: 0x000B8954
int ClearScreenWithColor(int iColor);

// Address: 0x0022ABE8
typedef struct ThreedfxColor22ABE8
{
    FloatColor recColor;  // 0x00
} ThreedfxColor22ABE8;

extern ThreedfxColor22ABE8 rec3dfxColor22ABE8;

// Address: 0x0022ABF4
extern FloatColor rec3dfxFadeColor22ABF4;

// Address: 0x000DFCA8
void Set3dfxAmbientColor(float fRed, float fGreen, float fBlue);

// Address: 0x001A812C
// Address: 0x001A8130
// Address: 0x001A8134
// Address: 0x001A8138
extern int dw3dfxDrawWindowActive1A812C;
extern float flt3dfxDrawWindowScale1A8130;
extern int dw3dfxDrawWindowAngleBase1A8134;
extern int dw3dfxDrawWindowAngleScale1A8138;

// Address: 0x001A810C
// Address: 0x001A8110
// Address: 0x001A8114
// Address: 0x001A8118
// Address: 0x001A811C
extern void *pv3dfxTextureBlock1A810C;
extern void *pv3dfxTextureBlock2A8110;
extern int dw3dfxTextureWidth1A8114;
extern int dw3dfxTextureHeight1A8118;
extern int dw3dfxTextureSize1A811C;

#define THREEDFX_ROW_TABLE_SIZE 1200

#define THREEDFX_SQRT_TABLE_COUNT 128
#define THREEDFX_SQRT_INDEX_COUNT (THREEDFX_SQRT_TABLE_COUNT * 2)
#define THREEDFX_SINE_SAMPLE_COUNT 2561
#define THREEDFX_ASIN_SAMPLE_COUNT 2048

#define THREEDFX_FLOAT_ONE_BITS 0x3F800000
#define THREEDFX_FLOAT_TWO_BITS 0x40000000
#define THREEDFX_SQRT_STEP_BITS 0x10000
#define THREEDFX_SQRT_MANTISSA_MASK 0x7F0000

#define THREEDFX_TWO_PI 6.2831852
#define THREEDFX_ANGLE_RECIPROCAL 0.00048828125
#define THREEDFX_HALF_CIRCLE_RECIPROCAL 0.0009765625
#define THREEDFX_MINUS_ONE (-1.0)

// Address: 0x0024AA70
extern int dwFpuControlWord24AA70;


// Address: 0x00243C00
extern int rgdw3dfxReciprocalSqrtTable243C00[THREEDFX_SQRT_INDEX_COUNT];

// Address: 0x00244000
extern float rgflt3dfxAsinTable244000[THREEDFX_ASIN_SAMPLE_COUNT];

// Address: 0x00246000
extern int rgdw3dfxSqrtTable246000[THREEDFX_SQRT_INDEX_COUNT];

// Address: 0x00246400
extern float rgflt3dfxAcosTable246400[THREEDFX_ASIN_SAMPLE_COUNT];

// Address: 0x00248400
extern int rg3dfxRowWordTable248400[THREEDFX_ROW_TABLE_SIZE];

// Address: 0x002496C0
extern int rg3dfxRowDwordTable2496C0[THREEDFX_ROW_TABLE_SIZE];

int FloatBits(double fltValue);

float FloatFromBits(int dwValue);

float ReciprocalSqrt(float fltValue);

// Address: 0x00200750
#define THREEDFX_TEXTURE_ROW_TABLE_SIZE 256
extern int rg3dfxTextureRowTable200750[THREEDFX_TEXTURE_ROW_TABLE_SIZE];

// Address: 0x00255C7C
// Address: 0x00255C80
// Address: 0x00255C8C
// Address: 0x00255CA4
// Address: 0x00255CB0
extern int iLightOn255C7C;

// Address: 0x00255C8C
typedef struct ThreedfxLight255C8C
{
    FloatColor recColor;  // 0x00
    FloatPoint recDirection;  // 0x0C
} ThreedfxLight255C8C;

extern ThreedfxLight255C8C rec3dfxLight255C8C;
extern FloatColor rec3dfxOverrideColor255C80;
extern FloatPoint rec3dfxLightDirection255CA4;
extern int dw3dfxOverrideColorFlag255CB0;

#define THREEDFX_DRAW_BLOCK_SIZE 0x18180

#define THREEDFX_DRAW_BLOCK_RECORD_SIZE 3084

#define THREEDFX_DRAW_BLOCK_RECORD_COUNT 32

#define THREEDFX_DRAW_BLOCK_COLUMN_COUNT 256

// Address: 0x0022AC00
typedef struct ThreedfxDrawBlockRecord
{
    float fltAnimationOffset;  // 0x00
    float fltLineOffset;  // 0x04
    float rgfltColumnAdvance[THREEDFX_DRAW_BLOCK_COLUMN_COUNT];  // 0x08
    int iTextureIndex;  // 0x408
    float rgfltColumnSow[THREEDFX_DRAW_BLOCK_COLUMN_COUNT];  // 0x40C
    float rgfltColumnTow[THREEDFX_DRAW_BLOCK_COLUMN_COUNT];  // 0x80C
} ThreedfxDrawBlockRecord;

RECORD_SIZE_CHECK(ThreedfxDrawBlockRecordSizeCheck, ThreedfxDrawBlockRecord, THREEDFX_DRAW_BLOCK_RECORD_SIZE, THREEDFX_DRAW_BLOCK_RECORD_SIZE);

// Address: 0x0022AC00
// Address: 0x00255CCC
// Address: 0x00255CD0
// Address: 0x001A7CCC
extern ThreedfxDrawBlockRecord rg3dfxDrawBlock22AC00[THREEDFX_DRAW_BLOCK_RECORD_COUNT];
extern float flt3dfxColor255CC0;
extern float flt3dfxColor255CC4;
extern float flt3dfxColor255CC8;
extern float flt3dfxValue255CCC;
extern int i3dfxDrawBlockRecordIndex255CD0;
extern char b3dfxBlockFlag1A7CCC;

// Address: 0x000DD330
int Open3Dfx(int iFlags, int iResolution);

// Address: 0x000E381C
void SetDrawWindowParameters(float fActive, float fScale, int iAngleBase, int iAngleScale);

// Address: 0x000E9AA0
void SetHazeParameters(int iMode);

// Address: 0x000E4C90
void SetSkyParameters(int iMode);

// Address: 0x000E4D0C
void SetSkyHeight(float fHeight);

// Address: 0x000E4D6C
void SetSkyFar(float fFar);

// Address: 0x000E4D18
void SetSkyExtent(float fExtent);

// Address: 0x000E4D78
void SetSkyTilt(int iTiltIndex);

// Address: 0x000E4D4C
void SetSkyTexture(int iTexture, int iAnimationFrame);

// Address: 0x000E4D58
void SetSkyRotation(int iRotationIndex, float fRotationSpeed);

// Address: 0x001A8120
typedef struct CameraPositionCache1A8120
{
    IntPointXZ recCell;  // 0x00
} CameraPositionCache1A8120;

extern CameraPositionCache1A8120 recCameraPositionCache1A8120;

// Address: 0x000E243C
void ResetCameraPositionCache(void);

// Address: 0x000E2458
void UpdateCameraSystems();

// Address: 0x000E24E8
void BuildScapeGrid();

// Address: 0x000E25FC
void UpdateScapeCellNormals(int iForceAllCells);

// Address: 0x000E29F0
void UpdateScapeCellLightNormals(int iForceAllCells);

// Address: 0x000E2CEC
void UpdateScapeCellColors(int iForceAllCells);

// Address: 0x000E0560
void LightScapeCellColor(float *pfColor, float *pfLightNormal);

// Address: 0x000E1950
void Set3dfxTableValue(int iIndex);

// Address: 0x000E087C
void Generate3dfxMathTables(void);

// Address: 0x000DFCC8
void SetLightDirection(float fX, float fY, float fZ, float fRed, float fGreen, float fBlue);

// Address: 0x000DFD78
void ResetStartupLight(void);

// Address: 0x000DC398
void Clear3dfxBlockDC398(void);

#define THREEDFX_SCAPE_TEXTURE_HEADER_SIZE 144
#define THREEDFX_SCAPE_TEXTURE_RECORD_SIZE 22
#define THREEDFX_SCAPE_TEXTURE_RECORD_TYPE 1
#define THREEDFX_SCAPE_TEXTURE_RECORD_COUNT 22
#define THREEDFX_TEXTURE_BLOCK_SIZE 128
#define THREEDFX_SCAPE_TEXTURE_BLOCK_DATA_SIZE (THREEDFX_TEXTURE_BLOCK_SIZE * THREEDFX_TEXTURE_BLOCK_SIZE)
#define THREEDFX_SCAPE_TEXTURE_INDEX_SIZE 1024

#pragma pack(push, 1)
typedef struct ScapeTextureFileHeader
{
    int32_t dwUnknown00;  // 0x00
    IntPointXY recBlocks;  // 0x04
    int32_t dwUnknown0C;  // 0x0C
    int32_t dwUnknown10;  // 0x10
    int32_t iRecordType;  // 0x14
    int32_t iRecordCount;  // 0x18
    int32_t dwUnknown1C;  // 0x1C
    int32_t dwUnknown20;  // 0x20
    int32_t dwUnknown24;  // 0x24
    int32_t dwUnknown28;  // 0x28
    int32_t dwUnknown2C;  // 0x2C
    int32_t dwUnknown30;  // 0x30
    int32_t dwUnknown34;  // 0x34
    int32_t dwUnknown38;  // 0x38
    int32_t dwUnknown3C;  // 0x3C
    int32_t dwUnknown40;  // 0x40
    int32_t dwUnknown44;  // 0x44
    int32_t dwUnknown48;  // 0x48
    int32_t dwUnknown4C;  // 0x4C
    int32_t dwUnknown50;  // 0x50
    int32_t dwUnknown54;  // 0x54
    int32_t dwUnknown58;  // 0x58
    int32_t dwUnknown5C;  // 0x5C
    int32_t dwUnknown60;  // 0x60
    int32_t dwUnknown64;  // 0x64
    int32_t dwUnknown68;  // 0x68
    int32_t dwUnknown6C;  // 0x6C
    int32_t dwUnknown70;  // 0x70
    int32_t dwUnknown74;  // 0x74
    int32_t dwUnknown78;  // 0x78
    int32_t dwUnknown7C;  // 0x7C
    int32_t dwUnknown80;  // 0x80
    int32_t dwUnknown84;  // 0x84
    int32_t dwUnknown88;  // 0x88
    int32_t dwUnknown8C;  // 0x8C
} ScapeTextureFileHeader;
#pragma pack(pop)

RECORD_SIZE_CHECK(ScapeTextureFileHeaderSizeCheck, ScapeTextureFileHeader, THREEDFX_SCAPE_TEXTURE_HEADER_SIZE, THREEDFX_SCAPE_TEXTURE_HEADER_SIZE);

// Address: 0x00226B58
extern ScapeTextureFileHeader recScapeTextureFileHeader226B58;

// Address: 0x000D9080
#define THREEDFX_SCAPE_HAZE_SOURCE_COUNT 128

extern const float rgfltTextureAngle1D9080[THREEDFX_SCAPE_HAZE_SOURCE_COUNT];

// Address: 0x00211068
#define THREEDFX_SCAPE_HAZE_TABLE_COUNT 128

extern float rgfltScapeHaze211068[THREEDFX_SCAPE_HAZE_TABLE_COUNT];

// Address: 0x00211268
#define THREEDFX_SCAPE_TEXTURE_COUNT 64
#define THREEDFX_SCAPE_TEXTURE_FAILURE_FLAGS 0x80FF0000

extern int rgiScapeTextureRecord211268[THREEDFX_SCAPE_TEXTURE_COUNT];

// Address: 0x00211368
#define THREEDFX_SCAPE_TEXTURE_CORNER_OFFSET_COUNT 48
#define THREEDFX_SCAPE_RECORD_SIZE 76
#define THREEDFX_SCAPE_TEXTURE_CORNER_OFFSET_NEAR 1.0f
#define THREEDFX_SCAPE_TEXTURE_CORNER_OFFSET_FAR 254.0f

#define THREEDFX_SCAPE_CORNER_COUNT 4
#define THREEDFX_SCAPE_TRIANGLE_VERTEX_COUNT 3
#define THREEDFX_SCAPE_CORNER_OFFSET_STRIDE 4
#define THREEDFX_SCAPE_QUADRANT_CORNER_COUNT 12

#define THREEDFX_SCAPE_TEXTURE_INDEX_MASK 0x3F
#define THREEDFX_SCAPE_QUADRANT_SHIFT 6
#define THREEDFX_SCAPE_QUADRANT_MASK (THREEDFX_SCAPE_CORNER_COUNT - 1)
#define THREEDFX_SCAPE_FIRST_PLANE_CORNER_Z 1
#define THREEDFX_SCAPE_FIRST_PLANE_CORNER_X 0
#define THREEDFX_SCAPE_SECOND_PLANE_CORNER_Z 3
#define THREEDFX_SCAPE_SECOND_PLANE_CORNER_X 2

extern float rgfltScapeTextureCornerOffset211368[THREEDFX_SCAPE_TEXTURE_CORNER_OFFSET_COUNT];

// Address: 0x00211428
#define THREEDFX_SCAPE_GRID_COUNT 34
#define THREEDFX_SCAPE_CELL_COUNT (THREEDFX_SCAPE_GRID_COUNT * THREEDFX_SCAPE_GRID_COUNT)
#define THREEDFX_SCAPE_ROW_SIZE (THREEDFX_SCAPE_GRID_COUNT * THREEDFX_SCAPE_RECORD_SIZE)

typedef struct ScapeCellRecord
{
    float fPositionX;  // 0x00
    float fHaze;  // 0x04
    float fPositionZ;  // 0x08
    float fProjectedPositionX;  // 0x0C
    float fProjectedPositionHaze;  // 0x10
    float fProjectedPositionZ;  // 0x14
    float fNormalX;  // 0x18
    float fNormalHaze;  // 0x1C
    float fNormalZ;  // 0x20
    float fSecondNormalX;  // 0x24
    float fSecondNormalHaze;  // 0x28
    float fSecondNormalZ;  // 0x2C
    float fLightX;  // 0x30
    float fLightHaze;  // 0x34
    float fLightZ;  // 0x38
    FloatColor recColor;  // 0x3C
    int iColorIndex;  // 0x48
} ScapeCellRecord;

extern ScapeCellRecord rgrecScapeCell211428[THREEDFX_SCAPE_CELL_COUNT];

// Address: 0x0024AA5C
extern ScapeCellRecord *rgprec3dfxScapeCellCorner24AA5C[THREEDFX_SCAPE_TRIANGLE_VERTEX_COUNT];

// Address: 0x0020FE58
extern int rgiScapeCellFlag20FE58[THREEDFX_SCAPE_CELL_COUNT];

// Address: 0x000E1EF8
void OpenScapeTextureRecords();

// Address: 0x000E20B4
void SetScapeHaze(float fHaze);

// Address: 0x000E2110
int OpenScapeTextureBlocks(char *strWorld);

#define THREEDFX_TABLE_ENTRY_COUNT 1024

#define THREEDFX_TABLE_Z_VALUE (-1.5f)

#define THREEDFX_FILL_FLAG_CENTERED_PLANE 0x01
#define THREEDFX_FILL_FLAG_DOUBLE_HEIGHT_UP 0x02
#define THREEDFX_FILL_FLAG_DOUBLE_HEIGHT_DOWN 0x04
#define THREEDFX_FILL_FLAG_DOUBLE_WIDTH_RIGHT 0x08
#define THREEDFX_FILL_FLAG_DOUBLE_WIDTH_LEFT 0x10
#define THREEDFX_FILL_FLAG_MIRROR_U 0x20
#define THREEDFX_FILL_FLAG_MIRROR_V 0x40
#define THREEDFX_FILL_FLAG_CONSTANT_COLOR 0x80
#define THREEDFX_FILL_FLAG_DEPTH_ALWAYS 0x100
#define THREEDFX_FILL_FLAG_NO_DEPTH_WRITE 0x200
#define THREEDFX_FILL_FLAG_NORMALIZE_MATRIX_ROWS 0x400

#pragma pack(push, 1)

// Address: 0x002BF4D8
typedef struct ThreedfxStateBlock2BF4D8
{
    int dwOffset00;  // 0x00
    int dwOffset04;  // 0x04
    float fltOffset08;  // 0x08
} ThreedfxStateBlock2BF4D8;

// Address: 0x0029CCD8
typedef struct ThreedfxTableTriple29CCD8
{
    int iOffset00;  // 0x00
    int iOffset04;  // 0x04
    float fltOffset08;  // 0x08
} ThreedfxTableTriple29CCD8;

// Address: 0x0029CCD8
typedef struct ThreedfxTableRecord29CCD8
{
    ThreedfxTableTriple29CCD8 rgTriples[4];  // 0x00
} ThreedfxTableRecord29CCD8;

// Address: 0x002A8CD8
typedef struct ThreedfxTableTriplePointers2A8CD8
{
    ThreedfxTableTriple29CCD8 * rgpTriples[4];  // 0x00, 0x04, 0x08, 0x0C
} ThreedfxTableTriplePointers2A8CD8;

typedef FloatPoint ThreedfxTableVertex28CCD8;
RECORD_SIZE_CHECK(ThreedfxTableVertex28CCD8SizeCheck, ThreedfxTableVertex28CCD8, 12, 12);

// Address: 0x0028CCD8
typedef struct ThreedfxTableVertices28CCD8
{
    ThreedfxTableVertex28CCD8 rgVertices[4];  // 0x00
} ThreedfxTableVertices28CCD8;

typedef FloatPointUV ThreedfxTableUvPair2B74D8;
RECORD_SIZE_CHECK(ThreedfxTableUvPair2B74D8SizeCheck, ThreedfxTableUvPair2B74D8, 8, 8);

// Address: 0x002B74D8
typedef struct ThreedfxTableUvPairs2B74D8
{
    ThreedfxTableUvPair2B74D8 rgPairs[4];  // 0x00
} ThreedfxTableUvPairs2B74D8;

// Address: 0x00298CD8
typedef struct ThreedfxTableRecord298CD8
{
    struct ThreedfxTableVertices28CCD8 * pvVertices;  // 0x00
    ThreedfxStateBlock2BF4D8 * pvStateBlock;  // 0x04, 0x08
    int dwOffset08;  // 0x08, 0x10
    int dwOffset12;  // 0x0C, 0x14
} ThreedfxTableRecord298CD8;

// Address: 0x002ACCD8
#pragma pack(push, 1)
typedef struct ThreedfxTableRecord2ACCD8
{
    ResourceTextureRecord recTextureRecord;  // 0x00
    ResourceFrameRecord rgFrameRecords[4];  // 0x0A
} ThreedfxTableRecord2ACCD8;
#pragma pack(pop)

// Address: 0x0027CCD8
typedef struct ThreedfxTableRecord27CCD8
{
    int dwOffset00;  // 0x00
    int iVertexCount;  // 0x04
    int iTextureRecordCount;  // 0x08
    float fRadius;  // 0x0C
    int iBlockCount;  // 0x10
    ThreedfxTableRecord298CD8 * pvBlockList;  // 0x14, 0x14
    int iAllocatedSize;  // 0x18, 0x1C
    CollisionRecord * pvCollisionRecords;  // 0x1C, 0x20
    int iCollisionRecordCount;  // 0x20, 0x28
    float * pvUvPairList;  // 0x24, 0x2C
    ThreedfxTableTriplePointers2A8CD8 * pvUvSlotList;  // 0x28, 0x34
    ThreedfxTableRecord29CCD8 * pvUvTripleList;  // 0x2C, 0x3C
    struct ThreedfxTableVertices28CCD8 * pvVertexList;  // 0x30, 0x44
    ThreedfxStateBlock2BF4D8 * pvNormalList;  // 0x34, 0x4C
    int iFrameRecordCount;  // 0x38, 0x54
    ThreedfxTableRecord2ACCD8 * pvTextureRecordList;  // 0x3C, 0x58
} ThreedfxTableRecord27CCD8;

// Address: 0x0024A9C8
typedef struct ThreedfxHazeParameters24A9C8
{
    float fFar;  // 0x00
    float fHeight;  // 0x04
    int iTexture;  // 0x08
    float fAlpha;  // 0x0C
    FloatColor recColor;  // 0x10
    int iAnimationFrame;  // 0x1C
} ThreedfxHazeParameters24A9C8;

// Address: 0x0024A9F8
typedef struct ThreedfxSkyParameters24A9F8
{
    int iRotationIndex;  // 0x00
    int iLastTick;  // 0x04
    int dwFlags;  // 0x08
    float fRotationSpeed;  // 0x0C
    FloatColor recColor;  // 0x10
    FloatPointXZ recPan;  // 0x1C
    int dwOffset24;  // 0x24
    int iAnimationFrame;  // 0x28
    int iTiltIndex;  // 0x2C
    float fHeight;  // 0x30
    int iTexture;  // 0x34
    float fFar;  // 0x38
    int iExtent;  // 0x3C
} ThreedfxSkyParameters24A9F8;

// Address: 0x0020FE28
typedef struct ThreedfxDrawCorner20FE28
{
    FloatPoint recPosition;  // 0x00
} ThreedfxDrawCorner20FE28;

// Address: 0x00243564
typedef struct ThreedfxDrawRecord243564
{
    FloatPoint recScreen;  // 0x00
    FloatColor recColor;  // 0x0C
    FloatPointXZ recWorld;  // 0x18
    int iClipCode;  // 0x20
} ThreedfxDrawRecord243564;

// Address: 0x0024AC7C
typedef struct ThreedfxSceneLight24AC7C
{
    FloatPoint recWorld;  // 0x00
    FloatPoint recObject;  // 0x0C
    FloatColor recColor;  // 0x18
    float fReachRadiusSquared24;  // 0x24
    float fAttenScale28;  // 0x28
} ThreedfxSceneLight24AC7C;

typedef int (*ThreedfxClipPlaneFn)(ThreedfxDrawRecord243564 *psrcRecord, ThreedfxDrawRecord243564 *psrcOtherRecord, ThreedfxDrawRecord243564 *pdstRecord);

struct ResourceTextureRecord;

typedef int (*ThreedfxPlaneBuilderFn)(ResourceUvTriple **pvNormalSourceList, ResourceVertex *pvPositionList, struct ResourceTextureRecord *pvTextureRecord, float rgfltMatrix[9], float *pScreenPosition);

#pragma pack(pop)

RECORD_SIZE_CHECK(ThreedfxStateBlock2BF4D8SizeCheck, ThreedfxStateBlock2BF4D8, 12, 12);
RECORD_SIZE_CHECK(ThreedfxTableTriple29CCD8SizeCheck, ThreedfxTableTriple29CCD8, 12, 12);
RECORD_SIZE_CHECK(ThreedfxTableRecord29CCD8SizeCheck, ThreedfxTableRecord29CCD8, 48, 48);
RECORD_SIZE_CHECK(ThreedfxTableTriplePointers2A8CD8SizeCheck, ThreedfxTableTriplePointers2A8CD8, 16, 32);
RECORD_SIZE_CHECK(ThreedfxTableRecord298CD8SizeCheck, ThreedfxTableRecord298CD8, 16, 24);
RECORD_SIZE_CHECK(ThreedfxTableRecord2ACCD8SizeCheck, ThreedfxTableRecord2ACCD8, 42, 58);
RECORD_SIZE_CHECK(ThreedfxTableRecord27CCD8SizeCheck, ThreedfxTableRecord27CCD8, 64, 96);
RECORD_SIZE_CHECK(ThreedfxHazeParameters24A9C8SizeCheck, ThreedfxHazeParameters24A9C8, 32, 32);
RECORD_SIZE_CHECK(ThreedfxSkyParameters24A9F8SizeCheck, ThreedfxSkyParameters24A9F8, 64, 64);
RECORD_SIZE_CHECK(ThreedfxSceneLight24AC7CSizeCheck, ThreedfxSceneLight24AC7C, 44, 44);
RECORD_SIZE_CHECK(CameraPositionCache1A8120SizeCheck, CameraPositionCache1A8120, 8, 8);
RECORD_SIZE_CHECK(ThreedfxDrawCorner20FE28SizeCheck, ThreedfxDrawCorner20FE28, 12, 12);
RECORD_SIZE_CHECK(ThreedfxDrawRecord243564SizeCheck, ThreedfxDrawRecord243564, 36, 36);
RECORD_SIZE_CHECK(ScapeCellRecordSizeCheck, ScapeCellRecord, THREEDFX_SCAPE_RECORD_SIZE, THREEDFX_SCAPE_RECORD_SIZE);

#define THREEDFX_LIGHT_CAPACITY 128
extern ThreedfxSceneLight24AC7C rgrec3dfxSceneLight24AC7C[THREEDFX_LIGHT_CAPACITY];
extern int dw3dfxLightCount24AC78;
extern int dw3dfxLightCountInRange24AA74;
extern int rg3dfxLightIndexList24AA78[THREEDFX_LIGHT_CAPACITY];
extern int dw3dfxPushedLightCount2BF9D8;

extern ThreedfxHazeParameters24A9C8 rec3dfxHazeParameters24A9C8;
extern ThreedfxSkyParameters24A9F8 rec3dfxSkyParameters24A9F8;

// Address: 0x0020FE28
extern ThreedfxDrawCorner20FE28 rgrec3dfxDrawCorner20FE28[THREEDFX_DRAW_CORNER_COUNT];

extern ThreedfxDrawRecord243564 rgrec3dfxClipRecordBlock242E80[THREEDFX_CLIP_RECORD_BLOCK_SLOTS];
extern ThreedfxDrawRecord243564 *rgrec3dfxDrawRecord243564;
extern ThreedfxDrawRecord243564 *rgrec3dfxDrawRecord242EA4;

// Address: 0x002BF9E0
extern ThreedfxDrawRecord243564 *prec3dfxClipRecord2BF9E0;

// Address: 0x002BF9DC
extern ThreedfxDrawRecord243564 *prec3dfxClipScratchRecord2BF9DC;

// Address: 0x002C21E8
extern ThreedfxDrawRecord243564 *prec3dfxDrawRecord2C21E8;

extern AnimationRecord rg3dfxTableEntries255CD8[THREEDFX_TABLE_ENTRY_COUNT];
extern ThreedfxTableRecord27CCD8 rgrec3dfxTableRecord27CCD8[THREEDFX_TABLE_ENTRY_COUNT];
extern ThreedfxTableVertices28CCD8 rg3dfxTableVertices28CCD8[THREEDFX_TABLE_ENTRY_COUNT];
extern ThreedfxTableRecord298CD8 rgrec3dfxTableRecord298CD8[THREEDFX_TABLE_ENTRY_COUNT];
extern ThreedfxTableRecord29CCD8 rgrec3dfxTableRecord29CCD8[THREEDFX_TABLE_ENTRY_COUNT];
extern ThreedfxTableTriplePointers2A8CD8 rgrec3dfxTableTriplePointers2A8CD8[THREEDFX_TABLE_ENTRY_COUNT];
extern ThreedfxTableRecord2ACCD8 rgrec3dfxTableRecord2ACCD8[THREEDFX_TABLE_ENTRY_COUNT];
extern ThreedfxTableUvPairs2B74D8 rg3dfxTableUvPairs2B74D8[THREEDFX_TABLE_ENTRY_COUNT];
extern ThreedfxStateBlock2BF4D8 rec3dfxStateBlock2BF4D8;

// Address: 0x000DB258
void Build3dfxTablesDB258(void);

// Address: 0x000D9280
void SetDepthRange(float fNear, float fFar);

// Address: 0x000DC220
int SetFog(int iMode, unsigned char *rgbFogSource, int iUnused,
    short iUnused2, float fStart, float fEnd);

// Address: 0x003F0672
int PaletteColorLuminance(int iUnused, int iBlue, int iGreen, int iRed);

// Address: 0x003F080E
int FindClosestPaletteColor(int iBlue, int iGreen, int iRed, unsigned char *rgbPalette);

// Address: 0x003F09FA
int FindPaletteColor(int iColorCount, int iBlue, int iGreen, int iRed,
    unsigned char *rgbPalette, int iFreeCount);

// Address: 0x003F068F
int FindOrAddPaletteColor(int iColorCount, int iBlue, int iGreen, int iRed,
    unsigned char *rgbPalette, int iFreeCount);

// Address: 0x000EB640
int InitPaletteColors(unsigned char *rgbPaletteBuffer);

// Address: 0x000EB694
int AddPaletteColor(int iRed, int iGreen, int iBlue);

// Address: 0x000EB8BC
int IsPaletteColorPresent(int iRed, int iGreen, int iBlue);

// Address: 0x000EB7D0
int AddPaletteColors(unsigned char *rgbColors, int iColorCount);

// Address: 0x000EB728
void AddPaletteColorsUnchecked(unsigned char *rgbColors, int16_t wColorCount);

// Address: 0x000EBED8
int FindTextColor(int iRed, int iGreen, int iBlue);

#define THREEDFX_ANGLE_TABLE_COUNT 2048
#define THREEDFX_ANGLE_TABLE_SIZE 2561
#define THREEDFX_ANGLE_TABLE_COS_OFFSET 512

// Address: 0x002BF9E4
extern float rgflt3dfxAngleTable2BF9E4[THREEDFX_ANGLE_TABLE_SIZE];

// Address: 0x002C2208
extern float rgflt3dfxCameraMatrix2C2208[9];

// Address: 0x002CA268

// Address: 0x002CA268
typedef struct ThreedfxCameraPosition2CA268
{
    FloatPoint recPosition;  // 0x00
} ThreedfxCameraPosition2CA268;

extern ThreedfxCameraPosition2CA268 rec3dfxCameraPosition2CA268;

extern int i3dfxCameraAngleX2C21EC;
extern int i3dfxCameraAngleY2CA274;
extern int i3dfxCameraAngleZ2CA264;


// Address: 0x000E09E0
int BuildCameraMatrix(int iAngleX, int iAngleY, int iAngleZ, float *rgMatrix);

// Address: 0x000DFDA4
void ClearRenderCounters(void);

struct AnimationRecord;

// Address: 0x000E4A9C
struct AnimationRecord **FindNearestCollisionUnderScreenRay(float fScreenX, float fScreenY, float fMaxDistance);

// Address: 0x0024AA38
extern struct AnimationRecord *pv3dfxPickedRecord24AA38;

// Address: 0x000DFDB8
int PushSceneLight(float fX, float fY, float fZ, float fRed, float fGreen, float fBlue, float fRadius);

// Address: 0x000E00A0
int CalculateFadeColor(float fFade, int iColor);

// Address: 0x000DFF0C
void PrepareAnimationLights(struct AnimationRecord *pvRecord);

// Address: 0x000E06C0
int PlaneLightingFill(struct AnimationRecord *pvRecord);

// Address: 0x000E0150
void CalculateRecordColor(FloatColor *pColor, FloatPoint *pPosition, FloatPoint *pNormal);

// Address: 0x000B7EA1
int FlushRenderBuffer(int iFlags);

// Address: 0x000E3E54
void FlushDrawQueue(int iFlags);

// Address: 0x000D9CBC
int CalculateViewFrustumVisibility(float *pPosition, float fExtentX, float fExtentY, float fRadius);

// Address: 0x0024AA48
extern ThreedfxPlaneBuilderFn pv3dfxPlaneBuilder24AA48;

// Address: 0x000D9A50
int BuildClippedPlaneRecords(ResourceUvTriple **pvNormalSourceList, ResourceVertex *pvPositionList, struct ResourceTextureRecord *pvTextureRecord, float rgfltMatrix[9], float *pScreenPosition);

// Address: 0x000D9BE8
int BuildPlaneRecords(ResourceUvTriple **pvNormalSourceList, ResourceVertex *pvPositionList, struct ResourceTextureRecord *pvTextureRecord, float rgfltMatrix[9], float *pScreenPosition);

// Address: 0x000E9CB8
void DrawHazePlane();

// Address: 0x000E9B38
void DrawHazePlaneCorners();

// Address: 0x000E3CE8
void ClearRenderBuffer(int iFlags);

// Address: 0x000E4EB0
void DrawSkyPlane(void);

// Address: 0x000E4D84
void DrawPlaneCorners(void);

// Address: 0x000D92D0
int ClipScreenRecord(ThreedfxDrawRecord243564 *precRecord);

int ClipRecordToNearPlane(ThreedfxDrawRecord243564 *psrcRecord, ThreedfxDrawRecord243564 *psrcOtherRecord, ThreedfxDrawRecord243564 *pdstRecord);
int ClipRecordToFarPlane(ThreedfxDrawRecord243564 *psrcRecord, ThreedfxDrawRecord243564 *psrcOtherRecord, ThreedfxDrawRecord243564 *pdstRecord);
int ClipRecordToLeftPlane(ThreedfxDrawRecord243564 *psrcRecord, ThreedfxDrawRecord243564 *psrcOtherRecord, ThreedfxDrawRecord243564 *pdstRecord);
int ClipRecordToRightPlane(ThreedfxDrawRecord243564 *psrcRecord, ThreedfxDrawRecord243564 *psrcOtherRecord, ThreedfxDrawRecord243564 *pdstRecord);
int ClipRecordToBottomPlane(ThreedfxDrawRecord243564 *psrcRecord, ThreedfxDrawRecord243564 *psrcOtherRecord, ThreedfxDrawRecord243564 *pdstRecord);
int ClipRecordToTopPlane(ThreedfxDrawRecord243564 *psrcRecord, ThreedfxDrawRecord243564 *psrcOtherRecord, ThreedfxDrawRecord243564 *pdstRecord);

// Address: 0x000D9690
int ClipPlaneRecordsToPlane(int *piClipCode, int *piClipAnd, ThreedfxClipPlaneFn pfnClipPlane, int iCount, int iPlaneBit);

// Address: 0x000D9824
int ClipPlaneRecords(int iClipCode, int iClipAnd, int iCount);

// Address: 0x000E486C
void DrawPlaneRecords(int iCount);

// Address: 0x000E384C
void SetupScapeCells();

// Address: 0x000E2D8C
void ProjectScapeCellPositions();

// Address: 0x000E2E80
void CullScapeCellPlanes();

// Address: 0x000E3070
void DrawScapeCellTriangle(int iTexture, int iQuadrant, int iCornerXIndex, int iCornerZIndex);

// Address: 0x000E3E00
void SetDepthBiasMode(int iMode);

// Address: 0x000E3010
void SetBoardBlendState();

// Address: 0x000DB614
int FillDrawTableEntryDB614(int iTextureIndex, int iAnimationFrame, float fX, float fY, float fZ, float fBrightness, float fScale, float fAlpha, float fUvScale, int iFlags);

// Address: 0x000DD69C
void Close3dfxBoard(void);


#ifdef __cplusplus
}
#endif

#endif
