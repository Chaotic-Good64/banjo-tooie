#ifndef __CORE2_1E831D0_H__
#define __CORE2_1E831D0_H__

#include "common.h"
#include "core1/1E29B60.h"
#include "core1/1E2D890.h"
#include "core2/1E80A70.h"
#include "core2/1EC3810.h"
#include "maps.h"

typedef enum {
	DEMO_1_JIGGYWIGGY = 1,
	DEMO_2_ATTRACT = 2
} DemoState;


void game_saveProgress(s16, u8);
void game_initAttractMode(void);
void game_updateAttractMode();
#ifndef MERGE_OWN_func_800A9AA4
void bsDroneGoTo_update(GraphicsBuffers*);
#endif
void game_restoreProgress(void);
void func_800A9B84(void);
void demo_setReturnMap(s32, s32);
void demo_playDemo(DemoState, MapId, s32);
void game_returnToTargetMap();
s32 game_isDemoActive();
void func_800A9D00(void);

#endif
