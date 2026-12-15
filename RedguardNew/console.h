#ifndef CONSOLE_H
#define CONSOLE_H

#ifdef __cplusplus
extern "C" {
#endif


extern int bConsoleTakeoverRequest1A6181;
extern int iConsoleTextScreenRequest1A6185;

// Address: 0x001A617D
extern char *strConsoleVersion;

extern int iConsoleWidth;
extern int iConsoleHeight;

// Address: 0x001A7012
extern int iConsoleTextModeFlag1A7012;

// Address: 0x000C1005
void SetConsoleTextMode(void);

// Address: 0x000C1DF0
int ResetConsole(void);

// Address: 0x000C0F2D
char ClearConsole(char iColor);

// Address: 0x000C0E8D
int SetConsoleTextCursorPosition(char iRow, char iColumn);

// Address: 0x000C0EDB
void GetConsoleTextCursorPosition(char *pcColumn, char *pcRow);

// Address: 0x000C0D43
char *ConsolePrintf(char *strFormat, ...);

// Address: 0x000C0F81
void ScrollConsole(void);

#ifdef __cplusplus
}
#endif

#endif
