#ifndef IDEBUG_H
#define IDEBUG_H

#ifdef __cplusplus
extern "C" {
#endif


// Address: 0x001A6F81
typedef struct DebugConsoleState1A6F81
{
    int bOutput;  // 0x00
    int iBusy;  // 0x04
    int iBreak;  // 0x08
    int iWaiting;  // 0x0C
} DebugConsoleState1A6F81;

extern DebugConsoleState1A6F81 perhaps_recDebugConsoleState1A6F81;

// Address: 0x000BE8F6
int DebugConsolePrint(const char *strFormat, ...);

// Address: 0x000F7AF8
int incomplete_WriteConsoleLine(int iCommand, char *strLine, int iClient, int iWidth);

// Address: 0x000F7E14
int incomplete_PollConsole(int iSendPending);

// Address: 0x000BE79C
int incomplete_OpenIpxGateway(int iFlags, int iRefresh);

// Address: 0x000BE847
void CloseIpxGateway(void);

// Address: 0x000F7600
void incomplete_IPXCloseGateway(void);



#ifdef __cplusplus
}
#endif

#endif
