
#include "redguard.h"
#include "fileio.h"
#include "heapman.h"
#include "ini.h"
#include "logbook.h"
#include "main.h"
#include "memory.h"
#include "mnumain.h"
#include "system.h"
#include <io.h>
#include <stdio.h>
#include <string.h>

#include "3dfx.h"
#include "3dlib.h"
#include "andyvid.h"
#include "bsfile5.h"
#include "camera.h"
#include "control.h"
#include "fxlights.h"
#include "fxtex.h"
#include "keyboard.h"
#include "mnuinv.h"
#include "object.h"
#include "rtx.h"
#include "savegame.h"
#include "speed.h"
#include "world.h"
#include "xngine.h"

#include "DosEmulation.h"
#include "WatcomEmulation.h"
#include "KeyboardEmulation.h"

// Address: 0x00204994
int rgiLogBookLabelTable204994[LOGBOOK_LOGGED_LABEL_COUNT];

// Address: 0x00204FE4
ScrollWindowState204FE4 recScrollWindowState204FE4;

// Address: 0x001A746F
ScrollArtBlock rgScrollArtBlocks1A746F[2] =
{
    {
        "SCROLL.3D",
        { -324, -212, 362 },
        { 0, 512, 0 },
        NULL,
        { 0 },
    },
    {
        "SCROLL.3D",
        { -324, 200, 362 },
        { 0, 512, 0 },
        NULL,
        { 0 },
    },
};

// Address: 0x001A746E
char bLogBookCharacter1A746E = '7';

// Address: 0x00194DFF
char strLogEntry194DFF[0xA] = "Log Entry";

// Address: 0x00204FD4
LogBookEntry *ptrLogBookFirstEntry204FD4;

// Address: 0x00204FD8
int iScrollHeight204FD8;

// Address: 0x00204FDC
LogBookEntry *ptrFirstVisible204FDC;

// Address: 0x00204FE0
int iScrollOffset204FE0;

// Address: 0x000C6CF6
int OpenScrollWindow(void)
{
    LOG_INCOMPLETE_FUNCTION()

    recScrollWindowState204FE4.pvBitmaps = OpenBitmap("SYSTEM\\SCROLL.GXA", rgbStartupPalette201FB8);
    recScrollWindowState204FE4.iX = ReadIniFileInt("SYSTEM.INI", "system", "logbook_xco");
    recScrollWindowState204FE4.iY = ReadIniFileInt("SYSTEM.INI", "system", "logbook_yco");
    return recScrollWindowState204FE4.iY;
}

// Address: 0x000C6D51
void CloseScrollWindow(void)
{
    LOG_INCOMPLETE_FUNCTION()

    FreeLinkedChain(recScrollWindowState204FE4.pvBitmaps);
    recScrollWindowState204FE4.pvBitmaps = 0;
}

// Address: 0x000C6D7A
static int IsLogBookEntryWritten(int iLabel)
{
    LOG_INCOMPLETE_FUNCTION()

    int iIndex;

    for (iIndex = 0; iIndex < LOGBOOK_LOGGED_LABEL_COUNT; iIndex++)
    {
        if (rgiLogBookLabelTable204994[iIndex] == 0)
        {
            rgiLogBookLabelTable204994[iIndex] = iLabel;
            return FALSE;
        }

        if (rgiLogBookLabelTable204994[iIndex] == iLabel)
        {
            return TRUE;
        }
    }

    return FALSE;
}

// Address: 0x000C6DFB
intptr_t addlog(ObjectRecord *pvObject, int iLabel)
{
    LOG_INCOMPLETE_FUNCTION()

    RtxEntry *pvRtxEntry;

    (void)pvObject;

    if (IsLogBookEntryWritten(iLabel) == FALSE)
    {
        pvRtxEntry = GetRtx(iLabel);

        if (pvRtxEntry != NULL)
        {
            WriteLogBookEntry(pvRtxEntry->strText);
        }
    }

    return 0;
}

