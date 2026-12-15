#ifndef EFFECTS_H
#define EFFECTS_H

#ifdef __cplusplus
extern "C" {
#endif


#define EFFECT_TYPE_FREE 0
#define EFFECT_TYPE_FLAT 1
#define EFFECT_TYPE_LIGHT 2

#define EFFECT_FLAG_SMALL_SCALE 0x01
#define EFFECT_FLAG_FALLING 0x02
#define EFFECT_FLAG_FLAT_TEXTURE 0x04

#pragma pack(push, 1)
typedef struct EffectRecord
{
    struct EffectRecord *pNext;  // 0x00
    int iIndex;  // 0x04
    unsigned char bEffectType;  // 0x08
    IntPoint recPosition;  // 0x09
    int16_t wOffset15;  // 0x15
    unsigned char bEffectFlags;  // 0x17
    unsigned char bOffset18;  // 0x18
    int iFlatColor;  // 0x19
    int16_t wTextureIndex;  // 0x1D
    int iAnimationFrame;  // 0x1F
    int iAnimationStartFrame;  // 0x23
    int iAnimationEndFrame;  // 0x27
    int iAnimationSpeed;  // 0x2B
    int dwOffset2F;  // 0x2F
    int iLifetimeFrames;  // 0x33
    int iRadiusBase;  // 0x37
    int iRadius;  // 0x3B
    int iIntensityBase;  // 0x3F
    int iIntensity;  // 0x43
    int iRadiusFlickerAmount;  // 0x47
    int iRadiusFlickerPeriod;  // 0x4B
    int iRadiusFlickerTimer;  // 0x4F
    int iIntensityFlickerAmount;  // 0x53
    int iIntensityFlickerPeriod;  // 0x57
    int iIntensityFlickerTimer;  // 0x5B
} EffectRecord;
#pragma pack(pop)

RECORD_SIZE_CHECK(EffectRecordSizeCheck, EffectRecord, 0x5F, 99);

// Address: 0x001A648E
extern EffectRecord *pvEffectChain1A648E;

// Address: 0x001A6492
extern int bEffectsSystemOpen1A6492;

// Address: 0x001A6496
extern int iEffectCount1A6496;

// Address: 0x001A649A
extern int iEffectRequestCount1A649A;

// Address: 0x000AB1D4
EffectRecord *AcquireEffectRecord(int iEffectType);

// Address: 0x000AB272
void ReleaseEffectRecord(EffectRecord *pvRecord);

// Address: 0x000AB37A
void SetEffectRecordPosition(EffectRecord *pvRecord, int iPositionX, int iPositionY, int iPositionZ,
                             int iPositionJitter);

// Address: 0x000AAE46
void UpdateEffects();

// Address: 0x000AAED9
void DrawEffects();

// Address: 0x000AAFE7
int UpdateFlatEffect(EffectRecord *pvRecord);

// Address: 0x000AB0C5
int UpdateLightEffect(EffectRecord *pvRecord);

// Address: 0x000AB2C0
EffectRecord *AddLightEffect(int iIntensity, int iIntensityFlickerAmount, int iRadius,
                             int iRadiusFlickerAmount, int iLifetimeFrames);

// Address: 0x001F86F0
extern IntPoint recCameraOffsetPosition1F86F0;

// Address: 0x000AB42C
IntPoint *OffsetPositionTowardCamera(IntPoint *precPosition, int iDistance);

#define GOLEM_STEAM_PICK_LIMIT 4

// Address: 0x000AB49E
void golemsteam(struct ObjectRecord *pvObject);

// Address: 0x000AAD33
void OpenEffectsSystem(int iEffectCount);

// Address: 0x000AADD8
void CloseEffectsSystem(void);

#ifdef __cplusplus
}
#endif

#endif
