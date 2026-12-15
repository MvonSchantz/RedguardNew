
#include "redguard.h"
#include "camera.h"

#include "3dfx.h"
#include "cameraai.h"
#include "collide.h"
#include "combat.h"
#include "control.h"
#include "debug.h"
#include "err.h"
#include "gentask.h"
#include "ini.h"
#include "log.h"
#include "main.h"
#include "mapfam.h"
#include "memory.h"
#include "object.h"
#include "player.h"
#include "rai.h"
#include "rope.h"
#include "speed.h"
#include "task.h"
#include "vector.h"
#include "WatcomEmulation.h"
#include "xngine.h"

#include <io.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Address: 0x0003D770
static IntPoint recZeroPosition3D770 = { 0, 0, 0 };

// Address: 0x001A3839
ObjectRecord *pvCameraObject1A3839;

// Address: 0x001A36DA
int bCameraScapeClamp1A36DA;

// Address: 0x001A383D
int iScreenResolution = 1;

// Address: 0x001A384D
int iPlayerControlActive1A384D;

// Address: 0x001A36BA
CameraGlideVector recCameraGlidePosition1A36BA = { 0.2f, 0.2f, 0.2f };

// Address: 0x001A36CA
CameraGlideVector recCameraGlideAngles1A36CA = { 0.1f, 0.1f, 0.1f };

// Address: 0x001A3835
float fCameraProxUp = 90.0f;

// Address: 0x001DE4B4
CameraModeRecord rgrecCameraMode1DE4B4[CAMERA_MODE_COUNT];

// Address: 0x001DE434
char strCameraTrace1DE434[128];

// Address: 0x001DE2B4
char strOperatorDepth[384];

// Address: 0x001DE92C
CameraPositionOffset recCameraRopeBelowAim1DE92C;

// Address: 0x001DE948
CameraPositionOffset recCameraRopeAboveAim1DE948;

// Address: 0x001DE93C
int iCameraMode1DE93C;

// Address: 0x001DE9C0
CameraPlayerControlInc1DE9C0 recCameraPlayerControlInc1DE9C0;

// Address: 0x001DE95C
CameraState1DE95C recCameraState1DE95C;

// Address: 0x001DE8A4
CameraParameterSet1DE8A4 recCameraParameterSet1DE8A4;

// Address: 0x001DE938
int iCameraMaxAngularVelocity;

// Address: 0x001DE940
int iCameraStaticRopeThreshold;

// Address: 0x001DE944
int iCameraMaxXAngle;

// Address: 0x001DE954
int iCameraMinXAngle;

// Address: 0x001DE958
int iNegativeCameraMaxYVel;

// Address: 0x001DE920
CameraPositionOffset recCameraScratchPosition1DE920;

// Address: 0x001A36C6
int iSn;

// Address: 0x001A36D6
int bCameraGlideMoveActive1A36D6;

// Address: 0x001A36DE
int dwCameraGlideSmoothMarker1A36DE;

// Address: 0x001A3845
int16_t bCameraScriptActive1A3845;

// Address: 0x001A3847
int dwCameraScriptDepth1A3847;

// Address: 0x001A384B
int16_t bCameraModeLock1A384B;

// Address: 0x001A3841
int dwSvfMarker1A3841;

// Address: 0x001A3831
int dwCameraModeChanged1A3831;

// Address: 0x001A3851
int16_t bCameraRopeModeSelected1A3851;

// Address: 0x00160008
int iScriptRunFramesElapsed;

CameraPanState recCameraObjPanState1F0060;
CameraPanState recCameraObjPanLocState1F00B0;
CameraPanStateBase recCameraPlayerPanState1F0124;

CameraAngleOffset recLookAngles1F0100;
CameraPositionOffset recLookTargetOffset1F010C;
CameraAngleOffset recLookAngleDelta1F0118;

// Address: 0x001A4E0F
int iCamposFileIndex1A4E0F;

static int CameraFloorDivideBy256(int iValue)
{
    LOG_INCOMPLETE_FUNCTION()

    int iSign = iValue >> 31;

    return (iValue - ((iSign << 8) + (iSign & 1))) >> 8;
}

// Address: 0x0003D829
void ForceCameraMode(unsigned char bCameraMode)
{
    LOG_INCOMPLETE_FUNCTION()

    sprintf(strCameraTrace1DE434, "forceCamMode");
    recCameraState1DE95C.pvMode = &rgrecCameraMode1DE4B4[bCameraMode];
    iCameraMode1DE93C = bCameraMode;
}

// Address: 0x0003D876
int DistanceObjectToCameraPosition(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPoint recDelta;

    SubtractVectors((int *)&recDelta, (int *)GetMapPositionBlock(pvObject), (int *)&recCameraState1DE95C.recSceneState.recPosition);

    return Distance(recDelta.iX, recDelta.iY, recDelta.iZ) >> 8;
}

// Address: 0x0003D8C2
void SetCameraScenePosition(int iPositionX, int iPositionY, int iPositionZ)
{
    LOG_INCOMPLETE_FUNCTION()

    recCameraState1DE95C.recSceneState.recPosition.iX = iPositionX;
    recCameraState1DE95C.recSceneState.recPosition.iY = iPositionY;
    recCameraState1DE95C.recSceneState.recPosition.iZ = iPositionZ;
}

// Address: 0x0003D8F6
void SetCameraSceneAngle(int iAngleX, int iAngleY, int iAngleZ)
{
    LOG_INCOMPLETE_FUNCTION()

    recCameraState1DE95C.recSceneState.recAngle.iX = iAngleX;
    recCameraState1DE95C.recSceneState.recAngle.iY = iAngleY;
    recCameraState1DE95C.recSceneState.recAngle.iZ = iAngleZ;
}

// Address: 0x0003D796
int ChangeCameraMode(unsigned char bCameraMode)
{
    LOG_INCOMPLETE_FUNCTION()

    CameraModeRecord *pvMode;

    sprintf(strCameraTrace1DE434, "changeCamMode");
    pvMode = &rgrecCameraMode1DE4B4[bCameraMode];
    if (pvMode != recCameraState1DE95C.pvMode)
    {
        if (bCameraModeLock1A384B == 0 || (recCameraState1DE95C.pvMode->iFlags & 1) != 0)
        {
            recCameraState1DE95C.pvMode = pvMode;
            iCameraMode1DE93C = bCameraMode;
        }
    }

    return bCameraMode;
}

// Address: 0x0007092F
CameraModeRecord *CameraModeMarkActive()
{
    LOG_INCOMPLETE_FUNCTION()

    recCameraState1DE95C.pvMode->iFlags |= 0x20;
    return recCameraState1DE95C.pvMode;
}

// Address: 0x0003F915
CameraModeRecord *CameraBeginScript()
{
    LOG_INCOMPLETE_FUNCTION()

    sprintf(strCameraTrace1DE434, "cameraBeginScript");
    bCameraScriptActive1A3845 = 1;
    ChangeCameraMode(2);
    memset(recCameraState1DE95C.pvMode, 0, 12);
    memset(recCameraState1DE95C.pvMode, 0, 12);
    dwCameraScriptDepth1A3847++;
    recCameraState1DE95C.pvMode->iFlags = 0;
    recCameraState1DE95C.pvMode->iFlags |= 0x40;
#if defined(_DEBUG)
    Log("GENERAL.LOG",
        "CAMBEGIN idx=%d mode=%d depth=%d lock=%d flags=0x%X dist=%d min=%d",
        (int)(recCameraState1DE95C.pvMode - rgrecCameraMode1DE4B4), iCameraMode1DE93C,
        dwCameraScriptDepth1A3847, bCameraModeLock1A384B, recCameraState1DE95C.pvMode->iFlags,
        recCameraState1DE95C.pvMode->iDistance, recCameraState1DE95C.pvMode->iMinDistance);
#endif
    return CameraModeMarkActive();
}

// Address: 0x0003F993
int CameraEndScript(int iArg)
{
    LOG_INCOMPLETE_FUNCTION()

    sprintf(strCameraTrace1DE434, "cameraEndscript");
    if (&rgrecCameraMode1DE4B4[2] != recCameraState1DE95C.pvMode)
    {
        recCameraState1DE95C.pvMode = &rgrecCameraMode1DE4B4[2];
        dwCameraModeChanged1A3831 = 1;
    }
    if (iArg - 1 > iScriptRunFramesElapsed)
    {
#if defined(_DEBUG)
        Log("GENERAL.LOG", "CAMEND idx=%d arg=%d elapsed=%d depth=%d answer=1 dist=%d flags=0x%X",
            (int)(recCameraState1DE95C.pvMode - rgrecCameraMode1DE4B4), iArg, iScriptRunFramesElapsed,
            dwCameraScriptDepth1A3847, recCameraState1DE95C.pvMode->iDistance,
            recCameraState1DE95C.pvMode->iFlags);
#endif
        return 1;
    }
    if (--dwCameraScriptDepth1A3847 == 0)
    {
        bCameraScriptActive1A3845 = 0;
    }
#if defined(_DEBUG)
    Log("GENERAL.LOG", "CAMEND idx=%d arg=%d elapsed=%d depth=%d answer=0 active=%d dist=%d flags=0x%X",
        (int)(recCameraState1DE95C.pvMode - rgrecCameraMode1DE4B4), iArg, iScriptRunFramesElapsed,
        dwCameraScriptDepth1A3847, bCameraScriptActive1A3845, recCameraState1DE95C.pvMode->iDistance,
        recCameraState1DE95C.pvMode->iFlags);
#endif
    return 0;
}

// Address: 0x0003F8F2
int16_t CameraScriptActive()
{
    LOG_INCOMPLETE_FUNCTION()

    return bCameraScriptActive1A3845;
}

// Address: 0x0007096B
int16_t CameraModeIsActive()
{
    LOG_INCOMPLETE_FUNCTION()

    return (recCameraState1DE95C.pvMode->iFlags & 0x20) != 0;
}

// Address: 0x0004998A
void ClearCameraRecordFields(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    memset(pvObject->pbStringBlock, 0, sizeof(pvObject->pbStringBlock));
    memset(pvObject->rgiScriptRunHandle297, 0, sizeof(pvObject->rgiScriptRunHandle297));
    memset(pvObject->rgbScriptRunFrames2AF, 0, 6);
    memset(pvObject->rgbScriptRunFlags2B5, 0, 6);
    memset(pvObject->rgwScriptRunCounter2BB, 0, 0xC);
    memset(pvObject->rgiScriptRunState2C7, 0, 0x18);
    memset(pvObject->rgiScriptRunState2DF, 0, 0x18);
}

// Address: 0x0007094D
void CameraModeMarkInactive()
{
    LOG_INCOMPLETE_FUNCTION()

    recCameraState1DE95C.pvMode->iFlags &= ~0x20;
}

// Address: 0x0003FA19
void ReadCameraParameters()
{
    LOG_INCOMPLETE_FUNCTION()

    recCameraParameterSet1DE8A4.iObstacleSizeSHL8 = (int)atol_(ReadIniFileString("system.ini", "camera", "obstacle_size")) << 8;
    recCameraParameterSet1DE8A4.iMaxAcc = atoi_(ReadIniFileString("system.ini", "camera", "max_acc"));
    recCameraParameterSet1DE8A4.iNegativeMaxYVel = -atoi_(ReadIniFileString("system.ini", "camera", "max_y_vel"));
    recCameraParameterSet1DE8A4.recPlayerControlInc.iXInc = atoi_(ReadIniFileString("system.ini", "camera", "player_control_x_inc"));
    recCameraParameterSet1DE8A4.recPlayerControlInc.iYInc = atoi_(ReadIniFileString("system.ini", "camera", "player_control_y_inc"));
    recCameraParameterSet1DE8A4.iMinXAngle = atoi_(ReadIniFileString("system.ini", "camera", "min_x_angle"));
    recCameraParameterSet1DE8A4.iMaxXAngle = atoi_(ReadIniFileString("system.ini", "camera", "max_x_angle"));
    recCameraParameterSet1DE8A4.iMaxVelocity = atoi_(ReadIniFileString("system.ini", "camera", "max_vel"));
    recCameraParameterSet1DE8A4.angles.iX = atoi_(ReadIniFileString("system.ini", "camera", "offset_angle_x"));
    recCameraParameterSet1DE8A4.angles.iY = atoi_(ReadIniFileString("system.ini", "camera", "offset_angle_y"));
    recCameraParameterSet1DE8A4.angles.iZ = atoi_(ReadIniFileString("system.ini", "camera", "offset_angle_z"));
    recCameraParameterSet1DE8A4.iDistance = atoi_(ReadIniFileString("system.ini", "camera", "camera_distance"));
    recCameraParameterSet1DE8A4.iMinDistance = atoi_(ReadIniFileString("system.ini", "camera", "camera_min_distance"));
    recCameraParameterSet1DE8A4.iLeftPosition = atoi_(ReadIniFileString("system.ini", "camera", "camera_left_pos"));
    recCameraParameterSet1DE8A4.iNegativeRightPosition = -atoi_(ReadIniFileString("system.ini", "camera", "camera_right_pos"));
    recCameraParameterSet1DE8A4.recOffsetPos.iX = atoi_(ReadIniFileString("system.ini", "camera", "offset_pos_x"));
    recCameraParameterSet1DE8A4.recOffsetPos.iY = atoi_(ReadIniFileString("system.ini", "camera", "offset_pos_y"));
    recCameraParameterSet1DE8A4.recOffsetPos.iZ = atoi_(ReadIniFileString("system.ini", "camera", "offset_pos_z"));
    recCameraParameterSet1DE8A4.recTargetOffset.iX = atoi_(ReadIniFileString("system.ini", "camera", "target_offset_x"));
    recCameraParameterSet1DE8A4.recTargetOffset.iY = atoi_(ReadIniFileString("system.ini", "camera", "target_offset_y"));
    recCameraParameterSet1DE8A4.recTargetOffset.iZ = atoi_(ReadIniFileString("system.ini", "camera", "target_offset_z"));

    recCameraParameterSet1DE8A4.fltProxUp = fCameraProxUp;
    recCameraParameterSet1DE8A4.fltProxUpScaled = fCameraProxUp * CAMERA_PROX_UP_SHEATHED_SCALE;
    recCameraParameterSet1DE8A4.iMinDistanceHalf = recCameraParameterSet1DE8A4.iMinDistance >> 1;
    recCameraParameterSet1DE8A4.iTargetOffsetXHalf = recCameraParameterSet1DE8A4.recTargetOffset.iX >> 1;
    recCameraParameterSet1DE8A4.iTargetOffsetYConstant = CAMERA_PARAMETER_SHEATHED_Y;
    recCameraParameterSet1DE8A4.iTargetOffsetZHalf = recCameraParameterSet1DE8A4.recTargetOffset.iZ >> 1;
    recCameraParameterSet1DE8A4.iOffsetPosXHalf = recCameraParameterSet1DE8A4.recOffsetPos.iX >> 1;
    recCameraParameterSet1DE8A4.iOffsetPosYConstant = CAMERA_PARAMETER_SHEATHED_Y;
    recCameraParameterSet1DE8A4.iOffsetPosZHalf = recCameraParameterSet1DE8A4.recOffsetPos.iZ >> 1;
    recCameraParameterSet1DE8A4.iDistanceHalf = recCameraParameterSet1DE8A4.iDistance >> 1;
}

