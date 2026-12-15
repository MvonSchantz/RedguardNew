
#include "redguard.h"
#include "speed.h"

#include "3dfx.h"
#include "3dobjman.h"
#include "andyvid.h"
#include "camera.h"
#include "cheats.h"
#include "candle.h"
#include "collide.h"
#include "compass.h"
#include "console.h"
#include "control.h"
#include "disk.h"
#include "fileio.h"
#include "flags.h"
#include "fxtex.h"
#include "heapman.h"
#include "ini.h"
#include "interupt.h"
#include "item.h"
#include "keyboard.h"
#include "log.h"
#include "logbook.h"
#include "main.h"
#include "memory.h"
#include "mnuinv.h"
#include "mnumain.h"
#include "mprintf.h"
#include "node.h"
#include "parse.h"
#include "physics.h"
#include "player.h"
#include "quote.h"
#include "rai.h"
#include "rope.h"
#include "rtx.h"
#include "savegame.h"
#include "session.h"
#include "smacker.h"
#include "system.h"
#include "task.h"
#include "transfer.h"
#include "usermark.h"
#include "world.h"
#include "xngine.h"
#include "WatcomEmulation.h"
#include "DosEmulation.h"
#include "windows.h"
#include "io.h"
#include "sys/stat.h"
#include "direct.h"
#include "string.h"
#include "KeyboardEmulation.h"

// Address: 0x001947BC
static char strScreenShotName[130];

// Address: 0x001A461C
FrameRateState1A461C recFrameRateState1A461C;

// Address: 0x001A4648
SystemFrameRateSettings1A4648 recSystemFrameRateSettings1A4648 = { 6, 36, 1, 1, 3072 };

// Address: 0x001EEBF4
FrameTimingState1EEBF4 recFrameTimingState1EEBF4;

// Address: 0x001A465C
int iUnknown1A465C = 8;

// Address: 0x001A4660
int iFrameCount1A4660;

// Address: 0x001A4664
int iFrameCount1A4664;

// Address: 0x001A4668
int bFrameTimingSaved1A4668;

// Address: 0x001A466C
int perhaps_iConsoleCursorBlink1A466C;

// Address: 0x001A4670
int bFrameTimingRestoreBlocked1A4670;

// Address: 0x002009E4
int dwUnknown2009E4;

// Address: 0x001A41AC
#pragma pack(push, 1)
typedef struct MemoryMonitorState1A41AC
{
    int iFrameUsed;  // 0x00
    int iFreeMemory;  // 0x04
    int iGrowTotal;  // 0x08
    int iGraphCursor;  // 0x0C
    int iFrameCount;  // 0x10
} MemoryMonitorState1A41AC;
#pragma pack(pop)

RECORD_SIZE_CHECK(MemoryMonitorStateSizeCheck, MemoryMonitorState1A41AC, 0x14, 0x14);

#define MEMORY_GRAPH_HISTORY_LENGTH 640

#define MEMORY_GRAPH_BASELINE 480

#define MEMORY_GRAPH_GROWTH_PER_ROW_SHIFT 14

#define MEMORY_MONITOR_GROWTH_FRAME_LIMIT 0x800000

#define MEMORY_GRAPH_GRID_TOP 416
#define MEMORY_GRAPH_GRID_STEP 64

#define MEMORY_GRAPH_GRID_ALPHA 32.0f
#define MEMORY_GRAPH_HISTORY_ALPHA 48.0f

// Address: 0x001A41AC
static MemoryMonitorState1A41AC recMemoryMonitorState1A41AC;

// Address: 0x001E9F80
static int rgMemoryGraphHistory1E9F80[MEMORY_GRAPH_HISTORY_LENGTH];

// Address: 0x001EA980
static char strMemoryMonitorText1EA980[80];

// Address: 0x001EA9D0
static int iMemoryMonitorLoop1EA9D0;

