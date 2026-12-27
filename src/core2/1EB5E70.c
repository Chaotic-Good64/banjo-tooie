#define MERGE_OWN_func_800A8AF0
#include "core2/1EB5E70.h"
f32 map_getViewportAspectRatio(s32);



// Callbacks run just before / after a model is drawn (BK: modelRenderCallback).
typedef struct {
    void (*pre_draw)(void *);
    void *pre_draw_arg;
    void (*post_draw)(void *);
    void *post_draw_arg;
} ModelRenderCallbacks;

// A second model drawn with the main one (BK: sSecondaryModelData).
typedef struct {
    s32 model_id;
    f32 distance_from_center;
    f32 distance_from_origin;
} SecondaryModelData;

// Scale + position offset applied to model-space points (BK: D_80383708-ish).
// (The first entry of a list is the header, the draw commands come after it.)
typedef struct {
    u8 pad0[8];
    Gfx gfx[1];
} ModelGfxList;

typedef struct {
    u8 pad0[4];
    s16 count;
    u8 pad6[2];
    s64 entries[1]; // count entries, then the pixels
} ModelTextureList;

typedef struct {
    f32 scale;
    f32 *offset;
    f32 *rotation;
    f32 *unkC;
    f32 *unk10;
    ModelTextureList *textureList;
    ModelGfxList *gfxList;
    VertexStore *vertexStore;
    void *animMtxList;
    u8 unk24;
    void *unk28;
    s32 unk2C;
    void *unk30;
    void *unk34;
    Mtx *unk38;
} ModelRenderState;

// One command in a model's geometry script (BK: struct bk_geo_cmd_s).
typedef struct {
    s32 cmd;
    s32 next_offset;
} GeoCmd;
typedef void (*GeoCmdFunc)(s32, GeoCmd *);

// Level-of-detail command: draw its children only between two distances from the camera.
typedef struct {
    u8 pad0[8];
    s16 min[3];
    s16 max[3];
    s16 child_offset;
} GeoCmdBounds;

typedef struct {
    s32 cmd;
    s32 next_offset;
    f32 max_dist;
    f32 min_dist;
    f32 center[3];
    s32 child_offset;
} GeoCmdLod;
// Runs a model's geometry script: each command (draw a part, pick a level of detail, etc.) in turn.
void modelRender_executeGeoCmds(s32 arg0, GeoCmd *cmd);
void modelRender_scalePoint(f32 *dst, f32 *src);
void modelRender_scaleAndOffsetPoint(f32 *dst, f32 *src);

// Reference-point command: records where a named point on the model ends up (e.g. a hand, for held items).
typedef struct {
    s32 cmd;
    s32 next_offset;
    s16 ref_id;
    s16 bone_index;
    f32 position[3];
} GeoCmdRefPoint;
// Visibility command: draw the children only if this sphere is on screen.
typedef struct {
    s32 cmd;
    s32 next_offset;
    s16 center[3];
    s16 radius;
    s16 child_offset;
} GeoCmdSphere;
typedef struct { s32 unk0; s32 unk4; u8 unk8; u8 unk9; } Struct_8012CA08;
void mlMtx_applyInverseTransform(s32, s32, s32, s32);
extern GeoCmdFunc *D_80123198[];

// Colours used when drawing (BK: modelRenderDynColors).
typedef struct {
    s32 prim[4];
    s32 env[4];
} ModelRenderColors;

extern Gfx *D_80122DC8[]; // two for each draw mode: opaque, translucent
void ml_copyMatrix(void *, s32);


// Hooks for special ways to draw a model, chosen with modelRender_setLighting.
typedef struct {
    void (*unk0)(ModelRenderState *, s32, s32, f32 *);
    s32 (*unk4)(MtxF *, s32 *, s16);
    void (*unk8)(void);
} Struct_80123030;
extern Struct_80123030 D_80123030[];

// Highlight data for models with reflections.
typedef struct {
    LookAt buffer[32];
    LookAt *current;
    LookAt *end;
    f32 eye[3];
} Struct_8012CA40;

// Extra transform for the next model: 1 rotation, 2 scale, 3 matrix.
typedef struct {
    s32 type;
    f32 vector[3];
} Struct_8012C9B8;

typedef struct {
    s32 cmd;
    s32 next_offset;
    s32 mode;
} GeoCmdMode;

typedef struct {
    s32 cmd;
    s32 next_offset;
    s16 dl_offset;
} GeoCmdDisplayList;

typedef struct {
    s32 cmd;
    s32 next_offset;
    s32 child_offset;
} GeoCmdGroup;

// Bone command: draw the children with the matrix of one bone.
typedef struct {
    s32 cmd;
    s32 next_offset;
    u8 child_offset;
    s8 bone_index;
} GeoCmdBone;

typedef struct {
    s32 cmd;
    s32 next_offset;
    s16 dl_offsets[6];
    s16 unk14[6];
    s16 unk20[6];
    s16 unk2C;
    s16 unk2E;
} GeoCmdSkinned;

// Switch command: draw one or some of the children, depending on the appendage visibility.
typedef struct {
    s32 cmd;
    s32 next_offset;
    s16 child_count;
    s16 appendage_id;
    s32 child_offsets[1];
} GeoCmdSwitch;

typedef struct {
    s32 cmd;
    s32 next_offset;
    s16 child_offset;
    u8 unkA;
    u8 unkB;
    u8 unkC;
    u8 unkD[1];
} GeoCmdZone;

typedef struct {
    s32 cmd;
    s32 next_offset;
    s16 count;
    s16 unkA;
    struct {
        s16 bone_index;
        s16 unk2;
    } entries[1];
} GeoCmdBoneList;

extern Gfx D_80122DB0[];
extern Gfx D_80122DF0[];
extern Gfx D_80122EB0[];
extern Gfx D_80122F70[];
s32 _cameraAreaList_searchForEntryInBounds(void *, u8 *, u8);
void _glzone_clearFlags(s32);
void _glzone_setFlag(s32, s32);
void _dbzone_updateBounds(void *, f32 *, f32, f32 *);
void _dbanim_updateVertices(void *, VertexStore *, void *);
void _dbanim_applyBoneVertices(void *, VertexStore *, void *, void *);
void better_name(Mtx *, LookAt *, f32, f32, f32, f32, f32, f32, f32, f32, f32);
f32 coords_getScale(void);
void mapFog_setColor(Gfx **);
void modelRender_setBillboardBasis(ModelRenderState *, s32, s32, f32 *);
void modelRender_clearDeformState(void);

Gfx *D_8012C820;
s32 D_8012C824;
s32 D_8012C828;
f32 D_8012C82C; // draw distance
f32 D_8012C830;
s32 D_8012C834;
s32 D_8012C838;
s32 modelRender_colorMode;
s32 modelRender_animMtxList;
void *D_8012C844;
s32 D_8012C848;
s32 modelRender_appendageVisibility[60]; // (BK: D_80383658)
s32 D_8012C940; // was the last model on screen
ModelRenderState D_8012C948;
ModelRenderColors modelRender_dynColors;
ModelRenderCallbacks modelRender_callbacks;
Struct_8012C9B8 D_8012C9B8;
MtxF D_8012C9C8;
Struct_8012CA08 D_8012CA08;
SecondaryModelData modelRender_secondaryModel;
s32 D_8012CA24; // not used
s32 D_8012CA28;
s32 D_8012CA30[2]; // not used
s16 D_8012CA38[2];
Struct_8012CA40 D_8012CA40;
MtxF D_8012CE58;
f32 D_8012CE98[3]; // camera position, used for distance checks
f32 D_8012CEA8[3]; // camera rotation
f32 D_8012CEB8[3];
s32 (*D_8012CEC4)(MtxF *, s32 *, s16);
f32 D_8012CEC8;
f32 D_8012CED0[3];
f32 D_8012CEE0[3];
f32 D_8012CEF0[3];
f32 D_8012CEFC;
f32 D_8012CF00[3];
f32 D_8012CF10[3];
f32 D_8012CF20[3];
f32 D_8012CF2C;
f32 D_8012CF30[3];
f32 D_8012CF40[3];
f32 D_8012CF50[3];
f32 D_8012CF60[3];
f32 D_8012CF70[3];
f32 D_8012CF80[3];
GeoCmdFunc *modelRender_geoCmdTable;

