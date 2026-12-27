#include "common.h"

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    s32 unkC;
    s32 unk10;
} Struct_chjigsawcollect_mem;

s32 particleEmitter_spawnFromCommands(f32 *, f32 *, f32, s32, s32 *);
f32 time_getDelta(void);
u32 character_getActiveIndex(void);
void character_getCoords(s32, f32[3]);
void func_80101FDC(Actor *, u32);
void _subaddieaudioquick_playSound(Actor *, f32 *, s32 *);
f32 ml_balancedNormalizeAngle_f(f32);
f32 ml_map_f(f32, f32, f32, f32, f32);
void sfxsource_setSoundListPitch(f32);
f32 ml_getYawBetween(f32 *, f32 *);
f32 ml_normalizeAngle_f(f32);
void actor_getCenterPosition(Actor *, f32 *);
f32 rand_fBounded(f32, f32);
void ml_translateAngleDist_3D(f32[3], f32, f32, f32);
f32 ml_moveTowards_f(f32, f32, f32);
f32 rand_f(void);
void _fxtwinkle_spawnGold(f32 *);
s32 main_getFrameCountBits(s32);
void _fxsparkle_spawnAtPosition(f32*, u32);
s32 _chlightfader_updateLight(s32, f32, s32);
void actor_mark_delete(Actor *);
void ml_vec3f_copy(f32 *, f32 *);
s32 collectable_getSpecialColorIdx_DUPE(s32, s32);
void* actor_getAdditionalMem(Actor*, u32);
void collectable_setLightParams(s32, s32, s32);
s32 light_createNew(void);
void light_setPosition(s32, f32[3]);
void soundEffect_play(s32);
void light_free(s32);
void comusic_fadeTrack(s32, s32, s32);
void comusic_stopTrackWhenSilent(u32);
Actor * func_80108528(s32 id, f32 *pos, s32 arg2, Actor **ref);

void chjigsawcollect_spawnParticles(Actor *actor, f32 *position);

void chjigsawcollect_update(Actor *actor);
void func_80105834(Actor *);
void func_80101870(Actor *, GraphicsBuffers *);
void chjigsawcollect_free(Actor *actor);
void chjigsawcollect_init(Actor *actor);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chjigsawcollect_eventHandler(s32 arg0, s32 arg1, s32 arg2);

ActorData D_80800670_chjigsawcollect = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x4EF,
    /*0x4*/ 0x610,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chjigsawcollect_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x4,
    /*0x28*/ chjigsawcollect_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0x14,
    /*0x32*/ 0,
    /*0x34*/ chjigsawcollect_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2,
    /*0x40*/ chjigsawcollect_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 D_808006B8_chjigsawcollect[3] = { 0x00130665, 0x00166590, 0x001B0000 };
s32 D_808006C4_chjigsawcollect[3] = { 0x00130664, 0x001D001B, 0x00000000 };

s32 D_808006D0_chjigsawcollect[10] = {
    0x001D09E2, 0x001BFE70, 0xFED4002B, 0x00CC0133, 0x00220066, 0x00660007, 0x00070027, 0x0000010E,
    0x0000010E, 0x00000000,
};

ActorData* chjigsawcollect_getActorData()
{
    return &D_80800670_chjigsawcollect;
}

void chjigsawcollect_init(Actor *actor) {
    Struct_chjigsawcollect_mem *mem = actor_getAdditionalMem(actor, 0);

    if (collectable_getSpecialColorIdx_DUPE(mem->unkC, 1) != -1) {
        mem->unk10 = light_createNew();
        collectable_setLightParams(mem->unkC, 1, mem->unk10);
        light_setPosition(mem->unk10, actor->position);
    } else {
        mem->unk10 = 0;
    }
    mem->unk4 = 0.0f;
    mem->unk0 = -70.0f;
    mem->unk8 = 500.0f;
    soundEffect_play(0x1C);
    soundEffect_play(5);
    actor->unk64_20 = TRUE;
}

