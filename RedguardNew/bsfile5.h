#ifndef BSFILE5_H
#define BSFILE5_H

#ifdef __cplusplus
extern "C" {
#endif


#define COMMAND_LINE_MAX_PARAMETERS 32

#define COMMAND_LINE_NAME_SIZE 132

#define COMMAND_LINE_CANONICAL_SIZE 0x400

#define COMMAND_LINE_VERSION_SIZE 8
#define COMMAND_LINE_BUILD_SIZE 9

#define VERSION_STAMP_SIZE 28

// Address: 0x000C7F20
int ParseCommandLine(int argc, char *argv[], char *strsSwitchTable[]);

// Address: 0x000C8264
char *CheckForCommandLineParameter(char *strSwitch);

// Address: 0x000C82B4
char *MatchCommandLineParameter(char *strSwitch, char *strTableEntry);

// Address: 0x000C83A0
char *CanonicalizeCommandLineString(char *strSource);

// Address: 0x000C8178
char *GetProgramPath(void);

// Address: 0x000C80F8
int SetProgramDirectory(void);

// Address: 0x000D6CA0
int SetWorkingDirectory(char *strPath);

// Address: 0x000C81F4
void ResetCommandLineParameters(void);

// Address: 0x000C9F94
char *SetVersionNumber(int iMajor, int iMinor);

// Address: 0x000CA03C
char *SetBuildNumber(int iMajor, int iMinor);

// Address: 0x000CA224
int CompareVersionNumbers(char *strVersionA, char *strVersionB);

// Address: 0x000C9E38
int ReadVersionStamp(char *strFileName);

// Address: 0x000C9B98
int WriteVersionStamp(char *strFileName);

// Address: 0x000C9D3C
int SetVersionStampValues(char *strFileName, int iStampValue1, int iStampValue2);

// Address: 0x000C9F08
int ReadVersionStampValues(char *strFileName);

// Address: 0x001A768C
extern int bCommandLineParsed;

// Address: 0x001A7690
extern char *strProgramName;

// Address: 0x001A76A0
extern char *strProgramPath;

// Address: 0x001A76A4
extern char *strProgramWorkingDirectory;

extern char *strCommandLineScratch1;
extern char *strCommandLineScratch2;

// Address: 0x001A769C
extern char *pbCanonicalizedString;

// Address: 0x00204FF8
extern char *strsCommandLineSwitches[COMMAND_LINE_MAX_PARAMETERS + 1];

// Address: 0x00205078
extern char *strsCommandLineArguments[COMMAND_LINE_MAX_PARAMETERS + 1];

// Address: 0x002050FC
typedef struct CommandLineCounts2050FC
{
    int iArgumentCount;  // 0x00
    int iSwitchCount;  // 0x04
} CommandLineCounts2050FC;

extern CommandLineCounts2050FC recCommandLineCounts2050FC;

extern int iVersionMajor;
extern int iVersionMinor;
extern int iBuildMajor;
extern int iBuildMinor;

extern int perhaps_iStampValue1A76E8;
extern int perhaps_iStampValue1A76EC;

// Address: 0x001A76D0
extern char *strVersion;

// Address: 0x001A76D4
extern char *strBuildNumber;

extern int iVideoMode1A3300;

// Address: 0x001A2CFF
extern int dwUnknown1A2CFF;


#ifdef __cplusplus
}
#endif

#endif
