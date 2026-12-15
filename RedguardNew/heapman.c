
#include "redguard.h"
#include "heapman.h"
#include "memory.h"
#include "mnumain.h"

#include <windows.h>

#include "main.h"

// Address: 0x001A76F0

// Address: 0x001A76F0
int dwUsedMemoryNow;

// Address: 0x001A76F4
int dwFreeMemoryNow;

// Address: 0x001A76F8
int dwFreeMemoryOnStartup;

// Address: 0x001A76FC
int dwLastAllocationBytes;

// Address: 0x001A7700
int dwPeakMemoryUsed;

// Address: 0x001A7704
int iHeapManagerMode1A7704 = -1;

// Address: 0x001A7708
int dwTotalAllocations;

// Address: 0x001A770C
int dwTotalFrees;

// Address: 0x001A7710
int dwMaxAllocations;

// Address: 0x001A7714
int dwMaxFrees;

// Address: 0x001A7718
void **pvHeapPointerArray;

// Address: 0x001A771C
int iHeapPointerCount;

// Address: 0x001A7720
int iHeapPointerCapacity;

// Address: 0x00205150
DpmiMemoryStatistics205150 recDpmiMemoryStatistics205150;

static void ReadDpmiMemoryInfo(void)
{
    LOG_INCOMPLETE_FUNCTION()

    MEMORYSTATUSEX status;

    status.dwLength = sizeof(status);
    GlobalMemoryStatusEx(&status);

    recDpmiMemoryStatistics205150.dwFreeLinearOnStartup = (int)(status.ullAvailPageFile >> 12);
    recDpmiMemoryStatistics205150.dwMaxUnlockedBytesOnStartup = (int)(status.ullAvailPageFile >> 12);
    recDpmiMemoryStatistics205150.dwMaxLocableBytesOnStartup = (int)(status.ullAvailPageFile >> 12);
    recDpmiMemoryStatistics205150.dwTotalLinearBytesOnStartup = (int)(status.ullTotalPageFile >> 12);
    recDpmiMemoryStatistics205150.dwTotalFreeBytesOnStartup = (int)(status.ullAvailPageFile >> 12);
    recDpmiMemoryStatistics205150.dwPhysicalFreeBytesOnStartup = (int)(status.ullAvailPhys >> 12);
    recDpmiMemoryStatistics205150.dwTotalPhysicalBytesOnStartup = (int)(status.ullTotalPhys >> 12);
    recDpmiMemoryStatistics205150.dwFreeLinearBytesOnStartup = (int)(status.ullAvailPageFile >> 12);
    recDpmiMemoryStatistics205150.dwFreeVirtualBytesOnStartup = (int)(status.ullAvailPageFile >> 12);
}

// Address: 0x000CAE50
int OpenHeapManager(int iMode, int iSize)
{
    LOG_INCOMPLETE_FUNCTION()

    if (iMode == 0)
    {
        iSize = 0;
    }

    CloseHeapManager();

    dwUsedMemoryNow = 0;
    dwFreeMemoryNow = dwFreeMemoryOnStartup;
    dwMaxAllocations = 0;
    dwMaxFrees = 0;
    dwPeakMemoryUsed = 0;
    iHeapPointerCount = 0;
    iHeapPointerCapacity = 0;
    dwTotalAllocations = 0;
    dwTotalFrees = 0;

    if (iHeapManagerMode1A7704 == -1)
    {
        ReadDpmiMemoryInfo();

        recDpmiMemoryStatistics205150.dwMaxUnlockedBytesOnStartup <<= 12;
        recDpmiMemoryStatistics205150.dwMaxLocableBytesOnStartup <<= 12;
        recDpmiMemoryStatistics205150.dwTotalLinearBytesOnStartup <<= 12;
        recDpmiMemoryStatistics205150.dwTotalFreeBytesOnStartup <<= 12;
        recDpmiMemoryStatistics205150.dwPhysicalFreeBytesOnStartup <<= 12;
        recDpmiMemoryStatistics205150.dwFreeVirtualBytesOnStartup <<= 12;
        recDpmiMemoryStatistics205150.dwTotalPhysicalBytesOnStartup <<= 12;
        recDpmiMemoryStatistics205150.dwFreeLinearBytesOnStartup <<= 12;
        dwFreeMemoryOnStartup = recDpmiMemoryStatistics205150.dwFreeLinearOnStartup << 12;
        dwFreeMemoryNow = recDpmiMemoryStatistics205150.dwFreeLinearOnStartup << 12;
    }

    iHeapManagerMode1A7704 = iMode;

    if (iSize != 0)
    {
        iHeapPointerCapacity = iSize;
        iHeapPointerCount = 0;
        pvHeapPointerArray = (void **)AllocateMemory(sizeof(void *) * iSize);
        memset(pvHeapPointerArray, 0, sizeof(void *) * iSize);
        dwUsedMemoryNow += (int)(sizeof(void *) * iSize);
        if (dwUsedMemoryNow > dwPeakMemoryUsed)
        {
            dwPeakMemoryUsed = dwUsedMemoryNow;
        }
    }
    else
    {
        iHeapPointerCount = 0;
        iHeapPointerCapacity = 0;
        pvHeapPointerArray = 0;
    }

    return 0;
}

