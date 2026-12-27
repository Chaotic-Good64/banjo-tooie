#include "su/baddierouteDll.h"

typedef struct {
    f32 position[3];
    s16 unkC;
    s16 unkE;
} Struct_subaddierouteDll_Node;

typedef struct {
    s16 unk0;
    s16 unk2;
} Struct_subaddierouteDll_Route;

typedef struct {
    s16 unk0[3];
    u16 unk6;
    ActorMarker *unk8;
} Struct_subaddierouteDll_Out;

typedef struct {
    f32 unk0[3];
    f32 unkC;
} Struct_subaddierouteDll_Sphere;

typedef struct {
    ActorMarker *unk0;
    s32 pad4;
    s32 unk8;
} Struct_subaddierouteDll_Cube;

typedef struct {
    u8 pad0[0xC];
    u32 unkC_20 : 12;
    u32 unkC_0 : 20;
} Struct_subaddierouteDll_Prop;

Actor *actorList_getFromMarker(ActorMarker *);
s32 main_getFrameCountBits(s32);
s16 heap_allocHandle(s32, s32);
void heap_freeHandle(s16);
void *heap_getHandlePointer(s16);
void heap_memsetHandle(s16, u8, s32);
f32 activePlayer_getFirstHitSpherePosition(f32 *);
s32 *cube_getNearbyCubesWithBoundary(f32 *);
s32 mapModel_checkFloorCollision(f32 *, f32 *, f32 *, s32);
s32 func_800CC5E8(void);
s32 gcbound_getRoutePointCount(s32);
s32 gcbound_getRouteCount(s32);
Struct_subaddierouteDll_Node *func_800CC63C(s32, s32);
Struct_subaddierouteDll_Node *gcbound_getRoutePoint(s32, s32);
s32 gcbound_isRouteEnabled(s32, s32);
Struct_subaddierouteDll_Cube *cube_getProps(s32);
Struct_subaddierouteDll_Cube *cube_getPropsEnd(s32);
f32 actorMarker_getCollisionRadius(ActorMarker *);
f32 ml_approxHorizontalDistance(f32 *, f32 *);
int ml_isPointInCylinder(f32 *, f32, f32, f32, f32 *);
s32 ml_getLineCircleHitsXZ(f32 *, f32 *, f32 *, f32, f32 *);
f32 ml_getYawBetween(f32 *, f32 *);
s32 ml_getYawFromVector(f32 *, f32 *);
void *actor_getRouteList(void);
void subaddieroute_resetCount(void);
void func_80102BF8(Actor *, f32, f32, f32);
s32 actor_isNearIdealYaw(Actor *, f32);
s32 actor_setRandomIdealYawAtInterval(Actor *, s32, s32, f32, f32, f32);
Struct_subaddierouteDll_Prop *actor_getStorageRecord(Actor *);
s32 actor_findAvoidancePosition(f32 *, f32 *, f32 *, f32);
f32 ml_balancedNormalizeAngle_diff_f(f32, f32);
f32 ml_get_dist_sq_horiz_vec3f(f32 *, f32 *);
f32 ml_max_f(f32, f32);
f32 ml_min_f(f32, f32);
f32 ml_normalizeAngle_f(f32);
void ml_translateAngleDist(f32 *, f32, f32);
void ml_vec3f_add_3s(f32 *, s16 *);
void ml_vec3f_copy(f32 *, f32 *);
f32 ml_vec3f_distance_sq(f32 *, f32 *);
void ml_vec3f_getVecFromYaw(f32 *, f32, f32);
void ml_vec3f_to_vec3s(s16 *, f32 *);
int ml_vec3f_within_horizontal_distance(f32 *, f32, f32 *);
void ml_vec3s_to_vec3f(f32 *, s16 *);
s32 rand_iBounded(s32, s32);
void rare_memset(void *, u8, int);

