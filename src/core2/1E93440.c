#define MERGE_OWN_func_800BABB8
#define MERGE_OWN_func_800BA834
#include "core2/1E93440.h"
#include "core1/heap.h"
#include "core2/1EAF950.h"
#include "core2/1EB5980.h"
#include "core2/1EC9740.h"
#include "core2/1ECA640.h"
#include "core2/1ECBCC0.h"
#include "memory.h"

typedef struct { u8 pad0[0x5C]; f32 unk5C; } Struct_800BAB54;
#include "core2/1EC8070.h"

s16 image_getFrameCount(void *);
s32 partEmitMgr_getMapMinHeight(s16 *);
unkStruct800BA198 *particleEmitter_new(s32);
void func_800BA4C4(unkStruct800BA198 *, f32);
void func_800BA54C(unkStruct800BA198 *, s32);
void func_800BA554(unkStruct800BA198 *, f32, f32);
s32 func_800BABB8(unkStruct800BA198 *, f32 [3], f32 [3], f32, s16 *);
void particleEmitter_setAngularVelocityRange(s32, s16, s16, s16, s16, s16, s16);
void func_800BABA0(unkStruct800BA198 *, f32);
int ml_vec3s_is_equal(s16 *, s16 *);
void ml_vec3u8_set(u8 [3], s32, s32, s32);
void particleEmitter_setSpawnIntervalRange(unkStruct800BA198 *, f32, f32);


