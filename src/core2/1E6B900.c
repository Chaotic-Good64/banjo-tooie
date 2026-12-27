#define MERGE_OWN_func_80094C0C
#include "core2/1E6B900.h"

void player_setModelVertexAsset(PlayerState *, s32);
s32 _bsfirstp_updateViewModelTransform(PlayerState *, s8 *, s8 *);
s32 _bsfirstp_updateAnimation(PlayerState *, s32);
void player_updateModelAsset(PlayerState *, f32 *);
s32 player_buildModelMatrices(PlayerState *, GraphicsBuffers *, s32);
void player_drawModelVariant(PlayerState *, GraphicsBuffers *, s32);
void player_setViewModel(PlayerState *, s32);
void animMtxList_freeById(s16);
void actor_setShadowFlag(s32, s32);
s32 vtxList_getColorList(s16);
void *modelbin_getVertexAnimationList(ModelBin *);
void modelRender_setForcedLodLevel(s32);
void modelRender_setFixedBoneMatrices(s32);
void modelRender_setVertexColors(s32);
void modelRender_setVertexList(s32);
s32 mapModel_getSectionCollisionData(s32);
u8 _dbzone_findAllContaining(s32, f32 *, u8 *);
s32 _glzone_hasActiveFlag(s32, u8 *, s32);
void player_setModelDrawn(PlayerState *);
void func_80092234(PlayerState *);
void player_drawActiveModelVariants(PlayerState *, GraphicsBuffers *);
void player_setVertexModelAsset(PlayerState *, s32);

// The part of BaUnknown50 from unk78 on.
typedef struct {
    f32 unk0;
    u8 unk4;
    u8 pad5[3];
    u8 unk8;
    u8 unk9;
    u8 padA[2];
    s32 unkC;
} Struct_1E6B900_78;

// The part of BaUnknown50 from unk90 on: the second model.
typedef struct {
    s16 unk0;
    s32 unk4;
    f32 scale;
    s16 modelId;
    s16 unkE;
    u8 unk10;
    u8 unk11;
    u8 unk12;
    u8 unk13;
} Struct_1E6B900_90;

typedef struct {
    s16 mapId;
    s16 unk2;
} Struct_1E6B900_Map;
extern Struct_1E6B900_Map D_80117DF0[];
ModelBin *player_loadViewModel(PlayerState *);
void anim_buildModelMatrices(s16, void *, Animation *);
s32 animMtxList_toFixed(s32, Mtx **);
typedef struct {
    s32 amount;
    s32 other[3];
} Func942D0Entry;
extern Func942D0Entry D_80117DD4[];
void heap_getFreeBlock(s32 *, s32);


extern u8* D_80117E30[];

extern u8 D_80117E3C[][2];

extern f32 D_80124D40;

s32 func_80092010(void)
{
	return sizeof(BaUnknown50);
}

void player_updateModelTransform(PlayerState* arg0)
{
    f32 sp34[3];
    f32 sp28[3];
    f32 var_f0;

    if (arg0->unk50->unkC4 != 0)
    {
        var_f0 = arg0->unk50->unkC8;
    }
    else
    {
        var_f0 = arg0->unk50->unk28;
    }
    ml_vec3f_assign_value(sp34, arg0->unk50->unk20, var_f0, arg0->unk50->unk24);
    ml_vec3f_sum(sp28, arg0->unk50->unk2C, arg0->unk50->unk44);
    func_80019CD4();
    mlMtx_applyTransform(arg0->unk50->unk44, &sp34, arg0->unk50->unk1C, sp28);
    if (arg0->unk50->unkC4 != 0)
    {
        mlMtxRotPitch(arg0->unk50->unk28);
    }
    mlMtxGet(&arg0->unk50->unkCC);
}

void player_updateBoundingSphereCenter(PlayerState* arg0)
{
    player_transformPoint(arg0, arg0->unk50->unk64, arg0->unk50->unk50);
}

void player_updateModelYaw(PlayerState* arg0)
{
    switch (arg0->unk50->unk15)
    {
    case 2:
        arg0->unk50->unk28 = ml_normalizeAngle_f(yaw_get(arg0) + 180.0f);
        return;
    default:
        arg0->unk50->unk28 = yaw_get(arg0);
    case 3:
        return;
    }
}

void player_getModelTransform(PlayerState* arg0, f32* arg1, f32* arg2)
{
    BaUnknown50* temp_v0;
    player_updateModelYaw(arg0);
    arg0->unk50->unk24 = baroll_get(arg0);
    arg0->unk50->unk20 = bapitch_get(arg0);
    temp_v0 = arg0->unk50;
    ml_vec3f_assign_value(arg2, temp_v0->unk20, temp_v0->unk28, temp_v0->unk24);
    player_getCoords(arg0, arg1);
}

void player_getReferencePointPosition(PlayerState* arg0, s32 arg1, f32* arg2)
{
    refPoint_getPosition(arg0->unk50->unk4, arg1,arg2);
    if (ml_vec3f_is_zero(arg2) != 0)
    {
        player_getCoords(arg0, arg2);
    }
}

void player_setModelDrawn(PlayerState* arg0)
{
    arg0->unk50->unk1A = 1;
}

void func_80092234(PlayerState* arg0)
{
    arg0->unk50->unk1A = 1;
    arg0->unk50->unk16 = 1;
}

u8 player_isModelDrawn(PlayerState* arg0)
{
    return arg0->unk50->unk1A;
}

s32 player_getModelAlpha(PlayerState* arg0)
{
    s32 sp34;
    u8 sp33;
    s32 sp2C;
    f32 var_f20;
    BaUnknown50* temp_v0;

    temp_v0 = arg0->unk50;
    var_f20 = temp_v0->unk88 != 0 ? temp_v0->unk8C : temp_v0->unk14;
    if (func_8009AD78(arg0, 0xC) != 0)
    {
        sp33 = 0;
        if (player_isModelMode(arg0, 2) != 0)
        {
            sp2C = map_getActiveViewport();
            if (camera_getViewport(arg0) == sp2C)
            {
                sp33 = 1;
            }
        }
        var_f20 *= _bainvisible_getAlpha(arg0, sp33);
    }
    return (u32)var_f20 & 0xFF;
}

u8 func_8009239C(PlayerState* arg0)
{
    return arg0->unk50->unk19;
}

void player_setModelRenderParameters(PlayerState* arg0, s32 arg1)
{
    u8 sp1F;
    BaUnknown50* temp_v0_2;
    s32 temp_v0;

    temp_v0 = player_getModelAlpha(arg0);
    sp1F = temp_v0;
    player_applyLighting(arg0, temp_v0);
    modelRender_setDrawDistanceScale(2.0f);
    if (arg1 != 0)
    {
        temp_v0_2 = arg0->unk50;
        if (temp_v0_2->unk16 == 0)
        {
            modelRender_setRefPoints(temp_v0_2->unk4);
        }
    }
    func_800DF830(1);
    temp_v0_2 = arg0->unk50;
    if (temp_v0_2->unk88 != 0)
    {
        modelRender_setEnvColorAndAlpha(temp_v0_2->unk89, temp_v0_2->unk8A, temp_v0_2->unk8B, sp1F);
    }
}

