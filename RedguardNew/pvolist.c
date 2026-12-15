
#include "redguard.h"
#include "pvolist.h"

#include "fileio.h"
#include "memory.h"
#include "world.h"

#include "log.h"

#include "rai.h"
#include "3dlib.h"
#include "map.h"
#include "object.h"

#include "3dfx.h"
#include "andyvid.h"

#include "camera.h"
#include "combat.h"
#include "control.h"
#include "debug.h"
#include "fxlights.h"
#include "fxtex.h"
#include "keyboard.h"
#include "main.h"
#include "mouse.h"
#include "rtx.h"
#include "session.h"
#include "speed.h"
#include "system.h"
#include "xngine.h"

#include <stdio.h>
#include <string.h>
#include "WatcomEmulation.h"
#include "KeyboardEmulation.h"

// Address: 0x001A7386
PvoListState recPvoListState1A7386;

// Address: 0x001A73BA
short *rgwPvoObjectIndex1A73BA;

// Address: 0x001A73BE
int iPvoEntryCount1A73BE;

// Address: 0x001A73C2
IntPoint rgrecPvoOctantOffset1A73C2[8] =
{
    { -1, -1, -1 }, { -1, -1, 1 }, { -1, 1, -1 }, { -1, 1, 1 },
    { 1, -1, -1 }, { 1, -1, 1 }, { 1, 1, -1 }, { 1, 1, 1 }
};

// Address: 0x001A744C
int perhaps_bPvoMovieDebugTreeBuild1A744C;

// Address: 0x001A7450
int bPvoTreeWalkDebug1A7450;

// Address: 0x00204984
int bPvoListModified204984;

// Address: 0x0020498C
int iPvoTreeBlockSize20498C;

// Address: 0x00204990
int iPvoPatchListSize204990;

// Address: 0x00204978
struct PvoTreeRecord *pvPvoTreeWalkRecord204978;

// Address: 0x00204988
int bPvoPatchFlag204988;

// Address: 0x00204718
struct PvoOctNode *pvPvoOctTreeRootNode204718;

// Address: 0x0020471C
int iPvoOctTreeBaseSize20471C;

// Address: 0x00204720
IntPoint recPvoOctTreeOrigin204720;

// Address: 0x0020472C
IntPoint recPvoOctTreeVolumeMin20472C;

// Address: 0x00204738
IntPoint recPvoOctTreeVolumeMax204738;

// Address: 0x00204744
IntPoint recPvoOctTreeVolumeSize204744;

// Address: 0x00204750
short *rgwPvoOctTreePatchIndexBuffer204750;

// Address: 0x00204754
int iPvoOctTreePatchCount204754;

// Address: 0x00204758
int rgiPvoOctantPath204758[16];

// Address: 0x002048B8
int rgiPvoTreeDescendPath2048B8[8];

// Address: 0x002048D8
short *pvPvoOctTreeObjectRecordBuffer2048D8;

// Address: 0x002048DC
int iPvoOctTreeWalkNodeCount2048DC;

// Address: 0x002048E0
int iPvoOctTreeObjectCount2048E0;

// Address: 0x002048E4
int iPvoOctTreeWalkSamplesLeft2048E4;

// Address: 0x002048E8
int iPvoOctTreeStaticObjectCount2048E8;

// Address: 0x002048EC
int iPvoOctTreeRecordCount2048EC;

// Address: 0x002048F0
int iPvoOctTreeWalkListCount2048F0;

// Address: 0x002048F4
PvoListState recPvoLoadedTreeState2048F4;

// Address: 0x0020492C
int iPvoOctTreeRecordStampMask20492C;

// Address: 0x00204930
int iPvoOctTreeWalkListSize204930;

// Address: 0x00204938
int iPvoOctTreeFileRecordCount204938;

// Address: 0x0020493C
int iPvoOctTreeFilePatchListCount20493C;

// Address: 0x00204940
int iPvoOctTreeFlaggedObjectCount204940;

// Address: 0x00204948
int bPvoPatchListBlockMissing204948;

// Address: 0x0020494C
int iPvoOctTreePatchListChunkSize20494C;

// Address: 0x00204950
short *pwPvoOctTreeObjectIndexBuffer204950;

// Address: 0x00204954
struct PvoPatchListBlock *pvPvoPatchListBlockChainHead204954;

// Address: 0x00204958
struct PvoOctNode *pvPvoOctTreeBlockChainHead204958;

// Address: 0x00204970
int iPvoOctantPathDepth204970;

// Address: 0x00204974
int iPvoNodePatchCount204974;

// Address: 0x00204980
int iPvoTreeRecordIndex204980;

// Address: 0x0020497C
int iPvoPatchStampDepth20497C;

static int PvoFloorDivideBy256(int iValue)
{
    LOG_INCOMPLETE_FUNCTION()

    int iSign = iValue >> 31;

    return (iValue - ((iSign << 8) + (iSign & 1))) >> 8;
}

static const int PvoOctTreeBaseSizeSearchStart = 131072;

// Address: 0x000C2B63
static int CollectPvoOctTreeStampedRecordEntries(short *pwEntryIndex);

// Address: 0x000C369D
static void ClearPvoOctTreeRecordStamps(int iStampMask);

// Address: 0x000C22EA
// Address: 0x000C22EA
void OpenPvoList()
{
    LOG_INCOMPLETE_FUNCTION()

    char strFileName[128];
    FILE *file;
    int iChunkSize;

    iPvoEntryCount1A73BE = 0;
    pvPvoTreeWalkRecord204978 = (struct PvoTreeRecord *)-1;
    bPvoPatchFlag204988 = 0;

    ClosePvoList();

    strcpy(strFileName, rgWorldData1E05B8[recWorldLoadState1A3F58.iWorldNumber].strMapName);
    ChangeFileExtension(strFileName, "PVO");

    file = fopenRedguard(strFileName, "rb");
    if (file == NULL)
    {
        return;
    }

    iChunkSize = FindChunkSize("OCTH", file);
    if (iChunkSize == 0)
    {
        ClosePvoList();
        CloseFile(file);
        return;
    }
    ReadBlock((char *)&recPvoListState1A7386, PVO_HEADER_SIZE, file);

    iChunkSize = FindChunkSize("OCTR", file);
    if (iChunkSize == 0)
    {
        ClosePvoList();
        CloseFile(file);
        return;
    }
    iPvoTreeBlockSize20498C = iChunkSize;

    recPvoListState1A7386.pTreeBlock = ReadPvoTreeBlock(file, iChunkSize, &recPvoListState1A7386);
    if (recPvoListState1A7386.pTreeBlock == NULL)
    {
        ClosePvoList();
        CloseFile(file);
        return;
    }

    iChunkSize = FindChunkSize("PLST", file);
    if (iChunkSize == 0)
    {
        ClosePvoList();
        CloseFile(file);
        return;
    }
    iPvoPatchListSize204990 = iChunkSize;
    recPvoListState1A7386.pPatchListBlock = (struct PvoPatchListRecord *)AllocateMemory((size_t)iChunkSize);
    if (recPvoListState1A7386.pPatchListBlock == NULL)
    {
        ClosePvoList();
        CloseFile(file);
        return;
    }
    ReadBlock((char *)recPvoListState1A7386.pPatchListBlock, (size_t)iChunkSize, file);

    iChunkSize = FindChunkSize("MLST", file);
    if (iChunkSize == 0)
    {
        ClosePvoList();
        CloseFile(file);
        return;
    }
    recPvoListState1A7386.pMapListBlock = (struct PvoMapListRecord *)AllocateMemory((size_t)iChunkSize);
    if (recPvoListState1A7386.pMapListBlock == NULL)
    {
        ClosePvoList();
        CloseFile(file);
        return;
    }
    ReadBlock((char *)recPvoListState1A7386.pMapListBlock, (size_t)iChunkSize, file);

    iChunkSize = FindChunkSize("PTCH", file);
    recPvoListState1A7386.pPatchBlock = (struct PvoPatchRecord *)AllocateMemory((size_t)iChunkSize + PVO_PATCH_HEADROOM_SIZE);
    if (iChunkSize != 0 && recPvoListState1A7386.pPatchBlock == NULL)
    {
        ClosePvoList();
        CloseFile(file);
        return;
    }
    if (iChunkSize != 0)
    {
        ReadBlock((char *)recPvoListState1A7386.pPatchBlock, (size_t)iChunkSize, file);
    }

    bPvoListModified204984 = FALSE;
    ConvertPvoOffsetsToPointers();
    CloseFile(file);

    rgwPvoObjectIndex1A73BA = AllocateMemory(2 * (size_t)(iWorldFlaggedObjectCount1A3F7C + pvRaiChain1A6406->iStaticCount));
    if (rgwPvoObjectIndex1A73BA == NULL)
    {
        return;
    }

    PushLogMode(1);
    WriteLogHeader("OBJECT.LOG");
    PopLogMode();
}

// Address: 0x000C220B
void ClosePvoList()
{
    LOG_INCOMPLETE_FUNCTION()

    if (recPvoListState1A7386.bPvoListOpen != FALSE)
    {
        if (bPvoListModified204984 != FALSE)
        {
            SavePvoFile();
            bPvoListModified204984 = FALSE;
        }

        if (recPvoListState1A7386.pTreeBlock != NULL)
        {
            FreeMemory(recPvoListState1A7386.pTreeBlock);
            recPvoListState1A7386.pTreeBlock = NULL;
        }

        if (recPvoListState1A7386.pPatchListBlock != NULL)
        {
            FreeMemory(recPvoListState1A7386.pPatchListBlock);
            recPvoListState1A7386.pPatchListBlock = NULL;
        }

        if (recPvoListState1A7386.pMapListBlock != NULL)
        {
            FreeMemory(recPvoListState1A7386.pMapListBlock);
            recPvoListState1A7386.pMapListBlock = NULL;
        }

        if (recPvoListState1A7386.pPatchBlock != NULL)
        {
            FreeMemory(recPvoListState1A7386.pPatchBlock);
            recPvoListState1A7386.pPatchBlock = NULL;
        }

        if (rgwPvoObjectIndex1A73BA != NULL)
        {
            FreeMemory(rgwPvoObjectIndex1A73BA);
            rgwPvoObjectIndex1A73BA = NULL;
        }

        recPvoListState1A7386.bPvoListOpen = FALSE;
        iPvoEntryCount1A73BE = 0;
    }
}

// Address: 0x000C526E
void SavePvoFile()
{
    LOG_INCOMPLETE_FUNCTION()

    int rgdwHeader[PVO_HEADER_DWORD_COUNT];
    char strFileName[128];
    FILE *file;
    unsigned int dwChunkSize;

    memcpy(rgdwHeader, &recPvoListState1A7386, PVO_HEADER_INT_COUNT * sizeof(int));
    memset(&rgdwHeader[PVO_HEADER_INT_COUNT], 0, (PVO_HEADER_DWORD_COUNT - PVO_HEADER_INT_COUNT) * sizeof(int));

    strcpy(strFileName, rgWorldData1E05B8[recWorldLoadState1A3F58.iWorldNumber].strMapName);
    ChangeFileExtension(strFileName, "PVO");
    file = fopenRedguard(strFileName, "wb");

    if (file != NULL)
    {
        ConvertPvoPointersToOffsets();

        fwrite("OCTH", 4, 1, file);
        dwChunkSize = _byteswap_ulong(PVO_HEADER_SIZE);
        fwrite(&dwChunkSize, 4, 1, file);
        fwrite(rgdwHeader, PVO_HEADER_SIZE, 1, file);

        fwrite("OCTR", 4, 1, file);
        dwChunkSize = _byteswap_ulong((unsigned int)iPvoTreeBlockSize20498C);
        fwrite(&dwChunkSize, 4, 1, file);

        WritePvoTreeBlock(file);

        fwrite("PLST", 4, 1, file);
        dwChunkSize = _byteswap_ulong((unsigned int)iPvoPatchListSize204990);
        fwrite(&dwChunkSize, 4, 1, file);
        fwrite(recPvoListState1A7386.pPatchListBlock, 1, (size_t)iPvoPatchListSize204990, file);

        fwrite("MLST", 4, 1, file);
        dwChunkSize = _byteswap_ulong((unsigned int)(PVO_MAP_LIST_RECORD_SIZE * recPvoListState1A7386.iMapListRecordCount));
        fwrite(&dwChunkSize, 4, 1, file);
        fwrite(recPvoListState1A7386.pMapListBlock, PVO_MAP_LIST_RECORD_SIZE, (size_t)recPvoListState1A7386.iMapListRecordCount, file);

        fwrite("PTCH", 4, 1, file);
        dwChunkSize = _byteswap_ulong((unsigned int)(PVO_PATCH_RECORD_SIZE * recPvoListState1A7386.iPatchRecordCount));
        fwrite(&dwChunkSize, 4, 1, file);
        fwrite(recPvoListState1A7386.pPatchBlock, PVO_PATCH_RECORD_SIZE, (size_t)recPvoListState1A7386.iPatchRecordCount, file);

        CloseFile(file);

        ConvertPvoOffsetsToPointers();
    }
}

