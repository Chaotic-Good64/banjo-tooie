#include "core2/1EEC090.h"

s32 camera_findNearestHit(Struct_1EEC090_View *arg0) {
    s32 i;
    s32 best;
    f32 value;
    f32 temp;

    value = -1.0f;
    best = -1;
    for (i = 0; i < 7; i++) {
        if (arg0->unk48[i].unk8) {
            temp = arg0->unk48[i].unk4;
            if ((best == -1) || (temp < value)) {
                value = temp;
                best = i;
            }
        }
    }
    return best;
}

void camera_getFrustumPlane();

void camera_scaleDirection(f32 *arg0, f32 *arg1, f32 arg2, s32 arg3) {
    if (arg3 != 0) {
        camera_getFrustumPlane(arg0, arg1, arg3 - 1);
    } else {
        camera_getRotation(arg0, arg1);
    }
    ml_vec3f_apply_scale(arg1, arg2);
}

s32 camera_findCollision(Struct_1EEC090_View *arg0, s32 arg1, f32 arg2, s32 arg3, s32 arg4) {
    f32 sp6C[3];
    f32 position[3];
    f32 direction[3];
    f32 distance;
    f32 sp44[3];
    Struct_1EEC090_Triangle *hit;
    s32 i;
    f32 sp30[3];

    if (arg3 == 0) {
        return camera_findNearestHit(arg0);
    }
    camera_getPositionAndRotation(arg1, position, direction);
    if (arg0->unk3 && ml_vec3f_dot_product(direction, arg0->unk3C) < 0.1f) {
        ml_getdiff_vec3f(sp30, position, arg0->unk14[0]);
        distance = ml_vec3f_dot_product(sp30, arg0->unk3C);
        arg0->unk48[6].unk0 = arg0->unk38;
        arg0->unk48[6].unk8 = TRUE;
        arg0->unk48[6].unk4 = distance;
    } else {
        arg0->unk48[6].unk0 = 0;
        arg0->unk48[6].unk4 = -1.0f;
        arg0->unk48[6].unk8 = FALSE;
    }
    camera_scaleDirection((f32 *)arg1, sp6C, arg2, arg0->unk0);
    ml_vec3f_add(sp6C, position);
    hit = (Struct_1EEC090_Triangle *)collision_findLineHit(position, sp6C, sp44, arg4);
    if (hit != NULL) {
        distance = ml_vec3f_distance(position, sp6C);
        ml_vec3f_subtract(sp6C, position);
        arg0->unk48[arg0->unk0].unk0 = hit->unk8;
        arg0->unk48[arg0->unk0].unk8 = TRUE;
    } else {
        distance = -1.0f;
        arg0->unk48[arg0->unk0].unk0 = 0;
        arg0->unk48[arg0->unk0].unk8 = FALSE;
    }
    arg0->unk48[arg0->unk0].unk4 = distance;
    arg0->unk0++;
    if (arg0->unk0 >= 6) {
        arg0->unk0 = 0;
    }
    arg0->unk2 = FALSE;
    for (i = 0; i < 7; i++) {
        if (arg0->unk48[i].unk0) {
            if (arg0->unk48[i].unk0 & 0x20020) {
                arg0->unk2 = TRUE;
            } else {
                arg0->unk2 = FALSE;
                break;
            }
        }
    }
    return camera_findNearestHit(arg0);
}

s32 camera_testSphere(s32 arg0, f32 *arg1, f32 arg2, f32 *arg3) {
    f32 position[3];
    f32 direction[3];
    f32 sp1C[3];
    f32 distance;

    camera_getPositionAndRotation(arg0, position, direction);
    ml_getdiff_vec3f(sp1C, arg1, position);
    distance = ml_vec3f_dot_product(sp1C, direction) - arg2;
    if (distance < *arg3 && camera_isSphereVisible(arg0, arg1, arg2)) {
        *arg3 = distance;
        return TRUE;
    }
    return FALSE;
}


f32 camera_getCharacterRadiusScale(s32 arg0) {
    if (character_getTransform(arg0) == 0xD) {
        return 1.1f;
    }
    return 0.8f;
}

