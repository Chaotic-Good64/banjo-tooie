#include "common.h"
#include "core1/mlmtx.h"
#include "core2/1E6B900.h"
#include "core2/1E80A70.h"
#include "core2/1EC8070.h"
#include "ba/backpack.h"
#include "ba/roll.h"

typedef struct {
    s32 rgba[4];
} Struct_1E7F6A0_Color;

extern Gfx D_8011A2F8[];
extern Gfx D_8011A350[];
extern Struct_1E7F6A0_Color D_8011A380;
extern Struct_1E7F6A0_Color D_8011A390;

s32 _bapreload_getShadowModel(s32, s32 *);
void *asset_load(s32);
f32 bapitch_get(PlayerState *);
f32 character_getModelScale(s32);
PlayerState *character_getPlayerState(s32);
f32 func_80013A7C(f32);
s32 framebuffer_getShadowBuffer(void);
s32 func_8008CA74(PlayerState *);
s32 player_isBackpackDrawEnabled(PlayerState *);
void player_applyPartVisibility(PlayerState *);
void actor_setShadowColors(void);
void animMtxList_copyMatchingBones(s32, void *, s32 *, void *);
f32 vtxList_getRadius(void *);
s32 collision_findLineHit(f32 *, f32 *, f32 *, s32);
s32 light_findFirstByFilter(s32, s32);
s32 light_findNextByFilter(s32, s32, s32);
void light_getPosition(s32, f32 *);
void light_getFalloff(s32, f32 *);
u8 light_getFlags(s32);
s32 *modelRender_getAnimMtxList(void);
void func_800DF41C(s32);
void modelRender_setProjectionMatrix(MtxF *);
void modelRender_setAnimMtxList(s32);
void func_800DF830(s32);
void coords_getScreenVisibility(f32 *, f32 *, s32 *);
void gfx_setColorImage(Gfx **);
void ml_getSlopeTiltAndYaw(f32 *, f32 *, f32 *);
void ml_transformPoint(MtxF *, f32 *, f32 *);
void ml_setAxisAngleRotation(MtxF *, f32 *, f32);
void ml_setIdentity(MtxF *);
void ml_multiplyMatrices(MtxF *, MtxF *, MtxF *);
void character_getFloorNormal(s32, f32 *);
f32 character_getPlayerBoundingSphere(s32, f32 *);
s32 character_isModelDrawn(s32);
f32 mlAbsF(f32);
f32 ml_map_f(f32, f32, f32, f32, f32);
void modelRender_setPrimAndEnvColors(s32 *, s32 *);

void character_clearCharacterActor(u32);
extern u8 D_8011A3A0[];

void actor_drawShadow(Actor *actor) {
    s32 pad;
    f32 position[3];
    f32 rotation[3];
    f32 scale;
    f32 groundHeight;
    f32 normal[3];
    f32 shrink;

    ml_vec3f_copy(position, actor->position);
    groundHeight = actor->actorDataf[3];
    shrink = ml_map_f(position[1] - groundHeight, 0.0f, 300.0f, 0.43f, 0.28f);
    scale = character_getModelScale(actor->unk74_7) * (shrink * actor->unk58);
    position[1] = groundHeight;
    character_getFloorNormal(actor->unk74_7, normal);
    ml_getSlopeTiltAndYaw(normal, &actor->rotation[0], &actor->rotation[1]);
    rotation[0] = actor->rotation[0];
    rotation[1] = actor->rotation[1];
    rotation[2] = 0.0f;
    ml_vec3f_apply_scale(normal, 0);
    ml_vec3f_sum(actor->position, position, normal);
    func_800DF830(3);
    modelRender_drawModel(actor->position, rotation, scale, NULL, (s32)asset_load(0x637));
}