// Address: 0x000C51AC
void ConvertPvoPointersToOffsets()
{
    LOG_INCOMPLETE_FUNCTION()

    PvoTreeRecord *pvRecord = recPvoListState1A7386.pTreeBlock;
    int iRecordCount = recPvoListState1A7386.iTreeRecordCount;
    int iFieldCount;
    int iMask;

    while (--iRecordCount != -1)
    {
        iFieldCount = 0;

        for (iMask = pvRecord->bPatchFlagMask; iMask != 0; iMask >>= 1)
        {
            if ((iMask & 1) != 0)
            {
                pvRecord->rgpTreeRecord[iFieldCount] = (PvoTreeRecord *)((char *)pvRecord->rgpTreeRecord[iFieldCount] - (intptr_t)recPvoListState1A7386.pTreeBlock);
                iFieldCount++;
            }
        }

        if (pvRecord->pPatchListRecord != NULL)
        {
            pvRecord->pPatchListRecord = (struct PvoPatchListRecord *)((char *)pvRecord->pPatchListRecord - (intptr_t)recPvoListState1A7386.pPatchListBlock);
        }
        else
        {
            pvRecord->pPatchListRecord = (struct PvoPatchListRecord *)-1;
        }

        pvRecord = (PvoTreeRecord *)((char *)pvRecord + PVO_TREE_RECORD_MEMORY_FIXED_SIZE + PVO_TREE_RECORD_MEMORY_POINTER_SIZE * iFieldCount);
    }
}

// Address: 0x000C2157
void ConvertPvoOffsetsToPointers()
{
    LOG_INCOMPLETE_FUNCTION()

    PvoTreeRecord *pvRecord = recPvoListState1A7386.pTreeBlock;
    int iRecordCount = recPvoListState1A7386.iTreeRecordCount;
    int iFieldCount;
    int iMask;

    while (--iRecordCount != -1)
    {
        iFieldCount = 0;

        for (iMask = pvRecord->bPatchFlagMask; iMask != 0; iMask >>= 1)
        {
            if ((iMask & 1) != 0)
            {
                pvRecord->rgpTreeRecord[iFieldCount] = (PvoTreeRecord *)((char *)pvRecord->rgpTreeRecord[iFieldCount] + (intptr_t)recPvoListState1A7386.pTreeBlock);
                iFieldCount++;
            }
        }

        if (pvRecord->pPatchListRecord == (struct PvoPatchListRecord *)-1)
        {
            pvRecord->pPatchListRecord = NULL;
        }
        else
        {
            pvRecord->pPatchListRecord = (struct PvoPatchListRecord *)((char *)pvRecord->pPatchListRecord + (intptr_t)recPvoListState1A7386.pPatchListBlock);
        }

        pvRecord = (PvoTreeRecord *)((char *)pvRecord + PVO_TREE_RECORD_MEMORY_FIXED_SIZE + PVO_TREE_RECORD_MEMORY_POINTER_SIZE * iFieldCount);
    }
}

PvoTreeRecord *ReadPvoTreeBlock(FILE *file, int iChunkSize, PvoListState *precState)
{
    LOG_INCOMPLETE_FUNCTION()

    char *pImage;
    int *rgiBlockOffset;
    PvoTreeRecord *pBlock;
    char *pFileRecord;
    PvoTreeRecord *pMemoryRecord;
    int iRecordCount;
    int iFileOffset;
    int iBlockOffset;
    int iFieldCount;
    int iMask;
    int iRunOffset;

    pImage = AllocateMemory((size_t)iChunkSize);
    if (pImage == NULL)
    {
        return NULL;
    }
    ReadBlock(pImage, (size_t)iChunkSize, file);

    rgiBlockOffset = (int *)AllocateMemory((size_t)iChunkSize * sizeof(int));
    if (rgiBlockOffset == NULL)
    {
        FreeMemory(pImage);
        return NULL;
    }

    iFileOffset = 0;
    iBlockOffset = 0;
    iRecordCount = precState->iTreeRecordCount;
    while (--iRecordCount != -1)
    {
        iFieldCount = 0;
        for (iMask = (unsigned char)pImage[iFileOffset]; iMask != 0; iMask >>= 1)
        {
            if ((iMask & 1) != 0)
            {
                iFieldCount++;
            }
        }

        for (iRunOffset = 0; iRunOffset < PVO_TREE_RECORD_FILE_FIXED_SIZE + PVO_TREE_RECORD_FILE_POINTER_SIZE * iFieldCount; iRunOffset++)
        {
            if (iRunOffset < PVO_TREE_RECORD_FILE_FIXED_SIZE)
            {
                rgiBlockOffset[iFileOffset + iRunOffset] = iBlockOffset + iRunOffset;
            }
            else
            {
                rgiBlockOffset[iFileOffset + iRunOffset] = iBlockOffset + PVO_TREE_RECORD_MEMORY_FIXED_SIZE + PVO_TREE_RECORD_MEMORY_POINTER_SIZE * ((iRunOffset - PVO_TREE_RECORD_FILE_FIXED_SIZE) / PVO_TREE_RECORD_FILE_POINTER_SIZE) + (iRunOffset - PVO_TREE_RECORD_FILE_FIXED_SIZE) % PVO_TREE_RECORD_FILE_POINTER_SIZE;
            }
        }

        iFileOffset += PVO_TREE_RECORD_FILE_FIXED_SIZE + PVO_TREE_RECORD_FILE_POINTER_SIZE * iFieldCount;
        iBlockOffset += PVO_TREE_RECORD_MEMORY_FIXED_SIZE + PVO_TREE_RECORD_MEMORY_POINTER_SIZE * iFieldCount;
    }

    pBlock = (PvoTreeRecord *)AllocateMemory((size_t)iBlockOffset);
    if (pBlock == NULL)
    {
        FreeMemory(rgiBlockOffset);
        FreeMemory(pImage);
        return NULL;
    }

    pFileRecord = pImage;
    pMemoryRecord = pBlock;
    iFileOffset = 0;
    iBlockOffset = 0;
    iRecordCount = precState->iTreeRecordCount;
    while (--iRecordCount != -1)
    {
        pMemoryRecord->bPatchFlagMask = (unsigned char)*pFileRecord;
        pMemoryRecord->pPatchListRecord = (struct PvoPatchListRecord *)(intptr_t)*(int *)(pFileRecord + PVO_TREE_RECORD_FILE_PATCH_OFFSET);

        iFieldCount = 0;
        for (iMask = pMemoryRecord->bPatchFlagMask; iMask != 0; iMask >>= 1)
        {
            if ((iMask & 1) != 0)
            {
                pMemoryRecord->rgpTreeRecord[iFieldCount] = (PvoTreeRecord *)(intptr_t)rgiBlockOffset[*(int *)(pFileRecord + PVO_TREE_RECORD_FILE_FIXED_SIZE + PVO_TREE_RECORD_FILE_POINTER_SIZE * iFieldCount)];
                iFieldCount++;
            }
        }

        iFileOffset += PVO_TREE_RECORD_FILE_FIXED_SIZE + PVO_TREE_RECORD_FILE_POINTER_SIZE * iFieldCount;
        iBlockOffset += PVO_TREE_RECORD_MEMORY_FIXED_SIZE + PVO_TREE_RECORD_MEMORY_POINTER_SIZE * iFieldCount;
        pFileRecord = pImage + iFileOffset;
        pMemoryRecord = (PvoTreeRecord *)((char *)pBlock + iBlockOffset);
    }

    FreeMemory(rgiBlockOffset);
    FreeMemory(pImage);

    return pBlock;
}

void WritePvoTreeBlock(FILE *file)
{
    LOG_INCOMPLETE_FUNCTION()

    PvoTreeRecord *pBlock = recPvoListState1A7386.pTreeBlock;
    PvoTreeRecord *pMemoryRecord = pBlock;
    char *pImage;
    char *pFileRecord;
    int *rgiFileOffset;
    int iRecordCount;
    int iFileOffset;
    int iBlockOffset;
    int iBlockSize;
    int iFieldCount;
    int iMask;
    int iRunOffset;

    iBlockSize = 0;
    iRecordCount = recPvoListState1A7386.iTreeRecordCount;
    while (--iRecordCount != -1)
    {
        iFieldCount = 0;
        for (iMask = pMemoryRecord->bPatchFlagMask; iMask != 0; iMask >>= 1)
        {
            if ((iMask & 1) != 0)
            {
                iFieldCount++;
            }
        }

        iBlockSize += PVO_TREE_RECORD_MEMORY_FIXED_SIZE + PVO_TREE_RECORD_MEMORY_POINTER_SIZE * iFieldCount;
        pMemoryRecord = (PvoTreeRecord *)((char *)pMemoryRecord + PVO_TREE_RECORD_MEMORY_FIXED_SIZE + PVO_TREE_RECORD_MEMORY_POINTER_SIZE * iFieldCount);
    }

    pImage = AllocateMemory((size_t)iPvoTreeBlockSize20498C);
    rgiFileOffset = (int *)AllocateMemory((size_t)iBlockSize * sizeof(int));
    if (pImage == NULL || rgiFileOffset == NULL)
    {
        if (pImage != NULL)
        {
            FreeMemory(pImage);
        }
        if (rgiFileOffset != NULL)
        {
            FreeMemory(rgiFileOffset);
        }
        return;
    }

    iFileOffset = 0;
    iBlockOffset = 0;
    pMemoryRecord = pBlock;
    iRecordCount = recPvoListState1A7386.iTreeRecordCount;
    while (--iRecordCount != -1)
    {
        iFieldCount = 0;
        for (iMask = pMemoryRecord->bPatchFlagMask; iMask != 0; iMask >>= 1)
        {
            if ((iMask & 1) != 0)
            {
                iFieldCount++;
            }
        }

        for (iRunOffset = 0; iRunOffset < PVO_TREE_RECORD_MEMORY_FIXED_SIZE + PVO_TREE_RECORD_MEMORY_POINTER_SIZE * iFieldCount; iRunOffset++)
        {
            if (iRunOffset < PVO_TREE_RECORD_MEMORY_FIXED_SIZE)
            {
                if (iRunOffset < PVO_TREE_RECORD_FILE_FIXED_SIZE)
                {
                    rgiFileOffset[iBlockOffset + iRunOffset] = iFileOffset + iRunOffset;
                }
                else
                {
                    rgiFileOffset[iBlockOffset + iRunOffset] = iFileOffset + PVO_TREE_RECORD_FILE_FIXED_SIZE;
                }
            }
            else
            {
                rgiFileOffset[iBlockOffset + iRunOffset] = iFileOffset + PVO_TREE_RECORD_FILE_FIXED_SIZE + PVO_TREE_RECORD_FILE_POINTER_SIZE * ((iRunOffset - PVO_TREE_RECORD_MEMORY_FIXED_SIZE) / PVO_TREE_RECORD_MEMORY_POINTER_SIZE) + (iRunOffset - PVO_TREE_RECORD_MEMORY_FIXED_SIZE) % PVO_TREE_RECORD_FILE_POINTER_SIZE;
            }
        }

        iFileOffset += PVO_TREE_RECORD_FILE_FIXED_SIZE + PVO_TREE_RECORD_FILE_POINTER_SIZE * iFieldCount;
        iBlockOffset += PVO_TREE_RECORD_MEMORY_FIXED_SIZE + PVO_TREE_RECORD_MEMORY_POINTER_SIZE * iFieldCount;
        pMemoryRecord = (PvoTreeRecord *)((char *)pMemoryRecord + PVO_TREE_RECORD_MEMORY_FIXED_SIZE + PVO_TREE_RECORD_MEMORY_POINTER_SIZE * iFieldCount);
    }

    pFileRecord = pImage;
    pMemoryRecord = pBlock;
    iFileOffset = 0;
    iRecordCount = recPvoListState1A7386.iTreeRecordCount;
    while (--iRecordCount != -1)
    {
        *pFileRecord = (char)pMemoryRecord->bPatchFlagMask;
        *(int *)(pFileRecord + PVO_TREE_RECORD_FILE_PATCH_OFFSET) = (int)(intptr_t)pMemoryRecord->pPatchListRecord;

        iFieldCount = 0;
        for (iMask = pMemoryRecord->bPatchFlagMask; iMask != 0; iMask >>= 1)
        {
            if ((iMask & 1) != 0)
            {
                *(int *)(pFileRecord + PVO_TREE_RECORD_FILE_FIXED_SIZE + PVO_TREE_RECORD_FILE_POINTER_SIZE * iFieldCount) = rgiFileOffset[(int)(intptr_t)pMemoryRecord->rgpTreeRecord[iFieldCount]];
                iFieldCount++;
            }
        }

        iFileOffset += PVO_TREE_RECORD_FILE_FIXED_SIZE + PVO_TREE_RECORD_FILE_POINTER_SIZE * iFieldCount;
        pFileRecord = pImage + iFileOffset;
        pMemoryRecord = (PvoTreeRecord *)((char *)pMemoryRecord + PVO_TREE_RECORD_MEMORY_FIXED_SIZE + PVO_TREE_RECORD_MEMORY_POINTER_SIZE * iFieldCount);
    }

    fwrite(pImage, 1, (size_t)iPvoTreeBlockSize20498C, file);

    FreeMemory(rgiFileOffset);
    FreeMemory(pImage);
}
// Address: 0x000C2664
// Address: 0x000C2664
int BuildPvoTreeRecordEntries()
{
    LOG_INCOMPLETE_FUNCTION()

    struct PvoTreeRecord *pTreeRecord = recPvoListState1A7386.pTreeBlock;
    int iBaseSize = recPvoListState1A7386.iOctTreeBaseSize14;
    int iOctantCode;
    int iOctantBit;
    int iChildBit;
    int iChildCount;
    IntPoint recXYZ;

    recXYZ.iX = (int)rec3dfxCameraPosition2CA268.recPosition.fltX - recPvoListState1A7386.recOctTreeOrigin18.iX;
    recXYZ.iY = (int)rec3dfxCameraPosition2CA268.recPosition.fltY - recPvoListState1A7386.recOctTreeOrigin18.iY;
    recXYZ.iZ = (int)rec3dfxCameraPosition2CA268.recPosition.fltZ - recPvoListState1A7386.recOctTreeOrigin18.iZ;
    iPvoOctantPathDepth204970 = 0;
    memset(rgiPvoOctantPath204758, 64, 0);
    if (abs(recXYZ.iX) > iBaseSize || abs(recXYZ.iY) > iBaseSize || abs(recXYZ.iZ) > iBaseSize || bPvoPatchFlag204988 != FALSE)
    {
        pvPvoTreeWalkRecord204978 = (struct PvoTreeRecord *)-1;
        iPvoEntryCount1A73BE = 0;
    }
    else
    {
        for (;;)
        {
            iOctantCode = (recXYZ.iZ > 0);
            if (recXYZ.iY > 0)
            {
                iOctantCode |= 2;
            }
            if (recXYZ.iX > 0)
            {
                iOctantCode |= 4;
            }
            iOctantBit = 1 << iOctantCode;
            if ((pTreeRecord->bPatchFlagMask & iOctantBit) == 0)
            {
                break;
            }
            rgiPvoOctantPath204758[iPvoOctantPathDepth204970] = iOctantCode;
            ++iPvoOctantPathDepth204970;
            iChildBit = 1;
            iChildCount = 0;
            while (iChildBit != iOctantBit)
            {
                if ((pTreeRecord->bPatchFlagMask & (unsigned char)iChildBit) != 0)
                {
                    ++iChildCount;
                }
                iChildBit *= 2;
            }
            pTreeRecord = pTreeRecord->rgpTreeRecord[iChildCount];
            iBaseSize /= 2;
            recXYZ.iX -= rgrecPvoOctantOffset1A73C2[iOctantCode].iX * iBaseSize;
            recXYZ.iY -= rgrecPvoOctantOffset1A73C2[iOctantCode].iY * iBaseSize;
            recXYZ.iZ -= rgrecPvoOctantOffset1A73C2[iOctantCode].iZ * iBaseSize;
        }
        if (pTreeRecord != pvPvoTreeWalkRecord204978)
        {
            pvPvoTreeWalkRecord204978 = pTreeRecord;
            iPvoEntryCount1A73BE = 0;
            iPvoEntryCount1A73BE = CollectPvoTreeRecordEntries(pTreeRecord, rgwPvoObjectIndex1A73BA);
        }
    }
    return iPvoEntryCount1A73BE;
}

