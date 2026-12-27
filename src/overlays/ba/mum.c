#include "ba/mum.h"

extern s32 D_80800280_bamum;

s32 bamum_getStructSize() 
{
    return sizeof(BaMum);
}

void bamum_resetParticleIntensity(PlayerState* self) {
    self->mum->unk4 = 0.0f;
}

void bamum_spawnParticles(PlayerState* self) {
    f32 sp84[3];
    f32 sp78[3];
    f32 sp6C[3];
    f32 sp60[3];
    f32 sp54[3];
    f32 sp48[3];
    f32 sp3C[3];
    f32 sp34[2];
    s32 sp30;

    sp30 = graphics_getWeatherEmitter(0xD);
    if (self->mum->unk4 != 0.0f) 
    {
        player_getCoords(self, sp6C);
        player_getPrevCoords(self, sp60);
        ml_getdiff_vec3f(sp78, sp6C, sp60);
        func_80092C6C(self, sp54);
        func_80092C48(self, sp48);
        ml_vec3f_add(sp54, sp78);
        ml_vec3f_add(sp48, sp78);
        ml_getdiff_vec3f(sp78, sp48, sp54);
        ml_getPitchYawFromVector(sp78, sp34);
        sp34[0] = -sp34[0];
        ml_vec3f_clear(sp84);
        ml_vec3f_sum(sp3C, sp48, sp84);
        particleEmitter_setSphericalVelocityRange((unkStruct800BA198*)sp30, sp34[0] - 20.0f, sp34[1] - 40.0f, 0x190, sp34[0] + 20.0f, sp34[1] + 40.0f, 0x190);
        func_800BABB8(sp30, sp3C, NULL, 1.0f, &D_80800280_bamum);
        particleEmitter_emitN(sp30, (s32)((self->mum->unk4 * 3.0f) + 0.5f));
    }
}

void bamum_entrypoint_1(PlayerState* self) 
{
}
void bamum_reset(PlayerState* self) {
    bamum_resetParticleIntensity(self);
    func_8009ADF0(self, 5, 0);
}

void bamum_update(PlayerState* self)
{
    bamum_spawnParticles(self);
}

void bamum_setParticleMode(PlayerState* self, s32 arg1) {
    if (arg1 != 0) {
        func_8009ADF0(self, 5, 1);
        bamum_resetParticleIntensity(self);
        return;
    }
    func_8009ADF0(self, 5, 0);
}

void bamum_setParticleIntensity(PlayerState* self, f32 arg1) {
    self->mum->unk4 = arg1;
}