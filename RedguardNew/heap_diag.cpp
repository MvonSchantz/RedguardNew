
#include <crtdbg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#if defined(_DEBUG)

static long gCheckEvery = 0;
static long gLogAllocMin = 0;
static bool gBreakOnCorruption = false;
static long gAllocationCounter = 0;

static int __cdecl ReportHook(int reportType, char *message, int *returnValue)
{
    (void)reportType;
    (void)returnValue;

    if (gBreakOnCorruption && message != nullptr &&
        strstr(message, "HEAP CORRUPTION DETECTED") != nullptr)
    {
        fflush(stderr);
        __debugbreak();
    }

    return 0;
}

static int __cdecl AllocHook(int allocType, void *userData, size_t size,
                             int blockType, long nAllocCount,
                             unsigned char const *fileName, int line)
{
    (void)userData;
    (void)blockType;
    (void)fileName;
    (void)line;

    if (allocType != _HOOK_ALLOC)
    {
        return 0;
    }

    gAllocationCounter++;

    if (gLogAllocMin != 0 && (long)size >= gLogAllocMin)
    {
        fprintf(stderr, "[heapdiag] alloc #%ld size %llu\n", nAllocCount,
                (unsigned long long)size);
    }

    if (gCheckEvery != 0 && (gAllocationCounter % gCheckEvery) == 0)
    {
        _CrtCheckMemory();
    }

    return 0;
}

static void HeapDiagInit(void)
{
    _CrtSetReportMode(_CRT_WARN, _CRTDBG_MODE_FILE | _CRTDBG_MODE_DEBUG);
    _CrtSetReportFile(_CRT_WARN, _CRTDBG_FILE_STDERR);
    _CrtSetReportMode(_CRT_ERROR, _CRTDBG_MODE_FILE | _CRTDBG_MODE_DEBUG);
    _CrtSetReportFile(_CRT_ERROR, _CRTDBG_FILE_STDERR);
    _CrtSetReportMode(_CRT_ASSERT, _CRTDBG_MODE_FILE | _CRTDBG_MODE_DEBUG);
    _CrtSetReportFile(_CRT_ASSERT, _CRTDBG_FILE_STDERR);

    _CrtSetReportHook(ReportHook);

    if (getenv("RG_HEAP_CHECK") != nullptr)
    {
        _CrtSetDbgFlag(_CRTDBG_DELAY_FREE_MEM_DF | _CRTDBG_CHECK_ALWAYS_DF);
    }

    if (getenv("RG_HEAP_CHECK_EVERY") != nullptr)
    {
        gCheckEvery = atol(getenv("RG_HEAP_CHECK_EVERY"));
    }

    if (getenv("RG_HEAP_LOG_ALLOC") != nullptr)
    {
        gLogAllocMin = atol(getenv("RG_HEAP_LOG_ALLOC"));
    }

    if (getenv("RG_HEAP_BREAK") != nullptr)
    {
        gBreakOnCorruption = true;
    }

    if (getenv("RG_HEAP_BREAK_ALLOC") != nullptr)
    {
        _CrtSetBreakAlloc(atol(getenv("RG_HEAP_BREAK_ALLOC")));
    }

    if (gCheckEvery != 0 || gLogAllocMin != 0)
    {
        _CrtSetAllocHook(AllocHook);
    }

    fprintf(stderr, "[heapdiag] heap diagnostics active\n");
}

#pragma const_seg(".CRT$XCU")
__declspec(allocate(".CRT$XCU")) void (*heapDiagInitPtr)(void) = HeapDiagInit;
#pragma const_seg()

#endif
