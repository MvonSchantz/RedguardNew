
#include "redguard.h"
#include "debug.h"

#include "3dfx.h"
#include "3dlib.h"
#include "3dobjman.h"
#include "andyvid.h"

#include "animate.h"
#include "camera.h"
#include "candle.h"
#include "collide.h"
#include "combat.h"
#include "compass.h"
#include "console.h"
#include "control.h"
#include "disk.h"
#include "fileio.h"
#include "flags.h"
#include "fxtex.h"
#include "gentask.h"
#include "heapman.h"
#include "ini.h"
#include "item.h"
#include "keyboard.h"
#include "log.h"
#include "logbook.h"
#include "main.h"
#include "map.h"
#include "memory.h"
#include "mnuinv.h"
#include "mnumain.h"
#include "mouse.h"
#include "mprintf.h"
#include "node.h"
#include "parse.h"
#include "physics.h"
#include "player.h"
#include "rai.h"
#include "rope.h"
#include "rtx.h"
#include "savegame.h"
#include "session.h"
#include "sky.h"
#include "smacker.h"
#include "speed.h"
#include "system.h"
#include "task.h"
#include "transfer.h"
#include "usermark.h"
#include "vector.h"
#include "world.h"
#include "xngine.h"
#include "WatcomEmulation.h"
#include "windows.h"
#include "io.h"
#include "sys/stat.h"
#include "direct.h"

// Address: 0x001A424C
AnimationRecord *pvCursorSegmentRecord1A424C;

// Address: 0x001A4250
ObjectRecord *pvCursorObjectRecord1A4250;

// Address: 0x001A4254
char *strCursorScriptName1A4254;

// Address: 0x001A4258
RopeRecord *pvCursorRopeRecord1A4258;

// Address: 0x0005DD9F
// Address: 0x0005DD9F
ObjectRecord *SelectMapObjectByMouse()
{
    LOG_INCOMPLETE_FUNCTION()

    int iSceneChanged = perhaps_iXngineSceneChanged1A36B2;
    int iTextColor;

    iTextColor = FindTextColor(0, 0, 0);
    PushTextState(pvTextFont1A2DCD, iTextColor, FALSE, NULL);
    iSystemDisableText = 0;
    OpenMousePointerBitmaps();

    while (TRUE)
    {
        nop_B9F2F();
        PrepareFrameRate();
        ReadMousePosition();
        perhaps_iXngineSceneChanged1A36B2 = iSceneChanged;
        ProcessScene();
        RenderScene();
        pvCursorObjectRecord1A4250 = FindMapObjectUnderScreenPosition(iMouseX, iMouseY);
        if (bMouseLeftReleaseEdge1A3288 != 0)
        {
            if (pvCursorObjectRecord1A4250 != NULL)
            {
                break;
            }
        }
        DrawMouseCursor();
        DrawCursorObjectPanel();
        if (bKeyboardDataFlag1A79AB != 0)
        {
            break;
        }
        if (dwSkyMode1A6E8E == 1)
        {
            RefreshVideo(1);
            RenderSky(256, 256);
        }
        else
        {
            RefreshVideo(1);
        }
    }

    ReleaseMousePointerBitmapTable();
    PopTextState();
    bKeyboardDataFlag1A79AB = 0;
    perhaps_iXngineSceneChanged1A36B2 = iSceneChanged;
    return pvCursorObjectRecord1A4250;
}

