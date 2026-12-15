
#include "redguard.h"
#include "console.h"
#include "andyvid.h"

#include "ConsoleEmulation.h"

#include <conio.h>

#define CONSOLE_TEXT_ATTRIBUTE 0x0F

// Address: 0x001A6181
int bConsoleTakeoverRequest1A6181;

// Address: 0x001A6185
int iConsoleTextScreenRequest1A6185;

// Address: 0x001A617D
char *strConsoleVersion = "2.0";

// Address: 0x002026C4
int iConsoleWidth;

// Address: 0x002026B8
int iConsoleHeight;

// Address: 0x001A7012
int iConsoleTextModeFlag1A7012;

// Address: 0x000C1005
void SetConsoleTextMode(void)
{
    LOG_INCOMPLETE_FUNCTION()

    iConsoleWidth = 80;
    iConsoleHeight = 25;
    iConsoleTextModeFlag1A7012 = 1;

    Console_SetSize(iConsoleWidth, iConsoleHeight);
}

// Address: 0x000C1DF0
int ResetConsole(void)
{
    LOG_INCOMPLETE_FUNCTION()

    SetConsoleTextMode();

    return 0;
}

// Address: 0x000C0F2D
char ClearConsole(char iColor)
{
    LOG_INCOMPLETE_FUNCTION()

    SetConsoleTextMode();

    Console_Clear((uint8_t)iColor);

    return iColor;
}

// Address: 0x000C0E8D
int SetConsoleTextCursorPosition(char iRow, char iColumn)
{
    LOG_INCOMPLETE_FUNCTION()

    Console_SetCursorPosition(iColumn, iRow);

    return 0;
}

// Address: 0x000C0EDB
void GetConsoleTextCursorPosition(char *pcColumn, char *pcRow)
{
    LOG_INCOMPLETE_FUNCTION()

    int iColumn;
    int iRow;

    Console_GetCursorPosition(&iColumn, &iRow);
    *pcColumn = (char)iColumn;
    *pcRow = (char)iRow;
}

// Address: 0x000C0D43
char *ConsolePrintf(char *strFormat, ...)
{
    LOG_INCOMPLETE_FUNCTION()

    va_list arguments;
    char *strMessage = strFormattedBuffer[0];
    char iColumn;
    char iRow;

    va_start(arguments, strFormat);
    vsprintf(strMessage, strFormat, arguments);
    va_end(arguments);

    SetConsoleTextMode();

    GetConsoleTextCursorPosition(&iColumn, &iRow);

    for (;;)
    {
        while (*strMessage != 0)
        {
            if (*strMessage == '\n')
            {
                iRow++;
                iColumn = 0;

                if (iRow >= iConsoleHeight - 1)
                {
                    strMessage++;

                    break;
                }
            }
            else if (++iColumn >= iConsoleWidth)
            {
                iRow++;
                iColumn = 0;
            }

            if (iRow >= iConsoleHeight - 1)
            {
                break;
            }

            Console_SetCell(iColumn, iRow, *strMessage, CONSOLE_TEXT_ATTRIBUTE);
            strMessage++;
        }

        fflush(stdout);

        if (*strMessage == 0)
        {
            return strMessage;
        }

        SetConsoleTextCursorPosition((char)(iConsoleWidth - 10), (char)(iConsoleHeight - 1));
        Console_SetAttribute(CONSOLE_TEXT_ATTRIBUTE);
        Console_WriteText("<More...>");
        fflush(stdout);
        getch();
        ClearConsole(7);
        SetConsoleTextCursorPosition(0, 0);
        iColumn = 0;
        iRow = 0;
    }
}

// Address: 0x000C0F81
void ScrollConsole(void)
{
    LOG_INCOMPLETE_FUNCTION()

    int iRow;
    int iColumn;

    SetConsoleTextMode();

    for (iRow = 0; iRow < iConsoleHeight - 1; iRow++)
    {
        for (iColumn = 0; iColumn < iConsoleWidth; iColumn++)
        {
            char chCharacter;
            uint8_t byAttribute;

            Console_GetCell(iColumn, iRow + 1, &chCharacter, &byAttribute);
            Console_SetCell(iColumn, iRow, chCharacter, byAttribute);
        }
    }

    Console_Fill(' ', 0, iConsoleWidth, 0, iConsoleHeight - 1);
}
