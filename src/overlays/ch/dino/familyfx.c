#include "common.h"

typedef struct {
    f32 unk0[4];
} Struct_chdinofamilyfx_times;

s32 actor_getAnimIndex(Actor *);
s32 actor_isAnimAt(Actor *, f32);
void sfxsource_playPackedAtPosition(u32, f32 *, u32);
s32 _subaddieskeleton_getBonePosition(Actor *, s32, f32[3]);
s32 map_getCurrent(void);
f32 rand_fBounded(f32, f32);
s32 func_800B53A4(s32);
void ml_getOffsetFromPitchYaw(f32[3], f32, f32, f32);
void ml_vec3f_apply_scale(f32 vec[3], f32 scale);
s32 func_800BABB8(s32, f32[3], f32[3], f32, s32[]);
void particleEmitter_emitN(s32, s32);
void particleEmitter_setVelocityRange(s32, s16, s16, s16, s16, s16, s16);
void particleEmitter_setAccelerationRange(s32, s16, s16, s16, s16, s16, s16);

void chdinofamilyfx_spawnParticles(f32 *arg0, f32 arg1, s32 arg2, s32 *arg3);

Struct_chdinofamilyfx_times D_80800BC0_chdinofamilyfx = { { 0.34f, 0.7f, 0.82f, -1.0f } };

s32 D_80800BD0_chdinofamilyfx[10] = {
    0x001D09DC, 0x002B0100, 0x01800022, 0x00800100, 0x02000400, 0x00150033, 0x00330019, 0x00000012,
    0x0020C8C8, 0x64730000,
};

s32 D_80800BF8_chdinofamilyfx[10] = {
    0x001D09C9, 0x002B0100, 0x01800022, 0x00800100, 0x02000200, 0x00150033, 0x00330019, 0x00000007,
    0x00208C78, 0x28820000,
};

s32 D_80800C20_chdinofamilyfx[11] = {
    0x001D08A2, 0x00161404, 0x002B0180, 0x02000022, 0x02000180, 0x01000100, 0x00150019, 0x00E60027,
    0x00640064, 0x00C800C8, 0x00000000,
};

