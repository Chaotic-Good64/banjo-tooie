#include "common.h"
#include "gameflags.h"

typedef struct {
    f32 x;
    f32 y;
} Struct_chevilspirit_vec2;

typedef struct {
    s32 unk0;
    s32 unk4;
    s16 unk8;
    s16 unkA;
    ActorMarker *unkC[12];
    s16 unk3C[2];
    u8 unk40[1];
} Struct_chevilspirit_mem;

typedef struct {
    ActorMarker *unk0;
    s32 unk4;
    s32 unk8_1 : 31;
    u32 unk8_0 : 1;
} Struct_chevilspirit_prop;

typedef struct {
    u8 pad0[0x10];
    u32 unk10_1 : 31;
    u32 unk10_0 : 1;
} Struct_chevilspirit_marker;

typedef struct {
    u8 pad0[0x18];
    f32 unk18[3];
    s32 unk24;
    f32 unk28;
    f32 unk2C;
    s32 unk30;
    f32 unk34;
    u8 pad38[0x2C];
    u32 unk64_30 : 2;
    u32 unk64_29 : 1;
    u32 unk64_27 : 2;
    u32 unk64_0 : 27;
} Struct_chevilspirit_actor;

typedef struct {
    f32 position[3];
    f32 rotation[3];
} Struct_chevilspirit_placement;

s32 _chlightfader_updateLight(s32, f32, s32);
void _gcdialogcamera_setScaledView(f32 *, f32);
void _plcamera_resetBehindCharacter(s32);
void _subaddieDll_updateMarkerTransform(Actor *);
u8 _subaddieaudioquick_newSoundSource(Actor *, f32 *);
s32 _subaddiedialog_show(ActorMarker *, u32, u32, f32 *, u32);
s32 _subaddiefade_getAlpha(Actor *);
void _subaddiefade_startFadeIn(Actor *);
void _subaddiefade_startFadeOut(Actor *);
void _subaddiefade_startFadeOutAndHold(Actor *);
void _subaddielink_init(s32 *);
void _subaddielink_setMarker(s32 *, ActorMarker *);
s32 _subaddielink_isValid(s32 *);
s32 _subaddielink_findMarker(s32 *);
Actor *_subaddielink_getActor(s32 *);
s32 _subaddiemarker_findPoints(Actor *, s32, s32, f32 *, s32);
s32 _subaddievolume_getRandomPositions(Actor *, f32 (*)[3], s32, s32, s32 *);
void _susubgame_init(Actor *, void *, s32);
void _susubgame_setViewBounds(void *, f32 *);
s32 _susubgame_handleDialogCamera(Actor *, void *, s32, s32);
void _susubgame_stopCameras(Actor *, void *);
void _susubgame_switchPlayerToUcam(Actor *, void *, s32, s32, s32);
f32 activePlayer_getYaw(void);
Actor *actorList_getFromMarker(ActorMarker *);
Actor *actorList_getLast(s32 *);
Actor *actorList_getNext(s32 *);
void *actor_getAdditionalMem(Actor *, u32);
void actor_mark_delete(Actor *);
void *asset_load(s32);
u32 character_getActiveIndex(void);
void character_getCoords(s32, f32 *);
s32 controller_getSideButtonFrames(s32, s32);
void draw_2D_Image(Gfx **, void *, s32, s32 *);
s32 event_sendToActor(Actor *, s32, s32);
s32 flag_getValue(s32);
void flag_setValueFalse(s32);
void flag_setValueTrue(s32);
s32 main_getFrameCountBits(s32);
f32 func_80013B70(f32, f32, f32);
void activePlayer_getBodyPointPosition(s32, f32 *);
s32 activePlayer_getCameraIndex();
s32 map_getActiveViewport();
void map_getViewportRect(s32, s32 *, s32 *, s32 *, s32 *);
void *func_800B53A4(s32);
void func_800B9990(Gfx **);
void particleEmitter_setAsset(void *, s32);
s32 func_800BABB8(void *, f32 *, f32 *, f32, s32 *);
s32 cube_getSize(void);
s32 *cube_getNearbyCubesWithBoundary(f32 *);
s32 mapModel_getLightingType();
u32 func_800C07F4(void);
void sfxsource_setVolume(u8, s32);
void sfxsource_play(u8);
int sfxsource_isPlaying(u8);
u8 sfxsource_playSoundList(u8, f32 *, s16 *);
void light_free(s32);
void light_setNearFar(s32, f32, f32);
s32 func_800C9510();
s32 gctransitionDll_isMapTransitionActive();
int func_800DB9B0(void);
void draw_setAlphaCompare(s32);
void draw_setScale(f32);
void draw_setAlpha(s32);
Struct_chevilspirit_prop *cube_getProps(s32);
Struct_chevilspirit_prop *cube_getPropsEnd(s32);
s32 map_hasSectionFlag(s32);
s32 actor_getDrawListIndex();
void ml_getAnglesBetween(f32 *, f32 *, f32 *);
s32 ml_lerpColor(u32 *, s32 *, s32 *, f32);
f32 func_800F3780(f32, Struct_chevilspirit_vec2 *, s16);
s32 character_getCameraIndex(s32);
s32 character_isUncontrolled(u32);
s32 character_isControlsLocked(u32);
void character_setControlState(s32, s32);
void event_getVector(f32 *);
s32 event_setFloatArg(f32);
f32 event_getFloatArg();
void actor_preDraw(Actor *);
s32 actor_sendOnscreenEvent(Actor *);
void *actor_drawModelWithCallback(Actor *, s32 (*)(Actor *));
void func_80102424(Actor *, s32);
void actor_setRandomIdealYaw(Actor *, f32, f32, f32);
void func_80102BF8(Actor *, f32, f32, f32);
s32 func_80103140(Actor *, u32, u16);
void actor_getCenterPosition(Actor *, f32 *);
s32 actorList_isMarkerValid(ActorMarker *);
s32 actor_hasStorageState(Actor *);
int actor_spawnStorageParticles(Actor *, s16 *);
void actor_setDrawListMask(Actor *, u32);
s32 player_isCachedWithinRange(f32 *, s32);
f32 func_8010CD28(Actor *);
s16 player_hasTarget(void);
void player_getCachedCoords(f32 *);
void camera_getPositionRotation(s32, f32 *, f32 *);
void *camera_getPlayerCamera(s32);
void camera_turnTowards(void *, f32 *);
s32 game_isBottlesRevenge(void);
s32 light_createNew(void);
void light_setColors(s32, u32 *);
void light_setPosition(s32, f32 *);
s32 map_getCurrent(void);
f32 ml_cos2f();
void ml_getdiff_vec3f(f32 *, f32 *, f32 *);
f32 ml_map_f(f32, f32, f32, f32, f32);
f32 ml_normalizeAngle_f(f32);
f32 ml_quotient_fractional_f(f32, f32);
f32 ml_sin2f(f32);
void ml_translateAngleDist_3D(f32 *, f32, f32, f32);
void ml_vec3f_add(f32 *, f32 *);
void ml_vec3f_apply_scale(f32 *, f32);
void ml_vec3f_copy(f32 *, f32 *);
f32 ml_vec3f_distance_sq(f32 *, f32 *);
void particleEmitter_emitN(void *, s32);
f32 rand_fBounded(f32, f32);
s32 rand_iBounded(s32, s32);
void sfxSource_setunk43_7ByIndex(u8, s32);
s32 sfxsource_freeSfxsourceByIndex(u8);
void sfxsource_setPitch(u8, f32);
f32 sqrtf(f32);
f32 time_getDelta(void);
s32 timer_reachedZero(f32 *);
s32 timer_reachedZero_dupe(f32 *);

