#include "common.h"

extern u8 D_80127F00[3];
s32 pem_allocEmitterSlot(s32);

void dustEmitter_init(void) {
    s32 i;
    for (i = 0; i < 3; i++) {
        D_80127F00[i] = pem_allocEmitterSlot(0x20);
    }
}

void pem_free(u8);

void dustEmitter_freeAll(void) {
    s32 i;
    for (i = 0; i < 3; i++) {
        pem_free(D_80127F00[i]);
    }
}

extern u16 D_8011A5B0[];

s32 pem_getEmitterByIndex(u8);
void particleEmitter_setAsset(s32, s32);
void func_800BA594(s32, f32, f32);
void particleEmitter_setFlags(s32, s32);
void particleEmitter_setStartFrameRange(s32, s32, s32);
void particleEmitter_setFramerateRange(s32, f32, f32);
void particleEmitter_setPosition(s32, f32 *);
void particleEmitter_setStartSizeRange(s32, f32, f32);
void particleEmitter_setAlphaRange(s32, f32, f32);
void particleEmitter_setSizeRange(s32, f32, f32);
void particleEmitter_setVelocityRange(s32, s16, s16, s16, s16, s16, s16);
void particleEmitter_setColorRgba(s32, s32 *);
void particleEmitter_emitN(s32, s32);
void ml_getScaledVec3f(f32 *, f32 *, f32);

void dustEmitter_spawnPuff(f32 *position, f32 *direction, s32 *color, s32 arg3, f32 size, f32 height, s32 lifetime, s32 arg7, s32 type) {
    s32 emitter;
    s32 pad[2];
    f32 velocity[3];
    s32 flags;
    u16 *asset;

    flags = 0x228;
    emitter = pem_getEmitterByIndex(D_80127F00[type]);
    asset = &D_8011A5B0[type];
    particleEmitter_setAsset(emitter, *asset);
    func_800BA594(emitter, 0.075f, 0.4f);
    particleEmitter_setPosition(emitter, position);
    if (direction != NULL) {
        ml_getScaledVec3f(velocity, direction, 30.0f);
    } else {
        velocity[0] = velocity[1] = velocity[2] = 0.0f;
    }
    if (height != 0.0f) {
        velocity[1] += height / size;
    }
    particleEmitter_setVelocityRange(emitter, velocity[0], velocity[1], velocity[2], velocity[0], velocity[1], velocity[2]);
    if (color != NULL) {
        particleEmitter_setColorRgba(emitter, color);
    }
    if (!arg3) {
        flags = 0x238;
    }
    particleEmitter_setFlags(emitter, flags);
    particleEmitter_setSizeRange(emitter, size, size);
    particleEmitter_setStartSizeRange(emitter, lifetime / 175.0f, lifetime / 175.0f);
    particleEmitter_setAlphaRange(emitter, (lifetime + arg7) / 175.0f, (lifetime + arg7) / 175.0f);
    if (asset == D_8011A5B0) {
        particleEmitter_setFramerateRange(emitter, 15.0f / size, 15.0f / size);
    } else {
        particleEmitter_setStartFrameRange(emitter, 0, 12);
    }
    particleEmitter_emitN(emitter, 1);
}
