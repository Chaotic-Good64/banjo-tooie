#include "core2/1EA6B20.h"

void cube_getBounds(s32 *, s32 *, f32 *, f32 *, f32);
s32 cube_getAtCoordinates(s32 *);
s32 cube_getBoundary(void);

// The markers actor_findWithinSpheres found, and which of its spheres touched them.
typedef struct {
    ActorMarker *unk0[0x20];
    u8 unk80[0x20];
} Struct_8012AF70;

typedef struct {
    ActorMarker *marker;
    s32 unk4;
    u32 pad8_5 : 27;
    u32 unk8_4 : 1;
    u32 unk8_1 : 3;
    u32 unk8_0 : 1;
} ActorProp_1EA6B20;

typedef struct {
    u8 pad0[0xC];
    s32 (*unkC)(ActorMarker *, f32 *, f32, f32 *, s32);
} CollisionCallbacks_1EA6B20;

typedef struct {
    u8 pad0[0x10];
    s32 (*unk10)(ActorMarker *, ActorMarker *); // whether the marker wants to be touched
} MarkerCallbacks_1EA6B20;

extern Struct_8012AF70 D_8012AF70;
extern f32 D_8012B010;

s32 *cube_getNearbyCubesWithBoundary(f32 *);
s16 collision_getSourceKind(s32 *);
ActorProp_1EA6B20 *cube_getProps(s32);
ActorProp_1EA6B20 *cube_getPropsEnd(s32);
s32 map_findCubeSweptSphereCollision(s32, f32 *, f32 *, f32, f32 *, s32, s32);
f32 _subaddiecustomhits_getRadius(Actor *, f32 *);
f32 ml_vec3f_distance(f32 *, f32 *);
f32 ml_vec3f_distance_sq(f32 *, f32 *);
void ml_vec3f_interpolate(f32 *, f32 *, f32 *, f32);

void mapCollision_setSearchRadius(f32 arg0)
{
    D_8012B010 = arg0;
}

s32 map_findCubeLineCollision(s32, f32 *, f32 *, f32 *, u32);

s32 mapCollision_findLineHit(f32 volume_p1[3], f32 volume_p2[3], f32 arg2[3], u32 arg3) {
    s32 cube_indx[3];
    s32 min[3];
    s32 max[3];
    s32 temp_v0;
    s32 var_s5;

    var_s5 = 0;
    cube_getBounds(min, max, volume_p1, volume_p2, D_8012B010);
    min[1] -= 1;
    for (cube_indx[2] = min[2]; cube_indx[2] <= max[2]; cube_indx[2]++) {
        for (cube_indx[1] = min[1]; cube_indx[1] <= max[1]; cube_indx[1]++) {
            for (cube_indx[0] = min[0]; cube_indx[0] <= max[0]; cube_indx[0]++) {
                temp_v0 = map_findCubeLineCollision(cube_getAtCoordinates(cube_indx), volume_p1, volume_p2, arg2, arg3);
                if (temp_v0 != 0) {
                    var_s5 = temp_v0;
                }
            }
        }
    }
    temp_v0 = map_findCubeLineCollision(cube_getBoundary(), volume_p1, volume_p2, arg2, arg3);
    if (temp_v0 != 0) {
        var_s5 = temp_v0;
    }
    return var_s5;
}

s32 mapCollision_findSweptSphereHit(f32 volume_p1[3], f32 volume_p2[3], f32 radius, f32 arg3[3], s32 arg4, s32 arg5) {
    s32 cube_indx[3];
    s32 min[3];
    s32 max[3];
    s32 pad;
    s32 temp_v0;
    s32 var_s6;

    var_s6 = 0;
    cube_getBounds(min, max, volume_p1, volume_p2, radius + D_8012B010);
    min[1] -= 1;
    for (cube_indx[0] = min[0]; cube_indx[0] <= max[0]; cube_indx[0]++) {
        for (cube_indx[1] = min[1]; cube_indx[1] <= max[1]; cube_indx[1]++) {
            for (cube_indx[2] = min[2]; cube_indx[2] <= max[2]; cube_indx[2]++) {
                temp_v0 = map_findCubeSweptSphereCollision(cube_getAtCoordinates(cube_indx), volume_p1, volume_p2, radius, arg3, arg4, arg5);
                if (temp_v0 != 0) {
                    var_s6 = temp_v0;
                }
                continue;
            }
        }
    }
    temp_v0 = map_findCubeSweptSphereCollision(cube_getBoundary(), volume_p1, volume_p2, radius, arg3, arg4, arg5);
    if (temp_v0 != 0) {
        var_s6 = temp_v0;
    }
    return var_s6;
}

