
#include "redguard.h"
#include "memory.h"
#include "mnuinv.h"
#include "system.h"

#include "main.h"

#include "DosEmulation.h"
#include "3dfx.h"
#include "3dlib.h"
#include "andyvid.h"
#include "candle.h"
#include "collide.h"
#include "combat.h"
#include "control.h"
#include "fxlights.h"
#include "fxtex.h"
#include "item.h"
#include "keyboard.h"
#include "log.h"
#include "mnumain.h"
#include "obj_fman.h"
#include "object.h"
#include "player.h"
#include "rtx.h"
#include "savegame.h"
#include "speed.h"
#include "task.h"
#include "WatcomEmulation.h"
#include "KeyboardEmulation.h"

// Address: 0x001FA374
int rgPotionCount1FA374[4];

// Address: 0x001FA384
BitmapEntry *pvInventoryMaskBitmap1FA384;

// Address: 0x001FA388
BitmapEntry *pvInventoryArrowBitmap1FA388;

// Address: 0x001FA38C
char *pvShowItemCapture1FA38C;

// Address: 0x001FA390
ItemRecord **ppInventoryGridItem1FA390;

// Address: 0x001FA394
int iInventoryGridItemCount1FA394;

// Address: 0x001FA398
BitmapEntry *pvInventoryBorderBitmap1FA398;

// Address: 0x001FA39C
int iInventoryGridCursor1FA39C;

// Address: 0x001FA3A0
int iInventoryGridTopRow1FA3A0;

// Address: 0x001FA3A4
int dwShowItemTimerTick1FA3A4;

// Address: 0x001FA3A8
RtxEntry *pvInventoryGridRtx1FA3A8;

// Address: 0x001FA3AC
IntPoint recShowItemTarget1FA3AC;

// Address: 0x001FA3B8
int iInventoryGridItemColumn1FA3B8;

// Address: 0x001FA3BC
int iInventoryGridItemRow1FA3BC;

// Address: 0x001FA3C0
float fltInventoryGridXScale1FA3C0;

// Address: 0x001FA3C4
float fltInventoryGridYScale1FA3C4;

// Address: 0x001A6DCD
unsigned char rgInventoryKeys1A6DCD[6] =
{
    0x17, 0x1F, 0x23, 0x32, 0x26, 0x00,
};

// Address: 0x000B1EC8
int OpenInventoryMenu(void)
{
    LOG_INCOMPLETE_FUNCTION()

    CloseInventoryMenu();
    pvInventoryMaskBitmap1FA384 = OpenBitmap("SYSTEM\\INVMASK.GXA", rgbStartupPalette201FB8);
    pvInventoryBorderBitmap1FA398 = OpenBitmap("SYSTEM\\INVBORDR.GXA", rgbStartupPalette201FB8);
    pvInventoryArrowBitmap1FA388 = OpenBitmap("SYSTEM\\INVARROW.GXA", rgbStartupPalette201FB8);
    return 0;
}

// Address: 0x000B1F1E
int CloseInventoryMenu(void)
{
    LOG_INCOMPLETE_FUNCTION()

    if (pvInventoryMaskBitmap1FA384 != 0)
    {
        FreeLinkedChain(pvInventoryMaskBitmap1FA384);
        pvInventoryMaskBitmap1FA384 = 0;
    }

    if (pvInventoryBorderBitmap1FA398 != 0)
    {
        FreeLinkedChain(pvInventoryBorderBitmap1FA398);
        pvInventoryBorderBitmap1FA398 = 0;
    }

    if (pvInventoryArrowBitmap1FA388 != 0)
    {
        FreeLinkedChain(pvInventoryArrowBitmap1FA388);
        pvInventoryArrowBitmap1FA388 = 0;
    }

    return 0;
}

// Address: 0x000B1F8A
void InventoryQuickKeys()
{
    LOG_INCOMPLETE_FUNCTION()

    FamilyRecord *pvFamily;

    if (GetPlayerLockoutFlag() == 1)
    {
        return;
    }

    if (recKeyboardData2055C0.rgKeyState[rgInventoryKeys1A6DCD[1]] != 0)
    {
        pvFamily = pvPlayerObject->pvFamily;
        if (pvFamily->Flags.bPlayerSheathed == 1)
        {
            return;
        }

        if (IsDrawingOrSheathing(pvPlayerObject) == 0)
        {
            if (IsHoldingWeapon(pvPlayerObject) != 0)
            {
                SheathSword(pvPlayerObject);
            }
            else if (HaveItem(NULL, 1) != 0)
            {
                SelectItem(NULL, 1);
                UseItem(pvPlayerObject, 1);
            }
            else if (HaveItem(NULL, 13) != 0)
            {
                SelectItem(NULL, 13);
                UseItem(pvPlayerObject, 13);
            }
            else if (HaveItem(NULL, 75) != 0)
            {
                UseItem(pvPlayerObject, 75);
                UseItem(pvPlayerObject, 75);
            }
        }
    }

    if (recKeyboardData2055C0.rgKeyState[rgInventoryKeys1A6DCD[2]] != 0)
    {
        pvFamily = pvPlayerObject->pvFamily;
        if (pvFamily->Flags.bPlayerSheathed != 1)
        {
            if (HaveItem(NULL, 66) != 0)
            {
                if (pvFamily->Flags.bHealth < 100)
                {
                    if (pvFamily->Flags.bHealth > 0x55)
                    {
                        SetHealth(pvPlayerObject, 100);
                    }
                    else
                    {
                        zapplayer(pvPlayerObject, 15);
                    }

                    DropItem(pvPlayerObject, 66, 1);
                    if (HaveItem(NULL, 66) == 0)
                    {
                        AddItem(NULL, 64, 1);
                        SelectItem(NULL, 0x40);
                    }

                    recKeyboardData2055C0.rgKeyState[rgInventoryKeys1A6DCD[2]] = 0;
                }
            }
            else if (HaveItem(NULL, 4) != 0)
            {
                if (pvFamily->Flags.bHealth < 100)
                {
                    if (pvFamily->Flags.bHealth > 0x55)
                    {
                        SetHealth(pvPlayerObject, 100);
                    }
                    else
                    {
                        zapplayer(pvPlayerObject, 15);
                    }

                    DropItem(pvPlayerObject, 4, 1);
                    recKeyboardData2055C0.rgKeyState[rgInventoryKeys1A6DCD[2]] = 0;
                }
            }
            else if (HaveItem(NULL, 65) != 0)
            {
                if (pvFamily->Flags.bHealth < 100)
                {
                    if (pvFamily->Flags.bHealth > 0x5F)
                    {
                        SetHealth(pvPlayerObject, 100);
                    }
                    else
                    {
                        zapplayer(pvPlayerObject, 5);
                    }

                    DropItem(pvPlayerObject, 65, 1);
                    if (HaveItem(NULL, 65) == 0)
                    {
                        AddItem(NULL, 64, 1);
                        SelectItem(NULL, 0x40);
                    }

                    recKeyboardData2055C0.rgKeyState[rgInventoryKeys1A6DCD[2]] = 0;
                }
            }
        }
    }
}

