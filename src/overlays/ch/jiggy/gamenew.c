#include "common.h"
#include "gameflags.h"

typedef struct {
    s8 unk0;
    s8 unk1;
    u8 unk2;
    u8 unk3;
    u16 unk4;
    u8 pad6[0x2];
    f32 unk8;
    f32 unkC[3];
} Struct_chjiggygamenew_entry;

typedef struct {
    Struct_chjiggygamenew_entry entries[20];
    u8 unk1E0[20];
    s8 unk1F4[20];
    s8 unk208[20];
    char lines[3][0x1E];
} Struct_chjiggygamenew_mem;

typedef struct {
    f32 unk0[3];
    f32 unkC[3];
    f32 unk18[2];
    f32 unk20[2];
    s32 unk28;
    s32 unk2C;
    f32 unk30;
    f32 unk34;
    s32 unk38;
    f32 unk3C;
    f32 unk40;
} Struct_chjiggygamenew_2E80_mem;

typedef struct {
    u8 unk0[20];
} Struct_chjiggygamenew_377C_mem;

typedef struct {
    u8 unk0;
    u8 unk1;
} Struct_chjiggygamenew_3DE4;

typedef struct {
    f32 scale;
    s32 unk4;
    s32 unk8;
} Struct_chjiggygamenew_view;

void _fxkern_drawTextCentered(Gfx **, u32, char *);
void _fxkern_resetTextScale(void);
void _fxkern_setTextScale(f32);
s32 _settings_isWideScreenEnabled(void);
s32 _subaddieaudioquick_playAtAnimTime(Actor *, f32 *, u32 *, f32);
s32 _subaddiedialog_show(ActorMarker *, u32, u32, f32 *, u32);
void _subaddiefade_setAlpha(Actor *, s32);
f32 _sujiggy_getChallengeTimeLimit(s32);
u8 _sujiggy_getPrefilledPieceCount(s32);
u8 _sujiggy_getRotatedPieceCount(s32);
void _sujiggy_setChallengeReady(void);
void _sujiggy_updateChallenge(void);
void _sujiggy_playChallengeDemo(s32);
s32 _sujiggy_getSavedChallenge(void);
s32 _sujiggy_isChallengeLimitReached(void);
s32 _sujiggy_getChallengeProgress(void);
s32 _sujiggy_isMasterChallengeReady(void);
s32 _sujiggy_getBestTime(void);
s32 _sujiggy_updateBestScore(s32);
Actor *actorList_getFromMarker(ActorMarker *);
void *actor_getAdditionalMem(Actor *, u32);
s32 actor_isAnimStopped(Actor *);
s32 asset_load(s32);
s32 comusic_isTrackQueued(s32);
f32 controller_scaleStickAxis(s32, s32, s32);
s32 flag_getValue(GameFlag);
void flag_setValueTrue(GameFlag);
f32 func_80013970(f32);
u16 *func_80014F00(void);
OSContPad *controller_getFirstPad(void);
u8 game_getMode(void);
s32 func_800C0638(void);
void func_800C082C(s32);
void gcsfx_playAtPitchFiltered(s32, f32);
void timedFunc_fadeMusicTrack(f32, s32, s32, s32);
void func_800CE88C(s32, s32);
void func_800CE8D8(s32, f32, s32);
void meter_setValue(s32, f32, s32);
s32 meter_isActive(s32);
f32 time_getUnclampedDelta(void);
void *modelRender_drawModelToBuffer(Gfx **, f32 *, f32 *, f32, f32 *, s32);
void func_800DF830(s32);
void boneList_reset(s32);
void boneList_setBlend(s32, f32);
void boneList_addRotation(s32, u8, f32, f32, f32, f32);
void boneList_addScale(s32, u8, f32, f32, f32, f32);
void boneList_addTranslation(s32, u8, f32, f32, f32, f32);
void coords_setPosition(f32 *);
void coords_setRotation(f32 *);
void coords_setClipPlanes(f32, f32);
int coords_isOnScreen(f32 *, f32 *);
char *string_skipAlternateFontPrefix(char *);
void gfx_clearDepthBuffer(Gfx **);
void gfx_setColorImage(Gfx **);
void gfx_drawDepthRect(Gfx **, s32, s32, s32, s32);
void *picturebox_getSegment(void *);
void actorMarker_updateCounter(void);
void setStruct6DsOpacity_setColorTransition(s32, s32 *, s32 *, f32);
f32 ml_mapEaseInOut_f(f32, f32, f32, f32, f32);
void comusic_restartTrack(s32, s32);
void func_800FC6B0(s32);
void comusic_stopTrack(s32);
void comusic_stopTrackWhenSilent(s32);
void comusic_fadeTrack(s32, s32, s32);
void comusic_setTrackTempo(s32, s32);
void func_80101870(Actor *, Gfx **);
void func_80102424(Actor *, s32);
s32 actor_getBoneOverrides(ActorMarker *, u32);
void actor_setScale(Actor *, f32);
s32 actor_findGlidEntryData(Actor *, s32);
Actor *actor_spawnWithYaw_f32(s32, f32 *, s32);
Actor *func_80108528(s32, f32 *, s32, Actor **);
void graphics_setTextAlpha(s32);
void graphics_setTextPattern(s32);
f32 mlAbsF(f32);
f32 ml_mapNormal_f(f32, f32, f32);
f32 ml_map_f(f32, f32, f32, f32, f32);
void ml_getdiff_vec3f(f32 *, f32 *, f32 *);
void ml_vec3f_add(f32 *, f32 *);
void ml_vec3f_apply_scale(f32 *, f32);
void ml_vec3f_assign_value(f32 *, f32, f32, f32);
void ml_vec3f_copy(f32 *, f32 *);
void ml_vec3f_interpolate(f32 *, f32 *, f32 *, f32);
void ml_vec3f_sum(f32 *, f32 *, f32 *);
f32 rand2_f(void);
s32 rand2_iBounded(s32, s32);
s32 rom_read_word(s32, s32 *);
void sfxsource_playHighPriority(s32);
void soundEffect_play(s32);
f32 time_getDelta(void);
void timedFunc_set_1(f32, void (*)(s32), s32);
void timedFunc_set_2(f32, void (*)(s32, s32), s32, s32);
s32 timer_reachedValueInc(f32 *, f32);
s32 timer_reachedZero_dupe(f32 *);

void chjiggygamenew_setPieceType(Struct_chjiggygamenew_mem *mem, s32 arg1, s32 arg2);
void chjiggygamenew_getPosition(ActorMarker *marker, f32 *arg1);
void chjiggygamenew_setActorStateSeven(ActorMarker *marker);
void chjiggygamenew_setActorState(ActorMarker *marker);
void func_80800B88_chjiggygamenew(Actor *actor);
void chjiggygamenew_getScreenPosition(ActorMarker *marker, f32 *arg1);
s32 chjiggygamenew_isActive(ActorMarker *marker);
void chjiggygamenew_drawPicturebox(ActorMarker *marker, Gfx **gfx);
void chjiggygamenew_drawBoardAndProjectAnchors(ActorMarker *marker, Gfx **gfx);

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chjiggygamenew_Anim;

void chjiggygamenew_actor1DF_update(Actor *actor);
void func_80102EC0(Actor *);
void chjiggygamenew_actor1DF_draw(Actor *actor, Gfx **gfx);
void chjiggygamenew_actor1DF_free(s32 arg0);
void chjiggygamenew_actor1DF_init(Actor *actor);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chjiggygamenew_actor1DF_eventHandler(Actor *actor, s32 arg1, s32 arg2);
void chjiggygamenew_actor1E2_update(Actor *actor);
void func_8010A730(Actor *, GraphicsBuffers *);
void chjiggygamenew_actor1E2_free(s32 arg0);
void chjiggygamenew_actor1E2_init(Actor *actor);
void chjiggygamenew_actor1DE_update(Actor *actor);

