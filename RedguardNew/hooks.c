
#include "redguard.h"
#include "hooks.h"

#include "debug.h"
#include "object.h"
#include "task.h"

// Address: 0x00081AD2
// Address: 0x00081AD2
intptr_t headerhook(ObjectRecord *pvObject)
{
    LOG_INCOMPLETE_FUNCTION()

    char *strScriptName = NULL;

    if (pvObject->pvScript != NULL)
    {
        strScriptName = GetScriptName(pvObject->pvScript);
    }

    DebugPrint5E89E("\nHeader Hook:");

    if (pvObject->pvNameBlock != NULL)
    {
        if (strScriptName != NULL)
        {
            DebugPrint5E89E("Object \"%s\"(id %d) at %p using \"%s\"", pvObject->pvNameBlock, pvObject->iId,
                             pvObject, strScriptName);
        }
        else
        {
            DebugPrint5E89E("Object \"%s\"(id %d) at %p no script attached", pvObject->pvNameBlock, pvObject->iId,
                            pvObject);
        }
    }
    else if (strScriptName != NULL)
    {
        DebugPrint5E89E("Unnamed object (id %d) at %p using \"%s\"", pvObject->iId, pvObject, strScriptName);
    }
    else
    {
        DebugPrint5E89E("Unnamed object (id %d) at %p no script attached", pvObject->iId, pvObject);
    }

    DebugPrint5E89E("Node %d, dnode %d, ai_type %d, ai_mode %d, ai_delay %d, ai_length %d, ai_var1 %d, ai_var2 %d",
                    pvObject->iNodeIndex, pvObject->iDestinationNodeIndex, pvObject->bAiType, pvObject->bAiMode,
                    pvObject->bAiDelay, pvObject->iAiLength, pvObject->iAiVariable1, pvObject->iAiVariable2);

    return 1;
}