s32 chevilspirit_isSpiritAllowed(Actor *actor);
void chevilspirit_followPlayer(Actor *actor);
void chevilspirit_findNearbyLink(Actor *actor);
void chevilspirit_playSound(Actor *actor, s16 *arg1);
s32 chevilspirit_releaseLink(Actor *actor, s32 arg1);
s32 chevilspirit_validateLink(Actor *actor);
s32 chevilspirit_isPlayerAvailable(Actor *actor);
void chevilspirit_approachLinkedActor(Actor *actor);
s32 chevilspirit_checkLinkDistance(Actor *actor);
s32 chevilspirit_selectNearbyActor(Actor *actor);
void chevilspirit_followLinkedActor(Actor *actor);
void chevilspirit_returnToPlayer(Actor *actor);
void chevilspirit_updateLight(Actor *actor);
void chevilspirit_freeFinishedSound(Actor *actor);
void chevilspirit_handleDialogueEvent(Actor *actor, s32 text, s32 arg2);
void func_80802024_chevilspirit(Actor *actor, s32 arg1, s32 arg2);
void chevilspirit_initFromSpawn(Actor *actor);
void chevilspirit_drawCompass(Actor *actor, Gfx **gfx);
void chevilspirit_drawSelectionCursor(Actor *actor, Gfx **gfx, s32 *arg2);
void chevilspirit_drawActorMarker(Actor *actor, Gfx **gfx, s32 *arg2, f32 *arg3, Actor *other, f32 arg5, u8 *color);
void chevilspirit_drawCompassMarker(Actor *actor, Gfx **gfx, s32 *arg2, s16 *arg3, u8 *color);
s32 chevilspirit_linkActor(Actor *actor, ActorMarker *marker, s32 arg2);
void chevilspirit_easeToTarget(Actor *actor);
void chevilspirit_updateLinkedTarget(Actor *actor);
s32 chevilspirit_moveTowardTarget(Actor *actor, f32 arg1);
void chevilspirit_spawnActorParticles(Actor *actor, Actor *other, s32 arg2);

