#include "common.h"
#include "gameflags.h"
#include "gc/cubesearch.h"

typedef struct {
    u8 pad0[0x72];
    u16 unk72_10 : 6;
    u16 unk72_0 : 10;
} Struct_chpowerhut_1;

typedef struct {
    u8 pad0[0xE];
    u8 unkE;
} Struct_chpowerhut_3;

typedef struct {
    u16 unk0;
    u8 pad2[4];
    u16 unk6;
    f32 unk8;
    f32 unkC;
    f32 unk10;
} Struct_chpowerhut_47C_arg1;

typedef struct {
    u16 unk0;
    f32 unk4;
    f32 unk8;
    s16 unkC;
    u8 unkE;
    f32 unk10;
    f32 unk14;
} Struct_chpowerhut_47C;

Prop* nodeprop_findByActorIdAndActorPosition(PropId arg0, Actor* arg1);
void ml_vec3s_to_vec3f(f32 dst[3], s16 src[3]);
s32 timer_secondsToTicks(f32);
s32 _glcutDll_isSpecialCutsceneActive();
void _sumumbofx_drawParticles(void *, GraphicsBuffers *);
s32 rand_iBounded(s32, s32);
void modelRender_setAppendageVisibility(s32, s32);
void func_800DF830(s32);
void *asset_load(s32);
void* modelRender_drawModel(f32 position[3], f32 arg1[3], f32 scale, f32 arg3[3], s32 arg4);
u8 _subaddieaudioloop_setActive(u8, f32 *, s32, s32 *, s32);
void _subaddieaudioquick_playSound(Actor *, f32 *, s32 *);
void rumble_playEven(s32, f32, f32);
s32 camShake_play(s32, f32, f32);
s32 timer_reachedZero(f32 *);
int rand_percentChance(f32);
f32 rand_fBounded(f32, f32);
s32 light_createNew(void);
void light_setColors(s32, u32[3]);
void light_setPosition(s32, f32[3]);
void light_setRange(s32, f32 *);
s16 _chmumbopad_getMagicEffectAsset(s32);
s32 _sumumbofx_init(s32, s32, s32, s16);
s32 _sumumbofx_startFadeIn(s32, s32);
s32 _sumumbofx_initParticles(s32);
s32 _sumumbofx_setFadeDuration(s32, s32);
s32 _sumumbofx_setParticleScale(s32, s32);
s32 _sumumbofx_updateParticleProgress(s32, f32);
void _sumumbofx_updateYawParticles(s32, f32, f32, s32, s32, f32 *, f32 *, s32 *);
void _sumumbofx_startFadeOut(s32, f32);
void _sumumbofx_startParticleAnimation(s32, f32);
f32 _sumumbofx_getSize(s32);
s32 _sumumbofx_free(s32, s32);
f32 _sumumbofx_getOpacity(s32);

void chpowerhut_initEffect(s32 arg0);
void chpowerhut_updateEffect(Actor *actor, Struct_chpowerhut_47C_arg1 *arg1);
s32 chpowerhut_finishEffect(s32 arg0);
void chpowerhut_updateProgress(Actor *actor, Struct_chpowerhut_47C_arg1 *info);
void chpowerhut_spawnParticles(Actor *actor);

f32 D_80800950_chpowerhut[2] = { 600.0f, 1200.0f };
u32 D_80800958_chpowerhut[3] = { 255, 32, 32 };
u32 D_80800964_chpowerhut[3] = { 32, 255, 32 };
s32 D_80800970_chpowerhut[6] = { 0x00130527, 0x000E00D9, 0x00F30019, 0x00164E20, 0x00010258, 0x09C40000 };
f32 D_80800988_chpowerhut[3] = { 0.0f, 0.0f, 0.0f };
s32 D_80800994_chpowerhut[3] = { 0x00000000, 0x42B40000, 0x00000000 };
s32 D_808009A0_chpowerhut[5] = { 0x0013052E, 0x000D0126, 0x01400018, 0x000105DC, 0x1F400000 };
s32 D_808009B4_chpowerhut[3] = { 0x00130611, 0x00180002, 0x00000000 };

s32 D_808009C0_chpowerhut[15] = {
    0x001D09DD, 0x000E001E, 0x0028002D, 0x009600FA, 0x0020C0FF, 0xC0C00031, 0xFFD8FFD8, 0x00161208,
    0x002200CC, 0x01000199, 0x01CC0015, 0x00190099, 0x002B0133, 0x01990000, 0x00000000,
};

