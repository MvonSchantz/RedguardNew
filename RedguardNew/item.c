
#include "redguard.h"
#include "3dfx.h"
#include "3dlib.h"
#include "animate.h"
#include "andyvid.h"
#include "camera.h"
#include "combat.h"
#include "control.h"
#include "credits.h"
#include "dialog.h"
#include "fileio.h"
#include "fx.h"
#include "fxlights.h"
#include "fxtex.h"
#include "gentask.h"
#include "ini.h"
#include "item.h"
#include "log.h"
#include "main.h"
#include "memory.h"
#include "object.h"
#include "parse.h"
#include "player.h"
#include "rtx.h"
#include "shell.h"
#include "speed.h"
#include "system.h"
#include "task.h"
#include "vector.h"
#include "world.h"

#include <math.h>
#include <string.h>

#include "WatcomEmulation.h"

// Address: 0x001A41F9
static char strsItemIniBuffer[128];
char *strSystemItemIni = strsItemIniBuffer;

// Address: 0x001A41F7
unsigned char rgItemKeys1A41F7[2] =
{
    0x34, 0x33,
};

// Address: 0x001A4225
SystemPickup1A4225 recSystemPickup1A4225 = { 15, 384, 408 };

// Address: 0x001A426C
int iDebugObjectLog;

// Address: 0x001A420D
int bItemSystemOpen1A420D;

// Address: 0x001A4DBD
int perhaps_iPlayerFrameTimer1A4DBD;

// Address: 0x001A41FD
ItemRecord *pvItemChain1A41FD;

// Address: 0x001A4211
ItemRecord *pvActiveItem1A4211;

// Address: 0x001A4215
int bUseItemInProgress1A4215;

// Address: 0x001EA9E4
int dwActivateCooldown1EA9E4;

// Address: 0x001EA9E8
int perhaps_dwItemFlag1EA9E8;

// Address: 0x001A4201
int iItemCount1A4201;

// Address: 0x001A4205
struct BitmapEntry *pItemBitmap1A4205;

// Address: 0x001A4209
struct BitmapEntry *pItemSelectedBitmap1A4209;

// Address: 0x001A4219
int iWeaponSphereSize1A4219 = 10;

// Address: 0x001A421D
int iDefaultWeaponItem1A421D = 7;

// Address: 0x001EA9E0
int iTorchLight1EA9E0;

// Address: 0x001A6F52
ByteColor rgrecTorchLightColor1A6F52[8] =
{
    { 230, 220, 70 },
    { 235, 225, 80 },
    { 240, 230, 90 },
    { 245, 235, 100 },
    { 250, 240, 70 },
    { 255, 245, 80 },
    { 255, 250, 90 },
    { 255, 255, 100 },
};

// Address: 0x001EA9EC
ItemRecord recItem1EA9EC;

// Address: 0x001A4231
struct RtxEntry *pvRtxEntry1A4231;

// Address: 0x001A4D92
int perhaps_dwItemToggle1A4D92;

static void ConvertItemKeyList(ItemListSlot *pListSlot, const int *rgiItemKey, int iListCount)
{
    LOG_INCOMPLETE_FUNCTION()

    int iIndex;

    for (iIndex = 0; iIndex < iListCount; iIndex++)
    {
        pListSlot[iIndex] = rgiItemKey[iIndex];
    }
}

// Address: 0x00058EF0
void OpenItemSystem()
{
    LOG_INCOMPLETE_FUNCTION()

    ItemRecord *pvItem;
    ItemRecord **pvPreviousItem;
    ItemRecord *pvWalkItem;
    ItemListSlot *pppListItem;
    char *strIniValue;
    char *strBitmapFile;
    char *strSelectedFile;
    FILE *pFile;
    float fTorchTime;
    int iItemCount;
    int iListCount;
    int iBitmapIndex;
    int *piStartItems;
    int *piStartItem;
    int iIndex;
    int iLoop;

    Log("GENERAL.LOG", "OpenItemSystem() Entry");

    CloseItemSystem();

    memset(&recItem1EA9EC, 0, sizeof(ItemRecord));
    recItem1EA9EC.pNext = NULL;
    recItem1EA9EC.ppLast = NULL;
    recItem1EA9EC.iItemNumber = 1;
    recItem1EA9EC.bHide = 1;

    if (strSystemItemIni[0] == 0)
    {
        return;
    }

    Log("GENERAL.LOG", "OpenItemSystem() Opening INI file %s", strSystemItemIni);
    pFile = fopenRedguard(strSystemItemIni, "rb");
    if (pFile == NULL)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "item.c");
        SysExit(177);
    }
    CloseFile(pFile);

    bItemSystemOpen1A420D = TRUE;

    ReadIniFileInt(strSystemItemIni, "ITEMS", "additional_length");

    iWeaponSphereSize1A4219 = ReadIniFileInt(strSystemItemIni, "ITEMS", "weapon_sphere_size");
    if (iWeaponSphereSize1A4219 < 2)
    {
        iWeaponSphereSize1A4219 = 2;
    }

    iDefaultWeaponItem1A421D = ReadIniFileInt(strSystemItemIni, "ITEMS", "default_weapon_item");
    if (iDefaultWeaponItem1A421D <= 0)
    {
        iDefaultWeaponItem1A421D = 7;
    }

    fTorchTime = (float)ReadIniFileInt(strSystemItemIni, "ITEMS", "torch_time");
    if (fTorchTime < 1.0f)
    {
        fTorchTime = 1.0f;
    }
    iTorchLight1EA9E0 = (int)(fTorchTime * 1.5);
    if (iTorchLight1EA9E0 > 255)
    {
        iTorchLight1EA9E0 = 255;
    }

    SetPalette(1);

    strBitmapFile = ReadIniFileString(strSystemItemIni, "ITEMS", "bitmap_file");
    if (strBitmapFile != NULL)
    {
        Log("GENERAL.LOG", "OpenItemSystem() Opening bitmap file %s", strBitmapFile);
        pItemBitmap1A4205 = OpenBitmap(strBitmapFile, rgbStartupPalette201FB8);
    }
    else
    {
        pItemBitmap1A4205 = NULL;
    }

    strSelectedFile = ReadIniFileString(strSystemItemIni, "ITEMS", "bitmap_selected_file");
    if (strSelectedFile != NULL)
    {
        Log("GENERAL.LOG", "OpenItemSystem() Opening selected bitmap file %s", strSelectedFile);
        pItemSelectedBitmap1A4209 = OpenBitmap(strSelectedFile, rgbStartupPalette201FB8);
    }
    else
    {
        pItemSelectedBitmap1A4209 = NULL;
    }

    iItemCount = CountIniFileIndexedKeys(strSystemItemIni, "items");
    iItemCount1A4201 = iItemCount;
    Log("GENERAL.LOG", "OpenItemSystem() Number of items to scan %d", iItemCount);

    for (iIndex = 0; iIndex < iItemCount + 1; iIndex++)
    {
        pvItem = (ItemRecord *)AllocateMemory(sizeof(ItemRecord));
        memset(pvItem, 0, sizeof(ItemRecord));
        pvItem->iItemNumber = iIndex;

        pvPreviousItem = NULL;
        if (pvItemChain1A41FD == NULL)
        {
            pvItemChain1A41FD = pvItem;
            pvItem->pNext = NULL;
            pvItem->ppLast = NULL;
        }
        else
        {
            pvWalkItem = pvItemChain1A41FD;
            while (pvWalkItem != NULL)
            {
                if (pvWalkItem->iItemNumber == pvItem->iItemNumber)
                {
                    dwSourceCodeLineNumber = __LINE__;
                    strcpy(strSourceCodeFile, "item.c");
                    SysExit(180);
                }
                if (pvWalkItem->iItemNumber > pvItem->iItemNumber)
                {
                    break;
                }
                pvPreviousItem = (ItemRecord **)pvWalkItem;
                pvWalkItem = pvWalkItem->pNext;
            }
            pvItem->pNext = pvWalkItem;
            pvItem->ppLast = pvPreviousItem;
            if (pvPreviousItem != NULL)
            {
                *pvPreviousItem = pvItem;
            }
            else
            {
                pvItemChain1A41FD = pvItem;
            }
        }

        strIniValue = ReadIniFileIndexedString(strSystemItemIni, "ITEMS", "use_script", iIndex);
        if (strIniValue != NULL)
        {
            _splitpath(strIniValue, NULL, NULL, pvItem->strUseScriptName, NULL);
            strupr(pvItem->strUseScriptName);
            pvItem->pvBitmapEntry = NULL;
            pvItem->pvSelectedBitmapEntry = NULL;
        }

        pvItem->iSectionIndex = iIndex;
        pvItem->iScriptInstanceNumber = ReadIniFileIndexedInt(strSystemItemIni, "ITEMS", "script_instances", iIndex);
        pvItem->iType = ReadIniFileIndexedInt(strSystemItemIni, "ITEMS", "type", iIndex);
        pvItem->iFlags = ReadIniFileIndexedInt(strSystemItemIni, "ITEMS", "flags", iIndex);
        pvItem->bHide = (char)ReadIniFileIndexedInt(strSystemItemIni, "ITEMS", "hide", iIndex);
        pvItem->iTotal = ReadIniFileIndexedInt(strSystemItemIni, "ITEMS", "total", iIndex);
        pvItem->iPlayerMax = ReadIniFileIndexedInt(strSystemItemIni, "ITEMS", "player_max", iIndex);
        pvItem->iPlayerTotal = ReadIniFileIndexedInt(strSystemItemIni, "ITEMS", "player_total", iIndex);

        strIniValue = ReadIniFileIndexedString(strSystemItemIni, "ITEMS", "name", iIndex);
        if (strIniValue != NULL)
        {
            pvItem->iPackedName = (int)((unsigned char)strIniValue[0])
                | ((int)((unsigned char)strIniValue[1]) << 8)
                | ((int)((unsigned char)strIniValue[2]) << 16)
                | ((int)((unsigned char)strIniValue[3]) << 24);
        }

        strIniValue = ReadIniFileIndexedString(strSystemItemIni, "ITEMS", "description", iIndex);
        if (strIniValue != NULL)
        {
            pvItem->iPackedDescription = (int)((unsigned char)strIniValue[0])
                | ((int)((unsigned char)strIniValue[1]) << 8)
                | ((int)((unsigned char)strIniValue[2]) << 16)
                | ((int)((unsigned char)strIniValue[3]) << 24);
        }

        if (ReadIniFileIndexedString(strSystemItemIni, "ITEMS", "bitmap", iIndex) == NULL)
        {
            pvItem->pvBitmapEntry = NULL;
            pvItem->pvSelectedBitmapEntry = NULL;
        }
        else
        {
            if (pItemBitmap1A4205 == NULL)
            {
                dwSourceCodeLineNumber = __LINE__;
                strcpy(strSourceCodeFile, "item.c");
                SysExit(181);
                pvItem->pvBitmapEntry = NULL;
            }

            if (ReadIniFileIndexedString(strSystemItemIni, "ITEMS", "bitmap", iIndex) != NULL)
            {
                iBitmapIndex = ReadIniFileIndexedInt(strSystemItemIni, "ITEMS", "bitmap", iIndex);
                if (iBitmapIndex < 0 || pItemBitmap1A4205->iTotalBitmaps <= iBitmapIndex)
                {
                    dwSourceCodeLineNumber = __LINE__;
                    strcpy(strSourceCodeFile, "item.c");
                    SysExit(181);
                    pvItem->pvBitmapEntry = NULL;
                }
                pvItem->pvBitmapEntry = pItemBitmap1A4205->rgpChainEntries[iBitmapIndex];
            }
            else
            {
                pvItem->pvBitmapEntry = NULL;
            }

            if (pItemSelectedBitmap1A4209 == NULL)
            {
                dwSourceCodeLineNumber = __LINE__;
                strcpy(strSourceCodeFile, "item.c");
                SysExit(181);
                pvItem->pvSelectedBitmapEntry = NULL;
            }
            else
            {
                if (ReadIniFileIndexedString(strSystemItemIni, "ITEMS", "bitmap", iIndex) != NULL)
                {
                    iBitmapIndex = ReadIniFileIndexedInt(strSystemItemIni, "ITEMS", "bitmap", iIndex);
                    if (iBitmapIndex < 0 || pItemSelectedBitmap1A4209->iTotalBitmaps <= iBitmapIndex)
                    {
                        dwSourceCodeLineNumber = __LINE__;
                        strcpy(strSourceCodeFile, "item.c");
                        SysExit(181);
                        pvItem->pvSelectedBitmapEntry = NULL;
                    }
                    pvItem->pvSelectedBitmapEntry = pItemSelectedBitmap1A4209->rgpChainEntries[iBitmapIndex];
                }
                else
                {
                    pvItem->pvSelectedBitmapEntry = NULL;
                }
            }
        }

        iListCount = ReadIniFileIndexedValueList(strSystemItemIni, "ITEMS", "add_item_list", iIndex, (int *)strFormattedBuffer[0]);
        if (iListCount != 0)
        {
            pvItem->ppAddItem = (ItemListSlot *)AllocateMemory(sizeof(ItemListSlot) * (size_t)iListCount);
            ConvertItemKeyList(pvItem->ppAddItem, (int *)strFormattedBuffer[0], iListCount);
            pvItem->iAddItemCount = iListCount;
        }
        else
        {
            pvItem->ppAddItem = NULL;
        }

        iListCount = ReadIniFileIndexedValueList(strSystemItemIni, "ITEMS", "drop_add_item_list", iIndex, (int *)strFormattedBuffer[0]);
        if (iListCount != 0)
        {
            pvItem->ppDropAddItem = (ItemListSlot *)AllocateMemory(sizeof(ItemListSlot) * (size_t)iListCount);
            ConvertItemKeyList(pvItem->ppDropAddItem, (int *)strFormattedBuffer[0], iListCount);
            pvItem->iDropAddItemCount = iListCount;
        }
        else
        {
            pvItem->ppDropAddItem = NULL;
        }

        iListCount = ReadIniFileIndexedValueList(strSystemItemIni, "ITEMS", "remove_drop_item_list", iIndex, (int *)strFormattedBuffer[0]);
        if (iListCount != 0)
        {
            pvItem->ppRemoveDropItem = (ItemListSlot *)AllocateMemory(sizeof(ItemListSlot) * (size_t)iListCount);
            ConvertItemKeyList(pvItem->ppRemoveDropItem, (int *)strFormattedBuffer[0], iListCount);
            pvItem->iRemoveDropItemCount = iListCount;
        }
        else
        {
            pvItem->ppRemoveDropItem = NULL;
        }

        iListCount = ReadIniFileIndexedValueList(strSystemItemIni, "ITEMS", "required_item_list", iIndex, (int *)strFormattedBuffer[0]);
        if (iListCount != 0)
        {
            pvItem->ppRequiredItem = (ItemListSlot *)AllocateMemory(sizeof(ItemListSlot) * (size_t)iListCount);
            ConvertItemKeyList(pvItem->ppRequiredItem, (int *)strFormattedBuffer[0], iListCount);
            pvItem->iRequiredItemCount = iListCount;
        }
        else
        {
            pvItem->ppRequiredItem = NULL;
        }

        iListCount = ReadIniFileIndexedValueList(strSystemItemIni, "ITEMS", "drop_use_item_list", iIndex, (int *)strFormattedBuffer[0]);
        if (iListCount != 0)
        {
            pvItem->ppDropUseItem = (ItemListSlot *)AllocateMemory(sizeof(ItemListSlot) * (size_t)iListCount);
            ConvertItemKeyList(pvItem->ppDropUseItem, (int *)strFormattedBuffer[0], iListCount);
            pvItem->iDropUseItemCount = iListCount;
        }
        else
        {
            pvItem->ppDropUseItem = NULL;
        }

        if (pvItem->iTotal <= 0 || pvItem->iPlayerMax <= 0 || pvItem->iPlayerMax > pvItem->iTotal)
        {
            dwSourceCodeLineNumber = __LINE__;
            strcpy(strSourceCodeFile, "item.c");
            SysExit(182);
        }
    }

    Log("GENERAL.LOG", "OpenItemSystem() Item processing complete");

    Log("GENERAL.LOG", "OpenItemSystem() Checking item lists for errors");
    pvItem = pvItemChain1A41FD;
    while (pvItem != NULL)
    {
        pppListItem = pvItem->ppAddItem;
        if (pppListItem != NULL)
        {
            for (iLoop = 0; iLoop < pvItem->iAddItemCount; iLoop++)
            {
                *pppListItem = (ItemListSlot)Finditem((int)*pppListItem);
                if ((ItemRecord *)*pppListItem == NULL)
                {
                    dwSourceCodeLineNumber = __LINE__;
                    strcpy(strSourceCodeFile, "item.c");
                    SysExit(183);
                }
                if ((ItemRecord *)*pppListItem == pvItem)
                {
                    dwSourceCodeLineNumber = __LINE__;
                    strcpy(strSourceCodeFile, "item.c");
                    SysExit(184);
                }
                pppListItem++;
            }
        }

        pppListItem = pvItem->ppDropAddItem;
        if (pppListItem != NULL)
        {
            for (iLoop = 0; iLoop < pvItem->iDropAddItemCount; iLoop++)
            {
                *pppListItem = (ItemListSlot)Finditem((int)*pppListItem);
                if ((ItemRecord *)*pppListItem == NULL)
                {
                    dwSourceCodeLineNumber = __LINE__;
                    strcpy(strSourceCodeFile, "item.c");
                    SysExit(183);
                }
                if ((ItemRecord *)*pppListItem == pvItem)
                {
                    dwSourceCodeLineNumber = __LINE__;
                    strcpy(strSourceCodeFile, "item.c");
                    SysExit(184);
                }
                pppListItem++;
            }
        }

        pppListItem = pvItem->ppRemoveDropItem;
        if (pppListItem != NULL)
        {
            for (iLoop = 0; iLoop < pvItem->iRemoveDropItemCount; iLoop++)
            {
                *pppListItem = (ItemListSlot)Finditem((int)*pppListItem);
                if ((ItemRecord *)*pppListItem == NULL)
                {
                    dwSourceCodeLineNumber = __LINE__;
                    strcpy(strSourceCodeFile, "item.c");
                    SysExit(183);
                }
                if ((ItemRecord *)*pppListItem == pvItem)
                {
                    dwSourceCodeLineNumber = __LINE__;
                    strcpy(strSourceCodeFile, "item.c");
                    SysExit(184);
                }
                pppListItem++;
            }
        }

        pppListItem = pvItem->ppRequiredItem;
        if (pppListItem != NULL)
        {
            for (iLoop = 0; iLoop < pvItem->iRequiredItemCount; iLoop++)
            {
                *pppListItem = (ItemListSlot)Finditem((int)*pppListItem);
                if ((ItemRecord *)*pppListItem == NULL)
                {
                    dwSourceCodeLineNumber = __LINE__;
                    strcpy(strSourceCodeFile, "item.c");
                    SysExit(183);
                }
                if ((ItemRecord *)*pppListItem == pvItem)
                {
                    dwSourceCodeLineNumber = __LINE__;
                    strcpy(strSourceCodeFile, "item.c");
                    SysExit(184);
                }
                pppListItem++;
            }
        }

        pppListItem = pvItem->ppDropUseItem;
        if (pppListItem != NULL)
        {
            for (iLoop = 0; iLoop < pvItem->iDropUseItemCount; iLoop++)
            {
                *pppListItem = (ItemListSlot)Finditem((int)*pppListItem);
                if ((ItemRecord *)*pppListItem == NULL)
                {
                    dwSourceCodeLineNumber = __LINE__;
                    strcpy(strSourceCodeFile, "item.c");
                    SysExit(183);
                }
                pppListItem++;
            }
        }

        pvItem = pvItem->pNext;
    }

    pvActiveItem1A4211 = pvItemChain1A41FD;

    pvWalkItem = pvItemChain1A41FD;
    pvPreviousItem = NULL;
    while (pvWalkItem != NULL)
    {
        if (pvWalkItem->ppLast != pvPreviousItem)
        {
            Log("GENERAL.LOG", "Item previous incorrect, item last %p, real last %p", pvWalkItem->ppLast, pvPreviousItem);
        }
        pvPreviousItem = (ItemRecord **)pvWalkItem;
        pvWalkItem = pvWalkItem->pNext;
    }

    piStartItems = (int *)AllocateMemory(0x2000);
    iListCount = ReadIniFileValueList(strSystemItemIni, "ITEMS", "start_item_list", piStartItems);
    if (iListCount != 0)
    {
        piStartItem = piStartItems;
        for (iLoop = 0; iLoop < iListCount; iLoop++)
        {
            AddItem(NULL, *piStartItem, 1);
            piStartItem++;
        }
    }
    FreeMemory(piStartItems);

    strIniValue = ReadIniFileString(strSystemItemIni, "ITEMS", "start_item_select");
    if (strIniValue != NULL)
    {
        pvActiveItem1A4211 = Finditem(atoi(strIniValue));
    }
    else
    {
        pvActiveItem1A4211 = pvItemChain1A41FD;
    }

    Log("GENERAL.LOG", "OpenItemSystem() Exit");
}

