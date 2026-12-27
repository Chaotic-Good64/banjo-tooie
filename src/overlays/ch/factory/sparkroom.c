#include "common.h"
#include "gameflags.h"

typedef struct {
    f32 waitTime;
    f32 travelTime;
    f32 start;
    f32 end;
    f32 lightRange[2];
    s32 splineIndex;
    s32 light;
} Struct_chfactorysparkroom_Spark;

typedef struct {
    Struct_chfactorysparkroom_Spark sparks[16];
    s32 lights[4];
} Struct_chfactorysparkroom_Mem;

typedef struct {
    s32 rgb[3];
} Struct_chfactorysparkroom_Color;

typedef struct {
    f32 f[3];
} Struct_chfactorysparkroom_pos;

f32 func_80013970(f32);
void spline_getPointAtProgress(void *, f32, f32[3]);
void light_free(s32);
void light_setRange(s32, f32 *);
void light_setFlags(s32, s32);
void light_setEnabled(s32, s32);
void *spline_get(s32);
void *modelRender_drawModelToBuffer(GraphicsBuffers *, f32 *, f32 *, f32, f32 *, s32);
void func_800DF830(s32);
f32 ml_getPitchBetween(f32 *, f32 *);
s32 ml_getYawBetweenIfDistinct(f32 *, f32 *, f32 *);
void ml_lerpColor(s32 *, s32 *, s32 *, f32);
s32 character_getWallFlags(s32);
void character_getBodyPointPosition(s32, s32, f32[3]);
void func_800F796C(s32, s32);
s32 actor_setSecondaryModel(ActorMarker *);
Actor *func_80108528(s32, f32 *, s32, Actor **);
void func_80108B04(Actor *, u32);
void actor_enableMarkerCollision(Actor *);
void *actor_getAdditionalMem(Actor *, u32);
s32 asset_load(s32);
void camera_getCoords(f32[3]);
s32 character_getActiveIndex(void);
void character_getCoords(s32, f32[3]);
s32 character_getFloorProperties(s32);
s32 character_isStable(s32);
s32 light_createNew(void);
void light_setColors(s32, s32 *);
void light_setPosition(s32, f32[3]);
f32 ml_get_dist_sq_horiz_vec3f(f32 *, f32 *);
f32 ml_map_f(f32, f32, f32, f32, f32);
f32 ml_vec3f_distance(f32 *, f32 *);
void modelRender_setAppendageVisibility(s32, s32);
f32 rand_f(void);
f32 rand_fBounded(f32, f32);
s32 rand_i(void);
s32 rand_iBounded(s32, s32);
void rumble_playEven(s32, f32, f32);
s32 timer_reachedZero_dupe(f32 *);
void _chelectricfence_spawnSpark(Actor *, f32 *);
void _chmrtannoy_playAlarmSound(void);
s32 _chswitch_initWithAnimation(Actor *, enum flag_e);
s32 _chswitch_actor33F_eventHandler(Actor *, s32, s32);
s32 _gccubesearch_findPropsByActorId(s32, Prop **, s32);
void _glcutDll_startCutscene(s32, u32);
s32 _glsplinefind_getIndexAtPosition(f32 *);
s32 _gspropctrl_getPosition(Prop *);
void _nodeprop_getPosition(Prop *, f32[3]);
void _subaddieaudioloop_freeActorSource(Actor *);
s8 _subaddieaudioloop_freeSource(u8);
s32 _subaddieaudioloop_update(Actor *, f32 *, u32, u32 *);
u8 _subaddieaudioloop_setActive(u8, f32 *, s32, s32 *, s32);
s32 _subaddiedialog_show(ActorMarker *, u32, u32, f32 *, u32);
void _subaddiefade_setColorFromIndex(Actor *);

void chfactorysparkroom_initLights(Actor *actor, f32 *position);
void chfactorysparkroom_updateLightColor(Actor *actor, f32 brightness);
void chfactorysparkroom_freeLights(Actor *actor);
void chfactorysparkroom_resetSpark(Actor *actor, s32 index);
void chfactorysparkroom_startSpark(Actor *actor, s32 index);
void chfactorysparkroom_resetSparks(Actor *actor);
ActorData *chfactorysparkroom_actor413_getActorData(void);
ActorData *chfactorysparkroom_actor3ED_getActorData(void);

