#ifndef PARTICLE_H
#define PARTICLE_H

#ifdef __cplusplus
extern "C" {
#endif


// Address: 0x000BEED6
#define PARTICLE_RECORD_SIZE 86

#pragma pack(push, 1)
typedef struct IncompleteParticleRecord
{
    int iFlags;  // 0x00
    int16_t wFlatColor;  // 0x04
    int16_t wTextureIndex;  // 0x06
    int iTimeToLive;  // 0x08
    IntPoint recPosition;  // 0x0C
    int dwOffset018;  // 0x18
    int dwOffset01C;  // 0x1C
    int dwOffset020;  // 0x20
    int dwOffset024;  // 0x24
    int dwOffset028;  // 0x28
    int dwOffset02C;  // 0x2C
    IntPoint recVelocity;  // 0x30
    int iVerticalAcceleration;  // 0x3C
    int iVerticalAccelerationStep;  // 0x40
    int iVelocityScale;  // 0x44
    int iVelocityScaleStep;  // 0x48
    int16_t wRadius;  // 0x4C
    int16_t wIntensity;  // 0x4E
    int dwOffset050;  // 0x50
    int16_t wOffset054;  // 0x54
} IncompleteParticleRecord;
#pragma pack(pop)
RECORD_SIZE_CHECK(IncompleteParticleRecordSizeCheck, IncompleteParticleRecord, 0x56, 0x56);

// Address: 0x00200C98
extern struct IncompleteParticleRecord *pvParticleArray200C98;

// Address: 0x00200C9C
extern int iParticleCount200C9C;

// Address: 0x001A6F9F
extern int bParticleSystemOpen1A6F9F;

// Address: 0x000BEEB1
void OpenParticleEffectsSystem(int iParticleCount);

// Address: 0x000BEF06
void CloseParticleEffectsSystem(void);

// Address: 0x000BEF57
void DrawParticleSceneBEF57();

// Address: 0x000BF248
struct IncompleteParticleRecord *FindFreeParticleRecord();

// Address: 0x000BF423
void SetParticleVelocity(struct IncompleteParticleRecord *pvParticle, int iSpreadMode, int iVelocity);

// Address: 0x000BF0DC
void StepParticleRecord(struct IncompleteParticleRecord *pvParticle);

// Address: 0x000BF077
void StepParticles();

// Address: 0x000BF2CD
int EmitParticles(int iCount, int *piPosition, int iFlags, int iVerticalAccelerationStep, int iSpreadMode, int iVelocity, int iFlatColor, int iTimeToLive);

// Address: 0x000BF3CF
intptr_t scriptparticles(struct ObjectRecord *pvObject, int iVerticalOffset, int iParticleCount, int iFlags, int iVerticalAccelerationStep, int iSpreadMode, int iVelocity, int iFlatColor, int iTimeToLive);

#ifdef __cplusplus
}
#endif

#endif
