#ifndef SYSTEM_H
#define SYSTEM_H

#include "andyvid.h"

#include "disk.h"

#include "object.h"

#define BITMAP_DATA_SLOT_COUNT 6
#define BITMAP_TILE_SIZE 0x100

#pragma pack(push, 1)

typedef struct BitmapEntry
{
    struct BitmapEntry * pNext;  // 0x00
    struct BitmapEntry * pPrev;  // 0x04
    int16_t wUnknown8;  // 0x08
    int16_t iIndex;  // 0x0A
    int16_t iTotalBitmaps;  // 0x0C
    int16_t wUnknown14;  // 0x0E, 0x10
    int16_t wUnknown10;  // 0x10
    int16_t wUnknown12;  // 0x12
    int16_t wWidth;  // 0x14
    int16_t wHeight;  // 0x16
    int * rgpiBitmapData;  // 0x18
    char bUnknown1C;  // 0x1C
    int iUnknown1D;  // 0x1D
    int16_t wHeightOffset;  // 0x21, 0x10
    int iHalfHeight;  // 0x23
    int iArea;  // 0x27
    struct BitmapEntry ** rgpChainEntries;  // 0x2B
} BitmapEntry;

typedef struct GxaBitmapRecord
{
    int iUnknown0;  // 0x00, 0x10
    int iUnknown4;  // 0x04, 0x12
    int iWidth;  // 0x08, 0x14
    int iHeight;  // 0x0C, 0x16
    int iRecordSize;  // 0x10
    unsigned char * rgbPalette;  // 0x14
    unsigned char * pvBitmapData;  // 0x18
    struct GxaBitmapRecord * pNext;  // 0x1C
} GxaBitmapRecord;

#pragma pack(pop)

RECORD_SIZE_CHECK(BitmapEntrySizeCheck, BitmapEntry, 47, 63);
RECORD_SIZE_CHECK(GxaBitmapRecordSizeCheck, GxaBitmapRecord, 32, 44);

#define GXA_DECOMPRESS_WORK_SIZE 0x3134

#define GXA_WINDOW_SIZE 0x2000

#define GXA_FLUSH_SIZE 0x1000

#define GXA_INPUT_SIZE 0x800

#define GXA_LITERAL_COUNT 0x100

#define GXA_LENGTH_SYMBOL_COUNT 16

#define GXA_OFFSET_SYMBOL_COUNT 64

#define GXA_LENGTH_BASE_SIZE (GXA_LENGTH_SYMBOL_COUNT * 2)

#define GXA_DECODE_TABLE_SIZE 0x100

#define GXA_SHORT_TABLE_SIZE 0x80

#define GXA_TABLE_MARKER 0xFF

#define GXA_SYMBOL_END 0x305

#define GXA_SYMBOL_ERROR 0x306

#define GXA_END_LENGTH_CHECK 0x10E

#define GXA_DECODE_SYMBOL_COUNT 314

#define GXA_DECODE_TREE_SIZE (2 * GXA_DECODE_SYMBOL_COUNT)

#define GXA_DECODE_NODE_SIZE (2 * GXA_DECODE_SYMBOL_COUNT)

#define GXA_DECODE_LINK_SIZE (3 * GXA_DECODE_SYMBOL_COUNT - 1)

#define GXA_DECODE_ROOT_INDEX (2 * GXA_DECODE_SYMBOL_COUNT - 2)

#define GXA_DECODE_LEAF_BASE (2 * GXA_DECODE_SYMBOL_COUNT - 1)

#define GXA_DECODE_REBUILD_COUNT 0x8000

#define GXA_DECODE_WINDOW_SIZE 0x1000

#define GXA_DECODE_WINDOW_FILL 4036

#define GXA_DECODE_MATCH_BIAS 253

#define GXA_DECODE_PROGRESS_STEP 0x400

#define GXA_COMPRESS_NIL 0x1000

#define GXA_COMPRESS_LINK_SIZE (GXA_COMPRESS_NIL + 1)

#define GXA_COMPRESS_CHAIN_SIZE (GXA_COMPRESS_NIL + GXA_LITERAL_COUNT + 1)

#define GXA_COMPRESS_FIRST_LEVEL_BASE (GXA_COMPRESS_NIL + 1)

#define GXA_COMPRESS_MAX_MATCH 60

#define GXA_COMPRESS_MIN_MATCH 2

#define GXA_COMPRESS_MIRROR_BASE (GXA_DECODE_WINDOW_SIZE + 1)

#define GXA_COMPRESS_MIRROR_COUNT (GXA_COMPRESS_MAX_MATCH - 1)

#define GXA_COMPRESS_OFFSET_BITS 6

#define GXA_COMPRESS_OFFSET_CODE_COUNT (GXA_DECODE_WINDOW_SIZE >> GXA_COMPRESS_OFFSET_BITS)

#define GXA_COMPRESS_MATCH_OFFSET(wPosition, wNode) ((int16_t)(((wPosition) - (wNode)) & 0xFFF) - 1)

#define GXA_MIN_OFFSET_BITS 4
#define GXA_MAX_OFFSET_BITS 6

typedef struct GxaDecompressState
{
    int iChecksumFlag;  // 0x00
    FILE *file;  // 0x04
    FILE *fileTarget;  // 0x08
    uint32_t dwChecksum;  // 0x0C
} GxaDecompressState;

