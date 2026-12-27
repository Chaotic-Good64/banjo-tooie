#include "ch/lavaexplodbuild.h"
#include "gameflags.h"

typedef struct {
    u8 pad0[0x44];
    f32 unk44;
} Struct_lava_explodbuild_temp_a0;

void _chexploder_queueAtPosition(void *, void *, u32);
void func_800C4AF0(f32 *, void *);
s32 camShake_play(s32, f32, f32);
void rumble_playEven(s32, f32, f32);
f32 rand_fBounded(f32, f32);
void ml_vec3f_getVecFromYaw(f32[3], f32, f32);
s32 func_800BABB8(s32, f32[3], f32[3], f32, s32[]);
s32 func_800B53A4(s32);

void chlavaexplodbuild_spawnParticles(Actor *this);

void chlavaexplodbuild_update(s32 arg0);
void func_80105834(Actor *);
void func_80101870(Actor *, GraphicsBuffers *);
void chlavaexplodbuild_free(s32 arg0);
void *func_80108ED0();
void chlavaexplodbuild_init(s32 arg0);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chlavaexplodbuild_eventHandler(Actor *this, s32 arg1, s16 arg2);

s32 D_80800290_chlavaexplodbuild[5] = { 0x00130413, 0x000A0099, 0x00167D00, 0x00011F40, 0x1F400000 };

s32 D_808002A4_chlavaexplodbuild[15] = {
    0x001D09DD, 0x002B0200, 0x02990022, 0x01800200, 0x03800400, 0x00150000, 0x00990027, 0xFF9CFF9C,
    0x00640064, 0x00190000, 0x0007002D, 0x015E01C2, 0x002080C0, 0xC0C0011A, 0x00000000,
};

ActorData D_808002E0_chlavaexplodbuild = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x4A4,
    /*0x4*/ 0x8F0,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chlavaexplodbuild_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0x49,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0xC00,
    /*0x28*/ chlavaexplodbuild_free,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chlavaexplodbuild_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2402,
    /*0x40*/ chlavaexplodbuild_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

void chlavaexplodbuild_init(s32 arg0) {
    Struct_lava_explodbuild_temp_a0 *temp_a0;

    temp_a0 = arg0 + 4;
    temp_a0->unk44 = 45.0f;
    ml_vec3f_assign_value(temp_a0, 0xC6115000, 0x42480000, 0xC3FA0000);
    actor_updateMarkerTransform(arg0);
}

void chlavaexplodbuild_update(s32 arg0) {
    flag_setValue(FLAG3_A24_UNK, player_isCachedInCylinder(arg0 + 4, 0x708, 0x7D0, -0x1F4));
}

void chlavaexplodbuild_free(s32 arg0)
{
    flag_setValueFalse(FLAG3_A24_UNK);
}

s32 chlavaexplodbuild_eventHandler(Actor *this, s32 arg1, s16 arg2) {
    switch (arg1) {
        case 0x40:
            _chexploder_queueAtPosition(this, this->position, 0xC);
            chlavaexplodbuild_spawnParticles(this);
            func_800C4AF0(this->position, &D_80800290_chlavaexplodbuild);
            camShake_play(0, 80.0f, 0.95f);
            rumble_playEven(0, 4.0f, 0.45f);
            flag_setValueTrue(FLAG_049_PHYSICAL_HFP_StoneBuildingBroken);
            break;
        default:
            return 0;
    }
    return 1;
}

void chlavaexplodbuild_spawnParticles(Actor *this) {
    s32 i;
    f32 pos[3];
    f32 sp74[3];
    s32 temp_s3;

    ml_vec3f_copy(sp74, this->position);
    temp_s3 = func_800B53A4(10);
    for (i = 0; i < 10; i++) {
        ml_vec3f_getVecFromYaw(pos, i * 36.0f, rand_fBounded(300.0f, 400.0f));
        ml_vec3f_add(pos, this->position);
        pos[1] += rand_fBounded(400.0f, 600.0f);
        func_800BABB8(temp_s3, pos, sp74, 2.25f, D_808002A4_chlavaexplodbuild);
    }
}

ActorData* chlavaexplodbuild_getActorData()
{
    return &D_808002E0_chlavaexplodbuild;
}
