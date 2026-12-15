
#include "redguard.h"
#include "xngine.h"

#include "3dlib.h"
#include "3dobjman.h"
#include "3dfx.h"
#include "andyvid.h"
#include "camera.h"
#include "cameraai.h"
#include "candle.h"
#include "codeobj.h"
#include "collide.h"
#include "compass.h"
#include "console.h"
#include "credits.h"
#include "control.h"
#include "disk.h"
#include "effects.h"
#include "fileio.h"
#include "flags.h"
#include "flatobj.h"
#include "fx.h"
#include "camera.h"
#include "fxlights.h"
#include "fxtex.h"
#include "heapman.h"
#include "ini.h"
#include "item.h"
#include "lightobj.h"
#include "log.h"
#include "logbook.h"
#include "main.h"
#include "map.h"
#include "memory.h"
#include "mnuinv.h"
#include "mnumain.h"
#include "mprintf.h"
#include "nodeput.h"
#include "object.h"
#include "particle.h"
#include "parse.h"
#include "physics.h"
#include "player.h"
#include "pvolist.h"
#include "rai.h"
#include "rope.h"
#include "rtx.h"
#include "savegame.h"
#include "session.h"
#include "sky.h"
#include "smacker.h"
#include "speed.h"
#include "system.h"
#include "tables.h"
#include "task.h"
#include "transfer.h"

#include "vector.h"
#include "usermark.h"
#include "world.h"
#include "WatcomEmulation.h"
#include "windows.h"
#include "io.h"
#include "sys/stat.h"
#include "direct.h"
#include <string.h>

// Address: 0x001A366D
int iXngineAmbientLight = 32;

// Address: 0x001A3672
int iXngineScreenScale = 256;

// Address: 0x001A3676
int iXngineGameDetail = 2;

// Address: 0x001A367A
int iXngineResolution1A367A;

// Address: 0x001A367E
int iXngineTextureKbytes;

// Address: 0x001A36AA
int bXngineOpen1A36AA;

// Address: 0x001A36AE
int iUnknown1A36AE;

// Address: 0x001A36E2
int iUnknown1A36E2;

// Address: 0x001DD8A0
IntPoint recUnknown1DD8A0;

// Address: 0x001A36B2
int perhaps_iXngineSceneChanged1A36B2;

// Address: 0x001A36B6
int perhaps_iCameraAngleShake1A36B6;

// Address: 0x001AF220
BitmapEntry *pvPaperGxaBitmap1AF220;

// Address: 0x001A3671
int bWorldSystemOpen1A3671 = TRUE;

// Address: 0x001A6E81
unsigned char bUnknown1A6E81;

// Address: 0x001A6E92
XngineSkyMoveDisable1A6E92 recXngineSkyMoveDisable1A6E92 = { 1, 0 };

// Address: 0x001A6F29
XngineSunColor1A6F29 recXngineSunColor1A6F29 = { { 200.0f, 200.0f, 255.0f } };

// Address: 0x001A6E9E
XngineSkyRotate1A6E9E recXngineSkyRotate1A6E9E = { 3, 60, 3, 60 };

// Address: 0x002009F0
XngineClipPlanes2009F0 recXngineClipPlanes2009F0;

// Address: 0x002009E8
IntPointXY perhaps_recPerspectiveScale2009E8;

// Address: 0x001A365D
XngineSunDirection1A365D recXngineSunDirection1A365D = { 0, 42768, 65536 };

// Address: 0x001A3669
int iXngineSunBrightness1A3669 = 32;

// Address: 0x001A6EE1
XngineScapeWave1A6EE1 recXngineScapeWave1A6EE1 = { -4.0f, 16.0f, 32.0f, 2.0f };

// Address: 0x001A6F0D
XngineSunAngle1A6F0D recXngineSunAngle1A6F0D = { 256, 256, 100.0f };

// Address: 0x001A6F35
XngineSunImageColor1A6F35 recXngineSunImageColor1A6F35 = { { 255.0f, 255.0f, 128.0f } };

// Address: 0x0003474E
// Address: 0x0003474E
void SwitchScreenMode(int iScreenResolution)
{
    LOG_INCOMPLETE_FUNCTION()

    (void)iScreenResolution;
}