// Address: 0x000C2872
void DrawFrameObjectAnimations()
{
    LOG_INCOMPLETE_FUNCTION()

    MapStaticRecord *pvStaticBlock = (MapStaticRecord *)pvRaiChain1A6406->pvStaticBlock;
    MapStaticRecord *pvStatic;
    ObjectRecord *pvObject;
    int iPvoEntry;
    int iObjectIndex;

    if (iPvoEntryCount1A73BE != 0 && bPvoPatchFlag204988 == 0)
    {
        for (iPvoEntry = iPvoEntryCount1A73BE - 1; iPvoEntry >= 0; --iPvoEntry)
        {
            iObjectIndex = rgwPvoObjectIndex1A73BA[iPvoEntry];
            if (iObjectIndex >= pvRaiChain1A6406->iStaticCount)
            {
                pvObject = pvWorldFlaggedObjectTable1A3F78[iObjectIndex - pvRaiChain1A6406->iStaticCount];
                pvObject->pvAnimationBlock = &pvObject->recAnimation;
                pvObject->recAnimation.pvSubBlock = pvObject->pv3DArtFrame;
                DrawAnimationFrame(pvObject->pvAnimationBlock, 0);
            }
            else
            {
                DrawAnimationFrame(pvStaticBlock[iObjectIndex].pvAnimation, 0);
            }
        }
    }
    else
    {
        for (pvStatic = recMapSystemState1A37AE.pvStaticChainHead; pvStatic != NULL; pvStatic = pvStatic->pLast)
        {
            DrawAnimationFrame(pvStatic->pvAnimation, 0);
        }

        for (pvObject = recMapSystemState1A37AE.pvMapChainHead; pvObject != NULL; pvObject = pvObject->pLast)
        {
            if (pvObject->pvFamily->Flags.bFlag7A != 0 && pvObject->pv3DArtFrame != NULL)
            {
                pvObject->pvAnimationBlock = &pvObject->recAnimation;
                pvObject->recAnimation.pvSubBlock = pvObject->pv3DArtFrame;
                DrawAnimationFrame(pvObject->pvAnimationBlock, 0);
            }
        }
    }
}

// Address: 0x000C29EB
// Address: 0x000C29EB
int MapListTakesObject(struct ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    if (iPvoEntryCount1A73BE == 0 || pvObject->pvFamily->Flags.bFlag7A == 0)
    {
        return TRUE;
    }

    return FALSE;
}

// Address: 0x000C2A30
// Address: 0x000C2A30
int FramePvoListTakesObject(struct ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    MapStaticRecord *pvStaticBlock;
    ObjectRecord *pvCollideObject;
    int iEntryCount;
    int iIndex;

    if (iPvoEntryCount1A73BE == 0)
    {
        return TRUE;
    }

    iEntryCount = iPvoEntryCount1A73BE;

    if (pvObject->pvCollideBlock1D8 != NULL)
    {
        pvStaticBlock = (MapStaticRecord *)pvRaiChain1A6406->pvStaticBlock;

        for (iEntryCount = iEntryCount - 1; iEntryCount >= 0; --iEntryCount)
        {
            iIndex = rgwPvoObjectIndex1A73BA[iEntryCount];

            if (iIndex < pvRaiChain1A6406->iStaticCount
                && &pvStaticBlock[iIndex] == (struct MapStaticRecord *)pvObject->pvCollideBlock1D8)
            {
                return TRUE;
            }
        }

        return FALSE;
    }

    pvCollideObject = pvObject->pvCollideObject1D4;

    if (pvCollideObject == NULL || pvCollideObject->pvFamily->Flags.bFlag7A == 0)
    {
        return TRUE;
    }

    for (iEntryCount = iEntryCount - 1; iEntryCount >= 0; --iEntryCount)
    {
        iIndex = rgwPvoObjectIndex1A73BA[iEntryCount] - pvRaiChain1A6406->iStaticCount;

        if (iIndex >= 0 && pvWorldFlaggedObjectTable1A3F78[iIndex] == pvCollideObject)
        {
            return TRUE;
        }
    }

    return FALSE;
}

// Address: 0x000C2B63
static int CollectPvoOctTreeStampedRecordEntries(short *pwEntryIndex)
{
    LOG_INCOMPLETE_FUNCTION()

    short *pwRecordStamp = pvPvoOctTreeObjectRecordBuffer2048D8;
    int iEntryCount = 0;
    int iObjectIndex;
    short wRecordStamp;

    if (iPvoOctTreeRecordStampMask20492C != 0)
    {
        for (iObjectIndex = 0; iObjectIndex < iPvoOctTreeObjectCount2048E0; ++iObjectIndex)
        {
            wRecordStamp = *pwRecordStamp;

            if (wRecordStamp != 0)
            {
                pwEntryIndex[iEntryCount] = (short)iObjectIndex;
                ++iEntryCount;
                wRecordStamp = (short)((wRecordStamp & 0xAA) >> 1);
                *pwRecordStamp = wRecordStamp;
            }

            ++pwRecordStamp;
        }
    }

    iPvoOctTreeRecordStampMask20492C = (iPvoOctTreeRecordStampMask20492C & 0xAA) >> 1;

    return iEntryCount;
}

// Address: 0x000C2C08
struct PvoOctNode *AllocatePvoOctTreeBlock()
{
    LOG_INCOMPLETE_FUNCTION()

    struct PvoOctNode *pvNodeBlock = (struct PvoOctNode *)AllocateMemory(sizeof(PvoOctNode));

    if (pvNodeBlock == NULL)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "pvolist.c");
        SysExit(2);
    }
    ++iPvoOctTreeWalkNodeCount2048DC;
    memset(pvNodeBlock, 0, sizeof(PvoOctNode));
    pvNodeBlock->iPatchCount0C = -1;
    pvNodeBlock->pvNextNodeBlock00 = pvPvoOctTreeBlockChainHead204958;
    if (pvPvoOctTreeBlockChainHead204958 != NULL)
    {
        pvPvoOctTreeBlockChainHead204958->pvPrevNodeBlock04 = pvNodeBlock;
    }
    pvPvoOctTreeBlockChainHead204958 = pvNodeBlock;
    return pvNodeBlock;
}

// Address: 0x000C2CA5
void UnlinkPvoOctTreeBlock(struct PvoOctNode *pvNodeBlock)
{
    LOG_INCOMPLETE_FUNCTION()

    if (pvNodeBlock != NULL)
    {
        if (pvNodeBlock->pvNextNodeBlock00 != NULL)
        {
            pvNodeBlock->pvNextNodeBlock00->pvPrevNodeBlock04 = pvNodeBlock->pvPrevNodeBlock04;
        }
        if (pvNodeBlock->pvPrevNodeBlock04 != NULL)
        {
            pvNodeBlock->pvPrevNodeBlock04->pvNextNodeBlock00 = pvNodeBlock->pvNextNodeBlock00;
        }
        else
        {
            pvPvoOctTreeBlockChainHead204958 = pvNodeBlock->pvNextNodeBlock00;
        }
        FreeMemory(pvNodeBlock);
        --iPvoOctTreeWalkNodeCount2048DC;
    }
}

// Address: 0x000C2D0B
struct PvoPatchListBlock *FindPvoPatchListBlock(short *pwObjectIndex, int iEntryCount)
{
    LOG_INCOMPLETE_FUNCTION()

    struct PvoPatchListBlock *pvListBlock = pvPvoPatchListBlockChainHead204954;
    struct PvoPatchListBlock *pvPrevListBlock = NULL;
    struct PvoPatchListBlock *pvNewListBlock;

    while (pvListBlock != NULL)
    {
        if (pvListBlock->wEntryCount12 == iEntryCount)
        {
            if (memcmp(pvListBlock->rgwEntryIndex18, pwObjectIndex, (size_t)(2 * iEntryCount)) == 0)
            {
                bPvoPatchListBlockMissing204948 = FALSE;
                return pvListBlock;
            }
        }
        else if (pvListBlock->wEntryCount12 < iEntryCount)
        {
            break;
        }
        pvPrevListBlock = pvListBlock;
        pvListBlock = pvListBlock->pvNextListBlock00;
    }

    bPvoPatchListBlockMissing204948 = TRUE;
    pvNewListBlock = (struct PvoPatchListBlock *)AllocateMemory(sizeof(PvoPatchListBlock) + (size_t)(2 * (iEntryCount - 1)));
    iPvoOctTreeWalkListSize204930 += iEntryCount;
    if (pvNewListBlock == NULL)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "pvolist.c");
        SysExit(2);
    }
    ++iPvoOctTreeWalkListCount2048F0;
    pvNewListBlock->pvNextListBlock00 = pvListBlock;
    pvNewListBlock->pvPrevListBlock04 = pvPrevListBlock;
    pvNewListBlock->pvLeafRecordNode08 = NULL;
    pvNewListBlock->wPatchRecordCount10 = 0;
    pvNewListBlock->wEntryCount12 = (short)iEntryCount;
    pvNewListBlock->iPatchListRecordOffset14 = -1;
    memcpy(pvNewListBlock->rgwEntryIndex18, pwObjectIndex, (size_t)(2 * iEntryCount));
    if (pvListBlock != NULL)
    {
        pvListBlock->pvPrevListBlock04 = pvNewListBlock;
    }
    if (pvPrevListBlock != NULL)
    {
        pvPrevListBlock->pvNextListBlock00 = pvNewListBlock;
    }
    else
    {
        pvPvoPatchListBlockChainHead204954 = pvNewListBlock;
    }
    return pvNewListBlock;
}

// Address: 0x000C2E7F
void UnlinkPvoPatchListBlock(struct PvoPatchListBlock *pvListBlock)
{
    LOG_INCOMPLETE_FUNCTION()

    if (pvListBlock != NULL)
    {
        iPvoOctTreeWalkListSize204930 -= (unsigned short)pvListBlock->wEntryCount12;
        if (pvListBlock->wPatchRecordCount10 != 0)
        {
            FreeMemory(pvListBlock->pvPatchRecordBlock0C);
        }
        if (pvListBlock->pvNextListBlock00 != NULL)
        {
            pvListBlock->pvNextListBlock00->pvPrevListBlock04 = pvListBlock->pvPrevListBlock04;
        }
        if (pvListBlock->pvPrevListBlock04 != NULL)
        {
            pvListBlock->pvPrevListBlock04->pvNextListBlock00 = pvListBlock->pvNextListBlock00;
        }
        if (pvPvoPatchListBlockChainHead204954 == pvListBlock)
        {
            pvPvoPatchListBlockChainHead204954 = pvListBlock->pvNextListBlock00;
        }
        FreeMemory(pvListBlock);
        --iPvoOctTreeWalkListCount2048F0;
    }
}

// Address: 0x000C2FA5
struct PvoOctNode *PlacePvoOctTreeLeafRecord(int iX, int iY, int iZ, struct PvoOctNode *pvLeafRecordBlock)
{
    LOG_INCOMPLETE_FUNCTION()

    struct PvoOctNode *pvCurrentNode = pvPvoOctTreeRootNode204718;
    IntPoint recOrigin;
    recOrigin.iX = recPvoOctTreeOrigin204720.iX;
    recOrigin.iY = recPvoOctTreeOrigin204720.iY;
    recOrigin.iZ = recPvoOctTreeOrigin204720.iZ;
    int iBaseSize = iPvoOctTreeBaseSize20471C;
    int iOctantCode;

