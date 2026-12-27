#include "common.h"
#include "gameflags.h"

// the mine cart targets
typedef struct {
    u8 unk0;
    u8 unk1;
    u8 pad2[2];
    u8 unk4;
    u8 pad5[3];
    f32 unk8;
    u8 padC[8];
    u8 unk14;
    u8 pad15[3];
    u8 unk18[0xC];
} Struct_chtntmineshoot_Minecart;

// the minigame itself
typedef struct {
    s32 unk0;
    s32 unk4;
    f32 unk8;
    u8 unkC;
    u8 padD[3];
    s32 unk10;
    f32 unk14;
} Struct_chtntmineshoot_Game;

typedef struct {
    s16 unk0;
    s16 unk2;
} Struct_chtntmineshoot_Dialog;

typedef struct {
    f32 unk0[3];
} Struct_chtntmineshoot_Vec3;

typedef struct {
    s32 unk0;
    u8 pad4[2];
    u16 unk6;
    f32 unk8;
    f32 unkC;
    f32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
    f32 unk20;
    f32 unk24;
    f32 unk28;
    f32 unk2C;
} Struct_chtntmineshoot_1F90;

void _bsfirstp_enterFirstPersonForPlayer();
void _capod_entrypoint_13(ActorMarker *, ActorMarker *, u32, u32);
void _capod_entrypoint_14(void);
s32 _gccubesearch_findPropsByActorId(s32, Prop **, s32);
void _gcfrontend_resetCurrentAction();
void _gcfrontend_resetAction();
void _gcfrontend_markEntryComplete(s32);
u32 _gcgoto_warpToMap(u32, u32);
s32 _glcutDll_isCutsceneActive(u32);
void _glcutDll_startCutscene(s32, u32);
void _subaddieDll_entrypoint_4(Actor *, u32);
s32 _subaddieaudioloop_update(Actor *, f32 *, u32, void *);
s32 _subaddiedialog_show(ActorMarker *, u32, u32, f32 *, u32);
void _subaddiefade_startFadeOut(Actor *);
void _subaddierouteDll_cacheRouteNodes(Actor *);
void _subaddierouteDll_initSearchResult(Actor *, void *, f32 *);
s32 _subaddierouteDll_findOpenRouteDirection(Actor *, void *, f32, f32, f32, s32);
s32 _subaddieskeleton_tryGetReferencePosition(ActorMarker *, s32, f32 *);
void _susubgame_disableMeter(s32);
s32 ability_getValue(s32);
Actor *actorList_getFromMarker(ActorMarker *);
s32 actor_disableCollision(Actor *);
void *actor_getAdditionalMem(Actor *, u32);
s32 actor_isAnimStopped(Actor *);
void actor_mark_delete(Actor *);
void actor_setAnimDuration(Actor *, f32);
Actor *actor_spawnWithYaw_s16(s32, s16 *, u32);
void *asset_load(s32);
u32 character_getActiveIndex(void);
void character_getCoords(s32, f32 *);
s32 character_getTransform(s32);
f32 character_getYaw(u32);
s32 collectable_isSpawned(s32, s32);
void collectable_spawnItem(u32, s32, f32 *, u32, ActorMarker *);
s32 event_sendToActorsOfType(s32, s32, s32);
s32 flag_getAndSetValue(s32, s32);
s32 func_8001211C(void);
void activePlayer_pushOutOfCylinder(f32 *, f32, f32, f32);
void particleEmitter_setAsset(s32, s32);
void particleEmitter_setAlpha(s32, s32);
s32 func_800BABB8(s32, f32 *, f32 *, f32, void *);
s32 particleEmitter_spawnFromCommands(f32 *, f32 *, f32, s32, void *);
u8 sfxsource_new(void);
void sfxsource_setVolume(u8, s32);
void sfxsource_setPosition(u8, f32 *);
void sfxsource_play(u8);
void sfxsource_stop(u8);
void sfxsource_setDistanceFalloff(u8, s32);
void func_800C4AF0(f32 *, void *);
s32 gctransitionDll_startMapTransitionStyle(s32);
void func_800CE88C(s32, s32);
void func_800CE8D8(s32, f32, s32);
s32 func_800D2054(s32, s32, s32);
s32 func_800D211C(s32);
void hud_setItemValue(u32, u32, u32);
void func_800D24E8(s32, s32, s32);
void hud_hideItem(u32);
void refPoints_getPosition(void *, s32, f32 *);
void modelRender_setEnvColorAndAlpha(s32, s32, s32, s32);
s32 func_800E1610(s32, f32, f32, f32 *);
void draw_setDistanceCheck(s32);
void draw_setRenderMode(u32);
void draw_drawScaledImageAtPosition(GraphicsBuffers *, void *, s32, s32, f32 *, f32 *);
s32 map_getReturnMap(void);
void ml_reflectVectorAcrossPlane(f32 *, f32 *, f32 *);
s32 ml_getYawFromVector(f32 *, f32 *);
void character_setDroneCallback(s32, void *, ActorMarker *);
s32 character_checkInterrupt(s32, u32);
s32 character_checkInterruptWithValue(s32, s32, s32);
void character_setControlsLocked(u32, s32);
s32 collision_moveAlongSegment(f32 *, f32 *, f32 *, s32, f32);
void comusic_setFadeDuration(f32);
void func_80101FDC(Actor *, u32);
void func_80102424(Actor *, s32);
void func_80102BF8(Actor *, f32, f32, f32);
s32 func_80103140(Actor *, u32, u16);
f32 actor_getModelRadius(Actor *);
f32 actor_getModelHeight(Actor *);
void *refPoints_getBuffer(void);
Actor *actor_spawnChild(s32, Actor **);
void func_80108B04(Actor *, u32);
s32 actor_updateMovement(Actor *, s32);
f32 func_8010CD28(Actor *);
s16 player_canCachedPlayerReadInput(void);
void game_setMapTransitionWithStyle(s32, s32);
s32 game_isReplayMinigame(void);
f32 meter_getValue(s32);
s32 meter_isEmpty(s32);
void ml_getScaledVec3f(f32 *, f32 *, f32);
f32 ml_map_f(f32, f32, f32, f32, f32);
f32 ml_min_f(f32, f32);
f32 ml_normalizeAngle_f(f32);
void ml_translateAngleDist(f32 *, f32, f32);
void ml_vec3f_add(f32 *, f32 *);
void ml_vec3f_apply_scale(f32 *, f32);
void ml_vec3f_assign_value(f32 *, f32, f32, f32);
void ml_vec3f_clear(f32 *);
void ml_vec3f_copy(f32 *, f32 *);
f32 ml_vec3f_distance(f32 *, f32 *);
void ml_vec3f_getVecFromYaw(f32 *, f32, f32);
void ml_vec3f_getVectorOfMagnitude(f32 *, f32 *, f32);
void ml_vec3f_sum(f32 *, f32 *, f32 *);
void modelRender_setAppendageVisibility(s32, s32);
void particleEmitter_emitN(s32, s32);
f32 rand_f(void);
f32 rand_fBounded(f32, f32);
s32 rand_i(void);
void rumble_play(s32, f32, f32, f32);
void sfxSource_setunk43_7ByIndex(u8, s32);
s32 sfxsource_freeSfxsourceByIndex(u8);
void sfxsource_setSfxId(u8, s32);
void soundEffect_play(s32);
f32 time_getDelta(void);
s32 timer_reachedZero(f32 *);
void chtntmineshoot_playSounds(Actor *arg0);
void chtntmineshoot_spawnParticles(Actor *arg0);
void chtntmineshoot_playExplosionFeedback(f32 *position, f32 arg1);
void chtntmineshoot_updateSound(Actor *arg0);
void chtntmineshoot_spawnFuseParticles(f32 *arg0);
void chtntmineshoot_setMinecartState(Actor *arg0, s32 arg1);
s32 chtntmineshoot_setState(Actor *actor, s32 arg1);
int chtntmineshoot_updateMinecart(Actor *arg0, s32 arg1);
s32 chtntmineshoot_updateAim(Actor *arg0);
s32 chtntmineshoot_updateAimState(Actor *actor);
void chtntmineshoot_resetGlow(Actor *arg0);
void chtntmineshoot_setGlowState(Actor *arg0, s32 arg1);
void chtntmineshoot_updateGlow(Actor *actor);
ActorData *chtntmineshoot_actor2BE_getActorData(void);
void chtntmineshoot_setGameState(Actor *arg0, s32 arg1);
void chtntmineshoot_updatePitch(Actor *arg0);
void chtntmineshoot_updateFuse(Actor *arg0);
void chtntmineshoot_updateLongFuse(Actor *arg0);
s32 chtntmineshoot_spawnTargets(Actor **arg0);
s32 chtntmineshoot_startDialogue(Actor *arg0, s32 arg1);
s32 chtntmineshoot_hasHighScore(Actor *arg0, s32 arg1, s32 arg2);
void chtntmineshoot_updateDialogue(Actor *arg0, s32 arg1, s32 arg2);
ActorData *chtntmineshoot_actor2BC_getActorData(void);
void chtntmineshoot_spawnImpact(void);
void chtntmineshoot_startTransition(Actor *actor);
ActorData *chtntmineshoot_actor2BD_getActorData(void);
void chtntmineshoot_spawnDebris(Actor **arg0, s32 arg1);
s32 chtntmineshoot_updateDebris(Actor *arg0);
void chtntmineshoot_updateDebrisRotation(Actor *arg0, s32 arg1);
void chtntmineshoot_spawnDebrisParticles(Actor *actor);
ActorData *chtntmineshoot_actor2C3_getActorData(void);

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chtntmineshoot_Anim;

