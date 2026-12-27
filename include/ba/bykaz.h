#ifndef __BA_BYKAZ__
#define __BA_BYKAZ__


#include <ultra64.h>
#include "common.h"
#include "player.h"

#include "ba/babykaz.h"
#include "ba/flag.h"
#include "ba/key.h"
#include "ba/stick.h"
#include "ba/timer.h"

#include "core2/1E66990.h"
#include "core2/1E6F080.h"
#include "core2/1E75920.h"
#include "core2/1E78170.h"
#include "core2/1E7BFA0.h"
#include "core2/1EA0AA0.h"
#include "core2/1ECA640.h"
#include "core2/1ED4E30.h"
#include "core2/1E99980.h"

s32 bababykaz_getStructSize(void);
void bababykaz_saveTimer(PlayerState *self);
void bababykaz_initState(PlayerState *self);
s32 bababykaz_isExitRequested(PlayerState *self);
s32 bababykaz_getPlayerIndex(PlayerState *self);
s32 bababykaz_findPartner(PlayerState *self);
void bababykaz_setTimer(PlayerState *self);
void bababykaz_setExitRequested(PlayerState *self, s32 arg1);
void bababykaz_startClockworkMusic(PlayerState *self);
void bababykaz_stopClockworkMusic(PlayerState *self);
void bababykaz_setPlayerIndex(PlayerState *self, s32 arg1);
void bababykaz_updateTimer(PlayerState *self);
s32 bababykaz_getTimerCount(PlayerState *self);
void bababykaz_lockControls(PlayerState *self);
void bababykaz_unlockControls(PlayerState *self);

#endif // __BA_BYKAZ__
