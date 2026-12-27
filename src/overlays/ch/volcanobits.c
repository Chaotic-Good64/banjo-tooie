#include "common.h"

typedef struct {
    s32 cubeId;
    f32 timer;
    f32 height;
} Struct_chvolcanobits_Crack;

typedef struct {
    Struct_chvolcanobits_Crack cracks[8];
    s32 count;
    f32 unk64;
} Struct_chvolcanobits_Memory;

typedef struct {
    s16 unk0;
    s16 unk2;
} Struct_chvolcanobits_EventArg;

typedef union {
    s32 word;
    s16 half[2];
} Union_chvolcanobits_EventArg;

typedef struct {
    f32 duration;
    s16 unk4;
    s16 flag;
    s16 unk8;
    s16 padA;
} Struct_chvolcanobits_110C;

Actor *actorList_getFromMarker(ActorMarker *);
void *actor_getAdditionalMem(Actor *, u32);
void actor_mark_delete(Actor *);
void collectable_spawnItem(u32, s32, f32 *, u32, ActorMarker *);
s32 event_sendToActorByMarker(ActorMarker *, s32, s32);
s32 flag_getValue(s32);
void flag_setValueTrue(s32);
s32 light_createNew(void);
void light_setColors(s32, u32[3]);
void light_setPosition(s32, f32[3]);
s32 map_getCurrent(void);
f32 ml_normalizeAngle_f(f32);
void ml_vec3f_assign_value(f32[3], f32, f32, f32);
void ml_vec3f_clear(f32[3]);
void ml_vec3f_copy(f32[3], f32[3]);
void ml_vec3f_interpolate(f32 *, f32 *, f32 *, f32);
void ml_vec3s_to_vec3f(f32[3], s16[3]);
void modelRender_setAppendageVisibility(s32, s32);
f32 rand_fBounded(f32, f32);
int rand_percentChance(f32);
void rumble_play(s32, f32, f32, f32);
s32 sfxsource_freeSfxsourceByIndex(u8);
f32 time_getDelta(void);
s32 timer_reachedZero(f32 *);
s32 main_getFrameCountBits(s32);
s32 graphics_getWeatherEmitter(s32);
s32 func_800BABB8(s32, f32 *, f32 *, f32, s32 *);
s32 particleEmitter_spawnFromCommands(f32 *, f32 *, f32, s32, s32 *);
s32 mapModel_getSectionId(s32);
s32 mapModel_isInsideBounds(f32 *);
void light_free(s32);
void light_setNearFar(s32, f32, f32);
s32 func_800CBC3C(f32 *);
void gcbound_getRandomPoint(s32, f32[3]);
void meter_startAirDrain(s32);
void meter_stopAirDrain();
void camShake_setDefaults(s32);
void camShake_setStrength(s32, f32);
void camShake_rampStrength(s32, f32, f32);
s32 camShake_new(s32);
f32 ml_mapEaseInOut_f(f32, f32, f32, f32, f32);
void ml_scaleColor(u32 *, u32 *, f32);
void *event_getPointerArg(void);
s32 actor_preDraw(Actor *);
void func_80101FDC(Actor *, u32);
void actor_setScale(Actor *, f32);
void func_80103110(Actor *, u32);
Actor *func_80108528(s32, f32 *, s32, Actor **);
void func_80108B04(Actor *, u32);
s32 actor_updateMovement(Actor *, s32);
void _capod_entrypoint_13(ActorMarker *, ActorMarker *, s32, s32);
void _chexploder_queueAtPosition(void *, void *, u32);
void _chexploder_setVelocityRange(Actor *, f32, f32);
s32 _chlightfader_updateLight(s32, f32, s32);
s32 _chswitch_initWithAnimation(Actor *, s32);
void _chswitch_entrypoint_9(Actor *);
s32 _chswitch_actor33F_eventHandler(Actor *, s32, s32);
s32 *_fxgenlist_getExplosionCommands(void);
s32 _gccubesearch_findPropsByActorId(s32, Prop **, s32);
s32 _glcutDll_isCutsceneActive(u32);
void _glid_applyRangeCallbacks(s32, s32, void *, ActorMarker *);
void _subaddieaudioloop_setVolume(Actor *, s32);
s32 _subaddieaudioloop_update(Actor *, f32 *, u32, u32 *);
void _subaddieaudioquick_playSound(Actor *, f32 *, s32 *);
void _subaddiefade_startFadeOut(Actor *);
s32 _subaddiefind_linkActorByVariant(Actor *, s32, s32);