// Address: 0x0003FD55
void ApplyCameraParameters()
{
    LOG_INCOMPLETE_FUNCTION()

    XngineSceneState1DE984 stateScene;

    if (pvPlayerObject->pvFamily->Flags.bPlayerSheathed == 1)
    {
        rgrecCameraMode1DE4B4[CAMERA_MODE_DEFAULT].iDistance = recCameraParameterSet1DE8A4.iDistanceHalf;
        rgrecCameraMode1DE4B4[CAMERA_MODE_DEFAULT].target.iX = recCameraParameterSet1DE8A4.iTargetOffsetXHalf;
        rgrecCameraMode1DE4B4[CAMERA_MODE_DEFAULT].target.iY = recCameraParameterSet1DE8A4.iTargetOffsetYConstant;
        rgrecCameraMode1DE4B4[CAMERA_MODE_DEFAULT].target.iZ = recCameraParameterSet1DE8A4.iTargetOffsetZHalf;
        rgrecCameraMode1DE4B4[CAMERA_MODE_DEFAULT].pos.iX = recCameraParameterSet1DE8A4.iOffsetPosXHalf;
        rgrecCameraMode1DE4B4[CAMERA_MODE_DEFAULT].pos.iY = recCameraParameterSet1DE8A4.iOffsetPosYConstant;
        rgrecCameraMode1DE4B4[CAMERA_MODE_DEFAULT].pos.iZ = recCameraParameterSet1DE8A4.iOffsetPosZHalf;
        rgrecCameraMode1DE4B4[CAMERA_MODE_DEFAULT].iMinDistance = recCameraParameterSet1DE8A4.iMinDistanceHalf;
        fCameraProxUp = recCameraParameterSet1DE8A4.fltProxUpScaled;
    }
    else
    {
        rgrecCameraMode1DE4B4[CAMERA_MODE_DEFAULT].iDistance = recCameraParameterSet1DE8A4.iDistance;
        rgrecCameraMode1DE4B4[CAMERA_MODE_DEFAULT].target.iX = recCameraParameterSet1DE8A4.recTargetOffset.iX;
        rgrecCameraMode1DE4B4[CAMERA_MODE_DEFAULT].target.iY = recCameraParameterSet1DE8A4.recTargetOffset.iY;
        rgrecCameraMode1DE4B4[CAMERA_MODE_DEFAULT].target.iZ = recCameraParameterSet1DE8A4.recTargetOffset.iZ;
        rgrecCameraMode1DE4B4[CAMERA_MODE_DEFAULT].pos.iX = recCameraParameterSet1DE8A4.recOffsetPos.iX;
        rgrecCameraMode1DE4B4[CAMERA_MODE_DEFAULT].pos.iY = recCameraParameterSet1DE8A4.recOffsetPos.iY;
        rgrecCameraMode1DE4B4[CAMERA_MODE_DEFAULT].pos.iZ = recCameraParameterSet1DE8A4.recOffsetPos.iZ;
        rgrecCameraMode1DE4B4[CAMERA_MODE_DEFAULT].iMinDistance = recCameraParameterSet1DE8A4.iMinDistance;
        fCameraProxUp = recCameraParameterSet1DE8A4.fltProxUp;
    }

    recCameraState1DE95C.iObstacleSizeSHL8 = recCameraParameterSet1DE8A4.iObstacleSizeSHL8;
    recCameraState1DE95C.iMaxAcc = recCameraParameterSet1DE8A4.iMaxAcc;
    iNegativeCameraMaxYVel = recCameraParameterSet1DE8A4.iNegativeMaxYVel;
    recCameraPlayerControlInc1DE9C0 = recCameraParameterSet1DE8A4.recPlayerControlInc;
    iCameraMinXAngle = recCameraParameterSet1DE8A4.iMinXAngle;
    iCameraMaxXAngle = recCameraParameterSet1DE8A4.iMaxXAngle;

    rgrecCameraMode1DE4B4[CAMERA_MODE_DEFAULT].pvPlayerObject = pvPlayerObject;
    rgrecCameraMode1DE4B4[CAMERA_MODE_DEFAULT].iMaxVelocity = recCameraParameterSet1DE8A4.iMaxVelocity;
    rgrecCameraMode1DE4B4[CAMERA_MODE_DEFAULT].angles = recCameraParameterSet1DE8A4.angles;
    rgrecCameraMode1DE4B4[CAMERA_MODE_DEFAULT].recLeftOffset.iX = recCameraParameterSet1DE8A4.iLeftPosition;
    rgrecCameraMode1DE4B4[CAMERA_MODE_DEFAULT].recRightOffset.iX = recCameraParameterSet1DE8A4.iNegativeRightPosition;
    rgrecCameraMode1DE4B4[CAMERA_MODE_DEFAULT].piPositionX = &pvPlayerObject->recPosition.iX;
    rgrecCameraMode1DE4B4[CAMERA_MODE_DEFAULT].pvAim = (CameraPositionOffset *)&pvPlayerObject->recAngle.iX;
    rgrecCameraMode1DE4B4[CAMERA_MODE_DEFAULT].iFlags = 0x40;

    recCameraState1DE95C.pvMode = &rgrecCameraMode1DE4B4[CAMERA_MODE_DEFAULT];
    iCameraMode1DE93C = CAMERA_MODE_DEFAULT;

    XngineCameraPosition(&stateScene);

    recCameraState1DE95C.recSceneState.recPosition.iX = stateScene.recPosition.iX;
    recCameraState1DE95C.recSceneState.recPosition.iY = stateScene.recPosition.iY;
    recCameraState1DE95C.recSceneState.recPosition.iZ = stateScene.recPosition.iZ;
    recCameraState1DE95C.recSceneState.recAngle.iX = stateScene.recAngle.iX;
    recCameraState1DE95C.recSceneState.recAngle.iY = stateScene.recAngle.iY;
    recCameraState1DE95C.recSceneState.recAngle.iZ = stateScene.recAngle.iZ;

    recCameraState1DE95C.recPosition.iX = recCameraState1DE95C.recSceneState.recPosition.iX;
    recCameraState1DE95C.recPosition.iY = recCameraState1DE95C.recSceneState.recPosition.iY;
    recCameraState1DE95C.recPosition.iZ = recCameraState1DE95C.recSceneState.recPosition.iZ;
    recCameraState1DE95C.recAngleCopy.iX = recCameraState1DE95C.recSceneState.recAngle.iX;
    recCameraState1DE95C.recAngleCopy.iY = recCameraState1DE95C.recSceneState.recAngle.iY;
    recCameraState1DE95C.recAngleCopy.iZ = recCameraState1DE95C.recSceneState.recAngle.iZ;

    rec3dfxCameraPosition2CA268.recPosition.fltX = (float)CameraFloorDivideBy256(recCameraState1DE95C.recSceneState.recPosition.iX);
    rec3dfxCameraPosition2CA268.recPosition.fltY = (float)CameraFloorDivideBy256(recCameraState1DE95C.recSceneState.recPosition.iY);
    rec3dfxCameraPosition2CA268.recPosition.fltZ = (float)CameraFloorDivideBy256(recCameraState1DE95C.recSceneState.recPosition.iZ);

    i3dfxCameraAngleX2C21EC = recCameraState1DE95C.recSceneState.recAngle.iX;
    i3dfxCameraAngleY2CA274 = recCameraState1DE95C.recSceneState.recAngle.iY;
    i3dfxCameraAngleZ2CA264 = recCameraState1DE95C.recSceneState.recAngle.iZ;

    iSn = 1;
    iPan = 0;
    dwCameraGlideSmoothMarker1A36DE = 0;
}

// Address: 0x0003E4E1
int CameraCollisionPosition(XngineSceneState1DE984 *pstateScene)
{
    LOG_INCOMPLETE_FUNCTION()

    CameraModeRecord *pvMode = recCameraState1DE95C.pvMode;
    CameraPositionOffset recAim;
    CameraPositionOffset recPoint;
    CameraPositionOffset recCameraPosition;

    if ((pvMode->iFlags & 0x40) == 0)
    {
        return FALSE;
    }
    if (iPan != 0)
    {
        return FALSE;
    }

    memset(&recAim, 0, sizeof(recAim));
    recAim = pvMode->target;
    recCameraPosition.iX = pstateScene->recPosition.iX;
    recCameraPosition.iY = pstateScene->recPosition.iY;
    recCameraPosition.iZ = pstateScene->recPosition.iZ;

    RotateVectorByAngles((int *)&recAim, (int *)pvMode->pvAim);
    AddVectors((int *)&recPoint, (int *)pvMode->piPositionX, (int *)&recAim);
    SphereRayTest((int *)&recPoint, (int *)&recCameraPosition, pvMode->pvPlayerObject->pvAnimationBlock);

    if (SphereCollisionTest((int *)&recPoint, (int *)&recCameraPosition, CAMERA_COLLISION_SIZE) == 0)
    {
        return FALSE;
    }

    recCameraScratchPosition1DE920.iX = recNearestCollisionHit1EAA7C.recPosition.iX;
    recCameraScratchPosition1DE920.iY = recNearestCollisionHit1EAA7C.recPosition.iY;
    recCameraScratchPosition1DE920.iZ = recNearestCollisionHit1EAA7C.recPosition.iZ;

    return TRUE;
}

// Address: 0x0003E5C5
void CameraModePosition(XngineSceneState1DE984 *pstateScene)
{
    LOG_INCOMPLETE_FUNCTION()

    CameraModeRecord *pvMode = recCameraState1DE95C.pvMode;
    CameraPositionOffset recModePosition;
    CameraPositionOffset recAngleOffset;
    CameraPositionOffset recDirection;

#if defined(_DEBUG)
    Log("GENERAL.LOG",
        "CAMMODE IN idx=%d mode=%d dist=%d min=%d flags=0x%X pos=(%d,%d,%d) angles=(%d,%d,%d) aimPos=(%d,%d,%d) aim=(%d,%d,%d) target=(%d,%d,%d) trackedPos=(%d,%d,%d) playerPos=(%d,%d,%d)",
        (int)(pvMode - rgrecCameraMode1DE4B4),
        iCameraMode1DE93C,
        pvMode->iDistance, pvMode->iMinDistance, pvMode->iFlags,
        pvMode->pos.iX, pvMode->pos.iY, pvMode->pos.iZ,
        pvMode->angles.iX, pvMode->angles.iY, pvMode->angles.iZ,
        pvMode->aimPos.iX, pvMode->aimPos.iY, pvMode->aimPos.iZ,
        pvMode->pvAim->iX, pvMode->pvAim->iY, pvMode->pvAim->iZ,
        pvMode->target.iX, pvMode->target.iY, pvMode->target.iZ,
        pvMode->piPositionX[0], pvMode->piPositionX[1], pvMode->piPositionX[2],
        pvMode->playerPos.iX, pvMode->playerPos.iY, pvMode->playerPos.iZ);
#endif

    if (pvMode->iDistance << 8 < pvMode->iMinDistance)
    {
        pvMode->iDistance = pvMode->iMinDistance;
#if defined(_DEBUG)
        Log("GENERAL.LOG", "CAMDIST WRITE site=minclamp idx=%d dist=%d",
            (int)(pvMode - rgrecCameraMode1DE4B4), pvMode->iDistance);
#endif
    }

    if ((pvMode->iFlags & 0x04) != 0)
    {
        AddVectors((int *)pstateScene, (int *)pvMode->piPositionX, (int *)&pvMode->aimPos);
#if defined(_DEBUG)
        Log("GENERAL.LOG", "CAMMODE OUT idx=%d path=aimAsPosition pos=(%d,%d,%d)",
            (int)(pvMode - rgrecCameraMode1DE4B4),
            pstateScene->recPosition.iX, pstateScene->recPosition.iY, pstateScene->recPosition.iZ);
#endif
        return;
    }

    if ((pvMode->iFlags & 0x08) != 0)
    {
        pstateScene->recPosition.iX = pvMode->aimPos.iX;
        pstateScene->recPosition.iY = pvMode->aimPos.iY;
        pstateScene->recPosition.iZ = pvMode->aimPos.iZ;
#if defined(_DEBUG)
        Log("GENERAL.LOG", "CAMMODE OUT idx=%d path=aimAsTarget pos=(%d,%d,%d)",
            (int)(pvMode - rgrecCameraMode1DE4B4),
            pstateScene->recPosition.iX, pstateScene->recPosition.iY, pstateScene->recPosition.iZ);
#endif
        return;
    }

    recDirection = recZeroPosition3D770;

    recModePosition.iX = pvMode->pos.iX;
    recModePosition.iY = pvMode->pos.iY;
    recModePosition.iZ = pvMode->pos.iZ;

    RotateVectorByAngles((int *)&recModePosition, (int *)pvMode->pvAim);

    recDirection.iZ = -(pvMode->iDistance << 8);

    recAngleOffset.iX = (pvMode->pvAim->iX - pvMode->angles.iX) & 0x7FF;
    recAngleOffset.iY = (pvMode->pvAim->iY - pvMode->angles.iY) & 0x7FF;
    recAngleOffset.iZ = (pvMode->pvAim->iZ - pvMode->angles.iZ) & 0x7FF;

    if ((int)(signed char)pvMode->iFlags < 0)
    {
        recAngleOffset.iX = -pvMode->angles.iX & 0x7FF;
    }

    RotateVectorByAngles((int *)&recDirection, (int *)&recAngleOffset);

    AddVectors((int *)pstateScene, (int *)pvMode->piPositionX, (int *)&recDirection);
    AddVectors((int *)pstateScene, (int *)pstateScene, (int *)&recModePosition);

#if defined(_DEBUG)
    Log("GENERAL.LOG",
        "CAMMODE OUT idx=%d path=distance direction=(%d,%d,%d) anglesOffset=(%d,%d,%d) modePositionRotated=(%d,%d,%d) pos=(%d,%d,%d)",
        (int)(pvMode - rgrecCameraMode1DE4B4),
        recDirection.iX, recDirection.iY, recDirection.iZ,
        recAngleOffset.iX, recAngleOffset.iY, recAngleOffset.iZ,
        recModePosition.iX, recModePosition.iY, recModePosition.iZ,
        pstateScene->recPosition.iX, pstateScene->recPosition.iY, pstateScene->recPosition.iZ);
#endif
}

// Address: 0x0003E765
// Address: 0x0003E765
void CameraScapeLimit(XngineSceneState1DE984 *pstateScene)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPointXZ recPosition;
    int iHeightLimit;
    int iScapeHeight;

    recPosition.iX = pstateScene->recPosition.iX;
    recPosition.iZ = pstateScene->recPosition.iZ;

    if (bWorldSystemOpen1A3671 == 0)
    {
        return;
    }

    ScapeRayFromPoint(pstateScene->recPosition.iX >> 8, pstateScene->recPosition.iZ >> 8);
    iHeightLimit = (int)ScapeHeightAtPoint((float)(pstateScene->recPosition.iX >> 8), (float)(pstateScene->recPosition.iZ >> 8)) << 8;

    iScapeHeight = (int)(recCameraState1DE95C.pvObject->pvSphere->rgSphere[1].fSize * CAMERA_WORLD_SCALE);

    if (iScapeHeight + pstateScene->recPosition.iY > iHeightLimit)
    {
        pstateScene->recPosition.iX = recPosition.iX;
        pstateScene->recPosition.iY = iHeightLimit - iScapeHeight;
        pstateScene->recPosition.iZ = recPosition.iZ;
        bCameraScapeClamp1A36DA = 1;
    }
}

