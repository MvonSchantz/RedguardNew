
#include "redguard.h"
#include "memory.h"

#include "WatcomEmulation.h"

static size_t memoryGuardSize;

static int memoryAllocPattern = 16;

static int memoryFreePattern = 15;

// Address: 0x001A9F73
static size_t allocationCount;

// Address: 0x001A9F34
void SetMemoryGuardSize(size_t size)
{
    LOG_INCOMPLETE_FUNCTION()

    memoryGuardSize = size;
}

// Address: 0x001A9FAB
void SetMemoryFillPattern(int pattern)
{
    LOG_INCOMPLETE_FUNCTION()

    memoryAllocPattern = (pattern & 0x20) != 0 ? 36 : 16;
    memoryFreePattern = (pattern & 0x40) != 0 ? 28 : 15;
}

// Address: 0x001A9F73
size_t GetAllocationCount(void)
{
    LOG_INCOMPLETE_FUNCTION()

    return allocationCount;
}

// Address: 0x000ECB3C
size_t GetMemoryBlockSize(void *ptr)
{
    LOG_INCOMPLETE_FUNCTION()

    if (ptr == 0)
    {
        return 0;
    }

    return _nmsize((char *)ptr - memoryGuardSize);
}

// Address: 0x000D8ED3
void *AllocateMemory(size_t size)
{
    LOG_INCOMPLETE_FUNCTION()

    size_t guardSize = memoryGuardSize;
    size_t totalSize = size + 2 * guardSize;
    char *rawBlock;

    if (guardSize == 0)
    {
        return _nmalloc(size);
    }

    if (totalSize > 0xFFFFFFDF)
    {
        return 0;
    }

    allocationCount++;

    rawBlock = (char *)_nmalloc(totalSize);
    if (rawBlock == 0)
    {
        return 0;
    }

    memset(rawBlock, memoryAllocPattern, totalSize);

    return rawBlock + guardSize;
}

// Address: 0x000D8FA9
void FreeMemory(void *ptr)
{
    LOG_INCOMPLETE_FUNCTION()

    size_t guardSize = memoryGuardSize;
    size_t totalSize;
    char *rawBlock;
    size_t i;

    if (ptr == 0)
    {
        return;
    }

    rawBlock = (char *)ptr - guardSize;

    for (i = 0; i < guardSize; i++)
    {
        if ((unsigned char)rawBlock[i] != (unsigned char)memoryAllocPattern)
        {
#if defined(_DEBUG)
            fprintf(stderr, "FreeMemory: guard area damaged at %p\n", ptr);
#endif
            return;
        }
    }

    if (guardSize > 0)
    {
        totalSize = _nmsize(rawBlock);
        memset(rawBlock, memoryFreePattern, totalSize);
    }

    _nfree(rawBlock);
}