void particleEmitter_initParticle(unkStruct800BA198 *emitter, EmitterParticle *particle) {
    s32 i;
    f32 start[3];
    f32 end[3];
    f32 between[3];
    f32 onSphere[3];
    f32 onCircle[3];
    f32 velocity[3];
    f32 direction[3];

    for (i = 0; i < 3; i++) {
        particle->acceleration[i] = rand_iBounded(emitter->unk34[i], emitter->unk3A[i]);
    }
    particle->unk38 = emitter->unkA8;
    particle->fade = (0 == emitter->unk18) ? 1.0f : 0.0f;
    particle->frame = rand_fBounded(emitter->unk84, emitter->unk86) * 256.0f;
    particle->framerate = rand_fBounded(emitter->unk78, emitter->unk7C) * 256.0f;
    switch (emitter->unk5) {
        case 0:
            if (emitter->unk0 & 0x40) {
                ml_vec3s_to_vec3f(start, emitter->unk28);
                ml_vec3s_to_vec3f(end, emitter->unk2E);
                ml_vec3f_interpolate(between, start, end, rand_f());
                ml_vec3f_to_vec3s(particle->position, between);
            } else {
                for (i = 0; i < 3; i++) {
                    particle->position[i] = emitter->unk12[i] + rand_iBounded(emitter->unk28[i], emitter->unk2E[i]);
                }
            }
            break;
        case 1:
            ml_vec3s_to_vec3f(onSphere, emitter->unk12);
            ml_translateAngleDist_3D(onSphere, rand_fBounded(0.0f, 359.0f), rand_fBounded(0.0f, 359.0f), rand_iBounded(emitter->unk28[0], emitter->unk28[1]));
            ml_vec3f_to_vec3s(particle->position, onSphere);
            break;
        case 2:
            ml_vec3s_to_vec3f(onCircle, emitter->unk12);
            ml_translateAngleDist(onCircle, rand_fBounded(0.0f, 359.9f), rand_iBounded(emitter->unk28[0], emitter->unk28[1]));
            ml_vec3f_to_vec3s(particle->position, onCircle);
            particle->position[1] += rand_iBounded(emitter->unk2E[0], emitter->unk28[2]);
            break;
    }
    particle->size = rand_iBounded(emitter->unk9A, emitter->unk9C);
    particle->initialSize = particle->size;
    if (emitter->unk9E == 0 && emitter->unkA0 == 0) {
        particle->finalSizeDiff = 0;
    } else {
        particle->finalSizeDiff = rand_iBounded(emitter->unk9E, emitter->unkA0) - particle->initialSize;
    }
    if (emitter->unk0 & 0x400) {
        for (i = 0; i < 3; i++) {
            particle->rotation[i] = rand_fBounded(0, 360.0f);
        }
    } else {
        ml_vec3f_assign_value(particle->rotation, emitter->unk4C[0], emitter->unk4C[1], emitter->unk4C[2]);
    }
    for (i = 0; i < 3; i++) {
        particle->angularVelocity[i] = rand_iBounded(emitter->unk40[i], emitter->unk46[i]);
    }
    particle->age = 0.0f;
    particle->lifetime = rand_iBounded(emitter->unkA2, emitter->unkA4) + 1;
    switch (emitter->unk4) {
        case 0:
            for (i = 0; i < 3; i++) {
                particle->velocity[i] = rand_iBounded(emitter->velocity.cartesian.min[i], emitter->velocity.cartesian.max[i]);
            }
            break;
        case 1:
ml_rotateOffsetPitchYaw(velocity, ml_normalizeAngle_i(rand_iBounded(0, ml_normalizeAngle_i(emitter->velocity.spherical.pitchMax - emitter->velocity.spherical.pitchMin)) + emitter->velocity.spherical.pitchMin), ml_normalizeAngle_i(rand_iBounded(0, ml_normalizeAngle_i(emitter->velocity.spherical.yawMax - emitter->velocity.spherical.yawMin)) + emitter->velocity.spherical.yawMin), 0.0f, 0.0f, rand_iBounded(emitter->velocity.spherical.radiusMin, emitter->velocity.spherical.radiusMax));
            ml_vec3f_to_vec3s(particle->velocity, velocity);
            break;
        case 2:
            if (!ml_vec3s_is_equal(particle->position, emitter->velocity.toPoint.target)) {
                if (emitter->unk0 & 0x8000) {
                    direction[0] = emitter->velocity.toPoint.target[0] - particle->position[0];
                    direction[1] = emitter->velocity.toPoint.target[1] - particle->position[1];
                    direction[2] = emitter->velocity.toPoint.target[2] - particle->position[2];
                } else {
                    direction[0] = particle->position[0] - emitter->velocity.toPoint.target[0];
                    direction[1] = particle->position[1] - emitter->velocity.toPoint.target[1];
                    direction[2] = particle->position[2] - emitter->velocity.toPoint.target[2];
                }
                ml_vec3f_set_length(direction, rand_fBounded(emitter->velocity.toPoint.min, emitter->velocity.toPoint.max));
                ml_vec3f_to_vec3s(particle->velocity, direction);
            } else {
                particle->velocity[0] = particle->velocity[2] = 0;
                particle->velocity[1] = rand_iBounded(emitter->velocity.toPoint.min, emitter->velocity.toPoint.max);
            }
            break;
    }
    particle->unk39_7 = TRUE;
    if (emitter->unk0 & 8) {
        emitter->unk52 = 0;
    }
    if (emitter->unk0 & 0x10) {
        emitter->unk53 = 0;
    }
}

void particleEmitter_initParticle(unkStruct800BA198 *emitter, EmitterParticle *particle);

s32 particleEmitter_getParticleCount(unkStruct800BA198* arg0) {
    if (arg0 != NULL) {
        if (arg0->unk90 != NULL) {
            return arg0->unk90 - arg0->unk8C;
        }
    }
    return 0;
}

void particleEmitter_emitAlongLine(s32 arg0, f32 *arg1, f32 *arg2, s32 arg3) {
    s16 *temp_a0;

    temp_a0 = arg0 + 0x28;
    (*(s16 *)((s8 *)(temp_a0) + -0x28)) = (s16) ((*(u16 *)((s8 *)(arg0) + 0)) | 0x40);
    ml_vec3f_to_vec3s(temp_a0, arg1);
    ml_vec3f_to_vec3s(arg0 + 0x2E, arg2);
    (*(s8 *)((s8 *)(arg0) + 5)) = 0;
    particleEmitter_emitN(arg0, arg3);
}


void particleEmitter_emitN(s32 arg0, s32 n) {
    unkStruct800BA198 *this = (unkStruct800BA198 *) arg0;
    for (n; n > 0; n--) {
        if (this->unk90 < this->unk94) {
            particleEmitter_initParticle(this, this->unk90++);
        }
    }
}

