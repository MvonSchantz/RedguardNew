#ifndef COMBAT_H
#define COMBAT_H

#include "redguard.h"
#include "object.h"

#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif


#define COMBAT_NAME_SIZE 256

#define ATTACK_DATA_SLOTS 3

#define ATTACK_SLOT_COUNT 9
#define DEFEND_SLOT_COUNT 4

#define ATTACK_ANIMATION_BASE 97
#define TAUNT_ANIMATION_BASE 152

#define ATTACK_ENTRY_MIN_RANGE_START 0xFFFF
#define ATTACK_ENTRY_MAX_RANGE_START (-1)

#define TAUNT_RTX_LABEL_SIZE 4

#define TAUNT_TYPE_ENTER_COMBAT 0
#define TAUNT_TYPE_START_ATTACK 1
#define TAUNT_TYPE_TOOK_HIT 2
#define TAUNT_TYPE_LANDED_HIT 3
#define TAUNT_TYPE_BLOCKED_ATTACK 4
#define TAUNT_TYPE_DEMAND_SURRENDER 5
#define TAUNT_TYPE_DYING 6
#define TAUNT_TYPE_KILLED_TARGET 7
#define TAUNT_TYPE_CLAIM_TARGET 8
#define TAUNT_TYPE_ASK_FOR_HELP 9
#define TAUNT_TYPE_DECLINE_UNARMED_TARGET 10
#define TAUNT_TYPE_DECLINE_UNARMED_FEMALE_TARGET 11

// Address: 0x000A1A06
typedef int (*COMBAT_COLLISION_TEST)(struct ObjectRecord *pvAttacker, struct ObjectRecord *pvTarget);

#pragma pack(push, 1)

typedef struct AttackData
{
    int bInUse;  // 0x00
    int iMinRange;  // 0x04
    int iMaxRange;  // 0x08
    int iAnimationFrames;  // 0x0C
    int iFirstCollideFrame;  // 0x10
    int iCollideDuration;  // 0x14
    int iFirstDefendFrame;  // 0x18
    int iDefendDuration;  // 0x1C
    int iDamage;  // 0x20
    int iForce;  // 0x24
    int iType;  // 0x28
    int iDefense;  // 0x2C
    int iAnimation;  // 0x30
    int iArc;  // 0x34
    int iArcCenter;  // 0x38
    int iColVertex;  // 0x3C
    int iColSphereSize;  // 0x40
    COMBAT_COLLISION_TEST pvCollisionTest;  // 0x44
    char bElevation;  // 0x48, 0x4C
} AttackData;

// Address: 0x001A4E31
typedef struct AttackEntry
{
    int iMinRange;  // 0x00
    int iMaxRange;  // 0x04
    int iAnimationFrames;  // 0x08
    int iTotalDamage;  // 0x0C
    int iType;  // 0x10
    int iAttackCount;  // 0x14
    AttackData *rgpAttackData[ATTACK_DATA_SLOTS];  // 0x18, 0x1C, 0x20
} AttackEntry;

// Address: 0x001A4E35
typedef struct DefendEntry
{
    int bInUse;  // 0x00
    int iMinRange;  // 0x04
    int iMaxRange;  // 0x08
    int iAnimationFrames;  // 0x0C
    int iFirstCollideFrame;  // 0x10
    int iCollideDuration;  // 0x14
    int iAnimation;  // 0x18
    int iArc;  // 0x1C
} DefendEntry;

// Address: 0x001A4E39
typedef struct TauntEntry
{
    int iRtxLabel;  // 0x00
    int iAnimation;  // 0x04
    char bType;  // 0x08
} TauntEntry;

#define COMBAT_WEAPON_TIMER_SHEATHING 24

// Address: 0x0007775A
#define DIALOG_STATE_FLAG_ATTACK_ANIMATION 0x01
#define DIALOG_STATE_FLAG_DEFEND_ANIMATION 0x02
#define DIALOG_STATE_FLAG_WEAPON_DRAWN 0x04
#define DIALOG_STATE_FLAG_SHEATHING 0x08
#define DIALOG_STATE_FLAG_DRAWING 0x10
#define DIALOG_STATE_FLAG_ATTACK_COLLIDE 0x20

