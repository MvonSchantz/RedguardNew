
#include "redguard.h"
#include "fileio.h"
#include "savegame.h"

#include "3dfx.h"
#include "3dobjman.h"
#include "andyvid.h"
#include "bsfile5.h"
#include "camera.h"
#include "candle.h"
#include "collide.h"
#include "collide2.h"
#include "combat.h"
#include "compass.h"
#include "console.h"
#include "control.h"
#include "dialog.h"
#include "disk.h"
#include "flags.h"
#include "fxtex.h"
#include "gentask.h"
#include "heapman.h"
#include "ini.h"
#include "item.h"
#include "log.h"
#include "logbook.h"
#include "main.h"
#include "map.h"
#include "mapfam.h"
#include "memory.h"
#include "mnuinv.h"
#include "mnumain.h"
#include "mprintf.h"
#include "node.h"
#include "parse.h"
#include "physics.h"
#include "player.h"
#include "rai.h"
#include "rope.h"
#include "rtx.h"
#include "saveobj.h"
#include "session.h"
#include "smacker.h"
#include "speed.h"
#include "system.h"
#include "task.h"
#include "transfer.h"
#include "usermark.h"
#include "world.h"
#include "xngine.h"
#include "WatcomEmulation.h"
#include "windows.h"
#include "io.h"
#include "sys/stat.h"
#include "direct.h"

char *strSaveGameVersion = "1.31";

// Address: 0x001A3987
int iSavedGameSlot = -1;

// Address: 0x001A398F
char *pvSavedGameText1A398F;

static char strsPathSAVEGAMEBuffer[130];
char *strPathSAVEGAME = strsPathSAVEGAMEBuffer;

static char strsSaveGamePathBuffer[130];
char *strSaveGamePath = strsSaveGamePathBuffer;

static char strSaveGameSlotSuffix[130];
static char strAutoSavePath[130];

// Address: 0x0017DA3E
static char strSaveGameSearchSpec[130];

// Address: 0x001E037A
static char strDeleteGameFilePath[128];

// Address: 0x001E03FA
static char strFreeGameFilePath[128];

// Address: 0x0017CE43
static char strSaveGameWritePath[130];

// Address: 0x0017DB2D
static char strCreateGamePath[130];

// Address: 0x0017DC98
static char strMapSearchSpec[11] = "MAPS\\*.TSG";

// Address: 0x001A3967
SaveGameRecord recSaveGamePreview1A3967 = { NULL, 1, 0, NULL, NULL, 0, 0 };

// Address: 0x001E9EDC
int bLoadedSavedGame1E9EDC;

// Address: 0x0004F33B
int HasAutoSave(void)
{
    LOG_INCOMPLETE_FUNCTION()

    memset(strAutoSavePath, 0, 0x80);
    strcpy(strAutoSavePath, GetSaveGamePath(1));
    strcat(strAutoSavePath, "\\SAVEGAME.SAV");

    if (recSaveGamePreview1A3967.strText == NULL)
    {
        recSaveGamePreview1A3967.strText = AllocateMemory(0x80);
    }

    strcpy(recSaveGamePreview1A3967.strText, "Redguard AutoSave");

    if (iDebugFinalVersion == 0
        || ReadIniFileInt("MENU.INI", "GENERAL", "ignore_autosave") != 0
        || access(strAutoSavePath, 0) == -1
        || ReadSaveGamePreview(strAutoSavePath, &recSaveGamePreview1A3967) == 0)
    {
        if (recSaveGamePreview1A3967.pvThumbnail == NULL)
        {
            recSaveGamePreview1A3967.pvThumbnail = AllocateMemory(0x18000);
        }

        return FALSE;
    }

    iSavedGameSlot = 1;

    if (pvSavedGameText1A398F == NULL)
    {
        pvSavedGameText1A398F = AllocateMemory(0x80);
    }

    strcpy(pvSavedGameText1A398F, recSaveGamePreview1A3967.strText);
    SetGraphicsFlag();

    return TRUE;
}

// Address: 0x0004F246
int FindFreeSaveGameSlot()
{
    LOG_INCOMPLETE_FUNCTION()

    char *strPath = strFreeGameFilePath;
    int iSlot;

    for (iSlot = 2; iSlot < SAVE_GAME_SLOT_SEARCH_LAST; iSlot++)
    {
        memset(strPath, 0, 0x80);
        strcpy(strPath, GetSaveGamePath(iSlot));
        strcat(strPath, "\\SAVEGAME.SAV");

        if (access(strPath, 0) == -1)
        {
            return iSlot;
        }
    }

    return 0;
}

// Address: 0x001F9C0C
int iSavedGameSlotToLoad;

// Address: 0x001F93BC
char strLoadGamePrompt[256];

// Address: 0x0017D4B1
static char strSavedGameVersionRead[130];

// Address: 0x0017D533
static char strSavedGameFileName[130];

// Address: 0x0004D104
void LoadSavedGame(int iSlotNumber, int iFlags)
{
    LOG_INCOMPLETE_FUNCTION()

    FILE *file;
    char *pvScaledScreen;
    char *pvSourceRow;
    char *pvDestRow;
    char bVersionError;
    float fltRowScale;
    float fltColumnScale;
    int iColumn;
    int iRow;
    int iSourceOffset;
    int iWorldNumber;
    int iSaveGameVersionMajor;
    int iSaveGameVersionMinor;
    unsigned int dwSourceOffset;

    bVersionError = 0;

    PushLogMode(1);
    Log("SAVEFILE.LOG", "==================================================\nLoadGame( %d, %d ) Loading game", iSlotNumber, iFlags);
    PopLogMode();
    Log("GENERAL.LOG", "LoadGame( %d, %d ) Entry", iSlotNumber, iFlags);

    memset(strSavedGameFileName, 0, 0x80);
    strcpy(strSavedGameFileName, GetSaveGamePath(iSlotNumber));
    CopyLogBookFromSaveGame(strSavedGameFileName);
    strcat(strSavedGameFileName, "\\SAVEGAME.SAV");
    Log("GENERAL.LOG", "LoadGame( %d, %d ) Load filename %s", iSlotNumber, iFlags, strSavedGameFileName);

    file = fopenRedguard(strSavedGameFileName, "rb");
    if (file == NULL)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "savegame.c");
        SysExit(79);
    }

    rewind(file);
    if (FindChunkSize("SVGM", file) == 0)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "savegame.c");
        SysExit(79);
    }

    ReadBlock(strSavedGameVersionRead, 4, file);
    if (strncmp(strSavedGameVersionRead, strSaveGameVersion, 4) != 0)
    {
        ErrorLog("LoadGame( %d, %d ) Incorrect save game version, EXE version %s, save game version %s",
                 iSlotNumber, iFlags, strSaveGameVersion, strSavedGameVersionRead);
        bVersionError = 1;
    }

    iSaveGameVersionMajor = ReadFileInt(file);
    iSaveGameVersionMinor = ReadFileInt(file);
    if (iVersionMajor != iSaveGameVersionMajor || iVersionMinor != iSaveGameVersionMinor)
    {
        ErrorLog("LoadGame( %d, %d ) Incorrect game version for savegame", iSlotNumber, iFlags);
        bVersionError = 2;
    }

    fseek(file, 128, SEEK_CUR);
    iWorldNumber = ReadFileInt(file);

    rewind(file);
    if (FindChunkSize("SCR3", file) != 0)
    {
        if (pvSaveBuffer1E0368 == NULL)
        {
            pvSaveBuffer1E0368 = AllocateMemory(SAVEGAME_THUMBNAIL_SIZE);
        }

        if (pvSaveBuffer1E0368 != NULL)
        {
            ReadBlock(pvSaveBuffer1E0368, SAVEGAME_THUMBNAIL_SIZE, file);
            if (recScreenGeometry2006DC.iHeight == 640 && recScreenGeometry2006DC.iWidth == 480)
            {
                Restore3dfxScreen(pvSaveBuffer1E0368, 0);
            }
            else
            {
                pvScaledScreen = AllocateMemory(2 * recScreenGeometry2006DC.iWidth * recScreenGeometry2006DC.iHeight);
                if (pvScaledScreen != NULL)
                {
                    fltRowScale = 640.0f / (float)recScreenGeometry2006DC.iHeight;
                    fltColumnScale = 480.0f / (float)recScreenGeometry2006DC.iWidth;

                    for (iColumn = 0; iColumn < recScreenGeometry2006DC.iWidth; iColumn++)
                    {
                        pvSourceRow = &pvSaveBuffer1E0368[SAVEGAME_THUMBNAIL_ROW_SIZE * (int)((float)iColumn * fltColumnScale)];
                        pvDestRow = &pvScaledScreen[2 * recScreenGeometry2006DC.iHeight * iColumn];

                        for (iRow = 0, iSourceOffset = 0; iRow < recScreenGeometry2006DC.iHeight; iRow++, iSourceOffset += 2)
                        {
                            dwSourceOffset = (unsigned int)((float)iSourceOffset * fltRowScale) & ~1;
                            pvDestRow[iSourceOffset] = pvSourceRow[dwSourceOffset];
                            pvDestRow[iSourceOffset + 1] = pvSourceRow[dwSourceOffset + 1];
                        }
                    }

                    Restore3dfxScreen(pvScaledScreen, 1);
                }
            }
        }
    }

    if (iWorldNumber == recWorldLoadState1A3F58.iWorldNumber)
    {
        RefreshVideo(1);
    }

    CloseFile(file);
    Log("GENERAL.LOG", "LoadGame( %d, %d ) World number from savegame %d", iSlotNumber, iFlags, iWorldNumber);
    DelTempGames();

    if (bVersionError != 0)
    {
        Log("GENERAL.LOG", "LoadGame Error: Wrong version %s", strSavedGameVersionRead);
        SaveFrameTimingState();
        if ((bVersionError & 1) != 0)
        {
            sprintf(strLoadGamePrompt, "Wrong version\nSavegame V%s", strSavedGameVersionRead);
        }
        else
        {
            sprintf(strLoadGamePrompt, "Wrong version\nMap V%d.%d\nCurrent V%d.%d",
                    iSaveGameVersionMajor, iSaveGameVersionMinor, iVersionMajor, iVersionMinor);
        }

        ShowScreenMessage(strLoadGamePrompt);
        delay(2000);
        RefreshVideo(0);
        LoadMap(iWorldNumber, 0, 0);
        if ((bVersionError & 1) != 0)
        {
            return;
        }
    }
    else if (iWorldNumber == recWorldLoadState1A3F58.iWorldNumber)
    {
        Log("GENERAL.LOG", "LoadGame( %d, %d ) Already in world %d", iSlotNumber, iFlags, iWorldNumber);
        GetGameBitmap4AC22();
    }
    else
    {
        LoadMap(iWorldNumber, 0, 0);
    }

    LoadGame(strSavedGameFileName, 1);

    if (pBitmapEntryGameBitmapChain1A4DC9 == NULL && strSystemGameBitmap != NULL)
    {
        iBitmapBindingPending1A3179 = 1;
        pBitmapEntryGameBitmapChain1A4DC9 = OpenBitmap(strSystemGameBitmap, NULL);
    }

    GetGameBitmap4AC22();
    ClearMapFlags();
    RefreshPlayer();
    ClearNodeMapTags7E764();
    iPlayerState1DE9FC = 0;
    bCameraModeLock1A384B = 0;
    ForceCameraMode((unsigned char)iCameraMode1DE93C);
    recCameraState1DE95C.pvMode->iFlags = wUnknown1E0378;
    iSn = 1;
    RestoreStartupPalette();
    bLoadedSavedGame1E9EDC = 1;

    PushLogMode(1);
    Log("SAVEFILE.LOG", "LoadGame( %d, %d ) Completed\n==================================================", iSlotNumber, iFlags);
    PopLogMode();
}