int particleEmitter_isFinished(unkStruct800BA198* arg0) {
    return arg0->unk90 - arg0->unk8C == 0 && arg0->unk7 == 2;
}

s32 particleEmitter_free(void* arg0) {
    heap_free(arg0);
    return 0;
}

// new emitter with room for a number of particles behind it
unkStruct800BA198 *particleEmitter_new(s32 count) {
    unkStruct800BA198 *emitter;

    emitter = heap_alloc(count * sizeof(EmitterParticle) + sizeof(unkStruct800BA198));
    rare_memset(emitter, 0, count * sizeof(EmitterParticle) + sizeof(unkStruct800BA198));
    emitter->unk7 = 2;
    emitter->unk80[0] = emitter->unk80[1] = emitter->unk80[2] = emitter->unk80[3] = 0xFF;
    emitter->unk1C = 1.0f;
    particleEmitter_setMinHeight(emitter, -0x8000);
    particleEmitter_setMaxHeight(emitter, 0x7FFF);
    particleEmitter_setSpawnIntervalRange(emitter, 0.0f, 5.0f);
    particleEmitter_setSizeRange(emitter, 0.0f, 5.0f);
    func_800BA4C4(emitter, 0.9f);
    func_800BA554(emitter, 1.0f, 1.0f);
    particleEmitter_setStartSizeRange(emitter, 1.0f, 1.0f);
    emitter->unk8C = (EmitterParticle *)(emitter + 1);
    emitter->unk90 = emitter->unk8C;
    emitter->unk94 = &emitter->unk8C[count];
    emitter->unk52 = 1;
    emitter->unk53 = 1;
    return emitter;
}


void particleEmitter_setAsset(s32 arg0, enum asset_e arg1) {
    if (arg1 != (*(u16 *)((s8 *)(arg0) + 2))) {
        (*(u16 *)((s8 *)(arg0) + 2)) = (u16) arg1;
        (*(s8 *)((s8 *)(arg0) + 0xA)) = asset_getAssetType(arg1 & 0xFFFF);
        (*(s8 *)((s8 *)(arg0) + 0xB)) = image_getFrameCount(asset_load((*(u16 *)((s8 *)(arg0) + 2))));
    }
}

void particleEmitter_setAccelerationRange(unkStruct800BA198 *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6) {
    ml_vec3s_assign_value(arg0->unk34, arg1, arg2, arg3);
    ml_vec3s_assign_value(arg0->unk3A, arg4, arg5, arg6);
}

void particleEmitter_setAlpha(unkStruct800BA198* arg0, s32 arg1) {
    arg0->unk80[3] = arg1;
}

void func_800BA4B8(unkStruct800BA198* arg0, s32 arg1, s32 arg2) {
    arg0->unkAA = arg1;
    arg0->unkBC = arg2;
}

void func_800BA4C4(unkStruct800BA198* arg0, f32 arg1) {
    arg0->unkB0 = arg1;
}

void particleEmitter_setMinHeight(unkStruct800BA198 *arg0, s16 arg1) {
    s16 lowest;

    if (partEmitMgr_getMapMinHeight(&lowest)) {
        arg1 = (arg1 < lowest) ? lowest : arg1;
        if ((s16)arg0->unkA8 == 0) {
            func_800BA54C(arg0, 2);
        }
    }
    arg0->unkAC = arg1;
}

void particleEmitter_setPositionCallback(unkStruct800BA198* arg0, s32 arg1) {
    arg0->unkC0 = arg1;
}

void func_800BA54C(unkStruct800BA198* arg0, s32 arg1) {
    arg0->unkA8 = arg1;
}

void func_800BA554(unkStruct800BA198* arg0, f32 arg1, f32 arg2) {
    arg0->unkB4 = arg1;
    arg0->unkB8 = arg2;
}

void particleEmitter_setMaxHeight(unkStruct800BA198* arg0, s16 arg1) {
    arg0->unkAE = arg1;
}

void func_800BA574(s32 arg0, s16 *arg1) {
    ml_vec3s_copy(arg0 + 0xC, arg1);
}

void func_800BA594(unkStruct800BA198* arg0, f32 arg1, f32 arg2) {
    arg0->unk18 = arg1;
    arg0->unk1C = arg2;
}

