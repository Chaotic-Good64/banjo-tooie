#include "common.h"

s32 _scinfobar_getCount(s32);
s32 _scinfobar_getTotalValue(s32);
s32 _scinfobar_getStyle(s32);
void *asset_load(s32 a0);
void draw_setPrimitiveColor(s32, s32, s32);
void draw_setScale(f32);
void draw_2D_Image(s32, s32, s32, s32 *);
s32 _scinfobar_getAnimatedValue(s32);
f32 _scinfobar_getSize(s32);
s32 meter_getAirCount(void);
void draw_setAlpha(s32);

void sccustom_banjo_drawMeter(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 image;
    s32 extent;
    f32 scale;
    s32 filled;
    s32 count;
    s32 style;
    s32 fade;
    s32 alpha;
    s32 offset;
    s32 fullOffset;
    s32 position[2];
    s32 i;

    image = (s32)asset_load(0xB4D);
    extent = _scinfobar_getAnimatedValue(arg1);
    scale = _scinfobar_getSize(arg1);
    filled = _scinfobar_getCount(arg1);
    count = _scinfobar_getTotalValue(arg1);
    style = _scinfobar_getStyle(arg1);
    i = 0;
    fullOffset = (i * 0x14 + 0x28) * scale;
    if (extent < fullOffset) {
        fade = (1.0f - (f32)(fullOffset - extent) / (f32)fullOffset) * 256.0f;
    } else {
        fade = 0x100;
    }
    for (i = count - 1; i >= 0; i--) {
        offset = (i * 0x14 + 0x28) * scale;
        if (extent < offset) {
            offset = extent;
        }
        switch (style) {
            case 1:
                alpha = (filled - 1 == i) ? 0xFF : 0x78;
                break;
            case 2:
                alpha = 0x78;
                break;
            default:
                alpha = (i < filled) ? 0xFF : 0x78;
                break;
        }
        draw_setAlpha((alpha * fade) >> 8);
        draw_setScale(scale);
        position[0] = (arg2 + offset) * 4;
        position[1] = arg3 * 4;
        draw_2D_Image(arg0, image, 0, position);
    }
}

void sccustom_banjo_drawAir(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 sp84;
    s32 temp_s3;
    f32 temp_f20;
    s32 temp_s7;
    s32 count;
    s32 var_fp;
    s32 var_s0;
    s32 var_s2;
    s32 temp_v1;
    s32 sp5C[2];
    s32 i;

    sp84 = (s32) asset_load(0x9DA);
    temp_s3 = _scinfobar_getAnimatedValue(arg1);
    temp_f20 = _scinfobar_getSize(arg1);
    temp_s7 = meter_getAirCount();
    count = meter_getMaxAirCount();
    i = 0;
    temp_v1 = (i * 0x14 + 0x28) * temp_f20;
    if (temp_s3 < temp_v1) {
        var_fp = (1.0f - (f32) (temp_v1 - temp_s3) / (f32) temp_v1) * 256.0f;
    } else {
        var_fp = 0x100;
    }
    for (i = count - 1; i >= 0; i--) {
        var_s2 = (i * 0x14 + 0x28) * temp_f20;
        if (temp_s3 < var_s2) {
            var_s2 = temp_s3;
        }
        if (i < temp_s7) {
            draw_setPrimitiveColor(0x80, 0x80, 0xFF);
            var_s0 = 0xFF;
        } else {
            var_s0 = 0x78;
        }
        draw_setAlpha((var_s0 * var_fp) >> 8);
        draw_setScale(temp_f20);
        sp5C[0] = arg2 * 4;
        sp5C[1] = (arg3 + var_s2) * 4;
        draw_2D_Image(arg0, sp84, 0, sp5C);
    }
}

s32 sccustom_banjo_getMeterWidth(s32 index) {
    s32 count = _scinfobar_getTotalValue(index) - 1;

    f32 scale = _scinfobar_getSize(index);

    return (s32)((count * 20 + 40) * scale);
}

s32 sccustom_banjo_getAirWidth(s32 index) {
    s32 count = meter_getMaxAirCount() - 1;

    f32 scale = _scinfobar_getSize(index);

    return (s32)((count * 20 + 40) * scale);
}
