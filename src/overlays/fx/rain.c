#include "common.h"
#include "vector.h"

typedef struct {
    f32 position[3];
    f32 velocity[3];
    u8 unk18;
} Struct_fxrain_drop;
typedef struct {
    u8 sfxsource;
    f32 position[3];
    f32 unk10[3];
    u8 unk1C;
    Vector *drops;
    s32 maxDrops;
    s32 unk28;
    f32 unk2C;
    u8 unk30;
    f32 unk34;
    f32 unk38;
    f32 unk3C[4];
} Struct_fxrain;


s32 camera_getActivePlayerFogIndex(void);
void *modelRender_drawModel(f32 *, f32 *, f32, f32 *, void *);
int ml_timer_update(f32 *, f32);
void sfxsource_freeSfxsourceByIndex(u8);
void heap_free(void *);
void vector_clear(Vector *);
s32 vector_size(Vector* vec);
void camera_getCoords(f32[3]);
void coords_getCameraRotation(f32 *arg0);
void coords_setTargetRotation(f32 *);
void* vector_push_back(Vector** vec_ptr);
f32 rand_fBounded(f32, f32);
void ml_vec3f_assign_value(f32[3], f32, f32, f32);
f32 ml_vec3f_magnitude_sq(f32[3]);
void ml_vec3f_rotate_yaw(f32[3], f32[3], f32);
void ml_vec3f_add(f32[3], f32[3]);
s32 coords_isPointVisibleWithMirror(f32 x, f32 y, f32 z);
void ml_vec3f_copy(f32 *, f32 *);
void *asset_load(s32);
void* vector_begin(Vector* vec);
void* vector_end(Vector* vec);
void func_800DF830(s32);
s32 modelRender_wasLastDrawVisible(void);
void *heap_alloc(s32);
void ml_vec3f_clear(f32 vec[3]);
Vector* vector_new(u32 element_size, u32 count);
f32 time_getDelta(void);
void ml_getdiff_vec3f(f32[3], f32[3], f32[3]);
u8 sfxsource_new(void);
void sfxSource_setunk43_7ByIndex(u8, s32);
void sfxsource_setSfxId(u8, s32);
void sfxsource_setPitchFlutter(u8 id, f32 arg1, f32 arg2, f32 arg3);
void sfxsource_setDistanceMode(u8 id, s32);
void sfxsource_setVolumeFlutter(u8, s32, s32, f32);
void sfxsource_play(u8);
void* vector_at(Vector* vec, s32 index);
void vector_erase(Vector* vec, u32 index);
f32 ml_vec3f_distance_sq(f32 *, f32 *);
void sfxsource_setEnvelope(u8, f32, f32, f32);

void fxrain_spawnDrop(Struct_fxrain *rain);
void fxrain_setState(Struct_fxrain *rain, s32 arg1);

void fxrain_spawnDrop(Struct_fxrain *rain) {
    f32 cameraPosition[3];
    f32 sp58[3];
    f32 cameraRotation[3];
    f32 distance;
    s32 i;
    Struct_fxrain_drop *drop;
    f32 position[3];

    if (vector_size(rain->drops) < rain->maxDrops) {
        camera_getCoords(cameraPosition);
        coords_getCameraRotation(sp58);
        coords_setTargetRotation(cameraRotation);
        drop = vector_push_back(&rain->drops);
        distance = rand_fBounded(50.0f, 2000.0f);
        ml_vec3f_assign_value(position, 0, rand_fBounded(200.0f, 300.0f), -distance);
        if (ml_vec3f_magnitude_sq(rain->unk10) < 25.0f) {
            ml_vec3f_rotate_yaw(position, position, rand_fBounded(0.0f, 360.0f));
        } else {
            ml_vec3f_rotate_yaw(position, position, cameraRotation[1] + rand_fBounded(-70.0f, 70.0f));
        }
        ml_vec3f_add(position, cameraPosition);
        if (distance < 1000.0f) {
            for (i = 0; i < 10 && coords_isPointVisibleWithMirror(position[0], position[1] - 10.0f, position[2]); i++) {
                position[1] += 100.0f;
            }
        }
        ml_vec3f_copy(drop->position, position);
        ml_vec3f_assign_value(drop->velocity, 0, rand_fBounded(-1600.0f, -1500.0f), 0.0f);
    }
}

void fxrain_setState(Struct_fxrain *rain, s32 arg1) {
    rain->unk28 = arg1;
}

void fxrain_clearDrops(Struct_fxrain *rain) {
    vector_clear(rain->drops);
}

void fxrain_drawDrops(Struct_fxrain *rain) {
    Struct_fxrain_drop *start;
    void *model;
    Struct_fxrain_drop *drop;
    Struct_fxrain_drop *end;

    model = asset_load(0x9EC);
    start = vector_begin(rain->drops);
    end = vector_end(rain->drops);
    for (drop = start; drop < end; drop++) {
        func_800DF830(2);
        modelRender_drawModel(drop->position, NULL, 1.0f, NULL, model);
        drop->unk18 = modelRender_wasLastDrawVisible();
    }
}

int fxrain_isStopped(Struct_fxrain *rain) {
    s32 var_v0;

    return (rain->unk28 != 1) && (vector_size(rain->drops) == 0);
}

