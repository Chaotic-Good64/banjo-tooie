#ifndef __SU_SUBGAME__
#define __SU_SUBGAME__
#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
} unkSubGameStruct;

void _susubgame_init(Actor*, void*, s32);
s32 _susubgame_getState(Actor*, void*);
s32 _susubgame_handleDialogCamera(Actor*, s32, s32, u32);
void _susubgame_stopCameras(Actor*, void*);
void _susubgame_setPlayerViews(Actor*, s32, s32, s32, s32);
void _susubgame_switchPlayerToUcam(Actor*, void*, s32, s32, s32);
void _susubgame_setViewBounds(s32, s32*);
#endif