s32 chpowerhut_init(Actor *actor, Struct_chpowerhut_47C_arg1 *info) {
    Struct_chpowerhut_47C *mem = actor_getAdditionalMem(actor, 0);

    ml_vec3s_to_vec3f(actor->actorDataf, _nodeprop_findByActorIdAndActorPosition(0x154, actor));
    mem->unk4 = info->unk8;
    mem->unk0 = timer_secondsToTicks(1.5f);
    mem->unkC = 1;
    mem->unkE = 0;
    mem->unk14 = 0.0f;
    if (flag_getValue(info->unk0) || _glcutDll_isSpecialCutsceneActive()) {
        func_80101FDC(actor, 5);
        mem->unkC = 4;
        mem->unk14 = 1.0f;
        return 1;
    }
    return 0;
}

s32 chpowerhut_update(Actor *this, u16 *arg1) {
    _subaddieaudioloop_updateNear(this, (s32)this->position, flag_getValue(*arg1) || _glcutDll_isSpecialCutsceneActive(), 0x708, D_80800970_chpowerhut);
    switch (((Struct_chpowerhut_1 *)this)->unk72_10) {
        case 2:
            chpowerhut_updateEffect(this, arg1);
            return 0;
        case 3:
            chpowerhut_updateEffect(this, arg1);
            chpowerhut_updateProgress(this, arg1);
            return 0;
        case 4:
            chpowerhut_updateEffect(this, arg1);
            if (chpowerhut_finishEffect((s32)this)) {
                _subaddieDll_entrypoint_4(this, 0);
                return 1;
            }
    }
    return 0;
}

void chpowerhut_draw(Actor *actor, GraphicsBuffers *arg1) {
    Struct_chpowerhut_47C *mem = actor_getAdditionalMem(actor, 0);
    s32 i;
    s32 visible;

    if (actor_getAdditionalMem(actor, 1)) {
        _sumumbofx_drawParticles(actor_getAdditionalMem(actor, 1), arg1);
    }
    if (mem->unkC == 3) {
        visible = rand_iBounded(0, 4);
        for (i = 0; i != 4; i++) {
            modelRender_setAppendageVisibility(i + 1, visible == i ? 1 : 0);
        }
        func_800DF830(2);
        modelRender_drawModel(actor->actorDataf, D_80800988_chpowerhut, 2.5f, NULL, asset_load(0x742));
    }
}

s32 chpowerhut_updateEvent(Actor *arg0, s32 arg1, s32 arg2, u16 *arg3) {
    switch (arg1) {
        case 0xA:
            if (flag_getValue(arg3[0]) || _glcutDll_isSpecialCutsceneActive()) {
                return 0;
            }
            func_80101FDC((s32)arg0, 2);
            _subaddieDll_entrypoint_4(arg0, 1);
            func_80103110(arg0, 1);
            chpowerhut_initEffect((s32)arg0);
            _capod_entrypoint_13(arg0->marker, NULL, arg3[1], arg3[2]);
            break;
        case 0x95:
            ((Struct_chpowerhut_3 *)actor_getAdditionalMem((s32)arg0, 0))->unkE = 0;
            arg0->actorData[4] = light_createNew();
            light_setRange(arg0->actorData[4], D_80800950_chpowerhut);
            light_setPosition(arg0->actorData[4], arg0->actorDataf);
            light_setColors(arg0->actorData[4], (flag_getValue(arg3[0]) || _glcutDll_isSpecialCutsceneActive()) ? D_80800964_chpowerhut : D_80800958_chpowerhut);
            func_80103110(arg0, flag_getValue(arg3[0]));
            break;
        default:
            return 0;
    }
    return 1;
}

void chpowerhut_initEffect(s32 arg0) {
    s32 sp1C;
    s32 temp_v0;

    _sumumbofx_init(arg0, 1, 0x14, _chmumbopad_getMagicEffectAsset(3));
    temp_v0 = actor_getAdditionalMem(arg0, 1);
    sp1C = temp_v0;
    _sumumbofx_initParticles(temp_v0);
    _sumumbofx_setParticleScale(sp1C, 0x40100000);
    _sumumbofx_startFadeIn(sp1C, 0x40400000);
    _sumumbofx_setFadeDuration(sp1C, 0x40400000);
}

