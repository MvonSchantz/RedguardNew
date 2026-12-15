#ifndef MOUSE_H
#define MOUSE_H

#ifdef __cplusplus
extern "C" {
#endif


#include "redguard.h"

// Address: 0x001B978E
extern short iMouseX;
extern short iMouseY;

// Address: 0x001B9792
extern short wMouseMoveX;
extern short wMouseMoveY;

// Address: 0x001B9782
extern short wMouseMoveXLast;
extern short wMouseMoveYLast;

// Address: 0x001B978A
extern short iMouseXLast;
extern short iMouseYLast;

// Address: 0x0002B2D9
int DetectMouse(void);

// Address: 0x0002B796
void SetMouse(short iX, short iY);

// Address: 0x001A3264
extern int bMouseDetectedAndSetup;

// Address: 0x001A3260
extern int bMousePositionChanged1A3260;

// Address: 0x001A326C
extern int iMousePointerShape1A326C;

extern int iMouseLeftButtonPressed1A3270;
extern int iMouseRightButtonPressed1A3274;
extern int bMouseLeftPressEdge1A3278;
extern int bMouseRightPressEdge1A327C;
extern int iMouseLeftButtonPressedLast1A3280;
extern int iMouseRightButtonPressedLast1A3284;
extern int bMouseLeftReleaseEdge1A3288;
extern int bMouseRightReleaseEdge1A328C;

// Address: 0x001A3290
extern int iMouseTurnScale1A3290;

// Address: 0x001A3294
extern int bMousePointerBitmapsBuilt1A3294;

#pragma pack(push, 1)
typedef struct MousePointerRecord
{
    unsigned char bBuilt;  // 0x00
    ShortPointXY recHotspot;  // 0x01
    struct BitmapEntry *pvBlitEntry;  // 0x05
    struct BitmapEntry *pvDataEntry;  // 0x09
    int dwOffset0D;  // 0x0D
} MousePointerRecord;
#pragma pack(pop)

RECORD_SIZE_CHECK(MousePointerRecordSizeCheck, MousePointerRecord, 0x11, 0x19);

// Address: 0x001B9650
extern MousePointerRecord *rgpMousePointerBitmaps1B9650[64];

// Address: 0x001B9786
extern short wMouseCursorX1B9786;
extern short wMouseCursorY1B978C;

// Address: 0x001B9794
extern char bMousePointerRestoreRequest1B9794;

// Address: 0x0002B245
void ShowMousePointer(int iShape);

// Address: 0x0002BB15
void DrawMouseCursor();

// Address: 0x0002D2BD
int OpenMousePointerBitmaps();

// Address: 0x0002B8FA
int BuildMousePointerBitmapTable(char *strFileName);

// Address: 0x002023B8
extern unsigned char rgbPointerPalette2023B8[768];

// Address: 0x0002BA88
void ReleaseMousePointerBitmapTable();

#ifdef __cplusplus
}
#endif

#endif
