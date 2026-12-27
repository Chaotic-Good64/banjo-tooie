#ifndef __CORE2_1EC3810_H__
#define __CORE2_1EC3810_H__

#include "common.h"
#include "maps.h"
#include "core1/1E32FE0.h"
#include "core2/1E80A70.h"
#include "core2/1E82660.h"
#include "core2/1E8BFE0.h"
#include "core2/1E8DFA0.h"
#include "core2/1E8F430.h"
#include "core2/1E95F80.h"
#include "core2/1E96E60.h"
#include "core2/1E97EF0.h"
#include "core2/1E995C0.h"
#include "core2/1E99980.h"
#include "core2/1EABAC0.h"
#include "core2/1EAC200.h"
#include "core2/1EAD060.h"
#include "core2/1EAF950.h"
#include "core2/1EB52C0.h"
#include "core2/1EBAA10.h"
#include "core2/1EBCFC0.h"
#include "core2/1EC2350.h"
#include "core2/1EC3810.h"
#include "core2/1EC4CC0.h"
#include "core2/1EC8070.h"
#include "core2/1ECE0B0.h"
#include "core2/1EDC7B0.h"
#include "core2/1EDCA30.h"
#include "core2/1EDFED0.h"
#include "core2/1EE92B0.h"
#include "su/fade.h"

MapId map_getCurrent(void);
void map_drawWorld(s32, s32);
s32 map_hasSectionFlag(s32);
s32 map_getReturnMap(void);
s32 map_getUpdateState();
void map_freeWorld();
void map_loadWorld(s32 arg0, s32 arg1, s32 arg2);
void map_setUpdateState(s32);
s32 map_update();
void map_setUpdateEnabled(s32);
void func_800EA34C(s32);
s16 map_isDrawEnabled(void);
void map_savePlatformRiderOffsets();
void map_moveRidersWithPlatforms();
int actorMarker_canCollide(ActorMarker* arg0);
void marker_callCollisionCallback(ActorMarker*, ActorMarker*, s32);
void actorMarker_dispatchCollision(ActorMarker *arg0, s32 arg1, s32 arg2);

#endif