void player_drawModel(PlayerState *arg0, GraphicsBuffers *arg1) {
    f32 rotation[3];
    f32 position[3];
    f32 sp54[3];
    f32 scale;
    f32 sp44[3];
    Struct_1E6B900_78 *temp;
    ModelBin *model;

    if (arg0->unk50->unkA2) {
        player_drawActiveModelVariants(arg0, arg1);
        return;
    }
    if (map_getActiveViewport() == camera_getViewport(arg0) && !arg0->unk50->unk18) {
        return;
    }
    if (!arg0->unk50->unk17) {
        return;
    }
    temp = (Struct_1E6B900_78 *) &arg0->unk50->unk78;
    if (arg0->unk50->unk84) {
        if (temp->unk4) {
            temp->unk4 = FALSE;
            actor_setCharacterShadowScale(temp->unkC, temp->unk0);
        } else if (temp->unk9) {
            temp->unk9 = FALSE;
            actor_setShadowFlag(temp->unkC, temp->unk8);
        }
    }
    scale = arg0->unk50->unk1C;
    player_getModelTransform(arg0, position, rotation);
    player_updateModelAsset(arg0, position);
    ml_vec3f_copy(sp54, arg0->unk50->unk2C);
    ml_vec3f_add(position, arg0->unk50->unk44);
    ml_vec3f_add(sp54, arg0->unk50->unk44);
    if (coords_isSphereVisible((s32) position, arg0->unk50->unk74 * arg0->unk50->unk1C) && arg0->unk50->unkC) {
        model = player_loadModel(arg0, 1);
        if (!arg0->unk50->unk10) {
            baanim_updateAnimation(arg0);
            anim_buildModelMatrices(*(s16 *) &arg0->unk50->unk0, modelbin_getSkeleton(model), anctrl_getAnimation(baanim_getAnimCtrlPtr(arg0)));
            arg0->unk50->unk13 ^= 1;
        }
        arg0->unk50->unk10 = 1;
        player_applyPartVisibility(arg0);
        if (arg0->unk50->unkC4) {
            ml_vec3f_assign_value(sp44, 0.0f, rotation[1], 0.0f);
            rotation[1] = arg0->unk50->unkC8;
            modelRender_setExtraRotation(sp44);
        }
        if (arg0->unk50->unk12) {
            modelRender_setVertexList(vtxList_getVertexBuffer(arg0->unk50->unk12, 0));
        }
        modelRender_setAnimMtxList(animMtxList_getFromId(*(s16 *) &arg0->unk50->unk0));
        modelRender_setPreDrawCallback(func_80092234, arg0);
        player_setModelRenderParameters(arg0, 1);
        modelRender_setVertexColors(vtxList_getColorList(arg0->unk50->unk12));
        modelRender_setVisibilityCheck(0);
        modelRender_drawModel(position, rotation, scale, sp54, (s32) model);
        if (arg0->unk50->unk11) {
            player_setModelRenderParameters(arg0, 0);
            _babackpack_draw(arg0, position, rotation, scale, sp54);
        }
    }
}

void player_setBackpackDrawEnabled(PlayerState* arg0, s32 arg1)
{
    arg0->unk50->unk11 = arg1;
}

s32 player_isBackpackDrawEnabled(PlayerState* arg0)
{
    return arg0->unk50->unk11;
}

void player_setModelTintEnabled(PlayerState* arg0, s32 arg1)
{
    arg0->unk50->unk88 = arg1;
}

void player_setModelTint(PlayerState* arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4)
{
    arg0->unk50->unk89 = arg1;
    arg0->unk50->unk8A = arg2;
    arg0->unk50->unk8B = arg3;
    arg0->unk50->unk8C = arg4;
}

void player_updateTransformationModel(PlayerState* arg0)
{
    s16 sp1E;
    s16 sp1C;

    _bapreload_getTransformationModel(arg0, player_getTransformation(arg0), &sp1E, &sp1C);
    player_setModelAsset(arg0, sp1E);
    player_setModelVariant(arg0, sp1C);
}

void player_spawnCharacterActor(s32 arg0, f32 arg1, f32 arg2, f32 arg3, s32 arg4)
{
    PlayerState* temp_s0;
    f32 sp28[3];
    f32 temp;

    if (character_existsAtIndex(arg4) != 0)
    {
        temp_s0 = character_getPlayerState(arg4);
        ml_vec3f_assign_value(sp28, arg1, arg2, arg3);
        temp_s0->unk50->unk84 = actor_spawnWithYaw_f32(arg0, sp28, 0)->marker;
        actor_setCharacter(temp_s0->unk50->unk84, temp_s0->unk184);
        actor_setCharacterShadowScale(temp_s0->unk50->unk84, temp_s0->unk50->unk78);
    }
}

void func_80092864(PlayerState* arg0, f32 arg1)
{
    arg0->unk50->unk78 = arg1;
    arg0->unk50->unk7C = 1;
}

void player_setCharacterShadowEnabled(PlayerState* arg0, s32 arg1)
{
    arg0->unk50->unk80 = arg1;
    arg0->unk50->unk81 = 1;
}

void player_initModel(PlayerState* arg0)
{
    _babackpack_reset(arg0);
    arg0->unk50->unk11 = 0;
    arg0->unk50->unk14 = 0xFF;
    arg0->unk50->unk10 = 0;
    arg0->unk50->unk16 = 0;
    arg0->unk50->unk12 = 0;
    arg0->unk50->unk13 = 0;
    arg0->unk50->unkC = 0;
    arg0->unk50->unkA2 = 0;
    arg0->unk50->unk9C = 0;
    player_setViewModelDrawEnabled(arg0, 0);
    func_80093700(arg0, 1);
    arg0->unk50->unk0 = animMtxList_newId();
    animMtxList_setBoneOverrides(animMtxList_getFromId(arg0->unk50->unk0), boneList_newHandle(0xA));
    arg0->unk50->unk88 = 0;
    arg0->unk50->unk4 = refPoints_new();
    arg0->unk50->unk84 = 0;
    arg0->unk50->unk7C = 0;
    arg0->unk50->unk81 = 0;
    ml_vec3f_clear(arg0->unk50->unk2C);
    ml_vec3f_clear(&arg0->unk50->unk38);
    ml_vec3f_clear(arg0->unk50->unk44);
    arg0->unk50->unk28 = arg0->unk50->unk24 = arg0->unk50->unk20 = 0.0f;
    player_setModelDrawEnabled(arg0, 1);
    player_setOwnViewportModelEnabled(arg0, 1);
    player_setModelScale(arg0, 1.0f);
    arg0->unk50->unk15 = 0;
    player_setModelMode(arg0, 1);
    player_updateTransformationModel(arg0);
    func_80092864(arg0, 1.0f);
}


void player_freeModel(PlayerState *arg0) {
    s32 temp_a0;

    player_setModelAsset(arg0, 0);
    player_setViewModel(arg0, 0);
    animMtxList_freeById((s16) arg0->unk50->unk0);
    arg0->unk50->unk0 = 0;
    refPoints_free(arg0->unk50->unk4);
    arg0->unk50->unk4 = NULL;
    temp_a0 = arg0->unk50->unk84;
    if (temp_a0 != 0) {
        actor_deleteMarker(temp_a0);
    }
    arg0->unk50->unk84 = 0;
    _babackpack_hide(arg0);
}
/* Warning: struct ba_alarm_s is not defined (only forward-declared) */
/* Warning: struct ba_boost_s is not defined (only forward-declared) */
/* Warning: struct ba_buzz_s is not defined (only forward-declared) */
/* Warning: struct ba_van_s is not defined (only forward-declared) */
/* Warning: struct ba_wandglow_s is not defined (only forward-declared) */
/* Warning: struct ba_washer_s is not defined (only forward-declared) */
/* Warning: struct ba_wobble_s is not defined (only forward-declared) */

