#define MERGE_OWN_func_80103EF4
#define MERGE_OWN_func_80103FB8
#define MERGE_OWN_func_801040A8
#define MERGE_OWN_func_80103EAC
#define MERGE_OWN_func_80103CB8
#include "core2/1EDCA30.h"


void actor_removeShadowData(Actor *);
void asset_isLoaded(u16);
VertexStore *actor_getVtxBuffer(Actor *, s32, ModelBin *);
VertexStore *actor_getCurrentVtxList(Actor *);
VertexStore *actor_getOtherVtxList(Actor *);
void *actor_getVtxBufferForModel(Actor *, s32, s32);
s32 asset_setLocked(s32, s32);
s32 animMtxList_getFromId(s16);

typedef struct { u8 pad0[0x14]; u16 unk14; } AssetRef_80103964;

typedef struct { u8 pad0[0x14]; u16 unk14; } AssetRef_801039A4;
s32 asset_getLoaded();

typedef struct { u8 pad0[0x14]; u16 unk14; } AssetRef_80103AE4;

typedef struct { u8 pad0[0x38]; f32 unk38; u8 pad3C[0x26]; u16 unk62; u8 pad64[6]; u16 unk6A; u8 pad6C[0x1C]; s16 unk88; s16 unk8A; } Anim_80103EAC;
void actor_cacheModelBounds();


ActorData *actor_getActorData(Actor *);
void *modelbin_getUnk14List(ModelBin *);
void _subaddiecustomhits_setModelCallback(Actor *, void (*)());
void _subaddiecustomhits_entrypoint_1();
void _subaddiefade_getColor(Actor *, s32 *);
void func_80102424(Actor *, s32);
s32 actorData_hasFlags(ActorData *, s32);
void actor_addShadowData(Actor *);
void actor_newGlid(Actor *);
s32 func_800AE0E8(s16);
s16 mapRider_alloc(void);
UNKfunc_800DBEB0_ARG0 *refPoints_new(void);
void actor_loadModelResources(Actor *);
s32 func_801039A4();
void actor_lockModelAsset(Actor *);
void actor_unlockModelAsset(Actor *);

// The prop side of a marker, seen as whole words.
typedef struct {
    u8 pad0[8];
    u32 pad8_2 : 30;
    u32 unk8_1 : 1; // the model is loaded
    u32 pad8_0 : 1;
} Struct_1EDCA30_Prop;

s32 func_80103140(Actor *actor, u16 arg1, u16 arg2) {
    s32 pad;
    s32 wasLoaded;
    s32 temp;
    u16 old;

    old = actor->marker->unk14;
    if (arg1 == old && arg2 == actor->marker->unk16) {
        return old;
    }
    wasLoaded = actor->unk70_3;
    actor_freeModelResources(actor);
    actor_freeShadowDataIfPresent(actor);
    actor->unk74_31 = FALSE;
    actor->marker->unkC = 0;
    actor->unk68 = 0;
    actor->unk6A = 0;
    actor->unk62 = 0;
    actor->marker->unk18_21 = 0;
    if (actor->unk8C != 0) {
        actor_freeAnimCtrl(actor);
    }
    temp = asset_getType(arg1);
    actor->marker->unk14 = arg1;
    actor->marker->unk16 = arg2;
    if (temp == 0) {
        ((Struct_1EDCA30_Prop *) actor->marker->unk0)->unk8_1 = TRUE;
    } else {
        ((Struct_1EDCA30_Prop *) actor->marker->unk0)->unk8_1 = FALSE;
    }
    if (temp == 0) {
        actor_cacheModelBounds(actor);
    }
    func_80103930(actor);
    if (wasLoaded && !actor->unk70_3 && temp == 0) {
        marker_loadModel(actor->marker);
        func_800D62E4(actor->marker->unk14);
    }
    return old;
}

s32 actor_setModelKeepAnimCtrl(Actor *arg0, u16 arg1, u16 arg2) {
    s32 ret;
    s32 saved;

    saved = *(s16 *)((u8 *)arg0 + 0x8C);
    *(s16 *)((u8 *)arg0 + 0x8C) = 0;
    ret = func_80103140(arg0, arg1, arg2);
    if (*(s16 *)((u8 *)arg0 + 0x8C) != 0) {
        actor_freeAnimCtrl(arg0);
    }
    *(s16 *)((u8 *)arg0 + 0x8C) = saved;
    return ret;
}