// Address: 0x0003E833
void CameraSphereCollisionPush(XngineSceneState1DE984 *pstateScene)
{
    LOG_INCOMPLETE_FUNCTION()

    SphereRecord *pvSphere = recCameraState1DE95C.pvObject->pvSphere;
    int iSphereSize;
    int iHitCount;
    int iListIndex;
    int iHitIndex;
    int iNormalCount;
    int bFirstHit;
    CollisionList *pvList;
    CollisionListEntry *pvEntry;
    FloatPoint recPush;
    FloatPoint recFirstNormal;
    FloatPoint recNormal;
    float fltPushScale;
    float fltLength;

    iSphereSize = (int)pvSphere->rgSphere[0].fSize;

    pvSphere->recPosition.fltX = (float)pstateScene->recPosition.iX * CAMERA_POSITION_SCALE;
    pvSphere->recPosition.fltY = (float)pstateScene->recPosition.iY * CAMERA_POSITION_SCALE;
    pvSphere->recPosition.fltZ = (float)pstateScene->recPosition.iZ * CAMERA_POSITION_SCALE;

    BuildPreCollide(&pstateScene->recPosition, CAMERA_PRECOLLIDE_DISTANCE, recCameraState1DE95C.pvMode->pvPlayerObject->pvAnimationBlock);

    rgfltCollisionMatrix2BF9A4[0] = 1.0f;
    rgfltCollisionMatrix2BF9A4[1] = 0.0f;
    rgfltCollisionMatrix2BF9A4[2] = 0.0f;
    rgfltCollisionMatrix2BF9A4[3] = 0.0f;
    rgfltCollisionMatrix2BF9A4[4] = 1.0f;
    rgfltCollisionMatrix2BF9A4[5] = 0.0f;
    rgfltCollisionMatrix2BF9A4[6] = 0.0f;
    rgfltCollisionMatrix2BF9A4[7] = 0.0f;
    rgfltCollisionMatrix2BF9A4[8] = 1.0f;
    pvCollisionMatrix2BF9C8 = &rgfltCollisionMatrix2BF9A4[0];
    iCollisionTransformSwitch1A7CC8 = 1;

    recPush.fltX = 0.0f;
    recPush.fltY = 0.0f;
    recPush.fltZ = 0.0f;
    recFirstNormal.fltX = 0.0f;
    recFirstNormal.fltY = 0.0f;
    recFirstNormal.fltZ = 0.0f;
    bFirstHit = FALSE;
    iHitCount = 0;

    for (iListIndex = 0; iListIndex < iCollisionListCount1DDEE0; iListIndex++)
    {
        pvList = CollisionListQuery((CollisionBlockRecord *)rgptrCollisionListIndex1DDCD8[iListIndex], pvSphere, 0);
        if (pvList != NULL && pvList != (CollisionList *)-1)
        {
            iNormalCount = 0;
            for (iHitIndex = 0; iHitIndex < pvList->iHitCount; iHitIndex++)
            {
                pvEntry = &pvList->rgEntry[iHitIndex];
                recPush.fltX = (float)(pvEntry->recNormal.iX * COLLISION_NORMAL_SCALE + recPush.fltX);
                recPush.fltY = (float)(pvEntry->recNormal.iY * COLLISION_NORMAL_SCALE + recPush.fltY);
                recPush.fltZ = (float)(pvEntry->recNormal.iZ * COLLISION_NORMAL_SCALE + recPush.fltZ);
                if (bFirstHit == FALSE)
                {
                    recFirstNormal.fltX = (float)(pvEntry->recNormal.iX * COLLISION_NORMAL_SCALE);
                    recFirstNormal.fltY = (float)(pvEntry->recNormal.iY * COLLISION_NORMAL_SCALE);
                    recFirstNormal.fltZ = (float)(pvEntry->recNormal.iZ * COLLISION_NORMAL_SCALE);
                    bFirstHit = TRUE;
                }
                iNormalCount++;
            }
            iHitCount++;
        }
    }

    if (iHitCount == 0)
    {
        return;
    }

    if (((int)recPush.fltX & 0x7FFFFFFF) != 0 || ((int)recPush.fltY & 0x7FFFFFFF) != 0 || ((int)recPush.fltZ & 0x7FFFFFFF) != 0)
    {
        fltLength = (float)sqrt((double)(recPush.fltX * recPush.fltX + recPush.fltY * recPush.fltY + recPush.fltZ * recPush.fltZ));
        fltPushScale = 1.0f / fltLength;
        recNormal.fltX = recPush.fltX * fltPushScale;
        recNormal.fltY = recPush.fltY * fltPushScale;
        recNormal.fltZ = recPush.fltZ * fltPushScale;
    }
    else
    {
        recNormal.fltX = recFirstNormal.fltX;
        recNormal.fltY = recFirstNormal.fltY;
        recNormal.fltZ = recFirstNormal.fltZ;
    }

    recNormal.fltX = (float)iSphereSize * recNormal.fltX;
    recNormal.fltY = (float)iSphereSize * recNormal.fltY;
    recNormal.fltZ = (float)iSphereSize * recNormal.fltZ;

    pstateScene->recPosition.iX += (int)(recNormal.fltX * COLLISION_PUSH_SCALE);
    pstateScene->recPosition.iY += (int)(recNormal.fltY * COLLISION_PUSH_SCALE);
    pstateScene->recPosition.iZ += (int)(recNormal.fltZ * COLLISION_PUSH_SCALE);
}

// Address: 0x0003EBB7
void CameraTargetOffset(XngineSceneState1DE984 *pstateScene)
{
    LOG_INCOMPLETE_FUNCTION()

    CameraModeRecord *pvMode = recCameraState1DE95C.pvMode;
    CameraPositionOffset recAim;
    CameraPositionOffset recPoint;
    IntPoint *pvTransformed;
    int iPlayerDistance;
    int iCameraDistance;

    if ((pvMode->iFlags & 0x02) != 0)
    {
        pstateScene->recAngle.iX = recCameraState1DE95C.recSceneState.recAngle.iX;
        pstateScene->recAngle.iY = recCameraState1DE95C.recSceneState.recAngle.iY;
        pstateScene->recAngle.iZ = recCameraState1DE95C.recSceneState.recAngle.iZ;
        return;
    }

    iPlayerDistance = abs(Distance(pvMode->piPositionX[2] - pvMode->playerPos.iZ,
                                   pvMode->piPositionX[1] - pvMode->playerPos.iY,
                                   pvMode->piPositionX[0] - pvMode->playerPos.iX));
    iCameraDistance = abs(Distance(recCameraState1DE95C.recPosition.iZ - pstateScene->recPosition.iZ,
                                   recCameraState1DE95C.recPosition.iY - pstateScene->recPosition.iY,
                                   recCameraState1DE95C.recPosition.iX - pstateScene->recPosition.iX));
    (void)iPlayerDistance;
    (void)iCameraDistance;

    pvMode->playerPos.iX = pvMode->piPositionX[0];
    pvMode->playerPos.iY = pvMode->piPositionX[1];
    pvMode->playerPos.iZ = pvMode->piPositionX[2];

    memset(&recAim, 0, sizeof(recAim));
    if (iCameraMode1DE93C > 1)
    {
        recAim.iX = pvMode->target.iX;
        recAim.iY = pvMode->target.iY;
        recAim.iZ = pvMode->target.iZ;
    }
    else
    {
        recAim.iY = pvMode->target.iY;
    }

    RotateVectorByAngles((int *)&recAim, (int *)pvMode->pvAim);
    AddVectors((int *)&recPoint, (int *)pvMode->piPositionX, (int *)&recAim);
    SubtractVectors((int *)&recPoint, (int *)&recCameraState1DE95C.recSceneState.recPosition.iX, (int *)&recPoint);

    pvTransformed = GetAngleTripleFromDirection(&recPoint);

    recCameraState1DE95C.recCameraLeftOffset = pvMode->recLeftOffset;
    recCameraState1DE95C.recCameraRightOffset = pvMode->recRightOffset;

    RotateVectorByCameraMatrix((int *)&recCameraState1DE95C.recCameraLeftOffset, (int *)pvTransformed);
    RotateVectorByCameraMatrix((int *)&recCameraState1DE95C.recCameraRightOffset, (int *)pvTransformed);

    pstateScene->recAngle.iX = pvTransformed->iX;
    pstateScene->recAngle.iY = pvTransformed->iY;
    pstateScene->recAngle.iZ = pvTransformed->iZ;
}

// Address: 0x0003EE90
static int ScaleCameraRateByFrameStep(int iRate)
{
    LOG_INCOMPLETE_FUNCTION()

    int iFrameStepPublished = recFrameTimingState1EEBF4.iFrameStepPublished;

    if (iFrameStepPublished < 180)
    {
        iFrameStepPublished = 180;
    }

    return (iFrameStepPublished * iRate) >> 8;
}

// Address: 0x0003EED8
int CameraVelocityClamp(XngineSceneState1DE984 *pstateScene)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPoint recDelta;
    IntPoint recAbs;
    recAbs.iX = abs(recCameraState1DE95C.recSceneState.recPosition.iX - recCameraState1DE95C.recPosition.iX);
    recAbs.iY = abs(recCameraState1DE95C.recSceneState.recPosition.iY - recCameraState1DE95C.recPosition.iY);
    recAbs.iZ = abs(recCameraState1DE95C.recSceneState.recPosition.iZ - recCameraState1DE95C.recPosition.iZ);
    int iClamped = FALSE;
    int iVelocity;
    unsigned int iDistance;
    unsigned int iAbsDistance;
    unsigned int iVelocityLimit;
    unsigned int iFrameScaledLimit;
    int iScale;

    SubtractVectors(&recDelta.iX, (int *)&pstateScene->recPosition.iX, (int *)&recCameraState1DE95C.recSceneState.recPosition.iX);

    if ((recCameraState1DE95C.pvMode->iFlags & 1) == 0)
    {
        if (pvPlayerObject->bFallFlag != 1 && iCameraMode1DE93C != CAMERA_MODE_PLAYER_CONTROL)
        {
            iVelocity = ScaleCameraRateByFrameStep(iNegativeCameraMaxYVel << 8) >> 8;

            if (recDelta.iY < iVelocity)
            {
                recDelta.iY = iVelocity;
                iClamped = TRUE;
            }

            if (-iVelocity < recDelta.iY)
            {
                recDelta.iY = -iNegativeCameraMaxYVel;
                iClamped = TRUE;
            }

            pstateScene->recPosition.iY = recDelta.iY + recCameraState1DE95C.recSceneState.recPosition.iY;
        }

        iDistance = Distance(recDelta.iX, recDelta.iY, recDelta.iZ);
        iAbsDistance = Distance(recAbs.iX, recAbs.iY, recAbs.iZ);

        iVelocityLimit = iAbsDistance + recCameraState1DE95C.iMaxAcc;

        if (iVelocityLimit > (unsigned int)recCameraState1DE95C.pvMode->iMaxVelocity)
        {
            iVelocityLimit = (unsigned int)recCameraState1DE95C.pvMode->iMaxVelocity;
        }

        iFrameScaledLimit = (unsigned int)ScaleCameraRateByFrameStep((int)(iVelocityLimit << 8)) >> 8;

        if (iDistance > iFrameScaledLimit)
        {
            iScale = (iFrameScaledLimit << 8) / iDistance;
            pstateScene->recPosition.iY = ((iScale * recDelta.iY) >> 8) + recCameraState1DE95C.recSceneState.recPosition.iY;

            if (pvPlayerObject->bFallFlag != 1)
            {
                pstateScene->recPosition.iX = ((iScale * recDelta.iX) >> 8) + recCameraState1DE95C.recSceneState.recPosition.iX;
                pstateScene->recPosition.iZ = ((iScale * recDelta.iZ) >> 8) + recCameraState1DE95C.recSceneState.recPosition.iZ;
            }

            iClamped = TRUE;
        }
    }

    return iClamped;
}

// Address: 0x0003F14E
void CameraMinDistanceClamp(XngineSceneState1DE984 *pstateScene)
{
    LOG_INCOMPLETE_FUNCTION()

    CameraModeRecord *pvMode = recCameraState1DE95C.pvMode;
    FloatPoint recDelta;
    float fltDistanceSquared;
    float fltDistance;
    float fltMinDistance;

    if (iCameraMode1DE93C != CAMERA_MODE_DEFAULT && iCameraMode1DE93C != CAMERA_MODE_COMBAT)
    {
        return;
    }

    recDelta.fltX = (float)((pstateScene->recPosition.iX - pvMode->piPositionX[0]) / 256);
    recDelta.fltY = (float)((pstateScene->recPosition.iY - pvMode->piPositionX[1]) / 256);
    recDelta.fltZ = (float)((pstateScene->recPosition.iZ - pvMode->piPositionX[2]) / 256);

    fltDistanceSquared = recDelta.fltY * recDelta.fltY + recDelta.fltX * recDelta.fltX + recDelta.fltZ * recDelta.fltZ;
    fltDistance = (float)sqrt((double)fltDistanceSquared);
    fltMinDistance = (float)pvMode->iMinDistance;

    if (fltDistance <= 0.0f)
    {
        fltDistance = 0.1f;
    }

    if (fltDistance < fltMinDistance)
    {
        recDelta.fltY = recDelta.fltY / fltDistance;
        recDelta.fltY = recDelta.fltY * fltMinDistance;
        pstateScene->recPosition.iY = pvMode->piPositionX[1] - (int)fabs(recDelta.fltY * CAMERA_MIN_DISTANCE_POSITION_SCALE);
    }
}

// Address: 0x0003F27E
void CameraFramePosition()
{
    LOG_INCOMPLETE_FUNCTION()

    XngineSceneState1DE984 stateScene;
    IntPoint recPosition;

#if defined(_DEBUG)
    Log("GENERAL.LOG",
        "CAMFRAME IN idx=%d mode=%d flags=%d dist=%d min=%d depth=%d playerPos=(%d,%d,%d) playerAngle=(%d,%d,%d) modePos=(%d,%d,%d) modeAngles=(%d,%d,%d) modePlayerPos=(%d,%d,%d) modePlayerObjIsPlayer=%d modePosPtrOff=0x%X modeAimPtrOff=0x%X camStatePos=(%d,%d,%d) camStateAngle=(%d,%d,%d)",
        (int)(recCameraState1DE95C.pvMode - rgrecCameraMode1DE4B4),
        iCameraMode1DE93C,
        recCameraState1DE95C.pvMode->iFlags,
        recCameraState1DE95C.pvMode->iDistance,
        recCameraState1DE95C.pvMode->iMinDistance,
        dwCameraScriptDepth1A3847,
        pvPlayerObject->recPosition.iX, pvPlayerObject->recPosition.iY, pvPlayerObject->recPosition.iZ,
        pvPlayerObject->recAngle.iX, pvPlayerObject->recAngle.iY, pvPlayerObject->recAngle.iZ,
        recCameraState1DE95C.pvMode->pos.iX, recCameraState1DE95C.pvMode->pos.iY, recCameraState1DE95C.pvMode->pos.iZ,
        recCameraState1DE95C.pvMode->angles.iX, recCameraState1DE95C.pvMode->angles.iY, recCameraState1DE95C.pvMode->angles.iZ,
        recCameraState1DE95C.pvMode->playerPos.iX, recCameraState1DE95C.pvMode->playerPos.iY, recCameraState1DE95C.pvMode->playerPos.iZ,
        recCameraState1DE95C.pvMode->pvPlayerObject == pvPlayerObject,
        (int)((char *)recCameraState1DE95C.pvMode->piPositionX - (char *)pvPlayerObject),
        (int)((char *)recCameraState1DE95C.pvMode->pvAim - (char *)pvPlayerObject),
        recCameraState1DE95C.recSceneState.recPosition.iX, recCameraState1DE95C.recSceneState.recPosition.iY, recCameraState1DE95C.recSceneState.recPosition.iZ,
        recCameraState1DE95C.recSceneState.recAngle.iX, recCameraState1DE95C.recSceneState.recAngle.iY, recCameraState1DE95C.recSceneState.recAngle.iZ);
#endif

    bCameraScapeClamp1A36DA = FALSE;

    CameraModePosition(&stateScene);

    if (CameraCollisionPosition(&stateScene) != FALSE)
    {
        stateScene.recPosition = recCameraScratchPosition1DE920;
        CameraMinDistanceClamp(&stateScene);
        CameraSphereCollisionPush(&stateScene);
        CameraScapeLimit(&stateScene);
        bCameraScapeClamp1A36DA = TRUE;
    }

    if (CameraCollisionPosition(&stateScene) != FALSE)
    {
        stateScene.recPosition = recCameraScratchPosition1DE920;
        bCameraScapeClamp1A36DA = TRUE;
    }

    CameraMinDistanceClamp(&stateScene);
    CameraSphereCollisionPush(&stateScene);

    if (CameraVelocityClamp(&stateScene) == 0 && bCameraModeLock1A384B == 1)
    {
        bCameraModeLock1A384B = 0;
    }

    CameraScapeLimit(&stateScene);

    if (bCameraScapeClamp1A36DA == 1)
    {
        bCameraModeLock1A384B = 0;
    }

    recCameraState1DE95C.recPosition = recCameraState1DE95C.recSceneState.recPosition;
    recCameraState1DE95C.recAngleCopy = recCameraState1DE95C.recSceneState.recAngle;
    recCameraState1DE95C.recSceneState.recPosition = stateScene.recPosition;
    recCameraState1DE95C.pvObject->recPosition = recCameraState1DE95C.recSceneState.recPosition;
    recPosition = recCameraState1DE95C.pvObject->recPosition;
    pvCameraObject1A3839->recPosition = recPosition;

    CameraTargetOffset(&stateScene);

    recCameraState1DE95C.recSceneState.recAngle = stateScene.recAngle;

#if defined(_DEBUG)
    Log("GENERAL.LOG",
        "CAMFRAME OUT camStatePos=(%d,%d,%d) camStateAngle=(%d,%d,%d) targetPos=(%d,%d,%d) glidePos=(%f,%f,%f) glideAngles=(%f,%f,%f) sn=%d pan=%d smoothMarker=%d frameMark=%d scapeClamp=%d modeLock=%d glideAngle=(%d,%d,%d) glideCamPos=(%f,%f,%f)",
        recCameraState1DE95C.recSceneState.recPosition.iX, recCameraState1DE95C.recSceneState.recPosition.iY, recCameraState1DE95C.recSceneState.recPosition.iZ,
        recCameraState1DE95C.recSceneState.recAngle.iX, recCameraState1DE95C.recSceneState.recAngle.iY, recCameraState1DE95C.recSceneState.recAngle.iZ,
        stateScene.recPosition.iX, stateScene.recPosition.iY, stateScene.recPosition.iZ,
        recCameraGlidePosition1A36BA.fltX, recCameraGlidePosition1A36BA.fltY, recCameraGlidePosition1A36BA.fltZ,
        recCameraGlideAngles1A36CA.fltX, recCameraGlideAngles1A36CA.fltY, recCameraGlideAngles1A36CA.fltZ,
        iSn,
        iPan,
        dwCameraGlideSmoothMarker1A36DE,
        bCameraGlideMoveActive1A36D6,
        bCameraScapeClamp1A36DA,
        bCameraModeLock1A384B,
        i3dfxCameraAngleX2C21EC, i3dfxCameraAngleY2CA274, i3dfxCameraAngleZ2CA264,
        rec3dfxCameraPosition2CA268.recPosition.fltX,
        rec3dfxCameraPosition2CA268.recPosition.fltY,
        rec3dfxCameraPosition2CA268.recPosition.fltZ);
#endif
}