void player_clearCharacterActor(PlayerState* arg0)
{
    arg0->unk50->unk84 = 0;
}

void player_resetBoneOverrides(PlayerState* arg0)
{
    boneList_reset(player_getBoneOverrides(arg0));
}

Unkfunc_800E0960_1 *player_getBoneOverrides(PlayerState *arg0) {
    return animMtxList_getBoneOverrides(animMtxList_getFromId((s16) arg0->unk50->unk0));
}
/* Warning: struct ba_alarm_s is not defined (only forward-declared) */
/* Warning: struct ba_boost_s is not defined (only forward-declared) */
/* Warning: struct ba_buzz_s is not defined (only forward-declared) */
/* Warning: struct ba_van_s is not defined (only forward-declared) */
/* Warning: struct ba_wandglow_s is not defined (only forward-declared) */
/* Warning: struct ba_washer_s is not defined (only forward-declared) */
/* Warning: struct ba_wobble_s is not defined (only forward-declared) */

void* player_loadModel(PlayerState* arg0, s32 arg1)
{
    void* temp_v0;

    if (arg0->unk50->unkC == 0x607)
    {
        return player_loadVertexModelAsset(arg0,arg1);
    }
    temp_v0 = asset_load(arg0->unk50->unkC);
    if (arg1 == 0)
    {
        func_800D62E4(arg0->unk50->unkC);
    }
    return temp_v0;
}

s32 player_getCurrentModel(PlayerState* arg0)
{
    return arg0->unk50->unkC;
}

f32 player_getBoundingSphere(PlayerState* arg0, f32* arg1)
{
    ml_vec3f_copy(arg1, arg0->unk50->unk64);
    return arg0->unk50->unk70;
}

s32 player_isModelYawOverrideEnabled(PlayerState* arg0)
{
    return arg0->unk50->unkC4;
}

f32 player_getModelYawOverride(PlayerState* arg0)
{
    return arg0->unk50->unkC8;
}

f32 player_getModelScale(PlayerState* arg0)
{
    return arg0->unk50->unk1C;
}

f32 player_getModelYaw(PlayerState* arg0)
{
    return arg0->unk50->unk28;
}

f32 player_getModelPivotYaw(PlayerState* arg0)
{
    return arg0->unk50->unk2C[1];
}

void func_80092C00(PlayerState* arg0, f32* arg1)
{
    player_getReferencePointPosition(arg0, 0x1, arg1);
}

void func_80092C24(PlayerState* arg0, f32* arg1)
{
    player_getReferencePointPosition(arg0,0x2,arg1);
}

void func_80092C48(PlayerState* arg0,f32* arg1)
{
    player_getReferencePointPosition(arg0,0x7,arg1);
}

void func_80092C6C(PlayerState* arg0, f32* arg1)
{
    player_getReferencePointPosition(arg0,0x6,arg1);
}

void player_getRefPointPosition(PlayerState* arg0, f32* arg1, s32 arg2)
{
    refPoints_getPosition(arg0->unk50->unk4, arg2, arg1);
    if (ml_vec3f_is_zero(arg1) != 0)
    {
        player_getCoords(arg0, arg1);
    }
}

s32 player_getValidReferencePointPosition(PlayerState* arg0, f32* arg1, s32 arg2)
{
    refPoints_getPosition(arg0->unk50->unk4, arg2, arg1);
    return ml_vec3f_is_not_zero(arg1);
}

void player_getModelOffset(PlayerState* arg0, f32* arg1)
{
    ml_vec3f_copy(arg1, arg0->unk50->unk44);
}

void player_getMidpointBetweenRefPoints(PlayerState* arg0, f32 arg1[3])
{
    f32 sp24[3];
    f32 sp18[3];

    player_getReferencePointPosition(arg0, 4, &sp18);
    player_getReferencePointPosition(arg0, 3, &sp24);
    ml_vec3f_sum(arg1, sp18, sp24);
    ml_vec3f_apply_scale(arg1, 0.5f);
}

void func_80092D9C(PlayerState* arg0,f32 arg1[3])
{
    player_getReferencePointPosition(arg0,0x3,arg1);
}

void func_80092DC0(PlayerState* arg0,f32 arg1[3])
{
    player_getReferencePointPosition(arg0,0x4,arg1);
}

void func_80092DE4(PlayerState* arg0,f32 arg1[3])
{
    player_getReferencePointPosition(arg0,0x8,arg1);
}

void func_80092E08(PlayerState* arg0,f32 arg1[3])
{
    player_getReferencePointPosition(arg0,0x9,arg1);
}

void func_80092E2C(PlayerState* arg0,f32 arg1[3])
{
    player_getReferencePointPosition(arg0,0xA,arg1);
}

s32 player_getModelYawMode(PlayerState* arg0)
{
    return arg0->unk50->unk15;
}

void func_80092E5C(PlayerState* arg0,f32 arg1[3])
{
    player_getReferencePointPosition(arg0,0x5,arg1);
}

s32 player_getModelMatrices(PlayerState* arg0)
{
    return animMtxList_getFromId(arg0->unk50->unk0);
}

s32 player_isModelDrawEnabled(PlayerState* arg0)
{
    return arg0->unk50->unk17;
}

s32 player_isOwnViewportModelEnabled(PlayerState* arg0)
{
    return arg0->unk50->unk18;
}

void player_setModelAlpha(PlayerState* arg0, s32 arg1)
{
    arg0->unk50->unk14 = arg1;
}

f32 vtxList_getRadius(VertexStore *);

void player_setModelAsset(PlayerState *arg0, s32 arg1) {
    ModelBin *sp2C;
    s32 sp28;

    if (arg1 != arg0->unk50->unkC) {
        if (arg0->unk50->unkC != 0) {
            asset_setLocked(arg0->unk50->unkC, 0);
            asset_free(arg0->unk50->unkC);
            arg0->unk50->unkE = 0;
        }
        if (arg0->unk50->unk12 != 0) {
            vtxList_markBuffersForFree(arg0->unk50->unk12);
            arg0->unk50->unk12 = 0;
        }
        arg0->unk50->unkC = arg1;
        player_setModelVertexAsset(arg0, arg1);
        if (arg1 != 0) {
            sp2C = player_loadModel(arg0, 0);
            asset_setLocked(arg0->unk50->unkC, 1);
            animMtxList_setBonelessById((s16)arg0->unk50->unk0, modelbin_getSkeleton(sp2C));
            if (arg0->unk50->unk12 == 0) {
                sp28 = modelbin_getVertexAnimationList(sp2C) ? 1 : 0;
                arg0->unk50->unk12 = vtxList_createBuffers(sp2C, arg0->unk50->unkC, sp28, player_isLightingEnabled(arg0), 0, 0);
            }
            vtxList_getBounds(modelbin_getVtxList(sp2C), arg0->unk50->unk50, &arg0->unk50->unk5C);
            arg0->unk50->unk50[2] = 0.0f;
            arg0->unk50->unk50[0] = arg0->unk50->unk50[2];
            ml_vec3f_copy(arg0->unk50->unk64, arg0->unk50->unk50);
            arg0->unk50->unk70 = arg0->unk50->unk5C;
            arg0->unk50->unk60 = arg0->unk50->unk74 = vtxList_getRadius(modelbin_getVtxList(sp2C));
        }
    }
}