void subaddierouteDll_init(void);
void subaddierouteDll_free(void);
s32 subaddierouteDll_sizeRouteCache(s32 route, s16 *out);
void subaddierouteDll_buildNodeNeighbors(u8 *arg0, s32 arg1, s32 arg2);
void subaddierouteDll_cacheRouteNodes(Actor *arg0);
void subaddierouteDll_releaseRouteNodes(Actor *arg0);
void subaddierouteDll_initSearchResult(Actor *arg0, Struct_subaddierouteDll_Out *arg1, s32 arg2);
void subaddierouteDll_resetSearchObstacles(Actor *arg0, Struct_subaddierouteDll_Out *arg1);
s32 subaddierouteDll_isUpdateFrame(void **arg0);
void subaddierouteDll_updateYawToPoint(Actor *arg0, s16 *arg1, f32 arg2, f32 arg3, f32 arg4);
void subaddierouteDll_updateIdealYaw(Actor *arg0, s16 *arg1, s32 arg2, f32 arg3, f32 arg4, f32 arg5);
s32 subaddierouteDll_updateRandomYaw(Actor *arg0, void *arg1, s32 arg2, s32 arg3, f32 arg4, s32 arg5, s32 arg6);
s32 subaddierouteDll_checkNodeCrossing(Actor *arg0, Struct_subaddierouteDll_Out *arg1, f32 arg2, f32 arg3, s32 arg4);
s32 subaddierouteDll_isRouteDirectionBlocked(Actor *arg0, Struct_subaddierouteDll_Out *arg1, f32 arg2, f32 arg3, s32 arg4);
s32 subaddierouteDll_checkFloorCollision(Actor *arg0, Struct_subaddierouteDll_Out *arg1, f32 arg2, f32 arg3, s32 arg4);
s32 subaddierouteDll_findOpenRouteDirection(Actor *actor, Struct_subaddierouteDll_Out *arg1, f32 arg2, f32 arg3, f32 arg4, s32 arg5);
s32 subaddierouteDll_findNearbyActor(Actor *actor, Struct_subaddierouteDll_Out *arg1, f32 arg2, s32 arg3, s32 *arg4);
s32 subaddierouteDll_findNeighborNode(f32 *arg0, s32 arg1, s32 arg2, s16 *arg3);
s32 subaddierouteDll_checkRouteHeight(Actor *actor, f32 *arg1, s32 arg2, s32 arg3);
s32 subaddierouteDll_avoidRouteNodes(Actor *actor, f32 *arg1, s32 arg2, s32 arg3);
s32 subaddierouteDll_isRouteDirectionClear(Actor *actor, Struct_subaddierouteDll_Out *arg1, f32 arg2, f32 arg3, s32 arg4, s32 *arg5);
s32 subaddierouteDll_getActorSearchType(Actor *arg0, ActorMarker *arg1, s32 arg2);
s32 subaddierouteDll_setActorSearchSphere(Actor *arg0, ActorMarker *arg1, s32 arg2, Struct_subaddierouteDll_Sphere *arg3);
f32 subaddierouteDll_getSearchDistance(Actor *arg0, f32 arg1);

extern s16 B_808018E0_subaddierouteDll[0x20];

void subaddierouteDll_init(void) {
    s32 size;
    Struct_subaddierouteDll_Route *list = actor_getRouteList();

    list->unk2 = func_800CC5E8();
    size = list->unk2 * sizeof(Struct_subaddierouteDll_Route);
    if (size != 0) {
        list->unk0 = heap_allocHandle(0, size);
        heap_memsetHandle(list->unk0, 0, size);
        subaddieroute_resetCount();
    } else {
        list->unk0 = 0;
    }
}

void subaddierouteDll_free(void) {
    Struct_subaddierouteDll_Route *list = actor_getRouteList();
    Struct_subaddierouteDll_Route *routes;
    s32 i;

    if (list->unk0 != 0) {
        for (i = 0; i < list->unk2; i++) {
            routes = heap_getHandlePointer(list->unk0);
            if (routes[i].unk0 != 0) {
                heap_freeHandle(routes[i].unk0);
            }
        }
        heap_freeHandle(list->unk0);
        list->unk0 = 0;
    }
    list->unk2 = 0;
}

