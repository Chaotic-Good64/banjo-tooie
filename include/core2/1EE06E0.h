#ifndef __CORE2_1EE06E0_H__
#define __CORE2_1EE06E0_H__

#include "common.h"
#include "freelist.h"
#include "gc/cubesearch.h"

void actor_initStorage();
s32 actor_initStorageRecord(Actor*);
void actor_freeStorageRecord(Actor*);
void actor_updateStorageState(Actor*);
s32 actor_setStorageState(Actor*, s32);
void actor_saveStorageState(Actor*);
void actor_initStorageSpeed();

#endif
