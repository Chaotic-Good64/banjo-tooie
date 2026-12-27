#include "common.h"
#include "gameflags.h"
#include "ca/pod.h"
#include "core2/1E691A0.h"
#include "core2/1EA78C0.h"
#include "core2/1EA9160.h"
#include "core2/1EB3750.h"
#include "core2/1EB5980.h"
#include "core2/1EC8070.h"
#include "core2/1ED4E30.h"
#include "core2/1ED8C80.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDFED0.h"
#include "core2/1EE27C0.h"
#include "fx/airbub.h"
#include "gc/dialogcamera.h"
#include "gl/cutDll.h"
#include "su/baddieaudioquick.h"
#include "su/baddiedialog.h"
#include "su/subgame.h"

typedef struct {
    f32 unk0[3];
    f32 unkC[3];
    f32 unk18;
    f32 unk1C;
    f32 unk20;
    f32 unk24;
    f32 unk28;
    f32 unk2C;
    u8 unk30;
    s16 unk32;
    s16 unk34;
    s16 unk36[20][3];
    s32 unkB0[6]; // state of _susubgame
} Struct_chfishshootgame_mem;

f32 _dbskeleton_getScale(s32);
void _gctransitionDll_spawnRipple();
f32 mapModel_getFloorY(f32 *);
void player_pushActiveOutOfCylinder(f32 *, f32, f32, f32);
f32 meter_getValue(s32);
void chfishshootgame_spawnBubbles(Actor *arg0);
void chfishshootgame_playSound(Actor *arg0, f32 arg1);
void chfishshootgame_spawnReward(Actor *arg0);
void chfishshootgame_updateState(Actor *arg0, s32 arg1);
void chfishshootgame_startDialog(Actor *arg0);
void chfishshootgame_getModelHeight(Actor *arg0);
void chfishshootgame_getTargetPosition(Actor *arg0, f32 arg1[3]);
void chfishshootgame_spawnChild(Actor *arg0);
void chfishshootgame_spawnFish(Actor *arg0);
void chfishshootgame_playLoopSound(Actor *arg0);
void chfishshootgame_updateProgress(Actor *arg0, s32 arg1, f32 arg2);
void chfishshootgame_faceTarget(Actor *arg0);
void chfishshootgame_updateBob(Actor *arg0);
void chfishshootgame_setState(Actor *arg0, s32 arg1);

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chfishshootgame_Anim;

void chfishshootgame_actor1BE_update(Actor *actor);
void chfishshootgame_actor1BE_free(Actor *arg0);
s32 chfishshootgame_actor1BE_eventHandler(Actor *actor, s32 arg1, s32 arg2);
void chfishshootgame_actor1BF_update(Actor *arg0);
void chfishshootgame_actor1BF_init(Actor *arg0);
s32 chfishshootgame_actor1BF_eventHandler(Actor *arg0, s32 arg1, s32 arg2);

Struct_chfishshootgame_Anim D_80801840_chfishshootgame[14] = {
    { 0.0f, 0, 0 },
    { 12.0f, 0x170, 0 },
    { 12.0f, 0x170, 0 },
    { 4.667f, 0x16F, 2 },
    { 5.46f, 0x16E, 0 },
    { 1.2f, 0x16D, 2 },
    { 5.46f, 0x16E, 0 },
    { 1.3f, 0x16B, 2 },
    { 4.0f, 0x16C, 0 },
    { 4.0f, 0x16C, 0 },
    { 5.46f, 0x16E, 0 },
    { 5.46f, 0x16E, 0 },
    { 5.46f, 0x16E, 0 },
    { 0.0f, 0, 0 },
};

f32 D_808018B0_chfishshootgame[4] = { 190.0f, 160.0f, 160.0f, 100.0f };

ActorData D_808018C0_chfishshootgame = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x1BE,
    /*0x4*/ 0x6D1,
    /*0x6*/ 1,
    /*0x8*/ D_80801840_chfishshootgame,
    /*0xC*/ chfishshootgame_actor1BE_update,
    /*0x10*/ func_80102EC0,
    /*0x14*/ func_80101870,
    /*0x18*/ 0x1388,
    /*0x1A*/ 0,
    /*0x1C*/ 2.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x100,
    /*0x28*/ chfishshootgame_actor1BE_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0xC8,
    /*0x32*/ 0,
    /*0x34*/ NULL,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x402,
    /*0x40*/ chfishshootgame_actor1BE_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 D_80801908_chfishshootgame[2] = { 0x0013055B, 0x001B0000 };