// Address: 0x00074EED
#define COMBAT_ANIMATION_STATE_ATTACK 1
#define COMBAT_ANIMATION_STATE_DEFEND 2

// Address: 0x00074234
#define COMBAT_MODE_NONE (-1)
#define COMBAT_MODE_DEFEND 9

// Address: 0x0007265E
#define ATTACK_SLOT_DISARM 8

struct RtxEntry;

struct AnimationRecord;

typedef struct CombatRecord
{
    struct CombatRecord *pNext;  // 0x00
    struct ObjectRecord * pvObject;  // 0x04
    struct ObjectRecord *pvTargetObject;  // 0x08
    int iSerial;  // 0x0C
    // 0x10
    // 0x1C
    IntPoint recLineTop10;  // 0x10
    IntPoint recLineBot1C;  // 0x1C
    IntPoint recLastGoodPos28;  // 0x28
    struct AnimationRecord *pvData34;  // 0x34
    int iCombatMode;  // 0x38, 0x48, 0x105
    int iAttackMinRange;  // 0x3C
    int iAttackMaxRange;  // 0x40
    int iIdealRange;  // 0x44
    int iCurrentAttackSlot;  // 0x48, 0x151, 0x38
    int iDefendIndex;  // 0x4C
    int iCombatCurrentAnimation;  // 0x50
    int iMass;  // 0x54
    int iStrength;  // 0x58
    int iArmor;  // 0x5C
    int16_t wAttackVertexIndex;  // 0x60
    int iCombatSphereSize;  // 0x62, 0x0E
    ObjectSizeRecord recObjectSize;  // 0x66
    struct SphereRecord *pvFightSphere;  // 0x97
    ObjectSizeRecord recFightSize;  // 0x9B, 0x8D
    struct SphereRecord *pvDefendSphere;  // 0xCC
    ObjectSizeRecord recDefendSize;  // 0xD0, 0x91
    TauntEntry **pvTauntList;  // 0x101
    AttackEntry * rgpAttack[9];  // 0x105
    DefendEntry * rgpDefend[4];  // 0x129
    int iStamina;  // 0x139
    int iDeadPanicGroup;  // 0x13D
    int iCombatTargetHitCount;  // 0x141
    int iAttackedByArmedAttacker;  // 0x145
    int iTauntCount;  // 0x149
    int iCombatAnimationState;  // 0x14D
    int iCurrentAttackDataIndex;  // 0x151, 0x48
    int iWeapon;  // 0x155
    int iCombatDelay;  // 0x159
    int iAlignment;  // 0x15D
    int iAttackSkill;  // 0x161
    int iDefenseSkill;  // 0x165
    int iAggression;  // 0x169
    int iDefensiveness;  // 0x16D
    int iAllied;  // 0x171
    int iCombatGroup;  // 0x175
    int bDialogLineInUse;  // 0x179, 0x17D
    int iDialogLineIndex;  // 0x17D
    struct RtxEntry *pvDialogRtxEntry;  // 0x181, 0x17D
    int iChattiness;  // 0x185
    int iTwitchiness;  // 0x189
    unsigned char bDialogFlags;  // 0x18D
    int iCompassLast18E;  // 0x18E
    int iCompassMove192;  // 0x192
    int iCompassCount196;  // 0x196, 0x192
    int iInSightCounter;  // 0x19A
    int iCombatInsightMode;  // 0x19E, 0x145
    int iWeaponTimer;  // 0x1A2
} CombatRecord;

#pragma pack(pop)

RECORD_SIZE_CHECK(AttackDataSizeCheck, AttackData, 73, 77);
RECORD_SIZE_CHECK(AttackEntrySizeCheck, AttackEntry, 36, 48);
RECORD_SIZE_CHECK(DefendEntrySizeCheck, DefendEntry, 32, 32);
RECORD_SIZE_CHECK(TauntEntrySizeCheck, TauntEntry, 9, 9);
RECORD_SIZE_CHECK(CombatRecordSizeCheck, CombatRecord, 0x1A6, 506);

