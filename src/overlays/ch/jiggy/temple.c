#include "common.h"
#include "gameflags.h"

typedef struct {
    u8 pad0[0x1C];
    f32 alpha;
    f32 progress;
    u8 sound;
    u8 pad25[3];
    f32 speed;
    s32 emitter;
    s32 unk30;
} Struct_chjiggytemple_beam;

s32 sujiggy_getJiggiesNeeded(void);
s32 flag_getValue(s32);
void flag_setValueTrue(s32);
void _capod_entrypoint_14(void);
void func_800C01A8(s16, s32);
s32 _subaddiedialog_show(ActorMarker *, u32, u32, f32 *, u32);
s32 event_sendToActorsOfType(s32, s32, s32);
void _capod_entrypoint_13(ActorMarker *, ActorMarker *, u32, u32);
void func_80102424(Actor *, s32);
f32 actor_getModelRadius(Actor *);
void _gcdialogcamera_setFocusPosition(f32 *);
void _gcdialogcamera_setScaledView(f32 *, f32);
f32 time_getDelta(void);
void ml_vec3f_sum(f32 dst[3], f32 a[3], f32 b[3]);
s32 func_800B53A4(s32);
s32 func_800BABB8(s32, f32 *, f32 *, f32, s32 *);
void particleEmitter_emitN(s32, s32);
s32 _glcutDll_isCutsceneActive(u32);
s32 camShake_play(s32, f32, f32);
void camShake_setStrength(s32 arg0, f32 arg1);
void rumble_playEven(s32, f32, f32);
f32 func_800F3780(f32, void *, s16);
s32 _sujiggy_getChallengeCount();
void _sujiggy_startWorldCutscene(s32, s32);
void partEmitMgr_freeEmitter(s32);
void camShake_stop(s32 arg0);
s8 _subaddieaudioloop_freeSource(u8);
void actor_mark_delete(Actor *);
void func_80101FDC(Actor *, u32);
s32 _subaddiedialog_tryStartConfiguredDialog(Actor*, s32, s32*);
void player_pushOutOfActorBody(Actor*, f32*);
int func_800DB9B0(void);
s32 _world_getJiggyRequirement(s32);
s32 _chdoormake_openToOffset(Actor *, f32, f32, f32, s32, s32);
void _chdoormake_setMotionSpeed(Actor *, f32);
void _chdoormake_entrypoint_6(Actor *, f32);
void _chdoormake_entrypoint_7(Actor *, f32);
void _chdoormake_setPreset(Actor *, u32);
void _chdoormake_entrypoint_9(Actor *, s32, s32, s32);
f32 actor_getModelHeight(Actor *);
s32 _sujiggy_isRequirementMet(void);
s32 _glcutDll_getCutsceneId(void);
s32 _subaddieaudioloop_update(Actor *, f32 *, u32, u32 *);
u8 _subaddieaudioloop_setActive(u8, f32 *, s32, s32 *, s32);
void coords_setTargetRotation(f32 *);
void _sufade_addColor(s32, void *);
void camera_getCoords(f32[3]);
s32 ml_getYawBetweenIfDistinct(f32[3], f32[3], f32 *);
f32 ml_balancedNormalizeAngle_diff_f(f32, f32);
f32 mlAbsF(f32);

void chjiggytemple_startDialogue(s32 arg0);
void chjiggytemple_updateSound(Actor *actor);

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chjiggytemple_Anim;

void chjiggytemple_actor1E6_update(s32 arg0);
void func_80102EC0(Actor *);
void func_80101870(Actor *, Gfx **);
void chjiggytemple_actor1E6_free(s32 arg0);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chjiggytemple_actor1E6_eventHandler(Actor *actor, s32 arg1, s32 arg2);
void _chdoor_update(Actor *);
void chjiggytemple_actor1E7_init(Actor *this);
void chjiggytemple_actor1E7_eventHandler(s32 arg0, s32 arg1);
void chjiggytemple_actor4B2_update(Actor *actor);
void chjiggytemple_actor4B2_draw(Actor *this, Gfx **gfx);
void chjiggytemple_actor4B2_free(Struct_chjiggytemple_beam *actor);
s32 chjiggytemple_actor4B2_eventHandler(Actor *actor, s32 arg1, s32 arg2);

