#include "common.h"
#include "gameflags.h"

typedef struct {
    /* 0x00 */ u8 unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 unk8[3];
    /* 0x14 */ f32 unk14[3];
} Struct_chrainbow_440;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} Struct_chrainbow_EB4;

Actor *_subaddiefind_findActorByPropId(s32 propId, s32);
Actor *actorList_getFromMarker(ActorMarker *);
f32 func_800138D0(f32);
f32 actor_getModelRadius(Actor *);
f32 actor_getModelHeight(Actor *);
f32 ml_mapNormal_f(f32, f32, f32);
f32 ml_map_f(f32, f32, f32, f32, f32);
f32 rand_f(void);
s32 _chrainbow_updateVertexAlpha();
s32 _subaddiefind_findActorsByPropId(s32, Actor **, s32);
s32 event_sendToActorByMarker(ActorMarker *, s32, s32);
s32 event_sendToActorsOfType(s32, s32, s32);
s32 flag_getValue(s32);
s32 func_800B53A4(s32);
s32 graphics_getRainEmitter(void);
s32 actor_getGlidOwner(Actor *);
s32 rand_iBounded(s32, s32);
s32 timer_reachedValueInc(f32 *, f32);
u32 *actor_resizeAdditionalMem(Actor *, u32, u32);
void *actor_getAdditionalMem(Actor *, u32);
void _capod_entrypoint_13(ActorMarker *, ActorMarker *, u32, u32);
void _capod_entrypoint_14(void);
void _chglowbo_queueSpawn(void);
void _fxrain_start(s32);
void _fxrain_stop(s32);
void _glid_applyRangeCallbacks(s32, s32, void *, ActorMarker *);
void _subaddieDll_updateMarkerTransform(Actor *);
void _subaddieDll_entrypoint_4(Actor *, u32);
void flag_setValueFalse(s32);
void flag_setValueTrue(s32);
void graphics_drawViewportColorOverlay(GraphicsBuffers *, s32, void *);
void particleEmitter_setAsset(s32, s32);
void func_800BABB8(s32, f32 *, f32 *, f32, void *);
void ml_setVectorFromAngles(f32 *, f32, f32, f32);
void func_80101870(Actor *, GraphicsBuffers *);
void func_80101FDC(Actor *, u32);
void func_80103110(Actor *, u32);
void actor_enableMarkerCollision(Actor *);
void ml_vec3f_add(f32 *, f32 *);
void ml_vec3f_clear(f32 *);
void ml_vec3f_copy(f32 *, f32 *);
void ml_vec3f_getVecFromYaw(f32 *, f32, f32);
void ml_vec3f_sum(f32 *, f32 *, f32 *);

void chrainbow_setState(Actor *, s32);
void chrainbow_initSegments(Actor *);
void chrainbow_spawnParticle(f32 *, s32);
void chrainbow_updateSegments(Actor *);
void chrainbow_updateState(Actor *);

void chrainbow_update(Actor *actor);
void func_80105834(Actor *);
void chrainbow_draw(Actor *actor, GraphicsBuffers *arg1);
void *func_80108ED0();
void chrainbow_init(Actor *arg0);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chrainbow_eventHandler(Actor *actor, s32 event, s32 arg2);

s16 D_80800FD0_chrainbow[26] = {
    0x0016, 0x1204, 0x001B, 0xFE70, 0xFDA8, 0x0022, 0x0033, 0x004C,
    0x0000, 0x0000, 0x0015, 0x0000, 0x0099, 0x002B, 0x004C, 0x0099,
    0x002F, 0x0080, 0x0080, 0x0000, 0x0033, 0x0033, 0x0000, 0x00C0,
    0x011A, 0x0000,
};

Struct_chrainbow_EB4 D_80801004_chrainbow = { 0, 0, 0 };

