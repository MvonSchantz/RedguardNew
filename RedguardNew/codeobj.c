
#include "redguard.h"
#include "codeobj.h"

#include "combat.h"
#include "lightobj.h"
#include "memory.h"
#include "object.h"
#include "rtx.h"
#include "task.h"

#include <string.h>

// Address: 0x001A5A12
int dword_1A5A12;

// Address: 0x001A5A16
int dword_1A5A16;

// Address: 0x001A5A1A
int dword_1A5A1A;

// Address: 0x001A5A1E
CodeRecord *pvRunningCodeRecord1A5A1E;

// Address: 0x001A5A22
int perhaps_bCodeObjectSoundStampFlag1A5A22;

// Address: 0x001F2C18
static FamilyRecord recCodeFamily1F2C18;

// Address: 0x001F2D18
static ObjectRecord recCodeScratchObject1F2D18;

// Address: 0x00083B99
// Address: 0x00083B99
void OpenCodeSystem()
{
    LOG_INCOMPLETE_FUNCTION()

    CloseCodeSystem();
}

// Address: 0x00083BB3
void CloseCodeSystem()
{
    LOG_INCOMPLETE_FUNCTION()

    dword_1A5A12 = 0;
    dword_1A5A16 = 0;
    pvRunningCodeRecord1A5A1E = NULL;
    perhaps_bCodeObjectSoundStampFlag1A5A22 = FALSE;
    dword_1A5A1A = 0;
}

// Address: 0x00083D33
// Address: 0x00083D33
void InitializeCodeRecord(CodeRecord *pvCode)
{
    LOG_INCOMPLETE_FUNCTION()

    pvCode->pvScriptHookBlock = NULL;
    pvCode->pvLightBlock = NULL;
    pvCode->pvScript = NULL;
    pvCode->pvScriptDataEnd = NULL;
    pvCode->iRecordStackOffset = -1;
}

// Address: 0x00083D7F
// Address: 0x00083D7F
ObjectRecord *OpenCodeRecord(CodeRecord *pvCode)
{
    LOG_INCOMPLETE_FUNCTION()

    pvRunningCodeRecord1A5A1E = pvCode;

    memset(&recCodeScratchObject1F2D18, 0, sizeof(ObjectRecord));
    memset(&recCodeFamily1F2C18, 0, sizeof(FamilyRecord));

    recCodeScratchObject1F2D18.iMapGridIndex = pvCode->iGridIndex;
    recCodeScratchObject1F2D18.recPosition.iX = pvCode->recPosition.iX;
    recCodeScratchObject1F2D18.recPosition.iY = pvCode->recPosition.iY;
    recCodeScratchObject1F2D18.recPosition.iZ = pvCode->recPosition.iZ;
    recCodeScratchObject1F2D18.pvAiHookBlock = pvCode->pvScriptHookBlock;
    recCodeScratchObject1F2D18.pvScript = pvCode->pvScript;
    recCodeScratchObject1F2D18.pbScriptDataStart = (unsigned char *)pvCode->pvScriptDataStart;
    recCodeScratchObject1F2D18.pbScriptDataEnd = (unsigned char *)pvCode->pvScriptDataEnd;
    recCodeScratchObject1F2D18.pvScriptReturnPosition = (unsigned char *)pvCode->pvScriptReturnPosition;
    recCodeScratchObject1F2D18.bUnknown270 = pvCode->bUnknown33;
    recCodeScratchObject1F2D18.bUnknown271 = pvCode->bUnknown34;
    recCodeScratchObject1F2D18.iScriptStackOffset = pvCode->iScriptStackOffset;
    recCodeScratchObject1F2D18.bMessageReadIndex = pvCode->bMessageReadIndex;
    recCodeScratchObject1F2D18.bBroadcastReadIndex = pvCode->bBroadcastReadIndex;
    recCodeScratchObject1F2D18.pvFamily = &recCodeFamily1F2C18;
    recCodeScratchObject1F2D18.iRecordStackOffset = pvCode->iRecordStackOffset;
    recCodeScratchObject1F2D18.pvLight = (struct LightBlock *) pvCode->pvLightBlock;

    memcpy(recCodeScratchObject1F2D18.pbStringBlock, pvCode->pvStringBlock, sizeof(recCodeScratchObject1F2D18.pbStringBlock));
    memcpy(recCodeScratchObject1F2D18.rgiScriptRunHandle297, pvCode->rgiScriptRunHandle297, sizeof(recCodeScratchObject1F2D18.rgiScriptRunHandle297));
    memcpy(recCodeScratchObject1F2D18.rgbScriptRunFrames2AF, pvCode->rgbScriptRunFrames2AF, sizeof(recCodeScratchObject1F2D18.rgbScriptRunFrames2AF));
    memcpy(recCodeScratchObject1F2D18.rgwScriptRunCounter2BB, pvCode->rgwScriptRunCounter2BB, sizeof(recCodeScratchObject1F2D18.rgwScriptRunCounter2BB));
    memcpy(recCodeScratchObject1F2D18.rgiScriptRunState2C7, pvCode->rgiScriptRunState2C7, sizeof(recCodeScratchObject1F2D18.rgiScriptRunState2C7));
    memcpy(recCodeScratchObject1F2D18.rgiScriptRunState2DF, pvCode->rgiScriptRunState2DF, sizeof(recCodeScratchObject1F2D18.rgiScriptRunState2DF));
    memcpy(recCodeScratchObject1F2D18.rgiScriptRunState2F7, pvCode->rgiScriptRunState2F7, sizeof(recCodeScratchObject1F2D18.rgiScriptRunState2F7));

    recCodeScratchObject1F2D18.wCharacterAnimationHandle = -1;
    recCodeScratchObject1F2D18.wUnknown255 = recCodeScratchObject1F2D18.wCharacterAnimationHandle;
    recCodeScratchObject1F2D18.wCharacterAnimationFrame = -1;
    recCodeScratchObject1F2D18.wUnknown253 = recCodeScratchObject1F2D18.wCharacterAnimationFrame;
    recCodeScratchObject1F2D18.iAnimationGroup = 0;
    recCodeScratchObject1F2D18.iAiVariable1 = -1;
    recCodeScratchObject1F2D18.iNodeIndex = -1;
    recCodeScratchObject1F2D18.iDestinationNodeIndex = -1;

    return &recCodeScratchObject1F2D18;
}

