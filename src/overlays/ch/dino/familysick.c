#include "common.h"
#include "gameflags.h"
#include "core2/1ECD070.h"
#include "props.h"

typedef struct {
    s32 unk0[3];
} Struct_chdinofamilysick_color;

void ml_lerpColor(s32 *, s32 *, s32 *, f32);
s32 actor_preDraw(Actor *);
void *actor_getPathState(Actor *);
void *_chdinofamilysick_getTaxiCallbacks(void);
s32 flag_getValue(s32);
s32 _subaddietaxi_isInteractionAllowed(Actor*, s32);
s32 actor_getAnimIndex(Actor *);
void modelRender_setAppendageVisibility(s32, s32);
void actor_setAnimTimer(Actor *, f32);
s32 _glcutDll_isSpecialCutsceneActive();
void actor_mark_delete(Actor *);
s32 _subaddietaxi_claimRouteAndSaveDestination(Actor*, s32, s32*, s32);
s32 taxi_getState(s32);
void _gcdialogcamera_setFocusPosition(f32 *);
void _gcdialogcamera_setScaledView(f32 *, f32);
void light_setColors(s32, u32[3]);
s32 actor_isAtPathEnd(Actor *);
void _glcutDll_setCutscene(u32, u32, u32);
void actorMarker_mark_delete(ActorMarker *);
s32 actor_hasPassedPathProgress(Actor*, f32);
void flag_setValueFalse(s32);
s32 event_sendToActorsOfType(s32, s32, s32);
void chdinofamilyfx_updateEffects(Actor *arg0);
s32 _glcutDll_isCutsceneActive(u32);
void _capod_entrypoint_13(ActorMarker *, ActorMarker *, u32, u32);
s32 light_createNew(void);
f32 actor_getModelRadius(Actor *);
void light_setNearFar(s32, f32, f32);
void spawnQueue_bundle_s32_2(s32, u32, u32, u32);
void light_setFlags(s32, s32);
void light_setPosition(s32, f32[3]);
s32 _subaddiedialog_isPlayerPressingButton(f32*, s32, s32);
s32 _subaddiedialog_show(ActorMarker*, u32, u32, f32*, u32);
void _sudeflect_updateCylinderCollisions(f32[3], f32, f32, f32, s32);
void flag_setValueTrue(s32);
void func_80102424(Actor*, s32);
s32 _subaddietaxi_spawn();
void _chbaddiesetup_addCallbackWithSixArgs(s32 *, s32, s32, s32, s32, u32, ActorMarker *);
s32 map_getCurrent();                               /* extern */
f32 actor_getAnimTimer(Actor *);
void actor_setPathSpeed(Actor*, f32);

f32 chdinofamilysick_getTaxiHeight(s32 arg0, s32 arg1);
void chdinofamilysick_updateTaxiState(void *arg0, s32 arg1);
void chdinofamilysick_updatePath(Actor *actor);

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chdinofamilysick_Anim;

s32 chdinofamilysick_updateTaxi(s32 arg0, s32 arg1, s32 arg2);
void chdinofamilysick_queueTaxiSpawn(s32 arg0, s32 *arg1, u32 arg2, ActorMarker *arg3);
void chdinofamilysick_actor291_update(Actor *arg0);
void func_80105834(Actor*);
void actor_drawWithOnscreenEvent(Actor *, GraphicsBuffers *);
void *func_80108ED0();
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chdinofamilysick_actor291_eventHandler(Actor *actor, s32 arg1, s32 arg2);
void chdinofamilysick_actor52D_update(Actor *actor);
void chdinofamilysick_actor52D_init(s32 *arg0);
s32 chdinofamilysick_actor52D_eventHandler(Actor *actor, s32 arg1, s32 arg2);

void *D_80800E60_chdinofamilysick[2] = {
    chdinofamilysick_updateTaxi,
    chdinofamilysick_queueTaxiSpawn,
};

Struct_chdinofamilysick_Anim D_80800E68_chdinofamilysick[6] = {
    { 0.0f, 0, 0 },
    { 8.4f, 0x3F7, 1 },
    { 8.4f, 0x3F7, 1 },
    { 8.4f, 0x3F7, 1 },
    { 8.4f, 0x3F7, 1 },
    { 8.4f, 0x3F7, 1 },
};

f32 D_80800E98_chdinofamilysick[4] = { 200.0f, 100.0f, 200.0f, 100.0f };

