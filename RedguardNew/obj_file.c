
#include "redguard.h"
#include "obj_file.h"
#include "obj_sys.h"

// Address: 0x001179BE
// Address: 0x001179BE
int DispatchObjectManagerFileExists(const char *strFileName)
{
    LOG_INCOMPLETE_FUNCTION()

    return pvObjectManagerFileExistsFunction(strFileName);
}

// Address: 0x001179F1
// Address: 0x001179F1
int DispatchObjectManagerFileSize(const char *strFileName)
{
    LOG_INCOMPLETE_FUNCTION()

    return pvObjectManagerFileSizeFunction(strFileName);
}

// Address: 0x00117A24
// Address: 0x00117A24
int DispatchObjectManagerLoadFile(const char *strFileName, void *pvBuffer)
{
    LOG_INCOMPLETE_FUNCTION()

    return pvObjectManagerLoadFileFunction(strFileName, pvBuffer);
}
