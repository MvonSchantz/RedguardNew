#ifndef VIDEO_H
#define VIDEO_H

#ifdef __cplusplus
extern "C" {
#endif


// Address: 0x0002EC4C
char *OpenVideoSubsystem(int iMode);

// Address: 0x001A32F4
extern int bVideoSubsystemOpened1A32F4;

// Address: 0x001A331C
extern char *pv3dfxSurfaceBuffer1A331C;

// Address: 0x001A3318
extern char *pv3dfxScreenBuffer1A3318;

// Address: 0x001A3314
extern char *pv3dfxDrawBuffer1A3314;


#ifdef __cplusplus
}
#endif

#endif
