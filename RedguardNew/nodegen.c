
#include "redguard.h"
#include "nodegen.h"

#include "3dobjman.h"
#include "andyvid.h"
#include "camera.h"
#include "candle.h"
#include "collide.h"
#include "compass.h"
#include "console.h"
#include "control.h"
#include "debug.h"
#include "disk.h"
#include "fileio.h"
#include "flags.h"
#include "fxtex.h"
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
#include "nodeput.h"
#include "mprintf.h"
#include "parse.h"
#include "physics.h"
#include "player.h"
#include "rai.h"
#include "rope.h"
#include "rtx.h"
#include "savegame.h"
#include "session.h"
#include "smacker.h"
#include "speed.h"
#include "surface.h"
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
#include <string.h>

// Address: 0x001F2860
IntPoint recWalkMapCentre1F2860;

// Address: 0x001F286C
int iWalkMapDataSize;

// Address: 0x001F2870
int iNumberOfWalkMapRows;

// Address: 0x001F2874
int iNodeSurfaceKeyIndex1F2874;

// Address: 0x001F2878
WalkMapRowRecord **rgpWalkMapRows;

// Address: 0x001A4EE2
int iWalkMapRenderMode1A4EE2;

// Address: 0x001A4EF6
int iNodeCameraHeightOffset1A4EF6 = 100;

// Address: 0x001A4F02
int iUnknown1A4F02 = 8500;

// Address: 0x00186908
static char rgstrWalkMapNameBuffer186908[130];

// Address: 0x001A4F12
char *strWalkMapFileName1A4F12 = rgstrWalkMapNameBuffer186908;

// Address: 0x001A4F16
int iWalkMapStartRow1A4F16;

// Address: 0x001A4F1A
int iLinkFlag8000Count1A4F1A;

// Address: 0x001A4F22
int iLinkFlag4000Count1A4F22;

// Address: 0x001A4F2E
struct SphereRecord *pvNodeValidationSphere;

