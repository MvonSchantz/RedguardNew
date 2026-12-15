#ifndef MNUMAIN_H
#define MNUMAIN_H

#include <stdint.h>
#include <stddef.h>

#include "andyvid.h"

struct BitmapEntry;

struct ObjectRecord;

#include "3dlib.h"

#ifdef __cplusplus
extern "C" {
#endif


#define DIALOG_LINE_TEXT_SIZE 256

#define MENU_SELECTION_TEXT_SIZE 64

#define VIDEO_MODE_HALF_RESOLUTION 96

#pragma pack(push, 1)

// Address: 0x001F65EC
typedef struct MenuItem
{
    char * strText;  // 0x00
    IntPointXY recPosition;  // 0x04
    int iWidth;  // 0x0C, 0x10
    int iHeight;  // 0x10, 0x14
    int iSelectionValue;  // 0x14, 0x18
    int iLabel;  // 0x18, 0x1C
    int16_t bInUse;  // 0x1C, 0x20
} MenuItem;

// Address: 0x001F6634
typedef struct DialogLine
{
    struct ObjectRecord * pvSpeaker;  // 0x00, 0x08
    char rgstrText[DIALOG_LINE_TEXT_SIZE];  // 0x04, 0x08
    int iWidth;  // 0x104, 0x108
    int iTextHeight;  // 0x108, 0x10C
    int iTextWidth;  // 0x10C, 0x110
    int iUnknown110;  // 0x110, 0x114
    int iUnknown114;  // 0x114, 0x118
    int iUnknown118;  // 0x118, 0x11C
    int iUnknown11C;  // 0x11C, 0x120
    int iUnknown120;  // 0x120, 0x124
    int16_t bInUse;  // 0x124, 0x128
    int iUnknown126;  // 0x126, 0x12A
    int16_t wSoundHandle;  // 0x12A, 0x12E
} DialogLine;

#pragma pack(pop)

RECORD_SIZE_CHECK(MenuItemSizeCheck, MenuItem, 30, 34);
RECORD_SIZE_CHECK(DialogLineSizeCheck, DialogLine, 300, 304);

// Address: 0x001F65E8
#pragma pack(push,1)
typedef struct MenuItemList1F65E8
{
    int iCount;  // 0x00
    MenuItem * pvItems;  // 0x04
} MenuItemList1F65E8;
#pragma pack(pop)

RECORD_SIZE_CHECK(MenuItemListSizeCheck, MenuItemList1F65E8, 8, 12);

extern MenuItemList1F65E8 recMenuItemList1F65E8;

// Address: 0x001F65FC
typedef struct MenuStart1F65FC
{
    IntPointXY recPosition;  // 0x00
} MenuStart1F65FC;

extern MenuStart1F65FC recMenuStart1F65FC;

// Address: 0x001F65F0
extern int bCommandKeyAKeyDown1F65F0;

// Address: 0x001F65F4
extern int iMenuTraverseCountdown1F65F4;

// Address: 0x001F65F8
extern int iMenuTraverseLastTick1F65F8;

// Address: 0x001F6604
extern FontBlock *pvMenuFont;

// Address: 0x001F6608
extern int iMenuCommittedSelection1F6608;

// Address: 0x001F660C
extern FontBlock *pvDialogFont;

// Address: 0x001F6610
extern int iDialogMaxTextWidth;

// Address: 0x001F6614
extern int iDialogMaxLines;

// Address: 0x001F6618
extern FontBlock *pvMenuUsedFont;

// Address: 0x001F661C
extern FontBlock *pvMenuSelectFont;

// Address: 0x001F6620
extern int iMenuTraverseKeyState1F6620;

// Address: 0x001F6624
extern int iDialogMaxDistance;

// Address: 0x001F6628
extern int iMenuSelection;

// Address: 0x001F662C
extern int iMenuTraverseDelay;

// Address: 0x001F6630
extern int iDialogMaxMenuItems;

// Address: 0x001F6634
extern DialogLine *pvDialogLines;

// Address: 0x0009BA9F
int GetDialogLineInUseFlag(int iLineIndex);

// Address: 0x0009C270
int GetDialogLineSpokenByObjectFlag(struct ObjectRecord *pvSpeaker);

// Address: 0x0009C2EC
void ClearDialogLine(int iLine);

// Address: 0x0009BAE6
void ClearDialogLinesBySoundHandle(struct RtxEntry *pvRtxEntry);

// Address: 0x0009BE56
void DrawDialogLineText9BE56(int iLine);

// Address: 0x001F6638
extern uint32_t dwDialogFlags;

// Address: 0x0009B71D
void OpenMenuData(void);

// Address: 0x0009B6CE
void DeinitializeMenuSystem(void);


// Address: 0x000AB64F
int OpenMainMenu(void);

// Address: 0x000AB733
int CloseMainMenu(void);

// Address: 0x000AB924
int ShowMainMenu(int iMode);

// Address: 0x000CB32C
int CheckMenuSystem(void);

// Address: 0x000B164C
int ShowMessageBox(int iX, int iY, char *strText, char *strYes, char *strNo);

// Address: 0x000B1516
void DrawMessageBoxFrame(void);

#define MESSAGE_BOX_POSITION_X 175
#define MESSAGE_BOX_POSITION_Y 140
#define MESSAGE_BOX_FRAME_DEPTH 120.0f
#define MESSAGE_BOX_FRAME_OVERLAY_DEPTH 125.0f
#define MESSAGE_BOX_FRAME_COLOR 10.0f

#define MESSAGE_BOX_TEXT_LINE_COUNT 4
#define MESSAGE_BOX_LABEL_START_LINE 4
#define MESSAGE_BOX_TEXT_SHADOW_OFFSET 2
#define MESSAGE_BOX_INTRO_DELAY_TICKS 72

#define MENU_TEXT_SHADOW_OFFSET 2

#pragma pack(push, 1)
typedef struct CreditsLineRecord
{
    int iX;  // 0x00
    unsigned char bNoLineFeed;  // 0x04
    unsigned char bAlignment;  // 0x05
    unsigned char bFontIndex;  // 0x06
    char *strText;  // 0x07
} CreditsLineRecord;
#pragma pack(pop)
RECORD_SIZE_CHECK(CreditsLineRecordSizeCheck, CreditsLineRecord, 11, 15);

#define CREDITS_ALIGNMENT_LEFT 0
#define CREDITS_ALIGNMENT_CENTER 1
#define CREDITS_ALIGNMENT_RIGHT 2

#define CREDITS_LINE_COUNT 2000

#define CREDITS_LINE_FIELD_SCAN_LENGTH 10

#define CREDITS_SELECTED_FONT_INDEX 5

#define CREDITS_INTRO_REDBOOK_TRACK 2
#define CREDITS_SCROLL_FRAME_DELAY_MILLISECONDS 2

#define CREDITS_SCROLL_MASK_DEPTH 255.0f
#define CREDITS_SCROLL_MASK_COLOR 0.0f

// Address: 0x001FA8C8
extern CreditsLineRecord rgCreditsLines1FA8C8[CREDITS_LINE_COUNT];
extern int iCreditsLineCount1FFEBC;

// Address: 0x001FFEB8
extern char *pvCreditsText1FFEB8;

// Address: 0x000B6EC9
void FreeCreditsLines();

// Address: 0x000B6EFB
int OpenCreditsLines();

// Address: 0x000B4485
int BreakTextLines(char *strDest, char *strSource, int iWidth, char cBreak);

#define MENU_MOVIE_COUNT 15

#define MENU_MOVIE_KEY_COUNT 20

#define MENU_MOVIE_NAME_SIZE 16

#define MENU_MOVIE_TEXT_FIELD_COUNT 6

#define MENU_MOVIE_TEXT_SIZE 200

#define MENU_MOVIE_PALETTE_SIZE 768

#define MENU_MOVIE_PALETTE_NUMBER 5

#define MENU_MOVIE_TEXT_WIDTH 35

#define MENU_MOVIE_TEXT_BOTTOM 470
#define MENU_MOVIE_TEXT_CENTER_X 320

#define MENU_MOVIE_SURFACE_WIDTH 640
#define MENU_MOVIE_SURFACE_HEIGHT 480
#define MENU_MOVIE_SURFACE_DEPTH 255

#define MENU_MOVIE_TILE_SMALL_SIZE 64
#define MENU_MOVIE_TILE_MEDIUM_SIZE 128
#define MENU_MOVIE_TILE_SIZE 256

#define MENU_MOVIE_INTERLACE_LINE_ALPHA 220.0f

#define MENU_MOVIE_OPEN_FLAGS 0x3FE040

#pragma pack(push, 1)

typedef struct MenuMovieTextEntry
{
    char bOffset00;  // 0x00
    char bOffset01;  // 0x01
    char bOffset02;  // 0x02
    char bOffset03;  // 0x03
    int iStartFrame;  // 0x04
    int iEndFrame;  // 0x08
    char *strText;  // 0x0C
    struct MenuMovieTextEntry *pNext;  // 0x10
} MenuMovieTextEntry;

#pragma pack(pop)

RECORD_SIZE_CHECK(MenuMovieTextEntrySizeCheck, MenuMovieTextEntry, 20, 28);

// Address: 0x001F9D85
#pragma pack(push, 1)

typedef struct MenuMovieRecord
{
    char bFlags;  // 0x00
    char strName[MENU_MOVIE_NAME_SIZE];  // 0x01
    int rgiMovieKeys[MENU_MOVIE_KEY_COUNT];  // 0x11
    MenuMovieTextEntry *pTextChain;  // 0x61
} MenuMovieRecord;

#pragma pack(pop)

RECORD_SIZE_CHECK(MenuMovieRecordSizeCheck, MenuMovieRecord, 101, 105);

// Address: 0x001F9D85
extern MenuMovieRecord rgMenuMovie1F9D85[MENU_MOVIE_COUNT];

// Address: 0x000B078E
int LoadMovieNames();

// Address: 0x001A6DBF
extern char *pvSaveGameText1A6DBF;

// Address: 0x001A6F6A
extern int bPreLighting1A6F6A;

// Address: 0x001A64AA
extern int iMovieNumber1A64AA;

// Address: 0x001F003C
typedef struct SystemGameBounds1F003C
{
    int iXco1;  // 0x00
    int iXco2;  // 0x04
    int iYco2;  // 0x08
    int iYco1;  // 0x0C
} SystemGameBounds1F003C;

extern SystemGameBounds1F003C recSystemGameBounds1F003C;

extern char *pvSaveBuffer1E0368;  // Address: 0x001E0368

// Address: 0x000B1464
int PlayMenuMovie(int iUnused, int iMovieNumber, int iFlags);

// Address: 0x000B1423
intptr_t queuemovie(struct ObjectRecord *pvObject, int iMovieNumber);

// Address: 0x0009BB5F
void ClearDialogLines();

// Address: 0x0009BBE5
int OpenDialogLineForSpeaker(struct ObjectRecord *pvSpeaker, struct RtxEntry *pvTextEntry);

// Address: 0x0009BD70
void OpenDialogLineForPlayer(struct ObjectRecord *pvUnusedObject, struct RtxEntry *pvTextEntry);

// Address: 0x0009B925
char *ReadNextWordOfText(char **pstrText, char *strWord);

// Address: 0x0009B992
char *LayoutDialogLineText(char *strLineText, char *strSourceText, int *piTextHeight, int *piTextWidth, int iMaxWidth);

// Address: 0x0009B352
void AddMenuItem(int iUnused, int iLabel, int bInUse, int iSelectionValue);

// Address: 0x0009AD6E
int MeasureTextSize(char *strText, int *piWidth, int *piHeight);

// Address: 0x0009B617
void RebuildMenuItems();

// Address: 0x0009B556
void RemoveMenuItem(int iIndex);

// Address: 0x0009B691
void ClearMenuItems();

// Address: 0x0009B5D2
void menunew(struct ObjectRecord *pvTaskObject);

// Address: 0x0009B0CB
intptr_t menuproc(struct ObjectRecord *pvTaskObject);

// Address: 0x0009B320
intptr_t menuselection(struct ObjectRecord *pvTaskObject);

// Address: 0x001E9F74
extern int dwMenuFlag1E9F74;

// Address: 0x001F65A8
extern char strMenuSelectionText[MENU_SELECTION_TEXT_SIZE];

// Address: 0x001F004C
extern int perhaps_bHudFlipFlag1F004C;

// Address: 0x001F0054
extern int perhaps_iHudFrameIndex1F0054;

// Address: 0x001F0050
extern int perhaps_iHudFrameIndex1F0050;


#define MENU_PAGE_COUNT 8

#define MENU_PAGE_SAVE_GAME_COUNT 9

#define MENU_SAVE_GAME_TEXT_SIZE 40

#define MENU_PAGE_ANIMATION_SLOT_COUNT 2

#define MENU_PAGE_ART_BASE 50

#define MENU_TEXTURE_ROW_SAVE_COUNT 256

#define MENU_MOVIE_BLIT_OFFSET 0x2100

#define MENU_THUMBNAIL_BLIT_OFFSET 0x4200

#define MENU_MOVIE_SLOT_COUNT 10

#define MENU_KEY_BINDING_COUNT 15

#define MENU_KEY_COMMAND_FIRST 710

#define MENU_KEY_COMMAND_LAST 15

#define MENU_KEY_NAME_COUNT 140

#define MENU_KEY_NAME_SIZE 16

#define MENU_KEY_SCAN_ESCAPE 1
#define MENU_KEY_SCAN_TAB 15
#define MENU_KEY_SCAN_ENTER 0x1C
#define MENU_KEY_SCAN_FUNCTION_FIRST 0x3B
#define MENU_KEY_SCAN_FUNCTION_LAST 0x44
#define MENU_KEY_SCAN_EXTENDED_FUNCTION_FIRST 0x57
#define MENU_KEY_SCAN_EXTENDED_FUNCTION_LAST 0x58

#define MENU_KEY_SCAN_MINUS 0x0C
#define MENU_KEY_SCAN_EQUALS 0x0D

#define MENU_SOUND_EFFECT_TRAVERSE 13
#define MENU_SOUND_EFFECT_KEY_CAPTURE 18
#define MENU_SOUND_EFFECT_KEY_BOUND 13

#define MENU_SOUND_EFFECT_TITLE_REWOUND 64
#define MENU_SOUND_EFFECT_TITLE_ADVANCED 65
#define MENU_SOUND_EFFECT_PAGE1_RESTART 66
#define MENU_SOUND_EFFECT_PAGE3_RESTART 67
#define MENU_SOUND_EFFECT_PAGE5_RESTART 68

#define MENU_ADJUST_ITEM_BACKWARD 1
#define MENU_ADJUST_ITEM_FORWARD 2
#define MENU_ADJUST_SLIDER_DOWN 3
#define MENU_ADJUST_SLIDER_UP 4

#define MENU_ITEM_COMMAND_SAVE_GAME_LIST_FIRST 101
#define MENU_ITEM_COMMAND_SAVE_GAME_LIST_LAST 102
#define MENU_ITEM_COMMAND_SAVE_GAME_NEW_PAGE 202
#define MENU_ITEM_COMMAND_MOVIE_PAGE_FIRST 301
#define MENU_ITEM_COMMAND_MOVIE_PAGE_LAST 305

#define MENU_ITEM_COMMAND_MOVIE_FIRST 302
#define MENU_ITEM_COMMAND_MOVIE_LAST 315
#define MENU_ITEM_COMMAND_SCREEN_SCALE 501
#define MENU_ITEM_COMMAND_SCREEN_RESOLUTION 502
#define MENU_ITEM_COMMAND_PALETTE_STRENGTH 503
#define MENU_ITEM_COMMAND_DIALOG_PRINT_TEXT 504
#define MENU_ITEM_COMMAND_SMACKER_INTERLACE 505
#define MENU_ITEM_COMMAND_SYSTEM_VOLUME 601
#define MENU_ITEM_COMMAND_REDBOOK_VOLUME 602
#define MENU_ITEM_COMMAND_DIALOG_USE_SPEECH 603

#define MENU_ITEM_COMMAND_MENU_QUIT -2
#define MENU_ITEM_COMMAND_MENU_LEAVE -1
#define MENU_ITEM_COMMAND_SAVE_GAME_LIST 1
#define MENU_ITEM_COMMAND_SAVE_GAME_NEW 2
#define MENU_ITEM_COMMAND_SAVE_GAME_CONFIRM 3
#define MENU_ITEM_COMMAND_OPTIONS 4
#define MENU_ITEM_COMMAND_MENU_FADE_OUT 10
#define MENU_ITEM_COMMAND_TITLE 100
#define MENU_ITEM_COMMAND_SAVE_GAME_CANCEL 200
#define MENU_ITEM_COMMAND_MOVIE_CANCEL 300
#define MENU_ITEM_COMMAND_PAGE_SELECT_CANCEL 400
#define MENU_ITEM_COMMAND_DISPLAY_MENU 405
#define MENU_ITEM_COMMAND_SOUND_MENU 406
#define MENU_ITEM_COMMAND_CONTROLS_MENU 407
#define MENU_ITEM_COMMAND_DISPLAY_MENU_CANCEL 500
#define MENU_ITEM_COMMAND_SOUND_MENU_CANCEL 600
#define MENU_ITEM_COMMAND_CONTROLS_MENU_CANCEL 700
#define MENU_ITEM_COMMAND_KEY_CAPTURE_FIRST 710
#define MENU_ITEM_COMMAND_KEY_CAPTURE_LAST 724

#define MENU_SCREEN_SCALE_STEP 25.6
#define MENU_SCREEN_SCALE_BASE 128.0

#define MENU_SCREEN_SCALE_MIN 128
#define MENU_SCREEN_SCALE_ROUNDING 0.5

#define MENU_SYSTEM_VOLUME_STEP 12.8
#define MENU_REDBOOK_VOLUME_STEP 12.8

#pragma pack(push, 1)

#define MENU_ITEM_FLAG_SELECTABLE 0x01
#define MENU_ITEM_FLAG_TEXT_JUSTIFY_MASK 0x06
#define MENU_ITEM_FLAG_GRAYED 0x08
#define MENU_ITEM_FLAG_OUTPUT_JUSTIFY_MASK 0x30
#define MENU_ITEM_FLAG_LAST_ITEM 0x40

// Address: 0x001A6577
typedef struct MenuPageItem
{
    int iSaveNumber;  // 0x00
    int iCommand;  // 0x04
    int iSlotIndex;  // 0x08
    char bFlags;  // 0x0C
    IntPointXY recTextPosition;  // 0x0D
    char * strText;  // 0x15
    int iSliderMin;  // 0x19
    int iSliderMax;  // 0x1D
    int iSliderValue;  // 0x21
    IntPointXY recBitmapPosition;  // 0x25
    struct MenuPageItem * pvPrevious;  // 0x2D
    struct MenuPageItem * pvNext;  // 0x31
} MenuPageItem;

// Address: 0x001A6577
typedef struct MenuPageAnimationSlot
{
    int iTextureSet;  // 0x00
    int iTextureIndex;  // 0x04
    int dwTransferSize;  // 0x08
    char * pvScratchCopy;  // 0x0C
    char * pvTextureData;  // 0x10
    int iTextureRecord;  // 0x14
} MenuPageAnimationSlot;

// Address: 0x001A6577
typedef struct MenuPageRecord
{
    char * strName;  // 0x00
    IntPoint recPosition;  // 0x04
    IntPoint recAngle;  // 0x10
    struct ResourceSubBlock * pvAnimationSubBlock;  // 0x1C
    AnimationRecord recAnimation;  // 0x20, 0xBC
    int iFrameCount;  // 0xBC
    int iSlider;  // 0xC0
    int iSliderDelay;  // 0xC4
    int iSliderMin;  // 0xC8
    int iSliderMax;  // 0xCC
    MenuPageAnimationSlot rgAnimationSlots[2];  // 0xD0
    MenuPageItem * pvCurrentItem;  // 0x100
    MenuPageItem * pvItemList;  // 0x104
} MenuPageRecord;

// Address: 0x001F9C44
typedef struct MenuMovieSlot
{
    IntPoint recPosition;  // 0x00
    IntPoint recAngle;  // 0x0C
    float fltFactor;  // 0x18
    float fltStep;  // 0x1C
} MenuMovieSlot;

// Address: 0x001A64C2
typedef struct MenuKeyBinding
{
    char *strName;  // 0x00
    unsigned char *rgKeys;  // 0x04
    uint16_t wDefaultKeys;  // 0x08
    char bFlags;  // 0x0A
} MenuKeyBinding;

#pragma pack(pop)

RECORD_SIZE_CHECK(MenuPageItemSizeCheck, MenuPageItem, 53, 65);
RECORD_SIZE_CHECK(MenuPageAnimationSlotSizeCheck, MenuPageAnimationSlot, 24, 32);
RECORD_SIZE_CHECK(MenuPageRecordSizeCheck, MenuPageRecord, 264, 320);
RECORD_SIZE_CHECK(MenuKeyBindingSizeCheck, MenuKeyBinding, 11, 19);

// Address: 0x001F9C14
typedef struct MenuCamera1F9C14
{
    IntPoint recPosition;  // 0x00
    IntPoint recAngle;  // 0x0C
    int iXWork;  // 0x18
    int iYWork;  // 0x1C
    int iZWork;  // 0x20
    int iAngleXWork;  // 0x24
    int iAngleYWork;  // 0x28
    int iAngleZWork;  // 0x2C
} MenuCamera1F9C14;

// Address: 0x001A6EF1
typedef struct MenuAmbientColor1A6EF1
{
    FloatColor recColor;  // 0x00
} MenuAmbientColor1A6EF1;

// Address: 0x001A6FF2
typedef struct MenuAmbientColorSHL81A6FF2
{
    IntColor recColor;  // 0x00
} MenuAmbientColorSHL81A6FF2;

// Address: 0x001E036C
typedef struct SavedCameraPosition1E036C
{
    IntPoint recPosition;  // 0x00
} SavedCameraPosition1E036C;

// Address: 0x001A6577
extern MenuPageRecord rgMenuPages[MENU_PAGE_COUNT];

// Address: 0x001A64C2
extern MenuKeyBinding rgMenuKeyBindings[MENU_KEY_BINDING_COUNT];

// Address: 0x001F8AFC
extern char rgMenuKeyNames1F8AFC[MENU_KEY_NAME_COUNT][MENU_KEY_NAME_SIZE];

// Address: 0x001A6567
extern char strMenuWaitingKey1A6567[MENU_KEY_NAME_SIZE];

// Address: 0x00193908
extern char strGameDescription193908[0x11];

// Address: 0x00193919
extern char strGameDescription193919[0x11];

// Address: 0x001F9BD0
extern int iMainMenuMode;

// Address: 0x001F9BC0
extern int dwMenuTimerTick;

// Address: 0x001F9BC8
extern int dwMenuTimerDelta;

// Address: 0x001F9BD8
extern int iMenuKeyCode;

// Address: 0x001F9BDC
extern int iMenuPage;

// Address: 0x001F9BFC
extern MenuPageRecord *pvMenuPage;

// Address: 0x001F86FC
extern int rg3dfxTextureRowTableSave1F86FC[MENU_TEXTURE_ROW_SAVE_COUNT];

// Address: 0x001FA371
extern char bMenuWaitingKeyBlink1FA371;

// Address: 0x001F9BC4
extern int iMenuRedbookVolume1F9BC4;

extern int iSaveGameFirstPage1F9BF4;
extern int iSaveGameFirstOffset1F9BCC;
extern int iSaveGameLastPage1F9BE4;
extern int iSaveGameNewOffset1F9BE0;
extern int iSaveGameNewPage1F9BE8;
extern int iSaveGameLastOffset1F9BF0;

extern int iMenuScreenScale1F9C04;
extern int iMenuScreenResolution1F9C08;

// Address: 0x001F9C10
extern int16_t wMenuKeyCapture1F9C10;

// Address: 0x001F9C12
extern int16_t wMenuHiRes1F9C12;

// Address: 0x001F9C14
extern MenuCamera1F9C14 recMenuCamera1F9C14;

// Address: 0x001F9C44
extern MenuMovieSlot rgMenuMovieSlot1F9C44[MENU_MOVIE_SLOT_COUNT];

// Address: 0x001F9D84
extern unsigned char bMenuMovieActive1F9D84;

// Address: 0x001FA370
extern unsigned char bMenuExitState;

// Address: 0x001FA372
extern unsigned char bMenuFadeRestore;

// Address: 0x001A6EF1
extern MenuAmbientColor1A6EF1 recMenuAmbientColor1A6EF1;

// Address: 0x001A6FF2
extern MenuAmbientColorSHL81A6FF2 recMenuAmbientSHL81A6FF2;

// Address: 0x001A6DBB
extern int iMenuSavedTextureGroup1A6DBB;

// Address: 0x001E036C
extern SavedCameraPosition1E036C recSavedCameraPosition1E036C;

// Address: 0x000AFD34
void SetMenuCameraPosition(int iX, int iY, int iZ);

// Address: 0x000AFD86
void SetMenuCameraAngles(int iAngleX, int iAngleY, int iAngleZ);

// Address: 0x000AFDD8
void StartMenuMovie(int iX, int iY, int iZ, int iAngleX, int iAngleY, int iAngleZ, float fltStep);

// Address: 0x000AFEC5
void SetMenuPageSlider(int iPage, int iSliderMin, int iSliderMax, int iSliderDelay);

// Address: 0x000B0388
int FindFreeMenuMovieSlot(void);

// Address: 0x000B0337
void MaskMenuCameraAngles(void);

// Address: 0x000ACB4E
MenuPageItem *MoveMenuItem(int iDirection);

// Address: 0x000B1AAA
int ShowVersionInfo(void);

// Address: 0x000AE325
void DrawMenuPage(int iPage);

// Address: 0x000AEEEF
int SetSlotDrawTarget(MenuPageAnimationSlot *pvSlot, void *pvData);

// Address: 0x000BE68A
int AcquireSlotTexture(MenuPageAnimationSlot *pvSlot);

// Address: 0x000BE536
float perhaps_DrawSlotScene(MenuPageAnimationSlot *pvSlot);

// Address: 0x000AF007
void PrintMenuText(int iX, int iY, int iFlags, char *strText);

// Address: 0x000AF17A
int GetMenuTextWidth(char *strText);

// Address: 0x000ACBD1
int AdjustMenuItem(int iAdjustment);

// Address: 0x000B06B1
int ReadMenuKey();

// Address: 0x000B1046
int CaptureMenuKey(unsigned char bKey);

// Address: 0x000B0EA8
void SaveMenuKeyDefinition(int iCommand);

// Address: 0x000B100E
void SaveMenuKeyDefinitions();

// Address: 0x000B03DB
void BuildMenuPages();

// Address: 0x000AF247
void BuildMenuPageItems(int iPage);

// Address: 0x000B05CE
void CloseMenuPages(int iFlags);

// Address: 0x000AEE4B
void DisableMenuPageItem(int iPage, int iItemSteps);

// Address: 0x000AFC3B
void FreeMenuPageItems(int iPage);

// Address: 0x000B1BCE
void SelectMenuPage(int iPage);

// Address: 0x000AD4E3
void ActivateMenuItem(MenuPageItem *pvItem);

// Address: 0x000B110D
#define MENU_TEXT_CAPTURE_CLIP_WIDTH 450

// Address: 0x000B110D
int CaptureMenuText(char *strTitle, char *strText, int iMaxLength);

// Address: 0x000AF773
void RefreshMenuPage(int iPage);

// Address: 0x000B71E9
int ShowMenuIntro();

// Address: 0x000AFF9C
void AdvanceMenuMovie();




// Address: 0x001F0058
extern int iGameBitmapFrame2Layer1F0058;

// Address: 0x001F005C
extern int iGameBitmapFrame1Layer1F005C;

// Address: 0x0009D483
int GrabStandingItem(struct ObjectRecord *pvObject);

// Address: 0x0009D56F
int BeginPlayerHangState(struct ObjectRecord *pvObject);

// Address: 0x0009D6D6
int WeaponState15EdgePass9D6D6(struct ObjectRecord *pvObject);

// Address: 0x0009D7C9
void WeaponState15Handler9D7C9(struct ObjectRecord *pvObject);

// Address: 0x0009D87A
int RunStandingEdgeMeasure(struct ObjectRecord *pvObject);

#ifdef __cplusplus
}
#endif

#endif
// Address: 0x000B1B1A
int TranslateMenuRequest();


