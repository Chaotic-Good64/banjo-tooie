#include "ba/backpack.h"

s32 func_8008CA74(PlayerState *self);

s32 babackpack_get_size(void) {
    return sizeof(BaBackpack);
}

void __babackpack_free(PlayerState *self) {
    anctrl_free(self->backpack->anctrl);
    self->backpack->anctrl = NULL;
}

void babackpack_initAnimation(PlayerState *self) {
    self->backpack->anctrl = anctrl_new(1);
    anctrl_setSmoothTransition(self->backpack->anctrl, 0);
    anctrl_setIndex(self->backpack->anctrl, 0x21);
    anctrl_setAnimTimer(self->backpack->anctrl, baanim_getTimer(self));
    anctrl_setPlaybackType(self->backpack->anctrl, 1);
    anctrl_setDuration(self->backpack->anctrl, 1000.0f);
    anctrl_start(self->backpack->anctrl);
    anctrl_updateAnimation(self->backpack->anctrl);
}

s32 babackpack_loadAsset(PlayerState *self) {
    if(self->backpack->unk0 != 0) {
        return asset_load(self->backpack->unk0);
    } else {
        return 0;
    }
}

void babackpack_initModel(PlayerState *self, s32 arg1, f32 scale) {
    s32 sp34;
    s32 sp30;
    s32 sp2C;
    
    self->backpack->scale = scale;
    player_setBackpackDrawEnabled(self, 1);
    if(self->backpack->unk4 == 0) {
        self->backpack->unk4 = refPoints_new();
    }

    if (self->backpack->unk0 == 0) {
        self->backpack->unk0 = arg1;
    }

    if (self->backpack->unk8 == 0) {
        sp2C = babackpack_loadAsset(self);
        if (modelbin_getVertexAnimationList(sp2C)) {
            self->backpack->unkA = 1;
        } else {
            self->backpack->unkA = 0;
        }
        sp34 = self->backpack->unkA + 1;
        self->backpack->unk8 = vtxList_createBuffers(sp2C, self->backpack->unk0, sp34, player_isLightingEnabled(self), 0, 0);
        self->backpack->unk9 = 0;
    }
}

s32 babackpack_getVertexList(PlayerState *self) {
    s32 tmp_v1 = self->backpack->unk8;
    if (tmp_v1) {
        tmp_v1 = vtxList_getVertexBuffer((s16)tmp_v1, self->backpack->unk9);
    } else {
        tmp_v1 = 0;
    }
    return tmp_v1;
}

void babackpack_prepareModel(PlayerState *self) {
    if (self->backpack->state == 7) {
        anctrl_setAnimTimer(self->backpack->anctrl, baanim_getTimer(self));
        anctrl_updateAnimation(self->backpack->anctrl);
        func_800DF41C(func_8008B4D4(self->backpack->anctrl));
        player_applyModelPartVisibility(self, self->backpack->unk0);
    } else if (self->backpack->unkA) {
        modelRender_setVertexList(babackpack_getVertexList(self));
    } else {
        func_800DF41C(func_8008CA74(self));
    }
}

void babackpack_draw(PlayerState *self, f32 *position, f32 *arg2, f32 arg3, f32 *arg4) {
    modelRender_setRefPoints(self->backpack->unk4);
    modelRender_setVertexList(babackpack_getVertexList(self));
    modelRender_setVertexColors(vtxList_getColorList(self->backpack->unk8));
    if (self->backpack->state == 7) {
        anctrl_setAnimTimer(self->backpack->anctrl, baanim_getTimer(self));
        anctrl_updateAnimation(self->backpack->anctrl);
        func_800DF41C(func_8008B4D4(self->backpack->anctrl));
        player_applyModelPartVisibility(self, self->backpack->unk0);
    } else {
        func_800DF41C(func_8008CA74(self));
    }
    modelRender_drawModel(position, arg2, self->backpack->scale, arg4, babackpack_loadAsset(self));
    if (self->backpack->unkA != 0) {
        self->backpack->unk9 ^= 1;
    }
}

s32 babackpack_get_state(PlayerState *self) {
    return self->backpack->state;
}

void babackpack_getRefPoint(PlayerState *self, s32 arg1, s32 arg2) {
    refPoints_getPosition(self->backpack->unk4, (s16) arg2, arg1);
}

void babackpack_getCarryPoint(PlayerState *self, s32 arg1, s32 arg2) {
    refPoints_getPosition(self->backpack->unk4, 4, arg1);
}


f32 babackpack_get_scale(PlayerState *self) {
    return self->backpack->scale;
}

void babackpack_hide(PlayerState *self) {
    babackpack_set_state(self, 0);
}

void babackpack_reset(PlayerState *self) {
    self->backpack->unk0 = 0;
    self->backpack->unk4 = 0;
    self->backpack->unk8 = 0;
    self->backpack->unk9 = 0;
    self->backpack->unkA = 0;
    self->backpack->scale = 1.0f;
    self->backpack->anctrl = NULL; 
    self->backpack->state = 0;
    babackpack_set_state(self, 1);
}

void babackpack_set_state(PlayerState *self, BaBackpackState state) {
    s16 sp2E;
    s16 sp2C;
    s32 tmp_v1;

    if (self->backpack->state == BA_BACKPACK_STATE_7_FREE) {
        __babackpack_free(self);
    }

    if ((self->backpack->state != 0) && (self->backpack->state != 1)
        && (state != 0) && (state != 1)
    ) {
        tmp_v1 = self->backpack->unk8;
        if (tmp_v1) {
            vtxList_markBuffersForFree((s16)tmp_v1);
        }
        self->backpack->unk8 = 0;
        self->backpack->unk0 = 0;
    }

    switch (state) {
        case 0:
            player_setBackpackDrawEnabled(self, 0);
            break;

        case 1:

            if (self->backpack->state == 1) {
                break;
            }

            player_setBackpackDrawEnabled(self, 0);

            if (self->backpack->unk4 != 0) {
                refPoints_free(self->backpack->unk4);
            }
            self->backpack->unk4 = NULL;

            tmp_v1 = self->backpack->unk8;
            if (tmp_v1) {
                vtxList_markBuffersForFree((s16)tmp_v1);
            }

            self->backpack->unk8 = 0;
            self->backpack->unk0 = 0;

            break;

        case 2:
            babackpack_initModel(self, 0x621, 1.0f);
            break;

        case 3:
            babackpack_initModel(self, 0x625, 0.1f);
            break;

        case 4:
            babackpack_initModel(self, 0x60A, 0.1f);
            break;

        case 5:
            babackpack_initModel(self, 0x61B, 0.1f);
            break;

        case 6:
            babackpack_initModel(self, 0x831, 0.1f);
            break;

        case 7:
            _bapreload_getTransformationModel(self, 0xB, &sp2E, &sp2C);
            babackpack_initAnimation(self);
            babackpack_initModel(self, sp2E, 1.0f);
            break;

        default:
            break;
    }
    self->backpack->state = state;
}