f32 D_80803AE0_chjiggygamenew[20][3] = {
    { 572.6f, 381.28f, -150.43f },
    { 572.6f, 381.28f, -184.97f },
    { 572.6f, 347.05f, -122.36f },
    { 572.6f, 277.43f, -150.43f },
    { 572.6f, 277.43f, -219.51f },
    { 572.6f, 277.43f, -254.05f },
    { 572.6f, 277.43f, -122.36f },
    { 572.6f, 381.28f, -219.51f },
    { 572.6f, 312.51f, -122.36f },
    { 572.6f, 347.05f, -219.51f },
    { 572.6f, 312.51f, -150.43f },
    { 572.6f, 347.05f, -254.05f },
    { 572.6f, 277.43f, -184.97f },
    { 572.6f, 347.05f, -150.43f },
    { 572.6f, 312.51f, -254.05f },
    { 572.6f, 312.51f, -184.97f },
    { 572.6f, 312.51f, -219.51f },
    { 572.6f, 347.05f, -184.97f },
    { 572.6f, 381.28f, -254.05f },
    { 572.6f, 381.28f, -122.36f },
};

f32 D_80803BD0_chjiggygamenew[20][3] = {
    { 578.26f, 427.89f, -157.76f },
    { 578.26f, 427.89f, -196.87f },
    { 562.1f, 351.84f, -73.7f },
    { 537.95f, 238.23f, -126.61f },
    { 537.63f, 236.71f, -204.83f },
    { 537.63f, 236.71f, -282.88f },
    { 537.95f, 238.23f, -89.28f },
    { 577.94f, 426.36f, -235.98f },
    { 554.29f, 315.11f, -75.26f },
    { 562.1f, 351.84f, -307.64f },
    { 545.87f, 275.49f, -68.97f },
    { 570.52f, 391.46f, -307.81f },
    { 537.63f, 236.71f, -165.72f },
    { 570.19f, 389.93f, -68.97f },
    { 553.97f, 313.58f, -309.36f },
    { 537.77f, 237.4f, -243.61f },
    { 545.87f, 275.49f, -309.2f },
    { 578.29f, 428.03f, -118.98f },
    { 577.94f, 426.36f, -276.65f },
    { 578.26f, 427.89f, -81.49f },
};

u8 D_80803CC0_chjiggygamenew[20][4] = {
    { 0, 0, 0, 60 },
    { 0, 0, 0, 61 },
    { 0, 0, 0, 63 },
    { 0, 0, 0, 64 },
    { 0, 0, 0, 66 },
    { 0, 0, 0, 65 },
    { 0, 0, 0, 67 },
    { 0, 0, 0, 58 },
    { 0, 0, 0, 50 },
    { 0, 0, 0, 48 },
    { 0, 0, 0, 46 },
    { 0, 0, 0, 62 },
    { 0, 0, 0, 42 },
    { 0, 0, 0, 51 },
    { 0, 0, 0, 47 },
    { 0, 0, 0, 49 },
    { 0, 0, 0, 45 },
    { 0, 0, 0, 52 },
    { 0, 0, 0, 59 },
    { 0, 0, 0, 57 },
};

f32 D_80803D10_chjiggygamenew[3] = { 222.38f, 328.9f, -186.4f };
f32 D_80803D1C_chjiggygamenew[3] = { 0.0f, 270.0f, 0.0f };
Struct_chjiggygamenew_view D_80803D28_chjiggygamenew = { 0.996982f, 100, 100 };

Struct_chjiggygamenew_Anim D_80803D34_chjiggygamenew[2] = {
    { 0.0f, 0, 0 },
    { 2.0f, 0x3D7, 68 },
};

ActorData D_80803D44_chjiggygamenew = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x1DF,
    /*0x4*/ 0x863,
    /*0x6*/ 1,
    /*0x8*/ D_80803D34_chjiggygamenew,
    /*0xC*/ chjiggygamenew_actor1DF_update,
    /*0x10*/ func_80102EC0,
    /*0x14*/ chjiggygamenew_actor1DF_draw,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x40,
    /*0x26*/ 0x1424,
    /*0x28*/ chjiggygamenew_actor1DF_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0x278,
    /*0x32*/ 0,
    /*0x34*/ chjiggygamenew_actor1DF_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2002,
    /*0x40*/ chjiggygamenew_actor1DF_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

f32 D_80803D8C_chjiggygamenew[2][4] = {
    { 62.0f, 240.0f, 48.0f, 183.0f },
    { 85.0f, 220.0f, 48.0f, 183.0f },
};

s32 D_80803DAC_chjiggygamenew[4] = { 216, 216, 216, 255 };
s32 D_80803DBC_chjiggygamenew[4] = { 255, 96, 80, 255 };
f32 D_80803DCC_chjiggygamenew[3] = { 0.7f, 0.0f, -0.6f };
f32 D_80803DD8_chjiggygamenew[3] = { 530.0f, 328.9f, -186.4f };

Struct_chjiggygamenew_3DE4 D_80803DE4_chjiggygamenew[10] = {
    { 198, 95 },
    { 214, 104 },
    { 217, 103 },
    { 150, 141 },
    { 136, 165 },
    { 136, 166 },
    { 136, 168 },
    { 109, 168 },
    { 107, 125 },
    { 118, 141 },
};

Struct_chjiggygamenew_3DE4 D_80803DF8_chjiggygamenew[7] = {
    { 118, 95 },
    { 148, 103 },
    { 159, 112 },
    { 140, 165 },
    { 140, 166 },
    { 140, 168 },
    { 149, 100 },
};

Struct_chjiggygamenew_Anim D_80803E08_chjiggygamenew[9] = {
    { 0.0f, 0, 0 },
    { 1.0f, 0x3D0, 73 },
    { 1.0f, 0x3D3, 73 },
    { 0.4f, 0x3D2, 74 },
    { 0.4f, 0x3D1, 74 },
    { 0.3f, 0x3CF, 73 },
    { 0.4f, 0x3D5, 74 },
    { 2.6f, 0x3D4, 74 },
    { 2.6f, 0x3D6, 74 },
};

ActorData D_80803E50_chjiggygamenew = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x1E2,
    /*0x4*/ 0x862,
    /*0x6*/ 1,
    /*0x8*/ D_80803E08_chjiggygamenew,
    /*0xC*/ chjiggygamenew_actor1E2_update,
    /*0x10*/ func_80102EC0,
    /*0x14*/ func_8010A730,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x40,
    /*0x26*/ 0x444,
    /*0x28*/ chjiggygamenew_actor1E2_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0x44,
    /*0x32*/ 0,
    /*0x34*/ chjiggygamenew_actor1E2_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2,
    /*0x40*/ NULL,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

u32 D_80803E98_chjiggygamenew[3] = { 0x00130448, 0x00165DC0, 0x001B0000 };
f32 D_80803EA4_chjiggygamenew[3] = { -10.0f, 15.0f, -35.0f };
f32 D_80803EB0_chjiggygamenew[3] = { -10.0f, 5.0f, -50.0f };

ActorData D_80803EBC_chjiggygamenew = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x1DE,
    /*0x4*/ 0x864,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chjiggygamenew_actor1DE_update,
    /*0x10*/ func_80102EC0,
    /*0x14*/ func_8010A730,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x40,
    /*0x26*/ 0x1404,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0x14,
    /*0x32*/ 0,
    /*0x34*/ NULL,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2002,
    /*0x40*/ NULL,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 D_80803F04_chjiggygamenew[4] = { 96, 96, 96, 255 };
s32 D_80803F14_chjiggygamenew[5] = { 255, 255, 255, 255, 0 };

ActorData *chjiggygamenew_actor1DF_getActorData(void) {
    return &D_80803D44_chjiggygamenew;
}

s32 chjiggygamenew_getSelectedPage(ActorMarker *marker) {
    return actorList_getFromMarker(marker)->actorData[2];
}

s32 chjiggygamenew_selectPiece(ActorMarker *marker, s32 index) {
    Actor *actor = actorList_getFromMarker(marker);
    Struct_chjiggygamenew_mem *mem = actor_getAdditionalMem(actor, 0);

    if (index < 20) {
        if ((mem->entries[mem->unk1F4[index]].unk4 == 0x6B54) || (mem->entries[mem->unk1F4[index]].unk4 == 0xC)) {
            mem->entries[mem->unk1F4[index]].unk8 = 0.0f;
            chjiggygamenew_setPieceType(mem, 0x78, mem->unk1F4[index]);
            actor->actorData[3] = mem->unk1F4[index];
            mem->unk1F4[index] = -1;
            return 1;
        }
        return 0;
    }
    index -= 20;
    if (mem->unk208[index] != -1) {
        mem->entries[mem->unk208[index]].unk8 = 0.0f;
        chjiggygamenew_setPieceType(mem, 0xF54, mem->unk208[index]);
        actor->actorData[3] = mem->unk208[index];
        mem->unk208[index] = -1;
        return 2;
    }
    return 0;
}