s32 subaddierouteDll_sizeRouteCache(s32 route, s16 *out) {
    s32 n;
    s32 offset;
    s32 i;
    s32 j;
    s32 count;
    Struct_subaddierouteDll_Node *a;
    Struct_subaddierouteDll_Node *b;

    n = gcbound_getRoutePointCount(route);
    offset = (n * 2 + 3) & ~3;
    for (i = 0; i < n; i++) {
        out[i] = offset;
        a = func_800CC63C(route, i);
        count = 1;
        for (j = 0; j < n; j++) {
            if (i != j) {
                b = func_800CC63C(route, j);
                if (ml_get_dist_sq_horiz_vec3f(a->position, b->position) < (f32)((a->unkC + b->unkC) * (a->unkC + b->unkC))) {
                    count++;
                }
            }
        }
        offset += (count + 3) & ~3;
    }
    return offset;
}

void subaddierouteDll_buildNodeNeighbors(u8 *arg0, s32 arg1, s32 arg2) {
    u8 *p = arg0 + 1;
    s32 n = gcbound_getRoutePointCount(arg1);
    Struct_subaddierouteDll_Node *a = func_800CC63C(arg1, arg2);
    Struct_subaddierouteDll_Node *b;
    s32 i;

    for (i = 0; i < n; i++) {
        if (arg2 != i) {
            b = func_800CC63C(arg1, i);
            if (ml_get_dist_sq_horiz_vec3f(a->position, b->position) < (f32)((a->unkC + b->unkC) * (a->unkC + b->unkC))) {
                *p++ = i;
            }
        }
    }
    *arg0 = p - arg0 - 1;
}

void subaddierouteDll_cacheRouteNodes(Actor *arg0) {
    s16 sp78[128];
    s32 route = arg0->unk70_25 - 1;
    s16 *handle = actor_getRouteList();
    Struct_subaddierouteDll_Prop *prop;
    Struct_subaddierouteDll_Route *table;
    s16 *offsets;
    u8 *data;
    s32 count;
    s32 i;
    s32 size;
    s32 pad[2];
    Struct_subaddierouteDll_Route *entry;

    if (*handle == 0) {
        subaddierouteDll_init();
    }
    if (route < 0) {
        prop = actor_getStorageRecord(arg0);
        if (prop != NULL && prop->unkC_20 != 0) {
            route = prop->unkC_20 - 1;
        }
    }
    count = gcbound_getRoutePointCount(route);
    table = heap_getHandlePointer(*handle);
    if (table[route].unk0 != 0) {
        table[route].unk2++;
        return;
    }
    size = subaddierouteDll_sizeRouteCache(route, sp78);
    table[route].unk0 = heap_allocHandle(0, size);
    table[route].unk2 = 1;
    offsets = heap_getHandlePointer(table[route].unk0);
    for (i = 0; i < count; i++) {
        offsets[i] = sp78[i];
        entry = heap_getHandlePointer(*handle);
        data = heap_getHandlePointer(entry[route].unk0);
        subaddierouteDll_buildNodeNeighbors(data + ((s16 *) data)[i], route, i);
    }
}

void subaddierouteDll_releaseRouteNodes(Actor *arg0) {
    s32 route = arg0->unk70_25 - 1;
    s16 *handle = actor_getRouteList();
    Struct_subaddierouteDll_Route *routes = heap_getHandlePointer(*handle);

    routes[route].unk2--;
    if (routes[route].unk2 == 0) {
        heap_freeHandle(routes[route].unk0);
        routes[route].unk0 = 0;
    }
}

void subaddierouteDll_initSearchResult(Actor *arg0, Struct_subaddierouteDll_Out *arg1, s32 arg2) {
    rare_memset(arg1, 0, 0xC);
    subaddierouteDll_resetSearchObstacles(arg0, arg1);
}

void subaddierouteDll_resetSearchObstacles(Actor *arg0, Struct_subaddierouteDll_Out *arg1) {
    arg1->unk6 = 0;
    arg1->unk8 = NULL;
}