// Address: 0x00083FD3
// Address: 0x00083FD3
void CloseCodeRecord(ObjectRecord *pvObject, CodeRecord *pvCode)
{
    LOG_INCOMPLETE_FUNCTION()

    pvRunningCodeRecord1A5A1E = NULL;

    if (pvCode == NULL)
    {
        return;
    }

    if (pvObject->pvFlat != NULL)
    {
        FreeMemory(pvObject->pvFlat);
    }

    if (pvObject->pvCombat != NULL)
    {
        FreeCombatBlocks(pvObject);
        FreeMemory(pvObject->pvCombat);
    }

    if (pvCode->bGateByte == 0)
    {
        if (pvObject->pvLight != NULL)
        {
            FreeMemory(pvObject->pvLight);
        }

        pvCode->pvLightBlock = NULL;
    }
    else
    {
        pvCode->pvLightBlock = (char *) pvObject->pvLight;
    }

    pvCode->recPosition.iX = pvObject->recPosition.iX;
    pvCode->recPosition.iY = pvObject->recPosition.iY;
    pvCode->recPosition.iZ = pvObject->recPosition.iZ;
    pvCode->pvScriptHookBlock = (char *) pvObject->pvAiHookBlock;
    pvCode->pvScriptDataEnd = (char *) pvObject->pbScriptDataEnd;
    pvCode->pvScriptDataStart = (char *) pvObject->pbScriptDataStart;
    pvCode->pvScriptReturnPosition = (char *) pvObject->pvScriptReturnPosition;
    pvCode->bUnknown33 = pvObject->bUnknown270;
    pvCode->bUnknown34 = pvObject->bUnknown271;
    pvCode->bMessageReadIndex = pvObject->bMessageReadIndex;
    pvCode->bBroadcastReadIndex = pvObject->bBroadcastReadIndex;

    memcpy(pvCode->pvStringBlock, pvObject->pbStringBlock, sizeof(pvCode->pvStringBlock));
    memcpy(pvCode->rgiScriptRunHandle297, pvObject->rgiScriptRunHandle297, sizeof(pvObject->rgiScriptRunHandle297));
    memcpy(pvCode->rgiScriptRunState2C7, pvObject->rgiScriptRunState2C7, sizeof(pvObject->rgiScriptRunState2C7));
    memcpy(pvCode->rgiScriptRunState2DF, pvObject->rgiScriptRunState2DF, sizeof(pvObject->rgiScriptRunState2DF));
    memcpy(pvCode->rgiScriptRunState2F7, pvObject->rgiScriptRunState2F7, sizeof(pvObject->rgiScriptRunState2F7));
    memcpy(pvCode->rgbScriptRunFrames2AF, pvObject->rgbScriptRunFrames2AF, sizeof(pvObject->rgbScriptRunFrames2AF));
    memcpy(pvCode->rgwScriptRunCounter2BB, pvObject->rgwScriptRunCounter2BB, sizeof(pvObject->rgwScriptRunCounter2BB));
}
// Address: 0x00083BFA
struct CodeRecord *RunCodeChainRecords83BFA()
{
    LOG_INCOMPLETE_FUNCTION()

    struct CodeRecord *pvCode = recMapSystemState1A37AE.pvCodeChainHead;
    ObjectRecord *pvObject;

    perhaps_bCodeObjectSoundStampFlag1A5A22 = TRUE;

    for (; pvCode != NULL; pvCode = pvCode->pLast)
    {
        pvObject = OpenCodeRecord(pvCode);

        if (recSystemTaskAnimation1F29BC.iTaskSystem == 1)
        {
            if (HasFreeScriptStringBlock(pvObject) == 0 && pvObject->pvAiHookBlock != NULL)
            {
                RunScriptFunction(pvObject, (unsigned char *)pvObject->pvAiHookBlock);
            }

            RunObjectScript(pvObject);
        }
        else if (pvObject->pvAiHookBlock != NULL)
        {
            RunScriptFunction(pvObject, (unsigned char *)pvObject->pvAiHookBlock);
        }

        if (bFxLightFlag1A5B7C == 0)
        {
            UpdateLightAnimation(pvObject);
        }

        CloseCodeRecord(pvObject, pvCode);
    }

    perhaps_bCodeObjectSoundStampFlag1A5A22 = FALSE;

    return pvCode;
}