void chjiggygamenew_restorePiece(ActorMarker *marker) {
    Actor *actor = actorList_getFromMarker(marker);
    Struct_chjiggygamenew_mem *mem = actor_getAdditionalMem(actor, 0);

    mem->entries[actor->actorData[3]].unk8 = 0.0f;
    chjiggygamenew_setPieceType(mem, 0xEB0, actor->actorData[3]);
    chjiggygamenew_getPosition(actor->unk3C, mem->entries[actor->actorData[3]].unkC);
    mem->unk1F4[mem->entries[actor->actorData[3]].unk1] = actor->actorData[3];
    actor->actorData[3] = -1;
}

s32 chjiggygamenew_placePiece(ActorMarker *marker, s32 index) {
    Actor *actor = actorList_getFromMarker(marker);
    Struct_chjiggygamenew_mem *mem = actor_getAdditionalMem(actor, 0);

    if (mem->unk208[index] == -1) {
        if (index == ((s32 *)actor->actorData)[3] && mem->entries[((s32 *)actor->actorData)[3]].unk0 == 0) {
            mem->entries[((s32 *)actor->actorData)[3]].unk8 = 0.0f;
            chjiggygamenew_setPieceType(mem, 0x2E4, ((s32 *)actor->actorData)[3]);
            chjiggygamenew_getPosition(actor->unk3C, mem->entries[((s32 *)actor->actorData)[3]].unkC);
            return 1;
        }
        if (mem->entries[index].unk4 != 0x18 && mem->unk208[index] == -1) {
            mem->entries[((s32 *)actor->actorData)[3]].unk8 = 0.0f;
            chjiggygamenew_setPieceType(mem, 0x194, ((s32 *)actor->actorData)[3]);
            chjiggygamenew_getPosition(actor->unk3C, mem->entries[((s32 *)actor->actorData)[3]].unkC);
            mem->entries[((s32 *)actor->actorData)[3]].unk3 = index;
            mem->unk208[index] = ((s32 *)actor->actorData)[3];
            return 0;
        }
    }
    return -1;
}

void chjiggygamenew_rotatePieceLeft(ActorMarker *marker) {
    Actor *actor = actorList_getFromMarker(marker);
    Struct_chjiggygamenew_mem *mem = actor_getAdditionalMem(actor, 0);
    s32 index = actor->actorData[3];
    Struct_chjiggygamenew_entry *entry = &mem->entries[index];

    switch (entry->unk4) {
        case 0x1FFF:
            entry->unk0--;
            break;
        case 0x800:
            entry->unk0++;
            break;
    }
    if (mem->entries[index].unk0 < 0) {
        mem->entries[index].unk0 += 4;
    }
    if (mem->entries[index].unk0 >= 4) {
        mem->entries[index].unk0 -= 4;
    }
    mem->entries[index].unk8 = 0.0f;
    chjiggygamenew_setPieceType(mem, 0x55C, index);
}

void chjiggygamenew_rotatePieceRight(ActorMarker *marker) {
    Actor *actor = actorList_getFromMarker(marker);
    Struct_chjiggygamenew_mem *mem = actor_getAdditionalMem(actor, 0);
    s32 index = actor->actorData[3];
    Struct_chjiggygamenew_entry *entry = &mem->entries[index];

    switch (entry->unk4) {
        case 0x1FFF:
            entry->unk0--;
            break;
        case 0x800:
            entry->unk0++;
            break;
    }
    if (mem->entries[index].unk0 < 0) {
        mem->entries[index].unk0 += 4;
    }
    if (mem->entries[index].unk0 >= 4) {
        mem->entries[index].unk0 -= 4;
    }
    mem->entries[index].unk8 = 0.0f;
    chjiggygamenew_setPieceType(mem, 0x7F4, index);
}

void chjiggygamenew_finishGame(ActorMarker *marker) {
    Actor *actor = actorList_getFromMarker(marker);
    s32 textId;
    u32 temp_v0;

    if (!actor->unk64_20 && meter_isActive(4)) {
        func_800CE88C(4, 0);
    }
    chjiggygamenew_setActorStateSeven(actor->unk3C);
    if (_sujiggy_isMasterChallengeReady()) {
        temp_v0 = _sujiggy_getBestTime();
        actor->unk6C_0 = (s32)(actor->actorDataf[6] - actor->actorDataf[0]);
        if (temp_v0 == 0) {
            timedFunc_fadeMusicTrack(0.25f, 0x83, 0, 0x7D0);
            timedFunc_set_1(0.3f, func_800FC6B0, 0x10);
            textId = 0x1564;
        } else if (temp_v0 < actor->unk6C_0) {
            timedFunc_fadeMusicTrack(0.25f, 0x83, 0, 0x7D0);
            timedFunc_set_1(0.3f, func_800FC6B0, 0x17);
            textId = 0x1563;
        } else if (temp_v0 == actor->unk6C_0) {
            timedFunc_fadeMusicTrack(0.25f, 0x83, 0, 0x7D0);
            timedFunc_set_1(0.3f, func_800FC6B0, 0x17);
            textId = 0x1562;
        } else {
            timedFunc_fadeMusicTrack(0.25f, 0x83, 0, 0x7D0);
            timedFunc_set_1(0.3f, func_800FC6B0, 0x10);
            textId = 0x1561;
        }
    } else {
        timedFunc_fadeMusicTrack(0.25f, 0x83, 0, 0x7D0);
        timedFunc_set_1(0.3f, func_800FC6B0, 0x10);
        textId = 0x14FA;
    }
    func_800C082C(0);
    _subaddiedialog_show(actor->marker, textId, 0x4C6, NULL, 0x97);
    func_800C082C(1);
    actor->actorData[4] = 6;
}

void chjiggygamenew_startResultDialog(ActorMarker *marker, s32 arg1, s32 arg2) {
    Actor *actor = actorList_getFromMarker(marker);

    if (!actor->unk64_20 && meter_isActive(4)) {
        func_800CE88C(4, 0);
    }
    chjiggygamenew_setActorState(actor->unk3C);
    timedFunc_fadeMusicTrack(0.25f, 0x83, 0, 0x7D0);
    timedFunc_set_1(0.3f, func_800FC6B0, 0x17);
    actor->actorData[4] = 6;
    if (_sujiggy_isMasterChallengeReady()) {
        arg2 = 0x155E;
    }
    func_800C082C(0);
    _subaddiedialog_show(actor->marker, arg2, 0x4C6, NULL, 0x97);
    func_800C082C(1);
    func_80800B88_chjiggygamenew(actor);
}

s32 chjiggygamenew_isComplete(ActorMarker *marker) {
    return actorList_getFromMarker(marker)->actorData[4] == 5;
}

void chjiggygamenew_setPieceType(Struct_chjiggygamenew_mem *mem, s32 arg1, s32 arg2) {
    s32 sp1C;

    rom_read_word(arg1 + 0xB0000000, &sp1C);
    mem->entries[arg2].unk4 = (s16)(sp1C & 0xFFFFu);
}