s32 subaddierouteDll_isUpdateFrame(void **arg0) {
    s32 sp1C;

    sp1C = ((u32) (*(u16 *)((s8 *)(*arg0) + 0x12)) >> 1) & 3;
    return main_getFrameCountBits(3) == sp1C;
}

void subaddierouteDll_updateYawToPoint(Actor *arg0, s16 *arg1, f32 arg2, f32 arg3, f32 arg4) {
    f32 sp1C[3];

    ml_vec3s_to_vec3f(sp1C, arg1);
    arg0->unk54 = ml_normalizeAngle_f(ml_getYawBetween(arg0->position, sp1C) + 180.0f);
    if (!actor_isNearIdealYaw(arg0, 40.0f)) {
        func_80102BF8(arg0, arg2, arg3, arg4);
    }
}

void subaddierouteDll_updateIdealYaw(Actor *arg0, s16 *arg1, s32 arg2, f32 arg3, f32 arg4, f32 arg5) {
    if (arg2 & 4) {
        subaddierouteDll_updateYawToPoint(arg0, arg1, arg3, arg4, arg5);
    } else {
        func_80102BF8(arg0, arg3, arg4, arg5);
    }
}

s32 subaddierouteDll_updateRandomYaw(Actor *arg0, void *arg1, s32 arg2, s32 arg3, f32 arg4, s32 arg5, s32 arg6) {
    if (arg2 & 0x1C) {
        return 0;
    }
    return actor_setRandomIdealYawAtInterval(arg0, arg3, 0, arg4, arg5, arg6);
}

s32 subaddierouteDll_checkNodeCrossing(Actor *arg0, Struct_subaddierouteDll_Out *arg1, f32 arg2, f32 arg3, s32 arg4) {
    f32 sp64[3];
    f32 sp5C[2];
    s32 route;
    s32 i;
    s32 count;
    Struct_subaddierouteDll_Node *node;

    route = arg0->unk70_25 - 1;
    count = gcbound_getRouteCount(route);
    if (count == 0) {
        return 1;
    }
    ml_vec3f_getVecFromYaw(sp64, arg2, arg3);
    for (i = count - 1; i >= 0; i--) {
        node = gcbound_getRoutePoint(route, i);
        if (ml_getLineCircleHitsXZ(arg0->position, sp64, node->position, node->unkC, sp5C) == 2
            && sp5C[0] >= 0.0f && sp5C[1] >= 0.0f && ml_min_f(sp5C[0], sp5C[1]) < 1.0f) {
            arg1->unk6 |= 2;
            return 0;
        }
    }
    return 1;
}

s32 subaddierouteDll_isRouteDirectionBlocked(Actor *arg0, Struct_subaddierouteDll_Out *arg1, f32 arg2, f32 arg3, s32 arg4) {
    f32 sp94[3];
    f32 sp88[3];
    f32 sp7C[3];
    f32 sp74[2];
    s32 index = arg0->unk70_4 - 1;
    s32 route = arg0->unk70_25 - 1;
    Struct_subaddierouteDll_Node *node;

    ml_vec3f_copy(sp88, arg0->position);
    ml_vec3f_getVecFromYaw(sp7C, arg2, arg3);
    ml_vec3f_copy(sp88, arg0->position);
    sp94[0] = sp88[0] + sp7C[0];
    sp94[2] = sp88[2] + sp7C[2];
    B_808018E0_subaddierouteDll[0] = index;
    B_808018E0_subaddierouteDll[1] = -1;
    do {
        node = func_800CC63C(route, index);
        if (ml_vec3f_within_horizontal_distance(node->position, node->unkC, sp94)) {
            return 1;
        }
        switch (ml_getLineCircleHitsXZ(sp88, sp7C, node->position, node->unkC, sp74)) {
            case 0:
                return 1;
            case 1:
                if (sp74[0] < 0.0f) {
                    return 1;
                }
                break;
            case 2:
                sp74[0] = ml_max_f(sp74[0], sp74[1]);
                if (sp74[0] < 0.0f) {
                    return 1;
                }
                break;
        }
        sp88[0] += sp7C[0] * sp74[0];
        sp88[2] += sp7C[2] * sp74[0];
        sp7C[0] -= sp7C[0] * sp74[0];
        sp7C[2] -= sp7C[2] * sp74[0];
        index = subaddierouteDll_findNeighborNode(sp88, route, index, B_808018E0_subaddierouteDll);
    } while (index != -1);
    arg1->unk6 |= 1;
    return 0;
}