void player_loadModelVertices(PlayerState* arg0, s32 arg1, s32 arg2, u8* arg3)
{
    void* sp34;
	void* sp30;
	VertexStore* sp2C;
    s32 sp20;
    u8 temp_v1;
    s32 temp_v0;

    sp34 = asset_load(arg2);
    sp30 = asset_load(arg1);
    temp_v0 = player_isLightingEnabled(arg0);
    temp_v1 = *arg3;
    if (temp_v1 != 0)
    {
        vtxList_markBuffersForFree(temp_v1);
    }
    *arg3 = vtxList_createBuffers(sp34, arg2, 1, temp_v0, 0, 0);
    sp2C = modelbin_getVtxList(sp34);
    vtxList_applyPalette(vtxList_getVertexBuffer(*arg3, 0), sp2C, sp30);
}

void player_setModelVariant(PlayerState* arg0, s32 arg1)
{
    if (arg1 != 0)
    {
        if (arg1 != arg0->unk50->unkE)
        {
            arg0->unk50->unkE = arg1;
            player_loadModelVertices(arg0, (s32)arg1, arg0->unk50->unkC, &arg0->unk50->unk12);
        }
    }
}

void player_setViewModelVariant(PlayerState* arg0, s32 arg1)
{
    if (arg1 != 0)
    {
        if (arg1 != arg0->unk50->unk9E)
        {
            arg0->unk50->unk9E = arg1;
            player_loadModelVertices(arg0, (s32)arg1, (s32)arg0->unk50->unk9C, &arg0->unk50->unkA0);
        }
    }
}

void player_setModelMode(PlayerState* arg0, s32 arg1)
{
    if ((arg1 != arg0->unk50->unk15) && ((arg1 == 2) || (arg0->unk50->unk15 == 2)))
    {
        yaw_setIdeal(arg0, ml_normalizeAngle_f(yaw_get(arg0) + 180.0f));
        yaw_applyIdeal(arg0);
    }
    arg0->unk50->unk15 = (u8)arg1;
}

void player_setModelScale(PlayerState* arg0, f32 arg1)
{
    arg0->unk50->unk1C = arg1;
    arg0->unk50->unk70 = arg0->unk50->unk5C * arg0->unk50->unk1C;
    arg0->unk50->unk74 = (arg0->unk50->unk60 * arg0->unk50->unk1C);
    ml_vec3f_apply_scale((f32*)arg0->unk50->unk64, arg0->unk50->unk1C);
}

void player_setModelYaw(PlayerState* arg0, f32 arg1)
{
    arg0->unk50->unk28 = ml_normalizeAngle_f(arg1);
}

void player_setModelYawOverride(PlayerState* arg0, f32 arg1)
{
    arg0->unk50->unkC8 = arg1;
}

void player_setModelYawOverrideEnabled(PlayerState* arg0, s32 arg1)
{
    if (arg1 != arg0->unk50->unkC4)
    {
        if (arg1 != 0)
        {
            arg0->unk50->unkC8 = 0.0f;
        }
        arg0->unk50->unkC4 = arg1;
    }
}

void player_setModelYawOffset(PlayerState* arg0, f32 arg1)
{
    arg0->unk50->unk2C[1] = arg1;
    player_setTargetModelPivotYaw(arg0, arg1);
}

void player_setTargetModelPivotYaw(PlayerState* arg0, f32 arg1)
{
    arg0->unk50->unk3C = arg1;
}

void player_setModelOffset(PlayerState* arg0, f32 arg1[3])
{
    ml_vec3f_copy(arg0->unk50->unk44, arg1);
}

void player_setModelOffsetY(PlayerState* arg0, f32 arg1)
{
    arg0->unk50->unk44[1] = arg1;
}

void player_setModelDrawEnabled(PlayerState* arg0, s32 arg1)
{
    arg0->unk50->unk17 = arg1;
}

void player_setOwnViewportModelEnabled(PlayerState* arg0, s32 arg1)
{
    arg0->unk50->unk18 = arg1;
}

void player_updateModelPivotYaw(PlayerState* arg0)
{
    f32 temp_f12;
    f32 temp_f0;

    temp_f12 = arg0->unk50->unk3C - arg0->unk50->unk2C[1];
    temp_f0 = mlAbsF(temp_f12);
    if (temp_f0 < D_80124D40)
    {
        arg0->unk50->unk2C[1] = arg0->unk50->unk3C;
        return;
    }
    else if (temp_f0 > 5.0f)
    {
        temp_f0 = 1.0f;
    }
    if (temp_f12 > 0.0f)
    {
        arg0->unk50->unk2C[1] += temp_f0;
    }
    else
    {
        arg0->unk50->unk2C[1] -= temp_f0;
    }
}

void player_updateModel(PlayerState* arg0)
{
    s32 sp2C[3];

    if (arg0->unk50->unk84 == 0)
    {
        player_getCoords(arg0, &sp2C);
        _chbaddiesetup_addCallbackWithFiveArgs((s32)player_spawnCharacterActor, 0x215, sp2C[0], sp2C[1], sp2C[2], arg0->unk184);
    }
    player_updateModelPivotYaw(arg0);
    player_updateModelTransform(arg0);
    player_updateBoundingSphereCenter(arg0);
}

void player_defragRefPoints(PlayerState* arg0)
{
    if (arg0->unk50->unk4 != 0)
    {
        arg0->unk50->unk4 = refPoints_defrag(arg0->unk50->unk4);
    }
}

void player_transformPoint(PlayerState* arg0, s32 arg1, s32 arg2)
{
    ml_transformPoint(&arg0->unk50->unkCC, arg1, arg2);
}

void player_resetModelState(PlayerState* arg0)
{
    u8 temp_v1;

    arg0->unk50->unk1A = 0;
    refPoints_clear(arg0->unk50->unk4);
    arg0->unk50->unk16 = 0;
    arg0->unk50->unkA5 = 0U;
    temp_v1 = arg0->unk50->unkA5;
    arg0->unk50->unkA1 = temp_v1;
    arg0->unk50->unk10 = temp_v1;
}

void func_80093584(PlayerState* arg0)
{
    arg0->unk50->unk94 = 0;
    arg0->unk50->unk8 = arg0->unk50->unk94;
}

// Changes the second model.
void player_setViewModel(PlayerState *arg0, s32 arg1) {
    ModelBin *model;
    Struct_1E6B900_90 *temp;
    s32 sp2C;
    s32 v;

    temp = (Struct_1E6B900_90 *) &arg0->unk50->unk90;
    if (arg1 == temp->modelId) {
        return;
    }
    if (temp->modelId != 0) {
        if (temp->unk10 != 0) {
            vtxList_markBuffersForFree(temp->unk10);
            temp->unk10 = 0;
        }
        animMtxList_freeById(temp->unk0);
        temp->unk0 = 0;
        asset_setLocked(temp->modelId, 0);
        asset_free(temp->modelId);
        temp->modelId = 0;
        temp->unkE = 0;
    }
    if (arg1 == 0) {
        temp->unk12 = 0;
    } else {
        temp->modelId = arg1;
        model = player_loadViewModel(arg0);
        asset_setLocked(temp->modelId, 1);
        sp2C = modelbin_getVertexAnimationList(model) ? 1 : 0;
        v = player_isLightingEnabled(arg0);
        temp->unk10 = vtxList_createBuffers(model, temp->modelId, sp2C, v, 0, 0);
        temp->unk0 = animMtxList_newId();
        animMtxList_setBoneOverrides(animMtxList_getFromId(temp->unk0), boneList_newHandle(0xC));
    }
}