// Address: 0x0007933F
void LoadWalkMap(char *strFileName)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPoint recTargetPosition;
    IntPoint recMarkerPosition;
    IntPoint recNodePosition;
    IntPoint recCameraFromPosition;
    IntPoint recCameraToPosition;
    IntPoint recPosition;
    IntPoint recOldPosition;
    FILE *file;
    IntPoint recSourcePosition;
    int iRow;
    int iTargetRow;
    int iRoutesLeft;
    int iAngle;
    int iTotalDistance;
    int iDistance;
    int iBestDistance;
    int iLongRouteCount;
    int bFirstRoute;
    WalkMapRowRecord *pvRow;
    NodeMarkerRecord *pvMarker;

    iRoutesLeft = WALK_MAP_ROUTE_BUDGET;
    iLongRouteCount = 0;
    iSystemDisableText = 0;
    iSystemDisableDebugText = 0;
    pwMapGridRemapActiveCell1A3796 = NULL;

    if (strFileName == NULL || *strFileName == 0)
    {
        SysExit(125);
    }

    dwSkyMode1A6E8E = 0;
    BuildNodeValidationSphere();
    OpenSurfaceSystem();

    strcpy(strWalkMapFileName1A4F12, strFileName);
    ChangeFileExtension(strWalkMapFileName1A4F12, "NOO");

    if (iRecoverCommandLineParameter == 1)
    {
        ReadWalkMap(strWalkMapFileName1A4F12);
    }
    else if (stricmp(GetUppercaseFileExtension(strFileName), "put") == 0)
    {
        OpenPutNode(strFileName);
        iNumberOfWalkMapRows = iNodeMarkerCount1A5A42;
        recWalkMapCentre1F2860.iX = recWalkMapCentre1F302C.iX >> 8;
        recWalkMapCentre1F2860.iY = recWalkMapCentre1F302C.iY >> 8;
        recWalkMapCentre1F2860.iZ = recWalkMapCentre1F302C.iZ >> 8;
        iUnknown1A4F02 = 0xFFFF;
        rgpWalkMapRows = (WalkMapRowRecord **)AllocateMemory(sizeof(WalkMapRowRecord *) * iNumberOfWalkMapRows);
        pvMarker = pvNodeMarkerList1A5A3E;

        for (iRow = 0; iRow < iNumberOfWalkMapRows; ++iRow)
        {
            pvRow = AllocateMemory(WALK_MAP_ROW_HEADER_SIZE);
            recSourcePosition.iX = pvMarker->recPosition.iX >> 8;
            recSourcePosition.iY = pvMarker->recPosition.iY >> 8;
            recSourcePosition.iZ = pvMarker->recPosition.iZ >> 8;
            pvRow->recPosition.wX = (int16_t)recSourcePosition.iX;
            pvRow->recPosition.wY = (int16_t)recSourcePosition.iY;
            pvRow->recPosition.wZ = (int16_t)recSourcePosition.iZ;
            pvRow->bLinkCount = 0;
            rgpWalkMapRows[iRow] = pvRow;
            pvMarker++;
        }

        iWalkMapDataSize = WALK_MAP_ROW_RECORD_SIZE * iNumberOfWalkMapRows;
        iWalkMapStartRow1A4F16 = 0;
        ClosePutNode();
    }
    else
    {
        file = fopenRedguard(strFileName, "rb");
        iNumberOfWalkMapRows = ReadFileInt(file);
        recWalkMapCentre1F2860.iX = ReadFileInt(file);
        recWalkMapCentre1F2860.iY = ReadFileInt(file);
        recWalkMapCentre1F2860.iZ = ReadFileInt(file);
        iUnknown1A4F02 = ReadFileInt(file);
        rgpWalkMapRows = (WalkMapRowRecord **)AllocateMemory(sizeof(WalkMapRowRecord *) * iNumberOfWalkMapRows);

        for (iRow = 0; iRow < iNumberOfWalkMapRows; ++iRow)
        {
            pvRow = AllocateMemory(WALK_MAP_ROW_HEADER_SIZE);
            pvRow->recPosition.wX = ReadFileShort(file);
            pvRow->recPosition.wY = ReadFileShort(file);
            pvRow->recPosition.wZ = ReadFileShort(file);
            pvRow->bLinkCount = 0;
            rgpWalkMapRows[iRow] = pvRow;
        }

        CloseFile(file);
        iWalkMapDataSize = WALK_MAP_ROW_RECORD_SIZE * iNumberOfWalkMapRows;
    }

    recCameraState1DE95C.recSceneState.recAngle.iX = WALK_MAP_CAMERA_START_ANGLE;
    SetFadeValue(pvXnginePaletteBuffer1A3659);

    for (iRow = iWalkMapStartRow1A4F16; iRow < iNumberOfWalkMapRows; ++iRow)
    {
        for (iTargetRow = iRow; iTargetRow < iNumberOfWalkMapRows; ++iTargetRow)
        {
            if (iTargetRow != iRow && TestWalkMapLink(iRow, iTargetRow) == 0)
            {
                pvRow = rgpWalkMapRows[iRow];
                recSourcePosition.iX = pvRow->recPosition.wX;
                recSourcePosition.iY = pvRow->recPosition.wY;
                recSourcePosition.iZ = pvRow->recPosition.wZ;

                pvRow = rgpWalkMapRows[iTargetRow];
                recTargetPosition.iX = pvRow->recPosition.wX;
                recTargetPosition.iY = pvRow->recPosition.wY;
                recTargetPosition.iZ = pvRow->recPosition.wZ;

                iTotalDistance = Distance(recTargetPosition.iX - recSourcePosition.iX,
                                          recTargetPosition.iY - recSourcePosition.iY,
                                          recTargetPosition.iZ - recSourcePosition.iZ);
                iAngle = AngleFromPositionDelta(recSourcePosition.iX - recTargetPosition.iX,
                                                recTargetPosition.iZ - recSourcePosition.iZ);
                iBestDistance = WALK_MAP_SEED_DISTANCE;
                bFirstRoute = TRUE;

                while (TRUE)
                {
                    if (iTotalDistance > WALK_MAP_LONG_ROUTE_DISTANCE)
                    {
                        ++iLongRouteCount;
                        break;
                    }

                    nop_B9F2F();
                    PrepareFrameRate();
                    MainLoopControls55644();
                    ReadMovementKeys();

                    if (recKeyboardData2055C0.rgKeyState[73] != 0 && iNodeCameraHeightOffset1A4EF6 < WALK_MAP_CAMERA_HEIGHT_MAX)
                    {
                        iNodeCameraHeightOffset1A4EF6 += WALK_MAP_CAMERA_HEIGHT_STEP;
                    }
                    else if (recKeyboardData2055C0.rgKeyState[81] != 0 && iNodeCameraHeightOffset1A4EF6 > WALK_MAP_CAMERA_HEIGHT_MIN)
                    {
                        iNodeCameraHeightOffset1A4EF6 -= WALK_MAP_CAMERA_HEIGHT_STEP;
                    }

                    iDistance = Distance(recTargetPosition.iX - recSourcePosition.iX,
                                         recTargetPosition.iY - recSourcePosition.iY,
                                         recTargetPosition.iZ - recSourcePosition.iZ);
                    if (Distance(recTargetPosition.iX - recSourcePosition.iX, 0, recTargetPosition.iZ - recSourcePosition.iZ) > WALK_MAP_ANGLE_STEP_DISTANCE)
                    {
                        iAngle = AngleFromPositionDelta(recSourcePosition.iX - recTargetPosition.iX,
                                                        recTargetPosition.iZ - recSourcePosition.iZ);
                    }

                    if (iDistance <= WALK_MAP_LINK_DISTANCE)
                    {
                        AddWalkMapLink(iRow, iTargetRow, iTotalDistance);
                        break;
                    }
                    if ((iTotalDistance & WALK_MAP_ROUTE_DISTANCE_MASK) < iDistance)
                    {
                        break;
                    }
                    if (iDistance > iBestDistance)
                    {
                        break;
                    }

                    iBestDistance = iDistance;
                    recOldPosition.iX = recSourcePosition.iX;
                    recOldPosition.iY = recSourcePosition.iY;
                    recOldPosition.iZ = recSourcePosition.iZ;

                    OffsetPositionByAngle(&recSourcePosition.iX, &recSourcePosition.iZ, iAngle, WALK_MAP_NODE_STEP_DISTANCE);

                    recCameraState1DE95C.recSceneState.recPosition.iX = recSourcePosition.iX << 8;
                    recCameraState1DE95C.recSceneState.recPosition.iY = (recSourcePosition.iY - iNodeCameraHeightOffset1A4EF6) << 8;
                    recCameraState1DE95C.recSceneState.recPosition.iZ = recSourcePosition.iZ << 8;

                    OffsetPositionByAngle(&recCameraState1DE95C.recSceneState.recPosition.iX,
                                          &recCameraState1DE95C.recSceneState.recPosition.iZ,
                                          (iAngle + WALK_MAP_CAMERA_BACK_ANGLE) & WALK_MAP_ANGLE_MASK,
                                          WALK_MAP_CAMERA_BACK_DISTANCE);

                    recNodePosition.iX = recTargetPosition.iX << 8;
                    recNodePosition.iY = recTargetPosition.iY << 8;
                    recNodePosition.iZ = recTargetPosition.iZ << 8;
                    recCameraState1DE95C.recSceneState.recAngle = *GetAngleTripleFromPositionDelta(&recCameraState1DE95C.recSceneState.recPosition, &recNodePosition);

                    if (recKeyboardData2055C0.rgKeyState[75] != 0)
                    {
                        recCameraState1DE95C.recSceneState.recAngle.iY = (recCameraState1DE95C.recSceneState.recAngle.iY + WALK_MAP_ANGLE_ADJUST) & WALK_MAP_ANGLE_MASK;
                    }
                    else if (recKeyboardData2055C0.rgKeyState[77] != 0)
                    {
                        recCameraState1DE95C.recSceneState.recAngle.iY = (recCameraState1DE95C.recSceneState.recAngle.iY - WALK_MAP_ANGLE_ADJUST) & WALK_MAP_ANGLE_MASK;
                    }
                    if (recKeyboardData2055C0.rgKeyState[72] != 0)
                    {
                        recCameraState1DE95C.recSceneState.recAngle.iX = (recCameraState1DE95C.recSceneState.recAngle.iX + WALK_MAP_ANGLE_ADJUST) & WALK_MAP_ANGLE_MASK;
                    }
                    else if (recKeyboardData2055C0.rgKeyState[80] != 0)
                    {
                        recCameraState1DE95C.recSceneState.recAngle.iX = (recCameraState1DE95C.recSceneState.recAngle.iX - WALK_MAP_ANGLE_ADJUST) & WALK_MAP_ANGLE_MASK;
                    }

                    NewScene();
                    BuildMapChainAtPosition(recSourcePosition.iX, recSourcePosition.iZ, 0);

                    recMarkerPosition.iX = recTargetPosition.iX;
                    recMarkerPosition.iY = recTargetPosition.iY;
                    recMarkerPosition.iZ = recTargetPosition.iZ;
                    recNodePosition.iX = recSourcePosition.iX;
                    recNodePosition.iY = recSourcePosition.iY;
                    recNodePosition.iZ = recSourcePosition.iZ;

                    DrawRedWorldLine(&recMarkerPosition, &recNodePosition, 0, 0);
                    ShowMarkerB829A(recMarkerPosition.iX, recMarkerPosition.iY, DEBUG_NODE_MARKER_MODE, recMarkerPosition.iZ, -1, 1, 256);
                    DrawMapLists();

                    recPosition.iX = recSourcePosition.iX << 8;
                    recPosition.iY = recSourcePosition.iY << 8;
                    recPosition.iZ = recSourcePosition.iZ << 8;

                    if (bFirstRoute != 0)
                    {
                        bFirstRoute = FALSE;
                        recCameraFromPosition.iX = recSourcePosition.iX << 8;
                        recCameraFromPosition.iY = (recSourcePosition.iY << 8) - WALK_MAP_ROUTE_VIEW_HEIGHT;
                        recCameraFromPosition.iZ = recSourcePosition.iZ << 8;
                        recCameraToPosition.iX = recTargetPosition.iX << 8;
                        recCameraToPosition.iY = (recTargetPosition.iY << 8) - WALK_MAP_ROUTE_VIEW_HEIGHT;
                        recCameraToPosition.iZ = recTargetPosition.iZ << 8;
                    }

                    BuildPreCollide(&recPosition, WALK_MAP_NODE_REACH_DISTANCE, NULL);

                    if (iWalkMapRenderMode1A4EE2 == 1)
                    {
                        RenderScene();
                    }

                    if (recSourcePosition.iZ > WALK_MAP_POSITION_LIMIT || recSourcePosition.iX > WALK_MAP_POSITION_LIMIT)
                    {
                        break;
                    }

                    recPosition.iX = recSourcePosition.iX;
                    recPosition.iY = recSourcePosition.iY;
                    recPosition.iZ = recSourcePosition.iZ;

                    if (MeasureNodeSurfaceUnder(&recPosition.iX) != 0xF8000000
                        && iNodeSurfaceKeyIndex1F2874 != 2
                        && iNodeSurfaceKeyIndex1F2874 != 1
                        && iNodeSurfaceKeyIndex1F2874 != 4
                        && iNodeSurfaceKeyIndex1F2874 != 3
                        && iNodeSurfaceKeyIndex1F2874 != 11
                        && iNodeSurfaceKeyIndex1F2874 != 5
                        && recSurfaceUnderBlock1EFC18.iSurfaceHeight != 0xF8000000
                        && recSurfaceUnderBlock1EFC18.bSurfaceSlopeClass != 2)
                    {
                        recSourcePosition.iY = recSurfaceUnderBlock1EFC18.iSurfaceHeight;
                        recPosition.iY = recSourcePosition.iY;
                        BuildPreCollide(&recPosition, WALK_MAP_NODE_REACH_DISTANCE, NULL);

                        if (ValidateNode(&recPosition.iX, &recOldPosition.iX) != 0)
                        {
                            if (recKeyboardData2055C0.rgKeyState[57] != 0)
                            {
                                recKeyboardData2055C0.rgKeyState[57] = 0;
                                if (iWalkMapRenderMode1A4EE2 == 1)
                                {
                                    iWalkMapRenderMode1A4EE2 = 0;
                                }
                                else
                                {
                                    iWalkMapRenderMode1A4EE2 = 1;
                                }
                            }

                            PushTextState(pvTextFont1A2DCD, iTextColorIndex1A5B3C, 0, NULL);
                            PrintTextAtCursor("Walking node %d to %d. Total routes %d\n", iRow, iTargetRow, rgpWalkMapRows[iRow]->bLinkCount);
                            PrintTextAtCursor(
                                "Current node position (%d,%d,%d) - (%d,%d,%d), length %d\n",
                                recSourcePosition.iX,
                                recSourcePosition.iY,
                                recSourcePosition.iZ,
                                recTargetPosition.iX,
                                recTargetPosition.iY,
                                recTargetPosition.iZ,
                                iDistance);
                            PrintTextAtCursor("Walk map size %d bytes\n", iWalkMapDataSize);
                            if (iWalkMapRenderMode1A4EE2 == 0 && (iFrameCount1A4660 & 1) != 0)
                            {
                                PrintTextAtCursor("Render mode off\n");
                            }
                            PrintDebugTextLines();
                            PopTextState();
                            RefreshVideo(1);
                            FrameLock555B7();

                            if (rgpWalkMapRows[iRow]->bLinkCount < WALK_MAP_MAX_ROW_LINKS
                                && rgpWalkMapRows[iTargetRow]->bLinkCount < WALK_MAP_MAX_ROW_LINKS)
                            {
                                continue;
                            }
                            break;
                        }
                    }
                }
            }

            if (rgpWalkMapRows[iRow]->bLinkCount >= WALK_MAP_MAX_ROW_LINKS)
            {
                break;
            }
        }

        if (--iRoutesLeft < 0 || bKeyboardDataFlag1A79AB != 0)
        {
            WriteWalkMap(strWalkMapFileName1A4F12, iRow + 1);
            iRoutesLeft = WALK_MAP_ROUTE_BUDGET;
            if (bKeyboardDataFlag1A79AB != 0)
            {
                SysExit(0);
            }
        }
    }

    WriteWalkMap(strWalkMapFileName1A4F12, iRow);
    SysExit(0);
}