void modelRender_scalePoint(f32 *dst, f32 *src) {
    dst[0] = src[0] * D_8012C948.scale;
    dst[1] = src[1] * D_8012C948.scale;
    dst[2] = src[2] * D_8012C948.scale;
}

void modelRender_scaleAndOffsetPoint(f32 *dst, f32 *src) {
    dst[0] = src[0] * D_8012C948.scale + D_8012C948.offset[0];
    dst[1] = src[1] * D_8012C948.scale + D_8012C948.offset[1];
    dst[2] = src[2] * D_8012C948.scale + D_8012C948.offset[2];
}

void func_800DC61C(s32 arg0, s32 arg1) {
}
void func_800DC628(s32 arg0, s32 arg1) {
}
// Billboard command: draw the children turned towards the camera around a pivot point.
typedef struct {
    s32 cmd;
    s32 next_offset;
    s16 child_offset;
    s16 yaw_only;
    f32 pivot[3];
} GeoCmdBillboard;

// Output pointers handed down while a model is drawn.
typedef struct {
    Gfx *gfx;
    Mtx *mtx;
} GeoCmdOutput;


typedef struct {
    s32 cmd;
    s32 next_offset;
    f32 unk8[3];
    f32 unk14[3];
    s8 bone_index;
    u8 unk21;
    s16 unk22;
    s32 unk24;
} GeoCmdSort;

void func_80019AA0(void *, void *);
void *animMtxList_getBoneMtx(void *, s32);

