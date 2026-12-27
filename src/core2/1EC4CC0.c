#define MERGE_OWN_func_800EBED4
#define MERGE_OWN_func_800EC708
#include "core2/1EC4CC0.h"

extern s32 D_80123540;
typedef struct {
    Vector *lists[7];
    s16 current;
} Struct_80132E80;
Struct_80132E80 D_80132E80;
typedef struct {
    ActorMarker markers[25][8];
    u8 occupied[25];
    u8 pad2599[3];
    s32 counter;
} Struct_80132ED0;
extern Struct_80132ED0 D_80132ED0;

typedef struct {
	ActorMarker* unk0;
	s32 unk4;
	s32 unk8;
} UNK80132E80_2;

typedef struct {
	UNK80132E80_2* unk0;
	s32 unk4;
} UNK80132E80;

typedef struct {
	s32 unk0;
	s32 unk4;
	s32 unk8;
	s32 unkC;
	s32 unk10;
	s32 unk14;
	s32 unk18;
	s32 unk1C;
	s32 unk20;
	s32 unk24;
} UNKD_80132EA0;
extern UNKD_80132EA0 D_80132EA0;
extern s32 D_80123554[];

extern s32 D_8013546C;


void actorMarker_moveProp(ActorMarker *, s32 *, s32, s32);

s32 cube_getAtIntegerPosition(s32);
s32 actorMarker_addProp(s32, s32, s32 *, s32);

f32 actorMarker_getScaledRadius(void *, f32 (*)());
f32 actorMarker_getRadius();
f32 actorMarker_getModelRadius();

typedef struct {
    s32 unk0;
    s32 unk4;
    u32 pad8_31 : 30;
    u32 isModelProp : 1;
    u32 unk8_0 : 1;
} Prop_800EC708;


typedef struct {
    ActorMarker *unk0;
    s16 x;
    s16 y;
    union {
        s16 z;
        struct {
            u32 pad8_5 : 27;
            u32 unk8_4 : 1;
            u32 unk8_3 : 1;
            u32 unk8_2 : 1;
            u32 unk8_1 : 1;
            u32 unk8_0 : 1;
        };
    };
} Struct_800EB5E0_prop;

// A prop in a drawing list, with its squared distance.
typedef struct {
    Struct_800EB5E0_prop *prop;
    s32 dist;
} Struct_800EB3D0;

void *vector_push_back(Vector **);
void *vector_begin(Vector *);
void *vector_end(Vector *);

void actor_addToDrawList(Struct_800EB5E0_prop *prop, s32 list, s16 *position) {
    s32 dist;
    s32 dy;
    s32 dz;
    Struct_800EB3D0 *iter;
    Struct_800EB3D0 *begin;
    Struct_800EB3D0 *end;
    Vector *vector;

    if (D_80132E80.lists[list] == NULL) {
        D_80132E80.lists[list] = vector_new(sizeof(Struct_800EB3D0), 5);
    }
    vector_push_back(&D_80132E80.lists[list]);
    vector = D_80132E80.lists[list];
    dist = prop->x - position[0];
    dy = prop->y - position[1];
    dz = prop->z - position[2];
    dist = dist * dist + dy * dy + dz * dz;
    begin = vector_begin(vector);
    end = (Struct_800EB3D0 *) vector_end(vector) - 1;
    for (iter = end - 1; iter >= begin; iter--) {
        if (dist < iter->dist) {
            break;
        }
    }
    iter++;
    if (iter < end) {
        aligned4_memmove(iter + 1, iter, (end - iter) * sizeof(Struct_800EB3D0));
    }
    iter->dist = dist;
    iter->prop = prop;
}