// Address: 0x00034BB7
// Address: 0x00034BB7
void DrawRedWorldLine(IntPoint *precPosition0, IntPoint *precPosition1, int iValue3, int iValue4)
{
    LOG_INCOMPLETE_FUNCTION()

    FloatPoint recStart;
    recStart.fltX = (float)precPosition0->iX;
    recStart.fltY = (float)precPosition0->iY;
    recStart.fltZ = (float)precPosition0->iZ;
    FloatPoint recEnd;
    recEnd.fltX = (float)precPosition1->iX;
    recEnd.fltY = (float)precPosition1->iY;
    recEnd.fltZ = (float)precPosition1->iZ;

    Set3dfxColor(255.0f, 0.0f, 0.0f);
    DrawClippedWorldLine(0, 0, iValue3, iValue4, recStart.fltX, recStart.fltY, recStart.fltZ, recEnd.fltX, recEnd.fltY, recEnd.fltZ, 0x437F0000);
}

// Address: 0x001A3659
unsigned char *pvXnginePaletteBuffer1A3659;

// Address: 0x001BB36C
char strXngineArtPath1BB36C[80];

// Address: 0x001DD8AC
int iXngineHazeThicknessFromBackPlane;

// Address: 0x00200A49
unsigned char bXngineFlag200A49;

// Address: 0x00200A4A
unsigned char perhaps_bXngineHazeBackColour200A4A;

// Address: 0x00271000
unsigned char rgbXngineSceneBuffer271000[0x17B250];

// Address: 0x00032E20
// Address: 0x00032E20
void OpenXngine(int iFlags, char *strPaletteFile)
{
    LOG_INCOMPLETE_FUNCTION()

    int iDetail;
    int iBackPlane;

    if (bXngineOpen1A36AA == TRUE)
    {
        return;
    }

    strcpy(strXngineArtPath1BB36C, strPathFXART);
    SetTexturePath(strPathFXART);

    Log("GENERAL.LOG", "OpenXngine( %d, %s ) Initialize the engine", iFlags, strPaletteFile);
    Log("GENERAL.LOG", "OpenXngine( %d, %s ) Initialize lights", iFlags, strPaletteFile);
    ResetStartupLight();
    pvPreLightList20071C = NULL;
    iPreLightListCount200714 = 0;

    Log("GENERAL.LOG", "OpenXngine( %d, %s ) Initialize texture system", iFlags, strPaletteFile);
    Log("GENERAL.LOG", "OpenXngine( %d, %s ) Setting video mode", iFlags, strPaletteFile);
    Log("GENERAL.LOG", "OpenXngine( %d, %s ) Loading the startup palette", iFlags, strPaletteFile);

    if (pvXnginePaletteBuffer1A3659 != NULL)
    {
        FreeMemory(pvXnginePaletteBuffer1A3659);
        pvXnginePaletteBuffer1A3659 = NULL;
    }

    pvXnginePaletteBuffer1A3659 = LoadColFile(strPaletteFile, NULL);
    SetVgaPaletteBlack();
    InitPaletteColors(NULL);
    AddPaletteColorsUnchecked(pvXnginePaletteBuffer1A3659, 0x100);
    SetFadeValue(pvXnginePaletteBuffer1A3659);

    iDetail = atoi_(ReadIniFileString("system.ini", "xngine", "detail"));
    Log("GENERAL.LOG", "OpenXngine( %d, %s ) Setting engine detail to %d", iFlags, strPaletteFile, iDetail);
    SetIniTextScale(atoi_(ReadIniFileString("system.ini", "xngine", "detail")));

    Log("GENERAL.LOG", "OpenXngine( %d, %s ) Setting up shader and hazer", iFlags, strPaletteFile);
    iXngineAmbientLightSHL8 = iXngineAmbientLight << 8;
    recXngineClipPlanes2009F0.iFrontPlaneSHL8 = atoi_(ReadIniFileString("system.ini", "xngine", "front_plane")) << 8;
    recXngineClipPlanes2009F0.iBackPlaneSHL8 = atoi_(ReadIniFileString("system.ini", "xngine", "back_plane")) << 8;
    BuildFogTables(0);
    iBackPlane = recXngineClipPlanes2009F0.iBackPlaneSHL8 >> 8;
    iXngineHazeThicknessFromBackPlane = iBackPlane - atoi_(ReadIniFileString("system.ini", "xngine", "haze_depth"));

    Log("GENERAL.LOG", "OpenXngine( %d, %s ) Generating tables", iFlags, strPaletteFile);
    GenerateTables();
    GenerateDivideTable();

    recCameraState1DE95C.recSceneState.recPosition.iX = 2560000;
    recCameraState1DE95C.recSceneState.recPosition.iY = 2560000;
    recCameraState1DE95C.recSceneState.recPosition.iZ = 2560000;
    recCameraState1DE95C.recSceneState.recAngle.iX = 0;
    recCameraState1DE95C.recSceneState.recAngle.iY = 0;
    recCameraState1DE95C.recSceneState.recAngle.iZ = 0;
    bXngineFlag200A49 = FALSE;

    PushLogMode(1);
    Log("BITMAP.LOG", "Opening PAPER.GXA");
    PopLogMode();
    pvPaperGxaBitmap1AF220 = OpenBitmap("SYSTEM\\PAPER.GXA", rgbStartupPalette201FB8);

    SwitchScreenMode(iScreenResolution);

    bXngineOpen1A36AA = TRUE;

    Log("GENERAL.LOG", "OpenXngine( %d, %s ) Finished", iFlags, strPaletteFile);
}