void chjiggygamenew_initPieces(Actor *actor) {
    Struct_chjiggygamenew_mem *mem = actor_getAdditionalMem(actor, 0);
    s32 i;
    s32 spB0[20];
    s32 sp60[20];

    for (i = 0; i < 20; i++) {
        mem->entries[i].unk1 = -1;
        mem->entries[i].unk0 = 0;
        mem->entries[i].unk2 = 0;
        chjiggygamenew_setPieceType(mem, 0x934, i);
        spB0[i] = 0;
        mem->unk1F4[i] = -1;
        mem->unk208[i] = -1;
    }
    for (i = 0; i < 20 - _sujiggy_getPrefilledPieceCount(actor->actorData[5]); i++) {
        s32 temp_v0;

        do {
            temp_v0 = rand2_iBounded(0, 20);
        } while (spB0[temp_v0] != 0);
        sp60[i] = temp_v0;
        spB0[temp_v0] = -1;
    }
    for (i = 0; i < 20 - _sujiggy_getPrefilledPieceCount(actor->actorData[5]); i++) {
        s32 temp_v0;

        do {
            temp_v0 = rand2_iBounded(0, 20);
        } while (mem->entries[temp_v0].unk1 != -1);
        mem->entries[temp_v0].unk1 = sp60[i];
        chjiggygamenew_setPieceType(mem, 0xA4, temp_v0);
        mem->entries[temp_v0].unk8 = 2.0f;
        mem->unk1F4[sp60[i]] = temp_v0;
    }
    for (i = 0; i < _sujiggy_getRotatedPieceCount(actor->actorData[5]); i++) {
        s32 temp_v0;
        s8 rotation = rand2_iBounded(1, 3);

        if (rand2_f() < 0.5f) {
        } else {
            rotation = -rotation;
        }
        do {
            temp_v0 = rand2_iBounded(0, 20);
        } while (mem->entries[temp_v0].unk0 != 0);
        mem->entries[temp_v0].unk0 = rotation;
    }
    for (i = 1; i < 21; i++) {
        s32 temp_v0;

        do {
            temp_v0 = rand2_iBounded(0, 20);
        } while (mem->entries[temp_v0].unk2 != 0);
        mem->entries[temp_v0].unk2 = i;
    }
    ((s32 *)actor->actorData)[3] = -1;
}

void chjiggygamenew_resetPieces(Actor *actor) {
    Struct_chjiggygamenew_mem *mem = actor_getAdditionalMem(actor, 0);
    s32 i;

    for (i = 0; i < 20; i++) {
        if (mem->entries[i].unk4 == 0x3000) {
            chjiggygamenew_setPieceType(mem, 0x844, i);
            mem->entries[i].unk8 = 0.0f;
        }
    }
}

void func_80800B88_chjiggygamenew(Actor *actor) {
    Struct_chjiggygamenew_mem *mem = actor_getAdditionalMem(actor, 0);
    s32 i;

    for (i = 0; i < 20; i++) {
        if (mem->entries[i].unk4 != 0x18 && mem->entries[i].unk4 != 0x2A1) {
            switch (mem->entries[i].unk4) {
                case 0:
                case 0x800:
                case 0x1FFF:
                    chjiggygamenew_getPosition(actor->unk3C, mem->entries[i].unkC);
                    break;
                case 0xA000:
                    ml_vec3f_copy(mem->entries[i].unkC, D_80803AE0_chjiggygamenew[mem->entries[i].unk3]);
                    break;
                default:
                    ml_vec3f_copy(mem->entries[i].unkC, D_80803BD0_chjiggygamenew[mem->entries[i].unk1]);
                    break;
            }
            chjiggygamenew_setPieceType(mem, 0x9EC, i);
            mem->entries[i].unk8 = 1.5f;
            return;
        }
    }
}

