#include "common.h"
#include "AssetStructs.h"

// A light, as the vertex coloring of 1EE7960 uses it.
typedef struct {
    f32 unk0[3];  // direction
    s32 unkC[3];  // color
    f32 unk18;
} Struct_8010E070;

typedef struct {
    s32 *model;
    s32 ambient[3];
    u8 unk10; // the vertices have been rotated
    u8 lightCount;
    s32 unk14;
    Struct_8010E070 *lights;
    Struct_8010E070 *lightsEnd;
} Struct_80137060;
extern Struct_80137060 D_80137060;

// How much light one vertex gets, and its own color.
typedef struct {
    s16 light[3];
    u8 color[4];
} Struct_1EE7960_Color;

typedef struct {
    s8 normal[4];
} Struct_1EE7960_Normal;

typedef struct {
    s16 position[3];
    s16 flag;
    s16 texture[2];
    u8 color[4];
} Struct_1EE7960_Vertex;

f32 sqrtf(f32);
void mlMtx_transformDirection(f32[3], f32[3]);
void mlMtx_apply_vec3f(f32[3], f32[3]);
void vtxList_getBounds(VertexStore *, f32 *, f32 *);
s32 ml_newLightList(s32);
void ml_freeLightList(s32);
void ml_collectLights(s32, f32 *, f32);
void ml_addDirectionalLight(s32);
s32 ml_getLightCount(s32);
void ml_getLightEntries(s32, Struct_8010E070 **, Struct_8010E070 **);
void ml_copyLightColor(s32, s32 *);
void ml_copyLightList(s32, s32);
void ml_setLightCapacity(s32, s32);
void ml_getAmbientLightColor(s32);
s32 ml_defragLightList(s32);
VertexStore *modelRender_state_getVertexList(s32 *);
Struct_1EE7960_Color *modelRender_state_getColorList(s32 *);
f32 modelRender_state_getScale(s32 *);
Struct_1EE7960_Normal *modelRender_state_getNormalList(s32 *);
s32 func_800DF8D4(s32 *);
void ml_vec3f_set_length(f32[3], f32);

void modelLight_update(void) {
    Struct_8010E070 *vtx;
    f32 total;
    f32 scale;

    D_80137060.lightCount = ml_getLightCount(D_80137060.unk14);
    ml_getLightEntries(D_80137060.unk14, &D_80137060.lights, &D_80137060.lightsEnd);
    if (!D_80137060.unk10) {
        for (vtx = D_80137060.lights; vtx < D_80137060.lightsEnd; vtx++) {
            mlMtx_transformDirection(vtx->unk0, vtx->unk0);
            ml_vec3f_set_length(vtx->unk0, 256.0f);
        }
    }
    if (D_80137060.lightCount >= 2) {
        total = 0.0f;
        for (vtx = D_80137060.lights; vtx < D_80137060.lightsEnd; vtx++) {
            total += vtx->unk18;
        }
        total = 1.0f / total;
        for (vtx = D_80137060.lights; vtx < D_80137060.lightsEnd; vtx++) {
            scale = 1.0f - vtx->unk18 * total;
            vtx->unkC[0] = vtx->unkC[0] * scale;
            vtx->unkC[1] = vtx->unkC[1] * scale;
            vtx->unkC[2] = vtx->unkC[2] * scale;
        }
    }
    ml_copyLightColor(D_80137060.unk14, D_80137060.ambient);
}

void modelLight_collectModelLights(s32 *arg0, s32 arg1, s32 arg2) {
    f32 center[3];
    f32 radius;
    f32 scale;

    ml_setLightCapacity(D_80137060.unk14, (arg1 < 0) ? -arg1 : arg1);
    vtxList_getBounds(modelRender_state_getVertexList(arg0), center, &radius);
    scale = modelRender_state_getScale(arg0);
    mlMtx_apply_vec3f(center, center);
    radius *= scale;
    ml_collectLights(D_80137060.unk14, center, radius);
    if (arg1 < 0) {
        ml_addDirectionalLight(D_80137060.unk14);
    }
    ml_getAmbientLightColor(D_80137060.unk14);
}

void modelLight_apply(s32 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    D_80137060.model = arg0;
    D_80137060.unk10 = func_800DF8D4(arg0);
    if (arg2) {
        ml_copyLightList(D_80137060.unk14, arg2);
    } else {
        modelLight_collectModelLights(arg0, arg1, arg3);
    }
    modelLight_update();
}


void modelLight_init(void) {
    D_80137060.unk14 = ml_newLightList(4);
}

