
#include "redguard.h"
#include "script.h"
#include "flags.h"
#include "memory.h"
#include "object.h"
#include "obtask.h"
#include "rtx.h"
#include "task.h"

#include <string.h>

#include "mprintf.h"

#define SCRIPT_OPERAND_SIZE 5

// Address: 0x00179F80
static char rgstrScriptLabelName[SCRIPT_LABEL_NAME_BUFFER_SIZE] = { 0 };

// Address: 0x001A32C1
ScriptLabelRecord *pvScriptLabelList1A32C1 = NULL;

// Address: 0x001A32C5
char *strScriptReportBuffer1A32C5 = NULL;

// Address: 0x001A32C9
ObjectRecord *pvScriptDisassembleObject1A32C9 = NULL;

// Address: 0x001A32CD
int iScriptPipeDepth1A32CD = 0;

// Address: 0x001A32D1
char *strScriptLabelBuffer1A32D1 = rgstrScriptLabelName;

// Address: 0x001A32D5
int iScriptLabelCount1A32D5 = 0;

// Address: 0x001A32D9
int bScriptDisassembleDone1A32D9 = FALSE;

static char *PrintScriptFlagReference(char *pScript);
static char *PrintScriptLocalReference(char *pScript);
static char *PrintScriptObjectVariableReference(char *pScript);
static char *PrintScriptFlagAssignment(char *pScript);
static char *PrintScriptLocalAssignment(char *pScript);
static char *PrintScriptObjectVariableAssignment(char *pScript);
static char *PrintScriptOperatorChain(char *pScript);
static char *PrintScriptPipeChain(char *pScript);
static char *PrintScriptIfCondition(char *pScript);
static char *PrintScriptComparison(char *pScript);
static char *PrintScriptExpressionTerm(char *pScript);
static char *PrintScriptFunctionCall(char *pScript);
static char *PrintScriptOperand(char *pScript);
static char *FormatScriptLabelName(char *pScript);
static ScriptLabelRecord *FindScriptLabelRecord(char *pScript);
static int AreAllScriptLabelsDefined();

// Address: 0x0002D353
char *DisassembleScriptStatements(ObjectRecord *pvObject, char *pScript)
{
    LOG_INCOMPLETE_FUNCTION()

    ScriptLabelRecord *pvLabelRecord;
    ScriptLabelRecord *pvNextLabelRecord;

    pvLabelRecord = pvScriptLabelList1A32C1;
    while (pvLabelRecord != NULL)
    {
        pvNextLabelRecord = pvLabelRecord->pNext;
        FreeMemory(pvLabelRecord);
        pvLabelRecord = pvNextLabelRecord;
    }
    pvScriptLabelList1A32C1 = NULL;

    if (strScriptReportBuffer1A32C5 == NULL)
    {
        strScriptReportBuffer1A32C5 = AllocateMemory(SCRIPT_REPORT_BUFFER_SIZE);
    }
    memset(strScriptReportBuffer1A32C5, 0, SCRIPT_REPORT_BUFFER_SIZE);

    pvScriptDisassembleObject1A32C9 = pvObject;
    iScriptPipeDepth1A32CD = 0;
    memset(strScriptLabelBuffer1A32D1, 0, SCRIPT_LABEL_NAME_BUFFER_SIZE);
    iScriptLabelCount1A32D5 = 0;
    bScriptDisassembleDone1A32D9 = FALSE;

    while (bScriptDisassembleDone1A32D9 == FALSE)
    {
        pScript = DisassembleScriptStatement(pScript);
        strcat(strScriptReportBuffer1A32C5, "\n");
    }

    return strScriptReportBuffer1A32C5;
}

