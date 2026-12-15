#ifndef MESSAGE_H
#define MESSAGE_H

#ifdef __cplusplus
extern "C" {
#endif


#define MESSAGE_STACK_COUNT 256

struct ObjectRecord;

typedef struct MessageEntry
{
    struct ObjectRecord *pvSender;  // 0x00
    struct ObjectRecord *pvTarget;  // 0x04
    int iMessageId;  // 0x08
} MessageEntry;

#define MESSAGE_ENTRY_SIZE ((int)sizeof(MessageEntry))

#define MESSAGE_STACK_DEPTH 8

// Address: 0x001A5AAA
extern MessageEntry **rgpvMessageStacks;

// Address: 0x001A5AAE
extern int iMessageStackDepth;

// Address: 0x001F3038
extern unsigned char rgbMessageFlags1F3038[MESSAGE_STACK_COUNT];

// Address: 0x00085CCC
int OpenMessagingSystem(int iMessages);

// Address: 0x00085D76
void CloseMessagingSystem(void);

// Address: 0x00085DF5
intptr_t sendmessage(struct ObjectRecord *pvSender, struct ObjectRecord *pvTarget, int iMessageId);

// Address: 0x00085F16
intptr_t receivemessage(struct ObjectRecord *pvObject);

// Address: 0x00086003
intptr_t deletemessage(struct ObjectRecord *pvObject);

// Address: 0x00086065
intptr_t ismessagewaiting(struct ObjectRecord *pvObject);

// Address: 0x000860E3
struct ObjectRecord *getmessagesender(struct ObjectRecord *pvObject);

// Address: 0x0008619D
intptr_t getmessagesenderid(struct ObjectRecord *pvObject);

// Address: 0x0008625E
intptr_t replysender(struct ObjectRecord *pvObject, int iMessageId);

// Address: 0x000863BC
intptr_t sendbroadcast(struct ObjectRecord *pvSender, int iMessageId);

// Address: 0x000864A1
intptr_t receivebroadcast(struct ObjectRecord *pvObject);

// Address: 0x0008656F
intptr_t deletebroadcast(struct ObjectRecord *pvObject);

// Address: 0x000865D1
intptr_t isbroadcastwaiting(struct ObjectRecord *pvObject);

// Address: 0x0008663B
struct ObjectRecord *getbroadcastsender(struct ObjectRecord *pvObject);

// Address: 0x000866D9
intptr_t getbroadcastsenderid(struct ObjectRecord *pvObject);

// Address: 0x0008677D
intptr_t replybroadcastsender(struct ObjectRecord *pvObject, int iMessageId);

#ifdef __cplusplus
}
#endif

#endif