void func_800936CC(PlayerState* arg0, s32 arg1)
{
    arg0->unk50->unkA2 = arg1;
}

void player_setViewModelScale(PlayerState* arg0, f32 arg1)
{
    arg0->unk50->unk98 = arg1;
}

void player_setViewModelDrawEnabled(PlayerState* arg0, s32 arg1) 
{
    arg0->unk50->unkA3 = arg1;
}

s32 player_isViewModelDrawEnabled(PlayerState* arg0)
{
    return arg0->unk50->unkA3;
}

void func_80093700(PlayerState* arg0, s32 arg1)
{
    arg0->unk50->unk19 = arg1;
}

void player_getViewModelBoneOverrides(PlayerState* arg0)
{
    animMtxList_getBoneOverrides(animMtxList_getFromId(arg0->unk50->unk90));
}

ModelBin *player_loadViewModel(PlayerState* arg0)
{
    return asset_load(arg0->unk50->unk9C);
}


s32 player_buildModelMatrices(PlayerState *arg0, GraphicsBuffers *arg1, s32 arg2) {
    AnimCtrl *sp2C;
    s16 sp2A;
    ModelBin *sp24;
    Mtx *sp20;
    void *temp_s0;
    sp20 = arg1->mtx + 1;
    switch (arg2) {
    case 0:
        sp24 = (ModelBin *)player_loadModel(arg0, 0);
        sp2A = *(s16 *)&arg0->unk50->unk0;
        sp2C = baanim_getAnimCtrlPtr(arg0);
        arg0->unk50->unk10 = 1;
        arg0->unk50->unk8 = (s32)sp20;
        break;
    case 1:
        sp24 = player_loadViewModel(arg0);
        sp2A = *(s16 *)&arg0->unk50->unk90;
        sp2C = baanim_getViewModelAnimCtrl(arg0);
        arg0->unk50->unkA1 = 1;
        arg0->unk50->unk94 = (s32)sp20;
        break;
    }
    temp_s0 = modelbin_getSkeleton(sp24);
    anim_buildModelMatrices(sp2A, temp_s0, anctrl_getAnimation(sp2C));
    return animMtxList_toFixed(animMtxList_getFromId(sp2A), &arg1->mtx);
}

void player_drawModelVariant(PlayerState *arg0, GraphicsBuffers *arg1, s32 arg2) {
    f32 rotation[3];
    f32 position[3];
    f32 sp44[3];
    f32 scale;
    ModelBin *model;
    s32 sp38;

    switch (arg2) {
        case 0:
            player_getModelTransform(arg0, position, rotation);
            scale = arg0->unk50->unk1C;
            model = player_loadModel(arg0, 1);
            sp38 = animMtxList_getFromId(*(s16 *) &arg0->unk50->unk0);
            if (model != NULL) {
                if (arg0->unk50->unk12) {
                    modelRender_setVertexColors(vtxList_getColorList(arg0->unk50->unk12));
                    modelRender_setVertexList(vtxList_getVertexBuffer(arg0->unk50->unk12, 0));
                }
                modelRender_setFixedBoneMatrices(arg0->unk50->unk8);
                modelRender_setAnimMtxList(sp38);
                player_applyPartVisibility(arg0);
                modelRender_setPreDrawCallback(func_80092234, arg0);
                modelRender_setVisibilityCheck(0);
                if (gcbound_getViewportCount() == 1) {
                    modelRender_setForcedLodLevel(1);
                }
            }
            break;
        case 1:
            scale = arg0->unk50->unk98;
            model = player_loadViewModel(arg0);
            sp38 = animMtxList_getFromId(*(s16 *) &arg0->unk50->unk90);
            ml_vec3f_copy(position, arg0->unk50->unkAC);
            ml_vec3f_copy(rotation, arg0->unk50->unkB8);
            if (model != NULL) {
                if (arg0->unk50->unkA0) {
                    modelRender_setVertexColors(vtxList_getColorList(arg0->unk50->unkA0));
                    modelRender_setVertexList(vtxList_getVertexBuffer(arg0->unk50->unkA0, 0));
                }
                modelRender_setFixedBoneMatrices(arg0->unk50->unk94);
                modelRender_setAnimMtxList(sp38);
                modelRender_clearAppendageVisibility();
                modelRender_setPreDrawCallback(player_setModelDrawn, arg0);
                player_applyModelPartVisibility(arg0, arg0->unk50->unk9C);
            }
            break;
    }
    ml_vec3f_copy(sp44, arg0->unk50->unk2C);
    ml_vec3f_add(position, arg0->unk50->unk44);
    ml_vec3f_add(sp44, arg0->unk50->unk44);
    if (model != NULL) {
        player_setModelRenderParameters(arg0, arg2 == 0);
        modelRender_drawModel(position, rotation, scale, sp44, (s32) model);
    }
}

void player_drawActiveModelVariants(PlayerState *arg0, GraphicsBuffers *arg1) {
    s32 sp44;
    s32 mode;
    f32 position[3];
    s32 pad;
    s32 zone;

    if (!arg0->unk50->unk17) {
        return;
    }
    sp44 = map_getActiveViewport();
    switch (arg0->unk50->unkA2) {
        case 1:
            mode = 3;
            break;
        case 2:
        case 3:
            switch (arg0->unk50->unk19) {
                case 0:
                    mode = 3;
                    break;
                case 1:
                    mode = 3;
                    if (camera_getViewport(arg0) == sp44) {
                        if (arg0->unk50->unkA3) {
                            mode = 1;
                        } else if (!arg0->unk50->unk18) {
                            mode = 0;
                        }
                    }
                    break;
            }
            break;
    }
    switch (mode) {
        case 0:
            return;
        case 1:
            break;
        case 3:
            player_getCoords(arg0, position);
            if (!coords_isSphereVisible((s32) position, arg0->unk50->unk74 * arg0->unk50->unk1C)) {
                return;
            }
            zone = mapModel_getZoneData();
            if (zone != 0) {
                if (!arg0->unk50->unkA5) {
                    arg0->unk50->unkA5 = 1;
                    ml_vec3f_add(position, (f32 *) arg0->unk50->unk64);
                    arg0->unk50->unkA4 = _dbzone_findAllContaining(mapModel_getSectionCollisionData(0), position, arg0->unk50->unkA6);
                }
                if (arg0->unk50->unkA4 && _glzone_hasActiveFlag(zone, arg0->unk50->unkA6, arg0->unk50->unkA4) == 0) {
                    return;
                }
            }
    }
    switch (arg0->unk50->unkA2) {
        case 1:
            if (arg0->unk50->unk18 || camera_getViewport(arg0) != sp44) {
                if (!arg0->unk50->unk10) {
                    baanim_updateAnimation(arg0);
                    player_buildModelMatrices(arg0, arg1, 0);
                }
                player_drawModelVariant(arg0, arg1, 0);
                if (arg0->unk50->unkA3) {
                    player_getModelTransform(arg0, arg0->unk50->unkAC, arg0->unk50->unkB8);
                    if (!arg0->unk50->unkA1) {
                        func_8008D058(arg0);
                        player_buildModelMatrices(arg0, arg1, 1);
                    }
                    player_drawModelVariant(arg0, arg1, 1);
                }
            }
            break;
        case 2:
            if (mode == 3) {
                if (!arg0->unk50->unk10) {
                    _bsfirstp_updateAnimation(arg0, 0);
                    player_buildModelMatrices(arg0, arg1, 0);
                }
                player_drawModelVariant(arg0, arg1, 0);
            }
            break;
        case 3:
            if (mode == 3) {
                if (!arg0->unk50->unk10) {
                    _bsfirstp_updateAnimation(arg0, 0);
                    player_buildModelMatrices(arg0, arg1, 0);
                }
                player_drawModelVariant(arg0, arg1, 0);
            }
            break;
    }
}