// Address: 0x0002D42E
char *DisassembleScriptStatement(char *pScript)
{
    LOG_INCOMPLETE_FUNCTION()

    ScriptLabelRecord *pvLabelRecord;
    unsigned char bStatement;

    pvLabelRecord = FindScriptLabelRecord(pScript);
    if (pvLabelRecord != NULL)
    {
        pvLabelRecord->bDefined = TRUE;
        strcat(strScriptReportBuffer1A32C5, FormatScriptLabelName(pScript));
        strcat(strScriptReportBuffer1A32C5, "\n");
    }

    bStatement = *(unsigned char *)pScript;
    switch (bStatement)
    {
        case 0:
        case 1:
        case 2:
            pScript = PrintScriptFunctionCall(pScript);
            break;

        case 3:
            pScript = PrintScriptIfCondition(pScript);
            break;

        case 4:
            strcat(strScriptReportBuffer1A32C5, FormattedString("goto %s", FormatScriptLabelName((char *)pvScriptDisassembleObject1A32C9->pvScript + *(int *)(pScript + 1))));
            pScript += SCRIPT_OPERAND_SIZE;
            bScriptDisassembleDone1A32D9 = AreAllScriptLabelsDefined();
            break;

        case 5:
            if (*(int *)(pScript + 1) == 0)
            {
                strcat(strScriptReportBuffer1A32C5, "end");
            }
            else
            {
                strcat(strScriptReportBuffer1A32C5, FormattedString("end %s", FormatScriptLabelName((char *)pvScriptDisassembleObject1A32C9->pvScript + *(int *)(pScript + 1))));
            }
            pScript += SCRIPT_OPERAND_SIZE;
            bScriptDisassembleDone1A32D9 = AreAllScriptLabelsDefined();
            break;

        case 6:
            pScript = PrintScriptFlagAssignment(pScript);
            break;

        case 8:
            pScript = PrintScriptPipeChain(pScript);
            break;

        case 9:
            strcat(strScriptReportBuffer1A32C5, "endpipe");
            iScriptPipeDepth1A32CD--;
            pScript++;
            break;

        case 10:
            pScript = PrintScriptLocalAssignment(pScript);
            break;

        case 11:
            pScript = PrintScriptFlagReference(pScript);
            strcat(strScriptReportBuffer1A32C5, "++");
            break;
        case 12:
            pScript = PrintScriptFlagReference(pScript);
            strcat(strScriptReportBuffer1A32C5, "--");
            break;

        case 13:
            pScript = PrintScriptLocalReference(pScript);
            strcat(strScriptReportBuffer1A32C5, "++");
            break;
        case 14:
            pScript = PrintScriptLocalReference(pScript);
            strcat(strScriptReportBuffer1A32C5, "--");
            break;

        case 15:
            pScript = PrintScriptObjectVariableReference(pScript);
            strcat(strScriptReportBuffer1A32C5, "++");
            break;
        case 16:
            pScript = PrintScriptObjectVariableReference(pScript);
            strcat(strScriptReportBuffer1A32C5, "--");
            break;

        case 17:
            strcat(strScriptReportBuffer1A32C5, FormattedString("gosub %s", FormatScriptLabelName((char *)pvScriptDisassembleObject1A32C9->pvScript + *(int *)(pScript + 1))));
            pScript += SCRIPT_OPERAND_SIZE;
            break;

        case 18:
            pScript++;
            strcat(strScriptReportBuffer1A32C5, "return");
            bScriptDisassembleDone1A32D9 = AreAllScriptLabelsDefined();
            break;

        case 19:
            pScript++;
            strcat(strScriptReportBuffer1A32C5, "endint");
            break;

        case 20:
            pScript = PrintScriptObjectVariableAssignment(pScript);
            break;

        case 21:
        case 22:
            pScript += SCRIPT_OPERAND_SIZE;
            break;

        case 23:
            pScript += 2;
            break;

        case 7:
        default:
            strcat(strScriptReportBuffer1A32C5, FormattedString("UNKNOWN COMMAND!(%d)", bStatement));
            pScript++;
            break;
    }

    return pScript;
}

// Address: 0x0002D7A8
static char *PrintScriptFlagReference(char *pScript)
{
    LOG_INCOMPLETE_FUNCTION()

    RtxDebugFlag *pvDebugFlag;
    int iFlagIndex;

    pvDebugFlag = pvRtxDebugFlagList1A5B64;
    pScript++;
    iFlagIndex = *(int *)pScript;
    pScript += 4;

    while (pvDebugFlag->iIndex != iFlagIndex)
    {
        if (pvDebugFlag->pNext == NULL)
        {
            strcat(strScriptReportBuffer1A32C5, FormattedString("UNKNOWN FLAG!(%d)", iFlagIndex));
            return pScript;
        }
        pvDebugFlag = pvDebugFlag->pNext;
    }

    strcat(strScriptReportBuffer1A32C5, FormattedString("%s[%d]", pvDebugFlag->strName, recFlagSystemState1A38E4.rgpiNames[pvDebugFlag->iIndex]));

    return pScript;
}

