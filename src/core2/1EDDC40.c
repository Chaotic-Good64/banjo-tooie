#include "core2/1EDDC40.h"
#include "core2/1EC8070.h"

extern FreeList* D_80136E80;
s32 mapModel_checkFloorCollision(f32 *, f32 *, f32 *, s32);

// One 0x2C-byte entry in the D_80136E80 free list (an actor's slot index is Actor.unk8E).
typedef struct {
    u8 pad0[3];
    u8 unk3;
    s16 points[3][3];
    s16 unk16;
    u8 colors[3][4];
    s32 unk24;
    u8 unk28;
    u8 pad29[3];
} Struct_80136E80;
extern Struct_80136E80 D_80136E88; // default entry used when the actor has no slot
extern s8 D_80136E8B;
extern s32 D_80136EAC;
extern s8 D_80136EB0;
Struct_80136E80 *actor_getShadowData(Actor *);
int actor_hasShadow(Actor *);
s32 actor_getGroundSurface(Actor *);
void actor_getShadowNormal(Struct_80136E80 *, s32);
s32 floor_getSurfaceType(s32);
int ml_isColorEqual(s32 *, s32 *);
void ml_vec3f_assign_value(f32[3], f32, f32, f32);
void actor_desaturateShadowColor(s32 *, s32 *);

void actor_initShadowData(void) {
	D_80136E80 = freelist_new(0x2C, 8);
}

void actor_freeShadowData(void) {
    freelist_free(D_80136E80);
    D_80136E80 = NULL;
}

void actor_defragShadowData()
{
    if(D_80136E80)
    {
       D_80136E80 = freelist_defrag(D_80136E80);
    }
}
Struct_80136E80 *actor_getShadowData(Actor *actor) {
    if (actor->unk8E == 0) {
        return NULL;
    }
    return freelist_at(D_80136E80, actor->unk8E);
}

Struct_80136E80 *actor_getShadowDataOrDefault(Actor *actor) {
    if (actor->unk8E == 0) {
        D_80136E8B = 0;
        D_80136EAC = 0;
        D_80136EB0 = 0;
        return &D_80136E88;
    }
    return freelist_at(D_80136E80, actor->unk8E);
}

void actor_addShadowData(Actor *arg0) {
    s32 sp4C;
    s32 i;
    s32 j;
    Struct_80136E80 *temp_v0;
    sp4C = 0;
    temp_v0 = freelist_next(&D_80136E80, &sp4C);
    arg0->unk8E = sp4C;
    temp_v0->unk3 = 0;
    temp_v0->unk24 = 0;
    temp_v0->unk28 = 0;
    for (i = 0; i < 3; i++) {
        ml_vec3s_clear(temp_v0->points[i]);
        for (j = 0; j < 4; j++) {
            temp_v0->colors[i][j] = 255;
        }
    }
}

void actor_removeShadowData(Actor *actor) {
    if (actor->unk8E != 0) {
        freelist_erase(D_80136E80, actor->unk8E);
        actor->unk8E = 0;
    }
}

int actor_hasShadow(Actor *arg0) {
    Struct_80136E80 *temp_v0 = actor_getShadowData(arg0);

    return (temp_v0 != NULL) && (temp_v0->unk3 != 0);
}

void actor_clearShadow(Actor *actor) {
    Struct_80136E80 *e = actor_getShadowData(actor);

    if (e != NULL) {
        e->unk3 = 0;
    }
}

#include "su/baddiefade.h"
void collision_getTriangleColors(u8 (*)[4]);
void actor_getShadowColor(Struct_80136E80 *, f32 *, s32 *);
void actor_blendShadowColor(s32 *, s32);
void actor_clampShadowColor(s32 *, s32 *);
void actor_updateShadowPoints(Struct_80136E80 *);
void actor_setShadowNormal(s8 *, f32 *);
void actor_setShadow(Actor *arg0, f32 *arg1, f32 *arg2, s32 arg3) {
    Struct_80136E80 *temp_v0;
    s32 colors[3];
    s32 clamped[3];

    temp_v0 = actor_getShadowDataOrDefault(arg0);
    actor_updateShadowPoints(temp_v0);
    collision_getTriangleColors(temp_v0->colors);
    actor_setShadowNormal((s8 *)temp_v0->pad0, arg1);
    temp_v0->unk16 = (s32)arg2[1];
    temp_v0->unk3 = 1;
    temp_v0->unk24 = arg3;
    if (temp_v0->unk28 == 0) {
        actor_getShadowColor(temp_v0, arg2, colors);
        actor_blendShadowColor(colors, 0x28);
        actor_clampShadowColor(colors, clamped);
        _subaddiefade_setColor(arg0, clamped);
        temp_v0->unk28 = 1;
    }
}

