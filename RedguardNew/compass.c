
#include "redguard.h"
#include "compass.h"

#include "system.h"
#include "main.h"
#include "item.h"
#include "player.h"
#include "world.h"

// Address: 0x001A4D8A
SystemCompassPosition1A4D8A recSystemCompassPosition1A4D8A = { 540, 380 };

// Address: 0x001A4D82
BitmapEntry *pvCompassChain1A4D82;

// Address: 0x001A4D86
int bCompassSystemOpen1A4D86;

// Address: 0x00067300
BitmapEntry *OpenCompassSystem(char *strFileName)
{
    LOG_INCOMPLETE_FUNCTION()

    CloseCompassSystem();
    pvCompassChain1A4D82 = OpenBitmap(strFileName, rgbStartupPalette201FB8);
    bCompassSystemOpen1A4D86 = TRUE;

    return pvCompassChain1A4D82;
}

// Address: 0x0006733B
void CloseCompassSystem()
{
    LOG_INCOMPLETE_FUNCTION()

    if (pvCompassChain1A4D82 != NULL)
    {
        FreeLinkedChain(pvCompassChain1A4D82);
    }
    pvCompassChain1A4D82 = NULL;
    bCompassSystemOpen1A4D86 = FALSE;
}
// Address: 0x00067377
// Address: 0x00067377
void CompassSystem()
{
    LOG_INCOMPLETE_FUNCTION()

    ItemRecord *pvCompassItem;
    BitmapEntry *pvCompassBitmap;
    int iCompassFace;

    if (GetPlayerLockoutFlag() != 1 && pvPlayerObject->pvFamily->Flags.bPlayerSheathed != 1)
    {
        if (bCompassSystemOpen1A4D86 != 0)
        {
            if (pvCompassChain1A4D82 != NULL)
            {
                pvCompassItem = Finditem(0);
                if (pvCompassItem != NULL)
                {
                    if (perhaps_bConsoleActive1A1E0B == 0 && pvCompassItem->iPlayerTotal > 0)
                    {
                        if (perhaps_dwItemToggle1A4D92 != 0)
                        {
                            iCompassFace =
                                (-(rgWorldData1E05B8[recWorldLoadState1A3F58.iWorldNumber].iCompass + pvPlayerObject->recAngle.iY) & 0x7FF) >> 6;
                            pvCompassBitmap = pvCompassChain1A4D82->rgpChainEntries[iCompassFace];
                            BlitBitmap((int16_t)(recSystemCompassPosition1A4D8A.iXco + pvCompassBitmap->wUnknown10),
                                       (int16_t)(recSystemCompassPosition1A4D8A.iYco + pvCompassBitmap->wUnknown12),
                                       pvCompassBitmap);
                        }
                    }
                }
            }
        }
    }
}