// Address: 0x00059EF3
// Address: 0x00059EF3
void OpenItemSystemModels()
{
    LOG_INCOMPLETE_FUNCTION()

    ItemRecord *pvItem;
    char *strModelName;
    char *pvModelData;
    int iModelLengthOffset;

    iModelLengthOffset = 0;

    Log("GENERAL.LOG", "OpenItemSystemModels() Entry");
    Log("GENERAL.LOG", "OpenItemSystemModels() Number of items to scan %d", iItemCount1A4201);

    for (int iItem = 0; iItem < iItemCount1A4201; iItem++)
    {
        pvItem = Finditem(iItem);
        if (pvItem == NULL)
        {
            dwSourceCodeLineNumber = __LINE__;
            strcpy(strSourceCodeFile, "item.c");
            SysExit(179);
        }

        strModelName = ReadIniFileIndexedString(strSystemItemIni, "ITEMS", "game_object_file", iItem);
        if (strModelName != NULL)
        {
            pvItem->pvGameModelBlock = GetResourceSubBlockByName(strModelName);

            if (pvItem->iType == 3)
            {
                pvItem->iModelLength = *(int *)(FindResourceObjectDataByName(strModelName)
                    + ITEM_GAME_MODEL_LENGTH_OFFSET);
            }
        }
        else
        {
            pvItem->pvGameModelBlock = NULL;
        }

        if (pvItem->iType == 1)
        {
            strModelName = ReadIniFileIndexedString(strSystemItemIni, "ITEMS", "hand_object_file", iItem);
            if (strModelName != NULL)
            {
                pvItem->pvHandModelBlock = GetResourceSubBlockByName(strModelName);
            }
            else
            {
                pvItem->pvHandModelBlock = NULL;
                dwSourceCodeLineNumber = __LINE__;
                strcpy(strSourceCodeFile, "item.c");
                SysExit(185);
            }

            pvModelData = FindResourceObjectDataByName(strModelName);
            pvItem->iModelLength = *(int *)(pvModelData + ITEM_HAND_MODEL_LENGTH_OFFSET) + iModelLengthOffset;

            BuildWeaponSphereChain(pvItem);
        }

        if (pvItem->iType == 1)
        {
            strModelName = ReadIniFileIndexedString(strSystemItemIni, "ITEMS", "hilt_object_file", iItem);
            if (strModelName != NULL)
            {
                pvItem->pvHiltModelBlock = GetResourceSubBlockByName(strModelName);
            }
            else
            {
                pvItem->pvHiltModelBlock = NULL;
                dwSourceCodeLineNumber = __LINE__;
                strcpy(strSourceCodeFile, "item.c");
                SysExit(185);
            }
        }
    }

    Log("GENERAL.LOG", "OpenItemSystemModels() Exit");
}