// Address: 0x000C6F2F
int DeleteLogBookFile(void)
{
    LOG_INCOMPLETE_FUNCTION()

    return unlink("LOGBOOK.TXT");
}

// Address: 0x000C6F4E
int CopyLogBookToSaveGame(char *strSaveGamePath)
{
    LOG_INCOMPLETE_FUNCTION()

    if (pvSaveGameText1A6DBF == NULL)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "logbook.c");
        SysExit(116);
    }

    sprintf(pvSaveGameText1A6DBF, "%s\\%s", strSaveGamePath, "LOGBOOK.TXT");

    return FileCopy("LOGBOOK.TXT", pvSaveGameText1A6DBF);
}

// Address: 0x000C6FC2
int CopyLogBookFromSaveGame(char *strSaveGamePath)
{
    LOG_INCOMPLETE_FUNCTION()

    if (pvSaveGameText1A6DBF == NULL)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "logbook.c");
        SysExit(116);
    }

    sprintf(pvSaveGameText1A6DBF, "%s\\%s", strSaveGamePath, "LOGBOOK.TXT");

    return FileCopy(pvSaveGameText1A6DBF, "LOGBOOK.TXT");
}

// Address: 0x000C7035
// Address: 0x000C7035
void ScrollWindowFrame()
{
    LOG_INCOMPLETE_FUNCTION()

    BitmapEntry *pvBitmap;
    int iTotalBitmaps;

    if (recScrollWindowState204FE4.iLineCount != 0)
    {
        pvBitmap = recScrollWindowState204FE4.pvBitmaps->rgpChainEntries[recScrollWindowState204FE4.iIndex];
        BlitBitmap((int16_t)recScrollWindowState204FE4.iX, (int16_t)recScrollWindowState204FE4.iY, pvBitmap);

        iTotalBitmaps = recScrollWindowState204FE4.pvBitmaps->iTotalBitmaps;
        recScrollWindowState204FE4.iIndex++;
        if (iTotalBitmaps <= recScrollWindowState204FE4.iIndex)
        {
            recScrollWindowState204FE4.iIndex = 0;
        }

        recScrollWindowState204FE4.iLineCount--;
    }
}

// Address: 0x00195AD4
static char rgchChunkTag[CHUNK_TAG_BUFFER_LENGTH];

// Address: 0x000CAC70
int ReadChunkFileIndex(FILE *file)
{
    LOG_INCOMPLETE_FUNCTION()

    int iFilePosition;
    int iChunkPosition;
    int iChunkCount;

    iFilePosition = ftell(file);
    memset(rgchChunkTag, 0, CHUNK_TAG_LENGTH + 1);
    fseek(file, -CHUNK_INDEX_LENGTH, SEEK_END);
    ReadBlock(rgchChunkTag, CHUNK_TAG_LENGTH, file);
    if (stricmp(rgchChunkTag, CHUNK_FILE_TAG) == 0)
    {
        iChunkPosition = ReadFileInt(file);
        iChunkCount = ReadFileInt(file);
        fseek(file, iChunkPosition, SEEK_SET);
        return iChunkCount;
    }

    fseek(file, iFilePosition, SEEK_SET);
    return 0;
}

// Address: 0x000CADA0
RtxChunk *ReadChunkFile(char *strFileName)
{
    LOG_INCOMPLETE_FUNCTION()

    FILE *file;
    RtxChunk *pChunk;
    RtxChunk *pChunkList;
    int iChunkCount;

    if (strFileName == NULL || *strFileName == 0)
    {
        return NULL;
    }

    file = fopenRedguard(strFileName, "rb");
    if (file == NULL)
    {
        return NULL;
    }

    iChunkCount = ReadChunkFileIndex(file);
    if (iChunkCount <= 0)
    {
        CloseFile(file);
        return NULL;
    }

    pChunkList = NULL;
    while (--iChunkCount != -1)
    {
        pChunk = (RtxChunk *)AllocateMemoryChecked(sizeof(RtxChunk), 0);
        memset(pChunk, 0, sizeof(RtxChunk));
        pChunk->pNext = pChunkList;
        pChunkList = pChunk;
        ReadBlock(pChunk->strTag, CHUNK_TAG_LENGTH, file);
        pChunk->iPosition09 = ReadFileInt(file);
        pChunk->iValue0D = ReadFileInt(file);
    }

    CloseFile(file);
    return pChunkList;
}

