#include "common.h"
#include "gameflags.h"

void map_setPropHitCallback(void (*)(), ActorMarker *);
void func_80109FB8();
s32 actor_updateMovement(Actor *, s32);
void map_clearPropHitCallback(void);
f32 time_getDelta(void);
Actor *actorList_getFromMarker(ActorMarker *);
s32 event_sendToActor(Actor *, s32, s32);
void ml_translateAngleDist(f32 *, f32, f32);
s32 actor_disableCollision(Actor *);
void _subaddiefade_startFadeOut(Actor *);
s32 main_getFrameCountBits(s32);
f32 ml_map_f(f32, f32, f32, f32, f32);
void actorMarker_mark_delete(ActorMarker *);
void func_80103110(Actor *, u32);
s32 particleEmitter_spawnFromCommands(f32[3], f32[3], f32, s32, s32*);
s32 actor_enableCollision(void *);
s32 flag_getValue(s32);
s32 func_80101FDC(void *, s32);
s32 ml_vec3f_copy(s32, s32);
f32 ml_mapEaseInOut_f(f32, f32, f32, f32, f32);
void ml_vec3f_interpolate(f32*, f32*, f32*, f32);
s32 timer_reachedZero(f32*);
void _chexploder_queueAtPosition(Actor *, f32 *, s32);
void _chexploder_setAppendageVisibility(Actor *, s32, s32);
void _subaddieaudioquick_playSound(Actor *, f32 *, s32 *);
ActorMarker *event_getPointerArg(void);
void _chdoormake_openToOffset(s32, f32, f32, f32, s32, s32);
void _chdoormake_setMotionSpeed(s32, f32);

void chstatuebossbits_spawnParticles(Actor *this);
void chstatuebossbits_spawnImpact(s32 arg0, s32 arg1);

void chstatuebossbits_actor448_update(Actor *actor);
void func_80105834(Actor *);
void func_80101870(Actor *, GraphicsBuffers *);
void *func_80108ED0();
void chstatuebossbits_actor448_init(s32 arg0);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chstatuebossbits_actor448_eventHandler(Actor *actor, s32 event, s32 arg2);
void chstatuebossbits_actor449_update(Actor *arg0);
void chstatuebossbits_actor449_draw(Actor *this, GraphicsBuffers *gfx);
void chstatuebossbits_actor449_init(u8 *arg0);
s32 chstatuebossbits_actor449_eventHandler(Actor *actor, s32 event, volatile s32 arg2);
void _chdoor_update(Actor *);
void chstatuebossbits_actor450_init(s32 arg0);
s32 _chdoor_eventHandler(Actor *, ActorEventId, s32);
void func_80102EC0(Actor *);
void actorMarker_loadModel(Actor *, GraphicsBuffers *);

