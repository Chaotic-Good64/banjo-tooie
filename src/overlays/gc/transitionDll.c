#include "common.h"
#include "core2/anctrl.h"

typedef struct {
    /* 0x00 */ u8 uid;
    /* 0x01 */ u8 state;
    /* 0x02 */ u8 nextState;
    /* 0x04 */ f32 duration;
    /* 0x08 */ s32 modelId;
    /* 0x0C */ s32 animId;
    /* 0x10 */ f32 scale;
} TransitionInfo_gctransitionDll;

typedef struct {
    /* 0x00 */ u16 mapId;
    /* 0x02 */ u8 unk2;
    /* 0x03 */ u8 unk3;
} Struct_gctransitionDll_105C;

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ TransitionInfo_gctransitionDll info;
    /* 0x1C */ u8 state;
    /* 0x1D */ u8 unk1D;
    /* 0x20 */ s32 modelId;
    /* 0x24 */ f32 rotation;
    /* 0x28 */ f32 timer;
    /* 0x2C */ AnimCtrl *anctrl;
    /* 0x30 */ s32 frame;
} Struct_gctransitionDll;

u32 _gcaudiolist_play(u32);
f32 _glintrosyncDll_getTimeDelta(void);
void aligned4_memcpy(void *, void *, int);
void *asset_load(s32);
void anctrl_free(AnimCtrl *);
void func_80090684(s32);
f32 map_getViewportAspectRatio(s32);
void graphics_drawViewportColorOverlay(GraphicsBuffers *, s32, s32[3]);
void transition_remove(void *);
void modelRender_resetSettings(void);
void *modelRender_drawModel(f32[3], f32[3], f32, f32[3], s32);
void func_800DF41C(s32);
void func_800DF830(s32);
void coords_setPosition(f32 *);
void coords_setRotation(f32 *);
void coords_setClipPlanes(f32, f32);
void coords_update();
void coords_startView(void);
void coords_endView(void);
void coords_setProjection(GraphicsBuffers *);
s32 asset_isInflateEnabled(void);
s32 map_update();
void map_setUpdateEnabled(s32);
void func_800EA34C(s32);
f32 func_800F1480(f32);
void func_800FC6B0(s32);
void comusic_resetTrackFade(s32);
void comusic_stopTrackWhenSilent(s32);
void func_800FCB54(s32, s32, s32, f32);
s32 map_getCurrent(void);
void ml_vec3f_assign_value(f32[3], f32, f32, f32);
void ml_vec3f_clear(f32[3]);
void osViBlack(u8);
f32 time_getDelta(void);

TransitionInfo_gctransitionDll D_80800CB0_gctransitionDll[25] = {
    { 32, 8, 1, 5.5f, 0, 0, 0.0f },
    { 30, 3, 1, 1.9f, 0, 0, 0.0f },
    { 31, 4, 2, 1.9f, 0, 0, 0.0f },
    { 1, 3, 1, 0.7f, 0, 0, 0.0f },
    { 2, 4, 2, 0.7f, 0, 0, 0.0f },
    { 3, 5, 1, 0.5f, 0xB42, 0, 25.0f },
    { 4, 6, 2, 0.5f, 0xB42, 0, 25.0f },
    { 5, 5, 1, 2.0f, 0xB43, 0, 3.5f },
    { 6, 6, 2, 0.9f, 0xB43, 0, 3.5f },
    { 7, 1, 1, 0.0f, 0, 0, 0.0f },
    { 8, 8, 1, 1.1f, 0, 0, 0.0f },
    { 9, 9, 7, 0.7f, 0, 0, 0.0f },
    { 10, 6, 2, 3.5f, 0xB47, 0, 3.7f },
    { 11, 5, 1, 0.3f, 0xB42, 0, 25.0f },
    { 12, 6, 2, 0.3f, 0xB42, 0, 25.0f },
    { 13, 3, 1, 0.6f, 0, 0, 0.0f },
    { 14, 5, 1, 1.0f, 0xB42, 0, 25.0f },
    { 15, 6, 2, 1.0f, 0xB42, 0, 25.0f },
    { 16, 5, 1, 2.5f, 0x6F9, 501, 0.269646f },
    { 17, 6, 2, 2.0f, 0x6F9, 501, 0.269646f },
    { 18, 5, 1, 1.2f, 0xB42, 0, 25.0f },
    { 19, 6, 2, 1.2f, 0xB42, 0, 25.0f },
    { 20, 6, 2, 2.2f, 0xB42, 0, 25.0f },
    { 21, 5, 1, 2.2f, 0xB42, 0, 25.0f },
    { 0, 0, 0, 0.0f, 0, 0, 0.0f },
};

