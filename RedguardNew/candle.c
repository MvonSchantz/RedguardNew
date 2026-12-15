
#include "redguard.h"
#include "candle.h"

#include "andyvid.h"
#include "gentask.h"
#include "mnumain.h"
#include "system.h"

#include "main.h"
#include "player.h"
#include "savegame.h"
#include "speed.h"
#include "item.h"
#include "ini.h"
#include "log.h"
#include "fxtex.h"


// Address: 0x001A4DC1
SystemCandlePosition1A4DC1 recSystemCandlePosition1A4DC1 = { 4, 4 };

// Address: 0x001A4DAD
struct BitmapEntry *pBitmapEntryCandle1A4DAD;

// Address: 0x001A4DB1
int bCandleOpen1A4DB1;


// Address: 0x001A4DB5
int iCandleLevel1A4DB5;

// Address: 0x001A4DB9
int iCandleLevelFrame1A4DB9;

// Address: 0x001F0038
int iCandleMode1F0038;

// Address: 0x0006745F
int OpenCandleSystem(char *strFileName)
{
    LOG_INCOMPLETE_FUNCTION()

    CloseCandleSystem();

    pBitmapEntryCandle1A4DAD = OpenBitmap(strFileName, rgbStartupPalette201FB8);
    bCandleOpen1A4DB1 = TRUE;
    iCandleLevel1A4DB5 = -1;
    iCandleLevelFrame1A4DB9 = 0;
    pBitmapEntryGameBitmapChain1A4DC9 = NULL;
    pBitmapEntryGameBitmapFrame1A4DCD = NULL;
    pBitmapEntryGameBitmapFrame21A4DD1 = NULL;

    iCandleMode1F0038 = ReadIniFileInt("SYSTEM.INI", "SCREEN", "CANDLE_MODE");

    return iCandleMode1F0038;
}

// Address: 0x000674E5
// Address: 0x000674E5
void CloseCandleSystem(void)
{
    LOG_INCOMPLETE_FUNCTION()

    if (pBitmapEntryCandle1A4DAD != NULL)
    {
        FreeLinkedChain(pBitmapEntryCandle1A4DAD);
    }

    pBitmapEntryCandle1A4DAD = NULL;
    bCandleOpen1A4DB1 = FALSE;

    if (pBitmapEntryGameBitmapChain1A4DC9 != NULL)
    {
        FreeLinkedChain(pBitmapEntryGameBitmapChain1A4DC9);
    }

    pBitmapEntryGameBitmapChain1A4DC9 = NULL;
    pBitmapEntryGameBitmapFrame1A4DCD = NULL;
    pBitmapEntryGameBitmapFrame21A4DD1 = NULL;

    perhaps_bHudFlipFlag1F004C = FALSE;
}
// Address: 0x0006785A
int CycleCandleModeKey()
{
    LOG_INCOMPLETE_FUNCTION()

    int iResult = 0;

    if (recKeyboardData2055C0.rgKeyState[66] != 0)
    {
        recKeyboardData2055C0.rgKeyState[66] = 0;

        ++iCandleMode1F0038;
        if (iCandleMode1F0038 > 2)
        {
            iCandleMode1F0038 = 0;
        }

        sprintf(strLoadGamePrompt, "%d", iCandleMode1F0038);

        iResult = WriteIniFileValue("SYSTEM.INI", "SCREEN", "CANDLE_MODE", strLoadGamePrompt);
    }

    return iResult;
}

