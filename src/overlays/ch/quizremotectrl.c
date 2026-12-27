#include "common.h"

typedef struct {
    u8 pad0[0x24];
    f32 distance;
} Struct_chquizremotectrl;

s32 timer_reachedValueInc(f32 *, f32);
void modelRender_drawModelToBuffer(Gfx **, f32 *, f32 *, f32, f32 *, void *);
void *asset_load(s32);
void _suquiz_getRotation(f32 *);
void _suquiz_getPosition(f32 *);
f32 ml_map_f(f32, f32, f32, f32, f32);
void func_800CEA38(s32, s32);
void ml_vec3f_assign_value(f32[3], f32, f32, f32);
void ml_translateAngleDist_3D(f32[3], f32, f32, f32);
void coords_startView(void);
void coords_setClipPlanes(f32, f32);
void coords_setCameraTransform(f32 *, f32 *);
void coords_update(void);
void coords_setProjection(GraphicsBuffers *);
void gfx_clearDepthBuffer(Gfx **);
void gfx_setColorImage(Gfx **);
void func_80101870(Actor *, GraphicsBuffers *);
void coords_endView(void);
void func_80102424(Actor *, s32);
s32 _settings_isWideScreenEnabled(void);
f32 _suquiz_getTimerValue(s32);
void _suquiz_endCutscene(void);
s32 timer_reachedZero_dupe(f32 *);

void chquizremotectrl_setState(Actor *actor, s32 state);
void chquizremotectrl_updateState(Actor *actor);
void chquizremotectrl_startCamera(s32 *arg0);
void chquizremotectrl_setActorState(Actor *actor, s32 state);

void chquizremotectrl_update(Actor *actor);
void func_80105834(Actor *);
void chquizremotectrl_draw(Actor *actor, Gfx **gfx);
void chquizremotectrl_free(s32 arg0);
void chquizremotectrl_init(Actor *actor);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chquizremotectrl_eventHandler(s32 arg0, s32 arg1, s32 arg2);

f32 D_80800650_chquizremotectrl[3] = { 0.0f, 562.5f, -1125.0f };
f32 D_8080065C_chquizremotectrl[3] = { 0.0f, 0.0f, 0.0f };

ActorData D_80800668_chquizremotectrl = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x217,
    /*0x4*/ 0x9A0,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chquizremotectrl_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chquizremotectrl_draw,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x40,
    /*0x26*/ 0x404,
    /*0x28*/ chquizremotectrl_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chquizremotectrl_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2,
    /*0x40*/ chquizremotectrl_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

void chquizremotectrl_setState(Actor *actor, s32 state) {
    switch (state) {
        case 1:
        case 3:
            break;
        case 0:
            actor->unk54 = 0.0f;
            actor->unk50 = 0.5f;
            break;
        case 2:
            actor->unk54 = 1.0f;
            break;
    }
    actor->unk79_4 = state;
}

void chquizremotectrl_updateState(Actor *actor) {
    switch (actor->unk79_4) {
        case 1:
            if (timer_reachedZero_dupe(&actor->unk50)) {
                chquizremotectrl_setState(actor, 2);
            }
            actor->unk54 = ml_map_f(actor->unk50, 0.5f, 0.0f, 0.0f, 1.0f);
            break;
        case 3:
            if (timer_reachedValueInc(&actor->unk50, 0.5f)) {
                chquizremotectrl_setState(actor, 0);
            }
            actor->unk54 = ml_map_f(actor->unk50, 0.0f, 0.5f, 1.0f, 0.0f);
            break;
    }
}

void chquizremotectrl_startCamera(s32 *arg0) {
    s32 sp1C;
    s32 temp_v0;
    s32 temp_v0_2;

    temp_v0 = _suquiz_getCameraNode();
    sp1C = temp_v0;
    temp_v0_2 = cadbmgr_getNodeType(temp_v0);
    if (temp_v0_2 != 2) {
        if ((temp_v0_2 == 5) || (temp_v0_2 == 6) || (temp_v0_2 == 8)) {
            _capod_entrypoint_13(*arg0, 0, sp1C, 0x834);
        }
    } else {
        _capod_entrypoint_21(*arg0, 0, sp1C, 0x814);
    }
    chquizremotectrl_setState(arg0, 0);
}

