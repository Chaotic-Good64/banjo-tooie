#include "common.h"
#include "props.h"

typedef struct {
    /* 0x00 */ u8 pad0[0x64];
    /* 0x64 */ u32 pad64_29 : 3;
    /* 0x64 */ u32 controller : 2;
    /* 0x64 */ u32 pad64_0 : 27;
} Struct_chstonedartgunhead;

Actor *actor_spawnChild(s32, Actor **);
Prop *_nodeprop_findByActorIdAndPosition_f32(s32, f32 *);
f32 actor_getAnimTimer(Actor *);
f32 ml_getPitchBetween(f32 *, f32 *);
f32 func_8010CD28(Actor *);
f32 ml_balancedNormalizeAngle_f(f32);
f32 ml_get_dist_horiz_vec3f(f32 *, f32 *);
f32 ml_mapRangeUnsafe_f(f32, f32, f32, f32, f32);
f32 ml_normalizeAngle_f(f32);
f32 ml_vec3f_distance_sq(f32 *, f32 *);
f32 time_getDelta(void);
s16 player_canCachedPlayerReadInput(void);
s32 _gccubesearch_findNearestPositionHorizontal(f32 *, s32, f32 *);
s32 _gspropctrl_entrypoint_12(Prop *);
s32 _gspropctrl_entrypoint_13(Prop *);
s32 _subaddieaudioloop_update(Actor *, f32 *, u32, u32 *);
s32 _subaddieaudioquick_playAtAnimTime(Actor *, f32 *, u32 *, f32);
s32 _subaddiejoy_getButtonFrames(Actor *, s32);
s32 actor_isAnimAt(Actor *, f32);
s32 func_800BABB8(s32, f32 *, f32 *, f32, s32 *);
s32 particleEmitter_spawnFromCommands(f32 *, f32 *, f32, s32, s32 *);
s32 actor_isNearIdealYaw(Actor *, f32);
s32 actor_updateMovement(Actor *, s32);
s32 player_isCachedInCylinder(f32 *, s32, s32, s32);
s32 ml_getViewportYawWithOffset(f32);
s32 timer_reachedZero(f32 *);
void _subaddieaudioloop_setPitch(Actor *, f32);
void _subaddieaudioquick_playSound(Actor *, f32 *, s32 *);
void _subaddieDll_entrypoint_4(Actor *, u32);
void actor_mark_delete(Actor *);
void controller_getStick(s32, f32 *);
void particleEmitter_setMinHeight(s32, s16);
void sfxsource_playAtPosition(s32, f32, s32, f32 *, f32, f32);
void actorMarker_getPosition(ActorMarker *, f32 *);
void actor_setAnimTimer(Actor *, f32);
void func_80101FDC(Actor *, u32);
void func_80102424(Actor *, s32);
void actor_turnToIdealYaw(Actor *, f32);
void func_80108B04(Actor *, u32);
void func_8010C820(Actor *, s32, s32);
void player_getCachedCoords(f32 *);
void ml_translateAngleDist_3D(f32 *, f32, f32, f32);
void ml_vec3f_copy(f32 *, f32 *);
void modelRender_setAppendageVisibility(s32, s32);
void particleEmitter_emitN(s32, s32);

void chstonedartgunhead_setState(Actor *, s32);

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chstonedartgunhead_Anim;

void chstonedartgunhead_actor113_update(Actor *actor);
void func_80105834(Actor *);
void chstonedartgunhead_actor113_draw(Actor *actor, GraphicsBuffers *gfx);
void *func_80108ED0();
void chstonedartgunhead_actor113_init(Actor *actor);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chstonedartgunhead_actor113_eventHandler(Actor *actor, u32 event, s32 arg2);
void chstonedartgunhead_actor123_update(Actor *actor);
void func_80101870(Actor *, GraphicsBuffers *);
void chstonedartgunhead_actor123_init(Actor *actor);
s32 chstonedartgunhead_actor123_eventHandler(Actor *actor, s32 event, s32 arg2);

Struct_chstonedartgunhead_Anim D_80800E20_chstonedartgunhead[11] = {
    { 0.0f, 0, 0 },
    { 0.0f, 0x1A2, 132 },
    { 3.0f, 0x1A2, 146 },
    { 0.0f, 0x1A2, 12 },
    { 1.0f, 0x1A1, 66 },
    { 3.0f, 0x1A2, 2 },
    { 0.0f, 0x1A2, 2 },
    { 0.0f, 0x1A2, 2 },
    { 0.0f, 0x1A2, 2 },
    { 0.0f, 0x1A2, 74 },
    { 0.0f, 0x1A2, 4 },
};