// Address: 0x000CAFE4
int CloseHeapManager(void)
{
    LOG_INCOMPLETE_FUNCTION()

    int i;
    int iBlockBytes;

    if (pvHeapPointerArray != 0)
    {
        for (i = 0; i < iHeapPointerCount; i++)
        {
            void *pvBlock = pvHeapPointerArray[i];
            if (pvBlock != 0)
            {
                iBlockBytes = (int)GetMemoryBlockSize(pvBlock);
                dwUsedMemoryNow -= iBlockBytes;
                dwFreeMemoryNow += iBlockBytes;
                FreeMemory(pvBlock);
                dwTotalFrees++;
                if (dwTotalFrees > dwMaxFrees)
                {
                    dwMaxFrees = dwTotalFrees;
                }
            }
        }

        dwUsedMemoryNow -= (int)GetMemoryBlockSize(pvHeapPointerArray);
        FreeMemory(pvHeapPointerArray);
    }

    pvHeapPointerArray = 0;
    iHeapPointerCapacity = 0;
    iHeapPointerCount = 0;

    return 0;
}

// Address: 0x000CB0A8
void *AllocateMemoryChecked(size_t size, int iAllocationFlags)
{
    LOG_INCOMPLETE_FUNCTION()

    void *pvBlock;
    int iUsedBytes;
    int iFreeFlags;

    if (iHeapManagerMode1A7704 == -1)
    {
        iAllocationFlags = 0;
        OpenHeapManager(0, 0);
    }

    if (iHeapManagerMode1A7704 == 0)
    {
        return AllocateMemory(size);
    }

    dwLastAllocationBytes = (int)size;

    if (size == 0)
    {
        SysExit(4);
    }

    if (iHeapManagerMode1A7704 == 1)
    {
        pvBlock = AllocateMemory(size);
        if (pvBlock == 0)
        {
            SysExit(2);
        }

        dwUsedMemoryNow += (int)GetMemoryBlockSize(pvBlock);
        dwFreeMemoryNow -= (int)GetMemoryBlockSize(pvBlock);
        if (dwUsedMemoryNow > dwPeakMemoryUsed)
        {
            dwPeakMemoryUsed = dwUsedMemoryNow;
        }

        iFreeFlags = iAllocationFlags;
    }
    else
    {
        iFreeFlags = iAllocationFlags;

        if (iHeapManagerMode1A7704 != 2)
        {
            if (!CheckMenuSystem())
            {
                SysExit(3);
            }
        }

        pvBlock = AllocateMemory(size);
        if (pvBlock == 0)
        {
            SysExit(2);
        }

        iUsedBytes = dwUsedMemoryNow + (int)GetMemoryBlockSize(pvBlock);

        if (iHeapManagerMode1A7704 != 2)
        {
            iFreeFlags = dwPeakMemoryUsed;
        }

        dwUsedMemoryNow = iUsedBytes;
        if (iUsedBytes > dwPeakMemoryUsed)
        {
            dwPeakMemoryUsed = iUsedBytes;
        }
    }

    if (iHeapManagerMode1A7704 != 1)
    {
        AddHeapPointer(pvBlock, iFreeFlags);
    }

    return pvBlock;
}