void actor_cacheModelBounds(Actor* actor)
{
	s32 sp44[3];
	s32 sp38[3];
	f32 sp2C[3];
	VertexStore* sp28;
	f32 sp24;
	ModelBin* asset_pointer;

	if (actor->unk68 != 0)
	{
		return;
	}

	asset_pointer = marker_getModelAsset(actor->marker);

	if (asset_pointer == NULL)
	{
		return;
	}
	func_800D62E4(actor->marker->unk14);
	sp28 = modelbin_getVtxList(asset_pointer);
	actor->unk68 = sp28->unk12;
	actor->unk6A = sp28->unk14;
	actor->unk62 = vtxList_getMaxExtent(sp28);
	vtxList_getBounds_s32(sp28, &sp44, &sp38);
	actor->unk88 = sp44[1];
	actor->unk8A = sp38[1];
	vtxList_getBounds(sp28, sp2C, &sp24);
	ml_vec3f_to_vec3s(actor->marker->unk1E, sp2C);
	actor->marker->unk18_21 = sp24;
}

s32 actor_setSecondaryModel(ActorMarker* arg0)
{
	Actor* sp1C;

	sp1C = actorList_getFromMarker(arg0);
	actor_cacheModelBounds(sp1C);
	modelRender_setSecondaryModel(arg0->unk14, sp1C->unk68, sp1C->unk6A);
	return 0;
}

// Loads everything the actor needs to be drawn, as its actor data asks for it.
void actor_loadModelResources(Actor *actor) {
    ActorData *data;
    ActorMarker *marker;
    void *temp;
    ModelBin *model;
    s32 sp4C;
    s32 sp48;
    s32 fade[3];

    if (actor->unk70_3) {
        return;
    }
    marker = actor->marker;
    data = actor_getActorData(actor);
    model = (ModelBin *) func_801039A4(marker);
    if (model == NULL) {
        model = (ModelBin *) marker_loadModel(marker);
    }
    actor_cacheModelBounds(actor);
    temp = marker->unk16 ? asset_load(marker->unk16) : NULL;
    sp4C = actor->unk7A_6 ? 1 : 0;
    sp48 = actor->unk70_24 ? 2 : (actor->unk70_21 ? 1 : 0);
    if ((sp4C || sp48) && actor->unk60 == 0) {
        if (actor->unk94_15) {
            _subaddiefade_getColor(actor, fade);
        }
        actor->unk60 = vtxList_createBuffers(model, marker->unk14, sp48, sp4C, marker->unk16, actor->unk94_15 ? fade : NULL);
    }
    if (temp != NULL && sp48 >= 2) {
        vtxList_applyPalette(actor_getOtherVtxList(actor), modelbin_getVtxList(model), temp);
    }
    if (temp != NULL) {
        vtxList_applyPalette(actor_getCurrentVtxList(actor), modelbin_getVtxList(model), temp);
        asset_free(marker->unk16);
    }
    if (marker->unk4 == NULL && actorData_hasFlags(data, 0x40)) {
        marker->unk4 = refPoints_new();
    }
    if (actor->unk90 == 0 && actorData_hasFlags(data, 0x1000)) {
        actor_newGlid(actor);
    }
    if ((s16) marker->unk10 == 0 && actorData_hasFlags(data, 0x20)) {
        marker->unk10 = animMtxList_newId();
    }
    if ((u16) actor->pad80 == 0 && actorData_hasFlags(data, 0x4000)) {
        actor->pad80 = mapRider_alloc();
    }
    if (actor->unk8C == 0 && actor->unk74_23) {
        func_80102424(actor, actor->unk70_10);
    }
    if (actor->unk8E == 0 && actorData_hasFlags(data, 0x40000)) {
        actor_addShadowData(actor);
    }
    actor->unk70_3 = TRUE;
    event_sendToActor(actor, 0x29, (s32) model);
}

void animMtxList_freeById(s16);
void mapRider_remove(s16);
void actor_freeGlid(Actor *);

