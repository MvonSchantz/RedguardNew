
#include "redguard.h"
#include "system.h"

#include "3dobjman.h"
#include "3dfx.h"
#include "andyvid.h"
#include "bsfile5.h"
#include "camera.h"
#include "candle.h"
#include "collide.h"
#include "compass.h"
#include "console.h"
#include "control.h"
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
#include "memory.h"
#include "mnuinv.h"
#include "mnumain.h"
#include "mprintf.h"
#include "obj_sys.h"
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
#include "world.h"
#include "xngine.h"
#include "WatcomEmulation.h"
#include "windows.h"
#include "io.h"
#include "errno.h"
#include "sys/stat.h"
#include "direct.h"

#define SCRIPT_DUMP_BYTE_COUNT 16

// Address: 0x00178013
static char strSourceCodeFileBuffer[128];

// Address: 0x001A315D
char *strSourceCodeFile = strSourceCodeFileBuffer;

// Address: 0x001A3161
uint32_t dwSourceCodeLineNumber;

// Address: 0x001A2E05
uint32_t dwDosErrorCode;

// Address: 0x001A3159
char *strFileAccessError;

// Address: 0x00178095
// Address: 0x00178117
// Address: 0x00178199
static char strsAccessString1Buffer[130];
static char strsAccessString2Buffer[130];
char strErrorDescriptionString[130];

// Address: 0x00178C72
static char strFileAccessErrorString[130];

// Address: 0x001A3171
// Address: 0x001A3175
char *strAccessString1 = strsAccessString1Buffer;
char *strAccessString2 = strsAccessString2Buffer;

// Address: 0x001A314D
// Address: 0x001A3151
void *pvScriptAddress;
unsigned char *pbScriptPc;

// Address: 0x001A3155
// Address: 0x001A3169
ObjectRecord *pvObjectAddress;
ObjectRecord *pvFamilyObjectAddress;

// Address: 0x001A316D
int dwLastIDAccess;

// Address: 0x001A3165
char *strLastLabelUsed;

// Address: 0x001A2E09
int perhaps_dwCriticalErrorDrive;

// Address: 0x001A2E0D
#define ERROR_DESCRIPTION_COUNT 208
static const char *const strsErrorDescriptions[ERROR_DESCRIPTION_COUNT] = {
	 "Ok",
	 "Heap manager initialization error",
	 "Out of memory",
	 "Heap trashed during allocation",
	 "Bad allocation size request",
	 "Heap trashed during deallocation",
	 "Deallocation block not found",
	 "Illegal AI script command",
	 "Illegal AI script function",
	 "Illegal AI math operator",
	 "Illegal AI object reference",
	 "Error building pipeline, pipeline too big",
	 "Unable to open system file",
	 "Attempt to close an unopened file",
	 "Unable to open palette file",
	 "Unable to open GXA file",
	 "Unable to open font file",
	 "Error initializing graphics mode",
	 "Unknown graphics mode",
	 "Unknown graphics system",
	 "VESA VBE is needed",
	 "Error opening BS file",
	 "Missing 3D file during BS file import",
	 "Slot 0 does not contain AI file in BS file",
	 "More than one slot 0 structure found in BS file",
	 "Missing AI structure in slot 0 in BS file",
	 "Bad filename index in BS file static object",
	 "Too many markers found during map load",
	 "Marker not found",
	 "Out of range marker",
	 "Marker is defined twice",
	 "Entry OBJECTHEADER pointer is NULL",
	 "Entry OBJECTDATA pointer is NULL",
	 "Missing 3D file during import",
	 "Attempt to open a 3DC as a standard 3D",
	 "Render data heap is full",
	 "Missing texture file",
	 "Error opening 3D manager",
	 "Error closing 3D manager",
	 "Error loading object into 3D manager",
	 "Error during 3D manager build",
	 "Missing animation frame",
	 "Missing animation handle",
	 "Reference to non-existant animtaion list",
	 "Bad animation list command",
	 "Error during 3d manager control flag setting",
	 "Attempt to manage a non-static object as static",
	 "Maximum limit of 256 managed statics reached",
	 "Attempt to add a NULL managed static",
	 "Error creating a virtual managed object",
	 "Number of virtual object faces do not tally with RGM file",
	 "Error retrieving virtual objects texture array",
	 "Maximum number of managed objects reached",
	 "Attempt to make a virtual object from a single frame model",
	 "Attempt to create a virtual object from a virtual object",
	 "Parent model of vitual model does not exist",
	 "Unresolved 3D manager object handle",
	 "Attempt to load a single frame model into object manager",
	 "Unable to open AI file",
	 "Missing chunk in AI file",
	 "Bad animation frame in AI file",
	 "Bad animation group in AI file",
	 "Animation group already defined in AI file",
	 "Bad animation link to non-existant anim or frame",
	 "Unknown animation effect",
	 "Error creating new object",
	 "Max number of active objects reached",
	 "Error creating new code object",
	 "Max number of active code objects reached",
	 "Unable to open AI definition file",
	 "Missing key in AI definition file",
	 "Unknown function in AI definition file",
	 "Unknown flag type in AI definition file",
	 "Unknown equate in AI definition file",
	 "Missing endauto statement in AI definition file",
	 "Equate defined twice in AI definition file",
	 "Bad world number in opening map",
	 "World INI file can not be opened",
	 "No maps found in world INI",
	 "Error reading save game file",
	 "Error writing save game file",
	 "Incorrect save game version",
	 "Bad marker reference in world load",
	 "Can not find or open haze table",
	 "Can not find or open shade table",
	 "Script not found during load conversion",
	 "Script not found during save conversion",
	 "Script not found during save game operation",
	 "Hook not found during load conversion",
	 "Hook not found during save conversion",
	 "Combat not found during load conversion",
	 "Rope not found during load conversion",
	 "Object not found during load conversion",
	 "None existent object found in save game",
	 "None existent node map found in save game",
	 "Object has no animation, but save game object does",
	 "None existent code object found in save game",
	 "Camera target object not found during load conversion",
	 "Current camera view not found during save conversion",
	 "Error saving out the item system chunk during save game",
	 "Error loading in the item system chunk during load game",
	 "Checksum fail on number of savegame shell's",
	 "Missing or bad file in save game directory",
	 "Missing static 3D in savegame",
	 "Unknown resurrect script address found in load game",
	 "Error opening RGM file",
	 "Missing chunk in RGM file",
	 "Missing AI name in RGM file",
	 "Checksum fail between SOUP386.DEF and RGM file, recompile RGM file",
	 "Impossible startup parameters given to camera",
	 "John screwed up and the camera is dead -- sorry Andy",
	 "The camera is trapped and cannot move",
	 "Error initializing digital sound hardware",
	 "Error initializing midi hardware",
	 "Unable to open sound file",
	 "Heap trashed !!:",
	 "illegal NULL pointer encountered",
	 "Bad map address encountered",
	 "Bad grid index encountered",
	 "Bad grid index encountered during object remap or unmap",
	 "Error loading node map file",
	 "Error saving node map file",
	 "Bad route count encountered in node file",
	 "Bad node link encountered in node file",
	 "Illegal isolated nodes found in node map",
	 "Error opening PUT file",
	 "Illegal NULL node found in NOO file",
	 "Out of texture space, scene too complex",
	 "Expecting a pointer, but recieved a NULL pointer",
	 "Error importing a morph map",
	 "Error during master/slave operation, family system is closed",
	 "Master already defined as another object",
	 "Master already defined under a different ID",
	 "Referance to a master that does not exist",
	 "Infinate loop detected in master and slave hierachy",
	 "Error creating master, legal masters may be numbered 1-255",
	 "Slave added to master twice",
	 "Illegal use of task/function with a slave object",
	 "Unknown matrix math mode during matrix operation",
	 "Attempt to use the messaging system when closed",
	 "Too many message stacks in OpenMessagingSystem",
	 "User break detected",
	 "Critical drive error",
	 "Can't open RTX file",
	 "RTX label not found",
	 "Call to RTX system when closed",
	 "Can't open run-time RTX file",
	 "No free run-time RTX items",
	 "None existant RTX file reference",
	 "RTX file seek failure",
	 "Error installing UVBELib/Accel support",
	 "No graphics hardware detected during UniVBE installation",
	 "No memory for UniVBE installation",
	 "Error loading UniVBE driver, run UVCONFIG.EXE",
	 "Bad object structure reference",
	 "Illegal object structure reference address",
	 "Task needs an object reference to run",
	 "Registry error opening ZAP archive",
	 "Registry error, file not found in ZAP archive",
	 "Registry error, orginal file not found",
	 "Error accessing user marker file, the file was corrupt and has been deleted",
	 "Marker file format has changed and is not readable by this version",
	 "Error creating user mark file",
	 "Critical error accessing marker file",
	 "Error creating rope, maximum of 255 ropes reached",
	 "Assertion failed",
	 "Missing or bad SYSTEM.INI file",
	 "Missing or bad COMBAT.INI file",
	 "Missing or bad REGISTRY.INI file",
	 "Missing or bad WORLD.INI file",
	 "Missing or bad SURFACE.INI file",
	 "Bad line encountered in SURFACE.INI file",
	 "Unknown surface type in SURFACE.INI file",
	 "Texture set or index out of range in SURFACE.INI",
	 "Missing [surfaces] key in SURFACE.INI",
	 "Syntax error in sound section of SURFACE.INI",
	 "Sound out of range in SURFACE.INI",
	 "Error opening ITEM.INI file",
	 "Error found in ITEM.INI file",
	 "Item not found",
	 "Item defined twice",
	 "Item 2D bitmap not found",
	 "Error found in item totals",
	 "None existant item found in item lists",
	 "Illegal self reference in item lists",
	 "Item type is weapon/hand-object but not hand object defined",
	 "Item use error, item is not a weapon",
	 "Error during item use, player does not have item",
	 "Error during item use, object using item is not the player",
	 "Error displaying hand item, 3D model file not found",
	 "Incorrect texture size in texture surface",
	 "Combat structure error loading saved object",
	 "Shell scripts will not run under BS-Edit mode",
	 "Illegal object method under BS-Edit mode, (use an RGM map)",
	 "Illegal mapping method under BS-Edit mode, (use an RGM map)",
	 "Illegal attempted save/load game while in BS-Edit mode",
	 "Maximum number of remap objects reached",
	 "Error opening object archive file",
	 "Missing or bad chunk in object archive file",
	 "Error attempting to import a ROB record into library",
	 "Error opening game bitmap file",
	 "No such game bitmap",
	 "Error opening world flash file",
	 "Attempt to re-open an open track",
	 "Attempt to re-close a closed track",
	 "Attempt to free unallocated track",
	 "Attempt to allocate unfreed track",
	 "Missing TSG file",
};

// Address: 0x001A317D
int iFontCacheCount;

// Address: 0x001A2DC9
FontBlock *pvRedSelFont;

// Address: 0x001A2DCD
FontBlock *pvTextFont1A2DCD;

// Address: 0x001A2DD1
FontBlock *data_LowFont;

// Address: 0x001A2DD5
FontBlock *pvNormFont1A2DD5;

// Address: 0x001A2DD9
FontBlock *pvUsedFont1A2DD9;

static FontBlock recZeroFontBlock;

// Address: 0x001A2DDD
FontBlock *pvFont1A2DDD = &recZeroFontBlock;

// Address: 0x001A2DE1
FontBlock *pvFont1A2DE1;

// Address: 0x001A2DE5
FontBlock *pvTextFont1A2DE5;

// Address: 0x001A2DE9
FontBlock *pvLargeTextFont1A2DE9;

// Address: 0x001A2DED
FontBlock *pvSelTextFont1A2DED;

// Address: 0x001A2DF1
FontBlock *pvSmallTextFont1A2DF1;

// Address: 0x001A3179
// Address: 0x001A3179
int iBitmapBindingPending1A3179;

// Address: 0x00340D00
static unsigned char *pvGxaDecompressDestination;

// Address: 0x00340D04
static int perhaps_iGxaDecompressSize;

// Address: 0x00340CF8
static int iGxaProgressPosition;

// Address: 0x00340CFC
static int iGxaProgressTotal;

// Address: 0x003311C0
static char strProgressLineBuffer[1024];

// Address: 0x00199060
static char strProgressFileNameBuffer[40];

// Address: 0x001A82D0
char *strProgressFileName = strProgressFileNameBuffer;

// Address: 0x001990E4
static char rgstrEntryName[132];

// Address: 0x00199168
static char strEntryChunkId[8] = "0000";

// Address: 0x00199234
static char rgstrExtractPath[132];

// Address: 0x00113558
// Address: 0x00113558
static void WriteGxaDecompressedBlock(unsigned char *pvSource, int *piCount, GxaDecompressState *pState)
{
    LOG_INCOMPLETE_FUNCTION()

    (void)pState;

    memcpy(pvGxaDecompressDestination, pvSource, *piCount);
    pvGxaDecompressDestination += *piCount;
}

// Address: 0x00113524
// Address: 0x00113524
void WriteGxaBlockToFile(unsigned char *pvSource, int *piCount, GxaDecompressState *pState)
{
    LOG_INCOMPLETE_FUNCTION()

    fwrite(pvSource, 1, (size_t)*piCount, pState->fileTarget);

    if (pState->iChecksumFlag == 0)
    {
        pState->dwChecksum = ComputeCrc32(pvSource, piCount, &pState->dwChecksum);
    }
}

// Address: 0x000ED6A0
// Address: 0x000ED6A0
static int DecompressGxaRunLength(unsigned char *pvData, FILE *file)
{
    LOG_INCOMPLETE_FUNCTION()

    int iRemaining = ReadFileInt(file);
    int iResult = iRemaining;
    int iCode;
    char bRunLength;

    while (iRemaining > 0)
    {
        iCode = fgetc(file);
        iRemaining--;
        if (iCode < 0x80)
        {
            bRunLength = (char)(iCode + 1);
            iRemaining -= (unsigned char)bRunLength;
            while (--bRunLength != -1)
            {
                iResult = fgetc(file);
                *pvData++ = (unsigned char)iResult;
            }
        }
        else
        {
            iResult = fgetc(file);
            iRemaining--;
            bRunLength = (char)((iCode & 0x7F) + 1);
            while (--bRunLength != -1)
            {
                *pvData++ = (unsigned char)iResult;
            }
        }
    }

    return iResult;
}

