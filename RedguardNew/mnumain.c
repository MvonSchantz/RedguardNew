
#include "redguard.h"
#include "mnumain.h"

#include "WatcomEmulation.h"
#include "DosEmulation.h"
#include "ini.h"
#include "log.h"
#include "main.h"
#include "memory.h"
#include "system.h"

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "3dfx.h"
#include "glideext.h"
#include "3dlib.h"
#include "3dobjman.h"
#include "andyvid.h"
#include "animate.h"
#include "bsfile5.h"
#include "camera.h"
#include "candle.h"
#include "collide.h"
#include "combat.h"
#include "compass.h"
#include "console.h"
#include "control.h"
#include "dialog.h"
#include "disk.h"
#include "fileio.h"
#include "findedge.h"
#include "flags.h"
#include "fxtex.h"
#include "heapman.h"
#include "hitask.h"
#include "item.h"
#include "keyboard.h"
#include "logbook.h"
#include "map.h"
#include "mnuinv.h"
#include "mprintf.h"
#include "mouse.h"
#include "object.h"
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
#include "task.h"
#include "transfer.h"
#include "usermark.h"
#include "vector.h"
#include "video.h"
#include "world.h"
#include "xngine.h"
#include "windows.h"
#include "io.h"
#include "fcntl.h"
#include "sys/stat.h"
#include "direct.h"

#include "SmackEmulation.h"
#include "KeyboardEmulation.h"

#if defined(_DEBUG) && defined(MENU_STATE_LOG) && MENU_STATE_LOG
static int iMenuFrameNumber = 0;

static void DumpMenuBoardState(const char *pSiteName, int iMenuFrame)
{
    GrState recState;

    grGlideGetState(&recState);

    FILE *ptrStateLogFile = fopen("MENUSTATE.LOG", "a");
    if (ptrStateLogFile == NULL)
    {
        return;
    }

    fprintf(ptrStateLogFile, "site %s frame %d buffer %d mask %d/%d aux %d alpha %d cull %d\n",
        pSiteName, iMenuFrame, recState.iRenderBuffer, recState.fColorMaskRgb,
        recState.fColorMaskAlpha, recState.fAuxWriteMask, recState.fAlphaBufferEnabled,
        recState.iCullMode);
    fprintf(ptrStateLogFile, "  depth %d/%d/%d blend %d/%d %d/%d test %d/%d lighting %d ckey %d/%06x\n",
        recState.iDepthBufferMode, recState.iDepthBufferFunction, recState.iDepthMask,
        recState.iAlphaBlendRgbSource, recState.iAlphaBlendRgbDest,
        recState.iAlphaBlendAlphaSource, recState.iAlphaBlendAlphaDest,
        recState.iAlphaTestFunction, recState.iAlphaTestReferenceValue,
        recState.fAlphaControlsITRGBLighting, recState.iChromakeyMode, recState.dwChromakeyValue);
    fprintf(ptrStateLogFile, "  clip %u,%u,%u,%u cc %d rgb %d/%d local %d other %d inv %d delta0 %d cca %d/%d alpha %d/%d/%d/%d inv %d as %d\n",
        recState.dwClipMinX, recState.dwClipMinY, recState.dwClipMaxX, recState.dwClipMaxY,
        recState.iColorCombineFunction, recState.iColorCombineRgbFunction,
        recState.iColorCombineRgbFactor, recState.iColorCombineLocal,
        recState.iColorCombineOther, recState.bColorCombineInvert,
        recState.bColorCombineDelta0Mode, recState.iColorCombineAlphaFunction,
        recState.iColorCombineAlphaFactor, recState.iAlphaCombineFunction,
        recState.iAlphaCombineFactor, recState.iAlphaCombineLocal,
        recState.iAlphaCombineOther, recState.bAlphaCombineInvert, recState.iAlphaSource);
    fprintf(ptrStateLogFile, "  dither %d fog %d/%06x gamma %f constant %06x lfb alpha %d depth %d swizzle %d swap %d fmt %d\n",
        recState.iDitherMode, recState.iFogMode, recState.dwFogColor, recState.fGammaCorrection,
        recState.dwConstantColor, recState.bLfbConstantAlpha, recState.wLfbConstantDepth,
        recState.fLfbSwizzleBytes, recState.fLfbSwapWords, recState.iLfbWriteColorFormat);

    for (int iUnit = 0; iUnit < GLIDE_NUM_TMU; iUnit++)
    {
        GlideTmuState *ptrTmu = &recState.tmuState[iUnit];

        fprintf(ptrStateLogFile, "  tmu%d lod %d..%d aspect %d fmt %d data %08x mm %d blend %d\n",
            iUnit, ptrTmu->tSourceInfo.smallLod, ptrTmu->tSourceInfo.largeLod,
            ptrTmu->tSourceInfo.aspectRatio, ptrTmu->tSourceInfo.format,
            (unsigned int) (size_t) ptrTmu->tSourceInfo.data, ptrTmu->mipMapMode,
            ptrTmu->fLodBlend);
        fprintf(ptrStateLogFile, "  tmu%d filter %d/%d clamp %d/%d combine %d/%d/%d/%d detail %d/%d/%f bias %f\n",
            iUnit, ptrTmu->minFilterMode, ptrTmu->magFilterMode, ptrTmu->sClampMode,
            ptrTmu->tClampMode, ptrTmu->combineFunction, ptrTmu->rgbCombineFunction,
            ptrTmu->rgbCombineFactor, ptrTmu->alphaCombineFunction, ptrTmu->iDetailBias,
            ptrTmu->bDetailScale, ptrTmu->fDetailMax, ptrTmu->fLodBias);
        fprintf(ptrStateLogFile, "  tmu%d base %08x mip %d nccmip %d/%d nextncc %d ncc0y %d,%d ncc1y %d,%d\n",
            iUnit, ptrTmu->dwFreeMemBase, ptrTmu->mMipMapId, ptrTmu->rgNccMipMapId[0],
            ptrTmu->rgNccMipMapId[1], ptrTmu->iNextNccTable,
            ptrTmu->tTable[0].nccTable.yRGB[0], ptrTmu->tTable[0].nccTable.yRGB[15],
            ptrTmu->tTable[1].nccTable.yRGB[0], ptrTmu->tTable[1].nccTable.yRGB[15]);
    }

    fclose(ptrStateLogFile);
}
#endif

// Address: 0x001F65A8
char strMenuSelectionText[MENU_SELECTION_TEXT_SIZE];

// Address: 0x001F65E8
MenuItemList1F65E8 recMenuItemList1F65E8;

// Address: 0x001F65F0
int bCommandKeyAKeyDown1F65F0;

// Address: 0x001F65F4
int iMenuTraverseCountdown1F65F4;

// Address: 0x001F65F8
int iMenuTraverseLastTick1F65F8;

// Address: 0x001F65FC
MenuStart1F65FC recMenuStart1F65FC;

// Address: 0x001F6604
FontBlock *pvMenuFont;

// Address: 0x001F6608
int iMenuCommittedSelection1F6608;

// Address: 0x001F660C
FontBlock *pvDialogFont;

// Address: 0x001F6610
int iDialogMaxTextWidth;

// Address: 0x001F6614
int iDialogMaxLines;

// Address: 0x001F6618
FontBlock *pvMenuUsedFont;

// Address: 0x001F661C
FontBlock *pvMenuSelectFont;

// Address: 0x001F6620
int iMenuTraverseKeyState1F6620;

// Address: 0x001F6624
int iDialogMaxDistance;

// Address: 0x001F6628
int iMenuSelection;

// Address: 0x001F662C
int iMenuTraverseDelay;

// Address: 0x001F6630
int iDialogMaxMenuItems;

// Address: 0x001F6634
DialogLine *pvDialogLines;

// Address: 0x001F6638
uint32_t dwDialogFlags;

// Address: 0x0009B71D
void OpenMenuData(void)
{
    LOG_INCOMPLETE_FUNCTION()

    recMenuStart1F65FC.recPosition.iX = atoi_(ReadIniFileString("system.ini", "dialog", "menu_start_x"));
    recMenuStart1F65FC.recPosition.iY = atoi_(ReadIniFileString("system.ini", "dialog", "menu_start_y"));

    iMenuTraverseDelay = atoi_(ReadIniFileString("system.ini", "dialog", "menu_traverse_delay"));
    if (iMenuTraverseDelay == 0)
    {
        iMenuTraverseDelay = 1;
    }

    dwDialogFlags = ((uint32_t)(uint16_t)ReadIniFileInt("system.ini", "dialog", "dialog_print_text") << 16)
        | (uint32_t)(uint16_t)ReadIniFileInt("system.ini", "dialog", "dialog_use_speech");

    iDialogMaxDistance = atoi_(ReadIniFileString("system.ini", "dialog", "dialog_max_distance"));

    iDialogMaxMenuItems = atoi_(ReadIniFileString("system.ini", "dialog", "dialog_max_menu_items"));
    if (iDialogMaxMenuItems < 300)
    {
        iDialogMaxMenuItems = 300;
    }

    iDialogMaxLines = atoi_(ReadIniFileString("system.ini", "dialog", "dialog_max_dialog_lines"));
    if (iDialogMaxLines < 16)
    {
        iDialogMaxLines = 16;
    }

    iDialogMaxTextWidth = atoi_(ReadIniFileString("system.ini", "dialog", "dialog_max_text_width"));
    if (iDialogMaxTextWidth < 150)
    {
        iDialogMaxTextWidth = 150;
    }

    pvDialogLines = AllocateMemory(sizeof(DialogLine) * (size_t)iDialogMaxLines);
    recMenuItemList1F65E8.pvItems = AllocateMemory(sizeof(MenuItem) * (size_t)iDialogMaxMenuItems);

    memset(pvDialogLines, 0, sizeof(DialogLine) * (size_t)iDialogMaxLines);
    memset(recMenuItemList1F65E8.pvItems, 0, sizeof(MenuItem) * (size_t)iDialogMaxMenuItems);

    pvMenuFont = pvNormFont1A2DD5;
    pvMenuSelectFont = pvRedSelFont;
    pvMenuUsedFont = pvUsedFont1A2DD9;
    pvDialogFont = pvRedSelFont;

    recMenuItemList1F65E8.iCount = 0;

    memset(&recMenuItemList1F65E8.pvItems[0].strText, 0, sizeof(void *));

    iMenuSelection = 0;
}

// Address: 0x0009B6CE
void DeinitializeMenuSystem(void)
{
    LOG_INCOMPLETE_FUNCTION()

    if (pvDialogLines != NULL)
    {
        FreeMemory(pvDialogLines);
        pvDialogLines = NULL;
    }

    if (recMenuItemList1F65E8.pvItems != NULL)
    {
        FreeMemory(recMenuItemList1F65E8.pvItems);
        recMenuItemList1F65E8.pvItems = NULL;
    }
}

// Address: 0x001A6DBF
char *pvSaveGameText1A6DBF;

// Address: 0x001A6F6A
int bPreLighting1A6F6A = TRUE;

// Address: 0x001A64AA
int iMovieNumber1A64AA;

// Address: 0x001F9D85
MenuMovieRecord rgMenuMovie1F9D85[MENU_MOVIE_COUNT];

// Address: 0x001F9BBC
int bMenuPreloadSprites1F9BBC;

// Address: 0x001F9BD4
BitmapEntry *pvMessageBoxBitmap1F9BD4;

// Address: 0x001F9BEC
BitmapEntry *pvMenuMovieBitmap1F9BEC;

// Address: 0x001F9BF8
BitmapEntry *pvMenuCheckBitmap1F9BF8;

// Address: 0x001F9C00
BitmapEntry *pvMenuSliderBitmap1F9C00;

// Address: 0x001F9C12
int16_t wMenuHiRes1F9C12;

// Address: 0x001E0368
char *pvSaveBuffer1E0368;

// Address: 0x001A6577
MenuPageRecord rgMenuPages[MENU_PAGE_COUNT] =
{
    { "MENUA001.3D", { 384, 28, 396 }, { 0, 1024, 0 } },
    { "MB_PG01.3D", { 384, 28, 390 }, { 0, 1024, 0 } },
    { "MB_TABLE.3D", { 150, -72, 550 }, { 0, 1024, 0 } },
    { "MB_PG02.3D", { 384, 28, 392 }, { 0, 1024, 0 } },
    { NULL, { 0, 0, 0 }, { 0, 0, 0 } },
    { "MB_PG03.3D", { 384, 28, 394 }, { 0, 1024, 0 } },
    { NULL, { 0, 0, 0 }, { 0, 0, 0 } },
    { NULL, { 0, 0, 0 }, { 0, 0, 0 } },
};

// Address: 0x001A64C2
MenuKeyBinding rgMenuKeyBindings[MENU_KEY_BINDING_COUNT] =
{
    { "KEY_UP", (unsigned char *)&rgControlKeys1A20D2[0], 0x8A48, 1 },
    { "KEY_DOWN", (unsigned char *)&rgControlKeys1A20D2[1], 0x8B50, 1 },
    { "KEY_LEFT", (unsigned char *)&rgControlKeys1A20D2[2], 0x884B, 1 },
    { "KEY_RIGHT", (unsigned char *)&rgControlKeys1A20D2[3], 0x894D, 1 },
    { "KEY_A", (unsigned char *)&rgControlKeys1A20D2[4], 0x872A, 1 },
    { "KEY_B", (unsigned char *)&rgControlKeys1A20D2[5], 0x8539, 1 },
    { "KEY_C", (unsigned char *)&rgControlKeys1A20D2[6], 0x8638, 1 },
    { "KEY_D", (unsigned char *)&rgControlKeys1A20D2[7], 0x841D, 1 },
    { "INVENTORY_KEY", &rgInventoryKeys1A6DCD[0], 0x0017, 0 },
    { "QUICK_SWORD_KEY", &rgInventoryKeys1A6DCD[1], 0x001F, 0 },
    { "QUICK_HEALTH_KEY", &rgInventoryKeys1A6DCD[2], 0x0023, 0 },
    { "MAP_KEY", &rgInventoryKeys1A6DCD[3], 0x0032, 0 },
    { "LOG_KEY", &rgInventoryKeys1A6DCD[4], 0x0026, 0 },
    { "NEXT_KEY", &rgItemKeys1A41F7[0], 0x0034, 0 },
    { "PREV_KEY", &rgItemKeys1A41F7[1], 0x0033, 0 },
};

// Address: 0x001F8AFC
char rgMenuKeyNames1F8AFC[MENU_KEY_NAME_COUNT][MENU_KEY_NAME_SIZE];

// Address: 0x001A6567
char strMenuWaitingKey1A6567[MENU_KEY_NAME_SIZE] = "WAITING";

// Address: 0x00193908
char strGameDescription193908[0x11] = "Game Description";

// Address: 0x00193919
char strGameDescription193919[0x11] = "Game Description";

// Address: 0x001F9BD0
int iMainMenuMode;

// Address: 0x001F9BC0
int dwMenuTimerTick;

// Address: 0x001F9BC4
int iMenuRedbookVolume1F9BC4;

// Address: 0x001F9BC8
int dwMenuTimerDelta;

// Address: 0x001F9BD8
int iMenuKeyCode;

// Address: 0x001F9BDC
int iMenuPage;

// Address: 0x001F9BFC
MenuPageRecord *pvMenuPage;

// Address: 0x001F9BF4
int iSaveGameFirstPage1F9BF4;
int iSaveGameFirstOffset1F9BCC;
int iSaveGameLastPage1F9BE4;
int iSaveGameNewOffset1F9BE0;
int iSaveGameNewPage1F9BE8;
int iSaveGameLastOffset1F9BF0;

// Address: 0x001F9C04
int iMenuScreenScale1F9C04;
int iMenuScreenResolution1F9C08;

// Address: 0x001F86FC
int rg3dfxTextureRowTableSave1F86FC[MENU_TEXTURE_ROW_SAVE_COUNT];

// Address: 0x001FA371
char bMenuWaitingKeyBlink1FA371;

// Address: 0x001F9C10
int16_t wMenuKeyCapture1F9C10;

// Address: 0x001F9C14
MenuCamera1F9C14 recMenuCamera1F9C14;

// Address: 0x001F9C44
MenuMovieSlot rgMenuMovieSlot1F9C44[MENU_MOVIE_SLOT_COUNT];

// Address: 0x001F9D84
unsigned char bMenuMovieActive1F9D84;

// Address: 0x001FA370
unsigned char bMenuExitState;

// Address: 0x001FA372
unsigned char bMenuFadeRestore;

// Address: 0x001A6EF1
MenuAmbientColor1A6EF1 recMenuAmbientColor1A6EF1 = { { 128.0f, 128.0f, 128.0f } };

// Address: 0x001A6FF2
MenuAmbientColorSHL81A6FF2 recMenuAmbientSHL81A6FF2 = { { 256, 256, 256 } };

// Address: 0x001A6DBB
int iMenuSavedTextureGroup1A6DBB = FXTEX_STATE_DEFAULT;

// Address: 0x001E036C
SavedCameraPosition1E036C recSavedCameraPosition1E036C;

// Address: 0x001F003C
SystemGameBounds1F003C recSystemGameBounds1F003C;

// Address: 0x000B0BF8
static void LoadMenuKeyDefinitions()
{
    LOG_INCOMPLETE_FUNCTION()

    char *strKey;
    char *strValue;
    int iKeyIndex;
    int iScanCode;
    MenuKeyBinding *pvBinding;

    perhaps_ParseStrictMode = TRUE;

    for (iKeyIndex = 0; iKeyIndex < MENU_KEY_NAME_COUNT; iKeyIndex++)
    {
        strKey = ReadIniFileIndexedString("KEYS.INI", "DEFINED", "key", iKeyIndex);
        if (strKey != NULL)
        {
            strupr(strKey);
            strncpy(rgMenuKeyNames1F8AFC[iKeyIndex], strKey, MENU_KEY_NAME_SIZE - 1);
        }
        else
        {
            sprintf(rgMenuKeyNames1F8AFC[iKeyIndex], "UNKN %d", iKeyIndex);
        }
    }

    strValue = ReadIniFileString("KEYS.INI", "MISC", "waiting_message");
    if (strValue != NULL)
    {
        strupr(strValue);
        strncpy(strMenuWaitingKey1A6567, strValue, MENU_KEY_NAME_SIZE - 1);
    }

    perhaps_ParseStrictMode = FALSE;

    for (iKeyIndex = 0; iKeyIndex < MENU_KEY_BINDING_COUNT; iKeyIndex++)
    {
        pvBinding = &rgMenuKeyBindings[iKeyIndex];

        if ((pvBinding->bFlags & 1) != 0)
        {
            sprintf(strLoadGamePrompt, "%s[0]", pvBinding->strName);
        }
        else
        {
            strcpy(strLoadGamePrompt, pvBinding->strName);
        }

        strValue = ReadIniFileString("KEYS.INI", "INPUT", strLoadGamePrompt);
        if (strValue != NULL)
        {
            if (strlen(strValue) == 1)
            {
                iScanCode = GetScanCodeForCharacter(*strValue) & 0xFF;
            }
            else
            {
                iScanCode = atoi_(strValue);
            }

            if (iScanCode != 0)
            {
                pvBinding->rgKeys[0] = (unsigned char)iScanCode;
            }
            else
            {
                pvBinding->rgKeys[0] = (unsigned char)pvBinding->wDefaultKeys;
            }
        }

        if ((pvBinding->bFlags & 1) != 0)
        {
            sprintf(strLoadGamePrompt, "USER_%s", pvBinding->strName);
            iScanCode = ReadIniFileInt("KEYS.INI", "INPUT", strLoadGamePrompt) & 1;
            pvBinding->bFlags = (char)((pvBinding->bFlags & ~2) | (iScanCode << 1));

            sprintf(strLoadGamePrompt, "%s[1]", pvBinding->strName);
            strValue = ReadIniFileString("KEYS.INI", "INPUT", strLoadGamePrompt);
            if (strValue != NULL)
            {
                if (strlen(strValue) == 1)
                {
                    iScanCode = GetScanCodeForCharacter(*strValue) & 0xFF;
                }
                else
                {
                    iScanCode = atoi_(strValue);
                }

                if (iScanCode != 0)
                {
                    pvBinding->rgKeys[1] = (unsigned char)iScanCode;
                }
                else
                {
                    pvBinding->rgKeys[1] = (unsigned char)(pvBinding->wDefaultKeys >> 8);
                }
            }
        }
    }
}

// Address: 0x000B0B60
// Address: 0x000B0B60
static void FreeMenuMovieTextChains()
{
    LOG_INCOMPLETE_FUNCTION()

    MenuMovieTextEntry *pvText;
    MenuMovieTextEntry *pvNextText;
    int iSlot;

    for (iSlot = 0; iSlot < MENU_MOVIE_COUNT; iSlot++)
    {
        pvText = rgMenuMovie1F9D85[iSlot].pTextChain;
        rgMenuMovie1F9D85[iSlot].pTextChain = NULL;
        while (pvText != NULL)
        {
            pvNextText = pvText->pNext;
            if (pvText->strText != NULL)
            {
                FreeMemory(pvText->strText);
                pvText->strText = NULL;
            }
            if (pvText != NULL)
            {
                FreeMemory(pvText);
                pvText = NULL;
            }
            pvText = pvNextText;
        }
    }
}

// Address: 0x000AB64F
int OpenMainMenu(void)
{
    LOG_INCOMPLETE_FUNCTION()

    WriteLogHeader("MENU.LOG");
    LoadMenuKeyDefinitions();
    bMenuPreloadSprites1F9BBC = ReadIniFileInt("MENU.INI", "GENERAL", "preload_sprites");
    if (bMenuPreloadSprites1F9BBC != 0)
    {
        pvMenuMovieBitmap1F9BEC = OpenBitmap("SYSTEM\\MM_MOVIE.GXA", rgbStartupPalette201FB8);
        pvMenuCheckBitmap1F9BF8 = OpenBitmap("SYSTEM\\MM_CHECK.GXA", rgbStartupPalette201FB8);
        pvMenuSliderBitmap1F9C00 = OpenBitmap("SYSTEM\\MM_SLIDER.GXA", rgbStartupPalette201FB8);
    }

    wMenuHiRes1F9C12 = (int16_t)ReadIniFileInt("MENU.INI", "GENERAL", "hi_res_menu");

    if (recSaveGamePreview1A3967.strText == NULL)
    {
        recSaveGamePreview1A3967.strText = AllocateMemory(0x80);
    }

    if (recSaveGamePreview1A3967.pvThumbnail == NULL)
    {
        recSaveGamePreview1A3967.pvThumbnail = AllocateMemory(SAVEGAME_PREVIEW_SIZE);
    }

    if (pvSaveBuffer1E0368 == NULL)
    {
        pvSaveBuffer1E0368 = AllocateMemory(SAVEGAME_THUMBNAIL_SIZE);
    }

    return 0;
}

// Address: 0x000AB733
int CloseMainMenu(void)
{
    LOG_INCOMPLETE_FUNCTION()

    FreeLinkedChain(pvMenuMovieBitmap1F9BEC);
    pvMenuMovieBitmap1F9BEC = NULL;
    FreeLinkedChain(pvMenuCheckBitmap1F9BF8);
    pvMenuCheckBitmap1F9BF8 = NULL;
    FreeLinkedChain(pvMenuSliderBitmap1F9C00);
    pvMenuSliderBitmap1F9C00 = NULL;

    if (pvSaveGameText1A6DBF != NULL)
    {
        FreeMemory(pvSaveGameText1A6DBF);
        pvSaveGameText1A6DBF = NULL;
    }

    FreeMenuMovieTextChains();
    FreeSaveGameThumbnail();

    if (recSaveGamePreview1A3967.strText != NULL)
    {
        FreeMemory(recSaveGamePreview1A3967.strText);
        recSaveGamePreview1A3967.strText = NULL;
    }

    if (pvSaveBuffer1E0368 != NULL)
    {
        FreeMemory(pvSaveBuffer1E0368);
        pvSaveBuffer1E0368 = NULL;
    }

    return 0;
}

// Address: 0x000AFD34
void SetMenuCameraPosition(int iX, int iY, int iZ)
{
    LOG_INCOMPLETE_FUNCTION()

    recMenuCamera1F9C14.iXWork = iX;
    recMenuCamera1F9C14.recPosition.iX = iX;
    recMenuCamera1F9C14.iYWork = iY;
    recMenuCamera1F9C14.recPosition.iY = iY;
    recMenuCamera1F9C14.iZWork = iZ;
    recMenuCamera1F9C14.recPosition.iZ = iZ;
}

// Address: 0x000AFD86
void SetMenuCameraAngles(int iAngleX, int iAngleY, int iAngleZ)
{
    LOG_INCOMPLETE_FUNCTION()

    recMenuCamera1F9C14.iAngleXWork = iAngleX;
    recMenuCamera1F9C14.recAngle.iX = iAngleX;
    recMenuCamera1F9C14.iAngleYWork = iAngleY;
    recMenuCamera1F9C14.recAngle.iY = iAngleY;
    recMenuCamera1F9C14.iAngleZWork = iAngleZ;
    recMenuCamera1F9C14.recAngle.iZ = iAngleZ;
}

// Address: 0x000AFDD8
void StartMenuMovie(int iX, int iY, int iZ, int iAngleX, int iAngleY, int iAngleZ, float fltStep)
{
    LOG_INCOMPLETE_FUNCTION()

    int iSlot = FindFreeMenuMovieSlot();

    if (iSlot != -1)
    {
        if (iMainMenuMode == 5 || iMainMenuMode == 6 || iMainMenuMode == 7 || iMainMenuMode == 8 || iMainMenuMode == 9)
        {
            iMainMenuMode = 0;
        }

        rgMenuMovieSlot1F9C44[iSlot].recPosition.iX = iX;
        rgMenuMovieSlot1F9C44[iSlot].recPosition.iY = iY;
        rgMenuMovieSlot1F9C44[iSlot].recPosition.iZ = iZ;
        rgMenuMovieSlot1F9C44[iSlot].recAngle.iX = iAngleX;
        rgMenuMovieSlot1F9C44[iSlot].recAngle.iY = iAngleY;
        rgMenuMovieSlot1F9C44[iSlot].recAngle.iZ = iAngleZ;
        rgMenuMovieSlot1F9C44[iSlot].fltFactor = fltStep;
        rgMenuMovieSlot1F9C44[iSlot].fltStep = fltStep;
        bMenuMovieActive1F9D84 |= 1;
    }
}

// Address: 0x000AFEC5
void SetMenuPageSlider(int iPage, int iSliderMin, int iSliderMax, int iSliderDelay)
{
    LOG_INCOMPLETE_FUNCTION()

    MenuPageRecord *pvPage;

    if (iPage < MENU_PAGE_COUNT)
    {
        if (iMainMenuMode == 5 || iMainMenuMode == 6 || iMainMenuMode == 7 || iMainMenuMode == 8 || iMainMenuMode == 9)
        {
            iMainMenuMode = 0;
        }

        pvPage = &rgMenuPages[iPage];

        if (pvPage->iFrameCount != 0 && pvPage->iFrameCount >= iSliderMax && pvPage->iFrameCount >= iSliderMin)
        {
            pvPage->iSliderMin = iSliderMin;
            pvPage->iSliderMax = iSliderMax;
            pvPage->iSliderDelay = iSliderDelay;

            if (iSliderDelay == 0)
            {
                pvPage->iSlider = iSliderMin;
            }
        }
    }
}

// Address: 0x000B0388
int FindFreeMenuMovieSlot(void)
{
    LOG_INCOMPLETE_FUNCTION()

    int i;

    for (i = 0; i < MENU_MOVIE_SLOT_COUNT; i++)
    {
        if ((*(int *)&rgMenuMovieSlot1F9C44[i].fltStep & 0x7FFFFFFF) == 0)
        {
            return i;
        }
    }

    return MENU_MOVIE_SLOT_COUNT;
}

// Address: 0x000B0337
void MaskMenuCameraAngles(void)
{
    LOG_INCOMPLETE_FUNCTION()

    recMenuCamera1F9C14.iAngleXWork &= 0x7FF;
    recMenuCamera1F9C14.iAngleYWork &= 0x7FF;
    recMenuCamera1F9C14.iAngleZWork &= 0x7FF;
    recMenuCamera1F9C14.recAngle.iX &= 0x7FF;
    recMenuCamera1F9C14.recAngle.iY &= 0x7FF;
    recMenuCamera1F9C14.recAngle.iZ &= 0x7FF;
}

