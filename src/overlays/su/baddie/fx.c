#include "common.h"

typedef struct {
    s32 unk0_17 : 15;
    s32 unk0_2 : 15;
    u32 unk0_0 : 2;
    s16 unk4;
    s16 unk6;
} Struct_subaddiefx;
typedef struct {
    f32 position[3];
    u8 unkC;
    u8 unkD;
    s16 unkE;
} Struct_subaddiefx_sound;

Struct_subaddiefx_sound *subaddiefx_getData(void);
f32 actor_getModelRadius(Actor *);
f32 actor_getCollisionScale(Actor *);
s32 _subaddieskeleton_tryGetReferencePosition(ActorMarker *, s32, f32 *);
void ml_vec3f_copy(f32 *, f32 *);
f32 actor_getModelHeight(Actor *);
f32 time_getDelta(void);
s32 graphics_getWeatherEmitter(s32);
void particleEmitter_setAsset(s32, s32);
void ml_vec3f_getVecFromYaw(f32[3], f32, f32);
void ml_vec3f_sum(f32 dst[3], f32 a[3], f32 b[3]);
f32 func_80013970(f32);
s32 func_800BABB8(s32, f32 *, f32 *, f32, s32 *);
f32 ml_normalizeAngle_f(f32);
void camera_getCoords(f32[3]);
f32 ml_vec3f_distance_sq(f32 *, f32 *);
u8 _subaddieaudioloop_setActive(u8, f32 *, s32, s32 *, s32);

s32 D_808004E0_subaddiefx[8] = { 0x00161100, 0x00220040, 0x004C0000, 0x00000015, 0x00000000, 0x002B0026, 0x0026011A, 0x00000000 };
s32 D_80800500_subaddiefx[4] = { 0x001305C3, 0x000D00F3, 0x010C0000, 0x00000000 };

void subaddiefx_updateParticles(Actor *actor, s32 boneId, Struct_subaddiefx *arg2) {
    f32 position[3];
    f32 radius;
    f32 fxPosition[3];
    f32 offset[3];
    f32 extraRadius;
    f32 angle;
    f32 delta;
    s32 i;
    f32 phase0;
    f32 phase1;
    s32 emitter0;
    s32 emitter1;
    Struct_subaddiefx_sound *sound;
    f32 cameraPosition[3];

    radius = actor_getModelRadius(actor) * actor_getCollisionScale(actor);
    if (boneId == -1 || !_subaddieskeleton_tryGetReferencePosition(actor->marker, boneId, position)) {
        ml_vec3f_copy(position, actor->position);
        position[1] += 0.8f * actor_getModelHeight(actor);
    }
    if (actor->unk7C_12) {
        extraRadius = 0.0f;
        delta = time_getDelta();
        phase0 = arg2->unk4 / 256.0f;
        phase1 = arg2->unk6 / 256.0f;
        emitter0 = graphics_getWeatherEmitter(0x15);
        emitter1 = graphics_getWeatherEmitter(0x16);
        particleEmitter_setAsset(emitter0, 0x9E0);
        particleEmitter_setAsset(emitter1, 0x9E9);
        for (i = 0, angle = 0.0f; i < 4; i++) {
            ml_vec3f_getVecFromYaw(offset, arg2->unk0_17 + angle, radius + extraRadius);
            ml_vec3f_sum(fxPosition, position, offset);
            fxPosition[1] += 30.0f * func_80013970(phase0 + angle);
            func_800BABB8(emitter0, fxPosition, NULL, 1.0f, D_808004E0_subaddiefx);
            ml_vec3f_getVecFromYaw(offset, arg2->unk0_2 + angle, radius + extraRadius);
            ml_vec3f_sum(fxPosition, position, offset);
            fxPosition[1] += 30.0f * func_80013970(phase1 + angle);
            func_800BABB8(emitter1, fxPosition, NULL, 1.0f, D_808004E0_subaddiefx);
            extraRadius = 40.0f;
            angle += 90.0f;
        }
        arg2->unk0_17 = ml_normalizeAngle_f(arg2->unk0_17 + 390.0f * delta);
        arg2->unk0_2 = ml_normalizeAngle_f(arg2->unk0_2 - 430.0f * delta);
        phase0 += delta * 100.0f;
        phase1 += delta * 150.0f;
        arg2->unk4 = phase0 * 256.0f;
        arg2->unk4 = 256.0f * phase1;
    }
    sound = subaddiefx_getData();
    if (sound->unkE == 0 || sound->unkD == 0) {
        ml_vec3f_copy(sound->position, position);
        sound->unkD = 1;
    } else {
        camera_getCoords(cameraPosition);
        if (ml_vec3f_distance_sq(cameraPosition, position) < ml_vec3f_distance_sq(cameraPosition, sound->position)) {
            ml_vec3f_copy(sound->position, position);
        }
    }
    sound->unkC = _subaddieaudioloop_setActive(sound->unkC, sound->position, 1, D_80800500_subaddiefx, actor->unk70_0);
    if (arg2->unk0_0 == 0) {
        arg2->unk0_0 = 1;
        sound->unkE++;
    }
}

void subaddiefx_stopSound(s32 arg0, Struct_subaddiefx *arg1) {
    Struct_subaddiefx_sound *sound;

    if (arg1->unk0_0) {
        sound = subaddiefx_getData();
        arg1->unk4 = 0;
        arg1->unk6 = 0;
        arg1->unk0_0 = 0;
        sound->unkD = 0;
        sound->unkE--;
        if (sound->unkE == 0) {
            sound->unkC = _subaddieaudioloop_freeSource(sound->unkC, arg1);
        }
    }
}
