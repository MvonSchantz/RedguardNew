#ifndef HITASK_H
#define HITASK_H

struct ObjectRecord;

#ifdef __cplusplus
extern "C" {
#endif


extern char bCharacterMovedLeft1A4DF9;  // Address: 0x001A4DF9
extern char bCharacterMovedRight1A4DFA;  // Address: 0x001A4DFA
extern char bCharacterMovedForward1A4DFB;  // Address: 0x001A4DFB
extern char bCharacterMovedBackward1A4DFC;  // Address: 0x001A4DFC

// Address: 0x0006A25B
void RunMoveCommand(struct ObjectRecord *pvObject, int iCommand);

// Address: 0x0006BA06
intptr_t playerlineup(struct ObjectRecord *pvTargetObject, int iAngle, int iOffsetX, int iOffsetZ);

// Address: 0x0006BB66
intptr_t playersnap(struct ObjectRecord *pvObject, int iAngle, int iOffsetX, int iOffsetZ);

// Address: 0x0006BC16
int PerformPlayerLineup(struct ObjectRecord *pvTargetObject, int iAngle, int iOffsetX, int iOffsetZ);

// Address: 0x0006BE3F
intptr_t lineup(struct ObjectRecord *pvObject, int iAngle, int iOffsetX, int iOffsetZ);

// Address: 0x0006C1C3
intptr_t waitlineup(struct ObjectRecord *pvObject, struct ObjectRecord *pvTargetObject);

// Address: 0x0006C1FD
int StepTiltAngleTowardsFlat(struct ObjectRecord *pvObject);

// Address: 0x0006C2DF
intptr_t playerfaceobj(struct ObjectRecord *pvTargetObject);

// Address: 0x0006C476
intptr_t objectlineup(struct ObjectRecord *pvObject, int iAngle, int iOffsetX, int iOffsetZ);

// Address: 0x0006C6D0
intptr_t playerparallellineup(struct ObjectRecord *pvTargetObject, int iAngle, int iOffsetX, int iOffsetZ);

// Address: 0x0006C7A7
intptr_t playerpickuplineup(struct ObjectRecord *pvTargetObject, int iAngle, int iOffsetX, int iOffsetZ);

// Address: 0x0006C87E
intptr_t objectparallellineup(struct ObjectRecord *pvObject, int iAngle, int iOffsetX, int iOffsetZ);

// Address: 0x0006C8F4
intptr_t objectpickuplineup(struct ObjectRecord *pvObject, int iAngle, int iOffsetX, int iOffsetZ);

// Address: 0x0006C96A
int PerformParallelLineup(struct ObjectRecord *pvObject, int iBaseAngle, int iX, int iUnused, int iZ);

// Address: 0x0006CC9D
intptr_t playerfacetalk(struct ObjectRecord *pvTargetObject, int iDistance);

// Address: 0x0006D060
intptr_t playerforcetalk(struct ObjectRecord *pvTargetObject, int iDistance);

// Address: 0x0006D0E5
int PerformPickupLineup(struct ObjectRecord *pvObject, int iBaseAngle, int iX, int iY, int iZ);

// Address: 0x0006D8FD
int StepCharacterLeftTowardsPosition(struct ObjectRecord *pvObject, int iX, int iZ);

// Address: 0x0006DA6E
int StepCharacterRightTowardsPosition(struct ObjectRecord *pvObject, int iX, int iZ);

// Address: 0x0006DBDF
int StepCharacterForwardTowardsPosition(struct ObjectRecord *pvObject, int iX, int iZ);

// Address: 0x0006DD33
int StepCharacterBackwardTowardsPosition(struct ObjectRecord *pvObject, int iX, int iZ);

// Address: 0x0006E6B2
void SaveOrRestoreModelPosition(struct ObjectRecord *pvObject);

// Address: 0x0006E704
int MoveCharacterForward(struct ObjectRecord *pvObject, int iSpeed, int iScriptDepth);

#ifdef __cplusplus
}
#endif

#endif
