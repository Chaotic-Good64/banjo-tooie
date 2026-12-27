#include "gc/lightsDll.h"

typedef struct {
    s16 pos[3];
    u8 pad6[0xE];
    u8 unk14;
    u8 unk15;
    u8 unk16;
    u8 unk17;
    u8 pad18[4];
} Struct_gclightsDll_light;

s32 _gsmaker_readByteTag(s32, s32, u8 *);
s32 _gsmaker_readIntsTag(s32, s32, s32 *, s32);
void *vector_push_back(Vector **);
void light_setColors(s32, s32 *);
void light_setAmbientColor(s32 *);
void light_setDirectionalLight(s32 *, f32 *);
s32 _gsmaker_readFloatsTag(s32, s32, f32 *, s32);
s32 _gsmaker_isExpectedTag(s32, s32);
void light_setPosition(s32, f32[3]);
void light_setRange(s32, f32 *);
void light_setFlags(s32, s32);
void light_free(s32);
Vector** light_getListPointer(void);
s32 light_createNew(void);
void ml_vec3s_to_vec3f(f32 dst[3], s16 src[3]);
f32 ml_vec3f_distance(f32 a[3], f32 b[3]);

void gclightsDll_reset(Vector **arg0);
int gclightsDll_free(Vector **arg0);
s32 gclightsDll_create(void);
void gclightsDll_setAmbientColor(s32 arg0);

s32 D_80800560_gclightsDll[3] = { 0, 0, 0 };
s32 D_8080056C_gclightsDll[3] = { 255, 255, 255 };
f32 D_80800578_gclightsDll[3] = { 0.0f, 1.0f, 0.0f };

void gclightsDll_reset(Vector **arg0)
{
    gclightsDll_free(arg0);
    _gclightsDll_initLighting(arg0);
}

void gclightsDll_initLighting(Vector **arg0) {
    *arg0 = vector_new(0x1C, 1);
    light_setAmbientColor(D_80800560_gclightsDll);
    gclightsDll_setAmbientColor((s32)D_8080056C_gclightsDll);
    light_setDirectionalLight(D_8080056C_gclightsDll, D_80800578_gclightsDll);
}

int gclightsDll_free(Vector **arg0) {
    vector_free(*arg0);
}

void gclightsDll_loadLighting(Vector **arg0, s32 file) {
    s32 *lightsEnd;
    s32 *it;
    Vector *unusedLights;
    f32 position[3];
    f32 range[2];
    s32 color[3];
    u8 flags;
    s32 light;
    s32 ambient[3];
    s32 color2[3];
    s32 id;
    s32 *slot;
    s32 directionColor[3];
    f32 direction[3];
    s32 skipped[3];

    unusedLights = vector_new(sizeof(s32), 16);
    gclightsDll_reset(arg0);
    while (!_gsmaker_isExpectedTag(file, 0)) {
        if (_gsmaker_isExpectedTag(file, 1) && _gsmaker_readFloatsTag(file, 2, position, 3) && _gsmaker_readFloatsTag(file, 3, range, 2) && _gsmaker_readIntsTag(file, 4, color, 3)) {
            light = gclightsDll_create();
            light_setPosition(light, position);
            light_setRange(light, range);
            light_setColors(light, color);
            if (_gsmaker_readByteTag(file, 7, &flags)) {
                light_setFlags(light, flags);
            }
        } else if (_gsmaker_isExpectedTag(file, 5) && _gsmaker_readIntsTag(file, 4, ambient, 3)) {
            light_setAmbientColor(ambient);
        } else if (_gsmaker_isExpectedTag(file, 6) && _gsmaker_readIntsTag(file, 4, color2, 3)) {
            gclightsDll_setAmbientColor((s32)color2);
        } else if (_gsmaker_isExpectedTag(file, 8)) {
            id = gclightsDll_create();
            slot = vector_push_back(&unusedLights);
            *slot = id;
        } else if (_gsmaker_isExpectedTag(file, 9) && _gsmaker_readFloatsTag(file, 2, direction, 3) && _gsmaker_readIntsTag(file, 4, directionColor, 3)) {
            light_setDirectionalLight(directionColor, direction);
        } else if (_gsmaker_isExpectedTag(file, 10)) {
            _gsmaker_readIntsTag(file, 4, skipped, 3);
        }
    }
    lightsEnd = vector_end(unusedLights);
    for (it = vector_begin(unusedLights); it < lightsEnd; it++) {
        light_free(*it);
    }
    vector_free(unusedLights);
}

s32 gclightsDll_findClosest(Vector **arg0, f32 arg1[3]) {
    Struct_gclightsDll_light *begin;
    Struct_gclightsDll_light *end;
    Struct_gclightsDll_light *i;
    Struct_gclightsDll_light *closest;
    f32 min_dist;
    f32 dist;
    f32 pos[3];

    begin = vector_begin(*arg0);
    end = vector_end(*arg0);
    min_dist = -1.0f;
    closest = NULL;
    for (i = begin; i < end; i++) {
        if (i->unk15 && i->unk14 && i->unk17) {
            ml_vec3s_to_vec3f(pos, i->pos);
            dist = ml_vec3f_distance(arg1, pos);
            if (closest == NULL || dist < min_dist) {
                closest = i;
                min_dist = dist;
            }
        }
    }
    return (closest != NULL) ? closest - (begin - 1) : 0;
}

s32 gclightsDll_create(void) {
    Vector **lights = light_getListPointer();
    Struct_gclightsDll_light *light;
    Struct_gclightsDll_light *end;
    s32 id;

    light = vector_begin(*lights);
    end = vector_end(*lights);
    for (; light < end; light++) {
        if (!light->unk14) {
            light->unk15 = 0;
        }
    }
    id = light_createNew();
    light = vector_at(*lights, id - 1);
    light->unk14 = 1;
    light->unk15 = 0xD;
    return id;
}

void gclightsDll_setAmbientColor(s32 arg0) {
    ml_vec3i_copy(light_getListPointer() + 4, arg0);
}