// Address: 0x0005F507
void SaveFrameTimingStateUnconditional()
{
    LOG_INCOMPLETE_FUNCTION()

    recFrameTimingState1EEBF4.iSavedTickBase = recFrameTimingState1EEBF4.iTimerTick - recFrameTimingState1EEBF4.iLastSampleTick;
    recFrameTimingState1EEBF4.iSavedFrameCount = recFrameTimingState1EEBF4.iFrameCount;
    recFrameTimingState1EEBF4.iSavedFrameRateSample = recFrameTimingState1EEBF4.iFrameRateSample;
    recFrameTimingState1EEBF4.iSavedFrameCountTotal = iFrameCount1A4660;
    recFrameTimingState1EEBF4.iSavedFrameCountTotal2 = iFrameCount1A4664;
    recFrameTimingState1EEBF4.iSavedFrameStep = recFrameTimingState1EEBF4.iFrameStep;
    recFrameTimingState1EEBF4.iSavedFrameStepMeasured = recFrameRateState1A461C.iFrameStepMeasured;
    recFrameTimingState1EEBF4.iSavedFrameTimePrevious = recFrameRateState1A461C.iFrameTimePrevious;
    recFrameTimingState1EEBF4.iSavedFrameTimeAccumulator = recFrameRateState1A461C.iFrameTimeAccumulator;
    recFrameTimingState1EEBF4.iSavedFrameTimeElapsed = recFrameRateState1A461C.iFrameTimeElapsed;
    recFrameTimingState1EEBF4.iSavedFrameRateMeasured = recFrameRateState1A461C.iFrameRateMeasured;
    recFrameTimingState1EEBF4.iSavedFrameRatePrevious = recFrameRateState1A461C.iFrameRatePrevious;
    recFrameTimingState1EEBF4.iSavedFrameRateAccumulator = recFrameRateState1A461C.iFrameRateAccumulator;
    recFrameTimingState1EEBF4.iSavedFrameRateElapsed = recFrameRateState1A461C.iFrameRateElapsed;
    recFrameTimingState1EEBF4.iSavedUnknown1A465C = iUnknown1A465C;
    recFrameTimingState1EEBF4.iSavedFrameInterval = recFrameTimingState1EEBF4.iFrameInterval;
    recFrameTimingState1EEBF4.iSavedSampleTimestamp = recFrameTimingState1EEBF4.iSampleTimestamp;
}

// Address: 0x0005F5CC
void RestoreFrameTimingStateUnconditional()
{
    LOG_INCOMPLETE_FUNCTION()

    recFrameTimingState1EEBF4.iTimerTick = (int)Dos_GetTimerTick();
    recFrameTimingState1EEBF4.iLastSampleTick = recFrameTimingState1EEBF4.iTimerTick - recFrameTimingState1EEBF4.iSavedTickBase;
    recFrameTimingState1EEBF4.iTimerTickPublished = recFrameTimingState1EEBF4.iLastSampleTick;
    recFrameTimingState1EEBF4.iFrameCount = recFrameTimingState1EEBF4.iSavedFrameCount;
    recFrameTimingState1EEBF4.iFrameRateSample = recFrameTimingState1EEBF4.iSavedFrameRateSample;
    iFrameCount1A4660 = recFrameTimingState1EEBF4.iSavedFrameCountTotal;
    iFrameCount1A4664 = recFrameTimingState1EEBF4.iSavedFrameCountTotal2;
    recFrameTimingState1EEBF4.iFrameStep = recFrameTimingState1EEBF4.iSavedFrameStep;
    recFrameRateState1A461C.iFrameStepMeasured = recFrameTimingState1EEBF4.iSavedFrameStepMeasured;
    recFrameRateState1A461C.iFrameTimePrevious = recFrameTimingState1EEBF4.iSavedFrameTimePrevious;
    recFrameRateState1A461C.iFrameTimeAccumulator = recFrameTimingState1EEBF4.iSavedFrameTimeAccumulator;
    recFrameRateState1A461C.iFrameTimeElapsed = recFrameTimingState1EEBF4.iSavedFrameTimeElapsed;
    recFrameRateState1A461C.iFrameRateMeasured = recFrameTimingState1EEBF4.iSavedFrameRateMeasured;
    recFrameRateState1A461C.iFrameRatePrevious = recFrameTimingState1EEBF4.iSavedFrameRatePrevious;
    recFrameRateState1A461C.iFrameRateAccumulator = recFrameTimingState1EEBF4.iSavedFrameRateAccumulator;
    recFrameRateState1A461C.iFrameRateElapsed = recFrameTimingState1EEBF4.iSavedFrameRateElapsed;
    iUnknown1A465C = recFrameTimingState1EEBF4.iSavedUnknown1A465C;
    recFrameTimingState1EEBF4.iFrameInterval = recFrameTimingState1EEBF4.iSavedFrameInterval;
    recFrameTimingState1EEBF4.iSampleTimestamp = recFrameTimingState1EEBF4.iSavedSampleTimestamp;
}