// Address: 0x0002D861
static char *PrintScriptLocalReference(char *pScript)
{
    LOG_INCOMPLETE_FUNCTION()

    int iLocalIndex;

    pScript++;
    iLocalIndex = *(int *)pScript;
    pScript += 4;

#if defined(PORTED)
    strcat(strScriptReportBuffer1A32C5, FormattedString("_l%d[%d]", iLocalIndex, ((intptr_t *)((char *)pvTaskScriptStack1A2107 + pvScriptDisassembleObject1A32C9->iScriptStackOffset))[iLocalIndex]));
#else
    strcat(strScriptReportBuffer1A32C5, FormattedString("_l%d[%d]", iLocalIndex, *(int *)((char *)pvTaskScriptStack1A2107 + (pvScriptDisassembleObject1A32C9->iScriptStackOffset << 2) + (iLocalIndex << 2))));
#endif

    return pScript;
}

// Address: 0x0002D8D4
static char *PrintScriptObjectVariableReference(char *pScript)
{
    LOG_INCOMPLETE_FUNCTION()

    pScript++;

    if (*pScript == 0)
    {
        strcat(strScriptReportBuffer1A32C5, "me.");
    }
    else if (*pScript == 2)
    {
        strcat(strScriptReportBuffer1A32C5, "camera.");
    }
    else if (*pScript == 1)
    {
        strcat(strScriptReportBuffer1A32C5, "player.");
    }
    else if (*pScript == 3)
    {
#if defined(PORTED)
        strcat(strScriptReportBuffer1A32C5, FormattedString("_l%d[%d].", *(unsigned char *)(pScript + 1), ((intptr_t *)((char *)pvTaskScriptStack1A2107 + pvScriptDisassembleObject1A32C9->iRecordStackOffset))[*(unsigned char *)(pScript + 1)]));
#else
        strcat(strScriptReportBuffer1A32C5, FormattedString("_l%d[%d].", *(unsigned char *)(pScript + 1), *(int *)((char *)pvTaskScriptStack1A2107 + (pvScriptDisassembleObject1A32C9->iRecordStackOffset << 2) + (*(unsigned char *)(pScript + 1) << 2))));
#endif
    }
    else if (*pScript == 4)
    {
#if defined(PORTED)
        strcat(strScriptReportBuffer1A32C5, FormattedString("\"%s\".", (char *)pvTaskRecordStack1A210F[pvScriptDisassembleObject1A32C9->iRecordStackOffset / (int)sizeof(void *) + *(unsigned char *)(pScript + 1)]));
#else
        strcat(strScriptReportBuffer1A32C5, FormattedString("\"%s\".", (char *)pvTaskRecordStack1A210F[pvScriptDisassembleObject1A32C9->iRecordStackOffset + *(unsigned char *)(pScript + 1)]));
#endif
    }

    strcat(strScriptReportBuffer1A32C5, FormattedString("%s", rgObjectVariableTable1A5015[*(unsigned char *)(pScript + 2)].strName));
    strcat(strScriptReportBuffer1A32C5, "[");
    strcat(strScriptReportBuffer1A32C5, FormatObjectVariableReport(pvScriptDisassembleObject1A32C9, *(unsigned char *)(pScript + 2)));
    strcat(strScriptReportBuffer1A32C5, "]");

    return pScript + 4;
}

// Address: 0x0002DA63
static char *PrintScriptFlagAssignment(char *pScript)
{
    LOG_INCOMPLETE_FUNCTION()

    pScript = PrintScriptFlagReference(pScript);
    strcat(strScriptReportBuffer1A32C5, " = ");

    return PrintScriptOperatorChain(pScript);
}

// Address: 0x0002DAA5
static char *PrintScriptLocalAssignment(char *pScript)
{
    LOG_INCOMPLETE_FUNCTION()

    pScript = PrintScriptLocalReference(pScript);
    strcat(strScriptReportBuffer1A32C5, " = ");

    return PrintScriptOperatorChain(pScript);
}

// Address: 0x0002DAE7
static char *PrintScriptObjectVariableAssignment(char *pScript)
{
    LOG_INCOMPLETE_FUNCTION()

    pScript = PrintScriptObjectVariableReference(pScript);
    strcat(strScriptReportBuffer1A32C5, " = ");

    return PrintScriptOperatorChain(pScript);
}

