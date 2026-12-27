#include "core2/1EC3810.h"

// Where a player touched an actor in this frame.
typedef struct {
    f32 position[3];
    ActorMarker *marker;
    s32 unk10; // the collision triangle that was hit
} Struct_80132DD0_entry;

typedef struct {
    void (*unk0)(ActorMarker *, s32); // called for each marker that is hit
    s32 unk4;
    Struct_80132DD0_entry entries[8]; // one per player
} Struct_80132DD0;
extern Struct_80132DD0 D_80132DD0;

s32 mapRider_getWorldPoint(s16, s32, f32 *, f32 *, f32, s32, s32, f32 *, f32 *);
s32 mapRider_saveOffset(s16, s32, f32 *, f32 *, f32, s32, s32, s32, f32 *);
s32 actor_getCurrentVtxList(Actor *);
void map_clearPlatformRiders(void);

extern s16 D_80132DC0;
extern u16 D_80132DC2;

extern s32 D_80127EF0;
extern s32 D_80127EF4;
extern s32 D_80127EF8;
extern s16 D_80132DCA;
extern s16 D_80132DCC;

void map_drawWorld(s32 arg0, s32 arg1)
{
    GraphicsBuffers* buf;

    buf = graphics_getGraphicsBuffer();
    if (D_80132DCC == 0)
    {
        coords_setProjection(buf);
        return;
    }
    mapModel_updateSections();
    sky_draw(buf, arg0); //Draw Skybox
    coords_setProjection(buf);
    mapFog_update(buf);
    mapMirror_startCapture(buf);
    mapModel_drawPrimarySection(buf); //Draw World
    cube_draw(buf);
    actor_drawProps(1, buf); //Draw solid actors
    actor_drawProps(5, buf); //Draw Shadows
    character_drawAll(buf); //Draw Banjo
    actor_drawProps(0, buf); //Draw Actors
    partEmitMgr_drawLayerFour(buf);
    if (mapModel_isDrawn() != 0) {
        mapModel_drawSecondarySection(buf); //Transparent Textures
    }
    graphics_drawWeather();
    character_drawPlayersByDistance(buf);
    actor_drawProps(2, buf);
    partEmitMgr_drawLayerZero(buf); //Particles
    mapMirror_draw(buf);
    actor_drawProps(6, buf);
    if (D_80127EF4 != 0) {
        _sufade_drawColors(buf);
    }
    gcbound_draw(buf, arg0);
    character_drawFirstPersonView();
}

// Get World Section
MapId map_getCurrent(void) 
{
    return D_80132DC2;
}

extern s32 D_80132DC4;

s32 map_hasSectionFlag(s32 arg0) {
    return _gcsectionDll_hasSectionFlag(D_80132DC4, arg0);
}

extern s16 D_80132DC8;

s32 map_getReturnMap(void) {
    return (s32) D_80132DC8;
}

s32 map_getUpdateState(void) {
    return D_80132DC0;
}

void map_freeWorld()
{
    _gsworldDll_free(&D_80132DC0);
}


void map_loadWorld(s32 arg0, s32 arg1, s32 arg2) {
    _cothemedll_loadMapSong();
    func_800DBB5C();
    mapModel_load(arg0);
    sky_load(arg0);
    _gsworldDll_load(&D_80132DC0, arg0, arg1, arg2);
}

void map_loadWorldFile()
{
    _gsworldDll_loadWorldFile(&D_80132DC0);
}


void map_setUpdateState(s32 arg0) {
    _gsworldDll_setUpdateState(&D_80132DC0, arg0);
}

s32 map_update(void)
{
    cooldown_addFrame();
    spline_updateTimer();
    hud_updateItemSlots();
    if (func_800A8184() != 4)
    {
        graphics_updateWeather();
    }
    if (D_80132DCA == 0)
    {
        return 1;
    }
    
    func_800FFBE4();
    idBounce_updateFirst();
    if (D_80127EF8 != 0)
    {
        _idworld_update();
    }
    map_updatePlatformRiders();
    sfxsource_updatePools();
    idBounce_updateSecond();
    character_updateAll();
    mapModel_updateActiveSections();
    pem_updateEmitterSlots();
    anim_updateCache();
    camShake_update();
    gcbound_update();
    meter_updateAir();
    meter_updateAll();
    hud_updateItems();
    if (map_getUpdateState() == 2)
    {
        player_updateHealthHud();
        itemscore_timeScores_update();
    }
    collisions_updateColorFade();
    if (D_80127EF0 != 0)
    {
        _sulights_update();
    }
    func_800BFCC4(1);
    heap_resetDefragGuard();
    func_800D6E54(1);
    func_800ABA9C();
    sky_update();
    partEmitMgr_updateAll();
    modelRender_updateTextureAnims();
    func_800E8A68();
    ncbaspline_resetTextSoundEvent();
    func_800C0438();
    func_800FFD10(1);
    gccubesearch_update();
    vtxList_freeStaleBuffers();
    vtxList_updateResourceTimers();
    func_800FFBEC();
    mapModel_updateLighting();
    light_resetFrameChanges();
    inventory_relocatePeriodically();
    return 1;
}

