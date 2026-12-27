#include "common.h"
#include "gameflags.h"
#include "gc/dialogcamera.h"
#include "gl/cutDll.h"
#include "gl/id.h"
#include "su/baddieaudioloop.h"
#include "su/baddiedialog.h"
#include "su/baddiefind.h"
#include "core2/1E691A0.h"
#include "core2/1E97EF0.h"
#include "core2/1E9A960.h"
#include "core2/1EA1DA0.h"
#include "core2/1EA78C0.h"
#include "core2/1EB2840.h"
#include "core2/1EB3750.h"
#include "core2/1EB5980.h"
#include "core2/1EC8070.h"
#include "core2/1EC9740.h"
#include "core2/1ECA640.h"
#include "core2/1ED4E30.h"
#include "core2/1ED8C80.h"
#include "core2/1EDAEA0.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDFED0.h"

typedef struct {
    s32 light;
} Struct_chlagoonufoint;

typedef struct {
    s16 unk0;
    s16 unk2;
} Struct_chlagoonufoint_arg2;

void modelRender_setEnvColorAndAlpha(s32, s32, s32, s32);
s32 _subaddieskeleton_getReferenceOrActorPosition(ActorMarker *, s32, f32[3]);
void modelRender_clearAppendageVisibility(void);
void modelRender_setAppendageVisibility(s32, s32);
void _susubgame_init(Actor *, void *, s32);
s32 _susubgame_getState(Actor *, void *);
s32 _susubgame_handleDialogCamera(Actor *, void *, s32, u32);
void _susubgame_stopCameras(Actor *, void *);
void _susubgame_setPlayerViews(Actor *, void *, s32, s32, s32);
void _susubgame_switchPlayerToUcam(Actor *, void *, s32, s32, s32);
void _susubgame_disableMeter(s32);
void _chlagoonufoint_shadeVertices(s32, Vtx *, Vtx *, s32, ActorMarker *);
void _chlagoonufoint_scrollVertices(s32, Vtx *, Vtx *, s32, ActorMarker *);
void chlagoonufoint_setState(Actor *actor, s32 state);
void chlagoonufoint_updateProgress(ActorMarker *marker, s32 arg1);
void chlagoonufoint_startDialog(Actor *actor);
ActorMarker *chlagoonufoint_getLinkedMarker(void);
void chlagoonufoint_updateSoundPosition(Actor *actor, f32 *position);
void chlagoonufoint_playSound(Actor *actor, s32 arg1);
void chlagoonufoint_updateActorState(Actor *actor, s32 arg1);
void chlagoonufoint_advanceProgress(Actor *actor);

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chlagoonufoint_Anim;

void chlagoonufoint_actor1C5_update(Actor *actor);
void chlagoonufoint_actor1C5_free(Actor *actor);
void chlagoonufoint_actor1C5_init(Actor *actor);
s32 chlagoonufoint_actor1C5_eventHandler(Actor *actor, s32 arg1, s32 arg2);
void func_808008C8_chlagoonufoint(Actor *actor);
void chlagoonufoint_drawActor(Actor *actor, GraphicsBuffers *gfx);
void chlagoonufoint_initLinkedActor(Actor *actor);
s32 chlagoonufoint_setEventState(Actor *actor, ActorEventId event, Struct_chlagoonufoint_arg2 arg2);
void chlagoonufoint_actor1C4_update(Actor *actor);
void chlagoonufoint_actor1C4_init(Actor *actor);
s32 chlagoonufoint_actor1C4_eventHandler(Actor *actor, ActorEventId event, Struct_chlagoonufoint_arg2 arg2);

s16 D_80801940_chlagoonufoint[4] = { 1, 1, 1, 1 };

ActorData D_80801948_chlagoonufoint = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x1C5,
    /*0x4*/ 0,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chlagoonufoint_actor1C5_update,
    /*0x10*/ func_80102EC0,
    /*0x14*/ func_8010A730,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0,
    /*0x28*/ chlagoonufoint_actor1C5_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0x18,
    /*0x32*/ 0,
    /*0x34*/ chlagoonufoint_actor1C5_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x402,
    /*0x40*/ chlagoonufoint_actor1C5_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s16 D_80801990_chlagoonufoint[8] = { 0x0013, 0x04A9, 0x001E, 0x000A, 0x0100, 0x0002, 0x0000, 0x0000 };