// Address: 0x000F7000
// Address: 0x000F7000
static int DecompressGxaTempFile(FILE *file, unsigned char *pvData)
{
    LOG_INCOMPLETE_FUNCTION()

    FILE *pTempFile = fopenRedguard("~~ZAP~~.ZAP", "wb");
    int iSize;

    if (pTempFile == NULL)
    {
        return 0;
    }

    iSize = DecompressGxaToFile(file, pTempFile);
    CloseFile(pTempFile);

    pTempFile = fopenRedguard("~~ZAP~~.ZAP", "rb");
    if (pTempFile == NULL)
    {
        return 0;
    }

    ReadFileBytes((char *)pvData, iSize, pTempFile);
    CloseFile(pTempFile);
    unlink("~~ZAP~~.ZAP");

    return iSize;
}

// Address: 0x00114580
// Address: 0x00114580
static int DecompressGxaSizeHeader(FILE *file, unsigned char *pvData)
{
    LOG_INCOMPLETE_FUNCTION()

    int iStoredSize = fgetc(file);
    int iDecompressedSize;
    unsigned char *pvStoredData;
    int iOutputSize = 0;

    iStoredSize += (int)((unsigned int)fgetc(file) << 8);
    iStoredSize += (int)((unsigned int)fgetc(file) << 16);
    iStoredSize += (int)((unsigned int)fgetc(file) << 24);

    iDecompressedSize = fgetc(file);
    iDecompressedSize += (int)((unsigned int)fgetc(file) << 8);
    iDecompressedSize += (int)((unsigned int)fgetc(file) << 16);
    iDecompressedSize += (int)((unsigned int)fgetc(file) << 24);

    if (iStoredSize == iDecompressedSize)
    {
        ReadFileBytes((char *)pvData, iDecompressedSize, file);
        return iDecompressedSize;
    }

    pvStoredData = (unsigned char *)AllocateMemoryChecked((size_t)(2 * iStoredSize), 0);
    ReadFileBytes((char *)pvStoredData, iStoredSize, file);
    DecompressGxaBuffer(pvStoredData, iStoredSize, pvData, &iOutputSize);
    FreeMemoryChecked(pvStoredData);

    return iOutputSize;
}

// Address: 0x001136B8
// Address: 0x001136B8
static unsigned char *DecompressGxaEngine(FILE *file, unsigned char *pvData)
{
    LOG_INCOMPLETE_FUNCTION()

    GxaDecompressWork *pWork;
    GxaDecompressState state;

    ReadFileInt(file);
    perhaps_iGxaDecompressSize = ReadFileInt(file);
    if (pvData == NULL)
    {
        pvData = (unsigned char *)AllocateMemoryChecked((size_t)perhaps_iGxaDecompressSize, 0);
    }

    pvGxaDecompressDestination = pvData;
    pWork = (GxaDecompressWork *)AllocateMemory(sizeof(GxaDecompressWork));

    state.iChecksumFlag = 0;
    state.file = file;
    state.fileTarget = NULL;
    state.dwChecksum = 0xFFFFFFFFu;

    RunDecompressionEngine(DecompressGxaEngineInput, WriteGxaDecompressedBlock, pWork, &state);
    state.dwChecksum = ~state.dwChecksum;

    FreeMemory(pWork);

    return pvData;
}

// Address: 0x00113650
// Address: 0x00113650
int DecompressGxaEntryToFile(FILE *file, FILE *fileTarget)
{
    LOG_INCOMPLETE_FUNCTION()

    GxaDecompressState state;
    char *pvWork;

    ReadFileInt(file);
    ReadFileInt(file);

    pvWork = (char *)AllocateMemory(sizeof(GxaDecompressWork));

    state.file = file;
    state.fileTarget = fileTarget;
    state.iChecksumFlag = 0;
    state.dwChecksum = 0xFFFFFFFFu;

    RunDecompressionEngine(DecompressGxaEngineInput, WriteGxaBlockToFile, (GxaDecompressWork *)pvWork, &state);
    state.dwChecksum = ~state.dwChecksum;

    FreeMemory(pvWork);

    return 1;
}

// Address: 0x00336F10
static int16_t rgwGxaDecodeTree[GXA_DECODE_TREE_SIZE];

// Address: 0x00337400
static int16_t rgwGxaDecodeLinks[GXA_DECODE_LINK_SIZE];

// Address: 0x003378E6
static int16_t *rgwGxaDecodeSymbols = rgwGxaDecodeLinks + GXA_DECODE_LEAF_BASE;

// Address: 0x00337B5A
static int16_t rgwGxaDecodeNodes[GXA_DECODE_NODE_SIZE];

// Address: 0x00338040
static int16_t rgwGxaCompressLinks[GXA_COMPRESS_LINK_SIZE];

// Address: 0x0033A042
static int16_t rgwGxaCompressHeads[GXA_COMPRESS_CHAIN_SIZE];

// Address: 0x0033C244
static int16_t rgwGxaCompressTails[GXA_COMPRESS_LINK_SIZE];

// Address: 0x0033E246
GxaCompressState recGxaCompressState;

// Address: 0x003373F8
static FILE *pGxaTargetFile;

// Address: 0x003373FC
static FILE *pGxaSourceFile;

// Address: 0x001A88CE
static uint16_t wGxaDecodeBitRegister;

// Address: 0x001A88D0
static int8_t cGxaDecodeBitCount;

// Address: 0x001A88D2
static uint16_t wGxaCompressBitRegister;

// Address: 0x001A88D4
static int8_t cGxaCompressBitCount;

// Address: 0x001A8634
static int dwGxaDecodeTotalSize;

// Address: 0x001A8638
static int dwGxaCompressWrittenSize;

// Address: 0x001A863C
static int dwGxaDecodeProgress;

// Address: 0x0033E24D
static unsigned char rgbGxaDecodeWindow[GXA_DECODE_WINDOW_SIZE * 2 + 1];

// Address: 0x001A864D
static const unsigned char rgbyGxaCompressOffsetBits[GXA_COMPRESS_OFFSET_CODE_COUNT] = {
    3,4,4,4,5,5,5,5,5,5,5,5,6,6,6,6,
    6,6,6,6,6,6,6,6,7,7,7,7,7,7,7,7,
    7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,
    8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8
};

// Address: 0x001A868D
static const unsigned char rgbyGxaCompressOffsetCodes[GXA_COMPRESS_OFFSET_CODE_COUNT] = {
    0,32,48,64,80,88,96,104,112,120,128,136,144,148,152,156,
    160,164,168,172,176,180,184,188,192,194,196,198,200,202,204,206,
    208,210,212,214,216,218,220,222,224,226,228,230,232,234,236,238,
    240,241,242,243,244,245,246,247,248,249,250,251,252,253,254,255
};

// Address: 0x001A86CD
static const unsigned char rgbyGxaOffsetHigh[256] = {
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
    1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,
    2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,
    3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,
    4,4,4,4,4,4,4,4,5,5,5,5,5,5,5,5,
    6,6,6,6,6,6,6,6,7,7,7,7,7,7,7,7,
    8,8,8,8,8,8,8,8,9,9,9,9,9,9,9,9,
    10,10,10,10,10,10,10,10,11,11,11,11,11,11,11,11,
    12,12,12,12,13,13,13,13,14,14,14,14,15,15,15,15,
    16,16,16,16,17,17,17,17,18,18,18,18,19,19,19,19,
    20,20,20,20,21,21,21,21,22,22,22,22,23,23,23,23,
    24,24,25,25,26,26,27,27,28,28,29,29,30,30,31,31,
    32,32,33,33,34,34,35,35,36,36,37,37,38,38,39,39,
    40,40,41,41,42,42,43,43,44,44,45,45,46,46,47,47,
    48,49,50,51,52,53,54,55,56,57,58,59,60,61,62,63
};

// Address: 0x001A87CD
static const unsigned char rgbyGxaOffsetBits[257] = {
    3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,
    3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,
    4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,
    4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,
    4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,
    5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,
    5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,
    5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,
    5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,
    6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,
    6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,
    6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,
    7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,
    7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,
    7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,
    8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,
    0
};

// Address: 0x000F61FC
// Address: 0x000F61FC
static int ReadGxaDecodeBit(void)
{
    LOG_INCOMPLETE_FUNCTION()

    while ((uint8_t)cGxaDecodeBitCount <= 8)
    {
        wGxaDecodeBitRegister = (uint16_t)(wGxaDecodeBitRegister |
            (uint16_t)((unsigned int)fgetc(pGxaSourceFile) << (8 - (uint8_t)cGxaDecodeBitCount)));
        cGxaDecodeBitCount = (int8_t)(cGxaDecodeBitCount + 8);
    }

    int iBit = (int16_t)wGxaDecodeBitRegister < 0;
    cGxaDecodeBitCount = (int8_t)(cGxaDecodeBitCount - 1);
    wGxaDecodeBitRegister = (uint16_t)(wGxaDecodeBitRegister * 2);

    return iBit;
}

// Address: 0x000F62BC
// Address: 0x000F62BC
static int ReadGxaDecodeByte(void)
{
    LOG_INCOMPLETE_FUNCTION()

    while ((uint8_t)cGxaDecodeBitCount <= 8)
    {
        wGxaDecodeBitRegister = (uint16_t)(wGxaDecodeBitRegister |
            (uint16_t)((unsigned int)fgetc(pGxaSourceFile) << (8 - (uint8_t)cGxaDecodeBitCount)));
        cGxaDecodeBitCount = (int8_t)(cGxaDecodeBitCount + 8);
    }

    int iByte = (wGxaDecodeBitRegister & 0xFFFF) >> 8;
    wGxaDecodeBitRegister = (uint16_t)(wGxaDecodeBitRegister << 8);
    cGxaDecodeBitCount = (int8_t)(cGxaDecodeBitCount - 8);

    return iByte;
}

// Address: 0x000F6964
// Address: 0x000F6964
static int ReadGxaDecodeOffsetCode(void)
{
    LOG_INCOMPLETE_FUNCTION()

    int iCode = ReadGxaDecodeByte();
    int iOffset = (int)rgbyGxaOffsetHigh[iCode] << 6;
    int iExtraBits = (int)rgbyGxaOffsetBits[iCode] - 2;

    while (iExtraBits > 0)
    {
        iExtraBits--;
        iCode = (iCode << 1) | ReadGxaDecodeBit();
    }

    return iOffset | (iCode & 0x3F);
}

// Address: 0x000F64FC
// Address: 0x000F64FC
static void InitGxaDecodeTree(void)
{
    LOG_INCOMPLETE_FUNCTION()

    int iLeaf = GXA_DECODE_LEAF_BASE;
    for (int iSymbol = 0; iSymbol < GXA_DECODE_SYMBOL_COUNT; iSymbol++)
    {
        rgwGxaDecodeTree[iSymbol] = 1;
        rgwGxaDecodeNodes[iSymbol] = (int16_t)iLeaf;
        rgwGxaDecodeSymbols[iSymbol] = (int16_t)iSymbol;
        iLeaf++;
    }

    int iNode = GXA_DECODE_SYMBOL_COUNT;
    int iChild = 0;
    do
    {
        rgwGxaDecodeLinks[iChild + 1] = (int16_t)iNode;
        rgwGxaDecodeLinks[iChild] = (int16_t)iNode;
        rgwGxaDecodeTree[iNode] = (int16_t)(rgwGxaDecodeTree[iChild] + rgwGxaDecodeTree[iChild + 1]);
        rgwGxaDecodeNodes[iNode] = (int16_t)iChild;
        iNode++;
        iChild += 2;
    }
    while (iNode <= GXA_DECODE_ROOT_INDEX);

    rgwGxaDecodeTree[GXA_DECODE_TREE_SIZE - 1] = -1;
    rgwGxaDecodeLinks[GXA_DECODE_ROOT_INDEX] = 0;
}

// Address: 0x000F6598
// Address: 0x000F6598
static void RebuildGxaDecodeTree(void)
{
    LOG_INCOMPLETE_FUNCTION()

    int iLeafCount = 0;
    for (int iNode = 0; iNode < GXA_DECODE_ROOT_INDEX; iNode++)
    {
        if ((unsigned int)(uint16_t)rgwGxaDecodeNodes[iNode] >= GXA_DECODE_LEAF_BASE)
        {
            rgwGxaDecodeTree[iLeafCount] = (int16_t)(((int)(uint16_t)rgwGxaDecodeTree[iNode] + 1) >> 1);
            rgwGxaDecodeNodes[iLeafCount] = rgwGxaDecodeNodes[iNode];
            iLeafCount++;
        }
    }

    int iTop = GXA_DECODE_SYMBOL_COUNT;
    int iSymbol = 0;
    do
    {
        int iCount = (int)(uint16_t)rgwGxaDecodeTree[0] + (int)(uint16_t)rgwGxaDecodeTree[iSymbol + 1];
        rgwGxaDecodeTree[iTop] = (int16_t)iCount;

        int iInsert = iTop;
        do
        {
            iInsert--;
        }
        while ((uint16_t)iCount < (uint16_t)rgwGxaDecodeTree[iInsert]);
        iInsert++;

        size_t cbMove = (size_t)(2 * (iTop - iInsert));
        memmove(&rgwGxaDecodeTree[iInsert], &rgwGxaDecodeTree[iInsert + 1], cbMove);
        rgwGxaDecodeTree[iInsert] = (int16_t)iCount;
        memmove(&rgwGxaDecodeNodes[iInsert], &rgwGxaDecodeNodes[iInsert + 1], cbMove);
        rgwGxaDecodeNodes[iInsert] = (int16_t)iSymbol;

        iTop++;
        iSymbol += 2;
    }
    while (iTop < GXA_DECODE_ROOT_INDEX);

    for (int iNode = 0; iNode < GXA_DECODE_ROOT_INDEX; iNode++)
    {
        int iLink = rgwGxaDecodeNodes[iNode];
        if (iLink < GXA_DECODE_LEAF_BASE)
        {
            rgwGxaDecodeLinks[iLink + 1] = (int16_t)iNode;
        }

        rgwGxaDecodeLinks[iLink] = (int16_t)iNode;
    }
}