// Address: 0x00079D22
void WriteWalkMap(char *strFileName, int iStartRow)
{
    LOG_INCOMPLETE_FUNCTION()

    FILE *file;
    int iRowSize;
    int iRow;

    iWalkMapDataSize = 0;
    file = fopenRedguard(strFileName, "wb");
    if (file == NULL)
    {
        SysExit(121);
    }

    WriteFileInt(iNumberOfWalkMapRows, file);
    WriteFileInt(iStartRow, file);
    WriteFileInt(recWalkMapCentre1F2860.iX, file);
    WriteFileInt(recWalkMapCentre1F2860.iY, file);
    WriteFileInt(recWalkMapCentre1F2860.iZ, file);
    WriteFileInt(iUnknown1A4F02, file);

    for (iRow = 0; iRow < iNumberOfWalkMapRows; ++iRow)
    {
        iRowSize = GetWalkMapRowSize(iRow);
        WriteFileInt(iRowSize, file);
        if (iRowSize != 0)
        {
            WriteBlock((char *)rgpWalkMapRows[iRow], iRowSize, file);
        }
        iWalkMapDataSize += iRowSize;
    }

    CloseFile(file);
}

// Address: 0x00079E18
void ReadWalkMap(char *strFileName)
{
    LOG_INCOMPLETE_FUNCTION()

    FILE *file;
    int iRowSize;
    char *pvRowBlock;
    int iRow;

    iWalkMapDataSize = 0;
    file = fopenRedguard(strFileName, "rb");
    iNumberOfWalkMapRows = ReadFileInt(file);
    rgpWalkMapRows = (WalkMapRowRecord **)AllocateMemory(sizeof(WalkMapRowRecord *) * iNumberOfWalkMapRows);
    iWalkMapStartRow1A4F16 = ReadFileInt(file);
    recWalkMapCentre1F2860.iX = ReadFileInt(file);
    recWalkMapCentre1F2860.iY = ReadFileInt(file);
    recWalkMapCentre1F2860.iZ = ReadFileInt(file);
    iUnknown1A4F02 = ReadFileInt(file);

    for (iRow = 0; iRow < iNumberOfWalkMapRows; ++iRow)
    {
        iRowSize = ReadFileInt(file);
        pvRowBlock = AllocateMemory(iRowSize);
        iWalkMapDataSize += iRowSize;
        ReadBlock(pvRowBlock, iRowSize, file);
        rgpWalkMapRows[iRow] = (WalkMapRowRecord *)pvRowBlock;
    }

    CloseFile(file);
}

