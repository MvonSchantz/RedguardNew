#ifndef FXTEX_H
#define FXTEX_H

#include <stdint.h>
#include <stddef.h>

#include "rgport.h"

#include "andyvid.h"

#include "glide.h"

#ifdef __cplusplus
extern "C" {
#endif


#define FXTEX_PATH_SIZE 256

typedef struct
{
    int dwReferenceCount;
    int dwTextureHeight;
    int dwTextureWidth;
    int dwSizeClass;
    int dwTextureIndex;
    int dwOffset20;
    int dwTextureAddress;
    int dwOffset28;
    int dwGroupMask;
    int dwAnimationFrame;
    int dwChainCount;
    int dwAnimationStep;
    int dwAnimationTimer;
    int dwChromakeyValue;
    int dwSourceHeight;
    int dwSourceWidth;
    int dwSourceRowStep;
    int dwSourceColumnStep;
    int dwOffset72;
    int dwOffset76;
    float fltTextureScale;
    float fltScaleS;
    float fltScaleT;
    GrLOD_t iLodClass;
    GrAspectRatio_t iAspectRatio;
    GrTextureFormat_t iTextureFormat;
    GrTexInfo tSourceInfo;
} TextureListRecord;

typedef struct
{
    int16_t wOffset0;
    int16_t wOffset2;
    int16_t wColumnLength;
    int16_t wColumnCount;
    int16_t wOffset8;
    int16_t wOffset10;
    int16_t wOffset12;
    int16_t wChainCount;
    int16_t wFrameCount;
    int16_t wOffset18;
    int16_t wOffset20;
    int16_t wScale;
    int16_t wCompressionMode;
} TextureFileHeader;

#define FXTEX_RECORD_SIZE ((int)sizeof(TextureListRecord))
#define FXTEX_RECORD_COUNT 3400
#define FXTEX_LIST_SIZE ((int)sizeof(ThreedfxTextureList))

#define FXTEX_SIZE_CLASS_COUNT 18

#define FXTEX_MAX_SIZE_CLASS 8
#define FXTEX_SIZE_CLASS_MAX_SIZE 0x80

#define FXTEX_NAME_LENGTH 6
#define FXTEX_NAME_ALPHABET_SIZE 40

#define FXTEX_NAME_RADIX_POWER 102400000

#define FXTEX_NAME_PAD_INDEX 39
#define FXTEX_NAME_PAD_CHARACTER '%'

#define FXTEX_WILDCARD_TAIL "*.bsi"
#define FXTEX_PATTERN_SIZE 36

#define FXTEX_GROUP_DIGITS 3
#define FXTEX_GROUP_NUMBER_SIZE 16
#define FXTEX_GROUP_DIGIT_BASE 49

#define FXTEX_MESSAGE_SIZE 256

#define FXTEX_LIBRARY_HEADER_SIZE 9

#define FXTEX_CHUNK_TAG_FILE 0x46495342
#define FXTEX_CHUNK_TAG_DATA 0x41544144
#define FXTEX_CHUNK_TAG_END 0x20444E45
#define FXTEX_CHUNK_TAG_IMAGE_HEADER 0x44484649
#define FXTEX_CHUNK_TAG_HEADER 0x52444842
#define FXTEX_CHUNK_TAG_COLOR_MAP 0x50414D43
#define FXTEX_CHUNK_TAG_ALPHA_COLORS 0x4C434948
#define FXTEX_CHUNK_TAG_TABLE 0x4C425448

#define FXTEX_IMAGE_HEADER_SIZE 44
#define FXTEX_COLOR_MAP_SIZE 768
#define FXTEX_ALPHA_COLOR_COUNT 128
#define FXTEX_FILE_HEADER_SIZE 26
#define FXTEX_COLUMN_SCRATCH_SIZE 0x20000

#define FXTEX_MAX_TEXTURE_SIZE 256
#define FXTEX_DEFAULT_TEXTURE_SCALE 256

#define FXTEX_COMPRESSION_RAW 0
#define FXTEX_COMPRESSION_COLUMN_TABLE 4
#define FXTEX_COMPRESSION_RUN_LENGTH_TABLE 6

#define FXTEX_ANIMATION_FRAME_TIME 18.2
#define FXTEX_ANIMATION_FRAME_STEP 0.001
#define FXTEX_TEXTURE_SCALE_DIVISOR 0.00390625

#define FXTEX_GLYPH_MASK_SIZE 1024

#define FXTEX_TEXTURE_SCALE 256.0

#define FXTEX_TEXTURE_FORMAT_8BIT 5
#define FXTEX_TEXTURE_FORMAT_16BIT 11

#define FXTEX_RECORD_STATE_ACQUIRED 39

#define FXTEX_ALPHA_OPAQUE 0x8000

#define FXTEX_SIZE_CLASS_TABLE_SIZE (FXTEX_SIZE_CLASS_COUNT + 1)

#define FXTEX_CHAIN_TABLE_SIZE 3400

#if defined(MODERN_WINDOWS) && defined(GLIDE_TEXTURE_MEMORY_MB)
#define FXTEX_TEXTURE_MEMORY_SIZE (GLIDE_TEXTURE_MEMORY_MB * 1024 * 1024)
#else
#define FXTEX_TEXTURE_MEMORY_SIZE 0x200000
#endif

#define FXTEX_EVEN_ODD_BOTH 3

// Address: 0x00205DE4
typedef struct
{
    int dwCount;
    int dwHead;
    int dwTail;
} ThreedfxTextureSizeClass;

// Address: 0x00205EC8
typedef struct
{
    int dwRecord;
    int dwPrev;
    int dwNext;
} ThreedfxTextureChain;

// Address: 0x00205DE4
typedef struct
{
    ThreedfxTextureSizeClass rgSizeClass[FXTEX_SIZE_CLASS_TABLE_SIZE];
    ThreedfxTextureChain rgChain[FXTEX_CHAIN_TABLE_SIZE];
} ThreedfxTextureBindTables;

// Address: 0x002CA2C4
typedef struct
{
    int dwCount;
    TextureListRecord rgRecords[FXTEX_RECORD_COUNT];
} ThreedfxTextureList;

#define FXTEX_CACHE_SIZE 0x48

#define FXTEX_MAX_COLOR 255.0f

#define FXTEX_STATE_DEFAULT 31

#define FXTEX_GROUP_ART_LOAD 30

// Address: 0x002CA2C4
extern ThreedfxTextureList rec3dfxTextureList2CA2C4;

// Address: 0x00205DE4
extern ThreedfxTextureBindTables rec3dfxTextureBindTables205DE4;

extern int dw3dfxCurrentTexture24A9E8;
extern int dw3dfxAnimationFrame24A9F4;

// Address: 0x0024A980
extern int rgdw3dfxTextureCache24A980[FXTEX_SIZE_CLASS_COUNT];

// Address: 0x003311A8
extern int dwTextureFlags3311A8;

// Address: 0x003311AC
typedef struct TextureCounters3311AC
{
    int dwCounter0;  // 0x00
    int dwCounter4;  // 0x04
    int dwCounter8;  // 0x08
} TextureCounters3311AC;

extern TextureCounters3311AC recTextureCounters3311AC;

// Address: 0x002CA27C
typedef struct TextureCounters2CA27C
{
    int dwCounter0;  // 0x00
    int dwCounter4;  // 0x04
    int dwCounter8;  // 0x08
} TextureCounters2CA27C;

extern TextureCounters2CA27C recTextureCounters2CA27C;

// Address: 0x002CA294
typedef struct FxTexColor2CA294
{
    FloatColor recColor;  // 0x00
} FxTexColor2CA294;

extern FxTexColor2CA294 recFxTexColor2CA294;

// Address: 0x002CA2A4
extern float flt3dfxColor2CA2A4;

typedef void (*FXTEX_TEXTURE_UPLOAD)(void *pvTextureInfo, int iHeight, unsigned short *rgwAlphaColors, unsigned char *rgbSource);

// Address: 0x001A8254
extern FXTEX_TEXTURE_UPLOAD pfn3dfxTextureUpload1A8254;

typedef void (*FXTEX_MESSAGE_PRINT)(char *strMessage, int iMessageKind);

// Address: 0x001A8250
extern FXTEX_MESSAGE_PRINT pfn3dfxMessagePrint1A8250;

// Address: 0x001A814C
extern char str3dfxTexturePath1A814C[FXTEX_PATH_SIZE];

// Address: 0x001A8148
extern int b3dfxTexturePathState1A8148;

// Address: 0x001A8144
extern int iTextureListValid1A8144;

// Address: 0x001A813C
extern int iTextureState1A813C;

// Address: 0x001A8140
extern int bTextureWarningState1A8140;

// Address: 0x001A824C
extern int iTextureGroup1A824C;

// Address: 0x001A6FE6
typedef struct FxFlags1A6FE6
{
    int dwFlag0;  // 0x00
    int dwFlag4;  // 0x04
    int dwFlag8;  // 0x08
} FxFlags1A6FE6;

extern FxFlags1A6FE6 recFxFlags1A6FE6;

// Address: 0x000BD918
void AddFontGlyphTexture(void *pvGlyph, FontBlock *pvFont, int iGlyph, char *strFontName);

// Address: 0x000E7FC4
int DeleteTexture(int iRecord);

// Address: 0x000E7D0C
void SetTexturePath(char *strPath);

// Address: 0x000E75D8
int LoadTexture(char *strTextureName, int iFlags);

// Address: 0x000E5F30
void SetTextureChainWeight(int iTexture, int iChainWeight);

// Address: 0x000E72A0
void SetTextureFormat(int iTexture, int iFormat);

// Address: 0x000E5720
int TextureNameHash(char *strTextureName);

// Address: 0x000BE36F
int LoadFlatPaletteTexture(int iFlatColor);

// Address: 0x000BE3FF
char *BuildFlatTextureName(char *strTextureName, int16_t wFlatColor);

// Address: 0x000BE455
int IsAnimationRecordOnTextureRecord(struct AnimationRecord **ppvSegmentRecord, unsigned int dwTextureRecord);

// Address: 0x000BE4A0
int FindTextureIndexByNumber(int iTextureNumber, int iSubNumber);

// Address: 0x000BCF4A
int GetTextureSizeClass(uint16_t wWidth, uint16_t wHeight, int16_t *pwHeightClass, int16_t *pwWidthClass);

// Address: 0x000E56D8
void WriteTextureNameFromHash(char *strTextureName, unsigned int dwHash);

// Address: 0x000E58A4
void BuildTextureGroupName(char *strGroupName, unsigned int dwHash);

// Address: 0x000E5784
int BuildTextureFileName(char *strFileName, unsigned int dwHash);

// Address: 0x000E56D0
FXTEX_MESSAGE_PRINT SetTextureMessagePrint(FXTEX_MESSAGE_PRINT pfnMessagePrint);

// Address: 0x000E65E4
int TakeTextureFromFile(int iFile, int iRecordSize);

// Address: 0x000E5F48
void SetupTextureRecordSize(TextureListRecord *pRecord, int iColumnLength, int iColumnCount);

// Address: 0x000E5948
void BuildTextureColumns(TextureFileHeader *ptHeader, unsigned char *rgbData, int iChain, unsigned char *rgbScratch);

// Address: 0x000E75E0
int AcquireTexture(int iHash, int iFlags);

// Address: 0x000E7690
int OpenTextureLibrary(char *strLibraryName, int iGroupBit);

// Address: 0x000E5B24
void TextureUpload8Bit(void *pvTextureInfo, int iHeight, unsigned short *rgwAlphaColors, unsigned char *rgbSource);

// Address: 0x000E5BE8
void TextureUploadAlpha16Bit(void *pvTextureInfo, int iHeight, unsigned short *rgwAlphaColors, unsigned char *rgbSource);

// Address: 0x000E5D14
void TextureUploadIndexedAlpha16Bit(void *pvTextureInfo, int iHeight, unsigned char *rgbSource, unsigned short *rgwAlphaColors);

// Address: 0x000E5E2C
void TextureUpload16Bit(void *pvTextureInfo, int iHeight, unsigned short *rgwSource, unsigned short *rgwAlphaColors);

// Address: 0x000E6C54
int AcquireTextureRecord(int iHeightClass, int iWidthClass, int iFlags);

// Address: 0x000E7318
int SetupTextureTile(int iRecordIndex, int iSourceHeight, int iHeight, int iSourceWidth, unsigned char *rgbSource, unsigned short *rgwAlphaColors, int iFormat);

// Address: 0x000E7D68
int ResetTextureSystem(int iFlags);

// Address: 0x000E7E1C
void ClearTextureList(void);

// Address: 0x000E7EB0
int ReleaseTexture(int iRecord);

// Address: 0x000E80B8
void BindTextures(void);

// Address: 0x000BE30C
void ReleaseUnreferencedTextures(void);

// Address: 0x000E7818
int ClearTextureGroup(int iGroup);

// Address: 0x000BDAF8
void OpenTextFonts();

// Address: 0x000BDD8A
void CloseTextFonts();

// Address: 0x000E7C30
void *GetTextureRecordTextureData(int iRecord);

// Address: 0x000E7C58
float GetTextureRecordScaleS(int iRecord);

// Address: 0x000E7C6C
float GetTextureRecordScaleT(int iRecord);

// Address: 0x000E7C80
int GetTextureRecordSourceHeight(int iRecord);

// Address: 0x000E7C94
int GetTextureRecordSourceWidth(int iRecord);

// Address: 0x000E9A70
void DownloadTextureMipMap(int iRecord);

// Address: 0x000E9540
int ResizeTextureRecordFormat(int iRecord, int iFormat);

// Address: 0x000E9794
void UploadTextureRecordSource(int iMode, int iRecord, int iX, int iY, int iSourceHeight, int iSourceWidth);

#ifdef __cplusplus
}
#endif

#endif