void chjiggygamenew_drawPieces(Actor *actor) {
    Struct_chjiggygamenew_mem *mem = actor_getAdditionalMem(actor, 0);
    s32 i;
    s32 spFC;
    f32 scale;
    f32 rotation;
    f32 position[3];
    f32 alpha;

    spFC = actor_getBoneOverrides(actor->marker, 0x3C);
    if (spFC) {
        boneList_reset(spFC);
        boneList_setBlend(spFC, 1.0f);
        for (i = 0; i < 20; i++) {
            switch (mem->entries[i].unk4) {
                case 0x18:
                    scale = 1.0f;
                    rotation = 0.0f;
                    alpha = 0.0f;
                    ml_vec3f_assign_value(position, 0.0f, 0.0f, 0.0f);
                    break;
                case 0x3000:
                    if (timer_reachedZero_dupe(&mem->entries[i].unk8)) {
                        chjiggygamenew_setPieceType(mem, 0x844, i);
                    }
                    alpha = ml_mapEaseInOut_f(mem->entries[i].unk8, 2.0f, 0.0f, 0.0f, 1.0f);
                    ml_getdiff_vec3f(position, D_80803BD0_chjiggygamenew[mem->entries[i].unk1], D_80803AE0_chjiggygamenew[i]);
                    position[0] -= func_80013970(alpha * 180.0f) * (100.0f + 10.0f * mem->entries[i].unk2);
                    rotation = mem->entries[i].unk0 * 90.0f;
                    scale = 0.75f;
                    break;
                case 0x6B54:
                    if (actor->actorData[2] == mem->entries[i].unk1 + 1 && chjiggygamenew_isActive(actor->unk3C)) {
                        mem->entries[i].unk8 = 0.0f;
                        chjiggygamenew_setPieceType(mem, 0x12C, i);
                    }
                    ml_getdiff_vec3f(position, D_80803BD0_chjiggygamenew[mem->entries[i].unk1], D_80803AE0_chjiggygamenew[i]);
                    rotation = mem->entries[i].unk0 * 90.0f;
                    scale = 0.75f;
                    alpha = 1;
                    break;
                case 0x2A1: {
                    f32 previous = mem->entries[i].unk8;

                    if (timer_reachedZero_dupe(&mem->entries[i].unk8)) {
                        chjiggygamenew_setPieceType(mem, 0x934, i);
                        func_80800B88_chjiggygamenew(actor);
                    } else if (previous > 0.75f && mem->entries[i].unk8 <= 0.75f) {
                        func_80800B88_chjiggygamenew(actor);
                    }
                    alpha = ml_mapEaseInOut_f(mem->entries[i].unk8, 1.5f, 0.0f, 1.0f, 0.0f);
                    ml_getdiff_vec3f(position, mem->entries[i].unkC, D_80803AE0_chjiggygamenew[i]);
                    position[0] -= func_80013970(alpha * 180.0f) * 100.0f + func_80013970(alpha * 180.0f) * 10.0f * mem->entries[i].unk2;
                    rotation = mem->entries[i].unk0 * 90.0f;
                    scale = 0.75f;
                    break;
                }
                case 0xC:
                    if (timer_reachedValueInc(&mem->entries[i].unk8, 0.2f)) {
                        mem->entries[i].unk8 = 0.0f;
                        if (actor->actorData[2] != mem->entries[i].unk1 + 1) {
                            chjiggygamenew_setPieceType(mem, 0x844, i);
                        }
                    }
                    ml_getdiff_vec3f(position, D_80803BD0_chjiggygamenew[mem->entries[i].unk1], D_80803AE0_chjiggygamenew[i]);
                    rotation = mem->entries[i].unk0 * 90.0f;
                    scale = func_80013970(ml_map_f(mem->entries[i].unk8, 0.0f, 0.2f, 0.0f, 1.0f) * 360.0f) * 0.1f + 0.75f;
                    alpha = 1;
                    break;
                case 0xF018: {
                    f32 temp_f20;
                    f32 spD0[3];

                    if (timer_reachedValueInc(&mem->entries[i].unk8, 0.2f)) {
                        chjiggygamenew_setPieceType(mem, 0x470, i);
                    }
                    temp_f20 = ml_map_f(mem->entries[i].unk8, 0.0f, 0.2f, 0.0f, 1.0f);
                    ml_getdiff_vec3f(position, D_80803BD0_chjiggygamenew[mem->entries[i].unk1], D_80803AE0_chjiggygamenew[i]);
                    chjiggygamenew_getPosition(actor->unk3C, spD0);
                    ml_getdiff_vec3f(spD0, spD0, D_80803AE0_chjiggygamenew[i]);
                    ml_vec3f_interpolate(position, position, spD0, temp_f20);
                    rotation = mem->entries[i].unk0 * 90.0f;
                    scale = ml_mapNormal_f(temp_f20, 0.75f, 1.1f);
                    alpha = 1;
                    break;
                }
                case 0:
                    alpha = 1;
                    chjiggygamenew_getPosition(actor->unk3C, position);
                    ml_getdiff_vec3f(position, position, D_80803AE0_chjiggygamenew[i]);
                    rotation = mem->entries[i].unk0 * 90.0f;
                    scale = 1.1f;
                    break;
                case 0x1FFF: {
                    f32 temp_f20;

                    if (timer_reachedValueInc(&mem->entries[i].unk8, 0.2f)) {
                        mem->entries[i].unk8 = 0.0f;
                        chjiggygamenew_setPieceType(mem, 0x470, i);
                        temp_f20 = 0.0f;
                        mem->entries[i].unk0--;
                        if (mem->entries[i].unk0 >= 4) {
                            mem->entries[i].unk0 -= 4;
                        }
                    } else {
                        temp_f20 = ml_map_f(mem->entries[i].unk8, 0.0f, 0.2f, 0.0f, 1.0f);
                    }
                    chjiggygamenew_getPosition(actor->unk3C, position);
                    ml_getdiff_vec3f(position, position, D_80803AE0_chjiggygamenew[i]);
                    rotation = mem->entries[i].unk0 * 90.0f - 90.0f * temp_f20;
                    alpha = 1;
                    scale = 1.1f;
                    break;
                }
                case 0x800: {
                    f32 temp_f20;

                    if (timer_reachedValueInc(&mem->entries[i].unk8, 0.2f)) {
                        chjiggygamenew_setPieceType(mem, 0x470, i);
                        temp_f20 = 0.0f;
                        mem->entries[i].unk0++;
                        if (mem->entries[i].unk0 >= 4) {
                            mem->entries[i].unk0 -= 4;
                        }
                    } else {
                        temp_f20 = ml_map_f(mem->entries[i].unk8, 0.0f, 0.2f, 0.0f, 1.0f);
                    }
                    chjiggygamenew_getPosition(actor->unk3C, position);
                    ml_getdiff_vec3f(position, position, D_80803AE0_chjiggygamenew[i]);
                    rotation = mem->entries[i].unk0 * 90.0f + 90.0f * temp_f20;
                    alpha = 1;
                    scale = 1.1f;
                    break;
                }
                case 0x32D4: {
                    f32 temp_f20;
                    f32 spB8[3];

                    if (timer_reachedValueInc(&mem->entries[i].unk8, 0.2f)) {
                        chjiggygamenew_setPieceType(mem, 0x844, i);
                    }
                    temp_f20 = ml_map_f(mem->entries[i].unk8, 0.0f, 0.2f, 1.0f, 0.0f);
                    ml_getdiff_vec3f(position, D_80803BD0_chjiggygamenew[mem->entries[i].unk1], D_80803AE0_chjiggygamenew[i]);
                    ml_getdiff_vec3f(spB8, mem->entries[i].unkC, D_80803AE0_chjiggygamenew[i]);
                    ml_vec3f_interpolate(position, position, spB8, temp_f20);
                    rotation = mem->entries[i].unk0 * 90.0f;
                    scale = ml_mapNormal_f(temp_f20, 0.75f, 1.1f);
                    alpha = 1;
                    break;
                }
                case 0xB825: {
                    f32 temp_f20;
                    f32 spA8[3];

                    if (timer_reachedValueInc(&mem->entries[i].unk8, 0.2f)) {
                        chjiggygamenew_setPieceType(mem, 0x19C, i);
                    }
                    temp_f20 = ml_map_f(mem->entries[i].unk8, 0.0f, 0.2f, 0.0f, 1.0f);
                    ml_getdiff_vec3f(spA8, D_80803AE0_chjiggygamenew[mem->entries[i].unk3], D_80803AE0_chjiggygamenew[i]);
                    spA8[0] -= temp_f20 * 20.0f;
                    ml_getdiff_vec3f(position, mem->entries[i].unkC, D_80803AE0_chjiggygamenew[i]);
                    ml_vec3f_interpolate(position, position, spA8, temp_f20);
                    rotation = mem->entries[i].unk0 * 90.0f;
                    scale = ml_mapNormal_f(temp_f20, 1.1f, 1.0f);
                    alpha = 1;
                    break;
                }
                case 0xA000:
                    alpha = 1;
                    ml_getdiff_vec3f(position, D_80803AE0_chjiggygamenew[mem->entries[i].unk3], D_80803AE0_chjiggygamenew[i]);
                    position[0] -= 20.0f;
                    rotation = mem->entries[i].unk0 * 90.0f;
                    scale = 1.0f;
                    break;
                case 0xB41D: {
                    f32 temp_f20;
                    f32 sp98[3];

                    if (timer_reachedValueInc(&mem->entries[i].unk8, 0.2f)) {
                        chjiggygamenew_setPieceType(mem, 0x470, i);
                    }
                    temp_f20 = ml_map_f(mem->entries[i].unk8, 0.0f, 0.2f, 1.0f, 0.0f);
                    ml_getdiff_vec3f(sp98, D_80803AE0_chjiggygamenew[mem->entries[i].unk3], D_80803AE0_chjiggygamenew[i]);
                    sp98[0] -= temp_f20 * 20.0f;
                    chjiggygamenew_getPosition(actor->unk3C, position);
                    ml_getdiff_vec3f(position, position, D_80803AE0_chjiggygamenew[i]);
                    ml_vec3f_interpolate(position, position, sp98, temp_f20);
                    rotation = mem->entries[i].unk0 * 90.0f;
                    scale = ml_mapNormal_f(temp_f20, 1.1f, 1.0f);
                    alpha = 1;
                    break;
                }
                case 0xE825:
                    if (timer_reachedValueInc(&mem->entries[i].unk8, 0.2f)) {
                        chjiggygamenew_setPieceType(mem, 0x934, i);
                    }
                    alpha = ml_map_f(mem->entries[i].unk8, 0.0f, 0.2f, 1.0f, 0.0f);
                    ml_getdiff_vec3f(position, mem->entries[i].unkC, D_80803AE0_chjiggygamenew[i]);
                    scale = 1.0f;
                    rotation = 0.0f;
                    break;
            }
            ml_vec3f_apply_scale(position, 0.01f);
            boneList_addTranslation(spFC, D_80803CC0_chjiggygamenew[i][3], alpha, position[0], position[1], position[2]);
            boneList_addRotation(spFC, D_80803CC0_chjiggygamenew[i][3], alpha, rotation, 0.0f, 0.0f);
            boneList_addScale(spFC, D_80803CC0_chjiggygamenew[i][3], alpha, scale, scale, scale);
        }
    }
}

s32 chjiggygamenew_findHoveredPiece(Actor *actor) {
    f32 sp70[2];
    f32 sp68[2];
    f32 best;
    s32 bestIndex;
    s32 i;
    s32 temp;

    best = -1.0f;
    bestIndex = 0;
    chjiggygamenew_getScreenPosition(actor->unk3C, sp68);
    temp = _settings_isWideScreenEnabled() ? 1 : 0;
    if (sp68[0] >= D_80803D8C_chjiggygamenew[temp][0] && sp68[0] <= D_80803D8C_chjiggygamenew[temp][1] && sp68[1] >= D_80803D8C_chjiggygamenew[temp][2] && sp68[1] <= D_80803D8C_chjiggygamenew[temp][3]) {
        for (i = 0; i < 20; i++) {
            f32 dx;
            f32 dy;

            coords_isOnScreen(D_80803AE0_chjiggygamenew[i], sp70);
            if (best == -1.0f || (dy = sp68[1] - sp70[1], dx = sp68[0] - sp70[0], dy * dy + dx * dx) < best) {
                dy = sp68[1] - sp70[1];
                dx = sp68[0] - sp70[0];
                best = dy * dy + dx * dx;
                bestIndex = i;
            }
        }
        return bestIndex + 21;
    }
    for (i = 0; i < 20; i++) {
        f32 dx;
        f32 dy;

        coords_isOnScreen(D_80803BD0_chjiggygamenew[i], sp70);
        if (best == -1.0f || (dy = sp68[1] - sp70[1], dx = sp68[0] - sp70[0], dy * dy + dx * dx) < best) {
            dy = sp68[1] - sp70[1];
            dx = sp68[0] - sp70[0];
            best = dy * dy + dx * dx;
            bestIndex = i;
        }
    }
    if (best < 625.0f) {
        return bestIndex + 1;
    }
    return 0;
}

s32 chjiggygamenew_isBoardCleared(Actor *actor) {
    Struct_chjiggygamenew_mem *mem = actor_getAdditionalMem(actor, 0);
    s32 i;

    for (i = 0; i < 20; i++) {
        if (mem->entries[i].unk4 != 0x18) {
            return 0;
        }
    }
    return 1;
}