// Address: 0x000B2299
void RunInventoryGrid()
{
    LOG_INCOMPLETE_FUNCTION()

    int iLastCursor;
    int iRepeatBlock;

    recShowItemRequest1FA3C8.wShowItemModelRequest = 0;
    SaveFrameTimingState();
    iTextureGroup1A824C = 28;
    pvShowItemCapture1FA38C = Capture3dfxScreen();
    while (recKeyboardData2055C0.rgKeyState[rgInventoryKeys1A6DCD[0]] != 0)
    {
#if defined(PORTED)
            Keyboard_Pump();
            delay(1);
#endif
        ;
    }

    PushTextState(pvRedSelFont, 1, 0, strTextBuffer200CB8);
    SetTextShadowOffset(2, 2);
    iSystemDisableText = 0;
    BuildInventoryGridArray();
    iLastCursor = iInventoryGridCursor1FA39C;
    ClampInventoryGridTopRow();
    if (iInventoryGridCursor1FA39C == -1)
    {
        pvInventoryGridRtx1FA3A8 = NULL;
    }
    else
    {
        pvInventoryGridRtx1FA3A8 = GetRtxEntryWithSound(ppInventoryGridItem1FA390[iInventoryGridCursor1FA39C]->iPackedName);
    }

    rec3dfxClipOrigin1A7DE0.recPosition.iY = 0;
    rec3dfxClipOrigin1A7DE0.recPosition.iX = 0;
    rec3dfxBoardSize1A7DE8.iWidthMinusOne = recScreenGeometry2006DC.iHeight;
    rec3dfxBoardSize1A7DE8.iHeightMinusOne = recScreenGeometry2006DC.iWidth;
    fltInventoryGridXScale1FA3C0 = 1.0f;
    fltInventoryGridYScale1FA3C4 = 1.0f;
    recFrameTimingState1EEBF4.iFrameStepPublished = 0;
    iRepeatBlock = 0;
    BindTextures();

    while (TRUE)
    {
        PrepareFrameRate();
        ReadMovementKeys();
        ReadModifierKeys();
        if (recControlKeys1AF260.iCommandKeyCState != 0)
        {
            recShowItemRequest1FA3C8.wShowItemModelRequest = 1;
        }

        while (dwShowItemTimerTick1FA3A4 == (int)Dos_GetTimerTick())
        {
            ;
        }
        dwShowItemTimerTick1FA3A4 = (int)Dos_GetTimerTick();

        if (recControlKeys1AF260.iForward + recControlKeys1AF260.iBackward + recControlKeys1AF260.iLeft + recControlKeys1AF260.iRight != 0
            && iInventoryGridItemCount1FA394 != 0)
        {
            if (iRepeatBlock != 0)
            {
                iRepeatBlock--;
            }
            else
            {
                if (recControlKeys1AF260.iRight != 0)
                {
                    iInventoryGridCursor1FA39C++;
                }

                if (recControlKeys1AF260.iLeft != 0)
                {
                    iInventoryGridCursor1FA39C--;
                }

                if (recControlKeys1AF260.iForward != 0)
                {
                    iInventoryGridCursor1FA39C += 4;
                }

                if (recControlKeys1AF260.iBackward != 0)
                {
                    iInventoryGridCursor1FA39C -= 4;
                }

                if (iInventoryGridCursor1FA39C >= iInventoryGridItemCount1FA394)
                {
                    iInventoryGridCursor1FA39C = iInventoryGridItemCount1FA394 - 1;
                }

                if (iInventoryGridCursor1FA39C < 0)
                {
                    iInventoryGridCursor1FA39C = 0;
                }

                ClampInventoryGridTopRow();
                if (iLastCursor != iInventoryGridCursor1FA39C)
                {
                    flatsound(0, 13, 0, 0);
                    iRepeatBlock = 3;
                    iLastCursor = iInventoryGridCursor1FA39C;
                    UpdateRtxChain87231();
                    pvInventoryGridRtx1FA3A8 = GetRtxEntryWithSound(ppInventoryGridItem1FA390[iInventoryGridCursor1FA39C]->iPackedName);
                }
            }
        }
        else
        {
            iRepeatBlock = 0;
        }

        DrawInventoryGridOverlay(TRUE);
        if (recShowItemRequest1FA3C8.wShowItemModelRequest != 0 && iInventoryGridCursor1FA39C != -1)
        {
            if (ShowItemModel(0, ppInventoryGridItem1FA390[iInventoryGridCursor1FA39C]->iSectionIndex, TRUE,
                              iInventoryGridItemRow1FA3BC - iInventoryGridTopRow1FA3A0, iInventoryGridItemColumn1FA3B8) != 0)
            {
                recControlKeys1AF260.iCommandKeyAState = 1;
            }

            recShowItemRequest1FA3C8.wShowItemModelRequest = 0;
        }

        if (recKeyboardData2055C0.rgKeyState[rgInventoryKeys1A6DCD[0]] != 0
            || recControlKeys1AF260.iCommandKeyDState != 0
            || recControlKeys1AF260.iCommandKeyAState != 0
            || recKeyboardData2055C0.rgKeyState[1] != 0
            || recKeyboardData2055C0.rgKeyState[28] != 0)
        {
            break;
        }

        if (iDebugFinalVersion == 0 && recKeyboardData2055C0.rgKeyState[41] != 0)
        {
            while (recKeyboardData2055C0.rgKeyState[41] != 0)
            {
#if defined(PORTED)
                    Keyboard_Pump();
                    delay(1);
#endif
                ;
            }

            SaveScreenShot();
        }

        RefreshVideo(0);
    }

    while (recKeyboardData2055C0.rgKeyState[rgInventoryKeys1A6DCD[0]] != 0)
    {
#if defined(PORTED)
            Keyboard_Pump();
            delay(1);
#endif
        ;
    }

    while (recKeyboardData2055C0.rgKeyState[1] != 0)
    {
#if defined(PORTED)
            Keyboard_Pump();
            delay(1);
#endif
        ;
    }

    bKeyboardDataFlag1A79AB = FALSE;
    if ((recControlKeys1AF260.iCommandKeyDState != 0 || recKeyboardData2055C0.rgKeyState[28] != 0) && iInventoryGridCursor1FA39C != -1)
    {
        pvActiveItem1A4211 = ppInventoryGridItem1FA390[iInventoryGridCursor1FA39C];
    }

    while (recControlKeys1AF260.iCommandKeyAState != 0)
    {
#if defined(PORTED)
            Keyboard_Pump();
            delay(1);
#endif
        ReadModifierKeys();
    }

    while (recControlKeys1AF260.iCommandKeyDState != 0)
    {
#if defined(PORTED)
            Keyboard_Pump();
            delay(1);
#endif
        ReadModifierKeys();
    }

    while (recKeyboardData2055C0.rgKeyState[28] != 0)
    {
#if defined(PORTED)
            Keyboard_Pump();
            delay(1);
#endif
        ;
    }

    iTextureGroup1A824C = 31;
    ClearTextureGroup(28);
    BindTextures();
    Restore3dfxScreen(pvShowItemCapture1FA38C, TRUE);
    RefreshVideo(1);
    perhaps_iPlayerFrameTimer1A4DBD = 0;
    FreeMemory(ppInventoryGridItem1FA390);
    PopTextState();
    RestoreFrameTimingState();
}

