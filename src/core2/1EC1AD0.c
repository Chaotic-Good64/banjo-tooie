#include "core2/1EC1AD0.h"
#include "gameflags.h"
#include "freelist.h"

// A tested point as one view sees it.
typedef struct {
    f32 screen[2];
    f32 unk8;       // distance of the point from the camera
    f32 unkC;       // distance of whatever is drawn at that place of the screen
    f32 camera[3];
    f32 unk1C[3];   // the point
    f32 unk28[3];   // what is drawn there instead
    s16 unk34;      // 1: visible, 0: hidden, -1: not on the screen
    s16 unk36;      // to be tested in this frame
} Struct_1EC1AD0_View;

typedef struct {
    f32 position[3];
    f32 unkC;
    Struct_1EC1AD0_View views[2][5];
    s16 unk240;
} Struct_1EC1AD0_Point;

// Turns depths of the z buffer back into distances.
typedef struct {
    f32 unk0;
    f32 unk4;
    s32 isValid;
} Struct_1EC1AD0_Projection;

typedef struct {
    FreeList *points;
    Struct_1EC1AD0_Projection projections[2][5];
    s32 frame;
} Struct_8012D600;

extern Struct_8012D600 D_8012D600;

s32 map_getActiveViewport();
void ml_vec3f_apply_scale(f32 *, f32);
void *map_getViewportView(s32);
void func_800CA6D4(void *, f32 *, f32 *);
s32 camera_projectPoint(s32, f32 *, f32 *, s32 *);
f32 coords_getPointDepth(f32 *, f32 *);
void camera_getCoords(f32 *);
s32 graphics_updatePointProjection(u8, s32, f32 *, f32 *);

typedef struct {
    s32 shift;
    s32 add;
} Struct_800E81E0;

extern Struct_800E81E0 D_801234C0[];
u16 zbuffer_getDepthAt(s32 x, s32 y);
f32 mlAbsF(f32);

f32 graphics_getDepthDistance(s32 x, s32 y, f32 arg2, f32 arg3) {
    s32 depth;
    Struct_800E81E0 *entry;
    s32 value;
    f32 diff;
    s32 pad;

    depth = zbuffer_getDepthAt(x, y);
    entry = &D_801234C0[(depth >> 13) & 7];
    value = entry->add + (((depth >> 2) & 0x7FF) << entry->shift);
    diff = (f32)((value / 256) - 0x1FF) / 511.0f - arg2;
    return (mlAbsF(diff) < 0.000001f) ? 0.0f : arg3 / diff;
}

void graphics_resetPointProjections(void) {
    s32 i;
    s32 j;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < 5; j++) {
            D_8012D600.projections[i][j].isValid = FALSE;
        }
    }
}

void graphics_updateProjectedPoints(void) {
    void *view;
    s32 i;
    s32 count;
    f32 delta;
    f32 near;
    f32 far;
    f32 scale;
    s32 j;
    Struct_1EC1AD0_Point *point;
    Struct_1EC1AD0_View *entry;

    for (j = 0; j < 5; j++) {
        view = map_getViewportView(j);
        if (view != NULL) {
            func_800CA6D4(view, &near, &far);
            scale = 1.0f / (near - far);
            D_8012D600.projections[D_8012D600.frame][j].unk0 = -((near + far) * scale);
            D_8012D600.projections[D_8012D600.frame][j].unk4 = -(2 * near * far * scale);
            D_8012D600.projections[D_8012D600.frame][j].isValid = TRUE;
        } else {
            D_8012D600.projections[D_8012D600.frame][j].isValid = FALSE;
        }
    }
    D_8012D600.frame++;
    if (D_8012D600.frame >= 2) {
        D_8012D600.frame = 0;
    }
    if (flag_getValue(FLAG5_D4E_UNK) || flag_getValue(FLAG5_D4F_UNK)) {
        _chjiggygamenew_fixFramebufferSeam();
    }
    if (D_8012D600.points != NULL) {
        count = freelist_capacity(D_8012D600.points);
        for (i = 1; i < count; i++) {
            if (freelist_is_element_alive(D_8012D600.points, i)) {
                point = freelist_at(D_8012D600.points, i);
                for (j = 0; j < 5; j++) {
                    entry = &point->views[D_8012D600.frame][j];
                    if (entry->unk36 && D_8012D600.projections[D_8012D600.frame][j].isValid) {
                        if (!(entry->screen[0] < 0.0f) && !(entry->screen[0] >= 304.0f) && !(entry->screen[1] < 0.0f) && !(entry->screen[1] >= 228.0f)) {
                            switch (point->unk240) {
                                case 1:
                                    entry->unkC = -graphics_getDepthDistance(entry->screen[0], entry->screen[1], D_8012D600.projections[D_8012D600.frame][j].unk0, D_8012D600.projections[D_8012D600.frame][j].unk4);
                                    delta = entry->unk8 - entry->unkC;
                                    if (mlAbsF(delta) < point->unkC) {
                                        entry->unk34 = 1;
                                    } else if (delta > 0.0f) {
                                        entry->unk34 = 0;
                                    } else {
                                        entry->unk34 = 1;
                                    }
                                    ml_getdiff_vec3f(entry->unk28, entry->unk1C, entry->camera);
                                    ml_vec3f_apply_scale(entry->unk28, entry->unkC / entry->unk8);
                                    ml_vec3f_add(entry->unk28, entry->camera);
                                    break;
                                case 0:
                                    if (zbuffer_getDepthAt(entry->screen[0], entry->screen[1]) == 0xFFFC) {
                                        entry->unk34 = 1;
                                    } else {
                                        entry->unk34 = 0;
                                    }
                                    break;
                            }
                        } else {
                            entry->unk34 = -1;
                        }
                    } else {
                        entry->unk34 = -1;
                    }
                    entry->unk36 = FALSE;
                }
            }
        }
    }
}

