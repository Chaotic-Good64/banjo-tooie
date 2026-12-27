#include "common.h"
#include "gameflags.h"

// Third argument of the event handler: dialog events pack two halves into it.
typedef union {
    s32 word;
    struct {
        s16 id;
        s16 value;
    } half;
} Union_chflysaucer_eventArg;

typedef struct {
    s16 unk0;
    s16 unk2;
    f32 unk4;
    f32 unk8;
    f32 unkC[3];
    f32 unk18;
    f32 unk1C;
    u8 pad20[0x4];
    u8 unk24;
    u8 unk25;
    u8 unk26;
    u8 unk27;
    u8 unk28;
    u8 pad29[0x1];
    s16 unk2A;
    u8 unk2C;
    u8 unk2D;
    u8 unk2E;
} Struct_chflysaucer_mem;

typedef struct {
    u16 unk0;
    u8 unk2;
    u8 unk3;
    f32 unk4;
} Struct_chflysaucer_1B4;

typedef struct {
    s16 unk0;
    s16 unk2;
    f32 unk4;
} Struct_chflysaucer_4294;

extern s16 D_801275C8;

s32 _cadbfunc_getPosition(f32 *);
s32 _cadbfunc_getRotation(f32 *);
s32 _cadbfunc_getSpeed(f32 *);
s32 _cadbfunc_getFov(f32 *);
s32 _cadbfunc_getZoom(f32 *);
s32 _cadbfunc_getNextNode(s16 *);
void _cadbfunc_getFlag(s32, s32 *);
void _capod_entrypoint_2(ActorMarker *, u32, s32);
void _capod_entrypoint_6(ActorMarker *, s32, s32);
void _capod_entrypoint_14(void);
void _capod_entrypoint_13(ActorMarker *, ActorMarker *, u32, u32);
void _chscorepoints_queueSpawn(s32, s32, f32 *, s32);
void _gcdialogcamera_setScaledView(f32 *, f32);
void _gcfrontend_markEntryComplete(s32);
void _gcfrontend_resetCurrentAction(void);
void _gcgoto_warpToMap(s32, s32);
s32 _glcutDll_isSpecialCutsceneActive(void);
void _subaddieaudioquick_playSound(Actor *, f32 *, s32 *);
void _subaddieDll_updateMarkerTransform(Actor *);
void _subaddieDll_entrypoint_4(Actor *, s32);
s32 _subaddiefade_getAlpha(Actor *);
void _suspline_setPointEnabled(void *, s32, s32);
s32 _suspline_isTimeInRange(void *, f32);
void _suspline_getPoint(void *, s32, f32 *);
f32 _suspline_getTime(void *);
void _suspline_setTime(void *, f32);
void _suspline_setPreviousTime(void *, f32);
f32 *_suspline_getPointData(void *, s32);
f32 *_suspline_getValueData(void *, s32);
void _suspline_updateSpeed(void *);
void _suspline_updateTimeByDelta(void *, f32);
void _suspline_updateValues(void *);
void _suspline_initActor(Actor *, s32, s32, s32, s32, s32);
void activePlayer_getRotation(f32 *);
s32 activePlayer_includedInTransformMask(s32);
void activePlayer_setRotation(f32 *);
s32 actor_disableCollision(Actor *);
void *actor_getAdditionalMem(Actor *, s32);
f32 actor_getAnimTimer(Actor *);
s32 actor_isAnimAt(Actor *, f32);
s32 actor_isAnimStopped(Actor *);
void actor_mark_delete(Actor *);
void anctrl_reset(void *);
void anctrl_setDuration(void *, f32);
void anctrl_setIndex(void *, s32);
void anctrl_setPlaybackType(void *, s32);
void anctrl_start(void *);
void *asset_load(s32);
s32 character_getActiveIndex(void);
s32 collectable_isSpawned(s32, u32);
void collectable_spawnItem(u32, u32, f32 *, u32, ActorMarker *);
s32 controller_getButtonFrames(u8, s32);
void controller_getStick(s32, f32 *);
s32 event_sendToActorByMarker(ActorMarker *, s32, s32);
s32 flag_getAndSetValue(GameFlag, s32);
s32 flag_getMultipleValue(GameFlag, s32);
s32 flag_getValue(GameFlag);
void flag_setValue(GameFlag, s32);
void flag_setValueTrue(GameFlag);
void anctrl_update(void *);
void *anctrl_getAnimation(void *);
void anctrl_setDirection(void *, s32);
void anctrl_updateAnimation(void *);
s32 func_8008C27C(void *);
s32 activePlayer_canPerformAction(s32, s32);
s32 activePlayer_canStartAction(s32, s32);
void activePlayer_pushOutOfCylinder(f32 *, f32, f32, f32);
s32 activePlayer_getCameraIndex(void);
void activePlayer_checkInterrupt(s32);
void activePlayer_checkInterruptWithMarker(s32, ActorMarker *);
void activePlayer_setControlsLocked(s32);
void activePlayer_warpToPosition(f32 *);
s32 cadbmgr_setCurrentNode(s32);
s32 animMtxList_getFromId(s16);
s32 animMtxList_getBonePosition(s32, void *, s32, f32 *);
void *modelbin_getSkeleton(s32);
void mapModel_setSectionCollision(s32, s32);
void sfxsource_playPackedAtPosition(u32, f32 *, u32, s32);
u8 sfxsource_playSoundList(u8, f32 *, s16 *);
void sfxsource_setSoundListPitch(f32);
s32 func_800D2054(s32, s32, s32);
s32 func_800D211C(s32);
void func_800D24E8(s32, s32, s32);
void func_800D2770(s32, s32);
void asset_setLocked(s32, s32);
u8 asset_getModelVariant(u16);
int func_800DB9B0(void);
void modelRender_setTextureOffset(u8, s32, s32);
void modelRender_drawModel(f32 *, f32 *, f32, f32 *, void *);
void func_800DF41C(s32);
void modelRender_setVisibilityCheck(s32);
void func_800DF830(s32);
void coords_setPosition(f32 *);
void coords_setRotation(f32 *);
void coords_update(void);
void coords_startView(void);
void coords_endView(void);
void coords_setProjection(GraphicsBuffers *);
void ml_rotateOffsetPitchYaw(f32[3], f32, f32, f32, f32, f32);
void ml_rotateOffsetRollPitchYaw(f32[3], f32[3], f32, f32, f32);
void ml_unwrapAngleSequence_vec3f(s32, f32 *);
f32 ml_getPitchBetween(f32 *, f32 *);
void character_popControlFlags(s32);
void character_pushControlFlags(s32, u32);
s32 character_checkInterruptWithFloat(s32, s32, f32);
void character_setForcedRotation(s32, f32 *);
void func_800FDC28(u32);
void func_800FE850(void);
s32 actor_preDraw(Actor *);
f32 *actor_getScaledDrawOffset(Actor *);
void *event_getPointerArg(void);
void actor_setRenderSettings(Actor *);
void *actor_setSecondaryModel(ActorMarker *);
s32 marker_loadModel(ActorMarker *);
void *actor_getAnimCtrlByIndex(s16);
void *actor_newAnimCtrl(s16 *);
Actor *actor_spawnWithYaw_f32(u32, f32[3], s32);
void func_80108B04(Actor *, u32);
void actor_scheduleEventToMarker(Actor *, s32);
s32 player_isCachedWithinRange(f32 *, s32);
void player_getCachedCoords(f32 *);
void func_8010FD38(s32, f32);
s32 game_isReplayMinigame(void);
s32 map_getCurrent(void);
f32 ml_balancedNormalizeAngle_diff_f(f32, f32);
void ml_getdiff_vec3f(f32[3], f32[3], f32[3]);
void ml_vec3f_add(f32[3], f32[3]);
void ml_vec3f_apply_scale(f32[3], f32);
void ml_vec3f_assign_value(f32 *, f32, f32, f32);
void ml_vec3f_clear(f32 *);
void ml_vec3f_copy(f32[3], f32[3]);
f32 ml_vec3f_distance_sq(f32 *, f32 *);
void modelRender_setAppendageVisibility(s32, s32);
void modelRender_setPreDrawCallback(s32 (*)(Actor *), Actor *);
f32 rand_f(void);
int rand_percentChance(f32);
void sfxsource_setPitch(u8, f32);
f32 time_getDelta(void);

void chflysaucer_spawnTrackActors(Actor *arg0, s32 arg1, s32 arg2, f32 arg3);
void chflysaucer_finishRace(Actor *arg0);
void chflysaucer_setControlState(Actor *arg0, s32 arg1);
void chflysaucer_setFlightState(Actor *arg0, s32 arg1);
void chflysaucer_startIdleAnimation(Actor *arg0);
void chflysaucer_updateTransform(Actor *arg0);
void chflysaucer_freeAnimation(Actor *arg0);

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chflysaucer_Anim;

void chflysaucer_actor2A2_update(Actor *arg0);
void func_80105834(Actor *);
void chflysaucer_actor2A2_draw(Actor *arg0, GraphicsBuffers *arg1);
void chflysaucer_actor2A2_free(Actor *arg0);
void chflysaucer_actor2A2_init(Actor *arg0);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chflysaucer_actor2A2_eventHandler(Actor *arg0, s32 arg1, Union_chflysaucer_eventArg arg2);
void chflysaucer_actor2A4_update(Actor *actor);
void func_80101870(Actor *, GraphicsBuffers *);
void chflysaucer_actor2A4_free(s32 arg0);
void *func_80108ED0();
void chflysaucer_actor2A4_init(Actor *actor);
s32 chflysaucer_actor2A4_eventHandler(Actor *arg0, s32 arg1, s32 arg2);