// Address: 0x00079F11
int GetWalkMapRowSize(int iRow)
{
    LOG_INCOMPLETE_FUNCTION()

    WalkMapRowRecord *pvRow;

    if (iRow < 0 || iRow > iNumberOfWalkMapRows)
    {
        return 0;
    }

    pvRow = rgpWalkMapRows[iRow];
    if (pvRow != NULL)
    {
        return WALK_MAP_LINK_RECORD_SIZE * pvRow->bLinkCount + WALK_MAP_ROW_HEADER_SIZE;
    }

    return 0;
}

// Address: 0x00079F84
int TestWalkMapLink(int iRow, int iTargetRow)
{
    LOG_INCOMPLETE_FUNCTION()

    WalkMapRowRecord *pvRow;
    int iLink;

    if (iRow < 0 || iRow > iNumberOfWalkMapRows)
    {
        return TRUE;
    }

    pvRow = rgpWalkMapRows[iRow];
    if (pvRow == NULL)
    {
        return TRUE;
    }

    if (pvRow->bLinkCount == 0)
    {
        return FALSE;
    }

    for (iLink = 0; iLink < pvRow->bLinkCount; ++iLink)
    {
        if (pvRow->rgLink[iLink].iTargetRow == iTargetRow)
        {
            return TRUE;
        }
    }

    return FALSE;
}

