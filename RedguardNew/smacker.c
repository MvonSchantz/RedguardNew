
#include "redguard.h"
#include "ini.h"
#include "log.h"
#include "main.h"
#include "smacker.h"

#include "SmackEmulation.h"

// Address: 0x001A6DF2
int16_t wSmackerInterlace1A6DF2;

// Address: 0x000B52E5
int InitializeSmackerSystem(void)
{
    LOG_INCOMPLETE_FUNCTION()

    int iResult;

    Log("GENERAL.LOG", "Initializing smacker system");
    if (dwSoundFlag205144 != 0)
    {
        if (SmackSoundUseMSS(dwSoundFlag205144) != 0)
        {
            Log("GENERAL.LOG", "Smacker is using the Miles Sound System.");
        }
        else
        {
            Log("GENERAL.LOG", "Smacker is unable to use the Miles Sound System.\n");
        }
    }
    else
    {
        Log("GENERAL.LOG", "Smacker sound is disabled.\n");
    }
    if (SmackUseMMX(1) != 0)
    {
        Log("GENERAL.LOG", "Smacker is using MMX acceleration.\n\n");
    }
    else
    {
        Log("GENERAL.LOG", "Smacker is not using MMX acceleration.\n\n");
    }
    iResult = ReadIniFileInt("SYSTEM.INI", "screen", "SMK_interlace");
    wSmackerInterlace1A6DF2 = (int16_t)iResult;
    return iResult;
}
