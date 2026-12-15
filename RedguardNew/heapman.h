#ifndef HEAPMAN_H
#define HEAPMAN_H

#ifdef __cplusplus
extern "C" {
#endif


// Address: 0x000CAE50
int OpenHeapManager(int iMode, int iSize);

// Address: 0x000CAFE4
int CloseHeapManager(void);

// Address: 0x000CB0A8
void *AllocateMemoryChecked(size_t size, int iAllocationFlags);

// Address: 0x000CB214
void FreeMemoryChecked(void *pvBlock);

// Address: 0x000CB334
int AddHeapPointer(void *pvBlock, int iAllocationFlags);

// Address: 0x000CB460
int RemoveHeapPointer(void *pvBlock);

// Address: 0x000CB4F8
unsigned int GetLargestFreeBlock(void);


extern int dwUsedMemoryNow;  // Address: 0x001A76F0
extern int dwFreeMemoryNow;  // Address: 0x001A76F4
extern int dwFreeMemoryOnStartup;  // Address: 0x001A76F8
extern int dwLastAllocationBytes;  // Address: 0x001A76FC
extern int dwPeakMemoryUsed;  // Address: 0x001A7700
extern int iHeapManagerMode1A7704;  // Address: 0x001A7704
extern int dwTotalAllocations;  // Address: 0x001A7708
extern int dwTotalFrees;  // Address: 0x001A770C
extern int dwMaxAllocations;  // Address: 0x001A7710
extern int dwMaxFrees;  // Address: 0x001A7714
extern void **pvHeapPointerArray;  // Address: 0x001A7718
extern int iHeapPointerCount;  // Address: 0x001A771C
extern int iHeapPointerCapacity;  // Address: 0x001A7720

// Address: 0x00205150
typedef struct DpmiMemoryStatistics205150
{
    int dwFreeLinearOnStartup;  // 0x00
    int dwMaxUnlockedBytesOnStartup;  // 0x04
    int dwMaxLocableBytesOnStartup;  // 0x08
    int dwTotalLinearBytesOnStartup;  // 0x0C
    int dwTotalFreeBytesOnStartup;  // 0x10
    int dwPhysicalFreeBytesOnStartup;  // 0x14
    int dwTotalPhysicalBytesOnStartup;  // 0x18
    int dwFreeLinearBytesOnStartup;  // 0x1C
    int dwFreeVirtualBytesOnStartup;  // 0x20
} DpmiMemoryStatistics205150;

extern DpmiMemoryStatistics205150 recDpmiMemoryStatistics205150;

#ifdef __cplusplus
}
#endif

#endif