// Address: 0x0002DB29
static char *PrintScriptOperatorChain(char *pScript)
{
    LOG_INCOMPLETE_FUNCTION()

    char *pTerm;

    for (pTerm = PrintScriptExpressionTerm(pScript); *pTerm != 0; pTerm = PrintScriptExpressionTerm(pTerm + 1))
    {
        switch ((unsigned char)*pTerm)
        {
        case 1:
            strcat(strScriptReportBuffer1A32C5, " + ");
            break;
        case 2:
            strcat(strScriptReportBuffer1A32C5, " - ");
            break;
        case 4:
            strcat(strScriptReportBuffer1A32C5, " / ");
            break;
        case 3:
            strcat(strScriptReportBuffer1A32C5, " * ");
            break;
        case 5:
            strcat(strScriptReportBuffer1A32C5, " << ");
            break;
        case 6:
            strcat(strScriptReportBuffer1A32C5, " >> ");
            break;
        case 7:
            strcat(strScriptReportBuffer1A32C5, " & ");
            break;
        case 8:
            strcat(strScriptReportBuffer1A32C5, " | ");
            break;
        case 9:
            strcat(strScriptReportBuffer1A32C5, " ^ ");
            break;
        default:
            strcat(strScriptReportBuffer1A32C5, FormattedString(" BAD!(%d) ", (unsigned char)*pTerm));
            break;
        }
    }

    return pTerm + 1;
}

// Address: 0x0002DC97
static char *PrintScriptPipeChain(char *pScript)
{
    LOG_INCOMPLETE_FUNCTION()

    strcat(strScriptReportBuffer1A32C5, "pipe ");
    pScript++;

    switch (*(unsigned char *)pScript)
    {
        case 7:
        case 6:
        case 10:
        case 20:
            pScript = PrintScriptOperand(pScript);
            break;

        case 0:
        case 1:
        case 2:
            pScript = PrintScriptFunctionCall(pScript);
            break;

        default:
            strcat(strScriptReportBuffer1A32C5, FormattedString("BAD!(%d)", *(unsigned char *)pScript));
            pScript++;
            break;
    }

    iScriptPipeDepth1A32CD++;

    return pScript;
}

// Address: 0x0002DD5F
static char *PrintScriptIfCondition(char *pScript)
{
    LOG_INCOMPLETE_FUNCTION()

    int bJoinType;

    strcat(strScriptReportBuffer1A32C5, "if ");
    pScript++;

    while (TRUE)
    {
        pScript = PrintScriptComparison(pScript);
        bJoinType = *(unsigned char *)pScript;
        pScript++;
        if (bJoinType == 0)
        {
            pScript += 4;
            break;
        }

        if (bJoinType == 1)
        {
            strcat(strScriptReportBuffer1A32C5, " and ");
        }
        else if (bJoinType == 2)
        {
            strcat(strScriptReportBuffer1A32C5, " or ");
        }
        else
        {
            strcat(strScriptReportBuffer1A32C5, FormattedString("BAD!(%d)", bJoinType));
        }
    }

    iScriptPipeDepth1A32CD++;

    return pScript;
}

// Address: 0x0002DE10
static char *PrintScriptComparison(char *pScript)
{
    LOG_INCOMPLETE_FUNCTION()

    pScript = PrintScriptExpressionTerm(pScript);

    switch (*(unsigned char *)pScript)
    {
    case 0:
        strcat(strScriptReportBuffer1A32C5, " = ");
        break;
    case 1:
        strcat(strScriptReportBuffer1A32C5, " <> ");
        break;
    case 2:
        strcat(strScriptReportBuffer1A32C5, " < ");
        break;
    case 3:
        strcat(strScriptReportBuffer1A32C5, " > ");
        break;
    case 4:
        strcat(strScriptReportBuffer1A32C5, " <= ");
        break;
    case 5:
        strcat(strScriptReportBuffer1A32C5, " >= ");
        break;
    default:
        strcat(strScriptReportBuffer1A32C5, FormattedString("BAD!(%d)", *(unsigned char *)pScript));
        break;
    }

    return PrintScriptExpressionTerm(pScript + 1);
}

// Address: 0x0002DF0D
static char *PrintScriptExpressionTerm(char *pScript)
{
    LOG_INCOMPLETE_FUNCTION()

    unsigned char bType;

    bType = *(unsigned char *)pScript;
    if (bType == 2)
    {
        pScript = PrintScriptFunctionCall(pScript);
    }
    else if (bType == 6 || bType == 7 || bType == 10 || bType == 20)
    {
        pScript = PrintScriptOperand(pScript);
    }
    else
    {
        strcat(strScriptReportBuffer1A32C5, FormattedString("BAD!(%d)", bType));
        pScript++;
    }

    if (*(unsigned char *)pScript == 10)
    {
        strcat(strScriptReportBuffer1A32C5, "++");
    }
    else if (*(unsigned char *)pScript == 11)
    {
        strcat(strScriptReportBuffer1A32C5, "--");
    }

    pScript++;

    return pScript;
}