s32 player_isModelMode(PlayerState* arg0, s32 arg1)
{
    return arg1 == arg0->unk50->unkA2 ? 1 : 0;
}

void player_drawViewModel(PlayerState *arg0, GraphicsBuffers *arg1)
{
  BaUnknown50 *temp_v0;
  unkStruct800CA334 *sp28;
  s32 sp24;
  int new_var;
  sp24 = map_getActiveViewport();
  sp28 = map_setViewportAspectRatio(sp24, func_800A5090(arg0));
  new_var = 0;
  coords_setProjection(arg1);
  if (arg0->unk50->unkA1 == new_var)
  {
    _bsfirstp_updateAnimation(arg0, 1);
 do { temp_v0 = arg0->unk50; } while (0);
    _bsfirstp_updateViewModelTransform(arg0, (s8 *) temp_v0->unkAC, (s8 *) temp_v0->unkB8);
    player_buildModelMatrices(arg0, arg1, 1);
  }
  player_drawModelVariant(arg0, arg1, 1 & 0xFFFFFFFFu);
  map_setViewportAspectRatio(sp24, (s32) sp28);
  coords_setProjection(arg1);
}

f32 player_getModelDrawTransform(PlayerState *arg0, f32 *arg1, f32 *arg2, f32 *arg3) {
    player_getModelTransform(arg0, arg1, arg2);
    ml_vec3f_copy(arg3, arg0->unk50->unk2C);
    ml_vec3f_add(arg1, arg0->unk50->unk44);
    ml_vec3f_add(arg3, arg0->unk50->unk44);
    return arg0->unk50->unk1C;
}
/* Warning: struct ba_alarm_s is not defined (only forward-declared) */
/* Warning: struct ba_boost_s is not defined (only forward-declared) */
/* Warning: struct ba_buzz_s is not defined (only forward-declared) */
/* Warning: struct ba_van_s is not defined (only forward-declared) */
/* Warning: struct ba_wandglow_s is not defined (only forward-declared) */
/* Warning: struct ba_washer_s is not defined (only forward-declared) */
/* Warning: struct ba_wobble_s is not defined (only forward-declared) */

extern s32 D_80117DD8;
extern s32 D_80117DDC;

s32 player_getModelVertexAssetId(s32 arg0) {
    if (bs_getDragonKazooieState() != 0) {
        return *(s32 *)((u8 *)&D_80117DDC + (arg0 * 0x10));
    }
    return *(s32 *)((u8 *)&D_80117DD8 + (arg0 * 0x10));
}

void* player_loadVertexModelAsset(PlayerState* arg0, s32 arg1)
{
	void* sp1C;

	sp1C = asset_load(arg0->unk50->unk10C);
	if (arg1 == 0)
	{
		func_800D62E4(arg0->unk50->unk10C);
	}
	return sp1C;
}

void player_setModelVertexAsset(PlayerState *arg0, s32 arg1) {
    s32 i;
    s32 map;

    if (arg1 == 0x607) {
        map = map_getCurrent();
        for (i = 0; D_80117DF0[i].mapId != -1; i++) {
            if (D_80117DF0[i].mapId == map) {
                break;
            }
        }
        player_setVertexModelAsset(arg0, player_getModelVertexAssetId(D_80117DF0[i].unk2));
    } else {
        player_setVertexModelAsset(arg0, 0);
    }
}

typedef struct {
    f32 unk0;
    u8 pad4[0xC];
} Struct_1E6B900_D_80117DD0;

extern Struct_1E6B900_D_80117DD0 D_80117DD0[];

void inflate_free(s32);
s32 inflate_update(s32);
s32 player_canLoadModelAsset(PlayerState *, s32);
void player_setVertexModelAsset(PlayerState *, s32);

void player_updateModelAsset(PlayerState *arg0, f32 arg1[3]) {
    f32 dist;
    f32 sp30[3];
    s32 i;
    s32 id;

    if (arg0->unk50->unk10C && timer_reachedZero_dupe((f32 *) &arg0->unk50->unk114)) {
        camera_getCoords(sp30);
        dist = ml_vec3f_distance(arg1, sp30);
        for (i = 0; i < 2; i++) {
            if (dist < D_80117DD0[i].unk0) {
                break;
            }
        }
        i--;
        id = player_getModelVertexAssetId(i);
        if (id != arg0->unk50->unk10C) {
            if (player_canLoadModelAsset(arg0, i)) {
                if (arg0->unk50->unk110 && id != arg0->unk50->unk110) {
                    inflate_free(arg0->unk50->unk110);
                }
                arg0->unk50->unk110 = id;
                if (inflate_update(arg0->unk50->unk110)) {
                    player_setVertexModelAsset(arg0, arg0->unk50->unk110);
                }
            } else if (arg0->unk50->unk110) {
                inflate_free(arg0->unk50->unk110);
                arg0->unk50->unk110 = 0;
            }
        } else if (arg0->unk50->unk110) {
            inflate_free(arg0->unk50->unk110);
            arg0->unk50->unk110 = 0;
        }
    }
}

void player_setVertexModelAsset(PlayerState *arg0, s32 arg1) {
    s32 sp34;
    s32 pad;
    void *sp2C;

    if (arg0->unk50->unk10C != 0) {
        asset_setLocked(arg0->unk50->unk10C, 0);
        asset_free(arg0->unk50->unk10C);
    }
    if (arg0->unk50->unk12 != 0) {
        vtxList_markBuffersForFree(arg0->unk50->unk12);
        arg0->unk50->unk12 = 0;
    }
    arg0->unk50->unk10C = arg1;
    arg0->unk50->unk110 = 0;
    if (arg1 != 0) {
        *(f32 *)&arg0->unk50->unk114 = 0.0f;
        sp2C = player_loadVertexModelAsset(arg0, 0);
        asset_setLocked(arg0->unk50->unk10C, 1);
        sp34 = modelbin_getVertexAnimationList(sp2C) ? 1 : 0;
        arg0->unk50->unk12 = vtxList_createBuffers(sp2C, arg0->unk50->unk10C, sp34, player_isLightingEnabled(arg0), 0, 0);
    }
}

s32 player_canLoadModelAsset(PlayerState *arg0, s32 arg1) {
    s32 count;
    heap_getFreeBlock(&count, 1);
    if (arg0->unk50->unk110 != 0) {
        count += D_80117DD4[arg1].amount;
    }
    return count >= 0x32001;
}

s32 func_80094340(void)
{
	return 0x4;
}

