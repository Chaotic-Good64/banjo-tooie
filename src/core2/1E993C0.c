#include "common.h"

void *asset_load();
s32 gspropprop_loadModel(s32);
void modelRender_swapMaxDrawDistance(f32);

void gspropprop_drawModel(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 assetId)
{
    s32 model = gspropprop_loadModel(assetId);
    modelRender_swapMaxDrawDistance((f32)cube_getDrawDistance());
    func_800DF470(1);
    func_800DF830(1);
    modelRender_clearAppendageVisibility();
    modelRender_setModelVariant(asset_getModelVariant(assetId) & 0xFF);
    modelRender_drawModel(arg1, arg2, arg3, 0, model);
}

s32 gspropprop_loadSprite();
void draw_setMaxDistance(s32);
void draw_setDistanceFade(s32);
void draw_setPrimitiveColor(s32, s32, s32);
s32 image_getFormat(s32);
void draw_setRenderMode(s32);
void draw_drawScaledImageAtPosition(s32, s32, s32, s32, s32, f32 *);
void ml_vec3f_assign_value(f32 *, f32, f32, f32);
void gspropprop_drawSprite(s32 arg0, s32 arg1, f32 scale, s32 assetId, s32 red, s32 green, s32 blue, s32 arg8, s32 arg9) {
    f32 position[3];
    s32 model;
    s32 mode;

    model = gspropprop_loadSprite(assetId);
    ml_vec3f_assign_value(position, scale, scale, scale);
    draw_setMaxDistance(cube_getDrawDistance());
    draw_setDistanceFade(1);
    draw_setPrimitiveColor(255 - (red << 4), 255 - (green << 4), 255 - (blue << 4));
    if ((image_getFormat(model) & 0xB00) != 0) {
        mode = 1;
    } else {
        mode = 3;
    }
    draw_setRenderMode(mode);
    draw_drawScaledImageAtPosition(arg0, model, arg9, arg8, arg1, position);
}

s32 gspropprop_loadModel(s32 assetId)
{
    return (s32)asset_load(assetId);
}

void gspropprop_getLoadedModel()
{
    asset_getLoaded();
}

void gspropprop_resetModelUse()
{
    func_800D62E4();
}

s32 gspropprop_loadSprite()
{
    return (s32) asset_load();
}

void func_800BFCB4(void) {
}

void func_800BFCBC(void) {
}

void func_800BFCC4(s32 arg0) {

}
