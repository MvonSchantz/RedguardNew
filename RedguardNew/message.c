
#include "redguard.h"
#include "message.h"

#include "memory.h"
#include "object.h"
#include "system.h"

#include <string.h>

// Address: 0x001A5AAA
MessageEntry **rgpvMessageStacks;

// Address: 0x001A5AAE
int iMessageStackDepth = MESSAGE_STACK_DEPTH;

// Address: 0x001F3038
unsigned char rgbMessageFlags1F3038[MESSAGE_STACK_COUNT] =
{
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF
};

// Address: 0x00085CCC
int OpenMessagingSystem(int iMessages)
{
    LOG_INCOMPLETE_FUNCTION()

    CloseMessagingSystem();

    if (iMessages > MESSAGE_STACK_COUNT - 1)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "message.c");
        SysExit(140);
    }

    rgpvMessageStacks = (MessageEntry **)AllocateMemory(sizeof(MessageEntry *) * MESSAGE_STACK_COUNT);
    iMessageStackDepth = iMessages;

    for (int i = 0; i < MESSAGE_STACK_COUNT; i++)
    {
        MessageEntry *pvStack = (MessageEntry *)AllocateMemory(MESSAGE_ENTRY_SIZE * iMessages);
        memset(pvStack, 0, MESSAGE_ENTRY_SIZE * iMessages);
        rgpvMessageStacks[i] = pvStack;
    }

    return MESSAGE_STACK_COUNT;
}

// Address: 0x00085D76
void CloseMessagingSystem(void)
{
    LOG_INCOMPLETE_FUNCTION()

    if (rgpvMessageStacks != NULL)
    {
        for (int i = 0; i < MESSAGE_STACK_COUNT; i++)
        {
            rgbMessageFlags1F3038[i] = 0;
            FreeMemory(rgpvMessageStacks[i]);
        }

        FreeMemory(rgpvMessageStacks);
    }

    rgpvMessageStacks = NULL;
    iMessageStackDepth = 0;
}

// Address: 0x00085DF5
intptr_t sendmessage(ObjectRecord *pvSender, ObjectRecord *pvTarget, int iMessageId)
{
    LOG_INCOMPLETE_FUNCTION()
    MessageEntry *pvEntry;
    int iStackIndex;

    if (rgpvMessageStacks == NULL)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "message.c");
        SysExit(139);
    }

    if (iMessageId == 0)
    {
        return 0;
    }

    iStackIndex = pvTarget->pvFamily->Flags.bFlag7D;

    pvEntry = &rgpvMessageStacks[iStackIndex][rgbMessageFlags1F3038[iStackIndex]];
    pvEntry->pvSender = pvSender;
    pvEntry->pvTarget = pvTarget;
    pvEntry->iMessageId = iMessageId;

    rgbMessageFlags1F3038[iStackIndex]++;
    if (rgbMessageFlags1F3038[iStackIndex] >= iMessageStackDepth)
    {
        rgbMessageFlags1F3038[iStackIndex] = 0;
    }

    pvEntry = &rgpvMessageStacks[iStackIndex][rgbMessageFlags1F3038[iStackIndex]];
    pvEntry->pvSender = NULL;
    pvEntry->pvTarget = pvTarget;
    pvEntry->iMessageId = 0;

    return 0;
}

// Address: 0x00085F16
intptr_t receivemessage(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    MessageEntry *pvEntry;
    int iStackIndex;

    if (rgpvMessageStacks == NULL)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "message.c");
        SysExit(139);
    }

    iStackIndex = pvObject->pvFamily->Flags.bFlag7D;

    for (;;)
    {
        if (pvObject->bMessageReadIndex == rgbMessageFlags1F3038[iStackIndex])
        {
            return 0;
        }

        pvEntry = &rgpvMessageStacks[iStackIndex][pvObject->bMessageReadIndex];
        if (pvEntry->pvTarget == NULL || pvEntry->pvTarget == pvObject)
        {
            break;
        }

        pvObject->bMessageReadIndex++;
        if (pvObject->bMessageReadIndex >= iMessageStackDepth)
        {
            pvObject->bMessageReadIndex = 0;
        }
    }

    return pvEntry->iMessageId;
}