void gfx_drawIndexedImage(Gfx **gfx, void *image, s32 x, s32 y, s32 width, s32 height, s32 alpha) {
    Gfx *g = *gfx;
    s32 rows;
    s32 bottom;
    Gfx *rect;

    if (width && height) {
        width = (width + 0xF) & 0xFFF0;
        rows = 0x1000 / width;
        bottom = y + height;
        gSPDisplayList(g++, OS_K0_TO_PHYSICAL(D_8011A2F8));
        gDPSetBlendColor(g++, 0, 0, 0, 1);
        gDPSetPrimColor(g++, 0, 0, 0, 0, 0, alpha * 128 / 255);
        gDPSetTextureImage(g++, G_IM_FMT_CI, G_IM_SIZ_8b, 304, osVirtualToPhysical(image));
        gDPSetTile(g++, G_IM_FMT_CI, G_IM_SIZ_8b, (width + 7) >> 3, 0, G_TX_LOADTILE, 0, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);
        gDPSetTile(g++, G_IM_FMT_CI, G_IM_SIZ_8b, (width + 7) >> 3, 0, G_TX_RENDERTILE, 0, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD, G_TX_CLAMP, G_TX_NOMASK, G_TX_NOLOD);
        for (; y < bottom; y += rows) {
            if (bottom - y < rows) {
                rows = bottom - y;
            }
            gDPLoadSync(g++); gDPLoadTile(g++, G_TX_LOADTILE, x << 2, y << 2, (x + width - 1) << 2, ((y + rows) - 1) << 2); gDPSetTileSize(g++, G_TX_RENDERTILE, x << 2, y << 2, (x + width - 1) << 2, ((y + rows) - 1) << 2);
            rect = g++; rect->words.w0 = _SHIFTL(G_TEXRECT, 24, 8) | _SHIFTL((x + width) * 4, 12, 12) | _SHIFTL((y + rows) * 4, 0, 12);
            rect->words.w1 = _SHIFTL(G_TX_RENDERTILE, 24, 3) | _SHIFTL(x * 4, 12, 12) | _SHIFTL(y * 4, 0, 12);
            gImmp1(g++, G_RDPHALF_1, _SHIFTL(x << 5, 16, 16) | _SHIFTL(y << 5, 0, 16));
            gImmp1(g++, G_RDPHALF_2, _SHIFTL(1 << 10, 16, 16) | _SHIFTL(1 << 10, 0, 16));
        }
        gSPDisplayList(g++, OS_K0_TO_PHYSICAL(D_8011A350));
        *gfx = g;
    }
}

void actor_setShadowColors(void) {
    Struct_1E7F6A0_Color prim = D_8011A380;
    Struct_1E7F6A0_Color env = D_8011A390;

    modelRender_setPrimAndEnvColors(prim.rgba, env.rgba);
    func_800DF830(3);
}

