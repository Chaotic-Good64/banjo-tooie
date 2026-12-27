#include "common.h"
#include "gameflags.h"

typedef struct {
    u32 romOffsets; /* two halves of the target map id's place in the ROM */
    s16 exitId;
    s16 textId;
} Struct_chsilo_Destination;

typedef struct {
    s16 unk0;
    s16 unk2;
} Struct_chsilo_arg2;

s32 activePlayer_canPerformAction(s32, s32);
s32 activePlayer_pushOutOfSphere(f32[3], f32, f32);
s32 activePlayer_launchToPosition(f32 *);
void activePlayer_checkInterrupt(s32);
void func_80090708(s32);
void activePlayer_setPendingCoords(f32[3]);
s32 gctransitionDll_startMapTransitionStyle(s32);
s32 actor_getDrawListIndex(void);
void character_popControlFlags(s32);
void character_pushControlFlags(s32, u32);
s32 character_checkInterrupt(s32, u32);
void character_setControlState(s32, s32);
void *event_getPointerArg(void);
s32 actor_preDraw(Actor *);
void actor_drawWithOnscreenEvent(Actor *, GraphicsBuffers *);
void func_80102424(Actor *, s32);
void actor_setDrawListMask(Actor *, s32);
s32 player_isCachedWithinRange(f32 *, s32);
s32 player_isCachedInCylinder(f32[3], s32, s32, s32);
void activePlayer_getCoords(f32 *);
s32 activePlayer_includedInTransformMask(s32);
void *actor_getAdditionalMem(Actor *, u32);
s32 actor_isAnimAt(Actor *, f32);
s32 actor_isAnimStopped(Actor *);
s32 character_getActiveIndex(void);
s32 flag_getAndSetValue(GameFlag, s32);
void game_setMapTransitionWithStyle(s32, s32);
void ml_translateAngleDist(f32[3], f32, f32);
void modelRender_setAppendageVisibility(s32, s32);
void rom_read_word(u32, u32 *);
f32 time_getDelta(void);
u32 _gcgoto_warpToMap(u32, u32);
void _gcnewoption_update(void *);
void _gcnewoption_draw(void *, GraphicsBuffers *);
void _gcnewoption_initActor(Actor *, u32, u32 (*)(), u32, s32);
void _gcnewoption_freeActor(Actor *, u32);
void _gcnewoption_setOptionCount(void *, u32);
void _gcnewoption_setTotalOptionCount(void *, u32);
void _gcnewoption_setMode(void *, u8);
void _gcnewoption_start(void *);
void _gcnewoption_setOptionText(void *, u32, s16);
void _gcnewoption_setTitleScroll(void *, u32, u32, u32, f32);
void _gcnewoption_setOptionTextId(void *, s32, s16);
void _gcnewoption_setTitleTextId(void *, u32);
u32 _gcnewoption_setNoTitle();
void _gcnewoption_setLayout(void *, s32, s32, s32, f32, f32);
void _gcnewoption_setTransitionDelay(void *, f32);
Prop *_nodeprop_findByActorIdAndPosition_f32(s32, f32[3]);
void _nodeprop_getPosition(Prop *, f32[3]);
void _plcamera_setCameraActive(s32, s32);
void _subaddieDll_entrypoint_4(Actor *, u32);
s32 _subaddieaudioloop_update(Actor *, f32 *, u32, u32 *);
void _subaddieaudioquick_playSound(Actor *, f32 *, s32 *);
s32 _subaddiedialog_show(ActorMarker *, u32, u32, f32 *, u32);

s32 chtransparentfish_getMapId(s32 arg0);
void chsilo_showDialog(Actor *actor, s32 textId, s32 flags);
s32 chsilo_isAvailable(Actor *actor, s32 arg1);
s32 chsilo_countAvailable(Actor *actor);
void chsilo_setOptionTitle(Actor *actor, void *options);
void chsilo_buildOptions(Actor *actor, void *options);
void chfantasycannon_launchPlayer(Actor *actor);
void chsilo_setControlLock(Actor *actor, s32 arg1);
s32 chsilo_updateInterrupt(Actor *actor, s32 arg1);
s32 chsilo_setState(Actor *actor, s32 state);
void chsilo_setLaunchPosition(Actor *actor);
void chsilo_updatePrompt(Actor *actor);
ActorData *chsilo_getActorData(void);

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chsilo_Anim;