void chtntmineshoot_actor2BE_update(Actor *arg0);
void func_80105834();
void chtntmineshoot_actor2BE_draw(Actor *arg0, GraphicsBuffers *arg1);
void func_80108ED0();
void chtntmineshoot_actor2BE_init(Actor *arg0);
void func_80107C2C();
s32 chtntmineshoot_actor2BE_eventHandler(Actor *actor, s32 event, s32 arg2);
void chtntmineshoot_actor2BC_update(Actor *actor);
void func_80101870(Actor *, GraphicsBuffers *);
void chtntmineshoot_actor2BC_free(Actor *arg0);
void chtntmineshoot_actor2BC_init(Actor *arg0);
s32 chtntmineshoot_actor2BC_eventHandler(Actor *arg0, s32 arg1, Struct_chtntmineshoot_Dialog arg2);
void chtntmineshoot_actor2BD_update(Actor *actor);
void chtntmineshoot_actor2BD_free(Actor *arg0);
void chtntmineshoot_actor2BD_init(Actor *arg0);
s32 chtntmineshoot_actor2BD_eventHandler(Actor *arg0, s32 arg1, s32 arg2);
void chtntmineshoot_actor2C3_update(Actor *arg0);
void chtntmineshoot_actor2C3_draw(Actor *arg0, GraphicsBuffers *arg1);
void chtntmineshoot_actor2C3_init(Actor *arg0);

Struct_chtntmineshoot_Anim D_80802550_chtntmineshoot[6] = {
    { 0.0f, 0, 0 },
    { 1.0f, 0x41D, 10 },
    { 1.0f, 0x41D, 74 },
    { 1.0f, 0x41D, 10 },
    { 1.0f, 0x41D, 0 },
    { 1.0f, 0x41D, 0 },
};

s16 D_80802580_chtntmineshoot[8] = { 0x0013, 0x04D5, 0x0016, 0x36B0, 0x0001, 0x012C, 0x07D0, 0x0000 };
s16 D_80802590_chtntmineshoot[6] = { 0x0013, 0x0416, 0x0001, 0x012C, 0x07D0, 0x0000 };
s16 D_8080259C_chtntmineshoot[6] = { 0x0013, 0x04A2, 0x0001, 0x012C, 0x07D0, 0x0000 };

s16 D_808025A8_chtntmineshoot[18] = {
    0x000C, 0x0050, 0x0023, 0x03C0, 0x002B, 0x01E0, 0x0210, 0x0015,
    0x00B3, 0x00CC, 0x001D, 0x09BB, 0x0018, 0x0000, 0x0009, 0x0C00,
    0x0C00, 0x0000,
};

s16 D_808025CC_chtntmineshoot[8] = { 0x0013, 0x0413, 0x0018, 0x0001, 0x012C, 0x0BB8, 0x0000, 0x0000 };

s16 D_808025DC_chtntmineshoot[14] = {
    0x0002, 0x0306, 0x0207, 0x0016, 0x7D00, 0x0015, 0x0019, 0x0280,
    0x0100, 0x0013, 0x04A9, 0x000A, 0x0100, 0x0000,
};

s16 D_808025F8_chtntmineshoot[38] = {
    0x001D, 0x09CA, 0x0018, 0x0000, 0x000A, 0x0C80, 0x1400, 0x002C,
    0x0000, 0x0000, 0x0000, 0x0000, 0x001E, 0x0000, 0x000A, 0xFF38,
    0x0000, 0xFF38, 0x00C8, 0x0000, 0x00C8, 0x0016, 0x0010, 0x0022,
    0x0100, 0x0280, 0x0200, 0x0500, 0x0015, 0x0019, 0x00E6, 0x001E,
    0x0032, 0x0032, 0x002B, 0x0300, 0x0300, 0x0000,
};