extern f32 D_808021D0_chevilspirit[];
extern s16 D_808021E0_chevilspirit[];
extern s16 D_808021EC_chevilspirit[];
extern ActorData D_80802270_chevilspirit;
extern s16 D_808022B8_chevilspirit[];
extern s16 D_808022C8_chevilspirit[];
extern u8 D_808022D4_chevilspirit[];
extern u8 D_808022D8_chevilspirit[];
extern u8 D_808022DC_chevilspirit[];
extern u16 D_808022E0_chevilspirit[1];
extern u16 D_808022E4_chevilspirit[2];
extern s16 D_808022E8_chevilspirit[];
extern s32 D_808022F4_chevilspirit[];
extern s32 D_80802320_chevilspirit[];
extern s32 D_8080232C_chevilspirit[];
extern Struct_chevilspirit_vec2 D_80802338_chevilspirit[];
extern s16 D_80802350_chevilspirit[];

ActorData* chevilspirit_getActorData()
{
    return &D_80802270_chevilspirit;
}

void chevilspirit_init(Actor *actor) {
    Struct_chevilspirit_mem *mem = actor_getAdditionalMem(actor, 0);
    Struct_chevilspirit_actor *data = (Struct_chevilspirit_actor *)actor;

    if (chevilspirit_isSpiritAllowed(actor)) {
        _subaddieDll_updateMarkerTransform(actor);
        actor_setDrawListMask(actor, 9);
    }
    chevilspirit_followPlayer(actor);
    ml_vec3f_copy(actor->position, data->unk18);
    actor->unk58 = rand_fBounded(5.0f, 8.0f);
    _subaddielink_init(&mem->unk0);
    data->unk24 = 0;
    if (map_hasSectionFlag(0x10)) {
        if ((map_getCurrent() == 0x141) && !flag_getValue(FLAG_038_UNK)) {
            func_80102424(actor, 2);
            actor->unk58 = 3.0f;
        } else {
            func_80102424(actor, 3);
            actor->unk58 = 2.0f;
        }
    }
}

void chevilspirit_update(Actor *actor) {
    Struct_chevilspirit_mem *mem = actor_getAdditionalMem(actor, 0);
    s32 ready;
    Struct_chevilspirit_actor *data = (Struct_chevilspirit_actor *)actor;

    switch (actor->unk70_10) {
        case 1:
            chevilspirit_followPlayer(actor);
            chevilspirit_findNearbyLink(actor);
            break;
        case 2:
            chevilspirit_followPlayer(actor);
            if (func_800DB9B0()) {
                flag_setValueTrue(FLAG_038_UNK);
                _subaddiedialog_show(actor->marker, 0x15CA, 0x44, NULL, 0xBB);
                func_80102424(actor, 3);
            }
            break;
        case 3:
            chevilspirit_followPlayer(actor);
            if (timer_reachedZero(&actor->unk58)) {
                if (data->unk24 != 0) {
                    data->unk24 = _chlightfader_updateLight(data->unk24, 1.0f, 2);
                }
                chevilspirit_playSound(actor, D_808022B8_chevilspirit);
                _subaddiefade_startFadeOut(actor);
                actor_setDrawListMask(actor, 0xC);
                func_80102424(actor, 4);
                flag_setValueFalse(FLAG2_6A7_UNK);
            }
            break;
        case 4:
            actor_spawnStorageParticles(actor, mem->unk3C);
            break;
        case 5:
            if (func_800C9510()) {
                chevilspirit_releaseLink(actor, 0);
            } else if (!chevilspirit_validateLink(actor) || !chevilspirit_isPlayerAvailable(actor)) {
                func_80102424(actor, 8);
            } else {
                chevilspirit_approachLinkedActor(actor);
            }
            break;
        case 6:
            camera_turnTowards(camera_getPlayerCamera(activePlayer_getCameraIndex()), actor->position);
            if (func_800C9510()) {
                chevilspirit_releaseLink(actor, 0);
            } else if (!chevilspirit_validateLink(actor)) {
                func_80102424(actor, 7);
                data->unk28 = 1.5f;
            } else if (!chevilspirit_isPlayerAvailable(actor) && chevilspirit_releaseLink(actor, 3)) {
                chevilspirit_playSound(actor, D_808021EC_chevilspirit);
                func_80102424(actor, 8);
                data->unk28 = 1.5f;
            } else if (!chevilspirit_checkLinkDistance(actor)) {
                chevilspirit_playSound(actor, D_808021EC_chevilspirit);
                func_80102424(actor, 8);
                data->unk28 = 1.5f;
            } else {
                chevilspirit_selectNearbyActor(actor);
                chevilspirit_followLinkedActor(actor);
            }
            break;
        case 7:
            if (!main_getFrameCountBits(7)) {
                actor_setRandomIdealYaw(actor, actor->unk54, 40.0f, 60.0f);
            }
            func_80102BF8(actor, 0.2f, 15.0f, 1200.0f);
            if (timer_reachedZero(&data->unk28)) {
                chevilspirit_playSound(actor, D_808021EC_chevilspirit);
                func_80102424(actor, 8);
            }
            chevilspirit_findNearbyLink(actor);
            break;
        case 8:
            chevilspirit_returnToPlayer(actor);
            chevilspirit_findNearbyLink(actor);
            break;
        case 10:
            actor_spawnStorageParticles(actor, mem->unk3C);
            if (!_subaddiefade_getAlpha(actor)) {
                chevilspirit_playSound(actor, D_808022C8_chevilspirit);
                func_80103140(actor, 0x90F, actor->marker->unk16);
                func_80102424(actor, 11);
                _subaddiefade_startFadeIn(actor);
            }
            break;
        case 11:
            actor_spawnStorageParticles(actor, mem->unk3C);
            if (_subaddiefade_getAlpha(actor) == 0xFF) {
                func_80102424(actor, 12);
                _subaddiedialog_show(actor->marker, 0x15CB, 6, actor->position, 0xBB);
            }
            break;
        case 13:
            ready = timer_reachedZero_dupe(&actor->unk58);
            if (player_hasTarget()) {
                actor->unk54 = func_8010CD28(actor);
                func_80102BF8(actor, 0.2f, 15.0f, 1200.0f);
            }
            if (ready && player_isCachedWithinRange(actor->position, 500)) {
                _subaddiedialog_show(actor->marker, rand_iBounded(0, 4) + 0x15C6, 0x44, actor->position, 0xBB);
                func_80102424(actor, 14);
            }
            break;
        case 14:
            if (player_hasTarget()) {
                actor->unk54 = func_8010CD28(actor);
                func_80102BF8(actor, 0.2f, 15.0f, 1200.0f);
            }
            break;
    }
    chevilspirit_updateLight(actor);
    chevilspirit_freeFinishedSound(actor);
}

