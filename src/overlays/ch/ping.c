#include "common.h"

void* actor_getAdditionalMem(Actor*, u32);
s32 marker_loadModel(ActorMarker*);
void coords_setTargetRotation(Vec3f*);
void modelRender_setEnvAlpha(s32 a0);
f32 ml_quotient_fractional_f(f32, f32);
void func_800DF830(s32);
void* modelRender_drawModel(f32 position[3], f32 arg1[3], f32 scale, f32 arg3[3], s32 arg4);

typedef struct {
    s32 unk0;
    f32 unk4;
} Struct_chping_Mem;

f32 ml_map_f(f32, f32, f32, f32, f32);
f32 func_80013970(f32);

void chping_draw(Actor *arg0, Gfx **arg1) {
    Struct_chping_Mem *mem;
    s32 i;
    s32 model;
    f32 time;
    f32 sp84[3];
    f32 scale;
    f32 alpha;

    mem = actor_getAdditionalMem(arg0, 0);
    model = marker_loadModel(arg0->marker);
    do {
        coords_setTargetRotation(sp84);
    } while (0);
    for (i = 0; i < 3; i++) {
        time = mem->unk4;
        time -= i * 0.4f;
        if (!(time < 0.0f) && !(time > 3.0f)) {
            f32 pulse;

            scale = ml_map_f(time, 0.0f, 3.0f, 0.50f, 30.0f);
            alpha = ml_map_f(mem->unk4, 0.0f, 3.0f, 40.0f, 0.0f);
            pulse = func_80013970(ml_quotient_fractional_f(mem->unk4, 0.5f) * 360.0f);
            modelRender_setEnvAlpha(10.0f + alpha + alpha * pulse);
            func_800DF830(2);
            modelRender_drawModel(arg0->position, sp84, scale, 0, model);
        }
    }
}

void* actor_getAdditionalMem(Actor*, u32);
void character_getCoords(s32, f32[3]);
void ml_vec3f_copy(f32 dst[3], f32 src[3]);
f32 ml_quotient_fractional_f(f32, f32);
f32 func_80013970(f32);
f32 ml_map_f(f32 value, f32 in_min, f32 in_max, f32 out_min, f32 out_max);
s32 gcbound_getViewport(s32);
s32 actor_enableCollision(Actor*);
void collision_setSource(s32, s32);
void collision_clearSource();
s32 actor_disableCollision(Actor*);
f32 time_getDelta(void);
void actorMarker_mark_delete(ActorMarker*);

typedef struct {
    s32 unk0;
    f32 unk4;
} Struct_chping_1B8;

void camera_addViewOffset(s32, f32, f32);
void actor_dispatchSphereHits(f32 *, f32, ActorMarker *);

void chping_update(Actor *arg0) {
    f32 sp5C;
    f32 sp58;
    f32 sp54;
    f32 sp50;
    f32 sp4C;
    f32 sp48;
    f32 sp3C[3];
    s32 sp38;
    Struct_chping_1B8 *sp34;

    sp34 = actor_getAdditionalMem(arg0, 0);
    sp38 = sp34->unk0;
    character_getCoords(sp38, sp3C);
    sp3C[1] += 60.0f;
    ml_vec3f_copy(arg0->position, sp3C);
    sp48 = sp34->unk4;
    sp5C = ml_quotient_fractional_f(sp48, 0.5f);
    sp58 = func_80013970(sp5C * 360.0f);
    sp54 = func_80013970(sp5C * 360.0f + 180.0f);
    sp50 = ml_map_f(sp48, 0.0f, 3.0f, 3.0f, 0.01f);
    camera_addViewOffset(gcbound_getViewport(sp38), sp58 * sp50, sp54 * sp50);
    if (sp48 < 3.0f) {
        sp4C = ml_map_f(sp48, 0.0f, 3.0f, 14.0f, 840.0f);
        actor_enableCollision(arg0);
        collision_setSource(5, (s32) arg0);
        actor_dispatchSphereHits(arg0->position, sp4C, arg0->marker);
        collision_clearSource();
        actor_disableCollision(arg0);
    }
    sp34->unk4 += time_getDelta();
    if (sp34->unk4 > 4.2f) {
        actorMarker_mark_delete(arg0->marker);
    }
}

Actor *actor_spawnWithYaw_f32(s32, f32 *, s32);

ActorMarker *chping_spawn(s32 player) {
    Actor *actor;
    f32 position[3];
    Struct_chping_1B8 *data;

    character_getCoords(player, position);
    actor = actor_spawnWithYaw_f32(0x169, position, 0);
    data = actor_getAdditionalMem(actor, 0);
    data->unk4 = 0.0f;
    data->unk0 = player;
    actor_disableCollision(actor);
    return actor->marker;
}

extern ActorData D_80800410_chping;
ActorData* chping_getActorData()
{
    return &D_80800410_chping;
}