// Address: 0x0017D066
static char strReferenceMapTitleBuffer[0x80] = { 0 };

static int WriteItemStateChunk(FILE *file);
static int WriteCombatStateChunk(FILE *file);
static int WriteMenuMovieChunk(FILE *file);
static int WriteMenuDataChunk(FILE *file);

// Address: 0x0004C9E6
void SaveGameINT(char *strFileName, char *strTitle)
{
    LOG_INCOMPLETE_FUNCTION()

    char *strTitleBuffer = strReferenceMapTitleBuffer;
    int bTempSaveGame;
    FILE *file;
    int iBlockStart;
    int iBlockEnd;
    int i;
#if defined(PORTED)
    int32_t *piSavedWords;
    int iLocalWord;
#endif

    PushLogMode(1);
    Log("SAVEFILE.LOG", "SaveGameINT( %s, %s ) Creating save game", strFileName, strTitle);
    PopLogMode();
    Log("GENERAL.LOG", "SaveGameINT( %s, %s ) Entry", strFileName, strTitle);
    RestoreFrameTimingStateUnconditional();
    bTempSaveGame = stricmp(GetUppercaseFileExtension(strFileName), "TSG") == 0;
    file = fopenRedguard(strFileName, "wb");
    if (file == NULL)
    {
        strFileAccessError = strFileName;
        ErrorLog("SaveGameINT( %s, %s ) Error creating file", strFileName, strTitle);
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "savegame.c");
        SysExit(80);
    }

    if (pvXnginePaletteBuffer1A3659 != NULL)
    {
        memcpy(rgbStartupPalette201FB8, pvXnginePaletteBuffer1A3659, PALETTE_RGB_SIZE);
    }
    else
    {
        SaveStartupPalette();
    }

    Log("GENERAL.LOG", "SaveGameINT( %s, %s ) Writing header", strFileName, strTitle);
    WriteBlock("SVGM", 4, file);
    WriteFileInt(0, file);
    iBlockStart = (int)ftell(file);
    WriteBlock(strSaveGameVersion, 4, file);
    WriteFileInt(iVersionMajor, file);
    WriteFileInt(iVersionMinor, file);
    memset(strTitleBuffer, 0, 0x80);
    strcpy(strTitleBuffer, strTitle);
    WriteBlock(strTitleBuffer, 0x80, file);
    WriteFileInt(recWorldLoadState1A3F58.iWorldNumber, file);
    WriteBlock(strSystemGameBitmap, 0x80, file);
    iBlockEnd = (int)ftell(file);
    fseek(file, iBlockStart - 4, SEEK_SET);
    WriteChunkSize(iBlockEnd - iBlockStart, file);
    fseek(file, 0, SEEK_END);

    Log("GENERAL.LOG", "SaveGameINT( %s, %s ) Writing thumbnail", strFileName, strTitle);
    WriteBlock("THMB", 4, file);
    WriteFileInt(0, file);
    iBlockStart = (int)ftell(file);
    if (bTempSaveGame == FALSE)
    {
        WriteBlock(recSaveGamePreview1A3967.pvThumbnail, SAVEGAME_PREVIEW_SIZE, file);
    }
    iBlockEnd = (int)ftell(file);
    fseek(file, iBlockStart - 4, SEEK_SET);
    WriteChunkSize(iBlockEnd - iBlockStart, file);
    fseek(file, 0, SEEK_END);

    Log("GENERAL.LOG", "SaveGameINT( %s, %s ) Writing voodoo screen data", strFileName, strTitle);
    WriteBlock("SCR3", 4, file);
    WriteFileInt(0, file);
    iBlockStart = (int)ftell(file);
    if (bTempSaveGame == FALSE)
    {
        WriteBlock(pvSaveBuffer1E0368, SAVEGAME_THUMBNAIL_SIZE, file);
    }
    iBlockEnd = (int)ftell(file);
    fseek(file, iBlockStart - 4, SEEK_SET);
    WriteChunkSize(iBlockEnd - iBlockStart, file);
    fseek(file, 0, SEEK_END);

    Log("GENERAL.LOG", "SaveGameINT( %s, %s ) Writing global flags", strFileName, strTitle);
    WriteBlock("SVGF", 4, file);
    WriteChunkSize(recFlagSystemState1A38E4.iCount * 5 + 4, file);
    WriteFileInt(recFlagSystemState1A38E4.iCount, file);
    WriteBlock((char *)recFlagSystemState1A38E4.rgpiNames, (size_t)recFlagSystemState1A38E4.iCount * 4, file);
    WriteBlock((char *)recFlagSystemState1A38E4.rgbTypes, (size_t)recFlagSystemState1A38E4.iCount, file);

    Log("GENERAL.LOG", "SaveGameINT( %s, %s ) Writing objects and map", strFileName, strTitle);
    if (PutSaveMap(file) == FALSE)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "savegame.c");
        SysExit(80);
    }

    if (pvRaiChain1A6406 != NULL)
    {
        Log("GENERAL.LOG", "SaveGameINT( %s, %s ) Writing RGM locals", strFileName, strTitle);
#if defined(PORTED)
        piSavedWords = (int32_t *)AllocateMemory(4 * (size_t)pvRaiChain1A6406->iLocalVariableCount);
        for (iLocalWord = 0; iLocalWord < pvRaiChain1A6406->iLocalVariableCount; iLocalWord++)
        {
            piSavedWords[iLocalWord] = (int32_t)pvRaiChain1A6406->piLocalVariableBlock[iLocalWord];
        }
        WriteBlock("SVRG", 4, file);
        WriteChunkSize(pvRaiChain1A6406->iLocalVariableCount * 4, file);
        WriteBlock((char *)piSavedWords, (size_t)pvRaiChain1A6406->iLocalVariableCount * 4, file);
        FreeMemory(piSavedWords);
#else
        WriteBlock("SVRG", 4, file);
        WriteChunkSize(pvRaiChain1A6406->iLocalVariableCount * 4, file);
        WriteBlock((char *)pvRaiChain1A6406->piLocalVariableBlock, (size_t)pvRaiChain1A6406->iLocalVariableCount * 4, file);
#endif
    }

    Log("GENERAL.LOG", "SaveGameINT( %s, %s ) Writing game variables", strFileName, strTitle);
    WriteBlock("SVGV", 4, file);
    WriteFileInt(0, file);
    iBlockStart = (int)ftell(file);
    for (i = 0; rgSaveGameBlocks[i].pvData != NULL; i++)
    {
        WriteBlock((char *)rgSaveGameBlocks[i].pvData, (size_t)rgSaveGameBlocks[i].iSize, file);
    }
    iBlockEnd = (int)ftell(file);
    fseek(file, iBlockStart - 4, SEEK_SET);
    WriteChunkSize(iBlockEnd - iBlockStart, file);
    fseek(file, 0, SEEK_END);

    Log("GENERAL.LOG", "SaveGameINT( %s, %s ) Writing real variables", strFileName, strTitle);
    WriteBlock("SVG2", 4, file);
    WriteFileInt(0, file);
    iBlockStart = (int)ftell(file);
    i = 0;
    recPlayerHealth1DEA2C.iHealth = pvPlayerObject->pvFamily->Flags.bHealth;
    wUnknown1E0378 = (int16_t)recCameraState1DE95C.pvMode->iFlags;
    while (rgSaveMapBlocks[i].pvData != NULL)
    {
        WriteBlock((char *)rgSaveMapBlocks[i].pvData, (size_t)rgSaveMapBlocks[i].iSize, file);
        i++;
    }
    iBlockEnd = (int)ftell(file);
    fseek(file, iBlockStart - 4, SEEK_SET);
    WriteChunkSize(iBlockEnd - iBlockStart, file);
    fseek(file, 0, SEEK_END);

    Log("GENERAL.LOG", "SaveGameINT( %s, %s ) Writing item data", strFileName, strTitle);
    if (WriteItemStateChunk(file) == FALSE)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "savegame.c");
        SysExit(99);
    }

    Log("GENERAL.LOG", "SaveGameINT( %s, %s ) Writing combat data", strFileName, strTitle);
    WriteCombatStateChunk(file);

    Log("GENERAL.LOG", "SaveGameINT( %s, %s ) Writing movie data", strFileName, strTitle);
    if (bTempSaveGame == FALSE)
    {
        WriteMenuMovieChunk(file);
    }

    Log("GENERAL.LOG", "SaveGameINT( %s, %s ) Writing menu data", strFileName, strTitle);
    WriteMenuDataChunk(file);

    WriteBlock("END ", 4, file);
    CloseFile(file);

    if (FileExists(strFileName) == FALSE)
    {
        ErrorLog("SaveGameINT( %s, %s ) Access error after creation", strFileName, strTitle);
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "savegame.c");
        SysExit(80);
    }

    Log("GENERAL.LOG", "SaveGameINT( %s, %s ) Exit", strFileName, strTitle);
}

