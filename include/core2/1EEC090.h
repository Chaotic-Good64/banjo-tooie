#ifndef __CORE2_1EEC090_H__
#define __CORE2_1EEC090_H__

#include "common.h"
#include "ba/playerstate.h"
#include "core1/1E2B200.h"
#include "core2/1EB2840.h"
#include "core2/1ECA640.h"
#include "core2/1ECB0F0.h"
#include "core2/1ECB9F0.h"
#include "core2/1EEBA50.h"

typedef struct {
    f32 unk0;
    f32 unk4;
    s32 unk8;
    s16 unkC;
    s16 unkE;
    f32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
    f32 unk20;
} Struct_1EEC090_60;

// Four probes around the camera (below, right, above, left).
typedef struct {
    f32 unk0[3];
    s16 unkC;
    s16 unkE;
    s32 unk10;
    u8 unk14;
    s32 unk18[4]; // time of the first hit
    u8 pad28[0xC];
    u8 unk34[4];
    s8 unk38[4];
    s32 unk3C[4]; // number of hits in a row
    f32 unk4C[4][3];
    s32 unk7C;
} Struct_1EEC090_28;

typedef struct {
    u8 pad0[0x28];
    Struct_1EEC090_28 *unk28;
    u8 pad2C[0x34];
    Struct_1EEC090_60 *unk60;
} Struct_1EEC090;


typedef struct {
    f32 *angles;
    s32 count;
} Struct_1EEC090_Angles;

typedef struct {
    u8 pad0[8];
    s32 unk8;
} Struct_1EEC090_Triangle;

typedef struct {
    s32 unk0;
    f32 unk4;
    u8 unk8;
} Struct_1EEC090_Hit;

typedef struct {
    s16 unk0;
    u8 unk2;
    u8 unk3;
    u8 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10;
    f32 unk14[3][3];
    s32 unk38;
    f32 unk3C[3];
    Struct_1EEC090_Hit unk48[7];
} Struct_1EEC090_View;

extern Struct_1EEC090_Angles D_80124A38;
extern Struct_1EEC090_Angles D_80124A40;
extern Struct_1EEC090_Angles D_80124A48;

s32 gcbound_getViewport(s32);
void mapMirror_transformPoint(f32 *, f32 *);
s32 mapMirror_isReflectionVisible(void);
void mapModel_getCollisionBounds(s32 *, s32 *);
f32 camera_getZoomScale(s32);
s32 collision_findLineHit(f32 *, f32 *, f32 *, s32);
void *camera_getModelViewMatrix(s32);
void camera_getPositionAndRotation(s32, f32 *, f32 *);
s32 camera_isSphereVisible(s32, f32 *, f32);
s32 coords_getBoxForwardExtent(s32 *, s32 *, f32 *, f32 *);
void graphics_setProjectedPosition(u8, f32 *);
s32 graphics_updatePointProjection(u8, s32, f32 *, s32);
s32 character_getCameraIndex(s32);
s32 func_800F6438(u32);
s32 character_isInControlState(u32);
s32 func_800F6690(s32);
s32 character_isNotUsingDrone(s32);
s32 collision_moveAlongSegment(f32 *, f32 *, f32 *, s32, f32);
s32 camera_getPointer(s32);
PlayerState *camera_getPlayerCamera(s32);
void bacamera_setPosition(s32, f32 *);
void bacamera_getPosition(s32, f32 *);
s32 func_80110840(s32);
s32 bacamera_getParentCamera(s32);
void bacamera_clearFollowVectors(s32);
void mlMtx_apply_vec3f(f32 *, f32 *);
void mlMtxSet(MtxF *);
s32 character_existsAtIndex(s32);
s32 character_getMaxCharacters();
s32 bacamera_findClearPosition(PlayerState *, f32 *, f32 *, f32, s32, s32);
s32 bacamera_getCollisionTurnAngle(f32 *, f32 *, f32 *, f32 *, f32 *);
s32 bacamera_isPositionClear(f32 *, f32 *);
Struct_1EEC090_Triangle *collision_findSweepHit(f32 *, f32 *, f32, f32 *, s32, s32);
s32 camera_findNearestHit(Struct_1EEC090_View *);
f32 camera_getClipDistance(Struct_1EEC090_View *, s32, s32, f32 *);

#endif
