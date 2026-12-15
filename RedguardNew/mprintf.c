
#include "redguard.h"
#include "andyvid.h"
#include "mprintf.h"

// Address: 0x00028CC8
char *FormattedString(char *strFormat, ...)
{
    LOG_INCOMPLETE_FUNCTION()

    va_list arguments;
    char *strBuffer = strFormattedBuffer[0];

    va_start(arguments, strFormat);
    vsprintf(strBuffer, strFormat, arguments);
    va_end(arguments);

    return strBuffer;
}
