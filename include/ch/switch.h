#ifndef __CH_SWITCH_H__
#define __CH_SWITCH_H__

#include "common.h"
#include "core2/1EB2840.h"
#include "core2/1EB3750.h"
#include "core2/1ECE0B0.h"
#include "core2/1ED8C80.h"
#include "core2/1EDA900.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDC070.h"
#include "core2/1EDC7B0.h"
#include "core2/1EDFED0.h"
#include "core2/1EE27C0.h"
#include "pl/su.h"
#include "gc/audiolist.h"



s32* _chswitch_getContactCallbacks(void);
s32* _chswitch_getPlayerActivationCallbacks(void);
s32* _chswitch_getInitCallbacks(void);
s32 _chswitch_initFromFlag(Actor*, enum flag_e);
void _chswitch_actor4DA_update(Actor*);
s32 _chswitch_handleEvent(Actor*, s32, u32);
void _chswitch_update(Actor*);
s32 _chswitch_initWithAnimation(Actor*, enum flag_e);
void _chswitch_setFlags(Actor*, s32);
void _chswitch_entrypoint_9(Actor*);
s32 _chswitch_actor33F_eventHandler(Actor*, s32, s32);
void _chswitch_updateAnimationState(Actor*);
void _chswitch_initWithFlags(Actor*, enum flag_e, enum flag_e);
void _chswitch_updateTimedState(Actor*);
s32 _chswitch_initStateFromFlag(Actor*, enum flag_e);

#endif