s32 D_80804260_chflysaucer[5] = { 0x001305E7, 0x000A00B3, 0x00164268, 0x000104E2, 0x09C40000 };
f32 D_80804274_chflysaucer[8] = { -1.0f, 0.89f, 0.91f, 0.97f, 0.93f, 0.95f, -1.0f, -1.0f };

Struct_chflysaucer_4294 D_80804294_chflysaucer[8] = {
    { 0x446, 0x7FBC, 1.0f },
    { 0x439, 0x7FBC, 1.0f },
    { 0x436, 0x7FBC, 1.0f },
    { 0x43A, 0x7FBC, 1.0f },
    { 0x43B, 0x7FBC, 1.0f },
    { 0x43C, 0x7FBC, 1.0f },
    { 0x43D, 0x7FBC, 1.0f },
    { 0x420, 0x7FBC, 1.0f },
};

Struct_chflysaucer_1B4 D_808042D4_chflysaucer[10] = {
    { 0, 2, 1, 0.0f },
    { 0x3333, 1, 0, 2.0f },
    { 0x51EB, 1, 0, 2.0f },
    { 0x6147, 1, 0, 2.0f },
    { 0x7332, 1, 0, 2.0f },
    { 0x851E, 1, 0, 2.0f },
    { 0x9E34, 1, 0, 2.0f },
    { 0xAB84, 1, 0, 2.0f },
    { 0xB5C1, 1, 0, 2.2f },
    { 0xC51D, 1, 0, 2.5f },
};

Struct_chflysaucer_1B4 D_80804324_chflysaucer[19] = {
    { 0xCCC, 1, 0, 3.9f },
    { 0x1999, 1, 0, 3.0f },
    { 0x3333, 1, 0, 2.2f },
    { 0x3FFF, 1, 0, 2.2f },
    { 0x4666, 1, 0, 2.4f },
    { 0x4CCC, 1, 0, 2.0f },
    { 0x5332, 1, 0, 2.0f },
    { 0x5999, 1, 0, 2.0f },
    { 0x5FFF, 1, 0, 2.0f },
    { 0x6666, 1, 0, 2.0f },
    { 0x7332, 1, 0, 4.25f },
    { 0x7FFF, 1, 0, 4.0f },
    { 0x9709, 1, 0, 1.0f },
    { 0x9999, 3, 1, 0.0f },
    { 0x9EB7, 1, 0, 1.0f },
    { 0xB332, 1, 0, 2.0f },
    { 0xBFFF, 1, 0, 3.3f },
    { 0xCCCC, 1, 0, 2.9f },
    { 0xD47A, 1, 0, 2.4f },
};

Struct_chflysaucer_1B4 D_808043BC_chflysaucer[23] = {
    { 0x666, 1, 0, 2.0f },
    { 0x1126, 1, 0, 2.0f },
    { 0x1FFF, 1, 0, 2.0f },
    { 0x2666, 1, 0, 2.0f },
    { 0x2A3D, 1, 0, 2.5f },
    { 0x2E14, 1, 0, 2.6f },
    { 0x31EB, 1, 0, 2.2f },
    { 0x347A, 1, 0, 2.2f },
    { 0x3999, 1, 0, 2.6f },
    { 0x3FFF, 1, 0, 2.0f },
    { 0x5709, 7, 1, 0.0f },
    { 0x5999, 4, 0, 1.5f },
    { 0x7332, 1, 0, 1.4f },
    { 0x7851, 1, 0, 1.7f },
    { 0x7D70, 1, 0, 2.0f },
    { 0x828E, 1, 0, 2.4f },
    { 0x851E, 1, 0, 2.5f },
    { 0x8A3C, 1, 0, 2.5f },
    { 0xAF5B, 1, 0, 1.2f },
    { 0xBD6F, 1, 0, 1.2f },
    { 0xC8F4, 1, 0, 1.2f },
    { 0xD851, 1, 1, 0.0f },
    { 0xD998, 1, 0, 2.0f },
};

Struct_chflysaucer_1B4 D_80804474_chflysaucer[20] = {
    { 0xCCC, 1, 0, 3.4f },
    { 0x1333, 1, 0, 3.4f },
    { 0x1999, 1, 0, 3.3f },
    { 0x1FFF, 1, 0, 3.2f },
    { 0x2666, 1, 0, 3.2f },
    { 0x2CCC, 1, 0, 2.8f },
    { 0x3333, 1, 0, 2.8f },
    { 0x3FFF, 1, 0, 1.7f },
    { 0x4CCC, 1, 0, 1.7f },
    { 0x5999, 1, 0, 1.5f },
    { 0x6666, 1, 0, 1.5f },
    { 0x7332, 1, 0, 1.5f },
    { 0x7FFF, 1, 0, 1.5f },
    { 0x8CCC, 1, 0, 1.5f },
    { 0x9999, 1, 0, 1.5f },
    { 0xA665, 1, 0, 1.5f },
    { 0xB332, 1, 0, 1.5f },
    { 0xBFFF, 1, 0, 1.5f },
    { 0xCCCC, 1, 0, 2.2f },
    { 0xD47A, 1, 0, 2.2f },
};

Struct_chflysaucer_1B4 D_80804514_chflysaucer[18] = {
    { 0xF5C, 1, 0, 2.0f },
    { 0x1EB8, 1, 0, 1.8f },
    { 0x28F5, 1, 0, 1.8f },
    { 0x3333, 1, 0, 1.5f },
    { 0x3FFF, 1, 0, 1.8f },
    { 0x4CCC, 1, 0, 2.0f },
    { 0x5999, 1, 0, 1.6f },
    { 0x70A3, 0, 1, 0.0f },
    { 0x7332, 4, 0, 1.5f },
    { 0x8CCC, 1, 0, 1.5f },
    { 0x9999, 1, 0, 1.8f },
    { 0xA665, 1, 0, 1.8f },
    { 0xB332, 1, 0, 1.8f },
    { 0xBFFF, 1, 0, 1.8f },
    { 0xCCCC, 1, 0, 1.8f },
    { 0xD644, 1, 0, 1.9f },
    { 0xDFFF, 1, 0, 2.2f },
    { 0xF332, 4, 1, 0.0f },
};

Struct_chflysaucer_Anim D_808045A4_chflysaucer[7] = {
    { 0.0f, 0, 0 },
    { 2.1f, 0x91, 65 },
    { 4.08f, 0x92, 66 },
    { 0.83f, 0x93, 65 },
    { 0.83f, 0x93, 1 },
    { 0.83f, 0x93, 1 },
    { 2.1f, 0x91, 65 },
};

s16 D_808045DC_chflysaucer[6] = { 91, 15, 8, 20, 78, 0 };
s16 D_808045E8_chflysaucer[8] = { -1, 100, 25, 110, 27, 106, -1, -1 };
f32 D_808045F8_chflysaucer[4] = { 125.0f, 175.0f, 175.0f, 50.0f };
f32 D_80804608_chflysaucer[4] = { 200.0f, 250.0f, 250.0f, 0.0f };
f32 D_80804618_chflysaucer[3] = { -7351.0f, 1650.0f, -2596.0f };
s16 D_80804624_chflysaucer[8] = { -1, 102, 27, 108, 29, 104, -1, -1 };

s16 D_80804634_chflysaucer[10] = {
    0x0206, 0x0013, 0x04E0, 0x0016, 0x2710, 0x0001, 0x00C8, 0x07D0,
    0x0000, 0x0000,
};

s16 D_80804648_chflysaucer[10] = {
    0x0206, 0x0013, 0x0672, 0x0016, 0x7530, 0x001D, 0x0001, 0x00C8,
    0x07D0, 0x0000,
};

f32 D_8080465C_chflysaucer[3] = { 0.8f, 0.75f, 0.85f };