void chevilspirit_freeLight(Struct_chevilspirit_actor *actor) {
    if (actor->unk24 != 0) {
        light_free(actor->unk24);
        actor->unk24 = 0;
    }
}

s32 chevilspirit_eventHandler(Actor *actor, s32 event, s32 arg2) {
    Struct_chevilspirit_mem *mem = actor_getAdditionalMem(actor, 0);

    switch (event) {
        case 0x2E:
            chevilspirit_handleDialogueEvent(actor, ((s16 *)&arg2)[0], ((s16 *)&arg2)[1]);
            break;
        case 0x2F:
            func_80802024_chevilspirit(actor, ((s16 *)&arg2)[0], ((s16 *)&arg2)[1]);
            break;
        case 0x95:
            chevilspirit_initFromSpawn(actor);
            break;
        case 0x1F:
            actor_preDraw(actor);
            break;
        case 0x57:
            return _susubgame_handleDialogCamera(actor, mem->unk40, arg2 & 0xFFFF, (u32)(arg2 & 0xFFFF0000) >> 0x10);
        case 0x52:
            _gcdialogcamera_setScaledView(D_808021D0_chevilspirit, actor->scale);
            break;
        default:
            return 0;
    }
    return 1;
}

void chevilspirit_drawByList(Actor *actor, Gfx **gfx) {
    s32 visible;

    switch (actor_getDrawListIndex()) {
        case 0:
        case 2:
            visible = ((Struct_chevilspirit_marker *)actor->marker)->unk10_0;
            ((Struct_chevilspirit_marker *)actor->marker)->unk10_0 = FALSE;
            actor_drawModelWithCallback(actor, actor_sendOnscreenEvent);
            ((Struct_chevilspirit_marker *)actor->marker)->unk10_0 = visible;
            break;
        case 3:
            chevilspirit_drawCompass(actor, gfx);
            break;
    }
}

void chevilspirit_drawCompass(Actor *actor, Gfx **gfx) {
    s32 spA4;
    s32 spA0;
    s32 sp9C;
    s32 sp98;
    s32 sp94;
    Actor *selected;
    s32 sp88[2];
    f32 sp7C[3];
    f32 sp70[3];
    f32 sp64[3];
    Actor *other;
    Struct_chevilspirit_mem *mem = actor_getAdditionalMem(actor, 0);
    s32 index;
    ActorMarker *marker;
    Actor *linked;
    s32 pad;

    if (func_800DB9B0()) {
        return;
    }
    index = character_getActiveIndex();
    character_getCoords(index, sp7C);
    camera_getPositionRotation(character_getCameraIndex(index), sp70, sp64);
    map_getViewportRect(map_getActiveViewport(), &spA4, &spA0, &sp9C, &sp98);
    sp88[0] = (sp9C + spA4 - 0x19) << 2;
    sp88[1] = (sp98 + spA0 - 0x15) << 2;
    draw_setScale(1.5f);
    draw_setAlpha((actor->alpha * 0x60) >> 8);
    draw_setAlphaCompare(1);
    draw_2D_Image(gfx, asset_load(0xB81), 0, sp88);
    func_800B9990(gfx);
    chevilspirit_drawSelectionCursor(actor, gfx, sp88);
    selected = NULL;
    if (mem->unk8 >= 2) {
        marker = mem->unkC[mem->unkA];
        if (marker != NULL && actorList_isMarkerValid(marker)) {
            selected = actorList_getFromMarker(marker);
        }
    }
    for (other = actorList_getLast(&sp94); other != NULL; other = actorList_getNext(&sp94)) {
        if (other->unk64_24) {
            chevilspirit_drawActorMarker(actor, gfx, sp88, sp7C, other, sp64[1], (selected == other) ? D_808022D8_chevilspirit : D_808022DC_chevilspirit);
        }
    }
    linked = _subaddielink_getActor(&mem->unk0);
    if (linked != NULL) {
        chevilspirit_drawActorMarker(actor, gfx, sp88, sp7C, linked, sp64[1], D_808022DC_chevilspirit);
    }
    chevilspirit_drawActorMarker(actor, gfx, sp88, sp7C, actor, sp64[1], D_808022D4_chevilspirit);
    gDPPipeSync((*gfx)++);
    gDPSetCycleType((*gfx)++, G_CYC_2CYCLE);
}