// Address: 0x000F66EC
// Address: 0x000F66EC
static void UpdateGxaDecodeTree(int iSymbol)
{
    LOG_INCOMPLETE_FUNCTION()

    if (rgwGxaDecodeTree[GXA_DECODE_ROOT_INDEX] == GXA_DECODE_REBUILD_COUNT)
    {
        RebuildGxaDecodeTree();
    }

    int iNode = rgwGxaDecodeSymbols[iSymbol];
    do
    {
        int iSwap = iNode + 1;
        int iCount = (int16_t)(rgwGxaDecodeTree[iNode] + 1);
        rgwGxaDecodeTree[iNode] = (int16_t)iCount;
        if (iCount > (int)(uint16_t)rgwGxaDecodeTree[iNode + 1])
        {
            do
            {
                iSwap++;
            }
            while (iCount > (int)rgwGxaDecodeTree[iSwap]);
            iSwap--;

            rgwGxaDecodeTree[iNode] = rgwGxaDecodeTree[iSwap];
            rgwGxaDecodeTree[iSwap] = (int16_t)iCount;

            int iLeaf = rgwGxaDecodeNodes[iNode];
            rgwGxaDecodeLinks[iLeaf] = (int16_t)iSwap;
            if (iLeaf < GXA_DECODE_LEAF_BASE)
            {
                rgwGxaDecodeLinks[iLeaf + 1] = (int16_t)iSwap;
            }

            int iOther = rgwGxaDecodeNodes[iSwap];
            rgwGxaDecodeNodes[iSwap] = (int16_t)iLeaf;
            rgwGxaDecodeLinks[iOther] = (int16_t)iNode;
            if (iOther < GXA_DECODE_LEAF_BASE)
            {
                rgwGxaDecodeLinks[iOther + 1] = (int16_t)iNode;
            }

            rgwGxaDecodeNodes[iNode] = (int16_t)iOther;
            iNode = iSwap;
        }

        iNode = rgwGxaDecodeLinks[iNode];
    }
    while (iNode != 0);
}

// Address: 0x000F6ED3
// Address: 0x000F6ED3
static int ReadGxaDecodeSymbol(void)
{
    LOG_INCOMPLETE_FUNCTION()

    unsigned int dwNode = (unsigned int)(uint16_t)rgwGxaDecodeNodes[GXA_DECODE_ROOT_INDEX];
    while (dwNode < GXA_DECODE_LEAF_BASE)
    {
        dwNode = (unsigned int)(uint16_t)rgwGxaDecodeNodes[(dwNode + (unsigned int)ReadGxaDecodeBit()) & 0xFFFFu];
    }

    return (int16_t)(dwNode - GXA_DECODE_LEAF_BASE);
}

// Address: 0x000F6DC0
// Address: 0x000F6DC0
int DecompressGxaToFile(FILE *file, FILE *pTempFile)
{
    LOG_INCOMPLETE_FUNCTION()

    pGxaTargetFile = pTempFile;
    pGxaSourceFile = file;
    wGxaDecodeBitRegister = 0;
    cGxaDecodeBitCount = 0;
    cGxaCompressBitCount = 0;
    wGxaCompressBitRegister = 0;
    dwGxaDecodeProgress = 0;
    dwGxaCompressWrittenSize = 0;

    int iChunkSize = fgetc(file);
    iChunkSize += fgetc(file) << 8;
    iChunkSize += fgetc(file) << 16;
    iChunkSize += fgetc(file) << 24;
    int iDecompressedSize = fgetc(file);
    iDecompressedSize += fgetc(file) << 8;
    iDecompressedSize += fgetc(file) << 16;
    iDecompressedSize += fgetc(file) << 24;
    int iStartPos = ftell(file);
    dwGxaDecodeTotalSize = iDecompressedSize;
    if (iDecompressedSize == 0)
    {
        return 0;
    }

    InitGxaDecodeTree();
    for (int iIndex = 1; iIndex <= GXA_DECODE_WINDOW_FILL; iIndex++)
    {
        rgbGxaDecodeWindow[iIndex] = ' ';
    }

    int iWriteIndex = GXA_DECODE_WINDOW_FILL;
    int iOutputSize = 0;
    if (dwGxaDecodeTotalSize > 0)
    {
        do
        {
            int iSymbol = ReadGxaDecodeSymbol();
            UpdateGxaDecodeTree(iSymbol);
            if (iSymbol < 256)
            {
                if (iOutputSize < dwGxaDecodeTotalSize)
                {
                    fputc(iSymbol, pGxaTargetFile);
                }

                iWriteIndex++;
                iOutputSize++;
                rgbGxaDecodeWindow[iWriteIndex] = (unsigned char)iSymbol;
                iWriteIndex &= 0xFFF;
            }
            else
            {
                int iLength = iSymbol - GXA_DECODE_MATCH_BIAS;
                int iMatchIndex = (iWriteIndex - ReadGxaDecodeOffsetCode() - 1) & 0xFFF;
                int iCopiedSize = 0;
                if (iLength > 0)
                {
                    do
                    {
                        unsigned char byByte = rgbGxaDecodeWindow[(iMatchIndex & 0xFFF) + 1];
                        if (iOutputSize < dwGxaDecodeTotalSize)
                        {
                            fputc(byByte, pGxaTargetFile);
                        }

                        rgbGxaDecodeWindow[iWriteIndex + 1] = byByte;
                        iWriteIndex++;
                        iOutputSize++;
                        iMatchIndex++;
                        iCopiedSize++;
                        iWriteIndex &= 0xFFF;
                    }
                    while (iCopiedSize < iLength);
                }
            }

            if (iOutputSize > dwGxaDecodeProgress)
            {
                dwGxaDecodeProgress += GXA_DECODE_PROGRESS_STEP;
            }
        }
        while (iOutputSize < dwGxaDecodeTotalSize);
    }

    if (iOutputSize >= dwGxaDecodeTotalSize)
    {
        iOutputSize = iDecompressedSize;
    }
    else
    {
        iOutputSize = dwGxaDecodeTotalSize;
    }

    fseek(file, iStartPos + iChunkSize, SEEK_SET);

    return iOutputSize;
}

// Address: 0x000F6374
// Address: 0x000F6374
static void WriteGxaCompressBits(int iBitCount, uint16_t wCode)
{
    LOG_INCOMPLETE_FUNCTION()

    wGxaCompressBitRegister = (uint16_t)(wGxaCompressBitRegister | (wCode >> cGxaCompressBitCount));
    cGxaCompressBitCount = (int8_t)(cGxaCompressBitCount + (unsigned char)iBitCount);
    if ((unsigned char)cGxaCompressBitCount >= 8)
    {
        putc(wGxaCompressBitRegister >> 8, pGxaTargetFile);
        cGxaCompressBitCount = (int8_t)(cGxaCompressBitCount - 8);
        if ((unsigned char)cGxaCompressBitCount < 8)
        {
            wGxaCompressBitRegister = (uint16_t)(wGxaCompressBitRegister << 8);
            ++dwGxaCompressWrittenSize;
        }
        else
        {
            putc(wGxaCompressBitRegister, pGxaTargetFile);
            cGxaCompressBitCount = (int8_t)(cGxaCompressBitCount - 8);
            dwGxaCompressWrittenSize += 2;
            wGxaCompressBitRegister = (uint16_t)(wCode << (uint8_t)(iBitCount - cGxaCompressBitCount));
        }
    }
}

// Address: 0x000F6898
// Address: 0x000F6898
static void FlushGxaCompressBits(void)
{
    LOG_INCOMPLETE_FUNCTION()

    if (cGxaCompressBitCount != 0)
    {
        putc(wGxaCompressBitRegister >> 8, pGxaTargetFile);
        ++dwGxaCompressWrittenSize;
    }
}

// Address: 0x000F67F0
// Address: 0x000F67F0
static void WriteGxaCompressSymbol(int iSymbol)
{
    LOG_INCOMPLETE_FUNCTION()

    uint16_t wCode = 0;
    int16_t wNode = rgwGxaDecodeSymbols[iSymbol];
    int iBitCount = 0;
    do
    {
        wCode = (uint16_t)(wCode >> 1);
        if ((wNode & 1) != 0)
        {
            wCode |= 0x8000;
        }

        wNode = rgwGxaDecodeLinks[wNode];
        ++iBitCount;
    }
    while (wNode != GXA_DECODE_ROOT_INDEX);

    WriteGxaCompressBits(iBitCount, wCode);
    recGxaCompressState.wCode = wCode;
    recGxaCompressState.wCodeBits = (uint16_t)iBitCount;
    UpdateGxaDecodeTree(iSymbol);
}

// Address: 0x000F684C
// Address: 0x000F684C
static void WriteGxaCompressOffset(int iOffset)
{
    LOG_INCOMPLETE_FUNCTION()

    int iIndex = (uint16_t)iOffset >> 6;
    WriteGxaCompressBits(rgbyGxaCompressOffsetBits[iIndex], (uint16_t)(rgbyGxaCompressOffsetCodes[iIndex] << 8));
    WriteGxaCompressBits(GXA_COMPRESS_OFFSET_BITS, (uint16_t)((iOffset & 0x3F) << 10));
}

// Address: 0x000F5E90
// Address: 0x000F5E90
static void InitGxaCompressWindow(void)
{
    LOG_INCOMPLETE_FUNCTION()

    for (int iIndex = GXA_COMPRESS_FIRST_LEVEL_BASE; iIndex < GXA_COMPRESS_FIRST_LEVEL_BASE + GXA_LITERAL_COUNT; ++iIndex)
    {
        rgwGxaCompressHeads[iIndex] = GXA_COMPRESS_NIL;
    }

    for (int iPosition = 0; iPosition < GXA_COMPRESS_NIL; ++iPosition)
    {
        rgwGxaCompressLinks[iPosition] = GXA_COMPRESS_NIL;
    }
}

// Address: 0x000F5ECC
// Address: 0x000F5ECC
static void InsertGxaCompressWindow(int16_t wPosition)
{
    LOG_INCOMPLETE_FUNCTION()

    int16_t wNode = (int16_t)(GXA_COMPRESS_FIRST_LEVEL_BASE + rgbGxaDecodeWindow[wPosition + 1]);
    int16_t wNext;
    int16_t wDirection = 1;
    int iLength;

    recGxaCompressState.wMatchLength = 0;
    rgwGxaCompressTails[wPosition] = GXA_COMPRESS_NIL;
    rgwGxaCompressHeads[wPosition] = GXA_COMPRESS_NIL;
    for (;;)
    {
        do
        {
            if (wDirection < 0)
            {
                wNext = rgwGxaCompressTails[wNode];
                if (wNext == GXA_COMPRESS_NIL)
                {
                    rgwGxaCompressTails[wNode] = wPosition;
                    rgwGxaCompressLinks[wPosition] = wNode;
                    return;
                }

                wNode = wNext;
            }
            else
            {
                wNext = rgwGxaCompressHeads[wNode];
                if (wNext == GXA_COMPRESS_NIL)
                {
                    rgwGxaCompressHeads[wNode] = wPosition;
                    rgwGxaCompressLinks[wPosition] = wNode;
                    return;
                }

                wNode = wNext;
            }

            for (iLength = 1; iLength < GXA_COMPRESS_MAX_MATCH; ++iLength)
            {
                wDirection = (int16_t)(rgbGxaDecodeWindow[wPosition + iLength + 1] - rgbGxaDecodeWindow[wNode + iLength + 1]);
                if (wDirection != 0)
                {
                    break;
                }
            }
        }
        while (iLength <= GXA_COMPRESS_MIN_MATCH);

        if (iLength > recGxaCompressState.wMatchLength)
        {
            recGxaCompressState.wMatchLength = (int16_t)iLength;
            recGxaCompressState.wMatchOffset = GXA_COMPRESS_MATCH_OFFSET(wPosition, wNode);
            if (iLength >= GXA_COMPRESS_MAX_MATCH)
            {
                break;
            }
        }

        if (iLength == recGxaCompressState.wMatchLength)
        {
            int16_t wOffset = GXA_COMPRESS_MATCH_OFFSET(wPosition, wNode);
            if (wOffset < recGxaCompressState.wMatchOffset)
            {
                recGxaCompressState.wMatchOffset = wOffset;
            }
        }
    }

    rgwGxaCompressLinks[wPosition] = rgwGxaCompressLinks[wNode];
    rgwGxaCompressTails[wPosition] = rgwGxaCompressTails[wNode];
    rgwGxaCompressHeads[wPosition] = rgwGxaCompressHeads[wNode];
    rgwGxaCompressLinks[rgwGxaCompressTails[wNode]] = wPosition;
    rgwGxaCompressLinks[rgwGxaCompressHeads[wNode]] = wPosition;
    if (wNode == rgwGxaCompressHeads[rgwGxaCompressLinks[wNode]])
    {
        rgwGxaCompressHeads[rgwGxaCompressLinks[wNode]] = wPosition;
    }
    else
    {
        rgwGxaCompressTails[rgwGxaCompressLinks[wNode]] = wPosition;
    }

    rgwGxaCompressLinks[wNode] = GXA_COMPRESS_NIL;
}