Struct_chlagoonufoint_Anim D_808019A0_chlagoonufoint[4] = {
    { 0.0f, 0, 0 },
    { 10.05f, 0x17C, 9 },
    { 10.05f, 0x17C, 9 },
    { 2.83f, 0x17B, 265 },
};

ActorData D_808019C0_chlagoonufoint = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x1C3,
    /*0x4*/ 0x6CD,
    /*0x6*/ 1,
    /*0x8*/ D_808019A0_chlagoonufoint,
    /*0xC*/ func_808008C8_chlagoonufoint,
    /*0x10*/ func_80102EC0,
    /*0x14*/ chlagoonufoint_drawActor,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 1.5f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x100,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chlagoonufoint_initLinkedActor,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8400,
    /*0x3E*/ 0x402,
    /*0x40*/ chlagoonufoint_setEventState,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

Struct_chlagoonufoint_Anim D_80801A08_chlagoonufoint[4] = {
    { 0.0f, 0, 0 },
    { 5.08f, 0x17A, 9 },
    { 5.08f, 0x17A, 9 },
    { 2.37f, 0x171, 265 },
};

ActorData D_80801A28_chlagoonufoint = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x1C6,
    /*0x4*/ 0x6CD,
    /*0x6*/ 1,
    /*0x8*/ D_80801A08_chlagoonufoint,
    /*0xC*/ func_808008C8_chlagoonufoint,
    /*0x10*/ func_80102EC0,
    /*0x14*/ chlagoonufoint_drawActor,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 1.5f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x100,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chlagoonufoint_initLinkedActor,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8400,
    /*0x3E*/ 0x402,
    /*0x40*/ chlagoonufoint_setEventState,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

Struct_chlagoonufoint_Anim D_80801A70_chlagoonufoint[4] = {
    { 0.0f, 0, 0 },
    { 7.5f, 0x179, 9 },
    { 7.5f, 0x179, 9 },
    { 7.5f, 0x173, 265 },
};

ActorData D_80801A90_chlagoonufoint = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x1C7,
    /*0x4*/ 0x6CD,
    /*0x6*/ 1,
    /*0x8*/ D_80801A70_chlagoonufoint,
    /*0xC*/ func_808008C8_chlagoonufoint,
    /*0x10*/ func_80102EC0,
    /*0x14*/ chlagoonufoint_drawActor,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 1.5f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x1140,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0x4,
    /*0x32*/ 0,
    /*0x34*/ chlagoonufoint_initLinkedActor,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8400,
    /*0x3E*/ 0x402,
    /*0x40*/ chlagoonufoint_setEventState,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

subaddiedialog_UnkStruct0 D_80801AD8_chlagoonufoint = { 0x9ED, 300, 0xFF1, 0xFF2, 1, 0x106A, 0, 98, 0, 8, 6, 40, 2 };
subaddiedialog_UnkStruct0 D_80801AF4_chlagoonufoint = { 0, 300, 0, 0x1069, 0xFFFFFFFF, 0, 0, 98, 0, 8, 6, 40, 2 };
s16 D_80801B10_chlagoonufoint[6] = { 0x0206, 0x0013, 0x050C, 0x000A, 0x014C, 0x0000 };
f32 D_80801B1C_chlagoonufoint[4] = { 0.09f, 0.43f, 0.56f, -1.0f };
f32 D_80801B2C_chlagoonufoint[3] = { 0.4f, 0.6f, -1.0f };
f32 D_80801B38_chlagoonufoint[3] = { 0.08f, 0.45f, -1.0f };
u32 D_80801B44_chlagoonufoint[3] = { 0, 255, 0 };
f32 D_80801B50_chlagoonufoint[2] = { 300.0f, 400.0f };
f32 D_80801B58_chlagoonufoint[4] = { 270.0f, 150.0f, 180.0f, 180.0f };

