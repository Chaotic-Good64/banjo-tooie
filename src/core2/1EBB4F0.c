#define MERGE_OWN_func_800A8AF0
#include "core2/1EBB4F0.h"
f32 map_getViewportAspectRatio(s32);

typedef struct {
    s16 unk0;
    s16 unk2;
    s32 unk4[3]; // environment colour
    s32 unk10[3]; // primitive colour
    s16 unk1C; // alpha
    u8 unk1E;
    u8 unk1F;
    u8 unk20;
    u8 unk21;
    u8 unk22;
    u8 unk23;
    s32 unk24;
    f32 unk28;
    f32 unk2C[2]; // scale
    f32 unk34;
    MtxF unk38;
    void (*unk78)(s32);
    s32 unk7C;
    s32 unk80;
    ImageStruct *unk84;
}D_8012D470UNK;

extern D_8012D470UNK D_8012D470;
void draw_resetImageSettings(void);
void gfx_clearCullSegment(GraphicsBuffers *, D_8012D470UNK *);
void draw_setRenderStyle(GraphicsBuffers *, ImageStruct *);
void mlMtx_setTranslation(f32, f32, f32);
s32 draw_isImageVisible(ImageStruct *, f32 *, f32, f32, f32 *);
f32 coords_getScale(void);
f32 coords_getPointDepth(f32 *, f32 *);
void ml_setScale(MtxF *, f32, f32, f32);
void draw_drawImage2DFrame(GraphicsBuffers *, s32, s32 *, s32);
extern Gfx D_801231B0[];

// Works out where to draw an image in the world. Returns FALSE if it is too far away or too small to see.
s32 draw_isImageVisible(ImageStruct *image, f32 *position, f32 scaleX, f32 scaleY, f32 *drawPosition) {
    f32 distance;
    f32 size;
    f32 height;
    f32 maxDistance;
    f32 fadeStart;

    maxDistance = coords_getScale() * D_8012D470.unk24;
    distance = coords_getPointDepth(position, drawPosition);
    ml_vec3f_copy(drawPosition, position);
    if (distance < 0.0f || maxDistance < distance) {
        return FALSE;
    }
    if (D_8012D470.unk21 == 0 && D_8012D470.unk24 == 20000) {
        size = image->unk4 * scaleX;
        height = image->unk6 * scaleY;
        if (size < height) {
            size = height;
        }
        if (maxDistance * 0.15f < distance && size / distance < 0.1f) {
            return FALSE;
        }
    }
    if (D_8012D470.unk80 == 0 && D_8012D470.unk78 != NULL) {
        D_8012D470.unk78(D_8012D470.unk7C);
    }
    if (D_8012D470.unk22) {
        // fade out over the last 500 units
        fadeStart = maxDistance - 500.0f;
        if (fadeStart < distance) {
            D_8012D470.unk1C = D_8012D470.unk1C * (s32)((1.0f - (distance - fadeStart) / 500.0f) * 256.0f) / 256;
        }
    }
    return TRUE;
}

// Sets the render mode and the colours for the next image.
void draw_setRenderStyle(GraphicsBuffers *arg0, ImageStruct *arg1) {
    Gfx *gfx = arg0->gfx;

    gSPDisplayList(gfx++, OS_K0_TO_PHYSICAL(D_801231B0));
    if (D_8012D470.unk1F == 0) {
        gDPSetColorDither(gfx++, G_CD_DISABLE);
    }
    gDPSetPrimColor(gfx++, 0, 0, D_8012D470.unk10[0], D_8012D470.unk10[1], D_8012D470.unk10[2], D_8012D470.unk1C);
    gDPSetEnvColor(gfx++, D_8012D470.unk4[0], D_8012D470.unk4[1], D_8012D470.unk4[2], 0xFF);
    if (D_8012D470.unk1E > 0 && D_8012D470.unk1E < 5) {
        gSPSetGeometryMode(gfx++, G_ZBUFFER);
        switch (D_8012D470.unk1E) {
            case 1:
                gDPSetRenderMode(gfx++, G_RM_ZB_XLU_SURF, G_RM_ZB_XLU_SURF2);
                break;
            case 2:
                gDPSetRenderMode(gfx++, G_RM_XLU_SURF | Z_CMP, G_RM_XLU_SURF2 | Z_CMP);
                break;
            case 3:
                gDPSetRenderMode(gfx++, G_RM_ZB_XLU_SURF | Z_UPD, G_RM_ZB_XLU_SURF2 | Z_UPD);
                D_8012D470.unk20 = 0x80;
                break;
            case 4:
                gDPSetRenderMode(gfx++, G_RM_ZB_CLD_SURF | Z_UPD, G_RM_ZB_CLD_SURF2 | Z_UPD);
                break;
        }
    } else if (D_8012D470.unk1E == 5) {
        gDPSetRenderMode(gfx++, G_RM_CLD_SURF, G_RM_CLD_SURF2);
    } else {
        gDPSetRenderMode(gfx++, G_RM_XLU_SURF, G_RM_XLU_SURF2);
    }
    if (D_8012D470.unk20) {
        gDPSetAlphaCompare(gfx++, G_AC_THRESHOLD);
        gDPSetBlendColor(gfx++, 0, 0, 0, D_8012D470.unk20);
    }
    arg0->gfx = gfx;
}