void modelLight_defrag()
{
    if(D_80137060.unk14)
    {
       D_80137060.unk14 = ml_defragLightList(D_80137060.unk14);
    }
}

void modelLight_free(void) {
    ml_freeLightList(D_80137060.unk14);
    D_80137060.unk14 = 0;
}

s32 modelLight_getLightList()
{
    return D_80137060.unk14;
}

void modelLight_transformDirection(f32 (*matrix)[4], s32 *dst, f32 *src) {
    s32 i;
    f32 length;
    f32 rotated[3];

    for (i = 0; i < 3; i++) {
        rotated[i] = src[0] * matrix[i][0] + src[1] * matrix[i][1] + src[2] * matrix[i][2];
    }
    length = sqrtf(rotated[0] * rotated[0] + rotated[1] * rotated[1] + rotated[2] * rotated[2]);
    if (length > 0.0f) {
        length = 256.0f / length;
        dst[0] = rotated[0] * length;
        dst[1] = rotated[1] * length;
        dst[2] = rotated[2] * length;
    } else {
        dst[0] = dst[1] = dst[2] = 0;
    }
}

// Colors count vertices from *start on with the ambient light and all other lights.
void modelLight_applyVertexLighting(f32 (*matrix)[4], s32 *start, s32 count) {
    Struct_1EE7960_Vertex *vertex;
    Struct_1EE7960_Normal *normals;
    Struct_1EE7960_Color *colors;
    Struct_1EE7960_Color *end;
    Struct_1EE7960_Color *color;
    Struct_1EE7960_Normal *normal;
    Struct_8010E070 *light;
    s32 x;
    s32 y;
    s32 z;
    s32 ambientRed;
    s32 ambientGreen;
    s32 ambientBlue;
    s32 lightRed;
    s32 lightGreen;
    s32 lightBlue;
    s32 direction[3];
    s32 red;
    s32 green;
    s32 blue;
    s32 dot;
    s32 value;

    vertex = (Struct_1EE7960_Vertex *) (modelRender_state_getVertexList(D_80137060.model) + 1) + *start;
    normals = modelRender_state_getNormalList(D_80137060.model) + *start;
    colors = modelRender_state_getColorList(D_80137060.model) + *start;
    end = colors + count;
    *start += count;
    if (D_80137060.lightCount) {
        ambientRed = D_80137060.ambient[0];
        ambientGreen = D_80137060.ambient[1];
        ambientBlue = D_80137060.ambient[2];
        for (color = colors; color < end; color++) {
            color->light[0] = ambientRed;
            color->light[1] = ambientGreen;
            color->light[2] = ambientBlue;
        }
        for (light = D_80137060.lights; light < D_80137060.lightsEnd; light++) {
            color = colors;
            normal = normals;
            if (D_80137060.unk10) {
                modelLight_transformDirection(matrix, direction, light->unk0);
                x = direction[0];
                y = direction[1];
                z = direction[2];
            } else {
                x = light->unk0[0];
                y = light->unk0[1];
                z = light->unk0[2];
            }
            lightRed = light->unkC[0];
            lightGreen = light->unkC[1];
            lightBlue = light->unkC[2];
            for (; color < end; color++, normal++) {
                dot = x * normal->normal[0] + y * normal->normal[1] + z * normal->normal[2];
                if (dot > 0) {
                    color->light[0] += (dot * lightRed) >> 15;
                    color->light[1] += (dot * lightGreen) >> 15;
                    color->light[2] += (dot * lightBlue) >> 15;
                }
            }
        }
        for (; colors < end; colors++, vertex++) {
            value = (colors->light[0] * colors->color[0]) >> 8;
            if (value > 0xFF) {
                value = 0xFF;
            }
            vertex->color[0] = value;
            value = (colors->light[1] * colors->color[1]) >> 8;
            if (value > 0xFF) {
                value = 0xFF;
            }
            vertex->color[1] = value;
            value = (colors->light[2] * colors->color[2]) >> 8;
            if (value > 0xFF) {
                value = 0xFF;
            }
            vertex->color[2] = value;
        }
    } else {
        red = D_80137060.ambient[0];
        green = D_80137060.ambient[1];
        blue = D_80137060.ambient[2];
        for (; colors < end; colors++, vertex++) {
            vertex->color[0] = (colors->color[0] * red) >> 8;
            vertex->color[1] = (colors->color[1] * green) >> 8;
            vertex->color[2] = (colors->color[2] * blue) >> 8;
        }
    }
}

void modelLight_reset(void) {
    D_80137060.model = 0;
    D_80137060.lights = 0;
    D_80137060.lightsEnd = 0;
}