s32 map_findCubeSphereCollision(s32, f32 *, f32, f32 *, u32);

s32 mapCollision_findSphereHit(f32 position[3], f32 radius, f32 arg2[3], u32 arg3) {
    s32 cube_indx[3];
    s32 min[3];
    s32 max[3];
    s32 pad;
    s32 temp_v0;
    s32 var_s5;

    var_s5 = 0;
    cube_getBounds(min, max, position, position, radius + D_8012B010);
    min[1] -= 1;
    for (cube_indx[0] = min[0]; cube_indx[0] <= max[0]; cube_indx[0]++) {
        for (cube_indx[1] = min[1]; cube_indx[1] <= max[1]; cube_indx[1]++) {
            for (cube_indx[2] = min[2]; cube_indx[2] <= max[2]; cube_indx[2]++) {
                temp_v0 = map_findCubeSphereCollision(cube_getAtCoordinates(cube_indx), position, radius, arg2, arg3);
                if (temp_v0 != 0) {
                    var_s5 = temp_v0;
                }
            }
        }
    }
    temp_v0 = map_findCubeSphereCollision(cube_getBoundary(), position, radius, arg2, arg3);
    if (temp_v0 != 0) {
        var_s5 = temp_v0;
    }
    return var_s5;
}

// Moves a sphere in count steps; TRUE if it touches the marker on the way.
s32 mapCollision_intersectsPath(ActorMarker *marker, f32 start[3], f32 radius, f32 step[3], s32 count) {
    CollisionCallbacks_1EA6B20 *callbacks;
    f32 position[3];
    s32 i;
    f32 normal[3];
    s32 hit;
    f32 markerRadius;
    f32 center[3];

    callbacks = (marker->unkC != 0) ? ((CollisionCallbacks_1EA6B20 *(*)(void)) marker->unkC)() : NULL;
    ml_vec3f_copy(position, start);
    for (i = 0; i < count; i++) {
        if (callbacks != NULL && callbacks->unkC != NULL) {
            hit = callbacks->unkC(marker, position, radius, normal, marker->unk18_1);
            if (hit != 0) {
                marker->unk18_17 = hit;
                return TRUE;
            }
        } else {
            markerRadius = actorMarker_getClosestPoint(marker, center);
            if (ml_vec3f_distance_sq(position, center) < (markerRadius + radius) * (markerRadius + radius)) {
                return TRUE;
            }
        }
        ml_vec3f_add(position, step);
    }
    return FALSE;
}

// The nearest marker that a sphere touches on its way from start to end.
ActorMarker *actor_findNearestAlongPath(ActorMarker *arg0, f32 start[3], f32 end[3], f32 radius) {
    ActorProp_1EA6B20 *prop;
    ActorProp_1EA6B20 *propEnd;
    s32 count;
    f32 delta[3];
    f32 direction[3];
    f32 offset[3];
    f32 fullStep[3];
    ActorMarker *found;
    f32 step[3];
    f32 position[3];
    s32 *cube;
    f32 middle[3];
    f32 distance;
    f32 length;
    s32 mask;
    ActorMarker *marker;
    Actor *actor;
    f32 pad2;
    f32 nearest;
    f32 reach;
    MarkerCallbacks_1EA6B20 *callbacks;
    f32 center[3];
    s32 pad[2];

    mask = collision_getSourceKind(NULL) ? 1 << (collision_getSourceKind(NULL) + 0x1F) : 0;
    ml_getdiff_vec3f(delta, end, start);
    length = ml_vec3f_magnitude(delta);
    ml_vec3f_getNormalized(direction, delta);
    reach = radius + radius;
    count = length / reach;
    if (count <= length / reach) {
        count++;
    }
    ml_vec3f_interpolate(middle, start, end, 0.5f);
    cube = cube_getNearbyCubesWithBoundary(middle);
    found = NULL;
    nearest = 0.0f;
    ml_getScaledVec3f(fullStep, direction, reach);
    ml_getScaledVec3f(offset, fullStep, (length / reach - (s32) (length / reach)) * 0.5f);
    ml_vec3f_copy(step, offset);
    ml_vec3s_to_vec3f(position, arg0->unk1E);
    ml_vec3f_add(position, start);
    ml_vec3f_add(position, step);
    ml_vec3f_copy(step, fullStep);
    for (; *cube != 0; cube++) {
        prop = cube_getProps(*cube);
        propEnd = cube_getPropsEnd(*cube);
        for (; prop < propEnd; prop++) {
            if (!prop->unk8_4 || !prop->unk8_0) {
                continue;
            }
            marker = prop->marker;
            if (!marker->unk28_9 || arg0 == marker || marker->unk14 == 0 || marker->unk14 == 0xFFFF || !marker->unk18_16) {
                continue;
            }
            actor = actorList_getFromMarker(marker);
            if (actor->unk64_17 || (actor->unk64_0 & mask)) {
                continue;
            }
            reach = count * radius * 1.1f;
            distance = _subaddiecustomhits_getRadius(actor, center);
            if (ml_vec3f_distance_sq(center, middle) > (distance + reach) * (distance + reach)) {
                continue;
            }
            reach = ml_vec3f_distance_sq(center, position);
            if (found != NULL && nearest < reach) {
                continue;
            }
            callbacks = (MarkerCallbacks_1EA6B20 *) actorMarker_getCallbacks(marker);
            if (callbacks->unk10 != NULL && !callbacks->unk10(marker, arg0)) {
                continue;
            }
            if (mapCollision_intersectsPath(marker, position, radius, step, count)) {
                found = marker;
                nearest = reach;
            }
        }
    }
    return found;
}