void chvolcanobits_updateLight(Actor *actor);
void chvolcanobits_updateSound(Actor *actor);
void chvolcanobits_updateSegment(Actor *actor);
void chvolcanobits_setVertexCallback(Actor *actor);
Struct_chvolcanobits_110C *chvolcanobits_getSegmentData(Actor *actor);
void _chvolcanobits_updateVertexPositions(s32, Vtx *, Vtx *, s32, ActorMarker *);

void chvolcanobits_actor424_update(Actor *actor);
void func_80105834(Actor *);
void func_80101870(Actor *, GraphicsBuffers *);
void chvolcanobits_actor424_free(Actor *actor);
void chvolcanobits_actor424_init(Actor *actor);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chvolcanobits_actor424_eventHandler(Actor *actor, s32 event, Union_chvolcanobits_EventArg arg2);
void chvolcanobits_actor425_update(Actor *actor);
void chvolcanobits_actor425_free(Actor *actor);
void *func_80108ED0();
void chvolcanobits_actor425_init(Actor *actor);
s32 chvolcanobits_actor425_eventHandler(Actor *actor, s32 event, Struct_chvolcanobits_EventArg arg2);
extern u8 D_8011A270[];
void _chswitch_update(Actor *);
void actor_drawWithOnscreenEvent(Actor *, GraphicsBuffers *);
void chvolcanobits_actor429_init(Actor *actor);
s32 chvolcanobits_actor429_eventHandler(Actor *actor, s32 event, s32 arg2);
void chvolcanobits_actor42A_update(Actor *actor);
void func_8010A730(Actor *, GraphicsBuffers *);
void chvolcanobits_actor42A_init(Actor *actor);
s32 chvolcanobits_actor42A_eventHandler(Actor *actor, s32 event, Struct_chvolcanobits_EventArg arg2);

u32 D_80801100_chvolcanobits[3] = { 255, 255, 255 };

Struct_chvolcanobits_110C D_8080110C_chvolcanobits[6] = {
    { 4.0f, 600, 796, 0, 0 },
    { 5.0f, 900, 797, 3, 0 },
    { 5.0f, 950, 798, 6, 0 },
    { 3.0f, 500, 799, 9, 0 },
    { 5.0f, 950, 800, 11, 0 },
    { 5.0f, 900, 801, 15, 0 },
};