s32 ml_getSlopeTiltAndYaw(f32 *, f32 *, f32 *);
s32 actor_getShadowGroundInfo(Actor *arg0, f32 *arg1, f32 *arg2, f32 *arg3, f32 *arg4) {
    Struct_80136E80 *sp24;
    f32 sp18[3];
    if (actor_hasShadow(arg0) == 0) {
        return 0;
    }
    sp24 = actor_getShadowData(arg0);
    if (sp24->unk24 & 0x8000) {
        return 0;
    }
    ml_vec3f_copy(arg2, arg1);
    arg2[1] = sp24->unk16;
    *arg4 = ml_max_f(0.0f, arg1[1] - arg2[1]);
    actor_getShadowNormal(sp24, (s32)sp18);
    ml_getSlopeTiltAndYaw(sp18, arg3, arg3 + 1);
    arg3[2] = 0.0f;
    return 1;
}

f32 actor_getShadowHeight(Actor *actor, s32 arg1) {
    Struct_80136E80 *e = actor_getShadowData(actor);

    if (arg1) {
        actor_getShadowNormal(e, arg1);
    }
    return e->unk16;
}

// The color of the floor also tints the actor.
void actor_updateShadowColor(Actor *actor) {
    Struct_80136E80 *entry;
    s32 colors[3];
    s32 clamped[3];
    s32 i;

    entry = actor_getShadowData(actor);
    if (actor->unk7A_1 && !actor->unk74_5 && entry->unk3 != 0) {
        actor_getShadowColor(entry, actor->position, colors);
        actor_blendShadowColor(colors, 0x28);
        actor_clampShadowColor(colors, clamped);
        if (actor->unk70_2 && !(entry->unk24 & 0x4200000)) {
            actor_desaturateShadowColor(clamped, clamped);
        }
        for (i = 0; i < 3; i++) {
            (&actor->unk98)[i] = ((&actor->unk98)[i] * 3 + clamped[i]) >> 2;
        }
    }
}

void actor_setShadowNormal(s8 *arg0, f32 *arg1) {
    s32 i;
    for (i = 0; i < 3; i++) {
        arg0[i] = (s32)(arg1[i] * 127.0f);
    }
}

void actor_getShadowNormal(Struct_80136E80 *arg0, s32 arg1) {
    s32 i;
    for (i = 0; i < 3; i++) {
        ((f32 *)arg1)[i] = (s8)arg0->pad0[i] * 0.007874015f;
    }
}

void collision_getTrianglePositions(f32 (*)[3]);
void actor_updateShadowPoints(Struct_80136E80 *arg0) {
    f32 points[3][3];
    s32 i;
    collision_getTrianglePositions(points);
    for (i = 0; i < 3; i++) {
        ml_vec3f_to_vec3s(arg0->points[i], points[i]);
    }
}

