#ifndef SESSION_H
#define SESSION_H

#ifdef __cplusplus
extern "C" {
#endif


// Address: 0x000678CE
int OpenGame(void);

// Address: 0x00067A6B
int CloseGame(void);

// Address: 0x00067B7D
void OpenSession();

// Address: 0x00067E52
void CloseSession(void);

// Address: 0x001A4DE6
extern int bGameOpen1A4DE6;

// Address: 0x001A4DEA
extern int bSessionOpen1A4DEA;


#ifdef __cplusplus
}
#endif

#endif
