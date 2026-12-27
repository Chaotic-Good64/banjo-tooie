#include "common.h"
#include "gameflags.h"
#include <ultra64.h>

typedef struct {
    /* 0x00 */ s32 lights[2];
    /* 0x08 */ f32 angles[2];
    /* 0x10 */ s32 color[3];
} Struct_chfactorylight;

extern s32 actor_preDraw;

Actor *actorList_getFromMarker(ActorMarker *);
f32 ml_mapNormal_f(f32, f32, f32);
f32 ml_map_f(f32, f32, f32, f32, f32);
f32 ml_normalizeAngle_f(f32);
f32 time_getDelta(void);
s32 _chfactorylight_updateVertexAlpha();
s32 _subaddiezone_isActorInZone(Actor *);
s32 flag_getValue(s32);
s32 mapModel_checkFloorCollision(f32 *, f32 *, f32 *, s32);
s32 timer_countDownRepeating(f32 *, f32);
s32 coords_isSphereVisible(f32 *, f32);
s32 actor_getGlidOwner(Actor *);
s32 light_createNew(void);
s32 map_getCurrent(void);
s32 rand_iBounded(s32, s32);
s32 timer_reachedZero_dupe(f32 *);
void *actor_getAdditionalMem(Actor *, u32);
void _glid_applyRangeCallbacks(s32, s32, void *, ActorMarker *);
void sfxsource_playPackedAtPosition(u32, f32 *, u32);
void light_free(s32);
void light_setNearFar(s32, f32, f32);
void light_setEnabled(s32, s32);
void modelRender_setEnvColorAndAlpha(s32, s32, s32, s32);
void ml_getOffsetFromPitchYaw(f32 *, f32, f32, f32);
void ml_lerpColor(s32 *, s32 *, s32 *, f32);
void actor_drawModelWithCallback(Actor *, void *);
void actor_setRenderSettings(Actor *);
void func_80101FDC(Actor *, u32);
void actor_updateMarkerTransform(Actor *);
void actor_setDrawListBit(Actor *, s32);
void light_setColors(s32, s32 *);
void light_setPosition(s32, f32 *);
void ml_translateAngleDist(f32 *, f32, f32);
void ml_vec3f_add(f32 *, f32 *);
void ml_vec3f_copy(f32 *, f32 *);
void ml_vec3i_clear(s32 *);
void ml_vec3i_copy_dupe(s32 *, s32 *);

void chfactorylight_getColor(Actor *, s32 *);
void chfactorylight_snapToWall(Actor *);
void chfactorylight_initLights(Actor *);

void chfactorylight_update(Actor *actor);
void func_80105834(Actor *);
void chfactorylight_draw(Actor *actor, s32 arg1);
void chfactorylight_free(Actor *actor);
void chfactorylight_init(Actor *actor);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chfactorylight_eventHandler(Actor *actor, s32 event, s32 arg2);