    iPvoOctantPathDepth204970 = 0;
    for (;;)
    {
        iX -= recOrigin.iX;
        iY -= recOrigin.iY;
        iZ -= recOrigin.iZ;
        iOctantCode = (iZ > 0);
        if (iY > 0)
        {
            iOctantCode |= 2;
        }
        if (iX > 0)
        {
            iOctantCode |= 4;
        }
        rgiPvoOctantPath204758[iPvoOctantPathDepth204970] = iOctantCode;
        ++iPvoOctantPathDepth204970;
        if (iBaseSize <= 256)
        {
            break;
        }
        iBaseSize /= 2;
        recOrigin.iX = rgrecPvoOctantOffset1A73C2[iOctantCode].iX * iBaseSize;
        recOrigin.iY = rgrecPvoOctantOffset1A73C2[iOctantCode].iY * iBaseSize;
        recOrigin.iZ = rgrecPvoOctantOffset1A73C2[iOctantCode].iZ * iBaseSize;
        if (pvCurrentNode->rgpvChildNode14[iOctantCode] == NULL)
        {
            pvCurrentNode->rgpvChildNode14[iOctantCode] = AllocatePvoOctTreeBlock();
        }
        pvCurrentNode = pvCurrentNode->rgpvChildNode14[iOctantCode];
    }
    if (pvCurrentNode->rgpvChildNode14[iOctantCode] != NULL)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "pvolist.c");
        SysExit(2);
    }
    pvCurrentNode->rgpvChildNode14[iOctantCode] = pvLeafRecordBlock;
    return pvLeafRecordBlock;
}

// Address: 0x000C369D
static void ClearPvoOctTreeRecordStamps(int iStampMask)
{
    LOG_INCOMPLETE_FUNCTION()

    short *pwRecordStamp = pvPvoOctTreeObjectRecordBuffer2048D8;
    int iObjectCount;

    if ((iStampMask & 0x55) != 0)
    {
        iStampMask ^= 0x1FF;
        iObjectCount = iPvoOctTreeObjectCount2048E0;

        while (--iObjectCount != -1)
        {
            *pwRecordStamp = (short)(*pwRecordStamp & iStampMask);
            ++pwRecordStamp;
        }
    }
}

// Address: 0x000C3C8B
void CollapsePvoOctTreeRootNode()
{
    LOG_INCOMPLETE_FUNCTION()

    struct PvoOctNode *pvRootNode;
    int iOctantCode;
    int iChildCount;
    int iOnlyChildOctantCode;

    for (pvRootNode = pvPvoOctTreeRootNode204718; TRUE; pvRootNode = pvPvoOctTreeRootNode204718)
    {
        if (pvRootNode->recLeafLink08.pvLeafRecordNode != NULL)
        {
            break;
        }
        iOctantCode = 7;
        iChildCount = 0;
        iOnlyChildOctantCode = 0;
        do
        {
            if (pvRootNode->rgpvChildNode14[iOctantCode] != NULL)
            {
                ++iChildCount;
                iOnlyChildOctantCode = iOctantCode;
            }
            --iOctantCode;
        } while (iOctantCode != -1);
        if (iChildCount != 1)
        {
            break;
        }
        pvPvoOctTreeRootNode204718 = pvRootNode->rgpvChildNode14[iOnlyChildOctantCode];
        iPvoOctTreeBaseSize20471C /= 2;
        recPvoOctTreeOrigin204720.iX += iPvoOctTreeBaseSize20471C * rgrecPvoOctantOffset1A73C2[iOnlyChildOctantCode].iX;
        recPvoOctTreeOrigin204720.iY += iPvoOctTreeBaseSize20471C * rgrecPvoOctantOffset1A73C2[iOnlyChildOctantCode].iY;
        recPvoOctTreeOrigin204720.iZ += iPvoOctTreeBaseSize20471C * rgrecPvoOctantOffset1A73C2[iOnlyChildOctantCode].iZ;
        UnlinkPvoOctTreeBlock(pvRootNode);
    }
}

// Address: 0x000C3DEC
static void MarkPvoOctTreeWalkEntries(struct PvoPatchListBlock *pvListBlock, int iStamp)
{
    LOG_INCOMPLETE_FUNCTION()

    short *pwEntryIndex;
    int iEntryCount;
    int iObjectIndex;
#if defined(PORTED)
    int iMarkIndex = 0;
#else
    int iMarkIndex;
#endif

    if (pvListBlock != NULL)
    {
        iEntryCount = pvListBlock->wEntryCount12;
        pwEntryIndex = pvListBlock->rgwEntryIndex18;
        while (--iEntryCount != -1)
        {
            iObjectIndex = *pwEntryIndex++;
            if (iObjectIndex >= 0)
            {
                pvPvoOctTreeObjectRecordBuffer2048D8[iObjectIndex] = pvPvoOctTreeObjectRecordBuffer2048D8[iObjectIndex] | (short)iStamp;
                iMarkIndex = iObjectIndex;
            }
            else
            {
                while (++iObjectIndex != 1)
                {
                    ++iMarkIndex;
                    pvPvoOctTreeObjectRecordBuffer2048D8[(short)iMarkIndex] = pvPvoOctTreeObjectRecordBuffer2048D8[(short)iMarkIndex] | (short)iStamp;
                }
            }
        }
    }
}

// Address: 0x000C404F
static void WriteOctTreeFileTreeRecord(struct PvoOctNode *pvNodeBlock, FILE *file)
{
    LOG_INCOMPLETE_FUNCTION()

    char rgbRecord[64];
    char *pRecordImage;
    struct PvoOctNode *pvChildNode;
    int iChildCount;
    int iMask;
    int iOctantCode;

    pRecordImage = rgbRecord;
    memset(rgbRecord, 0, 30);
    if (pvNodeBlock->pvOwnerPatchList10 != NULL)
    {
        *(int *)(pRecordImage + PVO_TREE_RECORD_FILE_PATCH_OFFSET) = pvNodeBlock->pvOwnerPatchList10->iPatchListRecordOffset14;
    }
    else
    {
        *(int *)(pRecordImage + PVO_TREE_RECORD_FILE_PATCH_OFFSET) = -1;
    }

    iChildCount = 0;
    iMask = 1;
    for (iOctantCode = 0; iOctantCode < 8; iOctantCode++)
    {
        pvChildNode = pvNodeBlock->rgpvChildNode14[iOctantCode];
        if (pvChildNode != NULL)
        {
            *pRecordImage = *pRecordImage | (char)iMask;
            if (pvChildNode == (struct PvoOctNode *)-2)
            {
                *(int *)(pRecordImage + PVO_TREE_RECORD_FILE_FIXED_SIZE + PVO_TREE_RECORD_FILE_POINTER_SIZE * iChildCount) = -2;
            }
            else
            {
                *(int *)(pRecordImage + PVO_TREE_RECORD_FILE_FIXED_SIZE + PVO_TREE_RECORD_FILE_POINTER_SIZE * iChildCount) = pvChildNode->iPatchCount0C;
            }
            iChildCount++;
        }
        iMask *= 2;
    }

    fwrite(pRecordImage, 1, (size_t)(PVO_TREE_RECORD_FILE_FIXED_SIZE + PVO_TREE_RECORD_FILE_POINTER_SIZE * iChildCount), file);
}

// Address: 0x000C418B
static int CollectPvoOctTreeWalkRun(struct PvoPatchListRun *pRun, int iEntryCount)
{
    LOG_INCOMPLETE_FUNCTION()

    short *pwWalkIndex;
    int iStamp;
    int iBestRunCount;
    int iBestRunStart;
    int iSecondBestRunCount;
    int iRunCount;
    int iRunIndex;
    int iObjectIndex;
    int iIndex;

    pwWalkIndex = rgwPvoOctTreePatchIndexBuffer204750;
    iStamp = 2;
    iBestRunCount = 0;
    iBestRunStart = -1;
    iSecondBestRunCount = 0;
    iRunCount = 0;
    iRunIndex = iPvoOctTreePatchCount204754;
    if (iEntryCount != 0)
    {
        for (iIndex = 0; iIndex < iPvoOctTreePatchCount204754; iIndex++)
        {
            iObjectIndex = pwWalkIndex[iIndex];
            if (pvPvoOctTreeObjectRecordBuffer2048D8[iObjectIndex] != 0 && pvPvoOctTreeObjectRecordBuffer2048D8[iObjectIndex] != (short)iStamp)
            {
                if (iRunCount == 0)
                {
                    iRunIndex = iIndex;
                }
                pvPvoOctTreeObjectRecordBuffer2048D8[iObjectIndex] = (short)iStamp;
                iRunCount++;
            }
            else
            {
                if (iRunCount != 0)
                {
                    iStamp++;
                    if (((short)iStamp) == 0)
                    {
                        iStamp++;
                    }
                }
                if (iRunCount <= iBestRunCount)
                {
                    if (iRunCount > iSecondBestRunCount)
                    {
                        iSecondBestRunCount = iRunCount;
                    }
                }
                else
                {
                    iSecondBestRunCount = iBestRunCount;
                    iBestRunStart = iRunIndex;
                    iBestRunCount = iRunCount;
                }
                iRunCount = 0;
            }
        }
    }

    if (iRunCount >= iBestRunCount && iRunCount > 0)
    {
        iSecondBestRunCount = iBestRunCount;
        iBestRunStart = iRunIndex;
        iBestRunCount = iRunCount;
        iIndex = iBestRunCount;
        while (--iIndex != -1)
        {
            pvPvoOctTreeObjectRecordBuffer2048D8[(unsigned short)pwWalkIndex[iRunIndex]] = 0;
            iRunIndex++;
        }
        if (iSecondBestRunCount < 2)
        {
            iRunCount = 0;
            for (iIndex = 0; iIndex < iPvoOctTreeObjectCount2048E0; iIndex++)
            {
                if (pvPvoOctTreeObjectRecordBuffer2048D8[iIndex] != 0)
                {
                    pwWalkIndex[iRunIndex] = (short)iIndex;
                    pvPvoOctTreeObjectRecordBuffer2048D8[iIndex] = 0;
                    iRunIndex++;
                    iBestRunCount++;
                    iRunCount++;
                }
            }
            iPvoOctTreePatchCount204754 += iRunCount;
        }
    }
    else if (iBestRunCount > 1 || (iEntryCount == 1 && iBestRunStart != -1))
    {
        iRunIndex = iBestRunStart;
        iIndex = iBestRunCount;
        while (--iIndex != -1)
        {
            pvPvoOctTreeObjectRecordBuffer2048D8[(unsigned short)pwWalkIndex[iRunIndex]] = 0;
            iRunIndex++;
        }
    }
    else
    {
        iRunIndex = iPvoOctTreePatchCount204754;
        iBestRunStart = iPvoOctTreePatchCount204754;
        iBestRunCount = 0;
        for (iIndex = 0; iIndex < iPvoOctTreeObjectCount2048E0; iIndex++)
        {
            if (pvPvoOctTreeObjectRecordBuffer2048D8[iIndex] != 0)
            {
                pwWalkIndex[iRunIndex] = (short)iIndex;
                pvPvoOctTreeObjectRecordBuffer2048D8[iIndex] = 0;
                iRunIndex++;
                iBestRunCount++;
            }
        }
        iPvoOctTreePatchCount204754 += iBestRunCount;
    }

    pRun->wEntryCount = (short)iBestRunCount;
    pRun->iMapListStartIndex = iBestRunStart;
    return iEntryCount - iBestRunCount;
}

// Address: 0x000C4483
static void BuildPvoOctTreePatchListRecord(struct PvoPatchListBlock *pvListBlock)
{
    LOG_INCOMPLETE_FUNCTION()

    PvoPatchListRun rgRuns[PVO_PATCH_LIST_RECORD_RUN_COUNT];
    int iRunCount;
    int iEntryCount;

    iRunCount = 0;
    memset(pvPvoOctTreeObjectRecordBuffer2048D8, 0, 2 * (size_t)iPvoOctTreeObjectCount2048E0);
    MarkPvoOctTreeWalkEntries(pvListBlock, 1);
    iEntryCount = pvListBlock->wEntryCount12;
    while (iEntryCount > 0)
    {
        if (iRunCount == PVO_PATCH_LIST_RECORD_RUN_COUNT - 1)
        {
            iEntryCount = 0;
        }
        iEntryCount = CollectPvoOctTreeWalkRun(&rgRuns[iRunCount], iEntryCount);
        iRunCount++;
    }
    if (iRunCount != 0)
    {
        pvListBlock->wPatchRecordCount10 = (short)iRunCount;
        pvListBlock->pvPatchRecordBlock0C = AllocateMemory(PVO_PATCH_RECORD_SIZE * (size_t)iRunCount);
        if (pvListBlock->pvPatchRecordBlock0C == NULL)
        {
            dwSourceCodeLineNumber = __LINE__;
            strcpy(strSourceCodeFile, "pvolist.c");
            SysExit(2);
        }
        memcpy(pvListBlock->pvPatchRecordBlock0C, rgRuns, PVO_PATCH_RECORD_SIZE * (size_t)iRunCount);
    }
}

// Address: 0x000C455F
static void PrintPvoOctTreeWalkProgress()
{
    LOG_INCOMPLETE_FUNCTION()

    if ((iPvoOctTreeWalkSamplesLeft2048E4 % 100) == 0)
    {
        PrintTextAtCursor("ListSize: %d\n", iPvoOctTreePatchCount204754);
        PrintTextAtCursor("EstSize: %d\n", iPvoOctTreeWalkListSize204930);
        PrintTextAtCursor("Lists Left: %d\n", iPvoOctTreeWalkSamplesLeft2048E4);
        RefreshVideo(1);
    }
}

