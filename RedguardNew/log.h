#ifndef LOG_H
#define LOG_H

#ifdef __cplusplus
extern "C" {
#endif


#define LOG_MODE_STACK_SIZE 32

// Address: 0x001A48BA
extern int iDebugEnableLogs;

// Address: 0x0006027B
int Log(char *strFileName, char *strFormat, ...);

// Address: 0x0006021C
int WriteLogHeader(char *strFileName);

// Address: 0x000604C5
int IsWordCharacter(unsigned char ch);

// Address: 0x00060B85
int ErrorLog(char *strFormat, ...);

// Address: 0x00060C77
int LogTestMapMessage(char *strFormat, ...);

// Address: 0x000605AD
int PushLogMode(int iMode);

// Address: 0x000605F2
int PopLogMode(void);

// Address: 0x001A48BE
extern int iLogModeStackCount;

#define EXIT_TEXT_WIDTH 80

// Address: 0x000601D2
int ExitTextWidth(char *strText);

// Address: 0x000600DF
char *PrintExitText(void);

// Address: 0x000608E8
int LogObject(struct ObjectRecord *pvObject, char *strFileName);

#ifdef __cplusplus
}
#endif

#endif