// Address: 0x0005A0FD
// Address: 0x0005A0FD
void OpenItemInventoryModel(ItemRecord *pvItem)
{
    LOG_INCOMPLETE_FUNCTION()

    ResourceObjectBlockRecord *pvRecord;
    ResourceSubBlock *pvSubBlock;
    char *strModelName;

    if (pvItem != NULL)
    {
        wResourceObjectBlockFlag1A4D70 = 1;
        OpenCommonROB("INVENTRY.ROB");
        wResourceObjectBlockFlag1A4D70 = 0;

        Log("GENERAL.LOG", "OpenItemSystemModels() Entry");
        Log("GENERAL.LOG", "OpenItemSystemModels() Number of items to scan %d", iItemCount1A4201);

        strModelName = ReadIniFileIndexedString(strSystemItemIni, "ITEMS", "inventory_object_file", pvItem->iItemNumber);
        if (strModelName != NULL)
        {
            pvRecord = FindResourceObjectBlockRecordByName(strModelName);
            if (pvRecord == NULL)
            {
                strFileAccessError = strModelName;
                SysExit(33);
            }

            pvItem->pvInventoryObjectSubBlock = &pvRecord->recSubBlock;
            pvSubBlock = pvItem->pvInventoryObjectSubBlock;
            OpenResourceSubBlock(pvSubBlock);

            if (pvRecord->bObjectFrameCount != 0 && pvRecord->bObjectFrameCount < 0xFE)
            {
                pvSubBlock->pvTextureRecordList->bObjectFrameCount = pvRecord->bObjectFrameCount;
            }
            else
            {
                pvSubBlock->pvTextureRecordList->bObjectFrameCount = 0xFF;
            }
            pvSubBlock->pvTextureRecordList->bObjectFlags = pvRecord->bObjectFlags;
            iTextureGroup1A824C = 31;
        }
        else
        {
            pvItem->pvInventoryObjectSubBlock = NULL;
        }

        Log("GENERAL.LOG", "OpenItemSystemModels() Exit");
    }
}

// Address: 0x0005A23A
// Address: 0x0005A23A
int CloseItemInventoryModel(ItemRecord *pvItem)
{
    LOG_INCOMPLETE_FUNCTION()

    int result;

    result = 0;
    if (pvItem != NULL)
    {
        CloseResourceSubBlock(pvItem->pvInventoryObjectSubBlock);
        wResourceObjectBlockFlag1A4D70 = 1;
        result = CloseCommonROB();
        wResourceObjectBlockFlag1A4D70 = 0;
    }

    return result;
}

// Address: 0x0005A27C
// Address: 0x0005A27C
void BuildWeaponSphereChain(ItemRecord *pvItem)
{
    LOG_INCOMPLETE_FUNCTION()

    WeaponSphereRecord *pvSphere;
    int iSphereStep;
    int iSpherePosition;
    int iSphereCount;

    if (pvItem->iModelLength == 0)
    {
        pvItem->iWeaponSphereCount = 0;
        pvItem->pvWeaponSphereChain = NULL;
        return;
    }

    iSpherePosition = (pvItem->iModelLength - 2 * iWeaponSphereSize1A4219) << WEAPON_SPHERE_LENGTH_SCALE;
    iSphereStep = 3 * ((iWeaponSphereSize1A4219 << WEAPON_SPHERE_COUNT_SCALE) >> WEAPON_SPHERE_STEP_SCALE);
    if (iSphereStep < WEAPON_SPHERE_STEP_FLOOR)
    {
        iSphereStep = WEAPON_SPHERE_STEP_FLOOR;
    }

    iSphereCount = ((pvItem->iModelLength - 2 * iWeaponSphereSize1A4219) << WEAPON_SPHERE_COUNT_SCALE)
        / iSphereStep;
    if (iSphereCount < WEAPON_SPHERE_COUNT_FLOOR)
    {
        iSphereCount = WEAPON_SPHERE_COUNT_FLOOR;
    }
    pvItem->iWeaponSphereCount = (int16_t)iSphereCount;

    pvItem->pvWeaponSphereChain = AllocateMemory(WEAPON_SPHERE_RECORD_SIZE * iSphereCount);

    iSpherePosition = -iSpherePosition;
    pvSphere = (WeaponSphereRecord *)pvItem->pvWeaponSphereChain;
    for (int iSphere = 0; iSphere < iSphereCount; iSphere++)
    {
        pvSphere->bType = 2;
        pvSphere->bUnknown2 = 0;
        pvSphere->bUnknown1 = pvSphere->bUnknown2;
        pvSphere->iUnknown7 = 0;
        pvSphere->iUnknown3 = pvSphere->iUnknown7;
        pvSphere->iPosition = (int16_t)(iSpherePosition >> WEAPON_SPHERE_LENGTH_SCALE);
        iSpherePosition += iSphereStep;
        pvSphere->iSize = (int16_t)iWeaponSphereSize1A4219;

        pvSphere = (WeaponSphereRecord *)((char *)pvSphere + WEAPON_SPHERE_RECORD_SIZE);
    }
}

// Address: 0x00059D67
void CloseItemSystem()
{
    LOG_INCOMPLETE_FUNCTION()

    ItemRecord *pvItem;
    ItemRecord *pvNextItem;

    Log("GENERAL.LOG", "CloseItemSystem() Entry");

    if (bItemSystemOpen1A420D == FALSE)
    {
        Log("GENERAL.LOG", "CloseItemSystem() Exit, item system is already closed");
        return;
    }

    for (pvItem = pvItemChain1A41FD; pvItem != NULL; pvItem = pvNextItem)
    {
        pvNextItem = pvItem->pNext;
        if (pvItem->ppAddItem != NULL)
        {
            FreeMemory(pvItem->ppAddItem);
        }
        if (pvItem->ppDropUseItem != NULL)
        {
            FreeMemory(pvItem->ppDropUseItem);
        }
        if (pvItem->ppDropAddItem != NULL)
        {
            FreeMemory(pvItem->ppDropAddItem);
        }
        if (pvItem->ppRemoveDropItem != NULL)
        {
            FreeMemory(pvItem->ppRemoveDropItem);
        }
        if (pvItem->ppRequiredItem != NULL)
        {
            FreeMemory(pvItem->ppRequiredItem);
        }
        if (pvItem->pvWeaponSphereChain != NULL)
        {
            FreeMemory(pvItem->pvWeaponSphereChain);
        }
        FreeMemory(pvItem);
    }

    if (pItemBitmap1A4205 != NULL)
    {
        FreeLinkedChain(pItemBitmap1A4205);
    }
    if (pItemSelectedBitmap1A4209 != NULL)
    {
        FreeLinkedChain(pItemSelectedBitmap1A4209);
    }

    pvItemChain1A41FD = NULL;
    iItemCount1A4201 = 0;
    pItemBitmap1A4205 = NULL;
    pItemSelectedBitmap1A4209 = NULL;
    bItemSystemOpen1A420D = FALSE;
    pvActiveItem1A4211 = NULL;
    perhaps_dwItemToggle1A4D92 = 0;
    perhaps_dwItemFlag1EA9E8 = 0;
    pvRtxEntry1A4231 = NULL;

    Log("GENERAL.LOG", "CloseItemSystem() Exit");
}

// Address: 0x0005A4C1
// Address: 0x0005A4C1
intptr_t RemoveItem(ObjectRecord *pvObject, int iItemKey)
{
    LOG_INCOMPLETE_FUNCTION()

    ItemRecord *pvItem;

    (void)pvObject;

    if (bItemSystemOpen1A420D == 0)
    {
        return FALSE;
    }

    pvItem = Finditem(iItemKey);

    if (pvItem == NULL)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "item.c");
        SysExit(179);
        return FALSE;
    }

    pvItem->iPlayerTotal = 0;

    return FALSE;
}

// Address: 0x0005A83F
int Checkrequireditems(ItemRecord *pvItem)
{
    LOG_INCOMPLETE_FUNCTION()

    ItemRecord *pvRequiredItem;
    int iIndex;

    if (bItemSystemOpen1A420D == FALSE)
    {
        return FALSE;
    }

    for (iIndex = 0; iIndex < pvItem->iRequiredItemCount; iIndex++)
    {
        pvRequiredItem = (ItemRecord *)pvItem->ppRequiredItem[iIndex];
        if (pvRequiredItem != NULL)
        {
            if (pvRequiredItem->iPlayerTotal == 0)
            {
                return FALSE;
            }
            if (Checkrequireditems(pvRequiredItem) == 0)
            {
                return FALSE;
            }
        }
    }

    return TRUE;
}

// Address: 0x0005A8D6
void Clearremovedropitems(ItemRecord *pvItem)
{
    LOG_INCOMPLETE_FUNCTION()

    ItemRecord *pvRemoveDropItem;
    int iIndex;

    if (bItemSystemOpen1A420D == FALSE || pvItem->iPlayerTotal == 0)
    {
        return;
    }

    for (iIndex = 0; iIndex < pvItem->iRemoveDropItemCount; iIndex++)
    {
        pvRemoveDropItem = (ItemRecord *)pvItem->ppRemoveDropItem[iIndex];
        if (pvRemoveDropItem != NULL)
        {
            Clearremovedropitems(pvRemoveDropItem);
            pvRemoveDropItem->iPlayerTotal = 0;
        }
    }
}

// Address: 0x0005A94B
void Dropdropuseitems(ItemRecord *pvItem)
{
    LOG_INCOMPLETE_FUNCTION()

    ItemRecord *pvDropUseItem;
    int iIndex;

    if (bItemSystemOpen1A420D == FALSE)
    {
        return;
    }

    for (iIndex = 0; iIndex < pvItem->iDropUseItemCount; iIndex++)
    {
        pvDropUseItem = (ItemRecord *)pvItem->ppDropUseItem[iIndex];
        if (pvDropUseItem != NULL)
        {
            DropItem(NULL, pvDropUseItem->iItemNumber, 1);
        }
    }
}

// Address: 0x0005A9B7
void Dropadditems(ItemRecord *pvItem)
{
    LOG_INCOMPLETE_FUNCTION()

    ItemRecord *pvDropAddItem;
    int iIndex;

    if (bItemSystemOpen1A420D == FALSE)
    {
        return;
    }

    for (iIndex = 0; iIndex < pvItem->iDropAddItemCount; iIndex++)
    {
        pvDropAddItem = (ItemRecord *)pvItem->ppDropAddItem[iIndex];
        if (pvDropAddItem != NULL)
        {
            DropItem(NULL, pvDropAddItem->iItemNumber, 1);
        }
    }
}

// Address: 0x0005AA23
void Addadditems(ItemRecord *pvItem)
{
    LOG_INCOMPLETE_FUNCTION()

    ItemRecord *pvAddItem;
    int iIndex;

    if (bItemSystemOpen1A420D == FALSE)
    {
        return;
    }

    for (iIndex = 0; iIndex < pvItem->iAddItemCount; iIndex++)
    {
        pvAddItem = (ItemRecord *)pvItem->ppAddItem[iIndex];
        if (pvAddItem != NULL)
        {
            AddItem(NULL, pvAddItem->iItemNumber, 1);
        }
    }
}

// Address: 0x0005AA8F
intptr_t AddItem(ObjectRecord *pvObject, int iItemKey, int iCount)
{
    LOG_INCOMPLETE_FUNCTION()

    ItemRecord *pvItem;
    int iAvailableCount;

    Log("GENERAL.LOG", "FindItem( 0x%p, %d, %d ) Entry", pvObject, iItemKey, iCount);

    if (bItemSystemOpen1A420D == FALSE)
    {
        return 0;
    }

    pvItem = Finditem(iItemKey);
    if (pvItem == NULL)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "item.c");
        SysExit(179);

        return 0;
    }

    iAvailableCount = pvItem->iTotal - pvItem->iPlayerTotal;
    if (iCount > iAvailableCount)
    {
        iCount = iAvailableCount;
    }
    if (pvItem->iPlayerTotal + iCount > pvItem->iPlayerMax)
    {
        iCount = pvItem->iPlayerMax - pvItem->iPlayerTotal;
    }

    if (iCount > 0 && Checkrequireditems(pvItem) != 0)
    {
        Dropadditems(pvItem);
        Addadditems(pvItem);
        Selectplayerweapon();
        pvItem->iPlayerTotal += iCount;
        Log("GENERAL.LOG", "FindItem( 0x%p, %d, %d ) Entry", pvObject, iItemKey, iCount);
    }

    return 0;
}

// Address: 0x0005ABC0
intptr_t subitem(ObjectRecord *pvObject, int iItemKey, int iAmount)
{
    LOG_INCOMPLETE_FUNCTION()

    ItemRecord *pvItem;

    (void)pvObject;

    if (bItemSystemOpen1A420D == FALSE)
    {
        return 0;
    }

    pvItem = Finditem(iItemKey);
    if (pvItem == NULL)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "item.c");
        SysExit(179);

        return 0;
    }

    if (iAmount < 0)
    {
        iAmount = abs(iAmount);
    }
    if (iAmount > pvItem->iPlayerTotal)
    {
        iAmount = pvItem->iPlayerTotal;
    }
    pvItem->iPlayerTotal -= iAmount;

    return 0;
}