ActorData D_80801010_chrainbow = {
    /*0x0*/ 0x165,
    /*0x2*/ 0x40E,
    /*0x4*/ 0x8CE,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chrainbow_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chrainbow_draw,
    /*0x18*/ 0,
    /*0x1A*/ 0x4E20,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x2,
    /*0x26*/ 0x1000,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chrainbow_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x402,
    /*0x40*/ chrainbow_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

void chrainbow_init(Actor *arg0) {
    chrainbow_setState(arg0, flag_getValue(FLAG_1E1_PHYSICAL_CCL_RainbowSpawned) ? 0xD : 1);
}

void chrainbow_update(Actor *actor) {
    switch (actor->unk70_10) {
    case 1:
        if (actor_getGlidOwner(actor)) {
            func_80103110(actor, 0);
        }
        break;
    case 2:
        if (flag_getValue(FLAG3_9DE_UNK)) {
            chrainbow_setState(actor, 3);
        }
        break;
    case 3:
        if (timer_reachedValueInc(&actor->unk58, 5.0f)) {
            chrainbow_setState(actor, 4);
        }
        break;
    case 4:
        if (timer_reachedValueInc(&actor->unk58, 6.5f)) {
            chrainbow_setState(actor, 5);
        }
        actor->actorDataf[7] = ml_map_f(actor->unk58, 5.0f, 6.5f, 0.0f, 1.0f);
        break;
    case 5:
        if (timer_reachedValueInc(&actor->unk58, 10.5f)) {
            chrainbow_setState(actor, 6);
        }
        break;
    case 6:
        if (timer_reachedValueInc(&actor->unk58, 13.5f)) {
            chrainbow_setState(actor, 7);
        }
        break;
    case 8:
        if (timer_reachedValueInc(&actor->unk58, 18.5f)) {
            chrainbow_setState(actor, 9);
        }
        break;
    case 12:
        if (timer_reachedValueInc(&actor->unk58, 20.5f)) {
            chrainbow_setState(actor, 13);
        }
        actor->actorDataf[7] = ml_map_f(actor->unk58, 18.5f, 20.5f, 1.0f, 0.0f);
        break;
    case 13:
        if (actor_getGlidOwner(actor) && !actor->unk64_20) {
            actor->unk64_20 = TRUE;
            _glid_applyRangeCallbacks(actor_getGlidOwner(actor), 1, _chrainbow_updateVertexAlpha, actor->marker);
        }
        break;
    }
    chrainbow_updateSegments(actor);
    if (actor_getGlidOwner(actor)) {
        _glid_applyRangeCallbacks(actor_getGlidOwner(actor), 1, (void *)&_chrainbow_updateVertexAlpha, actor->marker);
    }
}

void chrainbow_setState(Actor *actor, s32 state) {
    switch (state) {
    case 1:
        func_80103110(actor, 0);
        actor->unk64_20 = FALSE;
        actor->unk64_16 = FALSE;
        actor->actorDataf[7] = actor->unk58 = 0.0f;
        break;
    case 2:
        chrainbow_initSegments(actor);
        flag_setValueFalse(FLAG3_9DF_UNK);
        break;
    case 3:
        event_sendToActorsOfType(0x2B0, 0xBB, 12);
        _capod_entrypoint_13(actor->marker, actor->marker, 9, 0x810);
        actor->unk58 = 0.0f;
        break;
    case 4:
        _fxrain_start(graphics_getRainEmitter());
        _chglowbo_queueSpawn();
        flag_setValueTrue(FLAG_580_MAGIC_RAIN_DANCE);
        break;
    case 8:
        actor->unk64_16 = TRUE;
        actor->actorDataf[7] = 1.0f;
        _capod_entrypoint_13(actor->marker, actor->marker, 12, 0x4810);
        _subaddieDll_updateMarkerTransform(actor);
        break;
    case 12:
        actor->unk58 = 18.5f;
        _capod_entrypoint_13(actor->marker, actor->marker, 0x5A, 0x2810);
        break;
    case 13:
        _fxrain_stop(graphics_getRainEmitter());
        flag_setValueFalse(FLAG3_9DE_UNK);
        flag_setValueTrue(FLAG3_9DF_UNK);
        flag_setValueTrue(FLAG_1E1_PHYSICAL_CCL_RainbowSpawned);
        actor_resizeAdditionalMem(actor, 0, 0);
        _subaddieDll_updateMarkerTransform(actor);
        actor_enableMarkerCollision(actor);
        actor->unk64_20 = FALSE;
        actor->actorDataf[7] = 0.0f;
        actor->unk58 = 20.5f;
        func_80103110(actor, 0);
        break;
    }
    func_80101FDC(actor, state);
}

void chrainbow_initSegments(Actor *arg0) {
    Struct_chrainbow_440 *mem;
    s32 i;
    f32 sp84[3];
    f32 sp78[3];

    mem = (Struct_chrainbow_440 *) actor_resizeAdditionalMem(arg0, 0, 6 * sizeof(Struct_chrainbow_440));
    for (i = 0; i < 6; i++) {
        mem[i].unk0 = 1;
        ml_vec3f_clear(mem[i].unk8);
        mem[i].unk4 = 0.0f;
        ml_setVectorFromAngles(sp84, arg0->rotation[0], arg0->rotation[1] - 90.0f, actor_getModelRadius(arg0));
        sp78[0] = arg0->position[0] + sp84[0];
        sp78[1] = arg0->position[1] - actor_getModelHeight(arg0);
        sp78[2] = arg0->position[2] + sp84[2];
        ml_setVectorFromAngles(sp84, arg0->rotation[0], arg0->rotation[1] - 180.0f, arg0->scale * 800.0f * (i / 5.0f));
        ml_vec3f_sum(mem[i].unk14, sp78, sp84);
    }
}

void chrainbow_spawnParticle(f32 *position, s32 color) {
    s32 emitter = func_800B53A4(1);

    particleEmitter_setAsset(emitter, color + 0x9DF);
    func_800BABB8(emitter, position, NULL, 1.0f, D_80800FD0_chrainbow);
}

void chrainbow_spawnSegmentParticles(Actor *actor, f32 arg1, s32 count) {
    f32 offset[3];
    f32 center[3];
    f32 position[3];
    f32 along;
    f32 height;
    f32 temp;
    s32 i;
    s32 color;

    for (i = 0; i < count; i++) {
        along = ml_mapNormal_f(rand_f(), 1.0f, arg1);
        color = rand_iBounded(0, 6);
        temp = actor_getModelRadius(actor);
        ml_setVectorFromAngles(offset, actor->rotation[0], actor->rotation[1] - 90.0f, temp);
        center[0] = actor->position[0] + ml_mapNormal_f(along, -offset[0], offset[0]);
        height = actor_getModelHeight(actor);
        temp = func_800138D0(ml_mapNormal_f(along, 90.0f, 270.0f));
        center[1] = (actor->position[1] - height) + -actor_getModelHeight(actor) * temp;
        center[2] = actor->position[2] + ml_mapNormal_f(along, -offset[2], offset[2]);
        ml_setVectorFromAngles(position, actor->rotation[0], actor->rotation[1] - 180.0f, actor->scale * 800.0f * (color / 5.0f));
        ml_vec3f_add(position, center);
        chrainbow_spawnParticle(position, color);
    }
}

void chrainbow_updateSegments(Actor *actor) {
    Struct_chrainbow_440 *mem = actor_getAdditionalMem(actor, 0);
    s32 i;

    switch (actor->unk70_10) {
    case 3:
    case 4:
    case 5: {
        f32 offset[3];
        f32 scale;
        f32 rise;
        f32 angle;

        scale = ml_map_f(actor->unk58, 0.0f, 10.5f, 0.0f, 1.0f);
        rise = ml_map_f(actor->unk58, 0.0f, 5.0f, 0.0f, 200.0f);
        angle = ml_map_f(actor->unk58, 0.0f, 10.5f, 360.0f, 720.0f);
        for (i = 0; i < 6; i++) {
            ml_vec3f_copy(mem[i].unk8, actorList_getFromMarker(actor->unk3C)->position);
            ml_vec3f_getVecFromYaw(offset, scale * angle * 2.0f + i * 60.0f, 100.0f);
            ml_vec3f_add(mem[i].unk8, offset);
            mem[i].unk8[1] += rise;
            chrainbow_spawnParticle(mem[i].unk8, i);
        }
        break;
    }
    case 6: {
        f32 offset[3];
        f32 progress;
        f32 rise;
        f32 radius;

        progress = ml_map_f(actor->unk58, 10.5f, 13.5f, 0.0f, 1.0f);
        rise = progress * 1000.0f + 200.0f;
        radius = progress * 1000.0f + 100.0f;
        for (i = 0; i < 6; i++) {
            ml_vec3f_copy(mem[i].unk8, actorList_getFromMarker(actor->unk3C)->position);
            ml_vec3f_getVecFromYaw(offset, progress * 720.0f * 2.0f + i * 60.0f, radius);
            ml_vec3f_add(mem[i].unk8, offset);
            mem[i].unk8[1] += rise;
            chrainbow_spawnParticle(mem[i].unk8, i);
        }
        break;
    }
    case 8:
        chrainbow_spawnSegmentParticles(actor, 0.0f, 4);
        break;
    }
}

void chrainbow_updateVertexAlpha(s32 arg0, Vtx *src, Vtx *dst, s32 count, ActorMarker *marker) {
    Actor *actor = actorList_getFromMarker(marker);
    Vtx *end;
    f32 far;
    f32 near;
    f32 x;

    far = ml_map_f(actor->unk58, 13.5f, 18.0f, -3200.0f, 3200.0f);
    near = ml_map_f(actor->unk58, 14.0f, 18.5f, -3200.0f, 3200.0f);
    end = count + dst;
    for (; dst < end; dst++, src++) {
        x = src->v.ob[0];
        if (x < near) {
            dst->v.cn[3] = src->v.cn[3];
        } else if (x < far) {
            dst->v.cn[3] = ml_map_f(x, near, far, (u32)src->v.cn[3], 0.0f);
        } else {
            dst->v.cn[3] = 0;
        }
    }
}

void chrainbow_updateState(Actor *actor) {
    Actor *others[3];
    s32 found;
    s32 i;

    i = _subaddiefind_findActorsByPropId(0x480, others, 3);
    found = FALSE;
    while (--i >= 0) {
        if (event_sendToActorByMarker(others[i]->marker, 0x4B, 0)) {
            found = TRUE;
            break;
        }
    }
    if (found) {
        chrainbow_setState(actor, 11);
    } else {
        chrainbow_setState(actor, 12);
    }
}

s32 chrainbow_eventHandler(Actor *actor, s32 event, s32 arg2) {
    Actor *other;

    switch (event) {
        case 0xB:
            _capod_entrypoint_14();
            if (arg2 == 9) {
                if (flag_getValue(FLAG_1E1_PHYSICAL_CCL_RainbowSpawned)) {
                    chrainbow_updateState(actor);
                    return 4;
                }
                chrainbow_setState(actor, 8);
                return 4;
            }
            if (arg2 == 0xC) {
                chrainbow_updateState(actor);
            }
            return 4;
        case 0x4B:
            if (arg2 == 0xC) {
                chrainbow_setState(actor, 2);
                _subaddieDll_entrypoint_4(actor, 1);
                func_80103110(actor, 1);
                return 1;
            }
            return 0;
        case 0x4C:
            chrainbow_updateState(actor);
            return 1;
        case 0x95:
            other = _subaddiefind_findActorByPropId(0x2B0, 0);
            if (other != NULL) {
                actor->unk3C = other->marker;
            }
            return 1;
        default:
            return 0;
    }
}

void chrainbow_draw(Actor *actor, GraphicsBuffers *arg1) {
    Struct_chrainbow_EB4 v;

    func_80101870(actor, arg1);
    switch (actor->unk70_10) {
    case 1:
    case 0xD:
        break;
    default:
        v = D_80801004_chrainbow;
        graphics_drawViewportColorOverlay(arg1, (s32)ml_mapNormal_f(actor->actorDataf[7], 0.0f, 100.0f), &v);
        break;
    }
}

ActorData* chrainbow_getActorData()
{
    return &D_80801010_chrainbow;
}