// Address: 0x000B269D
void DrawInventoryGridOverlay(int bGridTarget)
{
    LOG_INCOMPLETE_FUNCTION()

    ItemRecord *pvSlotItem;
    BitmapEntry *pvArrowEntry;
    char *strTextSave;
    IntPointXY recSlot;
    int iRow;
    int iColumn;
    int iItemIndex;
    int iLineCount;
    int iLineIndex;
    int iTextOffset;
    IntPointXY recXY;
    int iWidth;
    int iHeight;

    Restore3dfxScreen(pvShowItemCapture1FA38C, FALSE);

    if (bGridTarget == FALSE)
    {
        return;
    }

    perhaps_iPlayerFrameTimer1A4DBD = 50;
    CandleSystemFrame6755C();

    iHeight = (int)(fltInventoryGridYScale1FA3C4 * 384.0f);
    iWidth = (int)(fltInventoryGridXScale1FA3C0 * 460.0f);
    recXY.iY = (int)(fltInventoryGridYScale1FA3C4 * 49.0f);
    recXY.iX = (int)(fltInventoryGridXScale1FA3C0 * 90.0f);
    DrawShadowQuad(recXY.iX, iHeight, recXY.iY, iWidth, (unsigned char *)strTextBuffer200CB8);

    strTextSave = pvTextBuffer2006A0;
    pvTextBuffer2006A0 = NULL;

    iHeight = (int)(pvInventoryBorderBitmap1FA398->wHeight * fltInventoryGridYScale1FA3C4);
    iWidth = (int)(pvInventoryBorderBitmap1FA398->wWidth * fltInventoryGridXScale1FA3C0);
    recXY.iY = (int)(fltInventoryGridYScale1FA3C4 * 49.0f);
    recXY.iX = (int)(fltInventoryGridXScale1FA3C0 * 90.0f);
    BlitScaledBitmap((int16_t)recXY.iX, (int16_t)recXY.iY, iWidth, iHeight, pvInventoryBorderBitmap1FA398->wWidth, pvInventoryBorderBitmap1FA398->wHeight, 0, pvInventoryBorderBitmap1FA398->rgpiBitmapData);

    pvTextBuffer2006A0 = strTextSave;

    if (iInventoryGridTopRow1FA3A0 != 0)
    {
        iHeight = (int)(pvInventoryArrowBitmap1FA388->wHeight * fltInventoryGridYScale1FA3C4);
        iWidth = (int)(pvInventoryArrowBitmap1FA388->wWidth * fltInventoryGridXScale1FA3C0);
        recXY.iY = (int)(fltInventoryGridYScale1FA3C4 * 54.0f);
        recXY.iX = (int)(fltInventoryGridXScale1FA3C0 * 313.0f);
        BlitScaledBitmap((int16_t)recXY.iX, (int16_t)recXY.iY, iWidth, iHeight, pvInventoryArrowBitmap1FA388->wWidth, pvInventoryArrowBitmap1FA388->wHeight, 0, pvInventoryArrowBitmap1FA388->rgpiBitmapData);
    }

    recSlot.iX = 100;
    recSlot.iY = 87;
    iRow = 0;
    iColumn = 0;

    for (iItemIndex = 0; iItemIndex < iInventoryGridItemCount1FA394; iItemIndex++)
    {
        if (iRow >= iInventoryGridTopRow1FA3A0)
        {
            pvSlotItem = ppInventoryGridItem1FA390[iItemIndex];
            if (iItemIndex == iInventoryGridCursor1FA39C)
            {
                iInventoryGridItemRow1FA3BC = iRow;
                iInventoryGridItemColumn1FA3B8 = iColumn;
                if (pvSlotItem->pvSelectedBitmapEntry != NULL && recShowItemRequest1FA3C8.wShowItemModelRequest == 0)
                {
                    iHeight = (int)(pvSlotItem->pvSelectedBitmapEntry->wHeight * fltInventoryGridYScale1FA3C4);
                    iWidth = (int)(pvSlotItem->pvSelectedBitmapEntry->wWidth * fltInventoryGridXScale1FA3C0);
                    recXY.iY = (int)((recSlot.iY - 2) * fltInventoryGridYScale1FA3C4);
                    recXY.iX = (int)((recSlot.iX - 2) * fltInventoryGridXScale1FA3C0);
                    BlitScaledBitmap((int16_t)recXY.iX, (int16_t)recXY.iY, iWidth, iHeight, pvSlotItem->pvSelectedBitmapEntry->wWidth, pvSlotItem->pvSelectedBitmapEntry->wHeight, 0, pvSlotItem->pvSelectedBitmapEntry->rgpiBitmapData);
                }
            }
            else if (pvSlotItem->pvBitmapEntry != NULL)
            {
                iHeight = (int)(pvSlotItem->pvBitmapEntry->wHeight * fltInventoryGridYScale1FA3C4);
                iWidth = (int)(pvSlotItem->pvBitmapEntry->wWidth * fltInventoryGridXScale1FA3C0);
                recXY.iY = (int)(recSlot.iY * fltInventoryGridYScale1FA3C4);
                recXY.iX = (int)(recSlot.iX * fltInventoryGridXScale1FA3C0);
                BlitScaledBitmap((int16_t)recXY.iX, (int16_t)recXY.iY, iWidth, iHeight, pvSlotItem->pvBitmapEntry->wWidth, pvSlotItem->pvBitmapEntry->wHeight, 0, pvSlotItem->pvBitmapEntry->rgpiBitmapData);
            }

            if (pvSlotItem->iPlayerTotal > 1 && (recShowItemRequest1FA3C8.wShowItemModelRequest & (iItemIndex == iInventoryGridCursor1FA39C)) == 0)
            {
                PrintCenteredText((int)(recSlot.iX + 84.0), (int)(recSlot.iY + 10.2), 0, "%d", pvSlotItem->iPlayerTotal);
            }

            if (iItemIndex == iInventoryGridCursor1FA39C && recShowItemRequest1FA3C8.wShowItemModelRequest == 0)
            {
                if (pvInventoryGridRtx1FA3A8 != NULL && pvInventoryGridRtx1FA3A8->strText[0] != 0x9E)
                {
                    if (pvSaveGameText1A6DBF == NULL)
                    {
                        dwSourceCodeLineNumber = __LINE__;
                        strcpy(strSourceCodeFile, "mnuinv.c");
                        SysExit(116);
                    }

                    iLineCount = BreakTextLines(pvSaveGameText1A6DBF, pvInventoryGridRtx1FA3A8->strText, 13, 0);
                    iTextOffset = 0;
                    for (iLineIndex = 0; iLineIndex < iLineCount; iLineIndex++)
                    {
                        if (pvSaveGameText1A6DBF == NULL)
                        {
                            dwSourceCodeLineNumber = __LINE__;
                            strcpy(strSourceCodeFile, "mnuinv.c");
                            SysExit(116);
                        }

                        PrintCenteredText(recSlot.iX + (pvSlotItem->pvSelectedBitmapEntry->wWidth >> 1),
                                          (int)((recSlot.iY + 102 - (unsigned char)pvRedSelFont->bAscent - 10)
                                                + pvRedSelFont->wLineHeight * 0.9 * iLineIndex),
                                          0, "%s", pvSaveGameText1A6DBF + iTextOffset);
                        iTextOffset += (int)strlen(pvSaveGameText1A6DBF + iTextOffset) + 1;
                    }
                }
                else
                {
                    PrintCenteredText(recSlot.iX + 52, recSlot.iY + 102 - (unsigned char)pvRedSelFont->bAscent - 10,
                                      0, "INDEX %d", ppInventoryGridItem1FA390[iInventoryGridCursor1FA39C]->iSectionIndex);
                }
            }
        }

        recSlot.iX += 105;
        iColumn++;
        if (recSlot.iX >= 520)
        {
            recSlot.iX = 100;
            iColumn = 0;
            if (iRow >= iInventoryGridTopRow1FA3A0)
            {
                recSlot.iY += 102;
            }

            iRow++;
            if (iRow - iInventoryGridTopRow1FA3A0 >= 3)
            {
                if (4 * iInventoryGridTopRow1FA3A0 + 12 < iInventoryGridItemCount1FA394)
                {
                    pvArrowEntry = pvInventoryArrowBitmap1FA388->rgpChainEntries[1];
                    iHeight = (int)(pvArrowEntry->wHeight * fltInventoryGridYScale1FA3C4);
                    iWidth = (int)(pvArrowEntry->wWidth * fltInventoryGridXScale1FA3C0);
                    recXY.iY = (int)(fltInventoryGridYScale1FA3C4 * 419.0f);
                    recXY.iX = (int)(fltInventoryGridXScale1FA3C0 * 313.0f);
                    BlitScaledBitmap((int16_t)recXY.iX, (int16_t)recXY.iY, iWidth, iHeight, pvArrowEntry->wWidth, pvArrowEntry->wHeight, 0, pvArrowEntry->rgpiBitmapData);
                }

                return;
            }
        }
    }
}