ActorData D_80804668_chflysaucer = {
    /*0x0*/ 0x202,
    /*0x2*/ 0x2A2,
    /*0x4*/ 0x690,
    /*0x6*/ 1,
    /*0x8*/ D_808045A4_chflysaucer,
    /*0xC*/ chflysaucer_actor2A2_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chflysaucer_actor2A2_draw,
    /*0x18*/ 0x9C4,
    /*0x1A*/ 0,
    /*0x1C*/ 2.4f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x8,
    /*0x26*/ 0x24,
    /*0x28*/ chflysaucer_actor2A2_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0x30,
    /*0x32*/ 0,
    /*0x34*/ chflysaucer_actor2A2_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8400,
    /*0x3E*/ 0x2,
    /*0x40*/ chflysaucer_actor2A2_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 D_808046B0_chflysaucer[5] = { 2, 1, 0, 1, 2 };
s32 D_808046C4_chflysaucer[6] = { 80, 40, 0, -40, -80, -1 };

s32 D_808046DC_chflysaucer[10] = {
    0x00161200, 0x00150000, 0x00CC002B, 0x0073008C, 0x0022004C, 0x00590026, 0x0033002D, 0x01900258,
    0x000E000A, 0x00140000,
};

s16 D_80804704_chflysaucer[4] = { 0x09E4, 0x09E8, 0x09E0, 0x0000 };

ActorData D_8080470C_chflysaucer = {
    /*0x0*/ 0x204,
    /*0x2*/ 0x2A4,
    /*0x4*/ 0x825,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chflysaucer_actor2A4_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x4,
    /*0x28*/ chflysaucer_actor2A4_free,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chflysaucer_actor2A4_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0,
    /*0x3E*/ 0,
    /*0x40*/ chflysaucer_actor2A4_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

u8 chflysaucer_getStage(Actor *arg0) {
    Struct_chflysaucer_mem *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    mem->unk26 = flag_getMultipleValue(FLAG3_A34_UNK, 3);
    return mem->unk26;
}

void chflysaucer_setStage(Actor *arg0, s32 arg1) {
    Struct_chflysaucer_mem *sp1C;

    sp1C = actor_getAdditionalMem(arg0, 0);
    flag_setMultipleValue(FLAG3_A34_UNK, arg1, 3);
    sp1C->unk26 = arg1;
}

s32 chflysaucer_getEventList(Actor *arg0, void **arg1) {
    Struct_chflysaucer_mem *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (mem->unk26) {
        case 1:
            *arg1 = D_808042D4_chflysaucer;
            return 10;
        case 2:
            *arg1 = D_80804324_chflysaucer;
            return 19;
        case 3:
            *arg1 = D_808043BC_chflysaucer;
            return 23;
        case 4:
            *arg1 = D_80804474_chflysaucer;
            return 20;
        case 5:
            *arg1 = D_80804514_chflysaucer;
            return 18;
    }
    return 0;
}

void chflysaucer_queueEvent(Actor *arg0, s32 arg1) {
    Struct_chflysaucer_mem *mem;
    Struct_chflysaucer_1B4 *events;
    s32 count;

    mem = actor_getAdditionalMem(arg0, 0);
    events = NULL;
    count = chflysaucer_getEventList(arg0, (void **)&events);
    if (count && mem->unk2A < count) {
        if (events[mem->unk2A].unk0 < arg1) {
            func_80108B04(arg0, arg1);
        }
    }
}

void chflysaucer_updateEvents(Actor *actor, s32 arg1)
{
  Struct_chflysaucer_mem *mem = actor_getAdditionalMem(actor, 0);
  Struct_chflysaucer_1B4 *events = NULL;
  Struct_chflysaucer_1B4 *event;
  s32 id;
  s32 count = chflysaucer_getEventList(actor, (void **) (&events));
  while ((mem->unk2A < count) && ((event = events, event += mem->unk2A, event->unk0 < arg1)))
  {
    if (event->unk3 & 1)
    {
      id = event->unk2;
      sfxsource_playPackedAtPosition(((D_80804294_chflysaucer[id].unk0 & 0x7FF) + (((D_80804294_chflysaucer[id].unk2 >> 5) & 0x3FF) << 11)) + ((((u32) (D_80804294_chflysaucer[id].unk4 * 1023.0f)) << 15) << 6), actor->position, 0x09C404E2, id);
    }
    else
    {
      chflysaucer_spawnTrackActors(actor, event->unk2, event->unk3, event->unk4);
    }
    mem->unk2A++;
  }

}

void chflysaucer_startDialogCamera(Actor *arg0, s32 arg1, s32 arg2) {
    Struct_chflysaucer_mem *sp1C;
    u8 temp_v1;
    Struct_chflysaucer_mem *temp_v0;

    temp_v0 = actor_getAdditionalMem(arg0, 0);
    sp1C = temp_v0;
    temp_v1 = temp_v0->unk28;
    switch (temp_v1) {                              /* irregular */
    case 0:
        _capod_entrypoint_2(arg0->marker, 5, 0);
        /* fallthrough */
    case 2:
        _capod_entrypoint_8(1);
        sp1C->unk28 = 1;
        _gcdialogcamera_updateActorFocus(arg0->marker);
        _gcdialogcamera_updatePlayerCamera();
        /* fallthrough */
    case 1:
        _capod_entrypoint_7(arg1, arg2);
        return;
    }
}

void chflysaucer_switchCamera(Actor *arg0, s32 arg1, s32 arg2, ActorMarker *arg3) {
    Struct_chflysaucer_mem *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (mem->unk28) {
        case 0:
            _capod_entrypoint_2(arg0->marker, 5, arg2);
            /* fallthrough */
        case 1:
            mem->unk28 = 2;
            /* fallthrough */
        case 2:
            _capod_entrypoint_6(arg3, arg1, arg2);
            break;
    }
}

void chflysaucer_stopCamera(Actor *arg0) {
    Struct_chflysaucer_mem *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    if (mem->unk28 != 0) {
        _capod_entrypoint_3(0);
        mem->unk28 = 0;
    }
}

void chflysaucer_resetAndFinishRace(Actor *arg0) {
    D_801275C8 = 0;
    chflysaucer_finishRace(arg0);
}

void chflysaucer_startMapTransition(Actor *arg0) {
    Struct_chflysaucer_mem *sp24;

    sp24 = actor_getAdditionalMem(arg0, 0);
    arg0->unk64_19 = 1;
    func_800FE850();
    switch (sp24->unk26) {
    case 1:
        _gcgoto_warpToMap(0x124, 8);
        break;
    case 2:
        _gcgoto_warpToMap(0x13C, 1);
        break;
    case 3:
        _gcgoto_warpToMap(0x124, 8);
        break;
    case 4:
        _gcgoto_warpToMap(0x13B, 1);
        break;
    case 5:
        _gcgoto_warpToMap(0x124, 1);
        break;
    case 6:
        _gcgoto_warpToMap(0xD6, 8);
        arg0->unk64_19 = 0;
        break;
    }
}

void chflysaucer_updateState(Actor *arg0) {
    Struct_chflysaucer_mem *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (mem->unk26) {
        case 0:
            chflysaucer_setControlState(arg0, 1);
            chflysaucer_setFlightState(arg0, 3);
            chflysaucer_setStage(arg0, 1);
            if (!game_isReplayMinigame()) {
                chflysaucer_startMapTransition(arg0);
            }
            break;
        case 1:
            chflysaucer_setStage(arg0, 2);
            chflysaucer_startMapTransition(arg0);
            break;
        case 2:
            chflysaucer_setStage(arg0, 3);
            chflysaucer_startMapTransition(arg0);
            break;
        case 3:
            chflysaucer_setStage(arg0, 4);
            chflysaucer_startMapTransition(arg0);
            break;
        case 4:
            chflysaucer_setStage(arg0, 5);
            chflysaucer_startMapTransition(arg0);
            break;
        case 5:
            chflysaucer_setStage(arg0, 6);
            chflysaucer_startMapTransition(arg0);
            break;
        case 6:
            chflysaucer_setStage(arg0, 0);
            break;
    }
}

s16 chflysaucer_getStageValue(Actor *arg0) {
    Struct_chflysaucer_mem *mem = actor_getAdditionalMem(arg0, 0);

    return D_808045DC_chflysaucer[mem->unk26 - 1];
}

s32 chflysaucer_countNodes(s16 arg0) {
    s32 count = 0;

    while (arg0 != -1) {
        cadbmgr_setCurrentNode(arg0);
        _cadbfunc_getNextNode(&arg0);
        count++;
    }
    return count;
}

void chflysaucer_initSpline(Actor *arg0, s16 arg1) {
    Struct_chflysaucer_mem *mem;
    f32 *sp64[2];
    f32 *sp58[3];
    s32 count;
    s32 isFirst;
    void *spline;
    s16 i;
    s32 sp44;

    mem = actor_getAdditionalMem(arg0, 0);
    count = chflysaucer_countNodes(arg1);
    if (mem->unk26 == 1) {
        isFirst = TRUE;
    } else {
        isFirst = FALSE;
    }
    _suspline_initActor(arg0, count, 2, 3, 0, 0);
    spline = actor_getAdditionalMem(arg0, 1);
    for (i = 0; i < 2; i++) {
        sp64[i] = _suspline_getPointData(spline, i);
    }
    for (i = 0; i < 3; i++) {
        sp58[i] = _suspline_getValueData(spline, i);
    }
    i = 0;
    while (arg1 != -1) {
        cadbmgr_setCurrentNode(arg1);
        if (i == 0 && isFirst) {
            ml_vec3f_copy(sp64[0], arg0->position);
            sp64[0][1] += 175.0f;
        } else {
            _cadbfunc_getPosition(sp64[0]);
        }
        _cadbfunc_getRotation(sp64[1]);
        _cadbfunc_getSpeed(sp58[0]);
        _cadbfunc_getFov(sp58[1]);
        _cadbfunc_getZoom(sp58[2]);
        _cadbfunc_getFlag(8, &sp44);
        _suspline_setPointEnabled(spline, i, sp44);
        sp64[0] += 3;
        sp64[1] += 3;
        sp58[0]++;
        sp58[1]++;
        sp58[2]++;
        i++;
        _cadbfunc_getNextNode(&arg1);
    }
    ml_unwrapAngleSequence_vec3f(count, _suspline_getPointData(spline, 1));
}

void chflysaucer_setFlightState(Actor *arg0, s32 arg1) {
    Struct_chflysaucer_mem *mem;
    s32 pad;
    void *sp24;
    void *sp20;
    void *sp1C;

    mem = actor_getAdditionalMem(arg0, 0);
    if (arg1 != mem->unk24) {
        switch (mem->unk24) {
            case 0:
                if (arg1 == 1U || arg1 == 3) {
                    activePlayer_checkInterruptWithMarker(0x27, arg0->marker);
                    actor_newAnimCtrl(&mem->unk0);
                    chflysaucer_startIdleAnimation(arg0);
                    character_pushControlFlags(character_getActiveIndex(), 0x71);
                    chflysaucer_updateTransform(arg0);
                }
                break;
            case 2:
                if (arg1 == 1 || arg1 == 3) {
                    activePlayer_checkInterrupt(0x4B);
                    character_popControlFlags(character_getActiveIndex());
                    mapModel_setSectionCollision(0, 1);
                    mapModel_setSectionCollision(1, 1);
                    arg0->unk74_20 = TRUE;
                    func_8010FD38(activePlayer_getCameraIndex(), 0.0f);
                    sp24 = actor_getAnimCtrlByIndex(mem->unk0);
                    anctrl_setIndex(sp24, 0x486);
                    anctrl_setDuration(sp24, 1.0f);
                    anctrl_setPlaybackType(sp24, 3);
                    anctrl_start(sp24);
                }
                break;
            case 1:
            case 3:
                switch (arg1) {
                    case 2:
                        character_pushControlFlags(character_getActiveIndex(), 0x60);
                        mapModel_setSectionCollision(0, 0);
                        mapModel_setSectionCollision(1, 0);
                        arg0->unk74_20 = FALSE;
                        activePlayer_checkInterrupt(0x4B);
                        chflysaucer_updateTransform(arg0);
                        func_8010FD38(activePlayer_getCameraIndex(), 75.0f);
                        sp20 = actor_getAnimCtrlByIndex(mem->unk2);
                        sp1C = actor_getAnimCtrlByIndex(mem->unk0);
                        anctrl_setIndex(sp20, 0x484);
                        anctrl_setIndex(sp1C, 0x489);
                        anctrl_setPlaybackType(sp20, 3);
                        anctrl_start(sp20);
                        anctrl_setPlaybackType(sp1C, 3);
                        anctrl_start(sp1C);
                        break;
                    case 0:
                        activePlayer_checkInterrupt(0x28);
                        character_popControlFlags(character_getActiveIndex());
                        chflysaucer_freeAnimation(arg0);
                        break;
                }
                break;
        }
        mem->unk24 = arg1;
    }
}

s32 chflysaucer_updateSpline(Actor *arg0) {
    Struct_chflysaucer_mem *mem = actor_getAdditionalMem(arg0, 0);
    void *spline = actor_getAdditionalMem(arg0, 1);
    s32 result = 0;
    f32 sp28[3];

    _suspline_updateTime(spline);
    _suspline_updateValues(spline);
    _suspline_getPoint(spline, 0, &arg0->actorDataf[4]);
    _suspline_getPoint(spline, 1, arg0->rotation);
    arg0->rotation[1] += 180.0f;
    arg0->rotation[0] = -arg0->rotation[0];
    _suspline_setPosition(spline, &arg0->actorDataf[4]);
    if (_suspline_isComplete(spline)) {
        if (mem->unk26 == 5) {
            chflysaucer_setControlState(arg0, 3);
            chflysaucer_setFlightState(arg0, 1);
        } else {
            chflysaucer_setFlightState(arg0, 1);
            chflysaucer_setControlState(arg0, 4);
            chflysaucer_updateState(arg0);
        }
        result = 1;
    }
    _suspline_updateSegmentSpeed(spline);
    if (arg0->unk74_29) {
        ml_getdiff_vec3f(sp28, &arg0->actorDataf[4], arg0->position);
        ml_vec3f_apply_scale(sp28, 0.3f);
        ml_vec3f_add(arg0->position, sp28);
    } else {
        ml_vec3f_copy(arg0->position, &arg0->actorDataf[4]);
        arg0->unk74_29 = 1;
    }
    return result;
}

s32 chflysaucer_updateSplineTarget(Actor *arg0, f32 *arg1, f32 *arg2, f32 arg3) {
    void *spline;
    f32 sp20;

    spline = actor_getAdditionalMem(arg0, 1);
    sp20 = _suspline_getTime(spline);
    _suspline_updateTimeByDelta(spline, arg3);
    _suspline_updateValues(spline);
    _suspline_getPoint(spline, 0, arg1);
    _suspline_getPoint(spline, 1, arg2);
    arg2[1] += 180.0f;
    _suspline_setTime(spline, sp20);
    return 1;
}

s32 chflysaucer_getAward(Actor *arg0) {
    if (game_isReplayMinigame()) {
        if (func_800D211C(0x8D) < D_801275C8) {
            return 4;
        } else {
            return 5;
        }
    }
    if (!collectable_isSpawned(0x18, 1) && !collectable_isSpawned(9, 4)) {
        if (D_801275C8 >= 500 && D_801275C8 >= 400) {
            return 3;
        }
        if (D_801275C8 >= 500) {
            return 1;
        }
        if (D_801275C8 >= 400) {
            return 2;
        }
        return 0;
    }
    if (!collectable_isSpawned(0x18, 1)) {
        if (D_801275C8 >= 500) {
            return 1;
        }
        return 0;
    }
    if (!collectable_isSpawned(9, 4)) {
        if (D_801275C8 >= 400) {
            return 2;
        }
        return 0;
    }
    if (func_800D211C(0x8D) < D_801275C8) {
        return 4;
    }
    return 5;
}

void chflysaucer_playAwardMusic(Actor *arg0) {
    u32 temp_v0;

    temp_v0 = chflysaucer_getAward(arg0);
    switch (temp_v0) {
    case 0:
    case 5:
        func_800FC6B0(0x17);
        return;
    case 1:
    case 2:
    case 3:
    case 4:
        func_800FC6B0(0x16);
        /* fallthrough */
    default:
        return;
    }
}

s32 chflysaucer_isFlying(Actor *arg0) {
    Struct_chflysaucer_mem *mem = actor_getAdditionalMem(arg0, 0);

    if (mem->unk24 == 1 || mem->unk24 == 2 || mem->unk24 == 3) {
        return TRUE;
    }
    return FALSE;
}

void chflysaucer_setStartPosition(Actor *arg0) {
    arg0->position[0] = -7800.0f;
    arg0->position[1] = 1700.0f;
    arg0->position[2] = -2900.0f;
}

void chflysaucer_updateDialog(Actor *arg0, s32 arg1, s32 arg2) {
    arg2 |= 6;
    if (!chflysaucer_isFlying(arg0)) {
        arg2 |= 8;
    }
    switch (arg1) {
        case 0x10C6:
        case 0x10C7:
        case 0x10C8:
        case 0x10C9:
        case 0x10E2:
        case 0x10E3:
        case 0x10E4:
        case 0x10E5:
        case 0x10E6:
        case 0x10E7:
        case 0x10E8:
            chflysaucer_startDialogCamera(arg0, 2, 1);
            break;
        case 0x10DB:
        case 0x10DD:
            chflysaucer_startDialogCamera(arg0, 4, 0);
            break;
        case 0x10DC:
        case 0x10DE:
            chflysaucer_startDialogCamera(arg0, 2, 1);
            break;
    }
    _subaddiedialog_show(arg0->marker, arg1, arg2, arg0->position, 0x41);
    arg0->unk74_30 = TRUE;
}

void chflysaucer_showAward(Actor *arg0) {
    switch (chflysaucer_getAward(arg0)) {
        case 0:
            if (!flag_getAndSetValue(FLAG_415_UNK, TRUE)) {
                chflysaucer_updateDialog(arg0, 0x10C6, 1);
            } else {
                chflysaucer_updateDialog(arg0, 0x10C7, 1);
            }
            break;
        case 1:
            chflysaucer_setControlState(arg0, 7);
            func_800D2054(0, 0x8D, D_801275C8);
            break;
        case 2:
            chflysaucer_setControlState(arg0, 8);
            func_800D2054(0, 0x8D, D_801275C8);
            break;
        case 3:
            chflysaucer_setControlState(arg0, 9);
            func_800D2054(0, 0x8D, D_801275C8);
            break;
        case 4:
            func_800D2054(0, 0x8D, D_801275C8);
            chflysaucer_updateDialog(arg0, 0x10E4, 1);
            break;
        case 5:
            if (!flag_getAndSetValue(FLAG_416_UNK, TRUE)) {
                chflysaucer_updateDialog(arg0, 0x10E2, 1);
            } else {
                chflysaucer_updateDialog(arg0, 0x10E3, 1);
            }
            break;
    }
}

void chflysaucer_setControlState(Actor *arg0, s32 arg1) {
    Struct_chflysaucer_mem *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (mem->unk25) {
        case 5:
        case 6:
            activePlayer_setControlsLocked(0);
            break;
        case 2:
            break;
    }
    mem->unk25 = arg1;
    switch (mem->unk25) {
        case 2:
        case 4:
            break;
        case 5:
        case 6:
            activePlayer_setControlsLocked(1);
            break;
        case 3:
            arg0->unk58 = 2.0f;
            func_800FDC28(0);
            chflysaucer_playAwardMusic(arg0);
            break;
        case 7:
            chflysaucer_updateDialog(arg0, 0x10C8, 1);
            break;
        case 8:
            chflysaucer_updateDialog(arg0, 0x10C9, 1);
            break;
        case 9:
            chflysaucer_updateDialog(arg0, 0x10E5, 1);
            break;
    }
}

void chflysaucer_startFlightAnimation(Actor *arg0) {
    void *temp_v0;

    temp_v0 = actor_getAnimCtrlByIndex(((Struct_chflysaucer_mem *)actor_getAdditionalMem(arg0, 0))->unk2);
    anctrl_reset(temp_v0);
    anctrl_setPlaybackType(temp_v0, 3);
    anctrl_setIndex(temp_v0, 0x481);
    anctrl_setDuration(temp_v0, 1.0f);
    anctrl_setDirection(temp_v0, 1);
    anctrl_start(temp_v0);
}

void chflysaucer_startIdleAnimation(Actor *arg0) {
    Struct_chflysaucer_mem *mem = actor_getAdditionalMem(arg0, 0);
    void *anim = actor_getAnimCtrlByIndex(mem->unk0);

    anctrl_reset(anim);
    anctrl_setPlaybackType(anim, 3);
    anctrl_setIndex(anim, 0x486);
    anctrl_setDuration(anim, 1.0f);
    anctrl_setDirection(anim, 1);
    anctrl_start(anim);
}

void chflysaucer_freeAnimation(Actor *arg0) {
    s16 *mem = (s16 *)actor_getAdditionalMem(arg0, 0);
    if (mem[0] != 0) {
        actor_freeAnimCtrlByIndex(mem);
    }
}

void chflysaucer_setAnimationTime(s32 arg0, s32 arg1)
{
  s16 *mem;
  s32 anim;
  mem = actor_getAdditionalMem(actorList_getFromMarker(arg0), 0);
  if ((*mem) != 0)
  {
    s32 sp1C;
    anim = actor_getAnimCtrlByIndex(*mem);
    sp1C = anim;
    if (anctrl_getIndex(anim) == 0x486)
    {
      anctrl_setAnimTimer(sp1C, arg1);
    }
  }
}

void chflysaucer_freeSecondaryAnimation(Actor *arg0) {
    s16 *mem = (s16 *)actor_getAdditionalMem(arg0, 0);
    if (mem[1] != 0) {
        actor_freeAnimCtrlByIndex(&mem[1]);
    }
}

void chflysaucer_setState(Actor *arg0, s32 arg1) {
    Struct_chflysaucer_mem *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg0->unk70_10) {
        case 5:
            character_checkInterruptWithFloat(character_getActiveIndex(), 0x5F, 0.0f);
            chflysaucer_freeSecondaryAnimation(arg0);
            break;
        case 4:
            chflysaucer_stopCamera(arg0);
            break;
    }
    func_80102424(arg0, arg1);
    switch (arg0->unk70_10) {
        case 6:
            arg0->unk64_20 = TRUE;
            break;
        case 2:
            chflysaucer_switchCamera(arg0, 0x9C, 0x4020, NULL);
            mem->unk18 = 0.3f;
            chflysaucer_setControlState(arg0, 1);
            chflysaucer_setFlightState(arg0, 3);
            break;
        case 4:
            if (!game_isReplayMinigame() && (!collectable_isSpawned(0x18, 1) || !collectable_isSpawned(9, 4))) {
                if (!flag_getAndSetValue(FLAG_417_UNK, TRUE)) {
                    chflysaucer_updateDialog(arg0, 0x10C5, 1);
                    _gcfrontend_markEntryComplete(0x69);
                } else {
                    chflysaucer_updateDialog(arg0, 0x1102, 1);
                }
            } else {
                if (!flag_getAndSetValue(FLAG_418_UNK, TRUE)) {
                    chflysaucer_updateDialog(arg0, 0x10E1, 1);
                } else {
                    chflysaucer_resetAndFinishRace(arg0);
                    chflysaucer_setState(arg0, 5);
                }
            }
            break;
        case 5:
            mem->unk2A = 0;
            mem->unk18 = 0.8f;
            _subaddieDll_entrypoint_4(arg0, 1);
            _subaddieDll_updateMarkerTransform(arg0);
            func_800FDC28(0x11);
            chflysaucer_initSpline(arg0, chflysaucer_getStageValue(arg0));
            chflysaucer_setControlState(arg0, 1);
            chflysaucer_setFlightState(arg0, 1);
            chflysaucer_updateSpline(arg0);
            character_checkInterruptWithFloat(character_getActiveIndex(), 0x5F, -1.0f);
            actor_newAnimCtrl(&mem->unk2);
            chflysaucer_startFlightAnimation(arg0);
            break;
    }
}

void chflysaucer_finishRace(Actor *arg0) {
    Struct_chflysaucer_mem *mem;
    s32 index;
    s32 temp;

    mem = actor_getAdditionalMem(arg0, 0);
    index = mem->unk26;
    chflysaucer_setState(arg0, 5);
    temp = D_808045E8_chflysaucer[index];
    if (temp != -1) {
        _capod_entrypoint_13(arg0->marker, NULL, temp, 0x2C21);
    } else {
        chflysaucer_setControlState(arg0, 2);
        chflysaucer_setFlightState(arg0, 2);
    }
}

s32 chflysaucer_actor2A2_eventHandler(Actor *arg0, s32 arg1, Union_chflysaucer_eventArg arg2) {
    Struct_chflysaucer_mem *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg1) {
        case 0x52:
            if (mem->unk24 == 0) {
                _gcdialogcamera_setScaledView(D_808045F8_chflysaucer, arg0->scale);
                return 1;
            }
            _gcdialogcamera_setScaledView(D_80804608_chflysaucer, arg0->scale);
            return 1;
        case 0x2E:
            switch (arg2.half.id) {
                case 0x10E2:
                case 0x10E3:
                case 0x10E4:
                    if (game_isReplayMinigame()) {
                        break;
                    }
                    /* fallthrough */
                default:
                    chflysaucer_stopCamera(arg0);
                    break;
                case 0xCEB:
                case 0x10C5:
                case 0x10C8:
                case 0x10C9:
                case 0x10E5:
                case 0x10E6:
                case 0x1102:
                    break;
            }
            if (mem->unk26 == 6) {
                switch (arg2.half.id) {
                    case 0xCEB:
                        if (arg2.half.value == 1) {
                            chflysaucer_setStage(arg0, 0);
                            _gcgoto_warpToMap(0x124, 8);
                        } else {
                            _gcfrontend_resetCurrentAction();
                        }
                        break;
                    case 0x10E2:
                    case 0x10E3:
                    case 0x10E4:
                        if (game_isReplayMinigame()) {
                            chflysaucer_updateDialog(arg0, 0xCEB, 0x40);
                            break;
                        }
                        /* fallthrough */
                    default:
                        chflysaucer_updateState(arg0);
                        chflysaucer_setControlState(arg0, 0);
                        break;
                    case 0x10C8:
                    case 0x10C9:
                    case 0x10E5:
                    case 0x10E6:
                        break;
                }
            } else if (arg0->unk70_10 == 4) {
                switch (arg2.half.id) {
                    case 0x10C5:
                    case 0x1102:
                        if (!collectable_isSpawned(9, 4)) {
                            chflysaucer_updateDialog(arg0, 0x1103, 1);
                        } else {
                            chflysaucer_updateDialog(arg0, 0x1104, 1);
                        }
                        /* fallthrough */
                    default:
                        break;
                    case 0x1103:
                    case 0x1104:
                        chflysaucer_resetAndFinishRace(arg0);
                        break;
                    case 0x10E1:
                        chflysaucer_resetAndFinishRace(arg0);
                        break;
                }
            }
            arg0->unk74_30 = FALSE;
            break;
        case 0x30:
            switch (((s16 *)&arg2)[0]) {
                case 0x10C5:
                case 0x1103:
                    switch (((s16 *)&arg2)[1]) {
                        case 0:
                            return 500;
                        case 1:
                            return 400;
                    }
                    break;
                case 0x1104:
                    return 500;
                case 0x10E4:
                    return func_800D211C(0x8D);
                case 0x10E2:
                case 0x10E3:
                    return func_800D211C(0x8D);
            }
            break;
        case 0x2F:
            switch (arg2.half.id) {
                case 0x10C8:
                case 0x10E6:
                    collectable_spawnItem(0x18, 1, NULL, 1, arg0->marker);
                    return 1;
                case 0x10C9:
                case 0x10E5:
                    collectable_spawnItem(9, 4, D_80804618_chflysaucer, 1, arg0->marker);
                    return 1;
            }
            break;
        case 0x56:
            switch (arg2.word) {
                case 0x1B:
                case 0x1D:
                case 0x66:
                case 0x68:
                case 0x6A:
                case 0x6C:
                    chflysaucer_setFlightState(arg0, 1);
                    chflysaucer_setControlState(arg0, 1);
                    return 1;
            }
            break;
        case 0xB:
            switch (arg2.word) {
                case 0x19:
                case 0x1B:
                case 0x64:
                case 0x6A:
                case 0x6E:
                    actor_scheduleEventToMarker(arg0, arg2.word);
                    return 3;
                case 0x70:
                    switch (mem->unk25) {
                        case 9:
                            chflysaucer_updateDialog(arg0, 0x10E6, 1);
                            return 4;
                        case 8:
                            if (collectable_isSpawned(0x18, 1)) {
                                chflysaucer_updateDialog(arg0, 0x10E8, 1);
                                return 4;
                            }
                            chflysaucer_updateDialog(arg0, 0x10E7, 1);
                            return 4;
                    }
                    break;
                case 0x72:
                    switch (mem->unk25) {
                        case 7:
                            if (collectable_isSpawned(9, 4)) {
                                chflysaucer_updateDialog(arg0, 0x10E8, 1);
                                return 4;
                            }
                            chflysaucer_updateDialog(arg0, 0x10E7, 1);
                            return 4;
                        case 9:
                            chflysaucer_updateDialog(arg0, 0x10E8, 1);
                            return 4;
                    }
                    break;
            }
            return 3;
        case 0x59:
            switch (arg2.word) {
                case 0x19:
                case 0x1B:
                case 0x64:
                case 0x6A:
                case 0x6E:
                    _capod_entrypoint_14();
                    chflysaucer_setControlState(arg0, 2);
                    chflysaucer_setFlightState(arg0, 2);
                    return 4;
                default:
                    return 3;
            }
        case 0x3D:
            chflysaucer_updateEvents(arg0, arg2.word);
            return 1;
        case 0xD:
            switch ((arg2.word >> 16) & 0xFFFF) {
                case 0x18:
                    chflysaucer_switchCamera(arg0, 0x72, 0x418, event_getPointerArg());
                    return 1;
                case 9:
                    chflysaucer_switchCamera(arg0, 0x70, 0x418, event_getPointerArg());
                    break;
            }
            break;
        default:
            return 0;
    }
    return 1;
}

