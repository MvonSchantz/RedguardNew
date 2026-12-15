
#include "redguard.h"
#include "dialog.h"
#include "combat.h"
#include "object.h"

#include "mnumain.h"

#include "andyvid.h"
#include "rtx.h"

#include "gentask.h"
#include "map.h"

#include "control.h"
#include "speed.h"
#include "main.h"

#include "task.h"

#include "animate.h"

#include "log.h"

// Address: 0x0007770E
// Address: 0x0007770E
int16_t GetDialogWeaponDrawnFlag(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    CombatRecord *pvCombat = pvObject->pvCombat;

    if (pvCombat == NULL)
    {
        return 0;
    }

    return (pvCombat->bDialogFlags & DIALOG_STATE_FLAG_WEAPON_DRAWN) >> 2;
}

// Address: 0x0007775A
void SetDialogWeaponDrawnFlag(ObjectRecord *pvObject, char bValue)
{
    LOG_INCOMPLETE_FUNCTION()

    CombatRecord *pvCombat = pvObject->pvCombat;

    pvCombat->bDialogFlags &= (unsigned char)~DIALOG_STATE_FLAG_WEAPON_DRAWN;
    pvCombat->bDialogFlags |= (unsigned char)((bValue & 1) << 2);
}


// Address: 0x001A6209
short bDialogOpenFlag1A6209;

// Address: 0x001A620B
short bMenuOpenFlag1A620B;

// Address: 0x001A620D
short bMenuTextDrawnFlag1A620D;

// Address: 0x001A620F
int iUnknown1A620F;

// Address: 0x001A6213
int bMenuRunKeyFlag1A6213;

// Address: 0x0009AE57
// Address: 0x0009AE57
void dialogbegin()
{
    LOG_INCOMPLETE_FUNCTION()

    strMenuSelectionText[0] = '\0';
    bDialogOpenFlag1A6209 = TRUE;
}

// Address: 0x0009AE81
// Address: 0x0009AE81
void dialogend()
{
    LOG_INCOMPLETE_FUNCTION()

    bDialogOpenFlag1A6209 = FALSE;
}

// Address: 0x0009AEA4
int16_t IsDialogOpen9AEA4()
{
    LOG_INCOMPLETE_FUNCTION()

    return bDialogOpenFlag1A6209;
}

// Address: 0x0009AF2D
int16_t IsMenuOpen9AF2D()
{
    LOG_INCOMPLETE_FUNCTION()

    return bMenuOpenFlag1A620B;
}

// Address: 0x0009AEF1
// Address: 0x0009AEF1
void menubegin()
{
    LOG_INCOMPLETE_FUNCTION()

    bMenuOpenFlag1A620B = TRUE;
}

// Address: 0x0009AF0F
// Address: 0x0009AF0F
void menuend()
{
    LOG_INCOMPLETE_FUNCTION()

    bMenuOpenFlag1A620B = FALSE;
}

// Address: 0x0009AF50
// Address: 0x0009AF50
void DrawMenuText9AF50()
{
    LOG_INCOMPLETE_FUNCTION()

    MenuItem *pvItem;
    int iItemIndex;

    if (bMenuTextDrawnFlag1A620D == 0)
    {
        bMenuTextDrawnFlag1A620D = 1;
    }

    if (recMenuItemList1F65E8.iCount < 0)
    {
        return;
    }

    for (iItemIndex = 0; iItemIndex < recMenuItemList1F65E8.iCount; iItemIndex++)
    {
        pvItem = &recMenuItemList1F65E8.pvItems[iItemIndex];

        if (iItemIndex == iMenuSelection)
        {
            PushTextState(pvMenuSelectFont, iTextColorIndex1A5B3C, 0, strTextBuffer200CB8);
            PrintFormattedText(recMenuStart1F65FC.recPosition.iX,
                recMenuStart1F65FC.recPosition.iY + iItemIndex * pvMenuSelectFont->wLineHeight,
                pvItem->strText);
            strcpy(strMenuSelectionText, pvItem->strText);
            PopTextState();
        }
        else
        {
            if (pvItem->bInUse == 1)
            {
                PushTextState(pvMenuUsedFont, iTextColorIndex1A5B3C, 0, strTextBuffer200CB8);
                PrintFormattedText(recMenuStart1F65FC.recPosition.iX,
                    recMenuStart1F65FC.recPosition.iY + iItemIndex * pvMenuUsedFont->wLineHeight,
                    pvItem->strText);
            }
            else
            {
                PushTextState(pvMenuFont, iTextColorIndex1A5B3C, 0, strTextBuffer200CB8);
                PrintFormattedText(recMenuStart1F65FC.recPosition.iX,
                    recMenuStart1F65FC.recPosition.iY + iItemIndex * pvMenuFont->wLineHeight,
                    pvItem->strText);
            }

            PopTextState();
        }
    }
}