// Address: 0x0005DEA8
// Address: 0x0005DEA8
int KillMapObjectsByMouse()
{
    LOG_INCOMPLETE_FUNCTION()

    int iSceneChanged = perhaps_iXngineSceneChanged1A36B2;
    int iTextColor;
    int iKilledCount = 0;

    iTextColor = FindTextColor(0, 0, 0);
    PushTextState(pvTextFont1A2DCD, iTextColor, FALSE, NULL);
    iSystemDisableText = 0;
    OpenMousePointerBitmaps();

    while (TRUE)
    {
        nop_B9F2F();
        PrepareFrameRate();
        ReadMousePosition();
        perhaps_iXngineSceneChanged1A36B2 = iSceneChanged;
        ProcessScene();
        RenderScene();
        pvCursorObjectRecord1A4250 = FindMapObjectUnderScreenPosition(iMouseX, iMouseY);
        if (bMouseLeftReleaseEdge1A3288 != 0 && pvCursorObjectRecord1A4250 != NULL)
        {
            RunObjectDeath(pvCursorObjectRecord1A4250, 0);
            pvCursorObjectRecord1A4250->pv3DArtFrame = NULL;
            pvCursorObjectRecord1A4250->wCharacterAnimationHandle = -1;
            iKilledCount++;
        }
        DrawMouseCursor();
        DrawCursorObjectPanel();
        if (bKeyboardDataFlag1A79AB != 0)
        {
            break;
        }
        if (dwSkyMode1A6E8E == 1)
        {
            RefreshVideo(1);
            RenderSky(256, 256);
        }
        else
        {
            RefreshVideo(1);
        }
    }

    ReleaseMousePointerBitmapTable();
    PopTextState();
    bKeyboardDataFlag1A79AB = 0;
    perhaps_iXngineSceneChanged1A36B2 = iSceneChanged;
    return iKilledCount;
}

// Address: 0x0005DFE3
// Address: 0x0005DFE3
RopeRecord *SelectRopeByMouse()
{
    LOG_INCOMPLETE_FUNCTION()

    int iSceneChanged = perhaps_iXngineSceneChanged1A36B2;
    int iTextColor;

    iTextColor = FindTextColor(0, 0, 0);
    PushTextState(pvTextFont1A2DCD, iTextColor, FALSE, NULL);
    iSystemDisableText = 0;
    OpenMousePointerBitmaps();

    while (TRUE)
    {
        nop_B9F2F();
        PrepareFrameRate();
        ReadMousePosition();
        perhaps_iXngineSceneChanged1A36B2 = iSceneChanged;
        ProcessScene();
        RenderScene();
        pvCursorRopeRecord1A4258 = FindRopeUnderScreenPosition(iMouseX, iMouseY);
        if (bMouseLeftReleaseEdge1A3288 != 0)
        {
            if (pvCursorRopeRecord1A4258 != NULL)
            {
                break;
            }
        }
        DrawMouseCursor();
        DrawCursorRopePanel();
        if (bKeyboardDataFlag1A79AB != 0)
        {
            break;
        }
        if (dwSkyMode1A6E8E == 1)
        {
            RefreshVideo(1);
            RenderSky(256, 256);
        }
        else
        {
            RefreshVideo(1);
        }
    }

    ReleaseMousePointerBitmapTable();
    PopTextState();
    bKeyboardDataFlag1A79AB = 0;
    perhaps_iXngineSceneChanged1A36B2 = iSceneChanged;
    return pvCursorRopeRecord1A4258;
}

// Address: 0x0005E0EC
// Address: 0x0005E0EC
void RunScenePickLoop()
{
    LOG_INCOMPLETE_FUNCTION()

    int iSceneChanged = perhaps_iXngineSceneChanged1A36B2;
    int iTextColor;
    char *strArtPath;

    iTextColor = FindTextColor(0, 0, 0);
    PushTextState(pvTextFont1A2DCD, iTextColor, FALSE, NULL);
    iSystemDisableText = 0;
    OpenMousePointerBitmaps();
    BindTextures();

    while (TRUE)
    {
        nop_B9F2F();
        PrepareFrameRate();
        ReadMousePosition();
        perhaps_iXngineSceneChanged1A36B2 = iSceneChanged;
        ProcessScene();
        RenderScene();
        strArtPath = FindObjectArtPathUnderScreenPosition(iMouseX, iMouseY);
        if (bMouseLeftReleaseEdge1A3288 != 0)
        {
            break;
        }
        DrawMouseCursor();
        DrawResourceObjectPanel(strArtPath);
        if (bKeyboardDataFlag1A79AB != 0 || bMouseRightReleaseEdge1A328C != 0)
        {
            pvCursorSegmentRecord1A424C = NULL;
            break;
        }
        if (dwSkyMode1A6E8E == 1)
        {
            RefreshVideo(1);
            RenderSky(256, 256);
        }
        else
        {
            RefreshVideo(1);
        }
    }

    ReleaseMousePointerBitmapTable();
    PopTextState();
    bKeyboardDataFlag1A79AB = 0;
    perhaps_iXngineSceneChanged1A36B2 = iSceneChanged;
}