void chflysaucer_updateEntrance(Actor *arg0) {
    f32 sp1C[3];

    if (!arg0->unk74_30 && player_isCachedWithinRange(arg0->position, 0xFA) && !func_800DB9B0()) {
        if (arg0->unk64_20) {
            if (!flag_getValue(FLAG_414_UNK)) {
                if (activePlayer_canPerformAction(1, 0)) {
                    flag_setValueTrue(FLAG_414_UNK);
                    chflysaucer_updateDialog(arg0, 0x10DB, 1);
                }
            } else if (activePlayer_includedInTransformMask(1)) {
                ml_vec3f_copy(sp1C, arg0->position);
                sp1C[1] += 150.0f;
                if (player_isCachedWithinRange(sp1C, 0x78)) {
                    chflysaucer_setControlState(arg0, 5);
                } else if (activePlayer_canStartAction(1, 0) && controller_getButtonFrames(0, 1) == 1) {
                    chflysaucer_updateDialog(arg0, 0x10DC, 1);
                }
            }
        } else if (!flag_getAndSetValue(FLAG_413_UNK, 1)) {
            chflysaucer_updateDialog(arg0, 0x10DD, 1);
        } else if (controller_getButtonFrames(0, 1) == 1) {
            chflysaucer_updateDialog(arg0, 0x10DE, 1);
        }
    }
}