s32 subaddierouteDll_checkFloorCollision(Actor *arg0, Struct_subaddierouteDll_Out *arg1, f32 arg2, f32 arg3, s32 arg4) {
    f32 sp44[3];
    f32 sp38[3];
    f32 sp2C[3];
    f32 sp28;
    f32 *position = arg0->position;

    if (!(arg4 & 0x2000) && !gcbound_isRouteEnabled(arg0->unk70_25 - 1, arg0->unk70_4 - 1)) {
        return 1;
    }
    ml_vec3f_copy(sp38, position);
    ml_vec3f_copy(sp44, position);
    ml_translateAngleDist(sp44, arg2, arg3);
    sp44[1] = sp38[1] += 0.6f * actorMarker_getCollisionRadius(arg0->marker);
    if (mapModel_checkFloorCollision(sp38, sp44, sp2C, arg0->unk14)) {
        if (ml_getYawFromVector(sp2C, &sp28)) {
            arg1->unk6 |= (ml_balancedNormalizeAngle_diff_f(arg2 + 180.0f, sp28) > 0.0f) ? 0x10 : 8;
        }
        return 0;
    }
    return 1;
}

s32 subaddierouteDll_findOpenRouteDirection(Actor *actor, Struct_subaddierouteDll_Out *arg1, f32 arg2, f32 arg3, f32 arg4, s32 arg5) {
    s32 *path;
    f32 temp;
    f32 left;
    f32 right;
    f32 step;
    f32 step2;
    s32 i;

    subaddierouteDll_resetSearchObstacles(actor, arg1);
    if (arg5 & 0x1000) {
        arg4 = subaddierouteDll_getSearchDistance(actor, arg4);
    }
    path = cube_getNearbyCubesWithBoundary(actor->position);
    if (arg5 & 0x800) {
        subaddierouteDll_findNearbyActor(actor, arg1, arg2, arg5, path);
    }
    if (arg5 & 0x4000) {
        temp = arg2;
        arg2 = arg3;
        arg3 = temp;
    }
    left = ml_balancedNormalizeAngle_diff_f(arg3, arg2);
    if (subaddierouteDll_isRouteDirectionClear(actor, arg1, arg2, arg4, arg5, path)) {
        return 1;
    }
    if (left < 0.0f) {
        step = -30.0f;
        step2 = 30.0f;
    } else {
        step = 30.0f;
        step2 = -30.0f;
    }
    left = right = arg2;
    for (i = 4; i != 0; i--) {
        left = ml_normalizeAngle_f(left + step);
        if (subaddierouteDll_isRouteDirectionClear(actor, arg1, left, arg4, arg5, path)) {
            return 1;
        }
        right = ml_normalizeAngle_f(right + step2);
        if (subaddierouteDll_isRouteDirectionClear(actor, arg1, right, arg4, arg5, path)) {
            return 1;
        }
    }
    return 0;
}