// Address: 0x0005F9BA
int SaveFrameTimingState(void)
{
    LOG_INCOMPLETE_FUNCTION()

    int iResult = 0;

    if (bFrameTimingSaved1A4668 != TRUE)
    {
        bFrameTimingSaved1A4668 = TRUE;

        recFrameTimingState1EEBF4.iSavedTickBase = recFrameTimingState1EEBF4.iTimerTick - recFrameTimingState1EEBF4.iLastSampleTick;
        recFrameTimingState1EEBF4.iSavedFrameCount = recFrameTimingState1EEBF4.iFrameCount;
        recFrameTimingState1EEBF4.iSavedFrameRateSample = recFrameTimingState1EEBF4.iFrameRateSample;
        recFrameTimingState1EEBF4.iSavedFrameCountTotal = iFrameCount1A4660;
        recFrameTimingState1EEBF4.iSavedFrameCountTotal2 = iFrameCount1A4664;
        recFrameTimingState1EEBF4.iSavedFrameStep = recFrameTimingState1EEBF4.iFrameStep;
        recFrameTimingState1EEBF4.iSavedFrameStepMeasured = recFrameRateState1A461C.iFrameStepMeasured;
        recFrameTimingState1EEBF4.iSavedFrameTimePrevious = recFrameRateState1A461C.iFrameTimePrevious;
        recFrameTimingState1EEBF4.iSavedFrameTimeAccumulator = recFrameRateState1A461C.iFrameTimeAccumulator;
        recFrameTimingState1EEBF4.iSavedFrameTimeElapsed = recFrameRateState1A461C.iFrameTimeElapsed;
        recFrameTimingState1EEBF4.iSavedFrameRateMeasured = recFrameRateState1A461C.iFrameRateMeasured;
        recFrameTimingState1EEBF4.iSavedFrameRatePrevious = recFrameRateState1A461C.iFrameRatePrevious;
        recFrameTimingState1EEBF4.iSavedFrameRateAccumulator = recFrameRateState1A461C.iFrameRateAccumulator;
        recFrameTimingState1EEBF4.iSavedFrameRateElapsed = recFrameRateState1A461C.iFrameRateElapsed;
        recFrameTimingState1EEBF4.iSavedUnknown1A465C = iUnknown1A465C;
        recFrameTimingState1EEBF4.iSavedFrameInterval = recFrameTimingState1EEBF4.iFrameInterval;
        iResult = recFrameTimingState1EEBF4.iSampleTimestamp;
        recFrameTimingState1EEBF4.iSavedSampleTimestamp = recFrameTimingState1EEBF4.iSampleTimestamp;
    }

    return iResult;
}

// Address: 0x0005FA96
int RestoreFrameTimingState(void)
{
    LOG_INCOMPLETE_FUNCTION()

    int iResult = 0;

    if (bFrameTimingSaved1A4668 != FALSE && bFrameTimingRestoreBlocked1A4670 == 0)
    {
        bFrameTimingSaved1A4668 = FALSE;

        recFrameTimingState1EEBF4.iTimerTick = (int)Dos_GetTimerTick();
        recFrameTimingState1EEBF4.iLastSampleTick = recFrameTimingState1EEBF4.iTimerTick - recFrameTimingState1EEBF4.iSavedTickBase;
        recFrameTimingState1EEBF4.iTimerTickPublished = recFrameTimingState1EEBF4.iLastSampleTick;
        recFrameTimingState1EEBF4.iFrameCount = recFrameTimingState1EEBF4.iSavedFrameCount;
        recFrameTimingState1EEBF4.iFrameRateSample = recFrameTimingState1EEBF4.iSavedFrameRateSample;
        iFrameCount1A4660 = recFrameTimingState1EEBF4.iSavedFrameCountTotal;
        iFrameCount1A4664 = recFrameTimingState1EEBF4.iSavedFrameCountTotal2;
        recFrameTimingState1EEBF4.iFrameStep = recFrameTimingState1EEBF4.iSavedFrameStep;
        recFrameRateState1A461C.iFrameStepMeasured = recFrameTimingState1EEBF4.iSavedFrameStepMeasured;
        recFrameRateState1A461C.iFrameTimePrevious = recFrameTimingState1EEBF4.iSavedFrameTimePrevious;
        recFrameRateState1A461C.iFrameTimeAccumulator = recFrameTimingState1EEBF4.iSavedFrameTimeAccumulator;
        recFrameRateState1A461C.iFrameTimeElapsed = recFrameTimingState1EEBF4.iSavedFrameTimeElapsed;
        recFrameRateState1A461C.iFrameRateMeasured = recFrameTimingState1EEBF4.iSavedFrameRateMeasured;
        recFrameRateState1A461C.iFrameRatePrevious = recFrameTimingState1EEBF4.iSavedFrameRatePrevious;
        recFrameRateState1A461C.iFrameRateAccumulator = recFrameTimingState1EEBF4.iSavedFrameRateAccumulator;
        recFrameRateState1A461C.iFrameRateElapsed = recFrameTimingState1EEBF4.iSavedFrameRateElapsed;
        iUnknown1A465C = recFrameTimingState1EEBF4.iSavedUnknown1A465C;
        recFrameTimingState1EEBF4.iFrameInterval = recFrameTimingState1EEBF4.iSavedFrameInterval;
        iResult = recFrameTimingState1EEBF4.iSavedSampleTimestamp;
        recFrameTimingState1EEBF4.iSampleTimestamp = recFrameTimingState1EEBF4.iSavedSampleTimestamp;
    }

    return iResult;
}

