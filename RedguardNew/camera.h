#ifndef CAMERA_H
#define CAMERA_H

#include "redguard.h"
#include "object.h"
#include "collide.h"
#include "xngine.h"

#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif


typedef FloatPoint CameraGlideVector;

typedef IntPoint CameraAngleOffset;

typedef IntPoint CameraPositionOffset;

// Address: 0x001DE4B4
typedef struct CameraOffset1DE4B4
{
    CameraPositionOffset pos;  // 0x00
    CameraAngleOffset angles;  // 0x0C
} CameraOffset1DE4B4;

// Address: 0x001DE9C0
typedef struct CameraPlayerControlInc1DE9C0
{
    int iYInc;  // 0x00
    int iXInc;  // 0x04
} CameraPlayerControlInc1DE9C0;

// Address: 0x001DE4B4
#define CAMERA_MODE_COUNT 9
#define CAMERA_MODE_DEFAULT 0
#define CAMERA_MODE_PLAYER_CONTROL 1
#define CAMERA_MODE_COMBAT 3
#define CAMERA_MODE_HANG 4
#define CAMERA_MODE_ROPE 5
#define CAMERA_MODE_ROPE_ABOVE 6
#define CAMERA_MODE_ROPE_BELOW 7
#define CAMERA_MODE_DEBUG 8

#define CAMERA_OBJECT_ID 2
#define CAMERA_OBJECT_NAME "camera"
#define CAMERA_OBJECT_NAME_SIZE 7

#define CAMERA_NO_SPHERE_SCALE -1

// Address: 0x0003F534
#define CAMERA_PLAYER_CONTROL_MIN_DISTANCE 100

// Address: 0x0003E593
#define CAMERA_COLLISION_SIZE 15

// Address: 0x0003E8E4
#define CAMERA_PRECOLLIDE_DISTANCE 200

// Address: 0x0017BE2F
#define CAMERA_WORLD_SCALE 1024.0f

// Address: 0x0017BE47
#define COLLISION_PUSH_SCALE 256.0

// Address: 0x0017BE33
#define CAMERA_POSITION_SCALE (1.0f / 256.0f)

// Address: 0x0017BE37
#define COLLISION_NORMAL_SCALE (1.0 / 256.0)

// Address: 0x0017BE4F
#define CAMERA_MIN_DISTANCE_POSITION_SCALE 256.0

// Address: 0x0017C12E
#define CAMERA_PROX_UP_SHEATHED_SCALE 0.5f

// Address: 0x0003E4B0
#define CAMERA_OPEN_ERROR_CODE 0x6d
#define CAMERA_OPEN_ERROR_LINE 0x238

#pragma pack(push, 1)

typedef struct CameraModeRecord
{
    CameraPositionOffset pos;  // 0x00
    CameraAngleOffset angles;  // 0x0C
    CameraPositionOffset aimPos;  // 0x18
    CameraPositionOffset recLeftOffset;  // 0x24
    CameraPositionOffset recRightOffset;  // 0x30
    int *piPositionX;  // 0x3C
    CameraPositionOffset playerPos;  // 0x40
    CameraPositionOffset * pvAim;  // 0x4C
    ObjectRecord * pvPlayerObject;  // 0x50
    CameraPositionOffset target;  // 0x54
    int iDistance;  // 0x60
    int iMinDistance;  // 0x64
    int iFlags;  // 0x68
    int iMaxVelocity;  // 0x6C
} CameraModeRecord;

#pragma pack(pop)

RECORD_SIZE_CHECK(CameraModeRecordSizeCheck, CameraModeRecord, 0x70, 124);

typedef struct CameraPanStateBase
{
    CameraPositionOffset recVector;  // 0x00
    CameraPositionOffset recPanVector;  // 0x0C
    int iStartDistance;  // 0x18
    int iTargetDistance;  // 0x1C
    CameraAngleOffset recStartAngles;  // 0x20
    CameraAngleOffset recTargetAngles;  // 0x2C
    CameraAngleOffset recAngleDelta;  // 0x38
} CameraPanStateBase;