int chjiggygamenew_isPieceSelectable(Actor *actor, s32 arg1, Struct_chjiggygamenew_mem *mem) {
    u16 id = mem->entries[arg1].unk4;

    return id == 0x6B54 || id == 0xC;
}

void chjiggygamenew_updatePageHighlight(Actor *actor) {
    Struct_chjiggygamenew_mem *mem = actor_getAdditionalMem(actor, 0);
    s32 page = actor->actorData[2] - 1;
    s32 temp_s7 = chjiggygamenew_isActive(actor->unk3C);
    s32 i;
    u8 previous;
    s32 temp_a0;

    for (i = 0; i < 20; i++) {
        previous = mem->unk1E0[i];
        if (page == mem->entries[i].unk1 && temp_s7 && chjiggygamenew_isPieceSelectable(actor, i, mem)) {
            mem->unk1E0[i] = 1;
        } else {
            mem->unk1E0[i] = 0;
        }
        if (previous != mem->unk1E0[i]) {
            temp_a0 = actor_findGlidEntryData(actor, i + 0x190);
            switch (mem->unk1E0[i]) {
                case 1:
                    setStruct6DsOpacity_setColorTransition(temp_a0, D_80803DAC_chjiggygamenew, D_80803DBC_chjiggygamenew, 0.1f);
                    break;
                case 0:
                    setStruct6DsOpacity_setColorTransition(temp_a0, D_80803DBC_chjiggygamenew, D_80803DAC_chjiggygamenew, 0.3f);
                    break;
            }
        }
    }
}

void chjiggygamenew_startGameTimer(Actor *actor, s32 arg1) {
    flag_setValueTrue(FLAG5_D49_TEMPCOPY_ATTEMPTED_JIGGYWIGGY_PUZZLE);
    if (arg1 == 0) {
        actor->actorDataf[6] = actor->actorDataf[0] = _sujiggy_getChallengeTimeLimit(actor->actorData[5]);
        func_800CE8D8(4, actor->actorDataf[0], (s32)actor->actorDataf[0]);
        func_800CE88C(4, 1);
        actor->actorData[1] = osGetCount();
    }
    actor->actorData[4] = 5;
    actor->unk64_20 = arg1;
}

void chjiggygamenew_actor1DF_init(Actor *actor) {
    char *str;
    char *dst;
    s32 line;
    s32 i;
    s32 j;

    actor->actorData[5] = _sujiggy_getSavedChallenge();
    actor->actorData[4] = 1;
    str = _gldbstring_getLine(_gldbstring_load(NULL, 0x186D), ((s16 *)&actor->actorData[5])[1]);
    j = 0;
    for (line = 0; str[j - 1] != '\0' && line != 3; line++, j++) {
        dst = ((Struct_chjiggygamenew_mem *)actor_getAdditionalMem(actor, 0))->lines[line];
        for (i = 0; str[j] != '\0' && str[j] != '\n'; j++, i++) {
            dst[i] = str[j];
        }
        dst[i + 1] = '\0';
    }
    for (; line < 3; line++) {
        ((Struct_chjiggygamenew_mem *)actor_getAdditionalMem(actor, 0))->lines[line][0] = '\0';
    }
    _gldbstring_free(0x186D);
}

void chjiggygamenew_drawPieces(Actor *);

void chjiggygamenew_actor1DF_update(Actor *actor) {
    f32 delta = time_getDelta();
    s32 temp_v0;
    s32 temp_a0;

    if (actor->unk90) {
        chjiggygamenew_updatePageHighlight(actor);
    }
    actor->unk58 += delta;
    switch (actor->actorData[4]) {
        case 1:
            if (actor->unk58 > 0.1f) {
                func_800FC6B0(0x31);
                if (comusic_isTrackQueued(0x2E)) {
                    comusic_fadeTrack(0x2E, 0, 0x1D3);
                    comusic_stopTrackWhenSilent(0x2E);
                }
                actor->actorData[4] = 2;
                actor->actorDataf[0] = 2.0f;
                chjiggygamenew_initPieces(actor);
            }
            break;
        case 2:
            if (timer_reachedZero_dupe(&actor->actorDataf[0])) {
                chjiggygamenew_resetPieces(actor);
                comusic_stopTrack(0x31);
                func_800FC6B0(0x83);
                comusic_stopTrackWhenSilent(0x83);
                if (_sujiggy_isMasterChallengeReady()) {
                    if (!flag_getValue(FLAG5_D49_TEMPCOPY_ATTEMPTED_JIGGYWIGGY_PUZZLE)) {
                        func_800C082C(0);
                        _subaddiedialog_show(actor->marker, 0x155F, 0x4C7, NULL, 0x97);
                        func_800C082C(1);
                        actor->actorData[4] = 3;
                    } else if (_sujiggy_getBestTime()) {
                        func_800C082C(0);
                        _subaddiedialog_show(actor->marker, 0x1560, 0x4C7, NULL, 0x97);
                        func_800C082C(1);
                        actor->actorData[4] = 3;
                    } else {
                        chjiggygamenew_startGameTimer(actor, 0);
                    }
                } else if (!flag_getValue(FLAG5_D49_TEMPCOPY_ATTEMPTED_JIGGYWIGGY_PUZZLE)) {
                    func_800C082C(0);
                    _subaddiedialog_show(actor->marker, 0x14F9, 0x4C7, NULL, 0x97);
                    func_800C082C(1);
                    actor->actorData[4] = 3;
                } else if (_sujiggy_isChallengeLimitReached()) {
                    func_800C082C(0);
                    _subaddiedialog_show(actor->marker, 0x1554, 0x4C7, NULL, 0x97);
                    func_800C082C(1);
                    actor->actorData[4] = 3;
                } else {
                    chjiggygamenew_startGameTimer(actor, 0);
                }
            }
            break;
        case 4:
            func_800C082C(0);
            _subaddiedialog_show(actor->marker, 0x1555, 0x4C6, NULL, 0x97);
            func_800C082C(1);
            actor->actorData[4] = 3;
            break;
        case 5:
            if (chjiggygamenew_isBoardCleared(actor)) {
                chjiggygamenew_finishGame(actor->marker);
                func_80102424(actorList_getFromMarker(actor->unk3C), 7);
            } else if (!actor->unk64_20) {
                temp_v0 = osGetCount();
                temp_a0 = (temp_v0 >= (s32)actor->actorData[1]) ? temp_v0 - (s32)actor->actorData[1] : temp_v0 - (s32)actor->actorData[1];
                actor->actorDataf[0] -= temp_a0 * 0.021333333f / 1000000.0f;
                actor->actorData[1] = osGetCount();
                if (actor->unk58 > 2.0f) {
                    comusic_setTrackTempo(0x83, 131538.0f * actor->actorDataf[0] / actor->actorDataf[6] + 330000.0f);
                }
                if (actor->actorDataf[0] < -0.1f) {
                    chjiggygamenew_startResultDialog(actor->marker, 0xD4B, 0x14FB);
                } else {
                    meter_setValue(4, actor->actorDataf[0], 0);
                }
            }
            break;
        case 7:
        case 8:
            if (chjiggygamenew_isBoardCleared(actor) && !func_800C0638()) {
                if (actor->actorData[4] == 7) {
                    _sujiggy_playChallengeDemo(actor->actorData[5]);
                } else {
                    _sujiggy_updateChallenge();
                }
                actor->actorData[4] = 6;
            }
            break;
    }
    chjiggygamenew_drawPieces(actor);
}

void chjiggygamenew_actor1DF_free(s32 arg0) {
}

f32 chjiggygamenew_startRender(Gfx **gfx) {
    coords_startView();
    coords_setClipPlanes(50.0f, 2000.0f);
    coords_setPosition(D_80803D10_chjiggygamenew);
    coords_setRotation(D_80803D1C_chjiggygamenew);
    coords_update();
    coords_setProjection(gfx);
    return D_80803D28_chjiggygamenew.scale;
}

void chjiggygamenew_finishRender(Gfx **gfx) {
    coords_endView();
    coords_setProjection(gfx);
}