void particleEmitter_setFlags(s16* arg0, s32 arg1) {
    *arg0 = arg1;
}

void particleEmitter_setStartFrameRange(unkStruct800BA198* arg0, s32 arg1, s32 arg2) {
    arg0->unk84 = arg1;
    arg0->unk86 = arg2;
}

void particleEmitter_setFramerateRange(unkStruct800BA198* arg0, f32 arg1, f32 arg2) {
    arg0->unk78 = arg1;
    arg0->unk7C = arg2;
}

void particleEmitter_setHeight(s32 arg0, s16 arg1)
{
  u32 var_v0;
 var_v0 = *((u32 *) (((s8 *) arg0) + 0x8C)); *((s16 *) (((s8 *) arg0) + 0x14)) = arg1; if (var_v0 < ((u32) (*((u32 *) (((s8 *) arg0) + 0x90))))) { do {
      *((s16 *) (((s8 *) var_v0) + 8)) = arg1;
      var_v0 += 0x3C;
    }
    while (var_v0 < ((u32) (*((u32 *) (((s8 *) arg0) + 0x90)))));
  }
}

void particleEmitter_setVerticalAccelRange(s32 arg0, s16 arg1, s16 arg2) {
    ml_vec3s_assign_value((s16 *)(arg0 + 0x34), 0, arg1, 0);
    ml_vec3s_assign_value((s16 *)(arg0 + 0x3A), 0, arg2, 0);
}

void func_800BA660(unkStruct800BA198* arg0, s32 arg1, s16 arg2) {
    arg0->unk88 = arg1;
    arg0->unk98 = arg2;
}

void func_800BA670(unkStruct800BA198* arg0, s32 arg1) {
    if (arg1 != arg0->unk2) {
        arg0->unk2 = arg1;
        arg0->unkA = asset_getAssetType(arg1 & 0xFFFF);
    }
}

void particleEmitter_setSpawnBoxRange(s32 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6) {
    (*(s8 *)((s8 *)(arg0) + 5)) = 0;
    ml_vec3s_assign_value((s16 *)(arg0 + 0x28), arg1, arg2, arg3);
    ml_vec3s_assign_value((s16 *)(arg0 + 0x2E), arg4, arg5, arg6);
}

void particleEmitter_setSpawnSphere(unkStruct800BA198* arg0, s16 arg1, s16 arg2) {
    arg0->unk5 = 1;
    arg0->unk28[0] = arg1;
    arg0->unk28[1] = arg2;
}

void particleEmitter_setSpawnCylinder(unkStruct800BA198* arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4) {
    arg0->unk5 = 2;
    arg0->unk28[0] = arg1;
    arg0->unk28[1] = arg2;
    arg0->unk28[2] = arg3;
    arg0->unk2E[0] = arg4;
}

void particleEmitter_setPosition(s32 arg0, f32 *arg1) {
    ml_vec3f_to_vec3s(arg0 + 0x12, arg1);
}

void particleEmitter_setRotation(s32 arg0, s16 x, s16 y, s16 z) {
    ml_vec3s_assign_value((s16 *)(arg0 + 0x4C), x, y, z);
}

void particleEmitter_setStartSizeRange(unkStruct800BA198* arg0, f32 arg1, f32 arg2) {
    arg0->unk9A = (s16) (s32) (arg1 * 256.0f);
    arg0->unk9C = (s16) (s32) (arg2 * 256.0f);
}

void particleEmitter_setAlphaRange(unkStruct800BA198* arg0, f32 arg1, f32 arg2) {
    arg0->unk9E = (s16) (s32) (arg1 * 256.0f);
    arg0->unkA0 = (s16) (s32) (arg2 * 256.0f);
}

void particleEmitter_setAngularVelocityRange(s32 arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6) {
    ml_vec3s_assign_value((s16 *)(arg0 + 0x40), arg1, arg2, arg3);
    ml_vec3s_assign_value((s16 *)(arg0 + 0x46), arg4, arg5, arg6);
}

void particleEmitter_setSpawnIntervalRange(unkStruct800BA198 *this, f32 min, f32 max) {
    this->unk54 = min;
    this->unk58 = max;
    if (0.0f == this->unk20 || max < this->unk20) {
        this->unk20 = rand_fBounded(this->unk54, this->unk58);
    }
}