// Address: 0x00086003
intptr_t deletemessage(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    if (ismessagewaiting(pvObject) != 0)
    {
        pvObject->bMessageReadIndex++;
        if (pvObject->bMessageReadIndex >= iMessageStackDepth)
        {
            pvObject->bMessageReadIndex = 0;
        }
    }

    return 0;
}

// Address: 0x00086065
intptr_t ismessagewaiting(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    int iStackIndex;

    if (rgpvMessageStacks == NULL)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "message.c");
        SysExit(139);
    }

    iStackIndex = pvObject->pvFamily->Flags.bFlag7D;

    return pvObject->bMessageReadIndex != rgbMessageFlags1F3038[iStackIndex];
}

// Address: 0x000860E3
ObjectRecord *getmessagesender(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    int iStackIndex;

    if (rgpvMessageStacks == NULL)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "message.c");
        SysExit(139);
    }

    if (ismessagewaiting(pvObject) == 0)
    {
        return NULL;
    }

    iStackIndex = pvObject->pvFamily->Flags.bFlag7D;
    if (pvObject->bMessageReadIndex == rgbMessageFlags1F3038[iStackIndex])
    {
        return NULL;
    }

    return rgpvMessageStacks[iStackIndex][pvObject->bMessageReadIndex].pvSender;
}

// Address: 0x0008619D
intptr_t getmessagesenderid(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    int iStackIndex;

    if (rgpvMessageStacks == NULL)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "message.c");
        SysExit(139);
    }

    if (ismessagewaiting(pvObject) == 0)
    {
        return 0;
    }

    iStackIndex = pvObject->pvFamily->Flags.bFlag7D;
    if (pvObject->bMessageReadIndex == rgbMessageFlags1F3038[iStackIndex])
    {
        return 0;
    }

    return rgpvMessageStacks[iStackIndex][pvObject->bMessageReadIndex].pvSender->iId;
}

// Address: 0x0008625E
intptr_t replysender(ObjectRecord *pvObject, int iMessageId)
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectRecord *pvSenderRecord;
    int iStackIndex;
    MessageEntry *pvEntry;

    if (rgpvMessageStacks == NULL)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "message.c");
        SysExit(139);
    }

    if (iMessageId == 0)
    {
        return 0;
    }

    if (ismessagewaiting(pvObject) == 0)
    {
        return 0;
    }

    pvSenderRecord = getmessagesender(pvObject);
    if (pvSenderRecord == NULL || pvSenderRecord == pvObject)
    {
        return 0;
    }

    iStackIndex = pvObject->pvFamily->Flags.bFlag7D;

    pvEntry = &rgpvMessageStacks[iStackIndex][rgbMessageFlags1F3038[iStackIndex]];
    pvEntry->pvSender = pvObject;
    pvEntry->pvTarget = pvSenderRecord;
    pvEntry->iMessageId = iMessageId;

    rgbMessageFlags1F3038[iStackIndex]++;
    if (rgbMessageFlags1F3038[iStackIndex] >= iMessageStackDepth)
    {
        rgbMessageFlags1F3038[iStackIndex] = 0;
    }

    pvEntry = &rgpvMessageStacks[iStackIndex][rgbMessageFlags1F3038[iStackIndex]];
    pvEntry->pvSender = NULL;
    pvEntry->pvTarget = NULL;
    pvEntry->iMessageId = 0;

    return 0;
}

// Address: 0x000863BC
intptr_t sendbroadcast(ObjectRecord *pvSender, int iMessageId)
{
    LOG_INCOMPLETE_FUNCTION()

    MessageEntry *pvEntry;

    if (rgpvMessageStacks == NULL)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "message.c");
        SysExit(139);
    }

    if (iMessageId == 0)
    {
        return 0;
    }

    pvEntry = &rgpvMessageStacks[0][rgbMessageFlags1F3038[0]];
    pvEntry->pvSender = pvSender;
    pvEntry->pvTarget = NULL;
    pvEntry->iMessageId = iMessageId;

    rgbMessageFlags1F3038[0]++;
    if (rgbMessageFlags1F3038[0] >= iMessageStackDepth)
    {
        rgbMessageFlags1F3038[0] = 0;
    }

    pvEntry = &rgpvMessageStacks[0][rgbMessageFlags1F3038[0]];
    pvEntry->pvSender = NULL;
    pvEntry->pvTarget = NULL;
    pvEntry->iMessageId = 0;

    return 0;
}

