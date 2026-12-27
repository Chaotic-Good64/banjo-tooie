#include "common.h"

void string_IToA(char *, s32);
void string_setNull(char *);
extern char B_808003F0_sccustom_big[];

char *sccustom_big_getNumberText(s32 arg0) {
    string_setNull(B_808003F0_sccustom_big);
    string_IToA(B_808003F0_sccustom_big, _scinfobar_getCount(arg0));
    return B_808003F0_sccustom_big;
}

extern char B_80800400_sccustom_big[];

char *sccustom_big_getFractionText(s32 arg0, u8 arg1) {
    string_setNull(B_80800400_sccustom_big);
    string_IToA(B_80800400_sccustom_big, _scinfobar_getCount(arg0));
    string_concatChar(B_80800400_sccustom_big, arg1);
    string_IToA(B_80800400_sccustom_big, _scinfobar_getTotalValue(arg0));
    return B_80800400_sccustom_big;
}

void graphics_resetTextParams(void);
void graphics_setTextFont(s32 Font);
void graphics_setTextPattern(s32 pattern);
s32 string_length(char*);
void graphics_setTextAlpha(s32 Transparency);
void graphics_startTextDraw(Gfx **);
void graphics_drawChar(Gfx **, s32, s32, char);
void graphics_stopTextDraw(Gfx **);
f32 _scinfobar_getSize(s32);

void sccustom_big_drawText(Gfx **arg0, s32 arg1, s32 arg2, s32 arg3, u8 *arg4) {
    s32 i;
    s32 last;
    s32 side;
    s32 alpha;
    s32 raw;
    f32 scale;
    f32 pos;
    f32 progress;
    f32 width;
    f32 x;
    u8 chr;

    raw = _scinfobar_getAnimatedValue(arg1);
    scale = _scinfobar_getSize(arg1);
    side = _scinfobar_getSide(arg1);
    graphics_resetTextParams();
    graphics_setTextFont(1);
    graphics_setTextPattern(0xC26);
    pos = raw;
    width = 24.0f * scale + 8.0f;
    alpha = (pos < width) ? (s32) ((1.0f - (width - pos) / width) * 255.0f) : 0xFF;
    last = string_length(arg4) - 1;
    graphics_setTextAlpha(alpha);
    graphics_startTextDraw(arg0);
    for (i = last; i >= 0; i--) {
        x = width;
        x += 16.0f * i;
        if (pos < x) {
            x = pos;
        }
        if (side == 2) {
            x = -x;
            chr = arg4[last - i];
        } else {
            chr = arg4[i];
        }
        graphics_drawChar(arg0, arg2 + x, arg3, chr);
    }
    graphics_stopTextDraw(arg0);
}


void sccustom_big_drawCounter(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    sccustom_big_drawText(arg0, arg1, arg2, arg3, sccustom_big_getNumberText(arg1));
}


void sccustom_big_drawFraction(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    sccustom_big_drawText(arg0, arg1, arg2, arg3, sccustom_big_getFractionText(arg1, 0x2F));
}

s32 sccustom_big_getTextWidth(s32 arg0, s8 *arg1)
{
  s32 sp1C;
  f32 temp_f0;
  s32 var_v1;
  int new_var;
  sp1C = string_length(arg1);
  temp_f0 = _scinfobar_getSize(arg0);
  var_v1 = sp1C;
  if (var_v1 < 2)
  {
    var_v1 = 2;
  }
  new_var = var_v1 - 1;
  var_v1 = new_var;
  return (s32) (((24.0f * temp_f0) + 8.0f) + (16.0f * ((f32) var_v1)));
}


void sccustom_big_measureCounter(s32 arg0) {
    sccustom_big_getTextWidth(arg0, sccustom_big_getNumberText(arg0));
}

void sccustom_big_measureFraction(s32 arg0) {
    sccustom_big_getTextWidth(arg0, sccustom_big_getFractionText(arg0, 0x2F));
}