void map_setUpdateEnabled(s32 arg0) {
    D_80132DCA = (s16) arg0;
}

s16 map_isUpdateEnabled(void) {
    return D_80132DCA;
}

extern s16 D_80132DCC;

void func_800EA34C(s32 arg0) {
    D_80132DCC = (s16) arg0;
}

s16 map_isDrawEnabled(void) {
    return D_80132DCC;
}

extern u16 D_80132DCE;

u16 func_800EA364(void) {
    return D_80132DCE;
}

void func_800EA370()
{
    map_clearPlatformRiders();
}

void func_800EA390(void) {
}

void func_800EA398(void) {
}

void map_clearPlatformRiders(void) {
    s32 i;

    for (i = 0; i < 8; i++) {
        ml_vec3f_clear(D_80132DD0.entries[i].position);
        D_80132DD0.entries[i].marker = NULL;
        D_80132DD0.entries[i].unk10 = 0;
    }
}

void map_setPlatformRider(s32 player, ActorMarker *marker, f32 *position, s32 arg3) {
    ml_vec3f_copy(D_80132DD0.entries[player].position, position);
    D_80132DD0.entries[player].marker = marker;
    D_80132DD0.entries[player].unk10 = arg3;
}

void map_savePlatformRiderOffsets(void) {
    Actor *actor;
    f32 pos[3];
    s32 i;

    for (i = 0; i < 8; i++) {
        if (D_80132DD0.entries[i].marker != NULL) {
            actor = actorList_getFromMarker(D_80132DD0.entries[i].marker);
            character_getCoords(i, pos);
            mapRider_saveOffset(actor->pad80, i, actor->position, actor->rotation, actor->scale, 0, D_80132DD0.entries[i].unk10, actor_getCurrentVtxList(actor), D_80132DD0.entries[i].position);
        }
    }
}

void map_moveRidersWithPlatforms(void) {
    Actor *actor;
    f32 pos[3];
    s32 i;

    for (i = 0; i < 8; i++) {
        if (D_80132DD0.entries[i].marker != NULL) {
            actor = actorList_getFromMarker(D_80132DD0.entries[i].marker);
            character_getCoords(i, pos);
            if (mapRider_getWorldPoint(actor->pad80, i, actor->position, actor->rotation, actor->scale, 0, actor_getCurrentVtxList(actor), pos, pos)) {
                pos[1] -= 10.0f;
                character_setPendingCoords(i, pos);
            }
            D_80132DD0.entries[i].marker = NULL;
        }
    }
}

void map_setPropHitCallback(void (*arg0)(ActorMarker *, s32), s32 arg1) {
    D_80132DD0.unk0 = arg0;
    D_80132DD0.unk4 = arg1;
}

void map_clearPropHitCallback(void) {
    D_80132DD0.unk0 = NULL;
    D_80132DD0.unk4 = 0;
}

typedef struct {
    u16 unk0;
    u8 yaw;
    u8 roll;
    s16 position[3];
    u8 scale;
    u8 padB;
} ModelProp_1EC3810;

typedef struct {
    ActorMarker *marker;
    s32 unk4;
    u32 pad8_5 : 27;
    u32 unk8_4 : 1;
    u32 unk8_3 : 1;
    u32 unk8_2 : 1;
    u32 unk8_1 : 1;
    u32 unk8_0 : 1;
} ActorProp_1EC3810;

typedef union {
    ModelProp_1EC3810 model;
    ActorProp_1EC3810 actor;
} Prop_1EC3810;

typedef struct {
    s32 (*unk0)(ActorMarker *, f32 *, f32 *, f32 *, u32);
    s32 (*unk4)(ActorMarker *, f32 *, f32 *, f32, f32 *, s32, s32);
    s32 (*unk8)(ActorMarker *, f32 *, f32, f32 *, u32);
} CollisionCallbacks_1EC3810;

