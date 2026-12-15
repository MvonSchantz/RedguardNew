#ifndef DIALOG_H
#define DIALOG_H

#include "object.h"

#ifdef __cplusplus
extern "C" {
#endif


// Address: 0x0007770E
int16_t GetDialogWeaponDrawnFlag(ObjectRecord *pvObject);

// Address: 0x0007775A
void SetDialogWeaponDrawnFlag(ObjectRecord *pvObject, char bValue);

// Address: 0x001A6209
extern short bDialogOpenFlag1A6209;

// Address: 0x001A620B
extern short bMenuOpenFlag1A620B;

// Address: 0x0009AE57
void dialogbegin();

// Address: 0x0009AE81
void dialogend();

// Address: 0x0009AEA4
int16_t IsDialogOpen9AEA4();

// Address: 0x0009AF2D
int16_t IsMenuOpen9AF2D();

// Address: 0x0009AEF1
void menubegin();

// Address: 0x0009AF0F
void menuend();

// Address: 0x001A620D
extern short bMenuTextDrawnFlag1A620D;

// Address: 0x001A620F
extern int iUnknown1A620F;

// Address: 0x001A6213
extern int bMenuRunKeyFlag1A6213;

// Address: 0x0009AF50
void DrawMenuText9AF50();

// Address: 0x0009BFA2
void RunDialogLines9BFA2();

// Address: 0x0009AEC7
void DialogueSystem9AEC7();

// Address: 0x0009AC00
void ApplyRunJumpMarkers(ObjectRecord *pvObject);

// Address: 0x0009ACF8
void resetaction(struct ObjectRecord *pvObject, int iActionMask);

// Address: 0x0009AD35
void ResetAllAction(ObjectRecord *pvObject);

#ifdef __cplusplus
}
#endif

#endif