// Address: 0x0005E1F8
// Address: 0x0005E1F8
void DrawCursorObjectPanel()
{
    LOG_INCOMPLETE_FUNCTION()

    IntPointXY recPanelPosition;
    recPanelPosition.iX = iMouseX + 16;
    recPanelPosition.iY = iMouseY + 16;
    char *strFileName;

    if (recPanelPosition.iX + 80 > recScreenGeometry2006DC.iHeight)
    {
        recPanelPosition.iX = recScreenGeometry2006DC.iHeight - 64;
    }
    if (recPanelPosition.iY + 32 > recScreenGeometry2006DC.iWidth)
    {
        recPanelPosition.iY = recScreenGeometry2006DC.iWidth - 16;
    }

    DrawColorIndexRectangleFrame(recPanelPosition.iX, recPanelPosition.iY, 80, 16, rgbTextColorIndex1B9C24[14]);
    DrawColorIndexFilledPanel(recPanelPosition.iX + 1, recPanelPosition.iY + 1, 80, 14, rgbTextColorIndex1B9C24[3]);

    if (pvCursorObjectRecord1A4250 != NULL && (strFileName = GetScriptName(pvCursorObjectRecord1A4250->pvScript)) != NULL)
    {
        strCursorScriptName1A4254 = GetUppercaseFileNameAndExtension(strFileName);
        PrintCenteredText(recPanelPosition.iX, recPanelPosition.iY + 3, 80, strCursorScriptName1A4254);
    }
    else
    {
        PrintCenteredText(recPanelPosition.iX, recPanelPosition.iY + 3, 80, "No object");
    }
}

// Address: 0x0005E300
// Address: 0x0005E300
void DrawResourceObjectPanel(char *strName)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPointXY recPanelPosition;
    recPanelPosition.iX = iMouseX + 16;
    recPanelPosition.iY = iMouseY + 16;
    ResourceObjectBlockRecord *pvRecord;
    int iRecordByte;
    char *strUppercaseFileName;

    if (recPanelPosition.iX + 80 > recScreenGeometry2006DC.iHeight)
    {
        recPanelPosition.iX = recScreenGeometry2006DC.iHeight - 64;
    }
    if (recPanelPosition.iY + 32 > recScreenGeometry2006DC.iWidth)
    {
        recPanelPosition.iY = recScreenGeometry2006DC.iWidth - 16;
    }

    DrawColorIndexRectangleFrame(recPanelPosition.iX, recPanelPosition.iY, 80, 16, rgbTextColorIndex1B9C24[14]);
    DrawColorIndexFilledPanel(recPanelPosition.iX + 1, recPanelPosition.iY + 1, 80, 14, rgbTextColorIndex1B9C24[3]);

    if (strName != NULL)
    {
        pvRecord = FindResourceObjectBlockRecordByName(strName);
        iRecordByte = (unsigned char)pvRecord->bUnknown11;
        strUppercaseFileName = GetUppercaseFileName(strName);

        PrintCenteredText(recPanelPosition.iX, recPanelPosition.iY + 3, 80, "%s %d", strUppercaseFileName, iRecordByte);
    }
    else
    {
        PrintCenteredText(recPanelPosition.iX, recPanelPosition.iY + 3, 80, "Unknown");
    }
}

