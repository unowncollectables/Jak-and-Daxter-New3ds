#ifndef LOCAL_MOCK_3DS_H
#define LOCAL_MOCK_3DS_H
#include <stdint.h>
typedef uint32_t u32;
typedef struct {int16_t dx,dy;} circlePosition;
enum {KEY_A=1u,KEY_B=2u,KEY_SELECT=4u,KEY_START=8u,KEY_DRIGHT=16u,
KEY_DLEFT=32u,KEY_DUP=64u,KEY_DDOWN=128u,KEY_R=256u,KEY_L=512u,KEY_X=1024u,KEY_Y=2048u,
KEY_ZL=16384u,KEY_ZR=32768u};
u32 hidKeysHeld(void);
void hidCircleRead(circlePosition*);
#endif
