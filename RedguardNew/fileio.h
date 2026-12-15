#ifndef FILEIO_H
#define FILEIO_H

#include "disk.h"

#ifdef __cplusplus
extern "C" {
#endif


// Address: 0x000D7CB4
FILE *fopenRedguard(char *strFileName, char *strMode);

// Address: 0x000D7E08
void CloseFile(FILE *file);

// Address: 0x000D6468
int FileSize(FILE *file);

// Address: 0x000D6234
int ReadFileInt(FILE *file);

// Address: 0x000D620C
int16_t ReadFileShort(FILE *file);

// Address: 0x000D62A4
int WriteFileInt(int iValue, FILE *file);

// Address: 0x000D5F2C
unsigned int ReadBigEndianInt(FILE *file);

// Address: 0x000D5F54
int WriteChunkSize(int iSize, FILE *file);

// Address: 0x000D62EC
char *ReadBlock(char *buffer, size_t size, FILE *file);

// Address: 0x000D63B0
char *WriteBlock(char *buffer, size_t size, FILE *file);

// Address: 0x000D6BF4
int FileExists(char *strFileName);

#define FILE_SEARCH_BUFFER_SIZE 0x2000

#define FILE_BLOCK_SEARCH_SIZE 0xFFFF

// Address: 0x000D670C
int FindStringInFile(char *strFileName, char *strText, size_t iLength);

// Address: 0x000D71CC
int MatchByteSequenceInBuffer(char *pvBuffer, int iBufferCount, char *pvSequence, int iSequenceCount);

// Address: 0x000D70E8
int FindStringInFileBlocks(char *strFileName, char *strName, int iLength);

// Address: 0x000D5FC8
void ReadChunkName(char *strName, FILE *file);

// Address: 0x000D6024
int FindChunkSize(char *strChunkName, FILE *file);

// Address: 0x000D6120
size_t ReadChunk(char *strChunkName, char *buffer, FILE *file);

// Address: 0x000D5B34
char *ChangeFileExtension(char *strPath, char *strExtension);

// Address: 0x000D5CC8
char *GetUppercaseFileName(char *strPath);

// Address: 0x000D5C54
char *GetUppercaseFileNameAndExtension(char *strPath);

// Address: 0x000D5D6C
char *GetUppercaseFileExtension(char *strFileName);

int GetOpenFileCount(void);

void SetOpenFileCount(int iCount);

// Address: 0x000D5AB0
int MatchWildcardString(char *strName, char *strPattern);

// Address: 0x000D59F8
int MatchFileSpec(char *strFileSpec, char *strPath);

// Address: 0x000D5D08
char *GetPathDirectory(char *strPath);

// Address: 0x000D5DE4
char *MakeNumberedFileName(char *strPath, int16_t iNumber);

// Address: 0x000D6A8C
int MakePathDirectories(char *strPath);

#define COPY_STREAM_BUFFER_SIZE 0xFFFF

// Address: 0x000D6B84
void CopyStreamBytes(FILE *fileSource, int iSize, FILE *fileTarget);

// Address: 0x000D6E50
int SetFileTimeAndAttributes(tArchiveEntryData *pEntryData);

// Address: 0x000D6EC0
void FreeArchiveEntryData(tArchiveEntryData *pEntryData);

// Address: 0x000D5108
FILE *StartFileSearch(char *strSearchSpec);

// Address: 0x000D56F8
char *NextFileName(void);

// Address: 0x000D540C
char *NextArchiveName(void);

// Address: 0x000D54D8
int ReadArchiveName(char *strName, int iMaxCount, FILE *pFile);

// Address: 0x000D5530
FILE *RestartFileSearch(void);

// Address: 0x000D55BC
int PushSearchDirectory(char *strDirectory);

// Address: 0x000D56B8
void ClearSearchChain(void);

// Address: 0x000D599C
int MatchNameAndExtension(char *strName, char *strPattern);

extern char bSearchSubdirectories;  // Address: 0x001A7778
extern char bSearchDirectories;  // Address: 0x001A7779
extern char bSearchFullPath;  // Address: 0x001A777A
extern int bLastMatchIsDirectory;  // Address: 0x001A779C

extern char *pvSearchNamePattern;  // Address: 0x001A7780
extern char *pvSearchDirectoryPattern;  // Address: 0x001A7784
extern char *pvSearchDirectory;  // Address: 0x001A7788
extern char *pvSearchScratch;  // Address: 0x001A77B0

extern char *pvMakePathBuffer;  // Address: 0x001A77B4
extern char *pvMakePathSource;  // Address: 0x001A77B8

// Address: 0x0004F92F
int FileCopy(const char *strSource, const char *strTarget);

// Address: 0x000D7078
int ComputeFileChecksum(char *strFileName);

#ifdef __cplusplus
}
#endif

#endif