void graphics_freeProjectedPoints(void) {
    if (D_8012D600.points != NULL) {
        freelist_free(D_8012D600.points);
        D_8012D600.points = NULL;
    }
}

s32 graphics_addProjectedPoint(s32 arg0) {
    s32 id;
    Struct_1EC1AD0_Point *point;
    s32 i;
    s32 j;

    if (D_8012D600.points == NULL) {
        D_8012D600.points = freelist_new(sizeof(Struct_1EC1AD0_Point), 4);
    }
    point = freelist_next(&D_8012D600.points, &id);
    bzero(point, sizeof(Struct_1EC1AD0_Point));
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 5; j++) {
            point->views[i][j].unk34 = -1;
        }
    }
    point->unkC = 20.0f;
    point->unk240 = arg0;
    return (u8) id;
}

void graphics_removeProjectedPoint(u8 arg0) {
    freelist_erase(D_8012D600.points, arg0);
    if (freelist_used_count(D_8012D600.points) == 0) {
        freelist_free(D_8012D600.points);
        D_8012D600.points = NULL;
    }
}

void graphics_setProjectedPosition(u8 id, f32 *src) {
    ml_vec3f_copy(((Struct_1EC1AD0_Point *)freelist_at(D_8012D600.points, id))->position, src);
}

void graphics_setProjectionTolerance(u8 id, f32 arg1) {
    ((Struct_1EC1AD0_Point *)freelist_at(D_8012D600.points, id))->unkC = arg1;
}

void graphics_updatePointProjectionWithOutput(u8 id, f32 *arg1) {
    graphics_updatePointProjection(id, map_getActiveViewport(), NULL, arg1);
}

void graphics_refreshPointProjection(u8 id) {
    graphics_updatePointProjection(id, map_getActiveViewport(), NULL, NULL);
}

s32 graphics_updatePointProjection(u8 id, s32 view, f32 *arg2, f32 *screen) {
    f32 angles[3];
    Struct_1EC1AD0_View *entry;
    Struct_1EC1AD0_Point *point;
    s32 result;
    s32 onScreen;

    point = freelist_at(D_8012D600.points, id);
    entry = &point->views[D_8012D600.frame][view];
    if (entry->unk36) {
        entry->unk36 = FALSE;
    }
    result = camera_projectPoint(view, point->position, entry->screen, &onScreen);
    if (onScreen && result) {
        entry->unk8 = coords_getPointDepth(point->position, angles);
        camera_getCoords(entry->camera);
        ml_vec3f_copy(entry->unk1C, point->position);
        entry->unk36 = TRUE;
    }
    if (screen != NULL) {
        screen[0] = entry->screen[0];
        screen[1] = entry->screen[1];
    }
    if (arg2 != NULL) {
        ml_vec3f_copy(arg2, entry->unk28);
    }
    return entry->unk34;
}

void graphics_defragProjectedPoints(void) {
    if (D_8012D600.points != NULL) {
        D_8012D600.points = freelist_defrag(D_8012D600.points);
    }
}
