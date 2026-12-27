#include "common.h"
#include "gameflags.h"

typedef struct {
    s32 light;
    f32 unk4[3];
    f32 unk10[3];
    f32 unk1C;
    f32 unk20;
    s32 unk24;
    f32 unk28;
    f32 unk2C;
    f32 unk30;
    f32 unk34;
    f32 unk38;
} Struct_chspotlight_Memory;

Actor *actorList_getFromMarker(ActorMarker *);
void *actor_getAdditionalMem(Actor *, u32);
s32 event_sendToActorByMarker(ActorMarker *, s32, s32);
s32 flag_getValue(s32);
s32 light_createNew(void);
void light_setColors(s32, s32[3]);
void light_setPosition(s32, f32[3]);
void ml_translateAngleDist_3D(f32[3], f32, f32, f32);
void ml_vec3f_add(f32[3], f32[3]);
void ml_vec3f_assign_value(f32[3], f32, f32, f32);
void ml_vec3f_copy(f32[3], f32[3]);
f32 ml_vec3f_distance(f32 *, f32 *);
void modelRender_setAppendageVisibility(s32, s32);
void modelRender_setPreDrawCallback(s32 (*)(Actor *), Actor *);
f32 rand_fBounded(f32, f32);
int rand_percentChance(f32);
f32 time_getDelta(void);
void light_setRange(s32, f32 *);
void light_setEnabled(s32, s32);
void ml_quat_fromEulerYXZ(f32 *, f32 *);
void *modelRender_drawModel(f32[3], f32[3], f32, f32[3], s32);
void func_800DF41C(s32);
void boneTransformList_setRotation(s32, s32, f32[4]);
void ml_getOffsetFromPitchYaw(f32[3], f32, f32, f32);
void ml_getAnglesBetween(f32 *, f32 *, f32 *);
void ml_lerpColor(s32 *, s32 *, s32 *, f32);
void event_getVector(f32 *);
s32 actor_preDraw(Actor *);
s32 actor_sendOnscreenEvent(Actor *);
void func_80101FDC(Actor *, u32);
void actor_getRotation(Actor *, f32 *);
void actor_turnToIdealYaw(Actor *, f32);
void actor_turnToIdealPitch(Actor *, f32);
s32 actor_isAtIdealPitch(Actor *);
s32 actor_isAtIdealYaw(Actor *);
f32 func_80102D78(Actor *, f32 *);
s32 actor_setSecondaryModel(ActorMarker *);
s32 subaddietaxi_newBoneTransform(void);
Actor *_subaddiefind_findNearestActor(f32 *, s32, s32, f32 *);
s32 _sudeflect_updateCylinderCollisions(f32 *, f32, f32, f32, s32);

void chspotlight_drawActor(Actor *actor);
void chspotlight_updateTargetOffset(Actor *actor);
void chspotlight_updateLight(Actor *actor, f32 arg1);
void chspotlight_updateLightRange(Actor *actor);
void chspotlight_updateAim(Actor *actor);
void chspotlight_updateTargetLight(Actor *actor, f32 arg1);
s32 chspotlight_hasValidTarget(Actor *actor);
Actor *chspotlight_findTarget(Actor *actor);

void chspotlight_update(Actor *actor);
void func_80105834(Actor *);
void chspotlight_draw(Actor *actor, GraphicsBuffers *arg1);
void chspotlight_init(Actor *actor);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chspotlight_eventHandler(Actor *actor, s32 event, s32 arg2);

f32 D_80800990_chspotlight[2] = { 800.0f, 1600.0f };
s32 D_80800998_chspotlight[3] = { 0, 0, 0 };
s32 D_808009A4_chspotlight[3] = { 192, 192, 192 };