// Address: 0x0005AC66
intptr_t DropItem(ObjectRecord *pvObject, int iItemKey, int iCount)
{
    LOG_INCOMPLETE_FUNCTION()

    ItemRecord *pvItem;

    if (bItemSystemOpen1A420D == FALSE || iCount <= 0)
    {
        return 0;
    }

    pvItem = Finditem(iItemKey);
    if (pvItem == NULL)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "item.c");
        SysExit(179);

        return 0;
    }

    if (iCount > pvItem->iPlayerTotal)
    {
        iCount = pvItem->iPlayerTotal;
    }
    pvItem->iPlayerTotal -= iCount;
    if ((pvItem->iFlags & 1) != 0)
    {
        pvItem->iPlayerTotal = 0;
    }
    Clearremovedropitems(pvItem);

    return 0;
}

// Address: 0x0005D3E6
ItemRecord *GetPlayerItemChain()
{
    LOG_INCOMPLETE_FUNCTION()

    if (bItemSystemOpen1A420D == 0)
    {
        return &recItem1EA9EC;
    }
    if (pvPlayerObject->pvFamily->Flags.bPlayerSheathed == 1)
    {
        return &recItem1EA9EC;
    }

    return pvItemChain1A41FD;
}

// Address: 0x0005D434
void Selectplayerweapon()
{
    LOG_INCOMPLETE_FUNCTION()

    ItemRecord *pvItem;
    ItemRecord *pvCarriedItem;

    if (pvActiveItem1A4211 != NULL)
    {
        return;
    }

    pvItem = Finditem(1);
    if (pvItem != NULL)
    {
        pvActiveItem1A4211 = pvItem;
        pvPlayerObject->pvFamily->Flags.bWeaponItemKey = 1;

        return;
    }

    pvCarriedItem = NULL;
    for (pvItem = pvItemChain1A41FD; pvItem != NULL; pvItem = pvItem->pNext)
    {
        if (pvItem->iPlayerTotal == 0)
        {
            continue;
        }
        if (pvItem->iType == 1)
        {
            pvActiveItem1A4211 = pvItem;
            pvPlayerObject->pvFamily->Flags.bWeaponItemKey = (unsigned char)pvItem->iItemNumber;

            return;
        }
        if (pvCarriedItem == NULL)
        {
            pvCarriedItem = pvItem;
        }
    }

    if (pvCarriedItem != NULL)
    {
        pvActiveItem1A4211 = pvCarriedItem;
        pvPlayerObject->pvFamily->Flags.bWeaponItemKey = (unsigned char)pvCarriedItem->iItemNumber;
    }
}

// Address: 0x0005C009
void DrawSword(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    if (pvObject == pvPlayerObject)
    {
        if (pvObject->pvFamily->Flags.bPlayerSheathed == 1)
        {
            return;
        }
    }

    if (bItemSystemOpen1A420D == FALSE || pvObject == NULL)
    {
        return;
    }
    if (pvObject->pvAiAnimation == NULL)
    {
        return;
    }
    if (bShellOpen1A6448 != FALSE)
    {
        return;
    }
    if (pvObject->pvGateRecord != NULL)
    {
        return;
    }
    if (IsBouncing(pvObject) != 0)
    {
        return;
    }
    if (IsDrawingOrSheathing(pvObject) != 0)
    {
        return;
    }
    if (IsHoldingWeapon(pvObject) != 0)
    {
        return;
    }
    if (pvObject->bFallFlag != 0)
    {
        return;
    }
    if (pvObject->bJumpState != 0)
    {
        return;
    }
    if (pvObject->bWeaponState == WEAPON_STATE_UNKNOWN_15)
    {
        return;
    }

    if (pvObject->bTorchItemKey != 0)
    {
        HandOverWeapon(pvObject);
        return;
    }

    if (IsCombatCapable(pvObject) == 0)
    {
        HandOverWeapon(pvObject);
        return;
    }

    if (IsOnEdge(pvObject) != 0)
    {
        return;
    }
    if (IsInDeepWater(pvObject) != 0)
    {
        return;
    }

    pvObject->bWeaponState = WEAPON_STATE_DRAWING;
    nop_386A3(pvObject, 0x18);
    if (pvObject == pvPlayerObject)
    {
        SetDialogWeaponDrawnFlag(pvObject, 1);
    }
}

// Address: 0x0005C276
// Address: 0x0005C276
void HandOverWeapon(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    AiAnimationRecord *pvAnimation = pvObject->pvAiAnimation;

    if (pvObject == pvPlayerObject && pvAnimation != NULL
        && (pvAnimation->iCurrentAnimation == ANIM_SHEATH_SWORD
            || pvAnimation->iCurrentAnimation == ANIM_DRAW_SWORD))
    {
        SetAiAnimation(pvObject, pvObject->iAnimationGroup, FALSE);
    }

    if (pvObject->bWeaponState == WEAPON_STATE_SHEATHING
        || pvObject->bWeaponState == WEAPON_STATE_DRAWING)
    {
        pvObject->bWeaponState = 0;
        pvObject->bWeaponStateNext = 0;
    }

    if (pvObject->bWeaponDrawn != 0)
    {
        pvObject->bWeaponDrawn = 0;
        if (pvObject == pvPlayerObject)
        {
            perhaps_iPlayerFrameTimer1A4DBD = 25;
        }
        SetDialogWeaponDrawnFlag(pvObject, 0);
    }
}

// Address: 0x0005A3D6
ItemRecord *Finditem(int iItemKey)
{
    LOG_INCOMPLETE_FUNCTION()

    ItemRecord *pvItem;

    if (bItemSystemOpen1A420D == FALSE)
    {
        return NULL;
    }

    for (pvItem = pvItemChain1A41FD; pvItem != NULL; pvItem = pvItem->pNext)
    {
        if (pvItem->iItemNumber == iItemKey)
        {
            return pvItem;
        }
        if (pvItem->iItemNumber > iItemKey)
        {
            return NULL;
        }
    }

    return NULL;
}

// Address: 0x0005A44B
intptr_t HaveItem(ObjectRecord *pvObject, int iItemKey)
{
    LOG_INCOMPLETE_FUNCTION()

    ItemRecord *pvItem;

    if (bItemSystemOpen1A420D == FALSE)
    {
        return 0;
    }

    pvItem = Finditem(iItemKey);
    if (pvItem != NULL)
    {
        return pvItem->iPlayerTotal;
    }

    dwSourceCodeLineNumber = __LINE__;
    strcpy(strSourceCodeFile, "item.c");
    SysExit(179);

    return 0;
}

// Address: 0x0005A53F
// Address: 0x0005A53F
intptr_t itemused(ObjectRecord *pvObject, int iItemKey)
{
    LOG_INCOMPLETE_FUNCTION()

    ItemRecord *pvItem;

    (void)pvObject;

    if (bItemSystemOpen1A420D == FALSE)
    {
        return FALSE;
    }

    pvItem = Finditem(iItemKey);
    if (pvItem != NULL)
    {
        return pvItem->iUseCount;
    }

    dwSourceCodeLineNumber = __LINE__;
    strcpy(strSourceCodeFile, "item.c");
    SysExit(179);

    return FALSE;
}

// Address: 0x0005A5B5
// Address: 0x0005A5B5
intptr_t pushitem(ObjectRecord *pvObject, int iItemKey, int iCount)
{
    LOG_INCOMPLETE_FUNCTION()

    ItemRecord *pvItem;

    (void)pvObject;

    if (bItemSystemOpen1A420D == FALSE)
    {
        return FALSE;
    }

    pvItem = Finditem(iItemKey);
    if (pvItem == NULL)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "item.c");
        SysExit(179);
        return FALSE;
    }

    if (pvItem->bPushed == FALSE)
    {
        pvItem->bPushed = TRUE;
        pvItem->iPushedPlayerTotal = pvItem->iPlayerTotal;
    }
    pvItem->iPlayerTotal = iCount;

    return pvItem->iPlayerTotal;
}

// Address: 0x0005A65D
// Address: 0x0005A65D
intptr_t popitem(ObjectRecord *pvObject, int iItemKey)
{
    LOG_INCOMPLETE_FUNCTION()

    ItemRecord *pvItem;

    (void)pvObject;

    if (bItemSystemOpen1A420D == FALSE)
    {
        return FALSE;
    }

    pvItem = Finditem(iItemKey);
    if (pvItem == NULL)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "item.c");
        SysExit(179);
        return FALSE;
    }

    if (pvItem->bPushed != FALSE)
    {
        pvItem->bPushed = FALSE;
        pvItem->iPlayerTotal = pvItem->iPushedPlayerTotal;
    }

    return pvItem->iPlayerTotal;
}

// Address: 0x0005A6F8
// Address: 0x0005A6F8
intptr_t pushallitems(ObjectRecord *pvObject, int iCount)
{
    LOG_INCOMPLETE_FUNCTION()

    int iItemKey;

    if (bItemSystemOpen1A420D != FALSE)
    {
        for (iItemKey = 0; iItemKey < iItemCount1A4201; iItemKey++)
        {
            pushitem(pvObject, iItemKey, iCount);
        }
    }

    return FALSE;
}

// Address: 0x0005A75B
// Address: 0x0005A75B
intptr_t popallitems(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    int iItemKey;

    if (bItemSystemOpen1A420D != FALSE)
    {
        for (iItemKey = 0; iItemKey < iItemCount1A4201; iItemKey++)
        {
            popitem(pvObject, iItemKey);
        }
        Selectplayerweapon();
    }

    return FALSE;
}

// Address: 0x0005A7BF
// Address: 0x0005A7BF
intptr_t dropallitems(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    int iItemKey;
    int iCount;

    if (bItemSystemOpen1A420D != FALSE)
    {
        for (iItemKey = 0; iItemKey < iItemCount1A4201; iItemKey++)
        {
            iCount = (int)HaveItem(pvObject, iItemKey);
            if (iCount != 0)
            {
                DropItem(pvObject, iItemKey, iCount);
            }
        }
        pvActiveItem1A4211 = NULL;
    }

    return FALSE;
}

// Address: 0x0005AD1C
intptr_t ActiveItem(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    if (bItemSystemOpen1A420D != FALSE && pvActiveItem1A4211 != NULL && pvObject != NULL)
    {
        return pvActiveItem1A4211->iItemNumber;
    }

    return 0;
}

// Address: 0x0005C9A4
intptr_t SelectItem(ObjectRecord *pvObject, int iItemKey)
{
    LOG_INCOMPLETE_FUNCTION()

    ItemRecord *pvItem;

    Log("GENERAL.LOG", "SelectItem( %p, %d ) Entry", pvObject, iItemKey);

    pvItem = Finditem(iItemKey);
    if (pvItem != NULL)
    {
        pvActiveItem1A4211 = pvItem;
        Log("GENERAL.LOG", "SelectItem( %p, %d ) Exit", pvObject, iItemKey);
    }
    else
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "item.c");
        SysExit(179);
    }

    return 0;
}

// Address: 0x0005C18B
void SheathSword(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    CombatRecord *pvCombat;

    if (bItemSystemOpen1A420D == FALSE || pvObject == NULL)
    {
        return;
    }
    if (pvObject->pvAiAnimation == NULL)
    {
        return;
    }

    pvCombat = pvObject->pvCombat;
    if (pvCombat == NULL || bShellOpen1A6448 != FALSE)
    {
        return;
    }
    if (pvCombat->iWeaponTimer != 0)
    {
        return;
    }
    if (IsBouncing(pvObject) != 0)
    {
        return;
    }
    if (IsDrawingOrSheathing(pvObject) != 0)
    {
        return;
    }
    if (IsHoldingWeapon(pvObject) == 0)
    {
        return;
    }

    pvObject->bWeaponState = WEAPON_STATE_SHEATHING;
    pvObject->bWeaponStateNext = 0;
    if (pvObject == pvPlayerObject)
    {
        perhaps_iPlayerFrameTimer1A4DBD = 25;
    }
    SetDialogWeaponDrawnFlag(pvObject, 0);
    pvCombat->iWeaponTimer = COMBAT_WEAPON_TIMER_SHEATHING;
    if (pvObject == pvPlayerObject)
    {
        ForceCameraMode(CAMERA_MODE_DEFAULT);
    }
}