void actor_drawProps(s32 arg0, GraphicsBuffers* arg1) {
	Vector* temp_s0;
	UNK80132E80* vectorIter;
	UNK80132E80* start;
	UNK80132E80* end;

	temp_s0 = D_80132E80.lists[arg0];
	if (temp_s0 != NULL)
	{
		start = vector_begin(temp_s0);
		end = vector_end(temp_s0);
		vectorIter = start;
		if (end == start)
		{
			return;
		}
		D_80132E80.current = arg0;
		for (vectorIter = start; vectorIter < end; vectorIter++)
		{
			if (vectorIter->unk0->unk8 & 1)
			{
				actorMarker_drawActor(vectorIter->unk0->unk0, arg1);
			}
			else
			{
				_gspropprop_draw(vectorIter->unk0, arg1);
			}

		}
	}
}

typedef struct {
    u8 pad0[0x28];
    u32 unk28_23 : 23;
    u32 unk28_1 : 8;
    u32 unk28_0 : 1;
} Struct_800EB5E0;

void coords_getRoundedPosition(s16 *);
void _gspropprop_updateFrame(void *);
Struct_800EB5E0_prop *cube_getProps(s32);
Struct_800EB5E0_prop *cube_getPropsEnd(s32);
void actor_addToDrawList(Struct_800EB5E0_prop *, s32, s16 *);

void actor_buildDrawLists(s32 arg0, s32 arg1) {
    ActorMarker *marker;
    s32 i;
    s16 sp40[3];
    Struct_800EB5E0_prop *end;
    Struct_800EB5E0_prop *iter;
    s32 var_a1;

    coords_getRoundedPosition(sp40);
    iter = cube_getProps(arg0);
    end = cube_getPropsEnd(arg0);
    for (; iter < end; iter++) {
        if (iter->unk8_4) {
            if (!iter->unk8_1) {
                _gspropprop_updateFrame(iter);
            }
            if (iter->unk8_0) {
                marker = iter->unk0;
                if (actorMarker_isModelProp(marker)) {
                    for (i = 0; i != 7; i++) {
                        if (((Struct_800EB5E0 *)marker)->unk28_1 & (1 << i)) {
                            actor_addToDrawList(iter, i, sp40);
                        }
                    }
                }
            } else {
                if (iter->unk8_3) {
                    var_a1 = 1;
                } else {
                    var_a1 = 0;
                }
                actor_addToDrawList(iter, var_a1, sp40);
            }
        }
    }
}

void actor_initDrawLists(void) {
    s32 i;

    D_80132E80.current = -1;
    for (i = 0; i < 7; i++) {
        D_80132E80.lists[i] = NULL;
    }
}

void actor_freeDrawLists(void)
{
    int i;
    for (i = 0; i < 0x7; i++)
    {
        if (D_80132E80.lists[i]) {
            vector_free(D_80132E80.lists[i]);
            D_80132E80.lists[i] = 0;
        }
    }
}

void actor_defragDrawLists(void) {
    int i;
    for (i = 0; i < 7; i++) {
        if (D_80132E80.lists[i] != NULL) {
            D_80132E80.lists[i] = vector_defrag(D_80132E80.lists[i]);
        }
    }
}

void actor_clearDrawLists(void) {
    int i;
    for (i = 0; i < 7; i++) {
        if (D_80132E80.lists[i]) {
            vector_clear(D_80132E80.lists[i]);
        }
    }
}

s32 actor_getDrawListIndex(void) {
	return D_80132E80.current;
}

void actorMarker_setCollisionRadiusCallback(s32 arg0, s32 arg1) {
	D_80132EA0.unk20 = arg0;
	D_80132EA0.unk24 = arg1;
}

void actor_clearHitCallback(void) {
	D_80132EA0.unk20 = 0;
}

typedef struct { s32 unk0; s32 unk4; s32 unk8; } Struct_800EB880;
void cube_searchInit(Struct_800EB880 *arg0, s32 arg1, s32 arg2) {
    D_80132EA0.unk0 = arg0->unk0;
    D_80132EA0.unk4 = arg0->unk4;
    D_80132EA0.unk8 = arg0->unk8;
    D_80132EA0.unk10 = arg1;
    D_80132EA0.unk14 = 0;
    D_80132EA0.unkC = arg2 * arg2;
    D_80132EA0.unk18 = 0;
    D_80132EA0.unk1C = 0;
}