ActorData D_808009B0_chspotlight = {
    /*0x0*/ 0x2AF,
    /*0x2*/ 0x34D,
    /*0x4*/ 0x755,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chspotlight_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chspotlight_draw,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x2,
    /*0x26*/ 0x1400,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0x3C,
    /*0x32*/ 0,
    /*0x34*/ chspotlight_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x402,
    /*0x40*/ chspotlight_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData* chspotlight_getActorData()
{
    return &D_808009B0_chspotlight;
}

void chspotlight_init(Actor *actor) {
    Struct_chspotlight_Memory *mem;
    Actor *target;

    mem = actor_getAdditionalMem(actor, 0);
    ml_vec3f_copy(mem->unk10, actor->position);
    if (flag_getValue(FLAG_09C_UNK) || !chspotlight_findTarget(actor)) {
        func_80101FDC(actor, 5);
    } else if (chspotlight_hasValidTarget(actor)) {
        target = actorList_getFromMarker(actor->unk3C);
        ml_vec3f_copy(mem->unk10, target->position);
        actor->rotation[1] = actor->unk54 = func_80102D78(actor, target->position);
    }
    if ((s32)actor->unk74_7 < 0x34) {
        mem->light = light_createNew();
        mem->unk1C = actor->rotation[1];
        mem->unk20 = 0.0f;
        mem->unk24 = FALSE;
        light_setRange(mem->light, D_80800990_chspotlight);
        light_setColors(mem->light, D_80800998_chspotlight);
        light_setPosition(mem->light, mem->unk10);
        light_setEnabled(mem->light, 0);
    } else {
        mem->light = 0;
    }
    mem->unk28 = rand_fBounded(0.0f, 360.0f);
    mem->unk2C = rand_fBounded(20.0f, 60.0f) * (rand_percentChance(0.5f) ? 1.0f : -1.0f);
    mem->unk30 = rand_fBounded(0.0f, 360.0f);
    mem->unk34 = rand_fBounded(20.0f, 60.0f) * (rand_percentChance(0.5f) ? 1.0f : -1.0f);
    mem->unk38 = 525.0f;
}

void chspotlight_update(Actor *actor) {
    Struct_chspotlight_Memory *mem;
    s32 pad;
    f32 brightness;

    mem = actor_getAdditionalMem(actor, 0);
    _sudeflect_updateCylinderCollisions(actor->position, actor->scale * 200.0f, 0.0f, actor->scale * 125.0f, 10);
    switch (actor->unk70_10) {
        case 1:
            if (flag_getValue((actor->unk74_7 == 0x33) ? 2 : 4)) {
                func_80101FDC(actor, 2);
                mem->unk24 = TRUE;
                if (mem->light) {
                    light_setEnabled(mem->light, 1);
                }
            }
            break;
        case 2:
            brightness = mem->unk20;
            brightness += 0.06f;
            if (brightness > 1.0f) {
                brightness = 1.0f;
                mem->unk20 = brightness;
                func_80101FDC(actor, 3);
            } else {
                mem->unk20 = brightness;
                if (brightness < 0.9f && rand_percentChance(0.6f)) {
                    brightness *= rand_fBounded(0.25f, 0.5f);
                    mem->unk24 = FALSE;
                } else {
                    mem->unk24 = TRUE;
                }
            }
            chspotlight_updateTargetLight(actor, brightness);
            break;
        case 3:
            chspotlight_updateTargetLight(actor, 1.0f);
            break;
        case 4:
            actor_turnToIdealYaw(actor, time_getDelta() * 60.0f);
            actor_turnToIdealPitch(actor, time_getDelta() * 60.0f);
            if (actor_isAtIdealYaw(actor) && actor_isAtIdealPitch(actor)) {
                actor->rotation[1] = mem->unk1C;
                actor->rotation[0] = 0.0f;
                func_80101FDC(actor, 5);
            }
            break;
    }
}

void chspotlight_drawActor(Actor *actor) {
    Struct_chspotlight_Memory *mem;
    s32 model;
    f32 rotation[3];
    f32 quat[4];

    mem = actor_getAdditionalMem(actor, 0);
    model = subaddietaxi_newBoneTransform();
    actor_preDraw(actor);
    func_800DF41C(model);
    ml_vec3f_assign_value(rotation, actor->rotation[0] + 90.0f, 0.0f, 0.0f);
    ml_quat_fromEulerYXZ(quat, rotation);
    boneTransformList_setRotation(model, 1, quat);
    modelRender_setAppendageVisibility(1, mem->unk24);
}

void chspotlight_draw(Actor *actor, GraphicsBuffers *arg1) {
    f32 rotation[3];

    if (&arg1) {}
    actor_getRotation(actor, rotation);
    rotation[0] = 0.0f;
    modelRender_setPreDrawCallback(actor_sendOnscreenEvent, actor);
    modelRender_drawModel(actor->position, rotation, actor->scale, NULL, actor_setSecondaryModel(actor->marker));
}

void chspotlight_updateTargetOffset(Actor *actor) {
    Struct_chspotlight_Memory *mem;
    Actor *target;
    f32 dt;

    mem = actor_getAdditionalMem(actor, 0);
    target = actorList_getFromMarker(actor->unk3C);
    dt = time_getDelta();
    mem->unk28 += mem->unk2C * dt;
    mem->unk30 += mem->unk34 * dt;
    mem->unk38 = target->actorDataf[4] * 1500.0f;
}

void chspotlight_updateLight(Actor *actor, f32 arg1) {
    Struct_chspotlight_Memory *mem;
    s32 color[3];

    mem = actor_getAdditionalMem(actor, 0);
    ml_getOffsetFromPitchYaw(mem->unk10, -actor->rotation[0], actor->rotation[1], ml_vec3f_distance(actor->position, mem->unk4));
    ml_vec3f_add(mem->unk10, actor->position);
    if (mem->light) {
        ml_lerpColor(color, D_80800998_chspotlight, D_808009A4_chspotlight, arg1);
        light_setColors(mem->light, color);
        light_setPosition(mem->light, mem->unk10);
    }
}

void chspotlight_updateLightRange(Actor *actor) {
    Struct_chspotlight_Memory *mem;
    f32 range[2];
    Actor *target;

    mem = actor_getAdditionalMem(actor, 0);
    if (mem->light) {
        target = actorList_getFromMarker(actor->unk3C);
        range[0] = D_80800990_chspotlight[0] * target->actorDataf[4];
        range[1] = D_80800990_chspotlight[1] * target->actorDataf[4];
        light_setRange(mem->light, range);
    }
}

void chspotlight_updateAim(Actor *actor) {
    f32 angle[2];
    Struct_chspotlight_Memory *mem;

    mem = actor_getAdditionalMem(actor, 0);
    if (!flag_getValue(FLAG0_000_STATE_CANARY_MARY_CAGE_TRIGGER_DIALOG)) {
        if (event_sendToActorByMarker(actor->unk3C, 6, 4)) {
            event_getVector(mem->unk4);
        }
        if (flag_getValue(FLAG0_004_UNK)) {
            ml_translateAngleDist_3D(mem->unk4, mem->unk28, mem->unk30, mem->unk38);
        }
        ml_getAnglesBetween(actor->position, mem->unk4, angle);
        actor->unk50 = -angle[0];
        actor->unk54 = angle[1];
        actor_turnToIdealYaw(actor, 2.0f);
        actor_turnToIdealPitch(actor, 2.0f);
    }
}

void chspotlight_updateTargetLight(Actor *actor, f32 arg1) {
    Struct_chspotlight_Memory *mem;

    mem = actor_getAdditionalMem(actor, 0);
    if (!chspotlight_hasValidTarget(actor)) {
        func_80101FDC(actor, 4);
        actor->unk50 = 0.0f;
        actor->unk54 = mem->unk1C;
        mem->unk24 = FALSE;
        mem->unk20 = 0.0f;
        if (mem->light) {
            light_setEnabled(mem->light, 0);
        }
    } else {
        chspotlight_updateTargetOffset(actor);
        chspotlight_updateAim(actor);
        chspotlight_updateLight(actor, arg1);
        chspotlight_updateLightRange(actor);
    }
}

s32 chspotlight_hasValidTarget(Actor *actor) {
    if (actor->unk3C == NULL) {
        return FALSE;
    }
    if (flag_getValue(FLAG0_003_UNK)) {
        return FALSE;
    }
    return TRUE;
}

Actor *chspotlight_findTarget(Actor *actor) {
    Actor *found = _subaddiefind_findNearestActor(actor->position, 0x13C, -1, NULL);

    if (found != NULL) {
        actor->unk3C = found->marker;
    }
    return found;
}

s32 chspotlight_eventHandler(Actor *actor, s32 event, s32 arg2) {
    if (event == 0x1F) {
        chspotlight_drawActor(actor);
        return 1;
    }
    return 0;
}