/* Handle of the looping sound, kept in the first byte of unk50 */
#define SOUND_HANDLE(actor) (*(u8 *)&(actor)->unk50)

void chfactorysparkroom_update(Actor *actor);
void func_80105834(Actor *);
void chfactorysparkroom_actor413_draw(Actor *actor, GraphicsBuffers *arg1);
void chfactorysparkroom_actor413_free(Actor *actor);
void *func_80108ED0();
void chfactorysparkroom_init(Actor *actor);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chfactorysparkroom_eventHandler(Actor *actor, s32 arg1, s32 arg2);
void _chswitch_update(Actor *);
void func_80101870(Actor *, Gfx **);
void chfactorysparkroom_actor3ED_init(Actor *actor);
s32 chfactorysparkroom_actor3ED_eventHandler(Actor *actor, s32 arg1, s32 arg2);

s32 D_80801060_chfactorysparkroom[4] = { 0x0013052E, 0x00164E20, 0x000D00E6, 0x01190000 };
s32 D_80801070_chfactorysparkroom[3] = { 0x0013052E, 0x00166D60, 0x00000000 };
Struct_chfactorysparkroom_Color D_8080107C_chfactorysparkroom = { { 0, 0, 0 } };
Struct_chfactorysparkroom_Color D_80801088_chfactorysparkroom = { { 255, 255, 255 } };
Struct_chfactorysparkroom_Color D_80801094_chfactorysparkroom = { { 255, 255, 255 } };
f32 D_808010A0_chfactorysparkroom[2] = { 875.0f, 1700.0f };

f32 D_808010A8_chfactorysparkroom[4][3] = {
    { 875.0f, 500.0f, 875.0f },
    { 875.0f, 500.0f, -875.0f },
    { -875.0f, 500.0f, 875.0f },
    { -875.0f, 500.0f, -875.0f },
};

f32 D_808010D8_chfactorysparkroom[3] = { 0.0f, 0.0f, 0.0f };
Struct_chfactorysparkroom_Color D_808010E4_chfactorysparkroom = { { 0, 0, 0 } };
Struct_chfactorysparkroom_Color D_808010F0_chfactorysparkroom = { { 255, 255, 255 } };
Struct_chfactorysparkroom_Color D_808010FC_chfactorysparkroom = { { 255, 255, 255 } };

ActorData D_80801108_chfactorysparkroom = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x413,
    /*0x4*/ 0x6B9,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chfactorysparkroom_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chfactorysparkroom_actor413_draw,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x2,
    /*0x26*/ 0x400,
    /*0x28*/ chfactorysparkroom_actor413_free,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0x210,
    /*0x32*/ 0,
    /*0x34*/ chfactorysparkroom_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x400,
    /*0x40*/ chfactorysparkroom_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

Struct_chfactorysparkroom_pos D_80801150_chfactorysparkroom = { { -2500.0f, 0.0f, 0.0f } };