// Address: 0x0005FC36
int UpdateFrameRateMeter(void)
{
    LOG_INCOMPLETE_FUNCTION()

    int iFrameRateSample;
    int iSampleCount;
    int iDelta;

    if (iHighResTimerState1A318F == 0)
    {
        int dwTimerTick = (int)Dos_GetTimerTick();

        recFrameTimingState1EEBF4.iTimerTick = dwTimerTick;
        recFrameTimingState1EEBF4.iFrameCount++;
        recFrameTimingState1EEBF4.iTickRemainder += recFrameTimingState1EEBF4.iTimerTick - recFrameTimingState1EEBF4.iLastSampleTick;
        recFrameTimingState1EEBF4.iLastSampleTick = recFrameTimingState1EEBF4.iTimerTick;

        if (recFrameTimingState1EEBF4.iTickRemainder < 0)
        {
            recFrameTimingState1EEBF4.iTickRemainder = 0;
        }

        if (recFrameTimingState1EEBF4.iTickRemainder >= FRAME_METER_TICKS_PER_SAMPLE)
        {
            iSampleCount = recFrameTimingState1EEBF4.iTickRemainder / FRAME_METER_TICKS_PER_SAMPLE;
            recFrameTimingState1EEBF4.iTickRemainder %= FRAME_METER_TICKS_PER_SAMPLE;

            if (iSampleCount > 1)
            {
                recFrameTimingState1EEBF4.iFrameRateSample = recFrameTimingState1EEBF4.iFrameCount / iSampleCount;
            }
            else
            {
                recFrameTimingState1EEBF4.iFrameRateSample = recFrameTimingState1EEBF4.iFrameCount;
            }

            recFrameTimingState1EEBF4.iFrameCount = 0;
            iFrameCount1A4660 += iSampleCount;
            iFrameCount1A4664 += iSampleCount;
            perhaps_iConsoleCursorBlink1A466C++;
        }

        iFrameRateSample = recFrameTimingState1EEBF4.iFrameRateSample;

        if (iFrameRateSample > recFrameTimingState1EEBF4.iFrameRateSmoothed)
        {
            iDelta = iFrameRateSample - recFrameTimingState1EEBF4.iFrameRateSmoothed;

            if (iDelta > FRAME_METER_SMOOTH_STEP)
            {
                recFrameTimingState1EEBF4.iFrameRateSmoothed += iDelta >> 1;
            }

            recFrameTimingState1EEBF4.iFrameRateSmoothed++;
        }
        else if (iFrameRateSample < recFrameTimingState1EEBF4.iFrameRateSmoothed)
        {
            iDelta = recFrameTimingState1EEBF4.iFrameRateSmoothed - iFrameRateSample;

            if (iDelta > FRAME_METER_SMOOTH_STEP)
            {
                recFrameTimingState1EEBF4.iFrameRateSmoothed -= iDelta >> 1;
            }

            recFrameTimingState1EEBF4.iFrameRateSmoothed--;
        }
    }
    else
    {
        recFrameTimingState1EEBF4.iFrameInterval = dwHighResTimerMilliseconds1A3193 - recFrameTimingState1EEBF4.iSampleTimestamp;
        recFrameTimingState1EEBF4.iSampleTimestamp = dwHighResTimerMilliseconds1A3193;
        recFrameTimingState1EEBF4.iTimerTick = dwHighResTimerMilliseconds1A3193;
        recFrameTimingState1EEBF4.iFrameCount++;

        if (recFrameTimingState1EEBF4.iTimerTick - recFrameTimingState1EEBF4.iLastSampleTick > iHighResTimerInterval1A31A3)
        {
            recFrameTimingState1EEBF4.iFrameRateSample = recFrameTimingState1EEBF4.iFrameCount;
            recFrameTimingState1EEBF4.iFrameCount = 0;
            recFrameTimingState1EEBF4.iLastSampleTick = recFrameTimingState1EEBF4.iTimerTick;
            iFrameCount1A4660++;
            iFrameCount1A4664++;
            perhaps_iConsoleCursorBlink1A466C++;
        }

        iFrameRateSample = recFrameTimingState1EEBF4.iFrameRateSample;

        if (iFrameRateSample > recFrameTimingState1EEBF4.iFrameRateSmoothed)
        {
            recFrameTimingState1EEBF4.iFrameRateSmoothed++;
        }
        else if (iFrameRateSample < recFrameTimingState1EEBF4.iFrameRateSmoothed)
        {
            recFrameTimingState1EEBF4.iFrameRateSmoothed--;
        }
    }

    return recFrameTimingState1EEBF4.iFrameRateSample;
}