// Address: 0x0003FFE7
void XngineCameraPosition(XngineSceneState1DE984 *pstateScene)
{
    LOG_INCOMPLETE_FUNCTION()

    CameraModePosition(pstateScene);

    if (CameraCollisionPosition(pstateScene) != FALSE)
    {
        pstateScene->recPosition.iX = recCameraScratchPosition1DE920.iX;
        pstateScene->recPosition.iY = recCameraScratchPosition1DE920.iY;
        pstateScene->recPosition.iZ = recCameraScratchPosition1DE920.iZ;
        CameraMinDistanceClamp(pstateScene);
        CameraSphereCollisionPush(pstateScene);
        if (bCameraGlideMoveActive1A36D6 == 1)
        {
            CameraScapeLimit(pstateScene);
        }
    }

    if (CameraCollisionPosition(pstateScene) != FALSE)
    {
        pstateScene->recPosition.iX = recCameraScratchPosition1DE920.iX;
        pstateScene->recPosition.iY = recCameraScratchPosition1DE920.iY;
        pstateScene->recPosition.iZ = recCameraScratchPosition1DE920.iZ;
    }

    CameraMinDistanceClamp(pstateScene);
    CameraSphereCollisionPush(pstateScene);
    if (bCameraGlideMoveActive1A36D6 == 1)
    {
        CameraScapeLimit(pstateScene);
    }

    recCameraState1DE95C.recSceneState.recPosition.iX = pstateScene->recPosition.iX;
    recCameraState1DE95C.recSceneState.recPosition.iY = pstateScene->recPosition.iY;
    recCameraState1DE95C.recSceneState.recPosition.iZ = pstateScene->recPosition.iZ;
    recCameraState1DE95C.recSceneState.recAngle.iX = pstateScene->recAngle.iX;
    recCameraState1DE95C.recSceneState.recAngle.iY = pstateScene->recAngle.iY;
    recCameraState1DE95C.recSceneState.recAngle.iZ = pstateScene->recAngle.iZ;

    CameraTargetOffset(pstateScene);
}

// Address: 0x0003D9A4
void OpenCamera()
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectRecord *pvObject;
    XngineSceneState1DE984 stateScene;
    int iMode;
    int iMaxVelocity;
    int iSize;

    if (atoi_(ReadIniFileString("system.ini", "debug", "camera_log")) != 0)
    {
        WriteLogHeader("CAMERA.LOG");
    }

    pvObject = OpenActiveObject();
    if (pvObject == NULL)
    {
        goto fail;
    }

    pvObject->iId = CAMERA_OBJECT_ID;
    pvObject->pvNameBlock = AllocateMemory(CAMERA_OBJECT_NAME_SIZE);
    if (pvObject->pvNameBlock == NULL)
    {
        goto fail;
    }

    strcpy(pvObject->pvNameBlock, CAMERA_OBJECT_NAME);

    memset(&recCameraState1DE95C, 0, sizeof(recCameraState1DE95C));
    memset(rgrecCameraMode1DE4B4, 0, sizeof(rgrecCameraMode1DE4B4));

    if (bRaiSystemOpen1A640A == FALSE)
    {
        OpenAi("SOUP386\\CAMERA.AI", pvObject);
    }
    else
    {
        OpenRAIObject("CAMERA", pvObject, CAMERA_NO_SPHERE_SCALE, FALSE);
    }

    recCameraState1DE95C.pvObject = pvObject;
    pvCameraObject1A3839 = pvObject;

    iCameraStaticRopeThreshold = atoi_(ReadIniFileString("system.ini", "camera", "static_rope_threshold"));

    if (pvCameraObject1A3839 == NULL)
    {
        goto fail;
    }

    Log("CAMERA.LOG", "OpenCamera(). Reading camera parameters");

    ReadCameraParameters();

    recCameraState1DE95C.iObstacleSizeSHL8 = (int)atol_(ReadIniFileString("system.ini", "camera", "obstacle_size")) << 8;
    recCameraState1DE95C.iFudgeFactorSHL8 = atoi_(ReadIniFileString("system.ini", "camera", "fudge_factor")) << 8;
    recCameraState1DE95C.iMaxAcc = atoi_(ReadIniFileString("system.ini", "camera", "max_acc"));
    iNegativeCameraMaxYVel = atoi_(ReadIniFileString("system.ini", "camera", "max_y_vel"));
    iNegativeCameraMaxYVel = -iNegativeCameraMaxYVel;
    recCameraPlayerControlInc1DE9C0.iXInc = atoi_(ReadIniFileString("system.ini", "camera", "player_control_x_inc"));
    recCameraPlayerControlInc1DE9C0.iYInc = atoi_(ReadIniFileString("system.ini", "camera", "player_control_y_inc"));
    iCameraMinXAngle = atoi_(ReadIniFileString("system.ini", "camera", "min_x_angle"));
    iCameraMaxXAngle = atoi_(ReadIniFileString("system.ini", "camera", "max_x_angle"));
    iCameraMaxAngularVelocity = atoi_(ReadIniFileString("system.ini", "camera", "max_angular_velocity"));

    rgrecCameraMode1DE4B4[CAMERA_MODE_DEFAULT].pvPlayerObject = pvPlayerObject;
    rgrecCameraMode1DE4B4[CAMERA_MODE_DEFAULT].iMaxVelocity = atoi_(ReadIniFileString("system.ini", "camera", "max_vel"));
    rgrecCameraMode1DE4B4[CAMERA_MODE_DEFAULT].angles.iX = atoi_(ReadIniFileString("system.ini", "camera", "offset_angle_x"));
    rgrecCameraMode1DE4B4[CAMERA_MODE_DEFAULT].angles.iY = atoi_(ReadIniFileString("system.ini", "camera", "offset_angle_y"));
    rgrecCameraMode1DE4B4[CAMERA_MODE_DEFAULT].angles.iZ = atoi_(ReadIniFileString("system.ini", "camera", "offset_angle_z"));
    rgrecCameraMode1DE4B4[CAMERA_MODE_DEFAULT].iDistance = atoi_(ReadIniFileString("system.ini", "camera", "camera_distance"));
    rgrecCameraMode1DE4B4[CAMERA_MODE_DEFAULT].iMinDistance = atoi_(ReadIniFileString("system.ini", "camera", "camera_min_distance"));
    rgrecCameraMode1DE4B4[CAMERA_MODE_DEFAULT].recLeftOffset.iX = atoi_(ReadIniFileString("system.ini", "camera", "camera_left_pos"));
    rgrecCameraMode1DE4B4[CAMERA_MODE_DEFAULT].recRightOffset.iX = atoi_(ReadIniFileString("system.ini", "camera", "camera_right_pos"));
    rgrecCameraMode1DE4B4[CAMERA_MODE_DEFAULT].recRightOffset.iX = -rgrecCameraMode1DE4B4[CAMERA_MODE_DEFAULT].recRightOffset.iX;
    rgrecCameraMode1DE4B4[CAMERA_MODE_DEFAULT].piPositionX = &pvPlayerObject->recPosition.iX;
    rgrecCameraMode1DE4B4[CAMERA_MODE_DEFAULT].pvAim = (CameraPositionOffset *)&pvPlayerObject->recAngle.iX;
    rgrecCameraMode1DE4B4[CAMERA_MODE_DEFAULT].pos.iX = atoi_(ReadIniFileString("system.ini", "camera", "offset_pos_x"));
    rgrecCameraMode1DE4B4[CAMERA_MODE_DEFAULT].pos.iY = atoi_(ReadIniFileString("system.ini", "camera", "offset_pos_y"));
    rgrecCameraMode1DE4B4[CAMERA_MODE_DEFAULT].pos.iZ = atoi_(ReadIniFileString("system.ini", "camera", "offset_pos_z"));
    rgrecCameraMode1DE4B4[CAMERA_MODE_DEFAULT].iFlags |= 0x40;

    for (iMode = 1; iMode < CAMERA_MODE_COUNT; iMode++)
    {
        memcpy(&rgrecCameraMode1DE4B4[iMode], &rgrecCameraMode1DE4B4[CAMERA_MODE_DEFAULT], sizeof(CameraModeRecord));
    }

    rgrecCameraMode1DE4B4[CAMERA_MODE_DEFAULT].target.iX = atoi_(ReadIniFileString("system.ini", "camera", "target_offset_x"));
    rgrecCameraMode1DE4B4[CAMERA_MODE_DEFAULT].target.iY = atoi_(ReadIniFileString("system.ini", "camera", "target_offset_y"));
    rgrecCameraMode1DE4B4[CAMERA_MODE_DEFAULT].target.iZ = atoi_(ReadIniFileString("system.ini", "camera", "target_offset_z"));
    rgrecCameraMode1DE4B4[CAMERA_MODE_COMBAT].target.iX = atoi_(ReadIniFileString("system.ini", "camera", "target_offset_x"));
    rgrecCameraMode1DE4B4[CAMERA_MODE_COMBAT].target.iY = atoi_(ReadIniFileString("system.ini", "camera", "target_offset_y"));
    rgrecCameraMode1DE4B4[CAMERA_MODE_COMBAT].target.iZ = atoi_(ReadIniFileString("system.ini", "camera", "target_offset_z"));

    iMaxVelocity = atoi_(ReadIniFileString("system.ini", "camera", "camera_combat_max_vel"));
    if (iMaxVelocity != 0)
    {
        rgrecCameraMode1DE4B4[CAMERA_MODE_COMBAT].iMaxVelocity = iMaxVelocity;
    }
    rgrecCameraMode1DE4B4[CAMERA_MODE_COMBAT].angles.iX = atoi_(ReadIniFileString("system.ini", "camera", "camera_combat_angle_offset_x"));
    rgrecCameraMode1DE4B4[CAMERA_MODE_COMBAT].angles.iY = atoi_(ReadIniFileString("system.ini", "camera", "camera_combat_angle_offset_y"));
    rgrecCameraMode1DE4B4[CAMERA_MODE_COMBAT].angles.iZ = atoi_(ReadIniFileString("system.ini", "camera", "camera_combat_angle_offset_z"));
    rgrecCameraMode1DE4B4[CAMERA_MODE_COMBAT].iDistance = atoi_(ReadIniFileString("system.ini", "camera", "camera_combat_distance"));
    rgrecCameraMode1DE4B4[CAMERA_MODE_COMBAT].iFlags |= 0x40;

    iMaxVelocity = atoi_(ReadIniFileString("system.ini", "camera", "camera_hang_max_vel"));
    if (iMaxVelocity != 0)
    {
        rgrecCameraMode1DE4B4[CAMERA_MODE_HANG].iMaxVelocity = iMaxVelocity;
    }
    rgrecCameraMode1DE4B4[CAMERA_MODE_HANG].angles.iX = atoi_(ReadIniFileString("system.ini", "camera", "camera_hang_angle_offset_x"));
    rgrecCameraMode1DE4B4[CAMERA_MODE_HANG].angles.iY = atoi_(ReadIniFileString("system.ini", "camera", "camera_hang_angle_offset_y"));
    rgrecCameraMode1DE4B4[CAMERA_MODE_HANG].angles.iZ = atoi_(ReadIniFileString("system.ini", "camera", "camera_hang_angle_offset_z"));
    rgrecCameraMode1DE4B4[CAMERA_MODE_HANG].iDistance = atoi_(ReadIniFileString("system.ini", "camera", "camera_hang_distance"));
    rgrecCameraMode1DE4B4[CAMERA_MODE_HANG].iFlags |= 0x40;

    iMaxVelocity = atoi_(ReadIniFileString("system.ini", "camera", "camera_rope_max_vel"));
    if (iMaxVelocity != 0)
    {
        rgrecCameraMode1DE4B4[CAMERA_MODE_ROPE].iMaxVelocity = iMaxVelocity;
    }
    rgrecCameraMode1DE4B4[CAMERA_MODE_ROPE].angles.iX = atoi_(ReadIniFileString("system.ini", "camera", "camera_rope_angle_offset_x"));
    rgrecCameraMode1DE4B4[CAMERA_MODE_ROPE].angles.iY = atoi_(ReadIniFileString("system.ini", "camera", "camera_rope_angle_offset_y"));
    rgrecCameraMode1DE4B4[CAMERA_MODE_ROPE].angles.iZ = atoi_(ReadIniFileString("system.ini", "camera", "camera_rope_angle_offset_z"));
    rgrecCameraMode1DE4B4[CAMERA_MODE_ROPE].iDistance = atoi_(ReadIniFileString("system.ini", "camera", "camera_rope_distance"));
    rgrecCameraMode1DE4B4[CAMERA_MODE_ROPE].iFlags |= 0xC0;

    iMaxVelocity = atoi_(ReadIniFileString("system.ini", "camera", "camera_rope_above_max_vel"));
    if (iMaxVelocity != 0)
    {
        rgrecCameraMode1DE4B4[CAMERA_MODE_ROPE_ABOVE].iMaxVelocity = iMaxVelocity;
    }
    rgrecCameraMode1DE4B4[CAMERA_MODE_ROPE_ABOVE].angles.iX = atoi_(ReadIniFileString("system.ini", "camera", "camera_rope_above_angle_offset_x"));
    rgrecCameraMode1DE4B4[CAMERA_MODE_ROPE_ABOVE].angles.iY = atoi_(ReadIniFileString("system.ini", "camera", "camera_rope_above_angle_offset_y"));
    rgrecCameraMode1DE4B4[CAMERA_MODE_ROPE_ABOVE].angles.iZ = atoi_(ReadIniFileString("system.ini", "camera", "camera_rope_above_angle_offset_z"));
    rgrecCameraMode1DE4B4[CAMERA_MODE_ROPE_ABOVE].iDistance = atoi_(ReadIniFileString("system.ini", "camera", "camera_rope_above_distance"));
    recCameraRopeAboveAim1DE948.iX = atoi_(ReadIniFileString("system.ini", "camera", "camera_rope_above_aim_x"));
    recCameraRopeAboveAim1DE948.iY = atoi_(ReadIniFileString("system.ini", "camera", "camera_rope_above_aim_y"));
    recCameraRopeAboveAim1DE948.iZ = atoi_(ReadIniFileString("system.ini", "camera", "camera_rope_above_aim_z"));
    rgrecCameraMode1DE4B4[CAMERA_MODE_ROPE_ABOVE].pvAim = &recCameraRopeAboveAim1DE948;
    rgrecCameraMode1DE4B4[CAMERA_MODE_ROPE_ABOVE].iFlags = 0x40;

    iMaxVelocity = atoi_(ReadIniFileString("system.ini", "camera", "camera_rope_below_max_vel"));
    if (iMaxVelocity != 0)
    {
        rgrecCameraMode1DE4B4[CAMERA_MODE_ROPE_BELOW].iMaxVelocity = iMaxVelocity;
    }
    rgrecCameraMode1DE4B4[CAMERA_MODE_ROPE_BELOW].angles.iX = atoi_(ReadIniFileString("system.ini", "camera", "camera_rope_below_angle_offset_x"));
    rgrecCameraMode1DE4B4[CAMERA_MODE_ROPE_BELOW].angles.iY = atoi_(ReadIniFileString("system.ini", "camera", "camera_rope_below_angle_offset_y"));
    rgrecCameraMode1DE4B4[CAMERA_MODE_ROPE_BELOW].angles.iZ = atoi_(ReadIniFileString("system.ini", "camera", "camera_rope_below_angle_offset_z"));
    rgrecCameraMode1DE4B4[CAMERA_MODE_ROPE_BELOW].iDistance = atoi_(ReadIniFileString("system.ini", "camera", "camera_rope_below_distance"));
    recCameraRopeBelowAim1DE92C.iX = atoi_(ReadIniFileString("system.ini", "camera", "camera_rope_below_aim_x"));
    recCameraRopeBelowAim1DE92C.iY = atoi_(ReadIniFileString("system.ini", "camera", "camera_rope_below_aim_y"));
    recCameraRopeBelowAim1DE92C.iZ = atoi_(ReadIniFileString("system.ini", "camera", "camera_rope_below_aim_z"));
    rgrecCameraMode1DE4B4[CAMERA_MODE_ROPE_BELOW].pvAim = &recCameraRopeBelowAim1DE92C;
    rgrecCameraMode1DE4B4[CAMERA_MODE_ROPE_BELOW].iFlags = 0x40;

    iMaxVelocity = atoi_(ReadIniFileString("system.ini", "camera", "camera_debug_max_vel"));
    if (iMaxVelocity != 0)
    {
        rgrecCameraMode1DE4B4[CAMERA_MODE_DEBUG].iMaxVelocity = iMaxVelocity;
    }

    rgrecCameraMode1DE4B4[CAMERA_MODE_DEBUG].angles.iX = atoi_(ReadIniFileString("system.ini", "camera", "camera_debug_angle_offset_x"));
    rgrecCameraMode1DE4B4[CAMERA_MODE_DEBUG].angles.iX = atoi_(ReadIniFileString("system.ini", "camera", "camera_debug_angle_offset_y"));
    rgrecCameraMode1DE4B4[CAMERA_MODE_DEBUG].angles.iX = atoi_(ReadIniFileString("system.ini", "camera", "camera_debug_angle_offset_z"));
    rgrecCameraMode1DE4B4[CAMERA_MODE_DEBUG].iDistance = atoi_(ReadIniFileString("system.ini", "camera", "camera_debug_distance"));
    rgrecCameraMode1DE4B4[CAMERA_MODE_DEBUG].iFlags = 0x40;

    recCameraState1DE95C.pvMode = &rgrecCameraMode1DE4B4[CAMERA_MODE_DEFAULT];
    iCameraMode1DE93C = CAMERA_MODE_DEFAULT;
    rgrecCameraMode1DE4B4[2].iFlags = 0x40;

    ApplyCameraParameters();

    XngineCameraPosition(&stateScene);

    recCameraState1DE95C.recSceneState.recPosition.iX = stateScene.recPosition.iX;
    recCameraState1DE95C.recSceneState.recPosition.iY = stateScene.recPosition.iY;
    recCameraState1DE95C.recSceneState.recPosition.iZ = stateScene.recPosition.iZ;
    recCameraState1DE95C.recSceneState.recAngle.iX = stateScene.recAngle.iX;
    recCameraState1DE95C.recSceneState.recAngle.iY = stateScene.recAngle.iY;
    recCameraState1DE95C.recSceneState.recAngle.iZ = stateScene.recAngle.iZ;

    recCameraState1DE95C.recPosition.iX = recCameraState1DE95C.recSceneState.recPosition.iX;
    recCameraState1DE95C.recPosition.iY = recCameraState1DE95C.recSceneState.recPosition.iY;
    recCameraState1DE95C.recPosition.iZ = recCameraState1DE95C.recSceneState.recPosition.iZ;
    recCameraState1DE95C.recAngleCopy.iX = recCameraState1DE95C.recSceneState.recAngle.iX;
    recCameraState1DE95C.recAngleCopy.iY = recCameraState1DE95C.recSceneState.recAngle.iY;
    recCameraState1DE95C.recAngleCopy.iZ = recCameraState1DE95C.recSceneState.recAngle.iZ;

    rec3dfxCameraPosition2CA268.recPosition.fltX = (float)CameraFloorDivideBy256(recCameraState1DE95C.recSceneState.recPosition.iX);
    rec3dfxCameraPosition2CA268.recPosition.fltY = (float)CameraFloorDivideBy256(recCameraState1DE95C.recSceneState.recPosition.iY);
    rec3dfxCameraPosition2CA268.recPosition.fltZ = (float)CameraFloorDivideBy256(recCameraState1DE95C.recSceneState.recPosition.iZ);

    i3dfxCameraAngleX2C21EC = recCameraState1DE95C.recSceneState.recAngle.iX;
    i3dfxCameraAngleY2CA274 = recCameraState1DE95C.recSceneState.recAngle.iY;
    i3dfxCameraAngleZ2CA264 = recCameraState1DE95C.recSceneState.recAngle.iZ;

    iSn = 1;
    iPan = 0;
    dwCameraGlideSmoothMarker1A36DE = 0;
    bCameraModeLock1A384B = 0;

    recCameraState1DE95C.pvMode->piPositionX = &recCameraState1DE95C.pvMode->pvPlayerObject->recPosition.iX;
    recCameraState1DE95C.pvMode->playerPos.iX = recCameraState1DE95C.pvMode->pvPlayerObject->recPosition.iX;
    recCameraState1DE95C.pvMode->playerPos.iY = recCameraState1DE95C.pvMode->pvPlayerObject->recPosition.iY;
    recCameraState1DE95C.pvMode->playerPos.iZ = recCameraState1DE95C.pvMode->pvPlayerObject->recPosition.iZ;

    iSize = atoi_(ReadIniFileString("system.ini", "camera", "camera_size"));
    recCameraState1DE95C.pvObject->pvSphere->rgSphere[0].fSize = (float)iSize;

    iSize = atoi_(ReadIniFileString("system.ini", "camera", "camera_scape_size"));
    recCameraState1DE95C.pvObject->pvSphere->rgSphere[1].fSize = (float)iSize;

    recCameraState1DE95C.pvMode->iFlags |= 0x40;
    CameraModeMarkInactive();

    return;

