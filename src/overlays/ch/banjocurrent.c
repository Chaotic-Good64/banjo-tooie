#include "common.h"

typedef struct {
    u16 vertices[3];
    u16 unk6;
    u32 flags;
} Struct_chbanjocurrent_poly;

s32 func_800F4C24(s32);
Struct_chbanjocurrent_poly *func_800F5E50(s32);
s32 func_8008FF94(void);
f32 character_getWaterSurfaceHeight(s32);
s32 character_getActiveIndex(void);
f32 character_getCoordVertical(s32);
void ml_getdiff_vec3f(f32[3], f32[3], f32[3]);
void ml_vec3f_normalizeMagnitude(f32[3]);
void ml_vec3f_clear(f32 vec[3]);
void ml_vec3f_subtract(f32 dst[3], f32 src[3]);
void ml_vec3f_cross_product(f32 dst[3], f32 a[3], f32 b[3]);
f32 func_80013A7C(f32);
void ml_vec3f_apply_scale(f32 vec[3], f32 scale);
void activePlayer_getPendingCoords(f32* arg0);
f32 time_getDelta(void);
void ml_vec3f_translate_scale(f32 *, f32 *, f32);
void activePlayer_setPendingCoords(f32[3]);
void _subaddiefind_findActorsNearPosition(s32, Actor*, s32, f32*, f32, f32(*)(f32*, f32*));
s32 modelbin_getVtxList(s32);
void ml_vec3s_to_vec3f(f32 dst[3], s16 src[3]);
f32 func_800136D0(f32);
f32 func_800137D4(f32);
f32 ml_cos2f();
f32 ml_vec3f_magnitude(f32 *);

s32 chbanjocurrent_isActive();
void chbanjocurrent_rotateVertexOrder(s32 *values);
void chbanjocurrent_getTriangleVertices(u16 *arg0, f32 (*arg1)[3], f32 (*arg2)[2], s32 *arg3);
f32 chbanjocurrent_getFlowVelocity(f32 *arg0, f32 *arg1, f32 arg2);

void chbanjocurrent_actor1D1_update(Actor *actor);
void func_80102EC0(Actor *);
void func_8010A730(Actor *, GraphicsBuffers *);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
void chbanjocurrent_actor1D6_update(Actor *actor);

ActorData D_808007D0_chbanjocurrent = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x1D1,
    /*0x4*/ 0,
    /*0x6*/ 2,
    /*0x8*/ NULL,
    /*0xC*/ chbanjocurrent_actor1D1_update,
    /*0x10*/ func_80102EC0,
    /*0x14*/ func_8010A730,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ NULL,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2602,
    /*0x40*/ NULL,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80800818_chbanjocurrent = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x1D6,
    /*0x4*/ 0,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chbanjocurrent_actor1D6_update,
    /*0x10*/ func_80102EC0,
    /*0x14*/ func_8010A730,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ NULL,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2602,
    /*0x40*/ NULL,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 chbanjocurrent_isActive() {
    return func_800F4C24(character_getActiveIndex());
}

ActorData* chbanjocurrent_actor1D1_getActorData()
{
    return &D_808007D0_chbanjocurrent;
}

void chbanjocurrent_rotateVertexOrder(s32 *values) {
    s32 second = values[1];

    values[1] = values[2];
    values[2] = values[0];
    values[0] = second;
}

void chbanjocurrent_getTriangleVertices(u16 *arg0, f32 (*arg1)[3], f32 (*arg2)[2], s32 *arg3) {
    s32 model;
    Vtx *verts;
    Vtx *vtx;
    s32 i;

    model = mapModel_getSectionModel(1);
    if (model == 0) {
        model = mapModel_getSectionModel(0);
    }
    verts = (Vtx *) (modelbin_getVtxList(model) + 0x18);
    for (i = 0; i < 3; i++) {
        vtx = &verts[arg0[i]];
        ml_vec3s_to_vec3f(arg1[i], vtx->v.ob);
        arg2[i][0] = vtx->v.tc[0];
        arg2[i][1] = vtx->v.tc[1];
        arg3[i] = i;
    }
    if (arg2[arg3[1]][0] >= arg2[arg3[2]][0]) {
        chbanjocurrent_rotateVertexOrder(arg3);
    }
    if (arg2[arg3[1]][0] >= arg2[arg3[2]][0]) {
        chbanjocurrent_rotateVertexOrder(arg3);
    }
}