void actor_freeModelResources(Actor *this) {
    ActorMarker *marker = this->marker;
    u16 id;

    if (!this->unk70_3) {
        return;
    }
    if (this->unk60 != 0) {
        vtxList_markBuffersForFree(this->unk60);
        this->unk60 = 0;
    }
    if (marker->unk4 != NULL) {
        refPoints_free((UNKfunc_800DBEB0_ARG0 *)marker->unk4);
        marker->unk4 = NULL;
    }
    if (this->unk90 != 0) {
        actor_freeGlid(this);
    }
    if ((s16)marker->unk10 != 0) {
        animMtxList_freeById(marker->unk10);
        marker->unk10 = 0;
    }
    id = this->pad80;
    if (id != 0) {
        mapRider_remove(id);
        this->pad80 = 0;
    }
    if (this->unk74_23 && this->unk8C != 0) {
        actor_freeAnimCtrl(this);
    }
    if (this->unk8E != 0) {
        actor_removeShadowData(this);
    }
    this->unk70_3 = FALSE;
    event_sendToActor(this, 0x2A, 0);
}

void func_80103930(Actor* arg0)
{
}
void actor_freeShadowDataIfPresent(Actor *actor) {
    if (actor->unk8E != 0) {
        actor_removeShadowData(actor);
    }
}

void* marker_getModelAsset(ActorMarker* arg0)
{
    if ((arg0->unk14 == 0) || (arg0->unk14 == 0xFFFF)) {
        return NULL;
    }
    return asset_load(arg0->unk14);
}
s32 func_801039A4(arg0, arg1)
    AssetRef_801039A4 *arg0;
    s32 arg1;
{
    arg1 = arg0->unk14;
    if ((arg1 == 0) || (arg1 == 0xFFFF)) {
        return 0;
    }
    return asset_getLoaded(arg1);
}

s32 marker_loadModel(ActorMarker *marker) {
    ModelBin *model;
    Actor *actor;

    model = marker_getModelAsset(marker);
    if (model == NULL) {
        return 0;
    }
    actor = actorList_getFromMarker(marker);
    actor_lockModelAsset(actor);
    actor_loadModelResources(actor);
    if (!actor->unk74_31 && marker->unkC == 0) {
        if (((Struct_1EDCA30_Prop *) marker->unk0)->unk8_1 && modelbin_getUnk14List(model)) {
            _subaddiecustomhits_setModelCallback(actor, _subaddiecustomhits_entrypoint_1);
        }
        actor->unk74_31 = TRUE;
    }
    actor_unlockModelAsset(actor);
    return (s32) model;
}

void func_80103AA0()
{
    func_801039A4();
}

void actor_isModelAssetLoaded(Actor *actor) {
    asset_isLoaded(actor->marker->unk14);
}
s32 func_80103AE4(arg0, arg1)
    AssetRef_80103AE4 *arg0;
    s32 arg1;
{
    arg1 = arg0->unk14;
    if ((arg1 == 0) || (arg1 == 0xFFFF)) {
        return 0;
    }
    return asset_load(arg1);
}

typedef struct {
    u8 pad0[0x70];
    u8 pad70_1 : 7;
    u8 unk70_0 : 1;
    u8 unk71_7 : 1;
    u8 pad71_0 : 7;
} Struct_80103B24_a;

typedef struct {
    u8 pad0[0x70];
    u32 pad70_22 : 10;
    u32 unk70_21 : 1;
    u32 pad70_0 : 21;
} Struct_80103B24_b;

void *actor_getVtxBufferForModel(Actor *this, s32 arg1, s32 arg2) {
    if (arg2 == 0) {
        return NULL;
    }
    if (((Struct_80103B24_a *)this)->unk70_0 && *(s16 *)((u8 *)this + 0x60)) {
        return vtxList_getVertexBuffer(*(s16 *)((u8 *)this + 0x60), ((Struct_80103B24_a *)this)->unk71_7 ^ arg1);
    }
    if (((Struct_80103B24_b *)this)->unk70_21 && *(s16 *)((u8 *)this + 0x60)) {
        return vtxList_getVertexBuffer(*(s16 *)((u8 *)this + 0x60), 0);
    }
    return modelbin_getVtxList((ModelBin *)arg2);
}

void actor_getPrimaryModelVtxBuffer(Actor *arg0) {
    actor_getVtxBufferForModel(arg0, 0, func_801039A4(arg0->marker));
}