fail:
    Log("CAMERA.LOG", "Failed to initialize camera");
    ReportErrorAndExit(CAMERA_OPEN_ERROR_CODE, "camera.c", CAMERA_OPEN_ERROR_LINE);
}
// Address: 0x0003F3B8
// Address: 0x0003F3B8
int16_t PlayerControl()
{
    LOG_INCOMPLETE_FUNCTION()

    if (recControlKeys1AF260.iCommandKeyCState != FALSE && IsHoldingWeapon(pvPlayerObject) == FALSE)
    {
        if (iPlayerControlActive1A384D == FALSE)
        {
            rgrecCameraMode1DE4B4[CAMERA_MODE_PLAYER_CONTROL] = *recCameraState1DE95C.pvMode;
            iPlayerControlActive1A384D = TRUE;
        }

        ForceCameraMode(CAMERA_MODE_PLAYER_CONTROL);

        if (recControlKeys1AF260.iLeft != 0)
        {
            recCameraState1DE95C.pvMode->angles.iY = (recCameraPlayerControlInc1DE9C0.iYInc
                                                      + recCameraState1DE95C.pvMode->angles.iY) & 0x7FF;
        }

        if (recControlKeys1AF260.iRight != 0)
        {
            recCameraState1DE95C.pvMode->angles.iY = (recCameraState1DE95C.pvMode->angles.iY
                                                      - recCameraPlayerControlInc1DE9C0.iYInc) & 0x7FF;
        }

        if (recControlKeys1AF260.iBackward != 0)
        {
            recCameraState1DE95C.pvMode->angles.iX = (recCameraPlayerControlInc1DE9C0.iXInc
                                                      + recCameraState1DE95C.pvMode->angles.iX) & 0x7FF;

            if (recCameraState1DE95C.pvMode->angles.iX > iCameraMinXAngle
                && recCameraState1DE95C.pvMode->angles.iX < iCameraMaxXAngle)
            {
                recCameraState1DE95C.pvMode->angles.iX = iCameraMinXAngle;
            }
        }

        if (recControlKeys1AF260.iForward != 0)
        {
            recCameraState1DE95C.pvMode->angles.iX = (recCameraState1DE95C.pvMode->angles.iX
                                                      - recCameraPlayerControlInc1DE9C0.iXInc) & 0x7FF;

            if (recCameraState1DE95C.pvMode->angles.iX < iCameraMaxXAngle
                && recCameraState1DE95C.pvMode->angles.iX > iCameraMinXAngle)
            {
                recCameraState1DE95C.pvMode->angles.iX = iCameraMaxXAngle;
            }
        }

        if (recKeyboardData2055C0.rgKeyState[71] != 0)
        {
            recCameraState1DE95C.pvMode->iDistance += 5;
        }

        if (recKeyboardData2055C0.rgKeyState[79] != 0)
        {
            recCameraState1DE95C.pvMode->iDistance -= 5;

            if (recCameraState1DE95C.pvMode->iDistance < CAMERA_PLAYER_CONTROL_MIN_DISTANCE)
            {
                recCameraState1DE95C.pvMode->iDistance = CAMERA_PLAYER_CONTROL_MIN_DISTANCE;
            }
        }
    }
    else if (iPlayerControlActive1A384D == TRUE)
    {
        iPlayerControlActive1A384D = FALSE;
    }

    return (int16_t)iPlayerControlActive1A384D;
}

// Address: 0x0003F656
void CameraSelectRopeMode(int16_t bPlayerOnRope)
{
    LOG_INCOMPLETE_FUNCTION()

    GateRecord *pvGateRecord;
    RopeRecord *pvRopeRecord;

    if (bPlayerOnRope == 1)
    {
        if (bCameraRopeModeSelected1A3851 == 0)
        {
            bCameraRopeModeSelected1A3851 = 1;
            pvGateRecord = pvPlayerObject->pvGateRecord;
            pvRopeRecord = FindRopeForGate(pvGateRecord);

            if (pvRopeRecord->iRopeData >= iCameraStaticRopeThreshold)
            {
                ChangeCameraMode(CAMERA_MODE_ROPE);
            }
            else if (2 * pvRopeRecord->iSegmentCount / 3 >= pvGateRecord->iSegmentIndex)
            {
                ChangeCameraMode(CAMERA_MODE_ROPE_ABOVE);
            }
            else
            {
                ChangeCameraMode(CAMERA_MODE_ROPE_BELOW);
            }
        }
    }
    else
    {
        bCameraRopeModeSelected1A3851 = 0;
    }
}

// Address: 0x0003F70A
void cameracontroller(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    if (perhaps_dwFreeCameraMode1A1E27 != 0)
    {
        recCameraState1DE95C.recSceneState.recPosition.iX = 0;
        recCameraState1DE95C.recSceneState.recPosition.iY = pvPlayerObject->recPosition.iY;
        recCameraState1DE95C.recSceneState.recPosition.iZ = -65536;
        RotateVectorByMatrix(&recCameraState1DE95C.recSceneState.recPosition.iX,
                             &recCameraState1DE95C.recSceneState.recPosition.iY,
                             &recCameraState1DE95C.recSceneState.recPosition.iZ,
                             pvPlayerObject->recAnimation.rgfltMatrix2C);
        recCameraState1DE95C.recSceneState.recPosition.iX += pvPlayerObject->recPosition.iX;
        recCameraState1DE95C.recSceneState.recPosition.iZ += pvPlayerObject->recPosition.iZ;
        recCameraState1DE95C.recSceneState.recAngle.iX = -pvPlayerObject->recAngle.iX & 0x7FF;
        recCameraState1DE95C.recSceneState.recAngle.iY = -pvPlayerObject->recAngle.iY & 0x7FF;
        recCameraState1DE95C.recSceneState.recAngle.iZ = -pvPlayerObject->recAngle.iZ & 0x7FF;
        return;
    }

    if (dwCameraModeChanged1A3831 != 0)
    {
        ApplyCameraParameters();

        if (HasFreeScriptStringBlock(pvCameraObject1A3839) == 0)
        {
            dwCameraModeChanged1A3831 = 0;
        }
    }

    if (CameraScriptActive() == 0 && CameraModeIsActive() == 0)
    {
        if (IsHoldingWeapon(pvPlayerObject) != 0)
        {
            ChangeCameraMode(CAMERA_MODE_COMBAT);
        }
        else if (dwSvfMarker1A3841 != 0)
        {
            ChangeCameraMode(CAMERA_MODE_DEBUG);
        }
        else if (pvPlayerObject->bWeaponState == WEAPON_STATE_UNKNOWN_15)
        {
            ChangeCameraMode(CAMERA_MODE_HANG);
        }
        else if (PlayerControl() == 0)
        {
            if (pvPlayerObject->pvGateRecord != NULL)
            {
                CameraSelectRopeMode(1);
            }
            else
            {
                CameraSelectRopeMode(0);

                if (iCameraMode1DE93C != CAMERA_MODE_DEFAULT)
                {
                    ChangeCameraMode(CAMERA_MODE_DEFAULT);
                }
            }
        }
    }

    CameraFramePosition();
}

// Address: 0x0002B057
int AbsDiffClamp2048(int iAngleA, int iAngleB)
{
    LOG_INCOMPLETE_FUNCTION()

    int iDifference = (iAngleA & 0x7FF) - (iAngleB & 0x7FF);

    if (iDifference < -1024)
    {
        return -(iDifference & 0x7FF);
    }

    if (iDifference > 1024)
    {
        return 2048 - iDifference;
    }

    if (iDifference > 0)
    {
        return -iDifference;
    }

    return abs(iDifference);
}