s16 D_80802644_chtntmineshoot[38] = {
    0x001D, 0x09BB, 0x0018, 0x0000, 0x0009, 0x0C00, 0x0C00, 0x002C,
    0x0000, 0x0000, 0x0000, 0x0000, 0x001E, 0x0000, 0x000A, 0xFF38,
    0x0000, 0xFF38, 0x00C8, 0x0000, 0x00C8, 0x0016, 0x0010, 0x0022,
    0x0100, 0x0280, 0x0200, 0x0500, 0x0015, 0x0019, 0x00E6, 0x001E,
    0x0032, 0x0032, 0x002B, 0x0300, 0x0300, 0x0000,
};

ActorData D_80802690_chtntmineshoot = {
    /*0x0*/ 0x16B,
    /*0x2*/ 0x2BE,
    /*0x4*/ 0x8FC,
    /*0x6*/ 1,
    /*0x8*/ D_80802550_chtntmineshoot,
    /*0xC*/ chtntmineshoot_actor2BE_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chtntmineshoot_actor2BE_draw,
    /*0x18*/ 0x7D0,
    /*0x1A*/ 0,
    /*0x1C*/ 1.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x4,
    /*0x26*/ 0x23,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0x24,
    /*0x32*/ 0,
    /*0x34*/ chtntmineshoot_actor2BE_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x404,
    /*0x40*/ chtntmineshoot_actor2BE_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_808026D8_chtntmineshoot = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x2BC,
    /*0x4*/ 0,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chtntmineshoot_actor2BC_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0,
    /*0x28*/ chtntmineshoot_actor2BC_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0x18,
    /*0x32*/ 0,
    /*0x34*/ chtntmineshoot_actor2BC_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x602,
    /*0x40*/ chtntmineshoot_actor2BC_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

Struct_chtntmineshoot_Vec3 D_80802720_chtntmineshoot = { { 100.0f, -25.0f, 3000.0f } };

s16 D_8080272C_chtntmineshoot[36] = {
    0x001D, 0x09DC, 0x0018, 0x0000, 0x0000, 0x0F57, 0x12C7, 0x0001,
    0xFFEC, 0xFFEC, 0xFFCE, 0x0014, 0xFFD8, 0xFFCE, 0x002C, 0xFFEC,
    0x0064, 0xFED4, 0x0014, 0x00C8, 0xFE70, 0x0016, 0x2C00, 0x0022,
    0x0100, 0x01C2, 0x0280, 0x0300, 0x0015, 0x0028, 0x00DC, 0x002B,
    0x0402, 0x0402, 0x0000, 0x0000,
};

ActorData D_80802774_chtntmineshoot = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x2BD,
    /*0x4*/ 0,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chtntmineshoot_actor2BD_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0,
    /*0x28*/ chtntmineshoot_actor2BD_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chtntmineshoot_actor2BD_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x202,
    /*0x40*/ chtntmineshoot_actor2BD_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

Struct_chtntmineshoot_1F90 D_808027BC_chtntmineshoot[2][2] = {
    { { 2, { 0, 0 }, 0x84B, -1000.0f, -500.0f, 50.0f, 50.0f, 0.0f, 0.0f, 500.0f, 500.0f, 45.0f, 45.0f }, { 3, { 0, 0 }, 0x84C, -1000.0f, -500.0f, 20.0f, 50.0f, 100.0f, 200.0f, 300.0f, 500.0f, 90.0f, 180.0f } },
    { { 4, { 0, 0 }, 0x84B, -1000.0f, -500.0f, 50.0f, 50.0f, 0.0f, 0.0f, 750.0f, 750.0f, 180.0f, 180.0f }, { 5, { 0, 0 }, 0x84C, -2000.0f, -1000.0f, 20.0f, 50.0f, 200.0f, 400.0f, 500.0f, 1250.0f, 180.0f, 360.0f } },
};

s16 D_8080287C_chtntmineshoot[36] = {
    272, 21, 0, 51, 44, -30, 60, -30,
    30, 100, 30, 27, -20, 30, 10, -10,
    0, -10, 10, 0, 10, 34, 15, 25,
    35, 46, 43, 76, 128, 21, 102, 179,
    22, 4, 0, 0,
};

s16 D_808028C4_chtntmineshoot[16] = {
    0x0110, 0x001D, 0x09C9, 0x0022, 0x0033, 0x0080, 0x0019, 0x0026,
    0x0015, 0x0000, 0x0033, 0x002B, 0x0042, 0x0080, 0x0000, 0x0000,
};

ActorData D_808028E4_chtntmineshoot = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x2C3,
    /*0x4*/ 0x84C,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chtntmineshoot_actor2C3_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chtntmineshoot_actor2C3_draw,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x40,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chtntmineshoot_actor2C3_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x402,
    /*0x40*/ NULL,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

void chtntmineshoot_playSounds(Actor *arg0) {
    func_800C4AF0(arg0->position, D_80802590_chtntmineshoot);
    func_800C4AF0(arg0->position, D_8080259C_chtntmineshoot);
}

void chtntmineshoot_spawnParticles(Actor *arg0) {
    particleEmitter_spawnFromCommands(arg0->position, NULL, 1.0f, 4, D_808025A8_chtntmineshoot);
}

void chtntmineshoot_playExplosionFeedback(f32 *position, f32 arg1) {
    f32 sp1C[3];

    if (position != NULL) {
        func_800C4AF0(position, D_808025CC_chtntmineshoot);
        if (arg1 != 0.0f) {
            func_800E1610(0, 50.0f, arg1, position);
        }
    } else {
        character_getCoords(character_getActiveIndex(), sp1C);
        func_800C4AF0(sp1C, D_808025CC_chtntmineshoot);
        if (arg1 != 0.0f) {
            func_800E1610(0, 50.0f, arg1, sp1C);
        }
    }
    rumble_play(0, 0.5f, 2.0f, 0.5f);
}

void chtntmineshoot_updateSound(Actor *arg0) {
    _subaddieaudioloop_update(arg0, arg0->position, 1, D_808025DC_chtntmineshoot);
    arg0->unk5C[3] = 0;
}

void chtntmineshoot_spawnFuseParticles(f32 *arg0) {
    f32 position[3];
    s32 index;

    if (arg0 != NULL) {
        ml_vec3f_copy(position, arg0);
    } else {
        index = character_getActiveIndex();
        character_getCoords(index, position);
        ml_translateAngleDist(position, character_getYaw(index), 200.0f);
    }
    particleEmitter_spawnFromCommands(position, NULL, 1.0f, 1, D_808025F8_chtntmineshoot);
    particleEmitter_spawnFromCommands(position, NULL, 1.0f, 1, D_80802644_chtntmineshoot);
}

void chtntmineshoot_actor2BE_init(Actor *arg0) {
    Struct_chtntmineshoot_Minecart *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    chtntmineshoot_resetGlow(arg0);
    chtntmineshoot_setMinecartState(arg0, 0);
    _subaddierouteDll_initSearchResult(arg0, mem->unk18, arg0->position);
}

void chtntmineshoot_actor2BE_update(Actor *arg0) {
    Struct_chtntmineshoot_Minecart *mem;
    s32 flags;

    mem = (Struct_chtntmineshoot_Minecart *) actor_getAdditionalMem(arg0, 0);
    flags = chtntmineshoot_updateAimState(arg0);
    switch (arg0->unk70_10) {
        case 1:
            if (player_canCachedPlayerReadInput()) {
                chtntmineshoot_setState(arg0, 2);
            }
            arg0->unk54 = func_8010CD28(arg0);
            func_80102BF8(arg0, 0.1f, 4.0f, 360.0f);
            break;
        case 2:
            if (flags & 4) {
                arg0->actorDataf[3] = 0.0f;
            }
            if (mem->unk14 == 4) {
                if (flags & 4) {
                    arg0->unk54 = ml_normalizeAngle_f(arg0->rotation[1] + rand_fBounded(140.0f, 220.0f));
                    chtntmineshoot_setState(arg0, 3);
                } else {
                    chtntmineshoot_setState(arg0, 1);
                }
            }
            break;
        case 3:
            func_80102BF8(arg0, 0.75f, 4.0f, 360.0f);
            if (arg0->unk54 == arg0->rotation[1]) {
                chtntmineshoot_setState(arg0, 1);
            }
            break;
        case 4:
            chtntmineshoot_playSounds(arg0);
            func_80108B04(arg0, 4);
            break;
        case 5:
            chtntmineshoot_spawnParticles(arg0);
            func_80108B04(arg0, 5);
            break;
    }
    activePlayer_pushOutOfCylinder(arg0->position, actor_getModelHeight(arg0), 0.0f, actor_getModelRadius(arg0));
}

void chtntmineshoot_setMinecartState(Actor *arg0, s32 arg1) {
    Struct_chtntmineshoot_Minecart *sp1C;
    Struct_chtntmineshoot_Minecart *temp_v0;

    temp_v0 = actor_getAdditionalMem(arg0, 0);
    sp1C = temp_v0;
    if (temp_v0->unk0 != 2) {
        if (arg1 != 0) {
            if ((arg1 == 1) || (arg1 == 2)) {
                _subaddieDll_entrypoint_4(arg0, 1);
            }
        } else {
            _subaddieDll_entrypoint_4(arg0, 0);
        }
        sp1C->unk0 = arg1;
    }
}

s32 chtntmineshoot_setState(Actor *actor, s32 arg1) {
    switch (arg1) {
        case 2:
            func_80102424(actor, arg1);
            chtntmineshoot_updateMinecart(actor, 1);
            break;
        case 4:
            func_80102424(actor, 4);
            chtntmineshoot_updateMinecart(actor, 2);
            actor_disableCollision(actor);
            chtntmineshoot_setMinecartState(actor, 2);
            break;
        case 5:
            func_80102424(actor, 5);
            chtntmineshoot_updateMinecart(actor, 2);
            actor_disableCollision(actor);
            chtntmineshoot_setMinecartState(actor, 2);
            rumble_play(0, 0.5f, 2.0f, 0.75f);
        default:
            func_80102424(actor, arg1);
            break;
    }
    return 1;
}

s32 chtntmineshoot_actor2BE_eventHandler(Actor *actor, s32 event, s32 arg2) {
    switch (event) {
        case 0x95:
            _subaddierouteDll_cacheRouteNodes(actor);
            break;
        case 0xA:
            chtntmineshoot_setGlowState(actor, 1);
            break;
        case 5:
            chtntmineshoot_setState(actor, 5);
            break;
        case 0x40:
            event_sendToActorsOfType(0x2BC, 5, 0);
            chtntmineshoot_setState(actor, 5);
            chtntmineshoot_playExplosionFeedback(actor->position, 0.95f);
            break;
        case 0x3F:
            event_sendToActorsOfType(0x2BC, 0x4F, 0);
            chtntmineshoot_setState(actor, 4);
            chtntmineshoot_setGlowState(actor, 2);
            break;
        case 0x3D:
            if (actor->unk7C_12) {
                chtntmineshoot_spawnDebris(&actor, arg2);
            }
            actor_mark_delete(actor);
        default:
            return 0;
    }
    return 1;
}

void chtntmineshoot_actor2BE_draw(Actor *arg0, GraphicsBuffers *arg1) {
    Struct_chtntmineshoot_Minecart *sp44;
    void *sp40;
    f32 sp34[3];

    sp44 = actor_getAdditionalMem(arg0, 0);
    modelRender_setAppendageVisibility(3, sp44->unk1 != 2);
    if (sp44->unk4) {
        modelRender_setEnvColorAndAlpha(arg0->unk98, arg0->unk99, arg0->unk9A, arg0->alpha);
    }
    func_80101870(arg0, arg1);
    if (arg0->unk7C_12) {
        chtntmineshoot_updateGlow(arg0);
        if (sp44->unk1 == 1) {
            arg0->unk50 += 1.0f;
            if (arg0->unk50 >= 16.0f) {
                arg0->unk50 = 0.0f;
            }
            refPoints_getPosition(refPoints_getBuffer(), 4, arg0->actorDataf);
            sp40 = asset_load(0x9C6);
            ml_vec3f_assign_value(sp34, 0.5f, 0.5f, 0.5f);
            draw_setRenderMode(1);
            draw_setDistanceCheck(1);
            draw_drawScaledImageAtPosition(arg1, sp40, (s32)arg0->unk50, 0, arg0->actorDataf, sp34);
        }
    }
}

int chtntmineshoot_updateMinecart(Actor *arg0, s32 arg1) {
    Struct_chtntmineshoot_Minecart *mem;
    f32 sp48;
    f32 sp44;
    f32 sp40;
    f32 sp34[3];

    mem = (Struct_chtntmineshoot_Minecart *) actor_getAdditionalMem(arg0, 0);
    switch (arg1) {
        case 1:
            character_getCoords(character_getActiveIndex(), sp34);
            sp40 = ml_min_f(ml_vec3f_distance(sp34, arg0->position), 2000.0f) * 0.0005f;
            arg0->actorDataf[3] = arg0->scale * (1.0f - sp40) * 500.0f;
            sp48 = sp40 * (1.0f - 0.33f) + 0.33f;
            sp44 = (sp40 * 200.0f + 200.0f) * arg0->scale;
            ml_vec3f_assign_value(&arg0->actorDataf[4], 0.0f, sp44, 0.0f);
            arg0->actorDataf[7] = (-sp44 - sp44) / sp48;
            sp48 += sp40 * 0.5f;
            actor_setAnimDuration(arg0, sp48);
            func_800C4AF0(arg0->position, D_80802580_chtntmineshoot);
            chtntmineshoot_setMinecartState(arg0, 1);
            break;
        case 2:
            if (arg0->actorDataf[5] > 0.0f) {
                arg0->actorDataf[5] = 0.0f;
            }
            break;
        case 3:
            ml_vec3f_clear(&arg0->actorDataf[4]);
            arg0->actorDataf[7] = 0.0f;
            break;
        case 4:
            ml_vec3f_clear(&arg0->actorDataf[4]);
            arg0->actorDataf[7] = 0.0f;
            arg0->actorDataf[3] = 0.0f;
            chtntmineshoot_setMinecartState(arg0, 0);
            break;
    }
    mem->unk14 = arg1;
}

s32 chtntmineshoot_updateAim(Actor *arg0) {
    s32 flags;
    Struct_chtntmineshoot_Minecart *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    arg0->unk54 = ml_normalizeAngle_f(func_8010CD28(arg0) + 180.0f);
    _subaddierouteDll_findOpenRouteDirection(arg0, mem->unk18, arg0->rotation[1], arg0->unk54, 200.0f, 0x4000);
    func_80102BF8(arg0, 0.1f, 4.0f, 100.0f);
    flags = actor_updateMovement(arg0, 0x325);
    flags |= actor_updateMovement(arg0, 0x4004);
    return flags;
}

s32 chtntmineshoot_updateAimState(Actor *actor) {
    Struct_chtntmineshoot_Minecart *mem = actor_getAdditionalMem(actor, 0);
    s32 r = 0;

    switch (mem->unk14) {
        case 1:
            r = chtntmineshoot_updateAim(actor);
            if (r & 8) {
                chtntmineshoot_updateMinecart(actor, 3);
            }
            break;
        case 2:
            actor->actorDataf[3] *= 0.5f;
            r = chtntmineshoot_updateAim(actor);
            if (r & 8) {
                chtntmineshoot_updateMinecart(actor, 4);
            }
            break;
        case 3:
            actor->actorDataf[3] *= 0.5f;
            r = chtntmineshoot_updateAim(actor);
            if (actor_isAnimStopped(actor)) {
                chtntmineshoot_updateMinecart(actor, 4);
            }
            break;
        case 4:
            break;
    }
    return r;
}

void chtntmineshoot_resetGlow(Actor *arg0) {
    Struct_chtntmineshoot_Minecart *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    mem->unk1 = 0;
    mem->unk4 = 0;
}

void chtntmineshoot_setGlowState(Actor *arg0, s32 arg1) {
    Struct_chtntmineshoot_Minecart *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    mem->unk1 = arg1;
    switch (arg1) {
        case 0:
            mem->unk4 = 0;
            break;
        case 1:
            if (rand_i() & 1) {
                mem->unk4 = 1;
            } else {
                mem->unk4 = 2;
            }
            mem->unk8 = rand_f();
            break;
        case 2:
            mem->unk4 = 3;
            break;
    }
}

void chtntmineshoot_updateGlow(Actor *actor) {
    Struct_chtntmineshoot_Minecart *mem;
    f32 delta;
    f32 glow;

    mem = actor_getAdditionalMem(actor, 0);
    delta = time_getDelta();
    switch (mem->unk4) {
    case 2:
        mem->unk8 -= delta * 4.0f;
        if (mem->unk8 < 0.0f) {
            mem->unk8 = 0.0f;
            mem->unk4 = 1;
        }
        break;
    case 1:
        mem->unk8 += delta * 4.0f;
        if (mem->unk8 > 1.0f) {
            mem->unk8 = 1.0f;
            mem->unk4 = 2;
        }
        break;
    case 3:
        mem->unk8 += delta * 4.0f;
        if (mem->unk8 > 1.0f) {
            mem->unk8 = 1.0f;
            mem->unk4 = 0;
        }
        break;
    }
    glow = mem->unk8 * 224.0f;
    actor->unk98 = 0xFF - (s32) (glow * 0.5f);
    actor->unk9A = actor->unk99 = (s32) glow + 0x1F;
    actor->alpha = 0xFF;
}

ActorData *chtntmineshoot_actor2BE_getActorData(void) {
    return &D_80802690_chtntmineshoot;
}

void chtntmineshoot_actor2BC_init(Actor *arg0) {
    Struct_chtntmineshoot_Game *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    mem->unkC = sfxsource_new();
    sfxSource_setunk43_7ByIndex(mem->unkC, 3);
    sfxsource_setDistanceFalloff(mem->unkC, 0);
    _susubgame_disableMeter(0);
}

void chtntmineshoot_setGameState(Actor *arg0, s32 arg1) {
    Struct_chtntmineshoot_Game *mem;
    s32 index;
    s32 pad[2];
    s32 textId;

    mem = actor_getAdditionalMem(arg0, 0);
    if (arg1 != arg0->unk70_10) {
        switch (arg1) {
            case 2:
                mem->unk4 = 0;
                hud_setItemValue(0x102, mem->unk0, 0);
                break;
            case 3:
                _gcfrontend_markEntryComplete(0x63);
                func_800CE8D8(0, arg0->unk74_7, arg0->unk74_7);
                func_800CE88C(0, 1);
                event_sendToActorsOfType(0x2BE, 0xA, 0);
                break;
            case 4:
                comusic_setFadeDuration(1.0f);
                mem->unk4 = 1;
                _susubgame_disableMeter(0);
                chtntmineshoot_startDialogue(arg0, 0xFA2);
                break;
            case 5:
                mem->unk4 = 2;
                mem->unk10 = 0;
                _susubgame_disableMeter(0);
                break;
            case 7:
                _susubgame_disableMeter(0);
                hud_hideItem(0xCC);
                hud_hideItem(0x102);
                break;
            case 8:
                index = character_getActiveIndex();
                character_setDroneCallback(index, NULL, NULL);
                character_checkInterrupt(index, 0x8F);
                character_checkInterrupt(index, 0x62);
                character_checkInterruptWithValue(index, 0x61, 0);
                chtntmineshoot_startDialogue(arg0, func_800D211C(0x95) ? 0xFB3 : 0xCEC);
                character_setControlsLocked(character_getActiveIndex(), 1);
                break;
            case 9:
                mem->unk4 = 0;
                mem->unk8 = 0.0f;
                hud_setItemValue(0xCC, (s32)mem->unk8, 0);
                hud_setItemValue(0x102, mem->unk0, 0);
                event_sendToActorsOfType(0x2BE, 0xA, 0);
                break;
            case 11:
                switch (func_800D2054(1, 0x95, (s32)mem->unk8)) {
                    case -1:
                        textId = 0xFB6;
                        break;
                    case 0:
                        textId = 0xFB5;
                        break;
                    case 1:
                        textId = 0xFB4;
                        break;
                }
                chtntmineshoot_startDialogue(arg0, textId);
                break;
            case 10:
                mem->unk10 = 0;
                break;
            case 12:
                chtntmineshoot_startDialogue(arg0, 0xCEB);
                break;
        }
        func_80101FDC(arg0, arg1);
    }
}

void chtntmineshoot_updatePitch(Actor *arg0) {
    f32 value;

    value = meter_getValue(0);
    if (value > 10.0f) {
        value = ml_map_f(value, arg0->unk74_7, 0, 1.0f, 1.4f);
    } else {
        value = ml_map_f(value, 10.0f, 0, 1.4f, 1.55f);
    }
    comusic_setFadeDuration(value);
}

void chtntmineshoot_actor2BC_update(Actor *actor) {
    Struct_chtntmineshoot_Game *mem;

    mem = actor_getAdditionalMem(actor, 0);
    switch (actor->unk70_10) {
    case 2:
        func_800D24E8(0x102, mem->unk0, 0);
        break;
    case 3:
        func_800D24E8(0x102, mem->unk0, 0);
        chtntmineshoot_updatePitch(actor);
        if (meter_isEmpty(0)) {
            chtntmineshoot_setGameState(actor, 5);
        }
        break;
    case 5:
        chtntmineshoot_updateFuse(actor);
        break;
    case 9:
        mem->unk8 = ml_min_f(time_getDelta() + mem->unk8, 999.0f);
        hud_setItemValue(0x102, mem->unk0, 0);
        hud_setItemValue(0xCC, (s32) mem->unk8, 0);
        break;
    case 11:
        hud_setItemValue(0xCC, (s32) mem->unk8, 0);
        break;
    case 10:
        chtntmineshoot_updateLongFuse(actor);
        break;
    }
}

void chtntmineshoot_updateFuse(Actor *arg0) {
    Struct_chtntmineshoot_Game *temp_s0;
    f32 sp28[3];

    temp_s0 = actor_getAdditionalMem(arg0, 0);
    character_getCoords(character_getActiveIndex(), sp28);
    switch (temp_s0->unk10) {
    case 0:
        sfxsource_setPosition(temp_s0->unkC, arg0->position);
        sfxsource_setSfxId(temp_s0->unkC, 0x414);
        sfxsource_setVolume(temp_s0->unkC, 0x7FFF);
        sfxsource_play(temp_s0->unkC);
        arg0->unk58 = 1.0f;
        temp_s0->unk10 = 1;
        break;
    case 1:
        if (timer_reachedZero(&arg0->unk58)) {
            sfxsource_stop(temp_s0->unkC);
            event_sendToActorsOfType(0x2BE, 5, 0);
            chtntmineshoot_startDialogue(arg0, 0xFA3);
            temp_s0->unk10 = 2;
        }
        break;
    case 2:
        chtntmineshoot_playExplosionFeedback(NULL, 0.95f);
        chtntmineshoot_spawnFuseParticles(0);
        arg0->unk58 = rand_fBounded(0.67f, 1.0f);
        temp_s0->unk10 = 3;
        break;
    case 3:
        if (timer_reachedZero(&arg0->unk58)) {
            temp_s0->unk10 = 2;
        }
        break;
    }
}

void chtntmineshoot_updateLongFuse(Actor *arg0) {
    Struct_chtntmineshoot_Game *temp_s0;
    f32 sp28[3];

    temp_s0 = actor_getAdditionalMem(arg0, 0);
    character_getCoords(character_getActiveIndex(), sp28);
    switch (temp_s0->unk10) {
    case 0:
        sfxsource_setPosition(temp_s0->unkC, arg0->position);
        sfxsource_setSfxId(temp_s0->unkC, 0x414);
        sfxsource_setVolume(temp_s0->unkC, 0x7FFF);
        sfxsource_play(temp_s0->unkC);
        arg0->unk58 = 1.0f;
        temp_s0->unk10 = 1;
        temp_s0->unk14 = 5.0f;
        break;
    case 1:
        if (timer_reachedZero(&arg0->unk58)) {
            sfxsource_stop(temp_s0->unkC);
            event_sendToActorsOfType(0x2BE, 5, 0);
            temp_s0->unk10 = 2;
        }
        break;
    case 2:
        chtntmineshoot_playExplosionFeedback(NULL, 0.95f);
        chtntmineshoot_spawnFuseParticles(0);
        arg0->unk58 = rand_fBounded(0.67f, 1.0f);
        temp_s0->unk10 = 3;
        break;
    case 3:
        if (timer_reachedZero(&temp_s0->unk14)) {
            chtntmineshoot_playExplosionFeedback(NULL, 0.95f);
            chtntmineshoot_updateSound(arg0);
            temp_s0->unk10 = 4;
            arg0->unk58 = 1.0f;
        } else if (timer_reachedZero(&arg0->unk58)) {
            temp_s0->unk10 = 2;
        }
        break;
    case 4:
        if (timer_reachedZero(&arg0->unk58)) {
            chtntmineshoot_setGameState(arg0, 0xC);
        }
        break;
    }
}

void chtntmineshoot_actor2BC_free(Actor *arg0) {
    Struct_chtntmineshoot_Game *sp1C;
    u8 temp_a0;

    sp1C = actor_getAdditionalMem(arg0, 0);
    _susubgame_disableMeter(0);
    hud_hideItem(0x102);
    temp_a0 = sp1C->unkC;
    if (temp_a0 != 0) {
        sfxsource_freeSfxsourceByIndex(temp_a0);
        sp1C->unkC = 0U;
    }
}

s32 chtntmineshoot_spawnTargets(Actor **arg0) {
    Actor *actor;
    ActorMarker *marker;
    Prop *props[20];
    s32 count;
    s32 i;

    actor = *arg0;
    marker = actor->marker;
    if (!collectable_isSpawned(0xF, 1) || game_isReplayMinigame()) {
        count = _gccubesearch_findPropsByActorId(0x2BA, props, 20);
    } else {
        count = 0;
    }
    for (i = 0; i < count; i++) {
        actor_spawnWithYaw_s16(0x2BE, (s16 *)props[i], props[i]->FlagOrRotation);
    }
    *arg0 = actorList_getFromMarker(marker);
    return count;
}

s32 chtntmineshoot_actor2BC_eventHandler(Actor *arg0, s32 arg1, Struct_chtntmineshoot_Dialog arg2) {
    Struct_chtntmineshoot_Game *mem;
    s32 count;
    s32 count2;
    s32 pad;
    s32 state;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg1) {
        case 0x49:
            if (game_isReplayMinigame()) {
                count = chtntmineshoot_spawnTargets(&arg0);
                ((Struct_chtntmineshoot_Game *)actor_getAdditionalMem(arg0, 0))->unk0 = count;
                chtntmineshoot_setGameState(arg0, 8);
                return 1;
            }
            if (!collectable_isSpawned(0xF, 1)) {
                count2 = chtntmineshoot_spawnTargets(&arg0);
                ((Struct_chtntmineshoot_Game *)actor_getAdditionalMem(arg0, 0))->unk0 = count2;
                chtntmineshoot_setGameState(arg0, 2);
                return 1;
            }
            mem->unk0 = 0;
            break;
        case 5:
            chtntmineshoot_setGameState(arg0, game_isReplayMinigame() ? 0xA : 5);
            character_setControlsLocked(character_getActiveIndex(), 1);
            return 1;
        case 0x4F:
            if (--mem->unk0) {
                if (!game_isReplayMinigame() && arg0->unk70_10 == 2) {
                    chtntmineshoot_setGameState(arg0, 3);
                }
                if (arg0->unk70_10 == 3) {
                    soundEffect_play(0xE);
                }
                break;
            }
            state = game_isReplayMinigame() ? 0xB : 4;
            soundEffect_play(0x10);
            chtntmineshoot_setGameState(arg0, state);
            break;
        case 0x30:
            return chtntmineshoot_hasHighScore(arg0, arg2.unk0, arg2.unk2);
        case 0x2E:
            chtntmineshoot_updateDialogue(arg0, arg2.unk0, arg2.unk2);
            return 1;
        case 0x9F:
            chtntmineshoot_setGameState(arg0, 7);
            return 1;
        case 0x96:
            if (!game_isReplayMinigame()) {
                return 0;
            }
            chtntmineshoot_setGameState(arg0, 0xC);
            return 1;
        default:
            return 0;
    }
    return 1;
}