void chflysaucer_pushPlayer(Actor *arg0) {
    activePlayer_pushOutOfCylinder(arg0->position, 65.0f, 0.0f, 90.0f);
}

void chflysaucer_startRouteCamera(Actor *arg0) {
    Struct_chflysaucer_mem *sp34;
    void *spline;
    s16 *temp_t0;
    u8 temp_v1;

    sp34 = actor_getAdditionalMem(arg0, 0);
    spline = actor_getAdditionalMem(arg0, 1);
    temp_v1 = sp34->unk26;
    temp_t0 = &D_80804624_chflysaucer[temp_v1];
    if (D_80804274_chflysaucer[temp_v1] != -1.0f && *temp_t0 != -1) {
        if (_suspline_isTimeInRange(spline, D_80804274_chflysaucer[temp_v1])) {
            _capod_entrypoint_13(arg0->marker, NULL, *temp_t0, 0x4C21);
            chflysaucer_setControlState(arg0, 1);
            chflysaucer_setFlightState(arg0, 1);
        }
    }
}

void chflysaucer_updateEngineSound(Actor *arg0, f32 arg1) {
    if (arg0->unk5F == 0) {
        arg0->unk5F = sfxsource_playSoundList(0, arg0->position, D_80804634_chflysaucer);
    } else {
        if (arg1 < 0.5f) {
            arg1 = 0.5f;
        }
        if (arg1 > 1.5f) {
            arg1 = 1.5f;
        }
        sfxsource_setPitch(arg0->unk5F, arg1);
        sfxsource_playSoundList(arg0->unk5F, arg0->position, NULL);
    }
}