s16 cube_getPropCount(s32);

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u8 pad6[0xE];
} Struct_800EB8C0_prop;

#define DISTANCE(x, y, z)                                                                 \
    (((z) - D_80132EA0.unk8) * ((z) - D_80132EA0.unk8) +                                  \
     ((x) - D_80132EA0.unk0) * ((x) - D_80132EA0.unk0) +                                  \
     ((y) - D_80132EA0.unk4) * ((y) - D_80132EA0.unk4))

// Searches the props of a cube for the one nearest to the position being tested.
void cube_searchProps(s16 *cube) {
    Struct_800EB5E0_prop *actorProp;
    Struct_800EB5E0_prop *actorEnd;
    Struct_800EB8C0_prop *prop;
    Struct_800EB8C0_prop *end;

    if (cube_getPropCount((s32) cube) && (D_80132EA0.unk10 == 1 || D_80132EA0.unk10 == 2)) {
        actorProp = cube_getProps((s32) cube);
        actorEnd = cube_getPropsEnd((s32) cube);
        for (; actorProp < actorEnd; actorProp++) {
            if (!actorProp->unk8_0 && DISTANCE(actorProp->x, actorProp->y, actorProp->z) < D_80132EA0.unkC &&
                (actorProp->unk8_1 ? 2 : 1) == D_80132EA0.unk10) {
                D_80132EA0.unkC = DISTANCE(actorProp->x, actorProp->y, actorProp->z);
                D_80132EA0.unk14 = (s32) cube;
                D_80132EA0.unk18 = (s32) actorProp;
                D_80132EA0.unk1C = D_80132EA0.unk10;
            }
        }
    }
    if (cube_getNodePropCount(cube) && D_80132EA0.unk10 == 3) {
        prop = (Struct_800EB8C0_prop *) cube_getNodeProps(cube);
        end = (Struct_800EB8C0_prop *) cube_getNodePropsEnd(cube);
        for (; prop < end; prop++) {
            if (DISTANCE(prop->x, prop->y, prop->z) < D_80132EA0.unkC &&
                (D_80132EA0.unk20 == 0 || ((s32 (*)(Struct_800EB8C0_prop *, s32)) D_80132EA0.unk20)(prop, D_80132EA0.unk24))) {
                D_80132EA0.unkC = DISTANCE(prop->x, prop->y, prop->z);
                D_80132EA0.unk14 = (s32) cube;
                D_80132EA0.unk18 = (s32) prop;
                D_80132EA0.unk1C = D_80132EA0.unk10;
            }
        }
    }
}

s32 cube_searchGetResult(s32* arg0, s32* arg1) {
	*arg0 = D_80132EA0.unk14;
	*arg1 = D_80132EA0.unk18;
	return D_80132EA0.unk1C;
}

s32* func_800EBB50(void) {
	return &D_80123540;
}
void func_800EBB5C(void) {
	D_8013546C = 0x6B7;
}
void func_800EBB6C(void) {
}

s32 actorMarker_isSystemReady(void) {
    return ((s32)&D_80132ED0 != 0) ? 1 : 0;
}

void actorMarker_init(void) {
    s32 i;
    i = 0;
    do {
        D_80132ED0.occupied[i] = 0;
        i++;
    } while (i < 25);
    for (i = 0; i != 200; i++) {
        D_80132ED0.markers[0][i].unk12_1 = 0;
    }
}

void func_800EBC04(void) {
}