// Address: 0x0005E402
// Address: 0x0005E402
void DrawCursorRopePanel()
{
    LOG_INCOMPLETE_FUNCTION()

    IntPointXY recPanelPosition;
    recPanelPosition.iX = iMouseX + 16;
    recPanelPosition.iY = iMouseY + 16;

    if (recPanelPosition.iX + 80 > recScreenGeometry2006DC.iHeight)
    {
        recPanelPosition.iX = recScreenGeometry2006DC.iHeight - 64;
    }
    if (recPanelPosition.iY + 32 > recScreenGeometry2006DC.iWidth)
    {
        recPanelPosition.iY = recScreenGeometry2006DC.iWidth - 16;
    }

    if (pvCursorRopeRecord1A4258 != NULL)
    {
        DrawColorIndexRectangleFrame(recPanelPosition.iX, recPanelPosition.iY, 80, 16, rgbTextColorIndex1B9C24[14]);
        DrawColorIndexFilledPanel(recPanelPosition.iX + 1, recPanelPosition.iY + 1, 80, 14, rgbTextColorIndex1B9C24[3]);
        PrintCenteredText(recPanelPosition.iX, recPanelPosition.iY + 3, 80, "Rope Id %d", pvCursorRopeRecord1A4258->bRopeId);
    }
}

// Address: 0x0005E4D5
// Address: 0x0005E4D5
ObjectRecord *FindMapObjectUnderScreenPosition(int iScreenX, int iScreenY)
{
    LOG_INCOMPLETE_FUNCTION()

    AnimationRecord **ppvSegmentRecord;
    ObjectRecord *pvMapRecord;

    if (iMouseX < 0 || iMouseX >= recScreenGeometry2006DC.iHeight)
    {
        return NULL;
    }
    if (iMouseY < 0 || iMouseY >= recScreenGeometry2006DC.iWidth)
    {
        return NULL;
    }

    ppvSegmentRecord = PerhapsAnimationRecordUnderScreenPosition(iScreenX, iScreenY);
    if (ppvSegmentRecord == NULL)
    {
        return NULL;
    }

    for (pvMapRecord = recMapSystemState1A37AE.pvMapChainHead; pvMapRecord != NULL; pvMapRecord = pvMapRecord->pLast)
    {
        if (pvMapRecord->pvAnimationBlock == *ppvSegmentRecord)
        {
            return pvMapRecord;
        }
    }

    return NULL;
}

// Address: 0x0005E591
// Address: 0x0005E591
char *FindObjectArtPathUnderScreenPosition(int iScreenX, int iScreenY)
{
    LOG_INCOMPLETE_FUNCTION()

    AnimationRecord **ppvSegmentRecord;

    if (iMouseX < 0 || iMouseX >= recScreenGeometry2006DC.iHeight)
    {
        return NULL;
    }
    if (iMouseY < 0 || iMouseY >= recScreenGeometry2006DC.iWidth)
    {
        return NULL;
    }

    ppvSegmentRecord = PerhapsAnimationRecordUnderScreenPosition(iScreenX, iScreenY);
    if (ppvSegmentRecord != NULL)
    {
        pvCursorSegmentRecord1A424C = *ppvSegmentRecord;

        return GetResourceSubBlockArtPath((*ppvSegmentRecord)->pvSubBlock);
    }

    pvCursorSegmentRecord1A424C = NULL;

    return NULL;
}