void chpowerhut_updateEffect(Actor *actor, Struct_chpowerhut_47C_arg1 *arg1) {
    f32 sp34[3];
    s32 sp30;
    Struct_chpowerhut_47C *sp2C;

    sp30 = actor_getAdditionalMem((s32)actor, 1);
    sp2C = (Struct_chpowerhut_47C *)actor_getAdditionalMem((s32)actor, 0);
    ml_vec3f_clear(sp34);
    if (flag_getValue(FLAG3_9DE_UNK)) {
        _sumumbofx_updateYawParticles(sp30, 500.0f, arg1->unk6, 0, 0x14, sp34, actor->position, D_80800994_chpowerhut);
        switch (actor->unk70_10) {
            case 2:
                if (_sumumbofx_getSize(sp30) == 0.0f && _sumumbofx_updateParticleProgress(sp30, 1.85f)) {
                    _sumumbofx_startParticleAnimation(sp30, arg1->unk8);
                    func_80101FDC((s32)actor, 3);
                }
                break;
            case 3:
                sp2C->unk8 = arg1->unk8 - sp2C->unk4;
                if (timer_reachedZero(&sp2C->unk4)) {
                    _chglowbo_queueSpawn();
                    _sumumbofx_startFadeOut(sp30, 1.5f);
                    func_80101FDC((s32)actor, 4);
                }
                break;
        }
        _sumumbofx_updateFade(sp30);
    }
}

s32 chpowerhut_finishEffect(s32 arg0) {
    s32 var_v0;
    u16 *temp_v0;

    var_v0 = 0;
    if (_sumumbofx_getOpacity(actor_getAdditionalMem(arg0, 1)) < 0.05f) {
        temp_v0 = actor_getAdditionalMem(arg0, 0);
        if (*temp_v0 != 0) {
            *temp_v0 -= 1;
            return 0;
        }
        _sumumbofx_free(arg0, 1);
        func_80101FDC(arg0, 5);
        flag_setValueFalse(FLAG3_9DE_UNK);
        flag_setValueTrue(FLAG3_9DF_UNK);
        var_v0 = 1;
        /* Duplicate return node #4. Try simplifying control flow for better match */
        return var_v0;
    }
    return var_v0;
}

void chpowerhut_updateProgress(Actor *actor, Struct_chpowerhut_47C_arg1 *info) {
    Struct_chpowerhut_47C *mem = actor_getAdditionalMem(actor, 0);
    s32 done;

    mem->unkE = _subaddieaudioloop_setActive(mem->unkE, actor->actorDataf, mem->unkC == 3, D_808009A0_chpowerhut, actor->unk70_0);
    switch (mem->unkC) {
        case 1:
            if (info->unk8 - mem->unk4 > info->unkC) {
                mem->unkC = 2;
            }
            break;
        case 2:
            _subaddieaudioquick_playSound(actor, actor->actorDataf, D_808009B4_chpowerhut);
            mem->unkC = 3;
            mem->unk10 = info->unk10;
            light_setColors(actor->actorData[4], D_80800964_chpowerhut);
            rumble_playEven(0, 2.0f, 1.0f);
            camShake_play(0, 20.0f, 0.9f);
            flag_setValueTrue(info->unk0);
            event_sendToActorsOfType(0x33D, 0xA, 0);
            break;
        case 3:
            done = timer_reachedZero(&mem->unk10);
            mem->unk14 = 1.0f;
            if (rand_percentChance(0.8f) && mem->unk10 > 0.15f) {
                mem->unk14 *= rand_fBounded(0.25f, 0.5f);
            }
            if (done) {
                mem->unkC = 4;
                mem->unk14 = 1.0f;
            }
            chpowerhut_spawnParticles(actor);
            break;
    }
}

void chpowerhut_spawnParticles(Actor *actor) {
    if (main_getFrameCountBits(3) == 0) {
        particleEmitter_spawnFromCommands(actor->actorDataf, actor->actorDataf, 1.0f, 2, D_808009C0_chpowerhut);
    }
}

int chpowerhut_isProgressBetween(Actor *arg0, f32 arg1, f32 *arg2) {
    f32 *mem = actor_getAdditionalMem(arg0, 0);
    f32 delta = arg2[2] - mem[1];
    return arg1 < delta && mem[2] <= arg1;
}