// Address: 0x00074234
struct CombatRecord *BuildCombatRecord(struct ObjectRecord *pvObject);

// Address: 0x00074026
void BuildCombatTauntList(ObjectRecord *pvObject);

// Address: 0x00073EDE
int SetAttackEntryAnimationFrames(ObjectRecord *pvObject, int iAttackSlot);

// Address: 0x00076D17
int GetAttackEntryType(ObjectRecord *pvObject, int iAttackSlot);

// Address: 0x00076C7E
int GetCombatCurrentAttackDataIndex(ObjectRecord *pvObject);

// Address: 0x00076B1E
int GetAttackDataAnimation(ObjectRecord *pvObject, int iAttackSlot, int iAttackDataIndex);
int GetAttackDataFrameCount(ObjectRecord *pvObject, int iAttackSlot, int iAttackDataIndex);
int GetAttackDataCollideDuration(ObjectRecord *pvObject, int iAttackSlot, int iAttackDataIndex);
int GetAttackDataFirstCollideFrame(ObjectRecord *pvObject, int iAttackSlot, int iAttackDataIndex);
int GetAttackDataDamage(ObjectRecord *pvObject, int iAttackSlot, int iAttackDataIndex);

// Address: 0x00076AD7
int GetAttackDataType(ObjectRecord *pvObject, int iAttackSlot, int iAttackDataIndex);
int GetAttackDataFirstDefendFrame(ObjectRecord *pvObject, int iAttackSlot, int iAttackDataIndex);
int GetAttackDataDefendDuration(ObjectRecord *pvObject, int iAttackSlot, int iAttackDataIndex);
int GetAttackDataArc(ObjectRecord *pvObject, int iAttackSlot, int iAttackDataIndex);
int GetAttackDataArcCenter(ObjectRecord *pvObject, int iAttackSlot, int iAttackDataIndex);

// Address: 0x00076BBB
int GetAttackDataDamageOfCurrentAttack(ObjectRecord *pvObject);
int GetAttackDataAnimationOfCurrentAttack(ObjectRecord *pvObject);
int GetAttackDataFirstCollideFrameOfCurrentAttack(ObjectRecord *pvObject);
int GetAttackDataCollideDurationOfCurrentAttack(ObjectRecord *pvObject);

// Address: 0x00076C40
int GetAttackDataTypeOfCurrentAttack(ObjectRecord *pvObject);
int GetAttackDataFirstDefendFrameOfCurrentAttack(ObjectRecord *pvObject);
int GetAttackDataDefendDurationOfCurrentAttack(ObjectRecord *pvObject);

// Address: 0x00076E88
int GetAttackDataDefenseIndexOfCurrentAttack(ObjectRecord *pvObject);

// Address: 0x000774BC
int GetAttackDataDefenseIndexOfCurrentAttackIfCombatField038IsValid(ObjectRecord *pvObject);

// Address: 0x000770EC
int IsObjectInCurrentAttackCollideFrame(ObjectRecord *pvObject);

// Address: 0x00077457
int IsObjectInCurrentAttackDefendFrame(ObjectRecord *pvObject);

// Address: 0x0007767E
int RunAttackDataCollisionTest(ObjectRecord *pvObject, void *pvTarget, int iAttackSlot, int iAttackDataIndex);

// Address: 0x000776CC
int RunCurrentAttackDataCollisionTest(ObjectRecord *pvObject, void *pvTarget);

// Address: 0x00076F66
int GetAttackDataColVertex(ObjectRecord *pvObject, int iAttackSlot, int iAttackDataIndex);

// Address: 0x00076FAD
int GetAttackDataColSphereSize(ObjectRecord *pvObject, int iAttackSlot, int iAttackDataIndex);

// Address: 0x00076FF4
int GetAttackDataColVertexOfCurrentAttack(ObjectRecord *pvObject);

// Address: 0x00077032
int GetAttackDataColSphereSizeOfCurrentAttack(ObjectRecord *pvObject);

// Address: 0x00077198
int GetAttackDataArcOfCurrentAttack(ObjectRecord *pvObject);

// Address: 0x0007721D
int GetAttackDataArcCenterOfCurrentAttack(ObjectRecord *pvObject);

