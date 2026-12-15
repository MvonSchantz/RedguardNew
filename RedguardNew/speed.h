#ifndef SPEED_H
#define SPEED_H

#ifdef __cplusplus
extern "C" {
#endif


#define FRAME_METER_TICKS_PER_SAMPLE 18

#define FRAME_METER_SMOOTH_STEP 4

#define FRAME_STEP_ONE 256

#define STARTUP_FRAME_RATE 12

// Address: 0x001A4648
typedef struct SystemFrameRateSettings1A4648
{
    int iMinFrameRate;  // 0x00
    int iMaxFrameRate;  // 0x04
    int iUseSmoothFps;  // 0x08
    int iUseSmoothDivisor;  // 0x0C
    int iNormalFrameRate;  // 0x10
} SystemFrameRateSettings1A4648;

// Address: 0x001A4648
extern SystemFrameRateSettings1A4648 recSystemFrameRateSettings1A4648;

// Address: 0x001A461C
#pragma pack(push, 1)
typedef struct FrameRateState1A461C
{
    int iFrameStep;  // 0x00
    int iUnknown4;  // 0x04
    int iForcedFrameCount;  // 0x08
    int iFrameStepMeasured;  // 0x0C
    int iFrameTimePrevious;  // 0x10
    int iFrameTimeAccumulator;  // 0x14
    int iFrameTimeElapsed;  // 0x18
    int iFrameRateMeasured;  // 0x1C
    int iFrameRatePrevious;  // 0x20
    int iFrameRateAccumulator;  // 0x24
    int iFrameRateElapsed;  // 0x28
} FrameRateState1A461C;
#pragma pack(pop)

RECORD_SIZE_CHECK(FrameRateStateSizeCheck, FrameRateState1A461C, 0x2C, 44);

// Address: 0x001A461C
extern FrameRateState1A461C recFrameRateState1A461C;

// Address: 0x001EEBF4
#pragma pack(push, 1)
typedef struct FrameTimingState1EEBF4
{
    int iSavedFrameStepMeasured;  // 0x00
    int iSavedFrameTimeElapsed;  // 0x04
    int iSavedTickBase;  // 0x08
    int iSavedFrameTimeAccumulator;  // 0x0C
    int iSavedFrameRateMeasured;  // 0x10
    int iSavedFrameTimePrevious;  // 0x14
    int iSavedFrameInterval;  // 0x18
    int iFrameIntervalRemainder;  // 0x1C
    int iSavedFrameCountTotal;  // 0x20
    int iSavedUnknown1A465C;  // 0x24
    int iSavedSampleTimestamp;  // 0x28
    int iSavedFrameRateElapsed;  // 0x2C
    int iSavedFrameStep;  // 0x30
    int iSavedFrameRateAccumulator;  // 0x34
    int iSampleTimestamp;  // 0x38
    int iSavedFrameRateSample;  // 0x3C
    int iFrameInterval;  // 0x40
    int iSavedFrameCountTotal2;  // 0x44
    int iSavedFrameRatePrevious;  // 0x48
    int iSavedFrameCount;  // 0x4C
    int iTimerTick;  // 0x50
    int iFrameStepPublished;  // 0x54
    int iTimerTickPublished;  // 0x58
    int iFrameStep;  // 0x5C
    int iFrameRatePublished;  // 0x60
    int iFrameRateSmoothed;  // 0x64
    int iFrameRateSample;  // 0x68
    int iFrameCount;  // 0x6C
    int iLastSampleTick;  // 0x70
    int iTickRemainder;  // 0x74
} FrameTimingState1EEBF4;
#pragma pack(pop)

RECORD_SIZE_CHECK(FrameTimingStateSizeCheck, FrameTimingState1EEBF4, 0x78, 0x78);

// Address: 0x001EEBF4
extern FrameTimingState1EEBF4 recFrameTimingState1EEBF4;


// Address: 0x001A465C
extern int iUnknown1A465C;

// Address: 0x001A4660
extern int iFrameCount1A4660;

// Address: 0x001A4664
extern int iFrameCount1A4664;

// Address: 0x001A4668
extern int bFrameTimingSaved1A4668;

// Address: 0x001A466C
extern int perhaps_iConsoleCursorBlink1A466C;

// Address: 0x001A4670
extern int bFrameTimingRestoreBlocked1A4670;

// Address: 0x0005F507
void SaveFrameTimingStateUnconditional();

// Address: 0x0005F5CC
void RestoreFrameTimingStateUnconditional();

// Address: 0x002009E4
extern int dwUnknown2009E4;

// Address: 0x0005F6AE
int PrepareFrameRate(void);

// Address: 0x0005F761
int UpdateFrameTiming(void);

// Address: 0x0005FB99
int StepTowardValue(int iValue, int iTarget);

// Address: 0x000BCB60
int SaveScreenShot();

// Address: 0x0005F9BA
int SaveFrameTimingState(void);

// Address: 0x0005FA96
int RestoreFrameTimingState(void);

// Address: 0x0005FC36
int UpdateFrameRateMeter(void);

// Address: 0x0005F42A
void InitializeFrameTimingState(void);



#ifdef __cplusplus
}
#endif

#endif
// Address: 0x000555B7
void FrameLock555B7();

// Address: 0x00055644
void MainLoopControls55644();

// Address: 0x00055776
void ScreenshotPost55776();

// Address: 0x00055CC7
int SpeedMonitor55CC7();

// Address: 0x00055D2E
void DrawMemoryMonitorGraph();