ActorData D_80800EA8_chdinofamilysick = {
    /*0x0*/ 0x129,
    /*0x2*/ 0x291,
    /*0x4*/ 0x89B,
    /*0x6*/ 1,
    /*0x8*/ D_80800E68_chdinofamilysick,
    /*0xC*/ chdinofamilysick_actor291_update,
    /*0x10*/ func_80105834,
    /*0x14*/ actor_drawWithOnscreenEvent,
    /*0x18*/ 0x1388,
    /*0x1A*/ 0,
    /*0x1C*/ 2.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x84,
    /*0x26*/ 0x120,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ NULL,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x5404,
    /*0x40*/ chdinofamilysick_actor291_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

Struct_chdinofamilysick_Anim D_80800EF0_chdinofamilysick[8] = {
    { 0.0f, 0, 0 },
    { 8.4f, 0x3F7, 1 },
    { 8.4f, 0x3F7, 1 },
    { 2.2f, 0x3F8, 1 },
    { 0.5f, 0x14C, 1 },
    { 0.35f, 0x14C, 1 },
    { 2.2f, 0x3F8, 1 },
    { 2.2f, 0x3F8, 1 },
};

Struct_chdinofamilysick_color D_80800F30_chdinofamilysick = { { 0, 255, 0 } };
Struct_chdinofamilysick_color D_80800F3C_chdinofamilysick = { { 255, 255, 255 } };

Vec2f D_80800F48_chdinofamilysick[4] = {
    { 0.0f, 1.0f },
    { 0.25f, 0.75f },
    { 0.5f, 1.0f },
    { 0.75f, 0.75f },
};

f32 D_80800F68_chdinofamilysick[4] = { 200.0f, 100.0f, 200.0f, 100.0f };

ActorData D_80800F78_chdinofamilysick = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x52D,
    /*0x4*/ 0x89B,
    /*0x6*/ 1,
    /*0x8*/ D_80800EF0_chdinofamilysick,
    /*0xC*/ chdinofamilysick_actor52D_update,
    /*0x10*/ chdinofamilysick_actor52D_update,
    /*0x14*/ actor_drawWithOnscreenEvent,
    /*0x18*/ 0x7D0,
    /*0x1A*/ 0,
    /*0x1C*/ 2.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x84,
    /*0x26*/ 0x120,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chdinofamilysick_actor52D_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x5406,
    /*0x40*/ chdinofamilysick_actor52D_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

void *chdinofamilysick_getTaxiCallbacks(void) {
    return D_80800E60_chdinofamilysick;
}

void chdinofamilysick_actor291_update(Actor *arg0) {
    switch (arg0->unk70_10) {
        case 1:
            if (_subaddiedialog_isPlayerPressingButton(arg0->position, 0x258, 0)) {
                _subaddiedialog_show(arg0->marker, 0x17C7, 0xF, arg0->position, 0x39);
            }
            _sudeflect_updateCylinderCollisions(arg0->position, arg0->scale * 235.0f, 0, arg0->scale * 179.0f, 0x1E);
            break;
        case 3:
            if (_subaddietaxi_updateTransition(arg0, 2)) {
                flag_setValueTrue(FLAG_189_UNK);
                func_80102424(arg0, 5);
            }
            break;
        case 4:
            if (_subaddietaxi_updateFall(arg0, 2) && _subaddietaxi_loadLocation(arg0, 2)) {
                func_80102424(arg0, 1);
            }
            _sudeflect_updateCylinderCollisions(arg0->position, arg0->scale * 235.0f, 0, arg0->scale * 179.0f, 0x1E);
            break;
        case 5:
            if (_subaddiedialog_isPlayerPressingButton(arg0->position, 0x258, 0)) {
                _subaddiedialog_show(arg0->marker, 0x17C8, 0xF, arg0->position, 0x39);
            }
            _sudeflect_updateCylinderCollisions(arg0->position, arg0->scale * 235.0f, 0, arg0->scale * 179.0f, 0x1E);
            break;
    }
    _subaddietaxi_saveLocation(arg0, 2);
    _chdinofamilyfx_updateEffects(arg0);
}

f32 chdinofamilysick_getTaxiHeight(s32 arg0, s32 arg1) {
    s32 sp1C;

    _gccubesearch_findPropsByActorId(0x52D, &sp1C, 1);
    _nodeprop_getPosition(sp1C, arg1);
    return (f32) _gspropctrl_entrypoint_12(sp1C);
}

void chdinofamilysick_updateTaxiState(void *arg0, s32 arg1)
{
  s32 temp_v0;
  s32 *new_var;
  temp_v0 = taxi_getState(arg1);
  switch (temp_v0)
  {
    s32 sp24;
    case 1:
      func_80102424(arg0, 1);
      return;

    case 3:
      _subaddietaxi_startFall(arg0, arg1, 4);
      return;

    case 4:
      new_var = &sp24;
      *((f32 *) (((s8 *) arg0) + 0x48)) = chdinofamilysick_getTaxiHeight(arg1, (s32) new_var);
      func_80102424(arg0, 3);
      _subaddietaxi_startTransition(arg0, arg1, new_var, -1);
      return;

    case 6:
      func_80102424(arg0, 5);
      return;

  }

}

void chdinofamilysick_queueTaxiSpawn(s32 arg0, s32 *arg1, u32 arg2, ActorMarker *arg3) {
    void *unused = &arg0;

    _chbaddiesetup_addCallbackWithSixArgs((s32 *)&_subaddietaxi_spawn, arg0, arg1[0], arg1[1], arg1[2], arg2, arg3);
}

s32 chdinofamilysick_updateTaxi(s32 arg0, s32 arg1, s32 arg2) {
    if (map_getCurrent() == 0x121) {
        chdinofamilysick_getTaxiHeight(arg0, arg2);
        return 2;
    }
    return 1;
}

s32 chdinofamilysick_actor291_eventHandler(Actor *actor, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 0x3E:
            if (actor->unk70_10 == 1 || actor->unk70_10 == 2 || actor->unk70_10 == 4) {
                if (flag_getValue(FLAG_15D_UNK) && _subaddietaxi_isInteractionAllowed(actor, 2)) {
                    func_80102424(actor, 2);
                }
                return 1;
            }
            return 0;
        case 0x44:
            chdinofamilysick_updateTaxiState(actor, arg2);
            return 1;
        case 0x1F:
            actor_preDraw(actor);
            if (actor_getAnimIndex(actor) == 0x3F7) {
                modelRender_setAppendageVisibility(3, 1);
            } else {
                modelRender_setAppendageVisibility(1, 0);
                modelRender_setAppendageVisibility(2, 1);
                modelRender_setAppendageVisibility(3, 2);
            }
            return 1;
        case 0x37:
            actor_setAnimTimer(actor, 0);
            return 1;
        case 0x95:
            if (_glcutDll_isSpecialCutsceneActive()) {
                actor_mark_delete(actor);
            } else if (actor->unk7A_5) {
                if (flag_getValue(FLAG_189_UNK) || flag_getValue(FLAG_15E_UNK)) {
                    actor_mark_delete(actor);
                } else if (!_subaddietaxi_claimRouteAndSaveDestination(actor, 2, (s32 *)&_chdinofamilysick_getTaxiCallbacks, 7)) {
                    actor_mark_delete(actor);
                }
            } else {
                if (taxi_getState(2) == 6 || flag_getValue(FLAG_189_UNK) || flag_getValue(FLAG_15E_UNK)) {
                    actor_mark_delete(actor);
                }
            }
            return 1;
        case 0x52:
            _gcdialogcamera_setFocusPosition(actor->position);
            _gcdialogcamera_setScaledView(D_80800E98_chdinofamilysick, actor->scale);
            return 3;
        default:
            return 0;
    }
}