Prop_1EC3810 *cube_getProps(s32);
Prop_1EC3810 *cube_getPropsEnd(s32);
s16 _gsproplookup_getModelId(Prop_1EC3810 *);
void *gspropprop_getLoadedModel(s32);
void *gspropprop_loadModel(s32);
void gspropprop_resetModelUse(s32);
f32 vtxList_getRadius(void *);
s32 collision_isSegmentNearSphere(f32 *, f32, f32 *, f32 *);
s32 collision_findTransformedLineHit(s32, s32, f32 *, f32 *, f32, f32 *, f32 *, f32 *, u32);
s32 actor_isOutOfSegmentReach(Actor *, f32 *, f32 *);
s16 collision_getSourceKind(s32 *);
void actor_loadModelResources(Actor *);
void *func_80103AA0(ActorMarker *);
s32 actor_getModelVtxList(Actor *, void *);
f32 ml_vec3f_distance(f32 *, f32 *);
s32 collision_findTransformedSweep(s32, s32, f32 *, f32 *, f32, f32 *, f32 *, f32, f32 *, s32, s32);
s32 collision_findTransformedSphereHit(s32, s32, f32 *, f32 *, f32, f32 *, f32, f32 *, u32);

s32 map_findCubeLineCollision(s32 cube, f32 *arg1, f32 *arg2, f32 *arg3, u32 arg4) {
    s32 result;
    Prop_1EC3810 *prop;
    s32 pad;
    Prop_1EC3810 *end;
    void *model;
    s32 collision;
    ActorMarker *marker;
    f32 position[3];
    f32 rotation[3];
    Actor *actor;
    CollisionCallbacks_1EC3810 *callbacks;
    s32 hit;
    s32 modelId;
    f32 scale;
    s32 player;
    s32 pad2[2];

    result = 0;
    prop = cube_getProps(cube);
    end = cube_getPropsEnd(cube);
    for (; prop < end; prop++) {
        if (prop->actor.unk8_4) {
            if (!prop->actor.unk8_0) {
                if (!prop->actor.unk8_1) {
                    continue;
                }
                modelId = _gsproplookup_getModelId(prop);
                model = gspropprop_getLoadedModel(modelId);
                if (model == NULL) {
                    if (collision_getSourceKind(NULL) != 1) {
                        continue;
                    }
                    model = gspropprop_loadModel(modelId);
                    if (model == NULL) {
                        continue;
                    }
                }
                collision = modelbin_getCollisionList(model);
                if (collision != 0) {
                    prop->actor.unk8_3 = TRUE;
                    position[0] = prop->model.position[0];
                    position[1] = prop->model.position[1];
                    position[2] = prop->model.position[2];
                    rotation[0] = 0.0f;
                    rotation[1] = (f32) (u32) prop->model.yaw * 2.0f;
                    rotation[2] = (f32) (u32) prop->model.roll * 2.0f;
                    scale = (f32) (u32) prop->model.scale * 0.01f;
                    if (collision_isSegmentNearSphere(position, vtxList_getRadius(modelbin_getVtxList(model)) * scale, arg1, arg2)) {
                        hit = collision_findTransformedLineHit(collision, modelbin_getVtxList(model), position, rotation, scale, arg1, arg2, arg3, arg4);
                        if (hit != 0) {
                            result = hit;
                        }
                    }
                }
                if (model != NULL) {
                    gspropprop_resetModelUse(modelId);
                }
            } else {
                marker = prop->actor.marker;
                if (!prop->actor.unk8_3 || !marker->unk18_16) {
                    continue;
                }
                if (marker->unkC != 0 && (callbacks = ((CollisionCallbacks_1EC3810 *(*)(void)) marker->unkC)())->unk0 != NULL) {
                    hit = callbacks->unk0(marker, arg1, arg2, arg3, arg4);
                    if (hit != 0) {
                        result = hit;
                    }
                } else {
                    actor = actorList_getFromMarker(marker);
                    if (actor->unk64_17 || actor_isOutOfSegmentReach(actor, arg1, arg2)) {
                        continue;
                    }
                    if (collision_getSourceKind(NULL) == 1) {
                        actor_loadModelResources(actor);
                    }
                    model = func_80103AA0(marker);
                    if (model == NULL) {
                        continue;
                    }
                    collision = modelbin_getCollisionList(model);
                    if (collision != 0) {
                        hit = collision_findTransformedLineHit(collision, actor_getModelVtxList(actor, model), actor->position, actor->rotation, actor->scale, arg1, arg2, arg3, arg4);
                        if (hit != 0 && D_80132DD0.unk0 != NULL) {
                            D_80132DD0.unk0(marker, D_80132DD0.unk4);
                        }
                        if (hit != 0 && collision_getSourceKind(&player) == 1) {
                            marker_loadModel(marker);
                            if ((u16) actor->pad80 != 0) {
                                map_setPlatformRider(player, marker, arg2, hit);
                            }
                        }
                        if (hit != 0) {
                            result = hit;
                        }
                    }
                    if (model != NULL) {
                        func_800D62E4(marker->unk14);
                    }
                }
            }
        }
    }
    return result;
}