void actor_drawProjectedShadow(Actor *actor, f32 *position, f32 *normal, f32 *direction, s32 alpha) {
    MtxF projection;
    MtxF rotation;
    PlayerState *self;
    void *model;
    void *playerModel;
    s32 transform;
    s32 isAnimated;
    f32 dot;

    self = character_getPlayerState(actor->unk74_7);
    transform = character_getTransform(actor->unk74_7);
    model = asset_load(_bapreload_getShadowModel(transform, &isAnimated));
    playerModel = player_loadModel(self, 0);
    ml_setIdentity(&projection);
    dot = ml_vec3f_dot_product(direction, normal);
    if (dot < 0.01f) {
        return;
    }
    if (dot < 0.4f) {
        f32 axis[3];
        f32 angle;
        MtxF tilt;

        angle = func_80013A7C(0.4f);
        ml_vec3f_cross_product(axis, normal, direction);
        ml_setAxisAngleRotation(&tilt, axis, angle);
        ml_transformPoint(&tilt, direction, normal);
        dot = ml_vec3f_dot_product(direction, normal);
    }
    dot = 1.0f / dot;
    projection.m[0][0] = 1.0f - normal[0] * direction[0] * dot;
    projection.m[0][1] = -normal[0] * direction[1] * dot;
    projection.m[0][2] = -normal[0] * direction[2] * dot;
    projection.m[1][0] = -normal[1] * direction[0] * dot;
    projection.m[1][1] = 1.0f - normal[1] * direction[1] * dot;
    projection.m[1][2] = -normal[1] * direction[2] * dot;
    projection.m[2][0] = -normal[2] * direction[0] * dot;
    projection.m[2][1] = -normal[2] * direction[1] * dot;
    projection.m[2][2] = 1.0f - normal[2] * direction[2] * dot;
    func_80019CD4();
    mlMtxRotYaw(player_getModelYaw(self));
    mlMtxRotPitch(bapitch_get(self));
    mlMtxRotRoll(baroll_get(self));
    mlMtxGet(&rotation);
    ml_multiplyMatrices(&rotation, &projection, &projection);
    if (model != playerModel) {
        if (isAnimated) {
            func_800DF41C(func_8008CA74(self));
        } else {
            s32 *mtxList;
            void *playerSkeleton;
            void *skeleton;

            mtxList = modelRender_getAnimMtxList();
            playerSkeleton = modelbin_getSkeleton(playerModel);
            skeleton = modelbin_getSkeleton(model);
            if (*mtxList) {
                animMtxList_copyMatchingBones(player_getModelMatrices(self), playerSkeleton, mtxList, skeleton);
                modelRender_setAnimMtxList(*mtxList);
            }
        }
    } else {
        modelRender_setAnimMtxList(player_getModelMatrices(self));
    }
    player_applyPartVisibility(self);
    modelRender_setProjectionMatrix(&projection);
    actor_setShadowColors();
    {
        Gfx **buffer;
        s32 pad[3];

        buffer = &graphics_getGraphicsBuffer()->gfx;
        gDPPipeSync((*buffer)++);
        gDPSetColorImage((*buffer)++, G_IM_FMT_CI, G_IM_SIZ_8b, 304, OS_K0_TO_PHYSICAL(framebuffer_getShadowBuffer()));
        gDPPipelineMode((*buffer)++, G_PM_NPRIMITIVE);
        gDPSetCycleType((*buffer)++, G_CYC_FILL);
        gDPSetFillColor((*buffer)++, 0xFFFEFFFE);
        gDPSetRenderMode((*buffer)++, G_RM_NOOP, G_RM_NOOP2);
        gDPFillRectangle((*buffer)++, 0, 0, 303, 227);
    }
    modelRender_drawModel(position, NULL, player_getModelScale(self), NULL, (s32)model);
    if (player_isBackpackDrawEnabled(self)) {
        _babackpack_prepareModel(self);
        modelRender_setProjectionMatrix(&projection);
        actor_setShadowColors();
        modelRender_drawModel(position, NULL, _babackpack_get_scale(self), NULL, _babackpack_loadAsset(self));
    }
    {
        Gfx **gfx;

        gfx = &graphics_getGraphicsBuffer()->gfx;
        gDPPipeSync((*gfx)++);
        gfx_setColorImage(gfx);
        {
            f32 corners[8][3];
            f32 screen[8][2];
            s32 index;
            f32 min[2];
            f32 max[2];
            s32 i;
            s32 j;
            s32 k;
            s32 topLeft[2];
            s32 bottomRight[2];
            f32 radius;
            s32 visible;

            radius = vtxList_getRadius(modelbin_getVtxList(model)) * player_getModelScale(self);
            for (i = 0; i < 2; i++) {
                for (j = 0; j < 2; j++) {
                    for (k = 0; k < 2; k++) {
                        index = i * 4 + j * 2 + k;
                        corners[index][0] = (i ? -1.0f : 1.0f) * radius;
                        corners[index][1] = (j ? 0 : 1.0f) * radius;
                        corners[index][2] = (k ? -1.0f : 1.0f) * radius;
                    }
                }
            }
            for (i = 0; i < 8; i++) {
                ml_transformPoint(&projection, corners[i], corners[i]);
                ml_vec3f_add(corners[i], position);
            }
            for (i = 0; i < 8; i++) {
                coords_getScreenVisibility(corners[i], screen[i], &visible);
                if (!visible) {
                    return;
                }
            }
            min[0] = max[0] = screen[0][0];
            min[1] = max[1] = screen[0][1];
            for (i = 1; i < 8; i++) {
                if (screen[i][0] < min[0]) {
                    min[0] = screen[i][0];
                } else if (max[0] < screen[i][0]) {
                    max[0] = screen[i][0];
                }
                if (screen[i][1] < min[1]) {
                    min[1] = screen[i][1];
                } else if (max[1] < screen[i][1]) {
                    max[1] = screen[i][1];
                }
            }
            if (min[0] < 0.0f) {
                min[0] = 0.0f;
            }
            if (min[0] > 304.0f) {
                min[0] = 304.0f;
            }
            if (max[0] < 0.0f) {
                max[0] = 0.0f;
            }
            if (max[0] > 304.0f) {
                max[0] = 304.0f;
            }
            if (min[1] < 0.0f) {
                min[1] = 0.0f;
            }
            if (min[1] > 228.0f) {
                min[1] = 228.0f;
            }
            if (max[1] < 0.0f) {
                max[1] = 0.0f;
            }
            if (max[1] > 228.0f) {
                max[1] = 228.0f;
            }
            topLeft[0] = min[0];
            topLeft[1] = min[1];
            bottomRight[0] = max[0];
            bottomRight[1] = max[1];
            gfx_drawIndexedImage(gfx, (void *)framebuffer_getShadowBuffer(), topLeft[0], topLeft[1], bottomRight[0] - topLeft[0], bottomRight[1] - topLeft[1], alpha);
        }
    }
}

s32 actor_updateProjectedShadow(Actor *actor, f32 *position, f32 *direction, s32 alpha) {
    f32 normal[3];
    f32 groundHeight;
    f32 start[3];

    ml_vec3f_copy(position, actor->position);
    groundHeight = actor->actorDataf[3];
    if (mlAbsF(position[1] - groundHeight) < 0.1f || direction[1] > 0.99f) {
        character_getFloorNormal(actor->unk74_7, normal);
        position[1] = groundHeight;
        actor_drawProjectedShadow(actor, position, normal, direction, alpha);
    } else {
        ml_vec3f_copy(start, position);
        ml_vec3f_translate_scale(position, direction, -2000.0f);
        if (!collision_findLineHit(start, position, normal, 0x20020)) {
            return TRUE;
        }
        actor_drawProjectedShadow(actor, position, normal, direction, alpha);
    }
    actor->unk7C_12 = TRUE;
    return TRUE;
}