typedef struct GxaCompressState
{
    uint16_t wCodeBits;  // 0x00
    uint16_t wCode;  // 0x02
    int16_t wMatchLength;  // 0x04
    int16_t wMatchOffset;  // 0x06
} GxaCompressState;

// Address: 0x0033E246
extern GxaCompressState recGxaCompressState;

struct GxaDecompressWork;

typedef int (*SYSTEM_GXA_BLOCK_READER)(unsigned char *pvSource, int *piCount, GxaDecompressState *pState);

typedef void (*SYSTEM_GXA_BLOCK_WRITER)(unsigned char *pvSource, int *piCount, GxaDecompressState *pState);

typedef struct GxaDecompressWork
{
    int iUnknown0;  // 0x00
    int iMode;  // 0x04
    int iWindowCount;  // 0x08
    int iOffsetBits;  // 0x0C
    unsigned int dwOffsetMask;  // 0x10
    unsigned int dwBitBuffer;  // 0x14
    int iBitCount;  // 0x18
    int iInputIndex;  // 0x1C
    int iInputCount;  // 0x20
    GxaDecompressState *pState;  // 0x24
    SYSTEM_GXA_BLOCK_READER pfnInput;  // 0x28
    SYSTEM_GXA_BLOCK_WRITER pfnOutput;  // 0x2C
    unsigned char rgbWindow[GXA_WINDOW_SIZE];  // 0x0030
    unsigned char bUnknown2030;  // 0x2030
    unsigned char bUnknown2031;  // 0x2031
    unsigned char bUnknown2032;  // 0x2032
    unsigned char bUnknown2033;  // 0x2033
    unsigned char bUnknown2034;  // 0x2034
    unsigned char bUnknown2035;  // 0x2035
    unsigned char bUnknown2036;  // 0x2036
    unsigned char bUnknown2037;  // 0x2037
    unsigned char bUnknown2038;  // 0x2038
    unsigned char bUnknown2039;  // 0x2039
    unsigned char bUnknown203A;  // 0x203A
    unsigned char bUnknown203B;  // 0x203B
    unsigned char bUnknown203C;  // 0x203C
    unsigned char bUnknown203D;  // 0x203D
    unsigned char bUnknown203E;  // 0x203E
    unsigned char bUnknown203F;  // 0x203F
    unsigned char bUnknown2040;  // 0x2040
    unsigned char bUnknown2041;  // 0x2041
    unsigned char bUnknown2042;  // 0x2042
    unsigned char bUnknown2043;  // 0x2043
    unsigned char bUnknown2044;  // 0x2044
    unsigned char bUnknown2045;  // 0x2045
    unsigned char bUnknown2046;  // 0x2046
    unsigned char bUnknown2047;  // 0x2047
    unsigned char bUnknown2048;  // 0x2048
    unsigned char bUnknown2049;  // 0x2049
    unsigned char bUnknown204A;  // 0x204A
    unsigned char bUnknown204B;  // 0x204B
    unsigned char bUnknown204C;  // 0x204C
    unsigned char bUnknown204D;  // 0x204D
    unsigned char bUnknown204E;  // 0x204E
    unsigned char bUnknown204F;  // 0x204F
    unsigned char bUnknown2050;  // 0x2050
    unsigned char bUnknown2051;  // 0x2051
    unsigned char bUnknown2052;  // 0x2052
    unsigned char bUnknown2053;  // 0x2053
    unsigned char bUnknown2054;  // 0x2054
    unsigned char bUnknown2055;  // 0x2055
    unsigned char bUnknown2056;  // 0x2056
    unsigned char bUnknown2057;  // 0x2057
    unsigned char bUnknown2058;  // 0x2058
    unsigned char bUnknown2059;  // 0x2059
    unsigned char bUnknown205A;  // 0x205A
    unsigned char bUnknown205B;  // 0x205B
    unsigned char bUnknown205C;  // 0x205C
    unsigned char bUnknown205D;  // 0x205D
    unsigned char bUnknown205E;  // 0x205E
    unsigned char bUnknown205F;  // 0x205F
    unsigned char bUnknown2060;  // 0x2060
    unsigned char bUnknown2061;  // 0x2061
    unsigned char bUnknown2062;  // 0x2062
    unsigned char bUnknown2063;  // 0x2063
    unsigned char bUnknown2064;  // 0x2064
    unsigned char bUnknown2065;  // 0x2065
    unsigned char bUnknown2066;  // 0x2066
    unsigned char bUnknown2067;  // 0x2067
    unsigned char bUnknown2068;  // 0x2068
    unsigned char bUnknown2069;  // 0x2069
    unsigned char bUnknown206A;  // 0x206A
    unsigned char bUnknown206B;  // 0x206B
    unsigned char bUnknown206C;  // 0x206C
    unsigned char bUnknown206D;  // 0x206D
    unsigned char bUnknown206E;  // 0x206E
    unsigned char bUnknown206F;  // 0x206F
    unsigned char bUnknown2070;  // 0x2070
    unsigned char bUnknown2071;  // 0x2071
    unsigned char bUnknown2072;  // 0x2072
    unsigned char bUnknown2073;  // 0x2073
    unsigned char bUnknown2074;  // 0x2074
    unsigned char bUnknown2075;  // 0x2075
    unsigned char bUnknown2076;  // 0x2076
    unsigned char bUnknown2077;  // 0x2077
    unsigned char bUnknown2078;  // 0x2078
    unsigned char bUnknown2079;  // 0x2079
    unsigned char bUnknown207A;  // 0x207A
    unsigned char bUnknown207B;  // 0x207B
    unsigned char bUnknown207C;  // 0x207C
    unsigned char bUnknown207D;  // 0x207D
    unsigned char bUnknown207E;  // 0x207E
    unsigned char bUnknown207F;  // 0x207F
    unsigned char bUnknown2080;  // 0x2080
    unsigned char bUnknown2081;  // 0x2081
    unsigned char bUnknown2082;  // 0x2082
    unsigned char bUnknown2083;  // 0x2083
    unsigned char bUnknown2084;  // 0x2084
    unsigned char bUnknown2085;  // 0x2085
    unsigned char bUnknown2086;  // 0x2086
    unsigned char bUnknown2087;  // 0x2087
    unsigned char bUnknown2088;  // 0x2088
    unsigned char bUnknown2089;  // 0x2089
    unsigned char bUnknown208A;  // 0x208A
    unsigned char bUnknown208B;  // 0x208B
    unsigned char bUnknown208C;  // 0x208C
    unsigned char bUnknown208D;  // 0x208D
    unsigned char bUnknown208E;  // 0x208E
    unsigned char bUnknown208F;  // 0x208F
    unsigned char bUnknown2090;  // 0x2090
    unsigned char bUnknown2091;  // 0x2091
    unsigned char bUnknown2092;  // 0x2092
    unsigned char bUnknown2093;  // 0x2093
    unsigned char bUnknown2094;  // 0x2094
    unsigned char bUnknown2095;  // 0x2095
    unsigned char bUnknown2096;  // 0x2096
    unsigned char bUnknown2097;  // 0x2097
    unsigned char bUnknown2098;  // 0x2098
    unsigned char bUnknown2099;  // 0x2099
    unsigned char bUnknown209A;  // 0x209A
    unsigned char bUnknown209B;  // 0x209B
    unsigned char bUnknown209C;  // 0x209C
    unsigned char bUnknown209D;  // 0x209D
    unsigned char bUnknown209E;  // 0x209E
    unsigned char bUnknown209F;  // 0x209F
    unsigned char bUnknown20A0;  // 0x20A0
    unsigned char bUnknown20A1;  // 0x20A1
    unsigned char bUnknown20A2;  // 0x20A2
    unsigned char bUnknown20A3;  // 0x20A3
    unsigned char bUnknown20A4;  // 0x20A4
    unsigned char bUnknown20A5;  // 0x20A5
    unsigned char bUnknown20A6;  // 0x20A6
    unsigned char bUnknown20A7;  // 0x20A7
    unsigned char bUnknown20A8;  // 0x20A8
    unsigned char bUnknown20A9;  // 0x20A9
    unsigned char bUnknown20AA;  // 0x20AA
    unsigned char bUnknown20AB;  // 0x20AB
    unsigned char bUnknown20AC;  // 0x20AC
    unsigned char bUnknown20AD;  // 0x20AD
    unsigned char bUnknown20AE;  // 0x20AE
    unsigned char bUnknown20AF;  // 0x20AF
    unsigned char bUnknown20B0;  // 0x20B0
    unsigned char bUnknown20B1;  // 0x20B1
    unsigned char bUnknown20B2;  // 0x20B2
    unsigned char bUnknown20B3;  // 0x20B3
    unsigned char bUnknown20B4;  // 0x20B4
    unsigned char bUnknown20B5;  // 0x20B5
    unsigned char bUnknown20B6;  // 0x20B6
    unsigned char bUnknown20B7;  // 0x20B7
    unsigned char bUnknown20B8;  // 0x20B8
    unsigned char bUnknown20B9;  // 0x20B9
    unsigned char bUnknown20BA;  // 0x20BA
    unsigned char bUnknown20BB;  // 0x20BB
    unsigned char bUnknown20BC;  // 0x20BC
    unsigned char bUnknown20BD;  // 0x20BD
    unsigned char bUnknown20BE;  // 0x20BE
    unsigned char bUnknown20BF;  // 0x20BF
    unsigned char bUnknown20C0;  // 0x20C0
    unsigned char bUnknown20C1;  // 0x20C1
    unsigned char bUnknown20C2;  // 0x20C2
    unsigned char bUnknown20C3;  // 0x20C3
    unsigned char bUnknown20C4;  // 0x20C4
    unsigned char bUnknown20C5;  // 0x20C5
    unsigned char bUnknown20C6;  // 0x20C6
    unsigned char bUnknown20C7;  // 0x20C7
    unsigned char bUnknown20C8;  // 0x20C8
    unsigned char bUnknown20C9;  // 0x20C9
    unsigned char bUnknown20CA;  // 0x20CA
    unsigned char bUnknown20CB;  // 0x20CB
    unsigned char bUnknown20CC;  // 0x20CC
    unsigned char bUnknown20CD;  // 0x20CD
    unsigned char bUnknown20CE;  // 0x20CE
    unsigned char bUnknown20CF;  // 0x20CF
    unsigned char bUnknown20D0;  // 0x20D0
    unsigned char bUnknown20D1;  // 0x20D1
    unsigned char bUnknown20D2;  // 0x20D2
    unsigned char bUnknown20D3;  // 0x20D3
    unsigned char bUnknown20D4;  // 0x20D4
    unsigned char bUnknown20D5;  // 0x20D5
    unsigned char bUnknown20D6;  // 0x20D6
    unsigned char bUnknown20D7;  // 0x20D7
    unsigned char bUnknown20D8;  // 0x20D8
    unsigned char bUnknown20D9;  // 0x20D9
    unsigned char bUnknown20DA;  // 0x20DA
    unsigned char bUnknown20DB;  // 0x20DB
    unsigned char bUnknown20DC;  // 0x20DC
    unsigned char bUnknown20DD;  // 0x20DD
    unsigned char bUnknown20DE;  // 0x20DE
    unsigned char bUnknown20DF;  // 0x20DF
    unsigned char bUnknown20E0;  // 0x20E0
    unsigned char bUnknown20E1;  // 0x20E1
    unsigned char bUnknown20E2;  // 0x20E2
    unsigned char bUnknown20E3;  // 0x20E3
    unsigned char bUnknown20E4;  // 0x20E4
    unsigned char bUnknown20E5;  // 0x20E5
    unsigned char bUnknown20E6;  // 0x20E6
    unsigned char bUnknown20E7;  // 0x20E7
    unsigned char bUnknown20E8;  // 0x20E8
    unsigned char bUnknown20E9;  // 0x20E9
    unsigned char bUnknown20EA;  // 0x20EA
    unsigned char bUnknown20EB;  // 0x20EB
    unsigned char bUnknown20EC;  // 0x20EC
    unsigned char bUnknown20ED;  // 0x20ED
    unsigned char bUnknown20EE;  // 0x20EE
    unsigned char bUnknown20EF;  // 0x20EF
    unsigned char bUnknown20F0;  // 0x20F0
    unsigned char bUnknown20F1;  // 0x20F1
    unsigned char bUnknown20F2;  // 0x20F2
    unsigned char bUnknown20F3;  // 0x20F3
    unsigned char bUnknown20F4;  // 0x20F4
    unsigned char bUnknown20F5;  // 0x20F5
    unsigned char bUnknown20F6;  // 0x20F6
    unsigned char bUnknown20F7;  // 0x20F7
    unsigned char bUnknown20F8;  // 0x20F8
    unsigned char bUnknown20F9;  // 0x20F9
    unsigned char bUnknown20FA;  // 0x20FA
    unsigned char bUnknown20FB;  // 0x20FB
    unsigned char bUnknown20FC;  // 0x20FC
    unsigned char bUnknown20FD;  // 0x20FD
    unsigned char bUnknown20FE;  // 0x20FE
    unsigned char bUnknown20FF;  // 0x20FF
    unsigned char bUnknown2100;  // 0x2100
    unsigned char bUnknown2101;  // 0x2101
    unsigned char bUnknown2102;  // 0x2102
    unsigned char bUnknown2103;  // 0x2103
    unsigned char bUnknown2104;  // 0x2104
    unsigned char bUnknown2105;  // 0x2105
    unsigned char bUnknown2106;  // 0x2106
    unsigned char bUnknown2107;  // 0x2107
    unsigned char bUnknown2108;  // 0x2108
    unsigned char bUnknown2109;  // 0x2109
    unsigned char bUnknown210A;  // 0x210A
    unsigned char bUnknown210B;  // 0x210B
    unsigned char bUnknown210C;  // 0x210C
    unsigned char bUnknown210D;  // 0x210D
    unsigned char bUnknown210E;  // 0x210E
    unsigned char bUnknown210F;  // 0x210F
    unsigned char bUnknown2110;  // 0x2110
    unsigned char bUnknown2111;  // 0x2111
    unsigned char bUnknown2112;  // 0x2112
    unsigned char bUnknown2113;  // 0x2113
    unsigned char bUnknown2114;  // 0x2114
    unsigned char bUnknown2115;  // 0x2115
    unsigned char bUnknown2116;  // 0x2116
    unsigned char bUnknown2117;  // 0x2117
    unsigned char bUnknown2118;  // 0x2118
    unsigned char bUnknown2119;  // 0x2119
    unsigned char bUnknown211A;  // 0x211A
    unsigned char bUnknown211B;  // 0x211B
    unsigned char bUnknown211C;  // 0x211C
    unsigned char bUnknown211D;  // 0x211D
    unsigned char bUnknown211E;  // 0x211E
    unsigned char bUnknown211F;  // 0x211F
    unsigned char bUnknown2120;  // 0x2120
    unsigned char bUnknown2121;  // 0x2121
    unsigned char bUnknown2122;  // 0x2122
    unsigned char bUnknown2123;  // 0x2123
    unsigned char bUnknown2124;  // 0x2124
    unsigned char bUnknown2125;  // 0x2125
    unsigned char bUnknown2126;  // 0x2126
    unsigned char bUnknown2127;  // 0x2127
    unsigned char bUnknown2128;  // 0x2128
    unsigned char bUnknown2129;  // 0x2129
    unsigned char bUnknown212A;  // 0x212A
    unsigned char bUnknown212B;  // 0x212B
    unsigned char bUnknown212C;  // 0x212C
    unsigned char bUnknown212D;  // 0x212D
    unsigned char bUnknown212E;  // 0x212E
    unsigned char bUnknown212F;  // 0x212F
    unsigned char bUnknown2130;  // 0x2130
    unsigned char bUnknown2131;  // 0x2131
    unsigned char bUnknown2132;  // 0x2132
    unsigned char bUnknown2133;  // 0x2133
    unsigned char bUnknown2134;  // 0x2134
    unsigned char bUnknown2135;  // 0x2135
    unsigned char bUnknown2136;  // 0x2136
    unsigned char bUnknown2137;  // 0x2137
    unsigned char bUnknown2138;  // 0x2138
    unsigned char bUnknown2139;  // 0x2139
    unsigned char bUnknown213A;  // 0x213A
    unsigned char bUnknown213B;  // 0x213B
    unsigned char bUnknown213C;  // 0x213C
    unsigned char bUnknown213D;  // 0x213D
    unsigned char bUnknown213E;  // 0x213E
    unsigned char bUnknown213F;  // 0x213F
    unsigned char bUnknown2140;  // 0x2140
    unsigned char bUnknown2141;  // 0x2141
    unsigned char bUnknown2142;  // 0x2142
    unsigned char bUnknown2143;  // 0x2143
    unsigned char bUnknown2144;  // 0x2144
    unsigned char bUnknown2145;  // 0x2145
    unsigned char bUnknown2146;  // 0x2146
    unsigned char bUnknown2147;  // 0x2147
    unsigned char bUnknown2148;  // 0x2148
    unsigned char bUnknown2149;  // 0x2149
    unsigned char bUnknown214A;  // 0x214A
    unsigned char bUnknown214B;  // 0x214B
    unsigned char bUnknown214C;  // 0x214C
    unsigned char bUnknown214D;  // 0x214D
    unsigned char bUnknown214E;  // 0x214E
    unsigned char bUnknown214F;  // 0x214F
    unsigned char bUnknown2150;  // 0x2150
    unsigned char bUnknown2151;  // 0x2151
    unsigned char bUnknown2152;  // 0x2152
    unsigned char bUnknown2153;  // 0x2153
    unsigned char bUnknown2154;  // 0x2154
    unsigned char bUnknown2155;  // 0x2155
    unsigned char bUnknown2156;  // 0x2156
    unsigned char bUnknown2157;  // 0x2157
    unsigned char bUnknown2158;  // 0x2158
    unsigned char bUnknown2159;  // 0x2159
    unsigned char bUnknown215A;  // 0x215A
    unsigned char bUnknown215B;  // 0x215B
    unsigned char bUnknown215C;  // 0x215C
    unsigned char bUnknown215D;  // 0x215D
    unsigned char bUnknown215E;  // 0x215E
    unsigned char bUnknown215F;  // 0x215F
    unsigned char bUnknown2160;  // 0x2160
    unsigned char bUnknown2161;  // 0x2161
    unsigned char bUnknown2162;  // 0x2162
    unsigned char bUnknown2163;  // 0x2163
    unsigned char bUnknown2164;  // 0x2164
    unsigned char bUnknown2165;  // 0x2165
    unsigned char bUnknown2166;  // 0x2166
    unsigned char bUnknown2167;  // 0x2167
    unsigned char bUnknown2168;  // 0x2168
    unsigned char bUnknown2169;  // 0x2169
    unsigned char bUnknown216A;  // 0x216A
    unsigned char bUnknown216B;  // 0x216B
    unsigned char bUnknown216C;  // 0x216C
    unsigned char bUnknown216D;  // 0x216D
    unsigned char bUnknown216E;  // 0x216E
    unsigned char bUnknown216F;  // 0x216F
    unsigned char bUnknown2170;  // 0x2170
    unsigned char bUnknown2171;  // 0x2171
    unsigned char bUnknown2172;  // 0x2172
    unsigned char bUnknown2173;  // 0x2173
    unsigned char bUnknown2174;  // 0x2174
    unsigned char bUnknown2175;  // 0x2175
    unsigned char bUnknown2176;  // 0x2176
    unsigned char bUnknown2177;  // 0x2177
    unsigned char bUnknown2178;  // 0x2178
    unsigned char bUnknown2179;  // 0x2179
    unsigned char bUnknown217A;  // 0x217A
    unsigned char bUnknown217B;  // 0x217B
    unsigned char bUnknown217C;  // 0x217C
    unsigned char bUnknown217D;  // 0x217D
    unsigned char bUnknown217E;  // 0x217E
    unsigned char bUnknown217F;  // 0x217F
    unsigned char bUnknown2180;  // 0x2180
    unsigned char bUnknown2181;  // 0x2181
    unsigned char bUnknown2182;  // 0x2182
    unsigned char bUnknown2183;  // 0x2183
    unsigned char bUnknown2184;  // 0x2184
    unsigned char bUnknown2185;  // 0x2185
    unsigned char bUnknown2186;  // 0x2186
    unsigned char bUnknown2187;  // 0x2187
    unsigned char bUnknown2188;  // 0x2188
    unsigned char bUnknown2189;  // 0x2189
    unsigned char bUnknown218A;  // 0x218A
    unsigned char bUnknown218B;  // 0x218B
    unsigned char bUnknown218C;  // 0x218C
    unsigned char bUnknown218D;  // 0x218D
    unsigned char bUnknown218E;  // 0x218E
    unsigned char bUnknown218F;  // 0x218F
    unsigned char bUnknown2190;  // 0x2190
    unsigned char bUnknown2191;  // 0x2191
    unsigned char bUnknown2192;  // 0x2192
    unsigned char bUnknown2193;  // 0x2193
    unsigned char bUnknown2194;  // 0x2194
    unsigned char bUnknown2195;  // 0x2195
    unsigned char bUnknown2196;  // 0x2196
    unsigned char bUnknown2197;  // 0x2197
    unsigned char bUnknown2198;  // 0x2198
    unsigned char bUnknown2199;  // 0x2199
    unsigned char bUnknown219A;  // 0x219A
    unsigned char bUnknown219B;  // 0x219B
    unsigned char bUnknown219C;  // 0x219C
    unsigned char bUnknown219D;  // 0x219D
    unsigned char bUnknown219E;  // 0x219E
    unsigned char bUnknown219F;  // 0x219F
    unsigned char bUnknown21A0;  // 0x21A0
    unsigned char bUnknown21A1;  // 0x21A1
    unsigned char bUnknown21A2;  // 0x21A2
    unsigned char bUnknown21A3;  // 0x21A3
    unsigned char bUnknown21A4;  // 0x21A4
    unsigned char bUnknown21A5;  // 0x21A5
    unsigned char bUnknown21A6;  // 0x21A6
    unsigned char bUnknown21A7;  // 0x21A7
    unsigned char bUnknown21A8;  // 0x21A8
    unsigned char bUnknown21A9;  // 0x21A9
    unsigned char bUnknown21AA;  // 0x21AA
    unsigned char bUnknown21AB;  // 0x21AB
    unsigned char bUnknown21AC;  // 0x21AC
    unsigned char bUnknown21AD;  // 0x21AD
    unsigned char bUnknown21AE;  // 0x21AE
    unsigned char bUnknown21AF;  // 0x21AF
    unsigned char bUnknown21B0;  // 0x21B0
    unsigned char bUnknown21B1;  // 0x21B1
    unsigned char bUnknown21B2;  // 0x21B2
    unsigned char bUnknown21B3;  // 0x21B3
    unsigned char bUnknown21B4;  // 0x21B4
    unsigned char bUnknown21B5;  // 0x21B5
    unsigned char bUnknown21B6;  // 0x21B6
    unsigned char bUnknown21B7;  // 0x21B7
    unsigned char bUnknown21B8;  // 0x21B8
    unsigned char bUnknown21B9;  // 0x21B9
    unsigned char bUnknown21BA;  // 0x21BA
    unsigned char bUnknown21BB;  // 0x21BB
    unsigned char bUnknown21BC;  // 0x21BC
    unsigned char bUnknown21BD;  // 0x21BD
    unsigned char bUnknown21BE;  // 0x21BE
    unsigned char bUnknown21BF;  // 0x21BF
    unsigned char bUnknown21C0;  // 0x21C0
    unsigned char bUnknown21C1;  // 0x21C1
    unsigned char bUnknown21C2;  // 0x21C2
    unsigned char bUnknown21C3;  // 0x21C3
    unsigned char bUnknown21C4;  // 0x21C4
    unsigned char bUnknown21C5;  // 0x21C5
    unsigned char bUnknown21C6;  // 0x21C6
    unsigned char bUnknown21C7;  // 0x21C7
    unsigned char bUnknown21C8;  // 0x21C8
    unsigned char bUnknown21C9;  // 0x21C9
    unsigned char bUnknown21CA;  // 0x21CA
    unsigned char bUnknown21CB;  // 0x21CB
    unsigned char bUnknown21CC;  // 0x21CC
    unsigned char bUnknown21CD;  // 0x21CD
    unsigned char bUnknown21CE;  // 0x21CE
    unsigned char bUnknown21CF;  // 0x21CF
    unsigned char bUnknown21D0;  // 0x21D0
    unsigned char bUnknown21D1;  // 0x21D1
    unsigned char bUnknown21D2;  // 0x21D2
    unsigned char bUnknown21D3;  // 0x21D3
    unsigned char bUnknown21D4;  // 0x21D4
    unsigned char bUnknown21D5;  // 0x21D5
    unsigned char bUnknown21D6;  // 0x21D6
    unsigned char bUnknown21D7;  // 0x21D7
    unsigned char bUnknown21D8;  // 0x21D8
    unsigned char bUnknown21D9;  // 0x21D9
    unsigned char bUnknown21DA;  // 0x21DA
    unsigned char bUnknown21DB;  // 0x21DB
    unsigned char bUnknown21DC;  // 0x21DC
    unsigned char bUnknown21DD;  // 0x21DD
    unsigned char bUnknown21DE;  // 0x21DE
    unsigned char bUnknown21DF;  // 0x21DF
    unsigned char bUnknown21E0;  // 0x21E0
    unsigned char bUnknown21E1;  // 0x21E1
    unsigned char bUnknown21E2;  // 0x21E2
    unsigned char bUnknown21E3;  // 0x21E3
    unsigned char bUnknown21E4;  // 0x21E4
    unsigned char bUnknown21E5;  // 0x21E5
    unsigned char bUnknown21E6;  // 0x21E6
    unsigned char bUnknown21E7;  // 0x21E7
    unsigned char bUnknown21E8;  // 0x21E8
    unsigned char bUnknown21E9;  // 0x21E9
    unsigned char bUnknown21EA;  // 0x21EA
    unsigned char bUnknown21EB;  // 0x21EB
    unsigned char bUnknown21EC;  // 0x21EC
    unsigned char bUnknown21ED;  // 0x21ED
    unsigned char bUnknown21EE;  // 0x21EE
    unsigned char bUnknown21EF;  // 0x21EF
    unsigned char bUnknown21F0;  // 0x21F0
    unsigned char bUnknown21F1;  // 0x21F1
    unsigned char bUnknown21F2;  // 0x21F2
    unsigned char bUnknown21F3;  // 0x21F3
    unsigned char bUnknown21F4;  // 0x21F4
    unsigned char bUnknown21F5;  // 0x21F5
    unsigned char bUnknown21F6;  // 0x21F6
    unsigned char bUnknown21F7;  // 0x21F7
    unsigned char bUnknown21F8;  // 0x21F8
    unsigned char bUnknown21F9;  // 0x21F9
    unsigned char bUnknown21FA;  // 0x21FA
    unsigned char bUnknown21FB;  // 0x21FB
    unsigned char bUnknown21FC;  // 0x21FC
    unsigned char bUnknown21FD;  // 0x21FD
    unsigned char bUnknown21FE;  // 0x21FE
    unsigned char bUnknown21FF;  // 0x21FF
    unsigned char bUnknown2200;  // 0x2200
    unsigned char bUnknown2201;  // 0x2201
    unsigned char bUnknown2202;  // 0x2202
    unsigned char bUnknown2203;  // 0x2203
    unsigned char bUnknown2204;  // 0x2204
    unsigned char bUnknown2205;  // 0x2205
    unsigned char bUnknown2206;  // 0x2206
    unsigned char bUnknown2207;  // 0x2207
    unsigned char bUnknown2208;  // 0x2208
    unsigned char bUnknown2209;  // 0x2209
    unsigned char bUnknown220A;  // 0x220A
    unsigned char bUnknown220B;  // 0x220B
    unsigned char bUnknown220C;  // 0x220C
    unsigned char bUnknown220D;  // 0x220D
    unsigned char bUnknown220E;  // 0x220E
    unsigned char bUnknown220F;  // 0x220F
    unsigned char bUnknown2210;  // 0x2210
    unsigned char bUnknown2211;  // 0x2211
    unsigned char bUnknown2212;  // 0x2212
    unsigned char bUnknown2213;  // 0x2213
    unsigned char bUnknown2214;  // 0x2214
    unsigned char bUnknown2215;  // 0x2215
    unsigned char bUnknown2216;  // 0x2216
    unsigned char bUnknown2217;  // 0x2217
    unsigned char bUnknown2218;  // 0x2218
    unsigned char bUnknown2219;  // 0x2219
    unsigned char bUnknown221A;  // 0x221A
    unsigned char bUnknown221B;  // 0x221B
    unsigned char bUnknown221C;  // 0x221C
    unsigned char bUnknown221D;  // 0x221D
    unsigned char bUnknown221E;  // 0x221E
    unsigned char bUnknown221F;  // 0x221F
    unsigned char bUnknown2220;  // 0x2220
    unsigned char bUnknown2221;  // 0x2221
    unsigned char bUnknown2222;  // 0x2222
    unsigned char bUnknown2223;  // 0x2223
    unsigned char bUnknown2224;  // 0x2224
    unsigned char bUnknown2225;  // 0x2225
    unsigned char bUnknown2226;  // 0x2226
    unsigned char bUnknown2227;  // 0x2227
    unsigned char bUnknown2228;  // 0x2228
    unsigned char bUnknown2229;  // 0x2229
    unsigned char bUnknown222A;  // 0x222A
    unsigned char bUnknown222B;  // 0x222B
    unsigned char bUnknown222C;  // 0x222C
    unsigned char bUnknown222D;  // 0x222D
    unsigned char bUnknown222E;  // 0x222E
    unsigned char bUnknown222F;  // 0x222F
    unsigned char bUnknown2230;  // 0x2230
    unsigned char bUnknown2231;  // 0x2231
    unsigned char bUnknown2232;  // 0x2232
    unsigned char bUnknown2233;  // 0x2233
    unsigned char rgbInput[GXA_INPUT_SIZE];  // 0x2234
    unsigned char byOffsetTable[GXA_DECODE_TABLE_SIZE];  // 0x2A34
    unsigned char byLengthTable[GXA_DECODE_TABLE_SIZE];  // 0x2B34
    unsigned char byLiteralTable8[GXA_DECODE_TABLE_SIZE];  // 0x2C34
    unsigned char byLiteralTable12[GXA_DECODE_TABLE_SIZE];  // 0x2D34
    unsigned char byLiteralTable14[GXA_SHORT_TABLE_SIZE];  // 0x2E34
    unsigned char byLiteralTable16[GXA_DECODE_TABLE_SIZE];  // 0x2EB4
    unsigned char byLiteralLengths[GXA_LITERAL_COUNT];  // 0x2FB4
    unsigned char byOffsetLengths[GXA_OFFSET_SYMBOL_COUNT];  // 0x30B4
    unsigned char byLengthLengths[GXA_LENGTH_SYMBOL_COUNT];  // 0x30F4
    unsigned char byLengthExtra[GXA_LENGTH_SYMBOL_COUNT];  // 0x3104
    int16_t wLengthBase[GXA_LENGTH_SYMBOL_COUNT];  // 0x3114
} GxaDecompressWork;