typedef struct CameraPanState
{
    CameraPanStateBase recPan;  // 0x00
    CameraPositionOffset recRotatedModePos;  // 0x44
} CameraPanState;

// Address: 0x001DE8A4
#pragma pack(push, 1)
typedef struct CameraParameterSet1DE8A4
{
    float fltProxUp;  // 0x00
    IntPointZXY recTargetOffset;  // 0x04
    int iMinDistanceHalf;  // 0x10
    int iNegativeRightPosition;  // 0x14
    int iDistanceHalf;  // 0x18
    int iOffsetPosZHalf;  // 0x1C
    int iOffsetPosYConstant;  // 0x20
    int iOffsetPosXHalf;  // 0x24
    IntPointZYX recOffsetPos;  // 0x28
    float fltProxUpScaled;  // 0x34
    int iTargetOffsetZHalf;  // 0x38
    int iTargetOffsetXHalf;  // 0x3C
    int iTargetOffsetYConstant;  // 0x40
    int iLeftPosition;  // 0x44
    CameraAngleOffset angles;  // 0x48
    int iMaxAcc;  // 0x54
    CameraPlayerControlInc1DE9C0 recPlayerControlInc;  // 0x58
    int iNegativeMaxYVel;  // 0x60
    int iMaxXAngle;  // 0x64
    int iMinDistance;  // 0x68
    int iMinXAngle;  // 0x6C
    int iObstacleSizeSHL8;  // 0x70
    int iMaxVelocity;  // 0x74
    int iDistance;  // 0x78
} CameraParameterSet1DE8A4;
#pragma pack(pop)

RECORD_SIZE_CHECK(CameraParameterSetSizeCheck, CameraParameterSet1DE8A4, 124, 124);

#define CAMERA_PARAMETER_SHEATHED_Y 6400

// Address: 0x001DE95C
#pragma pack(push, 1)
typedef struct CameraState1DE95C
{
    ObjectRecord *pvObject;  // 0x00
    int iObstacleSizeSHL8;  // 0x04
    int iMaxAcc;  // 0x08
    int iUnknown0C;  // 0x0C
    CameraModeRecord *pvMode;  // 0x10
    CameraPositionOffset recPosition;  // 0x14
    int iUnknown20;  // 0x20
    int iFudgeFactorSHL8;  // 0x24
    XngineSceneState1DE984 recSceneState;  // 0x28, 0x28, 0x40, 0x34, 0x38, 0x3C
    CameraAngleOffset recAngleCopy;  // 0x40
    CameraPositionOffset recCameraLeftOffset;  // 0x4C
    CameraPositionOffset recCameraRightOffset;  // 0x58, 0x58, 0x54
} CameraState1DE95C;
#pragma pack(pop)

RECORD_SIZE_CHECK(CameraStateSizeCheck, CameraState1DE95C, 100, 108);

// Address: 0x001A383D
extern int iScreenResolution;

extern CameraGlideVector recCameraGlidePosition1A36BA;

extern CameraGlideVector recCameraGlideAngles1A36CA;

// Address: 0x001A3835
extern float fCameraProxUp;

// Address: 0x001DE4B4
extern CameraModeRecord rgrecCameraMode1DE4B4[CAMERA_MODE_COUNT];

extern CameraPositionOffset recCameraRopeAboveAim1DE948;
extern CameraPositionOffset recCameraRopeBelowAim1DE92C;

extern CameraPanState recCameraObjPanState1F0060;
extern CameraPanState recCameraObjPanLocState1F00B0;
extern CameraPanStateBase recCameraPlayerPanState1F0124;

extern CameraAngleOffset recLookAngles1F0100;
extern CameraPositionOffset recLookTargetOffset1F010C;
extern CameraAngleOffset recLookAngleDelta1F0118;

