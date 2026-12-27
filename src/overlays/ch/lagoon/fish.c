#include "common.h"

typedef struct {
    /* 0x00 */ f32 position[3];
    /* 0x0C */ f32 rotation[2];
    /* 0x14 */ f32 yawSpeed;
    /* 0x18 */ f32 offset[3];
    /* 0x24 */ f32 scale;
    /* 0x28 */ f32 speed;
    /* 0x2C */ u8 modelIndex;
} Struct_chlagoonfish;

extern u8 D_8012762C;

f32 *func_800CC63C(s32, s32);
f32 ml_getPitchBetween(f32 *, f32 *);
f32 ml_getYawBetween(f32 *, f32 *);
f32 mlAbsF(f32);
f32 ml_balancedNormalizeAngle_diff_f(f32, f32);
f32 rand_f(void);
f32 rand_fBounded(f32, f32);
f32 time_getDelta(void);
int position_isWithinRangeOf(f32 *, f32, f32 *);
s32 _subaddiesect_findSection(Actor *);
s32 main_getFrameCountBits(s32);
s32 gcbound_findPointInRegion(f32 *, s32, s32);
s32 func_80103140(Actor *, u32, u16);
s32 actor_updateMovement(Actor *, s32);
s32 rand_iBounded(s32, s32);
u32 *actor_resizeAdditionalMem(Actor *, u32, u32);
void *actor_getAdditionalMem(Actor *, u32);
void *asset_load(s32);
void activePlayer_getCoords(f32 *);
void activePlayer_get_velocity_vec3f(f32 *);
void actor_mark_delete(Actor *);
void *modelRender_drawModel(f32 *, f32 *, f32, f32 *, void *);
void func_800DF830(s32);
void ml_getOffsetFromPitchYaw(f32 *, f32, f32, f32);
void ml_getAnglesBetween(f32 *, f32 *, f32 *);
void func_80101FDC(Actor *, u32);
void actor_turnToIdealYaw(Actor *, f32);
void actor_turnToIdealPitch(Actor *, f32);
void ml_translateAngleDist_3D(f32 *, f32, f32, f32);
void ml_vec3f_add(f32 *, f32 *);
void ml_vec3f_copy(f32 *, f32 *);
void ml_vec3f_sum(f32 *, f32 *, f32 *);

void chlagoonfish_setState(Actor *, s32);

void chlagoonfish_update(Actor *actor);
void func_80105834(Actor *);
void chlagoonfish_draw(Actor *actor, GraphicsBuffers *arg1);
void chlagoonfish_free(Actor *actor);
void chlagoonfish_init(Actor *actor);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chlagoonfish_eventHandler(Actor *actor, s32 event, s32 arg2);