void chflysaucer_updateLoopSound(Actor *actor, Struct_chflysaucer_mem *s, s32 arg2) {
    if (arg2 == s->unk2D) {
        if (arg2 != 3) {
            sfxsource_playSoundList(s->unk2C, actor->position, NULL);
        }
        return;
    }
    switch (arg2) {
        case 3:
            sfxsource_freeSfxsourceByIndex(s->unk2C);
            s->unk2C = 0;
            break;
        case 0:
        case 1:
        case 2:
            sfxsource_setSoundListPitch(D_8080465C_chflysaucer[arg2]);
            s->unk2C = sfxsource_playSoundList(s->unk2C, actor->position, D_80804648_chflysaucer);
            break;
    }
    s->unk2D = arg2;
}

void chflysaucer_updateFlightInput(Actor *arg0) {
    Struct_chflysaucer_mem *mem;
    void *sp38;
    void *sp34;
    f32 stick[2];
    f32 dx;
    f32 dy;
    f32 absX;
    f32 absY;
    s32 dir;

    mem = actor_getAdditionalMem(arg0, 0);
    if (mem->unk24 == 2) {
        sp38 = actor_getAnimCtrlByIndex(mem->unk2);
        sp34 = actor_getAnimCtrlByIndex(mem->unk0);
        dir = 0;
        controller_getStick(0, stick);
        dx = stick[0] - mem->unk4;
        dy = stick[1] - mem->unk8;
        absX = dx > 0.0f ? dx : -dx;
        absY = dy > 0.0f ? dy : -dy;
        if (absX > absY) {
            if (dx > 0.25f) {
                dir = 4;
            } else if (dx < -0.25f) {
                dir = 3;
            }
        } else {
            if (dy > 0.25f) {
                dir = 2;
            } else if (dy < -0.25f) {
                dir = 1;
            }
        }
        if (dir != mem->unk27) {
            switch (dir) {
                case 0:
                    break;
                case 3:
                    anctrl_setIndex(sp38, 0x484);
                    anctrl_setIndex(sp34, 0x489);
                    break;
                case 4:
                    anctrl_setIndex(sp38, 0x485);
                    anctrl_setIndex(sp34, 0x48A);
                    break;
                case 1:
                    anctrl_setIndex(sp38, 0x482);
                    anctrl_setIndex(sp34, 0x487);
                    break;
                case 2:
                    anctrl_setIndex(sp38, 0x483);
                    anctrl_setIndex(sp34, 0x488);
                    break;
            }
            if (dir != 0) {
                anctrl_setPlaybackType(sp38, 1);
                anctrl_start(sp38);
                anctrl_setPlaybackType(sp34, 1);
                anctrl_start(sp34);
            }
            mem->unk27 = dir;
        }
        anctrl_update(sp38);
        anctrl_update(sp34);
    }
}

void chflysaucer_actor2A2_update(Actor *arg0) {
    Struct_chflysaucer_mem *mem;
    f32 sp68[3];
    f32 sp5C[3];
    f32 sp58;
    f32 sp4C[3];
    f32 sp40[3];
    f32 timer;
    s32 pad;
    void *spline;
    s32 pad2[2];

    mem = actor_getAdditionalMem(arg0, 0);
    if (!arg0->unk64_20 && flag_getValue(FLAG_0EB_MAGIC_POWER_SAUCER_OF_PERIL)) {
        arg0->unk64_20 = TRUE;
    }
    switch (arg0->unk70_10) {
        case 1:
            switch (mem->unk26) {
                case 0:
                    switch (mem->unk25) {
                        case 0:
                            chflysaucer_updateEntrance(arg0);
                            chflysaucer_pushPlayer(arg0);
                            break;
                        case 5:
                            chflysaucer_setControlState(arg0, 6);
                            activePlayer_checkInterruptWithMarker(0x27, arg0->marker);
                            break;
                        case 6:
                            activePlayer_getRotation(sp5C);
                            sp58 = ml_balancedNormalizeAngle_diff_f(arg0->rotation[1], sp5C[1]);
                            sp5C[1] += sp58 * 0.45f;
                            activePlayer_setRotation(sp5C);
                            player_getCachedCoords(sp68);
                            ml_vec3f_copy(sp40, arg0->position);
                            sp40[1] += 90.0f;
                            ml_getdiff_vec3f(sp4C, sp40, sp68);
                            ml_vec3f_apply_scale(sp4C, 0.45f);
                            ml_vec3f_add(sp68, sp4C);
                            activePlayer_warpToPosition(sp68);
                            if (ml_vec3f_distance_sq(sp68, sp40) < 2500.0f && sp58 > -5.0f && sp58 < 5.0f) {
                                activePlayer_checkInterrupt(0x28);
                                chflysaucer_updateState(arg0);
                            }
                            break;
                    }
                    break;
                case 6:
                    chflysaucer_pushPlayer(arg0);
                    break;
            }
            break;
        case 2:
            timer = actor_getAnimTimer(arg0);
            if (actor_isAnimStopped(arg0)) {
                chflysaucer_setState(arg0, 3);
            }
            if (timer > 0.05f && timer < 0.14f && mem->unk18 < 0.4f) {
                mem->unk18 += 0.02f;
            }
            if (timer > 0.14f && timer < 0.31f && mem->unk18 > 0.2f) {
                mem->unk18 -= 0.03f;
            }
            if (timer > 0.31f && timer < 0.46f && mem->unk18 < 0.55f) {
                mem->unk18 += 0.02f;
            }
            if (timer > 0.46f && timer < 0.55f && mem->unk18 > 0.45f) {
                mem->unk18 -= 0.03f;
            }
            if (timer > 0.55f && timer < 0.58f && mem->unk18 < 0.7f) {
                mem->unk18 += 0.02f;
            }
            if (timer > 0.58f && timer < 0.65f && mem->unk18 > 0.6f) {
                mem->unk18 -= 0.03f;
            }
            if (timer > 0.65f && timer < 0.71f && mem->unk18 < 0.85f) {
                mem->unk18 += 0.02f;
            }
            if (timer > 0.71f && timer < 0.85f && mem->unk18 > 0.8f) {
                mem->unk18 -= 0.03f;
            }
            chflysaucer_updateTransform(arg0);
            chflysaucer_updateEngineSound(arg0, mem->unk18);
            if (actor_isAnimAt(arg0, 0.62f)) {
                _subaddieaudioquick_playSound(arg0, arg0->position, D_80804260_chflysaucer);
                chflysaucer_updateLoopSound(arg0, mem, 3);
            } else if (timer < 0.21f) {
                chflysaucer_updateLoopSound(arg0, mem, 0);
            } else if (timer > 0.3f && timer < 0.44f) {
                chflysaucer_updateLoopSound(arg0, mem, 1);
            } else if (timer > 0.5f && timer < 0.62f) {
                chflysaucer_updateLoopSound(arg0, mem, 2);
            }
            break;
        case 3:
            if (mem->unk18 <= 0.99f) {
                mem->unk18 += 0.01f;
            } else {
                chflysaucer_setState(arg0, 4);
            }
            chflysaucer_updateTransform(arg0);
            chflysaucer_updateEngineSound(arg0, mem->unk18);
            break;
        case 4:
            chflysaucer_updateTransform(arg0);
            chflysaucer_updateEngineSound(arg0, mem->unk18);
            break;
        case 5:
            switch (mem->unk25) {
                case 3:
                    arg0->unk58 -= time_getDelta();
                    if (arg0->unk58 <= 0.0f) {
                        chflysaucer_updateState(arg0);
                    }
                    break;
                case 4:
                    break;
                default:
                    spline = actor_getAdditionalMem(arg0, 1);
                    _suspline_updateSpeed(spline);
                    _suspline_setPreviousTime(spline, _suspline_getTime(spline));
                    if (!chflysaucer_updateSpline(arg0)) {
                        timer = _suspline_getTime(spline);
                        chflysaucer_queueEvent(arg0, 65535.0f * timer);
                    }
                    break;
            }
            chflysaucer_updateTransform(arg0);
            chflysaucer_updateEngineSound(arg0, mem->unk18);
            if (mem->unk2E == 0 && chflysaucer_getStage(arg0) == 1) {
                func_800D2770(0xC0, 0);
                mem->unk2E = 1;
            } else {
                func_800D24E8(0xC0, D_801275C8, 0);
            }
            chflysaucer_startRouteCamera(arg0);
            break;
    }
    chflysaucer_updateFlightInput(arg0);
}

