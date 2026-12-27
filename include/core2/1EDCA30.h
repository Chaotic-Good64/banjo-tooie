#ifndef __CORE2_1EDCA30_H__
#define __CORE2_1EDCA30_H__

#include "common.h"
#include "core2/1E875C0.h"
#include "core2/1E8A670.h"
#include "core2/1E8BFE0.h"
#include "core2/1EAED30.h"
#include "core2/1EAF950.h"
#include "core2/1EB57A0.h"
#include "core2/1EC8070.h"
#include "core2/1ED8C80.h"
#include "core2/1ED9D70.h"
#include "core2/1EDA900.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDC7B0.h"
#include "core2/1EDCA30.h"
#include "core2/1EDDA60.h"
#include "core2/1EDDC40.h"
#include "core2/1EDFED0.h"
#include "su/baddiefade.h"

typedef struct {
    s32 pad[5];
    u32 unk31 : 31;
    u32 unk0 : 1;
} unkStruct80103CB8;

s32 func_80103140(Actor*, u16, u16);
s32 actor_setModelKeepAnimCtrl(Actor*, u16, u16);
void actor_cacheModelBounds(Actor*);
s32 actor_setSecondaryModel(ActorMarker*);
void actor_freeModelResources(Actor*);
void func_80103930(Actor*);
void actor_freeShadowDataIfPresent(Actor*);
void* marker_getModelAsset(ActorMarker*);
s32 marker_loadModel(ActorMarker*);
#ifndef MERGE_OWN_func_80103CB8
unkStruct80103CB8* actor_getMorphVtxBuffer(Actor*, s32);
#endif
void actor_getCenterPosition(Actor*, f32*);
#ifndef MERGE_OWN_func_80103EAC
f32 actor_getModelRadius(Actor*);
#endif
#ifndef MERGE_OWN_func_80103EF4
f32 actor_getModelHeight(Actor*);
#endif
#ifndef MERGE_OWN_func_80103FB8
f32 actor_getScaledModelRadius(Actor*);
#endif
#ifndef MERGE_OWN_func_801040A8
s32 actor_getAnimMtxList(Actor*);
#endif
#endif
