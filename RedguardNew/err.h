#ifndef ERR_H
#define ERR_H

#ifdef __cplusplus
extern "C" {
#endif


#define TEXT_SCREEN_WIDTH 80
#define TEXT_SCREEN_HEIGHT 25
#define TEXT_SCREEN_LINE_SIZE (TEXT_SCREEN_WIDTH * 2)
#define TEXT_SCREEN_SIZE (TEXT_SCREEN_WIDTH * TEXT_SCREEN_HEIGHT * 2)

// Address: 0x00098673
void InitializeErrorSystem(int iFlags);

// Address: 0x0009872A
int CloseErrorSystem(void);

// Address: 0x0009876F
int IsErrorSystemActive(void);

// Address: 0x00098791
void ReportAssertionError(char *strMessage);

// Address: 0x0009889A
void ReportSignalMessage(char *strFormat, ...);

// Address: 0x000988D8
void HandleSignal(int iSignal);

// Address: 0x00098A36
char *GetExitText(void);

// Address: 0x000984AD
void ClearTextScreen(void);

// Address: 0x001A61C2
extern int iErrorSystemFlags;

// Address: 0x001A61B2
typedef struct TextCursor1A61B2
{
    int iRow;  // 0x00
    int iColumn;  // 0x04
} TextCursor1A61B2;

extern TextCursor1A61B2 recTextCursor1A61B2;

// Address: 0x001A61C6
extern int bErrorSystemActive;

// Address: 0x001A61CA
extern FILE *errorOutputFile;

// Address: 0x000984FA
int PrintTextAtPosition(int iColumn, int iRow, char *pszFormat, ...);

// Address: 0x00098331
void WriteTextCharacter(unsigned char bCharacter);

#ifdef __cplusplus
}
#endif

#endif
