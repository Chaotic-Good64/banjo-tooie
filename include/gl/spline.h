#ifndef __GL_SPLINE_H__
#define __GL_SPLINE_H__

#include "common.h"

// A keyframe on a spline. If unkC_0 of either view is set it runs a command, otherwise it changes the movement.
typedef struct {
    /* 0x00 */ f32 time;
    /* 0x04 */ u32 unk4_21 : 11; // id of the keyframe where the change ends
    /* 0x04 */ u32 unk4_20 : 1;
    /* 0x04 */ u32 unk4_18 : 2;
    /* 0x04 */ u32 unk4_16 : 2; // 1: turn, 2: change speed
    /* 0x04 */ u32 pitch : 9;
    /* 0x04 */ u32 unk4_4 : 3;
    /* 0x04 */ u32 unk4_1 : 3;
    /* 0x04 */ u32 unk4_0 : 1;
    /* 0x08 */ u32 unk8_22 : 10;
    /* 0x08 */ u32 unk8_11 : 11;
    /* 0x08 */ u32 unk8_10 : 1;
    /* 0x08 */ u32 unk8_9 : 1;
    /* 0x08 */ u32 unk8_8 : 1;
    /* 0x08 */ u32 unk8_0 : 8;
    /* 0x0C */ u32 yaw : 9;
    /* 0x0C */ u32 unkC_12 : 11;
    /* 0x0C */ u32 unkC_1 : 11;
    /* 0x0C */ u32 unkC_0 : 1;
    /* 0x10 */ u32 id : 11;
    /* 0x10 */ u32 unk10_9 : 12;
    /* 0x10 */ u32 unk10_8 : 1;
    /* 0x10 */ u32 unk10_7 : 1;
    /* 0x10 */ u32 unk10_0 : 7;
} SplineMoveNode;

typedef struct {
    /* 0x00 */ f32 time;
    /* 0x04 */ u32 unk4_31 : 1;
    /* 0x04 */ u32 unk4_16 : 15;
    /* 0x04 */ u32 unk4_8 : 8;
    /* 0x04 */ u32 unk4_4 : 4;
    /* 0x04 */ u32 type : 3;
    /* 0x04 */ u32 unk4_0 : 1;
    /* 0x08 */ u8 pad8[3];
    /* 0x0B */ u8 unkB;
    /* 0x0C */ u32 scriptId : 8;
    /* 0x0C */ u32 unkC_22 : 2;
    /* 0x0C */ u32 unkC_21 : 1;
    /* 0x0C */ u32 unkC_13 : 8;
    /* 0x0C */ u32 unkC_12 : 1;
    /* 0x0C */ u32 unkC_1 : 11;
    /* 0x0C */ u32 unkC_0 : 1;
    /* 0x10 */ u32 unk10_10 : 22;
    /* 0x10 */ u32 unk10_4 : 6;
    /* 0x10 */ u32 unk10_3 : 1;
    /* 0x10 */ u32 unk10_0 : 3;
} SplineCommandNode;

typedef struct {
    /* 0x00 */ f32 time;
    /* 0x04 */ u16 flag;
    /* 0x06 */ u8 pad6[0xE];
} SplineFlagNode;

typedef union {
    SplineMoveNode move;
    SplineCommandNode command;
    SplineFlagNode setFlag;
} SplineNode;

typedef struct {
    s32 count;
    SplineNode nodes[1];
} SplineNodeList;

// What an actor on a spline looks at.
typedef struct {
    /* 0x0 */ s32 unk0_31 : 1; // in use
    /* 0x0 */ s32 unk0_30 : 1; // position instead of marker
    /* 0x0 */ s32 unk0_16 : 14;
    /* 0x2 */ s16 position[3];
    /* 0x8 */ ActorMarker *marker;
} SplineTarget;

typedef struct {
    /* 0x000 */ u8 unk0[0x80];
    /* 0x080 */ u8 unk80[0x80];
    /* 0x100 */ ActorMarker *markers[33];
    /* 0x184 */ s16 unk184; // splines
    /* 0x186 */ s16 unk186; // node lists
    /* 0x188 */ s32 count;
    /* 0x18C */ s32 unk18C;
    /* 0x190 */ f32 time;
    /* 0x194 */ f32 unk194;
    /* 0x198 */ s32 scriptAsset;
    /* 0x19C */ s32 *scriptOffsets;
    /* 0x1A0 */ s32 scriptCount;
    /* 0x1A4 */ SplineTarget *targets;
    /* 0x1A8 */ u8 unk1A8;
} SplineContext;

// Path-following state of an actor.
typedef struct {
    /* 0x00 */ u32 scriptId : 8;
    /* 0x00 */ u32 scriptIndex : 13;
    /* 0x00 */ s32 spline : 10;
    /* 0x00 */ u32 unk0_0 : 1;
    /* 0x04 */ f32 scriptStart;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ f32 unkC; // position on the spline
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 speed;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ f32 animDuration;
    /* 0x20 */ f32 unk20;
    /* 0x24 */ u32 animIndex : 15;
    /* 0x24 */ u32 unk24_16 : 1;
    /* 0x24 */ u32 unk24_15 : 1;
    /* 0x24 */ u32 unk24_14 : 1;
    /* 0x24 */ u32 unk24_13 : 1;
    /* 0x24 */ u32 unk24_9 : 4;
    /* 0x24 */ u32 target : 3;
    /* 0x24 */ u32 unk24_0 : 6;
    /* 0x28 */ u32 unk28_29 : 3;
    /* 0x28 */ u32 unk28_28 : 1;
    /* 0x28 */ u32 unk28_26 : 2;
    /* 0x28 */ u32 unk28_18 : 8;
    /* 0x28 */ u32 unk28_16 : 2;
    /* 0x28 */ u32 unk28_7 : 9;
    /* 0x28 */ u32 unk28_6 : 1;
    /* 0x28 */ u32 unk28_0 : 6;
    /* 0x2C */ f32 unk2C;
    /* 0x30 */ f32 startSpeed;
    /* 0x34 */ f32 endSpeed;
    /* 0x38 */ f32 startTime;
    /* 0x3C */ f32 endTime;
    /* 0x40 */ u32 endYaw : 9;
    /* 0x40 */ u32 startYaw : 9;
    /* 0x40 */ u32 startPitch : 9;
    /* 0x40 */ u32 unk40_0 : 5;
    /* 0x44 */ u32 unk44_31 : 1;
    /* 0x44 */ u32 unk44_29 : 2;
    /* 0x44 */ u32 endPitch : 9;
    /* 0x44 */ u32 unk44_0 : 20;
} SplinePath;

SplineContext *spline_getContext(void);
SplinePath *actor_getPathState(Actor *);
void *spline_get(s32);
void *heap_getHandlePointer(s16);
void spline_getPointAtProgress(void *, f32, f32[3]);

#endif