// Address: 0x000B2DDD
void ClampInventoryGridTopRow()
{
    LOG_INCOMPLETE_FUNCTION()

    while (4 * iInventoryGridTopRow1FA3A0 > iInventoryGridCursor1FA39C)
    {
        iInventoryGridTopRow1FA3A0--;
    }

    while (4 * iInventoryGridTopRow1FA3A0 + 12 <= iInventoryGridCursor1FA39C)
    {
        iInventoryGridTopRow1FA3A0++;
    }
}

// Address: 0x000B2E25
void BuildInventoryGridArray()
{
    LOG_INCOMPLETE_FUNCTION()

    ItemRecord *pvItem;
    FamilyRecord *pvFamily;
    int iItemCount = 0;

    pvItem = pvItemChain1A41FD;
    while (pvItem != NULL)
    {
        if (pvItem->bHide == 0)
        {
            if (pvItem->iPlayerTotal != 0)
            {
                iItemCount++;
            }
        }

        pvItem = pvItem->pNext;
    }

    ppInventoryGridItem1FA390 = AllocateMemory(sizeof(ItemRecord *) * iItemCount);
    if (ppInventoryGridItem1FA390 == NULL)
    {
        Log("MENU.LOG", "Failed to alloc ITEM memory.");
    }

    memset(ppInventoryGridItem1FA390, 0, sizeof(ItemRecord *) * iItemCount);
    iInventoryGridItemCount1FA394 = 0;

    for (pvItem = pvItemChain1A41FD; pvItem != NULL; pvItem = pvItem->pNext)
    {
        if (pvItem->bHide == 0 && pvItem->iPlayerTotal != 0)
        {
            if (pvItem == pvActiveItem1A4211)
            {
                iInventoryGridCursor1FA39C = iInventoryGridItemCount1FA394;
            }

            ppInventoryGridItem1FA390[iInventoryGridItemCount1FA394] = pvItem;
            iInventoryGridItemCount1FA394++;
        }
    }

    pvFamily = pvPlayerObject->pvFamily;
    if (pvFamily->Flags.bPlayerSheathed == 1)
    {
        iInventoryGridItemCount1FA394 = 0;
    }

    if (iInventoryGridItemCount1FA394 == 0)
    {
        iInventoryGridCursor1FA39C = -1;
    }
}

// Address: 0x000B2F48
// Address: 0x000B2F48
intptr_t showitem(ObjectRecord *pvObject, int iSectionIndex, int bGridTarget, int iTargetX, int iTargetY)
{
    LOG_INCOMPLETE_FUNCTION()

    (void)pvObject;
    (void)bGridTarget;

    recShowItemRequest1FA3C8.wRequestFlag = 1;
    recShowItemRequest1FA3C8.iSectionIndex = iSectionIndex;
    recShowItemRequest1FA3C8.recTarget.iX = iTargetX;
    recShowItemRequest1FA3C8.recTarget.iY = iTargetY;

    return FALSE;
}

// Address: 0x000B2F92
// Address: 0x000B2F92
intptr_t showitemnortx(ObjectRecord *pvObject, int iSectionIndex, int iTargetX, int iTargetY)
{
    LOG_INCOMPLETE_FUNCTION()

    (void)pvObject;

    recShowItemRequest1FA3C8.wNoRtxLabel = 1;
    recShowItemRequest1FA3C8.wRequestFlag = 1;
    recShowItemRequest1FA3C8.iSectionIndex = iSectionIndex;
    recShowItemRequest1FA3C8.recTarget.iX = iTargetX;
    recShowItemRequest1FA3C8.recTarget.iY = iTargetY;

    return FALSE;
}

