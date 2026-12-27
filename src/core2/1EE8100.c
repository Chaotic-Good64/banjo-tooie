#include "common.h"
#include "AssetStructs.h"

// A point light, as the vertex coloring uses it.
typedef struct {
    s32 position[3];
    s32 innerRadius; // times 256
    s32 radiusSquared;
    s32 falloff;
    s32 color[3];
    f32 distance;
} Struct_1EE8100_Light;

// The lights nearest to a model, sorted by distance.
typedef struct {
    s32 *model;
    s32 ambient[3];
    s8 unk10;
    u8 lightCount;
    Struct_1EE8100_Light *lightsEnd;
    Struct_1EE8100_Light *lightsLimit;
    Struct_1EE8100_Light lights[9];
} Struct_80137080;
extern Struct_80137080 D_80137080;

typedef struct {
    s16 position[3];
    u16 flag;
    s16 texture[2];
    u8 color[4];
} Struct_1EE8100_Vertex;

typedef struct {
    s16 light[3];
    u8 color[4];
} Struct_1EE8100_Color;

f32 sqrtf(f32);
void mlMtxPop(void);
void mlMtx_apply_vec3f(f32[3], f32[3]);
void mlMtx_apply_vec3f_restricted(f32[3], f32[3]);
s32 vtxList_getVertexCount(VertexStore *);
void vtxList_getBounds(VertexStore *, f32 *, f32 *);
s32 light_findFirstByFilter(s32, s32);
s32 light_findNextByFilter(s32, s32, s32);
void light_getAmbientColor(s32 *);
void light_getPosition(s32, f32 *);
void light_getRange(s32, f32 *);
void light_getColor(s32, s32 *);
VertexStore *modelRender_state_getVertexList(s32 *);
Struct_1EE8100_Color *modelRender_state_getColorList(s32 *);
f32 modelRender_state_getScale(s32 *);
s32 modelRender_state_getNormalList(s32 *);
s32 func_800DF8D4(s32 *);
void modelRender_state_applyInverseTransform(s32 *);

void *modelLight_getState(void) {
    return &D_80137080;
}

// Makes room for a light at this distance and returns its entry, NULL if it is too far away.
Struct_1EE8100_Light *modelLight_addByDistance(f32 distance) {
    Struct_1EE8100_Light *light;
    s32 *dst;
    s32 *src;
    s32 size;

    for (light = D_80137080.lights; light < D_80137080.lightsEnd; light++) {
        if (distance < light->distance) {
            break;
        }
    }
    if (light == D_80137080.lightsEnd) {
        if (D_80137080.lightsEnd < D_80137080.lightsLimit) {
            D_80137080.lightsEnd++;
            return light;
        }
        return NULL;
    }
    if (D_80137080.lightsEnd == D_80137080.lightsLimit) {
        D_80137080.lightsEnd--;
    }
    dst = (s32 *) (D_80137080.lightsEnd + 1);
    src = (s32 *) D_80137080.lightsEnd;
    size = (D_80137080.lightsEnd - light) * sizeof(Struct_1EE8100_Light);
    dst--;
    src--;
    for (; size > 0; size -= 4) {
        *dst-- = *src--;
    }
    D_80137080.lightsEnd++;
    return light;
}

// Adds a light to the list if it reaches the sphere.
Struct_1EE8100_Light *modelLight_add(s32 light, f32 *center, f32 radius, f32 scale) {
    Struct_1EE8100_Light *entry;
    f32 distance;
    f32 offset[3];
    f32 position[3];
    f32 range[2];

    light_getPosition(light, position);
    light_getRange(light, range);
    offset[0] = position[0] - center[0];
    offset[1] = position[1] - center[1];
    offset[2] = position[2] - center[2];
    distance = sqrtf(offset[0] * offset[0] + offset[1] * offset[1] + offset[2] * offset[2]);
    if (range[1] + radius <= distance) {
        return NULL;
    }
    entry = modelLight_addByDistance(distance);
    if (entry == NULL) {
        return NULL;
    }
    entry->distance = distance;
    mlMtx_apply_vec3f_restricted(offset, position);
    entry->position[0] = offset[0];
    entry->position[1] = offset[1];
    entry->position[2] = offset[2];
    range[0] /= scale;
    range[1] /= scale;
    entry->innerRadius = range[0] * 256.0f;
    entry->radiusSquared = range[1] * range[1];
    entry->falloff = 16384.0f / (range[1] - range[0]);
    light_getColor(light, entry->color);
    return entry;
}