// Address: 0x0005F42A
void InitializeFrameTimingState(void)
{
    LOG_INCOMPLETE_FUNCTION()

    iUnknown1A406B = 0;
    recFrameTimingState1EEBF4.iTimerTickPublished = 0;
    recFrameTimingState1EEBF4.iFrameIntervalRemainder = 0;
    recFrameTimingState1EEBF4.iFrameRatePublished = STARTUP_FRAME_RATE;
    recFrameTimingState1EEBF4.iFrameStepPublished = FRAME_STEP_ONE;
    recFrameRateState1A461C.iFrameStep = 0;
    recFrameRateState1A461C.iUnknown4 = 0;
    recFrameRateState1A461C.iForcedFrameCount = STARTUP_FRAME_RATE;
    recFrameTimingState1EEBF4.iLastSampleTick = 0;
    recFrameTimingState1EEBF4.iTickRemainder = 0;
    recFrameTimingState1EEBF4.iTimerTick = 0;
    recFrameTimingState1EEBF4.iFrameCount = 0;
    recFrameTimingState1EEBF4.iFrameRateSample = STARTUP_FRAME_RATE;
    recFrameTimingState1EEBF4.iFrameRateSmoothed = STARTUP_FRAME_RATE;
    recFrameTimingState1EEBF4.iFrameStep = FRAME_STEP_ONE;
    recFrameRateState1A461C.iFrameStepMeasured = 0;
    recFrameRateState1A461C.iFrameRateMeasured = 0;
    recFrameRateState1A461C.iFrameTimePrevious = 0;
    recFrameRateState1A461C.iFrameTimeAccumulator = 0;
    recFrameRateState1A461C.iFrameTimeElapsed = 0;
}

// Address: 0x0005F6AE
int PrepareFrameRate(void)
{
    LOG_INCOMPLETE_FUNCTION()

    int iResult;

#if defined(PORTED)
    Keyboard_Pump();
#endif

    UpdateFrameTiming();

    if (recFrameRateState1A461C.iForcedFrameCount != 0)
    {
        recFrameRateState1A461C.iForcedFrameCount--;
        recFrameTimingState1EEBF4.iFrameStepPublished = FRAME_STEP_ONE;
        recFrameRateState1A461C.iFrameStep = 1;
        recFrameRateState1A461C.iUnknown4 = 8;
        recFrameTimingState1EEBF4.iFrameRatePublished = STARTUP_FRAME_RATE;
        recFrameTimingState1EEBF4.iFrameIntervalRemainder = iMainLoopFrame1E9F78 % STARTUP_FRAME_RATE;
        recFrameTimingState1EEBF4.iTimerTickPublished = iMainLoopFrame1E9F78;
        iResult = iMainLoopFrame1E9F78 / STARTUP_FRAME_RATE;
    }
    else
    {
        recFrameTimingState1EEBF4.iTimerTickPublished = recFrameTimingState1EEBF4.iLastSampleTick;
        recFrameTimingState1EEBF4.iFrameIntervalRemainder = recFrameTimingState1EEBF4.iTickRemainder;
        recFrameTimingState1EEBF4.iFrameRatePublished = recFrameTimingState1EEBF4.iFrameRateSample;
        recFrameTimingState1EEBF4.iFrameStepPublished = recFrameTimingState1EEBF4.iFrameStep;
        recFrameRateState1A461C.iFrameStep = recFrameRateState1A461C.iFrameStepMeasured;
        recFrameRateState1A461C.iUnknown4 = recFrameRateState1A461C.iFrameRateMeasured;
        iResult = recFrameRateState1A461C.iFrameRateMeasured;
    }

    return iResult;
}