ActorData D_8080115C_chfactorysparkroom = {
    /*0x0*/ 0x343,
    /*0x2*/ 0x3ED,
    /*0x4*/ 0x883,
    /*0x6*/ 1,
    /*0x8*/ (void *)0x8011A220,
    /*0xC*/ _chswitch_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x8,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chfactorysparkroom_actor3ED_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8008,
    /*0x3E*/ 0x2C12,
    /*0x40*/ chfactorysparkroom_actor3ED_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

void chfactorysparkroom_init(Actor *actor) {
    Prop *props[16];
    Struct_chfactorysparkroom_Spark *sparks;
    s32 pad;
    f32 pos[3];
    u32 i;

    sparks = (Struct_chfactorysparkroom_Spark *)actor_getAdditionalMem(actor, 0);
    actor->unk6C_0 = _gccubesearch_findPropsByActorId(0x299, props, 0x10);
    for (i = 0; i < actor->unk6C_0; i++) {
        sparks[i].lightRange[0] = _gspropctrl_getPosition(props[i]) * 10.0f;
        sparks[i].lightRange[1] = _gspropctrl_getPosition(props[i]) * 20.0f;
        _nodeprop_getPosition(props[i], pos);
        sparks[i].splineIndex = _glsplinefind_getIndexAtPosition(pos);
    }
    SOUND_HANDLE(actor) = _subaddieaudioloop_setActive(SOUND_HANDLE(actor), actor->position, 0, D_80801070_chfactorysparkroom, actor->unk70_0);
}

void chfactorysparkroom_update(Actor *actor) {
    f32 nearestPosition[3];
    Struct_chfactorysparkroom_Mem *mem;
    u32 i;
    f32 nearestDistance;
    f32 sparkPosition[3];
    f32 playerPosition[3];
    f32 temp; /* progress along the spline, then distance to the player */
    Struct_chfactorysparkroom_Spark *spark;
    Struct_chfactorysparkroom_Color minColor;
    Struct_chfactorysparkroom_Color maxColor;
    s32 color[3];
    f32 lightPosition[3];

    nearestDistance = 10000000.0f;
    mem = actor_getAdditionalMem(actor, 0);
    for (i = 0, spark = mem->sparks; i < actor->unk6C_0; i++, spark++) {
        if (spark->travelTime == 0.0f) {
            if (timer_reachedZero_dupe(&spark->waitTime) && (s32)actor->actorData[7] < 4) {
                chfactorysparkroom_startSpark(actor, i);
            }
        } else if (timer_reachedZero_dupe(&spark->travelTime)) {
            chfactorysparkroom_resetSpark(actor, i);
        } else {
            temp = ml_map_f(spark->travelTime, spark->waitTime, 0.0f, spark->start, spark->end);
            minColor = D_8080107C_chfactorysparkroom;
            maxColor = D_80801088_chfactorysparkroom;
            character_getCoords(character_getActiveIndex(), playerPosition);
            spline_getPointAtProgress(spline_get(spark->splineIndex), temp, sparkPosition);
            temp = ml_get_dist_sq_horiz_vec3f(playerPosition, sparkPosition);
            if (temp < nearestDistance) {
                nearestDistance = temp;
                ml_vec3f_copy(nearestPosition, sparkPosition);
            }
            sparkPosition[1] += 50.0f;
            ml_lerpColor(color, minColor.rgb, maxColor.rgb, rand_f() * 0.2f + 0.8f);
            light_setColors(spark->light, color);
            light_setPosition(spark->light, sparkPosition);
        }
    }
    if (nearestDistance < 10000000.0f) {
        SOUND_HANDLE(actor) = _subaddieaudioloop_setActive(SOUND_HANDLE(actor), nearestPosition, 1, D_80801060_chfactorysparkroom, actor->unk70_0);
    } else {
        SOUND_HANDLE(actor) = _subaddieaudioloop_setActive(SOUND_HANDLE(actor), nearestPosition, 0, D_80801060_chfactorysparkroom, actor->unk70_0);
    }
    if (actor->unk54 == 0.0f) {
        if (((character_getWallFlags(character_getActiveIndex()) & 0x08000000) || (character_getFloorProperties(character_getActiveIndex()) & 0x08000000)) && character_isStable(character_getActiveIndex())) {
            character_getCoords(character_getActiveIndex(), actor->position);
            func_800F796C(character_getActiveIndex(), 3);
            _chelectricfence_spawnSpark(actor, actor->position);
            rumble_playEven(0, 5.0f, actor->unk74_7 / 10.0f);
            actor->unk54 = actor->unk74_7 / 10.0f;
            ml_vec3f_copy(lightPosition, actor->position);
            lightPosition[1] += 500.0f;
            chfactorysparkroom_initLights(actor, lightPosition);
        }
    } else if (timer_reachedZero_dupe(&actor->unk54)) {
        chfactorysparkroom_freeLights(actor);
        _subaddieaudioloop_freeActorSource(actor);
    } else {
        _subaddieaudioloop_update(actor, actor->position, 1, (u32 *)D_80801070_chfactorysparkroom);
        if (actor->unk54 < actor->unk74_7 / 10.0f * 0.3f) {
            chfactorysparkroom_updateLightColor(actor, ml_map_f(actor->unk54, 0.0f, actor->unk74_7 / 10.0f * 0.3f, 0.0f, 1.0f));
        }
    }
}

void chfactorysparkroom_initLights(Actor *actor, f32 *position) {
    Struct_chfactorysparkroom_Mem *mem;
    Struct_chfactorysparkroom_Color color = D_80801094_chfactorysparkroom;
    s32 i;

    mem = actor_getAdditionalMem(actor, 0);
    ml_vec3f_copy(D_808010D8_chfactorysparkroom, position);
    for (i = 0; i < 4; i++) {
        mem->lights[i] = light_createNew();
        light_setPosition(mem->lights[i], D_808010A8_chfactorysparkroom[i]);
        light_setRange(mem->lights[i], D_808010A0_chfactorysparkroom);
        light_setFlags(mem->lights[i], 3);
        light_setEnabled(mem->lights[i], 3);
        light_setColors(mem->lights[i], color.rgb);
    }
}

void chfactorysparkroom_updateLightColor(Actor *actor, f32 brightness) {
    Struct_chfactorysparkroom_Color minColor = D_808010E4_chfactorysparkroom;
    Struct_chfactorysparkroom_Color maxColor = D_808010F0_chfactorysparkroom;
    Struct_chfactorysparkroom_Mem *mem;
    s32 color[3];
    s32 i;

    mem = actor_getAdditionalMem(actor, 0);
    if (brightness > 0.5f) {
        brightness = rand_f() * 0.2f + 0.8f;
    } else {
        brightness *= 2.0f;
    }
    ml_lerpColor(color, minColor.rgb, maxColor.rgb, brightness);
    for (i = 0; i < 4; i++) {
        light_setColors(mem->lights[i], color);
    }
}

void chfactorysparkroom_freeLights(Actor *actor) {
    Struct_chfactorysparkroom_Mem *mem;
    s32 i;

    mem = actor_getAdditionalMem(actor, 0);
    for (i = 0; i < 4; i++) {
        light_free(mem->lights[i]);
        mem->lights[i] = 0;
    }
}

void chfactorysparkroom_actor413_draw(Actor *actor, GraphicsBuffers *arg1) {
    Struct_chfactorysparkroom_Spark *sparks;
    u32 i;
    f32 sparkPosition[3];
    f32 rotation[3];
    f32 progress;
    s32 model;
    f32 bonePosition[3];
    f32 boneRotation[3];
    f32 scale;

    sparks = ((Struct_chfactorysparkroom_Mem *)actor_getAdditionalMem(actor, 0))->sparks;
    for (i = 0; i < actor->unk6C_0; i++) {
        if (sparks[i].travelTime > 0.0f) {
            progress = ml_map_f(sparks[i].travelTime, sparks[i].waitTime, 0.0f, sparks[i].start, sparks[i].end);
            spline_getPointAtProgress(spline_get(sparks[i].splineIndex), progress, sparkPosition);
            camera_getCoords(rotation);
            ml_getYawBetweenIfDistinct(sparkPosition, rotation, &actor->rotation[1]);
            actor->scale = func_80013970(progress * 180.0f);
            if (actor->scale > 0.5f) {
                actor->scale = rand_f() * 0.2f + 0.8f;
            } else {
                actor->scale *= 2.0f;
            }
            rotation[0] = -90.0f;
            rotation[1] = actor->rotation[1] - 90.0f;
            rotation[2] = 0.0f;
            func_800DF830(1);
            modelRender_setAppendageVisibility(1, rand_iBounded(1, 5));
            modelRender_drawModelToBuffer(arg1, sparkPosition, rotation, actor->scale, NULL, actor_setSecondaryModel(actor->marker));
        }
    }
    if (actor->unk54 > actor->unk74_7 / 10.0f * 0.3f) {
        model = asset_load(0x6B9);
        for (i = 0; i < 10; i++) {
            character_getBodyPointPosition(character_getActiveIndex(), i, bonePosition);
            ml_getYawBetweenIfDistinct(actor->position, bonePosition, &boneRotation[1]);
            boneRotation[0] = ml_getPitchBetween(bonePosition, actor->position);
            boneRotation[1] -= 90.0f;
            boneRotation[2] = 0.0f;
            scale = ml_vec3f_distance(actor->position, bonePosition) / 100.0f;
            func_800DF830(1);
            modelRender_setAppendageVisibility(1, rand_iBounded(1, 5));
            modelRender_drawModelToBuffer(arg1, actor->position, boneRotation, scale, NULL, model);
        }
    }
}

void chfactorysparkroom_resetSpark(Actor *actor, s32 index) {
    Struct_chfactorysparkroom_Mem *mem = actor_getAdditionalMem(actor, 0);

    mem->sparks[index].waitTime = rand_fBounded(1.0f, 3.0f);
    mem->sparks[index].travelTime = 0.0f;
    light_free(mem->sparks[index].light);
    mem->sparks[index].light = 0;
    actor->actorData[7]--;
}

void chfactorysparkroom_startSpark(Actor *actor, s32 index) {
    Struct_chfactorysparkroom_Color color = D_808010FC_chfactorysparkroom;
    f32 position[3];
    Struct_chfactorysparkroom_Mem *mem = actor_getAdditionalMem(actor, 0);

    mem->sparks[index].travelTime = rand_fBounded(4.0f, 5.0f);
    mem->sparks[index].waitTime = mem->sparks[index].travelTime;
    if (rand_i() & 1) {
        mem->sparks[index].start = 0.0f;
        mem->sparks[index].end = 1.0f;
    } else {
        mem->sparks[index].start = 1.0f;
        mem->sparks[index].end = 0.0f;
    }
    spline_getPointAtProgress(spline_get(mem->sparks[index].splineIndex), mem->sparks[index].start, position);
    position[1] += 50.0f;
    if (mem->sparks[index].light == 0) {
        mem->sparks[index].light = light_createNew();
        light_setFlags(mem->sparks[index].light, 3);
    }
    light_setEnabled(mem->sparks[index].light, 1);
    light_setColors(mem->sparks[index].light, color.rgb);
    light_setPosition(mem->sparks[index].light, position);
    light_setRange(mem->sparks[index].light, mem->sparks[index].lightRange);
    actor->actorData[7]++;
}

void chfactorysparkroom_actor413_free(Actor *actor) {
    u32 var_s0;

    var_s0 = 0;
    if (actor->unk6C_0) {
        do {
            _subaddieaudioloop_freeSource(SOUND_HANDLE(actor));
            var_s0 += 1;
            SOUND_HANDLE(actor) = 0U;
        } while (var_s0 < actor->unk6C_0);
    }
}

s32 chfactorysparkroom_eventHandler(Actor *actor, s32 arg1, s32 arg2) {
    if (arg1 == 0x95) {
        chfactorysparkroom_resetSparks(actor);
        return 1;
    }
    return 0;
}

void chfactorysparkroom_resetSparks(Actor *actor) {
    Struct_chfactorysparkroom_Mem *mem;
    u32 i;

    mem = actor_getAdditionalMem(actor, 0);
    actor->actorData[7] = 0;
    actor->unk54 = 0.0f;
    for (i = 0; i < actor->unk6C_0; i++) {
        mem->sparks[i].light = 0;
        mem->sparks[i].waitTime = rand_fBounded(0.0f, 3.0f);
        mem->sparks[i].travelTime = 0.0f;
    }
    for (i = 0; i < 4; i++) {
        mem->lights[i] = 0;
    }
}

ActorData *chfactorysparkroom_actor413_getActorData(void) {
    return &D_80801108_chfactorysparkroom;
}

void chfactorysparkroom_actor3ED_init(Actor *actor) {
    _subaddiefade_setColorFromIndex(actor);
    actor_enableMarkerCollision(actor);
    _chswitch_initWithAnimation(actor, FLAG3_A2F_UNK);
}

s32 chfactorysparkroom_actor3ED_eventHandler(Actor *actor, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 7:
            if (flag_getValue(FLAG_1BD_UNK)) {
                if (!flag_getValue(FLAG_1BC_UNK)) {
                    flag_setValueTrue(FLAG3_A04_UNK);
                    _glcutDll_startCutscene(0x10D, 0x41);
                    return 1;
                }
                _chmrtannoy_playAlarmSound();
                _subaddiedialog_show(actor->marker, 0x1365, 7, actor->position, 0xA3);
                flag_setValueFalse(FLAG_1BD_UNK);
                func_80108B04(actor, 0);
                return 1;
            }
            if (!flag_getValue(FLAG_1BD_UNK) && !actor->unk74_30) {
                actor->unk74_30 = TRUE;
                _chmrtannoy_playAlarmSound();
                _subaddiedialog_show(actor->marker, 0x133C, 7, actor->position, 0xA3);
            }
            return 1;
        case 0x3D: {
            Struct_chfactorysparkroom_pos pos = D_80801150_chfactorysparkroom;

            func_80108528(0x47C, pos.f, 0, &actor);
            return 1;
        }
        default:
            return _chswitch_actor33F_eventHandler(actor, arg1, arg2);
    }
}

ActorData *chfactorysparkroom_actor3ED_getActorData(void) {
    return &D_8080115C_chfactorysparkroom;
}
