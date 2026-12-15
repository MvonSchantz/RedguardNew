#ifndef INI_H
#define INI_H

#ifdef __cplusplus
extern "C" {
#endif


// Address: 0x001A32AA
extern int iniReadCount;

// Address: 0x001A329E
extern char *strs_OneZeroEmpty[3];

// Address: 0x001A329E
extern char **strs_TrueYesOn;

// Address: 0x001A32A2
extern char **strs_FalseNoOff;

// Address: 0x0002BD78
char *ReadIniFileString(char *strIniFile, char *strSection, char *strKey);

// Address: 0x0002BE97
int ReadIniFileInt(char *strIniFile, char *strSection, char *strKey);

// Address: 0x0002BCC8
char *ReadIniFileIndexedString(char *strIniFile, char *strSection, char *strKey, int iIndex);

// Address: 0x0002BD20
int ReadIniFileIndexedInt(char *strIniFile, char *strSection, char *strKey, int iIndex);

// Address: 0x0002C236
int CountIniFileIndexedKeys(char *strIniFile, char *strSection);

// Address: 0x0002C300
int ReadIniFileIndexedValueList(char *strIniFile, char *strSection, char *strKey, int iIndex, int *piValues);

// Address: 0x0002C38E
int ReadIniFileValueList(char *strIniFile, char *strSection, char *strKey, int *piValues);

// Address: 0x0002C417
int WriteIniFileValue(char *strIniFile, char *strSection, char *strKey, char *strValue);

// Address: 0x0002C776
void SkipToLineBreak();

// Address: 0x0002C7F5
void SkipToEqualSign();

// Address: 0x0002C041
char *CanonicalizeTrueFalseString(char *strValue);

// Address: 0x0002C10C
int ParseTrueFalseValue(char *strValue);

// Address: 0x0002C1F0
int GuardAndParseTrueFalseValue(char *strValue);

#ifdef __cplusplus
}
#endif

#endif