// Address: 0x0004009C
int CameraSmoothingGate()
{
    LOG_INCOMPLETE_FUNCTION()

    DebugPrint5E89E(
        "Pan = %d / Sn = %d / Cexec = %d / CLock = %d / Mode = %d / Flags = %d / Cam Func = %s",
        iPan,
        iSn,
        CameraScriptActive(),
        CameraModeIsActive(),
        iCameraMode1DE93C,
        recCameraState1DE95C.pvMode->iFlags,
        strCameraTrace1DE434);
    DebugPrint5E89E(
        "Cam VPar = 0x%p / OnRope = %d / Combat = %d / OBSTRUCT = %d / Trans = %d / SVF = %d",
        recCameraState1DE95C.pvMode,
        pvPlayerObject->pvGateRecord != NULL,
        IsHoldingWeapon(pvPlayerObject) != 0,
        (recCameraState1DE95C.pvMode->iFlags & 0x40) != 0,
        dwCameraScriptDepth1A3847 >> 16,
        dwSvfMarker1A3841);
    DebugPrint5E89E("Operator Depth = %s", strOperatorDepth);
    sprintf(strCameraTrace1DE434, "No Script Func");

    if (dwCameraGlideSmoothMarker1A36DE == TRUE)
    {
        return FALSE;
    }

    if (iPan == TRUE)
    {
        return TRUE;
    }

    if (IsHoldingWeapon(pvPlayerObject) == TRUE)
    {
        return TRUE;
    }

    if ((pvPlayerObject->pvGateRecord != NULL) == TRUE)
    {
        return TRUE;
    }

    if (CameraScriptActive() != 0)
    {
        return FALSE;
    }

    if (iSn == 0)
    {
        return TRUE;
    }

    if (CameraModeIsActive() != 0)
    {
        return FALSE;
    }

    if (iCameraMode1DE93C == CAMERA_MODE_DEFAULT
        || iCameraMode1DE93C == CAMERA_MODE_HANG
        || iCameraMode1DE93C == CAMERA_MODE_COMBAT)
    {
        return TRUE;
    }

    return FALSE;
}

// Address: 0x000707A3
void cameratestobstruction(ObjectRecord *pvObject, short bObstructMode)
{
    LOG_INCOMPLETE_FUNCTION()

    if (bObstructMode != 0)
    {
        recCameraState1DE95C.pvMode->iFlags |= 0x40;
    }
    else
    {
        recCameraState1DE95C.pvMode->iFlags &= ~0x40;
    }
}

// Address: 0x0003EE5B
void CameraModeMarkLockout(short bLockout)
{
    LOG_INCOMPLETE_FUNCTION()

    if (bLockout == 1)
    {
        recCameraState1DE95C.pvMode->iFlags &= ~1;
    }
    else
    {
        recCameraState1DE95C.pvMode->iFlags |= 1;
    }
}

// Address: 0x0003F570
int16_t CameraSelectPlayerMode(char *pbMode)
{
    LOG_INCOMPLETE_FUNCTION()

    char bMode = -1;

    if (IsHoldingWeapon(pvPlayerObject) != 0)
    {
        bMode = CAMERA_MODE_COMBAT;
    }
    else if (dwSvfMarker1A3841 != 0)
    {
        bMode = CAMERA_MODE_DEBUG;
    }
    else if (pvPlayerObject->bWeaponState == 15)
    {
        bMode = CAMERA_MODE_HANG;
    }
    else if (pvPlayerObject->pvGateRecord != NULL)
    {
        bMode = CAMERA_MODE_ROPE;
    }

    if (bMode == -1)
    {
        return 0;
    }

    *pbMode = bMode;
    PrintTextAtPosition(40, 0, "mode %d", bMode);

    return 1;
}

// Address: 0x0006F3B5
void CameraNewTarget(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    sprintf(strCameraTrace1DE434, "cameraNewTarget");
    recCameraState1DE95C.pvMode->pvPlayerObject = pvObject;

    if (IsSlave(pvObject) != 0)
    {
        recCameraState1DE95C.pvMode->piPositionX = &pvObject->iPositionX2;
        recCameraState1DE95C.pvMode->pvAim = &pvObject->recAngle2;
    }
    else
    {
        recCameraState1DE95C.pvMode->piPositionX = (int *)&pvObject->recPosition;
        recCameraState1DE95C.pvMode->pvAim = &pvObject->recAngle;
    }
}

// Address: 0x0006F455
intptr_t showobjworld(ObjectRecord *pvObject, int iX, int iY, int iZ)
{
    LOG_INCOMPLETE_FUNCTION()

    int iAimMode;

    sprintf(strCameraTrace1DE434, "showObjWorld");
    iX -= recCameraState1DE95C.pvMode->pos.iX;
    iY -= recCameraState1DE95C.pvMode->pos.iY;
    iZ -= recCameraState1DE95C.pvMode->pos.iZ;
    iX <<= 8;
    iY <<= 8;
    iZ <<= 8;

    if (++ptrScriptRunHandle16000C == 1 && iScriptRunFramesElapsed == 0)
    {
        CameraModeMarkActive();
        recCameraState1DE95C.pvMode->iFlags |= 1;
        iSn = 1;
        CameraBeginScript();
        CameraNewTarget(pvObject);
        CameraModeApplyFamilyOffsets(pvObject);
        recCameraState1DE95C.pvMode->iFlags |= 1;
        iAimMode = pvObject->pvFamily->Flags.bCameraAimMode;

        if (iAimMode == 1)
        {
            recCameraState1DE95C.pvMode->aimPos.iX = iX - recCameraState1DE95C.pvMode->piPositionX[0];
            recCameraState1DE95C.pvMode->aimPos.iY = iY - recCameraState1DE95C.pvMode->piPositionX[1];
            recCameraState1DE95C.pvMode->aimPos.iZ = iZ - recCameraState1DE95C.pvMode->piPositionX[2];
            recCameraState1DE95C.pvMode->iFlags |= 4;
            recCameraState1DE95C.pvMode->iFlags &= ~8;
        }
        else if (iAimMode == 2)
        {
            IntPoint recDirection = { iX - pvObject->recPosition.iX, iY - pvObject->recPosition.iY,
                                       iZ - pvObject->recPosition.iZ };
            CameraModeAimAtDirection(&recDirection);
        }
        else if (iAimMode == 0)
        {
            recCameraState1DE95C.pvMode->aimPos.iX = iX;
            recCameraState1DE95C.pvMode->aimPos.iY = iY;
            recCameraState1DE95C.pvMode->aimPos.iZ = iZ;
            recCameraState1DE95C.pvMode->iFlags |= 8;
            recCameraState1DE95C.pvMode->iFlags &= ~4;
        }

        cameracontroller(pvObject);
        recCameraState1DE95C.pvMode->iFlags &= ~1;

        return 1;
    }

    CameraEndScript(0);

    return 0;
}

// Address: 0x0006F62B
intptr_t showobjworldpan(ObjectRecord *pvObject, int iX, int iY, int iZ, int iFrames)
{
    LOG_INCOMPLETE_FUNCTION()

    CameraModeRecord *pvMode;

    sprintf(strCameraTrace1DE434, "showObjWorldPan");

    if (iFrames < 0)
    {
        Log("CAMERA.LOG", "Error frames < 0 !!!");
        return 0;
    }

    pvMode = recCameraState1DE95C.pvMode;
    iX = (iX << 8) - pvMode->piPositionX[0];
    iY = (iY << 8) - pvMode->piPositionX[1];
    iZ = (iZ << 8) - pvMode->piPositionX[2];

    return showobjpan(pvObject, iX, iY, iZ, iFrames);
}

// Address: 0x0006F6D7
intptr_t showobj(ObjectRecord *pvObject, int iX, int iY, int iZ)
{
    LOG_INCOMPLETE_FUNCTION()

    int iAimMode;
    IntPoint recWorld;
    IntPoint recRotatedModePos;

    sprintf(strCameraTrace1DE434, "showObj");
    recWorld.iX = iX << 8;
    recWorld.iY = iY << 8;
    recWorld.iZ = iZ << 8;

    if (++ptrScriptRunHandle16000C == 1 && iScriptRunFramesElapsed == 0)
    {
        recCameraState1DE95C.pvMode->iFlags |= 1;
        iSn = 1;
        CameraBeginScript();
        CameraNewTarget(pvObject);
        CameraModeApplyFamilyOffsets(pvObject);
        recRotatedModePos = recCameraState1DE95C.pvMode->pos;
        recCameraState1DE95C.pvMode->iFlags |= 1;
        RotateVectorByAngles((int *)&recRotatedModePos, (int *)recCameraState1DE95C.pvMode->pvAim);
        iAimMode = pvObject->pvFamily->Flags.bCameraAimMode;

        if (iAimMode == 1)
        {
            recCameraState1DE95C.pvMode->aimPos.iX = recRotatedModePos.iX + recWorld.iX;
            recCameraState1DE95C.pvMode->aimPos.iY = recRotatedModePos.iY + recWorld.iY;
            recCameraState1DE95C.pvMode->aimPos.iZ = recRotatedModePos.iZ + recWorld.iZ;
            recCameraState1DE95C.pvMode->iFlags |= 4;
            recCameraState1DE95C.pvMode->iFlags &= ~8;
        }
        else if (iAimMode == 2)
        {
            IntPoint recDirection = recWorld;
            CameraModeAimAtDirection(&recDirection);
        }
        else if (iAimMode == 0)
        {
            recCameraState1DE95C.pvMode->aimPos.iX =
                recRotatedModePos.iX + recCameraState1DE95C.pvMode->piPositionX[0] + recWorld.iX;
            recCameraState1DE95C.pvMode->aimPos.iY =
                recRotatedModePos.iY + recCameraState1DE95C.pvMode->piPositionX[1] + recWorld.iY;
            recCameraState1DE95C.pvMode->aimPos.iZ =
                recRotatedModePos.iZ + recCameraState1DE95C.pvMode->piPositionX[2] + recWorld.iZ;
            recCameraState1DE95C.pvMode->iFlags |= 8;
            recCameraState1DE95C.pvMode->iFlags &= ~4;
        }

#if defined(_DEBUG)
        Log("GENERAL.LOG",
            "SHOWOBJ SETUP frames=(%d,%d,%d) aimMode=%d idx=%d modePosRot=(%d,%d,%d) aimPos=(%d,%d,%d) dist=%d min=%d flags=0x%X angles=(%d,%d,%d)",
            iX, iY, iZ, iAimMode,
            (int)(recCameraState1DE95C.pvMode - rgrecCameraMode1DE4B4),
            recRotatedModePos.iX, recRotatedModePos.iY, recRotatedModePos.iZ,
            recCameraState1DE95C.pvMode->aimPos.iX, recCameraState1DE95C.pvMode->aimPos.iY,
            recCameraState1DE95C.pvMode->aimPos.iZ,
            recCameraState1DE95C.pvMode->iDistance, recCameraState1DE95C.pvMode->iMinDistance,
            recCameraState1DE95C.pvMode->iFlags,
            recCameraState1DE95C.pvMode->angles.iX, recCameraState1DE95C.pvMode->angles.iY,
            recCameraState1DE95C.pvMode->angles.iZ);
#endif

        cameracontroller(pvObject);
        recCameraState1DE95C.pvMode->iFlags &= ~1;

        return 1;
    }

    CameraEndScript(0);

    return 0;
}

// Address: 0x0006F89D
intptr_t showobjloc(ObjectRecord *pvObject, int iX, int iY, int iZ)
{
    LOG_INCOMPLETE_FUNCTION()

    int iAimMode;
    IntPoint recWorld;
    IntPoint recRotatedWorld;
    IntPoint recRotatedModePos;

    sprintf(strCameraTrace1DE434, "showObjLoc");
    recWorld.iX = iX << 8;
    recWorld.iY = iY << 8;
    recWorld.iZ = iZ << 8;

    if (++ptrScriptRunHandle16000C == 1 && iScriptRunFramesElapsed == 0)
    {
        recCameraState1DE95C.pvMode->iFlags |= 1;
        iSn = 1;
        dwCameraGlideSmoothMarker1A36DE = 1;
        CameraBeginScript();
        CameraNewTarget(pvObject);
        CameraModeApplyFamilyOffsets(pvObject);
        recRotatedModePos = recCameraState1DE95C.pvMode->pos;
        recRotatedWorld = recWorld;
        RotateVectorByAngles((int *)&recRotatedWorld, (int *)recCameraState1DE95C.pvMode->pvAim);
        RotateVectorByAngles((int *)&recRotatedModePos, (int *)recCameraState1DE95C.pvMode->pvAim);
        recCameraState1DE95C.pvMode->iFlags |= 1;
        iAimMode = pvObject->pvFamily->Flags.bCameraAimMode;
        DebugPrint5E89E("Camera ShowObjLoc Move Attr  %d\n", iAimMode);

        if (iAimMode == 1)
        {
            AddVectors((int *)&recCameraState1DE95C.pvMode->aimPos, (int *)&recRotatedWorld,
                       (int *)&recRotatedModePos);
            recCameraState1DE95C.pvMode->iFlags |= 4;
            recCameraState1DE95C.pvMode->iFlags &= ~8;
        }
        else if (iAimMode == 2)
        {
            IntPoint recDirection = recRotatedWorld;
            CameraModeAimAtDirection(&recDirection);
        }
        else if (iAimMode == 0)
        {
            AddVectors((int *)&recRotatedWorld, (int *)&recRotatedWorld, (int *)&recRotatedModePos);
            AddVectors((int *)&recCameraState1DE95C.pvMode->aimPos, (int *)&recRotatedWorld,
                       recCameraState1DE95C.pvMode->piPositionX);
            recCameraState1DE95C.pvMode->iFlags |= 8;
            recCameraState1DE95C.pvMode->iFlags &= ~4;
        }

#if defined(_DEBUG)
        Log("GENERAL.LOG",
            "SHOWOBJLOC SETUP loc=(%d,%d,%d) locRot=(%d,%d,%d) aimMode=%d idx=%d modePosRot=(%d,%d,%d) aimPos=(%d,%d,%d) dist=%d min=%d flags=0x%X angles=(%d,%d,%d) trackedPos=(%d,%d,%d)",
            recWorld.iX, recWorld.iY, recWorld.iZ,
            recRotatedWorld.iX, recRotatedWorld.iY, recRotatedWorld.iZ,
            iAimMode,
            (int)(recCameraState1DE95C.pvMode - rgrecCameraMode1DE4B4),
            recRotatedModePos.iX, recRotatedModePos.iY, recRotatedModePos.iZ,
            recCameraState1DE95C.pvMode->aimPos.iX, recCameraState1DE95C.pvMode->aimPos.iY,
            recCameraState1DE95C.pvMode->aimPos.iZ,
            recCameraState1DE95C.pvMode->iDistance, recCameraState1DE95C.pvMode->iMinDistance,
            recCameraState1DE95C.pvMode->iFlags,
            recCameraState1DE95C.pvMode->angles.iX, recCameraState1DE95C.pvMode->angles.iY,
            recCameraState1DE95C.pvMode->angles.iZ,
            recCameraState1DE95C.pvMode->piPositionX[0], recCameraState1DE95C.pvMode->piPositionX[1],
            recCameraState1DE95C.pvMode->piPositionX[2]);
#endif

        cameracontroller(pvObject);
        recCameraState1DE95C.pvMode->iFlags &= ~1;

        return 1;
    }

    CameraEndScript(0);

    return 0;
}