void chevilspirit_drawActorMarker(Actor *actor, Gfx **gfx, s32 *arg2, f32 *arg3, Actor *other, f32 arg5, u8 *color) {
    f32 sp34[3];
    f32 distance;
    f32 angle;
    s16 sp28[2];

    ml_getdiff_vec3f(sp34, arg3, other->position);
    sp34[1] = 0.0f;
    distance = sp34[0] * sp34[0] + sp34[2] * sp34[2];
    if (distance >= 4000000.0f) {
        return;
    }
    distance = sqrtf(distance);
    angle = func_80013B70(sp34[0], sp34[2], distance) - arg5;
    angle = ml_normalizeAngle_f(angle);
    color[3] = ml_map_f(distance, 1600.0f, 2000.0f, 255.0f, 0.0f);
    if (color[3] != 0) {
        distance *= 0.025f;
        sp28[0] = -ml_sin2f(angle) * distance;
        sp28[1] = -ml_cos2f() * distance;
        chevilspirit_drawCompassMarker(actor, gfx, arg2, sp28, color);
    }
}

void chevilspirit_drawCompassMarker(Actor *actor, Gfx **gfx, s32 *arg2, s16 *arg3, u8 *color) {
    s32 x;
    s32 y;
    s32 alpha;

    x = (arg2[0] + arg3[0]) & 0xFFFC;
    y = (arg2[1] + arg3[1]) & 0xFFFC;
    gDPPipeSync((*gfx)++);
    alpha = (color[3] * actor->alpha) >> 8;
    gDPSetFogColor((*gfx)++, color[0] >> 2, color[1] >> 2, color[2] >> 2, (alpha >> 1) + (alpha >> 2));
    gSPTextureRectangle((*gfx)++, x - 8, y - 8, x + 8, y + 8, 0, 0, 0, 0x100, 0x100);
    gDPPipeSync((*gfx)++);
    gDPSetFogColor((*gfx)++, color[0], color[1], color[2], alpha);
    gSPTextureRectangle((*gfx)++, x - 4, y - 4, x + 4, y + 4, 0, 0, 0, 0x100, 0x100);
}

void chevilspirit_drawSelectionCursor(Actor *actor, Gfx **gfx, s32 *arg2)
{
  s32 x;
  s32 y;
  if (((actor->unk70_10 != 1) && (actor->unk70_10 != 2)) && (actor->unk70_10 != 3))
  {
    x = arg2[0] & (~3);
    y = arg2[1] & (~3);
    gDPPipeSync((*gfx)++);
    gDPSetFogColor((*gfx)++, 0xFF, 0xFF, 0xFF, (actor->alpha * 0x80) >> 8);
    gSPTextureRectangle((*gfx)++, x - 4, y, x + 8, y + 4, 0, 0, 0, 0x100, 0x100);
    gSPTextureRectangle((*gfx)++, x, y - 4, x + 4, y + 8, 0, 0, 0, 0x100, 0x100);
  }
}

s32 chevilspirit_isSpiritAllowed(Actor *actor) {
    s32 i;
    s32 map = map_getCurrent();

    if (!game_isBottlesRevenge()) {
        return FALSE;
    }
    for (i = 0; i < 1; i++) {
        if (map == D_808022E0_chevilspirit[i]) {
            return FALSE;
        }
    }
    return TRUE;
}

s32 chevilspirit_isMapExcluded(Actor *actor) {
    s32 map = map_getCurrent();
    s32 i;

    for (i = 0; i < 2; i++) {
        if (map == D_808022E4_chevilspirit[i]) {
            return TRUE;
        }
    }
    return FALSE;
}

