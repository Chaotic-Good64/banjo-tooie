#ifndef __CORE2_1EC4CC0_H__
#define __CORE2_1EC4CC0_H__

#include "common.h"
#include "ba/playerstate.h"
#include "core1/1E2B200.h"
#include "core2/1E8BFE0.h"
#include "core2/1E96E60.h"
#include "core2/1EA78C0.h"
#include "core2/1EAF950.h"
#include "core2/1EB5980.h"
#include "core2/1EC2FD0.h"
#include "core2/1EC8070.h"
#include "core2/1EDCA30.h"
#include "core2/1EDFED0.h"
#include "core2/1EE4020.h"
#include "memory.h"
#include "vector.h"
#include "gs/propprop.h"

void actor_drawProps(s32, GraphicsBuffers*);
void actor_defragDrawLists(void);
s32 actor_getDrawListIndex();
void func_800EBB5C();
void actorMarker_updateProp(ActorMarker*, s32*, s32);
void actorMarker_free(ActorMarker*);
#ifndef MERGE_OWN_func_800EBED4
ActorMarker* actorMarker_newAtIntegerPosition(s32*, s32, s16, s32);
#endif
void actorMarker_newAtPosition(s32, s32, s32, s32);
void actorMarker_removeAndFree(ActorMarker*);
void actorMarker_setRotation(ActorMarker*, s32*);
void actorMarker_updatePosition(s32[3], ActorMarker*);
void actorMarker_updateFloatPosition(f32[3], ActorMarker*);
void actorMarker_setPlayerIndex(ActorMarker*, s32);
void actorMarker_setModel(ActorMarker*, s32);
void actorMarker_setType(ActorMarker*, s32);
void actorMarker_getRotation(ActorMarker*, s16[3]);
void actorMarker_getPosition(ActorMarker*, f32[3]);
CallbackTable* actorMarker_getCallbacks(ActorMarker*);
#ifndef MERGE_OWN_func_800EC708
f32 actorMarker_getCollisionRadius(ActorMarker*);
#endif
f32 actorMarker_getClosestPoint(s32, f32*);
void actorMarker_drawActor(ActorMarker*, GraphicsBuffers*);
int actorMarker_isModelProp(ActorMarker*);
void actorMarker_updateCounter();
#endif
