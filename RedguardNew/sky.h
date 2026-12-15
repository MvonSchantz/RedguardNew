#ifndef SKY_H
#define SKY_H

#ifdef __cplusplus
extern "C" {
#endif


// Address: 0x001A6E8A
extern int iSkyTextureRecord1A6E8A;

// Address: 0x001A6F09
extern int iSunImageTextureRecord1A6F09;

extern float fltSkyScale1A6F21;
extern float fltSkyLevel1A6F19;
extern float fltSkySpeed1A6F1D;
extern float fltSkyTilt1A6F25;

// Address: 0x00200A3A
typedef struct SkyRotation200A3A
{
    int16_t wOffset0;  // 0x00
    int16_t wRotationIndex;  // 0x02
} SkyRotation200A3A;

extern SkyRotation200A3A recSkyRotation200A3A;

// Address: 0x000B9B3F
void OpenSkySystem(char *strSkyName);

// Address: 0x000B940B
void OpenSunImage(void);

// Address: 0x000B898A
void CloseSkySystem(void);

// Address: 0x000B7ECF
void RenderSky(int iX, int iY);

#ifdef __cplusplus
}
#endif

#endif