// Address: 0x000F60B4
// Address: 0x000F60B4
static void DeleteGxaCompressWindow(int16_t wPosition)
{
    LOG_INCOMPLETE_FUNCTION()

    int16_t wNode;
    int16_t wTail;
    int16_t wLink;

    if (rgwGxaCompressLinks[wPosition] == GXA_COMPRESS_NIL)
    {
        return;
    }

    if (rgwGxaCompressHeads[wPosition] == GXA_COMPRESS_NIL)
    {
        wNode = rgwGxaCompressTails[wPosition];
    }
    else
    {
        wTail = rgwGxaCompressTails[wPosition];
        if (wTail == GXA_COMPRESS_NIL)
        {
            wNode = rgwGxaCompressHeads[wPosition];
        }
        else
        {
            wNode = rgwGxaCompressTails[wPosition];
            if (rgwGxaCompressHeads[wTail] != GXA_COMPRESS_NIL)
            {
                do
                {
                    wNode = rgwGxaCompressHeads[wNode];
                }
                while (rgwGxaCompressHeads[wNode] != GXA_COMPRESS_NIL);

                rgwGxaCompressHeads[rgwGxaCompressLinks[wNode]] = rgwGxaCompressTails[wNode];
                rgwGxaCompressLinks[rgwGxaCompressTails[wNode]] = rgwGxaCompressLinks[wNode];
                rgwGxaCompressTails[wNode] = rgwGxaCompressTails[wPosition];
                rgwGxaCompressLinks[rgwGxaCompressTails[wPosition]] = wNode;
            }

            rgwGxaCompressHeads[wNode] = rgwGxaCompressHeads[wPosition];
            rgwGxaCompressLinks[rgwGxaCompressHeads[wPosition]] = wNode;
        }
    }

    rgwGxaCompressLinks[wNode] = rgwGxaCompressLinks[wPosition];
    wLink = rgwGxaCompressLinks[wPosition];
    if (wPosition == rgwGxaCompressHeads[wLink])
    {
        rgwGxaCompressHeads[wLink] = wNode;
    }
    else
    {
        rgwGxaCompressTails[wLink] = wNode;
    }

    rgwGxaCompressLinks[wPosition] = GXA_COMPRESS_NIL;
}

// Address: 0x000F69AC
// Address: 0x000F69AC
int CompressGxaToFile(FILE *file, int iSize, FILE *pTargetFile)
{
    LOG_INCOMPLETE_FUNCTION()

    int iProgressStep = iSize / 8;
    if (iProgressStep < GXA_DECODE_PROGRESS_STEP)
    {
        iProgressStep = GXA_DECODE_PROGRESS_STEP;
    }

    pGxaSourceFile = file;
    pGxaTargetFile = pTargetFile;
    dwGxaDecodeTotalSize = iSize;
    wGxaDecodeBitRegister = 0;
    cGxaDecodeBitCount = 0;
    wGxaCompressBitRegister = 0;
    cGxaCompressBitCount = 0;
    dwGxaDecodeProgress = 0;
    dwGxaCompressWrittenSize = 0;

    int iHeaderPosition = ftell(pTargetFile);
    fputc(0, pTargetFile);
    fputc(0, pTargetFile);
    fputc(0, pTargetFile);
    fputc(0, pTargetFile);
    fputc((unsigned char)iSize, pTargetFile);
    fputc((unsigned char)(iSize >> 8), pTargetFile);
    fputc((unsigned char)(iSize >> 16), pTargetFile);
    fputc((unsigned char)(iSize >> 24), pTargetFile);
    if (dwGxaDecodeTotalSize == 0)
    {
        return iSize;
    }

    int iReadPosition = GXA_DECODE_WINDOW_FILL;
    dwGxaDecodeTotalSize = 0;
    InitGxaDecodeTree();
    InitGxaCompressWindow();
    for (int iIndex = 1; iIndex <= GXA_DECODE_WINDOW_FILL; ++iIndex)
    {
        rgbGxaDecodeWindow[iIndex] = ' ';
    }

    int iWritePosition = 0;
    int iLookahead = 0;
    for (int iIndex = 0; iIndex < GXA_COMPRESS_MAX_MATCH; ++iIndex)
    {
        int iByte = fgetc(file);
        if (iByte == EOF)
        {
            break;
        }

        rgbGxaDecodeWindow[GXA_DECODE_WINDOW_FILL + iIndex + 1] = (unsigned char)iByte;
        ++iLookahead;
    }

    dwGxaDecodeTotalSize = iLookahead;
    for (int iIndex = 1; iIndex <= GXA_COMPRESS_MAX_MATCH; ++iIndex)
    {
        InsertGxaCompressWindow((int16_t)(GXA_DECODE_WINDOW_FILL - iIndex));
    }

    InsertGxaCompressWindow(GXA_DECODE_WINDOW_FILL);
    do
    {
        if (recGxaCompressState.wMatchLength > iLookahead)
        {
            recGxaCompressState.wMatchLength = (int16_t)iLookahead;
        }

        if (recGxaCompressState.wMatchLength > GXA_COMPRESS_MIN_MATCH)
        {
            WriteGxaCompressSymbol(recGxaCompressState.wMatchLength + GXA_DECODE_MATCH_BIAS);
            WriteGxaCompressOffset(recGxaCompressState.wMatchOffset);
        }
        else
        {
            recGxaCompressState.wMatchLength = 1;
            WriteGxaCompressSymbol(rgbGxaDecodeWindow[iReadPosition + 1]);
        }

        int iLength = recGxaCompressState.wMatchLength;
        int iFilled = 0;
        while (iFilled < iLength)
        {
            int iByte = fgetc(file);
            if (iByte == EOF)
            {
                break;
            }

            DeleteGxaCompressWindow((int16_t)iWritePosition);
            rgbGxaDecodeWindow[iWritePosition + 1] = (unsigned char)iByte;
            if (iWritePosition < GXA_COMPRESS_MIRROR_COUNT)
            {
                rgbGxaDecodeWindow[GXA_COMPRESS_MIRROR_BASE + iWritePosition] = (unsigned char)iByte;
            }

            iReadPosition = (iReadPosition + 1) & 0xFFF;
            ++iFilled;
            iWritePosition = (iWritePosition + 1) & 0xFFF;
            InsertGxaCompressWindow((int16_t)iReadPosition);
        }

        dwGxaDecodeTotalSize += iFilled;
        if (dwGxaDecodeTotalSize > dwGxaDecodeProgress)
        {
            dwGxaDecodeProgress += iProgressStep;
        }

        for (;;)
        {
            int iIndex = iFilled;
            ++iFilled;
            if (iIndex >= iLength)
            {
                break;
            }

            DeleteGxaCompressWindow((int16_t)iWritePosition);
            iReadPosition = (iReadPosition + 1) & 0xFFF;
            iWritePosition = (iWritePosition + 1) & 0xFFF;
            --iLookahead;
            if (iLookahead != 0)
            {
                InsertGxaCompressWindow((int16_t)iReadPosition);
            }
        }
    }
    while (iLookahead > 0);

    FlushGxaCompressBits();
    int iEndPosition = ftell(pTargetFile);
    fseek(pTargetFile, iHeaderPosition, SEEK_SET);
    fputc((unsigned char)dwGxaCompressWrittenSize, pTargetFile);
    fputc((unsigned char)(dwGxaCompressWrittenSize >> 8), pTargetFile);
    fputc((unsigned char)(dwGxaCompressWrittenSize >> 16), pTargetFile);
    fputc((unsigned char)(dwGxaCompressWrittenSize >> 24), pTargetFile);
    fseek(pTargetFile, iEndPosition, SEEK_SET);

    return dwGxaCompressWrittenSize;
}

// Address: 0x000F6D54
// Address: 0x000F6D54
int CompressGxaTempFile(char *pvData, int iSize, FILE *pTargetFile)
{
    LOG_INCOMPLETE_FUNCTION()

    FILE *file = fopenRedguard("~~ZAP~~.ZAP", "wb");
    if (file == NULL)
    {
        return 0;
    }

    WriteFileBytes(pvData, iSize, file);
    CloseFile(file);
    file = fopenRedguard("~~ZAP~~.ZAP", "rb");
    if (file == NULL)
    {
        return 0;
    }

    int iCompressedSize = CompressGxaToFile(file, iSize, pTargetFile);
    CloseFile(file);
    unlink("~~ZAP~~.ZAP");

    return iCompressedSize;
}

// Address: 0x0011430C
// Address: 0x0011430C
int *DecompressGxaBuffer(unsigned char *pvSource, int iSize, unsigned char *pvDestination, int *piOutputSize)
{
    LOG_INCOMPLETE_FUNCTION()

    unsigned char *pvInput = pvSource + 4;
    unsigned char *pvOutput = pvDestination;
    unsigned char *pvEnd = pvSource + iSize;
    unsigned char *pvMatch;
    unsigned int dwFlags;
    int iBitCount = 0;
    int iLength;
    int iOffset;

    if (pvSource[0] == 1)
    {
        iSize -= 4;
        memcpy(pvSource + 4, pvDestination, iSize);
        *piOutputSize = iSize;

        return piOutputSize;
    }

    while (pvInput != pvEnd)
    {
        if (iBitCount == 0)
        {
            dwFlags = (unsigned int)pvInput[0] | ((unsigned int)pvInput[1] << 8);
            pvInput += 2;
            iBitCount = 16;
        }

        if ((dwFlags & 1) != 0)
        {
            iLength = (int)(pvInput[0] & 0x0F) + 1;
            iOffset = ((int)(pvInput[0] & 0xF0) << 4) + (int)pvInput[1];
            pvMatch = pvOutput - iOffset;
            pvInput += 2;

            while (--iLength != -1)
            {
                *pvOutput++ = *pvMatch++;
            }
        }
        else
        {
            *pvOutput++ = *pvInput++;
        }

        dwFlags >>= 1;
        iBitCount--;
    }

    *piOutputSize = (int)(pvOutput - pvDestination);

    return piOutputSize;
}

// Address: 0x001ABD68
static const unsigned char rgbyGxaOffsetLengths[64] =
{
    2, 4, 4, 5, 5, 5, 5, 6, 6, 6, 6, 6, 6, 6, 6, 6, 
    6, 6, 6, 6, 6, 6, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 
    7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 7, 
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 8,
};

// Address: 0x001ABDA8
static const unsigned char rgbyGxaOffsetCodes[64] =
{
    3, 13, 5, 25, 9, 17, 1, 62, 30, 46, 14, 54, 22, 38, 6, 58, 
    26, 42, 10, 50, 18, 34, 66, 2, 124, 60, 92, 28, 108, 44, 76, 12, 
    116, 52, 84, 20, 100, 36, 68, 4, 120, 56, 88, 24, 104, 40, 72, 8, 
    240, 112, 176, 48, 208, 80, 144, 16, 224, 96, 160, 32, 192, 64, 128, 0,
};

// Address: 0x001ABDE8
static const unsigned char rgbyGxaLengthExtra[16] =
{
    0, 0, 0, 0, 0, 0, 0, 0, 1, 2, 3, 4, 5, 6, 7, 8,
};

// Address: 0x001ABDF8
static const uint16_t rgwGxaLengthBase[16] =
{
    0, 1, 2, 3, 4, 5, 6, 7, 8, 10, 14, 22, 38, 70, 134, 262,
};

// Address: 0x001ABE18
static const unsigned char rgbyGxaLengthLengths[16] =
{
    3, 2, 3, 3, 4, 4, 4, 5, 5, 5, 5, 6, 6, 6, 7, 7,
};

// Address: 0x001ABE28
static const unsigned char rgbyGxaLengthCodes[16] =
{
    5, 3, 1, 6, 10, 2, 12, 20, 4, 24, 8, 48, 16, 32, 64, 0,
};

// Address: 0x001ABE38
static const unsigned char rgbyGxaLiteralLengths[256] =
{
    11, 12, 12, 12, 12, 12, 12, 12, 12, 8, 7, 12, 12, 7, 12, 12, 
    12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 13, 12, 12, 12, 12, 12, 
    4, 10, 8, 12, 10, 12, 10, 8, 7, 7, 8, 9, 7, 6, 7, 8, 
    7, 6, 7, 7, 7, 7, 8, 7, 7, 8, 8, 12, 11, 7, 9, 11, 
    12, 6, 7, 6, 6, 5, 7, 8, 8, 6, 11, 9, 6, 7, 6, 6, 
    7, 11, 6, 6, 6, 7, 9, 8, 9, 9, 11, 8, 11, 9, 12, 8, 
    12, 5, 6, 6, 6, 5, 6, 6, 6, 5, 11, 7, 5, 6, 5, 5, 
    6, 10, 5, 5, 5, 5, 8, 7, 8, 8, 10, 11, 11, 12, 12, 12, 
    13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 
    13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 
    13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 
    12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 
    12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 
    12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 
    13, 12, 13, 13, 13, 12, 13, 13, 13, 12, 13, 13, 13, 13, 12, 13, 
    13, 13, 12, 12, 12, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13, 13,
};

// Address: 0x001ABF38
static const uint16_t rgwGxaLiteralCodes[256] =
{
    1168, 4064, 2016, 3040, 992, 3552, 1504, 2528, 480, 184, 98, 3808, 1760, 34, 2784, 736, 
    3296, 1248, 2272, 224, 3936, 1888, 2912, 864, 3424, 1376, 4672, 2400, 352, 3680, 1632, 2656, 
    15, 592, 56, 608, 80, 3168, 912, 216, 66, 2, 88, 432, 124, 41, 60, 152, 
    92, 9, 28, 108, 44, 76, 24, 12, 116, 232, 104, 1120, 144, 52, 176, 1808, 
    2144, 49, 84, 17, 33, 23, 20, 168, 40, 1, 784, 304, 62, 100, 30, 46, 
    36, 1296, 14, 54, 22, 68, 48, 200, 464, 208, 272, 72, 1552, 336, 96, 136, 
    4000, 7, 38, 6, 58, 27, 26, 42, 10, 11, 528, 4, 19, 50, 3, 29, 
    18, 400, 13, 21, 5, 25, 8, 120, 240, 112, 656, 1040, 16, 1952, 2976, 928, 
    576, 7232, 3136, 5184, 1088, 6208, 2112, 4160, 64, 8064, 3968, 6016, 1920, 7040, 2944, 4992, 
    896, 7552, 3456, 5504, 1408, 6528, 2432, 4480, 384, 7808, 3712, 5760, 1664, 6784, 2688, 4736, 
    640, 7296, 3200, 5248, 1152, 6272, 2176, 4224, 128, 7936, 3840, 5888, 1792, 6912, 2816, 4864, 
    3488, 1440, 2464, 416, 3744, 1696, 2720, 672, 3232, 1184, 2208, 160, 3872, 1824, 2848, 800, 
    3360, 1312, 2336, 288, 3616, 1568, 2592, 544, 3104, 1056, 2080, 32, 4032, 1984, 3008, 960, 
    3520, 1472, 2496, 448, 3776, 1728, 2752, 704, 3264, 1216, 2240, 192, 3904, 1856, 2880, 832, 
    768, 3392, 7424, 3328, 5376, 1344, 1280, 6400, 2304, 2368, 4352, 256, 7680, 3584, 320, 5632, 
    1536, 6656, 3648, 1600, 2624, 2560, 4608, 512, 7168, 3072, 5120, 1024, 6144, 2048, 4096, 0,
};