// Address: 0x002009D0
int iXngineAmbientLightSHL8;


// Address: 0x001DD8B0
int iRenderWidth1DD8B0;

// Address: 0x001DD8B4
int iRenderHeight1DD8B4;

// Address: 0x001DD8B8
int iRenderHalfWidth1DD8B8;

// Address: 0x001DD8C4
int iRenderHalfHeight1DD8C4;

// Address: 0x001A3682
int rgiRenderWidth1A3682[5] = { 200, 400, 200, 225, 500 };

// Address: 0x001A3696
int rgiRenderHeight1A3696[5] = { 170, 408, 340, 408, 510 };

// Address: 0x00034651
int SetScreenSize(int iScreenResolution, int iScreenScale)
{
    LOG_INCOMPLETE_FUNCTION()

    Log("GENERAL.LOG", "SetScreenSize( %ld, %ld )", iScreenResolution, iScreenScale);

    iRenderHalfWidth1DD8B8 = (iScreenScale * (recScreenGeometry2006DC.iHeight / 2)) >> 8;
    iRenderHalfHeight1DD8C4 = (iScreenScale * (recScreenGeometry2006DC.iWidth / 2)) >> 8;
    iRenderWidth1DD8B0 = (iScreenScale * rgiRenderWidth1A3682[iScreenResolution]) >> 8;
    iRenderHeight1DD8B4 = (iScreenScale * rgiRenderHeight1A3696[iScreenResolution]) >> 8;

    if (iRenderWidth1DD8B0 > recScreenGeometry2006DC.iHeight)
    {
        iRenderWidth1DD8B0 = recScreenGeometry2006DC.iHeight;
    }

    if (iRenderHeight1DD8B4 > recScreenGeometry2006DC.iWidth)
    {
        iRenderHeight1DD8B4 = recScreenGeometry2006DC.iWidth;
    }

    iXngineScreenScale = iScreenScale;

    return Log("GENERAL.LOG", "SetScreenSize( %d, %d ) Finished", iScreenResolution, iScreenScale);
}

// Address: 0x00033118
void CloseXnGine(void)
{
    LOG_INCOMPLETE_FUNCTION()

    if (bXngineOpen1A36AA != FALSE)
    {
        FreeLinkedChain(pvPaperGxaBitmap1AF220);
        Close3dfxBoard();
        pvPaperGxaBitmap1AF220 = NULL;
        bXngineOpen1A36AA = FALSE;
    }
}

// Address: 0x00033159
// Address: 0x00033159
void RestartXngine()
{
    LOG_INCOMPLETE_FUNCTION()

    int iBackPlane;

    if (bXngineOpen1A36AA != FALSE)
    {
        SetIniTextScale(atoi_(ReadIniFileString("system.ini", "xngine", "detail")));
        iXngineAmbientLightSHL8 = iXngineAmbientLight << 8;
        iBackPlane = recXngineClipPlanes2009F0.iBackPlaneSHL8 >> 8;
        iXngineHazeThicknessFromBackPlane = iBackPlane - atoi_(ReadIniFileString("system.ini", "xngine", "haze_depth"));
        bXngineFlag200A49 = FALSE;
        SetScreenSize(iScreenResolution, iXngineScreenScale);
    }
}