int fxrain_isVisible(Struct_fxrain *rain) {
    if (rain->unk28 != 1) {
        return FALSE;
    }
    switch (rain->unk30) {
        case 1:
        case 2:
            return TRUE;
        case 3:
            return rain->unk34 < rain->unk3C[2] * 0.9f;
        default:
            return FALSE;
    }
}

void fxrain_free(Struct_fxrain *rain) {
    if (rain->sfxsource != 0) {
        sfxsource_freeSfxsourceByIndex(rain->sfxsource);
        rain->sfxsource = 0;
    }
    vector_free(rain->drops);
    heap_free(rain);
}

Struct_fxrain *fxrain_init(s32 maxDrops) {
    Struct_fxrain *rain = heap_alloc(sizeof(Struct_fxrain));

    ml_vec3f_clear(rain->position);
    ml_vec3f_clear(rain->unk10);
    rain->sfxsource = 0;
    rain->unk1C = 0;
    rain->unk30 = 0;
    rain->drops = vector_new(sizeof(Struct_fxrain_drop), maxDrops);
    rain->maxDrops = maxDrops;
    rain->unk28 = 0;
    rain->unk2C = 0.1f;
    return rain;
}

void fxrain_setIntensity(Struct_fxrain *rain, f32 arg1, f32 arg2, f32 arg3, f32 arg4) {
    rain->unk30 = 1;
    rain->unk34 = 0.0f;
    rain->unk38 = 0.1f;
    rain->unk3C[0] = arg1;
    rain->unk3C[1] = arg2;
    rain->unk3C[2] = arg3;
    rain->unk3C[3] = arg4;
}

void fxrain_start(Struct_fxrain *rain) {
    fxrain_setState(rain, 1);
}

void fxrain_stop(Struct_fxrain *rain) {
    u8 tmp;

    fxrain_setState(rain, 2);
    if (!(tmp = rain->sfxsource)) {
        return;
    }
    sfxsource_setEnvelope(tmp, 0.0f, 0.0f, 3.0f);
    rain->sfxsource = 0;
}

void fxrain_update(Struct_fxrain *rain) {
    f32 cameraPosition[3];
    f32 delta;
    f32 maxDistance;
    s32 i;
    Struct_fxrain_drop *drop;

    delta = time_getDelta();
    camera_getCoords(cameraPosition);
    ml_getdiff_vec3f(rain->unk10, cameraPosition, rain->position);
    ml_vec3f_copy(rain->position, cameraPosition);
    if (camera_getActivePlayerFogIndex()) {
        vector_clear(rain->drops);
    }
    if (vector_size(rain->drops) > 0) {
        if (rain->sfxsource == 0) {
            rain->sfxsource = sfxsource_new();
            sfxSource_setunk43_7ByIndex(rain->sfxsource, 3);
            sfxsource_setSfxId(rain->sfxsource, 0x465);
            sfxsource_setPitchFlutter(rain->sfxsource, 0.95f, 1.05f, 0.01f);
            sfxsource_setEnvelope(rain->sfxsource, 3.0f, 12960000.0f, 0);
            sfxsource_setDistanceMode(rain->sfxsource, 2);
            sfxsource_setVolumeFlutter(rain->sfxsource, 5000, 6000, 5.0f);
            sfxsource_play(rain->sfxsource);
        }
    } else if (rain->sfxsource != 0) {
        sfxsource_freeSfxsourceByIndex(rain->sfxsource);
        rain->sfxsource = 0;
    }
    for (i = 0; i < vector_size(rain->drops); i++) {
        drop = vector_at(rain->drops, i);
        drop->position[0] += drop->velocity[0] * delta;
        drop->position[1] += drop->velocity[1] * delta;
        drop->position[2] += drop->velocity[2] * delta;
        if (drop->position[1] < cameraPosition[1] - 500.0f && !drop->unk18) {
            vector_erase(rain->drops, i);
            i--;
        }
    }
    rain->unk1C++;
    if (rain->unk1C < vector_size(rain->drops)) {
        drop = vector_at(rain->drops, rain->unk1C);
        maxDistance = 2200.0f;
        if (ml_vec3f_distance_sq(drop->position, cameraPosition) > maxDistance * maxDistance) {
            vector_erase(rain->drops, rain->unk1C);
        }
    } else {
        rain->unk1C = 0;
    }
    if (rain->unk30 != 0) {
        rain->unk34 += delta;
        if (rain->unk34 >= rain->unk3C[rain->unk30 - 1]) {
            rain->unk34 = 0.0f;
            rain->unk30++;
            if (rain->unk30 >= 5) {
                rain->unk30 = 1;
            }
        }
        if (rain->unk30 == 1) {
            rain->unk38 = (1.0f - rain->unk34 / rain->unk3C[0]) * 0.1f;
        } else if (rain->unk30 == 2) {
            rain->unk38 = 0.01f;
        } else if (rain->unk30 == 3) {
            rain->unk38 = rain->unk34 / rain->unk3C[2] * 0.1f;
        } else {
            rain->unk38 = 0.01f;
        }
        if (rain->unk38 <= 0.01f) {
            rain->unk38 = 0.01f;
        }
    }
    if (ml_timer_update(&rain->unk2C, delta)) {
        if (rain->unk28 == 1 && !camera_getActivePlayerFogIndex() && rain->unk30 != 4) {
            fxrain_spawnDrop(rain);
        }
        if (rain->unk30) {
            rain->unk2C = rain->unk38;
        } else {
            rain->unk2C = 0.01f;
        }
    }
}
