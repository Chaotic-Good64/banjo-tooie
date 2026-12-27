#include "common.h"
#include "gameflags.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    u8 pad4[8];
    u8 unkC;
    u8 unkD;
    u8 unkE;
    u8 padF;
} Struct_chfantasylakebits_0;

void particleEmitter_spawnFromCommands(f32 *, f32 *, f32, s32, s32 *);
void _chfantasylakebits_updateVertex();
void func_800C4AF0(f32 *, void *);
void modelRender_setAxisScale(f32, f32, f32);
int func_800DB9B0(void);
void _capod_entrypoint_13(ActorMarker *, ActorMarker *, u32, u32);
s32 timer_reachedValueInc(f32 *, f32);
f32 ml_map_f(f32, f32, f32, f32, f32);
s32 _subaddieaudioloop_update(Actor *, f32 *, u32, u32 *);
s32 timer_reachedZero_dupe(f32 *);
void ml_vec3f_interpolate(f32 *, f32 *, f32 *, f32);
void _subaddieaudioloop_setPitch(Actor *, f32);
u32 character_getActiveIndex(void);
void character_setPendingCoords(s32, f32*);
s32 mapModel_getSectionId(s32);
void mapModel_setAppendageVisibility(s32, s32);
void _idworldmake_replaceId(s32, s32, s32, s32);
void _glid_applyRangeCallbacks(s32, s32, void *, ActorMarker *);
s32 map_getCurrent(void);
void func_80103110(Actor *, u32);
void bsjig_jiggy_interrupt(void);
void _subaddieDll_updateMarkerTransform(Actor *);
s32 func_80103140(Actor *, u32, u16);
void actor_setDrawListBit(Actor*, s32);
void character_getCoords(s32, f32[3]);
f32 character_getGroundHeight(s32);
void _subaddieaudioloop_freeActorSource(Actor *);
void flag_setValueTrue(s32);
void flag_setValueFalse(s32);
void actor_mark_delete(Actor *);
void func_80101FDC(Actor *, u32);
s32 activePlayer_getActionForTarget(ActorMarker* arg0);
s32 _fxairbub_spawnBubbles(f32[3], f32, f32, f32);
void particleEmitter_setVelocityRange(s32, s16, s16, s16, s16, s16, s16);
void particleEmitter_emitN(s32, s32);
s32 event_sendToActorsOfType(s32, s32, s32);
void _chskeletonexplode_spawnAtActorPosition(Actor*, f32*);
s32 actor_preDraw(Actor *);
void modelRender_setAppendageVisibility(s32, s32);
void *event_getPointerArg(void);
Actor *actorList_getFromMarker(ActorMarker *);
void chskeletonexplode_setAppendageCount(Actor *actor, s32 index, s32 value);
void _chskeletonexplode_setSoundIndex(Actor *, s32);
void actorMarker_mark_delete(ActorMarker *);
f32 ml_getYawBetween(f32 *, f32 *);

void chfantasylakebits_setWobble(Actor *actor, s16 arg1);
void chfantasylakebits_setState(Actor *actor, s32 state);

void chfantasylakebits_update(Actor *actor);
void func_80105834(Actor *);
void actor_drawWithOnscreenEvent(Actor *, GraphicsBuffers *);
void *func_80108ED0();
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chfantasylakebits_eventHandler(Actor *actor, s32 arg1, s32 arg2);
void chfantasylakebits_actor414_init(s32 *arg0);
s32 chfantasylakebits_actor414_eventHandler(Actor *actor, s32 event, s32 arg2);

s32 D_80800920_chfantasylakebits[2] = { 0x00020013, 0x056A0000 };
s32 D_80800928_chfantasylakebits[3] = { 0x00020013, 0x03EC0016, 0x7D000000 };
f32 D_80800934_chfantasylakebits[3] = { -12500.0f, -4000.0f, 6000.0f };

