#ifndef XNGINE_H
#define XNGINE_H

#include "system.h"

#include "3dlib.h"

struct ObjectRecord;

struct EffectRecord;

#ifdef __cplusplus
extern "C" {
#endif


extern int iXngineAmbientLight;  // Address: 0x001A366D
extern int iXngineScreenScale;  // Address: 0x001A3672
extern int iXngineGameDetail;  // Address: 0x001A3676
extern int iXngineResolution1A367A;  // Address: 0x001A367A
extern int iXngineTextureKbytes;  // Address: 0x001A367E
// Address: 0x001A6E92
typedef struct XngineSkyMoveDisable1A6E92
{
    int iSkyMove;  // 0x00
    int iSkyDisable;  // 0x04
} XngineSkyMoveDisable1A6E92;

extern XngineSkyMoveDisable1A6E92 recXngineSkyMoveDisable1A6E92;

// Address: 0x001A6F29
typedef struct XngineSunColor1A6F29
{
    FloatColor recColor;  // 0x00
} XngineSunColor1A6F29;

extern XngineSunColor1A6F29 recXngineSunColor1A6F29;

// Address: 0x001A365D
typedef IntPoint XngineSunDirection1A365D;
RECORD_SIZE_CHECK(XngineSunDirection1A365DSizeCheck, XngineSunDirection1A365D, 12, 12);

extern XngineSunDirection1A365D recXngineSunDirection1A365D;

// Address: 0x001A3669
extern int iXngineSunBrightness1A3669;

// Address: 0x001A6EE1
typedef struct XngineScapeWave1A6EE1
{
    float fScapeShift;  // 0x00
    float fWaveAmplitude;  // 0x04
    float fWaveSpeed;  // 0x08
    float fWaveFrequency;  // 0x0C
} XngineScapeWave1A6EE1;

extern XngineScapeWave1A6EE1 recXngineScapeWave1A6EE1;

// Address: 0x001A6F0D
typedef struct XngineSunAngle1A6F0D
{
    int iAngle;  // 0x00
    int iSkew;  // 0x04
    float fScale;  // 0x08
} XngineSunAngle1A6F0D;

extern XngineSunAngle1A6F0D recXngineSunAngle1A6F0D;

// Address: 0x001A6F35
typedef struct XngineSunImageColor1A6F35
{
    FloatColor recColor;  // 0x00
} XngineSunImageColor1A6F35;

extern XngineSunImageColor1A6F35 recXngineSunImageColor1A6F35;

// Address: 0x001A6E9E
typedef struct XngineSkyRotate1A6E9E
{
    int iXRotateTemp;  // 0x00
    int iYRotateTemp;  // 0x04
    int iXRotate;  // 0x08
    int iYRotate;  // 0x0C
} XngineSkyRotate1A6E9E;

extern XngineSkyRotate1A6E9E recXngineSkyRotate1A6E9E;

// Address: 0x002009F0
typedef struct XngineClipPlanes2009F0
{
    int iBackPlaneSHL8;  // 0x00
    int iFrontPlaneSHL8;  // 0x04
} XngineClipPlanes2009F0;

extern XngineClipPlanes2009F0 recXngineClipPlanes2009F0;

// Address: 0x002009E8
extern IntPointXY perhaps_recPerspectiveScale2009E8;

// Address: 0x001DE984
typedef struct XngineSceneState1DE984
{
    IntPoint recPosition;  // 0x00
    IntPoint recAngle;  // 0x0C
} XngineSceneState1DE984;

// Address: 0x00271000
extern unsigned char rgbXngineSceneBuffer271000[0x17B250];

// Address: 0x0003474E
void SwitchScreenMode(int iScreenResolution);

// Address: 0x00034BB7
void DrawRedWorldLine(IntPoint *precPosition0, IntPoint *precPosition1, int iValue3, int iValue4);

// Address: 0x00032E20
void OpenXngine(int iFlags, char *strPaletteFile);

// Address: 0x00033118
void CloseXnGine(void);

// Address: 0x00033159
void RestartXngine();

// Address: 0x001A36AA
extern int bXngineOpen1A36AA;

// Address: 0x001A36AE
extern int iUnknown1A36AE;

// Address: 0x001A6E81
extern unsigned char bUnknown1A6E81;

// Address: 0x001AF220
extern BitmapEntry *pvPaperGxaBitmap1AF220;

// Address: 0x001A3671
extern int bWorldSystemOpen1A3671;

// Address: 0x001A3659
extern unsigned char *pvXnginePaletteBuffer1A3659;

// Address: 0x001BB36C
extern char strXngineArtPath1BB36C[80];

// Address: 0x001DD8AC
extern int iXngineHazeThicknessFromBackPlane;

// Address: 0x00200A49
extern unsigned char bXngineFlag200A49;

// Address: 0x00200A4A
extern unsigned char perhaps_bXngineHazeBackColour200A4A;

// Address: 0x001A36B6
extern int perhaps_iCameraAngleShake1A36B6;

// Address: 0x001A36B2
extern int perhaps_iXngineSceneChanged1A36B2;

// Address: 0x002009D0
extern int iXngineAmbientLightSHL8;

extern int iRenderWidth1DD8B0;  // Address: 0x001DD8B0
extern int iRenderHeight1DD8B4;  // Address: 0x001DD8B4
extern int iRenderHalfWidth1DD8B8;  // Address: 0x001DD8B8
extern int iRenderHalfHeight1DD8C4;  // Address: 0x001DD8C4

extern int rgiRenderWidth1A3682[5];
extern int rgiRenderHeight1A3696[5];

// Address: 0x00034651
int SetScreenSize(int iScreenResolution, int iScreenScale);

// Address: 0x00034403
void RenderScene();

// Address: 0x000B7FB2
int AddSceneScapeB7FB2();

// Address: 0x00034D99
int ProcessScene();

// Address: 0x00035101
void SmoothGlideCamera();

// Address: 0x00033D62
struct EffectRecord *AddFlatEffectAtObject(struct ObjectRecord *pvObject, int iValue);

// Address: 0x001DD87C
extern FloatPoint recGlideSmoothTargetPosition1DD87C;

// Address: 0x001DD894
extern FloatPoint recGlideSmoothTargetAngle1DD894;

// Address: 0x001DD8C8
extern IntPoint recXngineAngle1DD8C8;

// Address: 0x0017AA74
#define XNGINE_SCENE_POSITION_SCALE (1.0 / 256.0)
#define XNGINE_SCENE_FIXED_SCALE 256.0

#define XNGINE_ANIMATION_RECORD_COUNT 900

// Address: 0x001BB40C
extern AnimationRecord rgAnimationRecordPool1BB40C[XNGINE_ANIMATION_RECORD_COUNT];

// Address: 0x00035077
AnimationRecord *XngineNextAnimationRecord();

// Address: 0x0003551F
void XngineAddSceneModel();

// Address: 0x001A36E2
extern int iUnknown1A36E2;

// Address: 0x001DD8A0
extern IntPoint recUnknown1DD8A0;

#ifdef __cplusplus
}
#endif

#endif
