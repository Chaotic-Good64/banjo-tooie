#include "common.h"
#include "gameflags.h"
#include "core2/1ECD070.h"

typedef struct {
    u16 unk0;
    u8 pad2[6];
} Struct_chdinofamilymissing_State;

typedef struct {
    f32 duration;
    u16 animId;
    u16 unk6;
} Struct_chdinofamilymissing_anim;

f32 actor_getModelHeight(Actor *);
f32 actor_getModelRadius(Actor *);
void _sudeflect_updateCylinderCollisions(f32 *, f32, f32, f32, s32);
s32 actor_hasPassedPathProgress(Actor *, f32);
void _subaddiedialog_show(ActorMarker *, s32, s32, f32 *, s32);
void _subaddieaudioquick_playAtAnimTime(Actor *, f32 *, s32 *, f32);
s32 _subaddiedialog_isPlayerPressingButton(f32 *, s32, s32);
void func_80105834(Actor *);
s32 actor_isAtPathEnd(Actor *);
void _glcutDll_setCutscene(u32, u32, u32);
void actor_mark_delete(Actor *);
void flag_setValueFalse(s32);
void func_80102424(Actor *, s32);
void flag_setValueTrue(s32);
s32 event_sendToActorsOfType(s32, s32, s32);
void chdinofamilyfx_updateEffects(Actor *arg0);
f32 actor_getAnimTimer(Actor *);
void actor_setPathSpeed(Actor*, f32);
void _gcdialogcamera_setScaledView(f32 *, f32);

s32 chdinofamilymissing_startScene(Actor *this, s32 arg1);
void chdinofamilymissing_updatePathSpeed(Actor *actor);

void chdinofamilymissing_update(Actor *this);
void actor_drawWithOnscreenEvent(Actor *, GraphicsBuffers *);
void chdinofamilymissing_init(s32 arg0);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chdinofamilymissing_eventHandler(Actor *actor, s32 arg1, s32 arg2);

Struct_chdinofamilymissing_anim D_80800660_chdinofamilymissing[8] = {
    { 0.0f, 0, 0 },
    { 0.5f, 332, 1 },
    { 0.35f, 332, 1 },
    { 2.2f, 1016, 1 },
    { 2.2f, 1016, 1 },
    { 2.2f, 1016, 1 },
    { 2.2f, 1016, 1 },
    { 2.2f, 1016, 1 },
};

s32 D_808006A0_chdinofamilymissing[3] = { 0x0013044C, 0x000A00B3, 0x00000000 };

Vec2f D_808006AC_chdinofamilymissing[4] = {
    { 0.0f, 1.0f },
    { 0.25f, 0.75f },
    { 0.5f, 1.0f },
    { 0.75f, 0.75f },
};

f32 D_808006CC_chdinofamilymissing[4] = { 200.0f, 100.0f, 200.0f, 100.0f };