ActorData D_80801154_chvolcanobits = {
    /*0x0*/ 0x336,
    /*0x2*/ 0x424,
    /*0x4*/ 0,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chvolcanobits_actor424_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0,
    /*0x28*/ chvolcanobits_actor424_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0x68,
    /*0x32*/ 0,
    /*0x34*/ chvolcanobits_actor424_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x602,
    /*0x40*/ chvolcanobits_actor424_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_8080119C_chvolcanobits = {
    /*0x0*/ 0x337,
    /*0x2*/ 0x425,
    /*0x4*/ 0x7BB,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chvolcanobits_actor425_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0,
    /*0x28*/ chvolcanobits_actor425_free,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chvolcanobits_actor425_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x4402,
    /*0x40*/ chvolcanobits_actor425_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_808011E4_chvolcanobits = {
    /*0x0*/ 0x343,
    /*0x2*/ 0x429,
    /*0x4*/ 0x945,
    /*0x6*/ 1,
    /*0x8*/ D_8011A270,
    /*0xC*/ _chswitch_update,
    /*0x10*/ func_80105834,
    /*0x14*/ actor_drawWithOnscreenEvent,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x4000,
    /*0x26*/ 0x80C,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chvolcanobits_actor429_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8008,
    /*0x3E*/ 0x2C12,
    /*0x40*/ chvolcanobits_actor429_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_8080122C_chvolcanobits = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x42A,
    /*0x4*/ 0,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chvolcanobits_actor42A_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_8010A730,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x4,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0xC,
    /*0x32*/ 0,
    /*0x34*/ chvolcanobits_actor42A_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0xE02,
    /*0x40*/ chvolcanobits_actor42A_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

u32 D_80801274_chvolcanobits[5] = { 0x00130483, 0x000E0040, 0x00590019, 0x00180014, 0x00000000 };
s32 D_80801288_chvolcanobits[5] = { 0x00130413, 0x000D008C, 0x00A60001, 0x03200FA0, 0x00000000 };
s32 D_8080129C_chvolcanobits[4] = { 0x00130413, 0x000A0119, 0x00180002, 0x00000000 };

s32 D_808012AC_chvolcanobits[16] = {
    0x001D09DD, 0x00161200, 0x00320002, 0x00150000, 0x00CC0022, 0x01CC0200, 0x004C0066, 0x002B0099,
    0x00CC001B, 0x012C012C, 0x00180000, 0x00001900, 0x19000017, 0x00800020, 0xFF800080, 0x011A0000,
};

u32 D_808012EC_chvolcanobits[4] = { 0x001304A9, 0x001655F0, 0x00020000, 0x00000000 };

ActorData* chvolcanobits_actor424_getActorData()
{
    return &D_80801154_chvolcanobits;
}
ActorData* chvolcanobits_actor425_getActorData()
{
    return &D_8080119C_chvolcanobits;
}
ActorData* chvolcanobits_actor429_getActorData()
{
    return &D_808011E4_chvolcanobits;
}
ActorData* chvolcanobits_actor42A_getActorData()
{
    return &D_8080122C_chvolcanobits;
}

void chvolcanobits_actor424_init(Actor *actor) {
    Prop *props[8];
    Struct_chvolcanobits_Memory *mem = actor_getAdditionalMem(actor, 0);
    s32 cnt;
    s32 i;
    s32 id;
    f32 pos[3];

    cnt = _gccubesearch_findPropsByActorId(0x154, props, 8);
    mem->count = 0;
    for (i = 0; i < cnt; i++) {
        ml_vec3s_to_vec3f(pos, (s16 *)props[i]);
        id = func_800CBC3C(pos);
        if (id != -1) {
            mem->cracks[mem->count].height = pos[1];
            mem->cracks[mem->count].timer = rand_fBounded(3.0f, 5.0f);
            mem->cracks[mem->count].cubeId = id;
            mem->count++;
        }
    }
    mem->unk64 = 6.4f;
}

void chvolcanobits_actor424_update(Actor *actor) {
    Struct_chvolcanobits_Memory *mem = actor_getAdditionalMem(actor, 0);
    s32 i;

    for (i = 0; i < mem->count; i++) {
        if (timer_reachedZero(&mem->cracks[i].timer)) {
            Struct_chvolcanobits_EventArg arg;

            arg.unk0 = i;
            arg.unk2 = 0;
            func_80108B04(actor, *(s32 *)&arg);
        }
    }
    _subaddieaudioloop_update(actor, NULL, 1, D_80801274_chvolcanobits);
    switch (map_getCurrent()) {
        case 0x129:
            if (_glcutDll_isCutsceneActive(0x70) && timer_reachedZero(&mem->unk64)) {
                Struct_chvolcanobits_EventArg arg;

                arg.unk0 = -1;
                arg.unk2 = 1;
                func_80108B04(actor, *(s32 *)&arg);
            }
            break;
        case 0x133:
            break;
    }
}

s32 chvolcanobits_actor424_eventHandler(Actor *actor, s32 event, Union_chvolcanobits_EventArg arg2) {
    Struct_chvolcanobits_Memory *mem;
    Actor *rock;
    f32 pos[3];
    s32 index;

    mem = actor_getAdditionalMem(actor, 0);
    switch (event) {
        case 0x3D:
            switch (arg2.half[1]) {
                case 0:
                    index = arg2.half[0];
                    gcbound_getRandomPoint(mem->cracks[index].cubeId, pos);
                    pos[1] = mem->cracks[index].height;
                    mem->cracks[index].timer = rand_fBounded(3.0f, 5.0f);
                    rock = func_80108528(0x425, pos, 0, &actor);
                    ml_vec3f_assign_value(&rock->actorDataf[4], rand_fBounded(-200.0f, 200.0f), rand_fBounded(600.0f, 1200.0f), rand_fBounded(-200.0f, 200.0f));
                    actor_setScale(rock, rand_fBounded(0.8f, 1.2f));
                    rock->unk54 = (rand_percentChance(0.5f) ? 1.0f : -1.0f) * rand_fBounded(100.0f, 200.0f);
                    rock->unk50 = (rand_percentChance(0.5f) ? 1.0f : -1.0f) * rand_fBounded(60.0f, 120.0f);
                    rock->unk64_20 = rand_percentChance(0.6f);
                    rock->unk58 = rand_fBounded(0.8f, 1.2f);
                    break;
                case 1:
                    ml_vec3f_assign_value(pos, 250.0f, -815.0f, -400.0f);
                    rock = func_80108528(0x425, pos, 0, &actor);
                    ml_vec3f_assign_value(&rock->actorDataf[4], 0.0f, 1200.0f, 0.0f);
                    actor_setScale(rock, rand_fBounded(0.8f, 1.2f));
                    rock->unk54 = (rand_percentChance(0.5f) ? 1.0f : -1.0f) * rand_fBounded(100.0f, 200.0f);
                    rock->unk50 = (rand_percentChance(0.5f) ? 1.0f : -1.0f) * rand_fBounded(60.0f, 120.0f);
                    rock->unk64_20 = TRUE;
                    rock->unk64_19 = TRUE;
                    rock->unk58 = 2.0f;
                    break;
            }
            break;
        case 0x95:
            if (map_getCurrent() == 0x133) {
                meter_startAirDrain(5);
                actor->unk64_20 = TRUE;
            }
            break;
        default:
            return 0;
    }
    return 1;
}

void chvolcanobits_actor424_free(Actor *actor) {
    if (actor->unk64_20) {
        meter_stopAirDrain();
        actor->unk64_20 = FALSE;
    }
}

void chvolcanobits_actor425_init(Actor *actor) {
}

void chvolcanobits_actor425_update(Actor *actor) {
    f32 dt;
    f32 pos[3];
    s32 emitter;

    dt = time_getDelta();
    actor->rotation[1] = ml_normalizeAngle_f(actor->rotation[1] + actor->unk54 * dt);
    actor->rotation[0] = ml_normalizeAngle_f(actor->rotation[0] + actor->unk50 * dt);
    if (actor->unk70_10 == 1) {
        if (!mapModel_isInsideBounds(actor->position) && actor->actorDataf[5] < 0.0f) {
            actor_mark_delete(actor);
            return;
        }
        actor->actorDataf[5] -= dt * 800.0f;
        chvolcanobits_updateLight(actor);
        if ((actor_updateMovement(actor, 0x400007) & 0x20) || (actor->unk64_20 && timer_reachedZero(&actor->unk58))) {
            light_setNearFar(actor->actorData[0], 400.0f, 1000.0f);
            light_setColors(actor->actorData[0], D_80801100_chvolcanobits);
            actor->actorData[0] = _chlightfader_updateLight(actor->actorData[0], 1.8f, 2);
            particleEmitter_spawnFromCommands(actor->position, NULL, 1.0f, 1, _fxgenlist_getExplosionCommands());
            _subaddieaudioquick_playSound(actor, actor->position, actor->unk64_19 ? D_8080129C_chvolcanobits : D_80801288_chvolcanobits);
            ml_vec3f_copy(pos, actor->position);
            pos[1] -= actor->scale * 10.0f;
            _chexploder_queueAtPosition(actor, pos, 0x1C);
            func_80101FDC(actor, 2);
        }
        if (!main_getFrameCountBits(1)) {
            emitter = graphics_getWeatherEmitter(0x18);
            func_800BABB8(emitter, actor->position, NULL, 1.0f, D_808012AC_chvolcanobits);
        }
    }
}

void chvolcanobits_actor425_free(Actor *actor) {
    if ((s32)actor->actorData[0] != 0) {
        light_free(actor->actorData[0]);
        actor->actorData[0] = 0;
    }
}

s32 chvolcanobits_actor425_eventHandler(Actor *actor, s32 event, Struct_chvolcanobits_EventArg arg2) {
    Actor *exploder;

    if (event == 0x90) {
        exploder = actorList_getFromMarker(event_getPointerArg());
        _chexploder_setVelocityRange(exploder, 1200.0f, 1400.0f);
        _subaddiefade_startFadeOut(exploder);
        return 1;
    }
    if (event == 0x95) {
        actor->actorData[0] = 0;
        return 1;
    }
    return 0;
}

void chvolcanobits_updateLight(Actor *actor) {
    u32 color[3];

    if ((s32)actor->actorData[0] == 0) {
        actor->actorData[0] = light_createNew();
        light_setNearFar(actor->actorData[0], 200.0f, 800.0f);
    }
    light_setPosition(actor->actorData[0], actor->position);
    ml_scaleColor(color, D_80801100_chvolcanobits, rand_fBounded(0.8f, 1.0f));
    light_setColors(actor->actorData[0], color);
}

void chvolcanobits_actor429_init(Actor *actor) {
    Struct_chvolcanobits_110C *info;

    info = chvolcanobits_getSegmentData(actor);
    _subaddiefind_linkActorByVariant(actor, 0x42A, actor->unk74_7);
    _chswitch_initWithAnimation(actor, info->flag);
    _chswitch_entrypoint_9(actor);
}

s32 chvolcanobits_actor429_eventHandler(Actor *actor, s32 event, s32 arg2) {
    s32 idx;
    s32 i;

    switch (event) {
        case 7:
            if (actor->unk74_7 == 0x37) {
                collectable_spawnItem(0x3E, 1, NULL, 1, NULL);
            }
            event_sendToActorByMarker(actor->unk3C, 0xA, 0);
            break;
        case 0x1F:
            idx = actor->unk74_7 - 0x32;
            actor_preDraw(actor);
            for (i = 0; i < 6; i++) {
                modelRender_setAppendageVisibility(i + 1, idx == i);
            }
            break;
        default:
            return _chswitch_actor33F_eventHandler(actor, event, arg2);
    }
    return 1;
}

void chvolcanobits_actor42A_init(Actor *actor) {
    ml_vec3f_copy(actor_getAdditionalMem(actor, 0), actor->position);
}

void chvolcanobits_actor42A_update(Actor *actor) {
    Struct_chvolcanobits_110C *info;
    s32 done;

    info = chvolcanobits_getSegmentData(actor);
    switch (actor->unk70_10) {
        case 1:
        case 3:
            if (--actor->unk79_4 == 0) {
                func_80103110(actor, 0);
            }
            break;
        case 2:
            done = timer_reachedZero(&actor->unk58);
            ml_vec3f_interpolate(actor->position, &actor->actorDataf[4], actor->actorDataf, ml_mapEaseInOut_f(actor->unk58, 0.0f, info->duration, 1.0f, 0.0f));
            if (actor->unk3C != NULL) {
                actorList_getFromMarker(actor->unk3C)->position[1] = actor->position[1] + actor->unk54;
            }
            if (done) {
                flag_setValueTrue(info->flag);
                actor->unk79_4 = 2;
                func_80101FDC(actor, 3);
                sfxsource_freeSfxsourceByIndex(actor->unk5F);
                actor->unk5F = 0;
            } else {
                chvolcanobits_updateSound(actor);
            }
            break;
    }
    chvolcanobits_setVertexCallback(actor);
}

s32 chvolcanobits_actor42A_eventHandler(Actor *actor, s32 event, Struct_chvolcanobits_EventArg arg2) {
    Struct_chvolcanobits_110C *info;
    s32 sfx;

    if (event == 0xA) {
        info = chvolcanobits_getSegmentData(actor);
        sfx = camShake_new(0);
        camShake_setDefaults(sfx);
        camShake_setStrength(sfx, 5.0f);
        camShake_rampStrength(sfx, -5.0f, info->duration * 0.95f);
        rumble_play(0, 3.0f, 1.0f, info->duration * 0.95f);
        func_80101FDC(actor, 2);
        func_80103110(actor, 1);
        actor->unk58 = info->duration;
        if (info->unk8 != -1) {
            _capod_entrypoint_13(actor->marker, NULL, info->unk8, 0x10);
        }
        return 1;
    }
    if (event == 0x95) {
        chvolcanobits_updateSegment(actor);
        return 1;
    }
    return 0;
}

void chvolcanobits_updateSound(Actor *actor) {
    if (_subaddieaudioloop_update(actor, actor_getAdditionalMem(actor, 0), 1, D_808012EC_chvolcanobits)) {
        _subaddieaudioloop_setVolume(actor, ml_mapEaseInOut_f(actor->unk58, 0.0f, chvolcanobits_getSegmentData(actor)->duration * 0.6f, 32767.0f, 22000.0f));
    }
}

void chvolcanobits_updateVertexPositions(s32 arg0, Vtx *src, Vtx *dst, s32 count, ActorMarker *marker) {
    Actor *actor;
    Vtx *end;
    s32 i;

    actor = actorList_getFromMarker(marker);
    for (end = dst + count; dst < end; dst++, src++) {
        for (i = 0; i < 3; i++) {
            dst->v.ob[i] = src->v.ob[i] + actor->position[i];
        }
    }
}

void chvolcanobits_updateSegment(Actor *actor) {
    Struct_chvolcanobits_110C *info;
    Actor *child;

    info = chvolcanobits_getSegmentData(actor);
    child = NULL;
    _subaddiefind_linkActorByVariant(actor, 0x429, actor->unk74_7 + 1);
    ml_vec3f_clear(actor->position);
    ml_vec3f_clear(&actor->actorDataf[0]);
    ml_vec3f_clear(&actor->actorDataf[4]);
    actor->actorDataf[5] -= info->unk4;
    if (actor->unk3C != NULL) {
        child = actorList_getFromMarker(actor->unk3C);
    }
    if (child != NULL) {
        actor->unk54 = child->position[1] - actor->position[1];
    }
    if (flag_getValue(info->flag)) {
        ml_vec3f_copy(actor->position, &actor->actorDataf[0]);
        func_80101FDC(actor, 3);
        actor_mark_delete(actor);
    } else {
        ml_vec3f_copy(actor->position, &actor->actorDataf[4]);
        func_80101FDC(actor, 1);
        func_80103110(actor, 1);
        actor->unk79_4 = 2;
    }
    if (child != NULL) {
        child->position[1] = actor->position[1] + actor->unk54;
    }
    actor->unk5F = 0;
    chvolcanobits_setVertexCallback(actor);
}

void chvolcanobits_setVertexCallback(Actor *actor) {
    s32 model;

    model = mapModel_getSectionId(0);
    if (model != 0) {
        _glid_applyRangeCallbacks(model, actor->unk74_7 - 0x31, _chvolcanobits_updateVertexPositions, actor->marker);
    }
}

Struct_chvolcanobits_110C *chvolcanobits_getSegmentData(Actor *actor) {
    s32 index = actor->unk74_7 - 0x32;

    return &D_8080110C_chvolcanobits[index];
}
