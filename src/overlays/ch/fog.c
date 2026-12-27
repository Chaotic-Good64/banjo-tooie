#include "common.h"
#include "gameflags.h"

f32 rand_f(void);
void coords_getPitchYawRoll(f32 *, f32 *, f32 *);
s32 character_isInFirstPersonView(u32);
void ml_getdiff_vec3f(f32 *, f32 *, f32 *);
void ml_vec3f_copy(f32 *, f32 *);
s32 timer_reachedZero_dupe(f32 *);
f32 ml_map_f(f32, f32, f32, f32, f32);
void _subaddiefade_setAlpha(Actor *, s32);
void camera_getCoords(f32[3]);
void ml_vec3f_clear(f32[3]);
s32 map_getCurrent(void);
u32 character_getActiveIndex(void);
s32 func_800F6438(u32);
void meter_startAirDrain(s32);
void func_80101FDC(Actor *, u32);
void _subaddiefade_startFadeIn(Actor *);
void func_80101870(Actor* arg0, GraphicsBuffers* arg1);
void modelRender_setAppendageVisibility(s32, s32);
void event_setPointerArg(void*);
s32 event_sendToActorByMarker(ActorMarker*, s32, s32);
void ml_vec3f_assign_value(f32[3], f32, f32, f32);
void coords_update();
void coords_setProjection(GraphicsBuffers*);
void modelRender_setEnvAlpha(s32 a0);
void* modelRender_drawModel(f32 position[3], f32 arg1[3], f32 scale, f32 arg3[3], s32 arg4);
s32 actor_setSecondaryModel(ActorMarker*);
s32 _subaddiefade_getAlpha(Actor *);
Actor *_subaddiefind_findActorByPropId(s32, s32);
void func_800DF830(s32);
void _subaddiefade_startFadeOut(Actor*);

void chfog_update(Actor *actor);
void func_80105834(Actor *);
void chfog_draw(Actor *actor, Gfx **gfx);
void chfog_free(s32 arg0);
void chfog_init(Actor *actor);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chfog_eventHandler(Actor *actor, s32 arg1, s32 arg2);

