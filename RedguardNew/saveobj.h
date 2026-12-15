#ifndef SAVEOBJ_H
#define SAVEOBJ_H

#include <stdio.h>
#include <stdint.h>

#include "object.h"
#include "map.h"
#include "node.h"
#include "rope.h"
#include "combat.h"
#include "shell.h"

#ifdef __cplusplus
extern "C" {
#endif


// Address: 0x001F757C
extern int iSavedRopeCount1F757C;  // Address: 0x001F757C
extern int iSavedObjectCount1F7580;  // Address: 0x001F7580
extern int iSavedGridCount1F7584;  // Address: 0x001F7584
extern int iSavedShellCount1F7588;  // Address: 0x001F7588
extern int iUnknown1F758C;  // Address: 0x001F758C
extern int iSavedActiveObjectCount1F7590;  // Address: 0x001F7590
extern int iSavedCodeCount1F7594;  // Address: 0x001F7594

extern ObjectRecord **pvSavedObjectTable1A63EE;
extern CombatRecord **pvSavedCombatTable1A63F2;
extern CodeRecord **pvSavedCodeTable1A63F6;

// Address: 0x00192018
extern char strSavedShellName192018[130];

// Address: 0x00191830
extern char strSavedObjectName191830[9];

// Address: 0x001A63FA
extern char *pvSavedObjectName1A63FA;

#pragma pack(push, 1)
typedef struct SavedCodeRecord
{
    int32_t dwNext;  // 0x00
    int32_t dwLast;  // 0x04
    int iSerial;  // 0x08
    int iGridIndex;  // 0x0C
    IntPoint recPosition;  // 0x10
    char bMessageReadIndex;  // 0x1C
    char bBroadcastReadIndex;  // 0x1D
    char bUnknown1E;  // 0x1E
    int32_t dwScriptHookBlock;  // 0x1F
    int32_t dwScript;  // 0x23
    int32_t dwScriptDataStart;  // 0x27
    int32_t dwScriptDataEnd;  // 0x2B
    int32_t dwUnknown2F;  // 0x2F
    char bUnknown33;  // 0x33
    char bUnknown34;  // 0x34
    char bGateByte;  // 0x35
    int32_t dwLightBlock;  // 0x36
    int iScriptStackOffset;  // 0x3A
    int iRecordStackOffset;  // 0x3E
    int32_t dwStringBlock[6];  // 0x42
    int iUnknown5A;  // 0x5A
    int iUnknown5E;  // 0x5E
    int iUnknown62;  // 0x62
    int iUnknown66;  // 0x66
    int iUnknown6A;  // 0x6A
    int iUnknown6E;  // 0x6E
    char rgbUnknown72[90];  // 0x72
} SavedCodeRecord;
#pragma pack(pop)

RECORD_SIZE_CHECK(SavedCodeRecordSizeCheck, SavedCodeRecord, 0xCC, 204);

#pragma pack(push, 1)
typedef struct SavedRopeRecord
{
    int32_t dwMapChainNext;  // 0x00
    int32_t dwNext;  // 0x04
    int32_t dwPrev;  // 0x08
    unsigned char bRopeId;  // 0x0C
    unsigned char bRopeFlag;  // 0x0D
    int32_t dwAnimation;  // 0x0E
    IntPoint recPosition;  // 0x12
    int iUnknown1E;  // 0x1E
    int iUnknown22;  // 0x22
    int iUnknown26;  // 0x26
    int iUnknown2A;  // 0x2A
    int iUnknown2E;  // 0x2E
    int iUnknown32;  // 0x32
    int iUnknown36;  // 0x36
    int iUnknown3A;  // 0x3A
    int iSegmentCount;  // 0x3E
    int iUnknown42;  // 0x42
    int iUnknown46;  // 0x46
    int iUnknown4A;  // 0x4A
    int iUnknown4E;  // 0x4E
    int32_t dwLinkList;  // 0x52
    int iRopeGateSpeed;  // 0x56
    int iUnknown5A;  // 0x5A
    int iUnknown5E;  // 0x5E
    int iUnknown62;  // 0x62
    int iUnknown66;  // 0x66
    int iUnknown6A;  // 0x6A
    int32_t dwUnknown6E;  // 0x6E
    int rgUnknown72[6];  // 0x72
} SavedRopeRecord;
#pragma pack(pop)

RECORD_SIZE_CHECK(SavedRopeRecordSizeCheck, SavedRopeRecord, 0x8A, 138);

#pragma pack(push, 1)
typedef struct SavedShellRecord
{
    char strName[8];  // 0x00
    int32_t dwNext;  // 0x08
    char bFinished;  // 0x0C
    char bUnknown0D;  // 0x0D
    int32_t dwUnknown0E;  // 0x0E
    int32_t dwUnknown12;  // 0x12
    int32_t dwUnknown16;  // 0x16
    int32_t dwUnknown1A;  // 0x1A
    int32_t dwUnknown1E;  // 0x1E
    char rgbUnknown22[2];  // 0x22
    int32_t dwScript;  // 0x24
    int iUnknown28;  // 0x28
    int iUnknown2C;  // 0x2C
    int32_t dwUnknown30;  // 0x30
    int32_t dwUnknown34;  // 0x34
    int32_t dwUnknown38;  // 0x38
    int32_t dwUnknown3C;  // 0x3C
    int32_t dwUnknown40;  // 0x40
    int32_t dwUnknown44;  // 0x44
    int32_t dwScriptRunHandle[6];  // 0x48
    char rgbUnknown60[90];  // 0x60
} SavedShellRecord;
#pragma pack(pop)

RECORD_SIZE_CHECK(SavedShellRecordSizeCheck, SavedShellRecord, 0xBA, 186);

#pragma pack(push, 1)
typedef struct SavedObjectRecord
{
    int32_t dwNext;  // 0x00
    int32_t dwLast;  // 0x04, 0x00
    int32_t dwUnknown08;  // 0x08
    int32_t dwUnknown0C;  // 0x0C
    int iMapGridIndex;  // 0x10
    int16_t iId;  // 0x14, 0x12
    int32_t dwNameBlock;  // 0x16
    unsigned char rgbUnknown1A[2];  // 0x1A
    int32_t dwRuntimeLocalList;  // 0x1C
    unsigned char bRuntimeLocalCount;  // 0x20, 0x1C
    int32_t dwPositionBlock;  // 0x21
    int32_t dwUnknown25;  // 0x25, 0xC3, 0xC7
    unsigned char bUnknown29;  // 0x29
    unsigned char bUnknown2A;  // 0x2A
    unsigned char bUnknown2B;  // 0x2B
    unsigned char bUnknown2C;  // 0x2C
    unsigned char bUnknown2D;  // 0x2D
    unsigned char bUnknown2E;  // 0x2E
    unsigned char bUnknown2F;  // 0x2F
    unsigned char bUnknown30;  // 0x30
    unsigned char bUnknown31;  // 0x31
    unsigned char bUnknown32;  // 0x32
    unsigned char bUnknown33;  // 0x33
    unsigned char bUnknown34;  // 0x34
    unsigned char bUnknown35;  // 0x35
    unsigned char bUnknown36;  // 0x36
    unsigned char bUnknown37;  // 0x37
    unsigned char bUnknown38;  // 0x38
    unsigned char rgbUnknown39[96];  // 0x39
    unsigned char bUnknown99;  // 0x99
    unsigned char bUnknown9A;  // 0x9A
    unsigned char bUnknown9B;  // 0x9B
    unsigned char bUnknown9C;  // 0x9C
    unsigned char rgbUnknown9D[24];  // 0x9D
    unsigned char rgbUnknownB5[12];  // 0xB5
    unsigned char b3DArtObject;  // 0xC1
    unsigned char bUnknown0C2;  // 0x0C2
    int32_t dwUnknown0C3;  // 0xC3, 0x25, 0xC7
    int32_t dwUnknown0C7;  // 0xC7
    IntPoint recPosition;  // 0x0CB
    int iPositionX2;  // 0x0D7, 0x0D7
    int iPositionY2;  // 0x0DB
    int iPositionZ2;  // 0x0DF
    IntPoint recTargetPosition;  // 0x0E3
    unsigned char bUnknown0EF;  // 0x0EF
    unsigned char bUnknown0F0;  // 0x0F0
    unsigned char bUnknown0F1;  // 0x0F1
    unsigned char bUnknown0F2;  // 0x0F2
    unsigned char bUnknown0F3;  // 0x0F3
    unsigned char bUnknown0F4;  // 0x0F4
    unsigned char bUnknown0F5;  // 0x0F5
    unsigned char bUnknown0F6;  // 0x0F6
    unsigned char bUnknown0F7;  // 0x0F7
    unsigned char bUnknown0F8;  // 0x0F8
    unsigned char bUnknown0F9;  // 0x0F9
    unsigned char bUnknown0FA;  // 0x0FA
    int iPositionX3;  // 0x0FB
    int iPositionY3;  // 0x0FF
    int iPositionZ3;  // 0x103
    unsigned char bUnknown107;  // 0x107
    unsigned char bUnknown108;  // 0x108
    unsigned char bUnknown109;  // 0x109
    unsigned char bUnknown10A;  // 0x10A
    unsigned char bUnknown10B;  // 0x10B
    unsigned char bUnknown10C;  // 0x10C
    unsigned char bUnknown10D;  // 0x10D
    unsigned char bUnknown10E;  // 0x10E
    unsigned char bUnknown10F;  // 0x10F
    unsigned char bUnknown110;  // 0x110
    unsigned char bUnknown111;  // 0x111
    unsigned char bUnknown112;  // 0x112
    unsigned char bUnknown113;  // 0x113
    unsigned char bUnknown114;  // 0x114
    unsigned char bUnknown115;  // 0x115
    unsigned char bUnknown116;  // 0x116
    unsigned char bUnknown117;  // 0x117
    unsigned char bUnknown118;  // 0x118
    unsigned char bUnknown119;  // 0x119
    unsigned char bUnknown11A;  // 0x11A
    unsigned char bUnknown11B;  // 0x11B
    unsigned char bUnknown11C;  // 0x11C
    unsigned char bUnknown11D;  // 0x11D
    unsigned char bUnknown11E;  // 0x11E
    unsigned char bUnknown11F;  // 0x11F
    int iUnknown120;  // 0x120
    int iUnknown124;  // 0x124, 0x7FF
    unsigned char bUnknown128;  // 0x128
    unsigned char bUnknown129;  // 0x129
    unsigned char bUnknown12A;  // 0x12A
    unsigned char bUnknown12B;  // 0x12B
    unsigned char bUnknown12C;  // 0x12C
    unsigned char bUnknown12D;  // 0x12D
    unsigned char bUnknown12E;  // 0x12E
    unsigned char bUnknown12F;  // 0x12F
    unsigned char bUnknown130;  // 0x130
    unsigned char bUnknown131;  // 0x131
    unsigned char bUnknown132;  // 0x132
    unsigned char bUnknown133;  // 0x133
    unsigned char bUnknown134;  // 0x134
    unsigned char bUnknown135;  // 0x135
    unsigned char bUnknown136;  // 0x136
    unsigned char bUnknown137;  // 0x137
    unsigned char bUnknown138;  // 0x138
    unsigned char bUnknown139;  // 0x139
    unsigned char bUnknown13A;  // 0x13A
    unsigned char bUnknown13B;  // 0x13B
    unsigned char bUnknown13C;  // 0x13C
    unsigned char bUnknown13D;  // 0x13D
    unsigned char bUnknown13E;  // 0x13E
    unsigned char bUnknown13F;  // 0x13F
    unsigned char bUnknown140;  // 0x140
    unsigned char bUnknown141;  // 0x141
    unsigned char bUnknown142;  // 0x142
    unsigned char bUnknown143;  // 0x143
    unsigned char bUnknown144;  // 0x144
    unsigned char bUnknown145;  // 0x145
    unsigned char bUnknown146;  // 0x146
    unsigned char bUnknown147;  // 0x147
    unsigned char bUnknown148;  // 0x148
    unsigned char bUnknown149;  // 0x149
    unsigned char bUnknown14A;  // 0x14A
    unsigned char bUnknown14B;  // 0x14B
    unsigned char bUnknown14C;  // 0x14C
    unsigned char bUnknown14D;  // 0x14D
    unsigned char bUnknown14E;  // 0x14E
    unsigned char bUnknown14F;  // 0x14F
    unsigned char bUnknown150;  // 0x150
    unsigned char bUnknown151;  // 0x151
    unsigned char bUnknown152;  // 0x152
    unsigned char bUnknown153;  // 0x153
    unsigned char bUnknown154;  // 0x154
    unsigned char bUnknown155;  // 0x155
    unsigned char bUnknown156;  // 0x156
    unsigned char bUnknown157;  // 0x157
    unsigned char bUnknown158;  // 0x158
    unsigned char bUnknown159;  // 0x159
    unsigned char bUnknown15A;  // 0x15A
    unsigned char bUnknown15B;  // 0x15B
    int iUnknown15C;  // 0x15C
    int iAngle160;  // 0x160
    int iVelocity164;  // 0x164
    unsigned char bUnknown168;  // 0x168
    unsigned char bUnknown169;  // 0x169
    unsigned char bUnknown16A;  // 0x16A
    unsigned char bUnknown16B;  // 0x16B
    unsigned char bUnknown16C;  // 0x16C
    unsigned char bUnknown16D;  // 0x16D
    unsigned char bUnknown16E;  // 0x16E
    unsigned char bUnknown16F;  // 0x16F
    unsigned char bUnknown170;  // 0x170
    unsigned char bUnknown171;  // 0x171
    unsigned char bUnknown172;  // 0x172
    unsigned char bUnknown173;  // 0x173
    unsigned char bUnknown174;  // 0x174
    unsigned char bUnknown175;  // 0x175
    unsigned char bUnknown176;  // 0x176
    unsigned char bUnknown177;  // 0x177
    unsigned char bUnknown178;  // 0x178
    unsigned char bUnknown179;  // 0x179
    unsigned char bUnknown17A;  // 0x17A
    unsigned char bUnknown17B;  // 0x17B
    unsigned char bUnknown17C;  // 0x17C
    unsigned char bUnknown17D;  // 0x17D
    unsigned char bUnknown17E;  // 0x17E
    unsigned char bUnknown17F;  // 0x17F
    unsigned char bUnknown180;  // 0x180
    unsigned char bUnknown181;  // 0x181
    unsigned char bUnknown182;  // 0x182
    unsigned char bUnknown183;  // 0x183
    unsigned char bUnknown184;  // 0x184
    unsigned char bUnknown185;  // 0x185
    unsigned char bUnknown186;  // 0x186
    unsigned char bUnknown187;  // 0x187
    unsigned char bUnknown188;  // 0x188
    unsigned char bUnknown189;  // 0x189
    unsigned char bUnknown18A;  // 0x18A
    unsigned char bUnknown18B;  // 0x18B
    unsigned char bUnknown18C;  // 0x18C
    unsigned char bUnknown18D;  // 0x18D
    int32_t iCompassLast18E;  // 0x18E
    int32_t iCompassMove192;  // 0x192
    int32_t iCompassCount196;  // 0x196
    unsigned char bUnknown19A;  // 0x19A
    unsigned char bUnknown19B;  // 0x19B
    unsigned char bUnknown19C;  // 0x19C
    unsigned char bUnknown19D;  // 0x19D
    unsigned char bUnknown19E;  // 0x19E
    unsigned char bUnknown19F;  // 0x19F
    unsigned char bUnknown1A0;  // 0x1A0
    unsigned char bUnknown1A1;  // 0x1A1
    unsigned char bUnknown1A2;  // 0x1A2
    unsigned char bUnknown1A3;  // 0x1A3
    unsigned char bUnknown1A4;  // 0x1A4
    int32_t dwLocation;  // 0x1A5
    int16_t wUnknown1A9;  // 0x1A9, 0x150
    int32_t dwGateRecord;  // 0x1AB
    unsigned char bRopeId;  // 0x1AF
    unsigned char bUnknown1B0;  // 0x1B0
    unsigned char bSlideFlag;  // 0x1B1
    unsigned char bFallFlag;  // 0x1B2
    unsigned char bJumpState;  // 0x1B3
    unsigned char bWeaponState;  // 0x1B4
    unsigned char bWeaponStateNext;  // 0x1B5
    int iActionFlag;  // 0x1B6, 0x1B6, 0x1B9, 0x1BA
    int iAction;  // 0x1BA, 0x1BA, 0x1BD, 0x1B6
    unsigned char bUnknown1BE;  // 0x1BE
    unsigned char bUnknown1BF;  // 0x1BF
    unsigned char bUnknown1C0;  // 0x1C0
    unsigned char bUnknown1C1;  // 0x1C1
    int iJumpTargetY1C2;  // 0x1C2
    signed char bJumpTimer1C6;  // 0x1C6
    unsigned char bUnknown1C7;  // 0x1C7
    unsigned char bUnknown1C8;  // 0x1C8
    unsigned char bUnknown1C9;  // 0x1C9
    unsigned char bUnknown1CA;  // 0x1CA
    unsigned char bUnknown1CB;  // 0x1CB
    unsigned char bUnknown1CC;  // 0x1CC
    unsigned char bUnknown1CD;  // 0x1CD
    unsigned char bUnknown1CE;  // 0x1CE
    unsigned char bUnknown1CF;  // 0x1CF
    unsigned char bUnknown1D0;  // 0x1D0
    unsigned char bUnknown1D1;  // 0x1D1
    unsigned char bUnknown1D2;  // 0x1D2
    unsigned char bUnknown1D3;  // 0x1D3
    int32_t dwUnknown1D4;  // 0x1D4
    int32_t dwUnknown1D8;  // 0x1D8
    unsigned char bDeepWaterState;  // 0x1DC
    unsigned char bUnknown1DD;  // 0x1DD
    unsigned char bUnknown1DE;  // 0x1DE
    unsigned char bUnknown1DF;  // 0x1DF
    unsigned char bUnknown1E0;  // 0x1E0
    unsigned char bUnknown1E1;  // 0x1E1
    unsigned char bUnknown1E2;  // 0x1E2
    unsigned char bUnknown1E3;  // 0x1E3
    unsigned char bUnknown1E4;  // 0x1E4
    unsigned char bUnknown1E5;  // 0x1E5
    unsigned char bUnknown1E6;  // 0x1E6
    unsigned char bUnknown1E7;  // 0x1E7
    unsigned char bUnknown1E8;  // 0x1E8, 0x1DF
    int32_t dwNodeMap;  // 0x1E9
    int iNodeIndex;  // 0x1ED
    int iDestinationNodeIndex;  // 0x1F1
    unsigned char bUnknown1F5;  // 0x1F5
    unsigned char bUnknown1F6;  // 0x1F6
    unsigned char bUnknown1F7;  // 0x1F7
    unsigned char bUnknown1F8;  // 0x1F8
    unsigned char bUnknown1F9;  // 0x1F9
    unsigned char bUnknown1FA;  // 0x1FA
    unsigned char bUnknown1FB;  // 0x1FB
    unsigned char bUnknown1FC;  // 0x1FC
    unsigned char bWeaponDrawn;  // 0x1FD
    unsigned char bTorchBurn;  // 0x1FE
    unsigned char bTorchBurnLeft;  // 0x1FF
    unsigned char bTorchItemKey;  // 0x200
    unsigned char bUnknown201;  // 0x201
    unsigned char bUnknown202;  // 0x202
    unsigned char bUnknown203;  // 0x203
    unsigned char bUnknown204;  // 0x204
    unsigned char bUnknown205;  // 0x205
    unsigned char bUnknown206;  // 0x206
    unsigned char bUnknown207;  // 0x207
    unsigned char bUnknown208;  // 0x208
    unsigned char bUnknown209;  // 0x209
    unsigned char bUnknown20A;  // 0x20A
    unsigned char bUnknown20B;  // 0x20B
    unsigned char bUnknown20C;  // 0x20C
    unsigned char bUnknown20D;  // 0x20D
    unsigned char bUnknown20E;  // 0x20E
    unsigned char bUnknown20F;  // 0x20F
    unsigned char bUnknown210;  // 0x210
    unsigned char bUnknown211;  // 0x211
    unsigned char bUnknown212;  // 0x212
    unsigned char bUnknown213;  // 0x213
    unsigned char bUnknown214;  // 0x214
    unsigned char bUnknown215;  // 0x215
    unsigned char bUnknown216;  // 0x216
    unsigned char bUnknown217;  // 0x217
    unsigned char bUnknown218;  // 0x218
    unsigned char bUnknown219;  // 0x219
    unsigned char bUnknown21A;  // 0x21A
    unsigned char bUnknown21B;  // 0x21B
    unsigned char bUnknown21C;  // 0x21C
    unsigned char bUnknown21D;  // 0x21D
    unsigned char bUnknown21E;  // 0x21E
    unsigned char bUnknown21F;  // 0x21F
    unsigned char bUnknown220;  // 0x220
    int32_t dwSphere;  // 0x221
    int32_t dwVSphere;  // 0x225
    int32_t dwUnknown229;  // 0x229
    int16_t wSphereScaleHeader;  // 0x22D
    int32_t dwUnknown22F;  // 0x22F
    unsigned char rgbUnknown233[4];  // 0x233
    unsigned char bActive;  // 0x237
    unsigned char bHidden;  // 0x238
    unsigned char bDead;  // 0x239
    unsigned char bUnknown23A;  // 0x23A
    int32_t dwCombat;  // 0x23B
    int32_t dwLight;  // 0x23F
    int32_t dwFlat;  // 0x243
    int32_t dwAiAnimation;  // 0x247
    int32_t dwAnimation;  // 0x24B
    int16_t wCharacterAnimationFrame;  // 0x24F
    int16_t wCharacterAnimationHandle;  // 0x251
    unsigned char bUnknown253;  // 0x253
    unsigned char bUnknown254;  // 0x254
    int16_t wUnknown255;  // 0x255
    int16_t iAnimationGroup;  // 0x257, 0x255
    unsigned char bMessageReadIndex;  // 0x259
    unsigned char bBroadcastReadIndex;  // 0x25A
    unsigned char bUnknown25B;  // 0x25B
    int32_t dwUnknown25C;  // 0x25C
    int32_t dwScript;  // 0x260
    int32_t dwUnknown264;  // 0x264
    int32_t dwUnknown268;  // 0x268
    int32_t dwUnknown26C;  // 0x26C
    unsigned char rgbUnknown270[2];  // 0x270
    int32_t dwFamily;  // 0x272
    int iScriptStackOffset;  // 0x276
    int iRecordStackOffset;  // 0x27A
    unsigned char bUnknown27E;  // 0x27E
    int32_t dwStringBlock[6];  // 0x27F
    int32_t dwScriptRunHandle[6];  // 0x297
    unsigned char rgbUnknown2AF[96];  // 0x2AF
} SavedObjectRecord;
#pragma pack(pop)


RECORD_SIZE_CHECK(SavedObjectRecordSizeCheck, SavedObjectRecord, 0x30F, 783);

#pragma pack(push, 1)
typedef struct SavedCombatRecord
{
    int32_t dwNext;  // 0x00
    int32_t dwObject;  // 0x04
    int32_t dwUnknown008;  // 0x08
    int iSerial;  // 0x0C
    unsigned char rgbUnknown10[36];  // 0x10
    unsigned char bUnknown34;  // 0x34
    unsigned char bUnknown35;  // 0x35
    unsigned char bUnknown36;  // 0x36
    unsigned char bUnknown37;  // 0x37
    int iCombatMode;  // 0x38
    int iAttackMinRange;  // 0x3C
    int iAttackMaxRange;  // 0x40
    int iIdealRange;  // 0x44
    int iCurrentAttackSlot;  // 0x48
    int iDefendIndex;  // 0x4C
    int iCombatCurrentAnimation;  // 0x50
    int iMass;  // 0x54
    int iStrength;  // 0x58
    int iArmor;  // 0x5C
    unsigned char bUnknown60;  // 0x60
    unsigned char bUnknown61;  // 0x61
    unsigned char bUnknown62;  // 0x62
    unsigned char bUnknown63;  // 0x63
    unsigned char bUnknown64;  // 0x64
    unsigned char bUnknown65;  // 0x65
    unsigned char bUnknown66;  // 0x66
    unsigned char bUnknown67;  // 0x67
    unsigned char bUnknown68;  // 0x68
    unsigned char bUnknown69;  // 0x69
    unsigned char bUnknown6A;  // 0x6A
    unsigned char bUnknown6B;  // 0x6B
    unsigned char bUnknown6C;  // 0x6C
    unsigned char bUnknown6D;  // 0x6D
    unsigned char bUnknown6E;  // 0x6E
    unsigned char bUnknown6F;  // 0x6F
    unsigned char bUnknown70;  // 0x70
    unsigned char bUnknown71;  // 0x71
    unsigned char bUnknown72;  // 0x72
    unsigned char bUnknown73;  // 0x73
    unsigned char bUnknown74;  // 0x74
    unsigned char bUnknown75;  // 0x75
    unsigned char bUnknown76;  // 0x76
    unsigned char bUnknown77;  // 0x77
    unsigned char bUnknown78;  // 0x78
    unsigned char bUnknown79;  // 0x79
    unsigned char bUnknown7A;  // 0x7A
    unsigned char bUnknown7B;  // 0x7B
    unsigned char bUnknown7C;  // 0x7C
    unsigned char bUnknown7D;  // 0x7D
    unsigned char bUnknown7E;  // 0x7E
    unsigned char bUnknown7F;  // 0x7F
    unsigned char bUnknown80;  // 0x80
    unsigned char bUnknown81;  // 0x81
    unsigned char bUnknown82;  // 0x82
    unsigned char bUnknown83;  // 0x83
    unsigned char bUnknown84;  // 0x84
    unsigned char bUnknown85;  // 0x85
    unsigned char bUnknown86;  // 0x86
    unsigned char bUnknown87;  // 0x87
    unsigned char bUnknown88;  // 0x88
    unsigned char bUnknown89;  // 0x89
    unsigned char bUnknown8A;  // 0x8A
    unsigned char bUnknown8B;  // 0x8B
    unsigned char bUnknown8C;  // 0x8C
    unsigned char bUnknown8D;  // 0x8D
    unsigned char bUnknown8E;  // 0x8E
    unsigned char bUnknown8F;  // 0x8F
    unsigned char bUnknown90;  // 0x90
    unsigned char bUnknown91;  // 0x91
    unsigned char bUnknown92;  // 0x92
    unsigned char bUnknown93;  // 0x93
    unsigned char bUnknown94;  // 0x94
    unsigned char bUnknown95;  // 0x95
    unsigned char bUnknown96;  // 0x96
    int32_t dwFightSphere;  // 0x97
    unsigned char rgbUnknown9B[49];  // 0x9B
    int32_t dwDefendSphere;  // 0xCC
    unsigned char rgbUnknownD0[49];  // 0xD0
    int32_t dwTauntList;  // 0x101
    int32_t dwrgpAttack[9];  // 0x105
    int32_t dwrgpDefend[4];  // 0x129
    int iStamina;  // 0x139
    int iDeadPanicGroup;  // 0x13D
    int iCombatTargetHitCount;  // 0x141
    int iAttackedByArmedAttacker;  // 0x145
    unsigned char bUnknown149;  // 0x149
    unsigned char bUnknown14A;  // 0x14A
    unsigned char bUnknown14B;  // 0x14B
    unsigned char bUnknown14C;  // 0x14C
    int iCombatAnimationState;  // 0x14D
    unsigned char bUnknown151;  // 0x151
    unsigned char bUnknown152;  // 0x152
    unsigned char bUnknown153;  // 0x153
    unsigned char bUnknown154;  // 0x154
    unsigned char bUnknown155;  // 0x155
    unsigned char bUnknown156;  // 0x156
    unsigned char bUnknown157;  // 0x157
    unsigned char bUnknown158;  // 0x158
    unsigned char bUnknown159;  // 0x159
    unsigned char bUnknown15A;  // 0x15A
    unsigned char bUnknown15B;  // 0x15B
    unsigned char bUnknown15C;  // 0x15C
    int iAlignment;  // 0x15D
    int iAttackSkill;  // 0x161
    int iDefenseSkill;  // 0x165
    int iAggression;  // 0x169
    int iDefensiveness;  // 0x16D
    int iAllied;  // 0x171
    int iCombatGroup;  // 0x175
    int bDialogLineInUse;  // 0x179, 0x17D
    int iDialogLineIndex;  // 0x17D
    int iDialogEntrySlot;  // 0x181
    int iChattiness;  // 0x185
    int iTwitchiness;  // 0x189
    unsigned char bDialogFlags;  // 0x18D
    int iCompassLast18E;  // 0x18E
    int iCompassMove192;  // 0x192
    int iCompassCount196;  // 0x196
    unsigned char bUnknown19A;  // 0x19A
    unsigned char bUnknown19B;  // 0x19B
    unsigned char bUnknown19C;  // 0x19C
    unsigned char bUnknown19D;  // 0x19D
    unsigned char bUnknown19E;  // 0x19E
    unsigned char bUnknown19F;  // 0x19F
    unsigned char bUnknown1A0;  // 0x1A0
    unsigned char bUnknown1A1;  // 0x1A1
    int iWeaponTimer;  // 0x1A2
} SavedCombatRecord;
#pragma pack(pop)


RECORD_SIZE_CHECK(SavedCombatRecordSizeCheck, SavedCombatRecord, 0x1A6, 422);

// Address: 0x000A2753
// Address: 0x000A2159
int PutSaveMap(FILE *file);

int GetSaveMap(FILE *file);

// Address: 0x000A320D
ObjectRecord *GetSaveObject(FILE *file);

// Address: 0x000A2CF4
char *PutSaveObject(ObjectRecord *pvObject, FILE *file);

// Address: 0x000A424E
CodeRecord *GetSaveCode(FILE *file);

// Address: 0x000A4442
RopeRecord *GetSaveRope(FILE *file);

// Address: 0x000A499F
ShellRecord *GetSaveShell(FILE *file);

// Address: 0x000A4C0A
int GetSaveFamilyData(FILE *file);

// Address: 0x000A3D67
ObjectRecord *IdToObject(int iId);

// Address: 0x000A3E1C
ObjectRecord *FindSavedObjectById(int iId);

// Address: 0x000A3EA7
int ObjectToSavedId(ObjectRecord *pvObject);

// Address: 0x000A3F0D
CodeRecord *IdToCode(int iId);

// Address: 0x000A3C16
RopeRecord *IdToRope(int iId);

// Address: 0x000A3CB1
NodeMapRecord *IdToNodeMap(int iId);

// Address: 0x000A4030
CombatRecord *IdToCombat(int iId);

#ifdef __cplusplus
}
#endif

#endif
