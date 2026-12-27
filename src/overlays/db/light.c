#include "common.h"

typedef struct {
    u8 pad0[0x10];
    u16 unk10;
    s32 unk14;
    s32 unk18[1];
} Struct_dblight;

s8 *_dbvtxnormal_get(s32, s32);
Vtx *vtxList_getVertices(s32);
s32 light_findFirstByFilter(s32, s32);
void light_getPosition(s32, f32 *);
f32 sqrtf(f32);
void light_getFalloff(s32, f32 *);
void light_getColor(s32, s32 *);
s32 light_findNextByFilter(s32, s32, s32);

void dblight_applyColor(Struct_dblight *arg0, s32 arg1, s32 color[3]) {
    s32 i;
    s32 j;
    Vtx *vertices;
    Vtx *vertex;
    s16 *index;

    if (color[0] == 0xFF && color[1] == 0xFF && color[2] == 0xFF) {
        return;
    }
    index = (s16 *)(arg0->unk10 * 4 + (s32)arg0 + 0x18);
    vertices = vtxList_getVertices(arg1);
    for (i = 0; i < arg0->unk14; i++, index++) {
        vertex = &vertices[*index];
        for (j = 0; j < 3; j++) {
            vertex->v.cn[j] = (vertex->v.cn[j] * color[j]) >> 8;
        }
    }
}

void dblight_applyPointLights(Struct_dblight *arg0, s32 arg1, s32 arg2) {
    s16 *index;
    s16 *end;
    Vtx *vertex;
    Vtx *vertices;
    s8 *normal;
    f32 normalX;
    f32 normalY;
    f32 normalZ;
    s32 red;
    s32 green;
    s32 blue;
    s32 light;
    f32 dist;
    f32 delta[3];
    f32 falloff[3];
    s32 color[3];
    f32 position[3];
    f32 dot;
    f32 scale;
    f32 factor;

    vertices = vtxList_getVertices(arg1);
    index = (s16 *)(arg0->unk10 * 4 + (s32)arg0 + 0x18);
    end = index + arg0->unk14;
    for (; index < end; index++) {
        vertex = &vertices[*index];
        normal = _dbvtxnormal_get(arg2, *index);
        normalX = normal[0] * 0.007874014787f;
        normalY = normal[1] * 0.007874014787f;
        normalZ = normal[2] * 0.007874014787f;
        red = vertex->v.cn[0];
        green = vertex->v.cn[1];
        blue = vertex->v.cn[2];
        for (light = light_findFirstByFilter(0, 4); light != 0; light = light_findNextByFilter(light, 0, 4)) {
            light_getPosition(light, position);
            delta[0] = position[0] - vertex->v.ob[0];
            delta[1] = position[1] - vertex->v.ob[1];
            delta[2] = position[2] - vertex->v.ob[2];
            dist = sqrtf(delta[0] * delta[0] + delta[1] * delta[1] + delta[2] * delta[2]);
            light_getFalloff(light, falloff);
            if (falloff[1] < dist) {
                continue;
            }
            light_getColor(light, color);
            if (dist != 0.0f) {
                scale = 1.0f / dist;
                delta[0] *= scale;
                delta[1] *= scale;
                delta[2] *= scale;
                dot = delta[0] * normalX + delta[1] * normalY + delta[2] * normalZ;
                if (dot < 0) {
                    if (!(vertex->v.flag & 0x8000)) {
                        continue;
                    }
                    dot = -dot;
                }
                color[0] = color[0] * dot;
                color[1] = color[1] * dot;
                color[2] = color[2] * dot;
            }
            if (dist <= falloff[0]) {
                red += color[0];
                green += color[1];
                blue += color[2];
            } else {
                factor = 1.0f - (dist - falloff[0]) * falloff[2];
                red += factor * color[0];
                green += factor * color[1];
                blue += factor * color[2];
            }
        }
        if (red >= 0x100) {
            red = 0xFF;
        }
        if (green >= 0x100) {
            green = 0xFF;
        }
        if (blue >= 0x100) {
            blue = 0xFF;
        }
        vertex->v.cn[0] = red;
        vertex->v.cn[1] = green;
        vertex->v.cn[2] = blue;
    }
}