// Address: 0x0005C6F9
ResourceSubBlock *GetWeaponHandModelBlock(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    ItemRecord *pvItem;
    int iWeaponItemKey;

    if (bItemSystemOpen1A420D == FALSE || pvObject == NULL)
    {
        return NULL;
    }
    if (pvObject->pvAiAnimation == NULL)
    {
        return NULL;
    }
    if (bShellOpen1A6448 != FALSE)
    {
        return NULL;
    }
    if (IsCombatCapable(pvObject) == 0)
    {
        return NULL;
    }

    iWeaponItemKey = pvObject->pvFamily->Flags.bWeaponItemKey;
    if (iWeaponItemKey == 0)
    {
        return NULL;
    }

    pvItem = Finditem(iWeaponItemKey);
    if (pvItem == NULL)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "item.c");
        SysExit(179);
        return NULL;
    }

    if (pvItem->iType != 1)
    {
        return NULL;
    }

    return pvItem->pvHandModelBlock;
}

// Address: 0x0005C7DA
void CheckPlayerWeapon(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    ItemRecord *pvItem;
    int iItemKey;

    if (bItemSystemOpen1A420D == FALSE || pvObject == NULL)
    {
        return;
    }

    pvObject = pvPlayerObject;

    iItemKey = pvObject->pvFamily->Flags.bWeaponItemKey;
    pvItem = Finditem(iItemKey);
    if (bItemSystemOpen1A420D != FALSE && pvObject->pvAiAnimation != NULL && bShellOpen1A6448 == FALSE
        && iItemKey != 0 && pvItem != NULL
        && pvItem->iType == 1 && pvItem->iPlayerTotal > 0)
    {
        return;
    }

    pvObject->pvFamily->Flags.bWeaponItemKey = 0;
    HandOverWeapon(pvObject);
}

// Address: 0x0005C887
// Address: 0x0005C887
intptr_t handitem(ObjectRecord *pvObject, int iItemKey)
{
    LOG_INCOMPLETE_FUNCTION()

    ItemRecord *pvItem;

    Log("GENERAL.LOG", "HandItem( %p, %d ) Entry", pvObject, iItemKey);

    if (IsInDeepWater(pvObject) != 0 || IsOnEdge(pvObject) != 0 || IsInAir(pvObject) != 0
        || IsHoldingWeapon(pvObject) != 0 || bItemSystemOpen1A420D == FALSE || pvObject == NULL
        || bShellOpen1A6448 != FALSE)
    {
        Log("GENERAL.LOG", "HandItem( %p, %d ) Exit, can't hold hand item", pvObject, iItemKey);
        return FALSE;
    }

    pvItem = Finditem(iItemKey);
    if (pvItem == NULL)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "item.c");
        SysExit(179);

        return FALSE;
    }

    pvObject->bTorchItemKey = (unsigned char)iItemKey;
    Log("GENERAL.LOG", "HandItem( %p, %d ) Exit, hand item held", pvObject, iItemKey);

    return FALSE;
}

// Address: 0x0005CA46
void LightTorch(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    AiAnimationRecord *pvAnimation;

    if (bItemSystemOpen1A420D == FALSE || pvObject == NULL)
    {
        return;
    }

    pvAnimation = pvObject->pvAiAnimation;
    if (pvAnimation == NULL)
    {
        return;
    }
    if (pvAnimation->rgpAnimationGroup[ANIM_LIGHT_TORCH] == NULL)
    {
        return;
    }
    if (bShellOpen1A6448 != FALSE)
    {
        return;
    }
    if (IsInWater(pvObject) != 0)
    {
        return;
    }
    if (IsBouncing(pvObject) != 0)
    {
        return;
    }
    if (pvObject->bTorchBurn != 0)
    {
        return;
    }
    if (IsLightingOrUnlighting(pvObject) != 0)
    {
        return;
    }
    if (IsDrawingOrSheathing(pvObject) != 0)
    {
        return;
    }
    if (IsHoldingWeapon(pvObject) != 0)
    {
        return;
    }
    if (pvObject->bFallFlag != 0)
    {
        return;
    }
    if (pvObject->bJumpState != 0)
    {
        return;
    }
    if (pvObject->bWeaponState == WEAPON_STATE_UNKNOWN_15)
    {
        return;
    }
    if (IsOnEdge(pvObject) != 0)
    {
        return;
    }
    if (IsInDeepWater(pvObject) != 0)
    {
        return;
    }

    PlayAnimation(pvObject, ANIM_LIGHT_TORCH, FALSE);
    pvObject->bWeaponState = WEAPON_STATE_LIGHTING_TORCH;
    pvObject->bWeaponStateNext = 0;
    iTorchLightTextureIndex1A6F4E = LoadFlatPaletteTexture(0xB000);
}

// Address: 0x0005CBAB
void UnlightTorch(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    AiAnimationRecord *pvAnimation;

    if (bItemSystemOpen1A420D == FALSE || pvObject == NULL)
    {
        return;
    }

    pvAnimation = pvObject->pvAiAnimation;
    if (pvAnimation == NULL)
    {
        return;
    }
    if (pvAnimation->rgpAnimationGroup[ANIM_UNLIGHT_TORCH] == NULL)
    {
        return;
    }
    if (bShellOpen1A6448 != FALSE)
    {
        return;
    }
    if (IsBouncing(pvObject) != 0)
    {
        return;
    }
    if (IsLightingOrUnlighting(pvObject) != 0)
    {
        return;
    }
    if (IsDrawingOrSheathing(pvObject) != 0)
    {
        return;
    }

    PlayAnimation(pvObject, ANIM_UNLIGHT_TORCH, FALSE);
    pvObject->bWeaponState = WEAPON_STATE_UNLIGHTING_TORCH;
    pvObject->bWeaponStateNext = 0;
    iTorchLightTextureIndex1A6F4E = -1;
}

// Address: 0x0005D327
// Address: 0x0005D327
void RunTorchFlameSound(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    int *piPosition = GetMapPositionBlock(pvObject);
    int iPan = GetSoundPan(piPosition);
    int iVolumeOffset = GetSoundVolume(piPosition, -40);

    if (IsUnlightingTorch(pvObject) == 0 && pvObject->bTorchBurn != 0)
    {
        if (GetSoundStatus(iHandle1A38A5) == SMP_DONE)
        {
            iHandle1A38A5 = GetSoundEffectHandle(TORCH_FLAME_SOUND_EFFECT_NUMBER, 0, iVolumeOffset, iPan);
            SetSampleHandleUserData(iHandle1A38A5, 0, (intptr_t)pvObject);
        }

        SetSampleVolume(iHandle1A38A5, iVolumeOffset);
        SetSamplePan(iHandle1A38A5, iPan);
    }
}

// Address: 0x001EA9D4
int iUnknown1EA9D4;

// Address: 0x001EA9D8
int iRopeSegmentHeight1EA9D8;

// Address: 0x001EA9DC
static AnimationRecord *pvModelAnimationRecord1EA9DC;

// Address: 0x0005D169
void SyncCharacterWeaponItemKey(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    ItemRecord *pvItem;
    int iItemKey;

    if (bItemSystemOpen1A420D != 0 && pvObject != NULL && pvObject->pvAiAnimation != NULL
        && bShellOpen1A6448 == 0)
    {
        iItemKey = pvObject->pvFamily->Flags.bWeaponItemKey;
        pvItem = Finditem(iItemKey);

        if (iItemKey != 0 && pvItem != NULL && pvItem->iType == 1)
        {
            pvObject->bTorchItemKey = 0;
            pvObject->bWeaponDrawn = TRUE;

            if (pvObject->bWeaponState == WEAPON_STATE_SHEATHING
                || pvObject->bWeaponState == WEAPON_STATE_DRAWING)
            {
                pvObject->bWeaponState = 0;
            }
        }
        else
        {
            pvObject->pvFamily->Flags.bCombatCapable = 0;
            pvObject->pvFamily->Flags.bWeaponItemKey = 0;
            pvObject->bWeaponDrawn = FALSE;
        }
    }
}

// Address: 0x0005C343
void UseItem(ObjectRecord *pvObject, int iItemKey)
{
    LOG_INCOMPLETE_FUNCTION()

    ItemRecord *pvItem;
    int iCountBefore;

    if (GetPlayerLockoutFlag() == 1 || IsOnEdge(pvPlayerObject) != 0 || bUseItemInProgress1A4215 != 0)
    {
        return;
    }

    bUseItemInProgress1A4215 = TRUE;

    if (bItemSystemOpen1A420D == 0 || pvObject == NULL || bShellOpen1A6448 != 0)
    {
        return;
    }

    if (pvObject != pvPlayerObject)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "item.c");
        SysExit(188);
        return;
    }

    if (IsInDeepWater(pvObject) != 0 || IsHoldingWeapon(pvObject) == 1
        || IsLightingOrUnlighting(pvObject) != 0)
    {
        return;
    }

    if (pvObject->bTorchBurn != 0)
    {
        UnlightTorch(pvObject);
        return;
    }

    pvItem = Finditem(iItemKey);
    if (pvItem == NULL)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "item.c");
        SysExit(179);
        return;
    }

    if (pvItem->iPlayerTotal <= 0)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "item.c");
        SysExit(187);
        return;
    }

    if (iItemKey != 0)
    {
        if (pvItem->iType == 1)
        {
            pvObject->pvFamily->Flags.bWeaponItemKey = (unsigned char)iItemKey;
            DrawSword(pvObject);
            if (pvObject->bWeaponState != WEAPON_STATE_DRAWING)
            {
                return;
            }
        }
        else if (pvItem->iType == 3)
        {
            if (pvObject->bTorchBurn != 0)
            {
                UnlightTorch(pvObject);
            }
            else
            {
                LightTorch(pvObject);
            }

            if (pvObject->bWeaponState != WEAPON_STATE_LIGHTING_TORCH)
            {
                return;
            }

            pvObject->bTorchItemKey = (unsigned char)iItemKey;
        }
        else if (pvItem->iItemNumber == 83)
        {
            wMapScreenRequest1AF22C = 1;
        }
    }
    else
    {
        perhaps_dwItemToggle1A4D92 = (perhaps_dwItemToggle1A4D92 + 1) & 1;
    }

    if (pvItem->strUseScriptName[0] != '\0'
        && (pvItem->iScriptInstanceNumber <= 0
            || CountShellsMatchingPath(pvItem->strUseScriptName) < pvItem->iScriptInstanceNumber))
    {
        OpenShell(pvObject, pvItem->strUseScriptName);
    }

    iCountBefore = pvItem->iPlayerTotal;
    Dropdropuseitems(pvItem);
    if (pvItem->iPlayerTotal != iCountBefore && (pvItem->iFlags & 2) != 0)
    {
        DropItem(NULL, iItemKey, 1);
    }

    if ((pvItem->iFlags & 4) != 0)
    {
        pvItem->iPlayerTotal = 0;
    }

    pvItem->iUseCount++;
}

// Address: 0x0005B176
static ItemRecord *SelectPreviousItem(ItemRecord *pvItem)
{
    LOG_INCOMPLETE_FUNCTION()

    ItemRecord *pvWalkItem = pvItem;

    while (1)
    {
        pvWalkItem = (ItemRecord *)pvWalkItem->ppLast;
        if (pvWalkItem == pvItem)
        {
            break;
        }
        if (pvWalkItem == NULL)
        {
            pvWalkItem = Finditem(iItemCount1A4201);
        }
        if (pvWalkItem->bHide == 0 && pvWalkItem->iPlayerTotal != 0)
        {
            return pvWalkItem;
        }
    }

    return pvWalkItem;
}

// Address: 0x0005B1E1
static ItemRecord *SelectNextItem(ItemRecord *pvItem)
{
    LOG_INCOMPLETE_FUNCTION()

    ItemRecord *pvWalkItem = pvItem;

    while (1)
    {
        pvWalkItem = pvWalkItem->pNext;
        if (pvWalkItem == pvItem)
        {
            break;
        }
        if (pvWalkItem == NULL)
        {
            pvWalkItem = pvItemChain1A41FD;
        }
        if (pvWalkItem->bHide == 0 && pvWalkItem->iPlayerTotal != 0)
        {
            return pvWalkItem;
        }
    }

    return pvWalkItem;
}

// Address: 0x0005B176
static ItemRecord *SelectPreviousItem(ItemRecord *pvItem);

// Address: 0x0005B1E1
static ItemRecord *SelectNextItem(ItemRecord *pvItem);