typedef struct {
    ActorMarker *marker;
    s16 x;
    s16 y;
    s16 z;
    union {
        u16 attr;
        struct { u8 clearA : 5; u8 lowerA : 3; u8 highB : 2; u8 clearB : 1; u8 middleB : 3; u8 flagB : 1; u8 lowB : 1; } bytes;
        struct { u16 high : 5; u16 random : 5; u16 low : 6; } fields;
    } flags;
    u32 extra;
} Struct_800EBC0C;
Struct_800EBC0C *cube_initActorMarkerFlags(void);
s16 cube_getIndexFromPointer(s32);

s32 actorMarker_addProp(s32 arg0, s32 arg1, s32 *arg2, s32 arg3) {
    Struct_800EBC0C *sp1C;
    s16 temp_v0;
    Struct_800EBC0C *temp_v0_2;
    temp_v0_2 = cube_initActorMarkerFlags();
    temp_v0_2->x = ((s32 *)arg1)[0];
    temp_v0_2->y = ((s32 *)arg1)[1];
    temp_v0_2->z = ((s32 *)arg1)[2];
    temp_v0_2->marker = (ActorMarker *)arg2;
    temp_v0_2->flags.bytes.flagB = arg3;
    temp_v0_2->flags.bytes.clearA = 0;
    temp_v0_2->flags.bytes.clearB = 0;
    sp1C = temp_v0_2;
    sp1C->flags.fields.random = rand2_iBounded(0, 0x20);
    ((ActorMarker *)arg2)->unk0 = (ActorMarker_2 *)sp1C;
    temp_v0 = cube_getIndexFromPointer(arg0);
    ((ActorMarker *)arg2)->unk1C = temp_v0;
    return temp_v0;
}

typedef struct { u8 pad0[0xA]; u16 unkA; } Struct_800EBCD0;
void actorMarker_moveProp(ActorMarker *arg0, s32 *arg1, s32 arg2, s32 arg3) {
    f64 pad;
    u16 sp1E;
    Struct_800EBCD0 *temp_a1;

    temp_a1 = (Struct_800EBCD0 *)arg0->unk0;
    sp1E = temp_a1->unkA;
    actorMarker_addProp(arg3, (s32) arg1, (s32 *) arg0, cube_removeProp(arg2, temp_a1));
    ((Struct_800EBCD0 *)arg0->unk0)->unkA = sp1E;
}
void actorMarker_updateProp(ActorMarker *arg0, s32 *arg1, s32 arg2) {
    s32 pad;
    s32 sp18 = cube_getFromIndex(arg0->unk1C);
    actorMarker_moveProp(arg0, arg1, sp18, cube_getFromIndex(arg2));
}

// Takes a free marker, NULL if all are in use.
ActorMarker *actorMarker_new(void) {
    s32 i;
    s32 bit;
    s32 mask;

    for (i = 0; i < 25 && D_80132ED0.occupied[i] == 0xFF; i++) {
    }
    if (i == 25) {
        return NULL;
    }
    for (mask = 0x80, bit = 0; D_80132ED0.occupied[i] & mask; mask >>= 1, bit++) {
    }
    D_80132ED0.occupied[i] |= mask;
    return &D_80132ED0.markers[i][bit];
}

// Gives a marker back.
void actorMarker_free(ActorMarker *marker) {
    s32 index;

    index = marker - D_80132ED0.markers[0];
    marker->unk12_1 = 0;
    D_80132ED0.occupied[index >> 3] = (u8) D_80132ED0.occupied[index >> 3] & D_80123554[index & 7];
}

void func_800EBE74(s32 arg0, s32 *marker, s32 arg2) {
    actorMarker_addProp((marker[4] & 1) ? (s32) cube_getBoundary() : cube_getAtIntegerPosition(arg0), arg0, marker, arg2);
}
ActorMarker* actorMarker_newAtIntegerPosition(s32*, s32, s32, s32);