ActorData D_80800A90_chfog = {
    /*0x0*/ 0x25C,
    /*0x2*/ 0x178,
    /*0x4*/ 0x68C,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chfog_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chfog_draw,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x2,
    /*0x26*/ 0x1404,
    /*0x28*/ chfog_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chfog_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x402,
    /*0x40*/ chfog_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

void chfog_free(s32 arg0) {
    meter_stopAirDrain();
}

void chfog_init(Actor *actor) {
    camera_getCoords(actor->rotation);
    ml_vec3f_clear(actor->position);
    ml_vec3f_clear(&actor->actorDataf[4]);
    actor->actorDataf[0] = 1.0f;
    actor->actorDataf[1] = 1.0f;
    switch (map_getCurrent()) {
        case 0x10D:
            if (!flag_getValue(FLAG_1BD_UNK)) {
                actor_mark_delete(actor);
            } else if (actor->unk7A_5 && func_800F6438(character_getActiveIndex())) {
                actor->actorDataf[7] = 0.0f;
                meter_startAirDrain(4);
            }
            actor->unk64_19 = TRUE;
            actor->actorDataf[3] = 0.0f;
            break;
        case 0x138:
            meter_startAirDrain(6);
            break;
        case 0x162:
            func_80101FDC(actor, 2);
            _subaddiefade_startFadeIn(actor);
            meter_startAirDrain(7);
            break;
        case 0x19A:
            func_80101FDC(actor, 2);
            _subaddiefade_startFadeIn(actor);
            meter_startAirDrain(8);
            actor->unk74_17 = FALSE;
            break;
        default:
            meter_startAirDrain(2);
            break;
    }
}

void chfog_draw(Actor *actor, Gfx **gfx) {
    f32 position[3];
    f32 rotation[3];
    Actor *temp_v0;
    Actor *other;

    switch (map_getCurrent()) {
        case 0x10D:
            temp_v0 = _subaddiefind_findActorByPropId(0x416, 0);
            if (temp_v0 != NULL) {
                func_80101870(temp_v0, gfx);
            }
            modelRender_setAppendageVisibility(3, 1);
            break;
        case 0xDB:
            other = _subaddiefind_findActorByPropId(0x176, 0);
            if (other != NULL) {
                event_setPointerArg(gfx);
                event_sendToActorByMarker(other->marker, 0xAB, 0);
            }
            modelRender_setAppendageVisibility(3, 1);
            break;
        case 0x138:
            modelRender_setAppendageVisibility(3, 2);
            break;
        case 0x162:
            modelRender_setAppendageVisibility(3, 2);
            break;
        case 0x19A:
            modelRender_setAppendageVisibility(3, 3);
            break;
        default:
            modelRender_setAppendageVisibility(3, 1);
            break;
    }
    coords_startView();
    ml_vec3f_assign_value(position, 0.0f, 0.0f, 300.0f);
    ml_vec3f_clear(rotation);
    coords_setPosition(position);
    coords_setRotation(rotation);
    coords_update();
    coords_setProjection(gfx);
    rotation[0] = -90.0f;
    modelRender_setEnvAlpha(_subaddiefade_getAlpha(actor));
    func_800DF830(0);
    modelRender_drawModel(actor->position, rotation, 0.2f, NULL, actor_setSecondaryModel(actor->marker));
    coords_endView();
    coords_setProjection(gfx);
}

void chfog_update(Actor *actor) {
    f32 roll;
    f32 pitch;
    f32 yaw;
    f32 camera[3];
    f32 movement[3];
    s16 direction;

    if (rand_f() < 0.01f) {
        actor->actorDataf[0] = -actor->actorDataf[0];
    }
    if (rand_f() < 0.01f) {
        actor->actorDataf[1] = -actor->actorDataf[1];
    }
    if (actor->actorDataf[0] == 1.0f) {
        if (actor->actorDataf[4] < 0.15f) {
            actor->actorDataf[4] += 0.05f;
        }
    } else {
        if (actor->actorDataf[4] > -0.15f) {
            actor->actorDataf[4] -= 0.05f;
        }
    }
    if (actor->actorDataf[1] == 1.0f) {
        if (actor->actorDataf[5] < 0.15f) {
            actor->actorDataf[5] += 0.05f;
        }
    } else {
        if (actor->actorDataf[5] > -0.15f) {
            actor->actorDataf[5] -= 0.05f;
        }
    }
    if (actor->position[0] < -200.0f && actor->actorDataf[0] != 1.0f) {
        actor->actorDataf[0] = 1.0f;
    } else if (actor->position[0] > 200.0f && actor->actorDataf[0] != -1.0f) {
        actor->actorDataf[0] = -1.0f;
    } else {
        actor->position[0] += actor->actorDataf[4];
    }
    if (actor->position[1] < -200.0f && actor->actorDataf[1] != 1.0f) {
        actor->actorDataf[1] = 1.0f;
    } else if (actor->position[1] > 200.0f && actor->actorDataf[1] != -1.0f) {
        actor->actorDataf[1] = -1.0f;
    } else {
        actor->position[1] += actor->actorDataf[5];
    }
    direction = 0;
    coords_getPitchYawRoll(&pitch, &yaw, &roll);
    camera_getCoords(camera);
    ml_getdiff_vec3f(movement, camera, actor->rotation);
    if (!character_isInFirstPersonView(character_getActiveIndex())) {
        if (yaw > 135.0f && yaw < 225.0f) {
            if (movement[0] < -5.0f) {
                direction = 1;
            }
            if (movement[0] > 5.0f) {
                direction = -1;
            }
        }
        if (yaw > 315.0f || yaw < 45.0f) {
            if (movement[0] < -5.0f) {
                direction = -1;
            }
            if (movement[0] > 5.0f) {
                direction = 1;
            }
        }
        if (yaw > 45.0f && yaw < 135.0f) {
            if (movement[2] < -5.0f) {
                direction = 1;
            }
            if (movement[2] > 5.0f) {
                direction = -1;
            }
        }
        if (yaw > 225.0f && yaw < 315.0f) {
            if (movement[2] < -5.0f) {
                direction = -1;
            }
            if (movement[2] > 5.0f) {
                direction = 1;
            }
        }
    } else {
        if (actor->unk54 < yaw) {
            direction = -1;
        }
        if (yaw < actor->unk54) {
            direction = 1;
        }
        if (pitch < actor->unk50) {
            movement[1] = -5.0f;
        }
        if (actor->unk50 < pitch) {
            movement[1] = 5.0f;
        }
        actor->unk54 = yaw;
        actor->unk50 = pitch;
    }
    ml_vec3f_copy(actor->rotation, camera);
    if (direction == 1) {
        actor->actorDataf[0] = -1.0f;
        actor->actorDataf[4] += (-5.0f - actor->actorDataf[4]) * 0.5f;
    } else if (direction == -1) {
        actor->actorDataf[0] = 1.0f;
        actor->actorDataf[4] += (5.0f - actor->actorDataf[4]) * 0.5f;
    } else if (actor->actorDataf[4] > 0.15f || actor->actorDataf[4] < 0.15f) {
        actor->actorDataf[4] *= 0.8f;
    }
    if (movement[1] > 2.5f) {
        actor->actorDataf[1] = -1.0f;
        actor->actorDataf[5] += (-2.0f - actor->actorDataf[5]) * 0.5f;
    } else if (movement[1] < -2.5f) {
        actor->actorDataf[1] = 1.0f;
        actor->actorDataf[5] += (2.0f - actor->actorDataf[5]) * 0.5f;
    } else if (actor->actorDataf[4] > 0.15f || actor->actorDataf[4] < 0.15f) {
        actor->actorDataf[4] *= 0.3f;
    }
    switch ((s32)actor->unk70_10) {
        case 1:
            if (actor->unk64_19 && !timer_reachedZero_dupe(&actor->actorDataf[7])) {
                _subaddiefade_setAlpha(actor, ml_map_f(actor->actorDataf[7], 0.0f, 8.0f, 255.0f, 0.0f));
            }
            break;
        case 2:
            break;
    }
}

s32 chfog_eventHandler(Actor *actor, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 0x4F:
            _subaddiefade_startFadeOut(actor);
            meter_stopAirDrain();
            break;
        default:
            return 0;
    }
    return 1;
}

ActorData* chfog_getActorData()
{
    return &D_80800A90_chfog;
}