void chdinofamilyfx_updateEffects(Actor *arg0) {
    switch (actor_getAnimIndex(arg0)) {
    case 0x3F7:
        if (actor_isAnimAt(arg0, 0.04f)) {
            sfxsource_playPackedAtPosition(0x7FEDAD02, arg0->position, 0x7D0012C);
        } else if (actor_isAnimAt(arg0, 0.17f)) {
            sfxsource_playPackedAtPosition(0x930DAD02, arg0->position, 0x7D0012C);
        }
        if (actor_isAnimAt(arg0, 0.37f)) {
            f32 sp9C[3];

            _subaddieskeleton_getBonePosition(arg0, 0x2B, sp9C);
            chdinofamilyfx_spawnParticles(sp9C, arg0->rotation[1], 2, D_80800BD0_chdinofamilyfx);
            sfxsource_playPackedAtPosition(0xA62FA503, arg0->position, 0x7D0012C);
        }
        if (actor_isAnimAt(arg0, 0.4f)) {
            f32 sp90[3];
            s32 sp8C;

            sp8C = map_getCurrent() == 0x118;
            _subaddieskeleton_getBonePosition(arg0, 0x10, sp90);
            chdinofamilyfx_spawnParticles(sp90, arg0->rotation[1] + 45.0f, 1, D_80800BF8_chdinofamilyfx);
            if (sp8C) {
                chdinofamilyfx_spawnParticles(sp90, arg0->rotation[1] + 45.0f, 1, D_80800C20_chdinofamilyfx);
            }
            _subaddieskeleton_getBonePosition(arg0, 6, sp90);
            chdinofamilyfx_spawnParticles(sp90, arg0->rotation[1] + 135.0f, 1, D_80800BF8_chdinofamilyfx);
            if (sp8C) {
                chdinofamilyfx_spawnParticles(sp90, arg0->rotation[1] + 135.0f, 1, D_80800C20_chdinofamilyfx);
            }
            _subaddieskeleton_getBonePosition(arg0, 0x14, sp90);
            chdinofamilyfx_spawnParticles(sp90, arg0->rotation[1] + 225.0f, 1, D_80800BF8_chdinofamilyfx);
            if (sp8C) {
                chdinofamilyfx_spawnParticles(sp90, arg0->rotation[1] + 225.0f, 1, D_80800C20_chdinofamilyfx);
            }
            _subaddieskeleton_getBonePosition(arg0, 0x1E, sp90);
            chdinofamilyfx_spawnParticles(sp90, arg0->rotation[1] + 315.0f, 1, D_80800BF8_chdinofamilyfx);
            if (sp8C) {
                chdinofamilyfx_spawnParticles(sp90, arg0->rotation[1] + 315.0f, 1, D_80800C20_chdinofamilyfx);
            }
            sfxsource_playPackedAtPosition(0x7FF38C4A, arg0->position, 0x7D0012C);
        }
        break;
    case 0x14D: {
            Struct_chdinofamilyfx_times sp7C = D_80800BC0_chdinofamilyfx;

            if (actor_isAnimAt(arg0, 0.34f) || actor_isAnimAt(arg0, 0.64f)) {
                sfxsource_playPackedAtPosition(0x99738D51, arg0->position, 0x7D0012C);
            } else if (actor_isAnimAt(arg0, 0.76f)) {
                sfxsource_playPackedAtPosition((((u32)(rand_fBounded(1.0f, 1.1f) * 1023.0f) & 0x7FF) << 21) + 0xDAD33, arg0->position, 0x7D0012C);
            }
            break;
        }
    case 0x14C: {
            s32 sp78;
            s32 sp74;

            sp78 = map_getCurrent() == 0x118;
            sp74 = map_getCurrent() == 0x114 || sp78;
            if (actor_isAnimAt(arg0, 0.49f)) {
                f32 sp68[3];

                _subaddieskeleton_getBonePosition(arg0, 0x1E, sp68);
                if (sp74) {
                    chdinofamilyfx_spawnParticles(sp68, arg0->rotation[1] + 180.0f, 1, D_80800BF8_chdinofamilyfx);
                }
                if (sp78) {
                    chdinofamilyfx_spawnParticles(sp68, arg0->rotation[1] + 180.0f, 3, D_80800C20_chdinofamilyfx);
                }
                sfxsource_playPackedAtPosition(0x7FF38C4B, sp68, 0x7D0012C);
            } else if (actor_isAnimAt(arg0, 0.72f)) {
                f32 sp5C[3];

                _subaddieskeleton_getBonePosition(arg0, 0x14, sp5C);
                if (sp74) {
                    chdinofamilyfx_spawnParticles(sp5C, arg0->rotation[1] + 180.0f, 1, D_80800BF8_chdinofamilyfx);
                }
                if (sp78) {
                    chdinofamilyfx_spawnParticles(sp5C, arg0->rotation[1] + 180.0f, 3, D_80800C20_chdinofamilyfx);
                }
                sfxsource_playPackedAtPosition(0x7FF38C4B, sp5C, 0x7D0012C);
            } else if (actor_isAnimAt(arg0, 0.55f)) {
                f32 sp50[3];

                _subaddieskeleton_getBonePosition(arg0, 0x10, sp50);
                if (sp74) {
                    chdinofamilyfx_spawnParticles(sp50, arg0->rotation[1] + 180.0f, 1, D_80800BF8_chdinofamilyfx);
                }
                if (sp78) {
                    chdinofamilyfx_spawnParticles(sp50, arg0->rotation[1] + 180.0f, 3, D_80800C20_chdinofamilyfx);
                }
            } else if (actor_isAnimAt(arg0, 0.6f)) {
                f32 sp44[3];

                _subaddieskeleton_getBonePosition(arg0, 6, sp44);
                if (sp74) {
                    chdinofamilyfx_spawnParticles(sp44, arg0->rotation[1] + 180.0f, 1, D_80800BF8_chdinofamilyfx);
                }
                if (sp78) {
                    chdinofamilyfx_spawnParticles(sp44, arg0->rotation[1] + 180.0f, 3, D_80800C20_chdinofamilyfx);
                }
            }
            break;
        }
    case 0x3F8: {
            s32 sp40;
            s32 sp3C;

            if (actor_isAnimAt(arg0, 0.19f) || actor_isAnimAt(arg0, 0.46f)) {
                sp40 = 0x44B;
                sp3C = 1;
            } else if (actor_isAnimAt(arg0, 0.8f)) {
                sp40 = 0x44A;
                sp3C = 2;
            } else {
                sp40 = 0;
            }
            if (sp40 != 0) {
                f32 sp30[3];
                s32 sp2C;

                sp2C = map_getCurrent() == 0x118;
                _subaddieskeleton_getBonePosition(arg0, 0x10, sp30);
                chdinofamilyfx_spawnParticles(sp30, arg0->rotation[1] + 45.0f, sp3C, D_80800BF8_chdinofamilyfx);
                if (sp2C) {
                    chdinofamilyfx_spawnParticles(sp30, arg0->rotation[1] + 45.0f, 3, D_80800C20_chdinofamilyfx);
                }
                _subaddieskeleton_getBonePosition(arg0, 6, sp30);
                chdinofamilyfx_spawnParticles(sp30, arg0->rotation[1] + 135.0f, sp3C, D_80800BF8_chdinofamilyfx);
                if (sp2C) {
                    chdinofamilyfx_spawnParticles(sp30, arg0->rotation[1] + 135.0f, 3, D_80800C20_chdinofamilyfx);
                }
                _subaddieskeleton_getBonePosition(arg0, 0x14, sp30);
                chdinofamilyfx_spawnParticles(sp30, arg0->rotation[1] + 225.0f, sp3C, D_80800BF8_chdinofamilyfx);
                if (sp2C) {
                    chdinofamilyfx_spawnParticles(sp30, arg0->rotation[1] + 225.0f, 3, D_80800C20_chdinofamilyfx);
                }
                _subaddieskeleton_getBonePosition(arg0, 0x1E, sp30);
                chdinofamilyfx_spawnParticles(sp30, arg0->rotation[1] + 315.0f, sp3C, D_80800BF8_chdinofamilyfx);
                if (sp2C) {
                    chdinofamilyfx_spawnParticles(sp30, arg0->rotation[1] + 315.0f, 3, D_80800C20_chdinofamilyfx);
                }
                sfxsource_playPackedAtPosition((sp40 & 0x7FF) + 0x7FF38800, arg0->position, 0x7D0012C);
            }
            if (actor_isAnimAt(arg0, 0.65f)) {
                sfxsource_playPackedAtPosition(0x7FEDAE1F, arg0->position, 0x7D0012C);
            }
            break;
        }
    }
}

void chdinofamilyfx_spawnParticles(f32 *arg0, f32 arg1, s32 arg2, s32 *arg3) {
    s32 emitter;
    f32 sp40[3];
    f32 sp34[3];

    emitter = func_800B53A4(arg2);
    ml_getOffsetFromPitchYaw(sp40, 10.0f, arg1, 200.0f);
    ml_getOffsetFromPitchYaw(sp34, 25.0f, arg1, 300.0f);
    particleEmitter_setVelocityRange(emitter, sp40[0], sp40[1], sp40[2], sp34[0], sp34[1], sp34[2]);
    ml_vec3f_apply_scale(sp40, -0.5f);
    ml_vec3f_apply_scale(sp34, -0.5f);
    particleEmitter_setAccelerationRange(emitter, sp40[0], -200, sp40[2], sp34[0], -400, sp34[2]);
    func_800BABB8(emitter, arg0, NULL, 1.0f, arg3);
    particleEmitter_emitN(emitter, arg2);
}