// Address: 0x0007A03A
void AddWalkMapLink(int iRow, int iTargetRow, int wLinkFlags)
{
    LOG_INCOMPLETE_FUNCTION()

    WalkMapRowRecord *pvRow;
    WalkMapRowRecord *pvNewRow;
    int iLink;
    int iSwapRow;

    if (iRow < 0 || iRow > iNumberOfWalkMapRows)
    {
        return;
    }

    pvRow = rgpWalkMapRows[iRow];
    if (pvRow == NULL)
    {
        return;
    }

    for (iLink = 0; iLink < pvRow->bLinkCount; ++iLink)
    {
        if (pvRow->rgLink[iLink].iTargetRow == iTargetRow)
        {
            return;
        }
    }

    pvNewRow = (WalkMapRowRecord *)AllocateMemory(WALK_MAP_LINK_RECORD_SIZE * pvRow->bLinkCount + WALK_MAP_ROW_RECORD_SIZE);
    memcpy(pvNewRow, pvRow, WALK_MAP_LINK_RECORD_SIZE * pvRow->bLinkCount + WALK_MAP_ROW_HEADER_SIZE);
    pvNewRow->rgLink[pvRow->bLinkCount].iTargetRow = (int16_t)iTargetRow;
    pvNewRow->rgLink[pvRow->bLinkCount].wLinkFlags = (int16_t)wLinkFlags;
    if ((wLinkFlags & 0x4000) != 0)
    {
        ++iLinkFlag4000Count1A4F22;
    }
    if ((wLinkFlags & 0x8000) != 0)
    {
        ++iLinkFlag8000Count1A4F1A;
    }
    ++pvNewRow->bLinkCount;
    iWalkMapDataSize += WALK_MAP_LINK_RECORD_SIZE;
    rgpWalkMapRows[iRow] = pvNewRow;
    FreeMemory(pvRow);

    iSwapRow = iRow;
    iRow = iTargetRow;
    iTargetRow = iSwapRow;

    if (iRow < 0 || iRow > iNumberOfWalkMapRows)
    {
        return;
    }

    pvRow = rgpWalkMapRows[iRow];
    if (pvRow == NULL)
    {
        return;
    }

    for (iLink = 0; iLink < pvRow->bLinkCount; ++iLink)
    {
        if (pvRow->rgLink[iLink].iTargetRow == iTargetRow)
        {
            return;
        }
    }

    pvNewRow = (WalkMapRowRecord *)AllocateMemory(WALK_MAP_LINK_RECORD_SIZE * pvRow->bLinkCount + WALK_MAP_ROW_RECORD_SIZE);
    memcpy(pvNewRow, pvRow, WALK_MAP_LINK_RECORD_SIZE * pvRow->bLinkCount + WALK_MAP_ROW_HEADER_SIZE);
    pvNewRow->rgLink[pvRow->bLinkCount].iTargetRow = (int16_t)iTargetRow;
    pvNewRow->rgLink[pvRow->bLinkCount].wLinkFlags = (int16_t)wLinkFlags;
    ++pvNewRow->bLinkCount;
    iWalkMapDataSize += WALK_MAP_LINK_RECORD_SIZE;
    rgpWalkMapRows[iRow] = pvNewRow;
    FreeMemory(pvRow);
}

