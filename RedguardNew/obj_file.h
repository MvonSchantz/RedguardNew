#ifndef OBJ_FILE_H
#define OBJ_FILE_H

#ifdef __cplusplus
extern "C" {
#endif


// Address: 0x001179BE
int DispatchObjectManagerFileExists(const char *strFileName);

// Address: 0x001179F1
int DispatchObjectManagerFileSize(const char *strFileName);

// Address: 0x00117A24
int DispatchObjectManagerLoadFile(const char *strFileName, void *pvBuffer);

#ifdef __cplusplus
}
#endif

#endif