Struct_chjiggytemple_Anim D_808008B0_chjiggytemple[3] = {
    { 0.0f, 0, 0 },
    { 16.79f, 0x4C9, 0 },
    { 16.79f, 0x4C9, 0 },
};

ActorData D_808008C8_chjiggytemple = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x1E6,
    /*0x4*/ 0x937,
    /*0x6*/ 1,
    /*0x8*/ D_808008B0_chjiggytemple,
    /*0xC*/ chjiggytemple_actor1E6_update,
    /*0x10*/ func_80102EC0,
    /*0x14*/ func_80101870,
    /*0x18*/ 0x3E8,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x128,
    /*0x28*/ chjiggytemple_actor1E6_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ NULL,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2402,
    /*0x40*/ chjiggytemple_actor1E6_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 D_80800910_chjiggytemple[7] = { 0x03ED012C, 0x15051506, 0xFFFFFFFF, 0x00000000, 0x00980000, 0x00080628, 0x00000000 };

ActorData D_8080092C_chjiggytemple = {
    /*0x0*/ 0xAC,
    /*0x2*/ 0x1E7,
    /*0x4*/ 0x968,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ _chdoor_update,
    /*0x10*/ func_80102EC0,
    /*0x14*/ func_80101870,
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
    /*0x34*/ chjiggytemple_actor1E7_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2402,
    /*0x40*/ chjiggytemple_actor1E7_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80800974_chjiggytemple = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x4B2,
    /*0x4*/ 0x81B,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chjiggytemple_actor4B2_update,
    /*0x10*/ func_80102EC0,
    /*0x14*/ chjiggytemple_actor4B2_draw,
    /*0x18*/ 0,
    /*0x1A*/ 0x4E20,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x2,
    /*0x26*/ 0x400,
    /*0x28*/ chjiggytemple_actor4B2_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ NULL,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x402,
    /*0x40*/ chjiggytemple_actor4B2_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

u32 D_808009BC_chjiggytemple[5] = { 0x00130673, 0x00200002, 0x001632C8, 0x000A00D9, 0x00000000 };
s32 D_808009D0_chjiggytemple[4] = { 0x001304A9, 0x00165DC0, 0x000A0100, 0x00000000 };

s32 D_808009E0_chjiggytemple[17] = {
    0x001D09E5, 0x001BFF38, 0xFED4002D, 0x02BC04B0, 0x000B0082, 0x00BE0032, 0x00000016, 0x02020024,
    0x00330059, 0x00150000, 0x004C001E, 0x00640064, 0x002A0000, 0x00190080, 0x00C00004, 0x004C0007,
    0x00020000,
};

f32 D_80800A24_chjiggytemple[3] = { 0.0f, -330.0f, 0.0f };

f32 D_80800A30_chjiggytemple[4][2] = {
    { 0.0f, 0.0f },
    { 0.2f, 0.0f },
    { 0.8f, 1.0f },
    { 1.0f, 1.0f },
};

s32 D_80800A50_chjiggytemple[4] = { 255, 255, 255, 0 };

ActorData* chjiggytemple_actor1E6_getActorData()
{
    return &D_808008C8_chjiggytemple;
}

void chjiggytemple_startDialogue(s32 arg0) {
    _subaddiedialog_tryStartConfiguredDialog(arg0, arg0 + 4, D_80800910_chjiggytemple);
}

void chjiggytemple_actor1E6_update(s32 arg0) {
    player_pushOutOfActorBody(arg0, arg0 + 4);
    chjiggytemple_startDialogue(arg0);
    if (func_800DB9B0() == 0) {
        hud_setItemValue(0x10E, collectable_getCollected(1), 0);
        hud_setItemValue(0x106, _world_getJiggyRequirement(_sujiggy_getChallengeCount()), 0);
    }
}

void chjiggytemple_actor1E6_free(s32 arg0) 
{
}

s32 chjiggytemple_actor1E6_eventHandler(Actor *actor, s32 arg1, s32 arg2) {
    s32 text;
    f32 view[4];

    switch (arg1) {
        case 0x2E:
            text = 0;
            switch (((s16 *)&arg2)[0]) {
                case 0x1505:
                case 0x1506:
                    switch (_sujiggy_isRequirementMet()) {
                        case -1:
                            text = 0x1509;
                            break;
                        case 0:
                            if (_sujiggy_getJiggiesNeeded() == 1) {
                                text = 0x154A;
                            } else {
                                text = 0x1508;
                            }
                            break;
                        case 1:
                            text = 0x1507;
                            break;
                    }
                    break;
                case 0x1507:
                    if (!flag_getValue(FLAG_532_UNK)) {
                        flag_setValueTrue(FLAG_532_UNK);
                        _capod_entrypoint_14();
                    } else {
                        func_800C01A8(0x6B, 0);
                    }
                    break;
            }
            if (text) {
                _subaddiedialog_show(actor->marker, text, 0xF, actor->position, 0x98);
            }
            break;
        case 0x30:
            return _sujiggy_getJiggiesNeeded();
        case 0x2F:
            if (!flag_getValue(FLAG_532_UNK)) {
                event_sendToActorsOfType(0x1E7, 7, 0);
                func_800C01A8(0x6B, 0);
                _capod_entrypoint_13(actor->marker, 0, 5, 0x2020);
            }
            break;
        case 0x95:
            if (_sujiggy_isRequirementMet()) {
                func_80102424(actor, 2);
            } else {
                func_80102424(actor, 1);
            }
            break;
        case 0x52:
            view[0] = 1.0f / actor->scale * 180.0f;
            view[1] = actor_getModelRadius(actor) * 2.5f;
            view[2] = view[1] * 2.5f;
            view[3] = 1.0f / actor->scale * 120.0f;
            _gcdialogcamera_setFocusPosition(actor->position);
            _gcdialogcamera_setScaledView(view, actor->scale);
            break;
        default:
            return 0;
    }
    return 1;
}

ActorData* chjiggytemple_actor1E7_getActorData()
{
    return &D_8080092C_chjiggytemple;
}

void chjiggytemple_actor1E7_init(Actor *this) {
    s32 mode = map_getReturnMap();
    s32 cut;

    if (flag_getValue(FLAG_532_UNK) && (mode == 1 || _sujiggy_isRequirementMet())) {
        func_80101FDC(this, 4);
    }
    _chdoormake_openToOffset(this, 0.0f, 90.0f, actor_getModelHeight(this), 2, -1);
    _chdoormake_setMotionSpeed(this, 1.0f);
    _chdoormake_entrypoint_6(this, 0.5f);
    _chdoormake_entrypoint_7(this, 0.5f);
    _chdoormake_setPreset(this, 5);
    _chdoormake_entrypoint_9(this, 1, 0x12, 0x10);
    if (flag_getValue(FLAG_532_UNK)) {
        cut = _glcutDll_getCutsceneId();
        if (!_sujiggy_isRequirementMet() && cut != 0x67 && cut != 0x7A) {
            event_sendToActor(this, 8, 0);
        }
    }
}

void chjiggytemple_actor1E7_eventHandler(s32 arg0, s32 arg1) {
    if (arg1 == 7) {
        _chdoor_eventHandler(arg0, arg1);
    } else {
        _chdoor_eventHandler(arg0, arg1);
    }
}

ActorData* chjiggytemple_actor4B2_getActorData()
{
    return &D_80800974_chjiggytemple;
}

void chjiggytemple_updateSound(Actor *actor) {
    _subaddieaudioloop_update(actor, actor->position, 1, D_808009BC_chjiggytemple);
    *((u8 *)actor + 0x24) = _subaddieaudioloop_setActive(*((u8 *)actor + 0x24), actor->position, 1, D_808009D0_chjiggytemple, 0);
}

void chjiggytemple_actor4B2_update(Actor *actor) {
    f32 delta = time_getDelta();
    s32 finished = FALSE;
    f32 target[3];

    if (((Struct_chjiggytemple_beam *)actor)->progress < 1.0f) {
        ((Struct_chjiggytemple_beam *)actor)->progress += delta * ((Struct_chjiggytemple_beam *)actor)->speed;
        if (((Struct_chjiggytemple_beam *)actor)->progress >= 1.0f) {
            ((Struct_chjiggytemple_beam *)actor)->progress = 1.0f;
            finished = TRUE;
        }
    }
    if (((Struct_chjiggytemple_beam *)actor)->emitter == 0) {
        ml_vec3f_sum(target, actor->position, D_80800A24_chjiggytemple);
        ((Struct_chjiggytemple_beam *)actor)->emitter = func_800B53A4(0x32);
        particleEmitter_disableAutoFree(((Struct_chjiggytemple_beam *)actor)->emitter);
        ((Struct_chjiggytemple_beam *)actor)->emitter = func_800BABB8(((Struct_chjiggytemple_beam *)actor)->emitter, actor->position, target, 1.0f, D_808009E0_chjiggytemple);
    }
    particleEmitter_emitN(((Struct_chjiggytemple_beam *)actor)->emitter, 4);
    if (_glcutDll_isCutsceneActive(0x67)) {
        if (((Struct_chjiggytemple_beam *)actor)->unk30 == 0) {
            ((Struct_chjiggytemple_beam *)actor)->unk30 = camShake_play(0, 0.0f, 1.0f) + 1;
        }
        camShake_setStrength(((Struct_chjiggytemple_beam *)actor)->unk30 - 1, 10.0f);
    }
    switch (actor->unk70_10) {
        case 1:
            if (_glcutDll_isCutsceneActive(0x67)) {
                rumble_playEven(0, 0.75f, 0.5f);
                chjiggytemple_updateSound(actor);
            }
            break;
        case 2:
            ((Struct_chjiggytemple_beam *)actor)->alpha = func_800F3780(((Struct_chjiggytemple_beam *)actor)->progress, D_80800A30_chjiggytemple, 4);
            if (finished) {
                _capod_entrypoint_14();
                _sujiggy_startWorldCutscene(_sujiggy_getChallengeCount() - 1, 0);
            }
            chjiggytemple_updateSound(actor);
            break;
    }
}

void chjiggytemple_actor4B2_draw(Actor *this, Gfx **gfx) {
    f32 sp34[3];
    f32 yaw;
    f32 sp24[3];
    f32 d;

    coords_setTargetRotation(sp34);
    *(f32 *)((u8 *)this + 0x48) = sp34[1];
    func_80101870(this, gfx);
    if (0.0f < *(f32 *)((u8 *)this + 0x1C)) {
        _sufade_addColor(*(f32 *)((u8 *)this + 0x1C) * 255.0f, D_80800A50_chjiggytemple);
    }
    camera_getCoords(sp24);
    if (ml_getYawBetweenIfDistinct(this->position, sp24, &yaw)) {
        d = mlAbsF(ml_balancedNormalizeAngle_diff_f(yaw, sp34[1])) / 25.0f;
        if (d < 1.0f) {
            _sufade_addColor((1.0f - d) * 100.0f, D_80800A50_chjiggytemple);
        }
    }
}

void chjiggytemple_actor4B2_free(Struct_chjiggytemple_beam *actor) {
    if (actor->emitter) {
        partEmitMgr_freeEmitter(actor->emitter);
        actor->emitter = 0;
    }
    if (actor->unk30) {
        camShake_stop(actor->unk30 - 1);
        actor->unk30 = 0;
    }
    if (actor->sound) {
        actor->sound = _subaddieaudioloop_freeSource(actor->sound);
    }
}

s32 chjiggytemple_actor4B2_eventHandler(Actor *actor, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 0x95:
            if (!_glcutDll_isCutsceneActive(0x67) && !_glcutDll_isCutsceneActive(0x7A)) {
                actor_mark_delete(actor);
            } else {
                _capod_entrypoint_13(actor->marker, 0, 0x14, 0x2820);
            }
            break;
        case 0xB:
            func_80101FDC(actor, 2);
            ((Struct_chjiggytemple_beam *)actor)->progress = 0.0f;
            ((Struct_chjiggytemple_beam *)actor)->speed = 2.0f;
            return 3;
        default:
            return 0;
    }
    return 1;
}