// Address: 0x000C45D3
static void BuildPvoOctTreeFileLayout()
{
    LOG_INCOMPLETE_FUNCTION()

    struct PvoOctNode *pvNodeBlock;
    struct PvoPatchListBlock *pvListBlock;
    struct PvoPatchListBlock *pvOwnerListBlock;
    int iChildCount;
    int iIndex;

    iPvoOctTreeFileRecordCount204938 = 0;
    iPvoOctTreeRecordCount2048EC = 0;
    iPvoOctTreeFilePatchListCount20493C = 0;
    iPvoOctTreePatchListChunkSize20494C = 0;
    pvNodeBlock = pvPvoOctTreeRootNode204718;
    while (pvNodeBlock != NULL)
    {
        iChildCount = 0;
        for (iIndex = 0; iIndex < 8; iIndex++)
        {
            if (pvNodeBlock->rgpvChildNode14[iIndex] != NULL)
            {
                iChildCount++;
            }
        }
        pvNodeBlock->iPatchCount0C = iPvoOctTreeRecordCount2048EC;
        iPvoOctTreeRecordCount2048EC += PVO_TREE_RECORD_FILE_POINTER_SIZE * iChildCount + PVO_TREE_RECORD_FILE_FIXED_SIZE;
        pvOwnerListBlock = pvNodeBlock->pvOwnerPatchList10;
        if (pvOwnerListBlock != NULL && pvOwnerListBlock->iPatchListRecordOffset14 == -1)
        {
            pvOwnerListBlock->iPatchListRecordOffset14 = -2;
            iPvoOctTreeFilePatchListCount20493C++;
        }
        pvNodeBlock = pvNodeBlock->pvPrevNodeBlock04;
        iPvoOctTreeFileRecordCount204938++;
    }

    for (iIndex = 0; iIndex < iPvoOctTreeObjectCount2048E0; iIndex++)
    {
        rgwPvoOctTreePatchIndexBuffer204750[iIndex] = (short)iIndex;
    }
    iPvoOctTreePatchCount204754 = iPvoOctTreeObjectCount2048E0;

    pvListBlock = pvPvoPatchListBlockChainHead204954;
    iPvoOctTreeWalkSamplesLeft2048E4 = iPvoOctTreeWalkListCount2048F0;
    while (pvListBlock != NULL)
    {
        if (pvListBlock->iPatchListRecordOffset14 == -2)
        {
            BuildPvoOctTreePatchListRecord(pvListBlock);
            pvListBlock->iPatchListRecordOffset14 = iPvoOctTreePatchListChunkSize20494C;
            iPvoOctTreePatchListChunkSize20494C += PVO_PATCH_RECORD_SIZE * pvListBlock->wPatchRecordCount10 + 1;
            PrintPvoOctTreeWalkProgress();
        }
        pvListBlock = pvListBlock->pvNextListBlock00;
        iPvoOctTreeWalkSamplesLeft2048E4--;
    }
}

// Address: 0x000C474C
void WritePvoOctTreeFile(char *strFileName)
{
    LOG_INCOMPLETE_FUNCTION()

    int rgdwHeader[PVO_HEADER_DWORD_COUNT];
    FILE *file;
    unsigned int dwChunkSize;
    struct PvoOctNode *pvNodeBlock;
    struct PvoPatchListBlock *pvListBlock;

    CloseSession();
    if (iPvoOctTreeWalkListSize204930 != 0)
    {
        rgwPvoOctTreePatchIndexBuffer204750 = (short *)AllocateMemory(8 * (size_t)iPvoOctTreeWalkListSize204930);
        if (rgwPvoOctTreePatchIndexBuffer204750 == NULL)
        {
            rgwPvoOctTreePatchIndexBuffer204750 = (short *)AllocateMemory(4 * (size_t)iPvoOctTreeWalkListSize204930);
            if (rgwPvoOctTreePatchIndexBuffer204750 == NULL)
            {
                dwSourceCodeLineNumber = __LINE__;
                strcpy(strSourceCodeFile, "pvolist.c");
                SysExit(2);
            }
        }
        memset(rgwPvoOctTreePatchIndexBuffer204750, 0, 4 * (size_t)iPvoOctTreeWalkListSize204930);
        BuildPvoOctTreeFileLayout();
        file = fopenRedguard(strFileName, "wb");
        if (file == NULL)
        {
            dwSourceCodeLineNumber = __LINE__;
            strcpy(strSourceCodeFile, "pvolist.c");
            SysExit(121);
        }

        fwrite("OCTH", 4, 1, file);
        dwChunkSize = _byteswap_ulong(PVO_HEADER_SIZE);
        fwrite(&dwChunkSize, 4, 1, file);
        rgdwHeader[0] = 10;
        rgdwHeader[1] = iPvoOctTreeFileRecordCount204938;
        rgdwHeader[2] = iPvoOctTreeFilePatchListCount20493C;
        rgdwHeader[3] = iPvoOctTreePatchCount204754;
        rgdwHeader[4] = 0;
        rgdwHeader[5] = iPvoOctTreeBaseSize20471C;
        *(IntPoint *)&rgdwHeader[6] = recPvoOctTreeOrigin204720;
        memset(&rgdwHeader[9], 0, (PVO_HEADER_DWORD_COUNT - 9) * sizeof(int));
        fwrite(rgdwHeader, PVO_HEADER_SIZE, 1, file);

        fwrite("OCTR", 4, 1, file);
        dwChunkSize = _byteswap_ulong((unsigned int)iPvoOctTreeRecordCount2048EC);
        fwrite(&dwChunkSize, 4, 1, file);
        for (pvNodeBlock = pvPvoOctTreeRootNode204718; pvNodeBlock != NULL; pvNodeBlock = pvNodeBlock->pvPrevNodeBlock04)
        {
            WriteOctTreeFileTreeRecord(pvNodeBlock, file);
        }

        fwrite("PLST", 4, 1, file);
        dwChunkSize = _byteswap_ulong((unsigned int)iPvoOctTreePatchListChunkSize20494C);
        fwrite(&dwChunkSize, 4, 1, file);
        for (pvListBlock = pvPvoPatchListBlockChainHead204954; pvListBlock != NULL; pvListBlock = pvListBlock->pvNextListBlock00)
        {
            WriteOctTreePatchListBlock(pvListBlock, file);
        }

        fwrite("MLST", 4, 1, file);
        dwChunkSize = _byteswap_ulong((unsigned int)(PVO_MAP_LIST_RECORD_SIZE * iPvoOctTreePatchCount204754));
        fwrite(&dwChunkSize, 4, 1, file);
        fwrite(rgwPvoOctTreePatchIndexBuffer204750, PVO_MAP_LIST_RECORD_SIZE, (size_t)iPvoOctTreePatchCount204754, file);

        fwrite("END ", 4, 1, file);
        dwChunkSize = 0;
        fwrite(&dwChunkSize, 4, 1, file);
        CloseFile(file);
    }
}

// Address: 0x000C4A02
void FreePvoOctTreeWalk()
{
    LOG_INCOMPLETE_FUNCTION()

    while (pvPvoOctTreeBlockChainHead204958 != NULL)
    {
        UnlinkPvoOctTreeBlock(pvPvoOctTreeBlockChainHead204958);
    }
    while (pvPvoPatchListBlockChainHead204954 != NULL)
    {
        UnlinkPvoPatchListBlock(pvPvoPatchListBlockChainHead204954);
    }
    FreeMemory(pwPvoOctTreeObjectIndexBuffer204950);
    FreeMemory(pvPvoOctTreeObjectRecordBuffer2048D8);
}

// Address: 0x000C4A6D
// Address: 0x000C4A6D
void CollectPvoObjectBounds(IntPoint *precMin, IntPoint *precMax)
{
    LOG_INCOMPLETE_FUNCTION()

    MapStaticRecord *pvStaticRecord = (MapStaticRecord *)pvRaiChain1A6406->pvStaticBlock;
    ObjectRecord **ppvFlaggedObject = pvWorldFlaggedObjectTable1A3F78;
    ObjectRecord *pvObject;
    int iStaticIndex;
    int iFlaggedIndex;
    int iObjectIndex = 0;
    int iRadiusExtent;
    IntPoint recMinimum;
    IntPoint recMaximum;
    FloatPoint recMinimumFloat;
    FloatPoint recMaximumFloat;
    int iBackPlane;

    precMin->iX = precMin->iY = precMin->iZ = 0;
    precMax->iX = precMax->iY = precMax->iZ = 0;

    for (iStaticIndex = 0; iStaticIndex < iPvoOctTreeStaticObjectCount2048E8; ++iStaticIndex)
    {
        if (pvStaticRecord->pvDataBlock != NULL)
        {
            pvStaticRecord->pvAnimation->recAngle.iX = iObjectIndex;
            iRadiusExtent = (int)pvStaticRecord->pvDataBlock->fRadius;
            recMinimum.iX = pvStaticRecord->recPosition.iX - iRadiusExtent;
            recMinimum.iY = pvStaticRecord->recPosition.iY - iRadiusExtent;
            recMinimum.iZ = pvStaticRecord->recPosition.iZ - iRadiusExtent;
            recMaximum.iX = pvStaticRecord->recPosition.iX + iRadiusExtent;
            recMaximum.iY = pvStaticRecord->recPosition.iY + iRadiusExtent;
            recMaximum.iZ = pvStaticRecord->recPosition.iZ + iRadiusExtent;
            if (recMinimum.iX <= precMin->iX)
            {
                precMin->iX = recMinimum.iX;
            }
            if (recMinimum.iY <= precMin->iY)
            {
                precMin->iY = recMinimum.iY;
            }
            if (recMinimum.iZ <= precMin->iZ)
            {
                precMin->iZ = recMinimum.iZ;
            }
            if (recMaximum.iX >= precMax->iX)
            {
                precMax->iX = recMaximum.iX;
            }
            if (recMaximum.iY >= precMax->iY)
            {
                precMax->iY = recMaximum.iY;
            }
            if (recMaximum.iZ >= precMax->iZ)
            {
                precMax->iZ = recMaximum.iZ;
            }
        }
        ++pvStaticRecord;
        ++iObjectIndex;
    }

    for (iFlaggedIndex = 0; iFlaggedIndex < iWorldFlaggedObjectCount1A3F7C; ++iFlaggedIndex)
    {
        pvObject = *ppvFlaggedObject;
        if (pvObject->pv3DArtFrame != NULL)
        {
            pvObject->pvAnimationBlock = &pvObject->recAnimation;
            pvObject->pvAnimationBlock->pvSubBlock = pvObject->pv3DArtFrame;
            pvObject->pvAnimationBlock->recAngle.iX = iObjectIndex;
#if defined(PORTED)
            iRadiusExtent = (int)PortedArtFrameRadius(pvObject);
#else
            iRadiusExtent = (int)pvObject->pv3DArtFrame->fRadius;
#endif
            recMinimumFloat.fltX = pvObject->recAnimation.recPosition.fltX - (float)iRadiusExtent;
            recMinimumFloat.fltY = pvObject->recAnimation.recPosition.fltY - (float)iRadiusExtent;
            recMinimumFloat.fltZ = pvObject->recAnimation.recPosition.fltZ - (float)iRadiusExtent;
            recMaximumFloat.fltX = (float)iRadiusExtent + pvObject->recAnimation.recPosition.fltX;
            recMaximumFloat.fltY = (float)iRadiusExtent + pvObject->recAnimation.recPosition.fltY;
            recMaximumFloat.fltZ = (float)iRadiusExtent + pvObject->recAnimation.recPosition.fltZ;
            if ((float)precMin->iX < recMinimumFloat.fltX)
            {
                recMinimumFloat.fltX = (float)precMin->iX;
            }
            precMin->iX = (int)recMinimumFloat.fltX;
            if ((float)precMin->iY < recMinimumFloat.fltY)
            {
                recMinimumFloat.fltY = (float)precMin->iY;
            }
            precMin->iY = (int)recMinimumFloat.fltY;
            if ((float)precMin->iZ < recMinimumFloat.fltZ)
            {
                recMinimumFloat.fltZ = (float)precMin->iZ;
            }
            precMin->iZ = (int)recMinimumFloat.fltZ;
            if ((float)precMax->iX > recMaximumFloat.fltX)
            {
                recMaximumFloat.fltX = (float)precMax->iX;
            }
            precMax->iX = (int)recMaximumFloat.fltX;
            if ((float)precMax->iY > recMaximumFloat.fltY)
            {
                recMaximumFloat.fltY = (float)precMax->iY;
            }
            precMax->iY = (int)recMaximumFloat.fltY;
            if ((float)precMax->iZ > recMaximumFloat.fltZ)
            {
                recMaximumFloat.fltZ = (float)precMax->iZ;
            }
            precMax->iZ = (int)recMaximumFloat.fltZ;
        }
        ++ppvFlaggedObject;
        ++iObjectIndex;
    }

    if (perhaps_bPvoMovieDebugTreeBuild1A744C != 0)
    {
        iBackPlane = recXngineClipPlanes2009F0.iBackPlaneSHL8 >> 8;
        precMin->iX -= iBackPlane;
        precMin->iY -= iBackPlane;
        precMin->iZ -= iBackPlane;
        precMax->iX += iBackPlane;
        precMax->iY += iBackPlane;
        precMax->iZ += iBackPlane;
        if (precMax->iY > 0)
        {
            precMax->iY = 0;
        }
    }

    precMin->iX -= 255;
    precMin->iY -= 255;
    precMin->iZ -= 255;
    precMax->iX += 255;
    precMax->iY += 255;
    precMax->iZ += 255;
    precMin->iX = PvoFloorDivideBy256(precMin->iX) << 8;
    precMin->iY = PvoFloorDivideBy256(precMin->iY) << 8;
    precMin->iZ = PvoFloorDivideBy256(precMin->iZ) << 8;
    precMax->iX = PvoFloorDivideBy256(precMax->iX) << 8;
    precMax->iY = PvoFloorDivideBy256(precMax->iY) << 8;
    precMax->iZ = PvoFloorDivideBy256(precMax->iZ) << 8;
}