void chsilo_update(Actor *actor);
void func_80105834(Actor *);
void chsilo_draw(Actor *actor, GraphicsBuffers *arg1);
void chsilo_free(Actor *actor);
void *func_80108ED0();
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chsilo_eventHandler(Actor *actor, s32 arg1, Struct_chsilo_arg2 arg2);

s32 D_808012C0_chsilo[4] = { 0x0013051C, 0x000A00CC, 0x00166D60, 0x00000000 };
u32 D_808012D0_chsilo[4] = { 0x001305B9, 0x000E00F3, 0x010C0019, 0x00000000 };
s32 D_808012E0_chsilo[3] = { 0x001304C7, 0x00164E20, 0x00000000 };

Struct_chsilo_Destination D_808012EC_chsilo[7] = {
    { 0x61A0CC0, 4, 174 },
    { 0x5400B74, 6, 151 },
    { 0x5400290, 5, 155 },
    { 0x6E40A68, 5, 64 },
    { 0x5400C68, 7, 16 },
    { 0x5400CC8, 4, 101 },
    { 0x5400004, 4, 34 },
};

Struct_chsilo_Anim D_80801324_chsilo[12] = {
    { 0.0f, 0, 0 },
    { 0.0f, 0x4AA, 68 },
    { 1.7f, 0x4AA, 10 },
    { 1.7f, 0x4AA, 132 },
    { 1.7f, 0x4AA, 132 },
    { 1.7f, 0x4AA, 132 },
    { 1.6f, 0x4AA, 18 },
    { 1.7f, 0x4AA, 132 },
    { 1.7f, 0x4AA, 10 },
    { 1.7f, 0x4AA, 10 },
    { 1.6f, 0x4AA, 18 },
    { 1.7f, 0x4AA, 132 },
};

