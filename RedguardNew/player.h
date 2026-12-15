#ifndef PLAYER_H
#define PLAYER_H

#include "object.h"

#ifdef __cplusplus
extern "C" {
#endif


// Address: 0x001A3865
extern ObjectRecord *pvPlayerObject;

// Address: 0x001A385D
extern ObjectRecord *pvPlayerObjectA;
extern ObjectRecord *pvPlayerObjectB;

// Address: 0x001A38B1
extern int iPlayerFlag1A38B1;

extern int iCyrusWalkMode;  // Address: 0x001DEA0C
extern int iCyrusSheathSwordDelay;  // Address: 0x001DEA28
extern int16_t iCyrusAutoDefend;  // Address: 0x001DEA40
extern int iMiscCyrusDefendInterval;  // Address: 0x001DE9E4

#define CYRUS_MESSAGE_FRAMES 24

// Address: 0x001DE9DC
typedef struct CyrusMessageFrames1DE9DC
{
    int iAutoDefendFrames;  // 0x00
    int iWalkModeFrames;  // 0x04
} CyrusMessageFrames1DE9DC;
extern CyrusMessageFrames1DE9DC recCyrusMessageFrames1DE9DC;

extern int iSystemSlideRange;  // Address: 0x001EFC00
extern int iSystemStandingHeight;  // Address: 0x001EFC10

// Address: 0x001A3869
extern int bPlayerBActive1A3869;

// Address: 0x001DEA2C
typedef struct PlayerHealth1DEA2C
{
    int iHealth;  // 0x00
    int iHealthMax;  // 0x04
} PlayerHealth1DEA2C;

extern PlayerHealth1DEA2C recPlayerHealth1DEA2C;

extern int iPlayerState1A3871;  // Address: 0x001A3871
extern int iPlayerState1A3875;  // Address: 0x001A3875
extern int iPlayerState1A3879;  // Address: 0x001A3879
extern int iPlayerState1A387D;  // Address: 0x001A387D
extern int iPlayerState1A3881;  // Address: 0x001A3881
extern int iPlayerState1A3885;  // Address: 0x001A3885
extern int iPlayerState1A3889;  // Address: 0x001A3889
extern int iPlayerState1A388D;  // Address: 0x001A388D
extern int iPlayerState1A3891;  // Address: 0x001A3891
extern int iPlayerState1A38A1;  // Address: 0x001A38A1

extern ObjectRecord *pvPlayerStateObject1A3899;  // Address: 0x001A3899
extern int iPlayerState1A38AD;  // Address: 0x001A38AD
extern int iPlayerState1A38C1;  // Address: 0x001A38C1
extern int iPlayerState1DE9C8;  // Address: 0x001DE9C8
extern int iPlayerState1DE9CC;  // Address: 0x001DE9CC
extern int iPerhapsRopeTurnAmount1DE9D0;  // Address: 0x001DE9D0
extern int iPlayerState1DE9D4;  // Address: 0x001DE9D4
extern int iPlayerState1DE9E8;  // Address: 0x001DE9E8
extern int iPlayerState1DE9EC;  // Address: 0x001DE9EC
extern int iPlayerState1DE9FC;  // Address: 0x001DE9FC
extern int iPlayerState1DEA10;  // Address: 0x001DEA10

// Address: 0x000403F6
void OpenPlayers(int iPositionX, int iPositionY, int iPositionZ, int iFlags);

// Address: 0x0004048B
void OpenPlayer(ObjectRecord *pvObject, char *strName, int iPositionX, int iPositionY, int iPositionZ, int iFlags);

// Address: 0x00052127
void ResetPlayerObject(ObjectRecord *pvObject);

// Address: 0x00042EBD
int IsPlayerObject(ObjectRecord *pvObject);

// Address: 0x00042F00
int IsInactivePlayerObject(ObjectRecord *pvObject);

// Address: 0x001A3895
extern int iUnknown1A3895;

// Address: 0x001A389D
extern int iUnknown1A389D;

// Address: 0x001A38A5
extern int iHandle1A38A5;

// Address: 0x001A38A9
extern int iUnknown1A38A9;

// Address: 0x001A38B5
extern int perhaps_iPlayerDeathAnimationGroup1A38B5;

// Address: 0x001A38B9
extern int perhaps_iPlayerDeathFrameCount1A38B9;

// Address: 0x001A38BD
extern int iGameWon1A38BD;

// Address: 0x001A38C5
extern int iPerhapsPlayerLineupResult1A38C5;

// Address: 0x001A38C9
extern int iPlayerPushPending1A38C9;

// Address: 0x001A38D1
extern int iPlayerPopPending1A38D1;

// Address: 0x001A38D5
extern int16_t wPlayerFreeCameraActive1A38D5;

// Address: 0x001DE9D8
extern int iPlayerDefendInterval1DE9D8;

// Address: 0x001DE9F0
typedef struct UnknownTriple1DE9F0
{
    int iUnknown0;  // 0x00
    int iUnknown4;  // 0x04
    int iUnknown8;  // 0x08
} UnknownTriple1DE9F0;
extern UnknownTriple1DE9F0 recUnknownTriple1DE9F0;

// Address: 0x001DEA00
extern int iUnknown1DEA00;

// Address: 0x001DEA04
extern int iUnknown1DEA04;

// Address: 0x001DEA14
extern int perhaps_iPlayerDeathMode1DEA14;

// Address: 0x001DEA18
extern IntPoint recPlayerDeathPosition1DEA18;

// Address: 0x001DEA24
extern int iUnknown1DEA24;

// Address: 0x001DEA34
typedef struct UnknownTriple1DEA34
{
    int iUnknown0;  // 0x00
    int iUnknown4;  // 0x04
    int iUnknown8;  // 0x08
} UnknownTriple1DEA34;
extern UnknownTriple1DEA34 recUnknownTriple1DEA34;

// Address: 0x001EFBEC
typedef struct UnknownTriple1EFBEC
{
    int iUnknown0;  // 0x00
    int iUnknown4;  // 0x04
    int iUnknown8;  // 0x08
} UnknownTriple1EFBEC;
extern UnknownTriple1EFBEC recUnknownTriple1EFBEC;

// Address: 0x001EFBF8
extern int iUnknown1EFBF8;

// Address: 0x001EFC04
extern int iUnknown1EFC04;

// Address: 0x00042C33
void CyrusWalkModeFrame();

// Address: 0x00042D76
void CyrusAutoDefendFrame();

// Address: 0x00042F77
intptr_t popplayer(struct ObjectRecord *pvObject);

// Address: 0x00042FA5
intptr_t pushplayer(struct ObjectRecord *pvObject, int iUnused);

// Address: 0x00042FD4
void ApplyPlayerPop42FD4();

// Address: 0x00043041
void ApplyPlayerPush43041();

// Address: 0x00043092
void CopyPlayerState(struct ObjectRecord *pvDstObject, struct ObjectRecord *pvSrcObject);

// Address: 0x00041F5F
void PlayHurtAnimation(struct ObjectRecord *pvObject);

// Address: 0x000407C2
void playermain(struct ObjectRecord *pvObject);

// Address: 0x00041827
void PickPlayerCombatTarget41827();

// Address: 0x000418C3
void RunPlayerCombat(struct ObjectRecord *pvObject);

// Address: 0x00042733
intptr_t wongame(struct ObjectRecord *pvObject);

// Address: 0x00042761
void perhaps_RunPlayerDeadAnimation42761();

#ifdef __cplusplus
}
#endif

#endif