s32 D_80801910_chfishshootgame[9] = {
    0x001D09DB, 0x00161001, 0x002A0000, 0x00000200, 0x02800015, 0x00000080, 0x00220200, 0x02000600,
    0x06000000,
};

s32 D_80801934_chfishshootgame[17] = {
    0x001D09DA, 0x0020FFFF, 0xFEB4001B, 0xFAECFAEC, 0x00070001, 0x00150000, 0x00CC0022, 0x0005000A,
    0x00020002, 0x002B0200, 0x02000016, 0x1000002D, 0x019002BC, 0x000B0064, 0x00780000, 0x00001E1A,
    0x00000000,
};

s32 D_80801978_chfishshootgame[3] = { 0x0013055A, 0x001D001B, 0x00000000 };
s32 D_80801984_chfishshootgame[2] = { 0x0013055E, 0x001B0000 };
subaddiedialog_UnkStruct0 D_8080198C_chfishshootgame = { 0x449, 600, 0xFEC, 0xFED, 1, 0x1060, 0, 99, 2, 10, 14, 40, 2 };
s16 D_808019A8_chfishshootgame[8] = { 0x0206, 0x0013, 0x0516, 0x0016, 0x4E20, 0x001B, 0x0000, 0x0000 };
f32 D_808019B8_chfishshootgame[4] = { 0.16f, 0.28f, 0.4f, -1.0f };
u32 D_808019C8_chfishshootgame[2] = { 0x0013055F, 0x00000000 };

Struct_chfishshootgame_Anim D_808019D0_chfishshootgame[6] = {
    { 0.0f, 0, 0 },
    { 1.0f, 0x1C2, 0 },
    { 0.61f, 0x1C2, 0 },
    { 0.61f, 0x1C3, 2 },
    { 2.16f, 0x1C4, 2 },
    { 1.0f, 0x1C2, 0 },
};