s32 player_hasFlag(PlayerState* arg0, s32 arg1)
{
    return arg0->unk64[2] & arg1 ? 1 : 0;
}
void player_resetEggState(PlayerState* arg0)
{
    player_setModelFlags(arg0,0);
}

void player_setEggSelectionState(PlayerState *, f32);

void player_updateEggSelection(PlayerState *arg0) {
    if ((gctransitionDll_isMapTransitionActive() == 0) && (func_800F6774((u32) arg0->unk184) != 0) && (_batimer_decrement(arg0, 0xD) != 0)) {
        bs_setEggSelectionTimer(0.0f);
        player_setEggSelectionState(arg0, 0.0f);
        event_sendToActorsOfType(0x1CD, 0x76, 0);
    }
    if (func_800C0638() == 0) {
        hud_setItemValue(0x105U, (u32) (s32) _batimer_get(arg0, 0xD), 0U);
    }
}

void player_setEggSelectionState(PlayerState *arg0, f32 arg1) {
    if (arg1 != 0.0f) {
        player_setModelFlags(arg0, 2);
    } else {
        player_resetEggState(arg0);
    }
    if (arg1 > 0.0f) {
        player_setFlag(arg0, 0x10, 1);
        _batimer_set(arg0, 0xD, arg1);
        return;
    }
    player_setFlag(arg0, 0x10, 0);
    _batimer_set(arg0, 0xD, 0.0f);
}
/* Warning: struct ba_alarm_s is not defined (only forward-declared) */
/* Warning: struct ba_boost_s is not defined (only forward-declared) */
/* Warning: struct ba_buzz_s is not defined (only forward-declared) */
/* Warning: struct ba_van_s is not defined (only forward-declared) */
/* Warning: struct ba_wandglow_s is not defined (only forward-declared) */
/* Warning: struct ba_washer_s is not defined (only forward-declared) */
/* Warning: struct ba_wobble_s is not defined (only forward-declared) */

s32 player_getEggCapacity(PlayerState* arg0, s32 arg1)
{
    return D_80117E3C[arg1][0];
}

s32 player_getEggAvailability(PlayerState* arg0, s32 arg1)
{
    return D_80117E3C[arg1][1];
}

//Return current egg type
s32 player_getCurrentEggType(PlayerState* arg0)
{
    //arg0->unk64[0] is the index of the egg cycle pointer to reference. arg0->unk64[1] is the current egg cycle index
    return *(arg0->unk64[1] + D_80117E30[arg0->unk64[0]]);
}

void player_resetEggSelection(PlayerState *arg0) {
    bs_setStoredEggType(player_getCurrentEggType(arg0));
    bs_setEggSelectionTimer(_batimer_get(arg0, 0xD));
}
/* Warning: struct ba_alarm_s is not defined (only forward-declared) */
/* Warning: struct ba_boost_s is not defined (only forward-declared) */
/* Warning: struct ba_buzz_s is not defined (only forward-declared) */
/* Warning: struct ba_van_s is not defined (only forward-declared) */
/* Warning: struct ba_wandglow_s is not defined (only forward-declared) */
/* Warning: struct ba_washer_s is not defined (only forward-declared) */
/* Warning: struct ba_wobble_s is not defined (only forward-declared) */

void player_selectEggType(PlayerState *arg0, s32 arg1) {
    s32 eggType;

    arg0->unk64[1] = 0;
    while ((eggType = player_getCurrentEggType(arg0)) != 0) {
        if (_egg_hasAbility(eggType) && (eggType == arg1)) {
            return;
        }
        arg0->unk64[1]++;
    }
    arg0->unk64[1] = 0;
    while ((eggType = player_getCurrentEggType(arg0)) != 0) {
        if (_egg_hasAbility(eggType)) {
            return;
        }
        arg0->unk64[1]++;
    }
    arg0->unk64[1] = 0;
}


void player_resetEggFlags(PlayerState *arg0) {
    s32 temp_f4;

    (*(s8 *)((s8 *)(arg0->unk64) + 2)) = 0;
    player_resetEggState(arg0);
    player_selectEggType(arg0, bs_getStoredEggType());
    temp_f4 = (s32) bs_getEggSelectionTimer();
    if (temp_f4 != 0) {
        player_setEggSelectionState(arg0, (f32) temp_f4);
    }
    (*(s8 *)((s8 *)(arg0->unk64) + 3)) = 0;
}

void player_setModelFlags(PlayerState* arg0, s32 arg1)
{
    switch (arg1)
    {
    case 0:
        player_setFlag(arg0, 1, 0);
        player_setFlag(arg0, 2, 0);
        player_setFlag(arg0, 4, 0);
        player_setFlag(arg0, 8, 0);
        break;
    case 1:
        player_setFlag(arg0, 1, 1);
        player_setFlag(arg0, 2, 1);
        player_setFlag(arg0, 4, 1);
        player_setFlag(arg0, 8, 0);
        break;
    case 2:
        player_setFlag(arg0, 1, 1);
        player_setFlag(arg0, 2, 1);
        player_setFlag(arg0, 4, 1);
        player_setFlag(arg0, 8, 0);
        break;
    }
    arg0->unk64[0] = (u8)arg1;
    arg0->unk64[1] = 0;
}

void player_setFlag(PlayerState* arg0, s32 arg1, s32 arg2)
{
    if (arg2 != 0)
    {
        arg0->unk64[2] |= arg1;
    }
    else
    {
        arg0->unk64[2] &= ~arg1;
    }
}


void player_hideUnselectedEggs(PlayerState *);

void player_updateEggInventory(PlayerState *arg0) {
    if (bainput_func_80097C7C(arg0) != 0) {
        player_selectNextEgg(arg0);
        player_showUnlockedEggInventory(arg0);
    }
    player_hideUnselectedEggs(arg0);
}
/* Warning: struct ba_alarm_s is not defined (only forward-declared) */
/* Warning: struct ba_boost_s is not defined (only forward-declared) */
/* Warning: struct ba_buzz_s is not defined (only forward-declared) */
/* Warning: struct ba_van_s is not defined (only forward-declared) */
/* Warning: struct ba_wandglow_s is not defined (only forward-declared) */
/* Warning: struct ba_washer_s is not defined (only forward-declared) */
/* Warning: struct ba_wobble_s is not defined (only forward-declared) */

void player_updateEggSelectionInput(PlayerState* arg0)
{
	s32 sp24;

	if (func_800F6774(arg0->unk184) != 0)
	{
		if (player_hasFlag(arg0, 0x10) != 0)
		{
			player_updateEggSelection(arg0);
		}
		if (player_hasFlag(arg0, 8) != 0)
		{
			sp24 = _egg_getInventoryId(player_getCurrentEggType(arg0));
			if (player_hasFlag(arg0, 4) == 0)
			{
				inventory_showValue(sp24);
			}
		}
		if (player_hasFlag(arg0, 1) == 0)
		{
			switch (arg0->unk64[3])
			{
			case 0:
				if (bainput_func_80097C7C(arg0) != 0)
				{
					arg0->unk64[3] = 1U;
					egg_playSwapSound(player_getCurrentEggType(arg0));
					player_showUnlockedEggInventory(arg0);
					return;
				}
				break;
			case 1:
				player_updateEggInventory(arg0);
				if (player_areEggsVisible(arg0) != 0)
				{
					arg0->unk64[3] = 2U;
					player_showUnlockedEggInventory(arg0);
					return;
				}
				break;
			case 2:
				player_updateEggInventory(arg0);
				if (player_areEggsVisible(arg0) == 0)
				{
					arg0->unk64[3] = 0U;
				}
				break;
			}
		}
	}
}

