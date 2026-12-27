#ifndef __CORE2_1EDED00_H__
#define __CORE2_1EDED00_H__

#include "common.h"
#include "freelist.h"

typedef struct {
    union {
        u8 pad[0x24];
        struct {
            u32 pad0 : 21;
            s32 track : 10;
            u32 active : 1;
            u8 pad4[8];
            f32 unkC;
            f32 unk10;
            f32 unk14;
            u32 unk18_31 : 1;
            u32 unk18_30 : 1;
            u32 pad18 : 30;
            u8 pad1C[8];
        };
    };
    u32 unk24_22 : 10;
    u32 unk24_16 : 6;
    u32 pad24_9 : 7;
    u32 unk24_6 : 3;
    u32 unk24_5 : 1;
    u32 unk24_0 : 5;
    u8 unk28_5 : 3;
    u8 pad28 : 5;
    u8 pad29[0x1F];
} UNK80105494;

void actor_initPathList();


UNK80105494* actor_getPathState(Actor*);
s32 actor_advanceAlongPath(Actor*);
void actor_removePathState(Actor*);
void actor_setPathProgressPosition(Actor*, f32);
void actor_setPathProgressAndFacing(Actor*, f32);
void func_80105834(Actor*);
void actor_startPath(Actor*, s32, f32, u32);
s32 actor_hasPassedPathProgress(Actor*, f32); 
s32 actor_isAtPathEnd(Actor*);
void actor_setPathSpeed(Actor*, f32);
f32 actor_getPathSpeed(Actor*);
void actor_initGlidList();
f32 actor_getPathProgress(Actor*);
void actor_updateGlid(Actor*);
s32 actor_getGlidOwner();

#endif