// Address: 0x001A3963
SaveGameRecord *pvSaveGameRecordChain;

// Address: 0x001A3953
int iSaveGameCount;

// Address: 0x0004F1F7
SaveGameRecord *FindSaveGameRecord(int iSaveNumber)
{
    LOG_INCOMPLETE_FUNCTION()

    SaveGameRecord *pvRecord;

    for (pvRecord = pvSaveGameRecordChain; pvRecord != NULL; pvRecord = pvRecord->pNext)
    {
        if (pvRecord->iSaveNumber == iSaveNumber)
        {
            return pvRecord;
        }
    }

    return NULL;
}

// Address: 0x0004F177
void DeleteSaveGame(int iSaveNumber)
{
    LOG_INCOMPLETE_FUNCTION()

    SaveGameRecord *pvRecord;
    SaveGameRecord *pvPrevious = NULL;

    for (pvRecord = pvSaveGameRecordChain; pvRecord != NULL; pvRecord = pvRecord->pNext)
    {
        if (pvRecord->iSaveNumber == iSaveNumber)
        {
            if (pvPrevious != NULL)
            {
                pvPrevious->pNext = pvRecord->pNext;
            }
            else
            {
                pvSaveGameRecordChain = pvRecord->pNext;
            }

            DeleteSaveGameFile(pvRecord->iSlotNumber);
            RemoveSaveGameRecord(pvRecord);
            RenumberSaveGameRecords();
            return;
        }

        pvPrevious = pvRecord;
    }
}

// Address: 0x0004EA26
int CountSaveGames()
{
    LOG_INCOMPLETE_FUNCTION()

    SaveGameRecord *pvRecord;
    SaveGameRecord *pvPrevious = NULL;

    for (pvRecord = pvSaveGameRecordChain; pvRecord != NULL; pvRecord = pvRecord->pNext)
    {
        if (pvRecord->iSlotNumber == 0)
        {
            if (pvPrevious != NULL)
            {
                pvPrevious->pNext = pvRecord->pNext;
            }
            else
            {
                pvSaveGameRecordChain = pvRecord->pNext;
            }

            RemoveSaveGameRecord(pvRecord);
            RenumberSaveGameRecords();
            return iSaveGameCount;
        }

        pvPrevious = pvRecord;
    }

    return iSaveGameCount;
}

// Address: 0x0004F2D1
void SaveAutoSave(void)
{
    LOG_INCOMPLETE_FUNCTION()

    if (recSaveGamePreview1A3967.strText == NULL)
    {
        recSaveGamePreview1A3967.strText = AllocateMemory(0x80);
    }

    strcpy(recSaveGamePreview1A3967.strText, "Redguard AutoSave");

    if (iPlayerFlag1A38B1 != 0)
    {
        DeleteSaveGameFile(1);
        return;
    }

    if (recSaveGamePreview1A3967.pvThumbnail != NULL)
    {
        SaveGame(1, recSaveGamePreview1A3967.strText);
    }
}

// Address: 0x0004C7C9
void SaveGame(int iSlotNumber, char *strName)
{
    LOG_INCOMPLETE_FUNCTION()

    char *strPath = strSaveGameWritePath;
    BitmapEntry *pvMiniMenuBitmap;
    int iFreeBytes;
    double fFreeMegabytes;
    float fY1;
    float fX1;
    float fY0;
    float fX0;

    PushLogMode(1);
    Log("SAVEFILE.LOG", "==================================================\nSaveGame( %d, %s ) New save game", iSlotNumber, strName);
    PopLogMode();

    iFreeBytes = GetFreeSpaceOnDrive(0);

    if (iFreeBytes < SAVE_GAME_REQUIRED_FREE_BYTES)
    {
        pvMiniMenuBitmap = OpenBitmap("SYSTEM\\MINIMENU.GXA", rgbStartupPalette201FB8);
        SetAdditiveDrawState();
        Set3dfxColor(SAVE_GAME_WARNING_COLOR_RED, 0.0f, 0.0f);
        fY1 = (float)(pvMiniMenuBitmap->wHeight + MESSAGE_BOX_POSITION_Y) * recScreenScale1A6E65.fltY;
        fX1 = (float)(pvMiniMenuBitmap->wWidth + MESSAGE_BOX_POSITION_X) * recScreenScale1A6E65.fltX;
        fY0 = recScreenScale1A6E65.fltY * (float)MESSAGE_BOX_POSITION_Y;
        fX0 = recScreenScale1A6E65.fltX * (float)MESSAGE_BOX_POSITION_X;
        DrawColorQuad(fX0, fY0, fX1, fY1, SAVE_GAME_WARNING_QUAD_DEPTH);
        SetOpaqueDrawState();
        FreeLinkedChain(pvMiniMenuBitmap);

        fFreeMegabytes = (double)iFreeBytes * SAVE_GAME_BYTES_PER_MEGABYTE;
        sprintf(strLoadGamePrompt, "Insufficient hard\ndrive space.\nNeed 10MB\nCurrent %0.2fMB", fFreeMegabytes);
        ShowScreenMessage(strLoadGamePrompt);
        Sleep(SAVE_GAME_WARNING_DELAY_MILLISECONDS);

        PushLogMode(1);
        Log("SAVEFILE.LOG", "SaveGame( %d, %s ) Failed (need more free hard drive space)\n==================================================", iSlotNumber, strName);
        PopLogMode();
        return;
    }

    CreateSaveGame(iSlotNumber);

    memset(strPath, 0, 0x80);
    strcpy(strPath, strSaveGamePath);
    CopyLogBookToSaveGame(strPath);
    strcat(strPath, "\\SAVEGAME.SAV");
    unlink(strPath);

    iSavedGameSlot = iSlotNumber;

    if (pvSavedGameText1A398F == NULL)
    {
        pvSavedGameText1A398F = AllocateMemory(0x80);
    }

    strcpy(pvSavedGameText1A398F, strName);

    SaveGameINT(strPath, strName);

    PushLogMode(1);
    Log("SAVEFILE.LOG", "SaveGame( %d, %s ) Completed\n==================================================", iSlotNumber, strName);
    PopLogMode();
}

// Address: 0x0004EE55
void CreateSaveGame(int iSlotNumber)
{
    LOG_INCOMPLETE_FUNCTION()

    char *strFileName = strCreateGamePath;
    char *strPath;

    Log("GENERAL.LOG", "CreateSaveGame(%d) Entry", iSlotNumber);

    memset(strFileName, 0, 0x80);
    strcpy(strFileName, GetSaveGamePath(iSlotNumber));

    Log("GENERAL.LOG", "CreateSaveGame(%d) Creating path %s", iSlotNumber, strFileName);

    MakePathDirectories(strFileName);
    strcat(strFileName, "\\*.*");

    bSearchSubdirectories = FALSE;
    bSearchDirectories = FALSE;
    bSearchFullPath = FALSE;

    Log("GENERAL.LOG", "CreateSaveGame(%d) Clearing directory", iSlotNumber);

    StartFileSearch(strFileName);

    for (;;)
    {
        strPath = NextFileName();

        if (strPath == NULL)
        {
            break;
        }

        Log("GENERAL.LOG", "CreateSaveGame(%d) Deleting file %s", iSlotNumber, strPath);

        SetFileAttributesA(strPath, FILE_ATTRIBUTE_NORMAL);

        PushLogMode(1);
        Log("SAVEFILE.LOG", "CreateSaveGame(%d) delteting %s", iSlotNumber, strPath);
        PopLogMode();

        unlink(strPath);
    }

    StartFileSearch(strMapSearchSpec);

    for (;;)
    {
        strPath = NextFileName();

        if (strPath == NULL)
        {
            break;
        }

        sprintf(strFileName, "%s\\%s", strSaveGamePath, GetUppercaseFileNameAndExtension(strPath));

        PushLogMode(1);
        Log("SAVEFILE.LOG", "CreateSaveGame(%d) copy %s %s", iSlotNumber, strPath, strFileName);
        PopLogMode();

        FileCopy(strPath, strFileName);
    }

    Log("GENERAL.LOG", "CreateSaveGame(%d) Exit", iSlotNumber);
}

// Address: 0x0004F7B7
void ShowScreenMessage(char *strText)
{
    LOG_INCOMPLETE_FUNCTION()

    char *rgstrLines[SCREEN_MESSAGE_LINE_COUNT];
    char *pvCapturedScreen;
    int iTextLength;
    int iLineCount;
    int iPrintY;
    int i;

    pvCapturedScreen = Capture3dfxScreen();
    Swap3dfxBuffers(0);
    Restore3dfxScreen(pvCapturedScreen, TRUE);

    DrawMessageBoxFrame();

    PushTextState(pvRedSelFont, 1, 0, strTextBuffer200CB8);
    SetTextShadowOffset(MESSAGE_BOX_TEXT_SHADOW_OFFSET, MESSAGE_BOX_TEXT_SHADOW_OFFSET);
    iSystemDisableText = 0;

    iTextLength = (int)strlen(strText);
    iLineCount = 0;
    rgstrLines[iLineCount++] = strText;

    for (i = 0; i < iTextLength; i++)
    {
        if (strText[i] == '\n')
        {
            strText[i] = '\0';
            rgstrLines[iLineCount++] = &strText[i + 1];
        }
    }

    iPrintY = SCREEN_MESSAGE_CENTER_Y - pvTextFont2006A4->wLineHeight * (iLineCount / 2);

    for (i = 0; i < iLineCount; i++)
    {
        PrintCenteredText(SCREEN_MESSAGE_CENTER_X, iPrintY, 0, rgstrLines[i]);
        iPrintY += pvTextFont2006A4->wLineHeight;
    }

    pvCapturedScreen = Capture3dfxScreen();
    RefreshVideo(0);
    Restore3dfxScreen(pvCapturedScreen, TRUE);
    PopTextState();
}