// Address: 0x00034403
void RenderScene()
{
    LOG_INCOMPLETE_FUNCTION()

    int iResult;
    IntPoint recPosition;
    int iWidth;
    int iHeight;
    float fRadius;
    float fDepthScale;
    float fRadiusDepthScale;

    iResult = 0;

    BindTextures();

    if (perhaps_bConsoleActive1A1E0B == 0)
    {
        iUnknown1A36AE = 0;

        Log("GENERAL.LOG", "RenderScene() Entry");

        if (bWorldSystemOpen1A3671 == 1 && bUnknown1A6E81 == 0)
        {
            Log("GENERAL.LOG", "RenderScene() Adding scape");
            UpdateCameraSystems();
            iResult = AddSceneScapeB7FB2();
        }

        if (iResult == 0 && bUnknown1A6E81 == 0)
        {
            Log("GENERAL.LOG", "RenderScene() Primary ProcessScene");
            iResult = FlushRenderBuffer(2);
        }

        if (bFxLightFlag1A5B7C != 0)
        {
            if (pvRtxLightRecord1A6F41 != NULL)
            {
                recPosition.iX = (int)((double)pvRtxLightRecord1A6F41->recPosition.iX - rec3dfxCameraPosition2CA268.recPosition.fltX);
                recPosition.iY = (int)((double)pvRtxLightRecord1A6F41->recPosition.iY - rec3dfxCameraPosition2CA268.recPosition.fltY);
                recPosition.iZ = (int)((double)pvRtxLightRecord1A6F41->recPosition.iZ - rec3dfxCameraPosition2CA268.recPosition.fltZ);

                RotateVectorByMatrix(&recPosition.iX, &recPosition.iY, &recPosition.iZ, rgflt3dfxCameraMatrix2C2208);

                if (recXngineClipPlanes2009F0.iFrontPlaneSHL8 / 256 < recPosition.iZ)
                {
                    fDepthScale = 2.0f / (float)recPosition.iZ;
                    recPosition.iX = (int)((float)recPosition.iX * flt3dfxHalfWidth2CA258 * fDepthScale * flt3dfxHeightOverWidth2C2200);
                    recPosition.iY = (int)((float)recPosition.iY * flt3dfxHalfHeight2CA25C * fDepthScale);
                    recPosition.iX = (int)((float)recPosition.iX + flt3dfxCenterX2C21F8);
                    recPosition.iY = (int)((float)recPosition.iY + flt3dfxCenterY2C21FC);

                    fRadius = (float)pvRtxLightRecord1A6F41->wRadius;
                    fRadiusDepthScale = 2.0f / (float)recPosition.iZ;
                    iWidth = (int)(fRadius * flt3dfxHalfWidth2CA258 * fRadiusDepthScale * flt3dfxHeightOverWidth2C2200);

                    iHeight = (int)(0.0f * flt3dfxHalfHeight2CA25C * fRadiusDepthScale);

                    DrawScreenCircleB8899((int16_t)recPosition.iX, (int16_t)recPosition.iY, (int16_t)iWidth);
                }
            }
        }

        if (iResult == 0 && bUnknown1A6E81 == 0)
        {
            Log("GENERAL.LOG", "RenderScene() Exit, first render Ok");
        }
    }
}

// Address: 0x000B7FB2
// Address: 0x000B7FB2
int AddSceneScapeB7FB2()
{
    LOG_INCOMPLETE_FUNCTION()

    SetScapeHaze(recXngineScapeWave1A6EE1.fScapeShift);

    if (recXngineScapeWave1A6EE1.fWaveAmplitude != 0.0f)
    {
        SetDrawWindowParameters(1.0f, recXngineScapeWave1A6EE1.fWaveAmplitude, (int)recXngineScapeWave1A6EE1.fWaveSpeed, (int)recXngineScapeWave1A6EE1.fWaveFrequency);
    }
    else
    {
        SetDrawWindowParameters(0.0f, 0.0f, 0, 0);
    }

    SetBoardBlendState();

    return 0;
}