s32 chtntmineshoot_startDialogue(Actor *arg0, s32 arg1) {
    u32 flags;

    flags = 7;
    switch (arg1) {
        case 0xFA2:
        case 0xFA3:
        default:
            character_setControlsLocked(character_getActiveIndex(), 1);
            break;
        case 0xCEC:
        case 0xFB3:
            flags = 0x23;
            break;
        case 0xCEB:
            flags = 0x144;
            break;
        case 0xFA4:
            break;
    }
    _subaddiedialog_show(arg0->marker, arg1, flags, NULL, 0x3F);
    return TRUE;
}

s32 chtntmineshoot_hasHighScore(Actor *arg0, s32 arg1, s32 arg2) {
    if (arg1 == 0xFB3) {
        return func_800D211C(0x95);
    }
    return 0;
}

void chtntmineshoot_updateDialogue(Actor *arg0, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 0xFA3:
            chtntmineshoot_playExplosionFeedback(NULL, 0.95f);
            chtntmineshoot_updateSound(arg0);
            game_setMapTransitionWithStyle(1, 5);
            _gcgoto_warpToMap(0x163, 3);
            break;
        case 0xFA2:
            _glcutDll_startCutscene(0x163, 0x18);
            break;
        case 0xFB3:
            chtntmineshoot_startDialogue(arg0, 0xCEC);
            break;
        case 0xCEC:
            character_setControlsLocked(character_getActiveIndex(), 0);
            chtntmineshoot_setGameState(arg0, 9);
            break;
        case 0xFB4:
        case 0xFB5:
        case 0xFB6:
            chtntmineshoot_setGameState(arg0, 0xC);
            break;
        case 0xCEB:
            character_setControlsLocked(character_getActiveIndex(), 0);
            if (arg2 > 0) {
                _gcfrontend_resetAction();
            } else {
                _gcfrontend_resetCurrentAction();
            }
            break;
    }
}