ActorMarker *chevilspirit_findNearbyActor(Actor *actor, s32 arg1) {
    s32 *cube;
    Struct_chevilspirit_prop *prop;
    Struct_chevilspirit_prop *end;
    Actor *other;
    Actor *closest;
    f32 distance;
    f32 sp7C[3];
    f32 closestDistance;
    ActorMarker *marker;
    ActorMarker *temp;
    s32 i;
    s32 j;
    Struct_chevilspirit_mem *mem = actor_getAdditionalMem(actor, 0);

    player_getCachedCoords(sp7C);
    closest = NULL;
    closestDistance = 3.402823466e+38f;
    cube = cube_getNearbyCubesWithBoundary(sp7C);
    mem->unk8 = 0;
    for (; *cube != 0; cube++) {
        prop = cube_getProps(*cube);
        end = cube_getPropsEnd(*cube);
        for (; prop < end; prop++) {
            if (prop->unk8_0) {
                marker = prop->unk0;
                if (marker->unk18_16) {
                    other = actorList_getFromMarker(marker);
                    if (other->unk64_24 && !actor_hasStorageState(other)) {
                        distance = ml_vec3f_distance_sq(sp7C, other->position);
                        if (distance < cube_getSize() * cube_getSize()) {
                            if (distance < closestDistance) {
                                closest = other;
                                closestDistance = distance;
                            }
                            if (arg1) {
                                mem->unkC[mem->unk8] = marker;
                                mem->unk8++;
                            }
                        }
                    }
                }
            }
        }
    }
    if (arg1) {
        for (i = 1; i < mem->unk8; i++) {
            j = i;
            while (j > 0 && (s32)mem->unkC[j]->unk18_5 < (s32)mem->unkC[j - 1]->unk18_5) {
                temp = mem->unkC[j];
                mem->unkC[j] = mem->unkC[j - 1];
                mem->unkC[j - 1] = temp;
                j--;
            }
        }
    }
    return (closest != NULL) ? closest->marker : NULL;
}

void chevilspirit_findNearbyLink(Actor *actor) {
    ActorMarker *marker;

    if ((main_getFrameCountBits(3) == 0) && (gctransitionDll_isMapTransitionActive() == 0) && (chevilspirit_isPlayerAvailable(actor) != 0)) {
        marker = chevilspirit_findNearbyActor(actor, 0);
        if ((marker != NULL) && (chevilspirit_linkActor(actor, marker, 0) != 0)) {
            func_80102424(actor, 5);
        }
    }
}

void chevilspirit_followPlayer(Actor *actor) {
    Struct_chevilspirit_actor *data = (Struct_chevilspirit_actor *)actor;

    activePlayer_getBodyPointPosition(5, data->unk18);
    data->unk18[1] += 100.0f;
    actor->unk54 = activePlayer_getYaw();
    chevilspirit_easeToTarget(actor);
}

void chevilspirit_followLinkedActor(Actor *actor) {
    if (_subaddielink_getActor(actor_getAdditionalMem(actor, 0)) != 0) {
        chevilspirit_updateLinkedTarget(actor);
        chevilspirit_easeToTarget(actor);
    }
}

void chevilspirit_easeToTarget(Actor *actor) {
    Struct_chevilspirit_actor *data = (Struct_chevilspirit_actor *)actor;

    actor->position[0] += 0.3f * (data->unk18[0] - actor->position[0]);
    actor->position[1] += 0.3f * (data->unk18[1] - actor->position[1]);
    actor->position[2] += 0.3f * (data->unk18[2] - actor->position[2]);
    func_80102BF8(actor, 0.2f, 15.0f, 1200.0f);
}

void chevilspirit_updateLinkedTarget(Actor *actor) {
    Actor *linked = _subaddielink_getActor(actor_getAdditionalMem(actor, 0));

    event_setFloatArg(func_8010CD28(actor));
    if (event_sendToActor(linked, 0x97, 0) <= 0) {
        ml_vec3f_copy(actor->actorDataf, linked->position);
        actor->actorDataf[1] += linked->scale * (u32)linked->unk6A + actor->actorDataf[5];
    } else {
        event_getVector(actor->actorDataf);
        ml_vec3f_apply_scale(actor->actorDataf, linked->scale);
        ml_vec3f_add(actor->actorDataf, linked->position);
    }
    actor->unk54 = event_getFloatArg();
}

void chevilspirit_returnToPlayer(Actor *actor) {
    Struct_chevilspirit_actor *data = (Struct_chevilspirit_actor *)actor;

    activePlayer_getBodyPointPosition(5, data->unk18);
    data->unk18[1] += 100.0f;
    if (chevilspirit_moveTowardTarget(actor, 25.0f)) {
        chevilspirit_playSound(actor, D_808022E8_chevilspirit);
        func_80102424(actor, 1);
    }
}

void chevilspirit_approachLinkedActor(Actor *actor) {
    chevilspirit_updateLinkedTarget(actor);
    if (chevilspirit_moveTowardTarget(actor, 100.0f) != 0) {
        func_80102424(actor, 6);
    }
}

s32 chevilspirit_moveTowardTarget(Actor *actor, f32 arg1) {
    f32 sp20[2];

    if (ml_vec3f_distance_sq(actor->position, actor->actorDataf) < arg1 * arg1) {
        return TRUE;
    }
    ml_getAnglesBetween(actor->position, actor->actorDataf, sp20);
    ml_translateAngleDist_3D(actor->position, sp20[0], sp20[1], arg1);
    actor->unk54 = sp20[1];
    func_80102BF8(actor, 0.2f, 15.0f, 1200.0f);
    return FALSE;
}

