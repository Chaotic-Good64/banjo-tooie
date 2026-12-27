#include "common.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    f32 unk4;
    f32 unk8;
    f32 unkC[3];
    f32 unk18;
} Struct_chlaundry_58;

typedef struct {
    u8 pad0[0xA];
    u8 unkA_3 : 5;
    u8 unkA_0 : 3;
} Struct_chlaundry_58_prop;

s32 collision_moveAlongSegment(f32 *, f32 *, f32 *, s32, f32);
Actor *actor_spawnWithYaw_s32(s32, s32 *, s32);
void ml_vec3f_to_vec3i(s32 dst[3], f32 src[3]);
void func_80105834(Actor *);
void _subaddiedraw25d_draw(Actor *, GraphicsBuffers *);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
u8 *actor_getAdditionalMem(arg0, s32);
s32 gcbound_getViewport(u8);
f32 camera_getZoomScale(s32);
s32 actor_enableCollision(Actor*);
s32 actor_disableCollision(Actor*);
void ml_vec3f_copy(f32 dst[3], f32 src[3]);
s32 actor_updateMovement(Actor*, s32);
void actor_getVectorB(f32[3]);
void func_800BABB8(void *, f32 *, s32, f32, s32 *);
void *graphics_getWeatherEmitter(s32);
f32 ml_remainder_f(f32, f32);
ActorMarker *actor_findNearestAlongPath(ActorMarker *, f32 *, f32 *, f32);
f32 time_getDelta(void);

f32 chlaundry_getAnimationSpeed(Actor *arg0);
void chlaundry_updateMovement(Actor *actor, f32 arg1);
void chlaundry_update(Actor *actor);
s32 chlaundry_eventHandler(s32 arg0, s32 arg1, s32 arg2);
void chlaundry_playSparkleSound(Actor *this);

ActorData D_80800400_chlaundry = {
    /*0x0*/ 0x274,
    /*0x2*/ 0x162,
    /*0x4*/ 0x9D1,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chlaundry_update,
    /*0x10*/ func_80105834,
    /*0x14*/ _subaddiedraw25d_draw,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 1.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x4,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0x1C,
    /*0x32*/ 0,
    /*0x34*/ NULL,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2,
    /*0x40*/ chlaundry_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 D_80800448_chlaundry[16] = {
    0x001D09DC, 0x0020F0C8, 0xC850002C, 0xFFEC001E, 0xFFEC0014, 0x00320014, 0x00220033, 0x0040014C,
    0x01800026, 0x00000000, 0xFFCE0000, 0x00000032, 0x00150019, 0x001E002B, 0x00B300B3, 0x00000000,
};

s32 D_80800488_chlaundry = 0x11A0000;
s32 D_8080048C_chlaundry[6] = { 0x0013041F, 0x00163A98, 0x000D00F3, 0x01190001, 0x03E81388, 0x00000000 };

ActorData* chlaundry_getActorData()
{
    return &D_80800400_chlaundry;
}

f32 chlaundry_getAnimationSpeed(Actor *arg0) {
    f32 temp_f0;
    f32 var_f2;

    temp_f0 = camera_getZoomScale(gcbound_getViewport(*actor_getAdditionalMem(arg0, 0)));
    var_f2 = temp_f0;
    if (temp_f0 > 2.0f) {
        var_f2 = 2.0f;
    }
    return var_f2;
}

void chlaundry_updateMovement(Actor *actor, f32 arg1) {
    f32 frame;
    ActorMarker *other;
    int hit;
    s32 state;
    Struct_chlaundry_58 *mem = (Struct_chlaundry_58 *)actor_getAdditionalMem(actor, 0);

    if (mem->unk4 < 2.5f) {
        func_800BABB8(graphics_getWeatherEmitter(0x19), actor->position, 0, 1.0f, &D_80800488_chlaundry);
    }
    frame = time_getDelta() * 24.0f + mem->unk18;
    frame = ml_remainder_f(frame, image_getFrameCount(actorMarker_getImage(actor->marker)));
    mem->unk18 = frame;
    ((Struct_chlaundry_58_prop *)actor->marker->unk0)->unkA_3 = (s32)frame;
    actor->marker->unk1E[1] = 0;
    actor_enableCollision(actor);
    other = actor_findNearestAlongPath(actor->marker, mem->unkC, actor->position, 40.0f);
    hit = other != NULL;
    if (other) {
        _glhittableDll_dispatchHit(actor->marker, other);
    }
    actor_disableCollision(actor);
    ml_vec3f_copy(mem->unkC, actor->position);
    state = actor_updateMovement(actor, 0x100004);
    if (state == 0x20) {
        actor_getVectorB(actor->position);
    }
    if (hit || state == 0x20 || chlaundry_getAnimationSpeed(actor) * 4.0f < mem->unk4) {
        mem->unk1 = 1;
    }
}

void chlaundry_update(Actor *actor) {
    f32 oldFrame;
    f32 delta;
    Struct_chlaundry_58 *mem;
    mem = actor_getAdditionalMem(actor, 0);
    oldFrame = mem->unk4;
    delta = time_getDelta();
    chlaundry_updateMovement(actor, delta);
    mem->unk4 = oldFrame + delta;
    if (mem->unk1 != 0) {
        chlaundry_playSparkleSound(actor);
        actor_mark_delete(actor);
    }
}

s32 chlaundry_eventHandler(s32 arg0, s32 arg1, s32 arg2) 
{
    return 0;
}

Actor *chlaundry_spawn(f32 *start, f32 *position, f32 *velocity, s32 kind) {
    Actor *actor;
    f32 end[3];
    s32 spawnPosition[3];
    Struct_chlaundry_58 *mem;

    collision_moveAlongSegment(start, position, end, 0x24200A1, 15.0f);
    ml_vec3f_to_vec3i(spawnPosition, position);
    actor = actor_spawnWithYaw_s32(0x162, spawnPosition, 0);
    mem = (Struct_chlaundry_58 *)actor_getAdditionalMem(actor, 0);
    ml_vec3f_copy(mem->unkC, actor->position);
    mem->unk0 = kind;
    mem->unk1 = 0;
    mem->unk4 = 0.0f;
    actor->scale = 0.5f;
    actor->actorDataf[7] = -800.0f;
    mem->unk8 = -22000.0f;
    ml_vec3f_copy(&actor->actorDataf[4], velocity);
    mem->unk18 = 0.0f;
    func_800BABB8(graphics_getWeatherEmitter(0x19), actor->position, 0, 1.0f, D_80800448_chlaundry);
    return actor;
}

void chlaundry_playSparkleSound(Actor *this) {
    sfxsource_playPooled(0, -1, this->position, D_8080048C_chlaundry);
    _fxsparkle_spawnAtPosition(this->position, 0xD);
}