// Collects the lights that reach the model.
void modelLight_collect(s32 *model, s32 maxLights, s32 arg2) {
    s32 light;
    f32 center[3];
    f32 radius;
    f32 scale;

    D_80137080.lightsLimit = D_80137080.lightsEnd + ((maxLights < 0) ? -maxLights : maxLights);
    vtxList_getBounds(modelRender_state_getVertexList(model), center, &radius);
    scale = modelRender_state_getScale(model);
    mlMtx_apply_vec3f(center, center);
    radius *= scale;
    modelRender_state_applyInverseTransform(model);
    for (light = light_findFirstByFilter(0, 1); light != 0; light = light_findNextByFilter(light, 0, 1)) {
        modelLight_add(light, center, radius, scale);
    }
    D_80137080.lightCount = D_80137080.lightsEnd - D_80137080.lights;
    mlMtxPop();
}

// Colors the vertices with the ambient light and the collected lights.
void modelLight_applyVertexColors(VertexStore *store, s32 arg1, Struct_1EE8100_Color *color) {
    Struct_1EE8100_Vertex *vertex;
    Struct_1EE8100_Color *end;
    Struct_1EE8100_Light *light;
    s32 red;
    s32 green;
    s32 blue;
    s32 x;
    s32 y;
    s32 z;
    s32 distance;
    s32 intensity;
    s32 length;
    s32 temp;
    s32 value;
    s32 count;

    count = vtxList_getVertexCount(store);
    vertex = (Struct_1EE8100_Vertex *) (store + 1);
    end = color + count;
    if (D_80137080.lightCount) {
        for (; color < end; color++, vertex++) {
            if (!(vertex->flag & 0x1000)) {
                red = D_80137080.ambient[0];
                green = D_80137080.ambient[1];
                blue = D_80137080.ambient[2];
                for (light = D_80137080.lights; light < D_80137080.lightsEnd; light++) {
                    x = light->position[0] - vertex->position[0];
                    y = light->position[1] - vertex->position[1];
                    z = light->position[2] - vertex->position[2];
                    distance = x * x + y * y + z * z;
                    if (distance < light->radiusSquared) {
                        length = sqrtf(distance) * 256.0f;
                        intensity = 0x10000;
                        if (light->innerRadius < length) {
                            temp = 0x4000 - ((light->falloff * (length - light->innerRadius)) >> 8);
                            intensity = temp << 16;
                            intensity >>= 14;
                        }
                        red += (light->color[0] * intensity) >> 16;
                        green += (light->color[1] * intensity) >> 16;
                        blue += (light->color[2] * intensity) >> 16;
                    }
                }
                value = color->color[0] * red;
                value >>= 8;
                if (value > 0xFF) {
                    value = 0xFF;
                }
                vertex->color[0] = value;
                value = color->color[1] * green;
                value >>= 8;
                if (value > 0xFF) {
                    value = 0xFF;
                }
                vertex->color[1] = value;
                value = color->color[2] * blue;
                value >>= 8;
                if (value > 0xFF) {
                    value = 0xFF;
                }
                vertex->color[2] = value;
            }
        }
    } else {
        s32 ambientRed = D_80137080.ambient[0];
        s32 ambientGreen = D_80137080.ambient[1];
        s32 ambientBlue = D_80137080.ambient[2];

        for (; color < end; color++, vertex++) {
            if (!(vertex->flag & 0x1000)) {
                vertex->color[0] = (color->color[0] * ambientRed) >> 8;
                vertex->color[1] = (color->color[1] * ambientGreen) >> 8;
                vertex->color[2] = (color->color[2] * ambientBlue) >> 8;
            }
        }
    }
}

void modelLight_applyToModel(s32 *model, s32 maxLights, s32 arg2, s32 arg3) {
    Struct_1EE8100_Color *colors;
    s32 normals;
    VertexStore *store;

    D_80137080.model = model;
    D_80137080.unk10 = func_800DF8D4(model);
    D_80137080.lightsEnd = D_80137080.lights;
    modelLight_collect(model, maxLights, arg3);
    light_getAmbientColor(D_80137080.ambient);
    store = modelRender_state_getVertexList(model);
    normals = modelRender_state_getNormalList(model);
    colors = modelRender_state_getColorList(model);
    modelLight_applyVertexColors(store, normals, colors);
}