ActorData *chtntmineshoot_actor2BC_getActorData(void) {
    return &D_808026D8_chtntmineshoot;
}

void chtntmineshoot_spawnImpact(void) {
    Struct_chtntmineshoot_Vec3 position = D_80802720_chtntmineshoot;

    particleEmitter_spawnFromCommands(position.unk0, NULL, 1.0f, 2, D_8080272C_chtntmineshoot);
    func_800E1610(0, 20.0f, 0.9f, position.unk0);
}

void chtntmineshoot_actor2BD_init(Actor *arg0) {
}

void chtntmineshoot_actor2BD_free(Actor *arg0) {
}

void chtntmineshoot_startTransition(Actor *actor) {
    if (!actor->unk74_18) {
        actor->unk74_18 = 1;
        if (actor->unk70_10 != 3) {
            switch (map_getReturnMap()) {
                case 3:
                    gctransitionDll_startMapTransitionStyle(6);
                    chtntmineshoot_spawnImpact();
                    chtntmineshoot_playExplosionFeedback(NULL, 0.25f);
                    func_80101FDC(actor, 4);
                    _capod_entrypoint_13(actor->marker, NULL, 7, 0x2000);
                    break;
                case 2:
                    func_80101FDC(actor, 4);
                    _capod_entrypoint_13(actor->marker, NULL, 2, 0x2000);
                    break;
                case 1:
                    if (ability_getValue(0x15) && (character_getTransform(0) == 1) && !flag_getAndSetValue(FLAG2_6B9_UNK, 1)) {
                        func_80101FDC(actor, 2);
                        _capod_entrypoint_13(actor->marker, NULL, 5, 0x2020);
                        character_setDroneCallback(character_getActiveIndex(), _bsfirstp_enterFirstPersonForPlayer, NULL);
                    }
                    break;
            }
        }
    }
}