// Address: 0x00034D99
int ProcessScene()
{
    LOG_INCOMPLETE_FUNCTION()

    RopeRecord *pvRope;
    MapStaticRecord *pvStatic;
    ObjectRecord *pvObject;
    MapLightRecord *pvLight;
    MapFlatRecord *pvFlat;
    CodeRecord *pvCode;
    ObjectRecord *pvCodeObject;
    int iAnimationRecordIndex;

    pvRope = pvMapRopeChain1A41D7;
    pvStatic = recMapSystemState1A37AE.pvStaticChainHead;
    pvObject = recMapSystemState1A37AE.pvMapChainHead;
    pvLight = recMapSystemState1A37AE.pvLightChainHead;
    pvFlat = recMapSystemState1A37AE.pvFlatChainHead;
    pvCode = recMapSystemState1A37AE.pvCodeChainHead;

    iUnknown1A36AE = 1;

    SetupSceneFog();
    ClearRenderCounters();

    if (iXngineSunBrightness1A3669 > 0)
    {
        recEffectDrawLight2009F8.recPosition.iX = recXngineSunDirection1A365D.iX;
        recEffectDrawLight2009F8.recPosition.iY = recXngineSunDirection1A365D.iY;
        recEffectDrawLight2009F8.recPosition.iZ = recXngineSunDirection1A365D.iZ;
        recEffectDrawLight2009F8.recColor.wRed = (int)recXngineSunColor1A6F29.recColor.fltRed;
        recEffectDrawLight2009F8.recColor.wGreen = (int)recXngineSunColor1A6F29.recColor.fltGreen;
        recEffectDrawLight2009F8.recColor.wBlue = (int)recXngineSunColor1A6F29.recColor.fltBlue;
        recEffectDrawLight2009F8.wIntensity = iXngineSunBrightness1A3669;
        recEffectDrawLight2009F8.wRadius = 0;
        PushLightRecord(&recEffectDrawLight2009F8, 1);
    }

    while (pvRope != NULL)
    {
        RunRopeScenePass(pvRope, 1);
        pvRope = pvRope->pvMapChainNext;
    }

    while (pvObject != NULL)
    {
        if (pvObject->bHidden == 0 && pvObject->bDead == 0)
        {
            if (pvObject->b3DArtObject == 1)
            {
                if (pvObject->pv3DArtFrame != NULL && pvObject->pvAnimationBlock != NULL && pvObject->bUnknown23A == 0)
                {
                    DrawObjectAnimationFrame(pvObject);
                }
            }
            else if (pvObject->wCharacterAnimationHandle != -1 && pvObject->pv3DArtFrame != NULL && pvObject->pvAnimationBlock != NULL && pvObject->bUnknown23A == 0)
            {
                DrawObjectAnimationFrame(pvObject);
            }

            if (pvObject->bUnknown23A == 0)
            {
                DrawObjectFlatBC8BB(pvObject);
            }
        }

        pvObject = pvObject->pLast;
    }

    if (iPvoEntryCount1A73BE != 0)
    {
        DrawFrameObjectAnimations();
    }
    else
    {
        while (pvStatic != NULL)
        {
            DrawAnimationFrame(pvStatic->pvAnimation, 0);
            pvStatic = pvStatic->pLast;
        }
    }

    for (iAnimationRecordIndex = 0; iAnimationRecordIndex < perhaps_iXngineSceneChanged1A36B2; ++iAnimationRecordIndex)
    {
        DrawAnimationFrame(&rgAnimationRecordPool1BB40C[iAnimationRecordIndex], 0);
    }

    if (bFxLightFlag1A5B7C == 0)
    {
        while (pvCode != NULL)
        {
            if (pvCode->pvLightBlock != NULL)
            {
                pvCodeObject = OpenCodeRecord(pvCode);
                DrawCodeRecordLight8446F(pvCodeObject);
                CloseCodeRecord(pvCodeObject, pvCode);
            }

            pvCode = pvCode->pLast;
        }
    }

    while (pvFlat != NULL)
    {
        DrawMapFlatB831D(pvFlat);
        pvFlat = pvFlat->pLast;
    }

    DrawParticleSceneBEF57();

    if (bFxLightFlag1A5B7C != 0)
    {
        while (pvLight != NULL)
        {
            PushLightRecord((IncompleteLightRecord *)pvLight, 0);
            pvLight = (MapLightRecord *)pvLight->ptrLastChain;
        }
    }

    DrawEffects();

    return ShowDebugNodeMarkers84EDC();
}