// Address: 0x00129B78
// Address: 0x00129B78
static int ReadGxaBits(GxaDecompressWork *pWork, int iBits)
{
    LOG_INCOMPLETE_FUNCTION()

    if (iBits <= pWork->iBitCount)
    {
        pWork->dwBitBuffer >>= iBits;
        pWork->iBitCount -= iBits;

        return 0;
    }

    pWork->dwBitBuffer >>= pWork->iBitCount;
    if (pWork->iInputIndex == pWork->iInputCount)
    {
        pWork->iInputIndex = GXA_INPUT_SIZE;
        pWork->iInputCount = pWork->pfnInput(pWork->rgbInput, &pWork->iInputIndex, pWork->pState);
        if (pWork->iInputCount == 0)
        {
            return 1;
        }

        pWork->iInputIndex = 0;
    }

    pWork->dwBitBuffer |= (unsigned int)pWork->rgbInput[pWork->iInputIndex] << 8;
    pWork->iInputIndex++;
    pWork->dwBitBuffer >>= iBits - pWork->iBitCount;
    pWork->iBitCount = 8 - (iBits - pWork->iBitCount);

    return 0;
}

// Address: 0x00129990
// Address: 0x00129990
static int ReadGxaSymbol(GxaDecompressWork *pWork)
{
    LOG_INCOMPLETE_FUNCTION()

    int iSymbol;
    int iExtra;

    if ((pWork->dwBitBuffer & 1) != 0)
    {
        if (ReadGxaBits(pWork, 1) != 0)
        {
            return GXA_SYMBOL_ERROR;
        }

        iSymbol = (int)pWork->byLengthTable[pWork->dwBitBuffer & 0xFF];
        if (ReadGxaBits(pWork, (int)pWork->byLengthLengths[iSymbol]) != 0)
        {
            return GXA_SYMBOL_ERROR;
        }

        if (pWork->byLengthExtra[iSymbol] == 0)
        {
            return iSymbol + GXA_LITERAL_COUNT;
        }

        iExtra = (int)pWork->dwBitBuffer & ((1 << pWork->byLengthExtra[iSymbol]) - 1);
        if (ReadGxaBits(pWork, (int)pWork->byLengthExtra[iSymbol]) != 0 && iSymbol + iExtra != GXA_END_LENGTH_CHECK)
        {
            return GXA_SYMBOL_ERROR;
        }

        return (int)pWork->wLengthBase[iSymbol] + iExtra + GXA_LITERAL_COUNT;
    }

    if (ReadGxaBits(pWork, 1) != 0)
    {
        return GXA_SYMBOL_ERROR;
    }

    if (pWork->iMode == 0)
    {
        iSymbol = (int)pWork->dwBitBuffer & 0xFF;
        if (ReadGxaBits(pWork, 8) != 0)
        {
            return GXA_SYMBOL_ERROR;
        }

        return iSymbol;
    }

    if ((pWork->dwBitBuffer & 0xFF) == 0)
    {
        if (ReadGxaBits(pWork, 8) != 0)
        {
            return GXA_SYMBOL_ERROR;
        }

        iSymbol = (int)pWork->byLiteralTable16[pWork->dwBitBuffer & 0xFF];
    }
    else
    {
        iSymbol = (int)pWork->byLiteralTable8[pWork->dwBitBuffer & 0xFF];
        if (iSymbol == GXA_TABLE_MARKER)
        {
            if ((pWork->dwBitBuffer & 0x3F) != 0)
            {
                if (ReadGxaBits(pWork, 4) != 0)
                {
                    return GXA_SYMBOL_ERROR;
                }

                iSymbol = (int)pWork->byLiteralTable12[pWork->dwBitBuffer & 0xFF];
            }
            else
            {
                if (ReadGxaBits(pWork, 6) != 0)
                {
                    return GXA_SYMBOL_ERROR;
                }

                iSymbol = (int)pWork->byLiteralTable14[pWork->dwBitBuffer & 0x7F];
            }
        }
    }

    if (ReadGxaBits(pWork, (int)pWork->byLiteralLengths[iSymbol]) != 0)
    {
        return GXA_SYMBOL_ERROR;
    }

    return iSymbol;
}

// Address: 0x00129B15
// Address: 0x00129B15
static int ReadGxaMatchOffset(GxaDecompressWork *pWork, int iLength)
{
    LOG_INCOMPLETE_FUNCTION()

    int iSymbol = (int)pWork->byOffsetTable[pWork->dwBitBuffer & 0xFF];

    if (ReadGxaBits(pWork, (int)pWork->byOffsetLengths[iSymbol]) != 0)
    {
        return 0;
    }

    if (iLength == 2)
    {
        iSymbol <<= 2;
        iSymbol |= (int)pWork->dwBitBuffer & 3;
        if (ReadGxaBits(pWork, 2) != 0)
        {
            return 0;
        }
    }
    else
    {
        iSymbol <<= pWork->iOffsetBits;
        iSymbol |= (int)pWork->dwBitBuffer & pWork->dwOffsetMask;
        if (ReadGxaBits(pWork, pWork->iOffsetBits) != 0)
        {
            return 0;
        }
    }

    return iSymbol + 1;
}

// Address: 0x00129C0D
// Address: 0x00129C0D
static void BuildGxaDecodeTable(int iCount, const unsigned char *pbyLengths, const unsigned char *pbyCodes, unsigned char *pbyTable)
{
    LOG_INCOMPLETE_FUNCTION()

    const unsigned char *pLength = pbyLengths + iCount - 1;
    const unsigned char *pCode = pbyCodes + iCount - 1;

    for (int iSymbol = iCount - 1; iSymbol >= 0; iSymbol--)
    {
        int iStride = 1 << *pLength;
        int iIndex = *pCode;

        do
        {
            pbyTable[iIndex] = (unsigned char)iSymbol;
            iIndex += iStride;
        } while (iIndex < GXA_DECODE_TABLE_SIZE);

        pLength--;
        pCode--;
    }
}

// Address: 0x00129C59
// Address: 0x00129C59
static void BuildGxaLiteralDecodeTables(GxaDecompressWork *pWork)
{
    LOG_INCOMPLETE_FUNCTION()

    for (int iSymbol = GXA_LITERAL_COUNT - 1; iSymbol >= 0; iSymbol--)
    {
        uint16_t wCode = rgwGxaLiteralCodes[iSymbol];
        int iStride;
        int iIndex;

        if (pWork->byLiteralLengths[iSymbol] <= 8)
        {
            iStride = 1 << pWork->byLiteralLengths[iSymbol];
            iIndex = (int)wCode;

            do
            {
                pWork->byLiteralTable8[iIndex] = (unsigned char)iSymbol;
                iIndex += iStride;
            } while (iIndex < GXA_DECODE_TABLE_SIZE);

            continue;
        }

        if ((wCode & 0xFF) == 0)
        {
            pWork->byLiteralLengths[iSymbol] -= 8;
            iStride = 1 << pWork->byLiteralLengths[iSymbol];
            iIndex = (int)(wCode >> 8);

            do
            {
                pWork->byLiteralTable16[iIndex] = (unsigned char)iSymbol;
                iIndex += iStride;
            } while (iIndex < GXA_DECODE_TABLE_SIZE);

            continue;
        }

        pWork->byLiteralTable8[wCode & 0xFF] = GXA_TABLE_MARKER;
        if ((wCode & 0x3F) != 0)
        {
            pWork->byLiteralLengths[iSymbol] -= 4;
            iStride = 1 << pWork->byLiteralLengths[iSymbol];
            iIndex = (int)(wCode >> 4);

            do
            {
                pWork->byLiteralTable12[iIndex] = (unsigned char)iSymbol;
                iIndex += iStride;
            } while (iIndex < GXA_DECODE_TABLE_SIZE);

            continue;
        }

        pWork->byLiteralLengths[iSymbol] -= 6;
        iStride = 1 << pWork->byLiteralLengths[iSymbol];
        iIndex = (int)(wCode >> 6);

        do
        {
            pWork->byLiteralTable14[iIndex] = (unsigned char)iSymbol;
            iIndex += iStride;
        } while (iIndex < GXA_SHORT_TABLE_SIZE);
    }
}

// Address: 0x001298AC
// Address: 0x001298AC
static int RunGxaDecompressionLoop(GxaDecompressWork *pWork)
{
    LOG_INCOMPLETE_FUNCTION()

    unsigned char *pvWindow = pWork->rgbWindow;
    unsigned char *pvStaging = pWork->rgbWindow + GXA_FLUSH_SIZE;
    unsigned char *pvDestination;
    unsigned char *pvSource;
    int iSymbol;
    int iLength;
    int iOffset;
    int iCount;

    pWork->iWindowCount = GXA_FLUSH_SIZE;

    for (;;)
    {
        iSymbol = ReadGxaSymbol(pWork);
        if (iSymbol >= GXA_SYMBOL_END)
        {
            break;
        }

        if (iSymbol < GXA_LITERAL_COUNT)
        {
            pvWindow[pWork->iWindowCount] = (unsigned char)iSymbol;
            pWork->iWindowCount++;
        }
        else
        {
            iLength = iSymbol - (GXA_LITERAL_COUNT - 2);
            iOffset = ReadGxaMatchOffset(pWork, iLength);
            if (iOffset == 0)
            {
                iSymbol = GXA_SYMBOL_ERROR;
                break;
            }

            pvDestination = pvWindow + pWork->iWindowCount;
            pvSource = pvDestination - iOffset;
            pWork->iWindowCount += iLength;

            while (iLength-- != 0)
            {
                *pvDestination++ = *pvSource++;
            }
        }

        if (pWork->iWindowCount < GXA_WINDOW_SIZE)
        {
            continue;
        }

        iCount = GXA_FLUSH_SIZE;
        pWork->pfnOutput(pvStaging, &iCount, pWork->pState);
        memcpy(pvWindow, pvStaging, (size_t)(pWork->iWindowCount - GXA_FLUSH_SIZE));
        pWork->iWindowCount -= GXA_FLUSH_SIZE;
    }

    iCount = pWork->iWindowCount - GXA_FLUSH_SIZE;
    pWork->pfnOutput(pvStaging, &iCount, pWork->pState);

    return iSymbol;
}

// Address: 0x00129748
// Address: 0x00129748
int RunDecompressionEngine(SYSTEM_GXA_BLOCK_READER pfnInput, SYSTEM_GXA_BLOCK_WRITER pfnOutput, GxaDecompressWork *pWork, GxaDecompressState *pState)
{
    LOG_INCOMPLETE_FUNCTION()

    pWork->pfnInput = pfnInput;
    pWork->pfnOutput = pfnOutput;
    pWork->pState = pState;

    pWork->iInputIndex = GXA_INPUT_SIZE;
    pWork->iInputCount = pfnInput(pWork->rgbInput, &pWork->iInputIndex, pState);
    if (pWork->iInputCount <= 4)
    {
        return 3;
    }

    pWork->iMode = (int)pWork->rgbInput[0];
    pWork->iOffsetBits = (int)pWork->rgbInput[1];
    pWork->dwBitBuffer = (unsigned int)pWork->rgbInput[2];
    pWork->iBitCount = 0;
    pWork->iInputIndex = 3;

    if (pWork->iOffsetBits < GXA_MIN_OFFSET_BITS || pWork->iOffsetBits > GXA_MAX_OFFSET_BITS)
    {
        return 1;
    }

    pWork->dwOffsetMask = 0xFFFFu >> (16 - pWork->iOffsetBits);

    if (pWork->iMode > 0)
    {
        if (pWork->iMode > 1)
        {
            return 2;
        }

        memcpy(pWork->byLiteralLengths, rgbyGxaLiteralLengths, GXA_LITERAL_COUNT);
        BuildGxaLiteralDecodeTables(pWork);
    }

    memcpy(pWork->byLengthLengths, rgbyGxaLengthLengths, GXA_LENGTH_SYMBOL_COUNT);
    BuildGxaDecodeTable(GXA_LENGTH_SYMBOL_COUNT, pWork->byLengthLengths, rgbyGxaLengthCodes, pWork->byLengthTable);
    memcpy(pWork->byLengthExtra, rgbyGxaLengthExtra, GXA_LENGTH_SYMBOL_COUNT);
    memcpy(pWork->wLengthBase, rgwGxaLengthBase, GXA_LENGTH_BASE_SIZE);
    memcpy(pWork->byOffsetLengths, rgbyGxaOffsetLengths, GXA_OFFSET_SYMBOL_COUNT);
    BuildGxaDecodeTable(GXA_OFFSET_SYMBOL_COUNT, pWork->byOffsetLengths, rgbyGxaOffsetCodes, pWork->byOffsetTable);

    if (RunGxaDecompressionLoop(pWork) == GXA_SYMBOL_ERROR)
    {
        return 4;
    }

    return 0;
}