ActorData D_80800B90_chfactorylight = {
    /*0x0*/ 0x2A3,
    /*0x2*/ 0x3A7,
    /*0x4*/ 0x743,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chfactorylight_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chfactorylight_draw,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x5C00,
    /*0x28*/ chfactorylight_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0x1C,
    /*0x32*/ 0,
    /*0x34*/ chfactorylight_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2402,
    /*0x40*/ chfactorylight_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData* chfactorylight_getActorData()
{
    return &D_80800B90_chfactorylight;
}

void chfactorylight_init(Actor *actor) {
    chfactorylight_snapToWall(actor);
    actor_setDrawListBit(actor, 2);
}

void chfactorylight_update(Actor *actor) {
    s32 color[3];
    Struct_chfactorylight *mem;
    s32 i;
    f32 position[3];
    f32 delta;
    s32 visible;
    s32 black[3];

    mem = actor_getAdditionalMem(actor, 0);
    delta = time_getDelta();
    ml_vec3f_copy(position, actor->position);
    ml_translateAngleDist(position, actor->rotation[1], actor->scale * 300.0f);
    visible = coords_isSphereVisible(position, actor->scale * 1300.0f);
    switch (actor->unk70_10) {
        case 1:
            ml_vec3i_copy_dupe(color, mem->color);
            actor->unk54 = 1.0f;
            break;
        case 2:
            ml_vec3i_clear(color);
            actor->unk54 = 0.0f;
            break;
        case 3:
            if (timer_reachedZero_dupe(&actor->unk58)) {
                func_80101FDC(actor, 1);
            }
            actor->unk54 = ml_map_f(actor->unk58, 5.0f, 0.0f, 0.0f, 1.0f);
            ml_vec3i_clear(black);
            ml_lerpColor(color, black, mem->color, actor->unk54);
            break;
    }
    actor->rotation[2] = ml_normalizeAngle_f(delta * actor->actorDataf[7] * actor->unk54 + actor->rotation[2]);
    if (actor->unk78 && !_subaddiezone_isActorInZone(actor)) {
        visible = FALSE;
    }
    for (i = 0; i < 2; i++) {
        mem->angles[i] = ml_normalizeAngle_f(delta * actor->actorDataf[7] * actor->unk54 + mem->angles[i]);
        ml_getOffsetFromPitchYaw(position, mem->angles[i], actor->rotation[1] + 90.0f, actor->scale * 500.0f);
        ml_vec3f_add(position, actor->position);
        ml_translateAngleDist(position, actor->rotation[1], actor->scale * 300.0f);
        if (visible) {
            light_setPosition(mem->lights[i], position);
            light_setColors(mem->lights[i], color);
        }
    }
    if (actor->unk7C_12 && actor_getGlidOwner(actor)) {
        _glid_applyRangeCallbacks(actor_getGlidOwner(actor), 1, _chfactorylight_updateVertexAlpha, actor->marker);
    }
    if (map_getCurrent() == 0x10D) {
        if (actor->unk70_10 == 3 || actor->unk70_10 == 1) {
            if (timer_countDownRepeating(&actor->actorDataf[3], 1.3f)) {
                sfxsource_playPackedAtPosition((((u32)(ml_mapNormal_f(actor->unk54, 0.9f, 1.1f) * 1023.0f) & 0x7FF) << 21) + 0x1F4566, actor->position, 0x138800FA);
            }
        }
    }
}

void chfactorylight_free(Actor *actor) {
    Struct_chfactorylight *mem = actor_getAdditionalMem(actor, 0);
    s32 i;

    for (i = 0; i < 2; i++) {
        if (mem->lights[i]) {
            light_free(mem->lights[i]);
            mem->lights[i] = 0;
        }
    }
}

void chfactorylight_updateVertexAlpha(s32 arg0, Vtx *src, Vtx *dst, s32 count, ActorMarker *marker) {
    Actor *actor = actorList_getFromMarker(marker);
    Vtx *end = dst + count;

    for (; dst < end; src++, dst++) {
        dst->v.cn[3] = src->v.cn[3] * actor->unk54;
    }
}

s32 chfactorylight_eventHandler(Actor *actor, s32 event, s32 arg2) {
    s32 on;
    Struct_chfactorylight *mem;
    s32 i;

    switch (event) {
        case 0xA:
            on = (arg2 != 0) ? TRUE : FALSE;
            mem = actor_getAdditionalMem(actor, 0);
            if (!actor->unk7C_15) {
                chfactorylight_initLights(actor);
                actor->unk7C_15 = TRUE;
            }
            if (map_getCurrent() == 0x10D) {
                func_80101FDC(actor, on ? 3 : 2);
                actor->unk58 = 5.0f;
                actor->actorDataf[3] = 1.3f;
            } else {
                func_80101FDC(actor, on ? 1 : 2);
            }
            for (i = 0; i < 2; i++) {
                light_setEnabled(mem->lights[i], on);
            }
            break;
        case 0x95:
            chfactorylight_initLights(actor);
            break;
        default:
            return 0;
    }
    return 1;
}

void chfactorylight_draw(Actor *actor, s32 arg1) {
    f32 brightness;
    Struct_chfactorylight *mem = actor_getAdditionalMem(actor, 0);

    if (actor->unk70_10 == 1 || actor->unk70_10 == 3) {
        brightness = actor->unk54;
        modelRender_setEnvColorAndAlpha(mem->color[0] * brightness, mem->color[1] * brightness, mem->color[2] * brightness, 0xFF);
    }
    actor_setRenderSettings(actor);
    actor_drawModelWithCallback(actor, &actor_preDraw);
}

void chfactorylight_getColor(Actor *actor, s32 *color) {
    u32 rgba;

    switch (actor->unk6C_0) {
    case 0:
        rgba = 0xFFFF2000;
        break;
    case 1:
        rgba = 0x20FF0000;
        break;
    case 2:
        rgba = 0xFF202000;
        break;
    case 3:
        rgba = 0x0096FF00;
        break;
    case 4:
        rgba = 0x20FFFF00;
        break;
    case 5:
        rgba = 0xFF802000;
        break;
    case 6:
        rgba = 0xFF60FF00;
        break;
    case 7:
        rgba = 0xFFFFFF00;
        break;
    default:
        rgba = 0xFFFF2000;
        break;
    }

    do {
        color[0] = (rgba & 0xFF000000) >> 24; color[1] = (rgba & 0xFF0000) >> 16; color[2] = (rgba & 0xFF00) >> 8;
    } while (0);
}

void chfactorylight_snapToWall(Actor *actor) {
    f32 start[3];
    f32 end[3];
    f32 normal[3];

    ml_vec3f_copy(start, actor->position);
    ml_translateAngleDist(start, actor->rotation[1], 100.0f);
    ml_vec3f_copy(end, actor->position);
    ml_translateAngleDist(end, actor->rotation[1], -200.0f);
    if (mapModel_checkFloorCollision(start, end, normal, actor->unk14)) {
        ml_vec3f_copy(actor->position, end);
        ml_translateAngleDist(actor->position, actor->rotation[1], actor->scale * 5.0f);
        actor_updateMarkerTransform(actor);
    }
}

void chfactorylight_initLights(Actor *actor) {
    Struct_chfactorylight *mem;
    s32 i;
    f32 position[3];
    s32 colorId;
    f32 angle;

    mem = actor_getAdditionalMem(actor, 0);
    colorId = actor->unk74_7 - 0x32;
    if (colorId < 0 || colorId >= 8) {
        colorId = 0;
    }
    actor->unk6C_0 = colorId;
    actor->actorDataf[7] = rand_iBounded(200, 300);
    chfactorylight_getColor(actor, mem->color);
    for (i = 0; i < 2; i++) {
        mem->lights[i] = light_createNew();
        angle = i * 180.0f;
        mem->angles[i] = angle;
        light_setColors(mem->lights[i], mem->color);
        ml_getOffsetFromPitchYaw(position, angle, actor->rotation[1] + 90.0f, actor->scale * 500.0f);
        ml_vec3f_add(position, actor->position);
        ml_translateAngleDist(position, actor->rotation[1], actor->scale * 300.0f);
        light_setPosition(mem->lights[i], position);
        light_setNearFar(mem->lights[i], actor->scale * 350.0f, actor->scale * 800.0f);
    }
    if (map_getCurrent() == 0x10D) {
        if (flag_getValue(FLAG_1BD_UNK)) {
            func_80101FDC(actor, 1);
            light_setEnabled(mem->lights[0], TRUE);
            light_setEnabled(mem->lights[1], TRUE);
            actor->actorDataf[3] = 1.3f;
        } else {
            func_80101FDC(actor, 2);
            light_setEnabled(mem->lights[0], FALSE);
            light_setEnabled(mem->lights[1], FALSE);
        }
    }
}