void modelRender_drawBillboardRestricted(GeoCmdOutput *out, GeoCmd *data) {
    GeoCmdBillboard *cmd = (GeoCmdBillboard *)data;
    f32 pivot[3];

    if (cmd->child_offset != 0) {
        mlMtx_apply_vec3f_restricted(pivot, cmd->pivot);
        mlMtx_push_translation(pivot[0], pivot[1], pivot[2]);
        mlMtxRotYaw(D_8012CEA8[1]);
        if (cmd->yaw_only == 0) {
            mlMtxRotPitch(D_8012CEA8[0]);
        }
        mlMtxScale(D_8012C948.scale);
        mlMtxTranslate(-cmd->pivot[0], -cmd->pivot[1], -cmd->pivot[2]);
        mlMtxApply(out->mtx);
        gSPMatrix(out->gfx++, out->mtx, G_MTX_PUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        out->mtx++;
        modelRender_executeGeoCmds((s32) out, (GeoCmd *)((u8 *)cmd + cmd->child_offset));
        mlMtxPop();
        gSPPopMatrix(out->gfx++, G_MTX_MODELVIEW);
    }
}

void modelRender_drawBillboardScaled(GeoCmdOutput *out, GeoCmd *data) {
    GeoCmdBillboard *cmd = (GeoCmdBillboard *)data;
    f32 pivot[3];

    if (cmd->child_offset != 0) {
        modelRender_scalePoint(pivot, cmd->pivot);
        mlMtx_push_translation(pivot[0], pivot[1], pivot[2]);
        mlMtxRotYaw(D_8012CEA8[1]);
        if (cmd->yaw_only == 0) {
            mlMtxRotPitch(D_8012CEA8[0]);
        }
        mlMtxScale(D_8012C948.scale);
        mlMtxTranslate(-cmd->pivot[0], -cmd->pivot[1], -cmd->pivot[2]);
        mlMtxApply(out->mtx);
        gSPMatrix(out->gfx++, out->mtx, G_MTX_PUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        out->mtx++;
        modelRender_executeGeoCmds((s32) out, (GeoCmd *)((u8 *)cmd + cmd->child_offset));
        mlMtxPop();
        gSPPopMatrix(out->gfx++, G_MTX_MODELVIEW);
    }
}

void modelRender_drawBillboardScaledOffset(GeoCmdOutput *out, GeoCmd *data) {
    GeoCmdBillboard *cmd = (GeoCmdBillboard *)data;
    f32 pivot[3];

    if (cmd->child_offset != 0) {
        modelRender_scaleAndOffsetPoint(pivot, cmd->pivot);
        mlMtx_push_translation(pivot[0], pivot[1], pivot[2]);
        mlMtxRotYaw(D_8012CEA8[1]);
        if (cmd->yaw_only == 0) {
            mlMtxRotPitch(D_8012CEA8[0]);
        }
        mlMtxScale(D_8012C948.scale);
        mlMtxTranslate(-cmd->pivot[0], -cmd->pivot[1], -cmd->pivot[2]);
        mlMtxApply(out->mtx);
        gSPMatrix(out->gfx++, out->mtx, G_MTX_PUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        out->mtx++;
        modelRender_executeGeoCmds((s32) out, (GeoCmd *)((u8 *)cmd + cmd->child_offset));
        mlMtxPop();
        gSPPopMatrix(out->gfx++, G_MTX_MODELVIEW);
    }
}


void modelRender_drawTransformedSortedChildren(s32 arg0, GeoCmd *data) {
    GeoCmdSort *cmd = (GeoCmdSort *)data;
    f32 distance;
    s32 offset;

    if (cmd->unk21 & 2) {
        func_80019AA0(&D_8012CE58, animMtxList_getBoneMtx(D_8012C948.animMtxList, cmd->bone_index));
    }
    mlMtx_apply_vec3f_restricted(D_8012CEE0, cmd->unk8);
    mlMtx_apply_vec3f_restricted(D_8012CEF0, cmd->unk14);
    if (cmd->unk21 & 2) {
        mlMtxPop();
    }
    ml_getdiff_vec3f(D_8012CED0, D_8012CEF0, D_8012CEE0);
    ml_vec3f_subtract(D_8012CEE0, D_8012CE98);
    distance = -(D_8012CED0[0] * D_8012CEE0[0] + D_8012CED0[1] * D_8012CEE0[1] + D_8012CED0[2] * D_8012CEE0[2]);
    if (cmd->unk21 & 1) {
        if (distance >= 0.0f && (offset = cmd->unk24)) {
            D_8012CEC8 = distance;
            modelRender_executeGeoCmds(arg0, (GeoCmd *)((u8 *)cmd + offset));
        } else {
            D_8012CEC8 = distance;
            if (distance < 0.0f && cmd->unk22) {
                modelRender_executeGeoCmds(arg0, (GeoCmd *)((u8 *)cmd + cmd->unk22));
            }
        }
    } else {
        D_8012CEC8 = distance;
        if (distance >= 0.0f) {
            if (cmd->unk22) {
                modelRender_executeGeoCmds(arg0, (GeoCmd *)((u8 *)cmd + cmd->unk22));
            }
            if (cmd->unk24) {
                modelRender_executeGeoCmds(arg0, (GeoCmd *)((u8 *)cmd + cmd->unk24));
            }
        } else {
            if (cmd->unk24) {
                modelRender_executeGeoCmds(arg0, (GeoCmd *)((u8 *)cmd + cmd->unk24));
            }
            if (cmd->unk22) {
                modelRender_executeGeoCmds(arg0, (GeoCmd *)((u8 *)cmd + cmd->unk22));
            }
        }
    }
}


void modelRender_drawScaledSortedChildren(s32 arg0, GeoCmd *data) {
    GeoCmdSort *cmd = (GeoCmdSort *)data;
    f32 distance;
    s32 offset;

    modelRender_scalePoint(D_8012CF10, cmd->unk8);
    modelRender_scalePoint(D_8012CF20, cmd->unk14);
    ml_getdiff_vec3f(D_8012CF00, D_8012CF20, D_8012CF10);
    ml_vec3f_subtract(D_8012CF10, D_8012CE98);
    distance = -(D_8012CF00[0] * D_8012CF10[0] + D_8012CF00[1] * D_8012CF10[1] + D_8012CF00[2] * D_8012CF10[2]);
    if (cmd->unk21 & 1) {
        if (distance >= 0.0f && (offset = cmd->unk24)) {
            D_8012CEFC = distance;
            modelRender_executeGeoCmds(arg0, (GeoCmd *)((u8 *)cmd + offset));
        } else {
            D_8012CEFC = distance;
            if (distance < 0.0f && cmd->unk22) {
                modelRender_executeGeoCmds(arg0, (GeoCmd *)((u8 *)cmd + cmd->unk22));
            }
        }
    } else {
        D_8012CEFC = distance;
        if (distance >= 0.0f) {
            if (cmd->unk22) {
                modelRender_executeGeoCmds(arg0, (GeoCmd *)((u8 *)cmd + cmd->unk22));
            }
            if (cmd->unk24) {
                modelRender_executeGeoCmds(arg0, (GeoCmd *)((u8 *)cmd + cmd->unk24));
            }
        } else {
            if (cmd->unk24) {
                modelRender_executeGeoCmds(arg0, (GeoCmd *)((u8 *)cmd + cmd->unk24));
            }
            if (cmd->unk22) {
                modelRender_executeGeoCmds(arg0, (GeoCmd *)((u8 *)cmd + cmd->unk22));
            }
        }
    }
}


void modelRender_drawOffsetSortedChildren(s32 arg0, GeoCmd *data) {
    GeoCmdSort *cmd = (GeoCmdSort *)data;
    f32 distance;
    s32 offset;

    modelRender_scaleAndOffsetPoint(D_8012CF40, cmd->unk8);
    modelRender_scaleAndOffsetPoint(D_8012CF50, cmd->unk14);
    ml_getdiff_vec3f(D_8012CF30, D_8012CF50, D_8012CF40);
    ml_vec3f_subtract(D_8012CF40, D_8012CE98);
    distance = -(D_8012CF30[0] * D_8012CF40[0] + D_8012CF30[1] * D_8012CF40[1] + D_8012CF30[2] * D_8012CF40[2]);
    if (cmd->unk21 & 1) {
        if (distance >= 0.0f && (offset = cmd->unk24)) {
            D_8012CF2C = distance;
            modelRender_executeGeoCmds(arg0, (GeoCmd *)((u8 *)cmd + offset));
        } else {
            D_8012CF2C = distance;
            if (distance < 0.0f && cmd->unk22) {
                modelRender_executeGeoCmds(arg0, (GeoCmd *)((u8 *)cmd + cmd->unk22));
            }
        }
    } else {
        D_8012CF2C = distance;
        if (distance >= 0.0f) {
            if (cmd->unk22) {
                modelRender_executeGeoCmds(arg0, (GeoCmd *)((u8 *)cmd + cmd->unk22));
            }
            if (cmd->unk24) {
                modelRender_executeGeoCmds(arg0, (GeoCmd *)((u8 *)cmd + cmd->unk24));
            }
        } else {
            if (cmd->unk24) {
                modelRender_executeGeoCmds(arg0, (GeoCmd *)((u8 *)cmd + cmd->unk24));
            }
            if (cmd->unk22) {
                modelRender_executeGeoCmds(arg0, (GeoCmd *)((u8 *)cmd + cmd->unk22));
            }
        }
    }
}

void func_800DCEC8(GeoCmdOutput *out, GeoCmd *data) {
    GeoCmdMode *cmd = (GeoCmdMode *)data;

    switch (cmd->mode) {
        case 1:
            gSPDisplayList(out->gfx++, OS_K0_TO_PHYSICAL(D_8012C820 + 13));
            break;
        case 2:
            gSPDisplayList(out->gfx++, OS_K0_TO_PHYSICAL(D_8012C820));
            break;
    }
}

void modelRender_drawBoneCommands(GeoCmdOutput *out, GeoCmd *data) {
    GeoCmdBone *cmd = (GeoCmdBone *)data;

    if (D_8012C948.animMtxList != NULL) {
        func_80019AA0(&D_8012CE58, animMtxList_getBoneMtx(D_8012C948.animMtxList, cmd->bone_index));
        mlMtxApply(out->mtx);
        gSPMatrix(out->gfx++, out->mtx, G_MTX_PUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        out->mtx++;
    }
    if (cmd->child_offset != 0) {
        modelRender_executeGeoCmds((s32) out, (GeoCmd *)((u8 *)cmd + cmd->child_offset));
    }
    if (D_8012C948.animMtxList != NULL) {
        mlMtxPop();
        gSPPopMatrix(out->gfx++, G_MTX_MODELVIEW);
    }
}

void modelRender_drawDisplayList(GeoCmdOutput *out, GeoCmd *data) {
    GeoCmdDisplayList *cmd = (GeoCmdDisplayList *)data;
    Gfx *dl = &D_8012C948.gfxList->gfx[cmd->dl_offset];

    gSPDisplayList(out->gfx++, osVirtualToPhysical(dl));
}

void modelRender_drawSkinnedParts(GeoCmdOutput *out, GeoCmd *data) {
    GeoCmdSkinned *cmd = (GeoCmdSkinned *)data;
    Gfx *gfx = out->gfx;
    s32 i;

    gSPDisplayList(gfx++, osVirtualToPhysical(cmd->dl_offsets[0] + D_8012C948.gfxList->gfx));
    mlMtxApply(out->mtx);
    for (i = 1; cmd->dl_offsets[i] != 0; i++) {
        gSPMatrix(gfx++, out->mtx, G_MTX_PUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        gSPDisplayList(gfx++, osVirtualToPhysical(cmd->dl_offsets[i] + D_8012C948.gfxList->gfx));
    }
    out->gfx = gfx;
    out->mtx++;
}

void modelRender_drawGroup(s32 arg0, GeoCmd *data) {
    GeoCmdGroup *cmd = (GeoCmdGroup *)data;

    modelRender_executeGeoCmds(arg0, (GeoCmd *)((u8 *)cmd + cmd->child_offset));
}

void modelRender_drawOffsetDisplayList(Gfx **gfx, u8 *arg1) {
    gSPDisplayList((*gfx)++, osVirtualToPhysical(&D_8012C948.gfxList->gfx[*(s16 *)(arg1 + 0xA)]));
}

typedef struct {
    s32 unk0;
    s32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10[3];
    s32 unk1C;
} Struct_800DD214;


void modelRender_drawDistanceRangeChild(s32 arg0, GeoCmd *arg1) {
    Struct_800DD214 *cmd = (Struct_800DD214 *)arg1;
    f32 dist;

    if (cmd->unk1C != 0) {
        if (D_8012CA38[0] != 0) {
            D_8012CA38[1]++;
            if (D_8012CA38[0] == D_8012CA38[1]) {
                modelRender_executeGeoCmds(arg0, (GeoCmd *)((u8 *)cmd + cmd->unk1C));
            }
        } else {
            mlMtx_apply_vec3f_restricted(D_8012CF60, cmd->unk10, cmd);
            dist = ml_vec3f_distance_sq(D_8012CF60, D_8012CE98);
            if ((cmd->unkC * cmd->unkC < dist) && (dist <= cmd->unk8 * cmd->unk8)) {
                modelRender_executeGeoCmds(arg0, (GeoCmd *)((u8 *)cmd + cmd->unk1C));
            }
        }
    }
}

// Geometry command: draw the child commands only if the camera is between min and max distance.
void modelRender_geoCmd_LOD(s32 arg0, GeoCmdLod *cmd) {
    f32 dist_sq;

    if (cmd->child_offset != 0) {
        modelRender_scalePoint(D_8012CF70, cmd->center);
        dist_sq = ml_vec3f_distance_sq(D_8012CF70, D_8012CE98);
        if (cmd->min_dist * cmd->min_dist < dist_sq && dist_sq <= cmd->max_dist * cmd->max_dist) {
            modelRender_executeGeoCmds(arg0, (GeoCmd *)((u8 *)cmd + cmd->child_offset));
        }
    }
}

// Same as modelRender_geoCmd_LOD, but the centre point is also offset by the model's position.
void modelRender_drawLod(s32 arg0, GeoCmdLod *cmd) {
    f32 dist_sq;

    if (cmd->child_offset != 0) {
        modelRender_scaleAndOffsetPoint(D_8012CF80, cmd->center);
        dist_sq = ml_vec3f_distance_sq(D_8012CF80, D_8012CE98);
        if (cmd->min_dist * cmd->min_dist < dist_sq && dist_sq <= cmd->max_dist * cmd->max_dist) {
            modelRender_executeGeoCmds(arg0, (GeoCmd *)((u8 *)cmd + cmd->child_offset));
        }
    }
}


// Same as modelRender_geoCmd_REFPOINT, but transformed by the bone's matrix when the model is animated.
void modelRender_setRefPointFromBone(s32 arg0, GeoCmdRefPoint *cmd) {
    s32 pad;
    f32 pos[3];

    if (D_8012C844 != NULL) {
        if (D_8012C948.animMtxList) {
            func_80019AA0(&D_8012CE58, animMtxList_getBoneMtx(D_8012C948.animMtxList, cmd->bone_index));
            mlMtx_apply_vec3f_restricted(pos, cmd->position);
            mlMtxPop();
        } else {
            mlMtx_apply_vec3f_restricted(pos, cmd->position);
        }
        refPoints_setPosition(D_8012C844, cmd->ref_id, pos);
    }
}

// Geometry command: record where a named reference point (like a hand) ends up, scaled to the model.
void modelRender_geoCmd_REFPOINT(s32 arg0, GeoCmdRefPoint *cmd) {
    s32 pad;
    f32 pos[3];

    if (D_8012C844 != NULL) {
        ml_getScaledVec3f(pos, cmd->position, D_8012C948.scale);
        refPoints_setPosition(D_8012C844, cmd->ref_id, pos);
    }
}

// Same as modelRender_geoCmd_REFPOINT, also offset by the model position.
void modelRender_setRefPointScaled(s32 arg0, GeoCmdRefPoint *cmd) {
    s32 pad;
    f32 pos[3];

    if (D_8012C844 != NULL) {
        ml_getScaledVec3f(pos, cmd->position, D_8012C948.scale);
        ml_vec3f_add(pos, D_8012C948.offset);
        refPoints_setPosition(D_8012C844, cmd->ref_id, pos);
    }
}

void func_800DD56C(s32 arg0, GeoCmd *data) {
    GeoCmdSwitch *cmd = (GeoCmdSwitch *)data;
    s32 visibility = modelRender_appendageVisibility[cmd->appendage_id];
    s32 bits;
    s32 i;
    s32 *offset;
    GeoCmdSwitch *base;

    if (cmd->appendage_id != 0 && visibility != 0) {
        if (visibility > 0) {
            // draw one child
            if (cmd->child_count >= visibility) {
                modelRender_executeGeoCmds(arg0, (GeoCmd *)(((GeoCmdSwitch *)((s32)cmd + ((visibility - 1) << 2)))->child_offsets[0] + (u8 *)(base = cmd)));
            }
        } else {
            // draw every child whose bit is set
            bits = -visibility;
            offset = cmd->child_offsets;
            for (i = 0; i < cmd->child_count; i++) {
                if (offset) {}
                if (bits & 1) {
                    modelRender_executeGeoCmds(arg0, (GeoCmd *)(*offset + (u8 *)(base = cmd)));
                }
                bits >>= 1;
                offset++;
            }
        }
    }
}

typedef struct {
    u8 pad0[0x8];
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
} Struct_1EB5E70_800DD65C;

void modelRender_drawDeformedDisplayList(Gfx **gfx, Struct_1EB5E70_800DD65C *cmd) {
    s32 pad_top;
    s32 sp38;
    MtxF *mtx;
    Gfx *dl;
    s32 sp2C;

    sp38 = cmd->unkA;
    mtx = mlMtx_get_stack_pointer();
    if (cmd->unkE != 0) {
        sp2C = sp38;
        if (cmd->unkE & 1) {
            modelRender_deformVertices(mtx, &sp2C, cmd->unkC);
        }
    }
    if (D_8012CEC4 != NULL) {
        D_8012CEC4(mtx, &sp38, cmd->unkC);
    }
    dl = (Gfx *)D_8012C948.gfxList + cmd->unk8 + 1;
    gSPDisplayList((*gfx)++, osVirtualToPhysical(dl));
}

void func_800DD728(GeoCmdOutput *out, GeoCmd *data) {
    GeoCmdSkinned *cmd = (GeoCmdSkinned *)data;
    s32 i;
    s32 sp6C;
    s32 sp68;
    MtxF *mtx;
    MtxF *prevMtx;

    sp68 = sp6C = cmd->unk2C;
    mtx = mlMtx_get_stack_pointer();
    prevMtx = mlMtx_getPrevious();
    mlMtxApply(out->mtx);
    if (cmd->unk2E != 0 && (cmd->unk2E & 1)) {
        if (cmd->unk20[0] != 0) {
            modelRender_deformVertices(mtx, &sp68, cmd->unk20[0]);
        }
        if (cmd->unk14[0] != 0) {
            modelRender_deformVertices(prevMtx, &sp68, cmd->unk14[0]);
        }
    }
    if (D_8012CEC4 != NULL) {
        if (cmd->unk20[0] != 0) {
            D_8012CEC4(mtx, &sp6C, cmd->unk20[0]);
        }
        if (cmd->unk14[0] != 0) {
            D_8012CEC4(prevMtx, &sp6C, cmd->unk14[0]);
        }
    }
    gSPDisplayList(out->gfx++, osVirtualToPhysical(cmd->dl_offsets[0] + D_8012C948.gfxList->gfx));
    for (i = 1; cmd->dl_offsets[i] != 0; i++) {
        if (cmd->unk2E != 0 && (cmd->unk2E & 1)) {
            if (cmd->unk20[i] != 0) {
                modelRender_deformVertices(mtx, &sp68, cmd->unk20[i]);
            }
            if (cmd->unk14[i] != 0) {
                modelRender_deformVertices(prevMtx, &sp68, cmd->unk14[i]);
            }
        }
        if (D_8012CEC4 != NULL) {
            if (cmd->unk20[i] != 0) {
                D_8012CEC4(mtx, &sp6C, cmd->unk20[i]);
            }
            if (cmd->unk14[i] != 0) {
                D_8012CEC4(prevMtx, &sp6C, cmd->unk14[i]);
            }
        }
        gSPMatrix(out->gfx++, out->mtx, G_MTX_PUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        gSPDisplayList(out->gfx++, osVirtualToPhysical(cmd->dl_offsets[i] + D_8012C948.gfxList->gfx));
    }
    out->mtx++;
}

void func_800DD998(GeoCmdOutput *out, GeoCmd *data) {
    GeoCmdSkinned *cmd = (GeoCmdSkinned *)data;
    s32 i;
    s32 sp64;
    s32 sp60;
    MtxF *mtx;
    MtxF *prevMtx;

    sp60 = sp64 = cmd->unk2C;
    mtx = mlMtx_get_stack_pointer();
    prevMtx = mlMtx_getPrevious();
    mlMtxApply(out->mtx);
    i = 0;
    do {
        if (cmd->unk2E != 0 && (cmd->unk2E & 1)) {
            if (cmd->unk20[i] != 0) {
                modelRender_deformVertices(mtx, &sp60, cmd->unk20[i]);
            }
            if (cmd->unk14[i] != 0) {
                modelRender_deformVertices(prevMtx, &sp60, cmd->unk14[i]);
            }
        }
        if (D_8012CEC4 != NULL) {
            if (cmd->unk20[i] != 0) {
                D_8012CEC4(mtx, &sp64, cmd->unk20[i]);
            }
            if (cmd->unk14[i] != 0) {
                D_8012CEC4(prevMtx, &sp64, cmd->unk14[i]);
            }
        }
        gSPDisplayList(out->gfx++, osVirtualToPhysical(cmd->dl_offsets[i] + D_8012C948.gfxList->gfx));
        gSPMatrix(out->gfx++, out->mtx, G_MTX_PUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        i++;
    } while (cmd->dl_offsets[i] != 0);
    out->mtx++;
}

void modelRender_drawSkinnedDisplayLists(GeoCmdOutput *out, GeoCmd *data) {
    GeoCmdSkinned *cmd = (GeoCmdSkinned *)data;
    s32 i;

    mlMtxApply(out->mtx);
    i = 0;
    do {
        gSPDisplayList(out->gfx++, osVirtualToPhysical(cmd->dl_offsets[i] + D_8012C948.gfxList->gfx));
        gSPMatrix(out->gfx++, out->mtx, G_MTX_PUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        i++;
    } while (cmd->dl_offsets[i] != 0);
    out->mtx++;
}

void modelRender_cullBounds(s32 arg0, GeoCmd *data) {
    f32 min[3];
    f32 max[3];
    s32 i;
    GeoCmdBounds *cmd = (GeoCmdBounds *)data;

    if (cmd->child_offset != 0) {
        for (i = 0; i < 3; i++) {
            min[i] = cmd->min[i] * D_8012C948.scale;
            max[i] = cmd->max[i] * D_8012C948.scale;
        }
        if (coords_isBoxVisible(min, max)) {
            modelRender_executeGeoCmds(arg0, (GeoCmd *)((u8 *)cmd + cmd->child_offset));
        }
    }
}

void modelRender_cullOffsetBounds(s32 arg0, GeoCmdBounds *arg1) {
    f32 sp34[4];
    f32 sp28[4];
    if (arg1->child_offset != 0) {
        ml_vec3s_to_vec3f(&sp34[1], arg1->min);
        ml_vec3s_to_vec3f(&sp28[2], arg1->max);
        ml_vec3f_apply_scale(&sp34[1], D_8012C948.scale);
        ml_vec3f_apply_scale(&sp28[2], D_8012C948.scale);
        ml_vec3f_add(&sp34[1], D_8012C948.offset);
        ml_vec3f_add(&sp28[2], D_8012C948.offset);
        if (coords_isBoxVisible(&sp34[1], &sp28[2]) != 0) modelRender_executeGeoCmds(arg0, (u8 *)arg1 + arg1->child_offset);
    }
}

typedef struct {
    s32 cmd;
    s32 next_offset;
    s16 center[3];
    s16 radius;
    s16 child_offset;
    s16 bone_index;
} GeoCmdBoneSphere;

void modelRender_cullBoneSphere(s32 arg0, GeoCmd *data) {
    f32 center[3];
    f32 radius;
    GeoCmdBoneSphere *cmd = (GeoCmdBoneSphere *)data;

    if (cmd->bone_index == -1) {
        ml_vec3s_to_vec3f(center, cmd->center);
        ml_vec3f_apply_scale(center, D_8012C948.scale);
        radius = cmd->radius * D_8012C948.scale;
        if (coords_isSphereVisible(center, radius) && cmd->child_offset) {
            modelRender_executeGeoCmds(arg0, (GeoCmd *)((u8 *)cmd + cmd->child_offset));
        }
    } else {
        ml_vec3s_to_vec3f(center, cmd->center);
        radius = cmd->radius * D_8012C948.scale;
        if (D_8012C948.animMtxList) {
            func_80019AA0(&D_8012CE58, animMtxList_getBoneMtx(D_8012C948.animMtxList, cmd->bone_index));
            mlMtx_apply_vec3f(center, center);
            mlMtxPop();
        } else {
            mlMtx_apply_vec3f(center, center);
        }
        if (coords_isSphereVisible(center, radius) && cmd->child_offset) {
            modelRender_executeGeoCmds(arg0, (GeoCmd *)((u8 *)cmd + cmd->child_offset));
        }
    }
}

void modelRender_cullSphere(s32 arg0, GeoCmd *data) {
    f32 center[3];
    f32 radius;
    GeoCmdSphere *cmd = (GeoCmdSphere *)data;

    ml_vec3s_to_vec3f(center, cmd->center);
    ml_vec3f_apply_scale(center, D_8012C948.scale);
    radius = cmd->radius * D_8012C948.scale;
    if (coords_isSphereVisible(center, radius) && cmd->child_offset != 0) {
        modelRender_executeGeoCmds(arg0, (GeoCmd *)((u8 *)cmd + cmd->child_offset));
    }
}

void modelRender_cullOffsetSphere(s32 arg0, GeoCmd *data) {
    f32 center[3];
    f32 radius;
    GeoCmdSphere *cmd = (GeoCmdSphere *)data;

    ml_vec3s_to_vec3f(center, cmd->center);
    ml_vec3f_apply_scale(center, D_8012C948.scale);
    ml_vec3f_add(center, D_8012C948.offset);
    radius = cmd->radius * D_8012C948.scale;
    if (coords_isSphereVisible(center, radius) && cmd->child_offset != 0) {
        modelRender_executeGeoCmds(arg0, (GeoCmd *)((u8 *)cmd + cmd->child_offset));
    }
}

void modelRender_drawZoneChild(s32 arg0, GeoCmd *data) {
    GeoCmdZone *cmd = (GeoCmdZone *)data;
    u8 zone;
    s32 inside = _cameraAreaList_searchForEntryInBounds(D_8012C948.unk28, cmd->unkD, cmd->unkA);

    if ((!inside && (cmd->unkB & 1)) || (inside && (cmd->unkB & 2))) {
        if (D_8012C848 != 0 && (zone = cmd->unkC)) {
            _glzone_setFlag(D_8012C848, zone);
        }
        modelRender_executeGeoCmds(arg0, (GeoCmd *)((u8 *)cmd + cmd->child_offset));
    }
}

void func_800DE0D8(s32 arg0, GeoCmd *data) {
    GeoCmdBoneList *cmd = (GeoCmdBoneList *)data;
    s32 sp48;
    s32 i;

    sp48 = cmd->unkA;
    if (D_8012CEC4 != NULL) {
        for (i = 0; i < cmd->count; i++) {
            func_80019AA0(&D_8012CE58, animMtxList_getBoneMtx(D_8012C948.animMtxList, cmd->entries[i].bone_index));
            D_8012CEC4(mlMtx_get_stack_pointer(), &sp48, cmd->entries[i].unk2);
            mlMtxPop();
        }
    }
}

typedef struct {
    u8 pad0[0x8];
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
} Struct_1EB5E70_arg1;

void func_800DE1C4(s32 arg0, Struct_1EB5E70_arg1 *arg1) {
    s32 pad_top;
    s32 sp38;
    MtxF *sp34;
    MtxF *sp30;
    s32 sp2C;
    s16 temp_a2;
    s16 temp_a2_2;
    s16 temp_a2_3;
    s16 temp_a2_4;

    sp38 = (s32) arg1->unk8;
    sp34 = mlMtx_get_stack_pointer();
    sp30 = mlMtx_getPrevious();
    if (arg1->unkE != 0) {
        sp2C = sp38;
        if (arg1->unkE & 1) {
            temp_a2 = arg1->unkA;
            if (temp_a2 != 0) {
                modelRender_deformVertices(sp34, &sp2C, temp_a2);
            }
            temp_a2_2 = arg1->unkC;
            if (temp_a2_2 != 0) {
                modelRender_deformVertices(sp30, &sp2C, temp_a2_2);
            }
        }
    }
    if (D_8012CEC4 != NULL) {
        temp_a2_3 = arg1->unkA;
        if (temp_a2_3 != 0) {
            D_8012CEC4(sp34, &sp38, temp_a2_3);
        }
        temp_a2_4 = arg1->unkC;
        if (temp_a2_4 != 0) {
            D_8012CEC4(sp30, &sp38, temp_a2_4);
        }
    }
}

void modelRender_executeGeoCmds(s32 arg0, GeoCmd *cmd) {
    while (TRUE) {
        modelRender_geoCmdTable[cmd->cmd](arg0, cmd);
        if (cmd->next_offset == 0) {
            return;
        }
        cmd = (GeoCmd *)((u8 *)cmd + cmd->next_offset);
    }
}

void modelRender_resetSettings(void) {
    D_8012C824 = 0;
    D_8012C82C = 30000.0f;
    D_8012C828 = 1;
    D_8012C830 = 1.0f;
    D_8012C834 = 0;
    D_8012C838 = 0;
    modelRender_colorMode = 0;
    D_8012C844 = NULL;
    D_8012C848 = 0;
    D_8012C948.gfxList = 0;
    D_8012C948.animMtxList = 0;
    D_8012C948.textureList = 0;
    D_8012C948.unk24 = 0;
    D_8012C948.vertexStore = 0;
    D_8012C948.unk28 = 0;
    D_8012C948.unk30 = 0;
    D_8012C948.unk34 = 0;
    D_8012C948.unk2C = 0;
    D_8012C948.unk38 = 0;
    modelRender_callbacks.pre_draw = NULL;
    modelRender_callbacks.post_draw = NULL;
    D_8012C9B8.type = 0;
    modelRender_secondaryModel.model_id = 0;
    D_8012CA28 = 0;
    D_8012CA38[1] = 0;
    D_8012CA38[0] = D_8012CA38[1];
    modelRender_geoCmdTable = D_80123198[0];
    modelRender_setAppendageVisibility(1, 1);
    modelRender_setAppendageVisibility(2, 0);
    modelRender_dynColors.prim[3] = 0;
    modelRender_dynColors.prim[2] = 0;
    modelRender_dynColors.prim[1] = 0;
    modelRender_dynColors.prim[0] = 0;
    modelRender_dynColors.env[0] = modelRender_dynColors.env[1] = modelRender_dynColors.env[2] = modelRender_dynColors.env[3] = 0xFF;
}

// modelRender_draw?
void* modelRender_drawModel(f32 position[3], f32 arg1[3], f32 scale, f32 arg3[3], s32 arg4) {
    return modelRender_drawModelToBuffer(graphics_getGraphicsBuffer(), position, arg1, scale, arg3, arg4);
}

// the real modelRender_draw?
void *modelRender_drawModelToBuffer(GraphicsBuffers *arg0, f32 position[3], f32 rotation[3], f32 scale, f32 *arg4, ModelBin *model) {
    f32 cameraOffset[3];
    f32 modelPosition[3];
    f32 distance;
    f32 cullRadius;
    f32 radius;
    s32 pad;
    Gfx *gfx;
    s32 alpha;

    D_8012C940 = FALSE;
    coords_setView(D_8012CE98, D_8012CEA8);
    if (position != NULL) {
        ml_vec3f_copy(modelPosition, position);
    } else {
        ml_vec3f_clear(modelPosition);
    }
    ml_getdiff_vec3f(cameraOffset, modelPosition, D_8012CE98);
    if (mlAbsF(cameraOffset[0]) > 30000.0f || mlAbsF(cameraOffset[1]) > 30000.0f || mlAbsF(cameraOffset[2]) > 30000.0f) {
        modelRender_resetSettings();
        return NULL;
    }
    if (model != NULL) {
        VertexStore *vertexStore = D_8012C948.vertexStore != NULL ? D_8012C948.vertexStore : (VertexStore *)((u8 *)model + model->unk10);

        radius = vertexStore->unk14;
        cullRadius = vertexStore->unk12;
    } else {
        radius = modelRender_secondaryModel.distance_from_origin;
        cullRadius = modelRender_secondaryModel.distance_from_center;
    }
    distance = ml_vec3f_magnitude(cameraOffset);
    if (distance >= 4000.0f && D_8012C82C == 30000.0f) {
        f32 maxDistance = cullRadius * scale * D_8012C830 * 50.0f;

        if (maxDistance < D_8012C82C) {
            D_8012C82C = maxDistance;
        }
    }
    D_8012C82C *= coords_getScale();
    if (distance >= D_8012C82C) {
        modelRender_resetSettings();
        return NULL;
    }
    D_8012C940 = D_8012C828 ? coords_isSphereVisible(modelPosition, radius * scale) : TRUE;
    if (!D_8012C940) {
        modelRender_resetSettings();
        return NULL;
    }
    if (modelRender_callbacks.pre_draw != NULL) {
        modelRender_callbacks.pre_draw(modelRender_callbacks.pre_draw_arg);
    }
    if (model == NULL) {
        model = asset_load(modelRender_secondaryModel.model_id);
        if (model == NULL) {
            modelRender_resetSettings();
            return NULL;
        }
    }
    if (D_8012C948.gfxList == NULL) {
        D_8012C948.gfxList = (ModelGfxList *)((u8 *)model + model->unkC);
    }
    if (D_8012C948.textureList == NULL) {
        D_8012C948.textureList = (ModelTextureList *)((u8 *)model + model->unk8);
    }
    if (D_8012C948.vertexStore == NULL) {
        D_8012C948.vertexStore = (VertexStore *)((u8 *)model + model->unk10);
    }
    D_8012C948.unk28 = model->unk20 == 0 ? NULL : (u8 *)model + model->unk20;
    if (D_8012C948.unk30 == NULL) {
        D_8012C948.unk30 = model->unk38 == 0 ? NULL : (u8 *)model + model->unk38;
    }
    if (D_8012C834) {
        // fade out over the last 700 units
        f32 fadeStart = D_8012C82C - 700.0f;

        if (fadeStart < distance) {
            modelRender_dynColors.env[3] = modelRender_dynColors.env[3] * (s32)((1.0f - (distance - fadeStart) / 700.0f) * 256.0f) / 256;
        }
    }
    gfx = arg0->gfx;
    gSPSegment(gfx++, 1, osVirtualToPhysical(&D_8012C948.vertexStore[1]));
    gSPSegment(gfx++, 2, osVirtualToPhysical(&D_8012C948.textureList->entries[D_8012C948.textureList->count]));
    if (D_8012C948.unk24) {
        s32 i;
        s32 textureOffset;

        for (i = 0; i < 7; i++) {
            if (modelRender_getTextureOffset(D_8012C948.unk24, i, &textureOffset)) {
                gSPSegment(gfx++, 15 - i, osVirtualToPhysical((u8 *)&D_8012C948.textureList->entries[D_8012C948.textureList->count] + textureOffset));
            }
        }
    }
    alpha = modelRender_dynColors.prim[3];
    if (alpha != 0 && modelRender_colorMode != 3) {
        modelRender_dynColors.prim[3] = 0;
        modelRender_dynColors.env[3] = modelRender_dynColors.env[3] + alpha * (0xFF - modelRender_dynColors.env[3]) / 0xFF;
    }
    gDPPipeSync(gfx++);
    gDPPipelineMode(gfx++, G_PM_1PRIMITIVE);
    gDPSetCycleType(gfx++, G_CYC_2CYCLE);
    gDPSetBlendColor(gfx++, 0, 0, 0, 0x80);
    gDPSetPrimColor(gfx++, 0, 0, modelRender_dynColors.prim[0], modelRender_dynColors.prim[1], modelRender_dynColors.prim[2], modelRender_dynColors.prim[3]);
    gDPSetEnvColor(gfx++, modelRender_dynColors.env[0], modelRender_dynColors.env[1], modelRender_dynColors.env[2], modelRender_dynColors.env[3]);
    if (D_8012CA28) {
        gSPSetGeometryMode(gfx++, G_ZBUFFER);
    } else {
        gSPClearGeometryMode(gfx++, G_ZBUFFER);
    }
    if (modelRender_dynColors.env[3] == 0xFF) {
        gSPSegment(gfx++, 3, osVirtualToPhysical(D_80122DC8[D_8012CA28 * 2]));
    } else {
        gSPSegment(gfx++, 3, osVirtualToPhysical(D_80122DC8[D_8012CA28 * 2 + 1]));
    }
    if (model->unkA & 2) {
        D_8012C820 = D_80122DF0;
    } else if (model->unkA & 0x80) {
        D_8012C820 = D_80122EB0;
    } else if (model->unkA & 0x100) {
        D_8012C820 = D_80122F70;
    } else {
        D_8012C820 = NULL;
    }
    if (D_8012C820 != NULL) {
        gSPDisplayList(gfx++, OS_K0_TO_PHYSICAL(D_8012C820));
    }
    if (model->unkA & 4) {
        if (cameraOffset[2] == 0.0f) {
            cameraOffset[2] = -0.1f;
        }
        better_name(arg0->mtx, D_8012CA40.current, D_8012CA40.eye[0], D_8012CA40.eye[1], D_8012CA40.eye[2], cameraOffset[0], cameraOffset[1], cameraOffset[2], 0.0f, 1.0f, 0.0f);
        gSPLookAtX(gfx++, &D_8012CA40.current->l[0]);
        gSPLookAtY(gfx++, &D_8012CA40.current->l[1]);
        osWritebackDCache(D_8012CA40.current, sizeof(LookAt));
        D_8012CA40.current++;
        if (D_8012CA40.current == D_8012CA40.end) {
            D_8012CA40.current = D_8012CA40.buffer;
        }
    }
    if (model->unkA & 0x20) {
        mapFog_setColor(&gfx);
    }
    if (D_8012C948.animMtxList != NULL && model->unk18 == 0) {
        D_8012C948.animMtxList = NULL;
    } else if (D_8012C948.animMtxList == NULL && model->unk18 != 0) {
        if (D_8012C824 == 0) {
            animMtxList_setBoneless(&modelRender_animMtxList, modelbin_getSkeleton(model));
        } else {
            animMtxList_build(&modelRender_animMtxList, modelbin_getSkeleton(model), D_8012C824);
        }
        D_8012C948.animMtxList = (void *)modelRender_animMtxList;
    }
    if (D_8012C948.unk28 != NULL) {
        _dbzone_updateBounds(D_8012C948.unk28, D_8012CE98, scale, modelPosition);
        if (D_8012C848) {
            _glzone_clearFlags(D_8012C848);
        }
    }
    if (model->unk28 != 0 && D_8012C948.animMtxList != NULL) {
        D_8012C948.unk34 = (u8 *)model + model->unk28;
        if (D_8012C948.unk30 != NULL && D_8012C838 == 1 && D_8012CA08.unk9 != 2 && D_8012CA08.unk9 != 3) {
            _dbanim_applyBoneVertices(D_8012C948.unk34, D_8012C948.vertexStore, D_8012C948.animMtxList, D_8012C948.unk30);
        } else {
            _dbanim_updateVertices(D_8012C948.unk34, D_8012C948.vertexStore, D_8012C948.animMtxList);
        }
    }
    func_80019CD4();
    mlMtx_applyTransform(modelPosition, rotation, scale, arg4);
    switch (D_8012C9B8.type) {
        case 1:
            mlMtxRotatePYR(D_8012C9B8.vector[0], D_8012C9B8.vector[1], D_8012C9B8.vector[2]);
            break;
        case 2:
            mlMtxScale_xyz(D_8012C9B8.vector[0], D_8012C9B8.vector[1], D_8012C9B8.vector[2]);
            break;
        case 3:
            mlMtx_multiply(&D_8012C9C8);
            break;
    }
    mlMtxGet(&D_8012CE58);
    mlMtxApply(arg0->mtx);
    if (model->unkA & 0x40) {
        gSPMatrix(gfx++, OS_K0_TO_PHYSICAL(arg0->mtx), G_MTX_NOPUSH | G_MTX_MUL | G_MTX_PROJECTION);
        arg0->mtx++;
        if (D_8012C948.unk38 == NULL) {
            Mtx *mtx = arg0->mtx;

            animMtxList_toFixed(D_8012C948.animMtxList, &arg0->mtx);
            D_8012C948.unk38 = mtx + 1;
        }
        gSPSegment(gfx++, 5, osVirtualToPhysical(D_8012C948.unk38));
        if (D_8012C820 != NULL) {
            gSPSegment(gfx++, 6, osVirtualToPhysical(D_8012C820));
        }
    } else {
        gSPMatrix(gfx++, arg0->mtx, G_MTX_PUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        arg0->mtx++;
    }
    D_8012C948.offset = modelPosition;
    D_8012C948.rotation = rotation;
    D_8012C948.scale = scale;
    D_8012C948.unkC = arg4;
    D_8012C948.unk10 = D_8012C9B8.type == 1 ? D_8012C9B8.vector : NULL;
    if (rotation != NULL) {
        ml_vec3f_copy(D_8012CEB8, rotation);
    } else {
        ml_vec3f_clear(D_8012CEB8);
    }
    arg0->gfx = gfx;
    if (model->unkA & 0x10) {
        modelRender_setBillboardBasis(&D_8012C948, 0, 0, D_8012CE98);
    }
    if (D_8012C838 == 1) {
        if (D_80123030[D_8012CA08.unk9].unk0 != NULL) {
            D_80123030[D_8012CA08.unk9].unk0(&D_8012C948, D_8012CA08.unk0, D_8012CA08.unk4, D_8012CE98);
        }
        D_8012CEC4 = D_80123030[D_8012CA08.unk9].unk4;
    }
    modelRender_executeGeoCmds((s32) arg0, (GeoCmd *)((u8 *)model + model->unk4));
    if (model->unkA & 0x40) {
        coords_applyProjection(arg0);
    } else {
        gSPPopMatrix(arg0->gfx++, G_MTX_MODELVIEW);
    }
    if (model->unkA & 0x182) {
        gSPDisplayList(arg0->gfx++, OS_K0_TO_PHYSICAL(D_80122DB0));
    }
    if (D_8012C838 == 1) {
        if (D_80123030[D_8012CA08.unk9].unk8 != NULL) {
            D_80123030[D_8012CA08.unk9].unk8();
        }
        D_8012CEC4 = NULL;
    }
    if (model->unkA & 0x10) {
        modelRender_clearDeformState();
    }
    if (modelRender_callbacks.post_draw != NULL) {
        modelRender_callbacks.post_draw(modelRender_callbacks.post_draw_arg);
    }
    if ((model->unkA & 4) && D_8012CA40.current != NULL && D_8012CA40.end != NULL && model != NULL) {
    }
    modelRender_resetSettings();
    return model;
}

s32 modelRender_getCurrentAnimation()
{
    return D_8012C824;
}

s32 *modelRender_getAnimMtxList(void) {
    return &modelRender_animMtxList;
}

// Reads a model part's show/hide setting.
s32 modelRender_getAppendageVisibility(s32 appendage_id) {
    return modelRender_appendageVisibility[appendage_id];
}

s32 modelRender_wasLastDrawVisible()
{
    return D_8012C940;
}

// Frees model-render memory.
void modelRender_free(void) {
    animMtxList_free(modelRender_animMtxList);
    modelRender_animMtxList = 0;
    modelLight_free();
}

s32 animMtxList_new();
s32 modelLight_init();
void modelRender_init(void) {
    modelRender_resetSettings();
    D_8012CA40.current = D_8012CA40.buffer;
    D_8012CA40.end = D_8012CA40.current + 32;
    ml_vec3f_clear(D_8012CA40.eye);
    modelRender_animMtxList = animMtxList_new();
    modelLight_init();
}

void modelRender_clearAppendageVisibility(void)
{
    s32 var_v1;
    for (var_v1 = 0; var_v1 < 0x3C; var_v1++)
    {
        modelRender_appendageVisibility[var_v1] = 0;
    }
}

void modelRender_setEnvAlpha(s32 a0) {
    modelRender_dynColors.env[3] = a0;
}

void func_800DF41C(s32 arg0) {
    D_8012C824 = arg0;
}

f32 modelRender_swapMaxDrawDistance(f32 arg0) {
    f32 out = D_8012C82C;

    D_8012C82C = arg0;
    return out;
}

void modelRender_setVisibilityCheck(s32 arg0) {
    if (arg0 != 0) {
        D_8012C828 = 1;
        return;
    }
    D_8012C828 = 0;
}

void modelRender_setDrawDistanceScale(f32 arg0) {
    D_8012C830 = arg0;
}

void func_800DF470(s32 arg0) {
    D_8012C834 = arg0;
}

// Sets a function to run just before the next model is drawn.
void modelRender_setPreDrawCallback(s32 (*func)(Actor *), Actor *arg) {
    modelRender_callbacks.pre_draw = (void (*)(void *))func;
    modelRender_callbacks.pre_draw_arg = arg;
}

// Sets a function to run just after the next model is drawn.
void modelRender_setPostDrawCallback(void (*func)(void *), void *arg) {
    modelRender_callbacks.post_draw = func;
    modelRender_callbacks.post_draw_arg = arg;
}


void modelRender_setGfxList(s32 arg0) {
    D_8012C948.gfxList = (ModelGfxList *)arg0;
}

// Picks which table of geometry-command handlers to use.
void modelRender_setGeoCmdTable(s32 arg0) {
    modelRender_geoCmdTable = D_80123198[arg0];
}

void modelRender_setExtraRotation(f32 arg0[3])
{
    D_8012C9B8.type = 1;
    ml_vec3f_copy(D_8012C9B8.vector, arg0);
}

void modelRender_setAxisScale(f32 x, f32 y, f32 z) {
    D_8012C9B8.type = 2;
    ml_vec3f_assign_value(D_8012C9B8.vector, x, y, z);
}

void modelRender_setProjectionMatrix(s32 arg0) {
    D_8012C9B8.type = 3;
    ml_copyMatrix(&D_8012C9C8, arg0);
}

void modelRender_setForcedLodLevel(s32 arg0) {
    D_8012CA38[0] = arg0;
}

// Sets both draw colours (primitive + environment) for the next model.
void modelRender_setPrimAndEnvColors(s32 env[4], s32 prim[4]) {
    modelRender_colorMode = 1;
    modelRender_dynColors.env[0] = env[0];
    modelRender_dynColors.env[1] = env[1];
    modelRender_dynColors.env[2] = env[2];
    modelRender_dynColors.env[3] = env[3];
    modelRender_dynColors.prim[0] = prim[0];
    modelRender_dynColors.prim[1] = prim[1];
    modelRender_dynColors.prim[2] = prim[2];
    modelRender_dynColors.prim[3] = prim[3];
}

// Sets the environment RGB colour (each capped at 255) and the alpha for the next model.
void modelRender_setEnvColorAndAlpha(s32 r, s32 g, s32 b, s32 a) {
    modelRender_colorMode = 2;
    modelRender_dynColors.env[0] = MIN(0xFF, r);
    modelRender_dynColors.env[1] = MIN(0xFF, g);
    modelRender_dynColors.env[2] = MIN(0xFF, b);
    modelRender_setEnvAlpha(a);
}

// Sets or clears an extra per-draw setting pair (both 0 = off).
void modelRender_setLighting(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (arg1 == 0 && arg2 == 0) {
        D_8012C838 = 0;
        return;
    }
    D_8012C838 = 1;
    D_8012CA08.unk0 = arg1;
    D_8012CA08.unk4 = arg2;
    D_8012CA08.unk9 = arg0;
    modelRender_setEnvAlpha(arg3);
}

// Sets the transparency used for the next model (0-255, capped).
void modelRender_setAlpha(s32 alpha, s32 arg1) {
    modelRender_colorMode = 3;
    modelRender_dynColors.prim[0] = modelRender_dynColors.prim[1] = modelRender_dynColors.prim[2] = modelRender_dynColors.prim[3] = MIN(0xFF, alpha);
    modelRender_setEnvAlpha(arg1);
}

void modelRender_setFixedBoneMatrices(s32 arg0) {
    D_8012C948.unk38 = (Mtx *)arg0;
}

void modelRender_setVertexColors(s32 arg0) {
    D_8012C948.unk2C = arg0;
}

void modelRender_setAnimMtxList(s32 arg0) {
    D_8012C948.animMtxList = (void *)arg0;
}


void modelRender_setRefPoints(void *arg0) {
    D_8012C844 = arg0;
}

// Shows/hides a model part (e.g. Kazooie, a backpack) for the next draw.
void modelRender_setAppendageVisibility(s32 appendage_id, s32 visibility) {
    modelRender_appendageVisibility[appendage_id] = visibility;
}

void modelRender_setAllAppendageVisibility(s32 *arg0) {
    s32 i;

    for (i = 1; i < 60; i++) {
        modelRender_appendageVisibility[i] = arg0[i];
    }
}

void modelRender_setAppendageBitmask(s32 appendage_id, s32 arg1) {
    modelRender_appendageVisibility[appendage_id] = -arg1;
}

void modelRender_setTextureList(s32 arg0) {
    D_8012C948.textureList = (ModelTextureList *)arg0;
}

void modelRender_setModelVariant(s8 arg0) {
    D_8012C948.unk24 = arg0;
}

// Sets a second model to draw alongside the next one.
void modelRender_setSecondaryModel(s32 model_id, f32 distance_from_center, f32 distance_from_origin) {
    modelRender_secondaryModel.model_id = model_id;
    modelRender_secondaryModel.distance_from_center = distance_from_center;
    modelRender_secondaryModel.distance_from_origin = distance_from_origin;
}

void modelRender_setVertexList(s32 arg0) {
    D_8012C948.vertexStore = (VertexStore *)arg0;
}

void func_800DF824(s32 arg0) {
    D_8012C948.unk30 = (void *)arg0;
}

void func_800DF830(s32 arg0) {
    D_8012CA28 = arg0;
}

void modelRender_setZoneFlags(s32 arg0) {
    D_8012C848 = arg0;
}

void func_800DF848(Gfx *arg0, Gfx *arg1) {
    D_8012CA28 = 4;
    D_80122DC8[D_8012CA28 * 2] = arg0;
    D_80122DC8[D_8012CA28 * 2 + 1] = arg1;
}

// Moves model-render memory to reduce fragmentation.
void modelRender_defrag(void) {
    if (modelRender_animMtxList != 0) {
        modelRender_animMtxList = animMtxList_defrag(modelRender_animMtxList);
    }
    modelLight_defrag();
}

s32 modelRender_state_getVertexList(s32 *arg0) {
    return arg0[7];
}

s32 modelRender_state_getColorList(s32 *arg0) {
    return arg0[11];
}

f32 modelRender_state_getScale(f32* arg0) {
    return *arg0;
}

s32 modelRender_state_getNormalList(s32 *arg0) {
    return arg0[12];
}

typedef struct {
    u8 pad0[0x20];
    s32 unk20;
    u8 pad24[0x10];
    s32 unk34;
} Struct_800DF8D4;

int func_800DF8D4(Struct_800DF8D4 *arg0) {
    return (arg0->unk20 != 0) && (arg0->unk34 == 0);
}

s32 modelRender_state_getOffset(s32* arg0) {
    return arg0[1];
}

void modelRender_state_applyInverseTransform(s32 *arg0) {
    mlMtx_push_translation(0.0f, 0.0f, 0.0f);
    mlMtx_applyInverseTransform(arg0[1], arg0[2], arg0[0], arg0[3]);
}

void coords_initOrthoProjection(GraphicsBuffers *, s32);

s32 modelRender_drawOnScreen(GraphicsBuffers *arg0, f32 *arg1, f32 arg2, f32 arg3, f32 *arg4, s32 arg5, s32 arg6) {
    f32 sp44[3];
    f32 sp38[3];
    f32 sp2C[3];

    coords_initOrthoProjection(arg0, arg5);
    if (arg1 != NULL) {
        ml_vec3f_assign_value(sp44, arg1[0] * 4.0f - 608.0f, 456.0f - arg1[1] * 4.0f, -10.0f);
    } else {
        ml_vec3f_assign_value(sp44, 0.0f, 0.0f, -10.0f);
    }
    if (arg5 && widescreen_enabled) {
        sp44[0] *= map_getViewportAspectRatio(map_getActiveViewport()) / 1.3333334f;
    }
    ml_vec3f_assign_value(sp38, 0.0f, 0.0f, arg2);
    if (arg4 != NULL) {
        ml_vec3f_assign_value(sp2C, arg4[0], arg4[1], 0.0f);
    } else {
        ml_vec3f_clear(sp2C);
    }
    func_800DF830(0);
    modelRender_setVisibilityCheck(0);
    arg6 = (s32) modelRender_drawModelToBuffer(arg0, sp44, sp38, 4.0f * arg3, sp2C, arg6);
    coords_applyProjection(arg0);
    return arg6;
}
