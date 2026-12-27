#include "common.h"
#include "gameflags.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} Struct_chminelight_eh_arg2;

typedef struct {
    u8 red;
    u8 green;
    u8 blue;
} Struct_chminelight_color;

void *actor_getAdditionalMem(Actor *, u32);
s32 main_getFrameCountBits(s32);
f32 rand_f(void);
f32 rand_fBounded(f32, f32);
void light_getPosition(s32, f32 *);
void _subaddieaudioquick_playSound(Actor *, f32 *, s32 *);
void light_setColors(s32, u32[3]);
s32 _idworld_getWorldObject(s32);
s32 mapModel_getSectionId(s32);
void _idworldmake_replaceId(s32, s32, s32, s32);
void func_800EDDDC(s32, f32 *, f32 *, f32);
void light_getColor(s32, s32 *);

void chminelight_update(Actor *actor);
void func_80105834(Actor *);
void func_8010A730(Actor *, GraphicsBuffers *);
void chminelight_free(s32 arg0);
void chminelight_init(Actor *actor);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chminelight_eventHandler(Actor *this, s32 event, Struct_chminelight_eh_arg2 arg2);

s32 D_80800660_chminelight[5] = { 0x001304FC, 0x000D00F3, 0x010C0016, 0x2EE00002, 0x00000000 };
s32 D_80800674_chminelight[5] = { 0x001304FC, 0x000D00F3, 0x010C0016, 0x17700002, 0x00000000 };

s32 D_80800688_chminelight[9] = {
    3, 4, 5, 6, 7, 8, 9, 10,
    11,
};

ActorData D_808006AC_chminelight = {
    /*0x0*/ 0x2C8,
    /*0x2*/ 0x303,
    /*0x4*/ 0,
    /*0x6*/ 4,
    /*0x8*/ NULL,
    /*0xC*/ chminelight_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_8010A730,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x8,
    /*0x26*/ 0x4,
    /*0x28*/ chminelight_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0x1B,
    /*0x32*/ 0,
    /*0x34*/ chminelight_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2,
    /*0x40*/ chminelight_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 chminelight_eventHandler(Actor *this, s32 event, Struct_chminelight_eh_arg2 arg2) {
    s32 world;
    f32 sp24[4];
    s32 obj;

    switch (event) {
        case 0x95:
        world = _idworld_getWorldObject(0x1AA);
        if (world) {
            sp24[0] = *(f32 *)((u8 *)this + 0x30);
            sp24[1] = *(f32 *)((u8 *)this + 0x30);
            sp24[2] = *(f32 *)((u8 *)this + 0x30);
            sp24[3] = *(f32 *)((u8 *)this + 0x30);
            if ((obj = mapModel_getSectionId(0))) {
                _idworldmake_replaceId(obj, 0x69, 0x1AA, 1);
            }
            if ((obj = mapModel_getSectionId(1))) {
                _idworldmake_replaceId(obj, 0x69, 0x1AA, 1);
            }
            func_800EDDDC(world, sp24, sp24, 0.0f);
        }
        if (_glcutDll_isCutsceneActive(0x15)) {
            if (flag_getValue(FLAG3_9E0_UNK)) {
                _capod_entrypoint_13(this->marker, NULL, 0, 0x6910);
            } else {
                _capod_entrypoint_13(this->marker, NULL, 2, 0x6910);
            }
            this->unk64_20 = TRUE;
        }
            break;
        default:
            return 0;
    }
    return 1;
}

void chminelight_update(Actor *actor) {
    s32 world;
    f32 brightness;
    s32 color[3];
    s32 i;
    Struct_chminelight_color *mem;
    f32 values[4];

    mem = actor_getAdditionalMem(actor, 0);
    switch ((s32)actor->unk70_10) {
        case 2:
            if (actor->actorDataf[6] <= 0.975f) {
                if (main_getFrameCountBits(3)) {
                    actor->actorDataf[6] += 0.025f;
                }
            } else {
                actor->unk70_10 = 3;
            }
            break;
        case 4:
            if (actor->actorDataf[6] >= 0.02f) {
                if (main_getFrameCountBits(3)) {
                    actor->actorDataf[6] -= 0.02f;
                }
            } else {
                actor->unk70_10 = 1;
            }
            break;
    }
    if (actor->unk54 != actor->actorDataf[6]) {
        brightness = actor->actorDataf[6];
        if (brightness < 0.9f && rand_f() < 0.8f) {
            brightness *= rand_fBounded(0.25f, 0.5f);
            light_getPosition(D_80800688_chminelight[actor->unk6C_0], actor->actorDataf);
            if ((s32)actor->unk70_10 == 2) {
                if (rand_f() < 0.3f) {
                    _subaddieaudioquick_playSound(actor, actor->position, D_80800660_chminelight);
                }
            } else if (rand_f() < 0.15f) {
                _subaddieaudioquick_playSound(actor, actor->position, D_80800674_chminelight);
            }
        }
        for (i = 0; i < 2; i++) {
            color[0] = mem[actor->unk6C_0].red * brightness;
            color[1] = mem[actor->unk6C_0].green * brightness;
            color[2] = mem[actor->unk6C_0].blue * brightness;
            light_setColors(D_80800688_chminelight[actor->unk6C_0], color);
            if (actor->unk6C_0 >= 8) {
                actor->unk6C_0 = 0;
                actor->unk54 = actor->actorDataf[6];
            } else {
                actor->unk6C_0++;
            }
        }
    }
    world = _idworld_getWorldObject(0x1AA);
    if (world) {
        values[0] = actor->actorDataf[6];
        values[1] = actor->actorDataf[6];
        values[2] = actor->actorDataf[6];
        values[3] = actor->actorDataf[6];
        func_800EDDDC(world, values, values, 0.0f);
    }
}

void chminelight_free(s32 arg0) 
{
}

void chminelight_init(Actor *actor) {
    u8 *temp_v0;
    s32 i;
    s32 sp3C[3];
    u8 *var_s0;

    temp_v0 = actor_getAdditionalMem(actor, 0);
    for (i = 0, var_s0 = temp_v0; i < 9; i++) {
        light_getColor(D_80800688_chminelight[i], sp3C);
        *var_s0++ = sp3C[0];
        *var_s0++ = sp3C[1];
        *var_s0++ = sp3C[2];
    }
    if (flag_getValue(FLAG3_9E0_UNK)) {
        if (actor->unk70_10 != 3) {
            actor->unk70_10 = 2;
            actor->unk54 = -1.0f;
            if (!_glcutDll_isCutsceneActive(0x15)) {
                actor->actorDataf[6] = 1.0f;
            } else {
                actor->actorDataf[6] = 0.0f;
            }
        }
    } else {
        if (actor->unk70_10 != 1) {
            actor->unk70_10 = 4;
            actor->unk54 = -1.0f;
            if (!_glcutDll_isCutsceneActive(0x15)) {
                actor->actorDataf[6] = 0.0f;
            } else {
                actor->actorDataf[6] = 1.0f;
            }
        }
    }
    chminelight_update(actor);
}

ActorData* chminelight_getActorData()
{
    return &D_808006AC_chminelight;
}