s32 D_80800E78_chstonedartgunhead[2] = { 0x001304AC, 0x00000000 };
u32 D_80800E80_chstonedartgunhead[3] = { 0x001304BA, 0x000D00B3, 0x00B40000 };
u32 D_80800E8C_chstonedartgunhead[4] = { 0x001304BA, 0x00164E20, 0x000D0099, 0x009A0000 };
u32 D_80800E9C_chstonedartgunhead[4] = { 0x001304BA, 0x00163A98, 0x000D0080, 0x00810000 };
u32 D_80800EAC_chstonedartgunhead[4] = { 0x001304AD, 0x001661A8, 0x000100FA, 0x0A8C0000 };

s32 D_80800EBC_chstonedartgunhead[9] = {
    0x0810001D, 0x06680014, 0x002D0320, 0x03E8001B, 0xFC18FCE0, 0x002200B3, 0x00CC00B3, 0x00B3000C,
    0x00640000,
};

s32 D_80800EE0_chstonedartgunhead[12] = {
    0x001D09DD, 0x002B0600, 0x08000022, 0x03000300, 0x06800800, 0x00150000, 0x00260019, 0x00000007,
    0x002D015E, 0x01C20020, 0xAAAAAAFF, 0x00000000,
};

ActorData D_80800F10_chstonedartgunhead = {
    /*0x0*/ 0x15B,
    /*0x2*/ PROP_113_SPUTSPUT,
    /*0x4*/ 0x663,
    /*0x6*/ 1,
    /*0x8*/ D_80800E20_chstonedartgunhead,
    /*0xC*/ chstonedartgunhead_actor113_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chstonedartgunhead_actor113_draw,
    /*0x18*/ 0x9C4,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x4000,
    /*0x26*/ 0x8A2,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chstonedartgunhead_actor113_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2011,
    /*0x40*/ chstonedartgunhead_actor113_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 D_80800F58_chstonedartgunhead[18] = {
    0x00160004, 0x001D09C9, 0x0020DCDC, 0xDCA00022, 0x00330066, 0x009900CC, 0x002B004C, 0x00800015,
    0x0019004C, 0x002CFFCE, 0x003CFFCE, 0x00320064, 0x0032000A, 0xFFF60000, 0xFFF6000A, 0x0000000A,
    0x001BFFEC, 0x001E0000,
};

s32 D_80800FA0_chstonedartgunhead[4] = { 0x00130407, 0x001632C8, 0x000D01B3, 0x01CC0000 };

ActorData D_80800FB0_chstonedartgunhead = {
    /*0x0*/ 0x161,
    /*0x2*/ 0x123,
    /*0x4*/ 0x664,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chstonedartgunhead_actor123_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chstonedartgunhead_actor123_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8040,
    /*0x3E*/ 0,
    /*0x40*/ chstonedartgunhead_actor123_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

void chstonedartgunhead_actor113_init(Actor *actor) {
    Prop *prop;
    f32 position[3];

    _gccubesearch_findNearestPositionHorizontal(position, 0x122, actor->position);
    actor->actorDataf[0] = ml_get_dist_horiz_vec3f(actor->position, position);
    prop = _nodeprop_findByActorIdAndPosition_f32(0x122, position);
    actor->actorDataf[1] = _gspropctrl_entrypoint_12(prop) + 1.0f;
    actor->actorDataf[4] = _gspropctrl_entrypoint_13(prop);
    actor->unk64_24 = TRUE;
    actor->marker->unk28_13 = TRUE;
}

void chstonedartgunhead_spawnDart(Actor *actor) {
    f32 target[3];
    Actor *dart = actor_spawnChild(0x123, &actor);

    dart->rotation[1] = actor->rotation[1];
    dart->actorDataf[3] = actor->actorDataf[4] * 0.125f * 30.0f;
    dart->position[1] += 104.0f * actor->scale;
    player_getCachedCoords(target);
    target[1] += 60.0f;
    dart->rotation[0] = ml_balancedNormalizeAngle_f(ml_getPitchBetween(dart->position, target));
    if (dart->rotation[0] > 10.0f) {
        dart->rotation[0] = 10.0f;
    } else if (dart->rotation[0] < -10.0f) {
        dart->rotation[0] = -10.0f;
    }
    _subaddieaudioquick_playSound(actor, actor->position, D_80800E78_chstonedartgunhead);
}

void chstonedartgunhead_updateYaw(Actor *actor) {
    s32 yaw = actor->rotation[1];

    actor->rotation[1] = ml_normalizeAngle_f(actor->rotation[1] + actor->actorDataf[5] * actor->actorDataf[6]);
    if (yaw != (s32)actor->rotation[1]) {
        actor->actorDataf[7] = 0.2f;
    }
}

void chstonedartgunhead_setState(Actor *actor, s32 arg1) {
    if (actor->unk70_10 == 8) {
        _subaddieDll_entrypoint_4(actor, 0);
    }
    func_80102424(actor, arg1);
    switch (actor->unk70_10) {
        case 4:
            actor->unk58 = 0.75f;
            break;
        case 5:
            actor_setAnimTimer(actor, 0.856f);
            break;
        case 3:
            actor_setAnimTimer(actor, 0.856f);
            break;
        case 6:
            if (ml_getViewportYawWithOffset(actor->rotation[1]) < 180.0f) {
                actor->actorDataf[5] = -1.0f;
            } else {
                actor->actorDataf[5] = 1.0f;
            }
            actor->actorDataf[6] = 20.0f;
            actor->unk58 = 1.1599884033203125f;
            _subaddieDll_entrypoint_4(actor, 1);
            break;
        case 8:
            actor->unk58 = 20.0f;
            break;
    }
}

void chstonedartgunhead_actor113_update(Actor *actor) {
    func_8010C820(actor, 0x154, 100);
    actor->marker->unk28_13 = TRUE;
    switch (actor->unk70_10) {
        case 1:
            if (player_isCachedInCylinder(actor->position, actor->actorDataf[0], 400, -400)) {
                chstonedartgunhead_setState(actor, 2);
            }
            break;
        case 2:
            if (actor_isAnimAt(actor, 0.856f)) {
                chstonedartgunhead_setState(actor, 3);
            }
            break;
        case 3:
            if (!player_isCachedInCylinder(actor->position, actor->actorDataf[0], 400, -400)) {
                chstonedartgunhead_setState(actor, 5);
            } else {
                s32 yaw = actor->rotation[1];
                f32 stick[2];

                if (actor->unk64_29) {
                    controller_getStick(((Struct_chstonedartgunhead *)actor)->controller, stick);
                    actor->unk54 = actor->rotation[1] + stick[0] * 4.0f;
                } else {
                    actor->unk54 = func_8010CD28(actor);
                }
                actor_turnToIdealYaw(actor, 4.0f);
                if (yaw != (s32)actor->rotation[1]) {
                    actor->actorDataf[7] = 0.2f;
                }
                if (actor->unk64_29) {
                    if (_subaddiejoy_getButtonFrames(actor, 1) && actor->unk58 <= 0.0f) {
                        chstonedartgunhead_setState(actor, 4);
                    }
                } else if (actor->unk58 <= 0.0f && actor_isNearIdealYaw(actor, 15.0f) && player_canCachedPlayerReadInput()) {
                    actor->actorDataf[2] += 1.0f;
                    if (actor->actorDataf[2] >= actor->actorDataf[1]) {
                        actor->actorDataf[2] = 0.0f;
                        chstonedartgunhead_setState(actor, 4);
                    }
                }
            }
            break;
        case 4:
            _subaddieaudioquick_playAtAnimTime(actor, actor->position, D_80800E80_chstonedartgunhead, 0.45f);
            _subaddieaudioquick_playAtAnimTime(actor, actor->position, D_80800E8C_chstonedartgunhead, 0.7f);
            _subaddieaudioquick_playAtAnimTime(actor, actor->position, D_80800E9C_chstonedartgunhead, 0.989f);
            if (actor->unk64_29) {
                f32 stick[2];
                s32 yaw = actor->rotation[1];

                if (actor_getAnimTimer(actor) >= 0.2f && actor->unk58 <= 0.0f && _subaddiejoy_getButtonFrames(actor, 1)) {
                    chstonedartgunhead_setState(actor, 4);
                }
                controller_getStick(((Struct_chstonedartgunhead *)actor)->controller, stick);
                actor->unk54 = actor->rotation[1] + stick[0] * 4.0f;
                actor_turnToIdealYaw(actor, 4.0f);
                if (yaw != (s32)actor->rotation[1]) {
                    actor->actorDataf[7] = 0.2f;
                }
            }
            if (actor_isAnimAt(actor, 0.999f)) {
                chstonedartgunhead_setState(actor, 3);
            } else if (actor_isAnimAt(actor, 0.052f)) {
                func_80108B04(actor, 0);
            }
            break;
        case 5:
            if (actor_isAnimAt(actor, 0.999f)) {
                chstonedartgunhead_setState(actor, 1);
            }
            break;
        case 6:
            actor->marker->unk28_13 = FALSE;
            chstonedartgunhead_updateYaw(actor);
            actor->actorDataf[6] += 67.0f / 9.0f;
            if (actor->actorDataf[6] > 87.0f) {
                actor->actorDataf[6] = 87.0f;
                chstonedartgunhead_setState(actor, 7);
            }
            break;
        case 7:
            actor->marker->unk28_13 = FALSE;
            chstonedartgunhead_updateYaw(actor);
            if (actor->unk58 <= 0.0f) {
                actor->actorDataf[6] -= 1.74f;
                if (actor->actorDataf[6] < 0.0f) {
                    chstonedartgunhead_setState(actor, 8);
                }
            }
            break;
        case 8:
            actor->marker->unk28_13 = FALSE;
            if (actor->unk58 <= 0.0f) {
                chstonedartgunhead_setState(actor, 1);
            }
            break;
    }
    if (actor->actorDataf[7] > 0) {
        f32 pitch = ml_mapRangeUnsafe_f(actor->actorDataf[6], 0, 87.0f, 0.7f, 1.0f);

        _subaddieaudioloop_update(actor, actor->position, 1, D_80800EAC_chstonedartgunhead);
        _subaddieaudioloop_setPitch(actor, pitch);
        actor->actorDataf[7] -= time_getDelta();
    }
    timer_reachedZero(&actor->unk58);
}

void chstonedartgunhead_spawnBreakEffects(Actor *actor, ActorMarker *marker) {
    f32 position[3];
    f32 rotation[3];
    f32 scale = actor->scale;
    s32 i;
    s32 emitter;

    actorMarker_getPosition(marker, rotation);
    ml_vec3f_copy(position, actor->position);
    position[1] += 70.0f * scale;
    for (i = 0; i < 4; i++) {
        emitter = func_800BABB8(0, position, rotation, scale, D_80800EBC_chstonedartgunhead);
        particleEmitter_setMinHeight(emitter, actor->position[1] - 5.0f);
        particleEmitter_emitN(emitter, 8);
        particleEmitter_spawnFromCommands(position, rotation, scale, 1, D_80800EE0_chstonedartgunhead);
        position[1] += 115.0f;
        scale -= 0.19f;
    }
    sfxsource_playAtPosition(0x413, 0.7f, 32000, actor->position, 1250.0f, 2500.0f);
    actor_mark_delete(actor);
}

s32 chstonedartgunhead_actor113_eventHandler(Actor *actor, u32 event, s32 arg2) {
    switch (event) {
        case 0x3D:
            chstonedartgunhead_spawnDart(actor);
            return 1;
        case 0x3F: {
            s32 state = actor->unk70_10;

            if ((state < 6 || state >= 10) && actor->marker->unk18_17 == 1 && state != 6 && state != 7) {
                chstonedartgunhead_setState(actor, 6);
            }
            break;
        }
        case 0x40:
            chstonedartgunhead_spawnBreakEffects(actor, *(ActorMarker **)&arg2);
            return 1;
        default:
            return 0;
    }
    return 1;
}

void chstonedartgunhead_actor113_draw(Actor *actor, GraphicsBuffers *gfx) {
    modelRender_setAppendageVisibility(2, 1);
    modelRender_setAppendageVisibility(3, 0);
    modelRender_setAppendageVisibility(4, actor->marker->unk28_13 ? 1 : 2);
    func_80101870(actor, gfx);
}

ActorData* chstonedartgunhead_actor113_getActorData()
{
    return &D_80800F10_chstonedartgunhead;
}

void chstonedartgunhead_actor123_init(Actor *actor) {
    ml_vec3f_copy(actor->actorDataf, actor->position);
    actor->unk58 = 4.0f;
}

void chstonedartgunhead_actor123_update(Actor *actor) {
    switch (actor->unk70_10) {
        case 1:
            ml_translateAngleDist_3D(actor->position, actor->rotation[0], actor->rotation[1], actor->actorDataf[3] * time_getDelta());
            if (ml_vec3f_distance_sq(actor->actorDataf, actor->position) > 22500.0f) {
                func_80101FDC(actor, 10);
            }
            break;
        case 10:
            if (timer_reachedZero(&actor->unk58) || actor_updateMovement(actor, 0x100006)) {
                func_80102424(actor, 9);
            }
            break;
        case 9:
            particleEmitter_spawnFromCommands(actor->position, NULL, actor->scale, 2, D_80800F58_chstonedartgunhead);
            _subaddieaudioquick_playSound(actor, actor->position, D_80800FA0_chstonedartgunhead);
            actor_mark_delete(actor);
            break;
    }
}

s32 chstonedartgunhead_actor123_eventHandler(Actor *actor, s32 event, s32 arg2) {
    if (event == 0x40) {
        if ((*(ActorMarker **)&arg2)->unk24_22 == 0) {
            func_80102424(actor, 9);
        }
    } else {
        return 0;
    }
    return 1;
}

ActorData* chstonedartgunhead_actor123_getActorData()
{
    return &D_80800FB0_chstonedartgunhead;
}
