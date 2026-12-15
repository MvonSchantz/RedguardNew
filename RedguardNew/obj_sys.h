#ifndef OBJ_SYS_H
#define OBJ_SYS_H

#ifdef __cplusplus
extern "C" {
#endif


// Address: 0x000EE38B
void CloseObjectManager(void);

// Address: 0x0011788A
void ResetObjectManagerHooks(void);

// Address: 0x00117B73
int ObjectManagerFileExists(const char *strFileName);

// Address: 0x00117ADE
int ObjectManagerFileSize(const char *strFileName);

// Address: 0x00117BE2
int ObjectManagerLoadFile(const char *strFileName, void *pvBuffer);

// Address: 0x000EE5A7
int SetObjectManagerRedirect(int iRedirectCode, void *pvFunction);

// Address: 0x000ECC77
int GetObjectManagerError(void);

// Address: 0x000ECBD5
int CheckObjectManagerOpen(void);

// Address: 0x000EE4FA
int FreeObjectBufferMemory(void);

// Address: 0x000EE708
char *GetObjectManagerVersionString(void);

// Address: 0x000EE8F3
int ObjmanCreateVirtual(int iParentHandle);

// Address: 0x000EEC27
void *AllocateBufferMemory(int iSize);

// Address: 0x000EECB2
unsigned short *GetTextureArray(int iUserHandle);

// Address: 0x000EEDE0
int SetTextureArray(int iUserHandle, unsigned short *pwTextures);

// Address: 0x000EE8A8
struct FmanObjectData *GetObjectDataByHandle(int iHandle);

// Address: 0x00117954
int FreeObjectMemory(void *pvBlock);

// Address: 0x00331A54
extern int dwObjectManagerError;

// Address: 0x001A8520
extern int bObjectManagerOpen;

// Address: 0x00331AAC
extern void *pvObjectManagerBufferMemory;

extern int dwObjectManagerAllocatedBytes;
extern int iObjectManagerBlockCount;

extern void *(*pvObjectManagerAllocateFunction)(size_t size);
extern int (*pvObjectManagerFreeFunction)(void *pvBlock);
extern int (*pvObjectManagerFileExistsFunction)(const char *strFileName);
extern int (*pvObjectManagerFileSizeFunction)(const char *strFileName);
extern int (*pvObjectManagerLoadFileFunction)(const char *strFileName, void *pvBuffer);

// Address: 0x00340D38
extern int dwObjectManagerLoadedFileSize;

extern int dwObjectManagerMaxObjects;
extern int dwObjectManagerHeapBytes;
extern int dwObjectManagerBufferBytes;

// Address: 0x003319D4
extern char strDebugMessageBuffer3319D4[128];

extern char *pvObjectManager331AA0;
extern int dwObjectManager331AA8;
extern int dwObjectManager331AB0;
extern int dwObjectManager331AB8;

// Address: 0x000EE3B9
int OpenObjectManager(int iMaxObjects, int iHeapBytes, int iBufferBytes);

// Address: 0x000ECC26
int CheckObjectManagerAlreadyOpen(void);

// Address: 0x001178DB
void *AllocateObjectMemory(size_t size);

// Address: 0x001A3FEF
extern char *strObjectManagerOrErrorDescription[23];

#ifdef __cplusplus
}
#endif

#endif