// Address: 0x000B2FE3
int ShowItemModel(int iFlags, int iSectionIndex, int bGridTarget, int iTargetX, int iTargetY)
{
    ItemRecord *pvItem;
    RtxEntry *pvRtx;
    AnimationRecord recAnimation;
    FloatPoint recSavedPosition;
    IntPoint recCameraIntPosition;
    IntPoint recCurrentAngle;
    IntPoint recTargetAngle;
    ResourceSubBlock *pvFrame;
    ObjectSizeRecord *pvSizeRecord;
    char *pvAnimationMemory;
    int bWaitKeyRelease;
    int iExitState;
    int iRtxIndex;
    int iRtxPromptCount;
    int iMaxRadius;
    int iSpanSize;
    int iSpanXMin;
    int iSpanYSize;
    int iSpanYMin;
    int iLowerZ;
    int iUpperZ;
    int iZoomXMin;
    int iZoomXMax;
    int iZoomYMin;
    int iZoomYMax;
    int iScreenHeight;
    int iScreenWidth;
    int iLineCount;
    int iTextOffset;
    int iLineIndex;
    int dwTextCountdown;
    float fltMoveStep;
    float fltZoom;
    float fltHeightScale;
    float fltWidthScale;

    LOG_INCOMPLETE_FUNCTION()

    bWaitKeyRelease = FALSE;
    iExitState = 0;
    iRtxIndex = 0;
    fltMoveStep = 0.1f;
    pvAnimationMemory = NULL;
    pvRtx = NULL;

    for (pvItem = pvItemChain1A41FD; pvItem != NULL && pvItem->iSectionIndex != iSectionIndex; pvItem = pvItem->pNext)
    {
        ;
    }

    if (pvItem == NULL)
    {
        return 0;
    }

    SaveFrameTimingState();
    iTextureGroup1A824C = 28;
    OpenItemInventoryModel(pvItem);
    BindTextures();

    switch (pvItem->iSectionIndex)
    {
    case 20:
    case 24:
    case 26:
        iRtxPromptCount = rgPotionCount1FA374[(pvItem->iSectionIndex - 20) / 2] + 1;
        iRtxIndex = 1;
    default:
        if (recShowItemRequest1FA3C8.wNoRtxLabel == 0)
        {
            pvRtx = GetRtxEntryWithSound(pvItem->iPackedDescription);
        }
        break;

    case 36:
        iRtxIndex = 0;
        sprintf(strLoadGamePrompt, "cibe");
        if (recShowItemRequest1FA3C8.wNoRtxLabel == 0)
        {
            pvRtx = GetRtxEntryWithSound((unsigned char)strLoadGamePrompt[0] | ((unsigned char)strLoadGamePrompt[1] << 8) | ((unsigned char)strLoadGamePrompt[2] << 16) | ((unsigned char)strLoadGamePrompt[3] << 24));
        }
        break;

    case 53:
        iRtxIndex = 2;
        sprintf(strLoadGamePrompt, "iij%d", iRtxIndex);
        if (recShowItemRequest1FA3C8.wNoRtxLabel == 0)
        {
            pvRtx = GetRtxEntryWithSound((unsigned char)strLoadGamePrompt[0] | ((unsigned char)strLoadGamePrompt[1] << 8) | ((unsigned char)strLoadGamePrompt[2] << 16) | ((unsigned char)strLoadGamePrompt[3] << 24));
        }
        break;

    case 55:
        iRtxIndex = 0;
        sprintf(strLoadGamePrompt, "cikj");
        if (recShowItemRequest1FA3C8.wNoRtxLabel == 0)
        {
            pvRtx = GetRtxEntryWithSound((unsigned char)strLoadGamePrompt[0] | ((unsigned char)strLoadGamePrompt[1] << 8) | ((unsigned char)strLoadGamePrompt[2] << 16) | ((unsigned char)strLoadGamePrompt[3] << 24));
        }
        break;
    }

    if (pvRtx != NULL)
    {
        dwTextCountdown = 2 * (int)strlen(pvRtx->strText);
    }

    memset(&recAnimation, 0, sizeof(AnimationRecord));
    InitAnimationRecord(&recAnimation);
    if (bGridTarget == FALSE)
    {
        pvShowItemCapture1FA38C = Capture3dfxScreen();
    }

    iZoomYMin = 0;
    iZoomXMin = 0;
    iScreenHeight = recScreenGeometry2006DC.iHeight;
    iScreenWidth = recScreenGeometry2006DC.iWidth;
    fltHeightScale = recScreenGeometry2006DC.iHeight / 640.0f;
    fltWidthScale = recScreenGeometry2006DC.iWidth / 480.0f;

    recCameraIntPosition.iX = (int)rec3dfxCameraPosition2CA268.recPosition.fltX;
    recCameraIntPosition.iY = (int)rec3dfxCameraPosition2CA268.recPosition.fltY;
    recCameraIntPosition.iZ = (int)rec3dfxCameraPosition2CA268.recPosition.fltZ;
    rec3dfxCameraPosition2CA268.recPosition.fltX = 0.0f;
    rec3dfxCameraPosition2CA268.recPosition.fltY = 0.0f;
    rec3dfxCameraPosition2CA268.recPosition.fltZ = 0.0f;
    recTargetAngle.iX = 0;
    recTargetAngle.iY = 0;
    recTargetAngle.iZ = 0;
    recCurrentAngle.iX = 0;
    recCurrentAngle.iY = 0;
    recCurrentAngle.iZ = 0;

    pvFrame = pvItem->pvInventoryObjectSubBlock;
    recAnimation.pvSubBlock = pvFrame;
    recAnimation.recPosition = rec3dfxCameraPosition2CA268.recPosition;

    pvSizeRecord = ScanObjectSize((struct FmanBuildRecord *)pvFrame);
    iMaxRadius = pvSizeRecord->recRadius.iX;
    if (pvSizeRecord->recRadius.iY > iMaxRadius)
    {
        iMaxRadius = pvSizeRecord->recRadius.iY;
    }
    if (pvSizeRecord->recRadius.iZ > iMaxRadius)
    {
        iMaxRadius = pvSizeRecord->recRadius.iZ;
    }
    recAnimation.recPosition.fltZ = (float)(pvSizeRecord->recRadius.iZ + 180) + recAnimation.recPosition.fltZ;
    iSpanSize = 2 * iMaxRadius;
    iSpanXMin = (int)recAnimation.recPosition.fltX;
    iSpanYSize = (int)(iScreenWidth / (float)iScreenHeight * iSpanSize);
    iSpanYMin = (int)recAnimation.recPosition.fltY;
    iLowerZ = pvSizeRecord->recRadius.iZ;
    iUpperZ = (int)(8 * iMaxRadius + recAnimation.recPosition.fltZ);
    fltZoom = 1.0f;

    if (bGridTarget != FALSE)
    {
        recShowItemTarget1FA3AC.iX = 388 * iTargetY - 582;
        recShowItemTarget1FA3AC.iY = 378 * iTargetX - 432;
        recShowItemTarget1FA3AC.iZ = (int)(1490.0f - recAnimation.recPosition.fltZ);
    }
    else
    {
        recShowItemTarget1FA3AC.iX = iTargetX;
        recShowItemTarget1FA3AC.iY = iTargetY;
        recShowItemTarget1FA3AC.iZ = 1490;
    }

    PushTextState(pvRedSelFont, 1, 0, strTextBuffer200CB8);
    iSystemDisableText = 0;
    flatsound(0, 61, 0, 0);

    while (TRUE)
    {
        PrepareFrameRate();
        ReadMovementKeys();
        ReadModifierKeys();
        while (dwShowItemTimerTick1FA3A4 == (int)Dos_GetTimerTick())
        {
            ;
        }
        dwShowItemTimerTick1FA3A4 = (int)Dos_GetTimerTick();

        rec3dfxCameraPosition2CA268.recPosition.fltX = (float)recCameraIntPosition.iX;
        rec3dfxCameraPosition2CA268.recPosition.fltY = (float)recCameraIntPosition.iY;
        rec3dfxCameraPosition2CA268.recPosition.fltZ = (float)recCameraIntPosition.iZ;
        BuildCameraMatrix(i3dfxCameraAngleX2C21EC, i3dfxCameraAngleY2CA274, i3dfxCameraAngleZ2CA264, rgflt3dfxCameraMatrix2C2208);
        DrawInventoryGridOverlay(bGridTarget);
        rec3dfxCameraPosition2CA268.recPosition.fltX = 0.0f;
        rec3dfxCameraPosition2CA268.recPosition.fltY = 0.0f;
        rec3dfxCameraPosition2CA268.recPosition.fltZ = 0.0f;
        BuildCameraMatrix(0, 0, 0, rgflt3dfxCameraMatrix2C2208);
        ClearRenderBuffer(3);
        ClearRenderCounters();

        if (recControlKeys1AF260.iLeft != 0 || recControlKeys1AF260.iRight != 0 || recControlKeys1AF260.iBackward != 0 || recControlKeys1AF260.iForward != 0
            || recControlKeys1AF260.iCommandKeyAState != 0 || recControlKeys1AF260.iCommandKeyBState != 0 || recControlKeys1AF260.iCommandKeyCState != 0
            || (recControlKeys1AF260.iCommandKeyDState != 0 && fltZoom == 0.0f))
        {
            if (recControlKeys1AF260.iCommandKeyAState != 0)
            {
                if (recControlKeys1AF260.iLeft != 0)
                {
                    recAnimation.recPosition.fltX = recAnimation.recPosition.fltX - fltMoveStep * 40.0f;
                }
                if (recControlKeys1AF260.iRight != 0)
                {
                    recAnimation.recPosition.fltX = fltMoveStep * 40.0f + recAnimation.recPosition.fltX;
                }
                if (recControlKeys1AF260.iBackward != 0)
                {
                    recAnimation.recPosition.fltY = recAnimation.recPosition.fltY - fltMoveStep * 40.0f;
                }
                if (recControlKeys1AF260.iForward != 0)
                {
                    recAnimation.recPosition.fltY = fltMoveStep * 40.0f + recAnimation.recPosition.fltY;
                }
            }
            else if (recControlKeys1AF260.iCommandKeyBState != 0)
            {
                if (recControlKeys1AF260.iBackward != 0)
                {
                    recAnimation.recPosition.fltZ = fltMoveStep * 80.0f + recAnimation.recPosition.fltZ;
                }
                if (recControlKeys1AF260.iForward != 0)
                {
                    recAnimation.recPosition.fltZ = recAnimation.recPosition.fltZ - fltMoveStep * 80.0f;
                }
                if (recControlKeys1AF260.iLeft != 0)
                {
                    recAnimation.recAngle.iZ -= 80;
                }
                if (recControlKeys1AF260.iRight != 0)
                {
                    recAnimation.recAngle.iZ += 80;
                }
            }
            else
            {
                if (recControlKeys1AF260.iLeft != 0)
                {
                    recAnimation.recAngle.iY += 80;
                }
                if (recControlKeys1AF260.iRight != 0)
                {
                    recAnimation.recAngle.iY -= 80;
                }
                if (recControlKeys1AF260.iBackward != 0)
                {
                    recAnimation.recAngle.iX -= 80;
                }
                if (recControlKeys1AF260.iForward != 0)
                {
                    recAnimation.recAngle.iX += 80;
                }
            }

            if ((float)iLowerZ > recAnimation.recPosition.fltZ)
            {
                recAnimation.recPosition.fltZ = (float)iLowerZ;
            }
            if ((float)iUpperZ < recAnimation.recPosition.fltZ)
            {
                recAnimation.recPosition.fltZ = (float)iUpperZ;
            }
            fltMoveStep = (float)((recAnimation.recPosition.fltZ - (float)iLowerZ) / (float)(iUpperZ - iLowerZ) + 0.1);
            iZoomXMin = (int)((float)iSpanXMin - (float)iSpanSize * fltMoveStep);
            iZoomXMax = (int)((float)iSpanSize * fltMoveStep + (float)iSpanXMin);
            iZoomYMin = (int)((float)iSpanYMin - (float)iSpanYSize * fltMoveStep);
            iZoomYMax = (int)((float)iSpanYSize * fltMoveStep + (float)iSpanYMin);
            if ((float)iZoomXMin > recAnimation.recPosition.fltX)
            {
                recAnimation.recPosition.fltX = (float)iZoomXMin;
            }
            if ((float)iZoomXMax < recAnimation.recPosition.fltX)
            {
                recAnimation.recPosition.fltX = (float)iZoomXMax;
            }
            if ((float)iZoomYMin > recAnimation.recPosition.fltY)
            {
                recAnimation.recPosition.fltY = (float)iZoomYMin;
            }
            if ((float)iZoomYMax < recAnimation.recPosition.fltY)
            {
                recAnimation.recPosition.fltY = (float)iZoomYMax;
            }
        }

        recAnimation.recAngle.iX &= 0x7FF;
        recAnimation.recAngle.iY &= 0x7FF;
        recAnimation.recAngle.iZ &= 0x7FF;
        SetIdentityMatrix(recAnimation.rgfltMatrix2C);
        RotateMatrixY(recAnimation.rgfltMatrix2C, recAnimation.recAngle.iY);
        RotateMatrixX(recAnimation.rgfltMatrix2C, recAnimation.recAngle.iX);
        RotateMatrixZ(recAnimation.rgfltMatrix2C, recAnimation.recAngle.iZ);

        recEffectDrawLight2009F8.recPosition.iX = 0;
        recEffectDrawLight2009F8.recPosition.iY = 42768;
        recEffectDrawLight2009F8.recPosition.iZ = 0xFFFF;
        recEffectDrawLight2009F8.recColor.wRed = 180;
        recEffectDrawLight2009F8.recColor.wGreen = 180;
        recEffectDrawLight2009F8.recColor.wBlue = 180;
        recEffectDrawLight2009F8.wRadius = 6400;
        PushLightRecord(&recEffectDrawLight2009F8, 1);
        recEffectDrawLight2009F8.recPosition.iX = 0;
        recEffectDrawLight2009F8.recPosition.iY = -256;
        recEffectDrawLight2009F8.recPosition.iZ = -200;
        recEffectDrawLight2009F8.recColor.wRed = 255;
        recEffectDrawLight2009F8.recColor.wGreen = 255;
        recEffectDrawLight2009F8.recColor.wBlue = 255;
        recEffectDrawLight2009F8.wRadius = 6400;
        PushLightRecord(&recEffectDrawLight2009F8, 0);
        recEffectDrawLight2009F8.recColor.wRed = 255;
        recEffectDrawLight2009F8.recColor.wGreen = 255;
        recEffectDrawLight2009F8.recColor.wBlue = 255;
        recEffectDrawLight2009F8.recPosition.iY = 256;
        PushLightRecord(&recEffectDrawLight2009F8, 0);

        if (fltZoom != 0.0f)
        {
            recSavedPosition = recAnimation.recPosition;
            recAnimation.recPosition.fltX = recAnimation.recPosition.fltX + (float)recShowItemTarget1FA3AC.iX * fltZoom;
            recAnimation.recPosition.fltY = recAnimation.recPosition.fltY + (float)recShowItemTarget1FA3AC.iY * fltZoom;
            recAnimation.recPosition.fltZ = recAnimation.recPosition.fltZ + (float)recShowItemTarget1FA3AC.iZ * fltZoom;
            DrawAnimationFrame(&recAnimation, 0);
            recAnimation.recPosition = recSavedPosition;

            if (iExitState != 0)
            {
                fltZoom = (float)((double)fltZoom + 0.15);
                if (fltZoom > 1.0f)
                {
                    break;
                }
            }
            else
            {
                fltZoom = (float)(fltZoom + (-0.15));
                if (fltZoom < 0.0f)
                {
                    fltZoom = 0.0f;
                }
            }

            recAnimation.recAngle.iX = (int)((1.0 - fltZoom) * recCurrentAngle.iX + recTargetAngle.iX) & 0x7FF;
            recAnimation.recAngle.iY = (int)((1.0 - fltZoom) * recCurrentAngle.iY + recTargetAngle.iY) & 0x7FF;
            recAnimation.recAngle.iZ = (int)((1.0 - fltZoom) * recCurrentAngle.iZ + recTargetAngle.iZ) & 0x7FF;
        }
        else
        {
            DrawAnimationFrame(&recAnimation, 0);
        }

        BindTextures();
        if (FlushRenderBuffer(2) != 0)
        {
            FlushRenderBuffer(2);
        }

        if (pvRtx != NULL && pvRtx->wSoundHandle != -1)
        {
            UpdateRtxEntry87271(pvRtx);
            if (pvRtx->wSoundHandle == -1)
            {
                switch (pvItem->iSectionIndex)
                {
                case 20:
                case 24:
                case 26:
                    if (iRtxIndex == 1)
                    {
                        sprintf(strLoadGamePrompt, "cip%d", iRtxPromptCount);
                        pvRtx = GetRtxEntryWithSound((unsigned char)strLoadGamePrompt[0] | ((unsigned char)strLoadGamePrompt[1] << 8) | ((unsigned char)strLoadGamePrompt[2] << 16) | ((unsigned char)strLoadGamePrompt[3] << 24));
                    }
                    else
                    {
                        pvRtx = NULL;
                    }
                    iRtxIndex--;
                    break;

                case 36:
                    iRtxIndex++;
                    if (iRtxIndex > 1)
                    {
                        pvRtx = NULL;
                    }
                    else
                    {
                        sprintf(strLoadGamePrompt, "cibl");
                        pvRtx = GetRtxEntryWithSound((unsigned char)strLoadGamePrompt[0] | ((unsigned char)strLoadGamePrompt[1] << 8) | ((unsigned char)strLoadGamePrompt[2] << 16) | ((unsigned char)strLoadGamePrompt[3] << 24));
                    }
                    break;

                case 53:
                    iRtxIndex++;
                    if (iRtxIndex > 8)
                    {
                        pvRtx = NULL;
                    }
                    else
                    {
                        sprintf(strLoadGamePrompt, "iij%d", iRtxIndex);
                        pvRtx = GetRtxEntryWithSound((unsigned char)strLoadGamePrompt[0] | ((unsigned char)strLoadGamePrompt[1] << 8) | ((unsigned char)strLoadGamePrompt[2] << 16) | ((unsigned char)strLoadGamePrompt[3] << 24));
                    }
                    break;

                case 55:
                    iRtxIndex++;
                    if (iRtxIndex > 11)
                    {
                        pvRtx = NULL;
                    }
                    else
                    {
                        sprintf(strLoadGamePrompt, "ny%02d", iRtxIndex);
                        pvRtx = GetRtxEntryWithSound((unsigned char)strLoadGamePrompt[0] | ((unsigned char)strLoadGamePrompt[1] << 8) | ((unsigned char)strLoadGamePrompt[2] << 16) | ((unsigned char)strLoadGamePrompt[3] << 24));
                    }
                    break;

                default:
                    pvRtx = NULL;
                    break;
                }
            }
        }
        else if (pvRtx != NULL)
        {
            if (iSystemSound == 0 && --dwTextCountdown == 0)
            {
                switch (pvItem->iSectionIndex)
                {
                case 20:
                case 24:
                case 26:
                    if (iRtxIndex == 1)
                    {
                        sprintf(strLoadGamePrompt, "cip%d", iRtxPromptCount);
                        pvRtx = GetRtxEntryWithSound((unsigned char)strLoadGamePrompt[0] | ((unsigned char)strLoadGamePrompt[1] << 8) | ((unsigned char)strLoadGamePrompt[2] << 16) | ((unsigned char)strLoadGamePrompt[3] << 24));
                        dwTextCountdown = 2 * (int)strlen(pvRtx->strText);
                    }
                    else
                    {
                        pvRtx = NULL;
                    }
                    iRtxIndex--;
                    break;

                case 36:
                    iRtxIndex++;
                    if (iRtxIndex > 1)
                    {
                        pvRtx = NULL;
                    }
                    else
                    {
                        sprintf(strLoadGamePrompt, "cibl");
                        pvRtx = GetRtxEntryWithSound((unsigned char)strLoadGamePrompt[0] | ((unsigned char)strLoadGamePrompt[1] << 8) | ((unsigned char)strLoadGamePrompt[2] << 16) | ((unsigned char)strLoadGamePrompt[3] << 24));
                        dwTextCountdown = 2 * (int)strlen(pvRtx->strText);
                    }
                    break;

                case 53:
                    iRtxIndex++;
                    if (iRtxIndex > 8)
                    {
                        pvRtx = NULL;
                    }
                    else
                    {
                        sprintf(strLoadGamePrompt, "iij%d", iRtxIndex);
                        pvRtx = GetRtxEntryWithSound((unsigned char)strLoadGamePrompt[0] | ((unsigned char)strLoadGamePrompt[1] << 8) | ((unsigned char)strLoadGamePrompt[2] << 16) | ((unsigned char)strLoadGamePrompt[3] << 24));
                        dwTextCountdown = 2 * (int)strlen(pvRtx->strText);
                    }
                    break;

                case 55:
                    iRtxIndex++;
                    if (iRtxIndex > 11)
                    {
                        pvRtx = NULL;
                    }
                    else
                    {
                        sprintf(strLoadGamePrompt, "ny%02d", iRtxIndex);
                        pvRtx = GetRtxEntryWithSound((unsigned char)strLoadGamePrompt[0] | ((unsigned char)strLoadGamePrompt[1] << 8) | ((unsigned char)strLoadGamePrompt[2] << 16) | ((unsigned char)strLoadGamePrompt[3] << 24));
                        dwTextCountdown = 2 * (int)strlen(pvRtx->strText);
                    }
                    break;

                default:
                    pvRtx = NULL;
                    break;
                }
            }
        }

        if (pvRtx != NULL && pvRtx->strText[0] != 0x9E && (dwDialogFlags >> 16) != 0)
        {
            if (pvSaveGameText1A6DBF == NULL)
            {
                dwSourceCodeLineNumber = __LINE__;
                strcpy(strSourceCodeFile, "mnuinv.c");
                SysExit(116);
            }

            iLineCount = BreakTextLines(pvSaveGameText1A6DBF, pvRtx->strText, 30, 0);
            iTextOffset = 0;
            for (iLineIndex = 0; iLineIndex < iLineCount; iLineIndex++)
            {
                if (pvSaveGameText1A6DBF == NULL)
                {
                    dwSourceCodeLineNumber = __LINE__;
                    strcpy(strSourceCodeFile, "mnuinv.c");
                    SysExit(116);
                }

                PrintCenteredText(320, (int)(pvRedSelFont->wLineHeight * 0.9 * iLineIndex + 10.0), 0, "%s", pvSaveGameText1A6DBF + iTextOffset);
                iTextOffset += (int)strlen(pvSaveGameText1A6DBF + iTextOffset) + 1;
            }
        }

        if (iDebugFinalVersion == 0 && recKeyboardData2055C0.rgKeyState[41] != 0)
        {
            while (recKeyboardData2055C0.rgKeyState[41] != 0)
            {
#if defined(PORTED)
                    Keyboard_Pump();
                    delay(1);
#endif
                ;
            }
            SaveScreenShot();
        }

        RefreshVideo(1);

        if ((recControlKeys1AF260.iCommandKeyCState != 0 || recControlKeys1AF260.iCommandKeyDState != 0 || recKeyboardData2055C0.rgKeyState[28] != 0 || recKeyboardData2055C0.rgKeyState[1] != 0) && iExitState == 0)
        {
            if (bGridTarget != FALSE)
            {
                recShowItemTarget1FA3AC.iX = (int)((float)(388 * iTargetY - 582) - recAnimation.recPosition.fltX);
                recShowItemTarget1FA3AC.iY = (int)((float)(378 * iTargetX - 432) - recAnimation.recPosition.fltY);
                recShowItemTarget1FA3AC.iZ = (int)(1490.0f - recAnimation.recPosition.fltZ);
            }
            else
            {
                recShowItemTarget1FA3AC.iX = (int)((float)iTargetY - recAnimation.recPosition.fltX);
                recShowItemTarget1FA3AC.iY = (int)((float)iTargetX - recAnimation.recPosition.fltY);
                recShowItemTarget1FA3AC.iZ = (int)(1490.0f - recAnimation.recPosition.fltZ);
            }

            if (bWaitKeyRelease != FALSE)
            {
                iExitState = 1;
                fltZoom = (float)((double)fltZoom + 0.15);
                recCurrentAngle = recAnimation.recAngle;
                if (recCurrentAngle.iX > 1024)
                {
                    recCurrentAngle.iX -= 2048;
                }
                if (recCurrentAngle.iY > 1024)
                {
                    recCurrentAngle.iY -= 2048;
                }
                if (recCurrentAngle.iZ > 1024)
                {
                    recCurrentAngle.iZ -= 2048;
                }
                recAnimation.recAngle.iX = (int)((1.0 - fltZoom) * recCurrentAngle.iX + recTargetAngle.iX) & 0x7FF;
                recAnimation.recAngle.iY = (int)((1.0 - fltZoom) * recCurrentAngle.iY + recTargetAngle.iY) & 0x7FF;
                recAnimation.recAngle.iZ = (int)((1.0 - fltZoom) * recCurrentAngle.iZ + recTargetAngle.iZ) & 0x7FF;

                if (recControlKeys1AF260.iCommandKeyDState != 0 || recKeyboardData2055C0.rgKeyState[28] != 0)
                {
                    iExitState++;
                }

                if (pvRtx != NULL && pvRtx->wSoundHandle != -1)
                {
                    StopSoundHandle(pvRtx->wSoundHandle);
                    pvRtx->wSoundHandle = -1;
                }
                flatsound(0, 60, 0, 0);
            }
        }
        else
        {
            bWaitKeyRelease = TRUE;
        }
    }

    recShowItemRequest1FA3C8.wNoRtxLabel = 0;
    while (recControlKeys1AF260.iCommandKeyCState != 0)
    {
#if defined(PORTED)
            Keyboard_Pump();
            delay(1);
#endif
        ReadModifierKeys();
    }
    while (recControlKeys1AF260.iCommandKeyDState != 0)
    {
#if defined(PORTED)
            Keyboard_Pump();
            delay(1);
#endif
        ReadModifierKeys();
    }
    while (recKeyboardData2055C0.rgKeyState[28] != 0)
    {
#if defined(PORTED)
            Keyboard_Pump();
            delay(1);
#endif
        ;
    }
    while (recKeyboardData2055C0.rgKeyState[1] != 0)
    {
#if defined(PORTED)
            Keyboard_Pump();
            delay(1);
#endif
        ;
    }

    rec3dfxCameraPosition2CA268.recPosition.fltX = (float)recCameraIntPosition.iX;
    rec3dfxCameraPosition2CA268.recPosition.fltY = (float)recCameraIntPosition.iY;
    rec3dfxCameraPosition2CA268.recPosition.fltZ = (float)recCameraIntPosition.iZ;
    BuildCameraMatrix(i3dfxCameraAngleX2C21EC, i3dfxCameraAngleY2CA274, i3dfxCameraAngleZ2CA264, rgflt3dfxCameraMatrix2C2208);

    CloseItemInventoryModel(pvItem);
    iTextureGroup1A824C = 31;
    ClearTextureGroup(28);
    BindTextures();
    if (bGridTarget == FALSE)
    {
        Restore3dfxScreen(pvShowItemCapture1FA38C, 1);
    }
    if (pvAnimationMemory != NULL)
    {
        FreeMemory(pvAnimationMemory);
    }
    RestoreFrameTimingState();

    return iExitState - 1;
}

// Address: 0x000B4501
// Address: 0x000B4501
intptr_t setpotion(ObjectRecord *pvObject, int iPotionIndex, int iCount)
{
    LOG_INCOMPLETE_FUNCTION()

    (void)pvObject;

    rgPotionCount1FA374[iPotionIndex] = iCount;

    return TRUE;
}

// Address: 0x000B4536
// Address: 0x000B4536
intptr_t getpotion(ObjectRecord *pvObject, int iPotionIndex)
{
    LOG_INCOMPLETE_FUNCTION()

    (void)pvObject;

    return rgPotionCount1FA374[iPotionIndex];
}