// Address: 0x0005E63B
// Address: 0x0005E63B
RopeRecord *FindRopeUnderScreenPosition(int iScreenX, int iScreenY)
{
    LOG_INCOMPLETE_FUNCTION()

    AnimationRecord **ppvSegmentRecord;
    RopeRecord *pvRopeRecord;
    int iSegment;

    if (iMouseX < 0 || iMouseX >= recScreenGeometry2006DC.iHeight)
    {
        return NULL;
    }
    if (iMouseY < 0 || iMouseY >= recScreenGeometry2006DC.iWidth)
    {
        return NULL;
    }

    ppvSegmentRecord = PerhapsAnimationRecordUnderScreenPosition(iScreenX, iScreenY);
    if (ppvSegmentRecord == NULL)
    {
        return NULL;
    }

    for (pvRopeRecord = pvMapRopeChain1A41D7; pvRopeRecord != NULL; pvRopeRecord = pvRopeRecord->pvMapChainNext)
    {
        for (iSegment = 0; iSegment < pvRopeRecord->iSegmentCount; iSegment++)
        {
            if (&pvRopeRecord->rgSegment[iSegment] == *ppvSegmentRecord)
            {
                return pvRopeRecord;
            }
        }
    }

    return NULL;
}

// Address: 0x000B8030
// Address: 0x000B8030
AnimationRecord **PerhapsAnimationRecordUnderScreenPosition(int iScreenX, int iScreenY)
{
    LOG_INCOMPLETE_FUNCTION()

    return FindNearestCollisionUnderScreenRay((float)iScreenX, (float)iScreenY, 4500.0f);
}

// Address: 0x0005E7CD
// Address: 0x0005E7CD
int OpenDebugSystem(void)
{
    LOG_INCOMPLETE_FUNCTION()

    int i = 0;

    CloseDebugSystem();

    for (i = 0; i < DEBUG_TEXT_LINE_COUNT; i++)
    {
        rgstrDebugTextLines1EAAAC[i] = (char *)AllocateMemory(DEBUG_TEXT_LINE_LENGTH);
        memset(rgstrDebugTextLines1EAAAC[i], 0, DEBUG_TEXT_LINE_LENGTH);
    }

    bDebugTextOpen1A427C = TRUE;

    return i;
}

// Address: 0x0005E83A
// Address: 0x0005E83A
int CloseDebugSystem(void)
{
    LOG_INCOMPLETE_FUNCTION()

    int i = 0;

    if (bDebugTextOpen1A427C == TRUE)
    {
        for (i = 0; i < DEBUG_TEXT_LINE_COUNT; i++)
        {
            FreeMemory(rgstrDebugTextLines1EAAAC[i]);
            rgstrDebugTextLines1EAAAC[i] = NULL;
        }
    }

    bDebugTextOpen1A427C = FALSE;

    return i;
}

// Address: 0x001EAAAC
char *rgstrDebugTextLines1EAAAC[DEBUG_TEXT_LINE_COUNT];

// Address: 0x001A427C
int bDebugTextOpen1A427C;

// Address: 0x0005E94D
int PrintDebugTextLines(void)
{
    LOG_INCOMPLETE_FUNCTION()

    int iResult = iSystemDisableText;
    int iLine;

    if (iDebugFinalVersion == 0 && bDebugTextOpen1A427C != FALSE)
    {
        iSystemDisableText = 0;

        if (iSystemDisableDebugText == 0)
        {
            for (iLine = 0; iLine < DEBUG_TEXT_LINE_COUNT && *rgstrDebugTextLines1EAAAC[iLine] != '\0'; iLine++)
            {
                if (bRtxTextScreenActive1A5B4C != FALSE)
                {
                    RtxPrintf("%s", rgstrDebugTextLines1EAAAC[iLine]);
                }
                else
                {
                    PrintTextAtCursor("%s\n", rgstrDebugTextLines1EAAAC[iLine]);
                }
            }
        }

        for (iLine = 0; iLine < DEBUG_TEXT_LINE_COUNT; iLine++)
        {
            memset(rgstrDebugTextLines1EAAAC[iLine], 0, DEBUG_TEXT_LINE_LENGTH);
        }

        iSystemDisableText = iResult;
    }

    return iResult;
}


// Address: 0x001A4260
TrackRecord *pTrackRecord1A4260;