// Address: 0x0007CAD7
void BuildNodeValidationSphere()
{
    LOG_INCOMPLETE_FUNCTION()

    SphereRecord *pvSphere;
    SphereRecord *pvPlayerSphere;
    int iSphereSize;
    int iSphere;

    if (pvNodeValidationSphere != NULL)
    {
        return;
    }

    pvPlayerSphere = pvPlayerObject->pvSphere;
    pvSphere = (SphereRecord *)AllocateMemory(GetMemoryBlockSize(pvPlayerSphere));
    memcpy(pvSphere, pvPlayerSphere, GetMemoryBlockSize(pvPlayerSphere));
    iSphereSize = (int)(pvSphere->rgSphere[0].fSize * 389.0f * 0.03125f);
    for (iSphere = 0; iSphere < pvSphere->iNumberOfSpheres; ++iSphere)
    {
        pvSphere->rgSphere[iSphere].fSize = (float)iSphereSize;
    }

    pvNodeValidationSphere = pvSphere;
}

// Address: 0x0007BB27
int ValidateNode(int *piPosition, int *piOldPosition)
{
    LOG_INCOMPLETE_FUNCTION()

    struct SphereRecord *pvSphereRecord;
    CollisionList *pvList;
    IntPoint recPosition;
    IntPoint recPositionStart;
    IntPoint recPositionEnd;
    int iListIndex;
    int iIndex;
    int iRadius;

    pvSphereRecord = pvNodeValidationSphere;
    Log("GENERAL.LOG", "ValidateNode( 0x%p, 0x%p ) Entry, pos (%d,%d,%d) old pos (%d,%d,%d)",
        piPosition,
        piOldPosition,
        piPosition[0],
        piPosition[1],
        piPosition[2],
        piOldPosition[0],
        piOldPosition[1],
        piOldPosition[2]);

    recPosition.iX = piPosition[0] << 8;
    recPosition.iY = piPosition[1] << 8;
    recPosition.iZ = piPosition[2] << 8;
    BuildPreCollide(&recPosition, 200, NULL);

    recPositionStart.iX = piPosition[0];
    recPositionStart.iY = piPosition[1];
    recPositionStart.iZ = piPosition[2];
    recPositionEnd.iX = piOldPosition[0];
    recPositionEnd.iY = piOldPosition[1];
    recPositionEnd.iZ = piOldPosition[2];
    recPositionStart.iY -= recSystemPostCollideHeights1A36F2.iPostCollideHeight;
    recPositionEnd.iY -= recSystemPostCollideHeights1A36F2.iPostCollideHeight;

    for (iListIndex = 0; iListIndex < iCollisionListCount1DDEE0; ++iListIndex)
    {
        pvList = CollisionListSegmentQuery((CollisionBlockRecord *)rgptrCollisionListIndex1DDCD8[iListIndex],
            &recPositionStart.iX,
            &recPositionEnd.iX,
            0);
        if (pvList != NULL && pvList != (CollisionList *)-1)
        {
            Log("GENERAL.LOG", "ValidateNode( 0x%p, 0x%p ) Exit, hit something", piPosition, piOldPosition);
            return FALSE;
        }
    }

    pvSphereRecord->recPosition.fltX = (float)piPosition[0];
    iRadius = piPosition[1] - pvPlayerObject->recSize.recMax.iY;
    pvSphereRecord->recPosition.fltY = (float)iRadius;
    pvSphereRecord->recPosition.fltZ = (float)piPosition[2];
    pvSphereRecord->recAngle.iZ = 0;
    pvSphereRecord->recAngle.iY = pvSphereRecord->recAngle.iZ;
    pvSphereRecord->recAngle.iX = pvSphereRecord->recAngle.iY;

    rgfltCollisionMatrix2BF95C[0] = 1.0f;
    rgfltCollisionMatrix2BF95C[1] = 0.0f;
    rgfltCollisionMatrix2BF95C[2] = 0.0f;
    rgfltCollisionMatrix2BF95C[3] = 0.0f;
    rgfltCollisionMatrix2BF95C[4] = 1.0f;
    rgfltCollisionMatrix2BF95C[5] = 0.0f;
    rgfltCollisionMatrix2BF95C[6] = 0.0f;
    rgfltCollisionMatrix2BF95C[7] = 0.0f;
    rgfltCollisionMatrix2BF95C[8] = 1.0f;
    pvCollisionMatrix2BF9C8 = rgfltCollisionMatrix2BF95C;

    for (iListIndex = 0; iListIndex < iCollisionListCount1DDEE0; ++iListIndex)
    {
        pvList = CollisionListQuery((CollisionBlockRecord *)rgptrCollisionListIndex1DDCD8[iListIndex],
            pvSphereRecord,
            0);
        if (pvList != NULL && pvList != (CollisionList *)-1)
        {
            Log("GENERAL.LOG", "ValidateNode( 0x%p, 0x%p ) Exit, hit something", piPosition, piOldPosition);
            return FALSE;
        }
    }

    for (iIndex = 0; iIndex < rgptrCollisionListIndex1DDCD8[COLLISION_PRECOLLIDE_MAX + COLLISION_PRECOLLIDE_MAX]; ++iIndex)
    {
        if (rgpvPreCollideSecondObject1DDA98[iIndex] == NULL && rgpvPreCollideSecondAnimation1DDBD8[iIndex] != NULL)
        {
            iRadius = (int)pvSphereRecord->rgSphere[0].fSize;
            if (SphereIntersectsAnimation(piPosition, iRadius, rgpvPreCollideSecondAnimation1DDBD8[iIndex]) != 0)
            {
                Log("GENERAL.LOG", "ValidateNode( 0x%p, 0x%p ) Exit, hit something", piPosition, piOldPosition);
                return FALSE;
            }
        }
    }

    Log("GENERAL.LOG", "ValidateNode( 0x%p, 0x%p ) Exit, validation OK", piPosition, piOldPosition);
    return TRUE;
}