// Scales the next image if its size or scale was changed.
void draw_applyImageScale(GraphicsBuffers *gfx, ImageStruct *arg1) {
    if ((arg1->unk4 != D_8012D470.unk0 && D_8012D470.unk0 != 0) || (arg1->unk6 != D_8012D470.unk2 && D_8012D470.unk2 != 0)
        || D_8012D470.unk2C[0] != 1.0f || D_8012D470.unk2C[1] != 1.0f) {
        ml_setScale(&D_8012D470.unk38, D_8012D470.unk2C[0] * D_8012D470.unk0 / arg1->unk4, D_8012D470.unk2C[1] * D_8012D470.unk2 / arg1->unk6, 1.0f);
        guMtxF2L(&D_8012D470.unk38, gfx->mtx);
        gSPMatrix(gfx->gfx++, gfx->mtx, G_MTX_PUSH | G_MTX_MUL | G_MTX_MODELVIEW);
        gfx->mtx++;
    }
}

void draw_loadImageFrame(GraphicsBuffers *gfx, ImageStruct *arg1, s32 arg2)
{
  s16 *p;
  Gfx *new_var;
  gSPSegment(gfx->gfx++, 0x02, osVirtualToPhysical(image_getDisplayList(arg1)));
  gSPSegment(gfx->gfx++, 0x01, osVirtualToPhysical(image_getPalette(arg1)));
  p = image_getFrame(arg1, arg2);
  new_var = image_getTexture(arg1);
  new_var += p[2];
  gSPDisplayList(gfx->gfx++, osVirtualToPhysical(new_var));
}

void draw_popImageScale(GraphicsBuffers *arg0, ImageStruct *arg1) {
    Gfx *temp;
    if (((arg1->unk4 != D_8012D470.unk0) && (D_8012D470.unk0 != 0)) ||
        ((arg1->unk6 != D_8012D470.unk2) && (D_8012D470.unk2 != 0)) ||
        (D_8012D470.unk2C[0] != 1.0f) || (D_8012D470.unk2C[1] != 1.0f)) {
        temp = arg0->gfx++;
        temp->words.w0 = 0xD8380002; temp->words.w1 = 0x40;
    }
}

void draw_resetRenderState(GraphicsBuffers *arg0, s32 arg1) {
    Gfx *temp;
    if ((u8)D_8012D470.unk1F == 0 || (u8)D_8012D470.unk20 != 0) {
        temp = arg0->gfx;
        arg0->gfx = temp + 1;
        temp->words.w0 = 0xE7000000; temp->words.w1 = 0;
        if ((u8)D_8012D470.unk1F == 0) {
            temp = arg0->gfx;
            arg0->gfx = temp + 1;
            temp->words.w0 = 0xE3001801; temp->words.w1 = 0;
        }
        if ((u8)D_8012D470.unk20 != 0) {
            temp = arg0->gfx;
            arg0->gfx = temp + 1;
            temp->words.w0 = 0xE2001E01; temp->words.w1 = 0;
        }
    }
    gfx_clearCullSegment(arg0, &D_8012D470);
    draw_resetImageSettings();
}