void particleEmitter_setSizeRange(unkStruct800BA198 *this, f32 arg1, f32 arg2) {
    this->unkA2 = arg1 * 256.0f;
    this->unkA4 = arg2 * 256.0f;
}

void particleEmitter_setVelocityRange(unkStruct800BA198 *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6) {
    arg0->unk4 = 0;
    ml_vec3s_assign_value(arg0->velocity.cartesian.min, arg1, arg2, arg3);
    ml_vec3s_assign_value(arg0->velocity.cartesian.max, arg4, arg5, arg6);
}

void particleEmitter_setSphericalVelocityRange(unkStruct800BA198* arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6) {
    arg0->unk4 = 1;
    arg0->velocity.spherical.yawMin = ml_normalizeAngle_f((f32)arg2);
    arg0->velocity.spherical.yawMax = ml_normalizeAngle_f((f32)arg5);
    arg0->velocity.spherical.pitchMin = ml_normalizeAngle_f((f32)arg1);
    arg0->velocity.spherical.pitchMax = ml_normalizeAngle_f((f32)arg4);
    arg0->velocity.spherical.radiusMin = arg3;
    arg0->velocity.spherical.radiusMax = arg6;
}

void particleEmitter_setVelocityToPoint(unkStruct800BA198* arg0, f32* arg1, s16 arg2, s16 arg3)
{
    arg0->unk4 = 2;
    arg0->velocity.toPoint.min = arg2;
    arg0->velocity.toPoint.max = arg3;
    ml_vec3f_to_vec3s(arg0->velocity.toPoint.target, arg1);
}

void particleEmitter_setConstantSize(unkStruct800BA198 *this, f32 arg1) {
    particleEmitter_setStartSizeRange(this, arg1, arg1);
    particleEmitter_setAlphaRange(this, arg1, arg1);
}

void func_800BAAE4(s32 arg0, f32 x, f32 y, f32 z) {
    ml_vec3f_assign_value((f32 *)(arg0 + 0x6C), x, y, z);
}

void func_800BAB1C(s32 arg0, f32 x, f32 y, f32 z) {
    ml_vec3f_assign_value((f32 *)(arg0 + 0x60), x, y, z);
}

void func_800BAB54(Struct_800BAB54 *obj, f32 arg1) {
    obj->unk5C = arg1;
}

void particleEmitter_setColorRgb(s32 arg0) {
    ml_vec3u8_copy(arg0 + 0x80);
}

void particleEmitter_setColorRgba(s32 arg0, s32* arg1) {
	ml_vec4u8_copy(arg0 + 0x80, arg1);
}

void func_800BABA0(unkStruct800BA198* arg0, f32 arg1) {
    arg0->unk7 = 0;
    arg0->unk24 = arg1;
}