// Address: 0x0006FA4E
intptr_t showobjpan(ObjectRecord *pvObject, int iX, int iY, int iZ, int iFrames)
{
    LOG_INCOMPLETE_FUNCTION()

    int iAimMode;
    IntPoint recCameraVector;
    IntPoint recSum;
    CameraPanState *precPanState = &recCameraObjPanState1F0060;

    sprintf(strCameraTrace1DE434, "showObjPan");
    iPan = 1;
    recCameraState1DE95C.pvMode->iFlags |= 0x40;

    if (iFrames < 0)
    {
        Log("CAMERA.LOG", "Error frames < 0 !!!");
        return 0;
    }

    if (++ptrScriptRunHandle16000C == 1 && iScriptRunFramesElapsed == 0)
    {
        CameraBeginScript();
        CameraNewTarget(pvObject);
        CameraModeApplyFamilyOffsets(pvObject);
        precPanState->recRotatedModePos = recCameraState1DE95C.pvMode->pos;
        RotateVectorByAngles((int *)&precPanState->recRotatedModePos,
                             (int *)recCameraState1DE95C.pvMode->pvAim);
        precPanState->recPan.recPanVector.iX = iX << 8;
        precPanState->recPan.recPanVector.iY = iY << 8;
        precPanState->recPan.recPanVector.iZ = iZ << 8;
        SubtractVectors((int *)&precPanState->recPan.recVector,
                        (int *)&recCameraState1DE95C.recSceneState.recPosition,
                        recCameraState1DE95C.pvMode->piPositionX);
        SubtractVectors((int *)&recCameraVector, (int *)&precPanState->recPan.recVector,
                        (int *)&precPanState->recRotatedModePos);
        precPanState->recPan.iStartDistance =
            Distance(recCameraVector.iX, recCameraVector.iY, recCameraVector.iZ) >> 8;
        precPanState->recPan.recStartAngles = *GetAngleTripleFromDirection(&recCameraVector);
        precPanState->recPan.iTargetDistance = Distance(precPanState->recPan.recPanVector.iX,
                                                       precPanState->recPan.recPanVector.iY,
                                                       precPanState->recPan.recPanVector.iZ) >> 8;
        precPanState->recPan.recTargetAngles =
            *GetAngleTripleFromDirection((IntPoint *)&precPanState->recPan.recPanVector);
        SubtractVectors((int *)&precPanState->recPan.recAngleDelta,
                        (int *)&precPanState->recPan.recTargetAngles,
                        (int *)&precPanState->recPan.recStartAngles);
        WrapAngleTriple((int *)&precPanState->recPan.recAngleDelta);
    }

    if (CameraEndScript(iFrames) == 1 && iFrames > 1)
    {
        if (pvObject->pvFamily->Flags.bCameraPanEndMode == 1)
        {
            AddVectors((int *)&recSum, (int *)&precPanState->recPan.recPanVector,
                       (int *)&precPanState->recRotatedModePos);
            CameraPanLerpAimPosition((IntPoint *)&precPanState->recPan.recVector, (IntPoint *)&recSum,
                                     iScriptRunFramesElapsed, iFrames);
        }
        else
        {
            CameraPanLerpAngleDistance((IntPoint *)&precPanState->recPan.recStartAngles,
                                       (IntPoint *)&precPanState->recPan.recAngleDelta,
                                       precPanState->recPan.iStartDistance,
                                       precPanState->recPan.iTargetDistance, iScriptRunFramesElapsed, iFrames);
        }

        return 1;
    }

    iAimMode = pvObject->pvFamily->Flags.bCameraAimMode;

    if (iAimMode == 1)
    {
        AddVectors((int *)&recCameraState1DE95C.pvMode->aimPos, (int *)&precPanState->recPan.recPanVector,
                   (int *)&precPanState->recRotatedModePos);
        recCameraState1DE95C.pvMode->iFlags |= 4;
        recCameraState1DE95C.pvMode->iFlags &= ~8;
    }
    else if (iAimMode == 2)
    {
        IntPoint recDirection = precPanState->recPan.recPanVector;
        CameraModeAimAtDirection(&recDirection);
    }
    else if (iAimMode == 0)
    {
        AddVectors((int *)&recCameraState1DE95C.pvMode->aimPos, (int *)&precPanState->recPan.recPanVector,
                   recCameraState1DE95C.pvMode->piPositionX);
        recCameraState1DE95C.pvMode->iFlags |= 8;
        recCameraState1DE95C.pvMode->iFlags &= ~4;
    }

    recCameraState1DE95C.pvMode->iFlags &= ~1;
    recCameraState1DE95C.pvMode->iFlags |= 0x40;

    return 0;
}

// Address: 0x0006FD09
intptr_t showobjpanloc(ObjectRecord *pvObject, int iX, int iY, int iZ, int iFrames)
{
    LOG_INCOMPLETE_FUNCTION()

    int iAimMode;
    IntPoint recWorld;
    IntPoint recCameraVector;
    IntPoint recSum;
    CameraPanState *precPanState = &recCameraObjPanLocState1F00B0;

    sprintf(strCameraTrace1DE434, "showObjPanLoc");

    if (iFrames < 0)
    {
        Log("CAMERA.LOG", "Error frames < 0 !!!");
        return 0;
    }

    if (++ptrScriptRunHandle16000C == 1 && iScriptRunFramesElapsed == 0)
    {
        CameraBeginScript();
        CameraNewTarget(pvObject);
        CameraModeApplyFamilyOffsets(pvObject);
        precPanState->recRotatedModePos = recCameraState1DE95C.pvMode->pos;
        recWorld.iX = iX << 8;
        recWorld.iY = iY << 8;
        recWorld.iZ = iZ << 8;
        RotateVectorByAngles((int *)&recWorld, (int *)recCameraState1DE95C.pvMode->pvAim);
        RotateVectorByAngles((int *)&precPanState->recRotatedModePos,
                             (int *)recCameraState1DE95C.pvMode->pvAim);
        precPanState->recPan.recPanVector = recWorld;
        SubtractVectors((int *)&precPanState->recPan.recVector,
                        (int *)&recCameraState1DE95C.recSceneState.recPosition,
                        recCameraState1DE95C.pvMode->piPositionX);
        SubtractVectors((int *)&recCameraVector, (int *)&precPanState->recPan.recVector,
                        (int *)&precPanState->recRotatedModePos);
        precPanState->recPan.iStartDistance =
            Distance(recCameraVector.iX, recCameraVector.iY, recCameraVector.iZ) >> 8;
        precPanState->recPan.iTargetDistance = Distance(precPanState->recPan.recPanVector.iX,
                                                       precPanState->recPan.recPanVector.iY,
                                                       precPanState->recPan.recPanVector.iZ) >> 8;
        precPanState->recPan.recStartAngles = *GetAngleTripleFromDirection(&recCameraVector);
        precPanState->recPan.recTargetAngles =
            *GetAngleTripleFromDirection((IntPoint *)&precPanState->recPan.recPanVector);
        SubtractVectors((int *)&precPanState->recPan.recAngleDelta,
                        (int *)&precPanState->recPan.recTargetAngles,
                        (int *)&precPanState->recPan.recStartAngles);
        WrapAngleTriple((int *)&precPanState->recPan.recAngleDelta);
    }

    if (CameraEndScript(iFrames) == 1 && iFrames > 1)
    {
        if (pvObject->pvFamily->Flags.bCameraPanEndMode == 1)
        {
            AddVectors((int *)&recSum, (int *)&precPanState->recPan.recPanVector,
                       (int *)&precPanState->recRotatedModePos);
            CameraPanLerpAimPosition((IntPoint *)&precPanState->recPan.recVector, (IntPoint *)&recSum,
                                     iScriptRunFramesElapsed, iFrames);
        }
        else
        {
            CameraPanLerpAngleDistance((IntPoint *)&precPanState->recPan.recStartAngles,
                                       (IntPoint *)&precPanState->recPan.recAngleDelta,
                                       precPanState->recPan.iStartDistance,
                                       precPanState->recPan.iTargetDistance, iScriptRunFramesElapsed, iFrames);
        }

        return 1;
    }

    iAimMode = pvObject->pvFamily->Flags.bCameraAimMode;

    if (iAimMode == 1)
    {
        AddVectors((int *)&recCameraState1DE95C.pvMode->aimPos, (int *)&precPanState->recPan.recPanVector,
                   (int *)&precPanState->recRotatedModePos);
        recCameraState1DE95C.pvMode->iFlags |= 4;
        recCameraState1DE95C.pvMode->iFlags &= ~8;
    }
    else if (iAimMode == 2)
    {
        IntPoint recDirection = precPanState->recPan.recPanVector;
        CameraModeAimAtDirection(&recDirection);
    }
    else if (iAimMode == 0)
    {
        AddVectors((int *)&recCameraState1DE95C.pvMode->aimPos, (int *)&precPanState->recPan.recPanVector,
                   recCameraState1DE95C.pvMode->piPositionX);
        AddVectors((int *)&recCameraState1DE95C.pvMode->aimPos,
                   (int *)&recCameraState1DE95C.pvMode->aimPos,
                   (int *)&precPanState->recRotatedModePos);
        recCameraState1DE95C.pvMode->iFlags |= 8;
        recCameraState1DE95C.pvMode->iFlags &= ~4;
    }

    recCameraState1DE95C.pvMode->iFlags &= ~1;

    return 0;
}

// Address: 0x0006FFF0
intptr_t showcyrus(ObjectRecord *pvTaskObject, int iX, int iY, int iZ)
{
    LOG_INCOMPLETE_FUNCTION()

    if (IsHoldingWeapon(pvPlayerObject) != 0)
    {
#if defined(_DEBUG)
        Log("GENERAL.LOG", "SHOWCYRUS BLOCKED by holding weapon: handle=%d elapsed=%d",
            (int)ptrScriptRunHandle16000C, iScriptRunFramesElapsed);
#endif
        return 0;
    }

    return showobj(pvPlayerObject, iX, iY, iZ);
}

// Address: 0x00070053
intptr_t showcyrusloc(ObjectRecord *pvTaskObject, int iX, int iY, int iZ)
{
    LOG_INCOMPLETE_FUNCTION()

    if (IsHoldingWeapon(pvPlayerObject) != 0)
    {
#if defined(_DEBUG)
        Log("GENERAL.LOG", "SHOWCYRUSLOC BLOCKED by holding weapon: handle=%d elapsed=%d",
            (int)ptrScriptRunHandle16000C, iScriptRunFramesElapsed);
#endif
        return 0;
    }

    return showobjloc(pvPlayerObject, iX, iY, iZ);
}

// Address: 0x000700B6
intptr_t showcyruspan(ObjectRecord *pvTaskObject, int iX, int iY, int iZ, int iFrames)
{
    LOG_INCOMPLETE_FUNCTION()

    if (IsHoldingWeapon(pvPlayerObject) != 0)
    {
#if defined(_DEBUG)
        Log("GENERAL.LOG", "SHOWCYRUSPAN BLOCKED by holding weapon: frames=%d handle=%d elapsed=%d",
            iFrames, (int)ptrScriptRunHandle16000C, iScriptRunFramesElapsed);
#endif
        return 0;
    }

    return showobjpan(pvPlayerObject, iX, iY, iZ, iFrames);
}

// Address: 0x0007011F
intptr_t showcyruspanloc(ObjectRecord *pvTaskObject, int iX, int iY, int iZ, int iFrames)
{
    LOG_INCOMPLETE_FUNCTION()

    if (IsHoldingWeapon(pvPlayerObject) != 0)
    {
#if defined(_DEBUG)
        Log("GENERAL.LOG", "SHOWCYRUSPANLOC BLOCKED by holding weapon: frames=%d handle=%d elapsed=%d",
            iFrames, (int)ptrScriptRunHandle16000C, iScriptRunFramesElapsed);
#endif
        return 0;
    }

    return showobjpanloc(pvPlayerObject, iX, iY, iZ, iFrames);
}

// Address: 0x00070188
intptr_t lookcyrus(ObjectRecord *pvTaskObject, int iFrames)
{
    LOG_INCOMPLETE_FUNCTION()

    if (IsHoldingWeapon(pvPlayerObject) != 0)
    {
#if defined(_DEBUG)
        Log("GENERAL.LOG", "LOOKCYRUS BLOCKED by holding weapon: frames=%d handle=%d elapsed=%d",
            iFrames, (int)ptrScriptRunHandle16000C, iScriptRunFramesElapsed);
#endif
        return 0;
    }

    return lookobj(pvPlayerObject, iFrames);
}

// Address: 0x000701B6
intptr_t lookobj(ObjectRecord *pvObject, int iFrames)
{
    LOG_INCOMPLETE_FUNCTION()

    int iAimMode;
    XngineSceneState1DE984 recScene;
    IntPoint recDirection;

    sprintf(strCameraTrace1DE434, "lookObj");

    if (iFrames < 0)
    {
        Log("CAMERA.LOG", "Error frames < 0 !!!");
        return 0;
    }

    if (++ptrScriptRunHandle16000C == 1 && iScriptRunFramesElapsed == 0)
    {
        CameraBeginScript();
        recLookAngles1F0100 = recCameraState1DE95C.recSceneState.recAngle;
        CameraNewTarget(pvObject);
        CameraModeApplyFamilyOffsets(pvObject);
        recScene.recPosition = recCameraState1DE95C.recSceneState.recPosition;
        CameraTargetOffset(&recScene);
        recLookTargetOffset1F010C = recScene.recAngle;
        recCameraState1DE95C.pvMode->iFlags |= 8;
        recCameraState1DE95C.pvMode->iFlags |= 2;
        recCameraState1DE95C.pvMode->aimPos = recCameraState1DE95C.recSceneState.recPosition;
        SubtractVectors((int *)&recLookAngleDelta1F0118, (int *)&recLookTargetOffset1F010C,
                        (int *)&recLookAngles1F0100);
        WrapAngleTriple((int *)&recLookAngleDelta1F0118);

        return 1;
    }

    if (CameraEndScript(iFrames) == 1 && iFrames > 1)
    {
        recCameraState1DE95C.recSceneState.recAngle.iX =
            iScriptRunFramesElapsed * recLookAngleDelta1F0118.iX / (iFrames - 1) + recLookAngles1F0100.iX;
        recCameraState1DE95C.recSceneState.recAngle.iY =
            iScriptRunFramesElapsed * recLookAngleDelta1F0118.iY / (iFrames - 1) + recLookAngles1F0100.iY;
        recCameraState1DE95C.recSceneState.recAngle.iZ =
            iScriptRunFramesElapsed * recLookAngleDelta1F0118.iZ / (iFrames - 1) + recLookAngles1F0100.iZ;

        return 1;
    }

    recCameraState1DE95C.pvMode->iFlags &= ~2;
    iAimMode = pvObject->pvFamily->Flags.bCameraAimMode;

    if (iAimMode == 1)
    {
        SubtractVectors((int *)&recCameraState1DE95C.pvMode->aimPos,
                        (int *)&recCameraState1DE95C.recSceneState.recPosition,
                        recCameraState1DE95C.pvMode->piPositionX);
        SubtractVectors((int *)&recCameraState1DE95C.pvMode->aimPos,
                        (int *)&recCameraState1DE95C.pvMode->aimPos,
                        (int *)&recCameraState1DE95C.pvMode->pos);
        recCameraState1DE95C.pvMode->iFlags |= 4;
        recCameraState1DE95C.pvMode->iFlags &= ~8;
    }
    else if (iAimMode == 2)
    {
        SubtractVectors((int *)&recDirection, (int *)&recCameraState1DE95C.recSceneState.recPosition,
                        recCameraState1DE95C.pvMode->piPositionX);
        SubtractVectors((int *)&recDirection, (int *)&recDirection,
                        (int *)&recCameraState1DE95C.pvMode->pos);
        CameraModeAimAtDirection(&recDirection);
    }
    else if (iAimMode == 0)
    {
        recCameraState1DE95C.pvMode->aimPos = recCameraState1DE95C.recSceneState.recPosition;
        recCameraState1DE95C.pvMode->iFlags |= 8;
        recCameraState1DE95C.pvMode->iFlags &= ~4;
    }

    return 0;
}

