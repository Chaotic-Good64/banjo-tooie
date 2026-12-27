#include "common.h"

typedef struct {
    f32 unk0[3];
    f32 unk0C[3];
    ActorMarker *unk18;
    s32 unk1C;
    f32 unk20[3];
    s16 unk2C;
    u8 pad2E[2];
    f32 unk30;
    f32 unk34;
    s16 unk38;
    u16 unk3A;
    s32 unk3C;
    u8 unk40;
    u8 unk41;
    u8 unk42;
} Struct_ncpodfixpos_1A8;

s16 heap_allocHandle(s32, s32);
void ml_vec3f_clear(f32[3]);
f32 ml_normalizeAngle_f(f32);
void *camera_getPod(s32);
void _ncpod_entrypoint_8(void *, f32 *, f32 *);
void _ncpod_entrypoint_9(void *, f32);
void _ncpod_entrypoint_11(void *, f32);

void *ncpodfixpos_getPointer(s16);

s32 ncpodfixpos_isActorMarkerMatch(u8 *arg0, s32 arg1) {
    return (arg1 == -1) ? 0 : (arg1 == ((u32)*(u16 *)(arg0 + 0x12) >> 1));
}

s16 heap_allocHandle(s32, s32);
void ml_vec3f_clear(f32[3]);
s16 ncpodfixpos_new(void)
{
    s16 id = heap_allocHandle(0, 0x44);
    Struct_ncpodfixpos_1A8 *mem = ncpodfixpos_getPointer(id);

    mem->unk18 = NULL;
    ml_vec3f_clear(mem->unk20);
    ml_vec3f_clear(mem->unk0);
    ml_vec3f_clear(mem->unk0C);
    mem->unk2C = 0;
    mem->unk38 = -1;
    mem->unk40 = 0;
    mem->unk41 = 0;
    mem->unk42 = 0;
    mem->unk3C = 0;
    mem->unk18 = NULL;
    mem->unk1C = -1;
    mem->unk30 = 40.0f;
    mem->unk34 = 1.0f;
    return id;
}


void ncpodfixpos_free(s16 arg0) {
    heap_freeHandle(arg0);
}


void *ncpodfixpos_getPointer(s16 arg0) {
    return heap_getHandlePointer(arg0);
}

s32 _cadbfunc_getPosition(void *);
s32 _cadbfunc_getRotation(void *);
s32 cadbmgr_setCurrentNode(s16);

void ncpodfixpos_setMode(u8 *arg0, s32 arg1, s32 arg2)
{
  *((s32 *) (((s8 *) arg0) + 0x3C)) = arg2;
  if (arg2 == 1)
  {
    cadbmgr_setCurrentNode(*((s16 *) (((s8 *) arg0) + 0x38)));
    _cadbfunc_getPosition(arg0);
    _cadbfunc_getRotation(arg0 + 0xC);
    *((s8 *) (((s8 *) arg0) + 0x42)) = 0;
  }
}

void ncpodfixpos_setActor(u8 *arg0, s32 arg1, s32 arg2) {
    *(s16 *)(arg0 + 0x38) = arg2;
    ncpodfixpos_setMode(arg0, arg1, 1);
}

void ncpodfixpos_setTarget(u8 *arg0, u8 *arg1) {
    *(u8 **)(arg0 + 0x18) = arg1;
    *(s32 *)(arg0 + 0x1C) = (u32) *(u16 *)(arg1 + 0x12) >> 1;
}

void ncpodfixpos_setFlags(u8 *arg0, s32 arg1) {
    *(s16 *)(arg0 + 0x2C) = arg1;
}

Actor *actorList_getFromMarker(ActorMarker *);
u32 character_getActiveIndex(void);
void character_getCoords(s32, f32[3]);
f32 character_getPlayerBoundingSphere(s32, f32 *);
void actor_getCenterPosition(Actor *, f32 *);
void ml_getdiff_vec3f(f32[3], f32[3], f32[3]);
void ml_vec3f_add(f32[3], f32[3]);
void ml_vec3f_apply_scale(f32 vec[3], f32 scale);
void ml_vec3f_copy(f32 dst[3], f32 src[3]);

s32 ncpodfixpos_updateTargetPosition(Struct_ncpodfixpos_1A8 *arg0) {
    f32 sp54[3];
    f32 pad[1];
    f32 sp44[3];
    f32 sp38[3];
    f32 sp2C[3];

    if (arg0->unk2C & 1) {
        if (ncpodfixpos_isActorMarkerMatch((u8 *) arg0->unk18, arg0->unk1C)) {
            actor_getCenterPosition(actorList_getFromMarker(arg0->unk18), sp54);
            if ((arg0->unk2C & 0x400) && arg0->unk42) {
                ml_getdiff_vec3f(sp44, sp54, arg0->unk20);
                ml_vec3f_apply_scale(sp44, 0.3f);
                ml_vec3f_add(arg0->unk20, sp44);
            } else {
                ml_vec3f_copy(arg0->unk20, sp54);
                arg0->unk42 = 1;
            }
        }
        return 1;
    }
    if (arg0->unk2C & 0x40) {
        character_getPlayerBoundingSphere(character_getActiveIndex(), sp38);
        character_getCoords(character_getActiveIndex(), sp54);
        ml_vec3f_add(sp54, sp38);
        if ((arg0->unk2C & 0x400) && arg0->unk42) {
            ml_getdiff_vec3f(sp2C, sp54, arg0->unk20);
            ml_vec3f_apply_scale(sp2C, 0.3f);
            ml_vec3f_add(arg0->unk20, sp2C);
        } else {
            arg0->unk42 = 1;
            ml_vec3f_copy(arg0->unk20, sp54);
        }
        return 1;
    }
    if (arg0->unk2C & 0x80) {
        return 1;
    }
    return 0;
}

void *camera_getPod(s32);
void ml_getAnglesBetween(f32 *, f32 *, f32 *);
void _ncpod_entrypoint_8(void *, f32 *, f32 *);
void _ncpod_entrypoint_9(void *, f32);
void _ncpod_entrypoint_11(void *, f32);

s32 ncpodfixpos_updateCamera(s16 arg0, s32 arg1) {
    Struct_ncpodfixpos_1A8 *mem = ncpodfixpos_getPointer(arg0);
    s32 pad;
    void *camera;

    switch (mem->unk3C) {
    case 0:
        break;
    case 1:
        camera = camera_getPod(arg1);
        if (ncpodfixpos_updateTargetPosition(mem)) {
            ml_getAnglesBetween(mem->unk20, mem->unk0, mem->unk0C);
            mem->unk0C[0] = ml_normalizeAngle_f(-mem->unk0C[0]);
        }
        _ncpod_entrypoint_8(camera, mem->unk0, mem->unk0C);
        _ncpod_entrypoint_9(camera, mem->unk30);
        if (mem->unk30 == 40.0f) {
            _ncpod_entrypoint_11(camera, mem->unk34);
        }
        break;
    }
    return 3;
}