VertexStore *actor_getVtxBuffer(Actor *actor, s32 arg1, ModelBin *model) {
    if (model == NULL) {
        model = marker_getModelAsset(actor->marker);
    }
    if (model == NULL) {
        return NULL;
    }
    if (actor->unk70_24) {
        return vtxList_getVertexBuffer(actor->unk60, actor->unk70_23 ^ arg1);
    }
    if (actor->unk70_21) {
        return vtxList_getVertexBuffer(actor->unk60, 0);
    }
    return modelbin_getVtxList(model);
}

VertexStore *actor_getCurrentVtxList(Actor *actor) {
    return actor_getVtxBuffer(actor, 0, 0);
}

void actor_getMorphVtxBuffer(Actor *actor, s32 arg1) {
    actor_getVtxBuffer(actor, 0, arg1);
}

void actor_getModelVtxList(Actor *actor, s32 arg1) {
    actor_getVtxBufferForModel(actor, 0, arg1);
}

void actor_getSecondaryVtxList(s32 arg0,s32 arg1)
{
    actor_getVtxBufferForModel(arg0,0x1,arg1);
}

VertexStore *actor_getOtherVtxList(Actor *actor) {
    return actor_getVtxBuffer(actor, 1, 0);
}

void actor_lockModelAsset(Actor *actor) {
    asset_setLocked(actor->marker->unk14, 1);
}

void actor_unlockModelAsset(Actor *actor) {
    asset_setLocked(actor->marker->unk14, 0);
}

void *func_80103D98(ActorMarker *marker) {
    ModelBin *model;

    if (!func_800AE0E8(marker->unk10)) {
        return NULL;
    }
    model = (ModelBin *) func_801039A4(marker);
    if (model == NULL) {
        return NULL;
    }
    func_800D62E4(marker->unk14);
    return modelbin_getUnk14List(model);
}

void actor_getCenterPosition(Actor *arg0, f32 *arg1) {
    s16 temp_v0;

    if (arg0->marker->unk14 == 0xFFFF) {
        ml_vec3f_copy(arg1, arg0->position);
        return;
    }
    actor_cacheModelBounds(arg0);
    ml_vec3f_copy(arg1, arg0->position);
    temp_v0 = arg0->unk88;
    arg1[1] += arg0->scale * ((f32)temp_v0 + ((f32)(arg0->unk8A - temp_v0) * 0.5f));
}
f32 actor_getModelRadius(Anim_80103EAC *arg0) {
    actor_cacheModelBounds(arg0);
    return arg0->unk38 * arg0->unk62;
}

f32 actor_getModelHeight(Anim_80103EAC *arg0) {
    actor_cacheModelBounds(arg0);
    return (arg0->unk8A - arg0->unk88) * arg0->unk38;
}

f32 actor_getBoundingSphere(Actor *this, f32 *arg1) {
    actor_cacheModelBounds(this);
    if (arg1 != NULL) {
        ml_vec3s_to_vec3f(arg1, (s16 *)((u8 *)this->marker + 0x1E));
        ml_vec3f_apply_scale(arg1, *(f32 *)((u8 *)this + 0x38));
        ml_vec3f_add(arg1, this->position);
    }
    return *(f32 *)((u8 *)this + 0x38) * (f32)(u32)*(u16 *)((u8 *)this + 0x68);
}

f32 actor_getScaledModelRadius(Anim_80103EAC *arg0) {
    actor_cacheModelBounds(arg0);
    return arg0->unk6A * arg0->unk38;
}

s32 actor_getModelBoundingBox(Actor *actor, f32 min[3], f32 max[3]) {
    s32 minInt[3];
    s32 maxInt[3];
    VertexStore *vertices;
    ModelBin *model;

    model = (ModelBin *) marker_loadModel(actor->marker);
    if (model == NULL) {
        return FALSE;
    }
    func_800D62E4(actor->marker->unk14);
    vertices = modelbin_getVtxList(model);
    vtxList_getBounds_s32(vertices, minInt, maxInt);
    ml_vec3i_to_vec3f(min, minInt);
    ml_vec3i_to_vec3f(max, maxInt);
    ml_vec3f_apply_scale(min, actor->scale);
    ml_vec3f_apply_scale(max, actor->scale);
    return TRUE;
}

void actor_getAnimMtxList(Actor *actor) {
    animMtxList_getFromId(actor->marker->unk10);
}
