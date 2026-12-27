#include "common.h"
#include "AssetStructs.h"

// A point light, as the vertex coloring uses it.
typedef struct {
    s32 position[3];
    s32 innerRadius; // times 256
    s32 radiusSquared;
    s32 falloff;
    s32 color[3];
    s32 distance;
} Struct_1EE8B70_Light;

// The lights nearest to a model, sorted by distance.
typedef struct {
    s32 *model;
    s32 lightCount;
    Struct_1EE8B70_Light *lightsEnd;
    Struct_1EE8B70_Light *lightsLimit;
    Struct_1EE8B70_Light lights[5];
} Struct_80137240;
extern Struct_80137240 D_80137240;

typedef struct {
    s16 position[3];
    u16 flag;
    s16 texture[2];
    u8 color[4];
} Struct_1EE8B70_Vertex;

typedef struct {
    s16 light[3];
    u8 color[4];
} Struct_1EE8B70_Color;

typedef struct {
    u8 pad0[0x16];
    u16 unk16_15 : 15;
    u16 recolored : 1;
} Struct_1EE8B70_VertexStore; /* Size: 0x18 */

f32 sqrtf(f32);
void mlMtxPop(void);
void mlMtx_apply_vec3f(f32[3], f32[3]);
void mlMtx_apply_vec3f_restricted(f32[3], f32[3]);
void ml_vec3i_copy(s32[3], s32[3]);
s32 vtxList_getVertexCount(Struct_1EE8B70_VertexStore *);
void vtxList_getBounds(Struct_1EE8B70_VertexStore *, f32 *, f32 *);
s32 light_findFirstByFilter(s32, s32);
s32 light_findNextByFilter(s32, s32, s32);
void light_getPosition(s32, f32 *);
void light_getRange(s32, f32 *);
void light_getColor(s32, s32 *);
Struct_1EE8B70_VertexStore *modelRender_state_getVertexList(s32 *);
Struct_1EE8B70_Color *modelRender_state_getColorList(s32 *);
f32 modelRender_state_getScale(s32 *);
void modelRender_state_applyInverseTransform(s32 *);

// Makes room for a light at this distance and returns its entry, NULL if it is too far away.
Struct_1EE8B70_Light *modelLight_addByBrightness(s32 distance) {
    Struct_1EE8B70_Light *light;
    s32 *dst;
    s32 *src;
    s32 size;

    for (light = D_80137240.lights; light < D_80137240.lightsEnd; light++) {
        if (light->distance < distance) {
            break;
        }
    }
    if (light == D_80137240.lightsEnd) {
        if (D_80137240.lightsEnd < D_80137240.lightsLimit) {
            D_80137240.lightsEnd++;
            return light;
        }
        return NULL;
    }
    if (D_80137240.lightsEnd == D_80137240.lightsLimit) {
        D_80137240.lightsEnd--;
    }
    dst = (s32 *) (D_80137240.lightsEnd + 1);
    src = (s32 *) D_80137240.lightsEnd;
    size = (D_80137240.lightsEnd - light) * sizeof(Struct_1EE8B70_Light);
    dst--;
    src--;
    for (; size > 0; size -= 4) {
        *dst-- = *src--;
    }
    D_80137240.lightsEnd++;
    return light;
}