s32 subaddierouteDll_findNearbyActor(Actor *actor, Struct_subaddierouteDll_Out *arg1, f32 arg2, s32 arg3, s32 *arg4) {
    f32 sp64[3];
    f32 temp_f20;
    ActorMarker *temp_s1;
    Struct_subaddierouteDll_Sphere sp4C;
    Struct_subaddierouteDll_Cube *node;
    Struct_subaddierouteDll_Cube *end;

    temp_f20 = actorMarker_getCollisionRadius(actor->marker) * 0.7f;
    ml_vec3f_copy(sp64, actor->position);
    ml_vec3f_add_3s(sp64, (s16 *)((u8 *)actor->marker + 0x1E));
    ml_translateAngleDist(sp64, arg2, 0.6f * temp_f20);
    if (arg4 == NULL) {
        arg4 = cube_getNearbyCubesWithBoundary(actor->position);
    }
    for (; *arg4 != 0; arg4++) {
        node = cube_getProps(*arg4);
        end = cube_getPropsEnd(*arg4);
        for (; node < end; node++) {
            if (node->unk8 & 1) {
                temp_s1 = node->unk0;
                if (subaddierouteDll_setActorSearchSphere(actor, temp_s1, arg3, &sp4C)) {
                    if (ml_vec3f_distance_sq(sp64, sp4C.unk0) < (temp_f20 + sp4C.unkC) * (temp_f20 + sp4C.unkC)) {
                        ml_vec3f_to_vec3s(arg1->unk0, sp4C.unk0);
                        arg1->unk6 |= 4;
                        arg1->unk8 = temp_s1;
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

s32 subaddierouteDll_findNeighborNode(f32 *arg0, s32 arg1, s32 arg2, s16 *arg3) {
    s16 *temp;
    Struct_subaddierouteDll_Node *node;
    u8 *neighbour;
    s32 count;
    s32 found;
    s32 i;
    s32 j;

    temp = heap_getHandlePointer(((Struct_subaddierouteDll_Route *)heap_getHandlePointer(*(s16 *)actor_getRouteList()))[arg1].unk0);
    neighbour = temp[arg2] + (u8 *)temp;
    count = *neighbour++;
    for (i = 0; i < count; i++, neighbour++) {
        found = FALSE;
        for (j = 0; arg3[j] != -1; j++) {
            if (!found && arg3[j] == *neighbour) {
                found = TRUE;
            }
        }
        if (!found) {
            node = func_800CC63C(arg1, *neighbour);
            if (ml_vec3f_within_horizontal_distance(node->position, node->unkC, arg0)) {
                arg3[j] = *neighbour;
                arg3[j + 1] = -1;
                return i;
            }
        }
    }
    return -1;
}

s32 subaddierouteDll_checkRouteHeight(Actor *actor, f32 *arg1, s32 arg2, s32 arg3) {
    s32 count;
    s32 i;
    Struct_subaddierouteDll_Node *node;
    s32 route = actor->unk70_25 - 1;
    s32 index = actor->unk70_4 - 1;
    s16 *handle = actor_getRouteList();
    u8 *neighbour;
    s16 *temp;

    count = gcbound_getRouteCount(route);
    for (i = 0; i < count; i++) {
        node = gcbound_getRoutePoint(route, i);
        if (node->position[1] - node->unkE < actor->position[1] && actor->position[1] < node->position[1] + node->unkE
            && ml_vec3f_within_horizontal_distance(node->position, node->unkC, actor->position)) {
            ml_vec3f_copy(actor->position, arg1);
            return 1;
        }
    }
    node = func_800CC63C(route, index);
    if (node->position[1] - node->unkE < actor->position[1] && actor->position[1] < node->position[1] + node->unkE
        && ml_vec3f_within_horizontal_distance(node->position, node->unkC, actor->position)) {
        return 0;
    }
    temp = heap_getHandlePointer(((Struct_subaddierouteDll_Route *)heap_getHandlePointer(*handle))[route].unk0);
    neighbour = temp[index] + (u8 *)temp;
    count = *neighbour++;
    for (i = 0; i < count; i++, neighbour++) {
        node = func_800CC63C(route, *neighbour);
        if (node->position[1] - node->unkE < actor->position[1] && actor->position[1] < node->position[1] + node->unkE
            && ml_vec3f_within_horizontal_distance(node->position, node->unkC, actor->position)) {
            actor->unk70_4 = *neighbour + 1;
            return 0;
        }
    }
    ml_vec3f_copy(actor->position, arg1);
    return 1;
}

s32 subaddierouteDll_avoidRouteNodes(Actor *actor, f32 *arg1, s32 arg2, s32 arg3) {
    s32 count;
    s32 i;
    s32 index;
    s32 route = actor->unk70_25 - 1;
    s32 j;
    Struct_subaddierouteDll_Node *node;
    u8 *neighbour;
    s16 *handle;
    s16 *temp;

    index = actor->unk70_4 - 1;
    handle = actor_getRouteList();
    count = gcbound_getRouteCount(route);
    for (i = 0; i < count; i++) {
        node = gcbound_getRoutePoint(route, i);
        if (ml_isPointInCylinder(node->position, node->unkC, node->unkE, -node->unkE, actor->position)) {
            if (arg3 & 2) {
                ml_vec3f_copy(actor->position, arg1);
                return 1;
            }
            if (!actor_findAvoidancePosition(actor->position, arg1, node->position, node->unkC)) {
                return 1;
            }
            for (j = 0; j < count; j++) {
                node = gcbound_getRoutePoint(route, j);
                if (j != i && ml_vec3f_within_horizontal_distance(node->position, node->unkC, actor->position)) {
                    ml_vec3f_copy(actor->position, arg1);
                    return 1;
                }
            }
            break;
        }
    }
    node = func_800CC63C(route, index);
    if (ml_isPointInCylinder(node->position, node->unkC, node->unkE, -node->unkE, actor->position)) {
        return 0;
    }
    temp = heap_getHandlePointer(((Struct_subaddierouteDll_Route *)heap_getHandlePointer(*handle))[route].unk0);
    neighbour = temp[index] + (u8 *)temp;
    count = *neighbour++;
    for (i = 0; i < count; i++, neighbour++) {
        node = func_800CC63C(route, *neighbour);
        if (ml_isPointInCylinder(node->position, node->unkC, node->unkE, -node->unkE, actor->position)) {
            actor->unk70_4 = *neighbour + 1;
            return 0;
        }
    }
    ml_vec3f_copy(actor->position, arg1);
    return 1;
}

s32 subaddierouteDll_isRouteDirectionClear(Actor *actor, Struct_subaddierouteDll_Out *arg1, f32 arg2, f32 arg3, s32 arg4, s32 *arg5) {
    if (!(arg4 & 0x200) && !subaddierouteDll_checkNodeCrossing(actor, arg1, arg2, arg3, arg4)) {
        return 0;
    }
    if (!(arg4 & 0x100) && !subaddierouteDll_isRouteDirectionBlocked(actor, arg1, arg2, arg3, arg4)) {
        return 0;
    }
    if (!(arg4 & 0x400) && !subaddierouteDll_checkFloorCollision(actor, arg1, rand_iBounded(-20, 20) + arg2, arg3, arg4)) {
        return 0;
    }
    actor->unk54 = arg2;
    return 1;
}

s32 subaddierouteDll_getActorSearchType(Actor *arg0, ActorMarker *arg1, s32 arg2) {
    if (arg1 == arg0->marker) {
        return 2;
    }
    if ((arg2 & 2) && arg1->unk18_16) {
        return actorList_getFromMarker(arg1)->unk64_31 ? 0 : 4;
    }
    if ((arg2 & 1) && !arg1->unk24_22) {
        return 1;
    }
    return 3;
}

s32 subaddierouteDll_setActorSearchSphere(Actor *arg0, ActorMarker *arg1, s32 arg2, Struct_subaddierouteDll_Sphere *arg3) {
    s32 type = subaddierouteDll_getActorSearchType(arg0, arg1, arg2);
    Actor *other;

    switch (type) {
        case 0:
            other = actorList_getFromMarker(arg1);
            arg3->unkC = actorMarker_getCollisionRadius(arg0->marker) * 0.7f;
            ml_vec3f_copy(arg3->unk0, other->position);
            ml_vec3f_add_3s(arg3->unk0, (s16 *)((u8 *)arg1 + 0x1E));
            return 1;
        case 1:
            arg3->unkC = activePlayer_getFirstHitSpherePosition(arg3->unk0) * 4.0f;
            return 1;
        default:
            return 0;
    }
}

f32 subaddierouteDll_getSearchDistance(Actor *arg0, f32 arg1) {
    f32 speed = ml_min_f(arg1, ml_approxHorizontalDistance(arg0->position, &arg0->actorDataf[0]));

    return ml_max_f(speed, arg0->scale * 1.2f * (u32)(u16)arg0->unk62);
}