RECORD_SIZE_CHECK(GxaDecompressWorkSizeCheck, GxaDecompressWork, GXA_DECOMPRESS_WORK_SIZE, 0x3148);

#ifdef __cplusplus
extern "C" {
#endif


// Address: 0x001A315D
extern char *strSourceCodeFile;

// Address: 0x001A3161
extern uint32_t dwSourceCodeLineNumber;

// Address: 0x001A2E05
extern uint32_t dwDosErrorCode;

// Address: 0x001A3159
extern char *strFileAccessError;

extern char *strAccessString1;
extern char *strAccessString2;

// Address: 0x001A314D
// Address: 0x001A3151
extern void *pvScriptAddress;
extern unsigned char *pbScriptPc;

// Address: 0x001A3155
// Address: 0x001A3169
extern ObjectRecord *pvObjectAddress;
extern ObjectRecord *pvFamilyObjectAddress;

// Address: 0x001A316D
extern int dwLastIDAccess;

// Address: 0x001A3165
extern char *strLastLabelUsed;

// Address: 0x001A2E09
extern int perhaps_dwCriticalErrorDrive;

// Address: 0x00178199
extern char strErrorDescriptionString[130];

// Address: 0x001A317D
extern int iFontCacheCount;

// Address: 0x001A3179
extern int iBitmapBindingPending1A3179;

// Address: 0x001A2DC9
extern FontBlock *pvRedSelFont;

// Address: 0x001A2DCD
extern FontBlock *pvTextFont1A2DCD;

// Address: 0x001A2DD1
extern FontBlock *data_LowFont;

// Address: 0x001A2DD5
extern FontBlock *pvNormFont1A2DD5;

// Address: 0x001A2DD9
extern FontBlock *pvUsedFont1A2DD9;

// Address: 0x001A2DDD
extern FontBlock *pvFont1A2DDD;

// Address: 0x001A2DE1
extern FontBlock *pvFont1A2DE1;

// Address: 0x001A2DE5
extern FontBlock *pvTextFont1A2DE5;

// Address: 0x001A2DE9
extern FontBlock *pvLargeTextFont1A2DE9;

// Address: 0x001A2DED
extern FontBlock *pvSelTextFont1A2DED;

// Address: 0x001A2DF1
extern FontBlock *pvSmallTextFont1A2DF1;

// Address: 0x00027EE6
BitmapEntry *OpenBitmap(char *strFileName, unsigned char *rgbPaletteBuffer);

// Address: 0x00114630
GxaBitmapRecord *AllocateGxaRecord(int iFlags);

// Address: 0x00116D2C
char *ReadFileBytes(char *pvBuffer, int iSize, FILE *file);

// Address: 0x00116DA4
char *WriteFileBytes(char *pvData, int iSize, FILE *file);

// Address: 0x000ECCB0
GxaBitmapRecord *ReadGxaFile(char *strFileName);

// Address: 0x000F6DC0
int DecompressGxaToFile(FILE *file, FILE *pTempFile);

// Address: 0x000F69AC
int CompressGxaToFile(FILE *file, int iSize, FILE *pTargetFile);

// Address: 0x000F6D54
int CompressGxaTempFile(char *pvData, int iSize, FILE *pTargetFile);

// Address: 0x0011430C
int *DecompressGxaBuffer(unsigned char *pvSource, int iSize, unsigned char *pvDestination, int *piOutputSize);

// Address: 0x00129748
int RunDecompressionEngine(SYSTEM_GXA_BLOCK_READER pfnInput, SYSTEM_GXA_BLOCK_WRITER pfnOutput, GxaDecompressWork *pWork, GxaDecompressState *pState);

// Address: 0x00113440
int DecompressGxaEngineInput(unsigned char *pvSource, int *piCount, GxaDecompressState *pState);

// Address: 0x00113524
void WriteGxaBlockToFile(unsigned char *pvSource, int *piCount, GxaDecompressState *pState);

// Address: 0x00113650
int DecompressGxaEntryToFile(FILE *file, FILE *fileTarget);

// Address: 0x00128CEC
uint32_t ComputeCrc32(unsigned char *pvData, int *piCount, uint32_t *pdwChecksum);

// Address: 0x000EA52C
int PrintProgressLine(int iWidth, const char *pszFormat, ...);

// Address: 0x000E9F04
tArchiveEntry *ReadArchiveEntry(FILE *file, int iAllocationFlags);

// Address: 0x000EA5F8
int ExtractArchiveEntry(tArchiveEntry *pEntry, char *strTargetName, FILE *file);

#define ART_PATH_BUFFER_COUNT 13
#define ART_PATH_BUFFER_SIZE 130

// Address: 0x00029085
char *MakeArtPath(char *strFileName);

// Address: 0x00028D57
void FreeLinkedChain(BitmapEntry *ptrChain);

// Address: 0x00026FA9
int PrintError(int iErrorNumber, char *strErrorDescription);

// Address: 0x0002776F
void PrintErrorToTextScreen(int iErrorNumber, char *strErrorDescription);



#ifdef __cplusplus
}
#endif

#endif

