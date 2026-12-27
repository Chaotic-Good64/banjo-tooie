#ifndef __BA_BABYKAZ_H__
#define __BA_BABYKAZ_H__

#include "ba/playerstate.h"

typedef struct ba_babykaz_s {
    u8 unk0;
    u8 unk1;
    // u8 pad2[0x2];
    f32 unk4;
} BaBabyKaz;

extern s32 _bababykaz_getStructSize(void);
extern void _bababykaz_saveTimer(PlayerState* self);
extern void _bababykaz_initState(PlayerState* self);
extern s32 _bababykaz_isExitRequested(PlayerState* self);
extern s32 _bababykaz_getPlayerIndex(PlayerState* self);
extern s32 _bababykaz_findPartner(PlayerState* self);
extern void _bababykaz_setTimer(PlayerState* self);
extern void _bababykaz_setExitRequested(PlayerState* self, s32 arg1);
extern void _bababykaz_startClockworkMusic(PlayerState* self);
extern void _bababykaz_stopClockworkMusic(PlayerState* self);
extern void _bababykaz_setPlayerIndex(PlayerState* self, s32 arg1);
extern void _bababykaz_updateTimer(PlayerState* self);
extern s32 _bababykaz_getTimerCount(PlayerState* self);
extern void _bababykaz_lockControls(PlayerState* self);
extern void _bababykaz_unlockControls(PlayerState* self);

#endif // __BA_BABYKAZ_H__