// Address: 0x0005AD6A
void ItemSystem()
{
    LOG_INCOMPLETE_FUNCTION()

    ItemRecord *pvItem;
    RtxEntry *pvRtxEntry;
    IntPointXY recPickup;

    if (pvRtxEntry1A4231 == NULL)
    {
        perhaps_dwItemFlag1EA9E8 = 0;
    }

    if (pvActiveItem1A4211 != NULL)
    {
        if (pvActiveItem1A4211->iPlayerTotal <= 0)
        {
            pvActiveItem1A4211 = SelectNextItem(pvActiveItem1A4211);
            if (pvActiveItem1A4211 == NULL || pvActiveItem1A4211->iPlayerTotal <= 0)
            {
                pvActiveItem1A4211 = NULL;
            }
        }
    }

    if (recControlKeys1AF260.iCommandKeyDState == 0)
    {
        bUseItemInProgress1A4215 = 0;
    }

    if (GetPlayerLockoutFlag() == 1)
    {
        return;
    }

    if (dwActivateCooldown1EA9E4 != 0)
    {
        if (dwActivateCooldown1EA9E4 >= recFrameRateState1A461C.iFrameStep)
        {
            dwActivateCooldown1EA9E4 -= recFrameRateState1A461C.iFrameStep;
        }
        else
        {
            dwActivateCooldown1EA9E4 = 0;
        }
        return;
    }

    if (perhaps_dwItemFlag1EA9E8 != 0)
    {
        if (perhaps_dwItemFlag1EA9E8 >= recFrameRateState1A461C.iFrameStep)
        {
            perhaps_dwItemFlag1EA9E8 -= recFrameRateState1A461C.iFrameStep;
        }
        else
        {
            perhaps_dwItemFlag1EA9E8 = 0;
        }
    }
    else if (pvRtxEntry1A4231 != NULL)
    {
        if (IsMenuOpen9AF2D() != 1 && pvPlayerObject->pvGateRecord == NULL
            && IsOnEdge(pvPlayerObject) == 0 && IsInDeepWater(pvPlayerObject) == 0
            && perhaps_bConsoleActive1A1E0B == 0)
        {
            PushTextState(pvRedSelFont, 1, 0, strTextBuffer200CB8);
            iSystemDisableText = 0;
            PrintTextAt(recSystemPickup1A4225.iXco, recSystemPickup1A4225.iTextYco, "%s",
                        pvRtxEntry1A4231->strText);
            PopTextState();
            pvRtxEntry1A4231 = NULL;
            iPlayerState1A387D = 1;
            if (recKeyboardData2055C0.rgKeyState[rgItemKeys1A41F7[1]] != 0 || recKeyboardData2055C0.recInputState.rgButtonEdge[5] != 0
                || recKeyboardData2055C0.rgKeyState[rgItemKeys1A41F7[0]] != 0 || recKeyboardData2055C0.recInputState.rgButtonEdge[7] != 0)
            {
                perhaps_dwItemFlag1EA9E8 = iGameRtxPickupOverrideTime;
            }
        }
        return;
    }

    iPlayerState1A387D = 0;

    if (pvPlayerObject->pvFamily->Flags.bPlayerSheathed == 1)
    {
        return;
    }
    if (bItemSystemOpen1A420D == 0)
    {
        return;
    }

    pvItem = pvActiveItem1A4211;
    if (pvItem == NULL)
    {
        return;
    }

    if (perhaps_bConsoleActive1A1E0B == 0)
    {
        if (pvItem->pvBitmapEntry != NULL)
        {
            pvTextBuffer2006A0 = (char *)rgbShadowPalette201DB8;
            recPickup.iX = pvItem->pvBitmapEntry->wUnknown10 + recSystemPickup1A4225.iXco;
            recPickup.iY = pvItem->pvBitmapEntry->wUnknown12 + recSystemPickup1A4225.iYco;
            BlitBitmap((short)recPickup.iX, (short)recPickup.iY, pvItem->pvBitmapEntry);
            if (pvItem->iPlayerTotal > 1)
            {
                PushTextState(pvRedSelFont, 1, 0, strTextBuffer200CB8);
                iSystemDisableText = 0;
                PrintTextAt(recPickup.iX + pvItem->pvBitmapEntry->wWidth - ClampTextX(32),
                            recPickup.iY + ClampTextY(8), "%d", pvItem->iPlayerTotal);
                PopTextState();
            }
        }
        else if (pvItem->iPackedName != 0)
        {
            PushTextState(pvRedSelFont, 1, 0, strTextBuffer200CB8);
            iSystemDisableText = 0;
            recPickup.iX = recSystemPickup1A4225.iXco;
            recPickup.iY = recSystemPickup1A4225.iTextYco;
            pvRtxEntry = GetRtx(pvItem->iPackedName);
            PrintTextAt(recPickup.iX, recPickup.iY, "%s", pvRtxEntry->strText);
            PopTextState();
        }
    }

    if (IsHoldingWeapon(pvPlayerObject) != 1)
    {
        if (recKeyboardData2055C0.rgKeyState[rgItemKeys1A41F7[1]] != 0 || recKeyboardData2055C0.recInputState.rgButtonEdge[5] != 0)
        {
            recKeyboardData2055C0.rgKeyState[rgItemKeys1A41F7[1]] = 0;
            pvActiveItem1A4211 = SelectPreviousItem(pvActiveItem1A4211);
        }
        if (recKeyboardData2055C0.rgKeyState[rgItemKeys1A41F7[0]] != 0 || recKeyboardData2055C0.recInputState.rgButtonEdge[7] != 0)
        {
            recKeyboardData2055C0.rgKeyState[rgItemKeys1A41F7[0]] = 0;
            pvActiveItem1A4211 = SelectNextItem(pvActiveItem1A4211);
        }
    }
}

// Address: 0x0005B5A3
// Address: 0x0005B5A3
intptr_t displayhiltmodel(ObjectRecord *pvObject, char *strModelName, int iPositionOffsetX,
    int iPositionOffsetY, int iPositionOffsetZ)
{
    LOG_INCOMPLETE_FUNCTION()

    ResourceSubBlock *pvModelSubBlock;

    pvModelSubBlock = GetResourceSubBlockByName(strModelName);
    pvModelAnimationRecord1EA9DC = NULL;

    return BuildObjectModelAnimationRecord(pvObject, pvModelSubBlock, iPositionOffsetX, iPositionOffsetY,
        iPositionOffsetZ);
}

// Address: 0x0005B5F2
// Address: 0x0005B5F2
intptr_t displayhiltitem(ObjectRecord *pvObject, int iItemKey, int iPositionOffsetX, int iPositionOffsetY,
    int iPositionOffsetZ)
{
    LOG_INCOMPLETE_FUNCTION()

    ItemRecord *pvItem;

    pvModelAnimationRecord1EA9DC = NULL;

    pvItem = Finditem(iItemKey);
    if (pvItem == NULL)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "item.c");
        SysExit(179);
    }

    return BuildObjectModelAnimationRecord(pvObject, pvItem->pvGameModelBlock, iPositionOffsetX,
        iPositionOffsetY, iPositionOffsetZ);
}

// Address: 0x0005B673
int BuildObjectModelAnimationRecord(ObjectRecord *pvObject, ResourceSubBlock *pvModelSubBlock,
    int iPositionOffsetX, int iPositionOffsetY, int iPositionOffsetZ)
{
    LOG_INCOMPLETE_FUNCTION()

    AnimationRecord *pvAnimationRecord;
    IntPoint recFirstVertexPosition;
    IntPoint recSecondVertexPosition;
    IntPoint recModelAngles;

    pvModelAnimationRecord1EA9DC = NULL;
    if (pvModelSubBlock == NULL)
    {
        return 0;
    }
    if (pvObject == NULL)
    {
        return 0;
    }

    pvAnimationRecord = XngineNextAnimationRecord();
    pvModelAnimationRecord1EA9DC = pvAnimationRecord;
    if (pvAnimationRecord == NULL)
    {
        return 0;
    }

    pvAnimationRecord->pvSubBlock = pvModelSubBlock;

    recFirstVertexPosition = *GetCacheFrameVertexPosition(pvObject->wCharacterAnimationHandle, pvObject->wCharacterAnimationFrame,
        pvObject->wVertexIndex3);
    recSecondVertexPosition = *GetCacheFrameVertexPosition(pvObject->wCharacterAnimationHandle, pvObject->wCharacterAnimationFrame,
        pvObject->wVertexIndex4);

    recFirstVertexPosition.iX += iPositionOffsetX;
    recFirstVertexPosition.iY += iPositionOffsetY;
    recFirstVertexPosition.iZ += iPositionOffsetZ;
    recSecondVertexPosition.iX += iPositionOffsetX;
    recSecondVertexPosition.iY += iPositionOffsetY;
    recSecondVertexPosition.iZ += iPositionOffsetZ;

    RotateVectorByMatrix(&recFirstVertexPosition.iX, &recFirstVertexPosition.iY, &recFirstVertexPosition.iZ,
        pvObject->recAnimation.rgfltMatrix2C);
    RotateVectorByMatrix(&recSecondVertexPosition.iX, &recSecondVertexPosition.iY, &recSecondVertexPosition.iZ,
        pvObject->recAnimation.rgfltMatrix2C);

    recModelAngles = *GetAimingAngleTripleFromPositionPair(&recFirstVertexPosition, &recSecondVertexPosition);

    SetIdentityMatrix(pvAnimationRecord->rgfltMatrix2C);
    RotateMatrixY(pvAnimationRecord->rgfltMatrix2C, (-recModelAngles.iY) & 0x7FF);
    RotateMatrixX(pvAnimationRecord->rgfltMatrix2C, (512 - recModelAngles.iX) & 0x7FF);
    RotateMatrixZ(pvAnimationRecord->rgfltMatrix2C, (-pvObject->recAngle.iZ) & 0x7FF);

#if defined(PORTED)
    pvObject->recSpawnPosition201.iX = (int)nearbyintf(pvObject->recAnimation.recPosition.fltX * 256.0f + (float)recFirstVertexPosition.iX);
    pvObject->recSpawnPosition201.iY = (int)nearbyintf(pvObject->recAnimation.recPosition.fltY * 256.0f + (float)recFirstVertexPosition.iY);
    pvObject->recSpawnPosition201.iZ = (int)nearbyintf(pvObject->recAnimation.recPosition.fltZ * 256.0f + (float)recFirstVertexPosition.iZ);
#else
    pvObject->recSpawnPosition201.iX = (int)(pvObject->recAnimation.recPosition.fltX * 256.0f + (float)recFirstVertexPosition.iX);
    pvObject->recSpawnPosition201.iY = (int)(pvObject->recAnimation.recPosition.fltY * 256.0f + (float)recFirstVertexPosition.iY);
    pvObject->recSpawnPosition201.iZ = (int)(pvObject->recAnimation.recPosition.fltZ * 256.0f + (float)recFirstVertexPosition.iZ);
#endif

    pvObject->recSpawnAngles20D.iX = (recModelAngles.iX + 512) & 0x7FF;
    pvObject->recSpawnAngles20D.iY = recModelAngles.iY & 0x7FF;
    pvObject->recSpawnAngles20D.iZ = pvObject->recAngle.iZ & 0x7FF;

    pvAnimationRecord->recPosition.fltX = (float)(pvObject->recSpawnPosition201.iX >> 8);
    pvAnimationRecord->recPosition.fltY = (float)(pvObject->recSpawnPosition201.iY >> 8);
    pvAnimationRecord->recPosition.fltZ = (float)(pvObject->recSpawnPosition201.iZ >> 8);

    return 0;
}

// Address: 0x0005B246
// Address: 0x0005B246
intptr_t displayhandmodel(ObjectRecord *pvObject, char *strModelName, int iPositionOffsetX,
    int iPositionOffsetY, int iPositionOffsetZ)
{
    LOG_INCOMPLETE_FUNCTION()

    ResourceSubBlock *pvModelSubBlock;

    pvModelSubBlock = GetResourceSubBlockByName(strModelName);
    pvModelAnimationRecord1EA9DC = NULL;

    return BuildItemModelAnimationRecord(pvObject, pvModelSubBlock, iPositionOffsetX, iPositionOffsetY,
        iPositionOffsetZ);
}