void chjigsawcollect_update(Actor *actor) {
    s32 i;
    f32 target[3];
    f32 position[3];
    f32 delta;
    f32 oldYaw;
    f32 pitch;
    f32 yaw;
    f32 distance;
    Struct_chjigsawcollect_mem *mem;

    mem = actor_getAdditionalMem(actor, 0);
    delta = time_getDelta();
    character_getCoords(character_getActiveIndex(), target);
    target[1] += 120.0f;
    switch (actor->unk70_10) {
        case 1:
            oldYaw = mem->unk4;
            mem->unk4 += 600.0f * delta;
            mem->unk0 += 60.0f * delta;
            if (mem->unk0 >= 90.0f) {
                mem->unk0 = 90.0f;
                func_80101FDC(actor, 2);
                if (actor->unk64_20) {
                    comusic_fadeTrack(0x1C, 0, 0x1F4);
                    comusic_stopTrackWhenSilent(0x1C);
                    actor->unk64_20 = FALSE;
                }
                _subaddieaudioquick_playSound(actor, actor->position, D_808006B8_chjigsawcollect);
            } else if (ml_balancedNormalizeAngle_f(oldYaw) <= 0.0f && ml_balancedNormalizeAngle_f(mem->unk4) > 0.0f && ml_balancedNormalizeAngle_f(mem->unk0) < 70.0f) {
                sfxsource_setSoundListPitch(ml_map_f(ml_balancedNormalizeAngle_f(mem->unk0), -70.0f, 70.0f, 1.0f, 1.2f));
                _subaddieaudioquick_playSound(actor, actor->position, D_808006C4_chjigsawcollect);
            }
            mem->unk0 = ml_balancedNormalizeAngle_f(mem->unk0);
            mem->unk4 = ml_balancedNormalizeAngle_f(mem->unk4);
            actor->rotation[1] = ml_normalizeAngle_f(ml_getYawBetween(actor->position, target));
            actor_getCenterPosition(actor, position);
            pitch = rand_fBounded(0.0f, 360.0f);
            yaw = rand_fBounded(0.0f, 360.0f);
            ml_translateAngleDist_3D(position, pitch, yaw, 20.0f);
            chjigsawcollect_spawnParticles(actor, position);
            break;
        case 2:
            mem->unk8 = ml_moveTowards_f(mem->unk8, 1600.0f, delta * 1000.0f);
            actor->rotation[1] += delta * mem->unk8;
            for (i = 0; i < 4; i++) {
                if (rand_f() < 0.08f) {
                    actor_getCenterPosition(actor, position);
                    pitch = rand_fBounded(0.0f, 360.0f);
            yaw = rand_fBounded(0.0f, 360.0f);
            ml_translateAngleDist_3D(position, pitch, yaw, 20.0f);
                    _fxtwinkle_spawnGold(position);
                }
            }
            if (!main_getFrameCountBits(3)) {
                actor_getCenterPosition(actor, position);
                chjigsawcollect_spawnParticles(actor, position);
            }
            if (mem->unk8 == 1600.0f) {
                _fxsparkle_spawnAtPosition(actor->position, 0xA);
                if (mem->unk10) {
                    mem->unk10 = _chlightfader_updateLight(mem->unk10, 2.2f, 2);
                }
                actor_mark_delete(actor);
            }
            break;
    }
    ml_vec3f_copy(actor->position, target);
    distance = ml_map_f(mem->unk0, -70.0f, 90.0f, 10.0f, 40.0f);
    ml_translateAngleDist_3D(actor->position, mem->unk0, mem->unk4, 120.0f + distance);
    if (mem->unk10) {
        ml_vec3f_copy(position, actor->position);
        position[1] += 100.0f;
        light_setPosition(mem->unk10, position);
    }
}

void chjigsawcollect_free(Actor *actor) {
    Struct_chjigsawcollect_mem *mem = actor_getAdditionalMem(actor, 0);

    if (mem->unk10 != 0) {
        light_free(mem->unk10);
        mem->unk10 = 0;
    }
    if (actor->unk64_20) {
        comusic_fadeTrack(0x1C, 0, 0x1F4);
        comusic_stopTrackWhenSilent(0x1C);
        actor->unk64_20 = FALSE;
    }
}

s32 chjigsawcollect_eventHandler(s32 arg0, s32 arg1, s32 arg2) 
{
    return 0;
}

void chjigsawcollect_spawnParticles(Actor *actor, f32 *position) {
    particleEmitter_spawnFromCommands(position, NULL, 1.0f, 1, D_808006D0_chjigsawcollect);
}

void chjigsawcollect_spawn(Actor **arg0, s32 arg1, s32 arg2) {
    Actor *actor = func_80108528(0x4EF, (*arg0)->position, 0, arg0);

    actor->unk70_0 = arg2;
    ((Struct_chjigsawcollect_mem *)actor_getAdditionalMem(actor, 0))->unkC = arg1;
}