s32 chevilspirit_selectNearbyActor(Actor *actor) {
    Struct_chevilspirit_mem *mem = actor_getAdditionalMem(actor, 0);
    Actor *linked;
    ActorMarker *marker;
    s32 i;
    s32 index;

    chevilspirit_findNearbyActor(actor, 1);
    linked = _subaddielink_getActor(actor_getAdditionalMem(actor, 0));
    marker = (linked != NULL) ? linked->marker : NULL;
    if (linked == NULL) {
        _subaddielink_init(actor_getAdditionalMem(actor, 0));
    }
    if (mem->unk8 >= 2) {
        index = mem->unkA;
        while (index >= mem->unk8 || marker == mem->unkC[index]) {
            if (index >= mem->unk8) {
                index = 0;
            }
            if (marker == mem->unkC[index]) {
                index++;
            }
        }
        mem->unkA = index;
    }
    if (controller_getSideButtonFrames(1, 2) == 1 && mem->unk8 >= 2) {
        chevilspirit_linkActor(actor, mem->unkC[mem->unkA], 0);
        mem->unkA++;
        return TRUE;
    }
    for (i = 0; i < mem->unk8; i++) {
        if (marker == mem->unkC[i]) {
            continue;
        }
        if (i == mem->unkA) {
            chevilspirit_spawnActorParticles(actor, actorList_getFromMarker(mem->unkC[i]), 0x9DE);
        }
    }
    return FALSE;
}

s32 chevilspirit_validateLink(Actor *actor) {
    Actor *linked;

    if (_subaddielink_isValid(actor_getAdditionalMem(actor, 0)) == 0) {
        return 0;
    }
    linked = _subaddielink_getActor(actor_getAdditionalMem(actor, 0));
    if (!linked->unk64_24) {
        linked->unk64_29 = FALSE;
        _subaddielink_init(actor_getAdditionalMem(actor, 0));
        event_sendToActor(linked, 2, 0);
        return 0;
    }
    return 1;
}

s32 chevilspirit_checkLinkDistance(Actor *actor) {
    Actor *linked = _subaddielink_getActor(actor_getAdditionalMem(actor, 0));
    f32 sp20[3];

    player_getCachedCoords(sp20);
    if (ml_vec3f_distance_sq(sp20, linked->position) > (cube_getSize() + 300.0f) * (cube_getSize() + 300.0f)) {
        return chevilspirit_releaseLink(actor, 1);
    }
    return TRUE;
}

s32 chevilspirit_linkActor(Actor *actor, ActorMarker *marker, s32 arg2) {
    Struct_chevilspirit_actor *data = (Struct_chevilspirit_actor *)actor;
    Actor *other = actorList_getFromMarker(marker);
    Struct_chevilspirit_mem *mem = actor_getAdditionalMem(actor, 0);

    if (mem->unk0 == (s32)marker) {
        return TRUE;
    }
    if (!chevilspirit_releaseLink(actor, 2)) {
        return FALSE;
    }
    _subaddielink_setMarker(actor_getAdditionalMem(actor, 0), marker);
    data->unk2C = 0.0f;
    data->unk30 = 0;
    ((Struct_chevilspirit_actor *)other)->unk64_29 = TRUE;
    ((Struct_chevilspirit_actor *)other)->unk64_27 = 1;
    if (arg2 == 0) {
        chevilspirit_playSound(actor, D_808021E0_chevilspirit);
    }
    event_sendToActor(other, 1, 0);
    return TRUE;
}

s32 chevilspirit_releaseLink(Actor *actor, s32 arg1) {
    Actor *linked;

    if (chevilspirit_validateLink(actor)) {
        linked = _subaddielink_getActor(actor_getAdditionalMem(actor, 0));
        if (event_sendToActor(linked, 0x46, arg1) > 0) {
            return FALSE;
        }
        linked->unk64_29 = FALSE;
        event_sendToActor(linked, 2, 0);
        _subaddielink_init(actor_getAdditionalMem(actor, 0));
    }
    return TRUE;
}

void chevilspirit_spawnActorParticles(Actor *actor, Actor *other, s32 arg2) {
    f32 sp4C[15][3];
    s32 index = other->marker->unk12_1 & 3;
    s32 count;
    s32 i;
    void *emitter;

    if (index == main_getFrameCountBits(3)) {
        count = _subaddievolume_getRandomPositions(other, sp4C, 1, 15, (s32 *)&actor->actorData[6]);
        if (count > 0) {
            emitter = func_800B53A4(count);
            particleEmitter_setAsset(emitter, arg2);
            func_800BABB8(emitter, NULL, NULL, 1.0f, D_808022F4_chevilspirit);
            for (i = 0; i < count; i++) {
                func_800BABB8(emitter, sp4C[i], NULL, 1.0f, NULL);
                particleEmitter_emitN(emitter, 1);
            }
        }
    }
}