ActorData D_808006DC_chdinofamilymissing = {
    /*0x0*/ 0x12B,
    /*0x2*/ 0x293,
    /*0x4*/ 0x6CC,
    /*0x6*/ 1,
    /*0x8*/ D_80800660_chdinofamilymissing,
    /*0xC*/ chdinofamilymissing_update,
    /*0x10*/ chdinofamilymissing_update,
    /*0x14*/ actor_drawWithOnscreenEvent,
    /*0x18*/ 0x1388,
    /*0x1A*/ 0,
    /*0x1C*/ 2.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x84,
    /*0x26*/ 0x100,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chdinofamilymissing_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x5406,
    /*0x40*/ chdinofamilymissing_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

void chdinofamilymissing_init(s32 arg0) {
    s32 temp_v0;

    temp_v0 = map_getCurrent();
    switch (temp_v0) {                              /* irregular */
    case 0x114:
        if (_glcutDll_isCutsceneActive(0x35) == 0) {
            actor_mark_delete(arg0);
            return;
        }
        return;
    case 0x118:
        if (_glcutDll_isSpecialCutsceneActive() != 0) {
            if (actor_getPathState(arg0) != 0) {
                actor_mark_delete(arg0);
                return;
            }
            func_80102424(arg0, 7);
            return;
        }
        if ((_glcutDll_isCutsceneActive(0x35) == 0) || (actor_getPathState(arg0) == 0)) {
            if ((flag_getValue(FLAG_08A_UNK) != 0) && (actor_getPathState(arg0) == 0)) {
                func_80102424(arg0, 5);
                return;
            }
            actor_mark_delete(arg0);
            return;
        }
        break;
    default:
        actor_mark_delete(arg0);
        break;
    }
}

void chdinofamilymissing_update(Actor *this) {
    _sudeflect_updateCylinderCollisions(this->position, actor_getModelHeight(this), 0, actor_getModelRadius(this), 0xA);
    switch (this->unk70_10) {
        case 1:
            chdinofamilymissing_updatePathSpeed(this);
            func_80105834(this);
            if (actor_hasPassedPathProgress(this, 0.15f)) {
                _subaddiedialog_show(this->marker, 0x17CD, 0xF, this->position, 0x39);
            }
            if (actor_isAtPathEnd(this)) {
                _glcutDll_setCutscene(0x118, -1, 0x35);
                actor_mark_delete(this);
            }
            _subaddieaudioquick_playAtAnimTime(this, this->position, D_808006A0_chdinofamilymissing, 0.47f);
            break;
        case 2:
            if (actor_isAtPathEnd(this)) {
                flag_setValueFalse(FLAG_588_UNK);
                func_80102424(this, 3);
                this->unk74_0 = 0;
            } else {
                chdinofamilymissing_updatePathSpeed(this);
                func_80105834(this);
            }
            _subaddieaudioquick_playAtAnimTime(this, this->position, D_808006A0_chdinofamilymissing, 0.47f);
            break;
        case 3:
            if (actor_isAtPathEnd(this)) {
                flag_setValueTrue(FLAG_08A_UNK);
                event_sendToActorsOfType(0x290, 0x33, 2);
                func_80102424(this, 4);
            }
            break;
        case 4:
            break;
        case 5:
            _sudeflect_updateCylinderCollisions(this->position, this->scale * 235.0f, 0, this->scale * 179.0f, 0x1E);
            if (_subaddiedialog_isPlayerPressingButton(this->position, 0x258, 0)) {
                _subaddiedialog_show(this->marker, 0x17CE, 0xF, this->position, 0x39);
            }
            break;
    }
    _chdinofamilyfx_updateEffects(this);
}

s32 chdinofamilymissing_startScene(Actor *this, s32 arg1) {
    switch (map_getCurrent()) {
        case 0x114:
            if (_glcutDll_isCutsceneActive(0x35)) {
                func_80102424(this, 1);
                _capod_entrypoint_13(this->marker, NULL, 5, 0x2831);
                return 1;
            }
            break;
        case 0x118:
            if (_glcutDll_isCutsceneActive(0x35) && actor_getPathState(this)) {
                func_80102424(this, 2);
                _capod_entrypoint_13(this->marker, NULL, 0xC, 0x2831);
                return 1;
            }
            if (_glcutDll_isCutsceneActive(0x38) && actor_getPathState(this)) {
                actor_mark_delete(this);
                return 1;
            }
    }
    return 0;
}

void chdinofamilymissing_updatePathSpeed(Actor *actor) {
    f32 speed = func_800F3780(actor_getAnimTimer(actor), D_808006AC_chdinofamilymissing, 4);

    actor_setPathSpeed(actor, (actor->unk70_10 == 1 ? 0.75f : 1.0f) * (speed * 1200.0f));
}

s32 chdinofamilymissing_eventHandler(Actor *actor, s32 arg1, s32 arg2) {
    switch (arg1) {
    case 0x49:
        return chdinofamilymissing_startScene(actor, arg2);
    case 0x1F:
        actor_preDraw(actor);
        if (D_80800660_chdinofamilymissing[actor->unk70_10].animId == 0x14D) {
            modelRender_setAppendageVisibility(3, 1);
        } else {
            modelRender_setAppendageVisibility(1, 0);
            modelRender_setAppendageVisibility(2, 1);
            modelRender_setAppendageVisibility(3, 2);
        }
        return 1;
    case 0x52:
        _gcdialogcamera_setFocusPosition(actor->position);
        _gcdialogcamera_setScaledView(D_808006CC_chdinofamilymissing, actor->scale);
        return 3;
    case 0xB:
        if (arg2 == 0xC && _glcutDll_isCutsceneActive(0x35)) {
            if (flag_getValue(FLAG_189_UNK) && flag_getValue(FLAG_15E_UNK)) {
                _glcutDll_setCutscene(0x114, -1, 0x38);
                return 3;
            }
            if (!flag_getValue(FLAG_15E_UNK) || flag_getValue(FLAG_189_UNK) || !flag_getValue(FLAG_15F_UNK)) {
                _glcutDll_finishMapTransition();
            }
        }
        return 3;
    }
    return 0;
}

ActorData* chdinofamilymissing_getActorData()
{
    return &D_808006DC_chdinofamilymissing;
}