s32 actorMarker_nextCounter(void);
ActorMarker *actorMarker_new(void);
ActorMarker *actorMarker_newAtIntegerPosition(s32 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    ActorMarker *temp_v0;
    temp_v0 = actorMarker_new();
    bzero(temp_v0, 0x30);
    temp_v0->unk12_1 = actorMarker_nextCounter();
    temp_v0->unk24_22 = arg2;
    temp_v0->unk12_0 = arg3;
    temp_v0->unk8 = (CallbackTable *(*)(void))func_800EBB50;
    temp_v0->unk28_9 = 1;
    func_800EBE74((s32)arg0, (s32 *)temp_v0, arg1);
    return temp_v0;
}

void actorMarker_newAtPosition(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 sp1C[3];

    ml_vec3f_to_vec3i(sp1C, (f32 *)arg0);
    actorMarker_newAtIntegerPosition(sp1C, arg1, arg2, arg3);
}

void actorMarker_newCollision(s32 a0, s32 a1, s32 a2)
{
	actorMarker_newAtPosition(a0, a1, a2, 0);
}

void actorMarker_removeAndFree(ActorMarker* arg0)
{
	cube_removeProp(cube_getFromIndex(arg0->unk1C), arg0->unk0);
	actorMarker_free(arg0);
}

void actorMarker_setRotation(ActorMarker* arg0, s32* arg1)
{
	arg0->unk0->unk4 = arg1[0];
	arg0->unk0->unk6 = arg1[1];
	arg0->unk0->unk8 = arg1[2];
}

void actorMarker_updatePosition(s32* arg0, ActorMarker* arg1)
{
	s32 var_a2;

	if (arg1->unk12_0)
	{
		var_a2 = -1;
	}
	else
	{
		var_a2 = cube_findIndex(arg0);
	}
	if (var_a2 == arg1->unk1C)
	{
		actorMarker_setRotation(arg1, arg0);
	}
	else
	{
		actorMarker_updateProp(arg1, arg0, var_a2);
	}
	if (arg1->unk28_10)
	{
		gsPropCtrl_updateForActor(arg1);
	}
}

void actorMarker_updateFloatPosition(f32* arg0, ActorMarker* arg1)
{
	s32 sp1C[3];

	ml_vec3f_to_vec3i(sp1C, arg0);
	actorMarker_updatePosition(sp1C, arg1);
}

void actorMarker_updateTransform(f32 *arg0, ActorMarker *arg1, f32 *arg2) {
    arg1->unk24_7 = (u32)ml_normalizeAngle_f(arg2[0]);
    arg1->unk28_23 = (u32)ml_normalizeAngle_f(arg2[1]);
    arg1->unk28_14 = (u32)ml_normalizeAngle_f(arg2[2]);
    actorMarker_updateFloatPosition(arg0, arg1);
}

void actorMarker_setPlayerIndex(ActorMarker* arg0, s32 arg1)
{
	arg0->unk18_5 = arg1;
}

void actorMarker_setHitCallback(ActorMarker* arg0, s32 arg1) {
	arg0->unkC = arg1;
}

void actorMarker_setModel(ActorMarker* arg0, s32 arg1) {
	arg0->unk14 = arg1;
}

void actorMarker_setType(ActorMarker* arg0, s32 arg1) {
	arg0->unk16 = arg1;
}

void actorMarker_getRotation(ActorMarker* arg0, s16* arg1)
{
	arg1[0] = (arg0->unk0->unk4);
	arg1[1] = (arg0->unk0->unk6);
	arg1[2] = (arg0->unk0->unk8);
}

void actorMarker_getPosition(ActorMarker* arg0, f32 arg1[3]) {
	ml_vec3s_to_vec3f(arg1, &arg0->unk0->unk4);
}

CallbackTable* actorMarker_getCallbacks(ActorMarker* arg0)
{
	return arg0->unk8();
}

ImageStruct* actorMarker_getImage(ActorMarker* arg0)
{
	if ((arg0->unk14 == 0) || (arg0->unk14 == 0xFFFF)) {
		return NULL;
	}
	return asset_load((s32)arg0->unk14);
}