// Address: 0x0004EDFC
int DeleteSaveGameFile(int iSlotNumber)
{
    LOG_INCOMPLETE_FUNCTION()

    char *strPath = strDeleteGameFilePath;

    memset(strPath, 0, 0x80);
    strcpy(strPath, GetSaveGamePath(iSlotNumber));
    strcat(strPath, "\\SAVEGAME.SAV");

    return unlink(strPath);
}

// Address: 0x0004EDCE
void RemoveSaveGameRecord(SaveGameRecord *pvRecord)
{
    LOG_INCOMPLETE_FUNCTION()

    if (pvRecord != NULL)
    {
        FreeSaveGameRecordBlocks(pvRecord);
        iSaveGameCount--;
    }
}

// Address: 0x0004ED84
void FreeSaveGameRecordBlocks(SaveGameRecord *pvRecord)
{
    LOG_INCOMPLETE_FUNCTION()

#if defined(PORTED)
    SaveGameRecord *pvChainRecord = pvSaveGameRecordChain;
    SaveGameRecord *pvChainPrevious = NULL;
#endif

    if (pvRecord->strText != NULL)
    {
        FreeMemory(pvRecord->strText);
    }

    if (pvRecord->pvThumbnail != NULL)
    {
        FreeMemory(pvRecord->pvThumbnail);
    }

#if defined(PORTED)
    while (pvChainRecord != NULL && pvChainRecord != pvRecord)
    {
        pvChainPrevious = pvChainRecord;
        pvChainRecord = pvChainRecord->pNext;
    }

    if (pvChainRecord != NULL)
    {
        if (pvChainPrevious != NULL)
        {
            pvChainPrevious->pNext = pvChainRecord->pNext;
        }
        else
        {
            pvSaveGameRecordChain = pvChainRecord->pNext;
        }
    }
#endif

    FreeMemory(pvRecord);
}

// Address: 0x0004F0AB
void RenumberSaveGameRecords()
{
    LOG_INCOMPLETE_FUNCTION()

    SaveGameRecord *pvRecord;
    SaveGameRecord *pvScan;
    SaveGameRecord *pvBest;
    int iSaveNumber = 0;

    for (pvRecord = pvSaveGameRecordChain; pvRecord != NULL; pvRecord = pvRecord->pNext)
    {
        pvRecord->iSaveNumber = -1;
    }

    for (pvRecord = pvSaveGameRecordChain; pvRecord != NULL; pvRecord = pvRecord->pNext)
    {
        pvScan = pvSaveGameRecordChain;
        while (pvScan->iSaveNumber != -1 && pvScan != NULL)
        {
            pvScan = pvScan->pNext;
        }

        pvBest = pvScan;
        while (pvScan != NULL)
        {
            if (pvScan->iSaveNumber == -1 && pvScan->dwModifiedTime > pvBest->dwModifiedTime)
            {
                pvBest = pvScan;
            }

            pvScan = pvScan->pNext;
        }

        if (pvBest != NULL)
        {
            pvBest->iSaveNumber = iSaveNumber;
        }

        iSaveNumber++;
    }
}

// Address: 0x0004ECC3
SaveGameRecord *AddSaveGameRecord(SaveGameRecord *pvRecord, int iSlotNumber)
{
    LOG_INCOMPLETE_FUNCTION()

    SaveGameRecord *pvScan = pvSaveGameRecordChain;
    SaveGameRecord *pvPrevious = NULL;
    SaveGameRecord *pvNewRecord;

    if (pvRecord != NULL)
    {
        pvRecord->iSlotNumber = iSlotNumber;
        return pvRecord;
    }

    pvNewRecord = (SaveGameRecord *)AllocateMemory(sizeof(SaveGameRecord));
    pvNewRecord->pNext = NULL;
    pvNewRecord->strText = NULL;
    pvNewRecord->pvThumbnail = NULL;
    pvNewRecord->iSlotNumber = iSlotNumber;

    while (pvScan != NULL && pvScan->iSlotNumber <= iSlotNumber)
    {
        pvPrevious = pvScan;
        pvScan = pvScan->pNext;
    }

    if (pvPrevious != NULL)
    {
        pvPrevious->pNext = pvNewRecord;
    }
    else
    {
        pvSaveGameRecordChain = pvNewRecord;
    }

    pvNewRecord->pNext = pvScan;
    return pvNewRecord;
}

// Address: 0x0004E7CA
int LoadSaveGameRecords(int iFlag)
{
    LOG_INCOMPLETE_FUNCTION()

    char *strSearchSpec = strSaveGameSearchSpec;
    SaveGameRecord *pvRecord;
    SaveGameRecord *pNext;
    char *strName;
    int iSlot;

    for (pvRecord = pvSaveGameRecordChain; pvRecord != NULL; pvRecord = pNext)
    {
        pNext = pvRecord->pNext;
        RemoveSaveGameRecord(pvRecord);
    }

    pvSaveGameRecordChain = NULL;
    pvRecord = pvSaveGameRecordChain;
    iSaveGameCount = 0;

    memset(strSearchSpec, 0, 0x80);
    strcpy(strSearchSpec, strPathSAVEGAME);
    strcat(strSearchSpec, "\\SAVEGAME.*");

    bSearchSubdirectories = FALSE;
    bSearchDirectories = TRUE;
    bSearchFullPath = FALSE;

    StartFileSearch(strSearchSpec);
    for (;;)
    {
        strName = NextFileName();
        if (strName == NULL)
        {
            break;
        }

        if (bLastMatchIsDirectory == FALSE)
        {
            continue;
        }

        iSlot = atoi_(GetUppercaseFileExtension(strName));
        GetSaveGamePath(iSlot);
        if (iSlot == 0 || iSlot == 1)
        {
            continue;
        }

        sprintf(strLoadGamePrompt, "%s\\SAVEGAME.SAV", strSaveGamePath);
        if (access(strLoadGamePrompt, 0) == -1)
        {
            continue;
        }

        pvRecord = AddSaveGameRecord(pvRecord, iSlot);
        if (pvRecord != NULL && ReadSaveGamePreview(strLoadGamePrompt, pvRecord) != 0)
        {
            iSaveGameCount++;
            pvRecord = NULL;
        }
        else if (pvRecord != NULL)
        {
            FreeSaveGameRecordBlocks(pvRecord);
            pvRecord = NULL;
        }
    }

    if (iFlag != 0)
    {
        RenumberSaveGameRecords();
    }
    else
    {
        AddNewSaveGame();
    }

    return iSaveGameCount;
}

// Address: 0x0004E955
int AddNewSaveGame()
{
    LOG_INCOMPLETE_FUNCTION()

    SaveGameRecord *pvRecord;

    for (pvRecord = pvSaveGameRecordChain; pvRecord != NULL; pvRecord = pvRecord->pNext)
    {
        if (pvRecord->iSlotNumber == 0)
        {
            return iSaveGameCount;
        }
    }

    GetSaveGamePath(0);
    sprintf(strLoadGamePrompt, "%s\\SAVEGAME.SAV", strSaveGamePath);
    if (access(strLoadGamePrompt, 0) != -1)
    {
        pvRecord = AddSaveGameRecord(NULL, 0);
        if (pvRecord != NULL && ReadSaveGamePreview(strLoadGamePrompt, pvRecord) != 0)
        {
            iSaveGameCount++;
            pvRecord = NULL;
        }
        else if (pvRecord != NULL)
        {
            FreeSaveGameRecordBlocks(pvRecord);
            pvRecord = NULL;
        }
    }

    RenumberSaveGameRecords();
    return iSaveGameCount;
}

// Address: 0x0004F583
void CaptureSaveGameThumbnail()
{
    LOG_INCOMPLETE_FUNCTION()

    char *pvScreen;
    char *pvSourceRow;
    char *pvDestRow;
    float fltColumnScale;
    float fltRowScale;
    int iRow;
    int iColumn;
    int iSourceColumn;
    unsigned int dwSourceOffset;

    if (pvSaveBuffer1E0368 == NULL)
    {
        pvSaveBuffer1E0368 = AllocateMemory(SAVEGAME_THUMBNAIL_SIZE);
    }

    if (pvSaveBuffer1E0368 == NULL)
    {
        return;
    }

    pvScreen = Capture3dfxScreen();
    if (pvScreen == NULL)
    {
        memset(pvSaveBuffer1E0368, 0, SAVEGAME_THUMBNAIL_SIZE);
        return;
    }

    fltColumnScale = (float)recScreenGeometry2006DC.iHeight / (float)SAVEGAME_THUMBNAIL_WIDTH;
    fltRowScale = (float)recScreenGeometry2006DC.iWidth / (float)SAVEGAME_THUMBNAIL_HEIGHT;

    for (iRow = 0; iRow < SAVEGAME_THUMBNAIL_HEIGHT; iRow++)
    {
        pvSourceRow = &pvScreen[2 * recScreenGeometry2006DC.iHeight * (int)((float)iRow * fltRowScale)];
        pvDestRow = &pvSaveBuffer1E0368[SAVEGAME_THUMBNAIL_ROW_SIZE * iRow];

        for (iColumn = 0, iSourceColumn = 0; iColumn < SAVEGAME_THUMBNAIL_WIDTH; iColumn++, iSourceColumn += 2)
        {
            dwSourceOffset = (unsigned int)((float)iSourceColumn * fltColumnScale) & ~1;
            pvDestRow[iSourceColumn] = pvSourceRow[dwSourceOffset];
            pvDestRow[iSourceColumn + 1] = pvSourceRow[dwSourceOffset + 1];
        }
    }

    FreeMemory(pvScreen);

    recSavedCameraPosition1E036C.recPosition.iX = (int)rec3dfxCameraPosition2CA268.recPosition.fltX;
    recSavedCameraPosition1E036C.recPosition.iY = (int)rec3dfxCameraPosition2CA268.recPosition.fltY;
    recSavedCameraPosition1E036C.recPosition.iZ = (int)rec3dfxCameraPosition2CA268.recPosition.fltZ;
}

