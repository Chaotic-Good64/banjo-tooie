#include "common.h"
#include "vector.h"

typedef struct {
    s32 assetId;
    f32 position[3];
    f32 velocity[3];
    f32 rotation[3];
    f32 rotationSpeed[3];
    u8 unk34;
} Struct_fxleaves_leaf;
typedef struct {
    f32 position[3];
    f32 unkC[3];
    s32 unk18;
    Vector *leaves;
    s16 maxLeaves;
    u8 unk22;
    s32 assetIds[4];
    u8 nextAsset;
    f32 unk38;
} Struct_fxleaves;


void activePlayer_getCoords(f32 *);
void coords_getCameraRotation(f32 *);
void coords_setTargetRotation(f32 *);
void ml_vec3f_assign_value(f32 *, f32, f32, f32);
f32 ml_vec3f_magnitude_sq(f32 *);
void ml_vec3f_rotate_yaw(f32 *, f32 *, f32);
void ml_vec3f_sum(f32 *, f32 *, f32 *);
void ml_vec3f_copy(f32 *, f32 *);
void ml_vec3f_clear(f32 *);
f32 ml_vec3f_distance(f32 *, f32 *);
void ml_getdiff_vec3f(f32 *, f32 *, f32 *);
int ml_timer_update(f32 *, f32);
s32 camera_getActivePlayerFogIndex(void);
s32 modelRender_wasLastDrawVisible(void);
void *asset_load(s32);
void *modelRender_drawModel(f32 *, f32 *, f32, f32 *, void *);
void *heap_alloc(s32);
void heap_free(void *);
s32 vector_size(Vector* vec);
void* vector_push_back(Vector** vec_ptr);
f32 rand_fBounded(f32, f32);
s32 coords_isPointVisibleWithMirror(f32 x, f32 y, f32 z);
void* vector_begin(Vector* vec);
void* vector_end(Vector* vec);
void func_800DF830(s32);
Vector* vector_new(u32 element_size, u32 count);
f32 time_getDelta(void);
void* vector_at(Vector* vec, s32 index);
void vector_erase(Vector* vec, u32 index);
void vector_clear();

void fxleaves_spawnLeaf(Struct_fxleaves *arg0);
void fxleaves_setMode(Struct_fxleaves *arg0, s32 arg1);

void fxleaves_spawnLeaf(Struct_fxleaves *arg0) {
    f32 playerPosition[3];
    f32 sp68[3];
    f32 cameraRotation[3];
    f32 distance;
    s32 i;
    Struct_fxleaves_leaf *leaf;
    f32 position[3];

    if (vector_size(arg0->leaves) < arg0->maxLeaves) {
        activePlayer_getCoords(playerPosition);
        coords_getCameraRotation(sp68);
        coords_setTargetRotation(cameraRotation);
        leaf = vector_push_back(&arg0->leaves);
        distance = rand_fBounded(50.0f, 1200.0f);
        ml_vec3f_assign_value(position, 0.0f, rand_fBounded(200.0f, 500.0f), -distance);
        if (ml_vec3f_magnitude_sq(arg0->unkC) < 25.0f) {
            ml_vec3f_rotate_yaw(position, position, rand_fBounded(0.0f, 360.0f));
        } else {
            ml_vec3f_rotate_yaw(position, position, cameraRotation[1] + rand_fBounded(-70.0f, 70.0f));
        }
        ml_vec3f_sum(position, playerPosition, position);
        if (distance < 600.0f) {
            for (i = 0; i < 10 && coords_isPointVisibleWithMirror(position[0], position[1] - 10.0f, position[2]); i++) {
                position[1] += 100.0f;
            }
        }
        ml_vec3f_copy(leaf->position, position);
        ml_vec3f_assign_value(leaf->velocity, 0.0f, -100.0f, 0.0f);
        ml_vec3f_clear(leaf->rotation);
        ml_vec3f_assign_value(leaf->rotationSpeed, rand_fBounded(-300.0f, 300.0f), rand_fBounded(-300.0f, 300.0f), rand_fBounded(-300.0f, 300.0f));
        arg0->nextAsset++;
        if (arg0->nextAsset >= 4) {
            arg0->nextAsset = 0;
        }
        leaf->assetId = arg0->assetIds[arg0->nextAsset];
    }
}

void fxleaves_setMode(Struct_fxleaves *arg0, s32 arg1) {
    arg0->unk22 = arg1;
}