void chtntmineshoot_actor2BD_update(Actor *actor) {
    chtntmineshoot_startTransition(actor);
    switch (actor->unk70_10) {
        case 2:
            break;
        case 3:
            if (timer_reachedZero(&actor->unk58)) {
                collectable_spawnItem(0xF, 1, NULL, 1, NULL);
                func_80101FDC(actor, 1);
            }
            break;
        case 4:
            break;
    }
}

s32 chtntmineshoot_actor2BD_eventHandler(Actor *arg0, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 0xB:
            if (arg0->unk70_10 == 4) {
                character_setControlsLocked(character_getActiveIndex(), 0);
                character_checkInterrupt(character_getActiveIndex(), 0x73);
                func_80101FDC(arg0, 1);
                if (!collectable_isSpawned(0xF, 1)) {
                    if (map_getReturnMap() == 2) {
                        chtntmineshoot_startDialogue(arg0, 0xFAB);
                        return 3;
                    }
                    chtntmineshoot_startDialogue(arg0, 0xFA4);
                }
            }
            return 3;
        case 0x49:
            if (_glcutDll_isCutsceneActive(0x18)) {
                _capod_entrypoint_13(arg0->marker, NULL, 0, 0x900);
                func_80101FDC(arg0, 3);
                arg0->unk58 = 0.15f;
                return 1;
            }
            break;
        case 0x2E:
            character_setControlsLocked(character_getActiveIndex(), 0);
            return 1;
        case 0x77:
            if (arg0->unk70_10 == 2) {
                character_checkInterrupt(arg2, 0x73);
                func_80101FDC(arg0, 1);
                _capod_entrypoint_14();
                character_checkInterrupt(character_getActiveIndex(), 0x99);
                return 1;
            }
            break;
    }
    return 0;
}