void func_800BABB0(s32 arg0) 
{
}
s32 func_800BABB8(unkStruct800BA198 *emitter, f32 position[3], f32 target[3], f32 scale, s16 *next) {
    f32 speed;
    s32 command;
    s32 count;

    speed = 1.0f;
    count = 0;
    if (emitter != NULL && position != NULL) {
        ml_vec3f_to_vec3s(emitter->unk12, position);
    }
    if (next == NULL) {
        return (s32)emitter;
    }
    while ((command = *next++) != 0) {
        switch (command & 0xFF) {
            case 1: {
                s32 i;

                for (i = 0; i < 3; i++, next++) {
                    emitter->unk34[i] = next[0] * speed;
                    emitter->unk3A[i] = next[3] * speed;
                }
                next += 3;
                break;
            }
            case 2:
                emitter->unk80[3] = (command & 0xFF00) >> 8;
                break;
            case 3:
                emitter->unkAA = *next++;
                emitter->unkBC = *next++;
                break;
            case 4: {
                f32 a = *next++ * (1.0f / 256.0f);

                emitter->unkB0 = a;
                break;
            }
            case 5: {
                s16 a = *next++;

                emitter->unkAC = a;
                break;
            }
            case 6: {
                s16 a = *next++;

                emitter->unkAC = position[1] + a;
                break;
            }
            case 7: {
                s32 pad;

                emitter->unkA8 = *next++;
                break;
            }
            case 8: {
                f32 a = *next++ * (1.0f / 256.0f);
                f32 b = *next++ * (1.0f / 256.0f);

                emitter->unkB4 = a;
                emitter->unkB8 = b;
                break;
            }
            case 9: {
                s16 a = *next++;

                emitter->unkAE = a;
                break;
            }
            case 10: {
                s32 i;

                for (i = 0; i < 3; i++, next++) {
                    emitter->unk28[i] = next[0] * scale;
                    emitter->unk2E[i] = next[3] * scale;
                }
                emitter->unk5 = 0;
                next += 3;
                break;
            }
            case 11:
                emitter->unk5 = 2;
                emitter->unk28[0] = *next++ * scale;
                emitter->unk28[1] = *next++ * scale;
                emitter->unk28[2] = *next++ * scale;
                emitter->unk2E[0] = *next++ * scale;
                break;
            case 12: {
                f32 a = *next++;

                emitter->unk5 = 0;
                a *= scale;
                ml_vec3s_assign_value(emitter->unk28, -a, -a, -a);
                ml_vec3s_assign_value(emitter->unk2E, a, a, a);
                break;
            }
            case 13: {
                s16 a = *next++;

                emitter->unk5 = 0;
                a *= scale;
                ml_vec3s_assign_value(emitter->unk28, -a, 0, -a);
                ml_vec3s_assign_value(emitter->unk2E, a, a, a);
                break;
            }
            case 14:
                emitter->unk5 = 1;
                emitter->unk28[0] = *next++ * scale;
                emitter->unk28[1] = *next++ * scale;
                break;
            case 15:
                emitter->unk7 = 1;
                emitter->unk20 = rand_fBounded(emitter->unk54, emitter->unk58);
                break;
            case 16:
                emitter = (unkStruct800BA198 *)func_800B53A4((command & 0xFF00) >> 8);
                if (position != NULL) {
                    ml_vec3f_to_vec3s(emitter->unk12, position);
                }
                break;
            case 17:
                count = (command & 0xFF00) >> 8;
                emitter = (unkStruct800BA198 *)func_800B53A4(count);
                if (position != NULL) {
                    ml_vec3f_to_vec3s(emitter->unk12, position);
                }
                break;
            case 18: {
                s16 a = *next++;
                s16 b = *next++;
                s16 c = *next++;

                ml_vec3s_assign_value(emitter->unkC, a, b, c);
                next += 3;
                break;
            }
            case 19:
                speed = ((command & 0xFF00) >> 8) ? scale : 1.0f;
                break;
            case 20:
                emitter->unk0 = 0x586;
                emitter->unkB0 = 0.4f;
                emitter->unkA8 = 4;
                emitter->unkA2 = 0x300;
                emitter->unkA4 = 0x400;
                emitter->unk18 = 0.0f;
                emitter->unk1C = 0.8f;
                ml_vec3s_assign_value(emitter->unk40, 200, 0, 200);
                ml_vec3s_assign_value(emitter->unk46, 400, 0, 400);
                ml_vec3s_assign_value(emitter->unk34, 0, -1000, 0);
                ml_vec3s_assign_value(emitter->unk3A, 0, -800, 0);
                break;
            case 21: {
                f32 a = *next++ * (1.0f / 256.0f);
                f32 b = *next++ * (1.0f / 256.0f);

                emitter->unk18 = a;
                emitter->unk1C = b;
                break;
            }
            case 22:
                emitter->unk0 = *next++;
                break;
            case 23: {
                f32 a = *next++ * (1.0f / 256.0f);

                if (rand_percentChance(a)) {
                    emitter->unk0 |= 0x800;
                }
                break;
            }
            case 24: {
                s16 a = *next++;
                s16 b = *next++;
                f32 c = *next++ * (1.0f / 256.0f);
                f32 d = *next++ * (1.0f / 256.0f);

                emitter->unk84 = a;
                emitter->unk86 = b;
                emitter->unk78 = c;
                emitter->unk7C = d;
                break;
            }
            case 25: {
                s16 a = *next++;
                s16 b = *next++;

                emitter->unk84 = a;
                emitter->unk86 = b;
                break;
            }
            case 26:
                particleEmitter_emitN((s32)emitter, (command & 0xFF00) >> 8);
                break;
            case 27:
                ml_vec3s_assign_value(emitter->unk34, 0, next[0] * speed, 0);
                ml_vec3s_assign_value(emitter->unk3A, 0, next[1] * speed, 0);
                next += 2;
                break;
            case 28:
                emitter = particleEmitter_new((command & 0xFF00) >> 8);
                if (position != NULL) {
                    ml_vec3f_to_vec3s(emitter->unk12, position);
                }
                break;
            case 29: {
                s16 a = *next++;

                if (a == emitter->unk2) {
                    break;
                }
                emitter->unk2 = a;
                emitter->unkA = asset_getAssetType(a & 0xFFFF);
                if (emitter->unkA == 7) {
                    emitter->unkB = image_getFrameCount(asset_load(emitter->unk2));
                }
                break;
            }
            case 30:
                emitter->unk12[1] += (s16)(scale * rand_fBounded(next[0], next[1]));
                next += 2;
                break;
            case 31: {
                u32 a = *next++;
                u32 b = *next++;

                ml_vec3u8_set(emitter->unk80, (a & 0xFF00) >> 8, a & 0xFF, (b & 0xFF00) >> 8);
                break;
            }
            case 32: {
                u32 a = *next++;
                u32 b = *next++;

                ml_vec4u8_set(emitter->unk80, (a & 0xFF00) >> 8, a & 0xFF, (b & 0xFF00) >> 8, b & 0xFF);
                break;
            }
            case 33: {
                s16 a = *next++;
                s16 b = *next++;
                s16 c = *next++;

                ml_vec3s_assign_value(emitter->unk4C, a, b, c);
                break;
            }
            case 34: {
                f32 a = *next++ * (1.0f / 256.0f);
                f32 b = *next++ * (1.0f / 256.0f);
                f32 c = *next++ * (1.0f / 256.0f);
                f32 d = *next++ * (1.0f / 256.0f);

                emitter->unk9A = a * scale * 256.0f;
                emitter->unk9C = b * scale * 256.0f;
                emitter->unk9E = c * scale * 256.0f;
                emitter->unkA0 = d * scale * 256.0f;
                break;
            }
            case 35: {
                f32 a = *next++ * (1.0f / 256.0f);

                a = a * scale * 256.0f;
                emitter->unk9A = a;
                emitter->unk9C = a;
                emitter->unk9E = a;
                emitter->unkA0 = a;
                break;
            }
            case 36: {
                f32 a = *next++ * (1.0f / 256.0f);
                f32 b = *next++ * (1.0f / 256.0f);

                emitter->unk9A = a * scale * 256.0f;
                emitter->unk9C = b * scale * 256.0f;
                break;
            }
            case 37: {
                f32 a = *next++ * (1.0f / 256.0f);
                f32 b = *next++ * (1.0f / 256.0f);

                emitter->unk9E = a * scale * 256.0f;
                emitter->unkA0 = b * scale * 256.0f;
                break;
            }
            case 38: {
                s32 pad[14];

                ml_vec3s_assign_value(emitter->unk40, next[0], next[1], next[2]);
                ml_vec3s_assign_value(emitter->unk46, next[3], next[4], next[5]);
                next += 6;
                break;
            }
            case 39:
                ml_vec3s_assign_value(emitter->unk40, next[0], 0, next[1]);
                ml_vec3s_assign_value(emitter->unk46, next[2], 0, next[3]);
                next += 4;
                break;
            case 40: {
                f32 a = *next++ * (1.0f / 256.0f);

                func_800BABA0(emitter, a);
                break;
            }
            case 41:
                particleEmitter_disableAutoFree((s32)emitter);
                break;
            case 42: {
                f32 a = *next++ * (1.0f / 256.0f);
                f32 b = *next++ * (1.0f / 256.0f);
                f32 c = *next++ * (1.0f / 256.0f);
                f32 d = *next++ * (1.0f / 256.0f);

                emitter->unk54 = a;
                emitter->unk58 = b;
                if (0.0f == emitter->unk20 || b < emitter->unk20) {
                    emitter->unk20 = rand_fBounded(a, b);
                }
                emitter->unkA2 = c * 256.0f;
                emitter->unkA4 = d * 256.0f;
                break;
            }
            case 43: {
                f32 a = *next++ * (1.0f / 256.0f);
                f32 b = *next++ * (1.0f / 256.0f);

                emitter->unkA2 = a * 256.0f;
                emitter->unkA4 = b * 256.0f;
                break;
            }
            case 44:
                emitter->unk4 = 0;
                emitter->velocity.cartesian.min[0] = *next++ * speed;
                emitter->velocity.cartesian.min[1] = *next++ * speed;
                emitter->velocity.cartesian.min[2] = *next++ * speed;
                emitter->velocity.cartesian.max[0] = *next++ * speed;
                emitter->velocity.cartesian.max[1] = *next++ * speed;
                emitter->velocity.cartesian.max[2] = *next++ * speed;
                break;
            case 45:
                emitter->unk4 = 2;
                emitter->velocity.toPoint.min = next[0] * speed;
                emitter->velocity.toPoint.max = next[1] * speed;
                next += 2;
                ml_vec3f_to_vec3s(emitter->velocity.toPoint.target, target);
                break;
            case 46:
                emitter->unk4 = 1;
                emitter->velocity.spherical.pitchMin = *next++;
                emitter->velocity.spherical.yawMin = *next++;
                emitter->velocity.spherical.radiusMin = *next++ * speed;
                emitter->velocity.spherical.pitchMax = *next++;
                emitter->velocity.spherical.yawMax = *next++;
                emitter->velocity.spherical.radiusMax = *next++ * speed;
                break;
            case 47: {
                f32 a = *next++ * (1.0f / 256.0f);
                f32 b = *next++ * (1.0f / 256.0f);
                f32 c = *next++ * (1.0f / 256.0f);
                f32 d = *next++ * (1.0f / 256.0f);
                f32 e = *next++ * (1.0f / 256.0f);
                f32 f = *next++ * (1.0f / 256.0f);
                f32 g = *next++ * (1.0f / 256.0f);

                ml_vec3f_assign_value(emitter->unk6C, a * scale, b * scale, c * scale);
                ml_vec3f_assign_value(emitter->unk60, d * scale, e * scale, f * scale);
                emitter->unk5C = g;
                break;
            }
            case 48: {
                f32 a = *next++ * (1.0f / 256.0f);

                emitter->unkD0 = a;
                break;
            }
            case 49:
                emitter->velocity.cartesian.max[0] += (s16)(scale * rand_iBounded(next[0], next[1]));
                next += 2;
                break;
            case 50:
                emitter->unk52 = *next++;
                break;
            case 51:
                emitter->unk53 = *next++;
                break;
            case 52: {
                s32 i;

                for (i = 0; i < 4; i++) {
                    emitter->unk80[i] = 0xFF;
                }
                particleEmitter_setVelocityRange(emitter, 0, 0, 0, 0, 0, 0);
                particleEmitter_setAccelerationRange(emitter, 0, 0, 0, 0, 0, 0);
                particleEmitter_setAngularVelocityRange((s32)emitter, 0, 0, 0, 0, 0, 0);
                break;
            }
        }
    }
    if (count != 0) {
        particleEmitter_emitN((s32)emitter, count);
    }
    return (s32)emitter;
}

s32 particleEmitter_spawnFromCommands(f32* arg0, f32* arg1, f32 arg2, s32 arg3, s32* arg4)
{
    s32 temp_v0;

    temp_v0 = func_800B53A4(arg3);
    func_800BABB8((unkStruct800BA198 *)temp_v0, arg0, arg1, arg2, (s16 *)arg4);
    particleEmitter_emitN(temp_v0, arg3);
    return temp_v0;
}

void particleEmitter_updateIfPresent(s32 arg0, f32 *arg1, f32 *arg2, f32 arg3, s32 *arg4) {
    if (arg0 != 0) {
        func_800BABB8((unkStruct800BA198 *)arg0, arg1, arg2, arg3, (s16 *)arg4);
        particleEmitter_update(arg0);
    }
}