void chquizremotectrl_setActorState(Actor *actor, s32 state) {
    func_80102424(actor, state);
    switch (actor->unk70_10) {
        case 1:
            if (_settings_isWideScreenEnabled()) {
                actor->actorDataf[3] = -300.0f;
            } else {
                actor->actorDataf[3] = -500.0f;
            }
            soundEffect_play(0x1E);
            actor->actorDataf[7] = 1.0f;
            chquizremotectrl_startCamera((s32 *)actor);
            break;
        case 2:
            comusic_stopTrack(0x1E);
            actor->unk58 = _suquiz_getTimerValue(0);
            chquizremotectrl_setState(actor, 1);
            break;
        case 3:
            soundEffect_play(0x1D);
            actor->actorDataf[7] = 1.0f;
            chquizremotectrl_setState(actor, 3);
            break;
        case 5:
            comusic_stopTrack(0x1D);
            _suquiz_endCutscene();
            break;
    }
}

void chquizremotectrl_update(Actor *actor) {
    _suquiz_update();
    switch (actor->unk70_10) {
        case 1:
            if (timer_reachedZero_dupe(&actor->actorDataf[7])) {
                chquizremotectrl_setActorState(actor, 2);
            }
            break;
        case 2:
            if (timer_reachedZero_dupe(&actor->unk58) || _suquiz_isPlayerSelected()) {
                chquizremotectrl_setActorState(actor, 3);
            }
            break;
        case 3:
            if (timer_reachedZero_dupe(&actor->actorDataf[7])) {
                chquizremotectrl_setActorState(actor, 4);
            }
            break;
        case 4:
            chquizremotectrl_setActorState(actor, 5);
            break;
        case 5:
            break;
    }
    chquizremotectrl_updateState(actor);
}

void chquizremotectrl_free(s32 arg0) 
{
}

void chquizremotectrl_init(Actor *actor) {
    func_800CEA38(0, 1);
    ml_vec3f_assign_value(actor->position, 0.0f, 0.0f, 0.0f);
    actor->rotation[1] = actor->rotation[0] = actor->rotation[2] = 0.0f;
    chquizremotectrl_setActorState(actor, 1);
}

void chquizremotectrl_draw(Actor *actor, Gfx **gfx) {
    f32 scale;
    f32 position[3];
    f32 rotation[3];

    _suquiz_getPosition(position);
    _suquiz_getRotation(rotation);
    ml_translateAngleDist_3D(position, -rotation[0], rotation[1], actor->unk54 * ((Struct_chquizremotectrl *)actor)->distance);
    switch (actor->unk70_10) {
        case 1:
            scale = ml_map_f(actor->actorDataf[7], 1.0f, 0.0f, 1.0f, 0.0f);
            D_8080065C_chquizremotectrl[2] = scale * 360.0f;
            break;
        case 2:
            scale = 0.0f;
            break;
        case 3:
            scale = ml_map_f(actor->actorDataf[7], 1.0f, 0.0f, 0.0f, 1.0f);
            D_8080065C_chquizremotectrl[2] = scale * 360.0f;
            break;
        case 4:
        case 5:
            scale = 1.0f;
            D_8080065C_chquizremotectrl[2] = 0.0f;
            break;
    }
    coords_startView();
    coords_setClipPlanes(50.0f, 2000.0f);
    coords_setCameraTransform(position, rotation);
    coords_update();
    coords_setProjection(gfx);
    gfx_clearDepthBuffer(gfx);
    gfx_setColorImage(gfx);
    if (scale > 0.0f) {
        modelRender_drawModelToBuffer(gfx, D_80800650_chquizremotectrl, D_8080065C_chquizremotectrl, scale, NULL, asset_load(0x9A1));
    }
    func_80101870(actor, gfx);
    coords_endView();
    coords_setProjection(gfx);
}

s32 chquizremotectrl_eventHandler(s32 arg0, s32 arg1, s32 arg2) {
    if (arg1 == 0xB) {
        return 3;
    }
    return 0;
}

ActorData* chquizremotectrl_getActorData()
{
    return &D_80800668_chquizremotectrl;
}