ActorData* chdinofamilysick_actor291_getActorData()
{
    return &D_80800EA8_chdinofamilysick;
}

void chdinofamilysick_actor52D_init(s32 *arg0) {
    s32 temp_v0;

    temp_v0 = map_getCurrent();
    switch (temp_v0) {                              /* irregular */
    case 0x114:
        if (_glcutDll_isCutsceneActive(0x38) == 0) {
            actorMarker_mark_delete(*arg0);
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
        if (_glcutDll_isCutsceneActive(0x38) == 0) {
            if (actor_getPathState(arg0) == 0) {
                if ((flag_getValue(FLAG_189_UNK) == 0) && (flag_getValue(FLAG_15E_UNK) != 0)) {
                    func_80102424(arg0, 6);
                    return;
                }
                actor_mark_delete(arg0);
                return;
            }
            actor_mark_delete(arg0);
            return;
        }
        break;
    case 0x121:
        if (flag_getValue(FLAG_189_UNK) != 0) {
            if (flag_getValue(FLAG_15E_UNK) != 0) {
                func_80102424(arg0, 3);
                return;
            }
            func_80102424(arg0, 1);
            return;
        }
        actorMarker_mark_delete(*arg0);
        return;
    default:
        actorMarker_mark_delete(*arg0);
        break;
    }
}

void chdinofamilysick_actor52D_update(Actor *actor) {
    s32 color[3];

    switch (actor->unk70_10) {
        case 1:
            if (_subaddiedialog_isPlayerPressingButton(actor->position, 0x258, 0)) {
                _subaddiedialog_show(actor->marker, 0x17C8, 0xF, actor->position, 0x39);
            }
            break;
        case 2: {
            Struct_chdinofamilysick_color from = D_80800F30_chdinofamilysick;
            Struct_chdinofamilysick_color to = D_80800F3C_chdinofamilysick;

            ml_lerpColor(color, from.unk0, to.unk0, actor_getAnimTimer(actor));
            light_setColors(actor->unk54s, color);
            break;
        }
        case 3:
            if (_subaddiedialog_isPlayerPressingButton(actor->position, 0x258, 0)) {
                _subaddiedialog_show(actor->marker, 0x17C9, 0xF, actor->position, 0x39);
            }
            _sudeflect_updateCylinderCollisions(actor->position, actor->scale * 235.0f, 0, actor->scale * 179.0f, 0x1E);
            break;
        case 4:
            if (actor_isAtPathEnd(actor)) {
                _glcutDll_setCutscene(0x118, -1, 0x38);
                actorMarker_mark_delete(actor->marker);
            } else {
                if (actor_hasPassedPathProgress(actor, 0.15f)) {
                    _subaddiedialog_show(actor->marker, 0x180D, 0xF, actor->position, 0x39);
                }
                chdinofamilysick_updatePath(actor);
            }
            break;
        case 5:
            if (actor_isAtPathEnd(actor)) {
                flag_setValueFalse(FLAG_189_UNK);
                event_sendToActorsOfType(0x290, 0x33, 0);
                func_80102424(actor, 6);
                actor->unk74_0 = 0;
            } else {
                chdinofamilysick_updatePath(actor);
            }
            break;
        case 6:
            if (_subaddiedialog_isPlayerPressingButton(actor->position, 0x258, 0)) {
                _subaddiedialog_show(actor->marker, 0x17CA, 0xF, actor->position, 0x39);
            }
            break;
    }
    _sudeflect_updateCylinderCollisions(actor->position, actor->scale * 235.0f, 0, actor->scale * 179.0f, 0x1E);
    _chdinofamilyfx_updateEffects(actor);
}

void chdinofamilysick_updatePath(Actor *actor) {
    f32 speed = func_800F3780(actor_getAnimTimer(actor), D_80800F48_chdinofamilysick, 4);

    actor_setPathSpeed(actor, (actor->unk70_10 == 4 ? 0.75f : 1.0f) * (speed * 1200.0f));
    func_80105834(actor);
}

s32 chdinofamilysick_actor52D_eventHandler(Actor *actor, s32 arg1, s32 arg2) {
    f32 position[3];

    switch (arg1) {
        case 0x49:
            switch (map_getCurrent()) {
                case 0x114:
                    if (_glcutDll_isCutsceneActive(0x38)) {
                        func_80102424(actor, 4);
                        _capod_entrypoint_13(actor->marker, NULL, 5, 0x2831);
                        actor->unk74_0 = 0;
                        return 1;
                    }
                    break;
                case 0x118:
                    if (_glcutDll_isCutsceneActive(0x38)) {
                        if (actor_getPathState(actor)) {
                            func_80102424(actor, 5);
                            _capod_entrypoint_13(actor->marker, NULL, 0xC, (flag_getValue(FLAG_08A_UNK) && flag_getValue(FLAG_15F_UNK) ? 0 : 0x100) | 0x2831);
                            actor->unk74_0 = 0;
                            return 1;
                        }
                        actor_mark_delete(actor);
                        return 0;
                    }
                    break;
                case 0x121:
                    if (_glcutDll_isCutsceneActive(0x71)) {
                        actor->unk54s = light_createNew();
                        light_setNearFar(actor->unk54s, actor_getModelRadius(actor) * 1.5f, actor_getModelRadius(actor) * 2.0f);
                        spawnQueue_bundle_s32_2(actor->unk54s, 0, 0xFF, 0);
                        light_setFlags(actor->unk54s, 3);
                        ml_getOffsetFromPitchYaw(position, 45.0f, actor->rotation[1], actor_getModelRadius(actor) * 2.0f);
                        ml_vec3f_add(position, actor->position);
                        light_setPosition(actor->unk54s, position);
                        func_80102424(actor, 2);
                        return 1;
                    }
                    break;
            }
            return 0;
        case 0x1F:
            actor_preDraw(actor);
            if (actor_getAnimIndex(actor) == 0x3F7) {
                modelRender_setAppendageVisibility(3, 1);
            } else {
                modelRender_setAppendageVisibility(1, 0);
                modelRender_setAppendageVisibility(2, 1);
                modelRender_setAppendageVisibility(3, 2);
            }
            return 1;
        case 0x33:
            func_80102424(actor, 3);
            return 1;
        case 0x52:
            _gcdialogcamera_setFocusPosition(actor->position);
            _gcdialogcamera_setScaledView(D_80800F68_chdinofamilysick, actor->scale);
            return 3;
        default:
            return 0;
    }
}

ActorData* chdinofamilysick_actor52D_getActorData()
{
    return &D_80800F78_chdinofamilysick;
}
