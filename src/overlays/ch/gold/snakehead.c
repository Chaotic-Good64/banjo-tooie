#include "common.h"
#include "core2/1EB3750.h"
#include "props.h"

void modelRender_setAppendageVisibility(s32, s32);
Prop *_nodeprop_findByActorIdAndPosition_f32(PropId, f32 *);
void _nodeprop_getPosition(Prop *, f32 *);
void actor_mark_delete(Actor *);
void actor_updateMarkerTransform(Actor *);
Actor *_subaddiefind_findActorByPropId(s32, s32 *);
Actor *_subaddiefind_findNextActorByPropId(s32, s32 *);
void _subaddieaudioquick_playSound(Actor *, f32 *, s32 *);
void _subaddiefade_startFadeOut(Actor *);
s32 func_80101FDC(s32, s32);
void actor_turnToIdealYaw(Actor *, f32);
void actor_turnToIdealPitch(Actor *, f32);
void comusic_restartTrack(s32, s32);
void ml_translateAngleDist_3D(f32 *, f32, f32, f32);
void ml_vec3f_copy(f32 *, f32 *);
f32 rand_fBounded(f32, f32);
f32 time_getDelta(void);
s32 actor_disableCollision();
s32 event_sendToActorsOfType(s32, s32, s32);
s32 func_80102FE8(s32, s32);
s32 func_80103110(s32, s32);
s32 _chdoormake_openToOffset(Actor*, f32, f32, f32, s32, s32);
void _chdoormake_setPreset(Actor*, u32);
void _chdoormake_entrypoint_6(Actor*, s32);
s32 _glcutDll_isCutsceneActive(u32);

void chgoldsnakehead_collectPiece(s32 arg0, s32 arg1);

void chgoldsnakehead_update(Actor *actor);
void func_80105834(Actor *);
void chgoldsnakehead_actor10D_draw(Actor *this, GraphicsBuffers *arg1);
void *func_80108ED0();
void chgoldsnakehead_init(Actor *this);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chgoldsnakehead_eventHandler(Actor *this, s32 arg1, s32 arg2);
void _chdoor_update(Actor *);
void func_80101870(Actor *, GraphicsBuffers *);
void chgoldsnakehead_actor10E_init(s32 arg0);
s32 _chdoor_eventHandler(Actor *, ActorEventId, s32);
void chgoldsnakehead_actor4C9_init(s32 arg0);

s32 D_808004F0_chgoldsnakehead[6] = { 0x001303F1, 0x000D00CC, 0x01000016, 0x6D600001, 0x04E21388, 0x00000000 };

