#include "core2/1EDAEA0.h"

extern u8 D_80135A90[];
typedef struct { f32 unk0; f32 unk4; } Struct_801243E0;
extern Struct_801243E0 D_801243E0;


void* modelRender_drawModel(f32*, f32*, f32, f32*, s32);
f32* actor_getScaledDrawOffset(Actor*);
f32* actor_getRenderRotation(Actor*);
s32 actor_preDraw(Actor*);

void *actor_getRouteList(void) {
    return D_80135A90;
}

extern s16 D_80135A94;

void subaddieroute_resetCount(void) {
    D_80135A94 = 0;
}

void func_801015C8(void) {
}

void func_80101934(Actor *);
void animMtxList_setBonelessById(s16, void *);
void anim_buildModelMatrices(s16, void *, Animation *);
void modelRender_setModelVariant(u8);
void *_subaddieskeleton_getReferenceBuffer(Actor *);
s32 actor_getModelVtxList(Actor *, s32);

s32 actor_preDraw(Actor *arg0) {
    u8 variant;
    ActorMarker *marker;
    struct SUEXPRESSION_STRUCT_2_s *expression;
    s32 model;
    AnimCtrl *animCtrl;
    void *anim;
    AnimCtrl *animCtrl2;

    model = marker_loadModel(arg0->marker);
    actor_lockModelAsset(arg0);
    animCtrl = actor_getAnimCtrl(arg0);
    if (animCtrl != NULL) {
        if (!arg0->unk7C_12) {
            anctrl_updateAnimation(animCtrl);
        }
        func_800DF41C(func_8008C27C(anctrl_getAnimation(animCtrl)));
    }
    marker = arg0->marker;
    expression = _suexpression_get(arg0);
    if (expression != NULL) {
        _suexpression_applyJointRotation(expression, arg0);
    }
    if ((s16)marker->unk10 != 0) {
        animCtrl2 = actor_getAnimCtrl(arg0);
        anim = modelbin_getSkeleton((ModelBin *)model);
        event_sendToActor(arg0, 0x9C, model);
        if (animCtrl2 != NULL) {
            if (anim != NULL) {
                if (!arg0->unk7C_12) {
                    anim_buildModelMatrices((s16)marker->unk10, anim, anctrl_getAnimation(animCtrl2));
                }
                modelRender_setAnimMtxList(animMtxList_getFromId((s16)marker->unk10));
            }
        } else if (anim != NULL) {
            animMtxList_setBonelessById((s16)marker->unk10, anim);
        }
    }
    if (expression != NULL) {
        _suexpression_drawMorph(expression, arg0);
    }
    modelRender_setEnvAlpha(arg0->alpha);
    func_800DF830(arg0->unk7A_14);
    modelRender_setRefPoints(_subaddieskeleton_getReferenceBuffer(arg0));
    if (arg0->unk70_24 || arg0->unk70_21) {
        modelRender_setVertexList(actor_getModelVtxList(arg0, model));
    }
    actor_drawLighting(arg0, (void *)model);
    func_80101934(arg0);
    variant = asset_getModelVariant(arg0->marker->unk14);
    if (variant) {
        modelRender_setModelVariant(variant);
    }
    actor_unlockModelAsset(arg0);
    arg0->unk7C_12 = TRUE;
}

s32 actor_sendOnscreenEvent(Actor* arg0)
{
    s32 temp_v0[2];

    temp_v0[0] = marker_loadModel(arg0->marker);
    return event_sendToActor(arg0, EVENT_1F_ACTOR_ONSCREEN, temp_v0[0]);
}

// the real actor_draw?
void *actor_drawModelWithCallback(Actor* arg0, s32 (*arg1)(Actor*)) {
    s32 pad[2];
    f32* sp2C;
    f32* sp28;

    modelRender_setPreDrawCallback(arg1, arg0);
    sp28 = actor_getRenderRotation(arg0);
    sp2C = actor_getScaledDrawOffset(arg0);
    return modelRender_drawModel(arg0->position, sp28, arg0->scale, sp2C, actor_setSecondaryModel(arg0->marker));
}

void func_80101870(Actor* arg0, GraphicsBuffers* arg1) {
    actor_setRenderSettings(arg0);
    actor_drawModelWithCallback(arg0, actor_preDraw);
}

void actor_drawWithOnscreenEvent(Actor *arg0, s32 arg1) {
    actor_setRenderSettings(arg0);
    actor_drawModelWithCallback(arg0, actor_sendOnscreenEvent);
}

f32 *actor_getScaleAdjustedDrawOffset(f32);

f32 *actor_getScaledDrawOffset(Actor *actor) {
    f32 *result = NULL;

    if (actor->unk94_16) {
        result = actor_getScaleAdjustedDrawOffset(actor->scale);
    } else {
        result = NULL;
    }
    return result;
}

f32 *actor_getScaleAdjustedDrawOffset(f32 scale) {
    f32 *result = &D_801243E0.unk0;

    D_801243E0.unk4 = -4.0f / scale;
    return result;
}

extern void (*D_801243E8[])(Actor *);

void func_80101934(Actor *actor) {
    if (actor->unk74_0) {
        D_801243E8[actor->unk74_0](actor);
    }
}

typedef struct {
    u8 pad0[0x10];
    u32 pad10_1 : 31;
    u32 unk10_0 : 1;
} Struct_80101970_marker;

void func_800DF470(s32);
s32 cube_getDrawDistance(void);

void actor_setRenderSettings(Actor *arg0) {
    f32 dist;

    func_800DF470(arg0->unk70_20);
    dist = (u32)actor_getActorData(arg0)->unk1A;
    if (dist != 0.0f) {
        modelRender_swapMaxDrawDistance(dist);
    } else if (!((Struct_80101970_marker *)arg0->marker)->unk10_0) {
        if (map_hasSectionFlag(0x200)) {
            dist = 29999.0f;
        } else {
            dist = cube_getDrawDistance();
        }
        modelRender_swapMaxDrawDistance(dist);
    }
    if (arg0->unk94_30) {
        modelRender_setVisibilityCheck(0);
    }
}

f32 rand_f(void);

typedef struct {
    u8 pad0[0x78];
    u32 pad78_14 : 18;
    u32 unk78_12 : 2;
    u32 unk78_9 : 3;
    u32 pad78_0 : 9;
} Struct_80101A50;

void func_80101A50(Actor *arg0) {
    if (!arg0->unk7C_12) {
        switch (((Struct_80101A50 *)arg0)->unk78_12) {
            case 0:
                if (rand_f() < 0.03f) {
                    ((Struct_80101A50 *)arg0)->unk78_12 = 1;
                }
                break;
            case 1:
                if (((Struct_80101A50 *)arg0)->unk78_9 == 3) {
                    ((Struct_80101A50 *)arg0)->unk78_12 = 2;
                } else {
                    ((Struct_80101A50 *)arg0)->unk78_9++;
                }
                break;
            case 2:
                ((Struct_80101A50 *)arg0)->unk78_9--;
                if (((Struct_80101A50 *)arg0)->unk78_9 == 0) {
                    ((Struct_80101A50 *)arg0)->unk78_12 = 0;
                }
                break;
        }
    }
    modelRender_setAppendageVisibility(1, ((Struct_80101A50 *)arg0)->unk78_9 + 1);
    modelRender_setAppendageVisibility(2, ((Struct_80101A50 *)arg0)->unk78_9 + 1);
}

void actor_setAppendageVisibility(s32 arg0) {
    modelRender_setAppendageVisibility(1, 4);
    modelRender_setAppendageVisibility(2, 4);
}