// Address: 0x0004F458
void CaptureSaveGamePreview()
{
    LOG_INCOMPLETE_FUNCTION()

    char *pvScreen;
    char *pvSourceRow;
    char *pvDestRow;
    float fltColumnScale;
    float fltRowScale;
    int iRow;
    int iColumn;
    int iSourceColumn;
    unsigned int dwSourceOffset;

    if (recSaveGamePreview1A3967.pvThumbnail == NULL)
    {
        recSaveGamePreview1A3967.pvThumbnail = AllocateMemory(SAVEGAME_PREVIEW_SIZE);
    }

    if (recSaveGamePreview1A3967.pvThumbnail == NULL)
    {
        return;
    }

    pvScreen = Capture3dfxScreen();
    if (pvScreen == NULL)
    {
        return;
    }

    fltColumnScale = (float)recScreenGeometry2006DC.iHeight / (float)SAVEGAME_PREVIEW_WIDTH;
    fltRowScale = (float)recScreenGeometry2006DC.iWidth / (float)SAVEGAME_PREVIEW_HEIGHT;

    for (iRow = 0; iRow < SAVEGAME_PREVIEW_HEIGHT; iRow++)
    {
        pvSourceRow = &pvScreen[2 * recScreenGeometry2006DC.iHeight * (int)((float)iRow * fltRowScale)];
        pvDestRow = &recSaveGamePreview1A3967.pvThumbnail[SAVEGAME_PREVIEW_ROW_SIZE * iRow];

        for (iColumn = 0, iSourceColumn = 0; iColumn < SAVEGAME_PREVIEW_WIDTH; iColumn++, iSourceColumn += 2)
        {
            dwSourceOffset = (unsigned int)((float)iSourceColumn * fltColumnScale) & ~1;
            pvDestRow[iSourceColumn] = pvSourceRow[dwSourceOffset];
            pvDestRow[iSourceColumn + 1] = pvSourceRow[dwSourceOffset + 1];
        }
    }

    FreeMemory(pvScreen);
}

// Address: 0x0004F70A
void FreeSaveGameThumbnail()
{
    LOG_INCOMPLETE_FUNCTION()

    if (recSaveGamePreview1A3967.pvThumbnail != NULL)
    {
        FreeMemory(recSaveGamePreview1A3967.pvThumbnail);
        recSaveGamePreview1A3967.pvThumbnail = NULL;
    }
}

// Address: 0x0004F00D
char *GetSaveGamePath(int iSlot)
{
    LOG_INCOMPLETE_FUNCTION()

    memset(strSaveGamePath, 0, 0x80);
    strcpy(strSaveGamePath, strPathSAVEGAME);
    strcat(strSaveGamePath, "\\SAVEGAME.");

    if (iSlot < 0)
    {
        iSlot = 0;
    }
    else if (iSlot > 999)
    {
        iSlot = 999;
    }

    sprintf(strSaveGameSlotSuffix, "%03d", iSlot);
    strcat(strSaveGamePath, strSaveGameSlotSuffix);

    return strSaveGamePath;
}

// Address: 0x0004EAA1
int ReadSaveGamePreview(char *strFileName, SaveGameRecord *precRecord)
{
    LOG_INCOMPLETE_FUNCTION()

    struct stat statBlock;
    FILE *file;
    int dwChunkSize;
    char *pvCompressed;

    if (stat(strFileName, &statBlock) != 0)
    {
        precRecord->dwModifiedTime = 0;
        return FALSE;
    }

    precRecord->dwModifiedTime = (unsigned int)statBlock.st_mtime;

    file = fopenRedguard(strFileName, "rb");
    if (file == NULL)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "savegame.c");
        SysExit(102);
        return FALSE;
    }

    if (FindChunkSize("SCRN", file) != 0)
    {
        precRecord->dwModifiedTime = 0;
        CloseFile(file);
        return FALSE;
    }

    rewind(file);
    if (FindChunkSize("SVGM", file) == 0)
    {
        CloseFile(file);
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "savegame.c");
        SysExit(102);
        return FALSE;
    }

    ReadFileInt(file);
    ReadFileInt(file);
    ReadFileInt(file);

    precRecord->strText = AllocateMemory(0x80);
    ReadBlock(precRecord->strText, 0x80, file);
    precRecord->iSavedGameValue = ReadFileInt(file);

    rewind(file);
    dwChunkSize = FindChunkSize("THMB", file);
    if (dwChunkSize == 0)
    {
        CloseFile(file);
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "savegame.c");
        SysExit(102);
        return FALSE;
    }

    precRecord->pvThumbnail = AllocateMemory(0x18000);

    if (dwChunkSize == 0x18000)
    {
        ReadBlock(precRecord->pvThumbnail, dwChunkSize, file);
    }
    else
    {
        pvCompressed = AllocateMemory(0xC000);
        ReadBlock(pvCompressed, dwChunkSize, file);
        DoNothingWithCompressedThumbnail(pvCompressed, precRecord->pvThumbnail);
        FreeMemory(pvCompressed);
    }

    CloseFile(file);

    return TRUE;
}

// Address: 0x0004F914
void DoNothingWithCompressedThumbnail(char *pvSource, char *pvDest)
{
    LOG_INCOMPLETE_FUNCTION()


    (void)pvSource;
    (void)pvDest;
}