void fxleaves_clear(Struct_fxleaves *arg0) {
    vector_clear(arg0->leaves);
}

void fxleaves_draw(Struct_fxleaves *arg0) {
    Struct_fxleaves_leaf *start;
    Struct_fxleaves_leaf *leaf;
    Struct_fxleaves_leaf *end;

    start = vector_begin(arg0->leaves);
    end = vector_end(arg0->leaves);
    for (leaf = start; leaf < end; leaf++) {
        func_800DF830(2);
        modelRender_drawModel(leaf->position, leaf->rotation, 1.0f, NULL, asset_load(leaf->assetId));
        leaf->unk34 = modelRender_wasLastDrawVisible();
    }
}

int fxleaves_isFinished(Struct_fxleaves *arg0) {
    return (arg0->unk22 != 1) && (vector_size(arg0->leaves) == 0);
}

void fxleaves_free(Struct_fxleaves *arg0) {
    vector_free(arg0->leaves);
    heap_free(arg0);
}

Struct_fxleaves *fxleaves_init(s32 maxLeaves) {
    Struct_fxleaves *leaves = heap_alloc(sizeof(Struct_fxleaves));

    leaves->unk18 = 0;
    leaves->position[0] = leaves->position[1] = leaves->position[2] = 0.0f;
    leaves->unkC[0] = leaves->unkC[1] = leaves->unkC[2] = 0.0f;
    leaves->leaves = vector_new(sizeof(Struct_fxleaves_leaf), maxLeaves);
    leaves->maxLeaves = maxLeaves;
    leaves->unk22 = 0;
    leaves->assetIds[0] = 0x9ED;
    leaves->assetIds[1] = 0x9EE;
    leaves->assetIds[2] = 0x9EF;
    leaves->assetIds[3] = 0x9F0;
    leaves->nextAsset = 0;
    leaves->unk38 = 0.1f;
    return leaves;
}

void fxleaves_start(Struct_fxleaves *arg0) {
    fxleaves_setMode(arg0, 1);
}

void fxleaves_stop(Struct_fxleaves *arg0) {
    fxleaves_setMode(arg0, 2);
}

void fxleaves_update(Struct_fxleaves *arg0) {
    f32 playerPosition[3];
    f32 delta;
    s32 i;
    Struct_fxleaves_leaf *leaf;

    delta = time_getDelta();
    activePlayer_getCoords(playerPosition);
    ml_getdiff_vec3f(arg0->unkC, playerPosition, arg0->position);
    ml_vec3f_copy(arg0->position, playerPosition);
    if (camera_getActivePlayerFogIndex()) {
        vector_clear(arg0->leaves);
    }
    for (i = 0; i < vector_size(arg0->leaves); i++) {
        leaf = vector_at(arg0->leaves, i);
        leaf->position[0] += leaf->velocity[0] * delta;
        leaf->position[1] += leaf->velocity[1] * delta;
        leaf->position[2] += leaf->velocity[2] * delta;
        leaf->velocity[0] += rand_fBounded(-400.0f, 400.0f) * delta;
        leaf->velocity[2] += rand_fBounded(-400.0f, 400.0f) * delta;
        leaf->rotation[0] += leaf->rotationSpeed[0] * delta;
        leaf->rotation[1] += leaf->rotationSpeed[1] * delta;
        leaf->rotation[2] += leaf->rotationSpeed[2] * delta;
        leaf->rotationSpeed[0] += rand_fBounded(-300.0f, 300.0f) * delta;
        leaf->rotationSpeed[1] += rand_fBounded(-300.0f, 300.0f) * delta;
        leaf->rotationSpeed[2] += rand_fBounded(-300.0f, 300.0f) * delta;
        if (leaf->position[1] < playerPosition[1] - 500.0f && leaf->unk34 == 0) {
            vector_erase(arg0->leaves, i);
            i--;
        }
    }
    arg0->unk18++;
    if (arg0->unk18 < vector_size(arg0->leaves)) {
        leaf = vector_at(arg0->leaves, arg0->unk18);
        if (ml_vec3f_distance(leaf->position, playerPosition) > 1320.0f) {
            vector_erase(arg0->leaves, arg0->unk18);
        }
    } else {
        arg0->unk18 = 0;
    }
    if (ml_timer_update(&arg0->unk38, delta)) {
        if (arg0->unk22 == 1 && !camera_getActivePlayerFogIndex()) {
            fxleaves_spawnLeaf(arg0);
        }
        arg0->unk38 = 0.1f;
    }
}