// Address: 0x000C4F90
void BuildPvoOctTreeVolume()
{
    LOG_INCOMPLETE_FUNCTION()

    IntPoint recBoundsMin;
    IntPoint recBoundsMax;
    int iLargestExtent;
    int iBaseSize;

    pvPvoOctTreeBlockChainHead204958 = NULL;
    pvPvoPatchListBlockChainHead204954 = NULL;
    iPvoOctTreeWalkNodeCount2048DC = 0;
    iPvoOctTreeWalkListCount2048F0 = 0;
    iPvoOctTreeWalkListSize204930 = 0;
    iPvoOctTreeStaticObjectCount2048E8 = pvRaiChain1A6406->iStaticCount;
    iPvoOctTreeFlaggedObjectCount204940 = iWorldFlaggedObjectCount1A3F7C;
    iPvoOctTreeObjectCount2048E0 = iWorldFlaggedObjectCount1A3F7C + iPvoOctTreeStaticObjectCount2048E8;
    pvPvoOctTreeObjectRecordBuffer2048D8 = AllocateMemory(2 * (size_t)iPvoOctTreeObjectCount2048E0);
    if (pvPvoOctTreeObjectRecordBuffer2048D8 == NULL)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "pvolist.c");
        SysExit(2);
    }
    pwPvoOctTreeObjectIndexBuffer204950 = AllocateMemory(2 * (size_t)iPvoOctTreeObjectCount2048E0);
    if (pwPvoOctTreeObjectIndexBuffer204950 == NULL)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "pvolist.c");
        SysExit(2);
    }
    pvPvoOctTreeRootNode204718 = AllocatePvoOctTreeBlock();
    if (pvPvoOctTreeRootNode204718 == NULL)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "pvolist.c");
        SysExit(2);
    }
    CollectPvoObjectBounds(&recBoundsMin, &recBoundsMax);
    recPvoOctTreeVolumeSize204744.iX = recBoundsMax.iX - recBoundsMin.iX;
    recPvoOctTreeVolumeSize204744.iY = recBoundsMax.iY - recBoundsMin.iY;
    recPvoOctTreeVolumeSize204744.iZ = recBoundsMax.iZ - recBoundsMin.iZ;
    iLargestExtent = recPvoOctTreeVolumeSize204744.iX;
    if (iLargestExtent <= recPvoOctTreeVolumeSize204744.iY)
    {
        iLargestExtent = recPvoOctTreeVolumeSize204744.iY;
    }
    if (iLargestExtent <= recPvoOctTreeVolumeSize204744.iZ)
    {
        iLargestExtent = recPvoOctTreeVolumeSize204744.iZ;
    }
    iBaseSize = PvoOctTreeBaseSizeSearchStart;
    while (iLargestExtent <= iBaseSize && iBaseSize > 512)
    {
        iBaseSize /= 2;
    }
    iPvoOctTreeBaseSize20471C = iBaseSize;
    recPvoOctTreeOrigin204720.iX = recBoundsMax.iX - iBaseSize;
    recPvoOctTreeOrigin204720.iY = recBoundsMax.iY - iBaseSize;
    recPvoOctTreeOrigin204720.iZ = recBoundsMax.iZ - iBaseSize;
    recPvoOctTreeVolumeMin20472C = recBoundsMin;
    recPvoOctTreeVolumeMax204738 = recBoundsMax;
    iPvoOctTreePatchCount204754 = 0;
}

// Address: 0x000C5528
// Address: 0x000C5528
int PvoAddPatchRecord(int iObjectIndex)
{
    LOG_INCOMPLETE_FUNCTION()

    int iPatchRecordCount = recPvoListState1A7386.iPatchRecordCount;
    int iIndex;

    for (iIndex = 0; iIndex < iPvoEntryCount1A73BE; ++iIndex)
    {
        if (rgwPvoObjectIndex1A73BA[iIndex] == iObjectIndex)
        {
            return 2;
        }
    }

    for (iIndex = 0; iIndex < iPatchRecordCount; ++iIndex)
    {
        if (recPvoListState1A7386.pPatchBlock[iIndex].wObjectIndex == iObjectIndex
            && recPvoListState1A7386.pPatchBlock[iIndex].iTreeRecordIndex == iPvoTreeRecordIndex204980)
        {
            return 2;
        }
    }

    if (bPvoListModified204984 >= PVO_PATCH_HEADROOM_RECORD_COUNT)
    {
        return 3;
    }

    recPvoListState1A7386.pPatchBlock[iIndex].wObjectIndex = (short)iObjectIndex;
    recPvoListState1A7386.pPatchBlock[iIndex].iTreeRecordIndex = iPvoTreeRecordIndex204980;
    ++recPvoListState1A7386.iPatchRecordCount;
    ++bPvoListModified204984;
    pvPvoTreeWalkRecord204978 = (struct PvoTreeRecord *)-1;

    return 0;
}

// Address: 0x000C5630
// Address: 0x000C5630
int PvoDeletePatchRecord(int iObjectIndex)
{
    LOG_INCOMPLETE_FUNCTION()

    int iPatchRecordCount = recPvoListState1A7386.iPatchRecordCount;
    int iIndex;
    int iNewRecordCount;

    if (iPatchRecordCount == 0)
    {
        return 3;
    }

    for (iIndex = 0; iIndex < iPatchRecordCount; ++iIndex)
    {
        if (recPvoListState1A7386.pPatchBlock[iIndex].wObjectIndex == iObjectIndex
            && recPvoListState1A7386.pPatchBlock[iIndex].iTreeRecordIndex == iPvoTreeRecordIndex204980)
        {
            break;
        }
    }

    if (iIndex >= iPatchRecordCount)
    {
        return 2;
    }

    iNewRecordCount = --recPvoListState1A7386.iPatchRecordCount;

    if (bPvoListModified204984 <= 1)
    {
        bPvoListModified204984 = 1;
    }
    else
    {
        --bPvoListModified204984;
    }

    pvPvoTreeWalkRecord204978 = (struct PvoTreeRecord *)-1;

    while (iIndex < iNewRecordCount)
    {
        recPvoListState1A7386.pPatchBlock[iIndex] = recPvoListState1A7386.pPatchBlock[iIndex + 1];
        ++iIndex;
    }

    return 0;
}

// Address: 0x000C5724
// Address: 0x000C5724
int AddPvoPatchForPickedObject(struct AnimationRecord *pvAnimationRecord)
{
    LOG_INCOMPLETE_FUNCTION()

    MapStaticRecord *pvStaticBlock = (MapStaticRecord *)pvRaiChain1A6406->pvStaticBlock;
    int iEntryIndex;
    int iFlaggedEntry;

    if (iPvoTreeRecordIndex204980 == 0)
    {
        return 2;
    }

    for (iEntryIndex = 0; iEntryIndex < pvRaiChain1A6406->iStaticCount; ++iEntryIndex)
    {
        if (pvStaticBlock[iEntryIndex].pvAnimation == pvAnimationRecord)
        {
            return PvoAddPatchRecord(iEntryIndex);
        }
    }

    for (iFlaggedEntry = 0; iFlaggedEntry < iWorldFlaggedObjectCount1A3F7C; ++iFlaggedEntry, ++iEntryIndex)
    {
        if (pvWorldFlaggedObjectTable1A3F78[iFlaggedEntry]->pvAnimationBlock == pvAnimationRecord)
        {
            return PvoAddPatchRecord(iEntryIndex);
        }
    }

    return 1;
}

// Address: 0x000C57F5
// Address: 0x000C57F5
int DeletePvoPatchForPickedObject(struct AnimationRecord *pvAnimationRecord)
{
    LOG_INCOMPLETE_FUNCTION()

    MapStaticRecord *pvStaticBlock = (MapStaticRecord *)pvRaiChain1A6406->pvStaticBlock;
    int iEntryIndex;
    int iFlaggedEntry;

    if (iPvoTreeRecordIndex204980 == 0)
    {
        return 2;
    }

    for (iEntryIndex = 0; iEntryIndex < pvRaiChain1A6406->iStaticCount; ++iEntryIndex)
    {
        if (pvStaticBlock[iEntryIndex].pvAnimation == pvAnimationRecord)
        {
            return PvoDeletePatchRecord(iEntryIndex);
        }
    }

    for (iFlaggedEntry = 0; iFlaggedEntry < iWorldFlaggedObjectCount1A3F7C; ++iFlaggedEntry, ++iEntryIndex)
    {
        if (pvWorldFlaggedObjectTable1A3F78[iFlaggedEntry]->pvAnimationBlock == pvAnimationRecord)
        {
            return PvoDeletePatchRecord(iEntryIndex);
        }
    }

    return 1;
}

// Address: 0x000C5E05
void RunObjectPickLoop()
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
        if (iMouseX > rec3dfxBoardSize1A7DE8.iWidthMinusOne - 1)
        {
            iMouseX = rec3dfxBoardSize1A7DE8.iWidthMinusOne - 1;
        }
        if (iMouseY > rec3dfxBoardSize1A7DE8.iHeightMinusOne - 1)
        {
            iMouseY = rec3dfxBoardSize1A7DE8.iHeightMinusOne - 1;
        }
        SetupSceneFog();
        ClearRenderCounters();
        if (iXngineSunBrightness1A3669 > 0)
        {
            recEffectDrawLight2009F8.recPosition.iX = recXngineSunDirection1A365D.iX;
            recEffectDrawLight2009F8.recPosition.iY = recXngineSunDirection1A365D.iY;
            recEffectDrawLight2009F8.recPosition.iZ = recXngineSunDirection1A365D.iZ;
            recEffectDrawLight2009F8.recColor.wRed = (int)recXngineSunColor1A6F29.recColor.fltRed;
            recEffectDrawLight2009F8.recColor.wGreen = (int)recXngineSunColor1A6F29.recColor.fltGreen;
            recEffectDrawLight2009F8.recColor.wBlue = (int)recXngineSunColor1A6F29.recColor.fltBlue;
            recEffectDrawLight2009F8.wIntensity = iXngineSunBrightness1A3669;
            recEffectDrawLight2009F8.wRadius = 0;
            PushLightRecord(&recEffectDrawLight2009F8, 1);
        }
        perhaps_iXngineSceneChanged1A36B2 = iSceneChanged;
        DrawFrameObjectAnimations();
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
        RefreshVideo(1);
    }

    PopTextState();
    bKeyboardDataFlag1A79AB = 0;
    perhaps_iXngineSceneChanged1A36B2 = iSceneChanged;
}