// Address: 0x0007725B
int GetAttackDataElevationIfValid(ObjectRecord *pvObject, int iAttackSlot, int iAttackDataIndex);

// Address: 0x0007736B
int GetAttackDataElevationOfCurrentAttack(ObjectRecord *pvObject);

// Address: 0x00074E57
int RunObjectCombatPass(ObjectRecord *pvObject, int iCombatStartRequest);

// Address: 0x00075259
#define COMBAT_MODE_DEFEND 9

// Address: 0x0007540E
intptr_t StartCombatMode0(ObjectRecord *pvObject, int iCombatMode, intptr_t ptrCombatDebugValue1, int iCombatDebugValue2);

// Address: 0x00075708
intptr_t StartCombatMode3(ObjectRecord *pvObject, int iCombatMode, intptr_t ptrCombatDebugValue1, int iCombatDebugValue2);

// Address: 0x000757D8
intptr_t StartCombatMode5(ObjectRecord *pvObject, int iCombatMode, intptr_t ptrCombatDebugValue1, int iCombatDebugValue2);

// Address: 0x0007558E
intptr_t StartCombatMode6(ObjectRecord *pvObject, int iCombatMode, intptr_t ptrCombatDebugValue1, int iCombatDebugValue2);

// Address: 0x0007575C
intptr_t StartCombatMode8(ObjectRecord *pvObject, int iCombatMode, intptr_t ptrCombatDebugValue1, int iCombatDebugValue2);

// Address: 0x0007545F
intptr_t StartCombatMode1(ObjectRecord *pvObject, int iCombatMode, intptr_t ptrCombatDebugValue1, int iCombatDebugValue2);

// Address: 0x000754F6
intptr_t StartCombatMode2(ObjectRecord *pvObject, int iCombatMode, intptr_t ptrCombatDebugValue1, int iCombatDebugValue2);

// Address: 0x000755E2
intptr_t StartCombatMode4(ObjectRecord *pvObject, int iCombatMode, intptr_t ptrCombatDebugValue1, int iCombatDebugValue2);

// Address: 0x000751AA
void StartCombatMode9(ObjectRecord *pvObject);

// Address: 0x00075279
int perhaps_RunPlayerAutoDefend();

// Address: 0x00074D15
intptr_t StartObjectCombatMode(ObjectRecord *pvObject, int iCombatMode, intptr_t ptrCombatDebugValue1, int iCombatDebugValue2);

// Address: 0x00076729
int TestAttackElevationAgainstTarget(ObjectRecord *pvObject, ObjectRecord *pvTarget, int iAttackSlot, void *pvCombatDebugValue);

// Address: 0x00076879
int IsAttackSlotArcCoveringTarget(ObjectRecord *pvObject, ObjectRecord *pvTarget, int iAttackSlot);

// Address: 0x0007692B
#define ATTACK_ARC_CENTER_QUARTER_TURN 512

// Address: 0x00076997
int IsAttackSlotScaledArcCoveringTarget(ObjectRecord *pvObject, ObjectRecord *pvTarget, int iAttackSlot, float fltArcScale);

// Address: 0x001F0174
extern char strCombatText1F0174[];

// Address: 0x00074AA5
void FreeCombatBlocks(ObjectRecord *pvObject);

// Address: 0x00075DF1
void ClearObjectDialogEntry(ObjectRecord *pvObject);

// Address: 0x000A1A06
int CombatSphereCollisionTest(ObjectRecord *pvAttacker, ObjectRecord *pvTarget);

// Address: 0x0009FC9C
int CombatArcCollisionTest(ObjectRecord *pvAttacker, ObjectRecord *pvTarget);

// Address: 0x00074BCD
int FollowUpObjectDefendState(ObjectRecord *pvObject, int iValue);

// Address: 0x00075C93
int ShowObjectDialog(ObjectRecord *pvObject, int iLabel, int iAnimationGroup);

// Address: 0x000A17C8
int CombatVertexCollisionTest(ObjectRecord *pvAttacker, ObjectRecord *pvTarget);