void chflysaucer_updateTransform(Actor *arg0) {
    Struct_chflysaucer_mem *mem;
    f32 sp48[3];
    f32 sp3C[3];
    f32 sp30[3];
    f32 temp;

    mem = actor_getAdditionalMem(arg0, 0);
    sp3C[0] = arg0->rotation[0];
    sp3C[1] = arg0->rotation[1];
    sp3C[2] = arg0->rotation[2] - mem->unk1C;
    switch (mem->unk24) {
        case 2:
            sp48[0] = arg0->position[0];
            sp48[1] = arg0->position[1] - 100.0f;
            sp48[2] = arg0->position[2];
            sp3C[1] += 180.0f;
            sp3C[0] = -sp3C[0];
            sp3C[2] = arg0->rotation[2];
            character_setForcedRotation(character_getActiveIndex(), sp3C);
            sp3C[1] -= 180.0f;
            sp3C[0] = -sp3C[0];
            break;
        case 1:
            ml_vec3f_copy(sp30, arg0->rotation);
            sp30[2] = -sp30[2];
            ml_rotateOffsetRollPitchYaw(sp48, sp30, 0.0f, -70.0f, 0.0f);
            ml_vec3f_add(sp48, arg0->position);
            sp3C[2] = -sp3C[2];
            break;
        case 0:
            ml_rotateOffsetPitchYaw(sp48, arg0->rotation[0], arg0->rotation[1], 0.0f, 90.0f, 0.0f);
            ml_vec3f_add(sp48, arg0->position);
            sp3C[2] = -sp3C[2];
            break;
        case 3:
            temp = mem->unkC[1];
            temp += 40.0f;
            ml_rotateOffsetPitchYaw(sp48, arg0->rotation[0], arg0->rotation[1], 0.0f, temp, 0.0f);
            ml_vec3f_add(sp48, arg0->position);
            sp3C[2] = -sp3C[2];
            break;
    }
    activePlayer_warpToPosition(sp48);
    activePlayer_setRotation(sp3C);
}

void chflysaucer_actor2A2_init(Actor *arg0) {
    Struct_chflysaucer_mem *mem;
    s32 map;

    mem = actor_getAdditionalMem(arg0, 0);
    map = map_getCurrent();
    mem->unk2D = 3;
    if (func_800D211C(0x8D) < 0x226) {
        func_800D2054(0, 0x8D, 0x226);
    }
    ml_vec3f_assign_value(mem->unkC, 0.0f, 110.0f, 0.0f);
    switch (chflysaucer_getStage(arg0)) {
        case 0:
            if (_glcutDll_isSpecialCutsceneActive()) {
                chflysaucer_setState(arg0, 6);
            } else if (game_isReplayMinigame() && map == 0x124) {
                chflysaucer_setStartPosition(arg0);
                chflysaucer_updateState(arg0);
                chflysaucer_setState(arg0, 2);
            } else if (map == 0xD6 && flag_getValue(FLAG_094_UNK)) {
                chflysaucer_setStartPosition(arg0);
            } else {
                actor_mark_delete(arg0);
            }
            break;
        case 6:
            if (map == 0xD6) {
                chflysaucer_setStartPosition(arg0);
                chflysaucer_showAward(arg0);
            } else {
                actor_mark_delete(arg0);
            }
            break;
        case 2:
            if (map == 0x13C) {
                chflysaucer_finishRace(arg0);
            } else {
                actor_mark_delete(arg0);
            }
            break;
        case 3:
            if (map == 0x124) {
                chflysaucer_finishRace(arg0);
            } else {
                actor_mark_delete(arg0);
            }
            break;
        case 4:
            if (map == 0x13B) {
                chflysaucer_finishRace(arg0);
            } else {
                actor_mark_delete(arg0);
            }
            break;
        case 5:
            if (map == 0x124) {
                chflysaucer_finishRace(arg0);
            } else {
                actor_mark_delete(arg0);
            }
            break;
        case 1:
            if (map == 0x124) {
                flag_setValue(FLAG2_6E9_EASTER_EGG_WW_SAUCER_OF_PERIL_ALL_BLUE, rand_percentChance(0.001f) ? TRUE : FALSE);
                chflysaucer_setState(arg0, 2);
            }
            break;
    }
}

void chflysaucer_actor2A2_free(Actor *arg0) {
    Struct_chflysaucer_mem *sp24;

    sp24 = actor_getAdditionalMem(arg0, 0);
    chflysaucer_freeAnimation(arg0);
    chflysaucer_freeSecondaryAnimation(arg0);
    if (!arg0->unk64_19) {
        chflysaucer_setFlightState(arg0, 0);
    }
    chflysaucer_setControlState(arg0, 0);
    chflysaucer_updateLoopSound(arg0, sp24, 3);
}

void chflysaucer_resetTextureOffsets(Actor *arg0) {
    u8 temp;

    temp = asset_getModelVariant(arg0->marker->unk14);
    if (temp) {
        modelRender_setTextureOffset(temp, 0, 0);
        modelRender_setTextureOffset(temp, 1, 4);
        modelRender_setTextureOffset(temp, 2, 8);
    }
}

f32 chflysaucer_getBonePitch(Actor *arg0) {
    void *model;
    f32 sp30[3];
    f32 sp24[3];
    s32 pad;
    s32 temp;

    model = modelbin_getSkeleton(marker_loadModel(arg0->marker));
    temp = animMtxList_getFromId(arg0->marker->unk10);
    animMtxList_getBonePosition(temp, model, 0x2A, sp30);
    animMtxList_getBonePosition(temp, model, 0x2B, sp24);
    return ml_getPitchBetween(sp30, sp24);
}