s32 map_findCubeSweptSphereCollision(s32 cube, f32 *arg1, f32 *arg2, f32 radius, f32 *arg4, s32 arg5, s32 arg6) {
    s32 result;
    Prop_1EC3810 *prop;
    s32 pad;
    Prop_1EC3810 *end;
    void *model;
    s32 collision;
    ActorMarker *marker;
    f32 position[3];
    f32 rotation[3];
    Actor *actor;
    CollisionCallbacks_1EC3810 *callbacks;
    s32 hit;
    s32 modelId;

    result = 0;
    prop = cube_getProps(cube);
    end = cube_getPropsEnd(cube);
    for (; prop < end; prop++) {
        if (prop->actor.unk8_4) {
            if (!prop->actor.unk8_0) {
                if (!prop->actor.unk8_1) {
                    continue;
                }
                modelId = _gsproplookup_getModelId(prop);
                model = gspropprop_getLoadedModel(modelId);
                collision = modelbin_getCollisionList(model);
                if (collision != 0) {
                    position[0] = prop->model.position[0];
                    position[1] = prop->model.position[1];
                    position[2] = prop->model.position[2];
                    rotation[0] = 0.0f;
                    rotation[1] = (f32) (u32) prop->model.yaw * 2.0f;
                    rotation[2] = (f32) (u32) prop->model.roll * 2.0f;
                    hit = collision_findTransformedSweep(collision, modelbin_getVtxList(model), position, rotation, (f32) (u32) prop->model.scale * 0.01f, arg1, arg2, radius, arg4, arg5, arg6);
                    if (hit != 0 && D_80132DD0.unk0 != NULL) {
                        D_80132DD0.unk0(prop->actor.marker, D_80132DD0.unk4);
                    }
                    if (hit != 0) {
                        result = hit;
                    }
                }
                if (model != NULL) {
                    gspropprop_resetModelUse(modelId);
                }
            } else {
                marker = prop->actor.marker;
                if (!prop->actor.unk8_3 || !marker->unk18_16) {
                    continue;
                }
                actor = actorList_getFromMarker(marker);
                if (actor->unk64_17) {
                    continue;
                }
                if (marker->unkC != 0 && (callbacks = ((CollisionCallbacks_1EC3810 *(*)(void)) marker->unkC)())->unk4 != NULL) {
                    hit = callbacks->unk4(marker, arg1, arg2, radius, arg4, arg5, arg6);
                    if (hit != 0) {
                        result = hit;
                    }
                } else {
                    actor_cacheModelBounds(actor);
                    if (ml_vec3f_distance(arg2, actor->position) - radius >= (f32) (u32) actor->unk6A * actor->scale) {
                        continue;
                    }
                    if (collision_getSourceKind(NULL) == 1) {
                        actor_loadModelResources(actor);
                    }
                    model = func_80103AA0(marker);
                    collision = modelbin_getCollisionList(model);
                    if (collision != 0) {
                        hit = collision_findTransformedSweep(collision, actor_getModelVtxList(actor, model), actor->position, actor->rotation, actor->scale, arg1, arg2, radius, arg4, arg5, arg6);
                        if (hit != 0) {
                            result = hit;
                        }
                    }
                    if (model != NULL) {
                        func_800D62E4(marker->unk14);
                    }
                }
            }
        }
    }
    return result;
}