// Puts all image settings back to their defaults.
void draw_resetImageSettings(void) {
    D_8012D470.unk0 = D_8012D470.unk2 = 0;
    D_8012D470.unk4[0] = D_8012D470.unk4[1] = D_8012D470.unk4[2] = 0;
    D_8012D470.unk1E = D_8012D470.unk21 = D_8012D470.unk20 = D_8012D470.unk22 = D_8012D470.unk23 = 0;
    D_8012D470.unk1C = D_8012D470.unk1F = 0xFF;
    D_8012D470.unk10[1] = D_8012D470.unk10[2] = D_8012D470.unk1C;
    D_8012D470.unk10[0] = D_8012D470.unk10[1];
    D_8012D470.unk7C = 0;
    D_8012D470.unk78 = NULL;
    D_8012D470.unk24 = 20000;
    D_8012D470.unk28 = 0.0f;
    D_8012D470.unk2C[0] = D_8012D470.unk2C[1] = 1.0f;
    D_8012D470.unk34 = -10.0f;
}

void draw_setAlphaCompare(s32 arg0) {
    D_8012D470.unk20 = arg0;
}

void draw_setEnvironmentColor(s32 arg0, s32 arg1, s32 arg2)
{
    ml_vec3i_set(D_8012D470.unk4, arg0, arg1, arg2);
}

void draw_setGrayscaleColor(s32 arg0) {
    draw_setPrimitiveColor(arg0, arg0, arg0);
}

void draw_setMaxDistance(s32 arg0) {
    D_8012D470.unk24 = arg0;
}

void func_800E24A8(f32 arg0) {
    D_8012D470.unk34 = arg0;
}

void draw_setColorDither(s32 arg0)
{
    D_8012D470.unk1F = arg0;
}

void draw_setDistanceFade(s32 arg0) {
    D_8012D470.unk22 = arg0;
}

void draw_setAspectCorrectionEnabled(s32 arg0) {
    D_8012D470.unk23 = arg0;
}

void draw_setDistanceCheck(s32 arg0) {
    D_8012D470.unk21 = arg0;
}

void draw_setDrawCallback(s32 arg0, s32 arg1) {
    D_8012D470.unk78 = (void (*)(s32))arg0;
    D_8012D470.unk7C = arg1;
}

void draw_setPrimitiveColor(s32 arg0, s32 arg1, s32 arg2) {
    ml_vec3i_set(D_8012D470.unk10, arg0, arg1, arg2);
}

void draw_setRotation(f32 arg0) {
    D_8012D470.unk28 = arg0;
}

void draw_setScale(f32 arg0) {
    D_8012D470.unk2C[0] = D_8012D470.unk2C[1] = arg0;
}

void draw_setScaleXY(f32 arg0, f32 arg1) {
    D_8012D470.unk2C[0] = arg0;
    D_8012D470.unk2C[1] = arg1;
}

void draw_setImageSize(s32 arg0, s32 arg1) {
    D_8012D470.unk0 = arg0;
    D_8012D470.unk2 = arg1;
}

void draw_setAlpha(s32 arg0) {
    D_8012D470.unk1C = arg0;
}

void draw_setRenderMode(u32 arg0) {
    D_8012D470.unk1E = arg0;
}

extern ImageStruct *D_8012D4F0;

void draw_setImageRenderState(GraphicsBuffers *gfx, ImageStruct *arg1) {
    draw_setRenderStyle(gfx, arg1);
    gSPSegment(gfx->gfx++, 0x02, osVirtualToPhysical(image_getDisplayList(arg1)));
    gSPSegment(gfx->gfx++, 0x01, osVirtualToPhysical(image_getPalette(arg1)));
    D_8012D4F0 = arg1;
}

void draw_drawImageFrame(GraphicsBuffers *gfx, s32 frame, s32 alpha) {
    s16 *sp2C;
    Gfx *dl;

    if (alpha != D_8012D470.unk1C) {
        D_8012D470.unk1C = alpha;
        gDPSetPrimColor(gfx->gfx++, 0, 0, D_8012D470.unk10[0], D_8012D470.unk10[1], D_8012D470.unk10[2], D_8012D470.unk1C);
    }
    draw_applyImageScale(gfx, D_8012D470.unk80);
    sp2C = image_getFrame(D_8012D470.unk80, frame);
    dl = (Gfx *)image_getTexture(D_8012D470.unk80);
    dl += sp2C[2];
    gSPDisplayList(gfx->gfx++, osVirtualToPhysical(dl));
    draw_popImageScale(gfx, D_8012D470.unk80);
}