// Address: 0x0005F761
int UpdateFrameTiming(void)
{
    LOG_INCOMPLETE_FUNCTION()

    int iUseSmoothFps = recSystemFrameRateSettings1A4648.iUseSmoothFps;
    int iUseSmoothDivisor = recSystemFrameRateSettings1A4648.iUseSmoothDivisor;
    int iFrameRate;
    int iFrameStepTarget;

    if (recFrameRateState1A461C.iForcedFrameCount != 0)
    {
        iUseSmoothDivisor = 0;
        iUseSmoothFps = 0;
    }

    if (bRtxTextScreenActive1A5B4C == FALSE && bRtxTextMode1A5B44 != FALSE)
    {
        iUseSmoothFps = iUseSmoothDivisor = 0;
    }

    dwQuoteSeed1AF228++;
    ReadCheatCharacter();
    byte_2057D0 = 0;
    dwUnknown2009E4 += (65 * recFrameTimingState1EEBF4.iFrameStepPublished) >> 8;

    if (recFrameTimingState1EEBF4.iFrameStep == 0)
    {
        recFrameTimingState1EEBF4.iFrameStep = FRAME_STEP_ONE;
        recFrameTimingState1EEBF4.iFrameRateSmoothed = STARTUP_FRAME_RATE;
        recFrameTimingState1EEBF4.iFrameRateSample = STARTUP_FRAME_RATE;
        iFrameCount1A4660 = 0;
        iFrameCount1A4664 = 0;
        recFrameTimingState1EEBF4.iTickRemainder = 0;
        recFrameTimingState1EEBF4.iLastSampleTick = recFrameTimingState1EEBF4.iTimerTick - 2;
    }

    UpdateFrameRateMeter();

    if (iHighResTimerState1A318F != 0)
    {
        recFrameRateState1A461C.iFrameRateElapsed = recFrameRateState1A461C.iFrameRateAccumulator;
        recFrameRateState1A461C.iFrameRateMeasured = recFrameRateState1A461C.iFrameRatePrevious;
        recFrameRateState1A461C.iFrameTimeElapsed = recFrameRateState1A461C.iFrameTimeAccumulator;
        recFrameRateState1A461C.iFrameStepMeasured = recFrameRateState1A461C.iFrameTimePrevious;
        recFrameTimingState1EEBF4.iFrameStep = 4 * recFrameTimingState1EEBF4.iFrameInterval;
    }
    else
    {
        if (iUseSmoothFps == 1)
        {
            iFrameRate = recFrameTimingState1EEBF4.iFrameRateSmoothed;
        }
        else
        {
            iFrameRate = recFrameTimingState1EEBF4.iFrameRateSample;
        }

        if (iFrameRate < recSystemFrameRateSettings1A4648.iMinFrameRate)
        {
            iFrameRate = recSystemFrameRateSettings1A4648.iMinFrameRate;
        }
        else if (iFrameRate > recSystemFrameRateSettings1A4648.iMaxFrameRate)
        {
            iFrameRate = recSystemFrameRateSettings1A4648.iMaxFrameRate;
        }

        recFrameRateState1A461C.iFrameTimeElapsed = recFrameRateState1A461C.iFrameTimeAccumulator;
        recFrameRateState1A461C.iFrameStepMeasured = recFrameRateState1A461C.iFrameTimePrevious;
        recFrameRateState1A461C.iFrameRateElapsed = recFrameRateState1A461C.iFrameRateAccumulator;
        recFrameRateState1A461C.iFrameRateMeasured = recFrameRateState1A461C.iFrameRatePrevious;

        if (iUseSmoothDivisor == 1)
        {
            iFrameStepTarget = recSystemFrameRateSettings1A4648.iNormalFrameRate / iFrameRate;

            if (iFrameStepTarget > recFrameTimingState1EEBF4.iFrameStep)
            {
                ++recFrameTimingState1EEBF4.iFrameStep;
            }
            else if (iFrameStepTarget < recFrameTimingState1EEBF4.iFrameStep)
            {
                --recFrameTimingState1EEBF4.iFrameStep;
            }

            recFrameTimingState1EEBF4.iFrameStep = StepTowardValue(recFrameTimingState1EEBF4.iFrameStep, iFrameStepTarget);
        }
        else
        {
            recFrameTimingState1EEBF4.iFrameStep = recSystemFrameRateSettings1A4648.iNormalFrameRate / iFrameRate;
        }
    }

    recFrameRateState1A461C.iFrameTimeAccumulator += recFrameTimingState1EEBF4.iFrameStep;
    recFrameRateState1A461C.iFrameTimePrevious = recFrameRateState1A461C.iFrameTimeAccumulator >> 8;
    recFrameRateState1A461C.iFrameStepMeasured = recFrameRateState1A461C.iFrameTimePrevious - recFrameRateState1A461C.iFrameStepMeasured;
    recFrameRateState1A461C.iFrameTimeElapsed = recFrameRateState1A461C.iFrameTimeAccumulator - recFrameRateState1A461C.iFrameTimeElapsed;

    recFrameRateState1A461C.iFrameRateAccumulator += recFrameTimingState1EEBF4.iFrameStep;
    recFrameRateState1A461C.iFrameRatePrevious = recFrameRateState1A461C.iFrameRateAccumulator >> 5;
    recFrameRateState1A461C.iFrameRateMeasured = recFrameRateState1A461C.iFrameRatePrevious - recFrameRateState1A461C.iFrameRateMeasured;
    recFrameRateState1A461C.iFrameRateElapsed = recFrameRateState1A461C.iFrameRateAccumulator - recFrameRateState1A461C.iFrameRateElapsed;

    return recFrameRateState1A461C.iFrameRateElapsed;
}