s32 D_80800940_chfantasylakebits[16] = {
    0x001D09CB, 0x00161210, 0x001B012C, 0x0258002C, 0xFF6A0000, 0xFF6A0096, 0x00000096, 0x000E0064,
    0x00640022, 0x00190033, 0x0026004C, 0x001500B3, 0x00E6002B, 0x00330066, 0x00070001, 0x00000000,
};

s32 D_80800980_chfantasylakebits[14] = {
    0x001D09F3, 0x0020FFFF, 0xFEB40022, 0x00660080, 0x0033004C, 0x001BF254, 0xF2540007, 0x0001002B,
    0x0A000A00, 0x00160200, 0x000E004B, 0x004B001E, 0x00C800C8, 0x00000000,
};

f32 D_808009B8_chfantasylakebits[3] = { -12520.0f, -4500.0f, 6080.0f };
f32 D_808009C4_chfantasylakebits[3] = { -12520.0f, -3000.0f, 6080.0f };
f32 D_808009D0_chfantasylakebits[3] = { -12520.0f, -5000.0f, 6080.0f };

s32 D_808009DC_chfantasylakebits[21] = {
    0x001D09DD, 0x00161210, 0x00180000, 0x00070F00, 0x1E00001B, 0xFDA8FE70, 0x002CFF6A, 0x0000FF6A,
    0x00960000, 0x0096000E, 0x00640064, 0x00220080, 0x00800180, 0x03000015, 0x00330080, 0x002B00CC,
    0x0133002F, 0x00350066, 0x00350000, 0x00000000, 0x00CC0000,
};

ActorData D_80800A30_chfantasylakebits = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x415,
    /*0x4*/ 0,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chfantasylakebits_update,
    /*0x10*/ func_80105834,
    /*0x14*/ actor_drawWithOnscreenEvent,
    /*0x18*/ 0,
    /*0x1A*/ 0x3A98,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x1000,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ NULL,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2402,
    /*0x40*/ chfantasylakebits_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 D_80800A78_chfantasylakebits[15] = {
    0x001D09DD, 0x002B0800, 0x0A000022, 0x01800200, 0x04800600, 0x00150000, 0x00260019, 0x00000007,
    0x002D0032, 0x00640020, 0xDEA771C0, 0x000AFF9C, 0x0019FF9C, 0x0064004B, 0x00640000,
};

s32 D_80800AB4_chfantasylakebits[10] = {
    0x001D092F, 0x0014002D, 0x01900258, 0x001BFCE0, 0xFDA80022, 0x00B300CC, 0x00B300B3, 0x001E0032,
    0x0032000D, 0x004B0000,
};

s32 D_80800ADC_chfantasylakebits[5] = { 0x00130413, 0x000A00E6, 0x00166D60, 0x0002001B, 0x00000000 };