// Address: 0x000864A1
intptr_t receivebroadcast(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    MessageEntry *pvEntry;

    if (rgpvMessageStacks == NULL)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "message.c");
        SysExit(139);
    }

    for (;;)
    {
        if (pvObject->bBroadcastReadIndex == rgbMessageFlags1F3038[0])
        {
            return 0;
        }

        pvEntry = &rgpvMessageStacks[0][pvObject->bBroadcastReadIndex];
        if (pvEntry->pvTarget == NULL || pvEntry->pvTarget == pvObject)
        {
            break;
        }

        pvObject->bBroadcastReadIndex++;
        if (pvObject->bBroadcastReadIndex >= iMessageStackDepth)
        {
            pvObject->bBroadcastReadIndex = 0;
        }
    }

    return pvEntry->iMessageId;
}

// Address: 0x0008656F
intptr_t deletebroadcast(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    if (isbroadcastwaiting(pvObject) != 0)
    {
        pvObject->bBroadcastReadIndex++;
        if (pvObject->bBroadcastReadIndex >= iMessageStackDepth)
        {
            pvObject->bBroadcastReadIndex = 0;
        }
    }

    return 0;
}

// Address: 0x000865D1
intptr_t isbroadcastwaiting(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    if (rgpvMessageStacks == NULL)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "message.c");
        SysExit(139);
    }

    return pvObject->bBroadcastReadIndex != rgbMessageFlags1F3038[0];
}

// Address: 0x0008663B
ObjectRecord *getbroadcastsender(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    if (rgpvMessageStacks == NULL)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "message.c");
        SysExit(139);
    }

    if (isbroadcastwaiting(pvObject) == 0)
    {
        return NULL;
    }

    if (pvObject->bBroadcastReadIndex == rgbMessageFlags1F3038[0])
    {
        return NULL;
    }

    return rgpvMessageStacks[0][pvObject->bBroadcastReadIndex].pvSender;
}

// Address: 0x000866D9
intptr_t getbroadcastsenderid(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    if (rgpvMessageStacks == NULL)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "message.c");
        SysExit(139);
    }

    if (isbroadcastwaiting(pvObject) == 0)
    {
        return 0;
    }

    if (pvObject->bBroadcastReadIndex == rgbMessageFlags1F3038[0])
    {
        return 0;
    }

    return rgpvMessageStacks[0][pvObject->bBroadcastReadIndex].pvSender->iId;
}

// Address: 0x0008677D
intptr_t replybroadcastsender(ObjectRecord *pvObject, int iMessageId)
{
    LOG_INCOMPLETE_FUNCTION()

    ObjectRecord *pvSenderRecord;
    MessageEntry *pvEntry;

    if (rgpvMessageStacks == NULL)
    {
        dwSourceCodeLineNumber = __LINE__;
        strcpy(strSourceCodeFile, "message.c");
        SysExit(139);
    }

    if (iMessageId == 0)
    {
        return 0;
    }

    if (isbroadcastwaiting(pvObject) == 0)
    {
        return 0;
    }

    pvSenderRecord = getbroadcastsender(pvObject);
    if (pvSenderRecord == NULL || pvSenderRecord == pvObject)
    {
        return 0;
    }

    pvEntry = &rgpvMessageStacks[0][rgbMessageFlags1F3038[0]];
    pvEntry->pvSender = pvObject;
    pvEntry->pvTarget = pvSenderRecord;
    pvEntry->iMessageId = iMessageId;

    rgbMessageFlags1F3038[0]++;
    if (rgbMessageFlags1F3038[0] >= iMessageStackDepth)
    {
        rgbMessageFlags1F3038[0] = 0;
    }

    pvEntry = &rgpvMessageStacks[0][rgbMessageFlags1F3038[0]];
    pvEntry->pvSender = NULL;
    pvEntry->pvTarget = NULL;
    pvEntry->iMessageId = 0;

    return 0;
}