// Address: 0x00070434
intptr_t showobjrot(ObjectRecord *pvTaskObject, int iX, int iY, int iZ, int iFrames)
{
    LOG_INCOMPLETE_FUNCTION()

    return 0;
}

// Address: 0x0007045D
intptr_t showplayer(ObjectRecord *pvTaskObject)
{
    LOG_INCOMPLETE_FUNCTION()

    char bMode;

    if (CameraSelectPlayerMode(&bMode) == 0)
    {
        bMode = CAMERA_MODE_DEFAULT;
    }

    recCameraState1DE95C.pvMode = &rgrecCameraMode1DE4B4[bMode];
    iCameraMode1DE93C = bMode;

    if (++ptrScriptRunHandle16000C == 1 && iScriptRunFramesElapsed == 0)
    {
        recCameraState1DE95C.pvMode->iFlags |= 1;
        iSn = 1;

        return 1;
    }

    recCameraState1DE95C.pvMode->iFlags &= ~1;
    CameraModeMarkInactive();
    dwCameraGlideSmoothMarker1A36DE = 1;

    return 0;
}

// Address: 0x000704FF
intptr_t showplayerpan(ObjectRecord *pvTaskObject, int iFrames)
{
    LOG_INCOMPLETE_FUNCTION()

    char bMode;
    IntPoint recCameraVector;
    CameraPanStateBase *precPanState = &recCameraPlayerPanState1F0124;
    CameraModeRecord *pvMode;

    if (iFrames < 0)
    {
        Log("CAMERA.LOG", "Error frames < 0 !!!");
        return 0;
    }

#if defined(_DEBUG)
    Log("GENERAL.LOG",
        "SHOWPLAYERPAN IN frames=%d handle=%d elapsed=%d idx=%d dist=%d min=%d flags=0x%X scenePos=(%d,%d,%d)",
        iFrames, (int)ptrScriptRunHandle16000C, iScriptRunFramesElapsed,
        (int)(recCameraState1DE95C.pvMode - rgrecCameraMode1DE4B4),
        recCameraState1DE95C.pvMode->iDistance, recCameraState1DE95C.pvMode->iMinDistance,
        recCameraState1DE95C.pvMode->iFlags,
        recCameraState1DE95C.recSceneState.recPosition.iX, recCameraState1DE95C.recSceneState.recPosition.iY,
        recCameraState1DE95C.recSceneState.recPosition.iZ);
#endif

    if (++ptrScriptRunHandle16000C == 1 && iScriptRunFramesElapsed == 0)
    {
        if (CameraSelectPlayerMode(&bMode) == 0)
        {
            bMode = CAMERA_MODE_DEFAULT;
        }

        recCameraState1DE95C.pvMode = &rgrecCameraMode1DE4B4[bMode];
        CameraBeginScript();
        memcpy(&rgrecCameraMode1DE4B4[2], &rgrecCameraMode1DE4B4[bMode], sizeof(CameraModeRecord));
        iCameraMode1DE93C = bMode;
        CameraNewTarget(pvPlayerObject);

        pvMode = recCameraState1DE95C.pvMode;
        SubtractVectors((int *)&precPanState->recVector,
                        (int *)&recCameraState1DE95C.recSceneState.recPosition, (int *)pvMode);
        SubtractVectors((int *)&precPanState->recVector, (int *)&precPanState->recVector,
                        pvMode->piPositionX);
        recCameraVector = precPanState->recVector;
        precPanState->iStartDistance =
            Distance(recCameraVector.iX, recCameraVector.iY, recCameraVector.iZ) >> 8;
        precPanState->iTargetDistance = pvMode->iDistance;
        precPanState->recStartAngles = *GetAngleTripleFromDirection(&recCameraVector);
        SubtractVectors((int *)&precPanState->recTargetAngles, (int *)&pvMode->angles,
                        (int *)pvMode->pvAim);
        SubtractVectors((int *)&precPanState->recAngleDelta, (int *)&precPanState->recTargetAngles,
                        (int *)&precPanState->recStartAngles);
        WrapAngleTriple((int *)&precPanState->recAngleDelta);
#if defined(_DEBUG)
        Log("GENERAL.LOG",
            "SHOWPLAYERPAN SETUP frames=%d idx=%d vector=(%d,%d,%d) startDist=%d targetDist=%d startAngles=(%d,%d,%d) targetAngles=(%d,%d,%d) angleDelta=(%d,%d,%d) dist=%d min=%d flags=0x%X",
            iFrames, (int)(pvMode - rgrecCameraMode1DE4B4),
            precPanState->recVector.iX, precPanState->recVector.iY, precPanState->recVector.iZ,
            precPanState->iStartDistance, precPanState->iTargetDistance,
            precPanState->recStartAngles.iX, precPanState->recStartAngles.iY, precPanState->recStartAngles.iZ,
            precPanState->recTargetAngles.iX, precPanState->recTargetAngles.iY, precPanState->recTargetAngles.iZ,
            precPanState->recAngleDelta.iX, precPanState->recAngleDelta.iY, precPanState->recAngleDelta.iZ,
            pvMode->iDistance, pvMode->iMinDistance, pvMode->iFlags);
#endif
    }

    if (CameraEndScript(iFrames) == 1 && iFrames > 1)
    {
        pvMode = recCameraState1DE95C.pvMode;
        pvMode->iFlags &= ~4;
        pvMode->iFlags &= ~8;
        pvMode->angles.iX = pvMode->pvAim->iX
                          + iScriptRunFramesElapsed * precPanState->recAngleDelta.iX / (iFrames - 1)
                          + precPanState->recStartAngles.iX;
        pvMode->angles.iY = pvMode->pvAim->iY
                          + iScriptRunFramesElapsed * precPanState->recAngleDelta.iY / (iFrames - 1)
                          + precPanState->recStartAngles.iY;
        pvMode->angles.iZ = pvMode->pvAim->iZ
                          + iScriptRunFramesElapsed * precPanState->recAngleDelta.iZ / (iFrames - 1)
                          + precPanState->recStartAngles.iZ;
        pvMode->iDistance =
            iScriptRunFramesElapsed * (precPanState->iTargetDistance - precPanState->iStartDistance)
            / (iFrames - 1) + precPanState->iStartDistance;
#if defined(_DEBUG)
        Log("GENERAL.LOG",
            "CAMDIST WRITE site=showplayerpanramp idx=%d elapsed=%d frames=%d start=%d target=%d dist=%d angles=(%d,%d,%d) flags=0x%X",
            (int)(pvMode - rgrecCameraMode1DE4B4), iScriptRunFramesElapsed, iFrames,
            precPanState->iStartDistance, precPanState->iTargetDistance, pvMode->iDistance,
            pvMode->angles.iX, pvMode->angles.iY, pvMode->angles.iZ, pvMode->iFlags);
#endif

        return 1;
    }

    pvMode = recCameraState1DE95C.pvMode;
    pvMode->angles = precPanState->recTargetAngles;
    pvMode->iDistance = precPanState->iTargetDistance;
    pvMode->iFlags &= ~1;
    CameraModeMarkInactive();
#if defined(_DEBUG)
    Log("GENERAL.LOG",
        "CAMDIST WRITE site=showplayerpanend idx=%d frames=%d start=%d target=%d dist=%d min=%d flags=0x%X angles=(%d,%d,%d)",
        (int)(pvMode - rgrecCameraMode1DE4B4), iFrames,
        precPanState->iStartDistance, precPanState->iTargetDistance, pvMode->iDistance,
        pvMode->iMinDistance, pvMode->iFlags,
        pvMode->angles.iX, pvMode->angles.iY, pvMode->angles.iZ);
    Log("GENERAL.LOG", "SHOWPLAYERPAN END frames=%d elapsed=%d handle=%d",
        iFrames, iScriptRunFramesElapsed, (int)ptrScriptRunHandle16000C);
#endif
    showplayer(pvTaskObject);

    return 0;
}

// Address: 0x000707D9
intptr_t camerareportpos(ObjectRecord *pvTaskObject)
{
    LOG_INCOMPLETE_FUNCTION()

    char strFileName[260];
    FILE *pFile;

    sprintf(strFileName, "campos.%d", iCamposFileIndex1A4E0F++);

    while (access(strFileName, 0) == 0)
    {
        sprintf(strFileName, "campos.%d", iCamposFileIndex1A4E0F++);
    }

    pFile = fopen(strFileName, "w");

    if (pFile == NULL)
    {
        return 0;
    }

    fprintf(pFile, "the camera is located at world coordinates:\n");
    fprintf(pFile, "x %d \ny %d \nz %d\n", recCameraState1DE95C.recSceneState.recPosition.iX,
            recCameraState1DE95C.recSceneState.recPosition.iY,
            recCameraState1DE95C.recSceneState.recPosition.iZ);
    fprintf(pFile, "looking in direction:\n");
    fprintf(pFile, "xAngle %d \nyAngle %d \nzAngle %d\n", recCameraState1DE95C.recSceneState.recAngle.iX,
            recCameraState1DE95C.recSceneState.recAngle.iY,
            recCameraState1DE95C.recSceneState.recAngle.iZ);
    fprintf(pFile, "the camera target object is at:\n");
    fprintf(pFile, "x %d \ny %d \nz %d\n", recCameraState1DE95C.pvMode->piPositionX[0],
            recCameraState1DE95C.pvMode->piPositionX[1], recCameraState1DE95C.pvMode->piPositionX[2]);
    fprintf(pFile, "\nall units are in world coordinates with precision bits\n");

    return fclose(pFile);
}

// Address: 0x000709A0
void CameraModeApplyFamilyOffsets(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    CameraModeRecord *pvMode = recCameraState1DE95C.pvMode;

    pvMode->target.iX = pvObject->pvFamily->Flags.recCameraTargetOffset.bX;
    if (pvMode->target.iX != 0)
    {
        pvMode->target.iX = 500 * (pvMode->target.iX - 127);
    }

    pvMode->target.iY = pvObject->pvFamily->Flags.recCameraTargetOffset.bY;
    if (pvMode->target.iY != 0)
    {
        pvMode->target.iY = 500 * (pvMode->target.iY - 127);
    }

    pvMode->target.iZ = pvObject->pvFamily->Flags.recCameraTargetOffset.bZ;
    if (pvMode->target.iZ != 0)
    {
        pvMode->target.iZ = 500 * (pvMode->target.iZ - 127);
    }

    pvMode->pos.iX = pvObject->pvFamily->Flags.recCameraPositionOffset.bX;
    if (pvMode->pos.iX != 0)
    {
        pvMode->pos.iX = 500 * (pvMode->pos.iX - 127);
    }

    pvMode->pos.iY = pvObject->pvFamily->Flags.recCameraPositionOffset.bY;
    if (pvMode->pos.iY != 0)
    {
        pvMode->pos.iY = 500 * (pvMode->pos.iY - 127);
    }

    pvMode->pos.iZ = pvObject->pvFamily->Flags.recCameraPositionOffset.bZ;
    if (pvMode->pos.iZ != 0)
    {
        pvMode->pos.iZ = 500 * (pvMode->pos.iZ - 127);
    }
}

// Address: 0x00070AFA
void CameraModeAimAtDirection(IntPoint *piVector)
{
    LOG_INCOMPLETE_FUNCTION()

    CameraModeRecord *pvMode = recCameraState1DE95C.pvMode;

    pvMode->iDistance = Distance(piVector->iX, piVector->iY, piVector->iZ) >> 8;
#if defined(_DEBUG)
    Log("GENERAL.LOG",
        "CAMDIST WRITE site=aimatdirection idx=%d vector=(%d,%d,%d) distBits=0x%X dist=%d",
        (int)(pvMode - rgrecCameraMode1DE4B4),
        piVector->iX, piVector->iY, piVector->iZ,
        Distance(piVector->iX, piVector->iY, piVector->iZ), pvMode->iDistance);
#endif
    pvMode->angles = *GetAngleTripleFromDirection(piVector);
    pvMode->angles.iX = (pvMode->angles.iX + pvMode->pvAim->iX) & 0x7FF;
    pvMode->angles.iY = (pvMode->angles.iY + pvMode->pvAim->iY) & 0x7FF;
    pvMode->angles.iZ = (pvMode->angles.iZ + pvMode->pvAim->iZ) & 0x7FF;
    pvMode->iFlags &= ~8;
    pvMode->iFlags &= ~4;
    CameraModeMarkLockout(0);
}

// Address: 0x00070BCE
void CameraPanLerpAimPosition(IntPoint *piStart, IntPoint *piEnd, int iFrame, int iFrames)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPoint recPosition;

    recCameraState1DE95C.pvMode->iFlags |= 4;
    recCameraState1DE95C.pvMode->iFlags &= ~8;
    recPosition.iX = (piEnd->iX - piStart->iX) * iFrame / (iFrames - 1) + piStart->iX;
    recPosition.iY = (piEnd->iY - piStart->iY) * iFrame / (iFrames - 1) + piStart->iY;
    recPosition.iZ = (piEnd->iZ - piStart->iZ) * iFrame / (iFrames - 1) + piStart->iZ;
    recCameraState1DE95C.pvMode->aimPos = recPosition;
#if defined(_DEBUG)
    Log("GENERAL.LOG",
        "CAMAIMPOS WRITE site=panlerpaimposition idx=%d start=(%d,%d,%d) end=(%d,%d,%d) frame=%d frames=%d aimPos=(%d,%d,%d) flags=0x%X",
        (int)(recCameraState1DE95C.pvMode - rgrecCameraMode1DE4B4),
        piStart->iX, piStart->iY, piStart->iZ,
        piEnd->iX, piEnd->iY, piEnd->iZ,
        iFrame, iFrames,
        recCameraState1DE95C.pvMode->aimPos.iX, recCameraState1DE95C.pvMode->aimPos.iY,
        recCameraState1DE95C.pvMode->aimPos.iZ, recCameraState1DE95C.pvMode->iFlags);
#endif
}

// Address: 0x00070C87
void CameraPanLerpAngleDistance(IntPoint *piStartAngles, IntPoint *piAngleDelta, int iStartDistance,
                                int iTargetDistance, int iFrame, int iFrames)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPoint recLerpedAngles;

    recCameraState1DE95C.pvMode->iFlags &= ~4;
    recCameraState1DE95C.pvMode->iFlags &= ~8;
    recLerpedAngles.iX = piAngleDelta->iX * iFrame / (iFrames - 1) + piStartAngles->iX;
    recLerpedAngles.iY = piAngleDelta->iY * iFrame / (iFrames - 1) + piStartAngles->iY;
    recLerpedAngles.iZ = piAngleDelta->iZ * iFrame / (iFrames - 1) + piStartAngles->iZ;
    AddVectors((int *)&recCameraState1DE95C.pvMode->angles, (int *)&recLerpedAngles,
               (int *)recCameraState1DE95C.pvMode->pvAim);
    recCameraState1DE95C.pvMode->iDistance =
        iFrame * (iTargetDistance - iStartDistance) / (iFrames - 1) + iStartDistance;
#if defined(_DEBUG)
    Log("GENERAL.LOG",
        "CAMDIST WRITE site=panlerpangledistance idx=%d frame=%d frames=%d start=%d target=%d dist=%d angles=(%d,%d,%d)",
        (int)(recCameraState1DE95C.pvMode - rgrecCameraMode1DE4B4),
        iFrame, iFrames, iStartDistance, iTargetDistance,
        recCameraState1DE95C.pvMode->iDistance,
        recCameraState1DE95C.pvMode->angles.iX, recCameraState1DE95C.pvMode->angles.iY,
        recCameraState1DE95C.pvMode->angles.iZ);
#endif
}