// Collects the lights that reach the model.
void modelLight_collectLights(s32 *model, s32 maxLights, s32 arg2) {
    s32 light;
    f32 center[3];
    f32 radius;
    f32 scale;
    f32 distance;
    Struct_1EE8B70_Light *entry;
    s32 pad;
    f32 offset[3];
    f32 position[3];
    f32 range[2];
    s32 brightness;
    s32 color[3];

    D_80137240.lightsLimit = D_80137240.lightsEnd + ((maxLights < 0) ? -maxLights : maxLights);
    vtxList_getBounds(modelRender_state_getVertexList(model), center, &radius);
    scale = modelRender_state_getScale(model);
    mlMtx_apply_vec3f(center, center);
    radius *= scale;
    modelRender_state_applyInverseTransform(model);
    for (light = light_findFirstByFilter(0, 2); light != 0; light = light_findNextByFilter(light, 0, 2)) {
        light_getPosition(light, position);
        light_getRange(light, range);
        offset[0] = position[0] - center[0];
        offset[1] = position[1] - center[1];
        offset[2] = position[2] - center[2];
        distance = sqrtf(offset[0] * offset[0] + offset[1] * offset[1] + offset[2] * offset[2]);
        if (range[1] + radius <= distance) {
            continue;
        }
        light_getColor(light, color);
        brightness = (color[0] + color[1] + color[2]) * (1.0f - distance / (range[1] + radius));
        entry = modelLight_addByBrightness(brightness);
        if (entry != NULL) {
            entry->distance = brightness;
            mlMtx_apply_vec3f_restricted(offset, position);
            entry->position[0] = offset[0];
            entry->position[1] = offset[1];
            entry->position[2] = offset[2];
            range[0] /= scale;
            range[1] /= scale;
            entry->innerRadius = range[0] * 256.0f;
            entry->radiusSquared = range[1] * range[1];
            entry->falloff = 16384.0f / (range[1] - range[0]);
            ml_vec3i_copy(entry->color, color);
        }
    }
    D_80137240.lightCount = D_80137240.lightsEnd - D_80137240.lights;
    mlMtxPop();
}

// Adds the lights to the vertex colors, or puts the original colors back when there are none left.
void modelLight_applyPointLightColors(Struct_1EE8B70_VertexStore *store, Struct_1EE8B70_Color *color) {
    Struct_1EE8B70_Vertex *vertex;
    Struct_1EE8B70_Color *end;
    Struct_1EE8B70_Light *light;
    s32 red;
    s32 green;
    s32 blue;
    s32 x;
    s32 y;
    s32 z;
    s32 distance;
    s32 intensity;
    s32 temp;

    end = color + vtxList_getVertexCount(store);
    vertex = (Struct_1EE8B70_Vertex *) (store + 1);
    if (D_80137240.lightCount) {
        for (; color < end; color++, vertex++) {
            if (!(vertex->flag & 0x1000)) {
                red = color->color[0];
                green = color->color[1];
                blue = color->color[2];
                for (light = D_80137240.lights; light < D_80137240.lightsEnd; light++) {
                    x = light->position[0] - vertex->position[0];
                    y = light->position[1] - vertex->position[1];
                    z = light->position[2] - vertex->position[2];
                    distance = x * x + y * y + z * z;
                    if (distance < light->radiusSquared) {
                        distance = (distance != 0) ? (s32) (sqrtf(distance) * 256.0f) : distance;
                        if (light->innerRadius < distance) {
                            temp = 0x4000 - ((light->falloff * (distance - light->innerRadius)) >> 8);
                            intensity = temp << 2;
                        } else {
                            intensity = 0x10000;
                        }
                        red += (light->color[0] * intensity) >> 16;
                        green += (light->color[1] * intensity) >> 16;
                        blue += (light->color[2] * intensity) >> 16;
                    }
                }
                if (red > 0xFF) {
                    red = 0xFF;
                }
                vertex->color[0] = red;
                if (green > 0xFF) {
                    green = 0xFF;
                }
                vertex->color[1] = green;
                if (blue > 0xFF) {
                    blue = 0xFF;
                }
                vertex->color[2] = blue;
            }
        }
        store->recolored = TRUE;
    } else if (store->recolored) {
        for (; color < end; color++, vertex++) {
            if (!(vertex->flag & 0x1000)) {
                vertex->color[0] = color->color[0];
                vertex->color[1] = color->color[1];
                vertex->color[2] = color->color[2];
            }
        }
        store->recolored = FALSE;
    }
}

void modelLight_collectAndApplyPointLights(s32 *model, s32 maxLights, s32 arg2, s32 arg3) {
    D_80137240.model = model;
    D_80137240.lightsEnd = D_80137240.lights;
    modelLight_collectLights(model, maxLights, arg3);
    modelLight_applyPointLightColors(modelRender_state_getVertexList(D_80137240.model), modelRender_state_getColorList(D_80137240.model));
}