// Address: 0x000EA52C
// Address: 0x000EA52C
int PrintProgressLine(int iWidth, const char *pszFormat, ...)
{
    LOG_INCOMPLETE_FUNCTION()

    va_list arguments;
    char *pszLine = strProgressLineBuffer;
    char *pszEnd;
    int iLength;

    if (b3DfxFlag1A82C8 == TRUE)
    {
        return 0;
    }

    va_start(arguments, pszFormat);
    vsprintf(strProgressLineBuffer, pszFormat, arguments);
    va_end(arguments);

    iLength = (int)strlen(strProgressLineBuffer);
    if (iLength < iWidth)
    {
        do
        {
            iLength++;
            pszEnd = strProgressLineBuffer + strlen(strProgressLineBuffer);
            pszEnd[0] = ' ';
            pszEnd[1] = '\0';
        } while (iLength < iWidth);
    }

    if (iLength > iWidth)
    {
        pszLine = &strProgressLineBuffer[iLength - iWidth];
        pszLine[0] = '.';
        pszLine[1] = '.';
        pszLine[2] = '.';
    }

    printf("%s", pszLine);
    return fflush(stdout);
}

// Address: 0x000E9F04
// Address: 0x000E9F04
tArchiveEntry *ReadArchiveEntry(FILE *file, int iAllocationFlags)
{
    LOG_INCOMPLETE_FUNCTION()

    tArchiveEntryData *pEntryData = (tArchiveEntryData *)AllocateMemoryChecked(sizeof(tArchiveEntryData), iAllocationFlags);
    tArchiveEntry *pEntry = (tArchiveEntry *)AllocateMemoryChecked(sizeof(tArchiveEntry), 0);
    char *strName;
    char ch;

    memset(rgstrEntryName, 0, 0x81);

    strName = rgstrEntryName;
    do
    {
        ch = (char)fgetc(file);
        *strName = ch;
        strName++;
    } while (ch != 0);
    *strName = 0;

    pEntry->pEntryData = pEntryData;
    pEntryData->strName = (char *)AllocateMemoryChecked(strlen(rgstrEntryName) + 1, 0);
    strcpy(pEntryData->strName, rgstrEntryName);

    pEntryData->iHours = ReadFileInt(file);
    pEntryData->iMinutes = ReadFileInt(file);
    pEntryData->iMonth = ReadFileInt(file);
    pEntryData->iDay = ReadFileInt(file);
    pEntryData->iYear = ReadFileInt(file);
    pEntryData->iSize = ReadFileInt(file);
    pEntryData->iAttributes = ReadFileInt(file);
    pEntry->iChunkId = ReadFileInt(file);
    pEntry->iCompressed = ReadFileInt(file);

    return pEntry;
}

// Address: 0x000EA5F8
// Address: 0x000EA5F8
int ExtractArchiveEntry(tArchiveEntry *pEntry, char *strTargetName, FILE *file)
{
    LOG_INCOMPLETE_FUNCTION()

    tArchiveEntryData *pEntryData = pEntry->pEntryData;
    char *strName = strTargetName;
    FILE *fileTarget;
    char *strEntryName;
    long lPosition = ftell(file);

    if (strTargetName == NULL)
    {
        strName = pEntryData->strName;
    }

    strcpy(rgstrExtractPath, GetPathDirectory(strName));

    if (MakePathDirectories(strName) == 0)
    {
        return 0;
    }

    sprintf(strEntryChunkId, "%04d", pEntry->iChunkId);
    rewind(file);

    if (FindChunkSize(strEntryChunkId, file) == 0)
    {
        return 0;
    }

    fileTarget = OpenDiskFile(strName, "wb");

    if (fileTarget == NULL)
    {
        return 0;
    }

    if (pEntry->iCompressed != 0)
    {
        DecompressGxaEntryToFile(file, fileTarget);
    }
    else
    {
        CopyStreamBytes(file, pEntryData->iSize, fileTarget);
    }

    CloseFile(fileTarget);

    strEntryName = pEntryData->strName;
    pEntryData->strName = strName;
    SetFileTimeAndAttributes(pEntryData);
    pEntryData->strName = strEntryName;

    fseek(file, lPosition, SEEK_SET);

    return 1;
}

// Address: 0x00113440
// Address: 0x00113440
int DecompressGxaEngineInput(unsigned char *pvSource, int *piCount, GxaDecompressState *pState)
{
    LOG_INCOMPLETE_FUNCTION()

    int iRead;
    int iPercent;

    if (b3DfxFlag1A82C8 == FALSE)
    {
        iGxaProgressPosition += *piCount;
        iPercent = (int)(100.0 / (double)iGxaProgressTotal * (double)iGxaProgressPosition);
        if (iPercent < 1)
        {
            iPercent = 1;
        }
        if (iPercent > 100)
        {
            iPercent = 100;
        }
        PrintProgressLine(9, "\rZapping");
        PrintProgressLine(60, "%s...(%%%d)", strProgressFileName, iPercent);
    }

    iRead = (int)fread(pvSource, 1, (size_t)*piCount, pState->file);
    if (pState->iChecksumFlag != 0)
    {
        pState->dwChecksum = ComputeCrc32(pvSource, &iRead, &pState->dwChecksum);
    }

    return iRead;
}

// Address: 0x001AB4F1
static const uint32_t rgdwCrc32Table[256] = {
    0x00000000, 0x77073096, 0xEE0E612C, 0x990951BA, 0x076DC419, 0x706AF48F, 0xE963A535, 0x9E6495A3,
    0x0EDB8832, 0x79DCB8A4, 0xE0D5E91E, 0x97D2D988, 0x09B64C2B, 0x7EB17CBD, 0xE7B82D07, 0x90BF1D91,
    0x1DB71064, 0x6AB020F2, 0xF3B97148, 0x84BE41DE, 0x1ADAD47D, 0x6DDDE4EB, 0xF4D4B551, 0x83D385C7,
    0x136C9856, 0x646BA8C0, 0xFD62F97A, 0x8A65C9EC, 0x14015C4F, 0x63066CD9, 0xFA0F3D63, 0x8D080DF5,
    0x3B6E20C8, 0x4C69105E, 0xD56041E4, 0xA2677172, 0x3C03E4D1, 0x4B04D447, 0xD20D85FD, 0xA50AB56B,
    0x35B5A8FA, 0x42B2986C, 0xDBBBC9D6, 0xACBCF940, 0x32D86CE3, 0x45DF5C75, 0xDCD60DCF, 0xABD13D59,
    0x26D930AC, 0x51DE003A, 0xC8D75180, 0xBFD06116, 0x21B4F4B5, 0x56B3C423, 0xCFBA9599, 0xB8BDA50F,
    0x2802B89E, 0x5F058808, 0xC60CD9B2, 0xB10BE924, 0x2F6F7C87, 0x58684C11, 0xC1611DAB, 0xB6662D3D,
    0x76DC4190, 0x01DB7106, 0x98D220BC, 0xEFD5102A, 0x71B18589, 0x06B6B51F, 0x9FBFE4A5, 0xE8B8D433,
    0x7807C9A2, 0x0F00F934, 0x9609A88E, 0xE10E9818, 0x7F6A0DBB, 0x086D3D2D, 0x91646C97, 0xE6635C01,
    0x6B6B51F4, 0x1C6C6162, 0x856530D8, 0xF262004E, 0x6C0695ED, 0x1B01A57B, 0x8208F4C1, 0xF50FC457,
    0x65B0D9C6, 0x12B7E950, 0x8BBEB8EA, 0xFCB9887C, 0x62DD1DDF, 0x15DA2D49, 0x8CD37CF3, 0xFBD44C65,
    0x4DB26158, 0x3AB551CE, 0xA3BC0074, 0xD4BB30E2, 0x4ADFA541, 0x3DD895D7, 0xA4D1C46D, 0xD3D6F4FB,
    0x4369E96A, 0x346ED9FC, 0xAD678846, 0xDA60B8D0, 0x44042D73, 0x33031DE5, 0xAA0A4C5F, 0xDD0D7CC9,
    0x5005713C, 0x270241AA, 0xBE0B1010, 0xC90C2086, 0x5768B525, 0x206F85B3, 0xB966D409, 0xCE61E49F,
    0x5EDEF90E, 0x29D9C998, 0xB0D09822, 0xC7D7A8B4, 0x59B33D17, 0x2EB40D81, 0xB7BD5C3B, 0xC0BA6CAD,
    0xEDB88320, 0x9ABFB3B6, 0x03B6E20C, 0x74B1D29A, 0xEAD54739, 0x9DD277AF, 0x04DB2615, 0x73DC1683,
    0xE3630B12, 0x94643B84, 0x0D6D6A3E, 0x7A6A5AA8, 0xE40ECF0B, 0x9309FF9D, 0x0A00AE27, 0x7D079EB1,
    0xF00F9344, 0x8708A3D2, 0x1E01F268, 0x6906C2FE, 0xF762575D, 0x806567CB, 0x196C3671, 0x6E6B06E7,
    0xFED41B76, 0x89D32BE0, 0x10DA7A5A, 0x67DD4ACC, 0xF9B9DF6F, 0x8EBEEFF9, 0x17B7BE43, 0x60B08ED5,
    0xD6D6A3E8, 0xA1D1937E, 0x38D8C2C4, 0x4FDFF252, 0xD1BB67F1, 0xA6BC5767, 0x3FB506DD, 0x48B2364B,
    0xD80D2BDA, 0xAF0A1B4C, 0x36034AF6, 0x41047A60, 0xDF60EFC3, 0xA867DF55, 0x316E8EEF, 0x4669BE79,
    0xCB61B38C, 0xBC66831A, 0x256FD2A0, 0x5268E236, 0xCC0C7795, 0xBB0B4703, 0x220216B9, 0x5505262F,
    0xC5BA3BBE, 0xB2BD0B28, 0x2BB45A92, 0x5CB36A04, 0xC2D7FFA7, 0xB5D0CF31, 0x2CD99E8B, 0x5BDEAE1D,
    0x9B64C2B0, 0xEC63F226, 0x756AA39C, 0x026D930A, 0x9C0906A9, 0xEB0E363F, 0x72076785, 0x05005713,
    0x95BF4A82, 0xE2B87A14, 0x7BB12BAE, 0x0CB61B38, 0x92D28E9B, 0xE5D5BE0D, 0x7CDCEFB7, 0x0BDBDF21,
    0x86D3D2D4, 0xF1D4E242, 0x68DDB3F8, 0x1FDA836E, 0x81BE16CD, 0xF6B9265B, 0x6FB077E1, 0x18B74777,
    0x88085AE6, 0xFF0F6A70, 0x66063BCA, 0x11010B5C, 0x8F659EFF, 0xF862AE69, 0x616BFFD3, 0x166CCF45,
    0xA00AE278, 0xD70DD2EE, 0x4E048354, 0x3903B3C2, 0xA7672661, 0xD06016F7, 0x4969474D, 0x3E6E77DB,
    0xAED16A4A, 0xD9D65ADC, 0x40DF0B66, 0x37D83BF0, 0xA9BCAE53, 0xDEBB9EC5, 0x47B2CF7F, 0x30B5FFE9,
    0xBDBDF21C, 0xCABAC28A, 0x53B39330, 0x24B4A3A6, 0xBAD03605, 0xCDD70693, 0x54DE5729, 0x23D967BF,
    0xB3667A2E, 0xC4614AB8, 0x5D681B02, 0x2A6F2B94, 0xB40BBE37, 0xC30C8EA1, 0x5A05DF1B, 0x2D02EF8D
};

// Address: 0x00128CEC
// Address: 0x00128CEC
uint32_t ComputeCrc32(unsigned char *pvData, int *piCount, uint32_t *pdwChecksum)
{
    LOG_INCOMPLETE_FUNCTION()

    uint32_t dwChecksum = *pdwChecksum;
    int iCount = *piCount;

    while (iCount-- != 0)
    {
        dwChecksum = rgdwCrc32Table[(dwChecksum ^ (uint32_t)*pvData++) & 0xFFu] ^ (dwChecksum >> 8);
    }

    return dwChecksum;
}

// Address: 0x00116D2C
// Address: 0x00116D2C
char *ReadFileBytes(char *pvBuffer, int iSize, FILE *file)
{
    LOG_INCOMPLETE_FUNCTION()

    char *pvDestination = pvBuffer;
    int iRemaining = iSize;

    while (iRemaining > 0x8000)
    {
        if (fread(pvDestination, 0x8000, 1, file) != 1)
        {
            return NULL;
        }

        iRemaining -= 0x8000;
        pvDestination += 0x8000;
    }

    if (iRemaining == 0 || fread(pvDestination, (size_t)iRemaining, 1, file) == 1)
    {
        return pvBuffer;
    }

    return NULL;
}

// Address: 0x00116DA4
// Address: 0x00116DA4
char *WriteFileBytes(char *pvData, int iSize, FILE *file)
{
    LOG_INCOMPLETE_FUNCTION()

    char *pvSource = pvData;
    int iRemaining = iSize;

    while (iRemaining > 0x8000)
    {
        if (fwrite(pvSource, 0x8000, 1, file) != 1)
        {
            return NULL;
        }

        iRemaining -= 0x8000;
        pvSource += 0x8000;
    }

    if (iRemaining == 0 || fwrite(pvSource, (size_t)iRemaining, 1, file) == 1)
    {
        return pvData;
    }

    return NULL;
}

// Address: 0x00114630
// Address: 0x00114630
GxaBitmapRecord *AllocateGxaRecord(int iFlags)
{
    LOG_INCOMPLETE_FUNCTION()

    GxaBitmapRecord *pRecord = (GxaBitmapRecord *)AllocateMemoryChecked(sizeof(GxaBitmapRecord), iFlags);

    memset(pRecord, 0, (int)sizeof(GxaBitmapRecord));
    pRecord->rgbPalette = NULL;
    pRecord->pvBitmapData = NULL;
    pRecord->pNext = NULL;

    return pRecord;
}