ActorData *chtntmineshoot_actor2BD_getActorData(void) {
    return &D_80802774_chtntmineshoot;
}

void chtntmineshoot_spawnDebris(Actor **arg0, s32 arg1) {
    s32 pad0;
    s32 pad1;
    s32 pad2;
    f32 sp80[3];
    Actor *temp_v0;
    s32 temp_v1;
    s32 unused;
    f32 var_f20;
    Struct_chtntmineshoot_1F90 *var_s0;
    Struct_chtntmineshoot_1F90 *next;
    s32 var_s2;

    var_s0 = D_808027BC_chtntmineshoot[0];
    if (unused) {}
    temp_v1 = (arg1 == 4) ? 0 : 1;
    if (unused) {}
    var_s0 += temp_v1 * 2;
    var_f20 = (*arg0)->rotation[1];
    next = var_s0 + 1;
    for (var_s2 = 0; var_s2 < 5; var_s2++) {
        temp_v0 = actor_spawnChild(0x2C3, arg0);
        temp_v1 = (s32)&(*arg0)->unk98;
        *(s32 *)&temp_v0->unk98 = *(s32 *)temp_v1;
        func_80101FDC(temp_v0, var_s0->unk0);
        func_80103140(temp_v0, var_s0->unk6, temp_v0->marker->unk16);
        temp_v0->actorDataf[7] = var_s0->unk8;
        temp_v0->unk54 = var_s0->unkC;
        temp_v0->rotation[1] = rand_fBounded(-30.0f, 30.0f) + var_f20;
        var_f20 += 72.0f;
        ml_vec3f_getVecFromYaw(sp80, temp_v0->rotation[1], var_s0->unk10);
        sp80[1] = var_s0->unk14;
        ml_vec3f_add(temp_v0->position, sp80);
        sp80[1] = 0.0f;
        ml_vec3f_getVectorOfMagnitude(&temp_v0->actorDataf[4], sp80, rand_fBounded(var_s0->unk18, var_s0->unk1C));
        temp_v0->actorDataf[5] = rand_fBounded(var_s0->unk20, var_s0->unk24);
        temp_v0->unk50 = rand_fBounded(var_s0->unk28, var_s0->unk2C);
        var_s0 = next;
    }
}

