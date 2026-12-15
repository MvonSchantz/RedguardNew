#ifndef ANDYVID_H
#define ANDYVID_H

#include "redguard.h"
#include "3dlib.h"

#include <stdint.h>
#include <stddef.h>
#include <stdio.h>

#ifdef __cplusplus
extern "C" {
#endif


// Address: 0x001A6FD6
#define FORMATTED_BUFFER_COUNT 4

#define FORMATTED_BUFFER_LENGTH 0x400

#define TEXT_LAYOUT_WIDTH 640
#define TEXT_LAYOUT_HEIGHT 480

// Address: 0x001A6FD6
extern char *strFormattedBuffer[FORMATTED_BUFFER_COUNT];


// Address: 0x001A32FC
extern int iVideoSystemType1A32FC;

// Address: 0x001A3304
extern int iVideoXResolution1A3304;

// Address: 0x001A3308
extern int iVideoYResolution1A3308;

// Address: 0x001A3310
extern int dwVesaVersion1A3310;

// Address: 0x001A3320
extern int bVbeOpen1A3320;

// Address: 0x001A3324
extern char *strVbeNotify1A3324;

// Address: 0x001A3329
extern unsigned char bLinearRefresh1A3329;

// Address: 0x002006F4
extern void *pvLinearAddress2006F4;


// Address: 0x001A6EBA
extern unsigned char b3dfxOpen1A6EBA;

// Address: 0x001A6E65
extern FloatPointXY recScreenScale1A6E65;

// Address: 0x001A6E7D
extern int i3dfxTextState1A6E7D;

// Address: 0x001A6E86
extern char *pv3dfxDrawTarget1A6E86;

// Address: 0x002006DC
typedef struct ScreenGeometry2006DC
{
    int iBytesPerPixel;  // 0x00
    int iWidth;  // 0x04
    int iHeight;  // 0x08
    int iRowBytes;  // 0x0C
    int iTotalBytes;  // 0x10
} ScreenGeometry2006DC;

extern ScreenGeometry2006DC recScreenGeometry2006DC;

// Address: 0x00200718
extern int i3dfxFlatTexture200718;

// Address: 0x0020072C
extern int i3dfxTableIndex20072C;

// Address: 0x001A6E82
extern int iPaletteNumber1A6E82;

// Address: 0x001A6E8E
extern int dwSkyMode1A6E8E;

// Address: 0x001A6EFD
typedef struct SceneFogColor1A6EFD
{
    FloatColor recColor;  // 0x00
} SceneFogColor1A6EFD;

extern SceneFogColor1A6EFD recSceneFogColor1A6EFD;


// Address: 0x002006F8
typedef struct ThreedfxTextScalePair2006F8
{
    int iAnimTextScaleA;  // 0x00
    int iAnimTextScaleB;  // 0x04
    int iTextScaleB;  // 0x08
    int iTextScaleA;  // 0x0C
} ThreedfxTextScalePair2006F8;

extern ThreedfxTextScalePair2006F8 rec3dfxTextScalePair2006F8;

// Address: 0x00200A58
extern char bVideoFlag200A58;


#define FONT_HEADER_SIZE 0x20

#define FONT_PALETTE_SIZE 0x300

#define FONT_GLYPH_COUNT_MAX 256

#define FONT_CACHE_COUNT 32

#pragma pack(push, 1)
typedef struct FontBlock
{
    char bValid;  // 0x00
    int dwUnknown1;  // 0x01
    int dwUnknown5;  // 0x05
    struct FontBlock * pvNextFont;  // 0x09
    char bParenHeight;  // 0x0D
    char bCapHeight;  // 0x0E
    char bLowerHeight;  // 0x0F
    char bAscent;  // 0x10
    char bDescent;  // 0x11
    char bLineHeight;  // 0x12
    char bUnknown13;  // 0x13
    char rgbHeader[FONT_HEADER_SIZE];  // 0x14
    int16_t wColorFlag;  // 0x34
    int16_t wType;  // 0x36
    int16_t wUnknown36;  // 0x38
    ShortPointXY recShift;  // 0x3A
    int16_t wMaxWidth;  // 0x3E
    int16_t wLineHeight;  // 0x40
    int16_t wFirstCharacter;  // 0x42
    int16_t wGlyphCount;  // 0x44
    ShortPointXY recScale;  // 0x46
    int16_t wPaletteFlag;  // 0x4A
    unsigned char * pvPalette;  // 0x4C
    int16_t rgwGlyphData[FONT_GLYPH_COUNT_MAX];  // 0x50
    int16_t rgwGlyphWidth[FONT_GLYPH_COUNT_MAX];  // 0x250
    int16_t rgwGlyphHeight[FONT_GLYPH_COUNT_MAX];  // 0x450
    int16_t rgwGlyphX[FONT_GLYPH_COUNT_MAX];  // 0x650
    int16_t rgwGlyphY[FONT_GLYPH_COUNT_MAX];  // 0x850
    int32_t rgiGlyphTexture[FONT_GLYPH_COUNT_MAX];  // 0xA50
} FontBlock;
#pragma pack(pop)

RECORD_SIZE_CHECK(FontBlockSizeCheck, FontBlock, 0xE50, 3672);

#define TEXT_STATE_DEPTH_MAX 16

#pragma pack(push, 1)
typedef struct TextStateRecord
{
    struct TextStateRecord * pNext;  // 0x00
    FontBlock * pvFont;  // 0x04
    char * strText;  // 0x08
    char bColorFlag;  // 0x0C
    char bDrawFlag;  // 0x0D
    IntPointXY recShadow;  // 0x0E
    char bTextDisabled;  // 0x16
    IntPointXY recText;  // 0x17
    int iUppercaseFlag;  // 0x1F
    int iLowercaseFlag;  // 0x23
    int iScreenClipFlag;  // 0x27
} TextStateRecord;
#pragma pack(pop)

RECORD_SIZE_CHECK(TextStateRecordSizeCheck, TextStateRecord, 0x2B, 55);

// Address: 0x000B9D00
int OpenFontSystem(void);

// Address: 0x0002880C
int CloseFonts(void);

// Address: 0x0002886B
void FreeFont(FontBlock *pvFont);

// Address: 0x000292F7
void BlitRotatedBitmapClipped(int iX, int iY, int iAngle, struct BitmapEntry *pvBitmap);

// Address: 0x00029592
void BlitRotatedBitmap(int iX, int iY, int iAngle, struct BitmapEntry *pvBitmap);

// Address: 0x00029808
void BlitRotatedScaledBitmap(int iX, int iY, int iAngle, int iScale, struct BitmapEntry *pvBitmap);

// Address: 0x00029B0D
void BlitRotatedScaledBitmapClipped(int iX, int iY, int iAngle, int iScale, struct BitmapEntry *pvBitmap);

// Address: 0x0002822A
FontBlock *OpenFont(char *strFileName);

// Address: 0x000B8B68
void FadeSceneToBlack(void);

// Address: 0x000B8B21
int Set3dfxTextState(void *pvUnused, int iFadeValue);

// Address: 0x000BD2F5
void BlitBitmap(int16_t iX, int16_t iY, struct BitmapEntry *pvBitmap);

// Address: 0x000BD5E0
void BlitScaledBitmapTiles(int16_t iX, int16_t iY, int *rgpiBitmapData, float fScaleX, float fScaleY, int iWidth, int iHeight);

// Address: 0x000BD8B9
void BlitScaledBitmap(int16_t iX, int16_t iY, int iSourceWidth, int iSourceHeight, int iWidth, int iHeight, int iUnused, int *rgpiBitmapData);

// Address: 0x000B8C97
void nop_B8C97(int iValue0, int iValue1, char *pvValue2, int iValue3);

// Address: 0x000B86B5
void DrawScreenPointClamped(int iX, int iY, int iAlpha, int iValue3);

// Address: 0x000B8CB4
int GetUnderBlockNumber(int iPositionX, int iPositionZ);

// Address: 0x000B8D7C
void DrawColorIndexQuad(int iX, int iHeight, int iY, int iWidth, unsigned char bColorIndex);

// Address: 0x000B8E06
void DrawColorIndexLine(int iX0, int iY1, int iX1, int iY0, unsigned char bColorIndex);

// Address: 0x000B8EAA
void DrawShadowQuad(int iX, int iHeight, int iY, int iWidth, unsigned char *rgbShadowPalette);

// Address: 0x000B8F3E
void DrawColorIndexVerticalLine(int iX, int iValue1, int iY, int iHeight, unsigned char bColorIndex);

// Address: 0x000BC83E
void DrawColorIndexPoint(int iX, int iY, unsigned char bColorIndex, int iValue3);

// Address: 0x0002CA13
void DrawColorIndexPanelFrame(int iX, int iY, int iWidth, int iHeight);

// Address: 0x0002C8E7
void DrawColorIndexRectangleFrame(int iX, int iY, int iWidth, int iHeight, unsigned char bColorIndex);

// Address: 0x0002C84F
void DrawColorIndexFilledPanel(int iX, int iY, int iWidth, int iHeight, unsigned char bColorIndex);

// Address: 0x000B9F2F
void nop_B9F2F();

// Address: 0x000B9F6A
int ClampTextX(int iX);

// Address: 0x000B9FC6
int ClampTextY(int iY);

// Address: 0x000BA327
void Set3dfxColorIndex(unsigned char bColor);

// Address: 0x000BBB68
void DrawConsoleRule(int iY);

#define SCALED_TEXTURE_DRAW_MODE 0
#define SCALED_TEXTURE_DRAW_FLAG 1

// Address: 0x000BD552
void DrawScaledTexture(int iTexture, int iX, int iY, int iWidth, int iHeight, int iDrawMode, int iDrawFlag);

#pragma pack(push, 1)
typedef struct ScaledTextureDraw
{
    void * pvTextureData;  // 0x00
    IntPointXY recPosition;  // 0x04
    int iWidth;  // 0x0C
    int iHeight;  // 0x10
    int iTextureHeight;  // 0x14
    int iTextureWidth;  // 0x18
    int iDrawFlag;  // 0x1C
    int iDrawMode;  // 0x20
} ScaledTextureDraw;
#pragma pack(pop)

RECORD_SIZE_CHECK(ScaledTextureDrawSizeCheck, ScaledTextureDraw, 0x24, 40);

// Address: 0x000BE9A0
void BlitScaledTexture(ScaledTextureDraw *pvDraw, char *pvDrawTarget, int iBoardWidth, int iBoardHeight);

// Address: 0x000C0AB1
char *PushTextState(FontBlock *pvFont, int iColorFlag, int iDrawFlag, char *strText);

// Address: 0x000C0BD3
int SetTextShadowOffset(int iX, int iY);

// Address: 0x000C0BFE
char *PushText(FontBlock *pvFont, int iMode, int iFlags, char *strText);

#pragma pack(push, 1)
typedef struct TextureSizeClassWeight
{
    float fShare;  // 0x00
    float fChainCount;  // 0x04
} TextureSizeClassWeight;
#pragma pack(pop)

RECORD_SIZE_CHECK(TextureSizeClassWeightSizeCheck, TextureSizeClassWeight, 8, 8);

// Address: 0x000B806D
void AdjustTextureSizeClassWeights(TextureSizeClassWeight *rgSizeWeights);

// Address: 0x000BBA62
int ReadPalette6(unsigned char *rgbPalette);

// Address: 0x000BFEAB
void PrintText(int iX, int iY, char *strFormat, ...);

// Address: 0x000BFE38
void PrintTextRight(int iX, int iY, char *strFormat, ...);

// Address: 0x000BA27F
void RefreshVideo(int iMode);

// Address: 0x000C0C3B
TextStateRecord *PopTextState();

// Address: 0x000C0353
void *MakeShadowPalettes(unsigned char *rgbPalette);

// Address: 0x000BA022
void SetDebugPalette(void);

// Address: 0x000B9F44
void SetStartupPalette(void);

// Address: 0x000BCFCF
int BuildBitmapTiles(char *pvBitmapData, struct BitmapEntry *pvEntry, uint16_t wHeight, uint16_t wWidth, char *strFileName);

// Address: 0x000B8BCC
void SetGraphicsFlag(void);

// Address: 0x001A84FC
extern void *pvVideoPointer1A84FC;

// Address: 0x00200A46
extern int bVideoFlag200A46;

// Address: 0x00200A47
extern int bVideoFlag200A47;

extern int iScreenLinearCopyMode;  // Address: 0x002006D4

// Address: 0x000B89F8
void CloseVideoSystem(void);

// Address: 0x000B8A0D
void RotatePositionByMatrix(int *piPositionX, int *piPositionY, int *piPositionZ, float *rgfMatrix);

// Address: 0x000B8FCB
void nop_B8FCB(int iBytes);

// Address: 0x002006A0
extern char *pvTextBuffer2006A0;

// Address: 0x002006A4
extern FontBlock *pvTextFont2006A4;

// Address: 0x00200CB8
extern char strTextBuffer200CB8[0x400];

// Address: 0x001A6FFE
extern TextStateRecord *pvTextStateChain1A6FFE;

// Address: 0x001A7002
extern int iTextStateDepth1A7002;

// Address: 0x001A6EAE
extern IntPointXY recTextShadow1A6EAE;

// Address: 0x002026BC
extern IntPointYX recTextCursor2026BC;

// Address: 0x002006A8
extern int b3dfxTextClip2006A8;

extern int bTextLowercase2006AC;

// Address: 0x002006B0
extern int bTextUppercase2006B0;

// Address: 0x001A6FCE
extern int iTextClipWidth1A6FCE;

// Address: 0x001A6FD2
extern int iTextLineCount1A6FD2;

// Address: 0x00201DB8
extern unsigned char rgbShadowPalette201DB8[256];

// Address: 0x002022B8
extern unsigned char rgbShadowPalette2022B8[256];

// Address: 0x000C0112
int GetGlyphIndex(char *strCharacter);

// Address: 0x000C0177
void PrintFormattedText(int iX, int iY, char *strFormat, ...);

// Address: 0x000C08DE
int GetTextWidth(char *strFormat, ...);

// Address: 0x000BFF0F
void PrintTextAt(int iX, int iY, char *strFormat, ...);

// Address: 0x000BFBBF
FontBlock *PrintTextAtCursor(char *strFormat, ...);

// Address: 0x000BA4A9
void SetTextDrawColor(void);

// Address: 0x000BA04B
void ResetTextDrawColor(void);

// Address: 0x000BDE12
void DrawGlyph(int iX, int iY, int iCharacter);

// Address: 0x000BFDB7
void PrintCenteredText(int iX, int iY, int iWidth, char *strFormat, ...);

// Address: 0x000B8AD7
void FadeIn(void *pvBuffer);

// Address: 0x000C0622
void SetFadeValue(unsigned char *rgbPalette);

// Address: 0x000C0484
unsigned char *LoadColFile(char *strFileName, unsigned char *rgbPalette);

// Address: 0x000BBAEB
void SetScreenPalette(unsigned char *rgbPalette);

// Address: 0x000C05E5
void SetFullPaletteBuffer(unsigned char *rgbPalette);

// Address: 0x0002D0DD
void BuildTextColorIndex(void);

// Address: 0x000B9289
void BuildFogTables(int iUnused);

// Address: 0x000507E4
void LoadHazeTables(int iSunSkew);

// Address: 0x002009D4
extern char *pvHazeBlockEnd2009D4;

// Address: 0x000BA3A9
void SetIniTextScale(int iUnused);

// Address: 0x000BA3D3
void SetChromakeyValuesFromSubBlock(ResourceSubBlock *pvSubBlock);

// Address: 0x000BA862
int GetTextureRecordPaletteColorKey(int iTextureRecord);

#define FOG_LEVEL_COUNT 64

// Address: 0x001FFEC4
typedef struct FogLevelRecord
{
    unsigned char bFogLevel;  // 0x00
    unsigned char bUnknown01;  // 0x01
    unsigned char bUnknown02;  // 0x02
    unsigned char bUnknown03;  // 0x03
} FogLevelRecord;

RECORD_SIZE_CHECK(FogLevelRecordSizeCheck, FogLevelRecord, 4, 4);

// Address: 0x001FFEC4
extern FogLevelRecord rgFogLevelTable1FFEC4[FOG_LEVEL_COUNT];

// Address: 0x001FFFC4
extern unsigned char rgbFogColors1FFFC4[256];

// Address: 0x001B9C24
extern unsigned char rgbTextColorIndex1B9C24[19];

// Address: 0x000AB7E5
void FadeToBlack(int iDirection);

// Address: 0x000BA570
char *Init3dfxSurface(int iMode, int iFlags);

// Address: 0x000C0D05
int SaveStartupPalette();

// Address: 0x000C0D24
void RestoreStartupPalette();

// Address: 0x000B8BE1
void SetStartupFade(int iDirection);

// Address: 0x000B7A6B
int SetupSceneFog(void);

// Address: 0x001A7006
typedef struct InkColors1A7006
{
    int iLight;  // 0x00
    int iDark;  // 0x04
    int iSelected;  // 0x08
} InkColors1A7006;

// Address: 0x001A7006
extern InkColors1A7006 recInkColors1A7006;

// Address: 0x000B8223
int DrawEffectFlatB8223(int iX, int iY, int iTextureIndex, int iZ, int iAnimationFrame, int iFlags, int iScaleTimes256);

// Address: 0x000B829A
int ShowMarkerB829A(int iX, int iY, unsigned short usMarkerMode, int iZ, int iAnimationFrame, int iFlags, int iScaleTimes256);

// Address: 0x00200A38
extern int16_t wCircleCenterX200A38;

// Address: 0x000B831D
int16_t DrawMapFlatB831D(struct MapFlatRecord *pvFlat);

// Address: 0x000B8405
void DrawTorchLightFlat(int iX, int iY, int iZ);

// Address: 0x000B85CC
void DrawParticleFlatB85CC(struct IncompleteParticleRecord *pvParticle, int iPositionX, int iPositionY, int iPositionZ);

// Address: 0x000B8723
void PlotScreenCirclePointsB8723(int16_t iOffsetX, int16_t iOffsetY);

// Address: 0x000B8899
int DrawScreenCircleB8899(int16_t iCenterX, int16_t iCenterY, int16_t iRadius);

#ifdef __cplusplus
}
#endif

#endif