ActorData D_80800AF0_chfantasylakebits = {
    /*0x0*/ 0x10B,
    /*0x2*/ 0x414,
    /*0x4*/ 0x92A,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ NULL,
    /*0x10*/ func_80105834,
    /*0x14*/ actor_drawWithOnscreenEvent,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x800,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chfantasylakebits_actor414_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2C00,
    /*0x40*/ chfantasylakebits_actor414_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

void chfantasylakebits_updateVertex(s32 arg0, Struct_chfantasylakebits_0 *src, Struct_chfantasylakebits_0 *dst, s32 count, ActorMarker *marker) {
    Actor *actor = actorList_getFromMarker(marker);
    Struct_chfantasylakebits_0 *end = dst + count;

    for (; dst < end; dst++, src++) {
        dst->unkC = 0xFF;
        dst->unkD = 0xFF;
        dst->unkE = 0;
        dst->unk2 = actor->actorData[3] + src->unk2;
    }
}

void chfantasylakebits_update(Actor *actor) {
    s16 wibble;

    switch (actor->unk70_10) {
        case 2:
            if (!func_800DB9B0()) {
                _capod_entrypoint_13(actor->marker, NULL, 0x23, 0x30);
            }
            timer_reachedValueInc(&actor->unk58, 12.0f);
            chfantasylakebits_setWobble(actor, ml_map_f(actor->unk58, 0.0f, 12.0f, 0, -3200.0f));
            _subaddieaudioloop_update(actor, D_80800934_chfantasylakebits, 1, D_80800920_chfantasylakebits);
            break;
        case 3:
            if (actor->unk58 < 6.0f) {
                particleEmitter_spawnFromCommands(D_80800934_chfantasylakebits, D_80800934_chfantasylakebits, 1.0f, 2, D_80800940_chfantasylakebits);
            }
            timer_reachedValueInc(&actor->unk58, 12.0f);
            wibble = ml_map_f(actor->unk58, 0.0f, 12.0f, 0, -3200.0f);
            _subaddieaudioloop_update(actor, D_80800934_chfantasylakebits, 1, D_80800920_chfantasylakebits);
            chfantasylakebits_setWobble(actor, wibble);
            break;
        case 4:
            particleEmitter_spawnFromCommands(D_808009B8_chfantasylakebits, NULL, 1.0f, 2, D_80800980_chfantasylakebits);
            timer_reachedZero_dupe(&actor->actorDataf[7]);
            ml_vec3f_interpolate(actor->position, D_808009C4_chfantasylakebits, D_808009D0_chfantasylakebits, ml_map_f(actor->actorDataf[7], 5.0f, 0.0f, 0.0f, 1.0f));
            actor->unk54 = ml_map_f(actor->actorDataf[7], 5.0f, 0.0f, 1.0f, 2.0f);
            _subaddieaudioloop_update(actor, D_80800934_chfantasylakebits, 1, D_80800928_chfantasylakebits);
            _subaddieaudioloop_setPitch(actor, 1.0f);
            if (actor->actorDataf[7] > 2.0f) {
                particleEmitter_spawnFromCommands(D_808009B8_chfantasylakebits, NULL, 1.0f, 1, D_808009DC_chfantasylakebits);
            }
            character_setPendingCoords(character_getActiveIndex(), &actor->actorDataf[4]);
            break;
    }
}

void chfantasylakebits_setWobble(Actor *actor, s16 arg1) {
    s32 temp_v0;

    temp_v0 = _idworld_getSectionWobbleData(mapModel_getSectionId(1), 1);
    if (temp_v0 != 0) {
        _idwibble_setOffset(temp_v0, arg1);
    }
}

void chfantasylakebits_setState(Actor *actor, s32 state) {
    s32 world;
    s32 mainWorld;
    s32 oldWorld;

    switch (state) {
        case 1:
            world = mapModel_getSectionId(1);
            actor->unk58 = 0.0f;
            mapModel_setAppendageVisibility(1, 1);
            actor->actorData[3] = 0;
            _idworldmake_replaceId(world, 0x654, 1, 1);
            _glid_applyRangeCallbacks(world, 1, _chfantasylakebits_updateVertex, actor->marker);
            if (map_getCurrent() == 0x13A) {
                mainWorld = mapModel_getSectionId(0);
                actor->actorData[3] = 0;
                _idworldmake_replaceId(mainWorld, 0x59B, 2, 1);
            }
            actor->unk64_16 = FALSE;
            func_80103110(actor, 0);
            break;
        case 2:
            bsjig_jiggy_interrupt();
            func_80103110(actor, 1);
            actor->unk58 = 0.0f;
            _subaddieDll_updateMarkerTransform(actor);
            actor->unk54 = 1.0f;
            func_80103140(actor, 0x8DE, actor->marker->unk16);
            break;
        case 3:
            actor_setDrawListBit(actor, 2);
            character_getCoords(character_getActiveIndex(), &actor->actorDataf[4]);
            actor->actorDataf[5] = character_getGroundHeight(character_getActiveIndex());
            break;
        case 4:
            mapModel_setAppendageVisibility(1, 0);
            actor->unk64_16 = TRUE;
            actor->actorDataf[7] = 5.0f;
            _subaddieaudioloop_freeActorSource(actor);
            break;
        case 5:
            oldWorld = mapModel_getSectionId(1);
            mapModel_setAppendageVisibility(1, 0);
            actor->actorData[3] = -0xC80;
            _glid_applyRangeCallbacks(oldWorld, 1, _chfantasylakebits_updateVertex, actor->marker);
            _idworldmake_replaceId(oldWorld, 0x654, 1, 1);
            flag_setValueTrue(FLAG_327_UNK);
            flag_setValueFalse(FLAG3_9FC_UNK);
            actor->unk64_16 = FALSE;
            _subaddieaudioloop_freeActorSource(actor);
            actor_mark_delete(actor);
            break;
    }
    func_80101FDC(actor, state);
}

s32 chfantasylakebits_eventHandler(Actor *actor, s32 arg1, s32 arg2) {
    f32 sp24[3];

    switch (arg1) {
        case 0xB:
            if (arg2 == 0x23) {
                _capod_entrypoint_14();
                chfantasylakebits_setState(actor, 5);
                _glcutDll_startCutscene(0x112, 0x36);
                return 4;
            }
            return 3;
        case 0xC:
            if (actor->unk70_10 == 2) {
                chfantasylakebits_setState(actor, 3);
            } else if (actor->unk70_10 == 3) {
                chfantasylakebits_setState(actor, 4);
            }
            return 3;
        case 0x36:
            chfantasylakebits_setState(actor, 2);
            return 1;
        case 0x1F:
            if (actor->unk64_16) {
                actor_preDraw(actor);
                camera_getCoords(sp24);
                actor->rotation[1] = ml_getYawBetween(actor->position, sp24);
                modelRender_setAxisScale(actor->unk54, 4.0f, actor->unk54);
            }
            return 1;
        case 0x95:
            if (flag_getValue(FLAG_327_UNK)) {
                chfantasylakebits_setState(actor, 5);
            } else {
                chfantasylakebits_setState(actor, 1);
            }
            return 1;
        default:
            return 0;
    }
}

ActorData* chfantasylakebits_actor415_getActorData()
{
    return &D_80800A30_chfantasylakebits;
}

void chfantasylakebits_actor414_init(s32 *arg0) {
    if ((flag_getValue(FLAG_327_UNK) != 0) || (flag_getValue(FLAG3_9FC_UNK) != 0)) {
        actorMarker_mark_delete(*arg0);
    }
}

s32 chfantasylakebits_actor414_eventHandler(Actor *actor, s32 event, s32 arg2) {
    s32 emitter;
    Actor *exploded;

    switch (event) {
        case 0x40:
            if (activePlayer_getActionForTarget(actor->marker) == 0x14) {
                emitter = _fxairbub_spawnBubbles(actor->position, 200.0f, actor->position[1] + 500.0f, 3.0f);
                particleEmitter_setVelocityRange(emitter, -60, -250, -60, 60, 0, 60);
                particleEmitter_emitN(emitter, 0xA);
                particleEmitter_spawnFromCommands(actor->position, actor->position, actor->scale, 3, D_80800A78_chfantasylakebits);
                particleEmitter_spawnFromCommands(actor->position, actor->position, actor->scale, 8, D_80800AB4_chfantasylakebits);
                func_800C4AF0(actor->position, D_80800ADC_chfantasylakebits);
                event_sendToActorsOfType(0x415, 0x36, 0);
                _chskeletonexplode_spawnAtActorPosition(actor, actor->position);
                flag_setValueTrue(FLAG3_9FC_UNK);
                return 1;
            } else {
                return 0;
            }
        case 0x1F:
            actor_preDraw(actor);
            modelRender_setAppendageVisibility(1, 1);
            modelRender_setAppendageVisibility(2, 1);
            return 1;
        case 0xF:
            exploded = actorList_getFromMarker(event_getPointerArg());
            _chskeletonexplode_setAppendageCount(exploded, 1, 2);
            _chskeletonexplode_setAppendageCount(exploded, 2, 1);
            _chskeletonexplode_setSoundIndex(exploded, 1);
            actorMarker_mark_delete(actor->marker);
            return 1;
    }
    return 0;
}

ActorData* chfantasylakebits_actor414_getActorData()
{
    return &D_80800AF0_chfantasylakebits;
}