ActorData D_808006F0_chstatuebossbits = {
    /*0x0*/ 0x161,
    /*0x2*/ 0x448,
    /*0x4*/ 0x664,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chstatuebossbits_actor448_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x4,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chstatuebossbits_actor448_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8040,
    /*0x3E*/ 0,
    /*0x40*/ chstatuebossbits_actor448_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80800738_chstatuebossbits = {
    /*0x0*/ 0x2A2,
    /*0x2*/ 0x449,
    /*0x4*/ 0x7C2,
    /*0x6*/ 2,
    /*0x8*/ NULL,
    /*0xC*/ chstatuebossbits_actor449_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chstatuebossbits_actor449_draw,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0x36F,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0xC00,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chstatuebossbits_actor449_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8008,
    /*0x3E*/ 0xC02,
    /*0x40*/ chstatuebossbits_actor449_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80800780_chstatuebossbits = {
    /*0x0*/ 0xAC,
    /*0x2*/ 0x450,
    /*0x4*/ 0x83F,
    /*0x6*/ 4,
    /*0x8*/ NULL,
    /*0xC*/ _chdoor_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0x36F,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x800,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chstatuebossbits_actor450_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8008,
    /*0x3E*/ 0x2C02,
    /*0x40*/ _chdoor_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_808007C8_chstatuebossbits = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x44F,
    /*0x4*/ 0x7C3,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ func_80102EC0,
    /*0x10*/ func_80105834,
    /*0x14*/ actorMarker_loadModel,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0xC00,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ NULL,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0xC02,
    /*0x40*/ NULL,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 D_80800810_chstatuebossbits[15] = {
    0x00160004, 0x001D09C9, 0x0020DCDC, 0xDCA00022, 0x00330066, 0x009900CC, 0x002B004C, 0x00800015,
    0x0019004C, 0x002CFFCE, 0x003CFFCE, 0x00320064, 0x0032000E, 0x0005000A, 0x00000000,
};

s32 D_8080084C_chstatuebossbits[4] = { 0x00130407, 0x001632C8, 0x000D01B3, 0x01CC0000 };
s32 D_8080085C_chstatuebossbits[2] = { 0x001304F4, 0x00180000 };

s32 D_80800864_chstatuebossbits[10] = {
    0x001D0652, 0x0014002D, 0x01900258, 0x001BFCE0, 0xFDA80022, 0x00260033, 0x00140019, 0x000E0014,
    0x001E0005, 0x00000000,
};

ActorData* chstatuebossbits_actor448_getActorData()
{
    return &D_808006F0_chstatuebossbits;
}

ActorData* chstatuebossbits_actor449_getActorData()
{
    return &D_80800738_chstatuebossbits;
}

ActorData* chstatuebossbits_actor450_getActorData()
{
    return &D_80800780_chstatuebossbits;
}

ActorData* chstatuebossbits_actor44F_getActorData()
{
    return &D_808007C8_chstatuebossbits;
}

void chstatuebossbits_actor448_init(s32 arg0) 
{
}

void chstatuebossbits_actor448_update(Actor *actor) {
    s32 collision;
    s32 broken;
    Actor *other;
    s32 done;
    s32 direction;

    switch (actor->unk70_10) {
        case 1:
            actor->unk3C = NULL;
            map_setPropHitCallback(func_80109FB8, actor->marker);
            collision = actor_updateMovement(actor, 0x100005);
            map_clearPropHitCallback();
            actor->rotation[2] += time_getDelta() * 150.0f;
            if (collision) {
                broken = FALSE;
                if (actor->unk3C) {
                    other = actorList_getFromMarker(actor->unk3C);
                    if (other->unk6C_9 == 0x449) {
                        event_sendToActor(other, 0x40, actor->marker);
                        if (other->unk54s >= 3) {
                            broken = TRUE;
                        }
                    }
                }
                ml_translateAngleDist(actor->position, actor->rotation[1] + 180.0f, 100.0f);
                chstatuebossbits_spawnParticles(actor);
                actor_disableCollision(actor);
                if (broken) {
                    func_80101FDC(actor, 3);
                    _subaddiefade_startFadeOut(actor);
                } else {
                    func_80101FDC(actor, 2);
                    actor->unk58 = 1.4f;
                }
            }
            break;
        case 2:
            done = timer_reachedZero(&actor->unk58);
            direction = main_getFrameCountBits(1) ? -1 : 1;
            actor->rotation[0] = ml_map_f(actor->unk58, 0.0f, 1.4f, 0.0f, 10.0f) * direction;
            if (done) {
                _subaddiefade_startFadeOut(actor);
            }
            break;
    }
}

s32 chstatuebossbits_actor448_eventHandler(Actor *actor, s32 event, s32 arg2) {
    switch (event) {
        case 0x40:
            chstatuebossbits_spawnParticles(actor);
            actorMarker_mark_delete(actor->marker);
            break;
        default:
            return 0;
    }
    return 1;
}

void chstatuebossbits_spawnParticles(Actor *this) {
    particleEmitter_spawnFromCommands(this->position, NULL, this->scale, 2, D_80800810_chstatuebossbits);
    sfxsource_playPooled(4, -1, this->position, D_8080084C_chstatuebossbits);
}

void chstatuebossbits_actor449_init(u8 *arg0)
{
  s32 new_var[2];
  int sp20;
  new_var[1] = flag_getValue(FLAG_088_RETRY_BOSS_TARGITZAN);
  new_var[0] = arg0 + 4;
  sp20 = new_var[0];
  ml_vec3f_copy(arg0 + 0x18, new_var[0]);
  ml_vec3f_copy(arg0 + 0x28, new_var[0]);
  *((s32 *) (((s8 *) arg0) + 0x54)) = 0;
  *((f32 *) (((s8 *) arg0) + 0x2C)) = (f32) ((*((f32 *) (((s8 *) arg0) + 0x2C))) - 180.0f);
  if (new_var[1] != 0)
  {
    func_80101FDC(arg0, 1);
    actor_enableCollision(arg0);
    return;
  }
 if (0) { }
  *((f32 *) (((s8 *) arg0) + 8)) = (f32) (*((f32 *) (((s8 *) arg0) + 0x2C)));
}

void chstatuebossbits_actor449_update(Actor *arg0) {
    s32 done;

    switch (arg0->unk70_10) {
        case 1:
        case 2:
            break;
        case 3:
            done = timer_reachedZero(&arg0->unk58);
            ml_vec3f_interpolate(arg0->position, &arg0->actorDataf[4], arg0->actorDataf, ml_mapEaseInOut_f(arg0->unk58, 0.0f, 3.0f, 1.0f, 0.0f));
            if (done) {
                func_80101FDC(arg0, 1);
                func_80103110(arg0, 0);
                actor_enableCollision(arg0);
            }
            break;
    }
}

void chstatuebossbits_actor449_draw(Actor *this, GraphicsBuffers *gfx) {
    modelRender_setAppendageVisibility(1, (this->unk54s == 0) ? TRUE : FALSE);
    modelRender_setAppendageVisibility(2, (this->unk54s == 1) ? TRUE : FALSE);
    modelRender_setAppendageVisibility(3, (this->unk54s == 2) ? TRUE : FALSE);
    modelRender_setAppendageVisibility(4, (this->unk54s == 3) ? TRUE : FALSE);
    modelRender_setAppendageVisibility(5, FALSE);
    func_80101870(this, gfx);
}

s32 chstatuebossbits_actor449_eventHandler(Actor *actor, s32 event, volatile s32 arg2) {
    s32 marker;
    f32 *vec;

    switch (event) {
        case 0x40:
            marker = arg2;
            actor->unk54s++;
            chstatuebossbits_spawnImpact((s32)actor, marker);
            if (actor->unk54s >= 3) {
                vec = actor->actorDataf;
                actorMarker_getPosition(marker, vec);
                actor->actorDataf[1] = actor->position[1];
                _chexploder_queueAtPosition(actor, vec, 0xC);
                _subaddieaudioquick_playSound(actor, actor->position, D_8080085C_chstatuebossbits);
                return 1;
            }
            break;
        case 0x7:
            func_80101FDC(actor, 3);
            func_80103110(actor, 1);
            actor->unk58 = 3.0f;
            break;
        case 0x90:
            actor = actorList_getFromMarker(event_getPointerArg());
            _chexploder_setAppendageVisibility(actor, 2, 0);
            _chexploder_setAppendageVisibility(actor, 5, 1);
            return 1;
        default:
            return 0;
    }
    return 1;
}

void chstatuebossbits_spawnImpact(s32 arg0, s32 arg1) {
    u8 pad_stack[8];
    s32 sp24;

    actorMarker_getPosition(arg1, &sp24);
    particleEmitter_spawnFromCommands(&sp24, &sp24, 1.0f, 4, D_80800864_chstatuebossbits);
}

void chstatuebossbits_actor450_init(s32 arg0) {
    s32 var_v1;
    var_v1 = flag_getValue(FLAG_088_RETRY_BOSS_TARGITZAN) != 0;
    if (var_v1 == 0) {
        var_v1 = _glcutDll_isSpecialCutsceneActive() != 0;
    }
    if (var_v1 != 0) {
        func_80101FDC(arg0, 1);
    }
    _chdoormake_openToOffset(arg0, 0.0f, 90.0f, 180.0f, 0x102, -1);
    _chdoormake_setMotionSpeed(arg0, 2.0f);
    _chdoormake_setPreset(arg0, 0xD);
}