// Address: 0x001A399F
SaveDataBlock rgSaveGameBlocks[] =
{
    { &iPlayerState1A3871, 4 },
    { &iPlayerState1A3875, 4 },
    { &iPlayerState1A3879, 4 },
    { &iPlayerState1A387D, 4 },
    { &iPlayerState1A3881, 4 },
    { &iPlayerState1A3885, 4 },
    { &iPlayerState1A3889, 4 },
    { &recUnknownTriple1DEA34, 12 },
    { &iPlayerState1A388D, 4 },
    { &iUnknown1A3895, 4 },
    { &iPlayerFlag1A38B1, 4 },
    { &perhaps_iPlayerDeathAnimationGroup1A38B5, 4 },
    { &perhaps_iPlayerDeathFrameCount1A38B9, 4 },
    { &iGameWon1A38BD, 4 },
    { &perhaps_iPlayerDeathMode1DEA14, 4 },
    { &iUnknown1A38A9, 4 },
    { &recPlayerDeathPosition1DEA18, 12 },
    { &iHandle1A38A5, 4 },
    { &iUnknown1A389D, 4 },
    { &iUnknown1DEA24, 4 },
    { &iUnknown1DEA04, 4 },
    { &iPerhapsPlayerLineupResult1A38C5, 4 },
    { &iUnknown1DEA00, 4 },
    { &iPlayerState1A38A1, 4 },
    { &iScreenShotNumber, 4 },
    { &iUnknown1A4063, 4 },
    { &iUnknown1A406B, 4 },
    { &iUnknown1E9F5C, 4 },
    { &dwGxaFrameX1E9F54, 4 },
    { &dwMainloopSplash2Y1E9F48, 4 },
    { &dwMainloopSplash1X1E9F50, 4 },
    { &dwMainloopSplash2X1E9F4C, 4 },
    { &iMainLoopFrame1E9F78, 4 },
    { &recFrameTimingState1EEBF4.iLastSampleTick, 4 },
    { &recFrameTimingState1EEBF4.iTickRemainder, 4 },
    { &recFrameTimingState1EEBF4.iFrameRateSample, 4 },
    { &recFrameTimingState1EEBF4.iFrameStep, 4 },
    { &recFrameRateState1A461C.iFrameStepMeasured, 4 },
    { &recFrameRateState1A461C.iFrameRateMeasured, 4 },
    { &recFrameRateState1A461C.iForcedFrameCount, 4 },
    { &recFrameTimingState1EEBF4.iTimerTickPublished, 4 },
    { &recFrameTimingState1EEBF4.iTimerTick, 4 },
    { &recFrameTimingState1EEBF4.iFrameCount, 4 },
    { &recFrameTimingState1EEBF4.iFrameRatePublished, 4 },
    { &recFrameTimingState1EEBF4.iFrameRateSmoothed, 4 },
    { &recFrameTimingState1EEBF4.iFrameStepPublished, 4 },
    { &recFrameRateState1A461C, 4 },
    { &recFrameRateState1A461C.iFrameTimePrevious, 4 },
    { &recFrameRateState1A461C.iFrameTimeAccumulator, 4 },
    { &recFrameRateState1A461C.iFrameTimeElapsed, 4 },
    { &recFrameRateState1A461C.iUnknown4, 4 },
    { &recFrameRateState1A461C.iFrameRatePrevious, 4 },
    { &recFrameRateState1A461C.iFrameRateAccumulator, 4 },
    { &recFrameRateState1A461C.iFrameRateElapsed, 4 },
    { &recSystemFrameRateSettings1A4648, 4 },
    { &recSystemFrameRateSettings1A4648.iMaxFrameRate, 4 },
    { &recSystemFrameRateSettings1A4648.iUseSmoothFps, 4 },
    { &recSystemFrameRateSettings1A4648.iUseSmoothDivisor, 4 },
    { &recSystemFrameRateSettings1A4648.iNormalFrameRate, 4 },
    { &iUnknown1A465C, 4 },
    { &recFrameTimingState1EEBF4.iFrameInterval, 4 },
    { &recFrameTimingState1EEBF4.iSampleTimestamp, 4 },
    { &iFrameCount1A4660, 4 },
    { &iFrameCount1A4664, 4 },
    { &bFrameTimingSaved1A4668, 4 },
    { &recFrameTimingState1EEBF4.iSavedTickBase, 4 },
    { &recFrameTimingState1EEBF4.iSavedFrameCount, 4 },
    { &recFrameTimingState1EEBF4.iSavedFrameRateSample, 4 },
    { &recFrameTimingState1EEBF4.iSavedFrameCountTotal, 4 },
    { &recFrameTimingState1EEBF4.iSavedFrameCountTotal2, 4 },
    { &recFrameTimingState1EEBF4.iSavedFrameStep, 4 },
    { &recFrameTimingState1EEBF4, 4 },
    { &recFrameTimingState1EEBF4.iSavedFrameTimePrevious, 4 },
    { &recFrameTimingState1EEBF4.iSavedFrameTimeAccumulator, 4 },
    { &recFrameTimingState1EEBF4.iSavedFrameTimeElapsed, 4 },
    { &recFrameTimingState1EEBF4.iSavedFrameRateMeasured, 4 },
    { &recFrameTimingState1EEBF4.iSavedFrameRatePrevious, 4 },
    { &recFrameTimingState1EEBF4.iSavedFrameRateAccumulator, 4 },
    { &recFrameTimingState1EEBF4.iSavedFrameRateElapsed, 4 },
    { &recFrameTimingState1EEBF4.iSavedUnknown1A465C, 4 },
    { &recFrameTimingState1EEBF4.iSavedFrameInterval, 4 },
    { &recFrameTimingState1EEBF4.iSavedSampleTimestamp, 4 },
    { &perhaps_iConsoleCursorBlink1A466C, 4 },
    { &iSavedObjectCount1F7580, 4 },
    { &iSavedRopeCount1F757C, 4 },
    { &iSavedCodeCount1F7594, 4 },
    { &iSavedActiveObjectCount1F7590, 4 },
    { &iUnknown1F758C, 4 },
    { &iSavedShellCount1F7588, 4 },
    { &iUnknown1E0364, 4 },
    { &iSavedGridCount1F7584, 4 },
    { &recCameraState1DE95C.recPosition, 12 },
    { &recCameraState1DE95C.iUnknown20, 4 },
    { &recCameraState1DE95C.recSceneState, 12 },
    { &recCameraState1DE95C.recSceneState.recAngle.iX, 12 },
    { &recCameraState1DE95C.recAngleCopy, 12 },
    { &recCameraState1DE95C.recCameraLeftOffset, 12 },
    { &recCameraState1DE95C.recCameraRightOffset, 12 },
    { &recCameraState1DE95C.iObstacleSizeSHL8, 12 },
    { &iSystemStandingHeight, 4 },
    { &iSystemSlideRange, 4 },
    { &iGameSlideSpeed, 4 },
    { &iUnknown1A4D17, 4 },
    { &iUnknown1A4D1B, 4 },
    { &iUnknown1A4D1F, 4 },
    { &iUnknown1A4D23, 4 },
    { &iUnknown1A4D27, 4 },
    { &iUnknown1EFC04, 4 },
    { &iUnknown1A4D2B, 4 },
    { &recUnknownTriple1EFBEC, 12 },
    { &iUnknown1EFBF8, 4 },
    { &recGameFallSlideHurt1A4D2F, 4 },
    { &recGameFallSlideHurt1A4D2F.iFallBounceHeight, 4 },
    { &recGameFallSlideHurt1A4D2F.iFallHurtHeight, 4 },
    { &recGameFallSlideHurt1A4D2F.iFallHurtZap, 4 },
    { &recGameFallSlideHurt1A4D2F.iSlideHurtHeight, 4 },
    { &recGameFallSlideHurt1A4D2F.iSlideHurtZap, 4 },
    { &perhaps_wPlayerLoadFlag1A391E, 2 },
    { &recSystemSoundDistance1A3920, 4 },
    { &recSystemSoundDistance1A3920.iSoundDivisor, 4 },
    { &bCameraScriptActive1A3845, 2 },
    { &dwCameraScriptDepth1A3847, 4 },
    { &recCameraPlayerControlInc1DE9C0.iXInc, 4 },
    { &recCameraPlayerControlInc1DE9C0, 4 },
    { &recCameraScratchPosition1DE920, 12 },
    { &bCameraModeLock1A384B, 2 },
    { &iNegativeCameraMaxYVel, 4 },
    { &iCameraMode1DE93C, 4 },
    { &iCameraMinXAngle, 4 },
    { &iCameraMaxXAngle, 4 },
    { &iCameraMaxAngularVelocity, 4 },
    { &recCameraRopeAboveAim1DE948, 12 },
    { &recCameraRopeBelowAim1DE92C, 12 },
    { &iCameraStaticRopeThreshold, 4 },
    { &iUnknown1EA9D4, 4 },
    { &iRopeIdCounter1A41DB, 4 },
    { &iRopeSegmentHeight1EA9D8, 4 },
    { &iGameRopeJumpAdd, 4 },
    { &iGameRopeAttachAngle, 4 },
    { &recSystemJump1A4CF2, 4 },
    { &recSystemJump1A4CF2.iJumpHeight, 4 },
    { &iUnknown1A4CFA, 4 },
    { &iUnknown1A4CFE, 4 },
    { &iUnknown1A4D02, 4 },
    { &iWeaponSphereSize1A4219, 4 },
    { &iDefaultWeaponItem1A421D, 4 },
    { &iTorchLight1EA9E0, 4 },
    { &recSystemPickup1A4225, 4 },
    { &recSystemPickup1A4225.iYco, 4 },
    { &recSystemPickup1A4225.iTextYco, 4 },
    { &perhaps_dwItemFlag1EA9E8, 4 },
    { &iUnknown1E05AC, 4 },
    { &iFamilyMapperCount1A61DD, 4 },
    { &recFamilyPosition1F6498, 12 },
    { &recFamilyAngleDelta1F648C, 12 },
    { &bFamilySystemOpen1A61ED, 4 },
    { &iFamilyFrameCount1F64A4, 4 },
    { &iUnknown1A61E1, 4 },
    { rgbStartupPalette201FB8, 768 },
    { &iCandleLevel1A4DB5, 4 },
    { &iCandleLevelFrame1A4DB9, 4 },
    { &recSystemCandlePosition1A4DC1, 4 },
    { &recSystemCandlePosition1A4DC1.iYco, 4 },
    { &recSavedCameraPosition1E036C, 12 },
    { NULL, 0 }
};

// Address: 0x001A3EC7
SaveDataBlock rgSaveMapBlocks[] =
{
    { &recPlayerHealth1DEA2C, 4 },
    { &perhaps_dwItemToggle1A4D92, 4 },
    { &wUnknown1E0378, 2 },
    { &recMapCenter1AF204, 12 },
    { rgiLogBookLabelTable204994, 1600 },
    { &bPlayerBActive1A3869, 4 },
    { &iGameBitmapFrame1Layer1F005C, 4 },
    { &iGameBitmapFrame2Layer1F0058, 4 },
    { &perhaps_iHudFrameIndex1F0054, 4 },
    { &perhaps_iHudFrameIndex1F0050, 4 },
    { &perhaps_bHudFlipFlag1F004C, 4 },
    { &recSystemGameBounds1F003C, 4 },
    { &recSystemGameBounds1F003C.iYco1, 4 },
    { &recSystemGameBounds1F003C.iXco2, 4 },
    { &recSystemGameBounds1F003C.iYco2, 4 },
    { &perhaps_iPlayerFrameTimer1A4DBD, 4 },
    { NULL, 0 }
};

// Address: 0x0017D86C
char strSaveGameScratch17D86C[0x80];

#pragma pack(push, 1)
typedef struct SavedMenuItem
{
    int32_t dwText;  // 0x00
    IntPointXY recPosition;  // 0x04
    int iWidth;  // 0x0C
    int iHeight;  // 0x10
    int iSelectionValue;  // 0x14
    int iLabel;  // 0x18
    int16_t bInUse;  // 0x1C
} SavedMenuItem;
#pragma pack(pop)

RECORD_SIZE_CHECK(SavedMenuItemSizeCheck, SavedMenuItem, 30, 30);

// Address: 0x0004DF2A
// Address: 0x0004DF2A
static int WriteCombatStateChunk(FILE *file)
{
    LOG_INCOMPLETE_FUNCTION()

    int iBlockStart;
    int iBlockEnd;

    WriteBlock("SVCB", 4, file);
    WriteFileInt(0, file);
    iBlockStart = (int)ftell(file);
    if (ferror(file))
    {
        return FALSE;
    }

    WriteFileInt(GetCombatField038(pvPlayerObject), file);
    WriteFileInt(GetCombatDefendIndex(pvPlayerObject), file);
    WriteFileInt(GetCombatField145(pvPlayerObject), file);
    WriteFileInt(GetCombatField139(pvPlayerObject), file);
    WriteFileInt(GetDialogWeaponDrawnFlag(pvPlayerObject), file);
    WriteFileInt(GetCombatDialogFlagBit20(pvPlayerObject), file);
    WriteFileInt(GetCombatField048(pvPlayerObject), file);
    WriteFileInt(pvPlayerObject->pvCombat->iCombatAnimationState, file);

    iBlockEnd = (int)ftell(file);
    fseek(file, iBlockStart - 4, SEEK_SET);
    WriteChunkSize(iBlockEnd - iBlockStart, file);
    fseek(file, 0, SEEK_END);

    return ferror(file) == 0;
}