#pragma pack(push, 1)
typedef struct CombatTables1A4E31
{
    AttackEntry * pvAttack;  // 0x00
    DefendEntry * pvDefend;  // 0x04
    TauntEntry * pvTaunt;  // 0x08
} CombatTables1A4E31;
#pragma pack(pop)

RECORD_SIZE_CHECK(CombatTablesSizeCheck, CombatTables1A4E31, 12, 24);

// Address: 0x001A4E31
extern CombatTables1A4E31 recCombatTables1A4E31;

// Address: 0x001A4E2D
extern CombatRecord *pvCombatChainHead1A4E2D;

// Address: 0x001A4E3D
extern int iCombatSerialCounter1A4E3D;

// Address: 0x001F0590
extern int iFirstTauntIndex1F0590;

// Address: 0x001F0588
extern int iAttackCount;

// Address: 0x001F0578
extern int iDefendCount;

// Address: 0x001F0574
extern int iTauntCount;

// Address: 0x001F057C
typedef struct CombatSwordClanks1F057C
{
    int iSwordClank2;  // 0x00
    int iSwordClank1;  // 0x04
} CombatSwordClanks1F057C;

extern CombatSwordClanks1F057C recCombatSwordClanks1F057C;

// Address: 0x001F0584
extern int iCombatChainCount1F0584;

// Address: 0x001F058C
extern int iNonEngagedSpacing;

// Address: 0x001F0594
extern int iInCombatThreshold;


// Address: 0x000AA36F
intptr_t IsOnEdge(ObjectRecord *pvObject);

// Address: 0x000AA739
intptr_t IsInAir(ObjectRecord *pvObject);

// Address: 0x000AA7D6
intptr_t IsBouncing(ObjectRecord *pvObject);

// Address: 0x000AA81D
intptr_t IsInWater(ObjectRecord *pvObject);

// Address: 0x000AA864
intptr_t IsInDeepWater(ObjectRecord *pvObject);

// Address: 0x000AA8A9
intptr_t IsInLava(ObjectRecord *pvObject);

// Address: 0x000AA8E2
int IsInWaterOrLava(ObjectRecord *pvObject);

// Address: 0x000AA945
intptr_t IsLightingTorch(ObjectRecord *pvObject);

// Address: 0x000AA9BF
intptr_t IsUnlightingTorch(ObjectRecord *pvObject);

// Address: 0x000AAA39
intptr_t IsLightingOrUnlighting(ObjectRecord *pvObject);

// Address: 0x000AABEB
int IsObjectHitOrJumping(ObjectRecord *pvObject);

// Address: 0x000AAC45
int IsObjectWalking(ObjectRecord *pvObject);

// Address: 0x000AA47D
intptr_t IsSheathingSword(ObjectRecord *pvObject);

// Address: 0x000AA4F7
intptr_t IsDrawingSword(ObjectRecord *pvObject);

// Address: 0x000AA570
intptr_t IsDrawingOrSheathing(ObjectRecord *pvObject);

// Address: 0x000AA5AD
intptr_t iscarryingweapon(ObjectRecord *pvObject);

// Address: 0x000AA66F
intptr_t IsCombatCapable(ObjectRecord *pvObject);

// Address: 0x000AA6F1
intptr_t isshellscript(ObjectRecord *pvObject);

// Address: 0x000AA3C5
intptr_t IsHoldingWeapon(ObjectRecord *pvObject);

// Address: 0x000AAA76
int IsCharacterKnockedDown(ObjectRecord *pvObject);

// Address: 0x000A0E77
void RunObjectTauntOfType(ObjectRecord *pvObject, int iTauntType);

// Address: 0x00072CB1
int perhaps_RunAttackSlotArcTargetTaunt(ObjectRecord *pvObject, int iAttackSlot);

// Address: 0x00072DC6
int perhaps_IsAnyAttackSlotArcTargetUnengaged(ObjectRecord *pvObject, int iAttackSlot);

// Address: 0x00073D19
void OpenCombatSystem(void);

// Address: 0x00072A9E
void RunObjectCombat(ObjectRecord *pvObject);

// Address: 0x0007265E
void RunObjectCombatMessagePass(ObjectRecord *pvObject);