void actor_drawDynamicShadows(Actor *actor) {
    s32 count;
    s32 light;
    f32 center[3];
    f32 radius;
    f32 distance;
    s32 alpha;
    f32 direction[3];
    f32 position[3];
    f32 range[3];
    f32 scale;
    f32 fade;
    f32 start[3];
    f32 up[3];

    if (actor->position[1] - actor->actorDataf[3] > 2000.0f) {
        return;
    }
    radius = character_getPlayerBoundingSphere(actor->unk74_7, center);
    ml_vec3f_add(center, actor->position);
    count = 0;
    for (light = light_findFirstByFilter(0, 1); light && count < 2; light = light_findNextByFilter(light, 0, 1)) {
        alpha = 0xFF;
        if (!(light_getFlags(light) & 8)) {
            light_getPosition(light, position);
            light_getFalloff(light, range);
            ml_getdiff_vec3f(direction, position, center);
            distance = sqrtf(direction[0] * direction[0] + direction[1] * direction[1] + direction[2] * direction[2]);
            if (distance != 0 && !(range[1] + radius <= distance)) {
                scale = -1.0f / distance;
                distance = distance - radius;
                direction[0] *= scale;
                direction[2] *= scale;
                direction[1] *= -scale;
                direction[0] = -direction[0];
                direction[2] = -direction[2];
                if (range[0] < distance) {
                    fade = 1.0f - (distance - range[0]) * range[2];
                    alpha = 255.0f * fade;
                }
                actor_updateProjectedShadow(actor, position, direction, alpha);
                count++;
            }
        }
    }
    if (count == 0) {
        if (actor) {}
        ml_vec3f_clear(start);
        ml_vec3f_assign_value(up, 0.0f, 1.0f, 0.0f);
        actor_updateProjectedShadow(actor, start, up, 0xFF);
    }
}

s32 character_isInControlState(u32);
s32 func_800F6E80(u32);


void actor_updateCharacterShadow(Actor *this, s32 arg1) {
    if (func_800F6438(this->unk74_7) && character_isInControlState(this->unk74_7) && func_800F6E80(this->unk74_7)
        && !(character_getFloorProperties(this->unk74_7) & 0x80000000)
        && (character_isSelected(this->unk74_7)
            || (this->unk74_30
                && (bs_getSplitStatus() < 2
                    || (character_getTransform(this->unk74_7) == 0xB && _character_findCharOfTransform(0x11) != -1))))) {
        character_getCoords(this->unk74_7, this->position);
        this->actorDataf[3] = character_getGroundHeight(this->unk74_7);
        if (this->unk64_20) {
            actor_drawShadow(this);
        } else {
            actor_drawDynamicShadows(this);
        }
    }
}

extern s16 D_8011A2E0[];

void actor_initShadow(Actor *this) {
    s32 i;
    s32 map;

    map = map_getCurrent();
    actor_setDrawListBit(this, 5);
    this->unk74_29 = FALSE;
    this->unk58 = 1.0f;
    for (i = 0; D_8011A2E0[i] != -1; i++) {
        if (map == D_8011A2E0[i]) {
            this->unk74_29 = TRUE;
            break;
        }
    }
    if ((game_isDemoActive() && game_getMode() != 2) || mapMirror_isEnabled() || game_isMultiplayer() || gcbound_getViewportCount() >= 2) {
        this->unk74_29 = TRUE;
    }
}

void actor_updateShadowState(Actor *actor) {
    character_getCoords(actor->unk74_7, actor->position);
    actor->actorDataf[3] = character_getGroundHeight(actor->unk74_7);
    actor->unk64_20 = actor->unk74_29;
    actor->unk74_30 = character_isModelDrawn(actor->unk74_7);
}

typedef struct {
    u8 pad0[0x76];
    u16 unk76;
} Struct_1E7F6A0_arg0;

void actor_setShadowOpacity(Struct_1E7F6A0_arg0 *arg0) {
    character_clearCharacterActor((u32) arg0->unk76 >> 7);
}

void actor_deleteMarker(ActorMarker *marker)
{
    actorMarker_mark_delete(marker);
}

void actor_setCharacter(s32 arg0, s32 arg1) {
    actorList_getFromMarker((ActorMarker *)arg0)->unk74_7 = arg1;
}

void actor_setCharacterShadowScale(s32 arg0, f32 arg1) {
    actorList_getFromMarker((ActorMarker *)arg0)->unk58 = arg1;
}

void actor_setShadowFlag(s32 arg0, s32 arg1) {
    actorList_getFromMarker((ActorMarker *)arg0)->unk64_16 = arg1;
}

void *func_800A7168(void) {
    return D_8011A3A0;
}
