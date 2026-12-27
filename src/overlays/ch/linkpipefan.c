#include "common.h"
#include "gameflags.h"

void _chskeletonexplode_setAlpha(Actor *, s32);
void _chlinkpipefan_setVertexAlpha();
void particleEmitter_spawnFromCommands(f32 *, f32 *, f32, s32, s32 *);
void flag_setValueTrue(s32);
s32 character_tryActorDamageInterrupt(s32, s32, ActorMarker *);
void actorMarker_mark_delete(ActorMarker *);
s32 flag_getValue(s32);
f32 ml_easeAngle(f32, f32, f32, f32, f32);
s32 timer_reachedValueInc(f32 *, f32);
f32 ml_map_f(f32, f32, f32, f32, f32);
s32 timer_reachedValueDec(f32*, f32);
s32 timer_reachedZero_dupe(f32 *);
f32 time_getDelta(void);
f32 ml_normalizeAngle_f(f32);
f32 rand_fBounded(f32, f32);
void sfxsource_playFilteredAtPosition(s32 arg0, f32 arg1, s32 arg2, f32* arg3, f32 arg4, f32 arg5);
s32 _subaddieaudioloop_update(Actor *, f32 *, u32, u32 *);
void _subaddieaudioloop_setPitch(Actor *, f32);
s32 actor_getGlidOwner(Actor *);
void _glid_applyRangeCallbacks(s32, s32, void *, ActorMarker *);
u32 actor_setMarkerCollision(Actor *, s32);
u32 character_getActiveIndex(void);
s32 actor_preDraw(Actor *);
void modelRender_setAlpha(s32, s32);
void modelRender_setAppendageVisibility(s32, s32);
void *event_getPointerArg(void);
void chskeletonexplode_setAppendageCount(Actor *actor, s32 index, s32 value);
void _chskeletonexplode_setSoundIndex(Actor *, s32);
f32 ml_remainder_f(f32, f32);
void _chskeletonexplode_spawnAtActorPosition(Actor*, f32*);
void func_80101FDC(Actor*, u32);
void _subaddieaudioquick_playSound(Actor *, f32 *, s32 *);
Actor *actorList_getFromMarker(ActorMarker *);
f32 ml_mapEaseInOut_f(f32, f32, f32, f32, f32);

void chlinkpipefan_setState(Actor *arg0, s32 arg1);

void chlinkpipefan_update(Actor *actor);
void func_80105834(Actor *);
void actor_drawWithOnscreenEvent(Actor *, GraphicsBuffers *);
void *func_80108ED0();
void chlinkpipefan_init(Actor *actor);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chlinkpipefan_eventHandler(Actor *actor, s32 event, s32 arg2);

s32 D_80800910_chlinkpipefan[3] = { 0x001304A9, 0x00165DC0, 0x001B0000 };

s32 D_8080091C_chlinkpipefan[17] = {
    0x001D09DD, 0x002B0400, 0x06000022, 0x02000280, 0x06000800, 0x00150000, 0x00260019, 0x00000007,
    0x002CFFEC, 0x0014FFEC, 0x00140028, 0x00140020, 0x60606080, 0x000AFFEC, 0xFFCEFFEC, 0x00140032,
    0x00140000,
};

s32 D_80800960_chlinkpipefan[13] = {
    0x001D09D9, 0x001B00C8, 0x0190000E, 0x00320096, 0x00150000, 0x00FD002B, 0x04000600, 0x0020DEDE,
    0xFFDE0022, 0x000C0019, 0x00190026, 0x002D00C8, 0x01900000,
};

s32 D_80800994_chlinkpipefan[3] = { 0x001304C8, 0x00166D60, 0x001B0000 };
s32 D_808009A0_chlinkpipefan[3] = { 0x0013052B, 0x00164E20, 0x001B0000 };
s32 D_808009AC_chlinkpipefan[3] = { 0x001304A0, 0x00166D60, 0x001B0000 };
s32 D_808009B8_chlinkpipefan[4] = { 0x00130546, 0x000A0080, 0x00166D60, 0x001B0000 };