// Address: 0x00075E6C
void disarm(struct ObjectRecord *pvObject);

// Address: 0x000B4563
intptr_t swordai(struct ObjectRecord *pvObject);

// Address: 0x000B4793
intptr_t projectileai(struct ObjectRecord *pvObject);

// Address: 0x00077893
int CombatNodeMoveMeasure(ObjectRecord *pvObject);

// Address: 0x00073DC5
void DeinitializeCombatSystem(void);

// Address: 0x0007513F
int GetCombatField038(ObjectRecord *pvObject);

// Address: 0x00075180
void SetCombatField038(ObjectRecord *pvObject, int iValue);

// Address: 0x00076CAD
int GetCombatField048(ObjectRecord *pvObject);

// Address: 0x00077531
int GetCombatDefendIndex(ObjectRecord *pvObject);

// Address: 0x0007755D
void SetCombatDefendIndex(ObjectRecord *pvObject, int iValue);

// Address: 0x00077587
int GetCombatField145(ObjectRecord *pvObject);

// Address: 0x000775B6
void SetCombatField145(ObjectRecord *pvObject, int iValue);

// Address: 0x00077622
int GetCombatField139(ObjectRecord *pvObject);

// Address: 0x00077651
void SetCombatField139(ObjectRecord *pvObject, int iValue);

// Address: 0x00077822
int GetCombatDialogFlagBit20(ObjectRecord *pvObject);

// Address: 0x00077859
void SetCombatDialogFlagBit20(ObjectRecord *pvObject, char bValue);

// Address: 0x000775F6
int GetCombatSerial(ObjectRecord *pvObject);

// Address: 0x000777F8
void ClearCombatDialogAnimationFlags(ObjectRecord *pvObject);

// Address: 0x000A05D0
int IsObjectEngagedInCombat(ObjectRecord *pvObject);

// Address: 0x000A0638
ObjectRecord *GetCombatTargetPlayerObject();

// Address: 0x00076033
int FindCombatAttackerInMapChain(ObjectRecord *pvTarget, ObjectRecord **ppvAttacker);

// Address: 0x00075F4F
ObjectRecord *FindCombatAttackerOfObject(ObjectRecord *pvTarget);

// Address: 0x00075C3F
struct RtxEntry *GetRtxEntryAndStopItsSound(int iLabel);

// Address: 0x00072F3F
void ClearObjectCombatState(ObjectRecord *pvObject);

// Address: 0x00075953
int StepObjectTowardTarget(ObjectRecord *pvObject, ObjectRecord *pvTarget);

// Address: 0x00075A20
void RunObjectDeath(ObjectRecord *pvObject, char bFlag);

// Address: 0x00075B92
void RunAiDeathAnimation(ObjectRecord *pvObject, char bFlag);

// Address: 0x00075F9B
ObjectRecord *FindEngagedAttackerInChainFrom(ObjectRecord *pvTarget, ObjectRecord *pvFromAttacker);

// Address: 0x000760D3
int16_t FindNearestEngagedAttackerOfObject(ObjectRecord *pvTarget, ObjectRecord **ppvAttacker);

// Address: 0x00076595
int FindEngagedCombatAttackerInMapChain(ObjectRecord *pvObject, ObjectRecord **ppvAttacker);

// Address: 0x00076626
int AreObjectsAttackingSameTarget(ObjectRecord *pvObject, ObjectRecord *pvOther);

// Address: 0x00076682
int FindArmedAttackerInChainAroundObject(ObjectRecord *pvObject, ObjectRecord **ppvAttacker);

// Address: 0x0007617C
void RunCombatWeaponAttackPass(ObjectRecord *pvVictim, ObjectRecord *pvAttacker);

// Address: 0x00076313
void RunCombatBareHandAttackPass(ObjectRecord *pvVictim, ObjectRecord *pvAttacker);

// Address: 0x000764C1
void ApplyAttackDamageToVictim(ObjectRecord *pvVictim, ObjectRecord *pvAttacker);

// Address: 0x000BF3B5
void RunHitVictimCombatPass(ObjectRecord *pvObject);

#ifdef __cplusplus
}
#endif

#endif