void chflysaucer_drawModel(Actor *arg0, f32 *arg1, f32 *arg2, GraphicsBuffers *arg3) {
    Struct_chflysaucer_mem *mem;
    void *sp70;
    void *sp6C;
    f32 sp60[3];
    f32 sp5C;

    mem = actor_getAdditionalMem(arg0, 0);
    sp70 = asset_load(0x829);
    sp6C = asset_load(0x82A);
    asset_setLocked(0x829, 1);
    asset_setLocked(0x82A, 1);
    sp5C = chflysaucer_getBonePitch(arg0);
    mem->unk1C = sp5C;
    ml_vec3f_copy(sp60, arg2);
    sp60[2] += sp5C;
    switch (mem->unk24) {
        case 2:
            if (sp6C) {
                f32 sp50[3];
                void *sp4C;

                sp4C = actor_getAnimCtrlByIndex(mem->unk0);
                ml_rotateOffsetRollPitchYaw(sp50, arg2, 0.0f, 105.0f, 8.0f);
                ml_vec3f_add(sp50, arg1);
                anctrl_updateAnimation(sp4C);
                func_800DF41C(func_8008C27C(anctrl_getAnimation(sp4C)));
                modelRender_setVisibilityCheck(0);
                func_800DF830(arg0->unk7A_14);
                modelRender_drawModel(sp50, sp60, arg0->scale * 0.95f, NULL, sp6C);
            }
            break;
        case 1:
        case 3:
            if (sp6C) {
                f32 sp40[3];
                void *sp3C;

                sp3C = actor_getAnimCtrlByIndex(mem->unk0);
                ml_rotateOffsetRollPitchYaw(sp40, arg2, 0.0f, mem->unkC[1] + 35.0f, 15.0f);
                ml_vec3f_add(sp40, arg1);
                anctrl_updateAnimation(sp3C);
                func_800DF41C(func_8008C27C(anctrl_getAnimation(sp3C)));
                modelRender_setVisibilityCheck(0);
                func_800DF830(arg0->unk7A_14);
                modelRender_drawModel(sp40, sp60, arg0->scale * 0.95f, NULL, sp6C);
            }
            break;
    }
    if (mem->unk24 == 2 && sp70) {
        f32 sp30[3];
        void *sp2C;

        sp2C = actor_getAnimCtrlByIndex(mem->unk2);
        ml_rotateOffsetRollPitchYaw(sp30, arg2, 0.0f, 105.0f, 11.0f);
        ml_vec3f_add(sp30, arg1);
        anctrl_updateAnimation(sp2C);
        func_800DF41C(func_8008C27C(anctrl_getAnimation(sp2C)));
        modelRender_setVisibilityCheck(0);
        func_800DF830(arg0->unk7A_14);
        modelRender_drawModel(sp30, sp60, arg0->scale * 0.95f, NULL, sp70);
    }
    asset_setLocked(0x829, 0);
    asset_setLocked(0x82A, 0);
}

void chflysaucer_actor2A2_draw(Actor *arg0, GraphicsBuffers *arg1) {
    f32 sp6C[3];
    f32 sp60[3];
    f32 sp54[3];
    f32 sp48[3];
    Struct_chflysaucer_mem *mem;
    f32 sp38[3];
    void *sp34;

    mem = actor_getAdditionalMem(arg0, 0);
    modelRender_setAppendageVisibility(1, 0);
    switch (mem->unk24) {
        case 2:
            coords_startView();
            ml_vec3f_assign_value(sp54, 0, 0, 300.0f);
            ml_vec3f_clear(sp48);
            coords_setPosition(sp54);
            coords_setRotation(sp48);
            coords_update();
            coords_setProjection(arg1);
            ml_vec3f_assign_value(sp60, -10.0f, -180.0f, 0);
            ml_vec3f_assign_value(sp6C, 0.0f, -180.0f, 163.0f);
            break;
        case 1:
            ml_vec3f_copy(sp60, arg0->rotation);
            ml_vec3f_copy(sp38, arg0->rotation);
            sp38[2] = -sp38[2];
            ml_rotateOffsetRollPitchYaw(sp6C, sp38, 0.0f, -180.0f, 0.0f);
            ml_vec3f_add(sp6C, arg0->position);
            sp60[2] = -sp60[2];
            break;
        case 0:
            modelRender_setAppendageVisibility(1, 1);
            /* fallthrough */
        case 3:
            ml_vec3f_copy(sp6C, arg0->position);
            ml_vec3f_copy(sp60, arg0->rotation);
            sp60[2] = -sp60[2];
            break;
    }
    if (!arg0->unk64_20) {
        chflysaucer_resetTextureOffsets(arg0);
    }
    actor_setRenderSettings(arg0);
    modelRender_setPreDrawCallback(actor_preDraw, arg0);
    modelRender_drawModel(sp6C, sp60, arg0->scale, actor_getScaledDrawOffset(arg0), actor_setSecondaryModel(arg0->marker));
    sp60[0] -= 5.0f;
    if (arg0->unk7C_12) {
        sp34 = modelbin_getSkeleton(marker_loadModel(arg0->marker));
        chflysaucer_drawModel(arg0, sp6C, sp60, arg1);
        animMtxList_getBonePosition(animMtxList_getFromId(arg0->marker->unk10), sp34, 3, mem->unkC);
    }
    if (mem->unk24 == 2) {
        coords_endView();
        coords_setProjection(arg1);
    }
}

ActorData* chflysaucer_actor2A2_getActorData()
{
    return &D_80804668_chflysaucer;
}

s32 chflysaucer_getRandomColor(void) {
    f32 r = rand_f();

    if (flag_getValue(FLAG2_6E9_EASTER_EGG_WW_SAUCER_OF_PERIL_ALL_BLUE) != 0) {
        return 2;
    }
    if (r < 0.5f) {
        return 0;
    }
    if (r < 0.8333333f) {
        return 1;
    }
    return 2;
}

void chflysaucer_spawnRouteActor(ActorMarker *arg0, f32 *arg1, f32 *arg2, s32 arg3, s32 arg4, f32 arg5) {
    f32 sp24[3];
    Actor *a;

    a = actor_spawnWithYaw_f32(0x2A4, arg1, (s32)(arg2[1] + 180.0f));
    sp24[0] = arg2[0];
    sp24[1] = arg2[1];
    sp24[2] = (f32)arg3 - arg2[2];
    a->unk3C = arg0;
    a->rotation[0] = -sp24[0];
    a->unk79_4 = arg4;
    ml_rotateOffsetRollPitchYaw(a->position, sp24, 0.0f, 150.0f, 1000.0f);
    ml_vec3f_add(a->position, arg1);
    ml_vec3f_copy(&a->actorDataf[4], arg1);
    a->unk58 = arg5;
}

void chflysaucer_spawnRouteActors(ActorMarker *arg0, f32 *arg1, f32 *arg2, s32 *arg3, s32 arg4, f32 arg5) {
    s32 i;
    s32 type;

    for (i = 0; arg3[i] != -1; i++) {
        switch (arg4) {
            case 1:
                type = chflysaucer_getRandomColor();
                break;
            case 2:
                type = 0;
                break;
            case 3:
                type = 1;
                break;
            case 4:
                type = 2;
                break;
            case 5:
                type = D_808046B0_chflysaucer[i];
                break;
            default:
                break;
        }
        chflysaucer_spawnRouteActor(arg0, arg1, arg2, arg3[i], type, arg5);
    }
}

void chflysaucer_spawnTrackActors(Actor *arg0, s32 arg1, s32 arg2, f32 arg3) {
    f32 sp34[3];
    f32 sp28[3];
    s32 pad;
    ActorMarker *marker;

    marker = arg0->marker;
    chflysaucer_updateSplineTarget(arg0, sp34, sp28, 1000.0f);
    sp28[0] = -sp28[0];
    chflysaucer_spawnRouteActors(marker, sp34, sp28, D_808046C4_chflysaucer, arg1, arg3);
}

void chflysaucer_actor2A4_init(Actor *actor) {
    switch (actor->unk79_4) {
        case 1:
            func_80103140(actor, 0x826, actor->marker->unk16);
            break;
        case 2:
            func_80103140(actor, 0x827, actor->marker->unk16);
            break;
    }
    actor->scale = 0.3f;
    actor->actorDataf[3] = 1e8f;
}

void chflysaucer_actor2A4_free(s32 arg0) 
{
}

void chflysaucer_setRenderState(Actor *arg0, s32 arg1) {
    func_80102424(arg0, arg1);
    if (arg0->unk70_10 == 2) {
        _subaddiefade_startFadeOut(arg0);
        actor_setDrawListBit(arg0, 2);
    }
}

void chflysaucer_actor2A4_update(Actor *actor) {
    switch (actor->unk70_10) {
        case 1:
            if (actor->unk58 > 0.0f) {
                actor->unk58 -= time_getDelta();
            } else {
                chflysaucer_setRenderState(actor, 2);
            }
            break;
        case 2:
            _subaddiefade_addAlpha(actor, -0x3C);
            break;
    }
}

void chflysaucer_spawnParticles(Actor *arg0, s32 arg1) {
    s32 sp24;
    f32 *temp_a1;
    s32 temp_v0;

    temp_v0 = func_800B53A4(6);
    temp_a1 = arg0->position;
    sp24 = temp_v0;
    func_800BABB8(temp_v0, temp_a1, temp_a1, 0x3FB33333, D_808046DC_chflysaucer);
    particleEmitter_setAsset(sp24, arg1);
    particleEmitter_emitN(sp24, 6);
}

s32 chflysaucer_actor2A4_eventHandler(Actor *arg0, s32 arg1, s32 arg2) {
    ActorMarker *other;

    if (arg1 == 0x40) {
        other = *(ActorMarker **)&arg2;
        if (_subaddiefade_getAlpha(arg0) > 0x60) {
            chflysaucer_spawnParticles(arg0, D_80804704_chflysaucer[arg0->unk79_4]);
            _chscorepoints_queueSpawn(arg0->unk79_4 + 1, 0, arg0->position, 1);
            D_801275C8 += arg0->unk79_4 + 1;
            chflysaucer_setRenderState(arg0, 2);
            actor_disableCollision(arg0);
        }
        if (other->unk18_16) {
            event_sendToActorByMarker(other, 0x98, 0);
        }
    } else {
        return 0;
    }
    return 1;
}

ActorData* chflysaucer_actor2A4_getActorData()
{
    return &D_8080470C_chflysaucer;
}