ActorData D_808009C8_chlinkpipefan = {
    /*0x0*/ 0x133,
    /*0x2*/ 0x29C,
    /*0x4*/ 0x6F1,
    /*0x6*/ 2,
    /*0x8*/ NULL,
    /*0xC*/ chlinkpipefan_update,
    /*0x10*/ func_80105834,
    /*0x14*/ actor_drawWithOnscreenEvent,
    /*0x18*/ 0x1770,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x82,
    /*0x26*/ 0x1000,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chlinkpipefan_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x400,
    /*0x40*/ chlinkpipefan_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

void chlinkpipefan_init(Actor *actor) {
    if (((s32)actor->unk74_7 < 0x33) || ((s32)actor->unk74_7 >= 0x3A)) {
        actorMarker_mark_delete(actor->marker);
    }
    if (flag_getValue(actor->unk74_7 + 0x15C)) {
        actorMarker_mark_delete(actor->marker);
    }
    actor->actorDataf[7] = 1.5f;
}

void chlinkpipefan_update(Actor *actor) {

    switch (actor->unk70_10) {
        case 1:
            actor->rotation[2] = ml_easeAngle(actor->rotation[2], 0.0f, 0.1f, 0.1f, 3.0f);
            break;
        case 2:
            if (timer_reachedValueInc(&actor->actorDataf[7], 1.5f)) {
                actor->unk54 = 450.0f;
            } else {
                actor->unk54 = ml_map_f(actor->actorDataf[7], 1.5f, 0.0f, 450.0f, 0.0f);
            }
            break;
        case 3:
            if (timer_reachedValueDec(&actor->actorDataf[7], 0.75f)) {
                if (timer_reachedZero_dupe(&actor->unk58)) {
                    chlinkpipefan_setState(actor, 2);
                }
            } else {
                actor->unk54 = ml_map_f(actor->actorDataf[7], 1.5f, 0.0f, 450.0f, 0.0f);
            }
            break;
        case 4:
            if (timer_reachedZero_dupe(&actor->actorDataf[7])) {
                actor->unk54 = 0.0f;
                if (timer_reachedZero_dupe(&actor->unk58)) {
                    chlinkpipefan_setState(actor, 2);
                }
            } else {
                actor->unk54 = ml_map_f(actor->actorDataf[7], 1.5f, 0.0f, 450.0f, 0.0f);
            }
            break;
    }
    actor->actorDataf[3] = actor->rotation[2];
    actor->rotation[2] = ml_normalizeAngle_f(actor->rotation[2] + time_getDelta() * actor->unk54);
    if ((ml_remainder_f(actor->actorDataf[3], 90.0f) > ml_remainder_f(actor->rotation[2], 90.0f)) && (actor->unk54 > 225.0f)) {
        sfxsource_playFilteredAtPosition(0x3FF, ml_map_f(actor->unk54, 225.0f, 450.0f, 0.3f, 0.6f) + rand_fBounded(-0.05f, 0.05f), 0x4A38, actor->position, 200.0f, 1500.0f);
    }
    if (actor->unk54 != 0) {
        _subaddieaudioloop_update(actor, actor->position, 1, D_80800910_chlinkpipefan);
        _subaddieaudioloop_setPitch(actor, ml_map_f(actor->unk54, 225.0f, 450.0f, 0.4f, 0.8f));
    }
    if (actor->unk6C_0 != 0) {
        actor->unk6C_0--;
    }
    if (actor_getGlidOwner(actor)) {
        _glid_applyRangeCallbacks(actor_getGlidOwner(actor), 1, _chlinkpipefan_setVertexAlpha, actor->marker);
    }
    actor_setMarkerCollision(actor, actor->unk70_10 == 4);
}

void chlinkpipefan_setState(Actor *arg0, s32 arg1) {
    switch (arg1) {
        case 1:
            arg0->rotation[2] = ml_remainder_f(arg0->rotation[2], 90.0f);
            if (arg0->rotation[2] > 45.0f) {
                arg0->rotation[2] = 90.0f - arg0->rotation[2];
            }
            flag_setValueTrue(arg0->unk74_7 + 0x15C);
            particleEmitter_spawnFromCommands(arg0->position, arg0->position, 1.0f, 4, D_8080091C_chlinkpipefan);
            particleEmitter_spawnFromCommands(arg0->position, arg0->position, 1.0f, 10, D_80800960_chlinkpipefan);
            _subaddieaudioquick_playSound(arg0, arg0->position, D_80800994_chlinkpipefan);
            _chskeletonexplode_spawnAtActorPosition(arg0, arg0->position);
            break;
        case 2:
            func_80101FDC(arg0, arg1);
            break;
        case 3:
            func_80101FDC(arg0, arg1);
            arg0->unk58 = 5.0f;
            break;
        case 4:
            arg0->unk58 = 5.0f;
            if ((s32) arg0->unk70_10 != 4) {
                _subaddieaudioquick_playSound(arg0, arg0->position, D_808009A0_chlinkpipefan);
                func_80101FDC(arg0, arg1);
            }
            break;
    }
}

void chlinkpipefan_setVertexAlpha(s32 arg0, s32 arg1, Vtx *verts, s32 count, ActorMarker *marker) {
    u8 alpha;
    Vtx *end;

    alpha = ml_mapEaseInOut_f(actorList_getFromMarker(marker)->unk54, 225.0f, 450.0f, 0.0f, 255.0f);
    end = count + verts;
    for (; verts < end; verts++) {
        verts->v.cn[3] = alpha;
    }
}

s32 chlinkpipefan_eventHandler(Actor *actor, s32 event, s32 arg2) {
    Actor *exploded;

    switch (event) {
        case 0x3E:
            if (actor->unk70_10 != 4) {
                if ((s32)actor->marker->unk18_17 == 0xF) {
                    character_tryActorDamageInterrupt(character_getActiveIndex(), 6, actor->marker);
                } else if ((s32)actor->marker->unk18_17 == 1) {
                    character_tryActorDamageInterrupt(character_getActiveIndex(), 3, actor->marker);
                }
            }
            return 1;
        case 0x3F:
            if (actorList_getFromMarker(*(ActorMarker **)&arg2)->unk6C_9 == 0x15C) {
                chlinkpipefan_setState(actor, 4);
            } else if ((actor->marker->unk18_17 == 1) && (actor->unk70_10 != 4)) {
                chlinkpipefan_setState(actor, 3);
            }
            if (actor->unk6C_0 == 0) {
                if (actor->unk70_10 == 4) {
                    _subaddieaudioquick_playSound(actor, actor->position, D_808009B8_chlinkpipefan);
                } else {
                    _subaddieaudioquick_playSound(actor, actor->position, D_808009AC_chlinkpipefan);
                }
            }
            actor->unk6C_0 = 8;
            return 1;
        case 0x40:
            if ((actor->unk70_10 == 4) && (actor->unk54 <= 45.0f)) {
                chlinkpipefan_setState(actor, 1);
            }
            return 1;
        case 0x1F:
            actor_preDraw(actor);
            modelRender_setAlpha(ml_map_f(actor->unk54, 0.0f, 225.0f, 255.0f, 0.0f), 0xFF);
            modelRender_setAppendageVisibility(1, 1);
            return 1;
        case 0xF:
            exploded = actorList_getFromMarker(event_getPointerArg());
            _chskeletonexplode_setAppendageCount(exploded, 1, 0);
            _chskeletonexplode_setSoundIndex(exploded, 7);
            _chskeletonexplode_setAlpha(exploded, ml_map_f(actor->unk54, 0.0f, 225.0f, 255.0f, 0.0f));
            actorMarker_mark_delete(actor->marker);
            return 1;
        default:
            return 0;
    }
}

ActorData* chlinkpipefan_getActorData()
{
    return &D_808009C8_chlinkpipefan;
}