// Address: 0x000C70AF
int ReadLogBookEntries()
{
    LOG_INCOMPLETE_FUNCTION()

    FILE *file;
    LogBookEntry *ptrEntry;
    LogBookEntry *ptrPreviousEntry;
    int iFileSize;
    int iPosition;
    int iCharacterIndex;

    FreeLogBookEntries();

    file = fopenRedguard("LOGBOOK.TXT", "rb");
    if (file == NULL)
    {
        return FALSE;
    }

    iFileSize = FileSize(file) + 1;
    strsCommandLineSwitches[0] = AllocateMemory(iFileSize);

    if (strsCommandLineSwitches[0] == NULL)
    {
        CloseFile(file);
        return FALSE;
    }

    memset(strsCommandLineSwitches[0], 0, iFileSize);
    ReadBlock(strsCommandLineSwitches[0], iFileSize, file);
    CloseFile(file);

    for (iCharacterIndex = 0; iCharacterIndex < iFileSize; iCharacterIndex++)
    {
        if (strsCommandLineSwitches[0][iCharacterIndex] == '\r' || strsCommandLineSwitches[0][iCharacterIndex] == '\n')
        {
            strsCommandLineSwitches[0][iCharacterIndex] = 0;
        }
    }

    iPosition = 0;
    ptrPreviousEntry = NULL;

    while (iPosition < iFileSize)
    {
        ptrEntry = (LogBookEntry *)AllocateMemory(sizeof(LogBookEntry));

        if (ptrPreviousEntry != NULL)
        {
            ptrPreviousEntry->ptrNext = ptrEntry;
            ptrEntry->ptrPrev = ptrPreviousEntry;
        }
        else
        {
            ptrLogBookFirstEntry204FD4 = ptrEntry;
            ptrEntry->ptrPrev = NULL;
        }

        ptrEntry->ptrNext = NULL;
        ptrPreviousEntry = ptrEntry;

        if (strsCommandLineSwitches[0][iPosition + 1] == ',')
        {
            ptrEntry->bCharacter = (char)atoi_(&strsCommandLineSwitches[0][iPosition]);
            iPosition += 2;
        }
        else
        {
            ptrEntry->bCharacter = (char)atoi_(&bLogBookCharacter1A746E);
        }

        ptrEntry->strText = &strsCommandLineSwitches[0][iPosition];
        iPosition += (int)strlen(&strsCommandLineSwitches[0][iPosition]);

        if (pvSaveGameText1A6DBF == NULL)
        {
            dwSourceCodeLineNumber = __LINE__;
            strcpy(strSourceCodeFile, "logbook.c");
            SysExit(116);
        }

        ptrEntry->iHeight = 12 * BreakTextLines(pvSaveGameText1A6DBF, ptrEntry->strText, 65, '\n') + 8;

        while (strsCommandLineSwitches[0][iPosition] == 0 && iPosition < iFileSize)
        {
            iPosition++;
        }
    }

    return TRUE;
}

// Address: 0x000C6E52
void WriteLogBookEntry(char *strText)
{
    LOG_INCOMPLETE_FUNCTION()

    FILE *file;
    char strLine[4];

    file = fopenRedguard("LOGBOOK.TXT", "ab");

    if (file != NULL)
    {
        sprintf(strLine, "%c,", bLogBookCharacter1A746E);
        fwrite(strLine, strlen(strLine), 1, file);
        fwrite(strText, strlen(strText), 1, file);
        sprintf(strLine, "\r\n");
        fwrite(strLine, strlen(strLine), 1, file);
        CloseFile(file);

        if (recScrollWindowState204FE4.iLineCount == 0)
        {
            recScrollWindowState204FE4.iLineCount = recScrollWindowState204FE4.pvBitmaps->iTotalBitmaps;
            recScrollWindowState204FE4.iIndex = 0;
        }
    }
}

