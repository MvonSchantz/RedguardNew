#include "pch.h"

#include "rgport.h"

#include <string.h>

#if defined(_DEBUG)
void LogIncompleteFunction(char* functionName)
{
#define INCOMPLETE_PREFIX "incomplete_"

	if (strlen(functionName) > strlen(INCOMPLETE_PREFIX) && strncmp(functionName, INCOMPLETE_PREFIX, strlen(INCOMPLETE_PREFIX)) == 0)
	{
		printf("INCOMPLETE CALL: %s\n", functionName);
	}
}
#endif

