#ifndef CHEATS_H
#define CHEATS_H

#ifdef __cplusplus
extern "C" {
#endif


// Address: 0x00081C37
char *LoadCheats(void);

// Address: 0x00081D56
int CloseCheats(void);

// Address: 0x0008AFB3
int RunCheatCommand(char *strCommand);

// Address: 0x00081DF2
void SaveCheats(void);

// Address: 0x00081FBB
void ShowCheats(void);

// Address: 0x00081E7F
int ReadCheatCharacter(void);

// Address: 0x00081F1D
void MatchCheatWord(void);

// Address: 0x0008ADCA
void RunRtxCheatCommand(void);


// Address: 0x001F29B8
extern int dwCheatMoonraker1F29B8;

// Address: 0x001F29C4
extern int dwCheatMagiccarpet1F29C4;

// Address: 0x001F29CC
extern int dwCheatDrevil1F29CC;

// Address: 0x001F29D0
extern int dwCheatDrno1F29D0;

// Address: 0x001F29D4
extern int dwCheatGoldfinger1F29D4;

// Address: 0x001F29E0
extern int dwCheatYeahbaby1F29E0;

#ifdef __cplusplus
}
#endif

#endif