// Address: 0x000C72CE
void FreeLogBookEntries()
{
    LOG_INCOMPLETE_FUNCTION()

    LogBookEntry *ptrEntry;
    LogBookEntry *ptrNextEntry;

    if (ptrLogBookFirstEntry204FD4 != NULL)
    {
        for (ptrEntry = ptrLogBookFirstEntry204FD4; ptrEntry != NULL; ptrEntry = ptrNextEntry)
        {
            ptrNextEntry = ptrEntry->ptrNext;
            FreeMemory(ptrEntry);
        }

        FreeMemory(strsCommandLineSwitches[0]);
        strsCommandLineSwitches[0] = NULL;
        ptrLogBookFirstEntry204FD4 = NULL;
    }
}

// Address: 0x000C7332
LogBookEntry *CalculateLogBookScrollHeight()
{
    LOG_INCOMPLETE_FUNCTION()

    LogBookEntry *ptrEntry;
#if defined(PORTED)
    LogBookEntry *ptrLastEntry = NULL;
#else
    LogBookEntry *ptrLastEntry;
#endif
    int iRemainingHeight;


    ptrEntry = ptrLogBookFirstEntry204FD4;
    iScrollHeight204FD8 = 0;

    while (ptrEntry != NULL)
    {
        iScrollHeight204FD8 += ptrEntry->iHeight;
        ptrLastEntry = ptrEntry;
        ptrEntry = ptrEntry->ptrNext;
    }

    iScrollHeight204FD8 -= 340;

    if (iScrollHeight204FD8 < 0)
    {
        iScrollHeight204FD8 = 0;
    }

    iScrollOffset204FE0 = iScrollHeight204FD8;
    iRemainingHeight = 340;
    ptrEntry = ptrLastEntry;

    while (iRemainingHeight != 0 && ptrEntry != NULL)
    {
        iRemainingHeight -= ptrEntry->iHeight;
        ptrEntry = ptrEntry->ptrPrev;
    }

    if (ptrEntry != NULL)
    {
        ptrFirstVisible204FDC = ptrEntry;
        return ptrEntry;
    }

    ptrFirstVisible204FDC = ptrLogBookFirstEntry204FD4;
    return ptrLogBookFirstEntry204FD4;
}