int player_isFiringEgg(PlayerState* arg0)
{
	return bs_hasCurrentStateFlags(arg0, 0x80000) || (_bafpctrl_isEggAiming(arg0) && _baeggfire_isFiring(arg0));
}

s32 player_selectNextEgg(PlayerState* arg0)
{
	s32 nextEggType;
	s32 startEggType;

	startEggType = player_getCurrentEggType(arg0);
	if (player_isFiringEgg(arg0) != 0)
	{
		return startEggType;
	}
	do
	{
		//arg0->unk64[1] points to the index in the egg cycle
		arg0->unk64[1]++;
		nextEggType = player_getCurrentEggType(arg0);
		if (nextEggType == 0)
		{
			arg0->unk64[1] = 0U;
			nextEggType = player_getCurrentEggType(arg0);
		}
	} //Returns true if we have the ability for the associated egg type
	while (_egg_hasAbility(nextEggType) == 0);

	if (nextEggType != startEggType)
	{
		egg_playSwapSound(nextEggType);
	}
	return nextEggType;
}

void player_showEggInventory(PlayerState* arg0)
{
	s32 eggType;
	if (player_hasFlag(arg0, 2) == 0)
	{
		eggType = player_getEggType(arg0, (s32)arg0->unk64[1]);
		if (eggType != 0)
		{
			//If egg type is unlocked
			if (_egg_hasAbility(eggType) != 0)
			{
				//Show amount of eggs we have of the given type
				inventory_showValue(_egg_getInventoryId(eggType));
			}
		}
	}
}

s32 player_canFireEgg(PlayerState *arg0) {
    s32 sp1C;

    sp1C = _egg_getInventoryId(player_getCurrentEggType(arg0));
    if ((baflag_isTrue(arg0, 0x34) != 0) || ((player_hasFlag(arg0, 4) == 0) && (inventory_hasZeroItems(sp1C) != 0))) {
        inventory_showValue(sp1C);
        soundEffect_play(0xF);
        return 0;
    }
    if ((player_getCurrentEggType(arg0) == 5) && (_character_findCharOfTransform(TRANSFORM_11_CLOCKWORK) != -1)) {
        return 0;
    }
    return 1;
}
/* Warning: struct ba_alarm_s is not defined (only forward-declared) */
/* Warning: struct ba_boost_s is not defined (only forward-declared) */
/* Warning: struct ba_buzz_s is not defined (only forward-declared) */
/* Warning: struct ba_van_s is not defined (only forward-declared) */
/* Warning: struct ba_wandglow_s is not defined (only forward-declared) */
/* Warning: struct ba_washer_s is not defined (only forward-declared) */
/* Warning: struct ba_wobble_s is not defined (only forward-declared) */

s32 player_hasEggs(PlayerState *arg0) {
    if (player_hasFlag(arg0, 4) != 0) {
        return 1;
    }
    return inventory_getValue(_egg_getInventoryId(player_getCurrentEggType(arg0)));
}
/* Warning: struct ba_alarm_s is not defined (only forward-declared) */
/* Warning: struct ba_boost_s is not defined (only forward-declared) */
/* Warning: struct ba_buzz_s is not defined (only forward-declared) */
/* Warning: struct ba_van_s is not defined (only forward-declared) */
/* Warning: struct ba_wandglow_s is not defined (only forward-declared) */
/* Warning: struct ba_washer_s is not defined (only forward-declared) */
/* Warning: struct ba_wobble_s is not defined (only forward-declared) */

void player_removeEgg(PlayerState *arg0, s32 arg1) {
    if ((player_hasFlag(arg0, 4) == 0) && ((arg1 != 2) || (bs_getDragonKazooieState() == 0))) {
        inventory_decrementValue(_egg_getInventoryId(arg1));
    }
}
/* Warning: struct ba_alarm_s is not defined (only forward-declared) */
/* Warning: struct ba_boost_s is not defined (only forward-declared) */
/* Warning: struct ba_buzz_s is not defined (only forward-declared) */
/* Warning: struct ba_van_s is not defined (only forward-declared) */
/* Warning: struct ba_wandglow_s is not defined (only forward-declared) */
/* Warning: struct ba_washer_s is not defined (only forward-declared) */
/* Warning: struct ba_wobble_s is not defined (only forward-declared) */

//Get the egg type at the given index
s32 player_getEggType(PlayerState* arg0, s32 eggCycleIndex)
{
    return D_80117E30[arg0->unk64[0]][eggCycleIndex];
}

void player_showUnlockedEggInventory(PlayerState *arg0) {
    s32 temp_v0;
    s32 temp_v0_2;
    s32 var_s0;
    s32 var_s1;

    var_s1 = 0;
    temp_v0 = player_getEggType(arg0, 0);
    var_s0 = temp_v0;
    if (temp_v0 != 0) {
        do {
            if (_egg_hasAbility(var_s0) != 0) {
                inventory_showValue(_egg_getInventoryId(var_s0));
            }
            var_s1 += 1;
            temp_v0_2 = player_getEggType(arg0, var_s1);
            var_s0 = temp_v0_2;
        } while (temp_v0_2 != 0);
    }
}
/* Warning: struct ba_alarm_s is not defined (only forward-declared) */
/* Warning: struct ba_boost_s is not defined (only forward-declared) */
/* Warning: struct ba_buzz_s is not defined (only forward-declared) */
/* Warning: struct ba_van_s is not defined (only forward-declared) */
/* Warning: struct ba_wandglow_s is not defined (only forward-declared) */
/* Warning: struct ba_washer_s is not defined (only forward-declared) */
/* Warning: struct ba_wobble_s is not defined (only forward-declared) */

void player_hideUnselectedEggs(PlayerState *arg0) {
    s32 var_s0;
    s32 var_s1 = 0;
    s32 temp_v0 = player_getEggType(arg0, 0);
    var_s0 = temp_v0;
    if (temp_v0 != 0) {
        do {
            if ((var_s1 != arg0->unk64[1]) && (_egg_hasAbility(var_s0) != 0)) {
                s32 inventoryId = _egg_getInventoryId(var_s0);
                s32 value = hud_getItemSlot(inventory_getFlagId(inventoryId));
                if (value >= 0) {
                    func_800FAA34(value);
                }
            }
            var_s1 += 1;
            temp_v0 = player_getEggType(arg0, var_s1);
            var_s0 = temp_v0;
        } while (temp_v0 != 0);
    }
}

s32 player_areEggsVisible(PlayerState* arg0)
{
	s32 eggType;
	s32 eggCycleIndex;

	eggCycleIndex = 0;
	eggType = player_getEggType(arg0, 0);
	while (eggType != 0)
	{
		//If we have the egg type unlocked and the ui is being shown
		if ((_egg_hasAbility(eggType) != 0) && (hud_isOnScreen(inventory_getFlagId(_egg_getInventoryId(eggType))) == 0))
		{
			return 0;
		}
		eggCycleIndex += 1;
		eggType = player_getEggType(arg0, eggCycleIndex);
	}
	return 1;
}

void egg_playSwapSound(s32 eggType)
{
    soundEffect_play(_egg_getSwapSound(eggType));
}