void *actorMarker_getModel(ActorMarker *marker) {
    if (*(u16 *)((u8 *)marker + 0x18) & 1) {
        return (void *)marker_loadModel(marker);
    }
    if (marker->unk14 == 0 || marker->unk14 == 0xFFFF) {
        return NULL;
    }
    return asset_load(marker->unk14);
}


f32 actorMarker_getRadius(ActorMarker *arg0) {
    f32 temp_f2;
    u16 temp_v0;

    temp_v0 = arg0->unk14;
    if ((temp_v0 == 0) || (temp_v0 == 0xFFFF)) {
        return 0.0f;
    }
    temp_f2 = (f32) image_getDuration(actorMarker_getImage(arg0)) * 0.5f;
    arg0->unk1E[1] = (s16) (s32) temp_f2;
    return temp_f2;
}

s32 asset_isCached(s32);
void vtxList_getBounds(VertexStore *, f32 *, f32 *);
f32 actorMarker_getModelRadius(ActorMarker *arg0) {
    f32 radius;
    f32 center[3];
    ModelBin *model;
    s32 loaded;

    if (arg0->unk14 == 0 || arg0->unk14 == 0xFFFF) {
        return 1.0f;
    }
    loaded = asset_isCached(arg0->unk14);
    model = asset_load(arg0->unk14);
    if (model == NULL) {
        return 1.0f;
    }
    func_800D62E4(arg0->unk14);
    vtxList_getBounds(modelbin_getVtxList(model), center, &radius);
    ml_vec3f_to_vec3s(arg0->unk1E, center);
    if (loaded == 0) {
        asset_free(arg0->unk14);
    }
    return radius;
}

f32 actorMarker_getScaledRadius(void *arg0, f32 (*arg1)()) {
    ActorMarker *marker;
    f32 radius;

    marker = *(ActorMarker **)arg0;
    radius = marker->unk18_21;
    if (radius == 0.0f) {
        radius = marker->unk18_21 = arg1(marker);
    }
    if (marker->unk18_16) {
        radius *= actorList_getFromMarker(marker)->scale;
    }
    return radius;
}

f32 actorMarker_getCollisionRadius(Prop_800EC708 **marker) {
    Prop_800EC708 *prop = *marker;
    if (prop->isModelProp) {
        return actorMarker_getScaledRadius(prop, actorMarker_getModelRadius);
    } else {
        return actorMarker_getScaledRadius(prop, actorMarker_getRadius);
    }
}

f32 actorMarker_getClosestPoint(s32 arg0, f32 *arg1) {
    f32 radius;
    f32 position[3];
    ActorMarker *marker;
    marker = (ActorMarker *)arg0;
    radius = actorMarker_getCollisionRadius((Prop_800EC708 **)marker);
    ml_vec3s_to_vec3f(arg1, marker->unk1E);
    if (marker->unk18_16) {
        ml_vec3f_apply_scale(arg1, actorList_getFromMarker(marker)->scale);
    }
    actorMarker_getPosition(marker, position);
    ml_vec3f_add(arg1, position);
    return radius;
}

void actorMarker_drawActor(ActorMarker* arg0, GraphicsBuffers* arg1)
{
	actor_drawModelIfVisible(actorList_getFromMarker(arg0), arg1);
}

int actorMarker_isModelProp(ActorMarker* arg0)
{
	return (arg0->unk18_16) && arg0->unk14;
}

void actorMarker_updateCounter(void) {
	D_80132ED0.counter--;
	if (D_80132ED0.counter < 0x6B7)
	{
		D_80132ED0.counter = 0x7FFF;
	}
}

s32 actorMarker_nextCounter(void) {
    s32 temp_v1;
    temp_v1 = D_80132ED0.counter;
    if (++D_80132ED0.counter >= 0x8000) {
        D_80132ED0.counter = 0x6B7;
    }
    return temp_v1;
}