ActorData D_80800508_chgoldsnakehead = {
    /*0x0*/ 0x155,
    /*0x2*/ 0x10D,
    /*0x4*/ 0x658,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chgoldsnakehead_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chgoldsnakehead_actor10D_draw,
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
    /*0x34*/ chgoldsnakehead_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2C00,
    /*0x40*/ chgoldsnakehead_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80800550_chgoldsnakehead = {
    /*0x0*/ 0xAC,
    /*0x2*/ 0x10E,
    /*0x4*/ 0x657,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ _chdoor_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x800,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chgoldsnakehead_actor10E_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2C02,
    /*0x40*/ _chdoor_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80800598_chgoldsnakehead = {
    /*0x0*/ 0xAC,
    /*0x2*/ 0x4C9,
    /*0x4*/ 0x657,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ _chdoor_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x800,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chgoldsnakehead_actor4C9_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2C02,
    /*0x40*/ _chdoor_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData* chgoldsnakehead_actor10D_getActorData()
{
    return &D_80800508_chgoldsnakehead;
}

ActorData* chgoldsnakehead_actor10E_getActorData()
{
    return &D_80800550_chgoldsnakehead;
}

ActorData* chgoldsnakehead_actor4C9_getActorData()
{
    return &D_80800598_chgoldsnakehead;
}

void chgoldsnakehead_init(Actor *this) {
    Prop *prop;
    f32 propPos[3];
    Actor *other;
    s32 iter;

    prop = _nodeprop_findByActorIdAndPosition_f32(0x1EA, this->position);
    if (flag_getValue(FLAG_18B_UNK)) {
        actor_mark_delete(this);
        return;
    }
    _nodeprop_getPosition(prop, propPos);
    if (propPos[2] <= this->position[2]) {
        for (other = _subaddiefind_findActorByPropId(0x10D, &iter); other != NULL;
             other = _subaddiefind_findNextActorByPropId(0x10D, &iter)) {
            if ((other->unk74_7 == this->unk74_7) && (other != this)) {
                break;
            }
        }

        this->position[0] = other->position[0];
        this->position[1] = other->position[1];
        this->position[2] = (propPos[2] + propPos[2]) - other->position[2];
    }
    if (((s32)this->unk74_7) >= 0x33) {
        this->marker->unk28_13 = 1;
    } else {
        this->marker->unk28_13 = 0;
    }
    actor_updateMarkerTransform(this);
    flag_setMultipleValue(FLAG0_006_UNK, 0, 3);
}

void chgoldsnakehead_update(Actor *actor) {

    switch (actor->unk70_10) {
        case 1:
            break;
        case 2:
            comusic_restartTrack(0xE, 0x7FBC);
            ml_vec3f_copy(&actor->actorDataf[0], actor->position);
            _subaddieaudioquick_playSound(actor, actor->position, D_808004F0_chgoldsnakehead);
            func_80101FDC((s32)actor, 3);
            /* fallthrough */
        case 3:
            actor->unk50 = rand_fBounded(-10.0f, 10.0f);
            actor->unk54 = rand_fBounded(-15.0f, 15.0f);
            actor_turnToIdealYaw(actor, 5.0f);
            actor_turnToIdealPitch(actor, 5.0f);
            ml_translateAngleDist_3D(actor->position, actor->rotation[0], actor->rotation[1] + 90.0f, rand_fBounded(50.0f, 250.0f) * time_getDelta());
            if (actor->actorDataf[0] + 125.0f < actor->position[0]) {
                _subaddiefade_startFadeOut(actor);
            }
            break;
    }
}

void chgoldsnakehead_actor10D_draw(Actor *this, GraphicsBuffers *arg1) {
    modelRender_setAppendageVisibility(1, this->marker->unk28_13 ? FALSE : TRUE);
    modelRender_setAppendageVisibility(2, this->marker->unk28_13);
    func_80101870(this, arg1);
}

void chgoldsnakehead_collectPiece(s32 arg0, s32 arg1) {
    s32 sp1C;
    s32 temp_a1;

    actor_disableCollision();
    func_80101FDC(arg0, 2);
    func_80102FE8(arg0, 0);
    func_80103110(arg0, 1);
    temp_a1 = flag_getMultipleValue(FLAG0_006_UNK, 3) + 1;
    sp1C = temp_a1;
    flag_setMultipleValue(FLAG0_006_UNK, temp_a1, 3);
    if (sp1C == 6) {
        event_sendToActorsOfType(0x10E, 7, 0);
    }
}

s32 chgoldsnakehead_eventHandler(Actor *this, s32 arg1, s32 arg2) {
    s32 *unused = &arg2;

    if (arg1 == 0x40) {
        chgoldsnakehead_collectPiece(this, arg2);
        return 1;
    }
    return 0;
}

void chgoldsnakehead_actor10E_init(s32 arg0) {
    if (_chdoormake_openToOffset(arg0, 0, 90.0f, 200.0f, 0x41, 0x18B) != 0) {
        _chdoormake_setPreset(arg0, 5);
        _chdoormake_entrypoint_9(arg0, 0, 6, 0x10);
    }
}

void chgoldsnakehead_actor4C9_init(s32 arg0) {
    if (_chdoormake_openToOffset(arg0, 0, 90.0f, 200.0f, 0x60, 0x59C) != 0) {
        _chdoormake_entrypoint_6(arg0, 0x40400000);
        _chdoormake_setPreset(arg0, 5);
        _chdoormake_entrypoint_12(arg0, 0, 0xD);
        _chdoormake_entrypoint_9(arg0, 0, 0x2B, 0x2900);
    }
    if ((flag_getValue(FLAG_59C_PHYSICAL_MT_TreasureChamberOpen_Top) != 0) && (_glcutDll_isCutsceneActive(0xD) == 0)) {
        actor_mark_delete(arg0);
    }
}