// Address: 0x0003551F
// Address: 0x0003551F
void XngineAddSceneModel()
{
    LOG_INCOMPLETE_FUNCTION()

    AnimationRecord *pvAnimation;

    if (iUnknown1A36E2 == 0)
    {
        return;
    }

    pvAnimation = XngineNextAnimationRecord();

    SetIdentityMatrix(pvAnimation->rgfltMatrix2C);
    RotateMatrixY(pvAnimation->rgfltMatrix2C, 0);
    RotateMatrixX(pvAnimation->rgfltMatrix2C, 0);
    RotateMatrixZ(pvAnimation->rgfltMatrix2C, 0);

    pvAnimation->pvSubBlock = GetResourceSubBlockByName("3DART\\CYSWD3.3D");
    pvAnimation->recPosition.fltX = (float)recUnknown1DD8A0.iX;
    pvAnimation->recPosition.fltY = (float)recUnknown1DD8A0.iY;
    pvAnimation->recPosition.fltZ = (float)recUnknown1DD8A0.iZ;
}

// Address: 0x00035101
void SmoothGlideCamera()
{
    LOG_INCOMPLETE_FUNCTION()

    int iAngle;
    int iTargetAngle;
    int iAngleStep;
    CameraGlideVector recGlidePosition;
    CameraGlideVector recGlideAngles;
    FloatPoint recCameraPosition;
    FloatPoint recCameraAngles;
    FloatPoint recSmoothedPosition;
    XngineSceneState1DE984 recScapePosition;

    if (rec3dfxCameraPosition2CA268.recPosition.fltX < 0.0f)
    {
        rec3dfxCameraPosition2CA268.recPosition.fltX = 0.0f;
    }
    else if (rec3dfxCameraPosition2CA268.recPosition.fltX > 65535.0f)
    {
        rec3dfxCameraPosition2CA268.recPosition.fltX = 65535.0f;
    }

    if (rec3dfxCameraPosition2CA268.recPosition.fltZ < 0.0f)
    {
        rec3dfxCameraPosition2CA268.recPosition.fltZ = 0.0f;
    }
    else if (rec3dfxCameraPosition2CA268.recPosition.fltZ > 65535.0f)
    {
        rec3dfxCameraPosition2CA268.recPosition.fltZ = 65535.0f;
    }

    if (CameraSmoothingGate() == TRUE && iSn == 0 && bCameraGlideMoveActive1A36D6 == 1)
    {
        recGlidePosition = recCameraGlidePosition1A36BA;
        recGlideAngles = recCameraGlideAngles1A36CA;

        recGlideSmoothTargetPosition1DD87C.fltX = (float)((double)recCameraState1DE95C.recSceneState.recPosition.iX * XNGINE_SCENE_POSITION_SCALE);
        recGlideSmoothTargetPosition1DD87C.fltY = (float)((double)recCameraState1DE95C.recSceneState.recPosition.iY * XNGINE_SCENE_POSITION_SCALE);
        recGlideSmoothTargetPosition1DD87C.fltZ = (float)((double)recCameraState1DE95C.recSceneState.recPosition.iZ * XNGINE_SCENE_POSITION_SCALE);

        recCameraPosition = rec3dfxCameraPosition2CA268.recPosition;
        recSmoothedPosition.fltX = (recGlideSmoothTargetPosition1DD87C.fltX - recCameraPosition.fltX) * recGlidePosition.fltX + recCameraPosition.fltX;
        recSmoothedPosition.fltY = (recGlideSmoothTargetPosition1DD87C.fltY - recCameraPosition.fltY) * recGlidePosition.fltY + recCameraPosition.fltY;
        recSmoothedPosition.fltZ = (recGlideSmoothTargetPosition1DD87C.fltZ - recCameraPosition.fltZ) * recGlidePosition.fltZ + recCameraPosition.fltZ;

        recScapePosition.recPosition.iX = (int)(recSmoothedPosition.fltX * XNGINE_SCENE_FIXED_SCALE);
        recScapePosition.recPosition.iY = (int)(recSmoothedPosition.fltY * XNGINE_SCENE_FIXED_SCALE);
        recScapePosition.recPosition.iZ = (int)(recSmoothedPosition.fltZ * XNGINE_SCENE_FIXED_SCALE);
        CameraScapeLimit(&recScapePosition);

        rec3dfxCameraPosition2CA268.recPosition.fltX = (float)(recScapePosition.recPosition.iX / 256);
        rec3dfxCameraPosition2CA268.recPosition.fltY = (float)(recScapePosition.recPosition.iY / 256);
        rec3dfxCameraPosition2CA268.recPosition.fltZ = (float)(recScapePosition.recPosition.iZ / 256);

        recCameraAngles.fltX = (float)i3dfxCameraAngleX2C21EC;
        recCameraAngles.fltY = (float)i3dfxCameraAngleY2CA274;
        recCameraAngles.fltZ = (float)i3dfxCameraAngleZ2CA264;
        recGlideSmoothTargetAngle1DD894.fltX = (float)recCameraState1DE95C.recSceneState.recAngle.iX;
        recGlideSmoothTargetAngle1DD894.fltY = (float)recCameraState1DE95C.recSceneState.recAngle.iY;
        recGlideSmoothTargetAngle1DD894.fltZ = (float)recCameraState1DE95C.recSceneState.recAngle.iZ;

        iTargetAngle = (int)recGlideSmoothTargetAngle1DD894.fltX;
        iAngle = (int)recCameraAngles.fltX;
        iAngleStep = (int)(-(float)AngleDifference(iAngle, iTargetAngle) * recGlideAngles.fltY);
        recCameraState1DE95C.recSceneState.recAngle.iX = (i3dfxCameraAngleX2C21EC + iAngleStep) & 0x7FF;

        iTargetAngle = (int)recGlideSmoothTargetAngle1DD894.fltY;
        iAngle = (int)recCameraAngles.fltY;
        iAngleStep = (int)(-(float)AngleDifference(iAngle, iTargetAngle) * recGlideAngles.fltX);
        recCameraState1DE95C.recSceneState.recAngle.iY = (i3dfxCameraAngleY2CA274 + iAngleStep) & 0x7FF;

        iTargetAngle = (int)recGlideSmoothTargetAngle1DD894.fltZ;
        iAngle = (int)recCameraAngles.fltZ;
        iAngleStep = (int)(-(float)AngleDifference(iAngle, iTargetAngle) * recGlideAngles.fltZ);
        recCameraState1DE95C.recSceneState.recAngle.iZ = (i3dfxCameraAngleZ2CA264 + iAngleStep) & 0x7FF;
    }
    else
    {
        rec3dfxCameraPosition2CA268.recPosition.fltX = (float)(recCameraState1DE95C.recSceneState.recPosition.iX / 256);
        rec3dfxCameraPosition2CA268.recPosition.fltY = (float)(recCameraState1DE95C.recSceneState.recPosition.iY / 256);
        rec3dfxCameraPosition2CA268.recPosition.fltZ = (float)(recCameraState1DE95C.recSceneState.recPosition.iZ / 256);
        iSn = 0;
        dwCameraGlideSmoothMarker1A36DE = 0;
    }

    bCameraGlideMoveActive1A36D6 = 0;
    iPan = 0;
}