s32 map_findCubeSphereCollision(s32 cube, f32 *arg1, f32 radius, f32 *arg3, u32 arg4) {
    s32 result;
    Prop_1EC3810 *prop;
    s32 pad;
    Prop_1EC3810 *end;
    void *model;
    s32 collision;
    ActorMarker *marker;
    f32 position[3];
    f32 rotation[3];
    Actor *actor;
    CollisionCallbacks_1EC3810 *callbacks;
    s32 hit;
    s32 pad2;

    result = 0;
    prop = cube_getProps(cube);
    end = cube_getPropsEnd(cube);
    for (; prop < end; prop++) {
        if (prop->actor.unk8_4) {
            if (!prop->actor.unk8_0) {
                if (!prop->actor.unk8_1) {
                    continue;
                }
                model = gspropprop_getLoadedModel(_gsproplookup_getModelId(prop));
                collision = modelbin_getCollisionList(model);
                if (collision != 0) {
                    position[0] = prop->model.position[0];
                    position[1] = prop->model.position[1];
                    position[2] = prop->model.position[2];
                    rotation[0] = 0.0f;
                    rotation[1] = (f32) (u32) prop->model.yaw * 2.0f;
                    rotation[2] = (f32) (u32) prop->model.roll * 2.0f;
                    hit = collision_findTransformedSphereHit(collision, modelbin_getVtxList(model), position, rotation, (f32) (u32) prop->model.scale * 0.01f, arg1, radius, arg3, arg4);
                    if (hit != 0) {
                        result = hit;
                    }
                }
            } else {
                marker = prop->actor.marker;
                if (!prop->actor.unk8_3 || !marker->unk18_16) {
                    continue;
                }
                actor = actorList_getFromMarker(marker);
                if (actor->unk64_17) {
                    continue;
                }
                if (marker->unkC != 0 && (callbacks = ((CollisionCallbacks_1EC3810 *(*)(void)) marker->unkC)())->unk8 != NULL) {
                    hit = callbacks->unk8(marker, arg1, radius, arg3, arg4);
                    if (hit != 0) {
                        result = hit;
                    }
                } else {
                    actor_cacheModelBounds(actor);
                    if (ml_vec3f_distance(arg1, actor->position) - radius >= (f32) (u32) actor->unk6A * actor->scale) {
                        continue;
                    }
                    if (collision_getSourceKind(NULL) == 1) {
                        actor_loadModelResources(actor);
                    }
                    model = func_80103AA0(marker);
                    collision = modelbin_getCollisionList(model);
                    if (collision != 0) {
                        hit = collision_findTransformedSphereHit(collision, actor_getModelVtxList(actor, model), actor->position, actor->rotation, actor->scale, arg1, radius, arg3, arg4);
                        if (hit != 0) {
                            result = hit;
                        }
                    }
                    if (model != NULL) {
                        func_800D62E4(marker->unk14);
                    }
                }
            }
        }
    }
    return result;
}

int actorMarker_canCollide(ActorMarker* arg0)
{
    if (arg0->unk18_0)
    {
        return 0;
    }
    if (!arg0->unk24_22)
    {
        return 1;
    }
    if (!game_isMultiplayer())
    {
        if (!func_800F6774(character_getActiveIndex()))
        {
            if ((arg0->unk18_16) && (actor_hasDataFlags(actorList_getFromMarker(arg0), 0x88000000)))
            {
                return 1;
            }
            return 0;
        }
    }
    return 1;
}

void marker_callCollisionCallback(ActorMarker* arg0, ActorMarker* arg1, s32 arg2)
{
    CallbackTable* temp_v0;

    if (actorMarker_canCollide(arg0) != 0)
    {
        temp_v0 = actorMarker_getCallbacks(arg0);
        if (arg0) {}
        switch (arg2)
        {
        case 0:
            if (temp_v0->unk0 != 0)
            {
                temp_v0->unk0(arg0, arg1);
                return;
            }
            break;
        case 1:
            if (temp_v0->unk4 != 0)
            {
                temp_v0->unk4(arg0, arg1);
                return;
            }
            break;
        case 2:
            if (temp_v0->unk8 != 0)
            {
                temp_v0->unk8(arg0, arg1);
            }
            break;
        }
    }
}

typedef struct { u8 pad[0x28]; u32 hi : 22; u32 b : 1; u32 lo : 9; } BF_w28_9;
void actorMarker_dispatchCollision(ActorMarker *arg0, s32 arg1, s32 arg2) {
    CallbackTable *temp_v0;

    if ((actorMarker_canCollide(arg0) != 0) && (((BF_w28_9 *)(arg0))->b)) {
        temp_v0 = actorMarker_getCallbacks(arg0);
        if ((arg0 != NULL) && ((*(s32 (**)(ActorMarker *, s32, s32))((s8 *)(temp_v0) + 0xC)) != NULL)) {
            (*(s32 (**)(ActorMarker *, s32, s32))((s8 *)(temp_v0) + 0xC))(arg0, arg1, arg2);
        }
    }
}

s32 actor_isOutOfSegmentReach(Actor *this, f32 *arg1, f32 *arg2) {
    actor_cacheModelBounds(this);
    return !collision_isSegmentNearSphere(this->position, *(f32 *)((u8 *)this + 0x38) * (f32)(u32)*(u16 *)((u8 *)this + 0x6A) * 1.1f, arg1, arg2);
}