// Address: 0x001A4264
int bTrackEnabled1A4264;

// Address: 0x001A4268
int bTrackAllocating1A4268;

// Address: 0x00180934
static char strDebugNameScratchBuffer180934[130];

// Address: 0x001A4280
char *strDebugArtName1A4280 = strDebugNameScratchBuffer180934;

// Address: 0x0005EEC7
// Address: 0x0005EEC7
char *GetAnimationRecordArtName(AnimationRecord *pvSegmentRecord)
{
    LOG_INCOMPLETE_FUNCTION()

    char *strArtPath;
    ObjectRecord *pvMapRecord;

    strArtPath = GetResourceSubBlockArtPath(pvSegmentRecord->pvSubBlock);

    if (strArtPath != NULL)
    {
        strcpy(strDebugArtName1A4280, strArtPath);
    }
    else
    {
        for (pvMapRecord = recMapSystemState1A37AE.pvMapChainHead; pvMapRecord != NULL; pvMapRecord = pvMapRecord->pLast)
        {
            if (pvMapRecord->pvAnimationBlock == pvSegmentRecord)
            {
                strcpy(strDebugArtName1A4280, GetScriptName(pvMapRecord->pvScript));
                break;
            }
        }

        if (pvMapRecord == NULL)
        {
            strcpy(strDebugArtName1A4280, "Unknown");
        }
    }

    return strDebugArtName1A4280;
}

// Address: 0x0005EFE6
// Address: 0x0005EFE6
int OpenTrackLog()
{
    LOG_INCOMPLETE_FUNCTION()

    int iResult;

    CloseTrackChain();
    PushLogMode(1);
    WriteLogHeader("TRACK.LOG");
    iResult = PopLogMode();
    pTrackRecord1A4260 = NULL;
    bTrackEnabled1A4264 = TRUE;
    bTrackAllocating1A4268 = FALSE;

    return iResult;
}

// Address: 0x0005F037
// Address: 0x0005F037
void CloseTrackChain(void)
{
    LOG_INCOMPLETE_FUNCTION()

    TrackRecord *pRecord = pTrackRecord1A4260;
    TrackRecord *pNextRecord;

    while (pRecord != NULL)
    {
        pNextRecord = pRecord->pNext;

        if (pRecord->strText != NULL)
        {
            FreeMemory(pRecord->strText);
        }

        FreeMemory(pRecord);
        pRecord = pNextRecord;
    }

    pTrackRecord1A4260 = NULL;
    bTrackEnabled1A4264 = FALSE;
    bTrackAllocating1A4268 = FALSE;
}

// Address: 0x0005F0A6
// Address: 0x0005F0A6
TrackRecord *FindTrackRecord(void *pvAddress)
{
    LOG_INCOMPLETE_FUNCTION()

    TrackRecord *pRecord = pTrackRecord1A4260;

    if (bTrackEnabled1A4264 == FALSE)
    {
        return NULL;
    }

    if (pvAddress == NULL)
    {
        return NULL;
    }

    while (pRecord != NULL)
    {
        if (pRecord->pvAddress == pvAddress)
        {
            return pRecord;
        }

        pRecord = pRecord->pNext;
    }

    return NULL;
}

// Address: 0x0005F116
// Address: 0x0005F116
void ClearTrackAllocationGuard()
{
    LOG_INCOMPLETE_FUNCTION()

    if (bTrackEnabled1A4264 != FALSE)
    {
        if (bTrackAllocating1A4268 == FALSE)
        {
            dwSourceCodeLineNumber = __LINE__;
            strcpy(strSourceCodeFile, "debug.c");
            SysExit(205);
        }

        bTrackAllocating1A4268 = FALSE;
    }
}