// Address: 0x001DE96C

// Address: 0x001DE93C
extern int iCameraMode1DE93C;

// Address: 0x001DE434
extern char strCameraTrace1DE434[128];

// Address: 0x0003D829
void ForceCameraMode(unsigned char bCameraMode);

// Address: 0x0003D876
int DistanceObjectToCameraPosition(struct ObjectRecord *pvObject);

// Address: 0x001DE9C0
extern CameraPlayerControlInc1DE9C0 recCameraPlayerControlInc1DE9C0;

// Address: 0x001A3845
extern int16_t bCameraScriptActive1A3845;

// Address: 0x001A3847
extern int dwCameraScriptDepth1A3847;

// Address: 0x001A384B
extern int16_t bCameraModeLock1A384B;

// Address: 0x001A3851
extern int16_t bCameraRopeModeSelected1A3851;

// Address: 0x001A3841
extern int dwSvfMarker1A3841;

// Address: 0x001DE2B4
extern char strOperatorDepth[384];

// Address: 0x001A3831
extern int dwCameraModeChanged1A3831;

// Address: 0x00160008
extern int iScriptRunFramesElapsed;

// Address: 0x0003D796
int ChangeCameraMode(unsigned char bCameraMode);

// Address: 0x0007092F
CameraModeRecord *CameraModeMarkActive();

// Address: 0x0003F915
CameraModeRecord *CameraBeginScript();

// Address: 0x0003F993
int CameraEndScript(int iArg);

// Address: 0x0003F8F2
int16_t CameraScriptActive();

// Address: 0x0007096B
int16_t CameraModeIsActive();

// Address: 0x001A3839
extern ObjectRecord *pvCameraObject1A3839;

// Address: 0x0004998A
void ClearCameraRecordFields(ObjectRecord *pvObject);

// Address: 0x001DE95C
extern CameraState1DE95C recCameraState1DE95C;

// Address: 0x001DE938
extern int iCameraMaxAngularVelocity;

// Address: 0x001DE940
extern int iCameraStaticRopeThreshold;

extern int iCameraMaxXAngle;
extern int iCameraMinXAngle;

// Address: 0x001A384D
extern int iPlayerControlActive1A384D;

// Address: 0x001DE958
extern int iNegativeCameraMaxYVel;

// Address: 0x001DE8A4
extern CameraParameterSet1DE8A4 recCameraParameterSet1DE8A4;

extern CameraPositionOffset recCameraScratchPosition1DE920;

// Address: 0x001A36C6
extern int iSn;

// Address: 0x001A36D6
extern int bCameraGlideMoveActive1A36D6;

// Address: 0x001A36DE
extern int dwCameraGlideSmoothMarker1A36DE;

// Address: 0x0003FA19
void ReadCameraParameters();

// Address: 0x0003FD55
void ApplyCameraParameters();

// Address: 0x0003D8C2
void SetCameraScenePosition(int iPositionX, int iPositionY, int iPositionZ);

// Address: 0x0003D8F6
void SetCameraSceneAngle(int iAngleX, int iAngleY, int iAngleZ);

// Address: 0x0007094D
void CameraModeMarkInactive();

// Address: 0x0003FFE7
void XngineCameraPosition(XngineSceneState1DE984 *pstateScene);

// Address: 0x0003E4E1
int CameraCollisionPosition(XngineSceneState1DE984 *pstateScene);

// Address: 0x0003E5C5
void CameraModePosition(XngineSceneState1DE984 *pstateScene);

// Address: 0x0003E765
void CameraScapeLimit(XngineSceneState1DE984 *pstateScene);

// Address: 0x0003E833
void CameraSphereCollisionPush(XngineSceneState1DE984 *pstateScene);

// Address: 0x0003EBB7
void CameraTargetOffset(XngineSceneState1DE984 *pstateScene);

