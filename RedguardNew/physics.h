#ifndef PHYSICS_H
#define PHYSICS_H

#ifdef __cplusplus
extern "C" {
#endif



// Address: 0x001A4BDA
extern int rgaiSwingRamp1A4BDA[70];

// Address: 0x001A4CF2
typedef struct SystemJump1A4CF2
{
    int iJumpTime;  // 0x00
    int iJumpHeight;  // 0x04
} SystemJump1A4CF2;

extern SystemJump1A4CF2 recSystemJump1A4CF2;

extern int iGameSlideSpeed;  // Address: 0x001A4D13
// Address: 0x001A4D2F
typedef struct GameFallSlideHurt1A4D2F
{
    int iFallDeathHeight;  // 0x00
    int iFallBounceHeight;  // 0x04
    int iFallHurtHeight;  // 0x08
    int iFallHurtZap;  // 0x0C
    int iSlideHurtHeight;  // 0x10
    int iSlideHurtZap;  // 0x14
} GameFallSlideHurt1A4D2F;

extern GameFallSlideHurt1A4D2F recGameFallSlideHurt1A4D2F;  // Address: 0x001A4D2F


// Address: 0x001A4CFA
extern int iUnknown1A4CFA;

// Address: 0x001A4CFE
extern int iUnknown1A4CFE;

// Address: 0x001A4D02
extern int iUnknown1A4D02;


// Address: 0x001A4D1F
extern int iUnknown1A4D1F;

// Address: 0x001A4D23
extern int iUnknown1A4D23;

// Address: 0x001A4D27
extern int iUnknown1A4D27;

// Address: 0x001A4D2B
extern int iUnknown1A4D2B;

#ifdef __cplusplus
}
#endif

#endif
