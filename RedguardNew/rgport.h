#pragma once

#ifndef RGPORT_H
#define RGPORT_H

#include <stdio.h>

#if defined(_DEBUG)
#endif

#if !defined(ORIGINAL)
#define PORTED true
#endif

#if defined(PORTED)

#if !defined(WINDOWS_HEAP)
#define WINDOWS_HEAP true
#endif

#endif



#if defined(MODERN_WINDOWS) && defined(PORTED)

#undef GLIDE_32BIT_COLOR

#define START_WINDOWED 1

#define GLIDE_TEXTURE_MEMORY_MB 512

#undef GLIDE_HIGH_RESOLUTION

#define REDBOOK_AS_DISC_IMAGE 1

#endif



#if defined(_DEBUG) && defined(LOG_INCOMPLETE)

#define LOG_INCOMPLETE_FUNCTION() LogIncompleteFunction(__FUNCTION__);

void LogIncompleteFunction(char* functionName);

#else

#define LOG_INCOMPLETE_FUNCTION()

#endif


#endif