// Address: 0x000CB214
void FreeMemoryChecked(void *pvBlock)
{
    LOG_INCOMPLETE_FUNCTION()

    int iBlockBytes;

    if (iHeapManagerMode1A7704 == -1)
    {
        OpenHeapManager(0, 0);
    }

    if (iHeapManagerMode1A7704 == 0)
    {
        FreeMemory(pvBlock);
        return;
    }

    iBlockBytes = (int)GetMemoryBlockSize(pvBlock);

    if (iHeapManagerMode1A7704 == 1)
    {
        dwUsedMemoryNow -= iBlockBytes;
        dwFreeMemoryNow += iBlockBytes;
        FreeMemory(pvBlock);
        return;
    }

    if (iHeapManagerMode1A7704 == 2)
    {
        if (dwUsedMemoryNow == 0 || pvBlock == 0 || iBlockBytes == 0)
        {
            SysExit(6);
        }

        dwUsedMemoryNow -= iBlockBytes;
        dwFreeMemoryNow += iBlockBytes;
        if (RemoveHeapPointer(pvBlock) == 1)
        {
            FreeMemory(pvBlock);
        }

        return;
    }

    if (!CheckMenuSystem())
    {
        SysExit(5);
    }

    if (dwUsedMemoryNow == 0 || pvBlock == 0)
    {
        SysExit(6);
    }

    if (iBlockBytes == 0)
    {
        SysExit(6);
    }

    dwUsedMemoryNow -= iBlockBytes;
    if (dwUsedMemoryNow < 0)
    {
        SysExit(5);
    }

    if (RemoveHeapPointer(pvBlock) == 1)
    {
        FreeMemory(pvBlock);
    }
}

// Address: 0x000CB334
int AddHeapPointer(void *pvBlock, int iAllocationFlags)
{
    LOG_INCOMPLETE_FUNCTION()

    void **rgpvPointers;
    int iIndex;

    if (pvHeapPointerArray == 0)
    {
        return 0;
    }

    if (iHeapPointerCount == iHeapPointerCapacity)
    {
        void **pvNewArray = (void **)AllocateMemory(sizeof(void *) * (iHeapPointerCapacity + 100));
        if (pvNewArray == 0)
        {
            SysExit(2);
        }

        memset(pvNewArray + iHeapPointerCapacity, 0, sizeof(void *) * 100);
        memcpy(pvNewArray, pvHeapPointerArray, sizeof(void *) * iHeapPointerCapacity);
        dwUsedMemoryNow -= (int)GetMemoryBlockSize(pvHeapPointerArray);
        FreeMemory(pvHeapPointerArray);
        pvHeapPointerArray = pvNewArray;
        iHeapPointerCapacity += 100;
        dwUsedMemoryNow += (int)GetMemoryBlockSize(pvNewArray);
    }

    dwTotalAllocations++;
    if (dwTotalAllocations > dwMaxAllocations)
    {
        dwMaxAllocations = dwTotalAllocations;
    }

    rgpvPointers = pvHeapPointerArray;

    iIndex = 0;
    while (iIndex < iHeapPointerCount && rgpvPointers[iIndex] != 0)
    {
        iIndex++;
    }

    rgpvPointers[iIndex] = pvBlock;
    if (iIndex == iHeapPointerCount)
    {
        iHeapPointerCount++;
    }

    return iIndex;
}

// Address: 0x000CB460
int RemoveHeapPointer(void *pvBlock)
{
    LOG_INCOMPLETE_FUNCTION()

    void **rgpvPointers;
    int iIndex;

    if (pvHeapPointerArray == 0)
    {
        return 1;
    }

    rgpvPointers = pvHeapPointerArray;

    iIndex = 0;
    while (iIndex < iHeapPointerCount && rgpvPointers[iIndex] != pvBlock)
    {
        iIndex++;
    }

    if (iIndex >= iHeapPointerCount)
    {
        SysExit(6);
    }

    rgpvPointers[iIndex] = 0;

    dwTotalFrees++;
    if (dwTotalFrees > dwMaxFrees)
    {
        dwMaxFrees = dwTotalFrees;
    }

    if (iIndex == iHeapPointerCount)
    {
        iHeapPointerCount--;
    }

    return 1;
}

#define HEAP_PROBE_STEP 104857

// Address: 0x000CB4F8
unsigned int GetLargestFreeBlock()
{
    LOG_INCOMPLETE_FUNCTION()

    int iProbeSize;
    void *pvProbeBlock;

    for (iProbeSize = HEAP_PROBE_STEP; iProbeSize > 0; iProbeSize += HEAP_PROBE_STEP)
    {
        pvProbeBlock = AllocateMemory(iProbeSize);

        if (pvProbeBlock == NULL)
        {
            return iProbeSize - HEAP_PROBE_STEP;
        }

        FreeMemory(pvProbeBlock);
    }

    return abs(iProbeSize);
}