// Address: 0x0004E06D
static int LoadCombatStateChunk(FILE *file)
{
    LOG_INCOMPLETE_FUNCTION()

    rewind(file);
    if (FindChunkSize("SVCB", file) == 0)
    {
        return FALSE;
    }
    if (feof(file))
    {
        return FALSE;
    }

    SetCombatField038(pvPlayerObject, ReadFileInt(file));
    SetCombatDefendIndex(pvPlayerObject, ReadFileInt(file));
    SetCombatField145(pvPlayerObject, ReadFileInt(file));
    SetCombatField139(pvPlayerObject, ReadFileInt(file));
    SetDialogWeaponDrawnFlag(pvPlayerObject, (char)ReadFileInt(file));
    SetCombatDialogFlagBit20(pvPlayerObject, (char)ReadFileInt(file));

    if (pvPlayerObject->pvCombat != NULL)
    {
        pvPlayerObject->pvCombat->iCurrentAttackSlot = ReadFileInt(file);
    }
    pvPlayerObject->pvCombat->iCombatAnimationState = ReadFileInt(file);

    return !feof(file);
}

// Address: 0x0004E1A8
static int WriteMenuMovieChunk(FILE *file)
{
    LOG_INCOMPLETE_FUNCTION()

    int i;
    int iBlockStart;
    int iBlockEnd;

    WriteBlock("SVMV", 4, file);
    WriteFileInt(0, file);
    iBlockStart = (int)ftell(file);
    if (ferror(file))
    {
        return FALSE;
    }

    for (i = 0; i < MENU_MOVIE_COUNT; i++)
    {
        WriteBlock((char *)&rgMenuMovie1F9D85[i].bFlags, 1, file);
    }

    iBlockEnd = (int)ftell(file);
    fseek(file, iBlockStart - 4, SEEK_SET);
    WriteChunkSize(iBlockEnd - iBlockStart, file);
    fseek(file, 0, SEEK_END);

    return ferror(file) == 0;
}

// Address: 0x0004E283
static int LoadMenuMovieChunk(FILE *file)
{
    LOG_INCOMPLETE_FUNCTION()

    int i;

    rewind(file);
    if (FindChunkSize("SVMV", file) == 0)
    {
        return FALSE;
    }
    if (feof(file))
    {
        return FALSE;
    }

    for (i = 0; i < MENU_MOVIE_COUNT; i++)
    {
        ReadBlock((char *)&rgMenuMovie1F9D85[i].bFlags, 1, file);
    }

    return !feof(file);
}

// Address: 0x0004E31E
static int WriteMenuDataChunk(FILE *file)
{
    LOG_INCOMPLETE_FUNCTION()

    SavedMenuItem recSavedItem;
    MenuItem *pvItem;
    int i;
    int iBlockStart;
    int iBlockEnd;

    WriteBlock("SVMD", 4, file);
    WriteFileInt(0, file);
    iBlockStart = (int)ftell(file);
    if (ferror(file))
    {
        return FALSE;
    }

    WriteFileInt(iMenuSelection, file);
    WriteFileInt(recMenuItemList1F65E8.iCount, file);
    WriteBlock((char *)&bMenuOpenFlag1A620B, 1, file);

    for (i = 0; i < recMenuItemList1F65E8.iCount; i++)
    {
        pvItem = &recMenuItemList1F65E8.pvItems[i];
        recSavedItem.dwText = 0;
        recSavedItem.recPosition = pvItem->recPosition;
        recSavedItem.iWidth = pvItem->iWidth;
        recSavedItem.iHeight = pvItem->iHeight;
        recSavedItem.iSelectionValue = pvItem->iSelectionValue;
        recSavedItem.iLabel = pvItem->iLabel;
        recSavedItem.bInUse = pvItem->bInUse;
        WriteBlock((char *)&recSavedItem, sizeof(SavedMenuItem), file);
    }

    iBlockEnd = (int)ftell(file);
    fseek(file, iBlockStart - 4, SEEK_SET);
    WriteChunkSize(iBlockEnd - iBlockStart, file);
    fseek(file, 0, SEEK_END);

    return ferror(file) == 0;
}

// Address: 0x0004E42A
static int LoadMenuDataChunk(FILE *file)
{
    LOG_INCOMPLETE_FUNCTION()

    SavedMenuItem recSavedItem;
    int i;

    rewind(file);
    if (FindChunkSize("SVMD", file) == 0)
    {
        return FALSE;
    }
    if (feof(file))
    {
        return FALSE;
    }

    iMenuSelection = ReadFileInt(file);
    recMenuItemList1F65E8.iCount = ReadFileInt(file);
    ReadBlock((char *)&bMenuOpenFlag1A620B, 1, file);

    for (i = 0; i < recMenuItemList1F65E8.iCount; i++)
    {
        ReadBlock((char *)&recSavedItem, sizeof(SavedMenuItem), file);

        recMenuItemList1F65E8.pvItems[i].recPosition.iX = recSavedItem.recPosition.iX;
        recMenuItemList1F65E8.pvItems[i].recPosition.iY = recSavedItem.recPosition.iY;
        recMenuItemList1F65E8.pvItems[i].iWidth = recSavedItem.iWidth;
        recMenuItemList1F65E8.pvItems[i].iHeight = recSavedItem.iHeight;
        recMenuItemList1F65E8.pvItems[i].iSelectionValue = recSavedItem.iSelectionValue;
        recMenuItemList1F65E8.pvItems[i].iLabel = recSavedItem.iLabel;
        recMenuItemList1F65E8.pvItems[i].bInUse = recSavedItem.bInUse;
        recMenuItemList1F65E8.pvItems[i].strText = NULL;
    }

    return !feof(file);
}

// Address: 0x0004E50E
static int WriteItemStateChunk(FILE *file)
{
    LOG_INCOMPLETE_FUNCTION()

    ItemRecord *pvItem;
    int i;
    int iBlockStart;
    int iBlockEnd;

    pvItem = pvItemChain1A41FD;

    WriteBlock("SVIT", 4, file);
    WriteFileInt(0, file);
    iBlockStart = (int)ftell(file);
    if (ferror(file))
    {
        return FALSE;
    }

    for (i = 0; i < iItemCount1A4201; i++)
    {
        fputc((unsigned char)pvItem->bHide, file);
        fputc(pvItem->bPushed, file);
        WriteFileInt(pvItem->iTotal, file);
        WriteFileInt(pvItem->iPlayerMax, file);
        WriteFileInt(pvItem->iPlayerTotal, file);
        WriteFileInt(pvItem->iUseCount, file);
        WriteFileInt(pvItem->iPushedPlayerTotal, file);
        pvItem = pvItem->pNext;
    }

    if (pvActiveItem1A4211 != NULL)
    {
        WriteFileInt(pvActiveItem1A4211->iItemNumber, file);
    }
    else
    {
        WriteFileInt(-1, file);
    }

    iBlockEnd = (int)ftell(file);
    fseek(file, iBlockStart - 4, SEEK_SET);
    WriteChunkSize(iBlockEnd - iBlockStart, file);
    fseek(file, 0, SEEK_END);

    return ferror(file) == 0;
}

// Address: 0x0004E686
static int LoadItemStateChunk(FILE *file)
{
    LOG_INCOMPLETE_FUNCTION()

    ItemRecord *pvItem;
    int iActiveItemNumber;
    int i;

    pvItem = pvItemChain1A41FD;

    rewind(file);
    if (FindChunkSize("SVIT", file) == 0)
    {
        return FALSE;
    }
    if (feof(file))
    {
        return FALSE;
    }

    for (i = 0; i < iItemCount1A4201; i++)
    {
        pvItem->bHide = (char)fgetc(file);
        pvItem->bPushed = (unsigned char)fgetc(file);
        pvItem->iTotal = ReadFileInt(file);
        pvItem->iPlayerMax = ReadFileInt(file);
        pvItem->iPlayerTotal = ReadFileInt(file);
        pvItem->iUseCount = ReadFileInt(file);
        pvItem->iPushedPlayerTotal = ReadFileInt(file);

        pvItem = pvItem->pNext;
    }

    iActiveItemNumber = ReadFileInt(file);
    if (iActiveItemNumber == -1)
    {
        pvActiveItem1A4211 = NULL;
    }
    else
    {
        pvActiveItem1A4211 = Finditem(iActiveItemNumber);
    }

    return !feof(file);
}

