#ifndef MEMORY_H
#define MEMORY_H

#ifdef __cplusplus
extern "C" {
#endif


// Address: 0x000D8ED3
void *AllocateMemory(size_t size);

// Address: 0x000D8FA9
void FreeMemory(void *ptr);

void SetMemoryGuardSize(size_t size);

void SetMemoryFillPattern(int pattern);

// Address: 0x001A9F73
size_t GetAllocationCount(void);

// Address: 0x000ECB3C
size_t GetMemoryBlockSize(void *ptr);

#ifdef __cplusplus
}
#endif

#endif