// Address: 0x0005B295
// Address: 0x0005B295
intptr_t displayhanditem(ObjectRecord *pvObject, int iItemKey, int iPositionOffsetX, int iPositionOffsetY,
    int iPositionOffsetZ)
{
    LOG_INCOMPLETE_FUNCTION()

    ItemRecord *pvItem;

    pvItem = Finditem(iItemKey);
    if (pvItem == NULL)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "item.c");
        SysExit(179);
    }

    return BuildItemModelAnimationRecord(pvObject, pvItem->pvGameModelBlock, iPositionOffsetX,
        iPositionOffsetY, iPositionOffsetZ);
}

// Address: 0x0005B30C
int BuildItemModelAnimationRecord(ObjectRecord *pvObject, ResourceSubBlock *pvModelSubBlock,
    int iPositionOffsetX, int iPositionOffsetY, int iPositionOffsetZ)
{
    LOG_INCOMPLETE_FUNCTION()

    AnimationRecord *pvAnimationRecord;
    IntPoint recFirstVertexPosition;
    IntPoint recSecondVertexPosition;
    IntPoint recModelAngles;

    pvModelAnimationRecord1EA9DC = NULL;
    if (pvModelSubBlock == NULL)
    {
        return 0;
    }
    if (pvObject == NULL)
    {
        return 0;
    }

    pvAnimationRecord = XngineNextAnimationRecord();
    pvModelAnimationRecord1EA9DC = pvAnimationRecord;
    if (pvAnimationRecord == NULL)
    {
        return 0;
    }

    pvAnimationRecord->pvSubBlock = pvModelSubBlock;

    recFirstVertexPosition = *GetCacheFrameVertexPosition(pvObject->wCharacterAnimationHandle, pvObject->wCharacterAnimationFrame,
        pvObject->wVertexIndex);
    recSecondVertexPosition = *GetCacheFrameVertexPosition(pvObject->wCharacterAnimationHandle, pvObject->wCharacterAnimationFrame,
        pvObject->wVertexIndex2);

    recFirstVertexPosition.iX += iPositionOffsetX;
    recFirstVertexPosition.iY += iPositionOffsetY;
    recFirstVertexPosition.iZ += iPositionOffsetZ;
    recSecondVertexPosition.iX += iPositionOffsetX;
    recSecondVertexPosition.iY += iPositionOffsetY;
    recSecondVertexPosition.iZ += iPositionOffsetZ;

    RotateVectorByMatrix(&recFirstVertexPosition.iX, &recFirstVertexPosition.iY, &recFirstVertexPosition.iZ,
        pvObject->recAnimation.rgfltMatrix2C);
    RotateVectorByMatrix(&recSecondVertexPosition.iX, &recSecondVertexPosition.iY, &recSecondVertexPosition.iZ,
        pvObject->recAnimation.rgfltMatrix2C);

    recModelAngles = *GetAimingAngleTripleFromPositionPair(&recFirstVertexPosition, &recSecondVertexPosition);

    SetIdentityMatrix(pvAnimationRecord->rgfltMatrix2C);
    RotateMatrixY(pvAnimationRecord->rgfltMatrix2C, (-recModelAngles.iY) & 0x7FF);
    RotateMatrixX(pvAnimationRecord->rgfltMatrix2C, (512 - recModelAngles.iX) & 0x7FF);
    RotateMatrixZ(pvAnimationRecord->rgfltMatrix2C, (-pvObject->recAngle.iZ) & 0x7FF);

#if defined(PORTED)
    pvObject->recSpawnPosition201.iX = (int)nearbyintf(pvObject->recAnimation.recPosition.fltX * 256.0f + (float)recFirstVertexPosition.iX);
    pvObject->recSpawnPosition201.iY = (int)nearbyintf(pvObject->recAnimation.recPosition.fltY * 256.0f + (float)recFirstVertexPosition.iY);
    pvObject->recSpawnPosition201.iZ = (int)nearbyintf(pvObject->recAnimation.recPosition.fltZ * 256.0f + (float)recFirstVertexPosition.iZ);
#else
    pvObject->recSpawnPosition201.iX = (int)(pvObject->recAnimation.recPosition.fltX * 256.0f + (float)recFirstVertexPosition.iX);
    pvObject->recSpawnPosition201.iY = (int)(pvObject->recAnimation.recPosition.fltY * 256.0f + (float)recFirstVertexPosition.iY);
    pvObject->recSpawnPosition201.iZ = (int)(pvObject->recAnimation.recPosition.fltZ * 256.0f + (float)recFirstVertexPosition.iZ);
#endif

    pvObject->recSpawnAngles20D.iX = (recModelAngles.iX + 512) & 0x7FF;
    pvObject->recSpawnAngles20D.iY = recModelAngles.iY & 0x7FF;
    pvObject->recSpawnAngles20D.iZ = pvObject->recAngle.iZ & 0x7FF;

    pvAnimationRecord->recPosition.fltX = (float)(((recFirstVertexPosition.iX
        + ((recSecondVertexPosition.iX - recFirstVertexPosition.iX) >> 1)) >> 8)
        + pvObject->recAnimation.recPosition.fltX);
    pvAnimationRecord->recPosition.fltY = (float)(((recFirstVertexPosition.iY
        + ((recSecondVertexPosition.iY - recFirstVertexPosition.iY) >> 1)) >> 8)
        + pvObject->recAnimation.recPosition.fltY);
    pvAnimationRecord->recPosition.fltZ = (float)(((recFirstVertexPosition.iZ
        + ((recSecondVertexPosition.iZ - recFirstVertexPosition.iZ) >> 1)) >> 8)
        + pvObject->recAnimation.recPosition.fltZ);

    return 0;
}

// Address: 0x0005B8EC
void DrawObjectWeapon(ObjectRecord *pvObject, int iPositionOffsetX, int iPositionOffsetY, int iPositionOffsetZ)
{
    LOG_INCOMPLETE_FUNCTION()

    ItemRecord *pvItem;
    AnimationRecord *pvAnimationRecord;
    int iWeaponItemKey;
    IntPoint recWeaponOffset;

    if (bItemSystemOpen1A420D == FALSE || pvObject == NULL || pvObject->pvAiAnimation == NULL)
    {
        return;
    }
    if (bShellOpen1A6448 != FALSE)
    {
        return;
    }
    if (IsCombatCapable(pvObject) == 0)
    {
        return;
    }

    if (pvObject->pvCombat != NULL)
    {
        pvObject->pvCombat->pvData34 = NULL;
    }
    pvModelAnimationRecord1EA9DC = NULL;

    if (pvObject->pvFamily->Flags.bCombatCapable != 0)
    {
        SyncCharacterWeaponItemKey(pvObject);
    }
    if (pvObject->pvCombat == NULL)
    {
        pvObject->bWeaponDrawn = FALSE;
    }

    iWeaponItemKey = pvObject->pvFamily->Flags.bWeaponItemKey;
    if (iWeaponItemKey == 0)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "item.c");
        SysExit(186);
        return;
    }

    pvItem = Finditem(iWeaponItemKey);
    if (pvItem == NULL)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "item.c");
        SysExit(179);
        return;
    }
    if (iWeaponItemKey == 0 || pvItem->iType != 1)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "item.c");
        SysExit(186);
        return;
    }

    if (pvObject->bWeaponState == WEAPON_STATE_DRAWING)
    {
        PlayAnimation(pvObject, ANIM_DRAW_SWORD, FALSE);
        if (pvObject->pvAiAnimation->iCurrentAnimation == ANIM_DRAW_SWORD
            && (unsigned char)pvObject->pvAiAnimation->bFramesPlayed >= pvObject->pvFamily->Flags.bWeaponDrawFrameCount)
        {
            BuildItemModelAnimationRecord(pvObject, pvItem->pvHandModelBlock,
                iPositionOffsetX, iPositionOffsetY, iPositionOffsetZ);
            pvObject->bWeaponDrawn = TRUE;
            pvObject->bWeaponState = 0;
        }
        else
        {
            BuildObjectModelAnimationRecord(pvObject, pvItem->pvHiltModelBlock,
                iPositionOffsetX, iPositionOffsetY, iPositionOffsetZ);
        }
    }
    else if (pvObject->bWeaponState == WEAPON_STATE_SHEATHING)
    {
        if (pvObject->pvAiAnimation->iCurrentAnimation != ANIM_SHEATH_SWORD)
        {
            PlayAnimation(pvObject, ANIM_SHEATH_SWORD, FALSE);
            BuildItemModelAnimationRecord(pvObject, pvItem->pvHandModelBlock,
                iPositionOffsetX, iPositionOffsetY, iPositionOffsetZ);
        }
        else if ((unsigned char)pvObject->pvAiAnimation->bFramesPlayed >= pvObject->pvFamily->Flags.bWeaponSheathFrameCount)
        {
            BuildItemModelAnimationRecord(pvObject, pvItem->pvHiltModelBlock,
                iPositionOffsetX, iPositionOffsetY, iPositionOffsetZ);
            pvObject->bWeaponDrawn = FALSE;
            pvObject->bWeaponState = 0;
            if (pvObject->pvAiAnimation->iNextAnimation == ANIM_SHEATH_SWORD)
            {
                pvObject->pvAiAnimation->iNextAnimation = AI_ANIMATION_GROUP_NONE;
            }
        }
        else
        {
            BuildItemModelAnimationRecord(pvObject, pvItem->pvHandModelBlock,
                iPositionOffsetX, iPositionOffsetY, iPositionOffsetZ);
        }
    }
    else if (pvObject->bWeaponDrawn != 0)
    {
        BuildItemModelAnimationRecord(pvObject, pvItem->pvHandModelBlock,
            iPositionOffsetX, iPositionOffsetY, iPositionOffsetZ);
    }
    else if (pvObject->pvAiAnimation->iCurrentAnimation == ANIM_SHEATH_SWORD)
    {
        BuildItemModelAnimationRecord(pvObject, pvItem->pvHiltModelBlock,
            iPositionOffsetX, iPositionOffsetY, iPositionOffsetZ);
    }
    else
    {
        BuildObjectModelAnimationRecord(pvObject, pvItem->pvHiltModelBlock,
            iPositionOffsetX, iPositionOffsetY, iPositionOffsetZ);
    }

    if (pvObject->pvCombat == NULL)
    {
        return;
    }

    pvAnimationRecord = pvModelAnimationRecord1EA9DC;
    if (pvAnimationRecord == NULL)
    {
        pvObject->pvCombat->pvData34 = NULL;
        return;
    }

    recWeaponOffset.iX = 0;
    recWeaponOffset.iY = -(pvItem->iModelLength << 8);
    recWeaponOffset.iZ = 0;
    RotateVectorByMatrix(&recWeaponOffset.iX, &recWeaponOffset.iY, &recWeaponOffset.iZ, pvAnimationRecord->rgfltMatrix2C);

    pvObject->pvCombat->recLineBot1C.iX = (int)pvAnimationRecord->recPosition.fltX;
    pvObject->pvCombat->recLineBot1C.iY = (int)pvAnimationRecord->recPosition.fltY;
    pvObject->pvCombat->recLineBot1C.iZ = (int)pvAnimationRecord->recPosition.fltZ;
    pvObject->pvCombat->recLineTop10.iX = (int)((recWeaponOffset.iX >> 8) + pvAnimationRecord->recPosition.fltX);
    pvObject->pvCombat->recLineTop10.iY = (int)((recWeaponOffset.iY >> 8) + pvAnimationRecord->recPosition.fltY);
    pvObject->pvCombat->recLineTop10.iZ = (int)((recWeaponOffset.iZ >> 8) + pvAnimationRecord->recPosition.fltZ);

    pvObject->pvCombat->pvData34 = pvAnimationRecord;
}