TransitionInfo_gctransitionDll D_80800EA4_gctransitionDll[22] = {
    { 10, 6, 2, 3.5f, 0xB47, 0, 3.7f },
    { 16, 5, 1, 2.5f, 0x6F9, 501, 0.269646f },
    { 17, 6, 2, 2.0f, 0x6F9, 501, 0.269646f },
    { 6, 6, 2, 0.9f, 0xB43, 0, 3.5f },
    { 5, 5, 1, 2.5f, 0xB43, 0, 3.5f },
    { 9, 9, 7, 0.7f, 0, 0, 0.0f },
    { 8, 8, 1, 0.7f, 0, 0, 0.0f },
    { 14, 5, 1, 1.0f, 0xB42, 0, 25.0f },
    { 15, 6, 2, 1.0f, 0xB42, 0, 25.0f },
    { 7, 1, 1, 0.0f, 0, 0, 0.0f },
    { 8, 8, 1, 1.1f, 0, 0, 0.0f },
    { 9, 9, 7, 1.5f, 0, 0, 0.0f },
    { 22, 5, 1, 0.6f, 0xB42, 0, 25.0f },
    { 23, 6, 2, 0.6f, 0xB42, 0, 25.0f },
    { 24, 5, 1, 0.6f, 0xB42, 0, 25.0f },
    { 25, 6, 2, 0.6f, 0xB42, 0, 25.0f },
    { 26, 5, 1, 0.5f, 0xB42, 0, 25.0f },
    { 27, 6, 2, 0.5f, 0xB42, 0, 25.0f },
    { 28, 5, 1, 1.0f, 0xB43, 0, 3.7f },
    { 29, 6, 2, 1.0f, 0xB43, 0, 3.7f },
    { 1, 3, 1, 0.7f, 0, 0, 0.0f },
    { 2, 4, 2, 0.7f, 0, 0, 0.0f },
};

Struct_gctransitionDll_105C D_8080105C_gctransitionDll[28] = {
    { 161, 30, 4 },
    { 162, 1, 4 },
    { 163, 1, 4 },
    { 164, 1, 4 },
    { 165, 1, 9 },
    { 166, 1, 4 },
    { 167, 8, 10 },
    { 168, 1, 4 },
    { 169, 1, 4 },
    { 170, 1, 4 },
    { 171, 1, 4 },
    { 172, 1, 9 },
    { 398, 30, 4 },
    { 396, 1, 4 },
    { 397, 1, 4 },
    { 399, 1, 4 },
    { 400, 1, 4 },
    { 382, 1, 4 },
    { 401, 1, 4 },
    { 402, 1, 4 },
    { 404, 1, 4 },
    { 405, 1, 4 },
    { 406, 1, 4 },
    { 407, 1, 4 },
    { 408, 1, 4 },
    { 403, 1, 4 },
    { 409, 1, 4 },
    { 0, 5, 6 },
};

s32 D_808010CC_gctransitionDll[3] = { 255, 255, 255 };
s32 D_808010D8_gctransitionDll[3] = { 0, 0, 0 };
f32 D_808010E4_gctransitionDll = 63.60261f;
f32 D_808010E8_gctransitionDll[1] = { 500.0f };

TransitionInfo_gctransitionDll *gctransitionDll_findStyle(s32 uid) {
    TransitionInfo_gctransitionDll *i;
    for (i = D_80800CB0_gctransitionDll; i->uid != 0; i++) {
        if (i->uid == uid) {
            return i;
        }
    }
    return NULL;
}

Struct_gctransitionDll_105C *gctransitionDll_findMapStyle(s32 mapId) {
    Struct_gctransitionDll_105C *ptr;

    for (ptr = D_8080105C_gctransitionDll; ptr->mapId != 0; ptr++) {
        if (mapId == ptr->mapId) {
            return ptr;
        }
    }
    return ptr;
}

void gctransitionDll_scaleModel(Struct_gctransitionDll *arg0, f32 *scale) {
    *scale *= map_getViewportAspectRatio(arg0->unk0) * 0.75f;
}