// Address: 0x00033D62
// Address: 0x00033D62
struct EffectRecord *AddFlatEffectAtObject(struct ObjectRecord *pvObject, int iValue)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPoint *precPosition = OffsetPositionTowardCamera(&pvObject->recPosition, 2048);

    return AddFlatEffect(pvObject, precPosition->iX,
        pvObject->recPosition.iY + (pvObject->recSize.recMax.iY << 8) + 1536, precPosition->iZ, 0, iValue, 1);
}

// Address: 0x001DD87C
FloatPoint recGlideSmoothTargetPosition1DD87C;

// Address: 0x001DD894
FloatPoint recGlideSmoothTargetAngle1DD894;

// Address: 0x001DD8C8
IntPoint recXngineAngle1DD8C8;


// Address: 0x001BB40C
AnimationRecord rgAnimationRecordPool1BB40C[XNGINE_ANIMATION_RECORD_COUNT];

// Address: 0x00035077
// Address: 0x00035077
AnimationRecord *XngineNextAnimationRecord()
{
    LOG_INCOMPLETE_FUNCTION()

    AnimationRecord *pvRecord;

    if (perhaps_iXngineSceneChanged1A36B2 >= XNGINE_ANIMATION_RECORD_COUNT)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "xngine.c");
        SysExit(35);
        return NULL;
    }

    pvRecord = &rgAnimationRecordPool1BB40C[perhaps_iXngineSceneChanged1A36B2];
    perhaps_iXngineSceneChanged1A36B2++;
    memset(pvRecord, 0, sizeof(AnimationRecord));
    InitAnimationRecord(pvRecord);

    return pvRecord;
}