// The color of the floor triangle at a position, interpolated from its vertex colors (compare player_getFloorColor).
void actor_getShadowColor(Struct_80136E80 *arg0, f32 *arg1, s32 *color) {
    f32 position[3];
    f32 fromCorner[3];
    f32 between[3];
    f32 dot;
    f32 length;
    f32 t;
    s32 j;
    f32 normal[3];
    f32 edge[3];
    f32 crossing[3];
    s32 colors[3][3];
    s32 i;
    f32 vertices[3][3];
    f32 up[3];
    f32 side1[3];
    f32 side2[3];
    f32 opposite[3];
    s32 pad;

    if (arg0->unk24 & 0x200000) {
        ml_vec3i_assign_value(color, 0xFF, 0xFF, 0xFF);
        return;
    }
    ml_vec3f_copy(position, arg1);
    for (i = 0; i < 3; i++) {
        ml_vec3s_to_vec3f(vertices[i], arg0->points[i]);
        for (j = 0; j < 3; j++) {
            colors[i][j] = arg0->colors[i][j];
        }
    }
    if (ml_isColorEqual(colors[0], colors[1]) && ml_isColorEqual(colors[0], colors[2])) {
        ml_vec3i_copy(color, colors[0]);
        return;
    }
    ml_getdiff_vec3f(fromCorner, position, vertices[0]);
    ml_getdiff_vec3f(edge, vertices[0], vertices[1]);
    ml_getdiff_vec3f(side1, vertices[1], vertices[0]);
    ml_getdiff_vec3f(side2, vertices[2], vertices[0]);
    ml_getdiff_vec3f(opposite, vertices[2], vertices[1]);
    ml_vec3f_cross_product(up, side1, side2);
    ml_vec3f_cross_product(normal, opposite, up);
    dot = ml_vec3f_dot_product(fromCorner, normal);
    if (dot == 0.0f) {
        dot = 0.1f;
    }
    t = -ml_vec3f_dot_product(edge, normal) / dot;
    ml_vec3f_assign_value(crossing, vertices[0][0] + fromCorner[0] * t, 0, vertices[0][2] + fromCorner[2] * t);
    ml_getdiff_vec3f(between, crossing, vertices[1]);
    length = ml_vec3f_magnitude(between);
    t = length / (ml_vec3f_magnitude(normal) + 0.01f);
    for (i = 0; i < 3; i++) {
        color[i] = colors[1][i] + (colors[2][i] - colors[1][i]) * t;
    }
    ml_getdiff_vec3f(between, crossing, vertices[0]);
    length = ml_vec3f_magnitude(fromCorner);
    t = 1.0f - length / (ml_vec3f_magnitude(between) + 0.01f);
    for (i = 0; i < 3; i++) {
        color[i] = color[i] + (colors[0][i] - color[i]) * t;
    }
    if (arg0->unk24 & 0x4000000) {
        actor_desaturateShadowColor(color, color);
    }
}

void actor_blendShadowColor(s32 *arg0, s32 arg1) {
    s32 i;
    f32 factor;
    factor = 1.0f - (f32)arg1 * 0.00390625f;
    for (i = 0; i < 3; i++) {
        arg0[i] = (s32)((f32)arg0[i] * factor + (f32)arg1);
    }
}

void actor_clampShadowColor(s32 *arg0, s32 *arg1) {
    s32 i;
    s32 temp_v0;
    for (i = 0; i < 3; i++) {
        temp_v0 = arg0[i];
        if (temp_v0 < 0) {
            arg1[i] = 0;
        } else if (temp_v0 >= 0x100) {
            arg1[i] = 0xFF;
        } else {
            arg1[i] = temp_v0;
        }
    }
}

s32 actor_updateGroundShadow(Actor *this) {
    f32 a[3];
    f32 b[3];
    f32 c[3];
    s32 v;

    ml_vec3f_copy(a, this->position);
    ml_vec3f_copy(b, this->position);
    a[1] -= 300.0f;
    b[1] += 100.0f;
    v = mapModel_checkFloorCollision(b, a, c, *(s32 *)((u8 *)this + 0x14));
    if (v) {
        actor_setShadow(this, c, a, *(s32 *)(v + 8));
        return 1;
    }
    _subaddiefade_setGrayscaleColor(this, 0xFF, 0xFF, 0xFF);
    return 0;
}

typedef struct { u8 pad0[8]; s32 unk8; } Struct_80104F2C_Hit;
s32 mapModel_checkFloorCollision(f32 *, f32 *, f32 *, s32);
s32 ml_getSlopeRotation(f32 *, f32 *, f32, f32);
void actor_updateGroundContact(Actor *arg0, s32 arg1, s32 arg2) {
    f32 to[3];
    f32 from[3];
    f32 normal[3];
    Struct_80104F2C_Hit *hit;
    f32 angles[3];
    if (arg1 != 0 || arg2 != 0) {
        ml_vec3f_copy(to, arg0->position);
        ml_vec3f_copy(from, arg0->position);
        to[1] -= 300.0f;
        from[1] += 100.0f;
        hit = (Struct_80104F2C_Hit *)mapModel_checkFloorCollision(from, to, normal, arg0->unk14);
        if (hit != NULL) {
            if (arg1 != 0) {
                actor_setShadow(arg0, normal, to, hit->unk8);
            }
            if (arg2 != 0) {
                arg0->position[1] = to[1];
                if (ml_getSlopeRotation(angles, normal, arg0->rotation[1], 1.0f) != 0) {
                    arg0->rotation[0] = angles[0];
                    arg0->rotation[2] = angles[2];
                }
            }
        }
    }
}