// Address: 0x000ACB4E
MenuPageItem *MoveMenuItem(int iDirection)
{
    LOG_INCOMPLETE_FUNCTION()

    MenuPageItem *pvItem = pvMenuPage->pvCurrentItem;

    do
    {
        if (iDirection == 1)
        {
            pvItem = pvItem->pvNext;
        }
        else
        {
            pvItem = pvItem->pvPrevious;
        }

        if (pvItem != 0 && (pvItem->bFlags & 1) != 0 && (pvItem->bFlags & 8) == 0 && pvItem->strText[0] != '\0')
        {
            return pvItem;
        }
    } while (pvItem != 0);

    return 0;
}

// Address: 0x000B1AAA
int ShowVersionInfo(void)
{
    LOG_INCOMPLETE_FUNCTION()

    if (recKeyboardData2055C0.rgKeyState[59] != 0)
    {
        recKeyboardData2055C0.rgKeyState[59] = 0;
        sprintf(strLoadGamePrompt, "Redguard v%s\nBuild %s\nSaveGame v%s\nConsole v%s",
                strVersion, strBuildNumber, strSaveGameVersion, strConsoleVersion);

        return ShowMessageBox(320, 160, strLoadGamePrompt, NULL, "OK");
    }

    return 0;
}

// Address: 0x000AB924
int ShowMainMenu(int iMode)
{
    LOG_INCOMPLETE_FUNCTION()

    int iKey;
    int iSaveNumber;
    int iResolution;
    int iSavedResolution;
    int iDeleteRemainder;
    int iPage;
#if defined(PORTED)
    int iTraverseCountdown = 0;
#else
    int iTraverseCountdown;
#endif
    MenuPageRecord *pvPage;
    MenuPageItem *pvItem;
    MenuKeyBinding *pvBinding;
    SaveGameRecord *pvRecord;

#if defined(_DEBUG) && defined(LOG_GLIDE_FRAME) && LOG_GLIDE_FRAME
    static int iMenuFrameCaptureInProgress = 0;
#endif

    iSavedResolution = -1;
    iMainMenuMode = iMode;
    iSavedGameSlotToLoad = 0;
    SaveFrameTimingStateUnconditional();

    if (iMainMenuMode == 1)
    {
        PlayRedbookTrack(2);
        SetRedbookVolume(ReadIniFileInt("SYSTEM.INI", "system", "redbook_volume"));
    }

    RtxRefreshChain();
    ClearDialogLines();
    StopAllSoundHandles();
    CaptureSaveGameThumbnail();

    if (iMainMenuMode != 1 && iMainMenuMode != 4)
    {
        CaptureSaveGamePreview();
    }

    iMenuSavedTextureGroup1A6DBB = iTextureGroup1A824C;
    iTextureGroup1A824C = FXTEX_GROUP_ART_LOAD;

    if (iMainMenuMode == 2)
    {
        PauseRedbook();
        PlayMenuMovie(0, 4, 0);
        ShowMenuIntro();
        ResumeRedbook();
    }

    OpenCommonROB("MENU.ROB");
    BuildMenuPages();

    if (iSavedResolution != -1)
    {
        SwitchScreenMode(1);
    }

    bMenuFadeRestore = 0;
    bMenuExitState = 0;
    recMenuAmbientColor1A6EF1.recColor.fltRed = 128.0f;
    recMenuAmbientColor1A6EF1.recColor.fltGreen = 128.0f;
    recMenuAmbientColor1A6EF1.recColor.fltBlue = 128.0f;
    ClearRenderBuffer(1);
    iXngineAmbientLightSHL8 = 0x2000;
    recMenuAmbientSHL81A6FF2.recColor.iRed = 256;
    recMenuAmbientSHL81A6FF2.recColor.iGreen = 256;
    recMenuAmbientSHL81A6FF2.recColor.iBlue = 256;

    switch (iMainMenuMode)
    {
        case 1:
            SetMenuCameraPosition(408, 0, 0);
            SetMenuCameraAngles(0, 0, 0);
            StartMenuMovie(172, 204, -152, -116, 0, 0, 0.15f);
            StartMenuMovie(172, 204, -152, 0, 0, 0, 0.15f);
            StartMenuMovie(0, 0, 0, 116, 0, 0, 0.15f);
            rgMenuPages[0].iSlider = rgMenuPages[0].iFrameCount - 1;
            SetMenuPageSlider(0, rgMenuPages[0].iFrameCount - 1, 0, 1);
            bMenuFadeRestore = (unsigned char)iSystemStartFade;
            SetStartupFade(-1);
            break;

        case 5:
            CountSaveGames();
            SelectMenuPage(1);
            break;

        case 6:
            SelectMenuPage(2);
            break;

        case 7:
            SelectMenuPage(5);
            break;

        case 8:
            SelectMenuPage(6);
            break;

        case 9:
            SelectMenuPage(7);
            break;

        default:
            SetMenuCameraPosition(-4, -100, 240);
            SetMenuCameraAngles(0, 0, 0);
            StartMenuMovie(0, 0, 0, 0, 0, 0, 0.15f);
            break;
    }

    PushTextState(pvTextFont1A2DE5, 1, 0, strTextBuffer200CB8);
    pvTextBuffer2006A0 = NULL;
    iSystemDisableText = 0;

    if (bMenuFadeRestore == 0)
    {
        Init3dfxSurface(0, 0);
    }

    while (recKeyboardData2055C0.rgKeyState[1])
    {
#if defined(PORTED)
            Keyboard_Pump();
            delay(1);
#endif
        ;
    }

    while (1)
    {
        while (dwMenuTimerTick == (int)Dos_GetTimerTick())
        {
            ;
        }

        dwMenuTimerDelta = (int)Dos_GetTimerTick() - dwMenuTimerTick;
        dwMenuTimerTick = (int)Dos_GetTimerTick();

#if defined(_DEBUG) && defined(MENU_STATE_LOG) && MENU_STATE_LOG
        iMenuFrameNumber++;
#endif

        AdvanceMenuMovie();
        rec3dfxCameraPosition2CA268.recPosition.fltX = (float)recMenuCamera1F9C14.recPosition.iX;
        rec3dfxCameraPosition2CA268.recPosition.fltY = (float)recMenuCamera1F9C14.recPosition.iY;
        rec3dfxCameraPosition2CA268.recPosition.fltZ = (float)recMenuCamera1F9C14.recPosition.iZ;
        PrepareFrameRate();
        ReadMovementKeys();
        ReadModifierKeys();

        if (iMenuKeyCode != 0)
        {
            if ((dwMenuTimerTick % 4) == 0)
            {
                DrawMenuPage(iMenuPage);
            }

            if (wMenuKeyCapture1F9C10 == 0)
            {
                if (iMenuKeyCode == 1)
                {
                    iMenuKeyCode = ReadMenuKey();
                    wMenuKeyCapture1F9C10 = 1;

                    if (iMenuKeyCode == 0)
                    {
                        DrawMenuPage(iMenuPage);
                    }
                }
                else
                {
                    iKey = CaptureMenuKey((unsigned char)iMenuKeyCode);

                    if (iKey >= -1)
                    {
                        if (iKey <= -1)
                        {
                            flatsound(0, MENU_SOUND_EFFECT_KEY_CAPTURE, 0, 0);
                        }
                        else if (iKey <= 1)
                        {
                            flatsound(0, MENU_SOUND_EFFECT_KEY_BOUND, 0, 0);
                            pvBinding = &rgMenuKeyBindings[pvMenuPage->pvCurrentItem->iCommand - MENU_KEY_COMMAND_FIRST];

                            if ((pvBinding->bFlags & 1) != 0)
                            {
                                pvBinding->rgKeys[iMenuKeyCode > 127 ? 1 : 0] = (unsigned char)iMenuKeyCode;

                                if (iMenuKeyCode <= 127)
                                {
                                    pvBinding->bFlags = (char)(pvBinding->bFlags & ~2);
                                }
                                else
                                {
                                    pvBinding->bFlags = (char)(pvBinding->bFlags | 2);
                                }
                            }
                            else
                            {
                                pvBinding->rgKeys[0] = (unsigned char)iMenuKeyCode;
                                pvBinding->bFlags = (char)(pvBinding->bFlags & ~2);
                            }

                            SaveMenuKeyDefinition(pvMenuPage->pvCurrentItem->iCommand - MENU_KEY_COMMAND_FIRST);
                        }
                    }

                    short *pwKeyStateWord = (short *)&recKeyboardData2055C0;
                    pwKeyStateWord[iMenuKeyCode] = 0;
                    recControlKeys1AF260.iForward = 0;
                    recControlKeys1AF260.iBackward = 0;
                    recControlKeys1AF260.iRight = 0;
                    recControlKeys1AF260.iLeft = 0;
                    recControlKeys1AF260.iCommandKeyDState = 0;
                    recControlKeys1AF260.iCommandKeyCState = 0;
                    recControlKeys1AF260.iCommandKeyBState = 0;
                    recControlKeys1AF260.iCommandKeyAState = 0;
                    iMenuKeyCode = 0;
                    DrawMenuPage(iMenuPage);
                }
            }
        }
        else if (!iDebugFinalVersion
                 && (recControlKeys1AF260.iCommandKeyAState != 0
                     || recControlKeys1AF260.iCommandKeyBState != 0
                     || recControlKeys1AF260.iCommandKeyCState != 0))
        {
            if (recControlKeys1AF260.iLeft != 0 || recControlKeys1AF260.iRight != 0
                || recControlKeys1AF260.iBackward != 0 || recControlKeys1AF260.iForward != 0)
            {
                if (recControlKeys1AF260.iCommandKeyAState != 0)
                {
                    if (recControlKeys1AF260.iLeft != 0)
                    {
                        recMenuCamera1F9C14.iXWork -= 4;
                    }

                    if (recControlKeys1AF260.iRight != 0)
                    {
                        recMenuCamera1F9C14.iXWork += 4;
                    }

                    if (recControlKeys1AF260.iBackward != 0)
                    {
                        recMenuCamera1F9C14.iYWork -= 4;
                    }

                    if (recControlKeys1AF260.iForward != 0)
                    {
                        recMenuCamera1F9C14.iYWork += 4;
                    }
                }
                else if (recControlKeys1AF260.iCommandKeyBState != 0)
                {
                    if (recControlKeys1AF260.iBackward != 0)
                    {
                        recMenuCamera1F9C14.iZWork += 8;
                    }

                    if (recControlKeys1AF260.iForward != 0)
                    {
                        recMenuCamera1F9C14.iZWork -= 8;
                    }

                    if (recControlKeys1AF260.iLeft != 0)
                    {
                        recMenuCamera1F9C14.iAngleXWork -= 4;
                    }

                    if (recControlKeys1AF260.iRight != 0)
                    {
                        recMenuCamera1F9C14.iAngleXWork += 4;
                    }
                }
                else if (recControlKeys1AF260.iCommandKeyCState != 0)
                {
                    if (recControlKeys1AF260.iLeft != 0)
                    {
                        recMenuCamera1F9C14.iAngleYWork += 4;
                    }

                    if (recControlKeys1AF260.iRight != 0)
                    {
                        recMenuCamera1F9C14.iAngleYWork -= 4;
                    }

                    if (recControlKeys1AF260.iBackward != 0)
                    {
                        recMenuCamera1F9C14.iAngleZWork -= 4;
                    }

                    if (recControlKeys1AF260.iForward != 0)
                    {
                        recMenuCamera1F9C14.iAngleZWork += 4;
                    }
                }

                MaskMenuCameraAngles();
                recMenuCamera1F9C14.recPosition.iX = recMenuCamera1F9C14.iXWork;
                recMenuCamera1F9C14.recPosition.iY = recMenuCamera1F9C14.iYWork;
                recMenuCamera1F9C14.recPosition.iZ = recMenuCamera1F9C14.iZWork;
                recMenuCamera1F9C14.recAngle.iX = recMenuCamera1F9C14.iAngleXWork;
                recMenuCamera1F9C14.recAngle.iY = recMenuCamera1F9C14.iAngleYWork;
                recMenuCamera1F9C14.recAngle.iZ = recMenuCamera1F9C14.iAngleZWork;
            }
        }
        else if (recControlKeys1AF260.iForward + recControlKeys1AF260.iBackward
                 + recControlKeys1AF260.iLeft + recControlKeys1AF260.iRight != 0)
        {
            if (iTraverseCountdown != 0)
            {
                iTraverseCountdown -= dwMenuTimerDelta;

                if (iTraverseCountdown < 0)
                {
                    iTraverseCountdown = 0;
                }
            }

            if (iTraverseCountdown == 0
                && (bMenuMovieActive1F9D84 & 1) == 0
                && (recControlKeys1AF260.iForward != 0 && AdjustMenuItem(MENU_ADJUST_ITEM_FORWARD) != 0
                    || recControlKeys1AF260.iBackward != 0 && AdjustMenuItem(MENU_ADJUST_ITEM_BACKWARD) != 0
                    || recControlKeys1AF260.iRight != 0 && AdjustMenuItem(MENU_ADJUST_SLIDER_UP) != 0
                    || recControlKeys1AF260.iLeft != 0 && AdjustMenuItem(MENU_ADJUST_SLIDER_DOWN) != 0))
            {
                DrawMenuPage(iMenuPage);
                iTraverseCountdown = iMenuTraverseDelay;
                flatsound(0, MENU_SOUND_EFFECT_TRAVERSE, 0, 0);
            }
        }
        else
        {
            iTraverseCountdown = 0;
        }

        BuildCameraMatrix(recMenuCamera1F9C14.recAngle.iX, recMenuCamera1F9C14.recAngle.iY, recMenuCamera1F9C14.recAngle.iZ, rgflt3dfxCameraMatrix2C2208);
        SetupSceneFog();
        ClearRenderCounters();

        for (iPage = 0; iPage < MENU_PAGE_COUNT; iPage++)
        {
            pvPage = &rgMenuPages[iPage];

            if (pvPage->pvAnimationSubBlock != NULL)
            {
                SetIdentityMatrix(pvPage->recAnimation.rgfltMatrix2C);
                RotateMatrixY(pvPage->recAnimation.rgfltMatrix2C, pvPage->recAnimation.recAngle.iY);
                RotateMatrixX(pvPage->recAnimation.rgfltMatrix2C, pvPage->recAnimation.recAngle.iX);
                RotateMatrixZ(pvPage->recAnimation.rgfltMatrix2C, pvPage->recAnimation.recAngle.iZ);

                if (pvPage->iSlider < pvPage->pvAnimationSubBlock->iBlockCount)
                {
                    DrawAnimationFrame(&pvPage->recAnimation, pvPage->iSlider);
                }
                else
                {
                    DrawAnimationFrame(&pvPage->recAnimation, pvPage->pvAnimationSubBlock->iBlockCount - 1);
                }
            }
        }

#if defined(_DEBUG) && defined(MENU_STATE_LOG) && MENU_STATE_LOG
        DumpMenuBoardState("render", iMenuFrameNumber);
#endif

        BindTextures();

        if (FlushRenderBuffer(2) != 0)
        {
            FlushRenderBuffer(2);
        }

#if defined(_DEBUG) && defined(MENU_STATE_LOG) && MENU_STATE_LOG
        DumpMenuBoardState("push", iMenuFrameNumber);
#endif


        if (!iDebugFinalVersion
            && (recControlKeys1AF260.iCommandKeyAState != 0
                || recControlKeys1AF260.iCommandKeyBState != 0
                || recControlKeys1AF260.iCommandKeyCState != 0))
        {
            PushText(pvRedSelFont, 1, 0, NULL);
            PrintCenteredText(100, 10, 0, "CAMERA POS/ANG");
            PrintCenteredText(100, 30, 0, "%d, %d, %d", recMenuCamera1F9C14.recPosition.iX, recMenuCamera1F9C14.recPosition.iY, recMenuCamera1F9C14.recPosition.iZ);
            PrintCenteredText(100, 50, 0, "%d, %d, %d", recMenuCamera1F9C14.recAngle.iX, recMenuCamera1F9C14.recAngle.iY, recMenuCamera1F9C14.recAngle.iZ);
        }

        if (recKeyboardData2055C0.rgKeyState[83] != 0 && (iMenuPage == 1 || iMenuPage == 2))
        {
            if (iMenuPage != 1 || iSaveGameFirstPage1F9BF4 != 0 || pvMenuPage->pvCurrentItem->iSaveNumber != 1)
            {
                if (iMenuPage == 1)
                {
                    if (iSaveGameFirstPage1F9BF4 != 0)
                    {
                        iSaveNumber = pvMenuPage->pvCurrentItem->iSaveNumber - 1;
                    }
                    else
                    {
                        iSaveNumber = pvMenuPage->pvCurrentItem->iSaveNumber - 2;
                    }

                    iSaveNumber += iSaveGameFirstOffset1F9BCC;
                    pvRecord = FindSaveGameRecord(iSaveNumber);
                }
                else
                {
                    iSaveNumber = pvMenuPage->pvCurrentItem->iSaveNumber - 1 + iSaveGameNewOffset1F9BE0;
                    pvRecord = FindSaveGameRecord(iSaveNumber);
                }

                strcpy(strLoadGamePrompt, "DELETE GAME?\n");

                if (pvSaveGameText1A6DBF == NULL)
                {
                    dwSourceCodeLineNumber = __LINE__;
                    strcpy(strSourceCodeFile, "mnumain.c");
                    SysExit(116);
                }

                BreakTextLines(pvSaveGameText1A6DBF, pvRecord->strText, 13, '\n');
                strcat(strLoadGamePrompt, pvSaveGameText1A6DBF);

                if (ShowMessageBox(320, 160, strLoadGamePrompt, "Yes", "No") != 0)
                {
                    if (iMenuPage == 1)
                    {
                        DeleteSaveGame(iSaveNumber);
                        iSaveGameLastPage1F9BE4 = iSaveGameCount / MENU_PAGE_SAVE_GAME_COUNT;
                        iDeleteRemainder = iSaveGameCount % MENU_PAGE_SAVE_GAME_COUNT;
                    }
                    else
                    {
                        DeleteSaveGame(iSaveNumber);
                        iSaveGameLastOffset1F9BF0 = (iSaveGameCount - 1) / MENU_PAGE_SAVE_GAME_COUNT;
                        iDeleteRemainder = (iSaveGameCount - 1) % MENU_PAGE_SAVE_GAME_COUNT;
                    }

                    (void)iDeleteRemainder;

                    if (iSaveGameFirstPage1F9BF4 > iSaveGameLastPage1F9BE4)
                    {
                        iSaveGameFirstPage1F9BF4 = iSaveGameLastPage1F9BE4;
                    }

                    if (iSaveGameNewPage1F9BE8 > iSaveGameLastOffset1F9BF0)
                    {
                        iSaveGameNewPage1F9BE8 = iSaveGameLastOffset1F9BF0;
                    }

                    RefreshMenuPage(2);
                    RefreshMenuPage(1);

                    if (pvMenuPage->pvCurrentItem->strText[0] == '\0')
                    {
                        pvItem = MoveMenuItem(-1);

                        if (pvItem != NULL)
                        {
                            pvMenuPage->pvCurrentItem = pvItem;
                        }
                    }

                    DrawMenuPage(52);
                    DrawMenuPage(2);
                    DrawMenuPage(51);
                    DrawMenuPage(1);
#if defined(_DEBUG) && defined(MENU_STATE_LOG) && MENU_STATE_LOG
                    DumpMenuBoardState("scroll", iMenuFrameNumber);
#endif
                    flatsound(0, MENU_SOUND_EFFECT_TRAVERSE, 0, 0);
                }
            }
        }

        if ((bMenuMovieActive1F9D84 & 1) == 0)
        {
            break;
        }

    MENU_FRAME_TAIL:
        if (!iDebugFinalVersion && recKeyboardData2055C0.rgKeyState[41] != 0)
        {
            while (recKeyboardData2055C0.rgKeyState[41])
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

#if defined(_DEBUG) && defined(LOG_GLIDE_FRAME) && LOG_GLIDE_FRAME

        if (iMenuFrameCaptureInProgress != 0)
        {
            gxStopRecording();
            iMenuFrameCaptureInProgress = 0;
        }

        if (recKeyboardData2055C0.rgKeyState[66] != 0)
        {
            recKeyboardData2055C0.rgKeyState[66] = 0;

            gxBeginRecording("GLIDE.TXT", "GLIDE.PNG");
            iMenuFrameCaptureInProgress = 1;
        }
#endif

        if (bMenuFadeRestore != 0)
        {
            FadeIn(pvXnginePaletteBuffer1A3659);
            FadeToBlack(1);
            DrawMenuPage(0);
            DrawMenuPage(1);
            bMenuFadeRestore = 0;
        }

        ShowVersionInfo();
    }

    if (bMenuExitState == 0)
    {
        if (recControlKeys1AF260.iCommandKeyDState != 0 || recKeyboardData2055C0.rgKeyState[28] != 0)
        {
            if (wMenuKeyCapture1F9C10 == 0)
            {
                ActivateMenuItem(pvMenuPage->pvCurrentItem);
                wMenuKeyCapture1F9C10 = 1;
            }
        }
        else
        {
            wMenuKeyCapture1F9C10 = 0;
        }

        if (recKeyboardData2055C0.rgKeyState[1] != 0 && iMenuKeyCode == 0)
        {
            while (recKeyboardData2055C0.rgKeyState[1])
            {
#if defined(PORTED)
                    Keyboard_Pump();
                    delay(1);
#endif
                ;
            }

            if (iMainMenuMode == 5 || iMainMenuMode == 6 || iMainMenuMode == 7 || iMainMenuMode == 8 || iMainMenuMode == 9)
            {
                bMenuExitState = 1;
            }
            else if (iMenuPage != 0)
            {
                SetMenuCameraAngles(0, 0, 0);

                switch (iMenuPage)
                {
                    case 1:
                        StartMenuMovie(0, 0, 0, 0, 0, 0, 0.15f);
                        iMenuPage = 0;
                        break;

                    case 2:
                    case 3:
                        StartMenuMovie(192, 284, -96, -152, 0, 0, 0.15f);
                        StartMenuMovie(192, 284, -96, 0, 0, 0, 0.12f);
                        StartMenuMovie(0, 0, 0, 152, 0, 0, 0.15f);
                        SetMenuPageSlider(1, rgMenuPages[1].iSlider, 0, 4);
                        iMenuPage = 0;
                        break;

                    case 4:
                        StartMenuMovie(192, 284, -96, -152, 0, 0, 0.15f);
                        StartMenuMovie(192, 284, -96, 0, 0, 0, 0.12f);
                        StartMenuMovie(0, 0, 0, 152, 0, 0, 0.15f);
                        SetMenuPageSlider(1, rgMenuPages[1].iSlider, 0, 5);
                        SetMenuPageSlider(3, rgMenuPages[3].iSlider, 0, 3);
                        iMenuPage = 0;
                        break;

                    case 5:
                    case 6:
                        StartMenuMovie(0, 0, 0, 0, 0, 0, 0.15f);
                        iMenuPage = 4;
                        break;

                    case 7:
                        StartMenuMovie(192, 284, -96, -152, 0, 0, 0.15f);
                        StartMenuMovie(192, 284, -96, 0, 0, 0, 0.12f);
                        StartMenuMovie(0, 0, 0, 152, 0, 0, 0.15f);
                        SetMenuPageSlider(5, rgMenuPages[5].iSlider, 0, 4);
                        iMenuPage = 4;
                        break;

                    default:
                        break;
                }

                pvMenuPage = &rgMenuPages[iMenuPage];
            }
            else if (bMenuExitState == 0 && iPlayerFlag1A38B1 == 0 && iMainMenuMode != 2)
            {
                StartMenuMovie(-4, -100, 240, 0, 0, 0, 0.15f);

                if (iMainMenuMode == 1)
                {
                    bMenuExitState = 4;
                    iSavedGameSlotToLoad = 1;
                }
                else
                {
                    bMenuExitState = 1;
                }
            }
        }

        goto MENU_FRAME_TAIL;
    }

    if (bMenuExitState == 2)
    {
        iSystemStartFade = 1;
    }
    else
    {
        while (recKeyboardData2055C0.rgKeyState[1])
        {
#if defined(PORTED)
                Keyboard_Pump();
                delay(1);
#endif
            ;
        }
    }

    if (bMenuExitState == 2 && iMainMenuMode != 1)
    {
        FadeToBlack(-1);
        SaveAutoSave();
    }

    if (recWorldLoadState1A3F58.iWorldNumber < 0)
    {
        recMenuAmbientColor1A6EF1.recColor.fltRed = 0;
        recMenuAmbientColor1A6EF1.recColor.fltGreen = 0;
        recMenuAmbientColor1A6EF1.recColor.fltBlue = 0;
    }
    else {
        recMenuAmbientColor1A6EF1.recColor.fltRed = (float)rgWorldData1E05B8[recWorldLoadState1A3F58.iWorldNumber].recAmbientRgb.wRed;
        recMenuAmbientColor1A6EF1.recColor.fltGreen = (float)rgWorldData1E05B8[recWorldLoadState1A3F58.iWorldNumber].recAmbientRgb.wGreen;
        recMenuAmbientColor1A6EF1.recColor.fltBlue = (float)rgWorldData1E05B8[recWorldLoadState1A3F58.iWorldNumber].recAmbientRgb.wBlue;
    }
    RefreshVideo(1);
    CloseMenuPages(1);
    PopTextState();
    CloseCommonROB();

    if (wMenuHiRes1F9C12 != 0 && iMainMenuMode != 1)
    {
        SaveStartupPalette();
        iResolution = ReadIniFileInt("SYSTEM.INI", "screen", "resolution");

        if (iMainMenuMode == 1)
        {
            iScreenResolutionB = iResolution;
        }
        else if (bMenuExitState == 4)
        {
            if (iResolution != iScreenResolution || (iSavedResolution != -1 && iResolution == 1))
            {
                iScreenResolutionB = iResolution;
            }
            else if (iSavedResolution != -1)
            {
                iScreenResolutionB = iSavedResolution;
            }
        }
        else
        {
            if (iResolution != iScreenResolution || (iSavedResolution != -1 && iResolution == 1))
            {
                SwitchScreenMode(iResolution);
            }
            else if (iSavedResolution != -1)
            {
                SwitchScreenMode(iSavedResolution);
            }
        }

        RestoreStartupPalette();
    }

    iXngineScreenScale = ReadIniFileInt("SYSTEM.INI", "xngine", "screen_scale");
    SetScreenSize(iScreenResolution, iXngineScreenScale);
    StopAllSoundHandles();
    RestoreFrameTimingStateUnconditional();

    if (bMenuExitState < 3)
    {
        if (bMenuExitState != 2)
        {
            goto RESTORE_CAMERA;
        }

        return MAIN_STATE_EXIT;
    }

    if (bMenuExitState <= 3)
    {
        return MAIN_STATE_WALK_MAP;
    }

    if (bMenuExitState == 4)
    {
        return MAIN_STATE_LOAD_SAVED_GAME;
    }

RESTORE_CAMERA:
    rec3dfxCameraPosition2CA268.recPosition.fltX = (float)recSavedCameraPosition1E036C.recPosition.iX;
    rec3dfxCameraPosition2CA268.recPosition.fltY = (float)recSavedCameraPosition1E036C.recPosition.iY;
    rec3dfxCameraPosition2CA268.recPosition.fltZ = (float)recSavedCameraPosition1E036C.recPosition.iZ;
    return 0;
}

// Address: 0x000B078E
int LoadMovieNames()
{
    LOG_INCOMPLETE_FUNCTION()

    char strKey[40];
    char *strLine;
    MenuMovieTextEntry *pEntry;
    MenuMovieTextEntry *pPreviousEntry;
    char bForceMovies;
    int iLineLength;
    int iFieldCount;

    int iSplit = 0;
    int i;
    int k;
    int j;

    pPreviousEntry = NULL;
    bForceMovies = (char)ReadIniFileInt("MENU.INI", "GENERAL", "force_movies");

    if (rgMenuMovie1F9D85[0].pTextChain != NULL)
    {
        for (i = 0; i < MENU_MOVIE_COUNT; ++i)
        {
            rgMenuMovie1F9D85[i].bFlags &= ~1;
            rgMenuMovie1F9D85[i].bFlags |= bForceMovies & 1;
        }

        return i;
    }

    for (i = 0; i < MENU_MOVIE_COUNT; ++i)
    {
        rgMenuMovie1F9D85[i].bFlags &= ~1;
        rgMenuMovie1F9D85[i].bFlags |= bForceMovies & 1;

        sprintf(strLoadGamePrompt, "PAGE%d", 3);

        strLine = ReadIniFileIndexedString("MENU.INI", strLoadGamePrompt, "MOVIE_NAME", i);
        if (strLine != NULL)
        {
            strupr(strLine);

            strncpy(rgMenuMovie1F9D85[i].strName, strLine, MENU_MOVIE_NAME_SIZE - 1);
        }

        strLine = ReadIniFileIndexedString("MENU.INI", strLoadGamePrompt, "MOVIE_KEYS", i);
        if (strLine != NULL)
        {
            iLineLength = (int)strlen(strLine);
            for (j = 0; j < iLineLength; ++j)
            {
                if (strLine[j] == ',')
                {
                    strLine[j] = 0;
                }
            }

            j = 0;
            for (k = 0; k < MENU_MOVIE_KEY_COUNT; ++k)
            {
                rgMenuMovie1F9D85[i].rgiMovieKeys[k] = atoi(&strLine[j]);
                if (rgMenuMovie1F9D85[i].rgiMovieKeys[k] == 0)
                {
                    break;
                }

                j += (int)strlen(&strLine[j]) + 1;
            }
        }

        sprintf(strKey, "movie%d_text", i);
        rgMenuMovie1F9D85[i].pTextChain = NULL;
        k = 0;
        perhaps_ParseStrictMode = TRUE;
        *strParsedFileName = 0;
        pPreviousEntry = NULL;

        for (;;)
        {
            strLine = ReadIniFileIndexedString("MENU.INI", strLoadGamePrompt, strKey, k);
            if (strLine == NULL)
            {
                break;
            }

            iLineLength = (int)strlen(strLine);
            j = 0;
            iFieldCount = 0;
            while (j < iLineLength)
            {
                if (strLine[j] == ',')
                {
                    strLine[j] = 0;
                    iSplit = j;
                    ++iFieldCount;
                    if (iFieldCount == MENU_MOVIE_TEXT_FIELD_COUNT)
                    {
                        break;
                    }
                }

                ++j;
            }

            j = 0;
            pEntry = (MenuMovieTextEntry *)AllocateMemory(sizeof(MenuMovieTextEntry));
            pEntry->strText = AllocateMemory(strlen(&strLine[iSplit + 1]) + 1);
            if (pEntry != NULL && pEntry->strText != NULL)
            {
                if (rgMenuMovie1F9D85[i].pTextChain == NULL)
                {
                    rgMenuMovie1F9D85[i].pTextChain = pEntry;
                }

                pEntry->bOffset00 = (char)atoi(&strLine[j]);
                j += (int)strlen(&strLine[j]) + 1;
                pEntry->bOffset01 = (char)(atoi(&strLine[j]) >> 2);
                j += (int)strlen(&strLine[j]) + 1;
                pEntry->bOffset02 = (char)(atoi(&strLine[j]) >> 2);
                j += (int)strlen(&strLine[j]) + 1;
                pEntry->bOffset03 = (char)(atoi(&strLine[j]) >> 2);
                j += (int)strlen(&strLine[j]) + 1;
                pEntry->iStartFrame = atoi(&strLine[j]);
                j += (int)strlen(&strLine[j]) + 1;
                pEntry->iEndFrame = atoi(&strLine[j]);

                strcpy(pEntry->strText, &strLine[iSplit + 1]);
                pEntry->pNext = NULL;
                if (pPreviousEntry != NULL)
                {
                    pPreviousEntry->pNext = pEntry;
                }

                pPreviousEntry = pEntry;
            }

            ++k;
        }

        perhaps_ParseStrictMode = FALSE;
    }

    return i;
}

// Address: 0x000CB32C
int CheckMenuSystem(void)
{
    LOG_INCOMPLETE_FUNCTION()

    return 1;
}

// Address: 0x000B1516
void DrawMessageBoxFrame(void)
{
    LOG_INCOMPLETE_FUNCTION()

    float fHeightOverWidth;
    float fWidthOverHeight;
    float fY1;
    float fX1;
    float fY0;
    float fX0;

    fHeightOverWidth = (float)recScreenGeometry2006DC.iHeight / THREEDFX_REFERENCE_WIDTH;
    fWidthOverHeight = (float)recScreenGeometry2006DC.iWidth / THREEDFX_REFERENCE_HEIGHT;

    pvMessageBoxBitmap1F9BD4 = OpenBitmap("SYSTEM\\MINIMENU.GXA", rgbStartupPalette201FB8);
    BindTextures();
    SetAdditiveDrawState();
    Set3dfxColor(MESSAGE_BOX_FRAME_COLOR, MESSAGE_BOX_FRAME_COLOR, MESSAGE_BOX_FRAME_COLOR);
    fY1 = (float)(pvMessageBoxBitmap1F9BD4->wHeight + MESSAGE_BOX_POSITION_Y) * recScreenScale1A6E65.fltY;
    fX1 = (float)(pvMessageBoxBitmap1F9BD4->wWidth + MESSAGE_BOX_POSITION_X) * recScreenScale1A6E65.fltX;
    fY0 = recScreenScale1A6E65.fltY * (float)MESSAGE_BOX_POSITION_Y;
    fX0 = recScreenScale1A6E65.fltX * (float)MESSAGE_BOX_POSITION_X;
    DrawColorQuad(fX0, fY0, fX1, fY1, MESSAGE_BOX_FRAME_OVERLAY_DEPTH);
    SetOpaqueDrawState();
    BlitScaledBitmap(MESSAGE_BOX_POSITION_X, MESSAGE_BOX_POSITION_Y,
                     pvMessageBoxBitmap1F9BD4->wWidth, pvMessageBoxBitmap1F9BD4->wHeight,
                     pvMessageBoxBitmap1F9BD4->wWidth, pvMessageBoxBitmap1F9BD4->wHeight,
                     0, pvMessageBoxBitmap1F9BD4->rgpiBitmapData);
    FreeLinkedChain(pvMessageBoxBitmap1F9BD4);
    BindTextures();
}

// Address: 0x000B164C
int ShowMessageBox(int iX, int iY, char *strText, char *strYes, char *strNo)
{
    LOG_INCOMPLETE_FUNCTION()

    int bSelected;
    int bIntroDelay;
    float fHeightOverWidth;
    float fWidthOverHeight;
    int dwTimerTarget;
    char *pvCapturedScreen;
    float fUnused;
    int iPrintY;
    int iLineCount;
    int iTextLength;
    int i;
    char *rgstrLines[MESSAGE_BOX_TEXT_LINE_COUNT];
    float fY1;
    float fX1;
    float fY0;
    float fX0;

    bIntroDelay = TRUE;
    fHeightOverWidth = (float)recScreenGeometry2006DC.iHeight / THREEDFX_REFERENCE_WIDTH;
    fWidthOverHeight = (float)recScreenGeometry2006DC.iWidth / THREEDFX_REFERENCE_HEIGHT;
    fUnused = 0.0f;
    pvMessageBoxBitmap1F9BD4 = OpenBitmap("SYSTEM\\MINIMENU.GXA", rgbStartupPalette201FB8);
    BindTextures();
    pvCapturedScreen = Capture3dfxScreen();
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

    if (strYes != NULL)
    {
        bSelected = TRUE;
    }
    else
    {
        bSelected = FALSE;
    }

DrawMessageBox:
    Restore3dfxScreen(pvCapturedScreen, FALSE);
    SetAdditiveDrawState();
    Set3dfxColor(MESSAGE_BOX_FRAME_COLOR, MESSAGE_BOX_FRAME_COLOR, MESSAGE_BOX_FRAME_COLOR);
    fY1 = (float)(pvMessageBoxBitmap1F9BD4->wHeight + MESSAGE_BOX_POSITION_Y) * recScreenScale1A6E65.fltY;
    fX1 = (float)(pvMessageBoxBitmap1F9BD4->wWidth + MESSAGE_BOX_POSITION_X) * recScreenScale1A6E65.fltX;
    fY0 = recScreenScale1A6E65.fltY * (float)MESSAGE_BOX_POSITION_Y;
    fX0 = recScreenScale1A6E65.fltX * (float)MESSAGE_BOX_POSITION_X;
    DrawColorQuad(fX0, fY0, fX1, fY1, MESSAGE_BOX_FRAME_DEPTH);
    SetOpaqueDrawState();
    BlitScaledBitmap(MESSAGE_BOX_POSITION_X, MESSAGE_BOX_POSITION_Y,
                     pvMessageBoxBitmap1F9BD4->wWidth, pvMessageBoxBitmap1F9BD4->wHeight,
                     pvMessageBoxBitmap1F9BD4->wWidth, pvMessageBoxBitmap1F9BD4->wHeight,
                     0, pvMessageBoxBitmap1F9BD4->rgpiBitmapData);
    PushText(pvRedSelFont, 1, 0, strTextBuffer200CB8);
    iPrintY = iY;

    for (i = 0; i < iLineCount; i++)
    {
        PrintCenteredText(iX, iPrintY, 0, rgstrLines[i]);
        iPrintY += pvTextFont2006A4->wLineHeight;
    }

    iPrintY = MESSAGE_BOX_LABEL_START_LINE * pvTextFont2006A4->wLineHeight + iY;

    if (bSelected != 0)
    {
        PushText(pvRedSelFont, 1, 0, strTextBuffer200CB8);

        if (strYes != NULL)
        {
            PrintCenteredText(iX, iPrintY, 0, strYes);
        }

        iPrintY += pvTextFont2006A4->wLineHeight;
        PushText(pvNormFont1A2DD5, 1, 0, strTextBuffer200CB8);

        if (strNo != NULL)
        {
            PrintCenteredText(iX, iPrintY, 0, strNo);
        }
    }
    else
    {
        PushText(pvNormFont1A2DD5, 1, 0, strTextBuffer200CB8);

        if (strYes != NULL)
        {
            PrintCenteredText(iX, iPrintY, 0, strYes);
        }

        iPrintY += pvTextFont2006A4->wLineHeight;
        PushText(pvRedSelFont, 1, 0, strTextBuffer200CB8);

        if (strNo != NULL)
        {
            PrintCenteredText(iX, iPrintY, 0, strNo);
        }
    }

    RefreshVideo(0);

    if (iMainMenuMode == 3 && bIntroDelay != 0)
    {
        ReadModifierKeys();
        dwTimerTarget = (int)Dos_GetTimerTick() + MESSAGE_BOX_INTRO_DELAY_TICKS;

        do
        {
            ;
        } while (dwTimerTarget > (int)Dos_GetTimerTick());

        while (recControlKeys1AF260.iCommandKeyDState != 0)
        {
#if defined(PORTED)
                Keyboard_Pump();
                delay(1);
#endif
            ReadModifierKeys();
        }

        while (recKeyboardData2055C0.rgKeyState[MENU_KEY_SCAN_ENTER] != 0)
        {
#if defined(PORTED)
                Keyboard_Pump();
                delay(1);
#endif
            ;
        }

        bIntroDelay = FALSE;
    }

    while (1)
    {
        ReadMovementKeys();
        ReadModifierKeys();

        if (recControlKeys1AF260.iCommandKeyDState != 0 || recKeyboardData2055C0.rgKeyState[MENU_KEY_SCAN_ENTER] != 0)
        {
            goto MessageBoxExit;
        }

        if (recControlKeys1AF260.iBackward != 0 && strYes != NULL)
        {
            bSelected = TRUE;
            goto DrawMessageBox;
        }

        if (recControlKeys1AF260.iForward != 0 && strNo != NULL)
        {
            bSelected = FALSE;
            goto DrawMessageBox;
        }
    }

MessageBoxExit:
    while (recControlKeys1AF260.iCommandKeyDState != 0)
    {
#if defined(PORTED)
            Keyboard_Pump();
            delay(1);
#endif
        ReadModifierKeys();
    }

    while (recKeyboardData2055C0.rgKeyState[MENU_KEY_SCAN_ENTER] != 0)
    {
#if defined(PORTED)
            Keyboard_Pump();
            delay(1);
#endif
        ;
    }

    PopTextState();
    FreeLinkedChain(pvMessageBoxBitmap1F9BD4);
    FreeMemory(pvCapturedScreen);
    return bSelected;
}

// Address: 0x000B4485
int BreakTextLines(char *strDest, char *strSource, int iWidth, char cBreak)
{
    LOG_INCOMPLETE_FUNCTION()

    int iLineCount = 1;
    size_t dwLength = strlen(strSource);
    int iIndex = iWidth;

    strcpy(strDest, strSource);

    while ((int)(dwLength - 1) > iIndex)
    {
        if (strDest[iIndex] == ' ')
        {
            strDest[iIndex] = cBreak;
            iLineCount++;
            iIndex += iWidth;
        }

        iIndex++;
    }

    return iLineCount;
}

// Address: 0x001E9F74
int dwMenuFlag1E9F74;

// Address: 0x001F004C
int perhaps_bHudFlipFlag1F004C;

// Address: 0x001F0054
int perhaps_iHudFrameIndex1F0054;

// Address: 0x001F0050
int perhaps_iHudFrameIndex1F0050;

static short PlayMovie(char *strName, int *rgiMovieKeys, int iFlags, MenuMovieTextEntry *pTextChain);
static Smack *OpenMovie(char *strName);
static void CloseMovie();
static void DoMovieFrame();
static void ReadMoviePalette();
static void AcquireMovieTextures();
static void DeleteMovieTextures();
static void DrawMovieSurface(int iX, int iY, int iWidth, int iHeight, char *pvSurface, int iDepth);

// Address: 0x000B1423
intptr_t queuemovie(ObjectRecord *pvObject, int iMovieNumber)
{
    LOG_INCOMPLETE_FUNCTION()

    (void)pvObject;

    if (iMovieNumber >= 5 && iMovieNumber <= 10)
    {
        return PlayMenuMovie(0, iMovieNumber, 0);
    }

    iMovieNumber1A64AA = iMovieNumber;

    return iMovieNumber;
}

// Address: 0x000B1464
int PlayMenuMovie(int iUnused, int iMovieNumber, int iFlags)
{
    LOG_INCOMPLETE_FUNCTION()

    short iResult;

    (void)iUnused;

    pv3dfxSurfaceBuffer1A331C = AllocateMemory(0x4B000);
    Init3dfxSurface(0, 0);
    Set3dfxTextState(0, 0);

    rgMenuMovie1F9D85[iMovieNumber].bFlags |= 1;

    iResult = PlayMovie(rgMenuMovie1F9D85[iMovieNumber].strName,
                                   rgMenuMovie1F9D85[iMovieNumber].rgiMovieKeys,
                                   iFlags,
                                   rgMenuMovie1F9D85[iMovieNumber].pTextChain);

    FreeMemory(pv3dfxSurfaceBuffer1A331C);
    pv3dfxSurfaceBuffer1A331C = NULL;
    Init3dfxSurface(0, 0);
    SetPalette(iPaletteNumber1A6E82);
    iMovieNumber1A64AA = -1;

    return iResult;
}

// Address: 0x001FA3DC
static char strMovieText1FA3DC[MENU_MOVIE_TEXT_SIZE];

// Address: 0x001FA4A4
static unsigned char rgbMoviePalette1FA4A4[MENU_MOVIE_PALETTE_SIZE];

// Address: 0x001FA7A4
static int iMovieTexture64;

// Address: 0x001FA7A8
static int iMovieTexture256;

// Address: 0x001FA7AC
static int iMovieTexture128;

// Address: 0x001FA7B0
static int bMoviePalette1FA7B0;

// Address: 0x001FA7B4
static Smack *pvMovieHandle1FA7B4;

// Address: 0x001FA8C8
CreditsLineRecord rgCreditsLines1FA8C8[CREDITS_LINE_COUNT];
int iCreditsLineCount1FFEBC;

// Address: 0x001FFEB8
char *pvCreditsText1FFEB8;

// Address: 0x000B53B5
static short PlayMovie(char *strName, int *rgiMovieKeys, int iFlags, MenuMovieTextEntry *pTextChain)
{
    LOG_INCOMPLETE_FUNCTION()

    char *strAnimationDrive;
    MenuMovieTextEntry *pTextEntry;
    char *pvSavedScreen;
    int iResolution;
    int iKeyIndex;
    int iLineCount;
    int bKeyEdge;
    int iFrame;
    int iTextOffset;
    int iLineHeight;
    int iY;
    int iLine;
    short iResult;

    iKeyIndex = 0;
    iLineCount = 0;
    bKeyEdge = FALSE;
    iResult = 0;
    iResolution = -1;
    pvSavedScreen = NULL;
    pTextEntry = pTextChain;

    strAnimationDrive = ReadIniFileString("SYSTEM.INI", "SYSTEM", "animation_drive");
    if (strAnimationDrive != NULL)
    {
        if (strAnimationDrive[strlen(strAnimationDrive) - 1] == '\\')
        {
            sprintf(strLoadGamePrompt, "%s%s", strAnimationDrive, strName);
        }
        else
        {
            sprintf(strLoadGamePrompt, "%s\\%s", strAnimationDrive, strName);
        }
    }
    else
    {
        strcpy(strLoadGamePrompt, strName);
    }

    AcquireMovieTextures();
    BindTextures();
    RtxRefreshChain();
    ClearDialogLines();
    StopAllSoundHandles();
    PauseRedbook();

    if (OpenMovie(strLoadGamePrompt) != NULL)
    {
        PushTextState(pvFont1A2DE1, 1, 0, strTextBuffer200CB8);
        SetTextShadowOffset(2, 2);
        iSystemDisableText = 0;

        if (iFlags != 0)
        {
            pvSavedScreen = NULL;
        }
        else
        {
            pvSavedScreen = Capture3dfxScreen();
        }

        if (iScreenResolution != 1)
        {
            iResolution = iScreenResolution;
            SwitchScreenMode(1);
        }

        ClearScreenWithColor(0);
        SmackToBuffer(pvMovieHandle1FA7B4, 0, 0, pvMovieHandle1FA7B4->Width, pvMovieHandle1FA7B4->Height,
                      pv3dfxSurfaceBuffer1A331C, 0);

        for (iFrame = 1; iFrame <= (int)pvMovieHandle1FA7B4->Frames; iFrame++)
        {
            if (bKeyEdge != FALSE)
            {
                if (recKeyboardData2055C0.rgKeyState[1] == 0)
                {
                    bKeyEdge = FALSE;
                }
            }
            else if (recKeyboardData2055C0.rgKeyState[1] != 0)
            {
                if (rgiMovieKeys != NULL)
                {
                    if (rgiMovieKeys[iKeyIndex] != 0)
                    {
                        iFrame = rgiMovieKeys[iKeyIndex];
                        SmackSoundOnOff(pvMovieHandle1FA7B4, 0);
                        SmackGoto(pvMovieHandle1FA7B4, iFrame);
                        SmackSoundOnOff(pvMovieHandle1FA7B4, 1);
                        iKeyIndex++;
                    }
                    else
                    {
                        iFrame = (int)pvMovieHandle1FA7B4->Frames;
                    }
                }
                else
                {
                    iFrame = (int)pvMovieHandle1FA7B4->Frames;
                }

                if (pTextEntry != NULL)
                {
                    while (pTextEntry != NULL && pTextEntry->iStartFrame < iFrame)
                    {
                        pTextEntry = pTextEntry->pNext;
                    }

                    iLineCount = 0;
                }

                bKeyEdge = TRUE;
            }

            if (rgiMovieKeys != NULL && rgiMovieKeys[iKeyIndex] != 0 && iFrame >= rgiMovieKeys[iKeyIndex])
            {
                iKeyIndex++;
            }

            if (pTextEntry != NULL)
            {
                if (iFrame == pTextEntry->iEndFrame)
                {
                    pTextEntry = pTextEntry->pNext;
                    iLineCount = 0;
                }

#if defined(PORTED)
                if (pTextEntry != NULL && iFrame == pTextEntry->iStartFrame)
#else
                if (iFrame == pTextEntry->iStartFrame)
#endif
                {
                    iLineCount = BreakTextLines(strMovieText1FA3DC, pTextEntry->strText, MENU_MOVIE_TEXT_WIDTH, '\0');
                }
            }

            ReadMoviePalette();
            if (bMoviePalette1FA7B0 != FALSE)
            {
                LoadPalette(rgbMoviePalette1FA4A4, MENU_MOVIE_PALETTE_NUMBER);
            }

            SetPalette(MENU_MOVIE_PALETTE_NUMBER);
            DoMovieFrame();
            DrawMovieSurface(0, 0, MENU_MOVIE_SURFACE_WIDTH, MENU_MOVIE_SURFACE_HEIGHT, pv3dfxSurfaceBuffer1A331C,
                             MENU_MOVIE_SURFACE_DEPTH);
            pv3dfxDrawTarget1A6E86 = NULL;
            SetPalette(1);

            if (iLineCount != 0 && ((dwDialogFlags >> 16) != 0 || pTextEntry->bOffset00 != 0))
            {
                iLineHeight = pvTextFont2006A4->wLineHeight;
                iY = MENU_MOVIE_TEXT_BOTTOM - iLineCount * iLineHeight;
                iTextOffset = 0;
                for (iLine = 0; iLine < iLineCount; iLine++)
                {
                    PrintCenteredText(MENU_MOVIE_TEXT_CENTER_X, iY, 0, "%s", &strMovieText1FA3DC[iTextOffset]);
                    iTextOffset += (int)strlen(&strMovieText1FA3DC[iTextOffset]) + 1;
                    iY += iLineHeight;
                }
            }

            pv3dfxDrawTarget1A6E86 = pv3dfxSurfaceBuffer1A331C;
            SetPalette(iPaletteNumber1A6E82);
            RefreshVideo(1);
            while (SmackWait(pvMovieHandle1FA7B4) != 0)
            {
                ;
            }
        }

        SetGraphicsFlag();
        CloseMovie();

        if (iResolution != -1)
        {
            SwitchScreenMode(iResolution);
        }

        if (iFlags != 0)
        {
            ClearScreenWithColor(0);
            RefreshVideo(1);
        }
        else if (pvSavedScreen != NULL)
        {
            Restore3dfxScreen(pvSavedScreen, 0);
            RefreshVideo(0);
            Restore3dfxScreen(pvSavedScreen, 1);
        }

        iResult = 1;
        PopTextState();
    }

    StopAllSoundHandles();
    ResumeRedbook();
    while (recKeyboardData2055C0.rgKeyState[1] != 0)
    {
#if defined(PORTED)
            Keyboard_Pump();
            delay(1);
#endif
        ;
    }

    DeleteMovieTextures();
    BindTextures();
    SetPalette(iPaletteNumber1A6E82);
    bKeyboardDataFlag1A79AB = FALSE;

    return iResult;
}

// Address: 0x000B5867
static Smack *OpenMovie(char *strName)
{
    LOG_INCOMPLETE_FUNCTION()

    CloseMovie();
    iHardErrorRetryCount1A204F = 10;
    pvMovieHandle1FA7B4 = SmackOpen(strName, MENU_MOVIE_OPEN_FLAGS, SMACKAUTOEXTRA);
    iHardErrorRetryCount1A204F = -1;

    return pvMovieHandle1FA7B4;
}

// Address: 0x000B58BA
static void CloseMovie()
{
    LOG_INCOMPLETE_FUNCTION()

    if (pvMovieHandle1FA7B4 != NULL)
    {
        SmackClose(pvMovieHandle1FA7B4);
    }

    pvMovieHandle1FA7B4 = NULL;
}

// Address: 0x000B58ED
static void DoMovieFrame()
{
    LOG_INCOMPLETE_FUNCTION()

    SmackDoFrame(pvMovieHandle1FA7B4);
    SmackNextFrame(pvMovieHandle1FA7B4);
}

// Address: 0x000B5918
static void ReadMoviePalette()
{
    LOG_INCOMPLETE_FUNCTION()

    int iColor;

    if (pvMovieHandle1FA7B4 != NULL)
    {
        if (pvMovieHandle1FA7B4->PalettePresent != 0)
        {
            for (iColor = 0; iColor < MENU_MOVIE_PALETTE_SIZE; iColor++)
            {
                rgbMoviePalette1FA4A4[iColor] = pvMovieHandle1FA7B4->Palette[iColor];
            }

            bMoviePalette1FA7B0 = TRUE;
        }
        else
        {
            bMoviePalette1FA7B0 = FALSE;
        }
    }
}

// Address: 0x000B5989
static void AcquireMovieTextures()
{
    LOG_INCOMPLETE_FUNCTION()

    iMovieTexture64 = AcquireTextureRecord(6, 6, 0);
    iMovieTexture128 = AcquireTextureRecord(7, 7, 0);
    iMovieTexture256 = AcquireTextureRecord(8, 8, 0);
}

// Address: 0x000B59E0
static void DeleteMovieTextures()
{
    LOG_INCOMPLETE_FUNCTION()

    DeleteTexture(iMovieTexture64);
    DeleteTexture(iMovieTexture128);
    DeleteTexture(iMovieTexture256);
}

// Address: 0x000B5A13
static void DrawMovieSurface(int iX, int iY, int iWidth, int iHeight, char *pvSurface, int iDepth)
{
    LOG_INCOMPLETE_FUNCTION()

    int iRows;
    int iColumns;
    int iRow;
    int iColumn;
    int iTileWidth;
    int iTileHeight;
    IntPointXY recSource;
    IntPointXY recTarget;
    char *pvSource;

    iHeight /= 2;

    if (iWidth <= MENU_MOVIE_TILE_SMALL_SIZE && iHeight <= MENU_MOVIE_TILE_SMALL_SIZE)
    {
        SetupTextureTile(iMovieTexture64, iWidth, -1, iHeight, (unsigned char *)pvSurface, NULL, 0);
        DrawTextureQuad(iMovieTexture64, 0, (float)iX * recScreenScale1A6E65.fltX, (float)iY * recScreenScale1A6E65.fltY,
                        (float)(iX + iWidth) * recScreenScale1A6E65.fltX, (float)(iY + iHeight) * recScreenScale1A6E65.fltY,
                        (float)iDepth, 0);
    }
    else if (iWidth <= MENU_MOVIE_TILE_MEDIUM_SIZE && iHeight <= MENU_MOVIE_TILE_MEDIUM_SIZE)
    {
        SetupTextureTile(iMovieTexture128, iWidth, -1, iHeight, (unsigned char *)pvSurface, NULL, 0);
        DrawTextureQuad(iMovieTexture128, 0, (float)iX * recScreenScale1A6E65.fltX, (float)iY * recScreenScale1A6E65.fltY,
                        (float)(iX + iWidth) * recScreenScale1A6E65.fltX, (float)(iY + iHeight) * recScreenScale1A6E65.fltY,
                        (float)iDepth, 0);
    }
    else if (iWidth <= MENU_MOVIE_TILE_SIZE && iHeight <= MENU_MOVIE_TILE_SIZE)
    {
        SetupTextureTile(iMovieTexture256, iWidth, -1, iHeight, (unsigned char *)pvSurface, NULL, 0);
        DrawTextureQuad(iMovieTexture256, 0, (float)iX * recScreenScale1A6E65.fltX, (float)iY * recScreenScale1A6E65.fltY,
                        (float)(iX + iWidth) * recScreenScale1A6E65.fltX, (float)(iY + iHeight) * recScreenScale1A6E65.fltY,
                        (float)iDepth, 0);
    }
    else
    {
        iRows = iHeight >> 8;
        iColumns = iWidth >> 8;
        iTileHeight = MENU_MOVIE_TILE_SIZE;

        for (iRow = 0; iRow <= iRows; iRow++)
        {
            recSource.iY = iY + iRow * MENU_MOVIE_TILE_SIZE;
            recTarget.iY = recSource.iY + MENU_MOVIE_TILE_SIZE;

            for (iColumn = 0; iColumn <= iColumns; iColumn++)
            {
                recSource.iX = iX + iColumn * MENU_MOVIE_TILE_SIZE;
                recTarget.iX = recSource.iX + MENU_MOVIE_TILE_SIZE;
                iTileWidth = MENU_MOVIE_TILE_SIZE;

                if (iRow == iRows)
                {
                    iTileHeight = iHeight % MENU_MOVIE_TILE_SIZE;
                    if (iTileHeight == 0)
                    {
                        continue;
                    }

                    recTarget.iY = recSource.iY + iTileHeight;
                }

                if (iColumn == iColumns)
                {
                    iTileWidth = iWidth % MENU_MOVIE_TILE_SIZE;
                    if (iTileWidth == 0)
                    {
                        continue;
                    }

                    recTarget.iX = recSource.iX + iTileWidth;
                }

                pvSource = &pvSurface[iColumn * MENU_MOVIE_TILE_SIZE + iRow * MENU_MOVIE_TILE_SIZE * iWidth];
                SetupTextureTile(iMovieTexture256, iTileWidth, iWidth, iTileHeight, (unsigned char *)pvSource, NULL, 0);

                if (pvMovieHandle1FA7B4 != NULL)
                {
                    recTarget.iY *= 2;
                }

                DrawTextureQuad(iMovieTexture256, 0, (float)recSource.iX * recScreenScale1A6E65.fltX, (float)recSource.iY * recScreenScale1A6E65.fltY,
                                (float)(recTarget.iX + 1) * recScreenScale1A6E65.fltX, (float)(recTarget.iY + 1) * recScreenScale1A6E65.fltY,
                                (float)iDepth, 0);
            }
        }
    }

    if (wSmackerInterlace1A6DF2 != 0)
    {
        SetAdditiveDrawState();
        Set3dfxColorIndex(0);
        for (iRow = 1; iRow < recScreenGeometry2006DC.iWidth; iRow += 2)
        {
            DrawScreenLine(0.0f, (float)iRow, (float)recScreenGeometry2006DC.iHeight, MENU_MOVIE_INTERLACE_LINE_ALPHA);
        }

        SetOpaqueDrawState();
    }
}

// Address: 0x0009BB5F
void ClearDialogLines()
{
    LOG_INCOMPLETE_FUNCTION()

    for (int iLine = 0; iLine < iDialogMaxLines; iLine++)
    {
        ClearDialogLine(iLine);
    }

    ObjectRecord *pvMap = recMapSystemState1A37AE.pvMapChainHead;

    while (pvMap != NULL)
    {
        CombatRecord *pvCombat = pvMap->pvCombat;

        if (pvCombat != NULL)
        {
            if (pvCombat->pvDialogRtxEntry != NULL)
            {
                pvCombat->pvDialogRtxEntry = NULL;
            }
        }

        pvMap = pvMap->pNext;
    }
}

// Address: 0x000AE325
// Address: 0x000AE325
void DrawMenuPage(int iPage)
{
    LOG_INCOMPLETE_FUNCTION()

    MenuPageRecord *pvPage;
    MenuPageItem *pvItem;
    MenuPageAnimationSlot *pvSlot;
    SaveGameRecord *pvRecord;
    MenuKeyBinding *pvKeyBinding;
    BitmapEntry *pvBitmap;
    char *pvTextBufferSave;
    char *pvDrawTargetSave;
    IntPointXY recSavedClip;
    int iSavedWidthMinusOne;
    int iSavedHeightMinusOne;
    int iSavedWidth;
    int iSavedHeight;
    int iStyleOffset;
    int iIndex;
    int iSlot;
    int iSaveNumber;
    int iSliderCount;
    int iPosition;

    recSavedClip.iX = rec3dfxClipOrigin1A7DE0.recPosition.iX;
    iSavedWidthMinusOne = rec3dfxBoardSize1A7DE8.iWidthMinusOne;
    recSavedClip.iY = rec3dfxClipOrigin1A7DE0.recPosition.iY;
    iSavedHeightMinusOne = rec3dfxBoardSize1A7DE8.iHeightMinusOne;
    iStyleOffset = 0;
    if (recScreenGeometry2006DC.iHeight != 640)
    {
        iStyleOffset = 4;
    }
    iSavedHeight = recScreenGeometry2006DC.iHeight;
    iSavedWidth = recScreenGeometry2006DC.iWidth;
    pvTextBufferSave = pvTextBuffer2006A0;
    pvTextBuffer2006A0 = NULL;
    pvDrawTargetSave = pv3dfxDrawTarget1A6E86;

    for (iIndex = 0; iIndex < MENU_TEXTURE_ROW_SAVE_COUNT; iIndex++)
    {
        rg3dfxTextureRowTableSave1F86FC[iIndex] = rg3dfxTextureRowTable200750[iIndex];
    }

    switch (iPage)
    {
        case MENU_PAGE_ART_BASE:
            if (iPage - MENU_PAGE_ART_BASE < MENU_PAGE_COUNT)
            {
                pvSlot = &rgMenuPages[iPage - MENU_PAGE_ART_BASE].rgAnimationSlots[0];
                if (SetSlotDrawTarget(pvSlot, (void *)1) != 0)
                {
                    if (iMainMenuMode != 0 && (iMainMenuMode <= 1 || iMainMenuMode == 4))
                    {
                        if (recSaveGamePreview1A3967.pvThumbnail != NULL)
                        {
                            AcquireSlotTexture(pvSlot);
                            memcpy(pvSlot->pvTextureData + MENU_THUMBNAIL_BLIT_OFFSET,
                                recSaveGamePreview1A3967.pvThumbnail, SAVEGAME_PREVIEW_SIZE);
                            DownloadTextureMipMap(pvSlot->iTextureRecord);
#if defined(_DEBUG) && defined(MENU_STATE_LOG) && MENU_STATE_LOG
                            DumpMenuBoardState("lastgame", iMenuFrameNumber);
#endif
                        }
                    }
                    else
                    {
                        AcquireSlotTexture(pvSlot);
                        pvRecord = &recSaveGamePreview1A3967;
                        if (pvRecord != NULL && pvRecord->pvThumbnail != NULL)
                        {
                            memcpy(pvSlot->pvTextureData + MENU_THUMBNAIL_BLIT_OFFSET,
                                pvRecord->pvThumbnail, SAVEGAME_PREVIEW_SIZE);
                        }
                        if (recSaveGamePreview1A3967.pvThumbnail != NULL)
                        {
                            memcpy(recSaveGamePreview1A3967.pvThumbnail,
                                pvSlot->pvTextureData + MENU_THUMBNAIL_BLIT_OFFSET, SAVEGAME_PREVIEW_SIZE);
                        }
#if defined(_DEBUG) && defined(MENU_STATE_LOG) && MENU_STATE_LOG
                        DumpMenuBoardState("thumbnail", iMenuFrameNumber);
#endif
                    }

                    if (pvSlot->pvScratchCopy != NULL)
                    {
                        memcpy(pvSlot->pvScratchCopy, pvSlot->pvTextureData, pvSlot->dwTransferSize);
                    }
                }
            }
            break;

        case MENU_PAGE_ART_BASE + 1:
            pvItem = rgMenuPages[iPage - MENU_PAGE_ART_BASE].pvCurrentItem;
            if (iPage - MENU_PAGE_ART_BASE < MENU_PAGE_COUNT && pvItem != NULL)
            {
                pvSlot = &rgMenuPages[iPage - MENU_PAGE_ART_BASE].rgAnimationSlots[1];
                AcquireSlotTexture(pvSlot);
                iSaveNumber = (iSaveGameFirstPage1F9BF4 != 0
                    ? pvItem->iSaveNumber - 1
                    : pvItem->iSaveNumber - 2) + iSaveGameFirstOffset1F9BCC;
                if (iSaveNumber >= -1)
                {
                    if (SetSlotDrawTarget(pvSlot, (void *)1) != 0)
                    {
                        if (iSaveNumber == -1)
                        {
                            pvRecord = &recSaveGamePreview1A3967;
                        }
                        else
                        {
                            pvRecord = FindSaveGameRecord(iSaveNumber);
                        }

                        if (pvRecord != NULL && pvRecord->pvThumbnail != NULL)
                        {
                            memcpy(pv3dfxDrawTarget1A6E86 + MENU_THUMBNAIL_BLIT_OFFSET,
                                pvRecord->pvThumbnail, SAVEGAME_PREVIEW_SIZE);
                        }

                        if (pvSlot->pvScratchCopy != NULL)
                        {
                            memcpy(pvSlot->pvScratchCopy, pvSlot->pvTextureData, pvSlot->dwTransferSize);
                        }
                    }
                }
            }
            break;

        case MENU_PAGE_ART_BASE + 2:
            pvItem = rgMenuPages[iPage - MENU_PAGE_ART_BASE].pvCurrentItem;
            if (iPage - MENU_PAGE_ART_BASE < MENU_PAGE_COUNT
                && pvItem != NULL
                && pvItem->iCommand == MENU_ITEM_COMMAND_SAVE_GAME_NEW_PAGE)
            {
                pvSlot = &rgMenuPages[iPage - MENU_PAGE_ART_BASE].rgAnimationSlots[1];
                AcquireSlotTexture(pvSlot);
                iSaveNumber = pvItem->iSaveNumber - 1 + iSaveGameNewOffset1F9BE0;
                if (iSaveNumber >= 0)
                {
                    if (SetSlotDrawTarget(pvSlot, (void *)1) != 0)
                    {
                        pvRecord = FindSaveGameRecord(iSaveNumber);
                        if (pvRecord != NULL && pvRecord->pvThumbnail != NULL)
                        {
                            memcpy(pv3dfxDrawTarget1A6E86 + MENU_THUMBNAIL_BLIT_OFFSET,
                                pvRecord->pvThumbnail, SAVEGAME_PREVIEW_SIZE);
                        }

                        if (pvSlot->pvScratchCopy != NULL)
                        {
                            memcpy(pvSlot->pvScratchCopy, pvSlot->pvTextureData, pvSlot->dwTransferSize);
                        }
                    }
                }
            }
            break;

        case MENU_PAGE_ART_BASE + 3:
            pvItem = rgMenuPages[iPage - MENU_PAGE_ART_BASE].pvCurrentItem;
            if (iPage - MENU_PAGE_ART_BASE < MENU_PAGE_COUNT
                && pvItem != NULL
                && pvItem->iCommand != MENU_ITEM_COMMAND_MOVIE_CANCEL)
            {
                pvSlot = &rgMenuPages[iPage - MENU_PAGE_ART_BASE].rgAnimationSlots[1];
                if (SetSlotDrawTarget(pvSlot, (void *)1) != 0)
                {
                    pvBitmap = pvMenuMovieBitmap1F9BEC->rgpChainEntries[pvItem->iCommand - MENU_ITEM_COMMAND_MOVIE_PAGE_FIRST];
                    if (pvBitmap != NULL)
                    {
                        memcpy(pv3dfxDrawTarget1A6E86 + MENU_MOVIE_BLIT_OFFSET,
                            rec3dfxTextureList2CA2C4.rgRecords[pvBitmap->rgpiBitmapData[0]].tSourceInfo.data,
                            pvBitmap->wWidth * pvBitmap->wHeight);

                        if (pvSlot->pvScratchCopy != NULL)
                        {
                            memcpy(pvSlot->pvScratchCopy, pvSlot->pvTextureData, pvSlot->dwTransferSize);
                        }
                    }
                }

                DownloadTextureMipMap(pvSlot->iTextureRecord);
            }
            break;

        default:
            if (iPage < MENU_PAGE_COUNT)
            {
                pvPage = &rgMenuPages[iPage];

                for (iSlot = 0; iSlot < MENU_PAGE_ANIMATION_SLOT_COUNT; iSlot++)
                {
                    pvSlot = &pvPage->rgAnimationSlots[iSlot];

                    if (SetSlotDrawTarget(pvSlot, (void *)1) == 0)
                    {
                        DownloadTextureMipMap(pvSlot->iTextureRecord);
                        continue;
                    }

                    for (pvItem = pvPage->pvItemList; pvItem != NULL; pvItem = pvItem->pvNext)
                    {
                        if (pvItem->iSlotIndex == iSlot)
                        {
                            if (pvPage->pvCurrentItem == pvItem)
                            {
                                PushText(pvSelTextFont1A2DED, 1, 0, NULL);
                            }
                            else if ((pvItem->bFlags & 0x01) == 0)
                            {
                                PushText(pvSmallTextFont1A2DF1, 1, 0, NULL);
                            }
                            else if ((pvItem->bFlags & 0x08) != 0)
                            {
                                PushText(pvLargeTextFont1A2DE9, 1, 0, NULL);
                            }
                            else
                            {
                                PushText(pvTextFont1A2DE5, 1, 0, NULL);
                            }

                            if (pvItem->iCommand == MENU_ITEM_COMMAND_SAVE_GAME_LIST_FIRST
                                || pvItem->iCommand == MENU_ITEM_COMMAND_SAVE_GAME_LIST_LAST
                                || pvItem->iCommand == MENU_ITEM_COMMAND_SAVE_GAME_NEW_PAGE)
                            {
                                pvTextFont2006A4 = pvTextFont2006A4->pvNextFont;
                            }

                            if (pvItem->iSliderMin == pvItem->iSliderMax)
                            {
                                PrintMenuText(pvItem->recTextPosition.iX, pvItem->recTextPosition.iY,
                                    iStyleOffset + (((unsigned char)(pvItem->bFlags << 5)) >> 6), pvItem->strText);
                            }
                            else if (pvItem->iCommand == MENU_ITEM_COMMAND_PALETTE_STRENGTH
                                || pvItem->iCommand == MENU_ITEM_COMMAND_SYSTEM_VOLUME
                                || pvItem->iCommand == MENU_ITEM_COMMAND_REDBOOK_VOLUME)
                            {
                                iSliderCount = pvMenuSliderBitmap1F9C00->iTotalBitmaps - 1;
                                iPosition = (int)((float)iSliderCount
                                    / (float)(pvItem->iSliderMax - pvItem->iSliderMin)
                                    * (float)pvItem->iSliderValue);

                                if (pvItem->iCommand == MENU_ITEM_COMMAND_PALETTE_STRENGTH)
                                {
                                    iPosition += iSliderCount / 2;
                                }

                                if (iPosition < 0 || pvItem->iSliderValue == pvItem->iSliderMin)
                                {
                                    iPosition = 0;
                                }

                                if (iPosition >= iSliderCount || pvItem->iSliderValue == pvItem->iSliderMax)
                                {
                                    iPosition = iSliderCount;
                                }

                                pvBitmap = pvMenuSliderBitmap1F9C00->rgpChainEntries[iPosition];
                                if (pvBitmap != NULL)
                                {
                                    BlitScaledBitmap((int16_t)pvItem->recBitmapPosition.iX, (int16_t)pvItem->recBitmapPosition.iY,
                                        pvBitmap->wWidth, pvBitmap->wHeight, pvBitmap->wWidth, pvBitmap->wHeight,
                                        1, pvBitmap->rgpiBitmapData);
                                }

                                strcpy(strLoadGamePrompt, pvItem->strText);
                                PrintMenuText(pvItem->recTextPosition.iX, pvItem->recTextPosition.iY,
                                    iStyleOffset + (((unsigned char)(pvItem->bFlags << 5)) >> 6), strLoadGamePrompt);
                            }
                            else if (pvItem->iCommand == MENU_ITEM_COMMAND_DIALOG_PRINT_TEXT
                                || pvItem->iCommand == MENU_ITEM_COMMAND_SMACKER_INTERLACE
                                || pvItem->iCommand == MENU_ITEM_COMMAND_DIALOG_USE_SPEECH)
                            {
                                pvBitmap = pvMenuCheckBitmap1F9BF8->rgpChainEntries[pvItem->iSliderValue];
                                if (pvBitmap != NULL)
                                {
                                    BlitScaledBitmap((int16_t)pvItem->recBitmapPosition.iX, (int16_t)pvItem->recBitmapPosition.iY,
                                        pvBitmap->wWidth, pvBitmap->wHeight, pvBitmap->wWidth, pvBitmap->wHeight,
                                        1, pvBitmap->rgpiBitmapData);
                                }

                                strcpy(strLoadGamePrompt, pvItem->strText);
                                PrintMenuText(pvItem->recTextPosition.iX, pvItem->recTextPosition.iY,
                                    iStyleOffset + (((unsigned char)(pvItem->bFlags << 5)) >> 6), strLoadGamePrompt);
                            }
                            else
                            {
                                sprintf(strLoadGamePrompt, "%s %d", pvItem->strText, pvItem->iSliderValue);
                                PrintMenuText(pvItem->recTextPosition.iX, pvItem->recTextPosition.iY,
                                    iStyleOffset + (((unsigned char)(pvItem->bFlags << 5)) >> 6), strLoadGamePrompt);
                            }

                            if (pvItem->iCommand >= MENU_KEY_COMMAND_FIRST
                                && pvItem->iCommand < MENU_KEY_COMMAND_FIRST + MENU_KEY_BINDING_COUNT)
                            {
                                if (pvPage->pvCurrentItem == pvItem && iMenuKeyCode != 0)
                                {
                                    PushText(pvSelTextFont1A2DED, 1, 0, NULL);

                                    if (bMenuWaitingKeyBlink1FA371 != 0)
                                    {
                                        sprintf(strLoadGamePrompt, "<%s>", strMenuWaitingKey1A6567);
                                    }
                                    else
                                    {
                                        sprintf(strLoadGamePrompt, "> %s<", strMenuWaitingKey1A6567);
                                    }

                                    bMenuWaitingKeyBlink1FA371 ^= 1;
                                }
                                else
                                {
                                    PushText(pvTextFont1A2DE5, 1, 0, NULL);
                                    pvKeyBinding = &rgMenuKeyBindings[pvItem->iCommand - MENU_KEY_COMMAND_FIRST];
                                    sprintf(strLoadGamePrompt, "%s",
                                        rgMenuKeyNames1F8AFC[pvKeyBinding->rgKeys[((unsigned char)(pvKeyBinding->bFlags << 6)) >> 7]]);
                                }

                                PrintMenuText(pvItem->recBitmapPosition.iX, pvItem->recBitmapPosition.iY,
                                    iStyleOffset + (((unsigned char)(pvItem->bFlags << 2)) >> 6), strLoadGamePrompt);
                            }
                        }

                        if ((pvItem->bFlags & 0x40) != 0)
                        {
                            break;
                        }
                    }

                    if (iPage == 1 && iSlot == 0)
                    {
                        PushText(pvSelTextFont1A2DED, 1, 0, NULL);

                        if (iSaveGameFirstPage1F9BF4 != 0)
                        {
                            PrintMenuText(20, 0, iStyleOffset, "<");
                        }

                        if (iSaveGameFirstPage1F9BF4 < iSaveGameLastPage1F9BE4)
                        {
                            PrintMenuText(236 - pvTextFont2006A4->rgwGlyphWidth[30], 0, iStyleOffset, ">");
                        }
                    }
                    else if (iPage == 2 && iSlot == 0)
                    {
                        PushText(pvSelTextFont1A2DED, 1, 0, NULL);

                        if (iSaveGameNewPage1F9BE8 != 0)
                        {
                            PrintMenuText(20, 0, iStyleOffset, "<");
                        }

                        if (iSaveGameNewPage1F9BE8 < iSaveGameLastOffset1F9BF0)
                        {
                            PrintMenuText(236 - pvTextFont2006A4->rgwGlyphWidth[30], 0, iStyleOffset, ">");
                        }
                    }

                    DownloadTextureMipMap(pvSlot->iTextureRecord);
                }
            }
            break;
    }

    rec3dfxClipOrigin1A7DE0.recPosition.iX = recSavedClip.iX;
    rec3dfxBoardSize1A7DE8.iWidthMinusOne = iSavedWidthMinusOne;
    rec3dfxClipOrigin1A7DE0.recPosition.iY = recSavedClip.iY;
    rec3dfxBoardSize1A7DE8.iHeightMinusOne = iSavedHeightMinusOne;
    rec3dfxBoardSize1A7DE8.iWidth = iSavedHeight;
    recScreenGeometry2006DC.iHeight = rec3dfxBoardSize1A7DE8.iWidth;
    rec3dfxBoardSize1A7DE8.iHeight = iSavedWidth;
    recScreenGeometry2006DC.iWidth = rec3dfxBoardSize1A7DE8.iHeight;
    pvTextBuffer2006A0 = pvTextBufferSave;
    pv3dfxDrawTarget1A6E86 = pvDrawTargetSave;

    for (iIndex = 0; iIndex < MENU_TEXTURE_ROW_SAVE_COUNT; iIndex++)
    {
        rg3dfxTextureRowTable200750[iIndex] = rg3dfxTextureRowTableSave1F86FC[iIndex];
    }
}

// Address: 0x000AEE4B
// Address: 0x000AEE4B
void DisableMenuPageItem(int iPage, int iItemSteps)
{
    LOG_INCOMPLETE_FUNCTION()

    MenuPageRecord *pvPage = &rgMenuPages[iPage];
    MenuPageItem *pvItemList = pvPage->pvItemList;

    while (iItemSteps != 0 && pvItemList != NULL)
    {
        pvItemList = pvItemList->pvNext;
        --iItemSteps;
    }

    if (pvItemList != NULL)
    {
        pvItemList->bFlags |= 8;

        if (pvPage->pvCurrentItem == pvItemList)
        {
            if (pvItemList->pvNext != NULL)
            {
                pvPage->pvCurrentItem = pvItemList->pvNext;
            }
            else if (pvItemList->pvPrevious != NULL)
            {
                pvPage->pvCurrentItem = pvItemList->pvPrevious;
            }
        }
    }
}

// Address: 0x000AEEEF
// Address: 0x000AEEEF
int SetSlotDrawTarget(MenuPageAnimationSlot *pvSlot, void *pvData)
{
    LOG_INCOMPLETE_FUNCTION()

    int iOffset;
    int iRow;

    if (pvSlot == (MenuPageAnimationSlot *)-1 || pvSlot == NULL)
    {
        return 0;
    }

    if (pvData == NULL)
    {
        return 1;
    }

    rec3dfxBoardSize1A7DE8.iWidth = (int)rec3dfxTextureList2CA2C4.rgRecords[pvSlot->iTextureRecord].dwTextureHeight;
    recScreenGeometry2006DC.iHeight = rec3dfxBoardSize1A7DE8.iWidth;
    rec3dfxBoardSize1A7DE8.iHeight = (int)rec3dfxTextureList2CA2C4.rgRecords[pvSlot->iTextureRecord].dwTextureWidth;
    recScreenGeometry2006DC.iWidth = rec3dfxBoardSize1A7DE8.iHeight;
    rec3dfxClipOrigin1A7DE0.recPosition.iY = 0;
    rec3dfxClipOrigin1A7DE0.recPosition.iX = rec3dfxClipOrigin1A7DE0.recPosition.iY;
    rec3dfxBoardSize1A7DE8.iWidthMinusOne = rec3dfxBoardSize1A7DE8.iWidth - 1;
    rec3dfxBoardSize1A7DE8.iHeightMinusOne = rec3dfxBoardSize1A7DE8.iHeight - 1;

    iOffset = 0;
    for (iRow = 0; iRow < rec3dfxBoardSize1A7DE8.iHeight; iRow++)
    {
        rg3dfxTextureRowTable200750[iRow] = iOffset;
        iOffset += rec3dfxBoardSize1A7DE8.iWidth;
    }

    pv3dfxDrawTarget1A6E86 = pvSlot->pvTextureData;

    if (pvSlot->pvScratchCopy != NULL)
    {
        memcpy(pvSlot->pvTextureData, pvSlot->pvScratchCopy, (size_t)pvSlot->dwTransferSize);
    }

    return 1;
}

// Address: 0x000BE536
float perhaps_DrawSlotScene(MenuPageAnimationSlot *pvSlot)
{
    LOG_INCOMPLETE_FUNCTION()

    float fWidth;
    float fHeight;
    float fFogBlue;

    ClearRenderBuffer(1);
    DrawTextureQuad(pvSlot->iTextureRecord, 0, 0.0f, 0.0f, 256.0f, 256.0f, 255.0f, GR_TEXTUREFILTER_BILINEAR);
    SetScreenGeometry(0, 33, 256.0f, 225.0f, THREEDFX_GEOMETRY_SCALE);
    SetupSceneFog();
    ClearRenderCounters();
    SetAdditiveDrawState();
    fFogBlue = Set3dfxColor(recSceneFogColor1A6EFD.recColor.fltRed, recSceneFogColor1A6EFD.recColor.fltGreen, recSceneFogColor1A6EFD.recColor.fltBlue);
    DrawColorQuad(0.0f, 33.0f, 256.0f, 225.0f, 255.0f);
    SetOpaqueDrawState();
    ProcessScene();
    RenderScene();
    fHeight = (float)recScreenGeometry2006DC.iWidth;
    fWidth = (float)recScreenGeometry2006DC.iHeight;
    SetScreenGeometry(0, 0, fWidth, fHeight, THREEDFX_GEOMETRY_SCALE);

    if (ResizeTextureRecordFormat(pvSlot->iTextureRecord, GR_TEXFMT_RGB_565) != 0)
    {
        pvSlot->pvTextureData = (char *)rec3dfxTextureList2CA2C4.rgRecords[pvSlot->iTextureRecord].tSourceInfo.data;
        pvSlot->dwTransferSize = 1 << rec3dfxTextureList2CA2C4.rgRecords[pvSlot->iTextureRecord].dwSizeClass;
        UploadTextureRecordSource(1, pvSlot->iTextureRecord, 0, 0, 256, 256);
    }

    if (pvSlot->pvScratchCopy != NULL)
    {
        FreeMemory(pvSlot->pvScratchCopy);
        pvSlot->pvScratchCopy = NULL;
    }

    return fFogBlue;
}

// Address: 0x000BE68A
// Address: 0x000BE68A
int AcquireSlotTexture(MenuPageAnimationSlot *pvSlot)
{
    LOG_INCOMPLETE_FUNCTION()

    int iSourceHeight;
    int iSourceWidth;
    int iResult;

    iSourceHeight = 0;
    iSourceWidth = 0;

    if (rec3dfxTextureList2CA2C4.rgRecords[pvSlot->iTextureRecord].iTextureFormat == FXTEX_TEXTURE_FORMAT_8BIT)
    {
        iSourceHeight = GetTextureRecordSourceHeight(pvSlot->iTextureRecord);
        iSourceWidth = GetTextureRecordSourceWidth(pvSlot->iTextureRecord);
        DrawTextureQuad(pvSlot->iTextureRecord, 0, 0.0f, 0.0f, (float)iSourceHeight, (float)iSourceWidth,
            255.0f, GR_TEXTUREFILTER_BILINEAR);
    }

    iResult = ResizeTextureRecordFormat(pvSlot->iTextureRecord, GR_TEXFMT_RGB_565);
    pvSlot->pvTextureData = (char *)rec3dfxTextureList2CA2C4.rgRecords[pvSlot->iTextureRecord].tSourceInfo.data;
    pvSlot->dwTransferSize = 1 << rec3dfxTextureList2CA2C4.rgRecords[pvSlot->iTextureRecord].dwSizeClass;

    if (iSourceHeight != 0 && iResult != 0)
    {
        UploadTextureRecordSource(1, pvSlot->iTextureRecord, 0, 0, iSourceHeight, iSourceWidth);
    }

    if (pvSlot->pvScratchCopy != NULL)
    {
        FreeMemory(pvSlot->pvScratchCopy);
        pvSlot->pvScratchCopy = NULL;
    }

    return iResult;
}

// Address: 0x000AF007
// Address: 0x000AF007
void PrintMenuText(int iX, int iY, int iFlags, char *strText)
{
    LOG_INCOMPLETE_FUNCTION()

    FontBlock *pvFontSave;
    char *pvChar;
    int iLength;
    int iWidth;
    int iIndex;
    int iGlyph;

    iLength = (int)strlen(strText);
    pvFontSave = pvTextFont2006A4;

    if (wMenuHiRes1F9C12 != 0)
    {
        iFlags &= ~0x04;
    }
    else if ((iFlags & 0x04) != 0)
    {
        pvTextFont2006A4 = pvTextFont2006A4->pvNextFont;
    }

    if ((iFlags & 0x01) != 0)
    {
        iWidth = GetMenuTextWidth(strText);

        if ((iFlags & 0x04) != 0)
        {
            iWidth *= 2;
        }

        iX -= iWidth / 2;
    }
    else if ((iFlags & 0x02) != 0)
    {
        iWidth = GetMenuTextWidth(strText);

        if ((iFlags & 0x04) != 0)
        {
            iWidth *= 2;
        }

        iX -= iWidth;
    }

    for (iIndex = 0, pvChar = strText; iIndex < iLength; iIndex++, pvChar++)
    {
        iGlyph = GetGlyphIndex(pvChar);

        if (pvTextFont2006A4->rgwGlyphData[iGlyph] != 0)
        {
            if (iX + pvTextFont2006A4->rgwGlyphWidth[iGlyph] > rec3dfxBoardSize1A7DE8.iWidth)
            {
                break;
            }

            DrawGlyph(iX, iY, pvTextFont2006A4->wFirstCharacter + iGlyph);
            iX += pvTextFont2006A4->rgwGlyphWidth[iGlyph] + 1;

            if (iGlyph == 0)
            {
                iX += pvTextFont2006A4->rgwGlyphWidth[1];
            }
        }
    }

    if (wMenuHiRes1F9C12 == 0)
    {
        pvTextFont2006A4 = pvFontSave;
    }
}

// Address: 0x000AF17A
// Address: 0x000AF17A
int GetMenuTextWidth(char *strText)
{
    LOG_INCOMPLETE_FUNCTION()

    char *pvChar;
    int iWidth;
    int iLength;
    int iIndex;
    int iGlyph;

    iWidth = 0;
    iLength = (int)strlen(strText);

    for (iIndex = 0, pvChar = strText; iIndex < iLength; iIndex++, pvChar++)
    {
        iGlyph = GetGlyphIndex(pvChar);

        if (pvTextFont2006A4->rgwGlyphData[iGlyph] != 0)
        {
            if (iWidth + pvTextFont2006A4->rgwGlyphWidth[iGlyph] > rec3dfxBoardSize1A7DE8.iWidth)
            {
                return iWidth;
            }

            iWidth += pvTextFont2006A4->rgwGlyphWidth[iGlyph] + 1;

            if (iGlyph == 0)
            {
                iWidth += pvTextFont2006A4->rgwGlyphWidth[1];
            }
        }
    }

    return iWidth;
}

// Address: 0x000ACBD1
// Address: 0x000ACBD1
int AdjustMenuItem(int iAdjustment)
{
    LOG_INCOMPLETE_FUNCTION()

    MenuPageItem *pvItem;
    MenuPageItem *pvMovedItem;
    int iCommand;
    int iChanged;
    int iOldRedbookVolume;
    int iPage;

    iChanged = 0;
    pvItem = pvMenuPage->pvCurrentItem;

    if (iAdjustment == MENU_ADJUST_ITEM_BACKWARD)
    {
        pvMovedItem = MoveMenuItem(-1);

        if (pvMovedItem != NULL)
        {
            pvMenuPage->pvCurrentItem = pvMovedItem;
            pvItem = pvMovedItem;
            iChanged = 1;
        }
    }
    else if (iAdjustment == MENU_ADJUST_ITEM_FORWARD)
    {
        pvMovedItem = MoveMenuItem(1);

        if (pvMovedItem != NULL)
        {
            pvMenuPage->pvCurrentItem = pvMovedItem;
            pvItem = pvMovedItem;
            iChanged = 1;
        }
    }
    else if (iAdjustment == MENU_ADJUST_SLIDER_DOWN)
    {
        if (pvItem->iSliderMin != pvItem->iSliderMax && pvItem->iSliderValue > pvItem->iSliderMin)
        {
            --pvItem->iSliderValue;
            iChanged = 1;
        }
    }
    else if (iAdjustment == MENU_ADJUST_SLIDER_UP)
    {
        if (pvItem->iSliderMin != pvItem->iSliderMax && pvItem->iSliderValue < pvItem->iSliderMax)
        {
            ++pvItem->iSliderValue;
            iChanged = 1;
        }
    }

    iCommand = pvItem->iCommand;

    if (iCommand >= MENU_ITEM_COMMAND_SAVE_GAME_LIST_FIRST && iCommand <= MENU_ITEM_COMMAND_SAVE_GAME_LIST_LAST)
    {
        if (iAdjustment == MENU_ADJUST_SLIDER_DOWN)
        {
            if (iSaveGameFirstPage1F9BF4 != 0)
            {
                --iSaveGameFirstPage1F9BF4;
                RefreshMenuPage(2);
                RefreshMenuPage(1);

                if (pvMenuPage->pvCurrentItem->strText[0] == '\0')
                {
                    pvMovedItem = MoveMenuItem(-1);

                    if (pvMovedItem != NULL)
                    {
                        pvMenuPage->pvCurrentItem = pvMovedItem;
                    }
                }

                DrawMenuPage(52);
                DrawMenuPage(2);
                DrawMenuPage(51);
                DrawMenuPage(1);
                iChanged = 1;
            }
        }
        else if (iAdjustment == MENU_ADJUST_SLIDER_UP)
        {
            if (iSaveGameFirstPage1F9BF4 + 1 <= iSaveGameLastPage1F9BE4)
            {
                ++iSaveGameFirstPage1F9BF4;
                RefreshMenuPage(2);
                RefreshMenuPage(1);

                if (pvMenuPage->pvCurrentItem->strText[0] == '\0')
                {
                    pvMovedItem = MoveMenuItem(-1);

                    if (pvMovedItem != NULL)
                    {
                        pvMenuPage->pvCurrentItem = pvMovedItem;
                    }
                }

                DrawMenuPage(52);
                DrawMenuPage(2);
                DrawMenuPage(51);
                DrawMenuPage(1);
                iChanged = 1;
            }
        }
        else if (iAdjustment == MENU_ADJUST_ITEM_BACKWARD || iAdjustment == MENU_ADJUST_ITEM_FORWARD)
        {
            DrawMenuPage(iMenuPage + 0x32);
        }
    }
    else if (iCommand == MENU_ITEM_COMMAND_SAVE_GAME_NEW_PAGE)
    {
        if (iAdjustment == MENU_ADJUST_SLIDER_DOWN)
        {
            if (iSaveGameNewPage1F9BE8 != 0)
            {
                --iSaveGameNewPage1F9BE8;
                RefreshMenuPage(2);
                RefreshMenuPage(1);

                if (pvMenuPage->pvCurrentItem->strText[0] == '\0')
                {
                    pvMovedItem = MoveMenuItem(-1);

                    if (pvMovedItem != NULL)
                    {
                        pvMenuPage->pvCurrentItem = pvMovedItem;
                    }
                }

                DrawMenuPage(52);
                DrawMenuPage(2);
                DrawMenuPage(51);
                DrawMenuPage(1);
                iChanged = 1;
            }
        }
        else if (iAdjustment == MENU_ADJUST_SLIDER_UP)
        {
            if (iSaveGameNewPage1F9BE8 + 1 <= iSaveGameLastOffset1F9BF0)
            {
                ++iSaveGameNewPage1F9BE8;
                RefreshMenuPage(2);
                RefreshMenuPage(1);

                if (pvMenuPage->pvCurrentItem->strText[0] == '\0')
                {
                    pvMovedItem = MoveMenuItem(-1);

                    if (pvMovedItem != NULL)
                    {
                        pvMenuPage->pvCurrentItem = pvMovedItem;
                    }
                }

                DrawMenuPage(52);
                DrawMenuPage(2);
                DrawMenuPage(51);
                DrawMenuPage(1);
                iChanged = 1;
            }
        }
        else if (iAdjustment == MENU_ADJUST_ITEM_BACKWARD || iAdjustment == MENU_ADJUST_ITEM_FORWARD)
        {
            DrawMenuPage(iMenuPage + 0x32);
        }
    }
    else if (iCommand >= MENU_ITEM_COMMAND_MOVIE_PAGE_FIRST && iCommand <= MENU_ITEM_COMMAND_MOVIE_PAGE_LAST)
    {
        if (iAdjustment == MENU_ADJUST_ITEM_BACKWARD || iAdjustment == MENU_ADJUST_ITEM_FORWARD)
        {
            DrawMenuPage(53);
        }
    }
    else if (iCommand == MENU_ITEM_COMMAND_SCREEN_SCALE)
    {
        if (iAdjustment == MENU_ADJUST_SLIDER_DOWN || iAdjustment == MENU_ADJUST_SLIDER_UP)
        {
            iMenuScreenScale1F9C04 = (int)(pvItem->iSliderValue * MENU_SCREEN_SCALE_STEP + MENU_SCREEN_SCALE_BASE);
            sprintf(strLoadGamePrompt, "%d", iMenuScreenScale1F9C04);
            WriteIniFileValue("SYSTEM.INI", "XNGINE", "SCREEN_SCALE", strLoadGamePrompt);
        }
    }
    else if (iCommand == MENU_ITEM_COMMAND_SCREEN_RESOLUTION)
    {
        if (iAdjustment == MENU_ADJUST_SLIDER_DOWN)
        {
            if (iMenuScreenResolution1F9C08 == 0)
            {
                iMenuScreenResolution1F9C08 = 1;
            }
            else if (iMenuScreenResolution1F9C08 == 1)
            {
                iMenuScreenResolution1F9C08 = 2;
            }
            else if (iMenuScreenResolution1F9C08 == 2)
            {
                iMenuScreenResolution1F9C08 = 0;
            }
        }
        else if (iAdjustment == MENU_ADJUST_SLIDER_UP)
        {
            if (iMenuScreenResolution1F9C08 == 0)
            {
                iMenuScreenResolution1F9C08 = 2;
            }
            else if (iMenuScreenResolution1F9C08 == 1)
            {
                iMenuScreenResolution1F9C08 = 0;
            }
            else if (iMenuScreenResolution1F9C08 == 2)
            {
                iMenuScreenResolution1F9C08 = 1;
            }
        }

        if (iAdjustment == MENU_ADJUST_SLIDER_DOWN || iAdjustment == MENU_ADJUST_SLIDER_UP)
        {
            if (wMenuHiRes1F9C12 == 0)
            {
                SwitchScreenMode(iMenuScreenResolution1F9C08);
            }

            sprintf(strLoadGamePrompt, "%d", iMenuScreenResolution1F9C08);
            WriteIniFileValue("SYSTEM.INI", "SCREEN", "RESOLUTION", strLoadGamePrompt);

            for (iPage = 0; iPage < MENU_PAGE_COUNT; iPage++)
            {
                DrawMenuPage(iPage);
            }
        }
    }
    else if (iCommand == MENU_ITEM_COMMAND_PALETTE_STRENGTH)
    {
        if (iAdjustment == MENU_ADJUST_SLIDER_DOWN || iAdjustment == MENU_ADJUST_SLIDER_UP)
        {
            recFxFlags1A6FE6.dwFlag0 = 2 * pvItem->iSliderValue;
            recFxFlags1A6FE6.dwFlag4 = 2 * pvItem->iSliderValue;
            recFxFlags1A6FE6.dwFlag8 = 2 * pvItem->iSliderValue;
            SetFadeValue(pvXnginePaletteBuffer1A3659);

            sprintf(strLoadGamePrompt, "%d", recFxFlags1A6FE6.dwFlag0);
            WriteIniFileValue("SYSTEM.INI", "SCREEN", "PALETTE_RED", strLoadGamePrompt);
            sprintf(strLoadGamePrompt, "%d", recFxFlags1A6FE6.dwFlag4);
            WriteIniFileValue("SYSTEM.INI", "SCREEN", "PALETTE_GREEN", strLoadGamePrompt);
            sprintf(strLoadGamePrompt, "%d", recFxFlags1A6FE6.dwFlag8);
            WriteIniFileValue("SYSTEM.INI", "SCREEN", "PALETTE_BLUE", strLoadGamePrompt);
        }
    }
    else if (iCommand == MENU_ITEM_COMMAND_DIALOG_PRINT_TEXT)
    {
        if (iAdjustment == MENU_ADJUST_SLIDER_DOWN || iAdjustment == MENU_ADJUST_SLIDER_UP)
        {
            dwDialogFlags = (dwDialogFlags & 0xFFFF) | ((uint32_t)(uint16_t)pvItem->iSliderValue << 16);
            sprintf(strLoadGamePrompt, "%d", (int)dwDialogFlags >> 16);
            WriteIniFileValue("SYSTEM.INI", "DIALOG", "DIALOG_PRINT_TEXT", strLoadGamePrompt);
        }
    }
    else if (iCommand == MENU_ITEM_COMMAND_SMACKER_INTERLACE)
    {
        if (iAdjustment == MENU_ADJUST_SLIDER_DOWN || iAdjustment == MENU_ADJUST_SLIDER_UP)
        {
            wSmackerInterlace1A6DF2 = (int16_t)pvItem->iSliderValue;
            sprintf(strLoadGamePrompt, "%d", wSmackerInterlace1A6DF2);
            WriteIniFileValue("SYSTEM.INI", "SCREEN", "SMK_interlace", strLoadGamePrompt);
        }
    }
    else if (iCommand == MENU_ITEM_COMMAND_SYSTEM_VOLUME)
    {
        if (iAdjustment == MENU_ADJUST_SLIDER_DOWN || iAdjustment == MENU_ADJUST_SLIDER_UP)
        {
            iSystemVolume = (int)(pvItem->iSliderValue * MENU_SYSTEM_VOLUME_STEP);
            sprintf(strLoadGamePrompt, "%d", iSystemVolume);
            WriteIniFileValue("SYSTEM.INI", "SYSTEM", "VOLUME", strLoadGamePrompt);
        }
    }
    else if (iCommand == MENU_ITEM_COMMAND_REDBOOK_VOLUME)
    {
        if (iAdjustment == MENU_ADJUST_SLIDER_DOWN || iAdjustment == MENU_ADJUST_SLIDER_UP)
        {
            iOldRedbookVolume = iMenuRedbookVolume1F9BC4;
            iMenuRedbookVolume1F9BC4 = (int)(pvItem->iSliderValue * MENU_REDBOOK_VOLUME_STEP);

            if (iMenuRedbookVolume1F9BC4 == 0)
            {
                PauseRedbook();
            }
            else if (iOldRedbookVolume != 0)
            {
                SetRedbookVolume(iMenuRedbookVolume1F9BC4);
            }
            else
            {
                ResumeRedbook();
                SetRedbookVolume(iMenuRedbookVolume1F9BC4);
            }

            sprintf(strLoadGamePrompt, "%d", iMenuRedbookVolume1F9BC4);
            WriteIniFileValue("SYSTEM.INI", "SYSTEM", "REDBOOK_VOLUME", strLoadGamePrompt);
        }
    }
    else if (iCommand == MENU_ITEM_COMMAND_DIALOG_USE_SPEECH)
    {
        if (iAdjustment == MENU_ADJUST_SLIDER_DOWN || iAdjustment == MENU_ADJUST_SLIDER_UP)
        {
            dwDialogFlags = (dwDialogFlags & 0xFFFF0000) | (uint32_t)(uint16_t)pvItem->iSliderValue;
            sprintf(strLoadGamePrompt, "%d", (int)(int16_t)dwDialogFlags);
            WriteIniFileValue("SYSTEM.INI", "DIALOG", "DIALOG_USE_SPEECH", strLoadGamePrompt);
        }
    }

    return iChanged;
}

// Address: 0x000B06B1
// Address: 0x000B06B1
int ReadMenuKey()
{
    LOG_INCOMPLETE_FUNCTION()

    int iKeyCode;

    ReadMousePosition();
    PollInputDevice();

    short *pwKeyStateWord = (short *)&recKeyboardData2055C0;

    for (iKeyCode = 0; iKeyCode < KEY_STATE_SCAN_COUNT && pwKeyStateWord[iKeyCode] == 0; iKeyCode++)
    {
        ;
    }

    if (iKeyCode >= KEY_STATE_SCAN_COUNT)
    {
        return TRUE;
    }

    if (iKeyCode >= MENU_KEY_SCAN_ENTER)
    {
        if (iKeyCode > MENU_KEY_SCAN_ENTER
            && (iKeyCode < MENU_KEY_SCAN_FUNCTION_FIRST
                || (iKeyCode > MENU_KEY_SCAN_FUNCTION_LAST
                    && (iKeyCode < MENU_KEY_SCAN_EXTENDED_FUNCTION_FIRST || iKeyCode > MENU_KEY_SCAN_EXTENDED_FUNCTION_LAST))))
        {
            return iKeyCode;
        }
    }
    else if (iKeyCode < 1)
    {
        return iKeyCode;
    }
    else if (iKeyCode <= 1)
    {
        while (recKeyboardData2055C0.rgKeyState[MENU_KEY_SCAN_ESCAPE] != 0)
        {
#if defined(PORTED)
                Keyboard_Pump();
                delay(1);
#endif
            ;
        }

        return FALSE;
    }
    else if (iKeyCode != MENU_KEY_SCAN_TAB)
    {
        return iKeyCode;
    }

    wMenuKeyCapture1F9C10 = TRUE;
    flatsound(0, MENU_SOUND_EFFECT_KEY_CAPTURE, 0, 0);
    return TRUE;
}

// Address: 0x000B1046
// Address: 0x000B1046
int CaptureMenuKey(unsigned char bKey)
{
    LOG_INCOMPLETE_FUNCTION()

    int iBinding;

    if (bKey >= MENU_KEY_SCAN_MINUS && (bKey <= MENU_KEY_SCAN_EQUALS || bKey == MENU_KEY_SCAN_ENTER))
    {
        return -1;
    }

    for (iBinding = 0; iBinding < MENU_KEY_BINDING_COUNT; iBinding++)
    {
        if (rgMenuKeyBindings[iBinding].rgKeys[0] == bKey)
        {
            rgMenuKeyBindings[iBinding].rgKeys[0] = 0;
            return 1;
        }

        if ((rgMenuKeyBindings[iBinding].bFlags & 1) != 0 && rgMenuKeyBindings[iBinding].rgKeys[1] == bKey)
        {
            rgMenuKeyBindings[iBinding].rgKeys[1] = 0;
            return 1;
        }
    }

    return FALSE;
}

// Address: 0x000B110D
int CaptureMenuText(char *strTitle, char *strText, int iMaxLength)
{
    LOG_INCOMPLETE_FUNCTION()

    char strCapturedText[0x80];
    char strCursorLine[0x80];
    char *pvCapturedScreen;
    unsigned char bKeyCharacter;
    unsigned char bTextLength;
    unsigned char bCursorBlinkFlag;
    int iEnterFlag;

    bCursorBlinkFlag = 0;
    iEnterFlag = 0;

    if (strTitle == NULL || strText == NULL)
    {
        return 0;
    }

    while (recKeyboardData2055C0.rgKeyState[28])
    {
#if defined(PORTED)
            Keyboard_Pump();
            delay(1);
#endif
        ;
    }

    strupr(strTitle);
    strupr(strText);
    DrawMessageBoxFrame();
    pvCapturedScreen = Capture3dfxScreen();
    Swap3dfxBuffers(0);
    Restore3dfxScreen(pvCapturedScreen, 0);
    memset(strCapturedText, 0, 0x80);
    strcpy(strCapturedText, strText);
    bTextLength = (unsigned char)strlen(strCapturedText);
    iTextClipWidth1A6FCE = MENU_TEXT_CAPTURE_CLIP_WIDTH;
    FlushKeyboardControllerBuffer();

    while (1)
    {
        while (dwMenuTimerTick == (int)Dos_GetTimerTick())
        {
            ;
        }

        dwMenuTimerTick = (int)Dos_GetTimerTick();
        ReadMovementKeys();
        ReadModifierKeys();

        if (recKeyboardData2055C0.rgKeyState[1] != 0
            || iEnterFlag != 0)
        {
            break;
        }

        Restore3dfxScreen(pvCapturedScreen, 0);
        PushText(pvNormFont1A2DD5, 1, 0, strTextBuffer200CB8);
        PrintCenteredText(320, 170, 0, strTitle);

        if ((dwMenuTimerTick % 6) == 0)
        {
            bCursorBlinkFlag ^= 1;
        }

        if (bCursorBlinkFlag != 0)
        {
            sprintf(strCursorLine, "%s_", strCapturedText);
        }
        else
        {
            sprintf(strCursorLine, "%s", strCapturedText);
        }

        if (pvSaveGameText1A6DBF == NULL)
        {
            dwSourceCodeLineNumber = __LINE__;
            strcpy(strSourceCodeFile, "mnumain.c");
            SysExit(116);
        }

        BreakTextLines(pvSaveGameText1A6DBF, strCursorLine, 13, '\n');
        PushText(pvRedSelFont, 1, 0, strTextBuffer200CB8);

        if (pvSaveGameText1A6DBF == NULL)
        {
            dwSourceCodeLineNumber = __LINE__;
            strcpy(strSourceCodeFile, "mnumain.c");
            SysExit(116);
        }

        PrintText(200, 200, pvSaveGameText1A6DBF);
        RefreshVideo(0);

        bKeyCharacter = (unsigned char)toupper(TranslateScanCode(ReadScanCode(0)) & 0xFF);

        if (bKeyCharacter == 9)
        {
            if (bTextLength != 0)
            {
                bTextLength--;
                strCapturedText[bTextLength] = '\0';
            }
        }
        else if (bKeyCharacter == 10)
        {
            if (bTextLength != 0)
            {
                strcpy(strText, strCapturedText);
                iEnterFlag = 1;
            }
        }
        else if (bKeyCharacter > 7)
        {
            if ((int)bTextLength + 1 <= iMaxLength)
            {
                strCapturedText[bTextLength] = (char)bKeyCharacter;
                bTextLength++;
            }
        }
    }

    while (recKeyboardData2055C0.rgKeyState[1])
    {
#if defined(PORTED)
            Keyboard_Pump();
            delay(1);
#endif
        ;
    }

    while (recKeyboardData2055C0.rgKeyState[28])
    {
#if defined(PORTED)
            Keyboard_Pump();
            delay(1);
#endif
        ;
    }

    bKeyboardDataFlag1A79AB = FALSE;
    iTextClipWidth1A6FCE = 0;
    FreeMemory(pvCapturedScreen);

    return iEnterFlag;
}

// Address: 0x000B0EA8
void SaveMenuKeyDefinition(int iCommand)
{
    LOG_INCOMPLETE_FUNCTION()

    char strKeySectionName[64];
    MenuKeyBinding *pvBinding;

    if (iCommand <= MENU_KEY_COMMAND_LAST)
    {
        pvBinding = &rgMenuKeyBindings[iCommand];

        if ((pvBinding->bFlags & 1) != 0)
        {
            sprintf(strKeySectionName, "%s[0]", pvBinding->strName);
        }
        else
        {
            strcpy(strKeySectionName, pvBinding->strName);
        }

        sprintf(strLoadGamePrompt, "%d", pvBinding->rgKeys[0]);
        WriteIniFileValue("KEYS.INI", "INPUT", strKeySectionName, strLoadGamePrompt);

        if ((pvBinding->bFlags & 1) != 0)
        {
            sprintf(strKeySectionName, "USER_%s", pvBinding->strName);
            sprintf(strLoadGamePrompt, "%d", (pvBinding->bFlags >> 1) & 1);
            WriteIniFileValue("KEYS.INI", "INPUT", strKeySectionName, strLoadGamePrompt);

            sprintf(strKeySectionName, "%s[1]", pvBinding->strName);
            sprintf(strLoadGamePrompt, "%d", pvBinding->rgKeys[1]);
            WriteIniFileValue("KEYS.INI", "INPUT", strKeySectionName, strLoadGamePrompt);
        }
    }
}

// Address: 0x000B100E
void SaveMenuKeyDefinitions()
{
    LOG_INCOMPLETE_FUNCTION()

    int iCommand;

    for (iCommand = 0; iCommand < MENU_KEY_BINDING_COUNT; iCommand++)
    {
        SaveMenuKeyDefinition(iCommand);
    }
}

// Address: 0x000AF247
void BuildMenuPageItems(int iPage)
{
    LOG_INCOMPLETE_FUNCTION()

    char strIniFileName[16];
    char strSectionName[8];
    MenuPageRecord *precPage;
    MenuPageAnimationSlot *pvSlot;
    MenuPageItem *pvItem;
    MenuPageItem *pvLastItem;
    char *strText;
    int iAction;
    int iSelectable;
    int iJustify;
    int iOutputJustify;
    int iGrayed;
    int i;

    pvLastItem = NULL;

    if (iPage >= MENU_PAGE_COUNT)
    {
        Log("MENU.LOG", "Need to increase NUM_BOOK_PAGES");
        return;
    }

    FreeMenuPageItems(iPage);

    strcpy(strIniFileName, "MENU.INI");
    sprintf(strSectionName, "page%d", iPage);

    precPage = &rgMenuPages[iPage];
    precPage->pvCurrentItem = NULL;

    for (i = 0; i < MENU_PAGE_ANIMATION_SLOT_COUNT; i++)
    {
        pvSlot = &precPage->rgAnimationSlots[i];
        pvSlot->iTextureSet = ReadIniFileIndexedInt(strIniFileName, strSectionName, "texture_set", i);
        pvSlot->iTextureIndex = ReadIniFileIndexedInt(strIniFileName, strSectionName, "texture_index", i);
        pvSlot->iTextureRecord = FindTextureIndexByNumber(pvSlot->iTextureSet, pvSlot->iTextureIndex);

        if (pvSlot->iTextureRecord != 0)
        {
            pvSlot->pvTextureData = (char *)rec3dfxTextureList2CA2C4.rgRecords[pvSlot->iTextureRecord].tSourceInfo.data;
            pvSlot->dwTransferSize = 1 << rec3dfxTextureList2CA2C4.rgRecords[pvSlot->iTextureRecord].dwSizeClass;
            pvSlot->pvScratchCopy = AllocateMemory(pvSlot->dwTransferSize);

            if (pvSlot->pvScratchCopy == NULL)
            {
                Log("MENU.LOG", "Failed to alloc t->background.");
            }

            memcpy(pvSlot->pvScratchCopy, pvSlot->pvTextureData, pvSlot->dwTransferSize);
        }
    }

    i = 0;
    perhaps_ParseStrictMode = TRUE;
    strText = ReadIniFileIndexedString(strIniFileName, strSectionName, "text", i);
    perhaps_ParseStrictMode = FALSE;

    while (strText != NULL)
    {
        iAction = ReadIniFileIndexedInt(strIniFileName, strSectionName, "action", i);

        if (iAction != MENU_ITEM_COMMAND_SCREEN_SCALE && iAction != MENU_ITEM_COMMAND_SCREEN_RESOLUTION && iAction != MENU_ITEM_COMMAND_PALETTE_STRENGTH)
        {
            perhaps_ParseStrictMode = TRUE;
            strText = ReadIniFileIndexedString(strIniFileName, strSectionName, "text", i);
            perhaps_ParseStrictMode = FALSE;

            pvItem = (MenuPageItem *)AllocateMemory(sizeof(MenuPageItem));

            if (pvItem == NULL)
            {
                Log("MENU.LOG", "Failed to alloc PAGE_ITEM.");
            }

            pvItem->pvPrevious = pvLastItem;
            pvItem->pvNext = NULL;

            if (pvLastItem != NULL)
            {
                pvLastItem->pvNext = pvItem;
            }
            else
            {
                precPage->pvItemList = pvItem;
            }

            pvItem->iSaveNumber = i;
            strupr(strText);
            pvItem->strText = AllocateMemory(strlen(strText) + 1);

            if (pvItem->strText == NULL)
            {
                Log("MENU.LOG", "Failed to alloc i->text.");
            }

            strcpy(pvItem->strText, strText);
            pvItem->recTextPosition.iX = ReadIniFileIndexedInt(strIniFileName, strSectionName, "text_x", i);
            pvItem->recTextPosition.iY = ReadIniFileIndexedInt(strIniFileName, strSectionName, "text_y", i);
            pvItem->recBitmapPosition.iX = ReadIniFileIndexedInt(strIniFileName, strSectionName, "output_x", i);
            pvItem->recBitmapPosition.iY = ReadIniFileIndexedInt(strIniFileName, strSectionName, "output_y", i);
            iSelectable = ReadIniFileIndexedInt(strIniFileName, strSectionName, "selectable", i);
            pvItem->bFlags &= ~MENU_ITEM_FLAG_SELECTABLE;
            pvItem->bFlags |= (char)(iSelectable & 1);
            pvItem->bFlags &= ~MENU_ITEM_FLAG_LAST_ITEM;

            if (iAction == MENU_ITEM_COMMAND_DIALOG_PRINT_TEXT)
            {
                precPage->pvCurrentItem = pvItem;
            }

            if (ReadIniFileIndexedInt(strIniFileName, strSectionName, "default", i) != 0 && precPage->pvCurrentItem == NULL)
            {
                precPage->pvCurrentItem = pvItem;
            }

            pvItem->iSlotIndex = ReadIniFileIndexedInt(strIniFileName, strSectionName, "texture", i);
            iJustify = ReadIniFileIndexedInt(strIniFileName, strSectionName, "justify", i);
            pvItem->bFlags &= ~MENU_ITEM_FLAG_TEXT_JUSTIFY_MASK;
            pvItem->bFlags |= (char)((iJustify & 3) << 1);
            iOutputJustify = ReadIniFileIndexedInt(strIniFileName, strSectionName, "output_justify", i);
            pvItem->bFlags &= ~MENU_ITEM_FLAG_OUTPUT_JUSTIFY_MASK;
            pvItem->bFlags |= (char)((iOutputJustify & 3) << 4);
            pvItem->iCommand = ReadIniFileIndexedInt(strIniFileName, strSectionName, "action", i);
            pvItem->iSliderMin = ReadIniFileIndexedInt(strIniFileName, strSectionName, "slider_min", i);
            pvItem->iSliderValue = pvItem->iSliderMin;
            pvItem->iSliderMax = ReadIniFileIndexedInt(strIniFileName, strSectionName, "slider_max", i);
            iGrayed = ReadIniFileIndexedInt(strIniFileName, strSectionName, "grayed", i);
            pvItem->bFlags &= ~MENU_ITEM_FLAG_GRAYED;
            pvItem->bFlags |= (char)((iGrayed & 1) << 3);

            if (pvItem->iCommand == MENU_ITEM_COMMAND_MENU_LEAVE && iMainMenuMode == 1)
            {
                precPage->pvCurrentItem = pvItem;
            }

            pvLastItem = pvItem;
        }

        i++;
        perhaps_ParseStrictMode = TRUE;
        strText = ReadIniFileIndexedString(strIniFileName, strSectionName, "text", i);
        perhaps_ParseStrictMode = FALSE;
    }

    precPage->pvItemList->pvPrevious = pvLastItem;
    pvLastItem->pvNext = precPage->pvItemList;
    pvLastItem->bFlags |= MENU_ITEM_FLAG_LAST_ITEM;
    iSaveGameNewPage1F9BE8 = 0;
    iSaveGameFirstPage1F9BF4 = 0;
    RefreshMenuPage(iPage);
    DrawMenuPage(iPage + MENU_PAGE_ART_BASE);
    DrawMenuPage(iPage);
}

// Address: 0x000B03DB
void BuildMenuPages()
{
    LOG_INCOMPLETE_FUNCTION()

    MenuPageRecord *precPage;
    int iPage;

    CloseMenuPages(0);
    SetTextScale(1, 1);
    OpenTextFonts();
    iTextureGroup1A824C = FXTEX_GROUP_ART_LOAD;

    if (bMenuPreloadSprites1F9BBC == FALSE)
    {
        pvMenuMovieBitmap1F9BEC = OpenBitmap("SYSTEM\\MM_MOVIE.GXA", rgbStartupPalette201FB8);
        pvMenuCheckBitmap1F9BF8 = OpenBitmap("SYSTEM\\MM_CHECK.GXA", rgbStartupPalette201FB8);
        pvMenuSliderBitmap1F9C00 = OpenBitmap("SYSTEM\\MM_SLIDER.GXA", rgbStartupPalette201FB8);
    }

    LoadSaveGameRecords(1);

    for (iPage = 0; iPage < MENU_PAGE_COUNT; iPage++)
    {
        if (iPage == 1)
        {
            iSaveGameLastPage1F9BE4 = CountSaveGames() / MENU_PAGE_SAVE_GAME_COUNT;
        }
        else if (iPage == 2)
        {
            iSaveGameLastOffset1F9BF0 = (AddNewSaveGame() - 1) / MENU_PAGE_SAVE_GAME_COUNT;
        }

        precPage = &rgMenuPages[iPage];

        if (precPage->strName != NULL)
        {
            precPage->pvAnimationSubBlock = GetResourceSubBlockByName(MakeArtPath(precPage->strName));
            precPage->iSlider = 0;
            precPage->iSliderMax = precPage->iSlider;
            precPage->iFrameCount = GetResourceObjectFrameCount(MakeArtPath(precPage->strName));
            InitAnimationRecord(&precPage->recAnimation);
            precPage->recAnimation.pvSubBlock = precPage->pvAnimationSubBlock;
            precPage->recAnimation.recPosition.fltX = (float)precPage->recPosition.iX;
            precPage->recAnimation.recPosition.fltY = (float)precPage->recPosition.iY;
            precPage->recAnimation.recPosition.fltZ = (float)precPage->recPosition.iZ;
            precPage->recAnimation.recAngle.iX = precPage->recAngle.iX;
            precPage->recAnimation.recAngle.iY = precPage->recAngle.iY;
            precPage->recAnimation.recAngle.iZ = precPage->recAngle.iZ;
            precPage->recAnimation.iFlags = 0;
        }

        BuildMenuPageItems(iPage);
    }

    BindTextures();
    iMenuPage = 0;
    pvMenuPage = &rgMenuPages[iMenuPage];
}

// Address: 0x000AFC3B
void FreeMenuPageItems(int iPage)
{
    LOG_INCOMPLETE_FUNCTION()

    int iSlot;
    MenuPageRecord *pvPage;
    MenuPageItem *pvItem;
    MenuPageItem *pvNextItem;

    if (iPage >= MENU_PAGE_COUNT)
    {
        return;
    }

    pvPage = &rgMenuPages[iPage];

    for (iSlot = 0; iSlot < MENU_PAGE_ANIMATION_SLOT_COUNT; iSlot++)
    {
        if (pvPage->rgAnimationSlots[iSlot].iTextureRecord != 0)
        {
            if (pvPage->rgAnimationSlots[iSlot].pvScratchCopy != NULL)
            {
                FreeMemory(pvPage->rgAnimationSlots[iSlot].pvScratchCopy);
            }
        }

        pvPage->rgAnimationSlots[iSlot].iTextureRecord = 0;
        pvPage->rgAnimationSlots[iSlot].pvScratchCopy = NULL;
    }

    pvItem = pvPage->pvItemList;
    pvPage->pvItemList = NULL;

    while (pvItem != NULL)
    {
        FreeMemory(pvItem->strText);
        pvNextItem = pvItem->pvNext;

        if ((pvItem->bFlags & 0x40) != 0)
        {
            FreeMemory(pvItem);
            break;
        }

        FreeMemory(pvItem);
        pvItem = pvNextItem;
    }

    pvPage->pvCurrentItem = NULL;
}

// Address: 0x000B05CE
void CloseMenuPages(int iFlags)
{
    LOG_INCOMPLETE_FUNCTION()

    int iPage;

    for (iPage = 0; iPage < MENU_PAGE_COUNT; iPage++)
    {
        if (rgMenuPages[iPage].pvAnimationSubBlock != NULL)
        {
            CloseOpenedResourceSubBlock(rgMenuPages[iPage].pvAnimationSubBlock);
            rgMenuPages[iPage].pvAnimationSubBlock = NULL;
        }

        FreeMenuPageItems(iPage);
    }

    if (iFlags != 0)
    {
        ClearTextureGroup(FXTEX_GROUP_ART_LOAD);
    }

    CloseTextFonts();
    iTextureGroup1A824C = iMenuSavedTextureGroup1A6DBB;
    SetTextScale(rec3dfxTextScalePair2006F8.iTextScaleA, rec3dfxTextScalePair2006F8.iTextScaleB);
    BindTextures();

    if (bMenuPreloadSprites1F9BBC == FALSE)
    {
        FreeLinkedChain(pvMenuMovieBitmap1F9BEC);
        pvMenuMovieBitmap1F9BEC = NULL;
        FreeLinkedChain(pvMenuCheckBitmap1F9BF8);
        pvMenuCheckBitmap1F9BF8 = NULL;
        FreeLinkedChain(pvMenuSliderBitmap1F9C00);
        pvMenuSliderBitmap1F9C00 = NULL;
    }
}

// Address: 0x000B1BCE
void SelectMenuPage(int iPage)
{
    LOG_INCOMPLETE_FUNCTION()

    switch (iPage)
    {
        case 1:
            rgMenuPages[0].iSliderMax = 0;
            rgMenuPages[0].iSlider = rgMenuPages[0].iSliderMax;
            rgMenuPages[1].iSliderMax = 0;
            rgMenuPages[1].iSlider = rgMenuPages[1].iSliderMax;
            rgMenuPages[3].iSliderMax = 0;
            rgMenuPages[3].iSlider = rgMenuPages[3].iSliderMax;
            rgMenuPages[5].iSliderMax = 0;
            rgMenuPages[5].iSlider = rgMenuPages[5].iSliderMax;
            SetMenuCameraPosition(336, 0, 0);
            SetMenuCameraAngles(0, 0, 0);
            break;

        case 2:
            rgMenuPages[0].iSliderMax = 0;
            rgMenuPages[0].iSlider = rgMenuPages[0].iSliderMax;
            rgMenuPages[1].iSliderMax = rgMenuPages[1].iFrameCount - 1;
            rgMenuPages[1].iSlider = rgMenuPages[1].iSliderMax;
            rgMenuPages[1].recAnimation.recPosition.fltZ += 4.0f;
            rgMenuPages[3].iSliderMax = 0;
            rgMenuPages[3].iSlider = rgMenuPages[3].iSliderMax;
            rgMenuPages[5].iSliderMax = 0;
            rgMenuPages[5].iSlider = rgMenuPages[5].iSliderMax;
            SetMenuCameraPosition(0, 0, 0);
            SetMenuCameraAngles(0, 0, 0);
            break;

        case 5:
            rgMenuPages[0].iSliderMax = 0;
            rgMenuPages[0].iSlider = rgMenuPages[0].iSliderMax;
            rgMenuPages[1].iSliderMax = rgMenuPages[1].iFrameCount - 1;
            rgMenuPages[1].iSlider = rgMenuPages[1].iSliderMax;
            rgMenuPages[1].recAnimation.recPosition.fltZ += 4.0f;
            rgMenuPages[3].iSliderMax = rgMenuPages[3].iFrameCount - 1;
            rgMenuPages[3].iSlider = rgMenuPages[3].iSliderMax;
            rgMenuPages[5].iSliderMax = 0;
            rgMenuPages[5].iSlider = rgMenuPages[5].iSliderMax;
            SetMenuCameraPosition(336, -128, 0);
            SetMenuCameraAngles(0, 0, 0);
            break;

        case 6:
            rgMenuPages[0].iSliderMax = 0;
            rgMenuPages[0].iSlider = rgMenuPages[0].iSliderMax;
            rgMenuPages[1].iSliderMax = rgMenuPages[1].iFrameCount - 1;
            rgMenuPages[1].iSlider = rgMenuPages[1].iSliderMax;
            rgMenuPages[1].recAnimation.recPosition.fltZ += 4.0f;
            rgMenuPages[3].iSliderMax = rgMenuPages[3].iFrameCount - 1;
            rgMenuPages[3].iSlider = rgMenuPages[3].iSliderMax;
            rgMenuPages[5].iSliderMax = 0;
            rgMenuPages[5].iSlider = rgMenuPages[5].iSliderMax;
            SetMenuCameraPosition(336, 176, 0);
            SetMenuCameraAngles(0, 0, 0);
            break;

        case 7:
            rgMenuPages[0].iSliderMax = 0;
            rgMenuPages[0].iSlider = rgMenuPages[0].iSliderMax;
            rgMenuPages[1].iSliderMax = rgMenuPages[1].iFrameCount - 1;
            rgMenuPages[1].iSlider = rgMenuPages[1].iSliderMax;
            rgMenuPages[1].recAnimation.recPosition.fltZ += 4.0f;
            rgMenuPages[3].iSliderMax = rgMenuPages[3].iFrameCount - 1;
            rgMenuPages[3].iSlider = rgMenuPages[3].iSliderMax;
            rgMenuPages[5].iSliderMax = rgMenuPages[5].iFrameCount - 1;
            rgMenuPages[5].iSlider = rgMenuPages[5].iSliderMax;
            rgMenuPages[5].recAnimation.recPosition.fltZ += -4.0f;
            SetMenuCameraPosition(0, 0, 0);
            SetMenuCameraAngles(0, 0, 0);
            break;
    }

    iMenuPage = iPage;
    pvMenuPage = &rgMenuPages[iMenuPage];
}

// Address: 0x000AD4E3
// Address: 0x000AD4E3
void ActivateMenuItem(MenuPageItem *pvItem)
{
    LOG_INCOMPLETE_FUNCTION()

    SaveGameRecord *pvRecord;
    char *pvCapturedScreen;
    int iSaveNumber;
    int iPage;

    switch (pvItem->iCommand)
    {
        case MENU_ITEM_COMMAND_MENU_QUIT:
            if (bMenuExitState == 0)
            {
                bMenuExitState = 2;
                SetMenuPageSlider(0, rgMenuPages[0].iSlider, rgMenuPages[0].iFrameCount, 2);
                StartMenuMovie(232, 284, -96, -152, 0, 0, 0.15f);
                StartMenuMovie(232, 284, -96, 0, 0, 0, 0.12f);
                StartMenuMovie(408, 0, 0, 152, 0, 0, 0.15f);
            }
            break;

        case MENU_ITEM_COMMAND_MENU_LEAVE:
            if (bMenuExitState == 0)
            {
                StartMenuMovie(-4, -100, 240, 0, 0, 0, 0.15f);

                if (iMainMenuMode == 1)
                {
                    bMenuExitState = 4;
                    iSavedGameSlotToLoad = 1;
                }
                else
                {
                    bMenuExitState = 1;
                }
            }
            break;

        case MENU_ITEM_COMMAND_SAVE_GAME_LIST:
            iSaveGameLastPage1F9BE4 = CountSaveGames() / 9;
            StartMenuMovie(336, 0, 0, 0, 0, 0, 0.15f);
            iMenuPage = 1;
            pvMenuPage = &rgMenuPages[iMenuPage];
            break;

        case MENU_ITEM_COMMAND_SAVE_GAME_NEW:
            iSaveGameLastOffset1F9BF0 = (AddNewSaveGame() - 1) / 9;
            StartMenuMovie(192, 284, -96, -152, 0, 0, 0.15f);
            StartMenuMovie(192, 284, -96, 0, 0, 0, 0.12f);
            StartMenuMovie(0, 0, 0, 152, 0, 0, 0.15f);
            SetMenuPageSlider(1, rgMenuPages[1].iSlider, rgMenuPages[1].iFrameCount, 4);
            iMenuPage = 2;
            pvMenuPage = &rgMenuPages[iMenuPage];
            break;

        case MENU_ITEM_COMMAND_SAVE_GAME_CONFIRM:
            StartMenuMovie(192, 284, -96, -152, 0, 0, 0.15f);
            StartMenuMovie(192, 284, -96, 0, 0, 0, 0.12f);
            StartMenuMovie(336, 0, 0, 152, 0, 0, 0.15f);
            SetMenuPageSlider(1, rgMenuPages[1].iSlider, rgMenuPages[1].iFrameCount, 4);
            iMenuPage = 3;
            pvMenuPage = &rgMenuPages[iMenuPage];
            break;

        case MENU_ITEM_COMMAND_OPTIONS:
            StartMenuMovie(192, 284, -96, -152, 0, 0, 0.15f);
            StartMenuMovie(192, 284, -96, 0, 0, 0, 0.12f);
            StartMenuMovie(0, 0, 0, 152, 0, 0, 0.15f);
            SetMenuPageSlider(1, rgMenuPages[1].iSlider, rgMenuPages[1].iFrameCount, 3);
            SetMenuPageSlider(3, rgMenuPages[3].iSlider, rgMenuPages[3].iFrameCount, 5);
            iMenuPage = 4;
            pvMenuPage = &rgMenuPages[iMenuPage];
            break;

        case MENU_ITEM_COMMAND_MENU_FADE_OUT:
            FadeToBlack(-1);
            bMenuExitState = 3;
            break;

        case MENU_ITEM_COMMAND_TITLE:
            StartMenuMovie(0, 0, 0, 0, 0, 0, 0.15f);
            iMenuPage = 0;
            pvMenuPage = &rgMenuPages[iMenuPage];
            break;

        case MENU_ITEM_COMMAND_SAVE_GAME_LIST_FIRST:
            memset(strLoadGamePrompt, 0, 0x80);

            if (CaptureMenuText(strGameDescription193908, strLoadGamePrompt, 64) != 0)
            {
                iSaveNumber = FindFreeSaveGameSlot();

                if (iSaveNumber != 0)
                {
                    SaveGame(iSaveNumber, strLoadGamePrompt);
                    iSaveGameLastOffset1F9BF0 = (LoadSaveGameRecords(0) - 1) / 9;
                    RefreshMenuPage(2);
                    DrawMenuPage(52);
                    DrawMenuPage(2);

                    pvCapturedScreen = Capture3dfxScreen();
                    Swap3dfxBuffers(0);
                    Restore3dfxScreen(pvCapturedScreen, 1);
                    iSaveGameLastPage1F9BE4 = CountSaveGames() / 9;
                    iSaveGameFirstPage1F9BF4 = 0;
                    RefreshMenuPage(iMenuPage);
                    DrawMenuPage(iMenuPage);
                }
            }
            break;

        case MENU_ITEM_COMMAND_SAVE_GAME_LIST_LAST:
            if (iSaveGameFirstOffset1F9BCC != 0)
            {
                iSaveNumber = pvItem->iSaveNumber - 1 + iSaveGameFirstOffset1F9BCC;
            }
            else
            {
                iSaveNumber = pvItem->iSaveNumber - 2;
            }

            pvRecord = FindSaveGameRecord(iSaveNumber);

            if (pvRecord != NULL)
            {
                if (CaptureMenuText(strGameDescription193919, pvRecord->strText, 64) != 0)
                {
                    SaveGame(pvRecord->iSlotNumber, pvRecord->strText);
                    iSaveGameLastOffset1F9BF0 = (LoadSaveGameRecords(0) - 1) / 9;
                    RefreshMenuPage(2);
                    DrawMenuPage(52);
                    DrawMenuPage(2);
                    iSaveGameLastPage1F9BE4 = CountSaveGames() / 9;
                    pvMenuPage->pvCurrentItem = pvMenuPage->pvItemList->pvNext->pvNext;
                    iSaveGameFirstPage1F9BF4 = 0;
                    RefreshMenuPage(iMenuPage);
                    DrawMenuPage(iMenuPage);
                }
            }
            break;

        case MENU_ITEM_COMMAND_SAVE_GAME_CANCEL:
        case MENU_ITEM_COMMAND_MOVIE_CANCEL:
            StartMenuMovie(192, 284, -96, -152, 0, 0, 0.15f);
            StartMenuMovie(192, 284, -96, 0, 0, 0, 0.12f);
            StartMenuMovie(0, 0, 0, 152, 0, 0, 0.15f);
            SetMenuPageSlider(1, rgMenuPages[1].iSlider, 0, 4);
            iMenuPage = 0;
            pvMenuPage = &rgMenuPages[iMenuPage];
            break;

        case MENU_ITEM_COMMAND_SAVE_GAME_NEW_PAGE:
            pvRecord = FindSaveGameRecord(iSaveGameNewOffset1F9BE0 + pvItem->iSaveNumber - 1);

            if (pvRecord != NULL)
            {
                iSavedGameSlot = pvRecord->iSlotNumber;

                if (pvSavedGameText1A398F == NULL)
                {
                    pvSavedGameText1A398F = (char *)AllocateMemory(0x80);
                }

                strcpy(pvSavedGameText1A398F, pvRecord->strText);
                iSavedGameSlotToLoad = pvRecord->iSlotNumber;

                if (recSaveGamePreview1A3967.pvThumbnail != NULL)
                {
                    memcpy(recSaveGamePreview1A3967.pvThumbnail, pvRecord->pvThumbnail, SAVEGAME_PREVIEW_SIZE);
                }

                iMainMenuMode = 4;
                DrawMenuPage(50);
                iMainMenuMode = 0;
                bMenuExitState = 4;
                StartMenuMovie(-4, -100, 240, 0, 0, 0, 0.15f);
            }
            break;

        case MENU_ITEM_COMMAND_MOVIE_PAGE_FIRST:
        case MENU_ITEM_COMMAND_MOVIE_PAGE_FIRST + 1:
        case MENU_ITEM_COMMAND_MOVIE_PAGE_FIRST + 2:
        case MENU_ITEM_COMMAND_MOVIE_PAGE_FIRST + 3:
        case MENU_ITEM_COMMAND_MOVIE_PAGE_LAST:
            PlayMenuMovie(0, pvItem->iCommand - MENU_ITEM_COMMAND_MOVIE_PAGE_FIRST, 0);
            break;

        case MENU_ITEM_COMMAND_PAGE_SELECT_CANCEL:
            StartMenuMovie(192, 284, -96, -152, 0, 0, 0.15f);
            StartMenuMovie(192, 284, -96, 0, 0, 0, 0.12f);
            StartMenuMovie(0, 0, 0, 152, 0, 0, 0.15f);
            SetMenuPageSlider(1, rgMenuPages[1].iSlider, 0, 5);
            SetMenuPageSlider(3, rgMenuPages[3].iSlider, 0, 3);
            iMenuPage = 0;
            pvMenuPage = &rgMenuPages[iMenuPage];
            break;

        case MENU_ITEM_COMMAND_DISPLAY_MENU:
            StartMenuMovie(336, -128, 0, 0, 0, 0, 0.15f);
            iMenuPage = 5;
            pvMenuPage = &rgMenuPages[iMenuPage];
            break;

        case MENU_ITEM_COMMAND_SOUND_MENU:
            StartMenuMovie(336, 176, 0, 0, 0, 0, 0.15f);
            iMenuPage = 6;
            pvMenuPage = &rgMenuPages[iMenuPage];
            break;

        case MENU_ITEM_COMMAND_CONTROLS_MENU:
            StartMenuMovie(192, 284, -96, -152, 0, 0, 0.15f);
            StartMenuMovie(192, 284, -96, 0, 0, 0, 0.12f);
            StartMenuMovie(0, 0, 0, 152, 0, 0, 0.15f);
            SetMenuPageSlider(5, rgMenuPages[5].iSlider, rgMenuPages[5].iFrameCount, 4);
            iMenuPage = 7;
            pvMenuPage = &rgMenuPages[iMenuPage];
            break;

        case MENU_ITEM_COMMAND_DISPLAY_MENU_CANCEL:
        case MENU_ITEM_COMMAND_SOUND_MENU_CANCEL:
            StartMenuMovie(0, 0, 0, 0, 0, 0, 0.15f);
            iMenuPage = 4;
            pvMenuPage = &rgMenuPages[iMenuPage];
            break;

        case MENU_ITEM_COMMAND_SCREEN_RESOLUTION:
            switch (iMenuScreenResolution1F9C08)
            {
                case 0:
                    iMenuScreenResolution1F9C08 = 2;
                    break;

                case 1:
                    iMenuScreenResolution1F9C08 = 0;
                    break;

                case 2:
                    iMenuScreenResolution1F9C08 = 1;
                    break;
            }

            if (wMenuHiRes1F9C12 == 0)
            {
                SwitchScreenMode(iMenuScreenResolution1F9C08);
            }

            sprintf(strLoadGamePrompt, "%d", iMenuScreenResolution1F9C08);
            WriteIniFileValue("SYSTEM.INI", "SCREEN", "RESOLUTION", strLoadGamePrompt);

            for (iPage = 0; iPage < MENU_PAGE_COUNT; iPage++)
            {
                DrawMenuPage(iPage);
            }
            break;

        case MENU_ITEM_COMMAND_DIALOG_PRINT_TEXT:
            pvItem->iSliderValue ^= 1;
            dwDialogFlags = (dwDialogFlags & 0xFFFF) | ((uint32_t)(uint16_t)pvItem->iSliderValue << 16);
            sprintf(strLoadGamePrompt, "%d", (int)dwDialogFlags >> 16);
            WriteIniFileValue("SYSTEM.INI", "DIALOG", "DIALOG_PRINT_TEXT", strLoadGamePrompt);
            DrawMenuPage(iMenuPage);
            break;

        case MENU_ITEM_COMMAND_SMACKER_INTERLACE:
            pvItem->iSliderValue ^= 1;
            wSmackerInterlace1A6DF2 = (int16_t)pvItem->iSliderValue;
            sprintf(strLoadGamePrompt, "%d", (int)wSmackerInterlace1A6DF2);
            WriteIniFileValue("SYSTEM.INI", "SCREEN", "SMK_interlace", strLoadGamePrompt);
            DrawMenuPage(iMenuPage);
            break;

        case MENU_ITEM_COMMAND_DIALOG_USE_SPEECH:
            pvItem->iSliderValue ^= 1;
            dwDialogFlags = (dwDialogFlags & 0xFFFF0000) | (uint32_t)(uint16_t)pvItem->iSliderValue;
            sprintf(strLoadGamePrompt, "%d", (int)(int16_t)dwDialogFlags);
            WriteIniFileValue("SYSTEM.INI", "DIALOG", "DIALOG_USE_SPEECH", strLoadGamePrompt);
            DrawMenuPage(iMenuPage);
            break;

        case MENU_ITEM_COMMAND_CONTROLS_MENU_CANCEL:
            StartMenuMovie(192, 284, -96, -152, 0, 0, 0.15f);
            StartMenuMovie(192, 284, -96, 0, 0, 0, 0.12f);
            StartMenuMovie(0, 0, 0, 152, 0, 0, 0.15f);
            SetMenuPageSlider(5, rgMenuPages[5].iSlider, 0, 4);
            iMenuPage = 4;
            pvMenuPage = &rgMenuPages[iMenuPage];
            break;

        case MENU_ITEM_COMMAND_KEY_CAPTURE_FIRST:
        case MENU_ITEM_COMMAND_KEY_CAPTURE_FIRST + 1:
        case MENU_ITEM_COMMAND_KEY_CAPTURE_FIRST + 2:
        case MENU_ITEM_COMMAND_KEY_CAPTURE_FIRST + 3:
        case MENU_ITEM_COMMAND_KEY_CAPTURE_FIRST + 4:
        case MENU_ITEM_COMMAND_KEY_CAPTURE_FIRST + 5:
        case MENU_ITEM_COMMAND_KEY_CAPTURE_FIRST + 6:
        case MENU_ITEM_COMMAND_KEY_CAPTURE_FIRST + 7:
        case MENU_ITEM_COMMAND_KEY_CAPTURE_FIRST + 8:
        case MENU_ITEM_COMMAND_KEY_CAPTURE_FIRST + 9:
        case MENU_ITEM_COMMAND_KEY_CAPTURE_FIRST + 10:
        case MENU_ITEM_COMMAND_KEY_CAPTURE_FIRST + 11:
        case MENU_ITEM_COMMAND_KEY_CAPTURE_FIRST + 12:
        case MENU_ITEM_COMMAND_KEY_CAPTURE_FIRST + 13:
        case MENU_ITEM_COMMAND_KEY_CAPTURE_LAST:
            short *pwKeyStateWord = (short *)&recKeyboardData2055C0;
            recKeyboardData2055C0.rgKeyState[rgControlKeys1A20D2[CONTROL_COMMAND_KEY_D].bPrimaryKey] = 0;
            pwKeyStateWord[rgControlKeys1A20D2[CONTROL_COMMAND_KEY_D].bSecondaryKey] = 0;
            iMenuKeyCode = ReadMenuKey();
            break;

        default:
            break;
    }
}

// Address: 0x000AF773
// Address: 0x000AF773
void RefreshMenuPage(int iPage)
{
    LOG_INCOMPLETE_FUNCTION()

    MenuPageItem *pvItemList;
    MenuPageItem *pvItem;
    SaveGameRecord *pvSaveGameRecord;
    unsigned int iCommand;
    unsigned int iVolumeCommand;
    int iFirstPage;
    int iSaveNumber;
    int iItemCount;

    iItemCount = 0;

    if (iPage > 0)
    {
        if (iPage == 1)
        {
            iFirstPage = iSaveGameFirstPage1F9BF4;
            if (iFirstPage <= 0)
            {
                iSaveGameFirstOffset1F9BCC = 0;
            }
            else if (iFirstPage == 1)
            {
                iSaveGameFirstOffset1F9BCC = MENU_PAGE_SAVE_GAME_COUNT * iSaveGameFirstPage1F9BF4 - 1;
            }
            else
            {
                iSaveGameFirstOffset1F9BCC = MENU_PAGE_SAVE_GAME_COUNT * (iSaveGameFirstPage1F9BF4 - 1) + MENU_PAGE_SAVE_GAME_COUNT - 1;
            }

            iSaveNumber = iSaveGameFirstOffset1F9BCC;
        }
        else if (iPage == 2)
        {
            iSaveGameNewOffset1F9BE0 = MENU_PAGE_SAVE_GAME_COUNT * iSaveGameNewPage1F9BE8;

            iSaveNumber = iSaveGameNewOffset1F9BE0;
        }
    }

    pvItemList = rgMenuPages[iPage].pvItemList;
    while (pvItemList != NULL)
    {
        switch (iPage)
        {
            case 0:
                if (iPlayerFlag1A38B1 != 0)
                {
                    DisableMenuPageItem(0, 0);
                    DisableMenuPageItem(0, 5);
                }

                if (iMainMenuMode == 2)
                {
                    DisableMenuPageItem(0, 5);
                }

                if (iMainMenuMode == 1)
                {
                    DisableMenuPageItem(0, 0);
                }
                break;

            case 1:
                goto saved_game_item;

            case 2:
                if (iItemCount == 0)
                {
                    pvItem = rgMenuPages[iPage].pvItemList;
                    while (pvItem != NULL)
                    {
                        if (pvItem->iCommand == MENU_ITEM_COMMAND_SAVE_GAME_CANCEL && iSaveGameNewPage1F9BE8 == 0)
                        {
                            rgMenuPages[iPage].pvCurrentItem = pvItem;
                            break;
                        }

                        if ((pvItem->bFlags & 0x40) != 0)
                        {
                            break;
                        }

                        pvItem = pvItem->pvNext;
                    }
                }

            saved_game_item:
                iCommand = pvItemList->iCommand;
                if (iCommand < MENU_ITEM_COMMAND_SAVE_GAME_LIST_LAST)
                {
                    if (iCommand != MENU_ITEM_COMMAND_SAVE_GAME_LIST_FIRST)
                    {
                        goto clamp_slider_value;
                    }

                    if (iSaveGameFirstPage1F9BF4 == 0)
                    {
                        strcpy(pvItemList->strText, "<NEW SAVE GAME>");
                        goto clamp_slider_value;
                    }
                }
                else if (iCommand > MENU_ITEM_COMMAND_SAVE_GAME_LIST_LAST && iCommand != MENU_ITEM_COMMAND_SAVE_GAME_NEW_PAGE)
                {
                    goto clamp_slider_value;
                }

                if (iSaveNumber >= iSaveGameCount)
                {
                    *pvItemList->strText = '\0';
                    pvItemList->bFlags |= 8;
                }
                else
                {
                    pvSaveGameRecord = FindSaveGameRecord(iSaveNumber);
                    if (pvSaveGameRecord != NULL)
                    {
                        strncpy(pvItemList->strText, pvSaveGameRecord->strText, MENU_SAVE_GAME_TEXT_SIZE);
                    }

                    pvItemList->bFlags &= ~8;

                    if (pvItemList->iCommand == MENU_ITEM_COMMAND_SAVE_GAME_NEW_PAGE && rgMenuPages[iPage].pvCurrentItem->iCommand == MENU_ITEM_COMMAND_SAVE_GAME_CANCEL)
                    {
                        rgMenuPages[iPage].pvCurrentItem = pvItemList;
                    }
                }

                ++iSaveNumber;
                break;

            case 3:
                if (pvItemList->iCommand >= MENU_ITEM_COMMAND_MOVIE_FIRST
                    && pvItemList->iCommand <= MENU_ITEM_COMMAND_MOVIE_LAST
                    && (rgMenuMovie1F9D85[pvItemList->iCommand - MENU_ITEM_COMMAND_MOVIE_PAGE_FIRST].bFlags & 1) == 0)
                {
                    *pvItemList->strText = '\0';
                    pvItemList->bFlags &= ~1;
                }
                break;

            case 5:
                switch (pvItemList->iCommand)
                {
                    case MENU_ITEM_COMMAND_SCREEN_SCALE:
                        pvItemList->iSliderValue = (int)(((double)(ReadIniFileInt("SYSTEM.INI", "xngine", "screen_scale") - MENU_SCREEN_SCALE_MIN) / MENU_SCREEN_SCALE_STEP) + MENU_SCREEN_SCALE_ROUNDING);
                        iMenuScreenScale1F9C04 = (int)(pvItemList->iSliderValue * MENU_SCREEN_SCALE_STEP + MENU_SCREEN_SCALE_BASE);
                        break;

                    case MENU_ITEM_COMMAND_SCREEN_RESOLUTION:
                        iMenuScreenResolution1F9C08 = ReadIniFileInt("SYSTEM.INI", "screen", "resolution");
                        break;

                    case MENU_ITEM_COMMAND_PALETTE_STRENGTH:
                        pvItemList->iSliderValue = ReadIniFileInt("SYSTEM.INI", "screen", "palette_red") / 2;
                        break;

                    case MENU_ITEM_COMMAND_DIALOG_PRINT_TEXT:
                        pvItemList->iSliderValue = ReadIniFileInt("SYSTEM.INI", "dialog", "dialog_print_text");
                        break;

                    case MENU_ITEM_COMMAND_SMACKER_INTERLACE:
                        pvItemList->iSliderValue = wSmackerInterlace1A6DF2;
                        break;

                    default:
                        pvItemList->iSliderValue = pvItemList->iSliderMin;
                        break;
                }
                break;

            case 6:
                iVolumeCommand = pvItemList->iCommand;
                if (iVolumeCommand < MENU_ITEM_COMMAND_REDBOOK_VOLUME)
                {
                    if (iVolumeCommand == MENU_ITEM_COMMAND_SYSTEM_VOLUME)
                    {
                        pvItemList->iSliderValue = (int)((double)iSystemVolume / MENU_SYSTEM_VOLUME_STEP);
                    }
                    else
                    {
                        pvItemList->iSliderValue = pvItemList->iSliderMin;
                    }
                }
                else if (iVolumeCommand == MENU_ITEM_COMMAND_REDBOOK_VOLUME)
                {
                    iMenuRedbookVolume1F9BC4 = ReadIniFileInt("SYSTEM.INI", "system", "redbook_volume");
                    pvItemList->iSliderValue = (int)((double)iMenuRedbookVolume1F9BC4 / MENU_REDBOOK_VOLUME_STEP);
                }
                else if (iVolumeCommand == MENU_ITEM_COMMAND_DIALOG_USE_SPEECH)
                {
                    pvItemList->iSliderValue = ReadIniFileInt("SYSTEM.INI", "dialog", "dialog_use_speech");
                }
                else
                {
                    pvItemList->iSliderValue = pvItemList->iSliderMin;
                }
                break;

            default:
                pvItemList->iSliderValue = pvItemList->iSliderMin;
                break;
        }

    clamp_slider_value:
        if (pvItemList->iSliderValue < pvItemList->iSliderMin)
        {
            pvItemList->iSliderValue = pvItemList->iSliderMin;
        }
        else if (pvItemList->iSliderValue > pvItemList->iSliderMax)
        {
            pvItemList->iSliderValue = pvItemList->iSliderMax;
        }

        ++iItemCount;

        if ((pvItemList->bFlags & 0x40) != 0)
        {
            break;
        }

        pvItemList = pvItemList->pvNext;
    }
}

// Address: 0x000B6EC9
void FreeCreditsLines()
{
    LOG_INCOMPLETE_FUNCTION()

    if (pvCreditsText1FFEB8 != NULL)
    {
        FreeMemory(pvCreditsText1FFEB8);
        pvCreditsText1FFEB8 = NULL;
    }
}

// Address: 0x000B6EFB
int OpenCreditsLines()
{
    LOG_INCOMPLETE_FUNCTION()

    int iResult;
    int iFileLength;
    int iScan;
    int iPosition;
    int iFileHandle;
    char chAlignmentLetter;

    FreeCreditsLines();

    if (FileExists("CREDITS.TXT") == FALSE)
    {
        iResult = FALSE;
        goto Exit;
    }

    iFileHandle = _open("CREDITS.TXT", O_RDONLY, 0);

    if (iFileHandle == -1)
    {
        iResult = FALSE;
        goto Exit;
    }

    iFileLength = _filelength(iFileHandle);
    pvCreditsText1FFEB8 = AllocateMemory(iFileLength);

    if (pvCreditsText1FFEB8 == NULL)
    {
        _close(iFileHandle);
        iResult = FALSE;
        goto Exit;
    }

    iFileLength = _read(iFileHandle, pvCreditsText1FFEB8, iFileLength);

    if (iFileLength == -1)
    {
        FreeMemory(pvCreditsText1FFEB8);
        _close(iFileHandle);
        iResult = FALSE;
        goto Exit;
    }

    pvCreditsText1FFEB8[iFileLength] = '\0';
    _close(iFileHandle);
    memset(rgCreditsLines1FA8C8, 0, sizeof(rgCreditsLines1FA8C8));
    iCreditsLineCount1FFEBC = 0;
    iPosition = 0;

    while (1)
    {
        if (pvCreditsText1FFEB8[iPosition] != '\n')
        {
            if (pvCreditsText1FFEB8[iPosition] == '-')
            {
                rgCreditsLines1FA8C8[iCreditsLineCount1FFEBC].bNoLineFeed = TRUE;
                ++iPosition;
            }

            for (iScan = iPosition; iScan < iPosition + CREDITS_LINE_FIELD_SCAN_LENGTH; ++iScan)
            {
                if (pvCreditsText1FFEB8[iScan] == ',')
                {
                    pvCreditsText1FFEB8[iScan] = '\0';
                }
            }

            rgCreditsLines1FA8C8[iCreditsLineCount1FFEBC].iX = atoi(&pvCreditsText1FFEB8[iPosition]);
            iPosition += (int)strlen(&pvCreditsText1FFEB8[iPosition]) + 1;
            chAlignmentLetter = pvCreditsText1FFEB8[iPosition];

            switch (chAlignmentLetter)
            {
                case 'L':
                case 'l':
                    rgCreditsLines1FA8C8[iCreditsLineCount1FFEBC].bAlignment = CREDITS_ALIGNMENT_LEFT;
                    break;
                case 'C':
                case 'c':
                    rgCreditsLines1FA8C8[iCreditsLineCount1FFEBC].bAlignment = CREDITS_ALIGNMENT_CENTER;
                    break;
                case 'R':
                case 'r':
                    rgCreditsLines1FA8C8[iCreditsLineCount1FFEBC].bAlignment = CREDITS_ALIGNMENT_RIGHT;
                    break;
            }

            iPosition += (int)strlen(&pvCreditsText1FFEB8[iPosition]) + 1;
            rgCreditsLines1FA8C8[iCreditsLineCount1FFEBC].bFontIndex = (char)atoi(&pvCreditsText1FFEB8[iPosition]);
            iPosition += (int)strlen(&pvCreditsText1FFEB8[iPosition]) + 1;
            rgCreditsLines1FA8C8[iCreditsLineCount1FFEBC].strText = &pvCreditsText1FFEB8[iPosition];
        }

        while (pvCreditsText1FFEB8[iPosition] != '\n' && iPosition < iFileLength)
        {
            ++iPosition;
        }

        if (iPosition < iFileLength && pvCreditsText1FFEB8[iPosition] == '\n')
        {
            pvCreditsText1FFEB8[iPosition] = '\0';
            ++iCreditsLineCount1FFEBC;

            if (iCreditsLineCount1FFEBC >= CREDITS_LINE_COUNT)
            {
                break;
            }

            rgCreditsLines1FA8C8[iCreditsLineCount1FFEBC].bFontIndex = rgCreditsLines1FA8C8[iCreditsLineCount1FFEBC - 1].bFontIndex;
            ++iPosition;
        }

        if (iPosition >= iFileLength)
        {
            break;
        }
    }

    ++iCreditsLineCount1FFEBC;
    iResult = TRUE;

Exit:
    return iResult;
}

// Address: 0x000B71E9
int ShowMenuIntro()
{
    LOG_INCOMPLETE_FUNCTION()

    int iResult;
    int16_t bOpenedFonts;
    int iUnusedCreditsBlockHeight;
    int iFirstLineIndex;
    int iScrollOffset;
    int iCenterX;
    int iLineIndex;
    int iY;
    char chAlignment;
    int iBottomMaskBarY;
    float fY1;
    float fX1;
    float fY0;
    FontBlock **ppMenuFontTable;

    ppMenuFontTable = (FontBlock **)&pvRedSelFont;

    bOpenedFonts = FALSE;

    if (iScreenResolution != 1 && ReadIniFileInt("MENU.INI", "GENERAL", "hi_res_menu") != 0)
    {
        iScreenResolutionB = iScreenResolution;
        SwitchScreenMode(1);
    }

    PushTextState(pvRedSelFont, 1, 0, strTextBuffer200CB8);
    SetTextShadowOffset(MENU_TEXT_SHADOW_OFFSET, MENU_TEXT_SHADOW_OFFSET);
    iSystemDisableText = 0;
    iResult = OpenCreditsLines();

    if (iResult == FALSE)
    {
        return iResult;
    }

    RtxRefreshChain();
    ClearDialogLines();
    StopAllSoundHandles();
    PlayRedbookTrack(CREDITS_INTRO_REDBOOK_TRACK);
    SetRedbookVolume(ReadIniFileInt("SYSTEM.INI", "system", "redbook_volume"));

    if (pvTextFont1A2DE5 == NULL)
    {
        bOpenedFonts = TRUE;
        OpenTextFonts();
    }

    iCenterX = 320;
    iScrollOffset = pvTextFont2006A4->wLineHeight;
    iFirstLineIndex = -recScreenGeometry2006DC.iWidth / pvTextFont2006A4->wLineHeight + 1;
    iUnusedCreditsBlockHeight = recScreenGeometry2006DC.iHeight * pvTextFont2006A4->wLineHeight;

    while (1)
    {
        Sleep(CREDITS_SCROLL_FRAME_DELAY_MILLISECONDS);
        ReadMovementKeys();
        ReadModifierKeys();
        i3dfxClearColor1A7DD4 = 0;
        Clear3dfxScreen();
        iY = iScrollOffset;

        for (iLineIndex = iFirstLineIndex; iY < recScreenGeometry2006DC.iWidth; ++iLineIndex)
        {
            if (iLineIndex < 0 || iLineIndex >= iCreditsLineCount1FFEBC)
            {
                iY += pvRedSelFont->wLineHeight;
            }
            else
            {
                if (rgCreditsLines1FA8C8[iLineIndex].bFontIndex == CREDITS_SELECTED_FONT_INDEX)
                {
                    PushText(pvSelTextFont1A2DED, 1, 0, strTextBuffer200CB8);
                }
                else
                {
                    PushText(ppMenuFontTable[rgCreditsLines1FA8C8[iLineIndex].bFontIndex], 1, 0, strTextBuffer200CB8);
                }

                if (rgCreditsLines1FA8C8[iLineIndex].strText != NULL)
                {
                    chAlignment = rgCreditsLines1FA8C8[iLineIndex].bAlignment;

                    switch (chAlignment)
                    {
                        case CREDITS_ALIGNMENT_CENTER:
                            PrintCenteredText(rgCreditsLines1FA8C8[iLineIndex].iX, iY, 0, rgCreditsLines1FA8C8[iLineIndex].strText);
                            break;
                        case CREDITS_ALIGNMENT_RIGHT:
                            PrintTextRight(rgCreditsLines1FA8C8[iLineIndex].iX, iY, rgCreditsLines1FA8C8[iLineIndex].strText);
                            break;
                        case CREDITS_ALIGNMENT_LEFT:
                            PrintText(rgCreditsLines1FA8C8[iLineIndex].iX, iY, rgCreditsLines1FA8C8[iLineIndex].strText);
                            break;
                    }
                }

                if (rgCreditsLines1FA8C8[iLineIndex + 1].bNoLineFeed == FALSE)
                {
                    iY += pvTextFont2006A4->wLineHeight;
                }
            }
        }

        SetAdditiveDrawState();
        Set3dfxColor(CREDITS_SCROLL_MASK_COLOR, CREDITS_SCROLL_MASK_COLOR, CREDITS_SCROLL_MASK_COLOR);
        fY1 = (float)pvTextFont2006A4->wLineHeight;
        fX1 = (float)recScreenGeometry2006DC.iHeight;
        DrawColorQuad(0.0f, 0.0f, fX1, fY1, CREDITS_SCROLL_MASK_DEPTH);
        fY1 = (float)recScreenGeometry2006DC.iWidth;
        fX1 = (float)recScreenGeometry2006DC.iHeight;
        iBottomMaskBarY = recScreenGeometry2006DC.iWidth - pvTextFont2006A4->wLineHeight;
        fY0 = (float)iBottomMaskBarY;
        DrawColorQuad(0.0f, fY0, fX1, fY1, CREDITS_SCROLL_MASK_DEPTH);
        SetOpaqueDrawState();

        --iScrollOffset;

        if (iScrollOffset >= 0)
        {
            goto RefreshFrame;
        }

        if (iFirstLineIndex < 0)
        {
            PushText(pvRedSelFont, 1, 0, strTextBuffer200CB8);
        }
        else if (rgCreditsLines1FA8C8[iFirstLineIndex].bFontIndex == CREDITS_SELECTED_FONT_INDEX)
        {
            PushText(pvSelTextFont1A2DED, 1, 0, strTextBuffer200CB8);
        }
        else
        {
            PushText(ppMenuFontTable[rgCreditsLines1FA8C8[iFirstLineIndex].bFontIndex], 1, 0, strTextBuffer200CB8);
        }

        iScrollOffset += pvTextFont2006A4->wLineHeight;
        ++iFirstLineIndex;

        if (iFirstLineIndex >= 0 && rgCreditsLines1FA8C8[iFirstLineIndex].bNoLineFeed != FALSE)
        {
            ++iFirstLineIndex;

            if (rgCreditsLines1FA8C8[iFirstLineIndex].bNoLineFeed != FALSE)
            {
                ++iFirstLineIndex;
            }
        }
        else if (iFirstLineIndex > iCreditsLineCount1FFEBC)
        {
            goto IntroDone;
        }

    RefreshFrame:
        RefreshVideo(1);

        if (recKeyboardData2055C0.rgKeyState[MENU_KEY_SCAN_ESCAPE] != FALSE)
        {
            break;
        }
    }

    while (recKeyboardData2055C0.rgKeyState[MENU_KEY_SCAN_ESCAPE] != FALSE)
    {
#if defined(PORTED)
            Keyboard_Pump();
            delay(1);
#endif
        ;
    }

IntroDone:
    if (bOpenedFonts != FALSE)
    {
        CloseTextFonts();
    }

    FreeCreditsLines();
    PopTextState();

    return StopSound();
}

// Address: 0x000AFF9C
void AdvanceMenuMovie()
{
    LOG_INCOMPLETE_FUNCTION()

    MenuPageRecord *precPage;
    int iPage;

    bMenuMovieActive1F9D84 &= ~1u;

    if ((*(int *)&rgMenuMovieSlot1F9C44[0].fltStep & 0x7FFFFFFF) != 0)
    {
        recMenuCamera1F9C14.recPosition.iX = (int)((rgMenuMovieSlot1F9C44[0].recPosition.iX - recMenuCamera1F9C14.iXWork) * rgMenuMovieSlot1F9C44[0].fltFactor + recMenuCamera1F9C14.iXWork);
        recMenuCamera1F9C14.recPosition.iY = (int)((rgMenuMovieSlot1F9C44[0].recPosition.iY - recMenuCamera1F9C14.iYWork) * rgMenuMovieSlot1F9C44[0].fltFactor + recMenuCamera1F9C14.iYWork);
        recMenuCamera1F9C14.recPosition.iZ = (int)((rgMenuMovieSlot1F9C44[0].recPosition.iZ - recMenuCamera1F9C14.iZWork) * rgMenuMovieSlot1F9C44[0].fltFactor + recMenuCamera1F9C14.iZWork);
        recMenuCamera1F9C14.recAngle.iX = (int)(rgMenuMovieSlot1F9C44[0].recAngle.iX * rgMenuMovieSlot1F9C44[0].fltFactor + recMenuCamera1F9C14.iAngleXWork);
        recMenuCamera1F9C14.recAngle.iY = (int)(rgMenuMovieSlot1F9C44[0].recAngle.iY * rgMenuMovieSlot1F9C44[0].fltFactor + recMenuCamera1F9C14.iAngleYWork);
        recMenuCamera1F9C14.recAngle.iZ = (int)(rgMenuMovieSlot1F9C44[0].recAngle.iZ * rgMenuMovieSlot1F9C44[0].fltFactor + recMenuCamera1F9C14.iAngleZWork);
        rgMenuMovieSlot1F9C44[0].fltFactor = rgMenuMovieSlot1F9C44[0].fltStep + rgMenuMovieSlot1F9C44[0].fltFactor;
        MaskMenuCameraAngles();

        if (rgMenuMovieSlot1F9C44[0].fltFactor > 1.0f)
        {
            recMenuCamera1F9C14.iXWork = rgMenuMovieSlot1F9C44[0].recPosition.iX;
            recMenuCamera1F9C14.iYWork = rgMenuMovieSlot1F9C44[0].recPosition.iY;
            recMenuCamera1F9C14.iZWork = rgMenuMovieSlot1F9C44[0].recPosition.iZ;
            recMenuCamera1F9C14.recPosition.iX = recMenuCamera1F9C14.iXWork;
            recMenuCamera1F9C14.recPosition.iY = recMenuCamera1F9C14.iYWork;
            recMenuCamera1F9C14.recPosition.iZ = recMenuCamera1F9C14.iZWork;
            recMenuCamera1F9C14.iAngleXWork += rgMenuMovieSlot1F9C44[0].recAngle.iX;
            recMenuCamera1F9C14.recAngle.iX = recMenuCamera1F9C14.iAngleXWork;
            recMenuCamera1F9C14.iAngleYWork += rgMenuMovieSlot1F9C44[0].recAngle.iY;
            recMenuCamera1F9C14.recAngle.iY = recMenuCamera1F9C14.iAngleYWork;
            recMenuCamera1F9C14.iAngleZWork += rgMenuMovieSlot1F9C44[0].recAngle.iZ;
            recMenuCamera1F9C14.recAngle.iZ = recMenuCamera1F9C14.iAngleZWork;
            MaskMenuCameraAngles();
#if defined(PORTED)
            memmove(&rgMenuMovieSlot1F9C44[0], &rgMenuMovieSlot1F9C44[1], sizeof(MenuMovieSlot) * (MENU_MOVIE_SLOT_COUNT - 1));
#else
            memcpy(&rgMenuMovieSlot1F9C44[0], &rgMenuMovieSlot1F9C44[1], sizeof(MenuMovieSlot) * (MENU_MOVIE_SLOT_COUNT - 1));
#endif
            memset(&rgMenuMovieSlot1F9C44[MENU_MOVIE_SLOT_COUNT - 1], 0, sizeof(MenuMovieSlot));
        }

        bMenuMovieActive1F9D84 |= 1u;
    }

    for (iPage = 0; iPage < MENU_PAGE_COUNT; iPage++)
    {
        precPage = &rgMenuPages[iPage];

        if (precPage->iFrameCount != 0 && precPage->iSlider != precPage->iSliderMax)
        {
            if (precPage->iSliderDelay != 0)
            {
                if (--precPage->iSliderDelay == 0)
                {
                    precPage->iSlider = precPage->iSliderMin;

                    if (iPage < 3)
                    {
                        if (iPage == 1)
                        {
                            flatsound(0, MENU_SOUND_EFFECT_PAGE1_RESTART, 0, 0);
                        }
                    }
                    else if (iPage == 3)
                    {
                        flatsound(0, MENU_SOUND_EFFECT_PAGE3_RESTART, 0, 0);
                    }
                    else if (iPage == 5)
                    {
                        flatsound(0, MENU_SOUND_EFFECT_PAGE5_RESTART, 0, 0);
                    }
                }
            }
            else if (precPage->iSlider >= precPage->iSliderMax)
            {
                precPage->iSlider--;

                if (precPage->iSlider == 4 && iPage != 0)
                {
                    if (iPage == 1)
                    {
                        precPage->recAnimation.recPosition.fltZ += -4.0f;
                    }
                    else if (iPage == 5)
                    {
                        precPage->recAnimation.recPosition.fltZ += 4.0f;
                    }
                }

                if (iPage == 0 && precPage->iSlider == 0)
                {
                    flatsound(0, MENU_SOUND_EFFECT_TITLE_REWOUND, 0, 0);
                }
            }
            else
            {
                precPage->iSlider++;

                if (precPage->iSlider == 4 && iPage != 0)
                {
                    if (iPage == 1)
                    {
                        precPage->recAnimation.recPosition.fltZ += 4.0f;
                    }
                    else if (iPage == 5)
                    {
                        precPage->recAnimation.recPosition.fltZ += -4.0f;
                    }
                }

                if (iPage == 0 && precPage->iSlider == 7)
                {
                    flatsound(0, MENU_SOUND_EFFECT_TITLE_ADVANCED, 0, 0);
                }
            }

            bMenuMovieActive1F9D84 |= 1u;
        }
    }
}

// Address: 0x0009BA9F
int GetDialogLineInUseFlag(int iLineIndex)
{
    LOG_INCOMPLETE_FUNCTION()

    if (iLineIndex == -1)
    {
        return FALSE;
    }

    return pvDialogLines[iLineIndex].bInUse;
}

// Address: 0x0009BAE6
// Address: 0x0009BAE6
void ClearDialogLinesBySoundHandle(RtxEntry *pvRtxEntry)
{
    LOG_INCOMPLETE_FUNCTION()

    int iLine;

    for (iLine = 1; iLine < iDialogMaxLines; iLine++)
    {
        if (pvDialogLines[iLine].wSoundHandle == pvRtxEntry->wSoundHandle && pvDialogLines[iLine].bInUse == 1)
        {
            ClearDialogLine(iLine);
        }
    }
}

// Address: 0x0009C270
// Address: 0x0009C270
int GetDialogLineSpokenByObjectFlag(ObjectRecord *pvSpeaker)
{
    LOG_INCOMPLETE_FUNCTION()

    int iLine;

    for (iLine = 1; iLine < iDialogMaxLines; iLine++)
    {
        if (pvDialogLines[iLine].bInUse != 0 && pvDialogLines[iLine].pvSpeaker == pvSpeaker)
        {
            return TRUE;
        }
    }

    return FALSE;
}

// Address: 0x0009C2EC
void ClearDialogLine(int iLine)
{
    LOG_INCOMPLETE_FUNCTION()

    if (iLine != -1 && iLine < iDialogMaxLines)
    {
        pvDialogLines[iLine].bInUse = 0;
        pvDialogLines[iLine].wSoundHandle = -1;
        memset(pvDialogLines[iLine].rgstrText, 0, DIALOG_LINE_TEXT_SIZE);
    }
}

// Address: 0x0009B925
// Address: 0x0009B925
char *ReadNextWordOfText(char **pstrText, char *strWord)
{
    LOG_INCOMPLETE_FUNCTION()

    char *pstrCursor;
    char *pstrWord;

    pstrCursor = *pstrText;
    pstrWord = strWord;

    if (**pstrText == ' ')
    {
        *pstrWord = *pstrCursor;
        pstrCursor++;
        pstrWord++;
    }

    while (*pstrCursor != '\0' && *pstrCursor != ' ')
    {
        *pstrWord = *pstrCursor;
        pstrCursor++;
        pstrWord++;
    }

    *pstrText = pstrCursor;

    return pstrCursor;
}

// Address: 0x0009B992
// Address: 0x0009B992
char *LayoutDialogLineText(char *strLineText, char *strSourceText, int *piTextHeight, int *piTextWidth, int iMaxWidth)
{
    LOG_INCOMPLETE_FUNCTION()

    char strWord[50];
    char *pstrCursor;
    int iLineWidth;
    int iLineBreakCount;
    int iMaxLineWidth;
    int iWordWidth;
    int iWordHeight;

    iLineWidth = 0;
    iLineBreakCount = 0;
    iMaxLineWidth = 0;
    pstrCursor = strSourceText;

    while (*pstrCursor != '\0')
    {
        memset(strWord, 0, sizeof(strWord));
        ReadNextWordOfText(&pstrCursor, strWord);
        MeasureTextSize(strWord, &iWordWidth, &iWordHeight);

        if (iLineWidth + iWordWidth >= iMaxWidth)
        {
            strcat(strLineText, "\n");
            if (strWord[0] == ' ')
            {
                strcat(strLineText, strWord + 1);
            }
            else
            {
                strcat(strLineText, strWord);
            }
            iLineWidth = iWordWidth;
            iLineBreakCount++;
        }
        else
        {
            strcat(strLineText, strWord);
            iLineWidth += iWordWidth;
            if (iLineWidth > iMaxLineWidth)
            {
                iMaxLineWidth = iLineWidth;
            }
        }
    }

    if (iLineBreakCount == 0)
    {
        iLineBreakCount = 1;
    }

    *piTextHeight = (iLineBreakCount + 1) * iWordHeight;
    *piTextWidth = iMaxLineWidth;

    return strcat(strLineText, "");
}

// Address: 0x0009BBE5
// Address: 0x0009BBE5
int OpenDialogLineForSpeaker(ObjectRecord *pvSpeaker, RtxEntry *pvTextEntry)
{
    LOG_INCOMPLETE_FUNCTION()

    int iWidth;
    int iLine;

    for (iLine = 1; iLine < iDialogMaxLines; iLine++)
    {
        if (pvDialogLines[iLine].bInUse == 0)
        {
            memset(pvDialogLines[iLine].rgstrText, 0, DIALOG_LINE_TEXT_SIZE);
            PushTextState(pvDialogFont, iTextColorIndex1A5B3C, 0, strTextBuffer200CB8);
            LayoutDialogLineText(pvDialogLines[iLine].rgstrText, pvTextEntry->strText,
                                                    &pvDialogLines[iLine].iTextHeight, &pvDialogLines[iLine].iTextWidth,
                                                    iDialogMaxTextWidth);
            PopTextState();
            pvDialogLines[iLine].pvSpeaker = pvSpeaker;
            pvDialogLines[iLine].bInUse = 1;
            pvDialogLines[iLine].wSoundHandle = pvTextEntry->wSoundHandle;

            if (pvTextEntry->wSoundHandle == -1)
            {
                iWidth = 15 * (int)strlen(pvTextEntry->strText);
            }
            else
            {
                iWidth = pvTextEntry->pvSoundEffect->LengthMs;
            }

            pvDialogLines[iLine].iWidth = iWidth;

            break;
        }
    }

    if (iLine < iDialogMaxLines)
    {
        return iLine;
    }

    return -1;
}

// Address: 0x0009BD70
// Address: 0x0009BD70
void OpenDialogLineForPlayer(ObjectRecord *pvUnusedObject, RtxEntry *pvTextEntry)
{
    LOG_INCOMPLETE_FUNCTION()

    memset(pvDialogLines[0].rgstrText, 0, DIALOG_LINE_TEXT_SIZE);
    pvDialogLines[0].pvSpeaker = pvPlayerObject;
    pvDialogLines[0].bInUse = 1;
    pvDialogLines[0].wSoundHandle = pvTextEntry->wSoundHandle;

    if (pvTextEntry->wSoundHandle == -1)
    {
        pvDialogLines[0].iWidth = 15 * (int)strlen(pvTextEntry->strText);
    }
    else
    {
        pvDialogLines[0].iWidth = pvTextEntry->pvSoundEffect->LengthMs;
    }

    PushTextState(pvDialogFont, iTextColorIndex1A5B3C, 0, strTextBuffer200CB8);
    LayoutDialogLineText(pvDialogLines[0].rgstrText, pvTextEntry->strText,
                         &pvDialogLines[0].iTextHeight, &pvDialogLines[0].iTextWidth,
                         iDialogMaxTextWidth);
    PopTextState();
}

// Address: 0x0009BE56
// Address: 0x0009BE56
void DrawDialogLineText9BE56(int iLine)
{
    LOG_INCOMPLETE_FUNCTION()

    IntPointXY recScreen;
    int iScreenBottomY;
    char *strLine;
    char *strScan;

    ProjectObjectPositionToScreen(pvDialogLines[iLine].pvSpeaker, &recScreen.iX, &recScreen.iY, &iScreenBottomY);

    if ((dwDialogFlags >> 16) != 1)
    {
        return;
    }

    if (pvDialogLines[iLine].pvSpeaker == pvPlayerObject)
    {
        PushTextState(pvMenuFont, 1, 0, strTextBuffer200CB8);
    }
    else
    {
        PushTextState(pvMenuSelectFont, 1, 0, strTextBuffer200CB8);
    }

    iSystemDisableText = 0;
    strLine = pvDialogLines[iLine].rgstrText;
    strScan = strLine;
    recScreen.iY = MENU_MOVIE_TEXT_BOTTOM - pvDialogLines[iLine].iTextHeight;

    while (*strScan != '\0')
    {
        if (*strScan == '\n')
        {
            *strScan = '\0';
            PrintCenteredText(320, recScreen.iY, 0, "%s", strLine);
            *strScan = '\n';
            strScan++;
            strLine = strScan;
            recScreen.iY += pvTextFont2006A4->wLineHeight;
        }

        strScan++;
    }

    PrintCenteredText(320, recScreen.iY, 0, "%s", strLine);
    PopTextState();
}

// Address: 0x001F0058
int iGameBitmapFrame2Layer1F0058;

// Address: 0x001F005C
int iGameBitmapFrame1Layer1F005C;



// Address: 0x0009AD6E
int MeasureTextSize(char *strText, int *piWidth, int *piHeight)
{
    LOG_INCOMPLETE_FUNCTION()

    int iWidth = 0;
    int iHeight = 0;
    int iGlyph;

    while (*strText != '\0')
    {
        if (*strText != '\n')
        {
            iGlyph = (unsigned char)*strText - pvTextFont2006A4->wFirstCharacter;

            if (pvTextFont2006A4->rgwGlyphData[iGlyph] != 0)
            {
                iWidth += pvTextFont2006A4->rgwGlyphWidth[iGlyph] + 1;

                if (iGlyph == 0)
                {
                    iWidth += pvTextFont2006A4->rgwGlyphWidth[1];
                }

                if (pvTextFont2006A4->rgwGlyphHeight[iGlyph] > iHeight)
                {
                    iHeight = pvTextFont2006A4->wLineHeight;
                }
            }
        }

        strText++;
    }

    *piWidth = iWidth;
    *piHeight = iHeight;

    return iHeight;
}

// Address: 0x0009B0CB
intptr_t menuproc(ObjectRecord *pvTaskObject)
{
    LOG_INCOMPLETE_FUNCTION()

    MenuItem *pvItem;

    if (IsMenuOpen9AF2D() == 0)
    {
        menubegin();
    }

    if (recControlKeys1AF260.iBackward + recControlKeys1AF260.iForward != 0)
    {
        if (iMenuTraverseCountdown1F65F4 != 0 && iMenuTraverseLastTick1F65F8 != (int)Dos_GetTimerTick())
        {
            if (recFrameRateState1A461C.iFrameStep != 0)
            {
                iMenuTraverseCountdown1F65F4 -= (int)Dos_GetTimerTick() - iMenuTraverseLastTick1F65F8;
            }

            if (iMenuTraverseCountdown1F65F4 < 0)
            {
                iMenuTraverseCountdown1F65F4 = 0;
            }
        }
        else
        {
            iMenuTraverseLastTick1F65F8 = (int)Dos_GetTimerTick();
        }
    }
    else
    {
        iMenuTraverseKeyState1F6620 = 0;
        iMenuTraverseCountdown1F65F4 = 0;
    }

    if (recControlKeys1AF260.iCommandKeyDState != 0 || recKeyboardData2055C0.rgKeyState[28] != 0)
    {
        bMenuRunKeyFlag1A6213 = 1;
        return 1;
    }

    if (recControlKeys1AF260.iCommandKeyDState != 0 || recKeyboardData2055C0.rgKeyState[28] != 0 || bMenuRunKeyFlag1A6213 == 0)
    {
        if (recControlKeys1AF260.iBackward != 0)
        {
            if (iMenuTraverseKeyState1F6620 != recControlKeys1AF260.iBackward || iMenuTraverseCountdown1F65F4 == 0)
            {
                iMenuTraverseLastTick1F65F8 = (int)Dos_GetTimerTick();
                iMenuTraverseCountdown1F65F4 = iMenuTraverseDelay;
                if (--iMenuSelection < 0)
                {
                    iMenuSelection = recMenuItemList1F65E8.iCount - 1;
                }
            }

            iMenuTraverseKeyState1F6620 = recControlKeys1AF260.iBackward;
            pvItem = &recMenuItemList1F65E8.pvItems[iMenuSelection];
            SetMouse((short)pvItem->recPosition.iX, (short)pvItem->recPosition.iY);
        }
        else if (recControlKeys1AF260.iForward != 0)
        {
            if (iMenuTraverseKeyState1F6620 != recControlKeys1AF260.iForward || iMenuTraverseCountdown1F65F4 == 0)
            {
                iMenuTraverseLastTick1F65F8 = (int)Dos_GetTimerTick();
                iMenuTraverseCountdown1F65F4 = iMenuTraverseDelay;
                if (++iMenuSelection >= recMenuItemList1F65E8.iCount)
                {
                    iMenuSelection = 0;
                }
            }

            iMenuTraverseKeyState1F6620 = recControlKeys1AF260.iForward;
            pvItem = &recMenuItemList1F65E8.pvItems[iMenuSelection];
            SetMouse((short)pvItem->recPosition.iX, (short)pvItem->recPosition.iY);
        }

        return 1;
    }

    bMenuRunKeyFlag1A6213 = 0;
    iPlayerState1A3881 = 1;
    iMenuCommittedSelection1F6608 = iMenuSelection;
    menuend();
    return 0;
}

// Address: 0x0009B320
intptr_t menuselection(ObjectRecord *pvTaskObject)
{
    LOG_INCOMPLETE_FUNCTION()

    return recMenuItemList1F65E8.pvItems[iMenuCommittedSelection1F6608].iSelectionValue;
}

// Address: 0x0009B352
void AddMenuItem(int iUnused, int iLabel, int bInUse, int iSelectionValue)
{
    LOG_INCOMPLETE_FUNCTION()

    RtxEntry *pRtxEntry;
    MenuItem *pItem;
    char *strEntryText;

    (void)iUnused;

    if (recMenuItemList1F65E8.iCount >= iDialogMaxMenuItems)
    {
        return;
    }

    pRtxEntry = GetRtx(iLabel);
    if (pRtxEntry == NULL)
    {
        return;
    }

    strEntryText = pRtxEntry->strText;

    pItem = &recMenuItemList1F65E8.pvItems[recMenuItemList1F65E8.iCount];
    pItem->strText = (char *)AllocateMemory(strlen(strEntryText) + 1);
    if (pItem->strText == NULL)
    {
        return;
    }

    strcpy(pItem->strText, strEntryText);

    if (strcmp(strEntryText, strMenuSelectionText) == 0)
    {
        iMenuSelection = recMenuItemList1F65E8.iCount;
    }

    PushTextState(pvMenuFont, iTextColorIndex1A5B3C, 0, strTextBuffer200CB8);
    MeasureTextSize(strEntryText, &pItem->iWidth, &pItem->iHeight);
    PopTextState();

    pItem->recPosition.iX = recMenuStart1F65FC.recPosition.iX;
    pItem->recPosition.iY = pItem->iHeight * recMenuItemList1F65E8.iCount + recMenuStart1F65FC.recPosition.iY;
    pItem->iSelectionValue = iSelectionValue;
    pItem->iLabel = iLabel;
    pItem->bInUse = (int16_t)bInUse;

    if (iVideoMode1A3300 == VIDEO_MODE_HALF_RESOLUTION)
    {
        pItem->recPosition.iX /= 2;
        pItem->recPosition.iY /= 2;
        pItem->iWidth /= 2;
        pItem->iHeight /= 2;
    }

    recMenuItemList1F65E8.iCount++;
}

// Address: 0x0009B556
void RemoveMenuItem(int iIndex)
{
    LOG_INCOMPLETE_FUNCTION()

    MenuItem *pvItem = &recMenuItemList1F65E8.pvItems[iIndex];

    if (pvItem->strText != NULL)
    {
        FreeMemory(pvItem->strText);
    }

    pvItem->strText = NULL;
    pvItem->iWidth = 0;
    pvItem->iHeight = 0;
    recMenuItemList1F65E8.iCount--;
}

// Address: 0x0009B5D2
void menunew(ObjectRecord *pvTaskObject)
{
    LOG_INCOMPLETE_FUNCTION()

    if (recMenuItemList1F65E8.iCount != 0)
    {
        ClearMenuItems();
        iMenuSelection = 0;
        iUnknown1A620F = 0;
        bMenuTextDrawnFlag1A620D = 0;
    }
}

// Address: 0x0009B617
void RebuildMenuItems()
{
    LOG_INCOMPLETE_FUNCTION()

    int iCount;
    int i;

    iCount = recMenuItemList1F65E8.iCount;
    recMenuItemList1F65E8.iCount = 0;
    for (i = 0; i < iCount; i++)
    {
        AddMenuItem(0, recMenuItemList1F65E8.pvItems[i].iLabel,
                    recMenuItemList1F65E8.pvItems[i].bInUse,
                    recMenuItemList1F65E8.pvItems[i].iSelectionValue);
    }
}

// Address: 0x0009B691
void ClearMenuItems()
{
    LOG_INCOMPLETE_FUNCTION()

    int i;

    for (i = recMenuItemList1F65E8.iCount - 1; i >= 0; i--)
    {
        RemoveMenuItem(i);
    }

    recMenuItemList1F65E8.iCount = 0;
}

// Address: 0x000B1B1A
// Address: 0x000B1B1A
int TranslateMenuRequest()
{
    LOG_INCOMPLETE_FUNCTION()

    int iMenuRequest;

    iMenuRequest = 0;

    if (recKeyboardData2055C0.rgKeyState[60] != 0)
    {
        recKeyboardData2055C0.rgKeyState[60] = 0;
        iMenuRequest = 5;
    }
    else if (recKeyboardData2055C0.rgKeyState[61] != 0)
    {
        recKeyboardData2055C0.rgKeyState[61] = 0;
        iMenuRequest = 6;
    }
    else if (recKeyboardData2055C0.rgKeyState[62] != 0)
    {
        recKeyboardData2055C0.rgKeyState[62] = 0;
        iMenuRequest = 7;
    }
    else if (recKeyboardData2055C0.rgKeyState[63] != 0)
    {
        recKeyboardData2055C0.rgKeyState[63] = 0;
        iMenuRequest = 8;
    }
    else if (recKeyboardData2055C0.rgKeyState[64] != 0)
    {
        recKeyboardData2055C0.rgKeyState[64] = 0;
        iMenuRequest = 9;
    }

    return iMenuRequest;
}



// Address: 0x0009D483
int GrabStandingItem(struct ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    int iMeasureAnswer;

    if (pvObject != pvPlayerObject
        || pvObject->pvFamily->Flags.bPlayerSheathed == 1
        || pvObject->bTorchBurn != 0
        || IsLightingOrUnlighting(pvObject) != 0)
    {
        return 0;
    }

    if (pvObject->bWeaponState >= WEAPON_STATE_ON_EDGE_FIRST
        && pvObject->bWeaponState <= WEAPON_STATE_ON_EDGE_LAST)
    {
        return 1;
    }

    if (pvObject->bWeaponState != 0)
    {
        return 0;
    }

    pvObject->bWeaponState = WEAPON_STATE_ON_EDGE_LAST;
    iMeasureAnswer = RunStandingEdgeMeasure(pvObject);

    if (pvObject->bWeaponState != 0)
    {
        pvObject->bSlideFlag = 0;
        pvObject->bJumpState = pvObject->bSlideFlag;
        pvObject->bFallFlag = pvObject->bJumpState;
    }

    return iMeasureAnswer;
}

// Address: 0x0009D56F
// Address: 0x0009D56F
int BeginPlayerHangState(struct ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    int iMeasureAnswer;

    if (pvObject != pvPlayerObject || pvObject->pvFamily->Flags.bPlayerSheathed == 1
        || pvObject->bTorchBurn != 0 || IsLightingOrUnlighting(pvObject) != 0)
    {
        return 0;
    }

    if (IsInDeepWater(pvObject) != 0)
    {
        if (pvObject->bWeaponState == WEAPON_STATE_UNKNOWN_15)
        {
            WeaponState15Handler9D7C9(pvObject);
            RunStandingEdgeMeasure(pvObject);
        }

        return 0;
    }

    if (pvObject->bWeaponState >= WEAPON_STATE_ON_EDGE_FIRST
        && pvObject->bWeaponState <= WEAPON_STATE_ON_EDGE_LAST)
    {
        return 1;
    }

    if (pvObject->bWeaponState != 0)
    {
        return 0;
    }

    pvObject->bWeaponState = WEAPON_STATE_ON_EDGE_LAST;
    pvObject->pvUnknown0C = NULL;
    iMeasureAnswer = RunStandingEdgeMeasure(pvObject);

    if (pvObject->bWeaponState != 0)
    {
        pvObject->bSlideFlag = 0;
        pvObject->bJumpState = pvObject->bSlideFlag;
        pvObject->bFallFlag = pvObject->bJumpState;

        if (pvObject == pvPlayerObject)
        {
            iPlayerState1A38C1 = 16;
        }
    }
    else if (pvObject->bUnknown1BF != 0)
    {
        pvObject->bJumpState &= ~0x80;
        pvObject->bFallFlag &= ~0x80;
    }

    return iMeasureAnswer;
}

// Address: 0x0009D6D6
int WeaponState15EdgePass9D6D6(struct ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    EdgeRecord *pvEdge;
    int iMeasureAnswer;

    if (pvObject != pvPlayerObject || pvObject->pvFamily->Flags.bPlayerSheathed == 1)
    {
        return 0;
    }

    if (pvObject->bWeaponState != WEAPON_STATE_UNKNOWN_15)
    {
        return 0;
    }

    FindEdges(pvObject);
    pvEdge = FindEdgeOfType(pvObject, EDGE_TYPE_HANGABLE);

    if (pvEdge == NULL || pvEdge->bPullUpValid == 0)
    {
        return 1;
    }

    pvObject->pvUnknown0C = pvEdge->pvUnknown4F;
    pvObject->bWeaponState = 16;
    iMeasureAnswer = RunStandingEdgeMeasure(pvObject);

    if (pvObject->bWeaponState != 0)
    {
        pvObject->bSlideFlag = 0;
        pvObject->bJumpState = pvObject->bSlideFlag;
        pvObject->bFallFlag = pvObject->bJumpState;
    }

    return iMeasureAnswer;
}

// Address: 0x0009D7C9
void WeaponState15Handler9D7C9(struct ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    if (pvObject != pvPlayerObject)
    {
        return;
    }

    if (pvObject->bWeaponState != WEAPON_STATE_UNKNOWN_15 || iPlayerState1A38C1 != 0)
    {
        return;
    }

    pvObject->bWeaponState = WEAPON_STATE_UNKNOWN_17;
    pvObject->pvUnknown0C = NULL;
    RunStandingEdgeMeasure(pvObject);

    if (pvObject->bWeaponState != 0)
    {
        pvObject->bSlideFlag = 0;
        pvObject->bJumpState = pvObject->bSlideFlag;
        pvObject->bFallFlag = pvObject->bJumpState;
    }
}

// Address: 0x0009D87A
int RunStandingEdgeMeasure(struct ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    EdgeRecord *pvEdge = NULL;
    int iAngleAnswer;
    int iClearHeight;
    int iFrameIndex;
    IntPoint recPosition;

    if (pvObject != pvPlayerObject || pvObject->pvFamily->Flags.bPlayerSheathed == 1)
    {
        return 0;
    }

    perhaps_pvHangingEdgeAnimation1A63C7 = NULL;

    if (IsOnEdge(pvObject) != 1)
    {
        return 0;
    }

    if (pvObject->bTorchBurn != 0 || IsLightingOrUnlighting(pvObject) != 0)
    {
        WeaponState15Handler9D7C9(pvObject);
        return 0;
    }

    if (pvObject->bWeaponState == WEAPON_STATE_UNKNOWN_15)
    {
        FindEdges(pvObject);
        pvEdge = FindEdgeOfType(pvObject, EDGE_TYPE_HANGABLE);
        if (pvEdge == NULL)
        {
            WeaponState15Handler9D7C9(pvObject);
            return 0;
        }

        if (pvObject == pvPlayerObject)
        {
            perhaps_pvHangingEdgeAnimation1A63C7 = pvEdge->pvAnimation;
            if (iDebugDisplayEdges != 0)
            {
                DisplayEdgeList();
            }
        }

        if (bCharacterMovedLeft1A4DF9 != 0 || bCharacterMovedRight1A4DFA != 0)
        {
            OffsetPositionByAngle(&pvEdge->recPoint.iX, &pvEdge->recPoint.iZ, 1792, 256);
            if (pvObject->pvAiAnimation->bUnknownB == 0)
            {
                pvObject->recUnknown168 = pvEdge->recPoint;
                pvObject->iAngle160 = pvEdge->iAngle;
                pvObject->recAngle.iY = pvEdge->iAngle;
            }
        }

        iClearHeight = FindLowestClearHeightAboveObject(pvObject);
        if (((pvObject->recSize.recMax.iY + 24) << 8) <= iClearHeight)
        {
            SetObjectPositionAtHandPoint(pvObject);
            pvObject->pvUnknown0C = pvEdge->pvUnknown4F;
            return 1;
        }

        return WeaponState15EdgePass9D6D6(pvObject);
    }

    if (pvObject->bWeaponState == WEAPON_STATE_ON_EDGE_LAST)
    {
        if (FindEdges(pvObject) == 1)
        {
            pvObject->bWeaponState = 12;
            pvEdge = FindEdgeOfType(pvObject, EDGE_TYPE_HAND_PLANT);
        }
        else
        {
            pvEdge = FindEdgeOfType(pvObject, EDGE_TYPE_PULL_UP);
            if (pvEdge != NULL)
            {
                pvObject->bWeaponState = 10;
            }
            else
            {
                pvEdge = FindEdgeOfType(pvObject, EDGE_TYPE_HANGABLE);
                if (pvEdge != NULL)
                {
                    pvObject->bWeaponState = 14;
                }
            }
        }

        if (pvEdge == NULL)
        {
            pvObject->bWeaponState = 0;
            return 0;
        }

        pvObject->recUnknown168 = pvEdge->recPoint;
        pvObject->iAngle160 = pvEdge->iAngle;
        pvObject->pvUnknown0C = pvEdge->pvUnknown4F;
    }

    if (pvObject->bWeaponState == 12)
    {
        iAngleAnswer = (int)turntoangle(pvObject, pvObject->iAngle160);
        if (iAngleAnswer != 0)
        {
            if (abs(iAngleAnswer) <= 256)
            {
                return 1;
            }

            pvObject->bWeaponState = 0;
            return 0;
        }

        if (FindEdges(pvObject) != 1)
        {
            pvObject->bWeaponState = 0;
            return 0;
        }

        recPosition.iX = 0;
        recPosition.iZ = perhaps_rgiFrameHeight1A629F[0] << 8;
        RotatePositionByAngle(&recPosition.iX, &recPosition.iZ, (pvObject->iAngle160 + 1024) & 0x7FF);
        recPosition.iX += pvObject->recUnknown168.iX;
        recPosition.iZ += pvObject->recUnknown168.iZ;
        recPosition.iY = pvObject->recUnknown168.iY;
        pvObject->recPosition.iX = recPosition.iX;
        pvObject->recPosition.iZ = recPosition.iZ;

        SetAiAnimation(pvObject, 90, 0);
        pvObject->bWeaponState = 13;
    }

    if (pvObject->bWeaponState == 14)
    {
        if (abs(AngleDifference(pvObject->recAngle.iY, pvObject->iAngle160)) > 256)
        {
            pvObject->bWeaponState = 0;
            return 0;
        }

        pvEdge = FindEdgeOfType(pvObject, EDGE_TYPE_HANGABLE);
        if (pvEdge == NULL)
        {
            pvObject->bWeaponState = 0;
            return 0;
        }

        recPosition.iX = 0;
        recPosition.iZ = perhaps_rgiFrameHeight1A635F[0] << 8;
        RotatePositionByAngle(&recPosition.iX, &recPosition.iZ, (pvObject->iAngle160 + 1024) & 0x7FF);
        recPosition.iX += pvObject->recUnknown168.iX;
        recPosition.iZ += pvObject->recUnknown168.iZ;
        recPosition.iY = pvObject->recUnknown168.iY;
        pvObject->recPosition.iX = recPosition.iX;
        pvObject->recPosition.iZ = recPosition.iZ;

        if (pvEdge->bWallIndex != 0)
        {
            SetAiAnimation(pvObject, 89, 0);
        }
        else
        {
            SetAiAnimation(pvObject, 88, 0);
        }

        pvObject->bWeaponState = WEAPON_STATE_UNKNOWN_15;
        pvObject->recAngle.iY = pvEdge->iAngle;
        pvObject->pvUnknown0C = pvEdge->pvUnknown4F;
        return 1;
    }

    if (pvObject->bWeaponState == 10)
    {
        iAngleAnswer = (int)turntoangle(pvObject, pvObject->iAngle160);
        if (iAngleAnswer != 0)
        {
            if (abs(iAngleAnswer) <= 256)
            {
                return 1;
            }

            pvObject->bWeaponState = 0;
            return 0;
        }

        if (FindEdges(pvObject) != 2)
        {
            pvObject->bWeaponState = 0;
            return 0;
        }

        recPosition.iX = 0;
        recPosition.iZ = perhaps_rgiFrameHeight1A635F[0] << 8;
        RotatePositionByAngle(&recPosition.iX, &recPosition.iZ, (pvObject->iAngle160 + 1024) & 0x7FF);
        recPosition.iX += pvObject->recUnknown168.iX;
        recPosition.iZ += pvObject->recUnknown168.iZ;
        pvObject->recPosition.iY = pvObject->recUnknown168.iY;
        pvObject->recPosition.iX = recPosition.iX;
        pvObject->recPosition.iZ = recPosition.iZ;

        PlayAnimationGroupFrames(pvObject, 86, 0, 2);
        pvObject->bWeaponState = 11;
    }

    if (pvObject->bWeaponState == 13)
    {
        if (pvObject->pvAiAnimation->iCurrentAnimation == 90)
        {
            iFrameIndex = pvObject->pvAiAnimation->bFramesPlayed;
            recPosition.iX = 0;
            recPosition.iZ = (perhaps_rgiFrameHeight1A629F[iFrameIndex] << 8) - GetAnimationRunHeight(pvObject);
            RotatePositionByAngle(&recPosition.iX, &recPosition.iZ, (pvObject->iAngle160 + 1024) & 0x7FF);
            pvObject->recPosition.iX = recPosition.iX + pvObject->recUnknown168.iX;
            if (pvObject->pvAiAnimation->bFramesPlayed > 6)
            {
                pvObject->recPosition.iY = pvObject->recUnknown168.iY
                                          + (perhaps_rgiFrameHeight1A6247[iFrameIndex] << 8)
                                          + iSystemStandingHeight;
            }
            pvObject->recPosition.iZ = recPosition.iZ + pvObject->recUnknown168.iZ;
            return 1;
        }

        pvObject->bWeaponState = 18;
        pvObject->bSlideFlag = 0;
        pvObject->bJumpState = pvObject->bSlideFlag;
        pvObject->bFallFlag = pvObject->bJumpState;
        return 1;
    }

    if (pvObject->bWeaponState == 16)
    {
        SetAiAnimation(pvObject, 86, 0);
        pvObject->bWeaponState = 11;
        pvObject->pvAiAnimation->bFramesPlayed = 0;
    }

    if (pvObject->bWeaponState == 11)
    {
        if (pvObject->pvAiAnimation->iCurrentAnimation == 86)
        {
            iFrameIndex = pvObject->pvAiAnimation->bFramesPlayed;
            recPosition.iX = 0;
            recPosition.iZ = (perhaps_rgiFrameHeight1A635F[iFrameIndex] << 8) - GetAnimationRunHeight(pvObject);
            RotatePositionByAngle(&recPosition.iX, &recPosition.iZ, (pvObject->iAngle160 + 1024) & 0x7FF);
            pvObject->recPosition.iX = recPosition.iX + pvObject->recUnknown168.iX;
            pvObject->recPosition.iY = pvObject->recUnknown168.iY
                                      + (perhaps_rgiFrameHeight1A62F7[iFrameIndex] << 8)
                                      + iSystemStandingHeight;
            pvObject->recPosition.iZ = recPosition.iZ + pvObject->recUnknown168.iZ;
        }
        else
        {
            pvObject->bWeaponState = 18;
            pvObject->bSlideFlag = 0;
            pvObject->bJumpState = pvObject->bSlideFlag;
            pvObject->bFallFlag = pvObject->bJumpState;
        }

        return 1;
    }

    if (pvObject->bWeaponState == WEAPON_STATE_UNKNOWN_17)
    {
        SetAiAnimation(pvObject, ANIM_FALL, 0);
        pvObject->bUnknown1BF = 6;
        pvObject->bWeaponState = 0;
        pvObject->pvUnknown0C = NULL;
    }

    return 0;
}
