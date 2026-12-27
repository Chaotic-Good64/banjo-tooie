#ifndef __CORE2_1ED8C80_H__
#define __CORE2_1ED8C80_H__

#include "common.h"
#include "ch/bounce.h"
#include "core1/1E2B200.h"
#include "core1/1E32FE0.h"
#include "core2/1E97EF0.h"
#include "core2/1EB45C0.h"
#include "core2/1EB57A0.h"
#include "core2/1EBCFC0.h"
#include "core2/1EC4CC0.h"
#include "core2/1EC8070.h"
#include "core2/1EC9740.h"
#include "core2/1ECE0B0.h"
#include "core2/1EDA900.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDC7B0.h"
#include "core2/1EDDA60.h"
#include "core2/1EDDC40.h"
#include "core2/1EDED00.h"
#include "core2/1EDFED0.h"
#include "core2/1EE0310.h"
#include "core2/1EE06E0.h"
#include "core2/1EE5DF0.h"
#include "core2/1EE73D0.h"
#include "core2/anctrl.h"
#include "overlays.h"
#include "su/baddieaudioloop.h"
#include "su/baddiefade.h"
#include "su/baddiezone.h"


void actor_freeResources(Actor*);
void actor_updateAll(void);
void actorMarker_mark_delete(ActorMarker*);
void actor_mark_delete(Actor*);
void func_800FFC14();
void func_800FFC90(void);
void actor_defrag(void);
u32* actor_resizeAdditionalMem(Actor*, u32, u32);
void* actor_getAdditionalMem(Actor*, u32);
s32 actor_getOrAllocAdditionalMem(Actor*, s32, s32);
void actor_callInitOnce(Actor*);

//Get ActorData for given actor
ActorData* actor_getActorData(Actor*);
int actor_isInUpdateRange(Actor*, f32[3]);

#endif
