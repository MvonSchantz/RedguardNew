#ifndef PARSE_H
#define PARSE_H

#ifdef __cplusplus
extern "C" {
#endif


// Address: 0x001A3908
extern char *strParsedFileName;

// Address: 0x001A390C
extern char *pbParsedData;

// Address: 0x001A3910
extern char *pbNormalizedString;

// Address: 0x001A3904
extern int iParseLineNumber;

// Address: 0x001A3900
extern int bParseInValue;

// Address: 0x001A38FC
extern int perhaps_ParseStrictMode;

// Address: 0x00043FFC
char *ParseOpenFile(char *strFileName);

// Address: 0x000442E6
void ParseCloseFile(void);

// Address: 0x00044333
char *ParseFindSection(char *strSection);

// Address: 0x0004444D
char *ParseFindNextSection(char *strPosition, char *strSection);

// Address: 0x00044556
char *ParseReadKey(char *strPosition);

// Address: 0x000446CE
char *ParseReadValue(char *strPosition);

// Address: 0x00044930
char *ParseNextLine(char *strPosition);

// Address: 0x00044A0F
char *ParseReadToken(char *strSource);

// Address: 0x00044D5C
int ParseIsSectionHeader(char *strPosition);

// Address: 0x00044A93
char *ParseNextListItem(char *strPosition);

// Address: 0x00044BA6
char *ParseNormalizeString(char *strSource);

#define PARSE_WRAP_BUFFER_SIZE 0x800

// Address: 0x001A6FDE
extern char *pbWrappedText;

// Address: 0x00044FC3
int ParseWordLength(char *strText);

// Address: 0x00044DDB
char *ParseWrapText(char *strText, int iWidth, int iIndent, int iRightIndent);

#ifdef __cplusplus
}
#endif

#endif