s32 camera_testCharacters(s32 arg0, f32 *arg1) {
    s32 i;
    s32 result;
    f32 position[3];
    f32 radius;

    result = FALSE;
    for (i = 0; i < character_getMaxCharacters(); i++) {
        if (character_existsAtIndex(i) && character_existsAtIndex(i) && func_800F6438(i) && character_isInControlState(i) && func_800F6690(i)) {
            radius = bacamera_getCharacterFocus(camera_getPlayerCamera(character_getCameraIndex(i)), position);
            result |= camera_testSphere(arg0, position, camera_getCharacterRadiusScale(i) * radius, arg1);
        }
    }
    return result;
}

Actor* actorList_getFromMarker(ActorMarker *);

typedef struct {
    ActorMarker *unk0;
    s32 unk4;
    u32 pad8_5 : 27;
    u32 unk8_4 : 1;
    u32 unk8_3 : 1;
    u32 pad8_1 : 2;
    u32 unk8_0 : 1;
} Struct_8011458C_prop;

s32 *cube_getNearbyCubesWithBoundary(s32);
Struct_8011458C_prop *cube_getProps(s32);
Struct_8011458C_prop *cube_getPropsEnd(s32);
f32 actorMarker_getClosestPoint(ActorMarker *, f32 *);
s32 camera_testSphere(s32, f32 *, f32, f32 *);

s32 camera_testProps(s32 arg0, s32 arg1, f32 *arg2) {
    s32 *node;
    s32 result;
    Struct_8011458C_prop *prop;
    Struct_8011458C_prop *end;
    ActorMarker *marker;
    f32 sp60[3];
    Actor *actor;

    for (node = cube_getNearbyCubesWithBoundary(arg1), result = FALSE; *node != 0; node++) {
        prop = cube_getProps(*node);
        end = cube_getPropsEnd(*node);
        for (; prop < end; prop++) {
            if (prop->unk8_4 && prop->unk8_0 && !prop->unk8_3 && (marker = prop->unk0, marker->unk18_16) && marker->unk14 != 0 && marker->unk14 != 0xFFFF) {
                actor = actorList_getFromMarker(marker);
                if (actor->unk94_14 && !actor->unk64_17 && !actor_hasStorageState(actor)) {
                    if (camera_testSphere(arg0, sp60, actorMarker_getClosestPoint(marker, sp60) * 0.8f, arg2)) {
                        result = TRUE;
                        if (*arg2 < 0.0f) {
                            *arg2 = 0.0f;
                            break;
                        }
                    }
                }
            }
        }
        if (prop < end) {
            break;
        }
    }
    if (result && *arg2 < 25.0f) {
        *arg2 = 25.0f;
    }
    return result;
}

s32 gctransitionDll_isMapTransitionActive();


f32 camera_getMaxClipDistance(void);
s32 camera_findCollision(Struct_1EEC090_View *, s32, f32, s32, s32);

f32 camera_getClipDistance(Struct_1EEC090_View *arg0, s32 arg1, s32 arg2, f32 *arg3) {
    f32 sp44;
    f32 distance;
    f32 minimum;
    s32 index;
    s32 pad[2];

    index = camera_findCollision(arg0, arg1, ml_max_f(350.0f, arg0->unkC), 1, 0x820020);
    distance = arg0->unkC;
    if (index != -1) {
        distance = ml_min_f(distance, arg0->unk48[index].unk4 * 0.8f - 15.0f);
    }
    sp44 = distance;
    if (camera_testCharacters(arg1, &sp44)) {
        sp44 = (sp44 < 0.0f) ? 0.0f : sp44;
        distance = ml_min_f(distance, sp44);
    }
    sp44 = distance;
    if (distance > 25.0f && camera_testProps(arg1, (s32)arg3, &sp44)) {
        distance = ml_min_f(distance, sp44);
    }
    if (gctransitionDll_isMapTransitionActive()) {
        distance = ml_min_f(distance, camera_getMaxClipDistance() * 0.8f);
    }
    minimum = arg0->unk2 ? 25.0f : 10.0f;
    if (distance < minimum) {
        distance = minimum;
    }
    return distance;
}