void chjiggygamenew_actor1DF_draw(Actor *actor, Gfx **gfx) {
    f32 sp7C;
    f32 sp70[3];
    f32 sp64[3];
    void *segment;

    segment = picturebox_getSegment(actor);
    if (segment != NULL && game_getMode() == 1) {
        sp7C = chjiggygamenew_startRender(gfx);
        ml_vec3f_assign_value(sp70, 0.0f, 0.0f, 0.0f);
        ml_vec3f_assign_value(sp64, 0.0f, 0.0f, 0.0f);
        func_800DF830(1);
        modelRender_drawModelToBuffer(gfx, sp70, NULL, 1.0f, sp64, asset_load(0x866));
        modelRender_drawModelToBuffer(gfx, sp70, NULL, 1.0f, sp64, asset_load(0x865));
        gDPSetTextureFilter((*gfx)++, G_TF_POINT);
        gDPSetColorDither((*gfx)++, G_CD_DISABLE);
        if (actor->actorData[7]) {
            chjiggygamenew_drawPicturebox((ActorMarker *)actor->actorData[7], gfx);
        }
        gfx_clearDepthBuffer(gfx);
        gfx_setColorImage(gfx);
        gSPSegment((*gfx)++, 0x04, osVirtualToPhysical(segment));
        actor_setScale(actor, sp7C);
        func_80101870(actor, gfx);
        gDPSetTextureFilter((*gfx)++, G_TF_BILERP);
        gDPSetColorDither((*gfx)++, G_CD_MAGICSQ);
        chjiggygamenew_drawBoardAndProjectAnchors(actor->unk3C, gfx);
        actor->actorData[2] = chjiggygamenew_findHoveredPiece(actor);
        chjiggygamenew_finishRender(gfx);
        if ((s32)actor->actorData[4] == 1 || (s32)actor->actorData[4] == 2) {
            s32 i;
            s32 count;

            _fxkern_resetTextScale();
            graphics_setTextAlpha((s32)actor->actorData[4] == 1 ? 0xFF : (s32)ml_map_f(actor->actorDataf[0], 2.0f, 0, 255.0f, 0));
            graphics_setTextPattern(0xC26);
            _fxkern_setTextScale(1.1f);
            count = 0;
            for (i = 0; i < 3; i++) {
                if (((Struct_chjiggygamenew_mem *)actor_getAdditionalMem(actor, 0))->lines[i][0] != '\0') {
                    count++;
                }
            }
            for (i = 0; ((Struct_chjiggygamenew_mem *)actor_getAdditionalMem(actor, 0))->lines[i][0] != '\0' && i < 3; i++) {
                _fxkern_drawTextCentered(gfx, 0x78 - (count / 2) * 25 + i * 25, string_skipAlternateFontPrefix(((Struct_chjiggygamenew_mem *)actor_getAdditionalMem(actor, 0))->lines[i]));
            }
        }
    }
}

s32 chjiggygamenew_actor1DF_eventHandler(Actor *actor, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 0x2E:
            switch (((s16 *)&arg2)[0]) {
                case 0x14F9:
                case 0x155F:
                case 0x1560:
                    chjiggygamenew_startGameTimer(actor, 0);
                    break;
                case 0x1554:
                    if (((s16 *)&arg2)[1] == 1) {
                        if (!flag_getValue(FLAG5_D74_UNK)) {
                            _subaddiedialog_show(actor->marker, 0x1555, 0x4C7, NULL, 0x97);
                            flag_setValueTrue(FLAG5_D74_UNK);
                        } else {
                            chjiggygamenew_startGameTimer(actor, 1);
                        }
                    } else {
                        chjiggygamenew_startGameTimer(actor, 0);
                    }
                    break;
                case 0x1555:
                    chjiggygamenew_startGameTimer(actor, 1);
                    break;
                case 0x14FA:
                    _sujiggy_setChallengeReady();
                    func_80800B88_chjiggygamenew(actor);
                    /* fallthrough */
                case 0x150B:
                case 0x14FB:
                    if (((s16 *)&arg2)[1] == 1) {
                        actor->actorData[4] = 7;
                    } else {
                        actor->actorData[4] = 8;
                    }
                    break;
                case 0x155E:
                case 0x1561:
                case 0x1562:
                case 0x1563:
                case 0x1564:
                    func_80800B88_chjiggygamenew(actor);
                    _sujiggy_updateBestScore(actor->unk6C_0);
                    if (((s16 *)&arg2)[1] == 1) {
                        actor->actorData[4] = 7;
                    } else {
                        actor->actorData[4] = 8;
                    }
                    break;
            }
            break;
        case 0x30:
            switch (((s16 *)&arg2)[0]) {
                case 0x14FA:
                case 0x14FB:
                case 0x14FC:
                    return actor->actorData[5] + 1;
                case 0x1554:
                    return _sujiggy_getChallengeProgress();
                case 0x14F9:
                    return _sujiggy_getBestTime();
                case 0x1561:
                case 0x1564:
                    if (((s16 *)&arg2)[1]) {
                        return _sujiggy_getBestTime();
                    }
                    return actor->unk6C_0;
                case 0x1563:
                    return _sujiggy_getBestTime();
                case 0x1560:
                case 0x1562:
                    return _sujiggy_getBestTime();
            }
            break;
        default:
            return 0;
    }
    return 1;
}

void chjiggygamenew_spawnBoardActors(void) {
    Actor *sp24;
    Actor *temp_v0;
    Actor *sp1C;

    D_80803DCC_chjiggygamenew[0] = D_80803DCC_chjiggygamenew[1] = D_80803DCC_chjiggygamenew[2] = 0.0f;
    sp24 = actor_spawnWithYaw_f32(0x1DF, D_80803DCC_chjiggygamenew, 0);
    sp1C = func_80108528(0x1E2, D_80803DD8_chjiggygamenew, 0, &sp24);
    sp24->unk3C = sp1C->marker;
    sp1C->unk3C = sp24->marker;
    temp_v0 = func_80108528(0x1DE, sp24->position, 0, &sp24);
    sp24->actorData[7] = (u32)temp_v0->marker;
    temp_v0->unk3C = sp24->marker;
    sp24->marker->unk12_1 = 1;
    sp1C->marker->unk12_1 = 1;
    temp_v0->marker->unk12_1 = 1;
    actorMarker_updateCounter();
    actorMarker_updateCounter();
    actorMarker_updateCounter();
}

void chjiggygamenew_fixFramebufferSeam(void) {
    u16 *buffer = func_80014F00();

    if (_settings_isWideScreenEnabled()) {
        s32 i;
        s32 index;

        for (i = 0; i < 7; i++) {
            index = D_80803DF8_chjiggygamenew[i].unk0 + D_80803DF8_chjiggygamenew[i].unk1 * 304;
            buffer[index] = buffer[index - 1];
        }
    } else {
        s32 i;
        s32 index;

        for (i = 0; i < 10; i++) {
            index = D_80803DE4_chjiggygamenew[i].unk0 + D_80803DE4_chjiggygamenew[i].unk1 * 304;
            buffer[index] = buffer[index - 1];
        }
    }
}

ActorData *chjiggygamenew_actor1E2_getActorData(void) {
    return &D_80803E50_chjiggygamenew;
}

void chjiggygamenew_actor1E2_init(Actor *actor) {
    OSContPad *pad = controller_getFirstPad();
    Struct_chjiggygamenew_2E80_mem *mem = actor_getAdditionalMem(actor, 0);

    ml_vec3f_copy(mem->unk0, actor->position);
    actor->scale = 0.18f;
    actor->rotation[0] = 59.0f;
    actor->rotation[2] = 63.0f;
    actor->rotation[1] = -6.0f;
    mem->unk30 = mem->unk34 = 1.0f;
    mem->unk2C = mem->unk28 = -1;
    mem->unk38 = pad->button;
    mem->unk3C = mem->unk40 = 0.0f;
    _subaddiefade_setAlpha(actor, 0xB9);
}