void gctransitionDll_setState(Struct_gctransitionDll *arg0, s32 state, TransitionInfo_gctransitionDll *info) {
    if (arg0->anctrl != NULL) {
        anctrl_free(arg0->anctrl);
        arg0->anctrl = NULL;
    }
    arg0->unk4 = 0;
    arg0->timer = 0.0f;
    if (info != NULL) {
        aligned4_memcpy(&arg0->info, info, sizeof(TransitionInfo_gctransitionDll));
    } else {
        arg0->info.uid = 0;
    }
    if (state == 2) {
        arg0->modelId = 0xB45;
    } else if (state == 7) {
        arg0->modelId = 0xB46;
    } else if (info != NULL && info->modelId != 0) {
        arg0->modelId = info->modelId;
    }
    if (info != NULL && info->animId != 0) {
        arg0->anctrl = anctrl_new(0);
        anctrl_reset(arg0->anctrl);
        anctrl_setIndex(arg0->anctrl, info->animId);
        anctrl_setDuration(arg0->anctrl, info->duration);
        anctrl_setPlaybackType(arg0->anctrl, 1);
        if (state == 6) {
            anctrl_setDirection(arg0->anctrl, 0);
            func_80090684(1);
            map_setUpdateEnabled(0);
        } else {
            osViBlack(1);
            anctrl_setAnimTimer(arg0->anctrl, 0.25f);
        }
        anctrl_start(arg0->anctrl);
    }
    if (state == 5) {
        func_800FC6B0(0x1D);
        func_800FCB54(0x1D, 0, 1000, 0.4f);
        comusic_stopTrackWhenSilent(0x1D);
        comusic_resetTrackFade(0x1D);
    } else if (state == 6) {
        if (arg0->info.uid == 0xA) {
            _gcaudiolist_play(1);
        } else {
            func_800FC6B0(0x1E);
            func_800FCB54(0x1E, 0, 1000, 0.2f);
            comusic_stopTrackWhenSilent(0x1E);
            comusic_resetTrackFade(0x1E);
        }
    } else if (state == 1 && arg0->state != 0) {
        transition_remove(arg0);
        return;
    }
    arg0->frame = 0;
    arg0->state = state;
}

void gctransitionDll_draw(Struct_gctransitionDll *arg0, GraphicsBuffers *gfx) {
    f32 position[3];
    f32 rotation[3];
    f32 progress;
    f32 origin[3];
    f32 scale;

    arg0->unk4++;
    if (arg0->state != 1) {
        coords_startView();
        if (arg0->anctrl != NULL) {
            ml_vec3f_assign_value(position, 0, 0, 350.0f);
        } else {
            ml_vec3f_assign_value(position, 0, 0, 300.0f);
        }
        ml_vec3f_clear(rotation);
        coords_setClipPlanes(D_808010E4_gctransitionDll, D_808010E8_gctransitionDll[0]);
        coords_setPosition(position);
        coords_setRotation(rotation);
        coords_update();
        coords_setProjection(gfx);
        ml_vec3f_clear(origin);
        if (arg0->anctrl != NULL) {
            gDPSetTextureFilter(gfx->gfx++, G_TF_POINT);
            gDPSetColorDither(gfx->gfx++, G_CD_DISABLE);
            anctrl_updateAnimation(arg0->anctrl);
            func_800DF41C(func_8008B4D4(arg0->anctrl));
        }
        func_800DF830(0);
        if (arg0->state == 2 || arg0->state == 7) {
            modelRender_drawModel(origin, rotation, 1.0f, NULL, (s32)asset_load(arg0->modelId));
            if (arg0->anctrl != NULL) {
                gDPSetTextureFilter(gfx->gfx++, G_TF_BILERP);
                gDPSetColorDither(gfx->gfx++, G_CD_MAGICSQ);
            }
            coords_endView();
        } else {
            progress = arg0->timer / arg0->info.duration;
            if (arg0->state == 5) {
                switch (arg0->info.uid) {
                    default:
                        rotation[2] = arg0->rotation - 90.0f * progress;
                        scale = arg0->info.scale * progress + 0.1f;
                        break;
                    case 0x10:
                        scale = arg0->info.scale;
                        break;
                    case 0x16:
                    case 0x18:
                        rotation[2] = 0.0f;
                        scale = arg0->info.scale * progress + 0.1f;
                        break;
                }
                gctransitionDll_scaleModel(arg0, &scale);
                modelRender_drawModel(origin, rotation, scale, NULL, (s32)asset_load(arg0->modelId));
            } else if (arg0->state == 6) {
                switch (arg0->info.uid) {
                    default:
                        rotation[2] = arg0->rotation - 90.0f * progress;
                        scale = (1.0f - progress) * arg0->info.scale + 0.1f;
                        break;
                    case 0x11:
                        scale = arg0->info.scale;
                        break;
                    case 0xA:
                        rotation[2] = 0.0f;
                        scale = (1.0f - func_800F1480(progress)) * arg0->info.scale + 0.1f;
                        break;
                    case 0x17:
                    case 0x19:
                        rotation[2] = 0.0f;
                        scale = (1.0f - progress) * arg0->info.scale + 0.1f;
                        break;
                }
                if (arg0->frame >= 3 || arg0->info.uid != 0x11) {
                    gctransitionDll_scaleModel(arg0, &scale);
                    modelRender_drawModel(origin, rotation, scale, NULL, (s32)asset_load(arg0->modelId));
                } else {
                    modelRender_resetSettings();
                }
            } else if (arg0->state == 3) {
                graphics_drawViewportColorOverlay(gfx, (1.0f - progress) * 255.0f + 0.5f, D_808010D8_gctransitionDll);
            } else if (arg0->state == 4) {
                graphics_drawViewportColorOverlay(gfx, progress * 255.0f + 0.5f, D_808010D8_gctransitionDll);
            } else if (arg0->state == 8) {
                if (progress <= 0.5f) {
                    progress = 1.0f;
                } else {
                    progress = 1.0f - (progress - 0.5f) / 0.5f;
                }
                graphics_drawViewportColorOverlay(gfx, progress * 255.0f + 0.5f, D_808010CC_gctransitionDll);
            } else if (arg0->state == 9) {
                graphics_drawViewportColorOverlay(gfx, progress * 255.0f + 0.5f, D_808010CC_gctransitionDll);
            }
            if (arg0->anctrl != NULL) {
                gDPSetTextureFilter(gfx->gfx++, G_TF_BILERP);
            }
            coords_endView();
        }
    }
}