// Address: 0x0005FB99
int StepTowardValue(int iValue, int iTarget)
{
    LOG_INCOMPLETE_FUNCTION()

    int iDistance = abs(iTarget - iValue);
    int iStep;
    int iResult;

    if (iDistance == 0)
    {
        iResult = iValue;
    }
    else if (iTarget < iValue)
    {
        iResult = iTarget;
    }
    else
    {
        if (iDistance > 20)
        {
            iStep = 20;
        }
        else if (iDistance > 10)
        {
            iStep = 10;
        }
        else if (iDistance > 5)
        {
            iStep = 5;
        }
        else
        {
            iStep = 1;
        }

        if (iTarget > iValue)
        {
            iValue += iStep;
        }
        else
        {
            iValue -= iStep;
        }

        iResult = iValue;
    }

    return iResult;
}

// Address: 0x000BCB60
int SaveScreenShot()
{
    LOG_INCOMPLETE_FUNCTION()

    char *strNumberedName;

    SaveFrameTimingState();

    strNumberedName = MakeNumberedFileName("SNAP.BMP", (int16_t)iScreenShotNumber);
    strcpy(strScreenShotName, strNumberedName);
    Write3dfxScreenShot(strScreenShotName);
    iScreenShotNumber++;

    return RestoreFrameTimingState();
}

// Address: 0x000555B7
void FrameLock555B7()
{
    LOG_INCOMPLETE_FUNCTION()

    if (recKeyboardData2055C0.rgKeyState[83] != 0)
    {
        recKeyboardData2055C0.rgKeyState[83] = 0;
        dwFrameLockActive1A41A8 = (dwFrameLockActive1A41A8 + 1) & 1;
    }

    if (dwFrameLockActive1A41A8 != 0)
    {
        do
        {
#if defined(PORTED)
                Keyboard_Pump();
                delay(1);
#endif
            if (recKeyboardData2055C0.rgKeyState[88] != 0)
            {
                recKeyboardData2055C0.rgKeyState[88] = 0;
                RtxApplyMode();
            }
            if (recKeyboardData2055C0.rgKeyState[28] != 0)
            {
                recKeyboardData2055C0.rgKeyState[28] = 0;
                return;
            }
        } while (recKeyboardData2055C0.rgKeyState[83] == 0);

        recKeyboardData2055C0.rgKeyState[83] = 0;
        dwFrameLockActive1A41A8 = 0;
    }
}

// Address: 0x00055644
void MainLoopControls55644()
{
    LOG_INCOMPLETE_FUNCTION()

    if (recKeyboardData2055C0.rgKeyState[56] == 0 && (recKeyboardData2055C0.rgKeyState[59] != 0 || recKeyboardData2055C0.recInputState.wJoyRight != 0))
    {
        recKeyboardData2055C0.rgKeyState[59] = 0;

        if (iXngineResolution1A367A == 0)
        {
            SwitchScreenMode(2);
        }
        else if (iXngineResolution1A367A == 2)
        {
            SwitchScreenMode(1);
        }
        else
        {
            SwitchScreenMode(0);
        }

        Log("GENERAL.LOG", "MainLoopControls() Changed resolution");
    }

    if (recKeyboardData2055C0.rgKeyState[2] != 0)
    {
        recKeyboardData2055C0.rgKeyState[2] = 0;
        SaveFrameTimingState();
        CaptureSaveGamePreview();
        SaveGame(4, "test #4");
        RestoreFrameTimingState();
    }

    if (recKeyboardData2055C0.rgKeyState[3] != 0)
    {
        SaveFrameTimingState();
        recKeyboardData2055C0.rgKeyState[3] = 0;
        LoadSavedGame(4, 1);
        RestoreFrameTimingState();
    }

    if (recKeyboardData2055C0.rgKeyState[10] != 0)
    {
        recKeyboardData2055C0.rgKeyState[10] = 0;
        perhaps_iCameraAngleShake1A36B6 += 32;
        if (perhaps_iCameraAngleShake1A36B6 > 32)
        {
            perhaps_iCameraAngleShake1A36B6 = 32;
        }
    }

    if (recKeyboardData2055C0.rgKeyState[9] != 0)
    {
        recKeyboardData2055C0.rgKeyState[9] = 0;
        perhaps_dwFreeCameraMode1A1E27 = (perhaps_dwFreeCameraMode1A1E27 + 1) & 1;
    }
}

// Address: 0x00055776
void ScreenshotPost55776()
{
    LOG_INCOMPLETE_FUNCTION()
}

// Address: 0x00055CC7
int SpeedMonitor55CC7()
{
    LOG_INCOMPLETE_FUNCTION()

    if (iPlayerState1DEA10 == 0)
    {
        iFrameStepAccumulator1A41A0 += recFrameRateState1A461C.iFrameStep;
    }

    bSceneTransition1A419C = FALSE;

    if (iFrameStepAccumulator1A41A0 > 1400)
    {
        iFrameStepAccumulator1A41A0 = 0;
        RtxRefreshChain();
        ClearDialogLines();
        StopAllSoundHandles();
        bSceneTransition1A419C = TRUE;
        ClearNodeMapTags7E764();
        return 0;
    }

#if defined(PORTED)
    return recFrameRateState1A461C.iFrameStep;
#endif
}