// Address: 0x000C73ED
void ShowLogBookScreen()
{
    LOG_INCOMPLETE_FUNCTION()

    FontBlock **ppMenuFontTable;
    BitmapEntry *ptrChain;
    LogBookEntry *ptrEntry;
    ScrollArtBlock *ptrArtBlock;
    IncompleteLightRecord recLightRecord;
    int iResolution;
    IntPoint recSavedCamera;
#if defined(PORTED)
    int iLastTick = 0;
#else
    int iLastTick;
#endif
    int iY;
    int iLineCount;
    int iLineIndex;
    int iTextOffset;
    int iBlockIndex;
    unsigned char bRedrawFlag;

    ppMenuFontTable = (FontBlock **)&pvRedSelFont;
    iResolution = -1;

    if (recKeyboardData2055C0.rgKeyState[rgInventoryKeys1A6DCD[4]] == 0)
    {
        return;
    }

    recKeyboardData2055C0.rgKeyState[rgInventoryKeys1A6DCD[4]] = 0;
    SaveFrameTimingState();

    if (ReadLogBookEntries() == 0)
    {
        return;
    }

    CalculateLogBookScrollHeight();
    ptrChain = OpenBitmap("SYSTEM\\LOGPAPER.GXA", rgbStartupPalette201FB8);
    iMenuSavedTextureGroup1A6DBB = iTextureGroup1A824C;
    SetTextScale(1, 1);
    SetPalette(1);
    OpenTextFonts();
    pvTextFont1A2DE5->pvNextFont->recScale.wY = 200;
    pvSelTextFont1A2DED->pvNextFont->recScale.wY = 255;
    iTextureGroup1A824C = 30;
    Set3dfxAmbientColor(64.0f, 64.0f, 64.0f);
    LoadPalette(rgbStartupPalette201FB8, 5);
    OpenCommonROB("MENU.ROB");
    PushTextState(ppMenuFontTable[ptrLogBookFirstEntry204FD4->bCharacter]->pvNextFont, 1, 0, strTextBuffer200CB8);
    pvTextBuffer2006A0 = NULL;
    iSystemDisableText = 0;

    for (iBlockIndex = 0; iBlockIndex < 2; iBlockIndex++)
    {
        ptrArtBlock = &rgScrollArtBlocks1A746F[iBlockIndex];
        ptrArtBlock->pvSubBlock = GetResourceSubBlockByName(MakeArtPath(ptrArtBlock->strName));
        InitAnimationRecord(&ptrArtBlock->recAnimation);
        ptrArtBlock->recAnimation.pvSubBlock = ptrArtBlock->pvSubBlock;
        ptrArtBlock->recAnimation.recPosition.fltX = (float)ptrArtBlock->recPosition.iX;
        ptrArtBlock->recAnimation.recPosition.fltY = (float)ptrArtBlock->recPosition.iY;
        ptrArtBlock->recAnimation.recPosition.fltZ = (float)ptrArtBlock->recPosition.iZ;
        ptrArtBlock->recAnimation.recAngle.iX = ptrArtBlock->recInitAngle.iX;
        ptrArtBlock->recAnimation.recAngle.iY = ptrArtBlock->recInitAngle.iY;
        ptrArtBlock->recAnimation.recAngle.iZ = ptrArtBlock->recInitAngle.iZ;
        ptrArtBlock->recAnimation.iFlags = 0;
    }

    recSavedCamera.iX = (int)rec3dfxCameraPosition2CA268.recPosition.fltX;
    recSavedCamera.iY = (int)rec3dfxCameraPosition2CA268.recPosition.fltY;
    recSavedCamera.iZ = (int)rec3dfxCameraPosition2CA268.recPosition.fltZ;
    rec3dfxCameraPosition2CA268.recPosition.fltZ = 0.0f;
    rec3dfxCameraPosition2CA268.recPosition.fltY = rec3dfxCameraPosition2CA268.recPosition.fltZ;
    rec3dfxCameraPosition2CA268.recPosition.fltX = rec3dfxCameraPosition2CA268.recPosition.fltY;
    BindTextures();
    bMenuFadeRestore = TRUE;

    recXngineSunAngle1A6F0D.iAngle = rgWorldData1E05B8[1].iSunAngle;
    recXngineSunAngle1A6F0D.iSkew = rgWorldData1E05B8[1].iSunSkew;
    recXngineSunColor1A6F29.recColor.fltRed = (float)rgWorldData1E05B8[1].recSunColor.iRed;
    recXngineSunColor1A6F29.recColor.fltGreen = (float)rgWorldData1E05B8[1].recSunColor.iGreen;
    recXngineSunColor1A6F29.recColor.fltBlue = (float)rgWorldData1E05B8[1].recSunColor.iBlue;
    recXngineSunDirection1A365D.iX = (int)(rgflt3dfxAngleTable2BF9E4[recXngineSunAngle1A6F0D.iAngle] * 16000.0f);
    recXngineSunDirection1A365D.iY = (int)(rgflt3dfxCosTable1A7E00[recXngineSunAngle1A6F0D.iAngle] * 16000.0f);
    recXngineSunDirection1A365D.iZ = (int)(rgflt3dfxAngleTable2BF9E4[recXngineSunAngle1A6F0D.iSkew] * 16000.0f);
    SetLightDirection((float)recXngineSunDirection1A365D.iX, (float)recXngineSunDirection1A365D.iY,
        (float)recXngineSunDirection1A365D.iZ, recXngineSunColor1A6F29.recColor.fltRed,
        recXngineSunColor1A6F29.recColor.fltGreen, recXngineSunColor1A6F29.recColor.fltBlue);

    recLightRecord.recPosition.iX = -390;
    recLightRecord.recPosition.iY = 230;
    recLightRecord.recPosition.iZ = 600;
    recLightRecord.recColor.wRed = 255;
    recLightRecord.recColor.wGreen = 255;
    recLightRecord.recColor.wBlue = 255;
    recLightRecord.wRadius = 0x1900;
    bRedrawFlag = TRUE;

    while (1)
    {
        ReadMovementKeys();
        ReadModifierKeys();
        bRedrawFlag = FALSE;

        while (iLastTick == (int)Dos_GetTimerTick())
        {
            ;
        }
        iLastTick = (int)Dos_GetTimerTick();

        BuildCameraMatrix(0, 0, 0, rgflt3dfxCameraMatrix2C2208);
        SetupSceneFog();
        ClearRenderCounters();
        SetPalette(5);

        if (iScrollOffset204FE0 != 0)
        {
            iY = -(iScrollOffset204FE0 % 480);
            BlitBitmap(0, (int16_t)iY, ptrChain);
            iY += 480;
            BlitBitmap(0, (int16_t)iY, ptrChain);
        }
        else
        {
            BlitBitmap(0, 0, ptrChain);
        }

        iY = 70 - iScrollOffset204FE0;

        for (ptrEntry = ptrLogBookFirstEntry204FD4; ptrEntry != NULL; ptrEntry = ptrEntry->ptrNext)
        {
            pvTextFont2006A4 = ppMenuFontTable[ptrEntry->bCharacter]->pvNextFont;

            if (pvSaveGameText1A6DBF == NULL)
            {
                dwSourceCodeLineNumber = __LINE__;
                strcpy(strSourceCodeFile, "logbook.c");
                SysExit(116);
            }

            iLineCount = BreakTextLines(pvSaveGameText1A6DBF, ptrEntry->strText, 65, 0);
            iTextOffset = 0;
            SetPalette(1);

            for (iLineIndex = 0; iLineIndex < iLineCount; iLineIndex++)
            {
                if (iY >= 0)
                {
                    PrintText(30, iY, "%s", pvSaveGameText1A6DBF + iTextOffset);
                }

                iTextOffset += (int)strlen(pvSaveGameText1A6DBF + iTextOffset) + 1;
                iY += 12;
            }

            iY += 8;
        }

        SetPalette(5);

        recLightRecord.recPosition.iX = -390;
        PushLightRecord(&recLightRecord, 0);
        recLightRecord.recPosition.iX = 390;
        PushLightRecord(&recLightRecord, 0);

        for (iBlockIndex = 0; iBlockIndex < 2; iBlockIndex++)
        {
            ptrArtBlock = &rgScrollArtBlocks1A746F[iBlockIndex];
            ptrArtBlock->recAnimation.recAngle.iX &= 0x7FF;
            ptrArtBlock->recAnimation.recAngle.iY &= 0x7FF;
            ptrArtBlock->recAnimation.recAngle.iZ &= 0x7FF;
            SetIdentityMatrix(ptrArtBlock->recAnimation.rgfltMatrix2C);
            RotateMatrixY(ptrArtBlock->recAnimation.rgfltMatrix2C, ptrArtBlock->recAnimation.recAngle.iY);
            RotateMatrixX(ptrArtBlock->recAnimation.rgfltMatrix2C, ptrArtBlock->recAnimation.recAngle.iX);
            RotateMatrixZ(ptrArtBlock->recAnimation.rgfltMatrix2C, ptrArtBlock->recAnimation.recAngle.iZ);
            DrawAnimationFrame(&ptrArtBlock->recAnimation, 0);
        }

        if (FlushRenderBuffer(2) != 0)
        {
            FlushRenderBuffer(2);
        }

        if (bMenuFadeRestore != 0)
        {
            bMenuFadeRestore = 0;
        }

        if (recControlKeys1AF260.iCommandKeyCState != 0)
        {
            recControlKeys1AF260.iCommandKeyCState = 0;
            memset(strLoadGamePrompt, 0, 0x80);

            if (CaptureMenuText(strLogEntry194DFF, strLoadGamePrompt, 64) != 0)
            {
                bLogBookCharacter1A746E = '9';
                WriteLogBookEntry(strLoadGamePrompt);
                bLogBookCharacter1A746E = '7';

                if (ReadLogBookEntries() == 0)
                {
                    return;
                }

                CalculateLogBookScrollHeight();
            }

            pvTextBuffer2006A0 = NULL;
            bRedrawFlag = TRUE;
        }

        if (recKeyboardData2055C0.rgKeyState[71] != 0)
        {
            iScrollOffset204FE0 = 0;
            bRedrawFlag = TRUE;
        }

        if (recKeyboardData2055C0.rgKeyState[79] != 0)
        {
            iScrollOffset204FE0 = iScrollHeight204FD8;
            bRedrawFlag = TRUE;
        }

        if (recKeyboardData2055C0.rgKeyState[73] != 0)
        {
            recControlKeys1AF260.iBackward = 1;
            recControlKeys1AF260.iCommandKeyAState = recControlKeys1AF260.iBackward;
        }

        if (recKeyboardData2055C0.rgKeyState[81] != 0)
        {
            recControlKeys1AF260.iForward = 1;
            recControlKeys1AF260.iCommandKeyAState = recControlKeys1AF260.iForward;
        }

        if (recControlKeys1AF260.iBackward != 0 && iScrollOffset204FE0 != 0)
        {
            if (recControlKeys1AF260.iCommandKeyAState != 0)
            {
                iScrollOffset204FE0 -= 50;
            }
            else
            {
                iScrollOffset204FE0 -= 10;
            }

            if (iScrollOffset204FE0 < 0)
            {
                iScrollOffset204FE0 = 0;
            }

            bRedrawFlag = TRUE;

            for (iBlockIndex = 0; iBlockIndex < 2; iBlockIndex++)
            {
                ptrArtBlock = &rgScrollArtBlocks1A746F[iBlockIndex];

                if (recControlKeys1AF260.iCommandKeyAState != 0)
                {
                    ptrArtBlock->recAnimation.recAngle.iZ = (int)((double)ptrArtBlock->recAnimation.recAngle.iZ - 100.0);
                }
                else
                {
                    ptrArtBlock->recAnimation.recAngle.iZ = (int)((double)ptrArtBlock->recAnimation.recAngle.iZ - 20.0);
                }
            }
        }

        if (recControlKeys1AF260.iForward != 0 && iScrollOffset204FE0 < iScrollHeight204FD8)
        {
            if (recControlKeys1AF260.iCommandKeyAState != 0)
            {
                iScrollOffset204FE0 += 50;
            }
            else
            {
                iScrollOffset204FE0 += 10;
            }

            if (iScrollOffset204FE0 >= iScrollHeight204FD8)
            {
                iScrollOffset204FE0 = iScrollHeight204FD8;
            }

            bRedrawFlag = TRUE;

            for (iBlockIndex = 0; iBlockIndex < 2; iBlockIndex++)
            {
                ptrArtBlock = &rgScrollArtBlocks1A746F[iBlockIndex];

                if (recControlKeys1AF260.iCommandKeyAState != 0)
                {
                    ptrArtBlock->recAnimation.recAngle.iZ = (int)((double)ptrArtBlock->recAnimation.recAngle.iZ + 100.0);
                }
                else
                {
                    ptrArtBlock->recAnimation.recAngle.iZ = (int)((double)ptrArtBlock->recAnimation.recAngle.iZ + 20.0);
                }
            }
        }

        if (recKeyboardData2055C0.rgKeyState[rgInventoryKeys1A6DCD[4]] != 0 || recKeyboardData2055C0.rgKeyState[1] != 0 || recControlKeys1AF260.iCommandKeyDState != 0)
        {
            break;
        }

        RefreshVideo(1);
    }

    while (recKeyboardData2055C0.rgKeyState[1] != 0)
    {
#if defined(PORTED)
            Keyboard_Pump();
            delay(1);
#endif
        ;
    }

    while (recKeyboardData2055C0.rgKeyState[rgInventoryKeys1A6DCD[4]] != 0)
    {
#if defined(PORTED)
            Keyboard_Pump();
            delay(1);
#endif
        ;
    }

    while (recControlKeys1AF260.iCommandKeyDState != 0)
    {
#if defined(PORTED)
            Keyboard_Pump();
            delay(1);
#endif
        ReadModifierKeys();
    }

    bKeyboardDataFlag1A79AB = 0;
    CloseOpenedResourceSubBlock(ptrArtBlock->pvSubBlock);
    ptrArtBlock->pvSubBlock = NULL;
    FreeLinkedChain(ptrChain);
    ClearTextureGroup(30);
    CloseTextFonts();
    iTextureGroup1A824C = iMenuSavedTextureGroup1A6DBB;
    SetTextScale(rec3dfxTextScalePair2006F8.iTextScaleA, rec3dfxTextScalePair2006F8.iTextScaleB);
    BindTextures();
    CloseCommonROB();
    PopTextState();
    FreeLogBookEntries();

    if (wMenuHiRes1F9C12 != 0 && iResolution != -1)
    {
        SwitchScreenMode(iResolution);
    }

    iXngineScreenScale = ReadIniFileInt("SYSTEM.INI", "xngine", "screen_scale");
    SetScreenSize(iScreenResolution, iXngineScreenScale);
    rec3dfxCameraPosition2CA268.recPosition.fltX = (float)recSavedCamera.iX;
    rec3dfxCameraPosition2CA268.recPosition.fltY = (float)recSavedCamera.iY;
    rec3dfxCameraPosition2CA268.recPosition.fltZ = (float)recSavedCamera.iZ;
    iXngineAmbientLightSHL8 = iXngineAmbientLight << 8;
    SetPalette(iPaletteNumber1A6E82);
    Set3dfxAmbientColor(recMenuAmbientColor1A6EF1.recColor.fltRed, recMenuAmbientColor1A6EF1.recColor.fltGreen,
        recMenuAmbientColor1A6EF1.recColor.fltBlue);

    recXngineSunAngle1A6F0D.iAngle = rgWorldData1E05B8[recWorldLoadState1A3F58.iWorldNumber].iSunAngle;
    recXngineSunAngle1A6F0D.iSkew = rgWorldData1E05B8[recWorldLoadState1A3F58.iWorldNumber].iSunSkew;
    recXngineSunColor1A6F29.recColor.fltRed = (float)rgWorldData1E05B8[recWorldLoadState1A3F58.iWorldNumber].recSunColor.iRed;
    recXngineSunColor1A6F29.recColor.fltGreen = (float)rgWorldData1E05B8[recWorldLoadState1A3F58.iWorldNumber].recSunColor.iGreen;
    recXngineSunColor1A6F29.recColor.fltBlue = (float)rgWorldData1E05B8[recWorldLoadState1A3F58.iWorldNumber].recSunColor.iBlue;
    recXngineSunDirection1A365D.iX = (int)(rgflt3dfxAngleTable2BF9E4[recXngineSunAngle1A6F0D.iAngle] * 16000.0f);
    recXngineSunDirection1A365D.iY = (int)(rgflt3dfxCosTable1A7E00[recXngineSunAngle1A6F0D.iAngle] * 16000.0f);
    recXngineSunDirection1A365D.iZ = (int)(rgflt3dfxAngleTable2BF9E4[recXngineSunAngle1A6F0D.iSkew] * 16000.0f);
    SetLightDirection((float)recXngineSunDirection1A365D.iX, (float)recXngineSunDirection1A365D.iY,
        (float)recXngineSunDirection1A365D.iZ, recXngineSunColor1A6F29.recColor.fltRed,
        recXngineSunColor1A6F29.recColor.fltGreen, recXngineSunColor1A6F29.recColor.fltBlue);

    recScrollWindowState204FE4.iLineCount = 0;
    RestoreFrameTimingState();
}