// Address: 0x0005F16A
// Address: 0x0005F16A
void SetTrackAllocationGuard()
{
    LOG_INCOMPLETE_FUNCTION()

    if (bTrackEnabled1A4264 != FALSE)
    {
        if (bTrackAllocating1A4268 != FALSE)
        {
            dwSourceCodeLineNumber = __LINE__;
            strcpy(strSourceCodeFile, "debug.c");
            SysExit(206);
        }

        bTrackAllocating1A4268 = TRUE;
    }
}

// Address: 0x0005F1BE
// Address: 0x0005F1BE
void OpenTrackRecord(void *pvAddress, const char *pszFormat, ...)
{
    LOG_INCOMPLETE_FUNCTION()

    va_list Arguments;
    TrackRecord *pRecord;
    char *strText;
    size_t uiLength;

    va_start(Arguments, pszFormat);

    if (bTrackEnabled1A4264 != FALSE && pvAddress != NULL)
    {
        pRecord = FindTrackRecord(pvAddress);

        if (pRecord != NULL && pRecord->bOpen == TRUE)
        {
            PushLogMode(1);
            Log("TRACK.LOG", "Track already open, address 0x%p: %s", pRecord->pvAddress, pRecord->strText);
            PopLogMode();

            dwSourceCodeLineNumber = __LINE__;
            strcpy(strSourceCodeFile, "debug.c");
            SysExit(203);
        }

        strText = (char *)AllocateMemory(TRACK_TEXT_LENGTH);

        vsprintf(strText, pszFormat, Arguments);
        va_end(Arguments);

        if (pRecord != NULL)
        {
            FreeMemory(pRecord->strText);
        }
        else
        {
            pRecord = (TrackRecord *)AllocateMemory(sizeof(TrackRecord));
            pRecord->pNext = pTrackRecord1A4260;
            pTrackRecord1A4260 = pRecord;
        }

        uiLength = strlen(strText);
        pRecord->strText = (char *)AllocateMemory(uiLength + 1);
        strcpy(pRecord->strText, strText);
        FreeMemory(strText);
        pRecord->pvAddress = pvAddress;
        pRecord->bOpen = TRUE;
    }
}

// Address: 0x0005F2F4
// Address: 0x0005F2F4
void CloseTrackRecord(void *pvAddress, const char *pszFormat, ...)
{
    LOG_INCOMPLETE_FUNCTION()

    va_list Arguments;
    TrackRecord *pRecord;
    char *strText;
    size_t uiLength;

    va_start(Arguments, pszFormat);

    if (bTrackEnabled1A4264 == FALSE || pvAddress == NULL)
    {
        return;
    }

    pRecord = FindTrackRecord(pvAddress);

    if (pRecord != NULL && pRecord->bOpen == FALSE)
    {
        PushLogMode(1);
        Log("TRACK.LOG", "Track already closed, address 0x%p: %s", pRecord->pvAddress, pRecord->strText);
        PopLogMode();

        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "debug.c");
        SysExit(204);
    }

    strText = (char *)AllocateMemory(TRACK_TEXT_LENGTH);

    vsprintf(strText, pszFormat, Arguments);
    va_end(Arguments);

    if (pRecord != NULL)
    {
        FreeMemory(pRecord->strText);
    }
    else
    {
        pRecord = (TrackRecord *)AllocateMemory(sizeof(TrackRecord));
        pRecord->pNext = pTrackRecord1A4260;
        pTrackRecord1A4260 = pRecord;
    }

    uiLength = strlen(strText);
    pRecord->strText = (char *)AllocateMemory(uiLength + 1);
    strcpy(pRecord->strText, strText);
    FreeMemory(strText);
    pRecord->pvAddress = pvAddress;
    pRecord->bOpen = FALSE;
}
// Address: 0x0005E89E
void DebugPrint5E89E(char *strFormat, ...)
{
    LOG_INCOMPLETE_FUNCTION()

    va_list arguments;
    int iLine;

    if (iDebugFinalVersion == 0)
    {
        va_start(arguments, strFormat);
        vsprintf(strFormattedBuffer[0], strFormat, arguments);
        va_end(arguments);

        if (bDebugTextOpen1A427C != FALSE)
        {
            if (strlen(strFormattedBuffer[0]) >= DEBUG_TEXT_LINE_LENGTH)
            {
                strFormattedBuffer[0][DEBUG_TEXT_LINE_LENGTH - 1] = '\0';
            }

            for (iLine = 0; iLine < DEBUG_TEXT_LINE_COUNT; ++iLine)
            {
                if (rgstrDebugTextLines1EAAAC[iLine][0] == '\0')
                {
                    strncpy(rgstrDebugTextLines1EAAAC[iLine], strFormattedBuffer[0], DEBUG_TEXT_LINE_LENGTH - 1);
                    return;
                }
            }
        }
    }
}