// Address: 0x000ECCB0
// Address: 0x000ECCB0
GxaBitmapRecord *ReadGxaFile(char *strFileName)
{
    LOG_INCOMPLETE_FUNCTION()

    GxaBitmapRecord record;
    GxaBitmapRecord *pRecord;
    GxaBitmapRecord *pNextRecord;
    GxaBitmapRecord *pHeadRecord;
    unsigned char *rgbFilePalette;
    FILE *file;
    int iTotalBitmaps;
    int iCompression;

    memset(&record, 0, (int)sizeof(record));
    record.rgbPalette = NULL;
    record.pvBitmapData = NULL;
    record.iRecordSize = 8;

    file = fopenRedguard(strFileName, "rb");
    if (file == NULL)
    {
        return NULL;
    }

    if (FindChunkSize("BMHD", file) == 0)
    {
        return NULL;
    }

    fseek(file, 32, SEEK_CUR);
    iTotalBitmaps = ReadFileShort(file);
    rewind(file);

    rgbFilePalette = (unsigned char *)AllocateMemoryChecked(PALETTE_RGB_SIZE, 0);
    if (ReadChunk("BPAL", (char *)rgbFilePalette, file) == 0 || FindChunkSize("BBMP", file) == 0)
    {
        FreeMemoryChecked(rgbFilePalette);
        CloseFile(file);
        return NULL;
    }

    pRecord = &record;
    while (--iTotalBitmaps != -1)
    {
        ReadFileShort(file);
        pRecord->iWidth = ReadFileShort(file);
        pRecord->iHeight = ReadFileShort(file);
        pRecord->iUnknown0 = ReadFileShort(file);
        pRecord->iUnknown4 = ReadFileShort(file);
        iCompression = fgetc(file);
        fseek(file, 7, SEEK_CUR);

        pRecord->pvBitmapData = (unsigned char *)AllocateMemoryChecked((size_t)(pRecord->iWidth * pRecord->iHeight), 0);
        switch (iCompression)
        {
        case 0:
            ReadBlock((char *)pRecord->pvBitmapData, (size_t)(pRecord->iWidth * pRecord->iHeight), file);
            break;

        case 1:
            DecompressGxaRunLength(pRecord->pvBitmapData, file);
            break;

        case 2:
            DecompressGxaTempFile(file, pRecord->pvBitmapData);
            break;

        case 3:
            DecompressGxaSizeHeader(file, pRecord->pvBitmapData);
            break;

        case 4:
            DecompressGxaEngine(file, pRecord->pvBitmapData);
            break;
        }

        pRecord->rgbPalette = (unsigned char *)AllocateMemoryChecked(PALETTE_RGB_SIZE, 0);
        memcpy(pRecord->rgbPalette, rgbFilePalette, PALETTE_RGB_SIZE);

        pRecord->pNext = NULL;
        if (iTotalBitmaps > 0)
        {
            pNextRecord = AllocateGxaRecord(0);
            memcpy(pNextRecord, pRecord, (int)sizeof(GxaBitmapRecord));
            pRecord->pNext = pNextRecord;
            pNextRecord->pNext = NULL;
            pNextRecord->rgbPalette = NULL;
            pRecord = pNextRecord;
            pRecord->pvBitmapData = NULL;
        }
    }

    CloseFile(file);

    pHeadRecord = AllocateGxaRecord(0);
    memcpy(pHeadRecord, &record, (int)sizeof(GxaBitmapRecord));
    FreeMemoryChecked(rgbFilePalette);

    return pHeadRecord;
}

// Address: 0x00027EE6
// Address: 0x00027EE6
BitmapEntry *OpenBitmap(char *strFileName, unsigned char *rgbPaletteBuffer)
{
    LOG_INCOMPLETE_FUNCTION()

    GxaBitmapRecord *pFile;
    GxaBitmapRecord *pRecord;
    GxaBitmapRecord *pNextRecord;
    BitmapEntry *pHeadEntry = NULL;
    BitmapEntry *pEntry = NULL;
    int iTotalBitmaps = 0;
    int i;

    Log("GENERAL.LOG", "OpenBitmap( %s, %p ) Loading a GXA bitmap file", strFileName, rgbPaletteBuffer);

    pFile = ReadGxaFile(strFileName);
    if (pFile == NULL)
    {
        ErrorLog("OpenBitmap( %s, %p ) Unable to open GXA file", strFileName, rgbPaletteBuffer, iTotalBitmaps);
        strFileAccessError = strFileName;
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "system.c");
        SysExit(15);
    }

    pRecord = pFile;
    iTotalBitmaps = 0;
    while (pRecord != NULL)
    {
        iTotalBitmaps++;
        pRecord = pRecord->pNext;
    }

    Log("GENERAL.LOG", "OpenBitmap( %s, %p ) Total of %d bitmaps", strFileName, rgbPaletteBuffer, iTotalBitmaps);

    if (pFile->rgbPalette != NULL)
    {
        for (i = 0; i < PALETTE_RGB_SIZE; i++)
        {
            pFile->rgbPalette[i] <<= 2;
        }
    }

    if (rgbPaletteBuffer != NULL)
    {
        memcpy(rgbPaletteBuffer, pFile->rgbPalette, PALETTE_RGB_SIZE);
    }
    else
    {
        AddPaletteColors(pFile->rgbPalette, 256);
    }

    pRecord = pFile;
    pHeadEntry = NULL;
    for (i = 0; i < iTotalBitmaps; i++)
    {
        if (pHeadEntry != NULL)
        {
            pEntry->pNext = (BitmapEntry *)AllocateMemory(sizeof(BitmapEntry));
            pEntry->pNext->pPrev = pEntry;
            pEntry = pEntry->pNext;
            pEntry->pNext = NULL;
        }
        else
        {
            pHeadEntry = (BitmapEntry *)AllocateMemory(sizeof(BitmapEntry));
            pEntry = pHeadEntry;
            pEntry->pPrev = NULL;
            pEntry->pNext = NULL;
            pEntry->iTotalBitmaps = (int16_t)iTotalBitmaps;
            pEntry->rgpChainEntries = (BitmapEntry **)AllocateMemory(sizeof(BitmapEntry *) * (size_t)pEntry->iTotalBitmaps);
        }

        pEntry->iTotalBitmaps = pHeadEntry->iTotalBitmaps;
        pEntry->rgpChainEntries = pHeadEntry->rgpChainEntries;
        pEntry->wUnknown8 = 0;
        pEntry->iIndex = (int16_t)i;
        pEntry->wUnknown10 = (int16_t)pRecord->iUnknown0;
        pEntry->wUnknown12 = (int16_t)pRecord->iUnknown4;
        pEntry->wWidth = (int16_t)pRecord->iWidth;
        pEntry->wHeight = (int16_t)pRecord->iHeight;

        BuildBitmapTiles((char *)pRecord->pvBitmapData, pEntry, pEntry->wHeight, pEntry->wWidth, strFileName);

        pEntry->bUnknown1C = 1;
        pEntry->iUnknown1D = 0;
        pEntry->wHeightOffset = (int16_t)(pEntry->wWidth / 2 + pEntry->wUnknown10);
        pEntry->iHalfHeight = pEntry->wWidth / 2;
        pEntry->iArea = pEntry->wHeight * pEntry->wWidth;
        pEntry->rgpChainEntries[i] = pEntry;

        pNextRecord = pRecord->pNext;
        FreeMemory(pRecord->rgbPalette);
        FreeMemory(pRecord->pvBitmapData);
        FreeMemory(pRecord);
        pRecord = pNextRecord;
    }

    Log("GENERAL.LOG", "OpenBitmap( %s, %p ) Finished", strFileName, rgbPaletteBuffer);

    iBitmapBindingPending1A3179 = 0;
    BindTextures();

    return pHeadEntry;
}

static char rgstrArtPathBuffer[ART_PATH_BUFFER_COUNT][ART_PATH_BUFFER_SIZE];  // Address: 0x00175BA0

// Address: 0x001A2D8D
static char *rgpArtPathBuffer[ART_PATH_BUFFER_COUNT + 1] =
{
    rgstrArtPathBuffer[0],
    rgstrArtPathBuffer[1],
    rgstrArtPathBuffer[2],
    rgstrArtPathBuffer[3],
    rgstrArtPathBuffer[4],
    rgstrArtPathBuffer[5],
    rgstrArtPathBuffer[6],
    rgstrArtPathBuffer[7],
    rgstrArtPathBuffer[8],
    rgstrArtPathBuffer[9],
    rgstrArtPathBuffer[10],
    rgstrArtPathBuffer[11],
    rgstrArtPathBuffer[12],
    NULL
};

// Address: 0x001A2DC5
static int iArtPathBufferIndex1A2DC5;

// Address: 0x00029011
// Address: 0x00029011
static char *GetNextArtPathBuffer(void)
{
    LOG_INCOMPLETE_FUNCTION()

    char *strPath;

    if (iArtPathBufferIndex1A2DC5 < 0)
    {
        iArtPathBufferIndex1A2DC5 = 0;
    }

    if (rgpArtPathBuffer[iArtPathBufferIndex1A2DC5] == NULL)
    {
        iArtPathBufferIndex1A2DC5 = 0;
    }

    strPath = rgpArtPathBuffer[iArtPathBufferIndex1A2DC5++];
    memset(strPath, 0, 128);

    return strPath;
}

// Address: 0x00029085
// Address: 0x00029085
char *MakeArtPath(char *strFileName)
{
    LOG_INCOMPLETE_FUNCTION()

    char *strPath = GetNextArtPathBuffer();

    if (strFileName == NULL || strlen(strFileName) == 0)
    {
        ErrorLog("MakeArtPath( %s ) Exit due to invalid string", strFileName);
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "system.c");
        SysExit(128);
    }

    strcpy(strPath, strPathFXART);
    strcat(strPath, GetUppercaseFileNameAndExtension(strFileName));
    strupr(strPath);

    return strPath;
}

// Address: 0x00028D57
// Address: 0x00028D57
void FreeLinkedChain(BitmapEntry *ptrChain)
{
    LOG_INCOMPLETE_FUNCTION()

    BitmapEntry *pEntry = ptrChain;
    BitmapEntry *pNext;
    int *rgpiBitmapData;
    int i;

    if (pEntry == NULL)
    {
        return;
    }

    if (pEntry->rgpChainEntries != NULL)
    {
        FreeMemory(pEntry->rgpChainEntries);
    }

    while (pEntry != NULL)
    {
        pNext = pEntry->pNext;
        rgpiBitmapData = pEntry->rgpiBitmapData;

        for (i = 0; i < BITMAP_DATA_SLOT_COUNT; i++)
        {
            if (rgpiBitmapData[i] != -1)
            {
                ReleaseTexture(rgpiBitmapData[i]);
            }
        }

        if (rgpiBitmapData != NULL)
        {
            FreeMemory(rgpiBitmapData);
        }

        FreeMemory(pEntry);
        pEntry = pNext;
    }
}