void gctransitionDll_startMapStyle(Struct_gctransitionDll *arg0) {
    TransitionInfo_gctransitionDll *info;

    info = gctransitionDll_findStyle(gctransitionDll_findMapStyle(map_getCurrent())->unk2);
    gctransitionDll_setState(arg0, info->state, info);
}

s32 gctransitionDll_isIdle(Struct_gctransitionDll *arg0) {
    return arg0->state == 1;
}

s32 gctransitionDll_isActive(Struct_gctransitionDll *arg0) {
    return arg0->state != 1;
}

int gctransitionDll_isBlocking(Struct_gctransitionDll *arg0) {
    return arg0->state == 4 || (arg0->state == 2 && arg0->unk4 < 2) || arg0->state == 6 || arg0->state == 9 || (arg0->state == 7 && arg0->unk4 < 2);
}

void glzone_setTransitionState(Struct_gctransitionDll *arg0) {
    gctransitionDll_setState(arg0, 1, NULL);
}

void comusic_applyMapStyle(Struct_gctransitionDll *arg0) {
    TransitionInfo_gctransitionDll *info;

    info = gctransitionDll_findStyle(gctransitionDll_findMapStyle(map_getCurrent())->unk3);
    gctransitionDll_setState(arg0, info->state, info);
}

void gctransitionDll_startStyle(Struct_gctransitionDll *arg0, s32 index) {
    gctransitionDll_setState(arg0, D_80800EA4_gctransitionDll[index].state, &D_80800EA4_gctransitionDll[index]);
}

void gctransitionDll_initInstance(Struct_gctransitionDll *arg0, s32 arg1) {
    arg0->info.uid = 0;
    arg0->modelId = 0;
    arg0->unk0 = arg1;
    arg0->state = 0;
    arg0->rotation = 0.0f;
    arg0->unk1D = asset_isInflateEnabled();
    gctransitionDll_setState(arg0, 1, NULL);
}

void gctransitionDll_update(Struct_gctransitionDll *arg0) {
    f32 dt;

    if (arg0->unk1D) {
        dt = _glintrosyncDll_getTimeDelta();
    } else {
        dt = time_getDelta();
    }
    if (arg0->info.uid != 0) {
        if (arg0->anctrl != NULL) {
            anctrl_update(arg0->anctrl);
            if (arg0->state == 5) {
                switch (arg0->frame) {
                    case 1:
                        func_80090684(1);
                        map_setUpdateEnabled(0);
                        break;
                    case 2:
                        func_800EA34C(0);
                        break;
                    case 4:
                        osViBlack(0);
                        break;
                    default:
                        arg0->timer += dt;
                        break;
                    case 0:
                    case 3:
                        break;
                }
            } else {
                switch (arg0->frame) {
                    case 0:
                    case 1:
                        break;
                    default:
                        arg0->timer += dt;
                        break;
                    case 2:
                        func_800EA34C(0);
                        break;
                }
            }
        } else {
            arg0->timer += dt;
        }
        if (arg0->timer > arg0->info.duration || (arg0->anctrl != NULL && anctrl_isStopped(arg0->anctrl))) {
            arg0->timer = arg0->info.duration;
            if (arg0->state == 5 || arg0->state == 6) {
                arg0->rotation -= 90.0f;
                if (arg0->rotation < -360.0f) {
                    arg0->rotation += 360.0f;
                }
                if (arg0->rotation > 360.0f) {
                    arg0->rotation -= 360.0f;
                }
            }
            gctransitionDll_setState(arg0, arg0->info.nextState, NULL);
            if (arg0->anctrl != NULL) {
                map_update();
            }
        }
        arg0->frame++;
    }
}