// Address: 0x0002DFDB
static char *PrintScriptFunctionCall(char *pScript)
{
    LOG_INCOMPLETE_FUNCTION()

    int iArgumentCount;
    char *pvOperandText;

    if (*(unsigned char *)pScript == 1)
    {
        strcat(strScriptReportBuffer1A32C5, "@");
    }
    pScript++;

    strcat(strScriptReportBuffer1A32C5, rgTaskFunctionName1A211F[*(int16_t *)pScript].strName);
    pScript += 2;

    iArgumentCount = *(unsigned char *)pScript;
    pScript++;

    if (iArgumentCount == 0)
    {
        strcat(strScriptReportBuffer1A32C5, "()");
    }
    else
    {
        strcat(strScriptReportBuffer1A32C5, "( ");
        while (--iArgumentCount != -1)
        {
            pvOperandText = PrintScriptOperand(pScript);
            strcat(strScriptReportBuffer1A32C5, pvOperandText);
            pScript += SCRIPT_OPERAND_SIZE;
            if (iArgumentCount > 1)
            {
                strcat(strScriptReportBuffer1A32C5, ", ");
            }
        }
        strcat(strScriptReportBuffer1A32C5, ")");
    }

    return pScript;
}

// Address: 0x0002E0B2
static char *PrintScriptOperand(char *pScript)
{
    LOG_INCOMPLETE_FUNCTION()

    RtxDebugFlag *pvDebugFlag;
    unsigned char bType;
    int iOperand;

    pvDebugFlag = pvRtxDebugFlagList1A5B64;
    bType = *(unsigned char *)pScript;
    pScript++;
    iOperand = *(int *)pScript;

    switch (bType)
    {
        case 6:
            while (pvDebugFlag->iIndex != iOperand)
            {
                if (pvDebugFlag->pNext == NULL)
                {
                    strcat(strScriptReportBuffer1A32C5, FormattedString("UNKNOWN FLAG!(%d)", iOperand));
                    break;
                }
                pvDebugFlag = pvDebugFlag->pNext;
            }
            strcat(strScriptReportBuffer1A32C5, FormattedString("%s[%d]", pvDebugFlag->strName, recFlagSystemState1A38E4.rgpiNames[pvDebugFlag->iIndex]));
            break;

        case 7:
            strcat(strScriptReportBuffer1A32C5, FormattedString("%d", iOperand));
            break;

        case 10:
#if defined(PORTED)
            strcat(strScriptReportBuffer1A32C5, FormattedString("_l%d[%d]", iOperand, ((intptr_t *)((char *)pvTaskScriptStack1A2107 + pvScriptDisassembleObject1A32C9->iScriptStackOffset))[iOperand]));
#else
            strcat(strScriptReportBuffer1A32C5, FormattedString("_l%d[%d]", iOperand, *(int *)((char *)pvTaskScriptStack1A2107 + (pvScriptDisassembleObject1A32C9->iScriptStackOffset << 2) + (iOperand << 2))));
#endif
            break;

        case 20:
            if (*pScript == 0)
            {
                strcat(strScriptReportBuffer1A32C5, "me.");
            }
            else if (*pScript == 2)
            {
                strcat(strScriptReportBuffer1A32C5, "camera.");
            }
            else if (*pScript == 1)
            {
                strcat(strScriptReportBuffer1A32C5, "player.");
            }
            else if (*pScript == 3)
            {
#if defined(PORTED)
                strcat(strScriptReportBuffer1A32C5, FormattedString("_l%d[%d].", *(unsigned char *)(pScript + 1), ((intptr_t *)((char *)pvTaskScriptStack1A2107 + pvScriptDisassembleObject1A32C9->iRecordStackOffset))[*(unsigned char *)(pScript + 1)]));
#else
                strcat(strScriptReportBuffer1A32C5, FormattedString("_l%d[%d].", *(unsigned char *)(pScript + 1), *(int *)((char *)pvTaskScriptStack1A2107 + (pvScriptDisassembleObject1A32C9->iRecordStackOffset << 2) + (*(unsigned char *)(pScript + 1) << 2))));
#endif
            }
            else if (*pScript == 4)
            {
#if defined(PORTED)
                strcat(strScriptReportBuffer1A32C5, FormattedString("\"%s\".", (char *)pvTaskRecordStack1A210F[pvScriptDisassembleObject1A32C9->iRecordStackOffset / (int)sizeof(void *) + *(unsigned char *)(pScript + 1)]));
#else
                strcat(strScriptReportBuffer1A32C5, FormattedString("\"%s\".", (char *)pvTaskRecordStack1A210F[pvScriptDisassembleObject1A32C9->iRecordStackOffset + *(unsigned char *)(pScript + 1)]));
#endif
            }

            strcat(strScriptReportBuffer1A32C5, FormattedString("%s", rgObjectVariableTable1A5015[*(unsigned char *)(pScript + 2)].strName));
            strcat(strScriptReportBuffer1A32C5, "[");
            strcat(strScriptReportBuffer1A32C5, FormatObjectVariableReport(pvScriptDisassembleObject1A32C9, *(unsigned char *)(pScript + 2)));
            strcat(strScriptReportBuffer1A32C5, "]");
            break;

        case 21:
#if defined(PORTED)
            strcat(strScriptReportBuffer1A32C5, FormattedString("_%d$[\"%s\"]", iOperand, (char *)pvTaskRecordStack1A210F[pvScriptDisassembleObject1A32C9->iRecordStackOffset / (int)sizeof(void *) + iOperand]));
#else
            strcat(strScriptReportBuffer1A32C5, FormattedString("_%d$[\"%s\"]", iOperand, (char *)pvTaskRecordStack1A210F[pvScriptDisassembleObject1A32C9->iRecordStackOffset + iOperand]));
#endif
            break;

        case 22:
            while (pvDebugFlag->iIndex != iOperand)
            {
                if (pvDebugFlag->pNext == NULL)
                {
                    strcat(strScriptReportBuffer1A32C5, FormattedString("{UNKNOWN FLAG!(%d)}", iOperand));
                    break;
                }
                pvDebugFlag = pvDebugFlag->pNext;
            }
            strcat(strScriptReportBuffer1A32C5, FormattedString("{%s}[%d]", pvDebugFlag->strName, recFlagSystemState1A38E4.rgpiNames[pvDebugFlag->iIndex]));
            break;

        default:
            strcat(strScriptReportBuffer1A32C5, FormattedString("BAD!(%d)[%d]", bType, iOperand));
            break;
    }

    return pScript + 4;
}