ActorData D_80801B68_chlagoonufoint = {
    /*0x0*/ 0x1CB,
    /*0x2*/ 0x1C4,
    /*0x4*/ 0x6FB,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chlagoonufoint_actor1C4_update,
    /*0x10*/ func_80102EC0,
    /*0x14*/ func_8010A730,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0x4,
    /*0x32*/ 0,
    /*0x34*/ chlagoonufoint_actor1C4_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x400,
    /*0x40*/ chlagoonufoint_actor1C4_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 D_80801BB0_chlagoonufoint[3] = { 100, 100, 100 };
s32 D_80801BBC_chlagoonufoint[3] = { 255, 255, 255 };

ActorData* chlagoonufoint_actor1C5_getActorData()
{
    return &D_80801948_chlagoonufoint;
}

void chlagoonufoint_setState(Actor *actor, s32 state) {
    switch (state) {
        case 1:
            flag_setValueFalse(FLAG0_000_STATE_CANARY_MARY_CAGE_TRIGGER_DIALOG);
            break;
        case 2:
            func_800CE8D8(0, 20.0f, 0x14);
            func_800CE88C(0, 1);
            break;
        case 4:
            func_800CE88C(0, 0);
            comusic_restartTrack(0x10, 28000);
            _susubgame_switchPlayerToUcam(actor, actor_getAdditionalMem(actor, 0), 8, 0x30, 0);
            _subaddiedialog_show(actor->marker, 0xFF5, 8, actor->position, 0x62);
            flag_setValueTrue(FLAG3_9F0_UNK);
            break;
        case 3:
            actor->unk79_4 = 0;
            comusic_restartTrack(0x17, 28000);
            flag_setValueTrue(FLAG0_000_STATE_CANARY_MARY_CAGE_TRIGGER_DIALOG);
            actor->actorDataf[4] = 0.0f;
            actor->actorDataf[5] = -0.33333334f;
            if (!flag_getValue(FLAG3_9EF_UNK)) {
                _susubgame_switchPlayerToUcam(actor, actor_getAdditionalMem(actor, 0), 4, 0x30, 0);
                _subaddiedialog_show(actor->marker, 0xFF4, 8, actor->position, 0x62);
            }
            actor->unk58 = 3.0f;
            break;
    }
    actor->unk70_10 = state;
}

void chlagoonufoint_actor1C5_init(Actor *actor) {
    actor->actorDataf[3] = 0.0f;
    ml_vec3f_clear(&actor->actorDataf[4]);
    if (flag_getValue(FLAG3_9F0_UNK) || _glcutDll_isSpecialCutsceneActive()) {
        actor->unk79_4 = 4;
        actor->actorDataf[3] = 1.0f;
    } else {
        chlagoonufoint_setState(actor, 1);
    }
    _susubgame_init(actor, actor_getAdditionalMem(actor, 0), 0);
    _susubgame_disableMeter(0);
}

void chlagoonufoint_actor1C5_free(Actor *actor) {
    if (_susubgame_getState(actor, actor_getAdditionalMem(actor, 0)) != 0) {
        _susubgame_stopCameras(actor, actor_getAdditionalMem(actor, 0));
    }
    _susubgame_disableMeter(0);
}

void chlagoonufoint_actor1C5_update(Actor *actor) {
    f32 dt = time_getDelta();

    if (actor->actorDataf[5] != 0.0f) {
        actor->actorDataf[3] += actor->actorDataf[5] * dt;
        if ((actor->actorDataf[5] > 0.0f && actor->actorDataf[4] < actor->actorDataf[3])
            || (actor->actorDataf[5] < 0.0f && actor->actorDataf[3] < actor->actorDataf[4])) {
            actor->actorDataf[3] = actor->actorDataf[4];
            actor->actorDataf[5] = 0.0f;
        }
    }
    if (actor->actorDataf[3] != 0) {
        sfxsource_setSoundListVolume(ml_map_f(actor->actorDataf[4], 0.0f, 1.0f, 12000.0f, 20000.0f));
        _subaddieaudioloop_update(actor, actor->position, 1, D_80801990_chlagoonufoint);
        if (actor->actorDataf[6] <= 0) {
            gcsfx_playWithPitch(0x67A, ml_map_f(actor->actorDataf[4], 0.0f, 1.0f, 0.4f, 1.0f), 18000);
            actor->actorDataf[6] = ml_map_f(actor->actorDataf[4], 0.0f, 1.0f, 0.95f, 0.25f);
        } else {
            actor->actorDataf[6] -= dt;
        }
    }
    switch (actor->unk70_10) {
        case 2:
            if (actor->unk79_4 == 4) {
                chlagoonufoint_setState(actor, 4);
            } else if (meter_isEmpty(0)) {
                chlagoonufoint_setState(actor, 3);
            }
            break;
        case 3:
            actor->unk58 -= time_getDelta();
            if (actor->unk58 < 0.0f) {
                chlagoonufoint_setState(actor, 1);
            }
            break;
    }
    _glid_applyRangeCallbacks(mapModel_getSectionId(0), 0x11, _chlagoonufoint_shadeVertices, actor->marker);
}

void chlagoonufoint_updateProgress(ActorMarker *marker, s32 arg1) {
    Actor *a = actorList_getFromMarker(marker);

    a->unk79_4++;
    a->actorDataf[4] = (f32)a->unk79_4 / 4;
    a->actorDataf[5] = 0.33333334f;
    if (a->unk79_4 == 1) {
        if (!flag_getValue(FLAG3_9EE_UNK)) {
            _susubgame_switchPlayerToUcam(a, actor_getAdditionalMem(a, 0), 0, 0x38, arg1);
            _subaddiedialog_show(a->marker, 0xFF3, 0, a->position, 0x62);
        } else {
            chlagoonufoint_setState(a, 2);
        }
    }
}

s32 chlagoonufoint_actor1C5_eventHandler(Actor *actor, s32 arg1, s32 arg2) {
    Actor **unused = &actor;

    switch (arg1) {
        case 0xB:
            if (arg2 != 0) {
                if (arg2 == 4) {
                    flag_setValue(FLAG3_9EF_UNK, 1);
                }
                _susubgame_setPlayerViews(actor, actor_getAdditionalMem(actor, 0), 5, 1, 0);
                return 4;
            }
            return 3;
        case 0x2E:
            switch (((Struct_chlagoonufoint_arg2 *)&arg2)->unk0) {
                case 0xFF4:
                case 0xFF5:
                    _susubgame_stopCameras(actor, actor_getAdditionalMem(actor, 0));
                    break;
                case 0xFF3:
                    flag_setValue(FLAG3_9EE_UNK, 1);
                    chlagoonufoint_setState(actor, 2);
                    _susubgame_stopCameras(actor, actor_getAdditionalMem(actor, 0));
                    break;
            }
            break;
        case 0x57:
            return _susubgame_handleDialogCamera(actor, actor_getAdditionalMem(actor, 0), arg2 & 0xFFFF, (arg2 & 0xFFFF0000) >> 0x10);
        default:
            return 0;
    }
    return 1;
}

ActorData* chlagoonufoint_actor1C3_getActorData()
{
    return &D_808019C0_chlagoonufoint;
}
ActorData* chlagoonufoint_actor1C6_getActorData()
{
    return &D_80801A28_chlagoonufoint;
}
ActorData* chlagoonufoint_actor1C7_getActorData()
{
    return &D_80801A90_chlagoonufoint;
}

void chlagoonufoint_startDialog(Actor *actor) {
    subaddiedialog_UnkStruct0 *var_a2;

    if (flag_getValue(FLAG3_9F0_UNK) != 0) {
        var_a2 = &D_80801AF4_chlagoonufoint;
    } else {
        var_a2 = &D_80801AD8_chlagoonufoint;
    }
    _subaddiedialog_tryStartConfiguredDialog(actor, (s32)actor->position, (s32 *)var_a2);
}

ActorMarker *chlagoonufoint_getLinkedMarker(void) {
    return _subaddiefind_findActorByPropId(0x1C5, 0)->marker;
}

void chlagoonufoint_initLinkedActor(Actor *actor) {
    actor->unk3C = chlagoonufoint_getLinkedMarker();
    if (_glcutDll_isSpecialCutsceneActive() != 0) {
        func_80102424(actor, 3);
    }
    if (actor->unk6C_9 == 0x1C7) {
        actor_setAnimTimer(actor, rand_f());
    }
}

void chlagoonufoint_updateSoundPosition(Actor *actor, f32 *position) {
    if (actor->unk5F == 0) {
        actor->unk5F = sfxsource_playSoundList(0, position, D_80801B10_chlagoonufoint);
    }
    sfxsource_playSoundList(actor->unk5F, position, NULL);
}

void chlagoonufoint_playSound(Actor *actor, s32 arg1) {
    sfxsource_playAtPosition(arg1, 1.0f, 0x55F0, actor->position, 500.0f, 1000.0f);
}

void func_808008C8_chlagoonufoint(Actor *actor) {
    f32 timer;
    Struct_chlagoonufoint *mem;
    f32 sp44[3];
    f32 sp38[3];
    f32 sp2C[3];

    activePlayer_pushOutOfCylinder(actor->position, 240.0f, 0.0f, 100.0f);
    switch (actor->unk70_10) {
        case 1:
            chlagoonufoint_startDialog(actor);
        case 2:
            switch (actor->unk6C_9) {
                case 0x1C6:
                    if (actor_findReachedAnimTime(actor, D_80801B1C_chlagoonufoint)) {
                        chlagoonufoint_playSound(actor, 0x5C1);
                    }
                    break;
                case 0x1C7:
                    if (actor_findReachedAnimTime(actor, D_80801B2C_chlagoonufoint)) {
                        chlagoonufoint_playSound(actor, 0x5BF);
                    }
                    break;
                default:
                    if (actor_findReachedAnimTime(actor, D_80801B38_chlagoonufoint)) {
                        chlagoonufoint_playSound(actor, 0x5C0);
                    }
                    break;
            }
            if (flag_getValue(FLAG3_9F0_UNK)) {
                func_80102424(actor, 3);
                if (actor->unk6C_9 == 0x1C7) {
                    actor_setAnimTimer(actor, rand_f());
                }
            }
            break;
        case 3:
            if (actor->unk6C_9 == 0x1C7) {
                timer = actor_getAnimTimer(actor);
                actor->unk79_4 = 0;
                actor->unk6C_0 = 0;
                // The lights flash in time with the animation, each window 0.02 wider on both sides.
                if (timer > 0.07f - 0.02f && timer < 0.1f + 0.02f) {
                    actor->unk79_4 = 1;
                } else if (timer > 0.25f - 0.02f && timer < 0.28f + 0.02f) {
                    actor->unk6C_0 = 1;
                } else if ((timer > 0.41f - 0.02f && timer < 0.43f + 0.02f)
                    || (timer > 0.5f - 0.02f && timer < 0.52f + 0.02f)
                    || (timer > 0.6f - 0.02f && timer < 0.62f + 0.02f)) {
                    actor->unk79_4 = actor->unk6C_0 = 1;
                }
                mem = actor_getAdditionalMem(actor, 0);
                if (mem->light == 0) {
                    mem->light = light_createNew();
                    light_setColors(mem->light, D_80801B44_chlagoonufoint);
                    light_setRange(mem->light, D_80801B50_chlagoonufoint);
                    light_setFlags(mem->light, 1);
                }
                _subaddieskeleton_getReferenceOrActorPosition(actor->marker, 4, sp38);
                _subaddieskeleton_getReferenceOrActorPosition(actor->marker, 5, sp44);
                if (actor->unk79_4 && actor->unk6C_0) {
                    ml_vec3f_interpolate(sp2C, sp44, sp38, 0.5f);
                } else if (actor->unk79_4) {
                    ml_vec3f_copy(sp2C, sp44);
                } else {
                    ml_vec3f_copy(sp2C, sp38);
                }
                light_setPosition(mem->light, sp2C);
                light_setEnabled(mem->light, (actor->unk79_4 || actor->unk6C_0) ? 1 : 0);
                if (actor->unk79_4 || actor->unk6C_0) {
                    chlagoonufoint_updateSoundPosition(actor, sp2C);
                }
            }
            chlagoonufoint_startDialog(actor);
            break;
    }
}

void chlagoonufoint_drawActor(Actor *actor, GraphicsBuffers *gfx) {
    s32 shade;
    Actor *other;

    modelRender_clearAppendageVisibility();
    switch (actor->unk6C_9) {
        case 0x1C6:
            modelRender_setAppendageVisibility(3, 1);
            modelRender_setAppendageVisibility(4, 1);
            break;
        case 0x1C7:
            modelRender_setAppendageVisibility(6, 1);
            modelRender_setAppendageVisibility(7, 1);
            modelRender_setAppendageVisibility(8, actor->unk79_4);
            modelRender_setAppendageVisibility(9, actor->unk6C_0);
            break;
        default:
            modelRender_setAppendageVisibility(5, 1);
            break;
    }
    if (actor->unk3C != NULL) {
        other = actorList_getFromMarker(actor->unk3C);
        shade = ((other->actorDataf[3] * 0.8f) + 0.2f) * 255.0f;
        modelRender_setEnvColorAndAlpha(shade, shade, shade, 0xFF);
    }
    func_80101870(actor, gfx);
}

s32 chlagoonufoint_setEventState(Actor *actor, ActorEventId event, Struct_chlagoonufoint_arg2 arg2) {
    switch (event) {
        case 0x2E:
            func_80102424(actor, 1);
            break;
        case 0x52:
            _gcdialogcamera_setScaledView(D_80801B58_chlagoonufoint, actor->scale);
            break;
        default:
            return 0;
    }
    return 1;
}

ActorData* chlagoonufoint_actor1C4_getActorData()
{
    return &D_80801B68_chlagoonufoint;
}
void chlagoonufoint_updateActorState(Actor *actor, s32 arg1) {
    switch (arg1) {
        case 2:
            actor->unk6C_0 = 3;
            break;
        case 3:
            chlagoonufoint_updateProgress(actor->unk3C, (s32)actor->marker);
            actor->actorDataf[5] = 0.33333334f;
            break;
        case 4:
            actor->actorDataf[3] = 1.0f;
            break;
        case 5:
            actor->actorDataf[5] = -0.33333334f;
            actor->unk79_4 = 0;
            break;
    }
    actor->unk70_10 = arg1;
}

void chlagoonufoint_actor1C4_init(Actor *actor) {
    Struct_chlagoonufoint *mem = actor_getAdditionalMem(actor, 0);

    actor->unk3C = chlagoonufoint_getLinkedMarker();
    actor->actorDataf[3] = 0.0f;
    ml_vec3f_clear(&actor->actorDataf[0]);
    mem->light = light_createNew();
    light_setPosition(mem->light, actor->position);
    if (flag_getValue(FLAG3_9F0_UNK) || _glcutDll_isSpecialCutsceneActive()) {
        chlagoonufoint_updateActorState(actor, 4);
    }
}

void chlagoonufoint_actor1C4_update(Actor *actor) {
    f32 dt = time_getDelta();
    f32 step;
    s32 i;
    Struct_chlagoonufoint *mem;
    f32 range[2];
    s32 color[3];
    s32 id;
    s32 firstTexture;

    step = actor->actorDataf[3] * dt;
    actor->actorDataf[0] += 640.0f * step;
    actor->actorDataf[1] += 3200.0f * step;
    actor->actorDataf[2] += 2560.0f * step;
    for (i = 0; i < 3; i++) {
        if (actor->actorDataf[i] > 16384.0f) {
            actor->actorDataf[i] -= 16384.0f;
        }
    }
    mem = actor_getAdditionalMem(actor, 0);
    range[0] = actor->actorDataf[3] * 350.0f + 150.0f;
    range[1] = actor->actorDataf[3] * 350.0f + 250.0f;
    ml_lerpColor(color, D_80801BB0_chlagoonufoint, D_80801BBC_chlagoonufoint, actor->actorDataf[3]);
    light_setRange(mem->light, range);
    light_setColors(mem->light, (u32 *)color);
    switch (actor->unk70_10) {
        case 2:
            if (--actor->unk6C_0 == 0) {
                chlagoonufoint_updateActorState(actor, 1);
            }
            break;
        case 3:
            actor->actorDataf[3] += dt * actor->actorDataf[5];
            if (actor->actorDataf[3] > 1.0f) {
                chlagoonufoint_updateActorState(actor, 4);
            }
            break;
        case 4:
            if (flag_getValue(FLAG0_000_STATE_CANARY_MARY_CAGE_TRIGGER_DIALOG)) {
                chlagoonufoint_updateActorState(actor, 5);
            }
            break;
        case 5:
            actor->actorDataf[3] += dt * actor->actorDataf[5];
            if (actor->actorDataf[3] < 0.0f) {
                chlagoonufoint_updateActorState(actor, 1);
            }
            break;
    }
    id = mapModel_getSectionId(0);
    firstTexture = actor->unk74_7 * 4 - 4;
    _glid_applyRangeCallbacks(id, firstTexture + 1, _chlagoonufoint_shadeVertices, actor->marker);
    _glid_applyRangeCallbacks(id, firstTexture + 2, _chlagoonufoint_scrollVertices, actor->marker);
    _glid_applyRangeCallbacks(id, firstTexture + 3, _chlagoonufoint_scrollVertices, actor->marker);
    _glid_applyRangeCallbacks(id, firstTexture + 4, _chlagoonufoint_scrollVertices, actor->marker);
}

void chlagoonufoint_advanceProgress(Actor *actor) {
    if (actor->unk70_10 == 1 && !flag_getValue(FLAG0_000_STATE_CANARY_MARY_CAGE_TRIGGER_DIALOG)) {
        actor->unk79_4++;
        comusic_restartTrack(0xE, 28000);
        if (actor->unk79_4 == D_80801940_chlagoonufoint[actor->unk74_7 - 1]) {
            chlagoonufoint_updateActorState(actor, 3);
        } else {
            chlagoonufoint_updateActorState(actor, 2);
        }
    }
}

s32 chlagoonufoint_actor1C4_eventHandler(Actor *actor, ActorEventId event, Struct_chlagoonufoint_arg2 arg2) {
    switch (event) {
        case 0x40:
            chlagoonufoint_advanceProgress(actor);
            break;
        default:
            return 0;
    }
    return 1;
}

// Darkens or brightens the vertex colours of a model part with the actor's light level.
void chlagoonufoint_shadeVertices(s32 arg0, Vtx *src, Vtx *dst, s32 count, ActorMarker *marker) {
    f32 level = actorList_getFromMarker(marker)->actorDataf[3] * 0.8f + 0.2f;
    Vtx *end;

    for (end = src + count; src < end; src++, dst++) {
        dst->v.cn[0] = src->v.cn[0] * level;
        dst->v.cn[1] = src->v.cn[1] * level;
        dst->v.cn[2] = src->v.cn[2] * level;
    }
}

// Like entrypoint 5, but also scrolls the texture of the part.
void chlagoonufoint_scrollVertices(s32 arg0, Vtx *src, Vtx *dst, s32 count, ActorMarker *marker) {
    Actor *actor = actorList_getFromMarker(marker);
    f32 level = actor->actorDataf[3] * 0.8f + 0.2f;
    s16 scroll = actor->actorDataf[(arg0 - 1) % 4 - 1];
    Vtx *end;

    for (end = src + count; src < end; src++, dst++) {
        dst->v.cn[0] = src->v.cn[0] * level;
        dst->v.cn[1] = src->v.cn[1] * level;
        dst->v.cn[2] = src->v.cn[2] * level;
        dst->v.tc[1] = src->v.tc[1] + scroll;
    }
}