// Address: 0x000C5FC6
// Address: 0x000C5FC6
void RunPvoDebugFlyThrough()
{
    LOG_INCOMPLETE_FUNCTION()

    int rgPrevOctantPath[16];
    IntPoint recDelta;
    int bDebugInfo;
    MapMarkerRecord *pMapMarkerRecord;
    int iStep;
    int iTurn;
    int iClank;
    int bDebugSound;
    int iIndex;

    bDebugInfo = TRUE;
    bDebugSound = TRUE;
    Set3dfxTextState(NULL, 0);
    PushText(pvRedSelFont, 0, 1, strTextBuffer200CB8);
    iSn = 1;
    bCameraGlideMoveActive1A36D6 = 0;
    pMapMarkerRecord = GetMapMarker(0);
    recCameraState1DE95C.recSceneState.recPosition.iX = pMapMarkerRecord->recPosition.iX << 8;
    recCameraState1DE95C.recSceneState.recPosition.iY = pMapMarkerRecord->recPosition.iY << 8;
    recCameraState1DE95C.recSceneState.recPosition.iZ = pMapMarkerRecord->recPosition.iZ << 8;

    while (TRUE)
    {
        PrepareFrameRate();
        iStep = (8000 * recFrameTimingState1EEBF4.iFrameStepPublished) >> 8;
        if (recKeyboardData2055C0.rgKeyState[54] | recKeyboardData2055C0.rgKeyState[42])
        {
            iStep /= 3;
        }
        iTurn = (48 * recFrameTimingState1EEBF4.iFrameStepPublished) >> 8;
        recDelta.iX = 0;
        recDelta.iY = 0;
        recDelta.iZ = 0;
        if (recKeyboardData2055C0.rgKeyState[72] != 0)
        {
            recDelta.iZ = iStep;
        }
        if (recKeyboardData2055C0.rgKeyState[76] != 0)
        {
            recDelta.iZ = -iStep;
        }
        if (recKeyboardData2055C0.rgKeyState[81] != 0)
        {
            recDelta.iX = iStep;
        }
        if (recKeyboardData2055C0.rgKeyState[79] != 0)
        {
            recDelta.iX = -iStep;
        }
        if (recKeyboardData2055C0.rgKeyState[53] != 0)
        {
            recDelta.iY = -iStep;
        }
        if (recKeyboardData2055C0.rgKeyState[80] != 0)
        {
            recDelta.iY = iStep;
        }
        if (recKeyboardData2055C0.rgKeyState[77] != 0)
        {
            recCameraState1DE95C.recSceneState.recAngle.iY = (iTurn + recCameraState1DE95C.recSceneState.recAngle.iY) & 0x7FF;
        }
        if (recKeyboardData2055C0.rgKeyState[75] != 0)
        {
            recCameraState1DE95C.recSceneState.recAngle.iY = (recCameraState1DE95C.recSceneState.recAngle.iY - iTurn) & 0x7FF;
        }
        if (recKeyboardData2055C0.rgKeyState[73] != 0)
        {
            recCameraState1DE95C.recSceneState.recAngle.iX = (iTurn + recCameraState1DE95C.recSceneState.recAngle.iX) & 0x7FF;
        }
        if (recKeyboardData2055C0.rgKeyState[55] != 0)
        {
            recCameraState1DE95C.recSceneState.recAngle.iX = (recCameraState1DE95C.recSceneState.recAngle.iX - iTurn) & 0x7FF;
        }
        if (recKeyboardData2055C0.rgKeyState[83] != 0)
        {
            recCameraState1DE95C.recSceneState.recAngle.iX = 0;
        }
        if (recKeyboardData2055C0.rgKeyState[1] != 0)
        {
            break;
        }
        if (recKeyboardData2055C0.rgKeyState[30] != 0)
        {
            bPvoPatchFlag204988 = TRUE;
            RunObjectPickLoop();
            bPvoPatchFlag204988 = FALSE;
            if (pvCursorSegmentRecord1A424C != NULL)
            {
                AddPvoPatchForPickedObject(pvCursorSegmentRecord1A424C);
            }
        }
        if (recKeyboardData2055C0.rgKeyState[32] != 0)
        {
            RunObjectPickLoop();
            if (pvCursorSegmentRecord1A424C != NULL)
            {
                DeletePvoPatchForPickedObject(pvCursorSegmentRecord1A424C);
            }
        }
        if (recKeyboardData2055C0.rgKeyState[31] != 0)
        {
            bDebugSound ^= 1;
            while (recKeyboardData2055C0.rgKeyState[31] != 0)
            {
#if defined(PORTED)
                    Keyboard_Pump();
                    delay(1);
#endif
            }
        }
        if (recKeyboardData2055C0.rgKeyState[57] != 0)
        {
            bPvoPatchFlag204988 ^= 1;
            while (recKeyboardData2055C0.rgKeyState[57] != 0)
            {
#if defined(PORTED)
                    Keyboard_Pump();
                    delay(1);
#endif
            }
        }
        if (recKeyboardData2055C0.rgKeyState[23] != 0)
        {
            bDebugInfo ^= 1;
            while (recKeyboardData2055C0.rgKeyState[23] != 0)
            {
#if defined(PORTED)
                    Keyboard_Pump();
                    delay(1);
#endif
            }
        }
        RotatePositionByMatrix(&recDelta.iX, &recDelta.iY, &recDelta.iZ, rgflt3dfxCameraMatrix2C2208);
        recCameraState1DE95C.recSceneState.recPosition.iX += recDelta.iX;
        recCameraState1DE95C.recSceneState.recPosition.iY += recDelta.iY;
        recCameraState1DE95C.recSceneState.recPosition.iZ += recDelta.iZ;
        BuildMapChainAtPosition(PvoFloorDivideBy256(recCameraState1DE95C.recSceneState.recPosition.iX), PvoFloorDivideBy256(recCameraState1DE95C.recSceneState.recPosition.iZ), 0);
        NewScene();
        if (iXngineSunBrightness1A3669 > 0)
        {
            recEffectDrawLight2009F8.recPosition.iX = recXngineSunDirection1A365D.iX;
            recEffectDrawLight2009F8.recPosition.iY = recXngineSunDirection1A365D.iY;
            recEffectDrawLight2009F8.recPosition.iZ = recXngineSunDirection1A365D.iZ;
            recEffectDrawLight2009F8.recColor.wRed = (int)recXngineSunColor1A6F29.recColor.fltRed;
            recEffectDrawLight2009F8.recColor.wGreen = (int)recXngineSunColor1A6F29.recColor.fltGreen;
            recEffectDrawLight2009F8.recColor.wBlue = (int)recXngineSunColor1A6F29.recColor.fltBlue;
            recEffectDrawLight2009F8.wIntensity = iXngineSunBrightness1A3669;
            recEffectDrawLight2009F8.wRadius = 0;
            PushLightRecord(&recEffectDrawLight2009F8, 1);
        }
        BuildPvoTreeRecordEntries();
        if (bDebugSound != 0)
        {
            iClank = -1;
            for (iIndex = 0; iIndex < iPvoOctantPathDepth204970; ++iIndex)
            {
                if (rgiPvoOctantPath204758[iIndex] != rgPrevOctantPath[iIndex])
                {
                    iClank += 50;
                }
                rgPrevOctantPath[iIndex] = rgiPvoOctantPath204758[iIndex];
            }
            if (iClank > 0)
            {
                GetSoundEffectHandle(recCombatSwordClanks1F057C.iSwordClank1, 0, 0x20, 5 * iClank);
            }
        }
        DrawFrameObjectAnimations();
        if (bDebugInfo != 0)
        {
            for (iIndex = 0; iIndex < iPvoOctantPathDepth204970; ++iIndex)
            {
                DebugPrint5E89E("%d", rgiPvoOctantPath204758[iIndex]);
            }
            DebugPrint5E89E("ocount: %d", iPvoEntryCount1A73BE);
            DebugPrint5E89E("POS:%x,%x,%x", (int)rec3dfxCameraPosition2CA268.recPosition.fltX, (int)rec3dfxCameraPosition2CA268.recPosition.fltY, (int)rec3dfxCameraPosition2CA268.recPosition.fltZ);
            DebugPrint5E89E("FPS: %d", recFrameTimingState1EEBF4.iFrameRatePublished);
            DebugPrint5E89E("PATCHES: %d, Node: %d", recPvoListState1A7386.iPatchRecordCount, iPvoNodePatchCount204974);
        }
        RenderScene();
        RefreshVideo(1);
    }
}

// Address: 0x000C64AC
int SortAndCompactPvoObjectIndexArray(short *pwObjectIndex, int iEntryCount)
{
    LOG_INCOMPLETE_FUNCTION()

    int iLastEntryIndex = iEntryCount - 1;
    int i;
    int j;
    int k;
    short wObjectIndex;

    for (i = 0; i < iLastEntryIndex; ++i)
    {
        for (j = i + 1; j <= iLastEntryIndex; ++j)
        {
            if (pwObjectIndex[j] == pwObjectIndex[i])
            {
                for (k = j; k < iLastEntryIndex; ++k)
                {
                    pwObjectIndex[k] = pwObjectIndex[k + 1];
                }
                --iLastEntryIndex;
            }
            else if (pwObjectIndex[j] < pwObjectIndex[i])
            {
                wObjectIndex = pwObjectIndex[i];
                pwObjectIndex[i] = pwObjectIndex[j];
                pwObjectIndex[j] = wObjectIndex;
            }
        }
    }
    return iLastEntryIndex + 1;
}

// Address: 0x000C65B4
void BuildPvoOctTreeWalkFrame(IntPoint *precPosition)
{
    LOG_INCOMPLETE_FUNCTION()

    struct PvoPatchListBlock *pvOwnerListBlock;
    struct PvoOctNode *pvLeafRecordBlock;
    int iEntryCount = BuildPvoTreeRecordEntries();

    rec3dfxCameraPosition2CA268.recPosition.fltX = (float)precPosition->iX;
    rec3dfxCameraPosition2CA268.recPosition.fltY = (float)precPosition->iY;
    rec3dfxCameraPosition2CA268.recPosition.fltZ = (float)precPosition->iZ;
    if (iEntryCount != 0)
    {
        iEntryCount = SortAndCompactPvoObjectIndexArray(rgwPvoObjectIndex1A73BA, iEntryCount);
        pvOwnerListBlock = FindPvoPatchListBlock(rgwPvoObjectIndex1A73BA, iEntryCount);
        pvLeafRecordBlock = pvOwnerListBlock->pvLeafRecordNode08;
        if (pvLeafRecordBlock == NULL)
        {
            pvLeafRecordBlock = AllocatePvoOctTreeBlock();
            pvLeafRecordBlock->pvOwnerPatchList10 = pvOwnerListBlock;
            pvOwnerListBlock->pvLeafRecordNode08 = pvLeafRecordBlock;
        }
        ++pvLeafRecordBlock->recLeafLink08.iEntryCount;
        PlacePvoOctTreeLeafRecord(precPosition->iX, precPosition->iY, precPosition->iZ, pvLeafRecordBlock);
    }
    if (bPvoTreeWalkDebug1A7450 != 0 || iPvoOctTreeWalkSamplesLeft2048E4 % 1000 == 0)
    {
        PrintTextAtCursor("X: %d, MAX = %d\n", precPosition->iX, recPvoOctTreeVolumeMax204738.iX);
        PrintTextAtCursor("Y: %d, MAX = %d\n", precPosition->iY, recPvoOctTreeVolumeMax204738.iY);
        PrintTextAtCursor("Z: %d, MAX = %d\n", precPosition->iZ, recPvoOctTreeVolumeMax204738.iZ);
        PrintTextAtCursor("Nodes: %d, Lists: %d\n", iPvoOctTreeWalkNodeCount2048DC, iPvoOctTreeWalkListCount2048F0);
        PrintTextAtCursor("ListSize: %d\n", iPvoOctTreeWalkListSize204930);
        PrintTextAtCursor("Nodes left: %d\n", iPvoOctTreeWalkSamplesLeft2048E4);
        RefreshVideo(1);
        while (recKeyboardData2055C0.rgKeyState[49] != 0)
        {
#if defined(PORTED)
                Keyboard_Pump();
                delay(1);
#endif
            ;
        }
    }
}

// Address: 0x000C6738
int RunPvoOctTreeMovieDebug()
{
    LOG_INCOMPLETE_FUNCTION()

    char strFileName[128];
    IntPoint recWalkStart;
    IntPoint recWalkPosition;
    int iOctTreeBaseSize = recPvoListState1A7386.iOctTreeBaseSize14;

    Set3dfxTextState(NULL, 0);
    BuildPvoOctTreeVolume();
    if (recPvoListState1A7386.bPvoListOpen != 0)
    {
        recPvoOctTreeVolumeMin20472C.iX = recPvoListState1A7386.recOctTreeOrigin18.iX - iOctTreeBaseSize;
        recPvoOctTreeVolumeMin20472C.iY = recPvoListState1A7386.recOctTreeOrigin18.iY - iOctTreeBaseSize;
        recPvoOctTreeVolumeMin20472C.iZ = recPvoListState1A7386.recOctTreeOrigin18.iZ - iOctTreeBaseSize;
        recPvoOctTreeVolumeMax204738.iX = recPvoListState1A7386.recOctTreeOrigin18.iX + iOctTreeBaseSize;
        recPvoOctTreeVolumeMax204738.iY = recPvoListState1A7386.recOctTreeOrigin18.iY + iOctTreeBaseSize;
        recPvoOctTreeVolumeMax204738.iZ = recPvoListState1A7386.recOctTreeOrigin18.iZ + iOctTreeBaseSize;
        recPvoOctTreeVolumeSize204744.iX = 2 * iOctTreeBaseSize;
        recPvoOctTreeVolumeSize204744.iY = 2 * iOctTreeBaseSize;
        recPvoOctTreeVolumeSize204744.iZ = 2 * iOctTreeBaseSize;
        recPvoOctTreeOrigin204720 = recPvoListState1A7386.recOctTreeOrigin18;
        iPvoOctTreeBaseSize20471C = iOctTreeBaseSize;
        recWalkStart.iX = recPvoListState1A7386.recOctTreeOrigin18.iX - iOctTreeBaseSize + 128;
        recWalkStart.iY = recPvoListState1A7386.recOctTreeOrigin18.iY - iOctTreeBaseSize + 128;
        recWalkStart.iZ = recPvoListState1A7386.recOctTreeOrigin18.iZ - iOctTreeBaseSize + 128;
        iPvoOctTreeWalkSamplesLeft2048E4 = PvoFloorDivideBy256(2 * iOctTreeBaseSize) *
                                           PvoFloorDivideBy256(2 * iOctTreeBaseSize) *
                                           PvoFloorDivideBy256(2 * iOctTreeBaseSize);
        recWalkPosition.iY = recWalkStart.iY;
        do
        {
            recWalkPosition.iX = recWalkStart.iX;
            do
            {
                recWalkPosition.iZ = recWalkStart.iZ;
                do
                {
                    BuildPvoOctTreeWalkFrame(&recWalkPosition);
                    --iPvoOctTreeWalkSamplesLeft2048E4;
                    if (recKeyboardData2055C0.rgKeyState[1] != 0)
                    {
                        FreePvoOctTreeWalk();
                        bKeyboardDataFlag1A79AB = TRUE;
                        return 0;
                    }
                    if (recKeyboardData2055C0.rgKeyState[23] != 0)
                    {
                        bPvoTreeWalkDebug1A7450 ^= 1;
                        while (recKeyboardData2055C0.rgKeyState[23] != 0)
                        {
#if defined(PORTED)
                                Keyboard_Pump();
                                delay(1);
#endif
                            ;
                        }
                    }
                    while (recKeyboardData2055C0.rgKeyState[48] != 0)
                    {
#if defined(PORTED)
                            Keyboard_Pump();
                            delay(1);
#endif
                        ;
                    }
                    recWalkPosition.iZ += 256;
                } while (recWalkPosition.iZ < recPvoOctTreeVolumeMax204738.iZ);
                recWalkPosition.iX += 256;
            } while (recWalkPosition.iX < recPvoOctTreeVolumeMax204738.iX);
            recWalkPosition.iY += 256;
        } while (recWalkPosition.iY < recPvoOctTreeVolumeMax204738.iY);
        ClosePvoList();
        iPvoOctantPathDepth204970 = -1;
        CollapsePvoOctTreeRootNode();
        strcpy(strFileName, rgWorldData1E05B8[recWorldLoadState1A3F58.iWorldNumber].strMapName);
        ChangeFileExtension(strFileName, "PVO");
        WritePvoOctTreeFile(strFileName);
        FreePvoOctTreeWalk();
    }
    bKeyboardDataFlag1A79AB = TRUE;
    return Set3dfxTextState(NULL, -64);
}