s32 actor_findWithinSpheres(ActorMarker *arg0, f32 (*centers)[3], f32 *radii, s32 count) {
    s32 found;
    s32 *cube;
    f32 middle[3];
    f32 radius;
    f32 distance;
    f32 center[3];
    s32 i;
    s32 mask;
    Actor *actor;
    MarkerCallbacks_1EA6B20 *table;
    CollisionCallbacks_1EA6B20 *callbacks;
    ActorProp_1EA6B20 *prop;
    ActorProp_1EA6B20 *end;
    ActorMarker *marker;
    s32 hit;
    f32 normal[3];
    f32 farthest;
    s32 pad;

    if (&prop) {}
    found = 0;
    mask = collision_getSourceKind(NULL) ? 1 << (collision_getSourceKind(NULL) + 0x1F) : 0;
    ml_vec3f_copy(middle, centers[0]);
    for (i = 1; i < count; i++) {
        ml_vec3f_add(middle, centers[i]);
    }
    ml_vec3f_apply_scale(middle, 1.0f / count);
    radius = radii[0] + ml_vec3f_distance(middle, centers[0]);
    for (i = 1; i < count; i++) {
        farthest = radii[i] + ml_vec3f_distance(middle, centers[i]);
        if (radius < farthest) {
            radius = farthest;
        }
    }
    radius *= 1.1f;
    for (cube = cube_getNearbyCubesWithBoundary(middle); *cube != 0; cube++) {
        prop = cube_getProps(*cube);
        end = cube_getPropsEnd(*cube);
        for (; prop < end; prop++) {
            if (!prop->unk8_4 || !prop->unk8_0) {
                continue;
            }
            marker = prop->marker;
            if (!marker->unk28_9 || arg0 == marker || marker->unk14 == 0 || marker->unk14 == 0xFFFF || !marker->unk18_16) {
                continue;
            }
            actor = actorList_getFromMarker(marker);
            if (actor->unk64_17 || (actor->unk64_0 & mask)) {
                continue;
            }
            distance = _subaddiecustomhits_getRadius(actor, center);
            if (!(ml_vec3f_distance_sq(center, middle) > (distance + radius) * (distance + radius))) {
                table = (MarkerCallbacks_1EA6B20 *) actorMarker_getCallbacks(marker);
                if (table->unk10 == NULL || table->unk10(marker, arg0)) {
                    callbacks = (marker->unkC != 0) ? ((CollisionCallbacks_1EA6B20 *(*)(void)) marker->unkC)() : NULL;
                    for (i = 0; i < count; i++) {
                        if (callbacks != NULL && callbacks->unkC != NULL) {
                            hit = callbacks->unkC(marker, centers[i], radii[i], normal, marker->unk18_1);
                            if (hit != 0) {
                                marker->unk18_17 = hit;
                                D_8012AF70.unk80[found] = i;
                                D_8012AF70.unk0[found] = marker;
                                found++;
                                break;
                            }
                        } else {
                            distance = actorMarker_getClosestPoint(marker, center);
                            if (ml_vec3f_distance_sq(centers[i], center) < (radii[i] + distance) * (radii[i] + distance)) {
                                D_8012AF70.unk80[found] = i;
                                D_8012AF70.unk0[found] = marker;
                                found++;
                                break;
                            }
                        }
                    }
                }
            }
        }
    }
    return found;
}

ActorMarker *player_getContactActor(s32 i, s32 *out) {
    *out = D_8012AF70.unk80[i];
    return D_8012AF70.unk0[i];
}