// Address: 0x00055D2E
void DrawMemoryMonitorGraph()
{
    LOG_INCOMPLETE_FUNCTION()

    int iFreeMemoryNow;
    int iGrowKilobytes;
    const char *strUsedPrefix;

    if (iDebugMemoryMonitor != 0)
    {
        recMemoryMonitorState1A41AC.iFrameCount++;
        if (recMemoryMonitorState1A41AC.iFrameCount == 1)
        {
            for (iMemoryMonitorLoop1EA9D0 = 0; iMemoryMonitorLoop1EA9D0 < MEMORY_GRAPH_HISTORY_LENGTH; iMemoryMonitorLoop1EA9D0++)
            {
                rgMemoryGraphHistory1E9F80[iMemoryMonitorLoop1EA9D0] = MEMORY_GRAPH_BASELINE;
            }
        }

        iFreeMemoryNow = (int)_memavl();
        recMemoryMonitorState1A41AC.iFrameUsed -= iFreeMemoryNow;
        if (recMemoryMonitorState1A41AC.iFrameUsed < MEMORY_MONITOR_GROWTH_FRAME_LIMIT)
        {
            recMemoryMonitorState1A41AC.iGrowTotal += recMemoryMonitorState1A41AC.iFrameUsed;
        }

        if (recMemoryMonitorState1A41AC.iGrowTotal < 0)
        {
            recMemoryMonitorState1A41AC.iGrowTotal = 0;
        }

        iGrowKilobytes = recMemoryMonitorState1A41AC.iGrowTotal / 1024;
        if (recMemoryMonitorState1A41AC.iFrameUsed < 0)
        {
            strUsedPrefix = "";
        }
        else
        {
            strUsedPrefix = " ";
        }

        sprintf(strMemoryMonitorText1EA980, "Free: %d KB\nUsed: %s%d Bytes\nGrow: %d KB", iFreeMemoryNow / 1024, strUsedPrefix, recMemoryMonitorState1A41AC.iFrameUsed, iGrowKilobytes);

        recMemoryMonitorState1A41AC.iFrameUsed = iFreeMemoryNow;
        rgMemoryGraphHistory1E9F80[recMemoryMonitorState1A41AC.iGraphCursor] = MEMORY_GRAPH_BASELINE - (recMemoryMonitorState1A41AC.iGrowTotal >> MEMORY_GRAPH_GROWTH_PER_ROW_SHIFT);
        recMemoryMonitorState1A41AC.iGraphCursor = (recMemoryMonitorState1A41AC.iGraphCursor + 1) % MEMORY_GRAPH_HISTORY_LENGTH;

        SetAdditiveDrawState();
        Set3dfxColor(60.0f, 250.0f, 60.0f);
        for (iMemoryMonitorLoop1EA9D0 = MEMORY_GRAPH_GRID_TOP; iMemoryMonitorLoop1EA9D0 > 0; iMemoryMonitorLoop1EA9D0 -= MEMORY_GRAPH_GRID_STEP)
        {
            DrawClippedLine(0.0f, (float)iMemoryMonitorLoop1EA9D0, THREEDFX_REFERENCE_WIDTH - 1.0f, (float)iMemoryMonitorLoop1EA9D0, MEMORY_GRAPH_GRID_ALPHA);
        }

        Set3dfxColor(250.0f, 250.0f, 60.0f);
        for (iMemoryMonitorLoop1EA9D0 = 0; iMemoryMonitorLoop1EA9D0 < MEMORY_GRAPH_HISTORY_LENGTH; iMemoryMonitorLoop1EA9D0++)
        {
            DrawClippedLine((float)iMemoryMonitorLoop1EA9D0, THREEDFX_REFERENCE_HEIGHT, (float)iMemoryMonitorLoop1EA9D0, (float)rgMemoryGraphHistory1E9F80[(iMemoryMonitorLoop1EA9D0 + recMemoryMonitorState1A41AC.iGraphCursor) % MEMORY_GRAPH_HISTORY_LENGTH], MEMORY_GRAPH_HISTORY_ALPHA);
        }

        SetOpaqueDrawState();
        PushTextState(pvRedSelFont, 1, 0, strTextBuffer200CB8);
        iSystemDisableText = 0;
        PrintCenteredText(TEXT_LAYOUT_WIDTH / 2, 30, 0, "%s", strMemoryMonitorText1EA980);
        PopTextState();
    }
}

