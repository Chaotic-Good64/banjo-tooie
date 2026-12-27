#ifndef __CORE2_1E93440_H__
#define __CORE2_1E93440_H__

#include "common.h"
#include "core2/emitter.h"
#include "core2/1E8DFA0.h"
#include "core2/1EC8070.h"
#include "ba/assets.h"

void particleEmitter_emitAlongLine(s32, f32*, f32*, s32);
void particleEmitter_emitN(s32, s32);
int particleEmitter_isFinished(unkStruct800BA198*);
s32 particleEmitter_free(void*);
void particleEmitter_setAsset(s32, AssetId);
void particleEmitter_setAccelerationRange(unkStruct800BA198*, s16, s16, s16, s16, s16, s16);
void particleEmitter_setMinHeight(unkStruct800BA198*, s16);
void particleEmitter_setPositionCallback(unkStruct800BA198*, s32);
void particleEmitter_setMaxHeight(unkStruct800BA198*, s16);
void func_800BA594(unkStruct800BA198*, f32, f32);
void particleEmitter_setFlags(s16*, s32);
void particleEmitter_setFramerateRange(unkStruct800BA198*, f32, f32);
void particleEmitter_setHeight(s32, s16);
void func_800BA660(unkStruct800BA198*, s32, s16);
void func_800BA670(unkStruct800BA198*, s32);
void particleEmitter_setSpawnBoxRange(s32, s16, s16, s16, s16, s16, s16);
void particleEmitter_setSpawnSphere(unkStruct800BA198*, s16, s16);
void particleEmitter_setSpawnCylinder(unkStruct800BA198*, s16, s16, s16, s16);
void particleEmitter_setPosition(s32, f32*);
void particleEmitter_setRotation(s32, s16, s16, s16);
void particleEmitter_setStartSizeRange(unkStruct800BA198*, f32, f32);
void particleEmitter_setAlphaRange(unkStruct800BA198*, f32, f32);
#ifndef MERGE_OWN_func_800BA834
void particleEmitter_setAngularVelocityRange(unkStruct800BA198*, s32, s32, s32, s32, s32, s32);
#endif
void particleEmitter_setSizeRange(unkStruct800BA198*, f32, f32);
void particleEmitter_setVelocityRange(unkStruct800BA198*, s16, s16, s16, s16, s16, s16);
void particleEmitter_setSphericalVelocityRange(unkStruct800BA198*, s16, s16, s16, s16, s16, s16);
void particleEmitter_setVelocityToPoint(unkStruct800BA198*, f32*, s16, s16);
void particleEmitter_setColorRgba(s32, s32*); 
#ifndef MERGE_OWN_func_800BABB8
s32 func_800BABB8(s32, f32[3], f32[3], f32, s32[]);
#endif
s32 particleEmitter_spawnFromCommands(f32[3], f32[3], f32, s32, s32*);

#endif // __CORE2_1E93440_H__