s32 actor_updateShadowFromFloor(Actor *arg0) {
    Struct_80136E80 *entry;
    f32 from[3];
    f32 to[3];
    f32 normal[3];
    Struct_80104F2C_Hit *hit;
    s32 colors[3];
    s32 clamped[3];

    entry = actor_getShadowDataOrDefault(arg0);
    ml_vec3f_copy(from, arg0->position);
    ml_vec3f_copy(to, arg0->position);
    ml_translateAngleDist(from, arg0->rotation[1], 80.0f);
    ml_translateAngleDist(to, arg0->rotation[1], -80.0f);
    hit = (Struct_80104F2C_Hit *)mapModel_checkFloorCollision(from, to, normal, arg0->unk14);
    if (hit != NULL) {
        actor_updateShadowPoints(entry);
        collision_getTriangleColors(entry->colors);
        actor_setShadowNormal((s8 *)entry->pad0, normal);
        entry->unk16 = (s32)to[1];
        entry->unk3 = 1;
        entry->unk24 = hit->unk8;
        actor_getShadowColor(entry, to, colors);
        actor_blendShadowColor(colors, 0x28);
        actor_clampShadowColor(colors, clamped);
        _subaddiefade_setColor(arg0, clamped);
        entry->unk28 = 1;
        return 1;
    }
    _subaddiefade_setGrayscaleColor(arg0, 0xFF, 0xFF, 0xFF);
    return 0;
}

s32 collision_findFloorHeight(f32 *, f32, f32, s32, f32 *);

s32 actor_findFloor(Actor *arg0, f32 *arg1, f32 arg2, f32 arg3, f32 *arg4) {
    return collision_findFloorHeight((arg1 != NULL) ? arg1 : arg0->position, arg2, arg3, *(s32 *)((u8 *)arg0 + 0x14), arg4);
}

s32 actor_getGroundSurface(Actor *actor) {
    if (!actor_hasShadow(actor)) {
        return 0;
    }
    return actor_getShadowData(actor)->unk24;
}

void ml_vec3f_assign_value(f32[3], f32, f32, f32);

s32 actor_getGroundNormal(Actor *arg0, f32 *arg1) {
    if (actor_hasShadow(arg0) == 0) {
        ml_vec3f_assign_value(arg1, 0.0f, 1.0f, 0.0f);
        return 0;
    }
    actor_getShadowNormal(actor_getShadowData(arg0), arg1);
    return 1;
}

f32 ml_vec3f_distance_sq(f32[3], f32[3]);
s32 actor_isAnimAt(Actor *, f32);
void sfxsource_setSoundListPitch(f32);
void sfxsource_setSoundListVolume(s32);
void sfxsource_setSoundId(s32);
s32 actor_getFootstepSurface(Actor *);
s32 _fxstep_findSound(s32, s32, s32 *, s32 *, f32 *);
void sfxsource_playPooled(s32, s32, f32[3], s32 *);

extern f32 D_80124420[];
extern s32 D_8012442C;

s32 actor_playFootstep(Actor *actor, s32 arg1) {
    f32 *keyframe;
    f32 sp58[3];
    s32 step;
    s32 sp50;
    s32 sp4C;
    f32 sp48;

    step = 0;
    if (game_isMultiplayer()) {
        return FALSE;
    }
    camera_getTargetPosition(sp58);
    if (ml_vec3f_distance_sq(sp58, actor->position) >= 2250000.0f) {
        return FALSE;
    }
    keyframe = (arg1 != 0) ? (f32 *) arg1 : D_80124420;
    while (*keyframe != -1.0f) {
        if (actor_isAnimAt(actor, *keyframe)) {
            if (_fxstep_findSound(actor_getFootstepSurface(actor), step & 1, &sp50, &sp4C, &sp48)) {
                sfxsource_setSoundListPitch(sp48);
                sfxsource_setSoundListVolume(sp4C);
                sfxsource_setSoundId(sp50);
                sfxsource_playPooled(2, actor->unk70_0, actor->position, &D_8012442C);
            }
            return TRUE;
        }
        keyframe++;
        step++;
    }
    return FALSE;
}

void actor_desaturateShadowColor(s32 *dst, s32 *src) {
    s32 avg = (f32)(src[0] + src[1] + src[2]) / 3.0f;

    dst[0] = avg;
    dst[1] = avg;
    dst[2] = avg;
}

s32 actor_getFootstepSurface(Actor *actor) {
    s32 ret = floor_getSurfaceType(actor_getGroundSurface(actor));

    if (ret == 0) {
        ret = 1;
    }
    return ret;
}
