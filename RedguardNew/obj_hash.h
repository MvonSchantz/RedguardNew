#ifndef OBJ_HASH_H
#define OBJ_HASH_H

#ifdef __cplusplus
extern "C" {
#endif


#define LABEL_MAX_LENGTH 35

struct FmanBasePointer;
struct FmanHashEntry;

// Address: 0x00117DE2
#define HASH_NAME_MODULUS 937908721

// Address: 0x00117D88
int HashName(const char *pszName);

// Address: 0x00117E0D
struct FmanHashEntry *FindHashEntry(const char *szName, struct FmanBasePointer *pBasePointer);

// Address: 0x00117EB3
struct FmanHashEntry *AddHashEntry(struct FmanBasePointer *pBasePointer, const char *szName);

#ifdef __cplusplus
}
#endif

#endif