ActorData D_80801384_chsilo = {
    /*0x0*/ 0xB9,
    /*0x2*/ 0x19D,
    /*0x4*/ 0x917,
    /*0x6*/ 1,
    /*0x8*/ D_80801324_chsilo,
    /*0xC*/ chsilo_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chsilo_draw,
    /*0x18*/ 0x5DC,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0xA,
    /*0x26*/ 0x864,
    /*0x28*/ chsilo_free,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ NULL,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2002,
    /*0x40*/ chsilo_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 chtransparentfish_getMapId(s32 arg0) {
    u32 v;
    u32 sp28;
    u32 pad;
    u32 hi;
    u32 lo;

    v = D_808012EC_chsilo[arg0].romOffsets;
    lo = (v & 0xFFFF) + 0xB0000000;
    hi = (v & 0xFFFF0000) >> 0x10;
    if (lo & 2) {
        lo = (lo >> 2) << 2;
        rom_read_word(lo, &sp28);
        v = (sp28 & 0xFFFF0000) >> 0x10;
    } else {
        rom_read_word(lo, &sp28);
        v = sp28 & 0xFFFF;
    }
    if (hi != 0) {
        hi += 0xB0000000;
        if (hi & 2) {
            hi = (hi >> 2) << 2;
            rom_read_word(hi, &sp28);
            v += (sp28 & 0xFFFF0000) >> 0x10;
        } else {
            rom_read_word(hi, &sp28);
            v += sp28 & 0xFFFF;
        }
    }
    return v + 0xA0;
}

void chsilo_showDialog(Actor *actor, s32 textId, s32 flags) {
    if (!actor->unk74_30) {
        flags |= 6;
        _subaddiedialog_show(actor->marker, textId, flags, actor->position, 0x6F);
        actor->unk74_30 = TRUE;
    }
}

s32 chsilo_isAvailable(Actor *actor, s32 arg1) {
    if (arg1 == actor->unk6C_0) {
        return 0;
    }
    if (flag_getValue(arg1 + 0x32C) == 0) {
        return 0;
    }
    return 1;
}

s32 chsilo_countAvailable(Actor *actor) {
    s32 count = 0;
    s32 i;

    for (i = 1; i < 8; i++) {
        if (chsilo_isAvailable(actor, i)) {
            count++;
        }
    }
    return count;
}

void chsilo_setOptionTitle(Actor *actor, void *options) {
    _gcnewoption_setTitleTextId(options, 0x6F);
}

void chsilo_buildOptions(Actor *actor, void *options) {
    s32 count = 0;
    s32 i;

    for (i = 1; i < 8; i++) {
        if (chsilo_isAvailable(actor, i)) {
            _gcnewoption_setOptionText(options, count, i + 9);
            _gcnewoption_setOptionTextId(options, count, D_808012EC_chsilo[i - 1].textId);
            count++;
        }
    }
}

void chsilo_setSelectedSilo(Actor *arg0, s32 arg1)
{
  s32 var_s0;
  s32 var_s1;
  Actor *new_var;
  var_s1 = 0;
  var_s0 = 1;
  loop_1:
  if (chsilo_isAvailable(arg0, var_s0) != 0)
  {
 do { if (var_s1 == arg1) { (new_var = arg0)->unk58 = (f32) var_s0; return; } var_s1 += 1; } while (0);
    goto block_5;
  }

  block_5:
  var_s0 += 1;

  if (var_s0 == 8)
  {
    return;
  }
  goto loop_1;
}

void chfantasycannon_launchPlayer(Actor *actor) {
    activePlayer_launchToPosition(actor->actorDataf);
}

void chsilo_setControlLock(Actor *actor, s32 arg1) {
    if (arg1) {
        if (!actor->unk74_29) {
            character_pushControlFlags(character_getActiveIndex(), 0x33);
            actor->unk74_29 = TRUE;
        }
    } else if (actor->unk74_29) {
        character_popControlFlags(character_getActiveIndex());
        actor->unk74_29 = FALSE;
    }
}

s32 chsilo_updateInterrupt(Actor *actor, s32 arg1) {
    if (arg1) {
        if (!actor->unk64_19) {
            if (character_checkInterrupt(character_getActiveIndex(), 0x8B) != 2) {
                return FALSE;
            }
            actor->unk64_19 = TRUE;
        }
    } else if (actor->unk64_19) {
        character_checkInterrupt(character_getActiveIndex(), 0x90);
        actor->unk64_19 = FALSE;
    }
    return TRUE;
}

s32 chsilo_setState(Actor *actor, s32 state) {
    s32 characterIndex;
    s32 count;
    void *options;

    switch (actor->unk70_10) {
        case 1:
            _subaddieDll_entrypoint_4(actor, 1);
            break;
        case 2:
            flag_setValueTrue(actor->unk6C_0 + 0x32C);
            actor->unk64_20 = TRUE;
            actor->actorDataf[3] = 5.0f;
            break;
        case 6:
            actor->actorDataf[3] = 0.5f;
            break;
        case 5:
            _gcnewoption_freeActor(actor, 0);
            func_80090708(0);
            actor_setDrawListMask(actor, 2);
            break;
        case 8:
            chsilo_updateInterrupt(actor, 0);
            break;
        case 11:
            _plcamera_setCameraActive(character_getActiveIndex(), 1);
            break;
    }
    func_80102424(actor, state);
    switch (actor->unk70_10) {
        case 1:
            _subaddieDll_entrypoint_4(actor, 0);
            break;
        case 2:
            _subaddieaudioquick_playSound(actor, actor->position, D_808012C0_chsilo);
            break;
        case 6:
            _subaddieaudioquick_playSound(actor, actor->position, D_808012C0_chsilo);
            break;
        case 4:
            characterIndex = character_getActiveIndex();
            character_setControlState(characterIndex, 1);
            _plcamera_setCameraActive(characterIndex, 0);
            chsilo_setControlLock(actor, 1);
            activePlayer_getCoords(&actor->actorDataf[4]);
            break;
        case 5:
            count = chsilo_countAvailable(actor);
            _gcnewoption_initActor(actor, 0, _gcnewoption_setNoTitle, 0, 0x184F);
            options = actor_getAdditionalMem(actor, 0);
            _gcnewoption_setOptionCount(options, count > 5 ? 5 : count);
            _gcnewoption_setTotalOptionCount(options, count);
            _gcnewoption_setMode(options, 0);
            chsilo_setOptionTitle(actor, options);
            _gcnewoption_setTitleScroll(options, 0, 1, 3, 4.0f);
            _gcnewoption_setLayout(options, 0x41, 0x22, 0x20, 0.8f, 1.0f);
            _gcnewoption_setTransitionDelay(options, 0.1f);
            _gcnewoption_start(options);
            actor_setDrawListMask(actor, 0xA);
            break;
        case 10:
            func_80090708(2);
            _subaddieaudioquick_playSound(actor, actor->position, D_808012C0_chsilo);
            break;
        case 8:
            gctransitionDll_startMapTransitionStyle(0x10);
            chsilo_updateInterrupt(actor, 1);
            chsilo_setControlLock(actor, 1);
            ml_vec3f_copy(&actor->actorDataf[4], actor->position);
            actor->actorDataf[5] -= 150.0f;
            activePlayer_setPendingCoords(&actor->actorDataf[4]);
            _subaddieaudioquick_playSound(actor, actor->position, D_808012C0_chsilo);
            break;
        case 11:
            chsilo_setControlLock(actor, 1);
            chsilo_updateInterrupt(actor, 1);
            ml_vec3f_copy(&actor->actorDataf[4], actor->position);
            actor->actorDataf[5] -= 150.0f;
            activePlayer_setPendingCoords(&actor->actorDataf[4]);
            break;
        case 9:
            chsilo_setControlLock(actor, 0);
            actor->actorDataf[5] = actor->position[1] - 25.0f;
            activePlayer_setPendingCoords(&actor->actorDataf[4]);
            chfantasycannon_launchPlayer(actor);
            break;
    }
    return TRUE;
}

void chsilo_setLaunchPosition(Actor *actor) {
    Prop *prop;

    prop = _nodeprop_findByActorIdAndPosition_f32(0x309, actor->position);
    actor->unk6C_0 = actor->unk74_7 - 0x32;
    actor->scale = 1.0f;
    if (prop == NULL) {
        ml_vec3f_copy(actor->actorDataf, actor->position);
        ml_translateAngleDist(actor->actorDataf, actor->rotation[1] - 90.0f, 200.0f);
    } else {
        _nodeprop_getPosition(prop, actor->actorDataf);
    }
    actor_setDrawListMask(actor, 2);
    if (flag_getValue(actor->unk6C_0 + 0x32C)) {
        actor->unk64_20 = TRUE;
        if (flag_getAndSetValue(FLAG2_6BF_UNK, FALSE)
            && player_isCachedInCylinder(actor->position, actor->scale * 55.0f, actor->scale * 500.0f, actor->scale * -50.0f)) {
            chsilo_setState(actor, 8);
        } else {
            chsilo_setState(actor, 1);
        }
    } else {
        chsilo_setState(actor, 1);
    }
}

void chsilo_free(Actor *actor) {
    if (actor_getAdditionalMem(actor, 0) != NULL) {
        _gcnewoption_freeActor(actor, 0);
    }
    switch (actor->unk70_10) {
        case 10:
            chsilo_setControlLock(actor, 0);
            break;
    }
}

void chsilo_updatePrompt(Actor *actor) {
    s32 canOpen = activePlayer_includedInTransformMask(1);

    if (player_isCachedWithinRange(actor->position, 500) && canOpen && actor->actorDataf[3] <= 0.0f) {
        switch (actor->unk70_10) {
            case 2:
            case 3:
            case 7:
                break;
            default:
                if (!flag_getAndSetValue(FLAG_334_FTT_SILO, TRUE)) {
                    chsilo_showDialog(actor, 0xDA6, 8);
                }
                if (actor->unk6C_0) {
                    chsilo_setState(actor, 2);
                }
                break;
        }
    } else if (actor->actorDataf[3] <= 0.0f || !canOpen) {
        if (actor->unk70_10 != 1 && actor->unk70_10 != 6) {
            chsilo_setState(actor, 6);
        }
    } else {
        actor->actorDataf[3] -= time_getDelta();
    }
}

void chsilo_update(Actor *actor) {
    f32 delta = time_getDelta();

    if (actor->unk6C_0) {
        switch (actor->unk70_10) {
            case 1:
                activePlayer_pushOutOfSphere(actor->position, actor->scale * 30.0f, actor->scale * 60.0f);
                chsilo_updatePrompt(actor);
                break;
            case 2:
                activePlayer_pushOutOfSphere(actor->position, actor->scale * 30.0f, actor->scale * 60.0f);
                if (actor_isAnimStopped(actor)) {
                    chsilo_setState(actor, 3);
                }
                break;
            case 3:
                if (player_isCachedInCylinder(actor->position, actor->scale * 55.0f, actor->scale * 45.0f, actor->scale * -50.0f) && activePlayer_canPerformAction(1, 0)) {
                    if (chsilo_countAvailable(actor) > 0) {
                        if (chsilo_updateInterrupt(actor, 1)) {
                            chsilo_setState(actor, 4);
                        }
                    } else {
                        chsilo_showDialog(actor, 0xDA8, 0);
                        chfantasycannon_launchPlayer(actor);
                        chsilo_setState(actor, 7);
                    }
                } else {
                    chsilo_updatePrompt(actor);
                }
                break;
            case 4:
                actor->actorDataf[4] += (actor->position[0] - actor->actorDataf[4]) * 0.2f;
                actor->actorDataf[6] += (actor->position[2] - actor->actorDataf[6]) * 0.2f;
                if (actor->actorDataf[5] < actor->position[1] - 150.0f) {
                    _subaddieaudioquick_playSound(actor, actor->position, D_808012E0_chsilo);
                    chsilo_setState(actor, 5);
                } else {
                    actor->actorDataf[5] -= 300.0f * delta;
                    activePlayer_setPendingCoords(&actor->actorDataf[4]);
                    _subaddieaudioloop_update(actor, actor->position, 1, D_808012D0_chsilo);
                }
                break;
            case 5:
                _gcnewoption_update(actor_getAdditionalMem(actor, 0));
                break;
            case 11:
                if (actor->position[1] < actor->actorDataf[5]) {
                    chsilo_setControlLock(actor, 0);
                    chsilo_updateInterrupt(actor, 0);
                    _subaddieaudioquick_playSound(actor, actor->position, D_808012E0_chsilo);
                    chfantasycannon_launchPlayer(actor);
                    chsilo_setState(actor, 7);
                } else {
                    actor->actorDataf[5] += 300.0f * delta;
                    activePlayer_setPendingCoords(&actor->actorDataf[4]);
                    _subaddieaudioloop_update(actor, actor->position, 1, D_808012D0_chsilo);
                }
                break;
            case 10:
                if (actor_isAnimStopped(actor)) {
                    flag_setValueTrue(FLAG2_6BF_UNK);
                    game_setMapTransitionWithStyle(1, 0x11);
                    _gcgoto_warpToMap(chtransparentfish_getMapId((s32)actor->unk58 - 1), D_808012EC_chsilo[(s32)actor->unk58 - 1].exitId);
                }
                break;
            case 6:
                activePlayer_pushOutOfSphere(actor->position, actor->scale * 30.0f, actor->scale * 60.0f);
                chsilo_updatePrompt(actor);
                if (actor_isAnimStopped(actor)) {
                    chsilo_setState(actor, 1);
                }
                break;
            case 8:
                if (actor_isAnimAt(actor, 0.4f)) {
                    chsilo_setState(actor, 9);
                }
                break;
            case 9:
                if (!player_isCachedWithinRange(actor->position, actor->scale * 150.0f)) {
                    chsilo_setState(actor, 3);
                }
                break;
            case 7:
                if (!player_isCachedInCylinder(actor->position, actor->scale * 55.0f, actor->scale * 500.0f, actor->scale * -50.0f)) {
                    chsilo_setState(actor, 3);
                }
                break;
        }
        if (activePlayer_includedInTransformMask(0x10000) && player_isCachedWithinRange(actor->position, actor->scale * 60.0f)) {
            activePlayer_checkInterrupt(0x1F);
        }
    }
}

s32 chsilo_eventHandler(Actor *actor, s32 arg1, Struct_chsilo_arg2 arg2) {
    void *temp_v0;

    switch (arg1) {
        case 0x40:
            if (actor->unk6C_0) {
                chsilo_setState(actor, 2);
            }
            break;
        case 0x1F:
            actor_preDraw(actor);
            if (actor->unk64_20) {
                modelRender_setAppendageVisibility(3, 2);
            } else {
                modelRender_setAppendageVisibility(3, 1);
            }
            break;
        case 0x95:
            chsilo_setLaunchPosition(actor);
            break;
        case 0x20:
            temp_v0 = event_getPointerArg();
            switch (((s16 *)&arg2)[1]) {
                case 3:
                    chsilo_setSelectedSilo(actor, arg2.unk0);
                    chsilo_setState(actor, 0xA);
                    break;
                case 0:
                    chsilo_buildOptions(actor, temp_v0);
                    break;
                case 2:
                    chsilo_setState(actor, 0xB);
                    break;
            }
            break;
        case 0x2E:
            actor->unk74_30 = 0;
            break;
        default:
            return 0;
    }
    return 1;
}

void chsilo_draw(Actor *actor, GraphicsBuffers *arg1) {
    void *options;

    if (actor_getDrawListIndex() == 3) {
        options = actor_getAdditionalMem(actor, 0);
        if (options != NULL) {
            _gcnewoption_draw(options, arg1);
        }
    } else {
        actor_drawWithOnscreenEvent(actor, arg1);
    }
}

ActorData *chsilo_getActorData(void) {
    return &D_80801384_chsilo;
}