// Address: 0x0004D654
void LoadGame(char *strFileName, int iFlags)
{
    LOG_INCOMPLETE_FUNCTION()

    char *strScratchPath = strSaveGameScratch17D86C;
    FILE *file;
    char *strPath;
    int iChunkSize;
    int i;
#if defined(PORTED)
    int32_t *piSavedWords;
    int iLocalWord;
#endif

    Log("GENERAL.LOG", "LoadGame( %s, %d ) Entry", strFileName, iFlags);

    RtxRefreshChain();
    ClearDialogLines();
    StopAllSoundHandles();

    bLoadedSavedGame1E9EDC = 1;
    if (iFlags != 0)
    {
        bTempSaveGameLoaded1E05A8 = FALSE;
    }
    else
    {
        bTempSaveGameLoaded1E05A8 = TRUE;
    }

    if (FileExists(strFileName) == 0)
    {
        strFileAccessError = strFileName;
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "savegame.c");
        SysExit(79);
    }

    file = fopenRedguard(strFileName, "rb");
    if (file == NULL)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "savegame.c");
        SysExit(79);
    }

    rewind(file);
    if (FindChunkSize("SVGM", file) == 0)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "savegame.c");
        SysExit(79);
    }

    ReadBlock(strScratchPath, 4, file);
    ReadFileInt(file);
    ReadFileInt(file);

    if (iFlags != 0)
    {
        fseek(file, 132, SEEK_CUR);
        ReadBlock(strSystemGameBitmap, 0x80, file);
    }

    rewind(file);
    if (FindChunkSize("SVGV", file) == 0)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "savegame.c");
        SysExit(79);
    }

    for (i = 0; rgSaveGameBlocks[i].pvData != NULL; i++)
    {
        ReadBlock((char *)rgSaveGameBlocks[i].pvData, (size_t)rgSaveGameBlocks[i].iSize, file);
    }

    if (iFlags != 0)
    {
        rewind(file);
        if (FindChunkSize("SVG2", file) == 0)
        {
            dwSourceCodeLineNumber = __LINE__;
            strcpy(strSourceCodeFile, "savegame.c");
            SysExit(79);
        }

        for (i = 0; rgSaveMapBlocks[i].pvData != NULL; i++)
        {
            ReadBlock((char *)rgSaveMapBlocks[i].pvData, (size_t)rgSaveMapBlocks[i].iSize, file);
        }

        pvPlayerObjectA->pvFamily->Flags.bHealth = (unsigned char)recPlayerHealth1DEA2C.iHealth;
        pvPlayerObjectB->pvFamily->Flags.bHealth = (unsigned char)recPlayerHealth1DEA2C.iHealth;
    }

    SaveFrameTimingStateUnconditional();

    if (iFlags != 0)
    {
        rewind(file);
        iChunkSize = FindChunkSize("THMB", file);
        if (iChunkSize == 0)
        {
            dwSourceCodeLineNumber = __LINE__;
            strcpy(strSourceCodeFile, "savegame.c");
            SysExit(79);
        }

        if (iChunkSize == 0x18000)
        {
            fseek(file, 4, SEEK_CUR);
            fseek(file, 0x18000, SEEK_CUR);
        }
    }

    if (iFlags != 0)
    {
        rewind(file);
        if (FindChunkSize("SVGF", file) == 0)
        {
            dwSourceCodeLineNumber = __LINE__;
            strcpy(strSourceCodeFile, "savegame.c");
            SysExit(79);
        }

        if (recFlagSystemState1A38E4.rgpiNames != NULL)
        {
            FreeMemory(recFlagSystemState1A38E4.rgpiNames);
        }
        if (recFlagSystemState1A38E4.rgbTypes != NULL)
        {
            FreeMemory(recFlagSystemState1A38E4.rgbTypes);
        }

        recFlagSystemState1A38E4.iCount = ReadFileInt(file);
        recFlagSystemState1A38E4.rgpiNames = (int *)AllocateMemory(4 * (size_t)recFlagSystemState1A38E4.iCount);
        ReadBlock((char *)recFlagSystemState1A38E4.rgpiNames, 4 * (size_t)recFlagSystemState1A38E4.iCount, file);
        recFlagSystemState1A38E4.rgbTypes = (unsigned char *)AllocateMemory((size_t)recFlagSystemState1A38E4.iCount);
        ReadBlock((char *)recFlagSystemState1A38E4.rgbTypes, (size_t)recFlagSystemState1A38E4.iCount, file);
    }

    rewind(file);
    if (GetSaveMap(file) == 0)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "savegame.c");
        SysExit(79);
    }

    if (pvRaiChain1A6406 != NULL)
    {
        rewind(file);
        if (FindChunkSize("SVRG", file) == 0)
        {
            dwSourceCodeLineNumber = __LINE__;
            strcpy(strSourceCodeFile, "savegame.c");
            SysExit(79);
        }

#if defined(PORTED)
        piSavedWords = (int32_t *)AllocateMemory(4 * (size_t)pvRaiChain1A6406->iLocalVariableCount);
        ReadBlock((char *)piSavedWords, 4 * (size_t)pvRaiChain1A6406->iLocalVariableCount, file);
        for (iLocalWord = 0; iLocalWord < pvRaiChain1A6406->iLocalVariableCount; iLocalWord++)
        {
            pvRaiChain1A6406->piLocalVariableBlock[iLocalWord] = piSavedWords[iLocalWord];
        }
        FreeMemory(piSavedWords);
#else
        ReadBlock((char *)pvRaiChain1A6406->piLocalVariableBlock, 4 * (size_t)pvRaiChain1A6406->iLocalVariableCount, file);
#endif
    }

    if (iFlags != 0)
    {
        if (LoadItemStateChunk(file) == 0)
        {
            dwSourceCodeLineNumber = __LINE__;
            strcpy(strSourceCodeFile, "savegame.c");
            SysExit(100);
        }
    }

    LoadCombatStateChunk(file);

    if (iFlags != 0)
    {
        LoadMenuMovieChunk(file);
    }

    if (iFlags != 0)
    {
        LoadMenuDataChunk(file);
        RebuildMenuItems();
    }

    if (iFlags != 0)
    {
        memset(strScratchPath, 0, 0x80);
        strcpy(strScratchPath, strSaveGamePath);
        strcat(strScratchPath, "\\*.TSG");
        StartFileSearch(strScratchPath);
        for (;;)
        {
            strPath = NextFileName();
            if (strPath == NULL)
            {
                break;
            }

            strcpy(strScratchPath, "MAPS\\");
            strcat(strScratchPath, GetUppercaseFileNameAndExtension(strPath));

            PushLogMode(1);
            Log("SAVEFILE.LOG", "LoadGameINT( %s, %d ) copy %s %s", strFileName, iFlags, strPath, strScratchPath);
            PopLogMode();

            FileCopy(strPath, strScratchPath);
        }
    }

    CloseFile(file);

    RemapQueuedObjects();
    ResetMapSystem();

    bSceneTransition1A419C = 1;

    rec3dfxCameraPosition2CA268.recPosition.fltX = (float)recSavedCameraPosition1E036C.recPosition.iX;
    rec3dfxCameraPosition2CA268.recPosition.fltY = (float)recSavedCameraPosition1E036C.recPosition.iY;
    rec3dfxCameraPosition2CA268.recPosition.fltZ = (float)recSavedCameraPosition1E036C.recPosition.iZ;

    Log("GENERAL.LOG", "LoadGame( %s, %d ) Exit", strFileName, iFlags);
}

// Address: 0x001E0378
int16_t wUnknown1E0378;

// Address: 0x0004DCC3
int SaveCameraModeChunk(FILE *file)
{
    LOG_INCOMPLETE_FUNCTION()

    SavedCameraModeRecord recSaved;
    int i;
    int iModeNumber;
    int iBlockStart;
    int iBlockEnd;

    iModeNumber = 0;
    WriteBlock("SVCM", 4, file);
    WriteFileInt(0, file);
    iBlockStart = (int)ftell(file);
    if (ferror(file))
    {
        return FALSE;
    }

    WriteFileInt(CAMERA_MODE_COUNT, file);
    for (i = 0; i < CAMERA_MODE_COUNT; i++)
    {
        memcpy(&recSaved.pos, &rgrecCameraMode1DE4B4[i].pos, 0x3C - 0x00);
        memcpy(&recSaved.playerPos, &rgrecCameraMode1DE4B4[i].playerPos, 0x4C - 0x40);
        memcpy(&recSaved.target, &rgrecCameraMode1DE4B4[i].target, 0x70 - 0x54);
        recSaved.dwPlayerObject = ObjectToSavedId(rgrecCameraMode1DE4B4[i].pvPlayerObject);
        WriteBlock((char *)&recSaved, sizeof(SavedCameraModeRecord), file);
        if (&rgrecCameraMode1DE4B4[i] == recCameraState1DE95C.pvMode)
        {
            iModeNumber = i;
        }
    }

    WriteFileInt(iModeNumber, file);
    iBlockEnd = (int)ftell(file);
    fseek(file, iBlockStart - 4, SEEK_SET);
    WriteChunkSize(iBlockEnd - iBlockStart, file);
    fseek(file, 0, SEEK_END);

    return ferror(file) == 0;
}

// Address: 0x0004DDF7
int LoadCameraModeChunk(FILE *file)
{
    LOG_INCOMPLETE_FUNCTION()

    SavedCameraModeRecord recSaved;
    CameraModeRecord *pvMode;
    ObjectRecord *pvPlayer;
    int iMode;
    int iCount;
    int i;

    rewind(file);
    if (FindChunkSize("SVCM", file) == 0)
    {
        return FALSE;
    }

    iCount = ReadFileInt(file);
    for (i = 0; i < iCount; i++)
    {
        ReadBlock((char *)&recSaved, sizeof(SavedCameraModeRecord), file);
        pvPlayer = FindSavedObjectById(recSaved.dwPlayerObject);
        pvMode = &rgrecCameraMode1DE4B4[i];

        memcpy(&recSaved.angles, &pvMode->angles, sizeof(CameraAngleOffset));

        memcpy(&pvMode->pos, &recSaved.pos, 0x3C - 0x00);
        memcpy(&pvMode->playerPos, &recSaved.playerPos, 0x4C - 0x40);
        memcpy(&pvMode->target, &recSaved.target, 0x70 - 0x54);

        pvMode->pvPlayerObject = pvPlayer;
        if (pvPlayer != NULL)
        {
            pvMode->piPositionX = &pvPlayer->recPosition.iX;
            pvMode->pvAim = (CameraPositionOffset *)&pvPlayer->recAngle.iX;
        }
        else
        {
            pvMode->piPositionX = NULL;
            pvMode->pvAim = NULL;
        }
    }

    iMode = ReadFileInt(file);
    recCameraState1DE95C.pvMode = &rgrecCameraMode1DE4B4[iMode];
    if (recCameraState1DE95C.pvMode->pvPlayerObject == NULL)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "savegame.c");
        SysExit(97);
    }

    return feof(file) == 0;
}

// Address: 0x0004F73C
int DebugRequest4F73C()
{
    LOG_INCOMPLETE_FUNCTION()

    char *pvScreenBuffer = NULL;

    SaveFrameTimingState();
    pvScreenBuffer = Capture3dfxScreen();
    CaptureSaveGameThumbnail();
    ShowScreenMessage("Game Saved.");
    CaptureSaveGamePreview();
    SaveGame(0, "Quick Save Game");

    Sleep(500);

    Restore3dfxScreen(pvScreenBuffer, 0);
    Swap3dfxBuffers(1);
    Restore3dfxScreen(pvScreenBuffer, 1);

    return RestoreFrameTimingState();
}