void chjiggygamenew_actor1E2_update(Actor *actor) {
    OSContPad *pad = controller_getFirstPad();
    f32 delta = time_getUnclampedDelta();
    f32 stickX;
    f32 stickY;
    Struct_chjiggygamenew_2E80_mem *mem = actor_getAdditionalMem(actor, 0);

    if (actor->unk70_10 == 7 || actor->unk70_10 == 8 || !chjiggygamenew_isComplete(actor->unk3C)) {
        return;
    }
    if (actor->unk70_10 != 6) {
        stickX = controller_scaleStickAxis(pad->stick_x, 7, 0x3B);
        stickY = controller_scaleStickAxis(pad->stick_y, 7, 0x3D);
        if (stickX == 0 || mem->unk3C * stickX < 0.0f) {
            mem->unk30 = 1;
        } else {
            mem->unk30 *= 1 + mlAbsF(stickX * 0.1f);
        }
        if (stickY == 0 || mem->unk40 * stickY < 0.0f) {
            mem->unk34 = 1;
        } else {
            mem->unk34 *= 1 + mlAbsF(stickY * 0.1f);
        }
        mem->unk3C = stickX;
        mem->unk40 = stickY;
        actor->actorDataf[1] += stickY * delta * 150.0f * mem->unk34;
        actor->actorDataf[2] += stickX * delta * 150.0f * mem->unk30;
        actor->actorDataf[1] = (MIN(actor->actorDataf[1], 110.0f) < -100.0f) ? -100.0f : MIN(actor->actorDataf[1], 110.0f);
        actor->actorDataf[2] = (MIN(actor->actorDataf[2], 154.0f) < -135.0f) ? -135.0f : MIN(actor->actorDataf[2], 154.0f);
        ml_vec3f_sum(actor->position, mem->unk0, &actor->actorDataf[0]);
    }
    if ((s32)actor->unk70_10 >= 2 && (s32)actor->unk70_10 < 5 && _sujiggy_isMasterChallengeReady()) {
        if ((pad->button & 2) && !(mem->unk38 & 2)) {
            gcsfx_playAtPitchFiltered(0x487, 0.9f);
            func_80102424(actor, 3);
            chjiggygamenew_rotatePieceLeft(actor->unk3C);
        }
        if ((pad->button & 1) && !(mem->unk38 & 1)) {
            gcsfx_playAtPitchFiltered(0x487, 1.0f);
            func_80102424(actor, 4);
            chjiggygamenew_rotatePieceRight(actor->unk3C);
        }
    }
    mem->unk2C = chjiggygamenew_getSelectedPage(actor->unk3C);
    switch (actor->unk70_10) {
        case 1:
            if (mem->unk2C > 0 && mem->unk2C < 0x29 && (pad->button & 0x8000) && !(mem->unk38 & 0x8000)) {
                s32 temp_v0 = chjiggygamenew_selectPiece(actor->unk3C, mem->unk2C - 1);

                if (temp_v0) {
                    mem->unk28 = mem->unk2C - 1;
                    if (temp_v0 == 1) {
                        soundEffect_play(0x2F);
                    } else {
                        sfxsource_playHighPriority(0x47F);
                    }
                    func_80102424(actor, 2);
                    chjiggygamenew_selectPiece(actor->unk3C, mem->unk2C - 1);
                }
            }
            break;
        case 2:
            if ((pad->button & 0x4000) && !(mem->unk38 & 0x4000)) {
                func_80102424(actor, 5);
                chjiggygamenew_restorePiece(actor->unk3C);
                soundEffect_play(0x30);
                mem->unk28 = -1;
            } else if (mem->unk2C >= 0x15 && mem->unk2C < 0x29 && (pad->button & 0x8000) && !(mem->unk38 & 0x8000)) {
                s32 sp24;
                s32 temp_v0 = chjiggygamenew_placePiece(actor->unk3C, mem->unk2C - 0x15);

                if (temp_v0 == 1) {
                    sp24 = 0xE;
                    mem->unk28 = -1;
                    func_80102424(actor, 6);
                } else if (temp_v0 == 0) {
                    sp24 = 0xF;
                    mem->unk28 = -1;
                    func_80102424(actor, 1);
                } else {
                    sp24 = 0xF;
                }
                timedFunc_set_2(0.25f, comusic_restartTrack, sp24, 0x6590);
            }
            break;
        case 3:
        case 4:
            if (actor_isAnimStopped(actor)) {
                func_80102424(actor, 2);
            }
            break;
        case 5:
            func_80102424(actor, 1);
            break;
        case 6:
            _subaddieaudioquick_playAtAnimTime(actor, NULL, D_80803E98_chjiggygamenew, 0.5f);
            if (actor_isAnimStopped(actor)) {
                func_80102424(actor, 1);
            }
            break;
        case 7:
        case 8:
        default:
            break;
    }
    mem->unk38 = pad->button;
}

void chjiggygamenew_actor1E2_free(s32 arg0) {
}

void chjiggygamenew_setActorState(ActorMarker *marker) {
    func_80102424(actorList_getFromMarker(marker), 8);
}

void chjiggygamenew_setActorStateSeven(ActorMarker *marker) {
    func_80102424(actorList_getFromMarker(marker), 7);
}

void chjiggygamenew_getPosition(ActorMarker *marker, f32 *arg1) {
    ml_vec3f_copy(arg1, ((Struct_chjiggygamenew_2E80_mem *)actor_getAdditionalMem(actorList_getFromMarker(marker), 0))->unkC);
}

void chjiggygamenew_getScreenPosition(ActorMarker *marker, f32 *arg1) {
    Struct_chjiggygamenew_2E80_mem *mem = actor_getAdditionalMem(actorList_getFromMarker(marker), 0);

    arg1[0] = mem->unk18[0];
    arg1[1] = mem->unk18[1];
}

s32 chjiggygamenew_isActive(ActorMarker *marker) {
    return actorList_getFromMarker(marker)->unk70_10 == 1;
}

void chjiggygamenew_drawBoardAndProjectAnchors(ActorMarker *marker, Gfx **gfx) {
    Actor *actor = actorList_getFromMarker(marker);
    Struct_chjiggygamenew_2E80_mem *mem = actor_getAdditionalMem(actor, 0);
    f32 size;

    coords_isOnScreen(actor->position, mem->unk20);
    size = actor->scale * 650.0f;
    gfx_drawDepthRect(gfx, mem->unk20[0] - size / 2, mem->unk20[1] - size / 2, size, size);
    func_80101870(actor, gfx);
    if (actor->unk70_10 == 1) {
        ml_vec3f_copy(mem->unkC, D_80803EA4_chjiggygamenew);
    } else {
        ml_vec3f_copy(mem->unkC, D_80803EB0_chjiggygamenew);
    }
    ml_vec3f_add(mem->unkC, actor->position);
    coords_isOnScreen(mem->unkC, mem->unk18);
}

ActorData *chjiggygamenew_actor1DE_getActorData(void) {
    return &D_80803EBC_chjiggygamenew;
}

void chjiggygamenew_actor1DE_update(Actor *actor) {
    Struct_chjiggygamenew_377C_mem *mem = actor_getAdditionalMem(actor, 0);
    s32 i;
    s32 index;
    u8 previous;
    s32 temp_a0;

    if (actor->unk7C_12 && actor->unk90) {
        if (!actor->unk64_20) {
            for (i = 0; i < 20; i++) {
                setStruct6DsOpacity_setColorTransition(actor_findGlidEntryData(actor, i + 0x190), D_80803F14_chjiggygamenew, D_80803F04_chjiggygamenew, 0.0f);
            }
            actor->unk64_20 = TRUE;
        }
        index = chjiggygamenew_getSelectedPage(actor->unk3C) - 0x15;
        for (i = 0; i < 20; i++) {
            previous = mem->unk0[i];
            if (i == index) {
                mem->unk0[i] = 1;
            } else {
                mem->unk0[i] = 0;
            }
            if (previous != mem->unk0[i]) {
                temp_a0 = actor_findGlidEntryData(actor, i + 0x190);
                switch (mem->unk0[i]) {
                    case 1:
                        setStruct6DsOpacity_setColorTransition(temp_a0, D_80803F04_chjiggygamenew, D_80803F14_chjiggygamenew, 0.05f);
                        break;
                    case 0:
                        setStruct6DsOpacity_setColorTransition(temp_a0, D_80803F14_chjiggygamenew, D_80803F04_chjiggygamenew, 0.2f);
                        break;
                }
            }
        }
    }
}

void chjiggygamenew_drawPicturebox(ActorMarker *marker, Gfx **gfx) {
    void *seg = picturebox_getSegment(marker);

    if (seg != NULL) {
        gSPSegment((*gfx)++, 0x04, osVirtualToPhysical(seg));
        func_80101870(actorList_getFromMarker(marker), gfx);
    }
}