// Address: 0x000C2517
int CollectPvoTreeRecordEntries(struct PvoTreeRecord *pTreeRecord, short *pwObjectIndex)
{
    LOG_INCOMPLETE_FUNCTION()

    struct PvoPatchListRecord *pPatchListRecord = pTreeRecord->pPatchListRecord;
    struct PvoMapListRecord *pMapListRecord;
    int iEntryCount = 0;
    int iRunCount;
    int iRunEntries;
    int iPatchRecordCount;

    iPvoTreeRecordIndex204980 = FindPvoTreeRecordIndex(pTreeRecord, &recPvoListState1A7386);
    if (pPatchListRecord == NULL)
    {
        return iEntryCount;
    }
    if ((char *)pPatchListRecord - (char *)recPvoListState1A7386.pPatchListBlock < 0
        || (char *)pPatchListRecord - (char *)recPvoListState1A7386.pPatchListBlock > iPvoPatchListSize204990)
    {
        return 0;
    }

    iRunCount = pPatchListRecord->bRunCount;
    while (--iRunCount != -1)
    {
        pMapListRecord = recPvoListState1A7386.pMapListBlock + pPatchListRecord->rgRuns[iRunCount].iMapListStartIndex;
        iRunEntries = pPatchListRecord->rgRuns[iRunCount].wEntryCount;
        while (--iRunEntries != -1)
        {
            pwObjectIndex[iEntryCount] = pMapListRecord->wObjectIndex;
            ++iEntryCount;
            ++pMapListRecord;
        }
    }

    iPatchRecordCount = recPvoListState1A7386.iPatchRecordCount;
    iPvoNodePatchCount204974 = 0;
    while (--iPatchRecordCount != -1)
    {
        if (recPvoListState1A7386.pPatchBlock[iPatchRecordCount].iTreeRecordIndex == iPvoTreeRecordIndex204980)
        {
            pwObjectIndex[iEntryCount] = recPvoListState1A7386.pPatchBlock[iPatchRecordCount].wObjectIndex;
            ++iEntryCount;
            ++iPvoNodePatchCount204974;
        }
    }
    return iEntryCount;
}

int FindPvoTreeRecordIndex(struct PvoTreeRecord *pTreeRecord, PvoListState *precState)
{
    LOG_INCOMPLETE_FUNCTION()

    struct PvoTreeRecord *pRecord = precState->pTreeBlock;
    int iFileOffset = 0;
    int iRecordCount = precState->iTreeRecordCount;
    int iFieldCount;
    int iMask;

    while (--iRecordCount != -1)
    {
        if (pRecord == pTreeRecord)
        {
            return iFileOffset / PVO_TREE_RECORD_FILE_FIXED_SIZE;
        }

        iFieldCount = 0;
        for (iMask = pRecord->bPatchFlagMask; iMask != 0; iMask >>= 1)
        {
            if ((iMask & 1) != 0)
            {
                ++iFieldCount;
            }
        }

        iFileOffset += PVO_TREE_RECORD_FILE_FIXED_SIZE + PVO_TREE_RECORD_FILE_POINTER_SIZE * iFieldCount;
        pRecord = (struct PvoTreeRecord *)((char *)pRecord + PVO_TREE_RECORD_MEMORY_FIXED_SIZE + PVO_TREE_RECORD_MEMORY_POINTER_SIZE * iFieldCount);
    }
    return -1;
}

// Address: 0x000C58C6
void ResolvePvoPatchRecordTreeEntry(struct PvoPatchRecord *pvPatchRecord)
{
    LOG_INCOMPLETE_FUNCTION()

    struct PvoTreeRecord *pTreeRecord = recPvoListState1A7386.pTreeBlock;
    int iEntryCount;
    int iEntryIndex;
    int iPathDepth;
    int iChildFlag;
    int iChildMask;
    int iChildCount;

    for (iPathDepth = 0; iPathDepth <= iPvoPatchStampDepth20497C; ++iPathDepth)
    {
        iChildFlag = 1 << (unsigned char)rgiPvoTreeDescendPath2048B8[iPathDepth];
        if ((pTreeRecord->bPatchFlagMask & iChildFlag) == 0)
        {
            return;
        }

        iChildMask = 1;
        iChildCount = 0;
        while (iChildMask != iChildFlag)
        {
            if ((pTreeRecord->bPatchFlagMask & iChildMask) != 0)
            {
                ++iChildCount;
            }
            iChildMask *= 2;
        }
        pTreeRecord = pTreeRecord->rgpTreeRecord[iChildCount];
    }

    iEntryCount = CollectPvoTreeRecordEntries(pTreeRecord, rgwPvoObjectIndex1A73BA);
    for (iEntryIndex = 0; iEntryIndex < iEntryCount; ++iEntryIndex)
    {
        if (pvPatchRecord->wObjectIndex == rgwPvoObjectIndex1A73BA[iEntryIndex])
        {
            return;
        }
    }
    pvPatchRecord->iTreeRecordIndex = -FindPvoTreeRecordIndex(pTreeRecord, &recPvoListState1A7386);
}

// Address: 0x000C59D3
void StampLoadedPvoPatchRecordsOfSubtree(struct PvoTreeRecord *pTreeRecord)
{
    LOG_INCOMPLETE_FUNCTION()

    struct PvoTreeRecord **ppChildRecord = &pTreeRecord->rgpTreeRecord[0];
    int iOctantCode = 0;
    int iRecordIndex;
    int iPatchIndex;
    int iMask = pTreeRecord->bPatchFlagMask;

    ++iPvoPatchStampDepth20497C;
    while (iMask != 0)
    {
        rgiPvoTreeDescendPath2048B8[iPvoPatchStampDepth20497C] = iOctantCode;
        if ((iMask & 1) != 0)
        {
            StampLoadedPvoPatchRecordsOfSubtree(*ppChildRecord);
            ++ppChildRecord;
        }
        iMask >>= 1;
        ++iOctantCode;
    }
    --iPvoPatchStampDepth20497C;

    if (pTreeRecord->pPatchListRecord == (struct PvoPatchListRecord *)-1)
    {
        return;
    }

    iRecordIndex = FindPvoTreeRecordIndex(pTreeRecord, &recPvoLoadedTreeState2048F4);
    for (iPatchIndex = 0; iPatchIndex < recPvoLoadedTreeState2048F4.iPatchRecordCount; ++iPatchIndex)
    {
        if (recPvoLoadedTreeState2048F4.pPatchBlock[iPatchIndex].iTreeRecordIndex == iRecordIndex)
        {
            ResolvePvoPatchRecordTreeEntry(&recPvoLoadedTreeState2048F4.pPatchBlock[iPatchIndex]);
        }
    }
}

// Address: 0x000C5AB3
void FixUpLoadedPvoTreePatches()
{
    LOG_INCOMPLETE_FUNCTION()

    struct PvoTreeRecord *pTreeRecord = recPvoLoadedTreeState2048F4.pTreeBlock;
    int iRecordCount = recPvoLoadedTreeState2048F4.iTreeRecordCount;
    int iPatchIndex;
    int iFieldCount;
    int iMask;

    while (--iRecordCount != -1)
    {
        iFieldCount = 0;
        for (iMask = pTreeRecord->bPatchFlagMask; iMask != 0; iMask >>= 1)
        {
            if ((iMask & 1) != 0)
            {
                pTreeRecord->rgpTreeRecord[iFieldCount] = (struct PvoTreeRecord *)((char *)pTreeRecord->rgpTreeRecord[iFieldCount] + (intptr_t)recPvoLoadedTreeState2048F4.pTreeBlock);
                ++iFieldCount;
            }
        }
        pTreeRecord = (struct PvoTreeRecord *)((char *)pTreeRecord + PVO_TREE_RECORD_MEMORY_FIXED_SIZE + PVO_TREE_RECORD_MEMORY_POINTER_SIZE * iFieldCount);
    }

    memset(rgiPvoTreeDescendPath2048B8, 0, sizeof(rgiPvoTreeDescendPath2048B8));
    iPvoPatchStampDepth20497C = -1;
    StampLoadedPvoPatchRecordsOfSubtree(recPvoLoadedTreeState2048F4.pTreeBlock);

    for (iPatchIndex = 0; iPatchIndex < recPvoLoadedTreeState2048F4.iPatchRecordCount; ++iPatchIndex)
    {
        recPvoLoadedTreeState2048F4.pPatchBlock[iPatchIndex].iTreeRecordIndex = -recPvoLoadedTreeState2048F4.pPatchBlock[iPatchIndex].iTreeRecordIndex;
    }
}

// Address: 0x000C5B92
void AppendPvoPatchRecordsMissingFromList()
{
    LOG_INCOMPLETE_FUNCTION()

    int iRecordIndex;
    int iWorkIndex;

    for (iRecordIndex = 0; iRecordIndex < recPvoListState1A7386.iPatchRecordCount; ++iRecordIndex)
    {
        for (iWorkIndex = 0;
             iWorkIndex < recPvoLoadedTreeState2048F4.iPatchRecordCount
             && memcmp((char *)&recPvoListState1A7386.pPatchBlock[iRecordIndex], (char *)&recPvoLoadedTreeState2048F4.pPatchBlock[iWorkIndex], PVO_PATCH_RECORD_SIZE) != 0;
             ++iWorkIndex)
        {
            ;
        }
        if (iWorkIndex == recPvoLoadedTreeState2048F4.iPatchRecordCount)
        {
            recPvoLoadedTreeState2048F4.pPatchBlock[iWorkIndex] = recPvoListState1A7386.pPatchBlock[iRecordIndex];
            ++recPvoLoadedTreeState2048F4.iPatchRecordCount;
        }
    }
}

// Address: 0x000C5C37
int LoadPvoPatchFile(char *strFileName)
{
    LOG_INCOMPLETE_FUNCTION()

    FILE *file;
    int iChunkSize;

    file = fopenRedguard(strFileName, "rb");
    if (file == NULL)
    {
        RtxPrintMessage("Patch file %s not found!", strFileName);
        return 0;
    }

    if (FindChunkSize("OCTH", file) == 0)
    {
        return 0;
    }
    ReadBlock((char *)&recPvoLoadedTreeState2048F4, PVO_HEADER_SIZE, file);

    iChunkSize = FindChunkSize("OCTR", file);
    if (iChunkSize == 0)
    {
        return 0;
    }

    recPvoLoadedTreeState2048F4.pTreeBlock = ReadPvoTreeBlock(file, iChunkSize, &recPvoLoadedTreeState2048F4);
    if (recPvoLoadedTreeState2048F4.pTreeBlock == NULL)
    {
        RtxPrintMessage("Memory allocation error.");
        return 0;
    }

    iChunkSize = FindChunkSize("PTCH", file);
    if (iChunkSize == 0)
    {
        RtxPrintMessage("No Patches in file.");
        FreeMemory(recPvoLoadedTreeState2048F4.pTreeBlock);
        CloseFile(file);
        pvPvoTreeWalkRecord204978 = (struct PvoTreeRecord *)-1;
        return 1;
    }

    recPvoLoadedTreeState2048F4.pPatchBlock = (struct PvoPatchRecord *)AllocateMemory((size_t)(iChunkSize + PVO_PATCH_RECORD_SIZE * (recPvoListState1A7386.iPatchRecordCount + PVO_PATCH_HEADROOM_RECORD_COUNT)));
    if (recPvoLoadedTreeState2048F4.pPatchBlock == NULL)
    {
        RtxPrintMessage("Memory allocation error.");
        return 0;
    }
    ReadBlock((char *)recPvoLoadedTreeState2048F4.pPatchBlock, (size_t)iChunkSize, file);

    FixUpLoadedPvoTreePatches();

    if (recPvoListState1A7386.pPatchBlock != NULL)
    {
        AppendPvoPatchRecordsMissingFromList();
        FreeMemory(recPvoListState1A7386.pPatchBlock);
    }
    recPvoListState1A7386.pPatchBlock = recPvoLoadedTreeState2048F4.pPatchBlock;
    recPvoListState1A7386.iPatchRecordCount = recPvoLoadedTreeState2048F4.iPatchRecordCount;
    bPvoListModified204984 = TRUE;
    RtxPrintMessage("Patches loaded.");

    FreeMemory(recPvoLoadedTreeState2048F4.pTreeBlock);
    CloseFile(file);
    pvPvoTreeWalkRecord204978 = (struct PvoTreeRecord *)-1;
    return 1;
}

// Address: 0x000C5491
void RebuildPvoPatchBlockAfterSave()
{
    LOG_INCOMPLETE_FUNCTION()

    struct PvoPatchRecord *pvOldPatchBlock;
    int iRecordSize;

    if (bPvoListModified204984 != FALSE)
    {
        SavePvoFile();
        pvOldPatchBlock = recPvoListState1A7386.pPatchBlock;
        iRecordSize = PVO_PATCH_RECORD_SIZE * recPvoListState1A7386.iPatchRecordCount;
        recPvoListState1A7386.pPatchBlock = (struct PvoPatchRecord *)AllocateMemory((size_t)(iRecordSize + PVO_PATCH_HEADROOM_SIZE));
        if (recPvoListState1A7386.pPatchBlock == NULL)
        {
            dwSourceCodeLineNumber = __LINE__;
            strcpy(strSourceCodeFile, "pvolist.c");
            SysExit(2);
        }
        memcpy(recPvoListState1A7386.pPatchBlock, pvOldPatchBlock, (size_t)iRecordSize);
        FreeMemory(pvOldPatchBlock);
        bPvoListModified204984 = FALSE;
    }
}

// Address: 0x000C4133
void WriteOctTreePatchListBlock(struct PvoPatchListBlock *pvListBlock, FILE *file)
{
    LOG_INCOMPLETE_FUNCTION()

    if (pvListBlock->iPatchListRecordOffset14 != -1)
    {
        fwrite((unsigned char *)&pvListBlock->wPatchRecordCount10, 1, 1, file);
        fwrite(pvListBlock->pvPatchRecordBlock0C, PVO_PATCH_RECORD_SIZE, (size_t)pvListBlock->wPatchRecordCount10, file);
    }
}