// Address: 0x0007B597
// Address: 0x0007B597
int MeasureNodeSurfaceUnder(int *piPosition)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPoint recSegmentStart;
    IntPoint recSegmentEnd;
    SphereRecord recSphereRecord;
    CollisionList *pvList;
    IntPoint *precScapeRay;
    int iPostCollideHeight;
    int iBestDistance;
    int iHitHeight;
    int iSlopeClass;
    int iListIndex;
    int iEntryIndex;
#if defined(PORTED)
    int *pvColorKeySource;
    int iColorKey;
#endif

    iBestDistance = 0x10000;
    iPostCollideHeight = recSystemPostCollideHeights1A36F2.iPostCollideHeight;
    iNodeSurfaceKeyIndex1F2874 = 0;
    recSegmentStart.iX = piPosition[0];
    recSegmentEnd.iX = recSegmentStart.iX;
    recSegmentStart.iZ = piPosition[2];
    recSegmentEnd.iZ = recSegmentStart.iZ;
    recSegmentStart.iY = piPosition[1] - iPostCollideHeight;
    recSegmentEnd.iY = piPosition[1] + iPostCollideHeight;

    if (bWorldSystemOpen1A3671 != 0)
    {
        precScapeRay = ScapeRayFromPoint(recSegmentStart.iX, recSegmentStart.iZ);
        if ((float)recSegmentStart.iY > fltScapeHeight2009B4
            || (float)recSegmentEnd.iY >= fltScapeHeight2009B4)
        {
            if ((float)recSegmentStart.iY > fltScapeHeight2009B4)
            {
                iBestDistance = 0xFFFF;
            }
            else
            {
                iBestDistance = ((int)fltScapeHeight2009B4 - recSegmentStart.iY) * (0x1000000 / (2 * iPostCollideHeight)) >> 8;
            }

            iHitHeight = (int)fltScapeHeight2009B4;
            recSurfaceUnderBlock1EFC18.ptrSurfaceBlock = 0;
            recSurfaceUnderBlock1EFC18.recSurfaceNormal.iX = precScapeRay->iX;
            recSurfaceUnderBlock1EFC18.recSurfaceNormal.iY = precScapeRay->iY;
            recSurfaceUnderBlock1EFC18.recSurfaceNormal.iZ = precScapeRay->iZ;
            recSurfaceUnderBlock1EFC18.bSurfaceReadClass = SURFACE_READ_CLASS_OBJECT_POSITION;
            recSurfaceUnderBlock1EFC18.bSurfaceSlopeClass = (unsigned char)ClassifyScapeSlope(precScapeRay);
            ReadSurfaceAtPoint(piPosition[0], piPosition[2]);
            iNodeSurfaceKeyIndex1F2874 = iSurfaceState1FA8C0;
        }
    }

    for (iListIndex = 0; iListIndex < iCollisionListCount1DDEE0; iListIndex++)
    {
        pvList = CollisionListSegmentQuery((CollisionBlockRecord *)rgptrCollisionListIndex1DDCD8[iListIndex],
            &recSegmentStart.iX, &recSegmentEnd.iX, 0);
        if (pvList == NULL || pvList == (CollisionList *)-1)
        {
            continue;
        }

        for (iEntryIndex = 0; iEntryIndex < pvList->iHitCount; iEntryIndex++)
        {
            iSlopeClass = ClassifyScapeSlope(&pvList->rgEntry[iEntryIndex].recNormal);
            if (iSlopeClass != 4 && iSlopeClass != 2)
            {
                continue;
            }

            if (pvList->rgEntry[iEntryIndex].dwDistance >= (unsigned int)iBestDistance)
            {
                continue;
            }

            iBestDistance = (int)pvList->rgEntry[iEntryIndex].dwDistance;
            iHitHeight = pvList->rgEntry[iEntryIndex].recPosition.iY;
            recSurfaceUnderBlock1EFC18.ptrSurfaceBlock = rgptrCollisionListIndex1DDCD8[iListIndex];
            recSurfaceUnderBlock1EFC18.recSurfaceNormal = pvList->rgEntry[iEntryIndex].recNormal;
            recSurfaceUnderBlock1EFC18.bSurfaceReadClass = SURFACE_READ_CLASS_MEASURED_HEIGHT;
            recSurfaceUnderBlock1EFC18.bSurfaceSlopeClass = (unsigned char)iSlopeClass;
#if defined(PORTED)
            pvColorKeySource = (int *)(intptr_t)pvList->rgEntry[iEntryIndex].recNormal.iX + 1;
            if ((uintptr_t)pvColorKeySource < (uintptr_t)&rec3dfxTextureList2CA2C4.rgRecords[0]
                || (uintptr_t)pvColorKeySource > (uintptr_t)&rec3dfxTextureList2CA2C4.rgRecords[FXTEX_RECORD_COUNT - 1])
            {
                iColorKey = 0;
            }
            else
            {
                iColorKey = GetTextureRecordPaletteColorKey(*pvColorKeySource);
            }

            iNodeSurfaceKeyIndex1F2874 = FindSurfaceKeyIndexBySurfaceColor(iColorKey & 0xFFFF);
#else
            iNodeSurfaceKeyIndex1F2874 = FindSurfaceKeyIndexBySurfaceColor(
                GetTextureRecordPaletteColorKey(
                    *(int *)((char *)(intptr_t)pvList->rgEntry[iEntryIndex].recNormal.iX + 2)) & 0xFFFF);
#endif
        }
    }

    if (iBestDistance == 0x10000)
    {
        recSphereRecord.recPosition.fltX = (float)piPosition[0];
        recSphereRecord.recPosition.fltY = (float)piPosition[1];
        recSphereRecord.recPosition.fltZ = (float)piPosition[2];
        recSphereRecord.recAngle.iZ = 0;
        recSphereRecord.recAngle.iY = recSphereRecord.recAngle.iZ;
        recSphereRecord.recAngle.iX = recSphereRecord.recAngle.iY;
        recSphereRecord.iNumberOfSpheres = 1;
        recSphereRecord.rgSphere[0].fSize = 15.0f;
        recSphereRecord.rgSphere[0].recCentre.fltX = 0.0f;
        recSphereRecord.rgSphere[0].recCentre.fltY = -10.0f;
        recSphereRecord.rgSphere[0].recCentre.fltZ = 0.0f;

        rgfltCollisionMatrix2BF95C[0] = 1.0f;
        rgfltCollisionMatrix2BF95C[1] = 0.0f;
        rgfltCollisionMatrix2BF95C[2] = 0.0f;
        rgfltCollisionMatrix2BF95C[3] = 0.0f;
        rgfltCollisionMatrix2BF95C[4] = 1.0f;
        rgfltCollisionMatrix2BF95C[5] = 0.0f;
        rgfltCollisionMatrix2BF95C[6] = 0.0f;
        rgfltCollisionMatrix2BF95C[7] = 0.0f;
        rgfltCollisionMatrix2BF95C[8] = 1.0f;
        pvCollisionMatrix2BF9C8 = rgfltCollisionMatrix2BF95C;

        for (iListIndex = 0; iListIndex < iCollisionListCount1DDEE0; iListIndex++)
        {
            pvList = CollisionListQuery((CollisionBlockRecord *)rgptrCollisionListIndex1DDCD8[iListIndex],
                &recSphereRecord, 0);
            if (pvList == NULL || pvList == (CollisionList *)-1)
            {
                continue;
            }

            for (iEntryIndex = 0; iEntryIndex < pvList->iHitCount; iEntryIndex++)
            {
                iSlopeClass = ClassifyScapeSlope(&pvList->rgEntry[iEntryIndex].recNormal);
                if (iSlopeClass == 1)
                {
                    continue;
                }

                recSurfaceUnderBlock1EFC18.ptrSurfaceBlock = rgptrCollisionListIndex1DDCD8[iListIndex];
                recSurfaceUnderBlock1EFC18.recSurfaceNormal = pvList->rgEntry[iEntryIndex].recNormal;
                recSurfaceUnderBlock1EFC18.bSurfaceReadClass = SURFACE_READ_CLASS_MEASURED_HEIGHT;
                recSurfaceUnderBlock1EFC18.bSurfaceSlopeClass = (unsigned char)iSlopeClass;
                recSurfaceUnderBlock1EFC18.iSurfaceHeight = piPosition[1];
                return piPosition[1];
            }
        }

        recSurfaceUnderBlock1EFC18.ptrSurfaceBlock = 0;
        recSurfaceUnderBlock1EFC18.bSurfaceReadClass = SURFACE_READ_CLASS_NONE;
        recSurfaceUnderBlock1EFC18.bSurfaceSlopeClass = 0;
        recSurfaceUnderBlock1EFC18.iSurfaceHeight = 0xF8000000;
    }
    else
    {
        recSurfaceUnderBlock1EFC18.iSurfaceHeight = iHitHeight;
    }

    return recSurfaceUnderBlock1EFC18.iSurfaceHeight;
}