void chbanjocurrent_actor1D1_update(Actor *actor) {
    f32 distance;
    f32 delta;
    s32 index;
    f32 scale;
    s32 type;
    s32 level;
    f32 positions[3][3];
    f32 texCoords[3][2];
    s32 order[3];
    f32 edge[3];
    f32 point[3];
    f32 ratio;
    f32 direction[3];
    s32 i;
    Struct_chbanjocurrent_poly *poly;
    f32 normal[3];
    f32 velocity[3];

    if (chbanjocurrent_isActive()) {
        index = character_getActiveIndex();
        type = func_8008FF94();
        if (type == 0) {
            return;
        }
        if (type == 2) {
            distance = character_getWaterSurfaceHeight(index) - character_getCoordVertical(index);
            if (distance >= 1000.0f) {
                return;
            }
            if (distance < 0.0f) {
                distance = 0.0f;
            }
            scale = 1.0f - distance * 0.001f;
        } else {
            scale = 1.0f;
        }
        poly = func_800F5E50(index);
        level = (poly->flags & 0x78000000) >> 27;
        if (level != 0 && (actor->rotation[1] == 0 || actor->rotation[1] == (type = level))) {
            chbanjocurrent_getTriangleVertices(poly->vertices, positions, texCoords, order);
            ml_getdiff_vec3f(edge, positions[order[2]], positions[order[1]]);
            delta = texCoords[order[2]][0] - texCoords[order[1]][0];
            if (delta != 0) {
                ratio = (texCoords[order[0]][0] - texCoords[order[1]][0]) / delta;
                for (i = 0; i < 3; i++) {
                    point[i] = positions[order[1]][i] + edge[i] * ratio;
                }
                ml_getdiff_vec3f(direction, point, positions[order[0]]);
                ml_vec3f_normalizeMagnitude(direction);
            } else {
                ml_vec3f_clear(direction);
            }
            ml_vec3f_subtract(positions[1], positions[0]);
            ml_vec3f_subtract(positions[2], positions[0]);
            ml_vec3f_cross_product(normal, positions[1], positions[2]);
            ml_vec3f_normalizeMagnitude(normal);
            ml_vec3f_apply_scale(direction, func_80013A7C(normal[1]) * 0.05f + 1.0f);
            activePlayer_getPendingCoords(velocity);
            ml_vec3f_translate_scale(velocity, direction, time_getDelta() * actor->unk74_7 * scale);
            if (actor->rotation[1] != 0) {
                activePlayer_setPendingCoords(velocity);
            }
        }
    }
}

ActorData* chbanjocurrent_actor1D6_getActorData()
{
    return &D_80800818_chbanjocurrent;
}

f32 chbanjocurrent_getFlowVelocity(f32 *arg0, f32 *arg1, f32 arg2) {
    f32 sp24;
    f32 sp20;
    f32 temp_f12;
    f32 temp_f0;

    sp24 = ml_vec3f_magnitude(arg0);
    sp20 = func_800137D4(func_800136D0((sp24 - arg2) * 0.015707964f)) * 20.0f;
    temp_f12 = ml_cos2f() * 20.0f * 0.015707964f;
    if (sp24 != 0.0f) {
        temp_f0 = temp_f12 / sp24;
        arg1[0] = arg0[0] * temp_f0;
        arg1[1] = arg0[2] * temp_f0;
    } else {
        arg1[0] = arg0[0] * temp_f12;
        arg1[1] = arg0[2] * temp_f12;
    }
    return sp20;
}

void chbanjocurrent_actor1D6_update(Actor *actor) {
    f32 distance;
    s32 type;
    s32 index;
    f32 scale;
    Struct_chbanjocurrent_poly *poly;
    s32 level;
    f32 velocity[3];
    f32 offset[2];

    if (chbanjocurrent_isActive()) {
        index = character_getActiveIndex();
        actor->unk58 += time_getDelta() * actor->unk74_7 * 4.0f;
        type = func_8008FF94();
        if (type == 0) {
            return;
        }
        if (type == 2) {
            distance = character_getWaterSurfaceHeight(index) - character_getCoordVertical(index);
            if (distance >= 2000.0f) {
                return;
            }
            if (distance < 0.0f) {
                distance = 0.0f;
            }
            scale = 1.0f - distance * 0.0005f;
        } else {
            scale = 1.0f;
        }
        poly = func_800F5E50(index);
        level = (poly->flags & 0x78000000) >> 27;
        if (level != 0 && actor->rotation[1] == (type = level)) {
            activePlayer_getPendingCoords(velocity);
            chbanjocurrent_getFlowVelocity(velocity, offset, actor->unk58);
            velocity[0] += offset[0] * 8.0f * scale;
            velocity[2] += offset[1] * 8.0f * scale;
            activePlayer_setPendingCoords(velocity);
        }
    }
}