ActorData D_80800B70_chlagoonfish = {
    /*0x0*/ 0x2E4,
    /*0x2*/ 0x31F,
    /*0x4*/ 0x73F,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chlagoonfish_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chlagoonfish_draw,
    /*0x18*/ 0x1D4C,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x401,
    /*0x28*/ chlagoonfish_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chlagoonfish_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x4402,
    /*0x40*/ chlagoonfish_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

void chlagoonfish_initSchool(Actor *actor) {
    Struct_chlagoonfish *fish;
    s32 i;

    actor_resizeAdditionalMem(actor, 0, actor->unk6C_0 * sizeof(Struct_chlagoonfish));
    fish = actor_getAdditionalMem(actor, 0);
    for (i = 0; i < actor->unk6C_0; i++, fish++) {
        ml_vec3f_copy(fish->position, actor->position);
        ml_translateAngleDist_3D(fish->position, rand_fBounded(-45.0f, 45.0f), rand_fBounded(180.0f, 360.0f), rand_fBounded(50.0f, 250.0f));
        fish->scale = rand_fBounded(actor->scale * 0.4f, actor->scale);
        fish->modelIndex = rand_iBounded(0, 3);
        fish->offset[0] = rand_fBounded(-400.0f, 400.0f);
        fish->offset[1] = rand_fBounded(-400.0f, 400.0f);
        fish->offset[2] = rand_fBounded(-400.0f, 400.0f);
        fish->speed = 400.0f;
    }
}

void chlagoonfish_init(Actor *actor) {
    s32 value = actor->unk74_7;

    if (value <= 0x32) {
        actor_mark_delete(actor);
        return;
    }
    actor->unk6C_0 = value - 0x32;
    chlagoonfish_initSchool(actor);
    chlagoonfish_setState(actor, 1);
    actor->actorDataf[3] = actor->scale * 600.0f;
    actor->actorDataf[7] = _subaddiesect_findSection(actor);
}

void chlagoonfish_freeSchool(Actor *actor) {
    actor_resizeAdditionalMem(actor, 0, 0);
}

void chlagoonfish_free(Actor *actor) {
    chlagoonfish_freeSchool(actor);
}

void chlagoonfish_updateFishMovement(Actor *actor) {
    actor_turnToIdealPitch(actor, 2.0f);
    actor_turnToIdealYaw(actor, 2.0f);
    if ((actor_updateMovement(actor, 0x500106) & 0x24) && actor->unk70_10 != 2) {
        chlagoonfish_setState(actor, 2);
    }
}

s32 chlagoonfish_findWaypoint(Actor *actor) {
    f32 position[3];
    s32 point;

    ml_getOffsetFromPitchYaw(position, actor->rotation[0], actor->rotation[1], 200.0f);
    ml_vec3f_add(position, actor->position);
    point = gcbound_findPointInRegion(position, actor->unk70_25 - 1, actor->unk70_4 - 1);
    if (point != -1) {
        actor->unk70_4 = point + 1;
        return TRUE;
    }
    return FALSE;
}

void chlagoonfish_update(Actor *actor) {
    Struct_chlagoonfish *fish;
    f32 playerVec[3];
    f32 playerSpeed;
    f32 delta;
    s32 oddFrame;
    s32 i;
    f32 rotation[3];
    f32 diff;
    f32 target[3];

    if (actor_getAdditionalMem(actor, 0) == NULL) {
        chlagoonfish_initSchool(actor);
    }
    switch (actor->unk70_10) {
        case 1:
            chlagoonfish_updateFishMovement(actor);
            if (!chlagoonfish_findWaypoint(actor)) {
                chlagoonfish_setState(actor, 2);
            } else if (actor->actorDataf[3] > 600.0f * actor->scale) {
                actor->actorDataf[3] -= 5.0f * actor->scale;
            }
            if (rand_f() < 0.2f) {
                actor->unk50 += rand_fBounded(-15.0f, 15.0f);
            }
            if (rand_f() < 0.2f) {
                actor->unk54 += rand_fBounded(-15.0f, 15.0f);
            }
            break;
        case 2:
            actor->unk54 = ml_getYawBetween(actor->position, actor->actorDataf);
            actor->unk50 = ml_getPitchBetween(actor->position, actor->actorDataf);
            chlagoonfish_updateFishMovement(actor);
            if (position_isWithinRangeOf(actor->actorDataf, 200.0f, actor->position)) {
                if (chlagoonfish_findWaypoint(actor)) {
                    chlagoonfish_setState(actor, 1);
                }
            } else if (actor->actorDataf[3] > 600.0f * actor->scale) {
                actor->actorDataf[3] -= 15.0f * actor->scale;
            }
            break;
    }
    delta = time_getDelta();
    oddFrame = main_getFrameCountBits(1);
    fish = actor_getAdditionalMem(actor, 0);
    activePlayer_get_velocity_vec3f(playerVec);
    playerSpeed = mlAbsF(playerVec[0]) + mlAbsF(playerVec[1]) + mlAbsF(playerVec[2]);
    activePlayer_getCoords(playerVec);
    for (i = 0; i < actor->unk6C_0; i++, fish++) {
        ml_translateAngleDist_3D(fish->position, fish->rotation[0], fish->rotation[1], fish->speed * delta);
        if ((oddFrame && (i & 1)) || (!oddFrame && !(i & 1))) {
            if (position_isWithinRangeOf(fish->position, playerSpeed * 0.5f, playerVec)) {
                ml_getAnglesBetween(playerVec, fish->position, rotation);
                if (fish->speed < 400.0f * actor->scale) {
                    fish->speed += 50.0f * actor->scale;
                }
            } else {
                ml_vec3f_sum(target, actor->position, fish->offset);
                ml_getAnglesBetween(fish->position, target, rotation);
                if (fish->speed > 400.0f * actor->scale) {
                    fish->speed -= 50.0f * actor->scale;
                }
            }
            if (rand_f() < 0.02f) {
                fish->offset[0] = rand_fBounded(-400.0f, 400.0f);
                fish->offset[1] = rand_fBounded(-400.0f, 400.0f);
                fish->offset[2] = rand_fBounded(-400.0f, 400.0f);
            }
            diff = ml_balancedNormalizeAngle_diff_f(rotation[1], fish->rotation[1]);
            if (diff > 1.0f) {
                if (fish->yawSpeed < 8.0f) {
                    fish->yawSpeed += 2.0f;
                }
                fish->rotation[1] += fish->yawSpeed * 0.5f;
                fish->yawSpeed *= 0.9f;
            } else if (diff < -1.0f) {
                if (fish->yawSpeed > -8.0f) {
                    fish->yawSpeed -= 2.0f;
                }
                fish->rotation[1] += fish->yawSpeed * 0.5f;
                fish->yawSpeed *= 0.9f;
            }
            diff = ml_balancedNormalizeAngle_diff_f(rotation[0], fish->rotation[0]);
            if (diff > 1.0f) {
                if (fish->rotation[0] < 10.0f) {
                    fish->rotation[0] += 1.0f;
                }
            } else if (diff < -1.0f) {
                if (fish->rotation[0] > -10.0f) {
                    fish->rotation[0] -= 1.0f;
                }
            }
        }
    }
}

void chlagoonfish_draw(Actor *actor, GraphicsBuffers *arg1) {
    Struct_chlagoonfish *fish;
    s32 i;
    void *models[3];

    fish = actor_getAdditionalMem(actor, 0);
    if (fish) {
        for (i = 0; i < 3; i++) {
            models[i] = asset_load(actor->marker->unk14 + i);
        }
        for (i = 0; i < actor->unk6C_0; i++, fish++) {
            if (models[fish->modelIndex]) {
                func_800DF830(1);
                modelRender_drawModel(fish->position, fish->rotation, fish->scale, NULL, models[fish->modelIndex]);
            }
        }
    }
}

void chlagoonfish_getWaypoint(Actor *actor) {
    ml_vec3f_copy(actor->actorDataf, func_800CC63C(actor->unk70_25 - 1, actor->unk70_4 - 1));
}

void chlagoonfish_setState(Actor *actor, s32 state) {
    func_80101FDC(actor, state);
    switch (state) {
        case 1:
            actor->unk54 = actor->rotation[1] + rand_fBounded(-90.0f, 90.0f);
            actor->unk50 = actor->rotation[0] + rand_fBounded(-90.0f, 90.0f);
            break;
        case 2:
            chlagoonfish_getWaypoint(actor);
            break;
    }
}

s32 chlagoonfish_eventHandler(Actor *actor, s32 event, s32 arg2) {
    switch (event) {
        case 0x95:
            if (D_8012762C == 0x15) {
                func_80103140(actor, 0x698, actor->marker->unk16);
            }
            break;
        default:
            return 0;
    }
    return 1;
}

ActorData* chlagoonfish_getActorData()
{
    return &D_80800B70_chlagoonfish;
}