// Address: 0x0002E47D
static char *FormatScriptLabelName(char *pScript)
{
    LOG_INCOMPLETE_FUNCTION()

    ScriptLabelRecord *pvLabelRecord;

    pvLabelRecord = FindScriptLabelRecord(pScript);
    if (pvLabelRecord == NULL)
    {
        pvLabelRecord = AllocateMemory(sizeof(ScriptLabelRecord));
        pvLabelRecord->pNext = pvScriptLabelList1A32C1;
        pvScriptLabelList1A32C1 = pvLabelRecord;
        pvLabelRecord->pScript = pScript;
        pvLabelRecord->iLabelIndex = iScriptLabelCount1A32D5;
        iScriptLabelCount1A32D5++;
        pvLabelRecord->bDefined = FALSE;
        pvLabelRecord->iUnknown04 = pvLabelRecord->bDefined;
    }

    strcpy(strScriptLabelBuffer1A32D1, FormattedString("label%d:", pvLabelRecord->iLabelIndex));

    return strScriptLabelBuffer1A32D1;
}

// Address: 0x0002E524
static ScriptLabelRecord *FindScriptLabelRecord(char *pScript)
{
    LOG_INCOMPLETE_FUNCTION()

    ScriptLabelRecord *pvLabelRecord;

    pvLabelRecord = pvScriptLabelList1A32C1;
    while (pvLabelRecord != NULL)
    {
        if (pvLabelRecord->pScript == pScript)
        {
            return pvLabelRecord;
        }
        pvLabelRecord = pvLabelRecord->pNext;
    }

    return NULL;
}

// Address: 0x0002E573
static int AreAllScriptLabelsDefined()
{
    LOG_INCOMPLETE_FUNCTION()

    ScriptLabelRecord *pvLabelRecord;

    pvLabelRecord = pvScriptLabelList1A32C1;
    while (pvLabelRecord != NULL)
    {
        if (pvLabelRecord->bDefined == FALSE)
        {
            return FALSE;
        }
        pvLabelRecord = pvLabelRecord->pNext;
    }

    return TRUE;
}