// Address: 0x001A4290
const char **rgAnimationNames1A4290 = NULL;

#if defined(_DEBUG)
char strDebugString[DEBUG_STRING_LENGTH];

ObjectRecord *FindNearestScriptedObject(int *piDistance)
{
    ObjectRecord* pvNearestCharacter = NULL;
    ObjectRecord* pvWalkObject;
    char* strWalkScriptName;
    int* piPlayerPosition = GetMapPositionBlock(pvPlayerObject);
    int* piWalkPosition;
    int iNearestDistance = 999999;
    int iWalkDistance;

    for (pvWalkObject = recMapSystemState1A37AE.pvMapChainHead; pvWalkObject != NULL; pvWalkObject = pvWalkObject->pLast)
    {
        if (IsPlayerObject(pvWalkObject) == 0 && pvWalkObject != pvCameraObject1A3839
            && pvWalkObject->pvFamily != NULL)
        {
            strWalkScriptName = GetScriptName(pvWalkObject->pvScript);

            if (strWalkScriptName != NULL && *strWalkScriptName != '\0')
            {
                piWalkPosition = GetMapPositionBlock(pvWalkObject);

                iWalkDistance = Distance(piWalkPosition[0] - piPlayerPosition[0],
                    piWalkPosition[1] - piPlayerPosition[1],
                    piWalkPosition[2] - piPlayerPosition[2]) >> 8;

                if (iWalkDistance < iNearestDistance)
                {
                    iNearestDistance = iWalkDistance;
                    pvNearestCharacter = pvWalkObject;
                }
            }
        }
    }

    *piDistance = iNearestDistance;
    return pvNearestCharacter;
}

void ComposeNearestObjectDebugString()
{
    strDebugString[0] = '\0';

    ObjectRecord* pvNearestCharacter;
    int iNearestDistance;

    pvNearestCharacter = FindNearestScriptedObject(&iNearestDistance);

    if (pvNearestCharacter != NULL && iNearestDistance <= iDialogMaxDistance)
    {
        sprintf(strDebugString, "NAME:%.63s DISTANCE:%d", GetScriptName(pvNearestCharacter->pvScript), iNearestDistance);
    }
    else
    {
        sprintf(strDebugString, "NAME:(NONE IN RANGE) DISTANCE:%d", iNearestDistance);
    }
}

void ComposeScriptWindowDebugString()
{
    ObjectRecord* pvNearestCharacter;
    int iNearestDistance;

    if (pvRaiChain1A6406 == NULL)
    {
        return;
    }

    pvNearestCharacter = FindNearestScriptedObject(&iNearestDistance);

    if (pvNearestCharacter == NULL || iNearestDistance > iDialogMaxDistance)
    {
        return;
    }

    sprintf(strDebugString, "NAME:%.5s BASE:%d END:%d", GetScriptName(pvNearestCharacter->pvScript),
        (int)((char *)pvNearestCharacter->pvScript - pvRaiChain1A6406->pvScriptBlock),
        (int)((char *)pvNearestCharacter->pbScriptDataEnd - pvRaiChain1A6406->pvScriptBlock));
}

void ComposeDebugString()
{
    strDebugString[0] = '\0';
}
#endif

