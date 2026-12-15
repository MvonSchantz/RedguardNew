#ifndef COMBATAI_H
#define COMBATAI_H

#ifdef __cplusplus
extern "C" {
#endif


struct ObjectRecord;

// Address: 0x000A0372
int IsObjectFacingTarget(struct ObjectRecord *pvObject, struct ObjectRecord *pvTarget);

// Address: 0x000A0426
int AreObjectAndCombatTargetFacingEachOther(struct ObjectRecord *pvObject);

// Address: 0x000A04FB
int AreObjectAndCombatTargetFacingSameDirection(struct ObjectRecord *pvObject);

// Address: 0x000A05AB
#define COMBAT_AI_TARGET_SAME_DIRECTION_ANGLE_GATE 256

// Address: 0x000A04D6
#define COMBAT_AI_TARGET_FACING_ANGLE_GATE 768

// Address: 0x000A151E
#define COMBAT_AI_TARGET_DISTANCE_CLEAR 25000
#define COMBAT_AI_TARGET_DISTANCE_WALK 500000

// Address: 0x000A1692
#define COMBAT_AI_TARGET_HIT_COUNT_TAUNT_LIMIT 10

// Address: 0x000A1787
#define COMBAT_AI_TARGET_SIGHT_RANGE 0x80000

// Address: 0x000A12A4
#define COMBAT_AI_RANGE_ANGLE_GATE 128

// Address: 0x0009FA5F
#define COMBAT_SPACING_NO_ATTACKER_ANGLE 1024

// Address: 0x001F7354
extern int iCombatPassTimerTick1F7354;

// Address: 0x001F7358
extern int iCombatPassTargetDistance1F7358;

// Address: 0x001F735C
extern int iCombatPassFrameStep1F735C;

// Address: 0x000A145F
void RunObjectCombatAiMeasure(struct ObjectRecord *pvObject);

// Address: 0x000A174F
int IsObjectCombatTargetInSight(struct ObjectRecord *pvObject);

// Address: 0x000A06DD
int MoveObjectTowardCombatTarget(struct ObjectRecord *pvObject);

// Address: 0x000A067B
int IsAnyObjectDefendEntryInUse(struct ObjectRecord *pvObject);

// Address: 0x000A1ACA
int IsObjectCurrentAttackCollideWindowPassed(struct ObjectRecord *pvObject);

// Address: 0x000A1FBD
int IsObjectBlockingObjectAttack(struct ObjectRecord *pvDefender, struct ObjectRecord *pvAttacker);

// Address: 0x0009F9E2
int GetCombatantAngleAtTarget(struct ObjectRecord *pvObject, struct ObjectRecord *pvTarget, struct ObjectRecord *pvAttacker);

// Address: 0x0009FA96
int RunCombatAttackerSpacingMeasure(struct ObjectRecord *pvObject);

// Address: 0x0009FE19
int IsTargetDistanceInsideAttackSlotRange(struct ObjectRecord *pvObject, struct ObjectRecord *pvTarget, int iAttackSlot);

// Address: 0x0009FEA2
int PickRandomObjectAttackSlot(struct ObjectRecord *pvObject);

// Address: 0x000A0045
int PickFastestCollidingObjectAttackSlot(struct ObjectRecord *pvObject, int *piAttackSlot);

// Address: 0x0009FF21
int PickFastestCollidingObjectAttackSlotForDefendingTarget(struct ObjectRecord *pvObject, int *piAttackSlot);

// Address: 0x000A0140
int PickObjectAttackSlot(struct ObjectRecord *pvObject);

// Address: 0x000A031A
int IsObjectCombatTargetArmed(struct ObjectRecord *pvObject);

// Address: 0x0009FF5C
#define COMBAT_AI_ATTACK_SLOT_COUNT 9
#define COMBAT_AI_RANDOM_ATTACK_SLOT_COUNT 6

// Address: 0x0009FF3B
#define COMBAT_AI_NO_COLLIDE_FRAME 0x10000

// Address: 0x000A0015
#define COMBAT_AI_ATTACK_SLOT_FALLBACK 4

// Address: 0x000A11B6
void RunObjectCombatRangeMeasure(struct ObjectRecord *pvObject);

// Address: 0x000A0773
void RunObjectCombatDefendMeasure(struct ObjectRecord *pvObject);

// Address: 0x000A0B15
void RunObjectCombatAttackMeasure(struct ObjectRecord *pvObject);

// Address: 0x000A1B32
void RunObjectCombatCollidePass(struct ObjectRecord *pvObject);

#ifdef __cplusplus
}
#endif

#endif
