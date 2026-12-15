#ifndef MNUINV_H
#define MNUINV_H

#ifdef __cplusplus
extern "C" {
#endif


// Address: 0x001A6DCD
extern unsigned char rgInventoryKeys1A6DCD[6];

// Address: 0x000B1EC8
int OpenInventoryMenu(void);

// Address: 0x000B1F1E
int CloseInventoryMenu(void);

// Address: 0x001FA374
extern int rgPotionCount1FA374[4];

// Address: 0x001FA38C
extern char *pvShowItemCapture1FA38C;

// Address: 0x001FA3A4
extern int dwShowItemTimerTick1FA3A4;

// Address: 0x001FA3AC
extern IntPoint recShowItemTarget1FA3AC;

// Address: 0x000B2F48
intptr_t showitem(struct ObjectRecord *pvObject, int iSectionIndex, int bGridTarget, int iTargetX, int iTargetY);

// Address: 0x000B2F92
intptr_t showitemnortx(struct ObjectRecord *pvObject, int iSectionIndex, int iTargetX, int iTargetY);

// Address: 0x000B2FE3
int ShowItemModel(int iFlags, int iSectionIndex, int bGridTarget, int iTargetX, int iTargetY);

// Address: 0x000B4501
intptr_t setpotion(struct ObjectRecord *pvObject, int iPotionIndex, int iCount);

// Address: 0x000B4536
intptr_t getpotion(struct ObjectRecord *pvObject, int iPotionIndex);

// Address: 0x000B269D
void DrawInventoryGridOverlay(int bGridTarget);

// Address: 0x000B1F8A
void InventoryQuickKeys();

// Address: 0x000B2299
void RunInventoryGrid();

// Address: 0x000B2DDD
void ClampInventoryGridTopRow();

// Address: 0x000B2E25
void BuildInventoryGridArray();

#ifdef __cplusplus
}
#endif

#endif