s32 draw_drawImageAtPosition(GraphicsBuffers *gfx, s32 arg1, s32 arg2, f32 *arg3, f32 *arg4, s32 arg5) {
    f32 sp54;
    f32 sp50;
    f32 sp4C;
    f32 sp40[3];

    if (arg4 != NULL) {
        sp54 = arg4[0];
        sp50 = arg4[1];
        sp4C = arg4[2];
    } else {
        sp54 = sp50 = sp4C = 1.0f;
    }
    if (!draw_isImageVisible(D_8012D4F0, arg3, sp54, sp50, sp40)) {
        return 0;
    }
    mlMtxSet(coords_getModelViewMatrix());
    if (D_8012D470.unk28 != 0.0f) {
        mlMtxRotRoll(D_8012D470.unk28);
    }
    mlMtx_setTranslation(sp40[0], sp40[1], sp40[2]);
    if (arg4 != NULL || arg2) {
        mlMtxScale_xyz(arg2 ? -sp54 : sp54, sp50, sp4C);
    }
    mlMtxApply(gfx->mtx);
    gSPMatrix(gfx->gfx++, gfx->mtx++, G_MTX_PUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    draw_drawImageFrame(gfx, arg1, arg5);
    gSPPopMatrix(gfx->gfx++, G_MTX_MODELVIEW);
    return 1;
}

s32 draw_drawRotatedImageAtPosition(GraphicsBuffers *gfx, s32 arg1, s32 arg2, f32 *arg3, f32 *arg4, f32 *arg5, s32 arg6) {
    f32 sp4C;
    f32 sp48;
    f32 sp44;
    f32 sp38[3];

    if (arg5 != NULL) {
        sp4C = arg5[0];
        sp48 = arg5[1];
        sp44 = arg5[2];
    } else {
        sp4C = sp48 = sp44 = 1.0f;
    }
    if (!draw_isImageVisible(D_8012D4F0, arg3, sp4C, sp48, sp38)) {
        return 0;
    }
    func_80019CD4();
    mlMtx_setTranslation(sp38[0], sp38[1], sp38[2]);
    if (arg4 != NULL) {
        mlMtxRotatePYR(arg4[0], arg4[1], arg4[2]);
    }
    if (arg5 != NULL || arg2) {
        mlMtxScale_xyz(arg2 ? -sp4C : sp4C, sp48, sp44);
    }
    mlMtxApply(gfx->mtx);
    gSPMatrix(gfx->gfx++, gfx->mtx++, G_MTX_PUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    draw_drawImageFrame(gfx, arg1, arg6);
    gSPPopMatrix(gfx->gfx++, G_MTX_MODELVIEW);
    return 1;
}

void draw_finishImage(GraphicsBuffers* arg0) {
    draw_resetRenderState(arg0, D_8012D470.unk80);
    D_8012D470.unk80 = 0;
}


void draw_prepareImageFrame(GraphicsBuffers *arg0, s32 arg1, s32 arg2) {
    draw_setRenderStyle(arg0, arg1);
    draw_applyImageScale(arg0, arg1);
    draw_loadImageFrame(arg0, arg1, arg2);
    draw_popImageScale(arg0, arg1);
    draw_resetRenderState(arg0, arg1);
}

void draw_drawScaledImageAtPosition(GraphicsBuffers *gfx, ImageStruct *arg1, s32 frame, s32 mirrored, f32 *position, f32 *scale) {
    f32 sp54;
    f32 sp50;
    f32 sp4C;
    f32 sp40[3];

    if (scale != NULL) {
        sp54 = scale[0];
        sp50 = scale[1];
        sp4C = scale[2];
    } else {
        sp54 = sp50 = sp4C = 1.0f;
    }
    if (!draw_isImageVisible(arg1, position, sp54, sp50, sp40)) {
        draw_resetImageSettings();
        return;
    }
    draw_setRenderStyle(gfx, arg1);
    mlMtxSet(coords_getModelViewMatrix());
    if (D_8012D470.unk28 != 0.0f) {
        mlMtxRotRoll(D_8012D470.unk28);
    }
    mlMtx_setTranslation(sp40[0], sp40[1], sp40[2]);
    if (scale != NULL || mirrored) {
        mlMtxScale_xyz(mirrored ? -sp54 : sp54, sp50, sp4C);
    }
    mlMtxApply(gfx->mtx);
    gSPMatrix(gfx->gfx++, gfx->mtx++, G_MTX_PUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    draw_applyImageScale(gfx, arg1);
    draw_loadImageFrame(gfx, arg1, frame);
    draw_popImageScale(gfx, arg1);
    gSPPopMatrix(gfx->gfx++, G_MTX_MODELVIEW);
    draw_resetRenderState(gfx, arg1);
}

void draw_drawRotatedImage(GraphicsBuffers *gfx, ImageStruct *arg1, s32 frame, s32 mirrored, f32 *position, f32 *rotation, f32 *scale) {
    f32 sp4C;
    f32 sp48;
    f32 sp44;
    f32 sp38[3];

    if (scale != NULL) {
        sp4C = scale[0];
        sp48 = scale[1];
        sp44 = scale[2];
    } else {
        sp4C = sp48 = sp44 = 1.0f;
    }
    if (!draw_isImageVisible(arg1, position, sp4C, sp48, sp38)) {
        draw_resetImageSettings();
        return;
    }
    draw_setRenderStyle(gfx, arg1);
    func_80019CD4();
    mlMtx_setTranslation(sp38[0], sp38[1], sp38[2]);
    if (rotation != NULL) {
        mlMtxRotatePYR(rotation[0], rotation[1], rotation[2]);
    }
    if (scale != NULL || mirrored) {
        mlMtxScale_xyz(mirrored ? -sp4C : sp4C, sp48, sp44);
    }
    mlMtxApply(gfx->mtx);
    gSPMatrix(gfx->gfx++, gfx->mtx++, G_MTX_PUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    draw_applyImageScale(gfx, arg1);
    draw_loadImageFrame(gfx, arg1, frame);
    draw_popImageScale(gfx, arg1);
    gSPPopMatrix(gfx->gfx++, G_MTX_MODELVIEW);
    draw_resetRenderState(gfx, arg1);
}


f32 draw_getScale(void) {
    f32 var_f2;

    var_f2 = D_8012D470.unk2C[0];
    if ((u8) D_8012D470.unk23 != 0) {
        var_f2 *= 1.3333334f / map_getViewportAspectRatio(map_getActiveViewport());
    }
    return var_f2;
}

void draw_drawImage2D(GraphicsBuffers *gfx, ImageStruct *image, s32 frame, s32 *coords) {
    f32 position[3];
    f32 scaleX;
    f32 scaleY;
    s32 width;
    s32 height;
    f32 scale;

    coords_initOrthoProjection(gfx, 0);
    draw_setRenderStyle(gfx, image);
    width = D_8012D470.unk0 != 0 ? D_8012D470.unk0 : image->unk8 * 4;
    height = D_8012D470.unk2 != 0 ? D_8012D470.unk2 : image->unkA * 4;
    scaleX = (scale = draw_getScale()) * width / image->unk8;
    scaleY = D_8012D470.unk2C[1] * height / image->unkA;
    ml_vec3f_assign_value(position, coords[0] - 608, 456 - coords[1], D_8012D470.unk34);
    func_80019CD4();
    mlMtx_setTranslation(position[0], position[1], position[2]);
    if (D_8012D470.unk28 != 0.0f) {
        mlMtxRotRoll(D_8012D470.unk28);
    }
    if (width != image->unk4 || height != image->unk6 || scale != 1.0f || D_8012D470.unk2C[1] != 1.0f) {
        mlMtxScale_xyz((f32)scaleX * image->unk8 / image->unk4, (f32)scaleY * image->unkA / image->unk6, 1.0f);
    }
    mlMtxApply(gfx->mtx);
    gSPMatrix(gfx->gfx++, gfx->mtx, G_MTX_PUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    gfx->mtx++;
    draw_loadImageFrame(gfx, image, frame);
    gSPPopMatrix(gfx->gfx++, G_MTX_MODELVIEW);
    draw_resetRenderState(gfx, image);
    coords_applyProjection(gfx);
}

void draw_2D_Image(GraphicsBuffers* arg0, ImageStruct* arg1, s32 frameToUse, s32* arg3)
{
    s32 pad;
    s32 coords[2];
    f32 temp_f0;
    s32 var_a0;
    s32 var_v1;
    s16* temp_v0;

    temp_v0 = image_getFrame(arg1, frameToUse);
    if ((temp_v0[0] == 0) && (temp_v0[1] == 0))
    {
        temp_f0 = draw_getScale();
        if (D_8012D470.unk0 != 0)
        {
            var_a0 = D_8012D470.unk0; //Width
        }
        else
        {
            var_a0 = arg1->unk8 * 4;
        }
        if (D_8012D470.unk2 != 0)
        {
            var_v1 = D_8012D470.unk2; //Height
        }
        else
        {
            var_v1 = arg1->unkA * 4;
        }
        coords[0] = (arg3[0] - ((temp_f0 * var_a0) / 2));
        coords[1] = (arg3[1] - ((D_8012D470.unk2C[1] * var_v1) / 2));
    }
    else
    {
        coords[0] = arg3[0];
        coords[1] = arg3[1];
    }
    draw_drawImage2D(arg0, arg1, frameToUse, coords);
}

extern ImageStruct *D_8012D4F4;

void draw_prepareImage(GraphicsBuffers *gfx, ImageStruct *arg1) {
    draw_setRenderStyle(gfx, arg1);
    gSPSegment(gfx->gfx++, 0x02, osVirtualToPhysical(image_getDisplayList(arg1)));
    gSPSegment(gfx->gfx++, 0x01, osVirtualToPhysical(image_getPalette(arg1)));
    D_8012D4F4 = arg1;
    coords_initOrthoProjection(gfx, 0);
}

// Draws one frame of the image that draw_prepareImage prepared.
void draw_drawImage2DFrame(GraphicsBuffers *gfx, s32 frame, s32 *coords, s32 alpha) {
    s16 *frameInfo;
    f32 position[3];
    f32 scaleX;
    f32 scaleY;
    s32 width;
    s32 height;
    Gfx *dl;

    frameInfo = image_getFrame(D_8012D470.unk84, frame);
    if (alpha != D_8012D470.unk1C) {
        D_8012D470.unk1C = alpha;
        gDPSetPrimColor(gfx->gfx++, 0, 0, D_8012D470.unk10[0], D_8012D470.unk10[1], D_8012D470.unk10[2], D_8012D470.unk1C);
    }
    width = D_8012D470.unk0 != 0 ? D_8012D470.unk0 : D_8012D470.unk84->unk8 * 4;
    height = D_8012D470.unk2 != 0 ? D_8012D470.unk2 : D_8012D470.unk84->unkA * 4;
    scaleX = D_8012D470.unk2C[0] * width / D_8012D470.unk84->unk8;
    scaleY = D_8012D470.unk2C[1] * height / D_8012D470.unk84->unkA;
    ml_vec3f_assign_value(position, coords[0] - 608 + frameInfo[0] * scaleX, 456 - coords[1] - frameInfo[1] * scaleY, -10.0f);
    func_80019CD4();
    mlMtx_setTranslation(position[0], position[1], position[2]);
    if (D_8012D470.unk28 != 0.0f) {
        mlMtxRotRoll(D_8012D470.unk28);
    }
    if (width != D_8012D470.unk84->unk4 || height != D_8012D470.unk84->unk6 || D_8012D470.unk2C[0] != 1.0f || D_8012D470.unk2C[1] != 1.0f) {
        mlMtxScale_xyz((f32)scaleX * D_8012D470.unk84->unk8 / D_8012D470.unk84->unk4, (f32)scaleY * D_8012D470.unk84->unkA / D_8012D470.unk84->unk6, 1.0f);
    }
    mlMtxApply(gfx->mtx);
    gSPMatrix(gfx->gfx++, gfx->mtx, G_MTX_PUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    gfx->mtx++;
    dl = image_getTexture(D_8012D470.unk84);
    dl += frameInfo[2];
    gSPDisplayList(gfx->gfx++, osVirtualToPhysical(dl));
    gSPPopMatrix(gfx->gfx++, G_MTX_MODELVIEW);
}

// Same as draw_drawImage2DFrame, but the coordinates are the centre of the image.
void draw_drawImageCentered(GraphicsBuffers *gfx, s32 frame, s32 *center, s32 alpha) {
    s32 width;
    s32 height;
    s32 coords[2];

    width = D_8012D470.unk0 != 0 ? D_8012D470.unk0 : D_8012D470.unk84->unk8 * 4;
    height = D_8012D470.unk2 != 0 ? D_8012D470.unk2 : D_8012D470.unk84->unkA * 4;
    coords[0] = center[0] - width / 2;
    coords[1] = center[1] - height / 2;
    draw_drawImage2DFrame(gfx, frame, coords, alpha);
}

void draw_finishImage2D(GraphicsBuffers* arg0) {
    draw_resetRenderState(arg0, D_8012D470.unk84);
    D_8012D470.unk84 = 0;
    coords_applyProjection(arg0);
}