void chevilspirit_initFromSpawn(Actor *actor) {
    Struct_chevilspirit_mem *mem = actor_getAdditionalMem(actor, 0);
    Struct_chevilspirit_placement sp3C;
    Struct_chevilspirit_actor *data = (Struct_chevilspirit_actor *)actor;

    _susubgame_init(actor, mem->unk40, 0);
    _susubgame_setViewBounds(mem->unk40, D_808021D0_chevilspirit);
    if (!_subaddielink_findMarker(actor_getAdditionalMem(actor, 0)) && actor->unk70_10 != 1 && actor->unk70_10 != 2 && actor->unk70_10 != 3) {
        func_80102424(actor, 8);
    }
    if (map_getCurrent() == 0xAF) {
        _subaddiemarker_findPoints(actor, 0x154, 0x32, sp3C.position, 1);
        if (!game_isBottlesRevenge()) {
            if (flag_getValue(FLAG_03B_PROGRESS_FINISHED_TOWER_OF_TRAGEDY)) {
                actor_mark_delete(actor);
                return;
            }
            ml_vec3f_copy(actor->position, sp3C.position);
            actor->rotation[1] = sp3C.rotation[1];
            func_80103140(actor, 0x90E, actor->marker->unk16);
            func_80102424(actor, 13);
        } else if (!flag_getValue(FLAG_0CA_SEEN_BOTTLES_REVENGE_INTRO)) {
            ml_vec3f_copy(actor->position, sp3C.position);
            actor->rotation[1] = sp3C.rotation[1];
            func_80103140(actor, 0x90E, actor->marker->unk16);
            func_80102424(actor, 9);
            character_setControlState(character_getActiveIndex(), 1);
            _susubgame_switchPlayerToUcam(actor, mem->unk40, 8, 0x20, 0);
            _subaddiedialog_show(actor->marker, 0x15C5, 6, actor->position, 0xBB);
        }
    }
    if (mapModel_getLightingType() && !chevilspirit_isMapExcluded(actor)) {
        data->unk34 = 0.0f;
        data->unk24 = light_createNew();
        light_setNearFar(data->unk24, 150.0f, 450.0f);
        chevilspirit_updateLight(actor);
    } else {
        data->unk24 = 0;
    }
}

void chevilspirit_updateLight(Actor *actor) {
    u32 sp3C[3];
    f32 sp30[3];
    Struct_chevilspirit_actor *data = (Struct_chevilspirit_actor *)actor;
    f32 sp28;

    if (data->unk24 != 0) {
        sp28 = func_800F3780(ml_quotient_fractional_f(data->unk34, 0.5f), D_80802338_chevilspirit, 3);
        actor_getCenterPosition(actor, sp30);
        ml_lerpColor(sp3C, D_80802320_chevilspirit, D_8080232C_chevilspirit, sp28);
        light_setPosition(data->unk24, sp30);
        light_setColors(data->unk24, sp3C);
        data->unk34 += time_getDelta();
    }
}

s32 chevilspirit_isPlayerAvailable(Actor *actor) {
    u32 sp1C = character_getActiveIndex();
    if (character_isUncontrolled(sp1C) != 0) return 0;
    if (character_isControlsLocked(sp1C) != 0) return 0;
    return 1;
}

void chevilspirit_handleDialogueEvent(Actor *actor, s32 text, s32 arg2) {
    Struct_chevilspirit_mem *mem = actor_getAdditionalMem(actor, 0);

    switch (text) {
    case 0x15C5:
        chevilspirit_playSound(actor, D_80802350_chevilspirit);
        func_80102424(actor, 10);
        _subaddiefade_startFadeOutAndHold(actor);
        break;
    case 0x15CB:
        func_80102424(actor, 8);
        _susubgame_stopCameras(actor, mem->unk40);
        character_setControlState(character_getActiveIndex(), 0);
        _plcamera_resetBehindCharacter(character_getActiveIndex());
        flag_setValueTrue(FLAG_0CA_SEEN_BOTTLES_REVENGE_INTRO);
        break;
    case 0x15C6:
    case 0x15C7:
    case 0x15C8:
    case 0x15C9:
        func_80102424(actor, 13);
        actor->unk58 = rand_fBounded(5.0f, 8.0f);
        break;
    }
}

void func_80802024_chevilspirit(Actor *actor, s32 arg1, s32 arg2) {
    Struct_chevilspirit_mem *mem = actor_getAdditionalMem(actor, 0);

    if ((func_800C07F4() == 0) && (arg1 == 0x15C5) && (arg2 == 1)) {
        _susubgame_switchPlayerToUcam(actor, mem->unk40, 5, 0x20, 0);
    }
}

void chevilspirit_playSound(Actor *actor, s16 *arg1) {
    if (actor->unk5F == 0) {
        actor->unk5F = _subaddieaudioquick_newSoundSource(actor, actor->position);
        sfxSource_setunk43_7ByIndex(actor->unk5F, 3);
    }
    sfxsource_setVolume(actor->unk5F, 0x55F0);
    sfxsource_setPitch(actor->unk5F, 1.0f);
    sfxsource_playSoundList(actor->unk5F, actor->position, arg1);
    sfxsource_play(actor->unk5F);
}

void chevilspirit_freeFinishedSound(Actor *actor) {
    if (actor->unk5F != 0 && !sfxsource_isPlaying(actor->unk5F)) {
        sfxsource_freeSfxsourceByIndex(actor->unk5F);
        actor->unk5F = 0;
    }
}