// Address: 0x0009BFA2
// Address: 0x0009BFA2
void RunDialogLines9BFA2()
{
    LOG_INCOMPLETE_FUNCTION()

    int iLine;
    int iCommandKeyAState = recControlKeys1AF260.iCommandKeyAState;

    if (iCommandKeyAState != 0)
    {
        if (bCommandKeyAKeyDown1F65F0 == FALSE)
        {
            bCommandKeyAKeyDown1F65F0 = TRUE;
            if (GetPlayerLockoutFlag() == 1)
            {
                for (iLine = 0; iLine < iDialogMaxLines; iLine++)
                {
                    if (GetSoundStatus(pvDialogLines[iLine].wSoundHandle) == 4)
                    {
                        StopSoundHandle(pvDialogLines[iLine].wSoundHandle);
                    }

                    ClearDialogLine(iLine);
                }

                return;
            }
        }
    }
    else
    {
        bCommandKeyAKeyDown1F65F0 = FALSE;
    }

    for (iLine = 0; iLine < iDialogMaxLines; iLine++)
    {
        if (pvDialogLines[iLine].bInUse == 1)
        {
            if (pvDialogLines[iLine].pvSpeaker != NULL)
            {
                SetAttribute(pvDialogLines[iLine].pvSpeaker, 117, TRUE);
            }

            pvDialogLines[iLine].iWidth -= 21 * recFrameRateState1A461C.iFrameStep;

            if ((uint16_t)dwDialogFlags == 1)
            {
                if (pvDialogLines[iLine].wSoundHandle != -1)
                {
                    if (GetSoundStatus(pvDialogLines[iLine].wSoundHandle) == 4)
                    {
                        SetSampleVolume(pvDialogLines[iLine].wSoundHandle,
                            GetSoundVolume(GetMapPositionBlock(pvDialogLines[iLine].pvSpeaker), 0));
                        DrawDialogLineText9BE56(iLine);
                        return;
                    }

                    ClearDialogLine(iLine);
                    return;
                }
            }
            else
            {
                if (pvDialogLines[iLine].iWidth > 0)
                {
                    DrawDialogLineText9BE56(iLine);
                    return;
                }

                ClearDialogLine(iLine);
            }
        }
    }

    return;
}

// Address: 0x0009AEC7
void DialogueSystem9AEC7()
{
    LOG_INCOMPLETE_FUNCTION()

    if (IsMenuOpen9AF2D() == 1)
    {
        DrawMenuText9AF50();
    }

    RunDialogLines9BFA2();
}


// Address: 0x0009AC00
// Address: 0x0009AC00
void ApplyRunJumpMarkers(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    pvObject->bUnknown1BE += (unsigned char)recFrameRateState1A461C.iFrameStep;
    if (pvObject->bUnknown1BE > 0x24)
    {
        pvObject->iAction |= pvObject->iActionFlag;
        pvObject->iActionFlag = 0;
        pvObject->bUnknown1BE = 0;
    }

#if defined(_DEBUG)
    static int iDiagnosticMeasureNullRecordReported = 0;

    if (pvObject->pvAiAnimation == NULL && iDiagnosticMeasureNullRecordReported == 0)
    {
        iDiagnosticMeasureNullRecordReported = 1;
        Log("STARTUP.LOG", "DIAG measure animation record of object %p name %s is null, jump state %d, 3D art object %d, family %p",
            pvObject, pvObject->pvNameBlock != NULL ? pvObject->pvNameBlock : "(none)",
            pvObject->bJumpState, pvObject->b3DArtObject, pvObject->pvFamily);
    }
#endif

#if defined(PORTED)
    int iMeasureAnimationGroup = pvObject->pvAiAnimation != NULL ? pvObject->pvAiAnimation->iCurrentAnimation : 0;

    if (pvObject->bJumpState != 0
        || (iMeasureAnimationGroup != ANIM_RUN && iMeasureAnimationGroup != ANIM_RUN_TORCH))
    {
        pvObject->iActionFlag &= ~3;
        pvObject->iAction &= ~3;
    }
#else
    if (pvObject->bJumpState != 0
        || (pvObject->pvAiAnimation->iCurrentAnimation != ANIM_RUN
            && pvObject->pvAiAnimation->iCurrentAnimation != ANIM_RUN_TORCH))
    {
        pvObject->iActionFlag &= ~3;
        pvObject->iAction &= ~3;
    }
#endif

    if ((pvObject->iAction & 1) != 0)
    {
        pvObject->iActionFlag &= ~3;
        pvObject->iAction &= ~3;
        StartJumpAnimation69D6E(pvObject, 8);
    }

    if ((pvObject->iAction & 2) != 0)
    {
        pvObject->iActionFlag &= ~3;
        pvObject->iAction &= ~3;
        StartJumpAnimation69D6E(pvObject, 9);
    }
}

// Address: 0x0009ACF8
// Address: 0x0009ACF8
void resetaction(ObjectRecord *pvObject, int iActionMask)
{
    LOG_INCOMPLETE_FUNCTION()

    pvObject->iActionFlag &= ~iActionMask;
    pvObject->iAction &= ~iActionMask;
}

// Address: 0x0009AD35
void ResetAllAction(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    pvObject->iActionFlag = 0;
    pvObject->iAction = pvObject->iActionFlag;
}