void chtntmineshoot_actor2C3_init(Actor *arg0) {
}

void chtntmineshoot_actor2C3_draw(Actor *arg0, GraphicsBuffers *arg1) {
    modelRender_setEnvColorAndAlpha(arg0->unk98, arg0->unk99, arg0->unk9A, arg0->alpha);
    func_80101870(arg0, arg1);
    chtntmineshoot_spawnDebrisParticles(arg0);
}

void chtntmineshoot_actor2C3_update(Actor *arg0) {
    chtntmineshoot_updateDebrisRotation(arg0, chtntmineshoot_updateDebris(arg0));
}

s32 chtntmineshoot_updateDebris(Actor *arg0) {
    s32 hit;
    f32 next[3];
    f32 delta;
    f32 step[3];
    f32 normal[3];

    delta = time_getDelta();
    arg0->actorDataf[5] += arg0->actorDataf[7] * delta;
    if (arg0->actorDataf[5] < arg0->unk54) {
        arg0->actorDataf[5] = arg0->unk54;
    }
    ml_getScaledVec3f(step, &arg0->actorDataf[4], delta);
    ml_vec3f_sum(next, arg0->position, step);
    hit = collision_moveAlongSegment(arg0->position, next, normal, 0x24200A1, 15.0f);
    if (hit) {
        ml_reflectVectorAcrossPlane(&arg0->actorDataf[4], &arg0->actorDataf[4], normal);
    }
    ml_vec3f_copy(arg0->position, next);
    return hit ? TRUE : FALSE;
}

void chtntmineshoot_updateDebrisRotation(Actor *arg0, s32 arg1) {
    f32 yaw;

    if (arg1) {
        if (ml_getYawFromVector(&arg0->actorDataf[4], &yaw)) {
            arg0->rotation[1] = yaw;
        }
        ml_vec3f_apply_scale(&arg0->actorDataf[4], 0.8f);
        _subaddiefade_startFadeOut(arg0);
    }
    arg0->rotation[0] += arg0->unk50 * time_getDelta();
}

void chtntmineshoot_spawnDebrisParticles(Actor *actor) {
    f32 pos[3];

    switch (actor->unk70_10) {
        case 5: {
            s32 emitter;

            if (!(rand_i() & 3) && _subaddieskeleton_tryGetReferencePosition(actor->marker, 4, pos)) {
                emitter = func_800BABB8(0, pos, NULL, 1.0f, D_8080287C_chtntmineshoot);
                particleEmitter_setAsset(emitter, (func_8001211C() & 1) ? 0x9E3 : 0x9E2);
                particleEmitter_emitN(emitter, 1);
            }
            break;
        }
        case 3: {
            s32 emitter;

            if ((u32)(rand_i() & 0xF) < 3 && _subaddieskeleton_tryGetReferencePosition(actor->marker, 4, pos)) {
                emitter = func_800BABB8(0, pos, NULL, 1.0f, D_808028C4_chtntmineshoot);
                particleEmitter_setAlpha(emitter, actor->alpha);
                particleEmitter_emitN(emitter, 1);
            }
            break;
        }
    }
}

ActorData *chtntmineshoot_actor2C3_getActorData(void) {
    return &D_808028E4_chtntmineshoot;
}