// Address: 0x00026FA9
int PrintError(int iErrorNumber, char *strErrorDescription)
{
    LOG_INCOMPLETE_FUNCTION()

    char *strScriptName;
    FamilyRecord *pvFamilyRecord;
    char *strFileCharacter;
    char *strCommandLineSwitch;
    int i;

    if (iErrorNumber >= 0 && iErrorNumber < ERROR_DESCRIPTION_COUNT)
    {
        printf("\nERROR!(%d) %s", iErrorNumber, strsErrorDescriptions[iErrorNumber]);
    }
    else
    {
        printf("\nERROR!(%d) Unknown Error", iErrorNumber);
    }

    if (strErrorDescription != NULL)
    {
        printf(": %s.", strErrorDescription);
    }
    else
    {
        printf(".");
    }

    if (*strSourceCodeFile != 0)
    {
        printf("\n\nSource file information available");
        printf("\n===============================================================================");
        printf("\nOccured in      %s\nAt line         %d", strSourceCodeFile, (int)dwSourceCodeLineNumber);
    }

    if (pvObjectAddress != NULL)
    {
        printf("\n\nObject information available");
        printf("\n===============================================================================");

        strScriptName = GetScriptName(pvObjectAddress->pvScript);

        if (strScriptName != NULL)
        {
            printf("\nObject address  %p\nId              %d\nScript name     %s", (void *)pvObjectAddress,
                pvObjectAddress->iId, strScriptName);
        }
        else
        {
            printf("\nObject address  %p\nId              %d\nScript name     NONE", (void *)pvObjectAddress,
                pvObjectAddress->iId);
        }
    }

    if (pvFamilyObjectAddress != NULL)
    {
        printf("\n\nFamily Object information available");
        printf("\n===============================================================================");

        strScriptName = GetScriptName(pvFamilyObjectAddress->pvScript);

        if (strScriptName != NULL)
        {
            printf("\nObject address  %p\nId              %d\nScript name     %s", (void *)pvFamilyObjectAddress,
                pvFamilyObjectAddress->iId, strScriptName);
        }
        else
        {
            printf("\nObject address  %p\nId              %d\nScript name     NONE", (void *)pvFamilyObjectAddress,
                pvFamilyObjectAddress->iId);
        }

        pvFamilyRecord = pvFamilyObjectAddress->pvFamily;

        printf("\nMaster ID       %d\nSlave ID        %d\nLast ID access  %d",
            pvFamilyRecord->Flags.bMasterId, pvFamilyRecord->Flags.bSlaveId, dwLastIDAccess);
    }

    if (strLastLabelUsed != NULL || (iErrorNumber >= 143 && iErrorNumber <= 147))
    {
        printf("\n\nRTX system information");
        printf("\n======================");
        printf("\nRTX ini file    ");

        if (strSystemRtxFilename != NULL)
        {
            printf("%s", strSystemRtxFilename);
        }
        else
        {
            printf("No file specified");
        }

        printf("\nRTX open file   ");

        if (strRtxOpenFile != NULL)
        {
            printf("%s", strRtxOpenFile);
        }
        else
        {
            printf("No file specified");
        }

        if (strLastLabelUsed != NULL)
        {
            printf("\nLast label used %s", strLastLabelUsed);
        }
        else
        {
            printf("\nLast label used NULL");
        }
    }

    if (pvScriptAddress != NULL)
    {
        printf("\n\nScript information available");
        printf("\n===============================================================================");

        strScriptName = GetScriptName(pvObjectAddress->pvScript);

        if (strScriptName != NULL)
        {
            printf("\nScript name     %s", strScriptName);
        }
        else
        {
            printf("\nScript name     NONE");
        }

        printf("\nScript address  %p", (void *)pvScriptAddress);

        if (pbScriptPc != NULL)
        {
            printf("\nScript PC       %p", (void *)pbScriptPc);
            printf("\n%08x: ", (uint32_t)(pbScriptPc - (unsigned char *)pvScriptAddress));

            for (i = 0; i < SCRIPT_DUMP_BYTE_COUNT; i++)
            {
                printf("%02x ", pbScriptPc[i]);
            }
        }
    }

    if (*strAccessString1 != 0 || *strAccessString2 != 0)
    {
        printf("\n\nAccess String information");
        printf("\n===============================================================================");

        if (*strAccessString1 != 0)
        {
            printf("\nAccess String1  %s", strAccessString1);
        }
        else
        {
            printf("\nAccess String1|3UNAVAILABLE");
        }

        if (*strAccessString2 != 0)
        {
            printf("\nAccess String2  %s", strAccessString2);
        }
        else
        {
            printf("\nAccess String2|3UNAVAILABLE");
        }
    }

    if (dwDosErrorCode != 0)
    {
        printf("\n\nCritical disk error");
        printf("\n===============================================================================");
        printf("\nAccessing       %c:", (char)(perhaps_dwCriticalErrorDrive + 'A'));
        printf("\nDOS error code  %d", (int)dwDosErrorCode);
    }

    if (strFileAccessError != NULL)
    {
        printf("\n\nFile access error");
        printf("\n===============================================================================");

        strcpy(strErrorDescriptionString, strFileAccessError);

        for (strFileCharacter = strErrorDescriptionString; *strFileCharacter != 0; strFileCharacter++)
        {
            *strFileCharacter = (char)toupper((unsigned char)*strFileCharacter);
        }

        printf("\nAccessing       %s:", strErrorDescriptionString);
        printf("\nStandard errno  %d", errno);
    }
    else if (errno != 1)
    {
        printf("\n\nStandard library error");
        printf("\n===============================================================================");
        printf("\nStandard errno  %d", errno);
    }

    if (GetObjectManagerError() != 0)
    {
        printf("\n\nObject manager information");
        printf("\n===============================================================================");
        printf("\nError code      %d", GetObjectManagerError());
        printf("\nDescription     %s", strObjectManagerOrErrorDescription[GetObjectManagerError()]);
    }

    if (iHeapManagerMode1A7704 != 0)
    {
        printf("\n\nHeap manager information available");
        printf("\n===============================================================================");
        printf("\nDPMI startup    %d bytes\nAllocations     %d\nDeallocations   %d\nUnfreed         %d",
            recDpmiMemoryStatistics205150.dwTotalFreeBytesOnStartup, dwMaxAllocations, dwMaxFrees,
            dwTotalAllocations - dwTotalFrees);
    }

    if (iErrorNumber == 2)
    {
        printf("\n\nGeneral memory information");
        printf("\n===============================================================================");
        printf("\nLast allocation %d bytes", dwLastAllocationBytes);
        printf("\nFree on startup %d bytes", dwFreeMemoryOnStartup);
        printf("\nFree now        %d bytes", dwFreeMemoryNow);
        printf("\nUsed now        %d bytes", dwUsedMemoryNow);
        printf("\nPeak used       %d bytes", dwPeakMemoryUsed);
    }
    else if (iHeapManagerMode1A7704 > 1)
    {
        printf("\n\nReported by DPMI on startup");
        printf("\n===============================================================================");
        printf("\nMax unlocked    %d bytes.", recDpmiMemoryStatistics205150.dwMaxUnlockedBytesOnStartup);
        printf("\nMax lockable    %d bytes.", recDpmiMemoryStatistics205150.dwMaxLocableBytesOnStartup);
        printf("\nTotal linear    %d bytes.", recDpmiMemoryStatistics205150.dwTotalLinearBytesOnStartup);
        printf("\nFree linear     %d bytes.", recDpmiMemoryStatistics205150.dwFreeLinearBytesOnStartup);
        printf("\nTotal physical  %d bytes.", recDpmiMemoryStatistics205150.dwTotalPhysicalBytesOnStartup);
        printf("\nPhysical free   %d bytes.", recDpmiMemoryStatistics205150.dwPhysicalFreeBytesOnStartup);
        printf("\nTotal free      %d bytes.", recDpmiMemoryStatistics205150.dwTotalFreeBytesOnStartup);
        printf("\nFree virtual    %d bytes.", recDpmiMemoryStatistics205150.dwFreeVirtualBytesOnStartup);
    }

    strCommandLineSwitch = CheckForCommandLineParameter("pe");

    if (strCommandLineSwitch != NULL)
    {
        return WaitForKeyOrButton();
    }

    return (int)(uintptr_t)strCommandLineSwitch;
}

// Address: 0x0002776F
// Address: 0x0002776F
void PrintErrorToTextScreen(int iErrorNumber, char *strErrorDescription)
{
    LOG_INCOMPLETE_FUNCTION()

    char *strScriptName;
    FamilyRecord *pvFamilyRecord;
    char *strFileCharacter = strFileAccessErrorString;

    if (bRtxTextScreenShown1A5B48 == TRUE || bRtxTextMode1A5B44 != FALSE)
    {
        RtxRestoreMode();
    }

    bConsoleTakeoverRequest1A6181 = FALSE;
    iConsoleTextScreenRequest1A6185 = 0;
    iRtxOverlayCountdown1A5B50 = 0;
    RtxSetLogging(TRUE);

    if (iErrorNumber >= 0 && iErrorNumber < ERROR_DESCRIPTION_COUNT)
    {
        RtxPrintMessage("ERROR!(%d) %s.", iErrorNumber, strsErrorDescriptions[iErrorNumber]);
    }
    else
    {
        RtxPrintMessage("ERROR!(%d) Unknown Error.", iErrorNumber);
    }

    if (strErrorDescription != NULL)
    {
        RtxPrintMessage(strErrorDescription);
    }

    if (*strSourceCodeFile != 0)
    {
        RtxPrintMessage("\n\nSource file information available");
        RtxPrintMessage("_______________________________________");
        RtxPrintMessage("Occured in|3%s\nAt line|3%d", strSourceCodeFile, dwSourceCodeLineNumber);
    }

    if (pvObjectAddress != NULL)
    {
        RtxPrintMessage("\n\nObject information available");
        RtxPrintMessage("_______________________________________");

        strScriptName = GetScriptName(pvObjectAddress->pvScript);

        if (strScriptName != NULL)
        {
            RtxPrintMessage("Object address|3%p\nId|3%d\nScript name|3%s", pvObjectAddress,
                pvObjectAddress->iId, strScriptName);
        }
        else
        {
            RtxPrintMessage("Object address|3%p\nId|3%d\nScript name|3NONE", pvObjectAddress,
                pvObjectAddress->iId);
        }

        RtxPrintMessage("This object has been automatically selected.");
        pvRtxAutomaticallySelectedObjectAddress = pvObjectAddress;
    }

    if (pvFamilyObjectAddress != NULL)
    {
        RtxPrintMessage("\n\nFamily Object information available");
        RtxPrintMessage("_______________________________________");

        strScriptName = GetScriptName(pvFamilyObjectAddress->pvScript);

        if (strScriptName != NULL)
        {
            RtxPrintMessage("Object address|3%p\nId|3%d\nScript name|3%s", pvFamilyObjectAddress,
                pvFamilyObjectAddress->iId, strScriptName);
        }
        else
        {
            RtxPrintMessage("Object address|3%p\nId|3%d\nScript name|3NONE", pvFamilyObjectAddress,
                pvFamilyObjectAddress->iId);
        }

        pvFamilyRecord = pvFamilyObjectAddress->pvFamily;

        RtxPrintMessage("Master ID|3%d\nSlave ID|3%d\nLast ID access|3%d",
            pvFamilyRecord->Flags.bMasterId, pvFamilyRecord->Flags.bSlaveId, dwLastIDAccess);

        RtxPrintMessage("This object has been automatically selected.");
        pvRtxAutomaticallySelectedObjectAddress = pvFamilyObjectAddress;
    }

    if (strLastLabelUsed != NULL || (iErrorNumber >= 143 && iErrorNumber <= 147))
    {
        RtxPrintMessage("\n\nRTX system information");
        RtxPrintMessage("_______________________________________");

        if (strSystemRtxFilename != NULL)
        {
            RtxPrintMessage("RTX ini file|3%s", strSystemRtxFilename);
        }
        else
        {
            RtxPrintMessage("RTX ini file|3No file specified");
        }

        if (strRtxOpenFile != NULL)
        {
            RtxPrintMessage("RTX open file|3%s", strRtxOpenFile);
        }
        else
        {
            RtxPrintMessage("RTX open file|3No file specified");
        }

        if (strLastLabelUsed != NULL)
        {
            RtxPrintMessage("Last label used|3%s", strLastLabelUsed);
        }
        else
        {
            RtxPrintMessage("Last label used|3NULL");
        }
    }

    if (pvScriptAddress != NULL)
    {
        RtxPrintMessage("\n\nObject Script information available");
        RtxPrintMessage("_______________________________________");

        strScriptName = GetScriptName(pvObjectAddress->pvScript);

        if (strScriptName != NULL)
        {
            RtxPrintMessage("Script name|3%s", strScriptName);
        }
        else
        {
            RtxPrintMessage("Script name|3NONE");
        }

        RtxPrintMessage("Script address|3%p", pvScriptAddress);
        RtxPrintMessage("Script PC|3%p", pbScriptPc);
    }

    if (*strAccessString1 != 0 || *strAccessString2 != 0)
    {
        RtxPrintMessage("\n\nAccess String information");
        RtxPrintMessage("_______________________________________");

        if (*strAccessString1 != 0)
        {
            RtxPrintMessage("Access String1|3%s", strAccessString1);
        }
        else
        {
            RtxPrintMessage("Access String1|3UNAVAILABLE");
        }

        if (*strAccessString2 != 0)
        {
            RtxPrintMessage("Access String2|3%s", strAccessString2);
        }
        else
        {
            RtxPrintMessage("Access String2|3UNAVAILABLE");
        }
    }

    if (dwDosErrorCode != 0)
    {
        RtxPrintMessage("\n\nCritical disk error");
        RtxPrintMessage("_______________________________________");
        RtxPrintMessage("Accessing|3%c:", (char)(perhaps_dwCriticalErrorDrive + 'A'));
        RtxPrintMessage("DOS error code|3%d", dwDosErrorCode);
    }

    if (strFileAccessError != NULL)
    {
        RtxPrintMessage("\n\nFile access error");
        RtxPrintMessage("_______________________________________");

        strcpy(strFileCharacter, strFileAccessError);

        for (strScriptName = strFileCharacter; *strScriptName != 0; strScriptName++)
        {
            *strScriptName = (char)toupper((unsigned char)*strScriptName);
        }

        RtxPrintMessage("Accessing|3%s:", strFileCharacter);
        RtxPrintMessage("Standard errno|3%d", errno);
    }
    else if (errno != 1)
    {
        RtxPrintMessage("\n\nStandard library error");
        RtxPrintMessage("_______________________________________");
        RtxPrintMessage("Standard errno|3%d", errno);
    }

    if (GetObjectManagerError() != 0)
    {
        RtxPrintMessage("\n\nObject manager information");
        RtxPrintMessage("_______________________________________");

        RtxPrintMessage("Error code|3%d", GetObjectManagerError());
        RtxPrintMessage("Description|3%s", strObjectManagerOrErrorDescription[GetObjectManagerError()]);
    }

    if (iHeapManagerMode1A7704 != 0)
    {
        RtxPrintMessage("\n\nHeap manager information available");
        RtxPrintMessage("_______________________________________");
        RtxPrintMessage("DPMI startup|3%d bytes\nAllocations|3%d\nDeallocations|3%d\nUnfreed|3%d",
            recDpmiMemoryStatistics205150.dwTotalFreeBytesOnStartup, dwMaxAllocations, dwMaxFrees,
            dwTotalAllocations - dwTotalFrees);
    }

    if (iErrorNumber == 2)
    {
        RtxPrintMessage("\n\nGeneral memory information");
        RtxPrintMessage("_______________________________________");
        RtxPrintMessage("Last allocation|3%d bytes", dwLastAllocationBytes);
        RtxPrintMessage("Free on startup|3%d bytes", dwFreeMemoryOnStartup);
        RtxPrintMessage("Free now|3%d bytes", dwFreeMemoryNow);
        RtxPrintMessage("Used now|3%d bytes", dwUsedMemoryNow);
        RtxPrintMessage("Peak used|3%d bytes", dwPeakMemoryUsed);
    }

    if (iErrorNumber == 2 || iHeapManagerMode1A7704 != 0)
    {
        RtxPrintMessage("\n\nReported by DPMI on startup");
        RtxPrintMessage("_______________________________________");
        RtxPrintMessage("Max unlocked|3%d bytes.", recDpmiMemoryStatistics205150.dwMaxUnlockedBytesOnStartup);
        RtxPrintMessage("Max lockable|3%d bytes.", recDpmiMemoryStatistics205150.dwMaxLocableBytesOnStartup);
        RtxPrintMessage("Total linear|3%d bytes.", recDpmiMemoryStatistics205150.dwTotalLinearBytesOnStartup);
        RtxPrintMessage("Free linear|3%d bytes.", recDpmiMemoryStatistics205150.dwFreeLinearBytesOnStartup);
        RtxPrintMessage("Total physical|3%d bytes.", recDpmiMemoryStatistics205150.dwTotalPhysicalBytesOnStartup);
        RtxPrintMessage("Physical free|3%d bytes.", recDpmiMemoryStatistics205150.dwPhysicalFreeBytesOnStartup);
        RtxPrintMessage("Total free|3%d bytes.", recDpmiMemoryStatistics205150.dwTotalFreeBytesOnStartup);
        RtxPrintMessage("Free virtual|3%d bytes.", recDpmiMemoryStatistics205150.dwFreeVirtualBytesOnStartup);
    }

    RtxAdvanceMessageRing();
    RtxApplyMode();
}


