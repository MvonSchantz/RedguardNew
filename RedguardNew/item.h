#ifndef ITEM_H
#define ITEM_H

#include "redguard.h"
#include "object.h"

#include <stdint.h>
#include <stddef.h>

struct ResourceSubBlock;

#ifdef __cplusplus
extern "C" {
#endif


// Address: 0x00058EF0
void OpenItemSystem();

// Address: 0x00059EF3
void OpenItemSystemModels();

// Address: 0x0005A0FD
void OpenItemInventoryModel(struct ItemRecord *pvItem);

// Address: 0x0005A23A
int CloseItemInventoryModel(struct ItemRecord *pvItem);

// Address: 0x0005A27C
void BuildWeaponSphereChain(struct ItemRecord *pvItem);

// Address: 0x00059D67
void CloseItemSystem();

// Address: 0x001A420D
extern int bItemSystemOpen1A420D;

typedef intptr_t ItemListSlot;

#pragma pack(push, 1)
typedef struct ItemRecord
{
    struct ItemRecord * pNext;  // 0x00
    struct ItemRecord ** ppLast;  // 0x04
    int iItemNumber;  // 0x08
    int iSectionIndex;  // 0x0C
    int iType;  // 0x10
    int iFlags;  // 0x14
    char bHide;  // 0x18
    int iTotal;  // 0x19
    int iPlayerMax;  // 0x1D
    int iPlayerTotal;  // 0x21
    int iPackedName;  // 0x25
    int iPackedDescription;  // 0x29
    char strUseScriptName[9];  // 0x2D
    int iUseCount;  // 0x36
    int iScriptInstanceNumber;  // 0x3A
    struct BitmapEntry * pvBitmapEntry;  // 0x3E
    struct BitmapEntry * pvSelectedBitmapEntry;  // 0x42
    struct ResourceSubBlock * pvInventoryObjectSubBlock;  // 0x46
    struct ResourceSubBlock * pvGameModelBlock;  // 0x4A
    ItemListSlot * ppDropAddItem;  // 0x4E
    int iDropAddItemCount;  // 0x52
    ItemListSlot * ppAddItem;  // 0x56
    int iAddItemCount;  // 0x5A
    ItemListSlot * ppRequiredItem;  // 0x5E
    int iRequiredItemCount;  // 0x62
    ItemListSlot * ppDropUseItem;  // 0x66
    int iDropUseItemCount;  // 0x6A
    ItemListSlot * ppRemoveDropItem;  // 0x6E
    int iRemoveDropItemCount;  // 0x72
    unsigned char bHandType;  // 0x76
    struct ResourceSubBlock * pvHandModelBlock;  // 0x77
    struct ResourceSubBlock * pvHiltModelBlock;  // 0x7B
    int iModelLength;  // 0x7F
    void * pvWeaponSphereChain;  // 0x83, 0x87
    int16_t iWeaponSphereCount;  // 0x87, 0x83
    unsigned char bPushed;  // 0x89, 0x8A
    int iPushedPlayerTotal;  // 0x8A
} ItemRecord;
#pragma pack(pop)

RECORD_SIZE_CHECK(ItemRecordSizeCheck, ItemRecord, 0x8E, 198);

#pragma pack(push, 1)
typedef struct WeaponSphereRecord
{
    unsigned char bType;  // 0x00
    unsigned char bUnknown1;  // 0x01, 0x02
    unsigned char bUnknown2;  // 0x02
    int16_t iUnknown3;  // 0x03, 0x07
    int16_t iPosition;  // 0x05
    int16_t iUnknown7;  // 0x07
    int16_t iSize;  // 0x09
} WeaponSphereRecord;
#pragma pack(pop)

RECORD_SIZE_CHECK(WeaponSphereRecordSizeCheck, WeaponSphereRecord, 11, 11);

#define WEAPON_SPHERE_LENGTH_SCALE 7
#define WEAPON_SPHERE_COUNT_SCALE 8
#define WEAPON_SPHERE_STEP_SCALE 2
#define WEAPON_SPHERE_STEP_FLOOR 4
#define WEAPON_SPHERE_COUNT_FLOOR 2
#define WEAPON_SPHERE_RECORD_SIZE 11

#define ITEM_GAME_MODEL_LENGTH_OFFSET 0x29
#define ITEM_HAND_MODEL_LENGTH_OFFSET 0x05

// Address: 0x001A41FD
extern ItemRecord *pvItemChain1A41FD;

// Address: 0x001A41F7
extern unsigned char rgItemKeys1A41F7[2];

// Address: 0x001A4211
extern ItemRecord *pvActiveItem1A4211;

// Address: 0x001A4DBD
extern int perhaps_iPlayerFrameTimer1A4DBD;

// Address: 0x0005C009
void DrawSword(ObjectRecord *pvObject);

// Address: 0x0005C276
void HandOverWeapon(ObjectRecord *pvObject);

// Address: 0x0005A3D6
ItemRecord *Finditem(int iItemKey);

// Address: 0x0005A4C1
intptr_t RemoveItem(struct ObjectRecord *pvObject, int iItemKey);

// Address: 0x0005A53F
intptr_t itemused(ObjectRecord *pvObject, int iItemKey);

// Address: 0x0005A5B5
intptr_t pushitem(ObjectRecord *pvObject, int iItemKey, int iCount);

// Address: 0x0005A65D
intptr_t popitem(ObjectRecord *pvObject, int iItemKey);

// Address: 0x0005A6F8
intptr_t pushallitems(ObjectRecord *pvObject, int iCount);

// Address: 0x0005A75B
intptr_t popallitems(ObjectRecord *pvObject);

// Address: 0x0005A7BF
intptr_t dropallitems(ObjectRecord *pvObject);

// Address: 0x0005A83F
int Checkrequireditems(ItemRecord *pvItem);

// Address: 0x0005A8D6
void Clearremovedropitems(ItemRecord *pvItem);

// Address: 0x0005A94B
void Dropdropuseitems(ItemRecord *pvItem);

// Address: 0x0005A9B7
void Dropadditems(ItemRecord *pvItem);

// Address: 0x0005AA23
void Addadditems(ItemRecord *pvItem);

// Address: 0x0005AA8F
intptr_t AddItem(ObjectRecord *pvObject, int iItemKey, int iCount);

// Address: 0x0005ABC0
intptr_t subitem(ObjectRecord *pvObject, int iItemKey, int iAmount);

// Address: 0x0005AC66
intptr_t DropItem(ObjectRecord *pvObject, int iItemKey, int iCount);

// Address: 0x0005C343
void UseItem(ObjectRecord *pvObject, int iItemKey);

// Address: 0x0005D3E6
ItemRecord *GetPlayerItemChain();

// Address: 0x0005D434
void Selectplayerweapon();

// Address: 0x0005A44B
intptr_t HaveItem(ObjectRecord *pvObject, int iItemKey);

// Address: 0x0005AD1C
intptr_t ActiveItem(ObjectRecord *pvObject);

// Address: 0x0005C18B
void SheathSword(ObjectRecord *pvObject);

// Address: 0x0005C6F9
ResourceSubBlock *GetWeaponHandModelBlock(ObjectRecord *pvObject);

// Address: 0x0005C7DA
void CheckPlayerWeapon(ObjectRecord *pvObject);

// Address: 0x0005C887
intptr_t handitem(struct ObjectRecord *pvObject, int iItemKey);

// Address: 0x0005C9A4
intptr_t SelectItem(ObjectRecord *pvObject, int iItemKey);

// Address: 0x0005CA46
void LightTorch(ObjectRecord *pvObject);

// Address: 0x0005CBAB
void UnlightTorch(ObjectRecord *pvObject);

#define TORCH_FLAME_SOUND_EFFECT_NUMBER 25

// Address: 0x0005D327
void RunTorchFlameSound(ObjectRecord *pvObject);

// Address: 0x0005D169
void SyncCharacterWeaponItemKey(ObjectRecord *pvObject);

// Address: 0x0005B176
ItemRecord *SelectPreviousItem(ItemRecord *pvItem);

// Address: 0x0005B1E1
ItemRecord *SelectNextItem(ItemRecord *pvItem);

// Address: 0x0005AD6A
void ItemSystem();

extern char *strSystemItemIni;  // Address: 0x001A41F9
// Address: 0x001A4225
typedef struct SystemPickup1A4225
{
    int iXco;  // 0x00
    int iYco;  // 0x04
    int iTextYco;  // 0x08
} SystemPickup1A4225;

extern SystemPickup1A4225 recSystemPickup1A4225;
extern int iDebugObjectLog;  // Address: 0x001A426C

// Address: 0x001A4215
extern int bUseItemInProgress1A4215;

// Address: 0x001EA9E4
extern int dwActivateCooldown1EA9E4;

// Address: 0x001EA9E8
extern int perhaps_dwItemFlag1EA9E8;

// Address: 0x001A4201
extern int iItemCount1A4201;

// Address: 0x001A4205
extern struct BitmapEntry *pItemBitmap1A4205;

// Address: 0x001A4209
extern struct BitmapEntry *pItemSelectedBitmap1A4209;

// Address: 0x001A4219
extern int iWeaponSphereSize1A4219;

// Address: 0x001A421D
extern int iDefaultWeaponItem1A421D;

// Address: 0x001EA9E0
extern int iTorchLight1EA9E0;

// Address: 0x001EA9EC
extern ItemRecord recItem1EA9EC;

// Address: 0x001A4231
extern struct RtxEntry *pvRtxEntry1A4231;

// Address: 0x001A4D92
extern int perhaps_dwItemToggle1A4D92;


// Address: 0x001EA9D4
extern int iUnknown1EA9D4;

// Address: 0x001EA9D8
extern int iRopeSegmentHeight1EA9D8;

// Address: 0x0005B246
intptr_t displayhandmodel(struct ObjectRecord *pvObject, char *strModelName, int iPositionOffsetX,
    int iPositionOffsetY, int iPositionOffsetZ);

// Address: 0x0005B295
intptr_t displayhanditem(struct ObjectRecord *pvObject, int iItemKey, int iPositionOffsetX, int iPositionOffsetY,
    int iPositionOffsetZ);

// Address: 0x0005B30C
int BuildItemModelAnimationRecord(struct ObjectRecord *pvObject, struct ResourceSubBlock *pvModelSubBlock,
    int iPositionOffsetX, int iPositionOffsetY, int iPositionOffsetZ);

// Address: 0x0005B5A3
intptr_t displayhiltmodel(struct ObjectRecord *pvObject, char *strModelName, int iPositionOffsetX,
    int iPositionOffsetY, int iPositionOffsetZ);

// Address: 0x0005B5F2
intptr_t displayhiltitem(struct ObjectRecord *pvObject, int iItemKey, int iPositionOffsetX,
    int iPositionOffsetY, int iPositionOffsetZ);

// Address: 0x0005B673
int BuildObjectModelAnimationRecord(struct ObjectRecord *pvObject, struct ResourceSubBlock *pvModelSubBlock,
    int iPositionOffsetX, int iPositionOffsetY, int iPositionOffsetZ);

// Address: 0x0005B8EC
void DrawObjectWeapon(struct ObjectRecord *pvObject, int iPositionOffsetX, int iPositionOffsetY,
    int iPositionOffsetZ);

// Address: 0x0005BD6F
void DrawObjectTorchLight(struct ObjectRecord *pvObject, int iPositionOffsetX, int iPositionOffsetY,
    int iPositionOffsetZ);

// Address: 0x0005CC58
void DrawTorchLightModel(struct ItemRecord *pvItem, struct ObjectRecord *pvObject,
    struct ResourceSubBlock *pvModelSubBlock, int iPositionOffsetX, int iPositionOffsetY, int iPositionOffsetZ);

// Address: 0x0005DCC4
int IsObjectScriptInRtxScriptBlockList(ObjectRecord *pvObject);

#ifdef __cplusplus
}
#endif

#endif