// Address: 0x0003F14E
void CameraMinDistanceClamp(XngineSceneState1DE984 *pstateScene);

// Address: 0x0003EED8
int CameraVelocityClamp(XngineSceneState1DE984 *pstateScene);

// Address: 0x0003F27E
void CameraFramePosition();

// Address: 0x0003F656
void CameraSelectRopeMode(int16_t bPlayerOnRope);

// Address: 0x0003F70A
void cameracontroller(ObjectRecord *pvObject);

// Address: 0x000707A3
void cameratestobstruction(ObjectRecord *pvObject, short bObstructMode);

// Address: 0x0006F3B5
void CameraNewTarget(ObjectRecord *pvObject);

// Address: 0x000709A0
void CameraModeApplyFamilyOffsets(ObjectRecord *pvObject);

// Address: 0x00070AFA
void CameraModeAimAtDirection(IntPoint *piVector);

// Address: 0x0003EE5B
void CameraModeMarkLockout(short bLockout);

// Address: 0x00070BCE
void CameraPanLerpAimPosition(IntPoint *piStart, IntPoint *piEnd, int iFrame, int iFrames);

// Address: 0x00070C87
void CameraPanLerpAngleDistance(IntPoint *piStartAngles, IntPoint *piAngleDelta, int iStartDistance, int iTargetDistance, int iFrame, int iFrames);

// Address: 0x0003F570
int16_t CameraSelectPlayerMode(char *pbMode);

// Address: 0x0003D9A4
void OpenCamera();

// Address: 0x0006F455
intptr_t showobjworld(ObjectRecord *pvObject, int iX, int iY, int iZ);

// Address: 0x0006F62B
intptr_t showobjworldpan(ObjectRecord *pvObject, int iX, int iY, int iZ, int iFrames);

// Address: 0x0006F6D7
intptr_t showobj(ObjectRecord *pvObject, int iX, int iY, int iZ);

// Address: 0x0006F89D
intptr_t showobjloc(ObjectRecord *pvObject, int iX, int iY, int iZ);

// Address: 0x00070434
intptr_t showobjrot(ObjectRecord *pvTaskObject, int iX, int iY, int iZ, int iFrames);

// Address: 0x0006FA4E
intptr_t showobjpan(ObjectRecord *pvObject, int iX, int iY, int iZ, int iFrames);

// Address: 0x0006FD09
intptr_t showobjpanloc(ObjectRecord *pvObject, int iX, int iY, int iZ, int iFrames);

// Address: 0x000701B6
intptr_t lookobj(ObjectRecord *pvObject, int iFrames);

// Address: 0x0007045D
intptr_t showplayer(ObjectRecord *pvTaskObject);

// Address: 0x000704FF
intptr_t showplayerpan(ObjectRecord *pvTaskObject, int iFrames);

// Address: 0x00070188
intptr_t lookcyrus(ObjectRecord *pvTaskObject, int iFrames);

// Address: 0x0006FFF0
intptr_t showcyrus(ObjectRecord *pvTaskObject, int iX, int iY, int iZ);

// Address: 0x00070053
intptr_t showcyrusloc(ObjectRecord *pvTaskObject, int iX, int iY, int iZ);

// Address: 0x000700B6
intptr_t showcyruspan(ObjectRecord *pvTaskObject, int iX, int iY, int iZ, int iFrames);

// Address: 0x0007011F
intptr_t showcyruspanloc(ObjectRecord *pvTaskObject, int iX, int iY, int iZ, int iFrames);

// Address: 0x000707D9
intptr_t camerareportpos(ObjectRecord *pvTaskObject);

#ifdef __cplusplus
}
#endif

#endif
// Address: 0x0003F3B8
int16_t PlayerControl();

// Address: 0x0002B057
int AbsDiffClamp2048(int iAngleA, int iAngleB);

// Address: 0x0004009C
int CameraSmoothingGate();