// Address: 0x0006755C
void CandleSystemFrame6755C()
{
    LOG_INCOMPLETE_FUNCTION()

    struct BitmapEntry *pvCandleBitmap;
    int iHealth;
    int iHealthDeficitScale;
    int iCandleLevel;
    int iChainIndex;

    if (pBitmapEntryCandle1A4DAD != NULL && bCandleOpen1A4DB1 != 0 && perhaps_bConsoleActive1A1E0B == 0)
    {
        CycleCandleModeKey();

        iHealth = recPlayerHealth1DEA2C.iHealth;
        if (recPlayerHealth1DEA2C.iHealth > recPlayerHealth1DEA2C.iHealthMax)
        {
            iHealth = recPlayerHealth1DEA2C.iHealthMax;
        }

        iHealthDeficitScale = ((recPlayerHealth1DEA2C.iHealthMax - iHealth) << 8)
                            / recPlayerHealth1DEA2C.iHealthMax;

        if (iCandleLevel1A4DB5 == -1)
        {
            iCandleLevel1A4DB5 = (11 * iHealthDeficitScale) >> 8;
        }

        iCandleLevel = (11 * iHealthDeficitScale) >> 8;

        if (iCandleLevel >= 11)
        {
            if (iCandleLevel1A4DB5 == iCandleLevel)
            {
                ++iCandleLevelFrame1A4DB9;
            }
            else
            {
                iCandleLevelFrame1A4DB9 = 0;
                iCandleLevel1A4DB5 = iCandleLevel;
            }

            if (iCandleLevelFrame1A4DB9 > 14)
            {
                iCandleLevelFrame1A4DB9 = 14;
            }

            iChainIndex = iCandleLevelFrame1A4DB9 + 66;
        }
        else
        {
            ++iCandleLevelFrame1A4DB9;
            if (iCandleLevelFrame1A4DB9 > 4)
            {
                iCandleLevelFrame1A4DB9 = 0;
            }

            if (iCandleLevel > iCandleLevel1A4DB5)
            {
                iChainIndex = 6 * iCandleLevel1A4DB5 + 5;
                ++iCandleLevel1A4DB5;
                iCandleLevelFrame1A4DB9 = 4;
            }
            else if (iCandleLevel < iCandleLevel1A4DB5)
            {
                --iCandleLevel1A4DB5;
                iChainIndex = 6 * iCandleLevel1A4DB5 + 5;
                iCandleLevelFrame1A4DB9 = 4;
            }
            else
            {
                iChainIndex = 6 * iCandleLevel1A4DB5 + iCandleLevelFrame1A4DB9;
            }
        }

        if ((perhaps_iPlayerFrameTimer1A4DBD != 0 || iCandleMode1F0038 != 0) && GetPlayerLockoutFlag() == 0)
        {
            pvCandleBitmap = pBitmapEntryCandle1A4DAD->rgpChainEntries[iChainIndex];


            BlitBitmap((int16_t)(pvCandleBitmap->wUnknown10 + recSystemCandlePosition1A4DC1.iXco),
                       (int16_t)(pvCandleBitmap->wUnknown12 + recSystemCandlePosition1A4DC1.iYco),
                       pvCandleBitmap);

            if (iCandleMode1F0038 == 2)
            {
                PushTextState(pvRedSelFont, 1, 0, strTextBuffer200CB8);

                iSystemDisableText = 0;

                PrintCenteredText(recSystemCandlePosition1A4DC1.iXco + pvCandleBitmap->wUnknown10 + pvCandleBitmap->wWidth / 2 - 5,
                                  recSystemCandlePosition1A4DC1.iYco + pvCandleBitmap->wUnknown12 + pvCandleBitmap->wHeight,
                                  0,
                                  "%d",
                                  pvPlayerObject->pvFamily->Flags.bHealth);

                PopTextState();
            }

            if (perhaps_iPlayerFrameTimer1A4DBD != 0 && perhaps_iPlayerFrameTimer1A4DBD < 50)
            {
                if ((unsigned int)perhaps_iPlayerFrameTimer1A4DBD >= (unsigned int)recFrameRateState1A461C.iFrameStep)
                {
                    perhaps_iPlayerFrameTimer1A4DBD -= recFrameRateState1A461C.iFrameStep;
                }
                else
                {
                    perhaps_iPlayerFrameTimer1A4DBD = 0;
                }
            }
        }
    }
}

// Address: 0x000677E8
void CandleFrame677E8()
{
    LOG_INCOMPLETE_FUNCTION()

    if (pBitmapEntryGameBitmapChain1A4DC9 != NULL && GetPlayerLockoutFlag() == 0)
    {
        if (pBitmapEntryGameBitmapFrame1A4DCD != NULL)
        {
            BlitBitmap((int16_t)recSystemGameBounds1F003C.iXco1, (int16_t)recSystemGameBounds1F003C.iYco1, pBitmapEntryGameBitmapFrame1A4DCD);
        }

        if (pBitmapEntryGameBitmapFrame21A4DD1 != NULL)
        {
            BlitBitmap((int16_t)recSystemGameBounds1F003C.iXco2, (int16_t)recSystemGameBounds1F003C.iYco2, pBitmapEntryGameBitmapFrame21A4DD1);
        }
    }
}