void camera_updateViewClipDistances(Struct_1EEC090_View *arg0, s32 arg1, s32 arg2) {
    f32 position[3];
    f32 direction[3];
    s32 min[3];
    s32 max[3];
    s32 view;
    s32 i;
    f32 sp5C[3];
    f32 sp50[3];
    f32 scale;

    view = camera_getPointer(arg1);
    mapModel_getCollisionBounds(min, max);
    camera_getPositionAndRotation(view, position, direction);
    if (mapMirror_isReflectionVisible()) {
        ml_vec3i_to_vec3f(sp5C, min);
        ml_vec3i_to_vec3f(sp50, max);
        mapMirror_transformPoint(sp5C, sp5C);
        mapMirror_transformPoint(sp50, sp50);
        for (i = 0; i < 3; i++) {
            if (sp5C[i] < min[i]) {
                min[i] = sp5C[i];
            }
            if (max[i] < sp50[i]) {
                max[i] = sp50[i];
            }
            if (max[i] < sp5C[i]) {
                max[i] = sp5C[i];
            }
            if (sp50[i] < min[i]) {
                min[i] = sp50[i];
            }
        }
    }
    arg0->unk10 = coords_getBoxForwardExtent(min, max, position, direction) + 100.0f;
    if (arg0->unk10 < 1000.0f) {
        arg0->unk10 = 1000.0f;
    } else if (arg0->unk10 > 32000.0f) {
        arg0->unk10 = 32000.0f;
    }
    arg0->unkC = arg0->unk10 * 0.0078125f;
    if (arg0->unk8 > 0.0f) {
        arg0->unkC = arg0->unk8;
    } else if (arg0->unkC < 10.0f) {
        arg0->unkC = 10.0f;
    } else {
        arg0->unkC = ml_min_f(arg0->unkC, camera_getClipDistance(arg0, view, arg1, position));
    }
    scale = 1.0f / camera_getZoomScale(gcbound_getViewport(arg2));
    if (scale != 1.0f) {
        arg0->unkC *= scale;
        arg0->unk10 *= scale;
    }
    if (arg0->unk8 > 0.0f && arg0->unk4) {
        arg0->unk4 = 0;
        arg0->unk8 = 0.0f;
    }
    arg0->unk3 = FALSE;
}

void* heap_alloc(s32 size);

Struct_1EEC090_View *camera_newViewState(void) {
    Struct_1EEC090_View *view;
    s32 i;

    view = heap_alloc(sizeof(Struct_1EEC090_View));
    view->unk2 = 0;
    view->unk0 = 0;
    view->unk3 = 0;
    view->unk4 = 0;
    view->unk8 = 0.0f;
    for (i = 0; i < 7; i++) {
        view->unk48[i].unk0 = 0;
        view->unk48[i].unk4 = -1.0f;
        view->unk48[i].unk8 = FALSE;
    }
    return view;
}

void camera_freeViewState(void* arg0) 
{
    heap_free(arg0);
}
void camera_getClipPlanes(Struct_1EEC090_View *b, f32 *arg1, f32 *arg2) {
    *arg1 = b->unkC;
    *arg2 = b->unk10;
}

void camera_setPersistentClipOverride(Struct_1EEC090_View *b, f32 arg1) {
    b->unk4 = 0;
    b->unk8 = arg1;
}

void camera_setClipOverrideOnce(Struct_1EEC090_View *b, f32 arg1) {
    b->unk4 = 1;
    b->unk8 = arg1;
}

void* camera_defragViewState(void* arg0) 
{
    return defrag(arg0);
}
void camera_setCollisionCache(Struct_1EEC090_View *arg0, s32 *arg1, s32 arg2, f32 *arg3) {
    s32 var_s0;
    s32 *var_s2;
    f32 *var_s1;
    if (!(arg2 & 0x40000)) {
        var_s0 = 0;
        var_s1 = &arg0->unk14[0][0];
        var_s2 = arg1;
        do {
            ml_vec3f_copy(var_s1, (f32 *)var_s2);
            var_s0 += 0xC;
            var_s1 += 3;
            var_s2 += 3;
        } while (var_s0 != 0x24);
        ml_vec3f_copy(arg0->unk3C, arg3);
        arg0->unk38 = arg2;
        arg0->unk3 = 1;
    }
}