// Address: 0x0005BD6F
// Address: 0x0005BD6F
void DrawObjectTorchLight(ObjectRecord *pvObject, int iPositionOffsetX, int iPositionOffsetY, int iPositionOffsetZ)
{
    LOG_INCOMPLETE_FUNCTION()

    ItemRecord *pvItem;
    ResourceSubBlock *pvModelSubBlock;

    if (bItemSystemOpen1A420D == FALSE || pvObject == NULL || pvObject->pvAiAnimation == NULL)
    {
        return;
    }
    if (bShellOpen1A6448 != FALSE)
    {
        return;
    }

    if (IsInDeepWater(pvObject) != 0 || IsHoldingWeapon(pvObject) != 0)
    {
        pvObject->bTorchItemKey = 0;
        return;
    }

    if (pvObject->bTorchItemKey == 0 || (pvItem = Finditem(pvObject->bTorchItemKey)) == NULL)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "item.c");
        SysExit(179);
        return;
    }

    if (pvItem->pvGameModelBlock != NULL)
    {
        pvModelSubBlock = pvItem->pvGameModelBlock;
    }
    else if (pvItem->pvHandModelBlock != NULL)
    {
        pvModelSubBlock = pvItem->pvHandModelBlock;
    }
    else
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "item.c");
        SysExit(189);
        return;
    }

    if (pvObject->bWeaponState == WEAPON_STATE_LIGHTING_TORCH)
    {
        PlayAnimation(pvObject, ANIM_LIGHT_TORCH, FALSE);
        if (pvObject->pvAiAnimation->iCurrentAnimation == ANIM_LIGHT_TORCH
            && (unsigned char)pvObject->pvAiAnimation->bFramesPlayed >= pvObject->pvFamily->Flags.bFlag67)
        {
            if (pvObject->bTorchBurnLeft == 0)
            {
                pvObject->bTorchBurnLeft = (unsigned char)iTorchLight1EA9E0;
            }
            pvObject->bTorchBurn = pvObject->bTorchBurnLeft;
            pvObject->bWeaponState = 0;
            BuildItemModelAnimationRecord(pvObject, pvModelSubBlock,
                iPositionOffsetX, iPositionOffsetY, iPositionOffsetZ);
        }
        return;
    }

    if (pvObject->bWeaponState == WEAPON_STATE_UNLIGHTING_TORCH)
    {
        PlayAnimation(pvObject, ANIM_UNLIGHT_TORCH, FALSE);
        if (pvObject->pvAiAnimation->iCurrentAnimation != ANIM_UNLIGHT_TORCH
            || (unsigned char)pvObject->pvAiAnimation->bFramesPlayed < pvObject->pvFamily->Flags.bFlag68)
        {
            BuildItemModelAnimationRecord(pvObject, pvModelSubBlock,
                iPositionOffsetX, iPositionOffsetY, iPositionOffsetZ);
            return;
        }

        if (pvObject->bTorchBurn == 0)
        {
            subitem(pvObject, pvItem->iItemNumber, 1);
        }
        pvObject->bTorchBurnLeft = pvObject->bTorchBurn;
        pvObject->bTorchBurn = 0;
        pvObject->bWeaponState = 0;
        pvObject->bTorchItemKey = 0;
        return;
    }

    if (pvItem->iType == 3)
    {
        DrawTorchLightModel(pvItem, pvObject, pvModelSubBlock,
            iPositionOffsetX, iPositionOffsetY, iPositionOffsetZ);
        return;
    }

    BuildItemModelAnimationRecord(pvObject, pvModelSubBlock,
        iPositionOffsetX, iPositionOffsetY, iPositionOffsetZ);
}

// Address: 0x0005CC58
void DrawTorchLightModel(ItemRecord *pvItem, ObjectRecord *pvObject, ResourceSubBlock *pvModelSubBlock,
    int iPositionOffsetX, int iPositionOffsetY, int iPositionOffsetZ)
{
    LOG_INCOMPLETE_FUNCTION()

    AnimationRecord *pvAnimationRecord;
    IntPoint recFirstVertexPosition;
    IntPoint recSecondVertexPosition;
    IntPoint recModelAngles;
    IntPoint recFlamePosition;
    int iLightLevelScale;
    int iLightIntensity;
    int iColorIndex;

    pvModelAnimationRecord1EA9DC = NULL;
    if (pvModelSubBlock == NULL)
    {
        return;
    }
    if (pvObject == NULL)
    {
        return;
    }

    pvAnimationRecord = XngineNextAnimationRecord();
    pvModelAnimationRecord1EA9DC = pvAnimationRecord;
    if (pvAnimationRecord == NULL)
    {
        return;
    }

    pvAnimationRecord->pvSubBlock = pvModelSubBlock;

    recFirstVertexPosition = *GetCacheFrameVertexPosition(pvObject->wCharacterAnimationHandle, pvObject->wCharacterAnimationFrame,
        pvObject->wVertexIndex);
    recSecondVertexPosition = *GetCacheFrameVertexPosition(pvObject->wCharacterAnimationHandle, pvObject->wCharacterAnimationFrame,
        pvObject->wVertexIndex2);

    recFirstVertexPosition.iX += iPositionOffsetX;
    recFirstVertexPosition.iY += iPositionOffsetY;
    recFirstVertexPosition.iZ += iPositionOffsetZ;
    recSecondVertexPosition.iX += iPositionOffsetX;
    recSecondVertexPosition.iY += iPositionOffsetY;
    recSecondVertexPosition.iZ += iPositionOffsetZ;

    RotateVectorByMatrix(&recFirstVertexPosition.iX, &recFirstVertexPosition.iY, &recFirstVertexPosition.iZ,
        pvObject->recAnimation.rgfltMatrix2C);
    RotateVectorByMatrix(&recSecondVertexPosition.iX, &recSecondVertexPosition.iY, &recSecondVertexPosition.iZ,
        pvObject->recAnimation.rgfltMatrix2C);

    recModelAngles = *GetAimingAngleTripleFromPositionPair(&recFirstVertexPosition, &recSecondVertexPosition);

    SetIdentityMatrix(pvAnimationRecord->rgfltMatrix2C);
    RotateMatrixY(pvAnimationRecord->rgfltMatrix2C, (-recModelAngles.iY) & 0x7FF);
    RotateMatrixX(pvAnimationRecord->rgfltMatrix2C, (512 - recModelAngles.iX) & 0x7FF);
    RotateMatrixZ(pvAnimationRecord->rgfltMatrix2C, (-pvObject->recAngle.iZ) & 0x7FF);

#if defined(PORTED)
    pvObject->recSpawnPosition201.iX = (int)nearbyintf(pvObject->recAnimation.recPosition.fltX * 256.0f + (float)recFirstVertexPosition.iX);
    pvObject->recSpawnPosition201.iY = (int)nearbyintf(pvObject->recAnimation.recPosition.fltY * 256.0f + (float)recFirstVertexPosition.iY);
    pvObject->recSpawnPosition201.iZ = (int)nearbyintf(pvObject->recAnimation.recPosition.fltZ * 256.0f + (float)recFirstVertexPosition.iZ);
#else
    pvObject->recSpawnPosition201.iX = (int)(pvObject->recAnimation.recPosition.fltX * 256.0f + (float)recFirstVertexPosition.iX);
    pvObject->recSpawnPosition201.iY = (int)(pvObject->recAnimation.recPosition.fltY * 256.0f + (float)recFirstVertexPosition.iY);
    pvObject->recSpawnPosition201.iZ = (int)(pvObject->recAnimation.recPosition.fltZ * 256.0f + (float)recFirstVertexPosition.iZ);
#endif

    pvObject->recSpawnAngles20D.iX = (recModelAngles.iX + 512) & 0x7FF;
    pvObject->recSpawnAngles20D.iY = recModelAngles.iY & 0x7FF;
    pvObject->recSpawnAngles20D.iZ = pvObject->recAngle.iZ & 0x7FF;

    pvAnimationRecord->recPosition.fltX = (float)(((recFirstVertexPosition.iX
        + ((recSecondVertexPosition.iX - recFirstVertexPosition.iX) >> 1)) >> 8)
        + pvObject->recAnimation.recPosition.fltX);
    pvAnimationRecord->recPosition.fltY = (float)(((recFirstVertexPosition.iY
        + ((recSecondVertexPosition.iY - recFirstVertexPosition.iY) >> 1)) >> 8)
        + pvObject->recAnimation.recPosition.fltY);
    pvAnimationRecord->recPosition.fltZ = (float)(((recFirstVertexPosition.iZ
        + ((recSecondVertexPosition.iZ - recFirstVertexPosition.iZ) >> 1)) >> 8)
        + pvObject->recAnimation.recPosition.fltZ);

    recFlamePosition.iX = 0;
    recFlamePosition.iY = -(pvItem->iModelLength << 8);
    recFlamePosition.iZ = 0;
    RotateVectorByMatrix(&recFlamePosition.iX, &recFlamePosition.iY, &recFlamePosition.iZ,
        pvAnimationRecord->rgfltMatrix2C);
#if defined(PORTED)
    recFlamePosition.iX = (int)nearbyintf((recFlamePosition.iX >> 8) + pvAnimationRecord->recPosition.fltX);
    recFlamePosition.iY = (int)nearbyintf((recFlamePosition.iY >> 8) + pvAnimationRecord->recPosition.fltY);
    recFlamePosition.iZ = (int)nearbyintf((recFlamePosition.iZ >> 8) + pvAnimationRecord->recPosition.fltZ);
#else
    recFlamePosition.iX = (int)((recFlamePosition.iX >> 8) + pvAnimationRecord->recPosition.fltX);
    recFlamePosition.iY = (int)((recFlamePosition.iY >> 8) + pvAnimationRecord->recPosition.fltY);
    recFlamePosition.iZ = (int)((recFlamePosition.iZ >> 8) + pvAnimationRecord->recPosition.fltZ);
#endif

    if (pvObject->bTorchBurn < 10)
    {
        AddFlatEffect(pvObject, recFlamePosition.iX << 8, recFlamePosition.iY << 8,
            recFlamePosition.iZ << 8, 0, 205952, 1);
    }

    if (pvObject->bTorchBurn == 0)
    {
        return;
    }

    DrawTorchLightFlat(recFlamePosition.iX, recFlamePosition.iY, recFlamePosition.iZ);

    if (GetLimitedRandomNumber(4096 / recFrameTimingState1EEBF4.iFrameStepPublished) == 0)
    {
        AddFlatEffect(pvObject, recFlamePosition.iX << 8, recFlamePosition.iY << 8,
            recFlamePosition.iZ << 8, 0, 205952, 1);
    }

    iLightLevelScale = iTorchLight1EA9E0 / 7;
    if (pvObject->bTorchBurn >= (iTorchLight1EA9E0 - iLightLevelScale))
    {
        iLightIntensity = (((14336 / iLightLevelScale) * (iTorchLight1EA9E0 - pvObject->bTorchBurn)) >> 8) + 20;
    }
    else if (pvObject->bTorchBurn > iLightLevelScale)
    {
        iLightIntensity = 56;
    }
    else
    {
        iLightIntensity = ((14336 / iLightLevelScale) * pvObject->bTorchBurn) >> 8;
    }

    iLightIntensity += GetLimitedRandomNumber(20) - 10;
    if (iLightIntensity > 64)
    {
        iLightIntensity = 64;
    }
    else if (iLightIntensity < 0)
    {
        iLightIntensity = 0;
    }

    if (pvObject == pvPlayerObject)
    {
        RunTorchFlameSound(pvObject);
    }

    recEffectDrawLight2009F8.recPosition.iX = recFlamePosition.iX;
    recEffectDrawLight2009F8.recPosition.iY = recFlamePosition.iY;
    recEffectDrawLight2009F8.recPosition.iZ = recFlamePosition.iZ;
    recEffectDrawLight2009F8.wRadius = 2816;
    recEffectDrawLight2009F8.wIntensity = (int16_t)iLightIntensity;
    iColorIndex = rand_() & 7;
    recEffectDrawLight2009F8.recColor.wRed = rgrecTorchLightColor1A6F52[iColorIndex].bRed;
    recEffectDrawLight2009F8.recColor.wGreen = rgrecTorchLightColor1A6F52[iColorIndex].bGreen;
    recEffectDrawLight2009F8.recColor.wBlue = rgrecTorchLightColor1A6F52[iColorIndex].bBlue;
    PushLightRecord(&recEffectDrawLight2009F8, FALSE);
}



// Address: 0x0005DCC4
int IsObjectScriptInRtxScriptBlockList(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    char strName[128];
    char *strPath;
    int i;

    if (rgstrRtxScriptBlockNames1A4610[0] == NULL)
    {
        return 0;
    }
    if (pvObject == NULL)
    {
        return 0;
    }
    if (pvObject->pvScript == NULL)
    {
        return 0;
    }

    strPath = GetScriptName(pvObject->pvScript);
    if (strPath == NULL)
    {
        return 0;
    }
    if (strPath[0] == 0)
    {
        return 0;
    }

    strcpy(strName, GetUppercaseFileName(strPath));

    for (i = iRtxScriptBlockNameIndex1A460C; rgstrRtxScriptBlockNames1A4610[i] != NULL; i++)
    {
        if (stricmp(strName, rgstrRtxScriptBlockNames1A4610[i]) == 0)
        {
            return 1;
        }
    }

    return 0;
}