ActorData D_80801A00_chfishshootgame = {
    /*0x0*/ 0x1C8,
    /*0x2*/ 0x1BF,
    /*0x4*/ 0x6DE,
    /*0x6*/ 1,
    /*0x8*/ D_808019D0_chfishshootgame,
    /*0xC*/ chfishshootgame_actor1BF_update,
    /*0x10*/ func_80102EC0,
    /*0x14*/ func_80101870,
    /*0x18*/ 0x1388,
    /*0x1A*/ 0,
    /*0x1C*/ 3.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x10C,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chfishshootgame_actor1BF_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8020,
    /*0x3E*/ 0,
    /*0x40*/ chfishshootgame_actor1BF_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 D_80801A48_chfishshootgame[7] = { 0x002CFFD8, 0xFFD8FFD8, 0x00280028, 0x00280022, 0x000C0017, 0x000C0017, 0x141A0000 };
s32 D_80801A64_chfishshootgame[2] = { 0x0013055D, 0x001B0000 };
s32 D_80801A6C_chfishshootgame[2] = { 0x0013055C, 0x001B0000 };
s32 D_80801A74_chfishshootgame[2] = { 0x0013049C, 0x001B0000 };

ActorData D_80801A7C_chfishshootgame = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x1D0,
    /*0x4*/ 0x6F3,
    /*0x6*/ 1,
    /*0x8*/ D_80801840_chfishshootgame,
    /*0xC*/ func_80102EC0,
    /*0x10*/ func_80102EC0,
    /*0x14*/ func_80101870,
    /*0x18*/ 0x1388,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x404,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ NULL,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2,
    /*0x40*/ NULL,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData* chfishshootgame_actor1BE_getActorData()
{
    return &D_808018C0_chfishshootgame;
}

void chfishshootgame_init(Actor *actor) {
    Struct_chfishshootgame_mem *mem;
    s32 i;
    Prop *props[20];

    mem = actor_getAdditionalMem(actor, 0);
    _susubgame_disableMeter(0);
    if (collectable_isSpawned(0x21, 1) && !_glcutDll_isSpecialCutsceneActive()) {
        actor_mark_delete(actor);
        return;
    }
    ml_vec3f_copy(mem->unk0, actor->position);
    mem->unk34 = _gccubesearch_findPropsByActorId(0x1C0, props, 20);
    mem->unk32 = -1;
    for (i = 0; i < mem->unk34; i++) {
        _gspropctrl_getShortPosition(props[i], mem->unk36[i]);
    }
    props[0] = _nodeprop_findByActorIdAndActorPosition(0x1C1, actor);
    _nodeprop_getPosition(props[0], mem->unkC);
    mem->unk20 = mapModel_getFloorY(actor->position);
    mem->unk28 = _dbskeleton_getScale(modelbin_getSkeleton(marker_loadModel(actor->marker)));
    mem->unk2C = 32000.0f;
    func_80108B04(actor, 1);
    _susubgame_init(actor, mem->unkB0, 0);
    _susubgame_setViewBounds(mem->unkB0, D_808018B0_chfishshootgame);
}

void chfishshootgame_actor1BE_free(Actor *arg0) {
    Struct_chfishshootgame_mem *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    _susubgame_disableMeter(0);
    if (comusic_isTrackQueued(0x53) != 0) {
        comusic_fadeTrack(0x53, 0, 0xFA0);
        comusic_stopTrackWhenSilent(0x53);
    }
    if (_susubgame_getState(arg0, mem->unkB0) != 0) {
        _susubgame_stopCameras(arg0, mem->unkB0);
    }
}

void chfishshootgame_spawnBubbles(Actor *actor) {
    Struct_chfishshootgame_mem *mem;
    f32 sp38[3];
    f32 sp2C[3];
    s32 sp28;

    mem = actor_getAdditionalMem(actor, 0);
    ml_vec3f_copy(sp38, actor->position);
    sp38[1] = mem->unk20;
    particleEmitter_spawnFromCommands(sp38, NULL, 1.0f, 1, D_80801910_chfishshootgame);
    sp28 = graphics_getWeatherEmitter(1);
    particleEmitter_setMinHeight(sp28, (s16)sp38[1]);
    particleEmitter_setPositionCallback(sp28, (s32)_gctransitionDll_spawnRipple);
    ml_vec3f_copy(sp2C, sp38);
    sp2C[1] -= 200.0f;
    func_800BABB8(sp28, sp38, sp2C, 1.0f, D_80801934_chfishshootgame);
    _subaddieaudioquick_playSound(actor, actor->position, D_80801908_chfishshootgame);
}

void chfishshootgame_playSound(Actor *actor, f32 arg1) {
    sfxsource_setSoundListPitch(arg1);
    _subaddieaudioquick_playSound(actor, actor->position, D_80801978_chfishshootgame);
}

void chfishshootgame_spawnReward(Actor *actor) {
    Struct_chfishshootgame_mem *mem = actor_getAdditionalMem(actor, 0);
    f32 position[3];

    ml_vec3f_copy(position, actor->position);
    position[1] -= 100.0f;
    collectable_spawnItem(0x21, 1, actor->position, 4, actor->marker);
    _susubgame_switchPlayerToUcam(actor, mem->unkB0, 0, 0x2090, 0);
}

void chfishshootgame_updateState(Actor *actor, s32 arg1) {
    Struct_chfishshootgame_mem *mem = actor_getAdditionalMem(actor, 0);
    s32 dialog = 0;
    s32 triggered = FALSE;
    u32 state = actor->unk70_10;
    f32 position[3];

    if (arg1 != state) {
        switch (arg1) {
            case 0xD:
                _susubgame_stopCameras(actor, mem->unkB0);
                chfishshootgame_playSound(actor, 0.8f);
                actor_mark_delete(actor);
                actorMarker_mark_delete(actor->unk3C);
                return;
            case 2:
                if (state != 1) {
                    _susubgame_setPlayerViews(actor, mem->unkB0, 3, 1, 0);
                    dialog = 0xFEF;
                }
                break;
            case 0xA:
                mem->unk18 = 0.0f;
                mem->unk1C = 0.05f;
                mem->unk30 = FALSE;
                flag_setValue(FLAG0_000_STATE_CANARY_MARY_CAGE_TRIGGER_DIALOG, FALSE);
                break;
            case 0xC:
                if (state == 4) {
                    func_800FC6B0(0x16);
                    comusic_fadeTrack(0x53, 0, 0xFA0);
                    comusic_stopTrackWhenSilent(0x53);
                    flag_setValue(FLAG0_000_STATE_CANARY_MARY_CAGE_TRIGGER_DIALOG, TRUE);
                    dialog = 0x1024;
                    _susubgame_setPlayerViews(actor, mem->unkB0, 3, 1, 0);
                    chfishshootgame_getTargetPosition(actor, position);
                    position[1] -= 60.0f;
                    _gcdialogcamera_setFocusPosition(position);
                } else {
                    dialog = 0x1023;
                    chfishshootgame_playSound(actor, 1.2f);
                    _susubgame_setPlayerViews(actor, mem->unkB0, 5, 1, 0);
                }
                break;
            case 0xB:
                _susubgame_switchPlayerToUcam(actor, mem->unkB0, 0xB, 0x2090, 0);
                flag_setValue(FLAG0_000_STATE_CANARY_MARY_CAGE_TRIGGER_DIALOG, TRUE);
                break;
            case 4:
                _susubgame_stopCameras(actor, mem->unkB0);
                actor->unk58 = 0.0f;
                func_800CE8D8(0, 60.0f, 0x3C);
                func_800CE88C(0, 1);
                func_800FC6B0(0x53);
                break;
            case 5:
                func_800CE88C(0, 0);
                _subaddieaudioquick_playSound(actor, actor->position, D_80801984_chfishshootgame);
                mem->unk30 = TRUE;
                triggered = TRUE;
                break;
            case 7:
                triggered = TRUE;
                chfishshootgame_spawnBubbles(actor);
                break;
            case 3:
                chfishshootgame_playSound(actor, 1.0f);
                break;
            case 6:
                mem->unk1C = 0.1f;
                if (mem->unk18 < 0.5f) {
                    mem->unk18 = 1.0f - mem->unk18;
                }
                break;
            case 8:
                dialog = 0xFEE;
                _susubgame_setPlayerViews(actor, mem->unkB0, 3, 1, 0);
                break;
            case 9:
                mem->unk18 = 0.5f;
                mem->unkC[1] = mem->unk0[1];
                mem->unk0[1] += 900.0f;
                mem->unk1C = 0.1f;
                _susubgame_switchPlayerToUcam(actor, mem->unkB0, 4, 0x2090, 0);
                break;
        }
        func_80102424(actor, arg1);
        func_80102424(actorList_getFromMarker(actor->unk3C), arg1);
        if (dialog && !func_80090270()) {
            _subaddiedialog_show(actor->marker, dialog, 0xA, actor->position, 0x63);
        }
        if (triggered) {
            flag_setValueTrue(FLAG0_000_STATE_CANARY_MARY_CAGE_TRIGGER_DIALOG);
        }
    }
}

void chfishshootgame_showDialog(Actor *actor, s32 arg1, s32 arg2) {
    s32 state;
    s32 dialog;
    s32 flags;
    Struct_chfishshootgame_mem *mem;

    flags = 0xE;
    state = 0;
    dialog = 0;
    mem = actor_getAdditionalMem(actor, 0);

    switch (arg1) {
        case 0xFEC:
            dialog = 0x105E;
            flags |= 0x40;
            break;
        case 0x105E:
            flag_setValueTrue(FLAG_449_UNK);
            // fallthrough
        case 0xFED:
            dialog = (arg2 == 1) ? 0x1025 : 0x1026;
            break;
        case 0xFEE:
            chfishshootgame_spawnReward(actor);
            break;
        case 0xFEF:
            _susubgame_setPlayerViews(actor, mem->unkB0, 5, 1, 0);
            dialog = 0x105F;
            flags |= 0x40;
            break;
        case 0x105F:
            if (arg2 == 1) {
                dialog = 0x1025;
            } else {
                dialog = 0x1026;
            }
            flags &= ~0x40;
            break;
        case 0xFF0:
            state = 9;
            break;
        case 0x1023:
            state = 4;
            break;
        case 0x1024:
            state = 0xB;
            break;
        case 0x1025:
            if (_susubgame_getState(actor, mem->unkB0)) {
                _susubgame_stopCameras(actor, mem->unkB0);
            }
            state = 3;
            break;
        case 0x1026:
            if (_susubgame_getState(actor, mem->unkB0)) {
                _susubgame_stopCameras(actor, mem->unkB0);
            }
            // fallthrough
        case 0x1060:
            state = 1;
            break;
        default:
            break;
    }
    if (state) {
        chfishshootgame_updateState(actor, state);
    }
    if (dialog) {
        _subaddiedialog_show(actor->marker, dialog, flags, actor->position, 0x63);
    }
}

void chfishshootgame_startDialog(Actor *actor) {
    subaddiedialog_UnkStruct0 *options = &D_8080198C_chfishshootgame;

    if (flag_getValue(FLAG_449_UNK)) {
        options->unk14 |= 0x42;
    } else {
        options->unk14 &= ~0x40;
    }
    _subaddiedialog_tryStartConfiguredDialog(actor, actor->position, options);
}

void chfishshootgame_getModelHeight(Actor *actor) {
    s32 pad;
    s32 model = func_8008C27C(anctrl_getAnimation(actor_getAnimCtrl(actor)));
    Struct_chfishshootgame_mem *mem = actor_getAdditionalMem(actor, 0);
    f32 pos[3];

    boneTransformList_getScale(model, 0x5D, pos);
    mem->unk24 = mem->unk28 * pos[1];
}

void chfishshootgame_getTargetPosition(Actor *actor, f32 arg1[3]) {
    Struct_chfishshootgame_mem *mem = actor_getAdditionalMem(actor, 0);

    ml_vec3f_copy(arg1, actor->position);
    arg1[1] += mem->unk24 + 60.0f;
}

void chfishshootgame_spawnChild(Actor *arg0) {
    arg0->unk3C = func_80108528(0x1D0, arg0->position, 0, &arg0)->marker;
}

void chfishshootgame_spawnFish(Actor *actor) {
    f32 sp24[3];
    Actor *a;
    Struct_chfishshootgame_mem *mem;
    mem = actor_getAdditionalMem(actor, 0);
    ml_vec3s_to_vec3f(sp24, mem->unk36[mem->unk32]);
    sp24[1] = actor->position[1] + rand_fBounded(-200.0f, 0.0f);
    if (sp24[1] < mem->unkC[1]) {
        sp24[1] = mem->unkC[1];
    } else if (mem->unk0[1] < sp24[1]) {
        sp24[1] = mem->unk0[1];
    }
    a = func_80108528(0x1BF, sp24, 0, &actor);
    a->unk3C = actor->marker;
    a->unk58 = (mem->unk18 * 100.0f) + 100.0f;
    a->unk50 = mem->unk20;
}

void chfishshootgame_playLoopSound(Actor *actor) {
    u8 id = actor->unk5F;

    if (id == 0) {
        actor->unk5F = sfxsource_playSoundList(0, NULL, D_808019A8_chfishshootgame);
        id = actor->unk5F;
    }
    sfxsource_playSoundList(id, NULL, NULL);
}

void chfishshootgame_updateProgress(Actor *actor, s32 arg1, f32 arg2) {
    Struct_chfishshootgame_mem *mem;
    f32 t;

    mem = (Struct_chfishshootgame_mem *)actor_getAdditionalMem(actor, 0);
    mem->unk18 += mem->unk1C * time_getDelta();
    if (arg2 < mem->unk18) {
        mem->unk18 = arg2;
        chfishshootgame_updateState(actor, arg1);
    }
    t = (mem->unk18 > 0.5f) ? 1.0f - mem->unk18 : mem->unk18;
    actor->position[1] = mem->unk0[1] + (mem->unkC[1] - mem->unk0[1]) * (t + t);
    chfishshootgame_playLoopSound(actor);
}

void chfishshootgame_actor1BE_update(Actor *actor) {
    Struct_chfishshootgame_mem *mem = actor_getAdditionalMem(actor, 0);
    f32 delta = time_getDelta();
    f32 target[3];
    f32 light[3];
    s32 index;
    Actor *other;

    chfishshootgame_getModelHeight(actor);
    chfishshootgame_getTargetPosition(actor, target);
    target[1] -= 60.0f;
    ml_vec3f_assign_value(light, target[0] - 1.0f, target[1], target[2] - 17.0f);
    player_pushActiveOutOfCylinder(light, 340.0f, 0.0f, 160.0f);
    target[1] += 340.0f;
    activePlayer_pushOutOfCylinder(target, 2500.0f, 0.0f, 10.0f);
    switch (actor->unk70_10) {
        case 1:
            chfishshootgame_startDialog(actor);
            break;
        case 4:
            if (meter_isEmpty(0)) {
                chfishshootgame_updateState(actor, 0xC);
            } else {
                actor->unk58 -= delta;
                if (actor->unk58 < 0.0f) {
                    do {
                        index = rand_iBounded(0, mem->unk34);
                    } while (index == mem->unk32);
                    mem->unk32 = index;
                    func_80108B04(actor, 0);
                    actor->unk58 = (1.0f - meter_getValue(0) / 60.0f) * -1.5f + 4.0f;
                }
            }
            break;
        case 5:
            if (actor_isAnimAt(actor, 0.999f)) {
                func_800FC6B0(0x17);
                comusic_fadeTrack(0x53, 0, 0xFA0);
                comusic_stopTrackWhenSilent(0x53);
                chfishshootgame_updateState(actor, 6);
            }
            break;
        case 6:
        case 0xB:
            chfishshootgame_updateProgress(actor, 7, 1.0f);
            break;
        case 9:
            chfishshootgame_updateProgress(actor, 0xD, 1.0f);
            // fallthrough
        case 8:
            _subaddieaudioquick_playAtAnimTimes(actor, actor->position, D_808019C8_chfishshootgame, (u32 *)D_808019B8_chfishshootgame);
            break;
        case 3:
            if (actor_isAnimAt(actor, 0.02f)) {
                chfishshootgame_spawnBubbles(actor);
            }
            if (actor_isAnimAt(actor, 0.8f)) {
                chfishshootgame_playSound(actor, 1.1f);
            }
            if (actor_getAnimTimer(actor) > 0.2f && actor_getAnimTimer(actor) < 0.8f) {
                chfishshootgame_playLoopSound(actor);
            }
            if (actor_isAnimAt(actor, 0.999f)) {
                chfishshootgame_updateState(actor, 0xA);
            }
            break;
        case 0xA:
            chfishshootgame_updateProgress(actor, 0xC, 0.5f);
            break;
        case 7:
            if (actor_getAnimTimer(actor) < 0.8f) {
                chfishshootgame_playLoopSound(actor);
            }
            if (actor_isAnimAt(actor, 0.9f)) {
                chfishshootgame_playSound(actor, 1.0f);
            }
            if (actor_isAnimAt(actor, 0.999f)) {
                chfishshootgame_updateState(actor, mem->unk30 ? 2 : 8);
            }
            break;
    }
    if (actor->unk3C != NULL) {
        other = actorList_getFromMarker(actor->unk3C);
        ml_vec3f_copy(other->position, actor->position);
    }
}

s32 chfishshootgame_actor1BE_eventHandler(Actor *actor, s32 arg1, s32 arg2) {
    Struct_chfishshootgame_mem *mem = actor_getAdditionalMem(actor, 0);
    f32 position[3];

    switch (arg1) {
        case 0x95:
            chfishshootgame_init(actor);
            if (_glcutDll_isSpecialCutsceneActive()) {
                func_80102424(actor, 8);
            }
            break;
        case 0x3D:
            switch (arg2) {
                case 1:
                    chfishshootgame_spawnChild(actor);
                    break;
                case 0:
                    chfishshootgame_spawnFish(actor);
                    break;
            }
            break;
        case 0x2E:
            chfishshootgame_showDialog(actor, ((s16 *)&arg2)[0], ((s16 *)&arg2)[1]);
            break;
        case 0xE:
            if (arg2 == 0) {
                Struct_chfishshootgame_mem *mem = actor_getAdditionalMem(actor, 0);
                ActorMarker *jiggy = collectable_getMarkerForJiggy(0x21, 1);

                if (jiggy != NULL) {
                    ml_vec3f_copy(position, actorList_getFromMarker(jiggy)->position);
                    if (position[1] < mem->unk2C) {
                        mem->unk2C = position[1];
                    }
                    position[1] = mem->unk2C;
                } else {
                    ml_vec3f_copy(position, actor->position);
                }
                _capod_entrypoint_19(position);
            } else {
                chfishshootgame_getTargetPosition(actor, position);
                _capod_entrypoint_19(position);
            }
            return 3;
        case 0xB:
            if (arg2 == 0) {
                _susubgame_setPlayerViews(actor, mem->unkB0, 3, 1, 0);
                _subaddiedialog_show(actor->marker, 0xFF0, 0xE, actor->position, 0x63);
                return 4;
            }
            return 3;
        case 0x52:
            _gcdialogcamera_setScaledView(D_808018B0_chfishshootgame, actor->scale);
            break;
        case 0x57:
            return _susubgame_handleDialogCamera(actor, mem->unkB0, arg2 & 0xFFFF, (u32)(arg2 & 0xFFFF0000) >> 16);
        default:
            return 0;
    }
    return 1;
}

ActorData* chfishshootgame_actor1BF_getActorData()
{
    return &D_80801A00_chfishshootgame;
}

void chfishshootgame_faceTarget(Actor *actor) {
    f32 angles[2];

    chfishshootgame_getTargetPosition(actorList_getFromMarker(actor->unk3C), actor->actorDataf);
    ml_getAnglesBetween(actor->position, actor->actorDataf, angles);
    actor->rotation[1] = angles[1];
    actor->rotation[0] = -angles[0];
}

void chfishshootgame_updateBob(Actor *actor) {
    actor->actorDataf[3] = actor->unk58 * time_getDelta();
    actor_updateMovement(actor, 0x100008);
    if (actor->unk50 < actor->position[1] + 40.0f) {
        actor->position[1] = actor->unk50 - 40.0f;
    }
}

void chfishshootgame_setState(Actor *actor, s32 arg1) {
    s32 disable = FALSE;

    if (arg1 != actor->unk70_10) {
        switch (arg1) {
            case 1:
                func_800BABB8(_fxairbub_spawnBubbles(actor->position, 40.0f, actor->unk50, 4.0f), actor->position, NULL, 1.0f, D_80801A48_chfishshootgame);
                _subaddieaudioquick_playSound(actor, actor->position, D_80801A64_chfishshootgame);
                break;
            case 4:
                func_800BABB8(_fxairbub_spawnBubbles(actor->position, 30.0f, actor->unk50, 4.0f), actor->position, NULL, 1.0f, D_80801A48_chfishshootgame);
                _subaddieaudioquick_playSound(actor, actor->position, D_80801A6C_chfishshootgame);
                disable = TRUE;
                break;
            case 5:
                disable = TRUE;
                _subaddiefade_startFadeOut(actor);
                break;
            case 3:
                if (disable) {
                }
                break;
        }
        func_80102424(actor, arg1);
        if (disable) {
            actor_disableCollision(actor);
        }
    }
}

void chfishshootgame_actor1BF_init(Actor *arg0)
{
  arg0->scale = 0.3f;
  if (arg0->unk58 < 100.0f)
  {
    arg0->unk58 = rand_fBounded(100.0f, 200.0f);
  }
  chfishshootgame_faceTarget(arg0);
  arg0->unk70_10 = 0;
  chfishshootgame_setState(arg0, 1);
}

void chfishshootgame_actor1BF_update(Actor *arg0) {
    switch (arg0->unk70_10) {
        case 1:
            func_80101FDC(arg0, 2);
            break;
        case 2:
            chfishshootgame_faceTarget(arg0);
            chfishshootgame_updateBob(arg0);
            if (flag_getValue(FLAG0_000_STATE_CANARY_MARY_CAGE_TRIGGER_DIALOG)) {
                chfishshootgame_setState(arg0, 5);
            } else if (ml_vec3f_distance(arg0->position, arg0->actorDataf) < 100.0f) {
                chfishshootgame_setState(arg0, 3);
            }
            break;
        case 4:
            if (arg0->rotation[0] != 0.0f) {
                arg0->rotation[0] *= 0.75f;
            }
            if (actor_isAnimAt(arg0, 0.999f)) {
                _subaddiefade_startFadeOut(arg0);
            }
            break;
        case 3:
            if (actor_isAnimAt(arg0, 0.54f)) {
                chfishshootgame_updateState(actorList_getFromMarker(arg0->unk3C), 5);
                _subaddieaudioquick_playSound(arg0, arg0->position, D_80801A74_chfishshootgame);
                actor_disableCollision(arg0);
            }
            if (actor_isAnimAt(arg0, 0.999f)) {
                _subaddiefade_startFadeOut(arg0);
            }
            break;
    }
}

s32 chfishshootgame_actor1BF_eventHandler(Actor *arg0, s32 arg1, s32 arg2) {
    if (arg1 == 0x40) {
        chfishshootgame_setState(arg0, 4);
        return 1;
    }
    return 0;
}

ActorData* chfishshootgame_actor1D0_getActorData()
{
    return &D_80801A7C_chfishshootgame;
}
