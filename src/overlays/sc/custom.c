#include "common.h"

s32 _scinfobar_getAnimatedValue(s32);
s32 _scinfobar_getSide(s32);
s32 _scinfobar_getState(s32);
f32 _scinfobar_getSize(s32);
s32 string_length(char *);
s32 func_8001211C(void);
void graphics_drawChar(Gfx **, s32, s32, u8);
void graphics_resetTextParams(void);
void graphics_setTextAlpha(s32);
void graphics_setTextColors(u8, u8, u8);
void graphics_startTextDraw(Gfx **);
void graphics_stopTextDraw(Gfx **);

void sccustom_drawAnimatedText(Gfx **gfx, s32 arg1, s32 x, s32 y, u8 *text) {
    f32 offset;
    f32 end;
    f32 current;
    s32 time;
    s32 last;
    s32 i;
    s32 color;
    s32 wave;
    s32 side;
    f32 scale;
    s32 alpha;
    u8 letter;

    time = _scinfobar_getAnimatedValue(arg1);
    scale = _scinfobar_getSize(arg1);
    side = _scinfobar_getSide(arg1);
    graphics_resetTextParams();
    switch (_scinfobar_getState(arg1)) {
    case 0:
        break;
    case 1:
        graphics_setTextColors(0x80, 0x80, 0x80);
        break;
    case 2:
        color = func_8001211C() << 5;
        wave = color & 0x1FF;
        if ((color & 0x1FF) >= 0x100) {
            wave = 0x200 - (color & 0x1FF);
        }
        wave = wave * 0.5f;
        color = wave + 0x7F;
        graphics_setTextColors(color, color, color);
        break;
    }
    end = (24.0f * scale) + 4.0f;
    current = time;
    if (current < end) {
        alpha = (1.0f - ((end - current) / end)) * 255.0f;
    } else {
        alpha = 0xFF;
    }
    last = string_length(text) - 1;
    graphics_setTextAlpha(alpha);
    graphics_startTextDraw(gfx);
    for (i = last; i >= 0; i--) {
        offset = end;
        offset += 8.0f * i;
        if (current < offset) {
            offset = current;
        }
        if (side == 2) {
            offset = -offset;
            letter = text[last - i];
        } else {
            letter = text[i];
        }
        graphics_drawChar(gfx, x + offset, y, letter);
    }
    graphics_stopTextDraw(gfx);
}

s32 _scinfobar_getAnimatedValue(s32);
s32 _scinfobar_getSide(s32);
s32 _scinfobar_getState(s32);
f32 _scinfobar_getSize(s32);
s32 string_length(char *);
s32 func_8001211C(void);
void graphics_drawChar(Gfx **, s32, s32, u8);
void graphics_resetTextParams(void);
void graphics_setTextAlpha(s32);
void graphics_setTextColors(u8, u8, u8);
void graphics_startTextDraw(Gfx **);
void graphics_stopTextDraw(Gfx **);

void sccustom_drawWideText(Gfx **gfx, s32 arg1, s32 x, s32 y, u8 *text) {
    f32 offset;
    f32 end;
    f32 current;
    s32 time;
    s32 last;
    s32 i;
    s32 color;
    s32 wave;
    s32 side;
    f32 scale;
    s32 alpha;
    u8 letter;

    time = _scinfobar_getAnimatedValue(arg1);
    scale = _scinfobar_getSize(arg1);
    side = _scinfobar_getSide(arg1);
    graphics_resetTextParams();
    switch (_scinfobar_getState(arg1)) {
    case 0:
        break;
    case 1:
        graphics_setTextColors(0x80, 0x80, 0x80);
        break;
    case 2:
        color = func_8001211C() << 5;
        wave = color & 0x1FF;
        if ((color & 0x1FF) >= 0x100) {
            wave = 0x200 - (color & 0x1FF);
        }
        wave = wave * 0.5f;
        color = wave + 0x7F;
        graphics_setTextColors(color, color, color);
        break;
    }
    end = (24.0f * scale) + 4.0f;
    current = time;
    if (current < end) {
        alpha = (1.0f - ((end - current) / end)) * 255.0f;
    } else {
        alpha = 0xFF;
    }
    last = string_length(text) - 1;
    graphics_setTextAlpha(alpha);
    graphics_startTextDraw(gfx);
    for (i = last; i >= 0; i--) {
        offset = end;
        offset += 10.0f * i;
        if (current < offset) {
            offset = current;
        }
        if (side == 2) {
            offset = -offset;
            letter = text[last - i];
        } else {
            letter = text[i];
        }
        graphics_drawChar(gfx, x + offset, y, letter);
    }
    graphics_stopTextDraw(gfx);
}

void string_IToA(char *, s32);
void string_setNull(char *);
extern char B_80800930_sccustom[];

char *sccustom_getCountText(s32 arg0) {
    string_setNull(B_80800930_sccustom);
    string_IToA(B_80800930_sccustom, _scinfobar_getCount(arg0));
    return B_80800930_sccustom;
}

extern s32 B_80800940_sccustom;

s32 *sccustom_getFractionText(s32 arg0, u8 arg1) {
    string_setNull(&B_80800940_sccustom);
    string_IToA(&B_80800940_sccustom, _scinfobar_getCount(arg0));
    string_concatChar(&B_80800940_sccustom, arg1);
    string_IToA(&B_80800940_sccustom, _scinfobar_getTotalValue(arg0));
    return &B_80800940_sccustom;
}


void sccustom_drawCountCounter(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    sccustom_drawAnimatedText(arg0, arg1, arg2, arg3, sccustom_getCountText(arg1));
}

extern s32 D_80800920_sccustom;

void sccustom_drawSpecialCounter(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (_scinfobar_getCount(arg1) == 0x3E7) {
        sccustom_drawWideText(arg0, arg1, arg2, arg3, D_80800920_sccustom);
        return;
    }
    sccustom_drawAnimatedText(arg0, arg1, arg2, arg3, sccustom_getCountText(arg1));
}


void sccustom_drawFractionCounter(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 sp2C;

    sp2C = _scinfobar_getCount(arg1);
    if (_scinfobar_getTotalValue(arg1) == sp2C) {
        _scinfobar_entrypoint_5(arg1, 1);
    }
    sccustom_drawAnimatedText(arg0, arg1, arg2, arg3, sccustom_getFractionText(arg1, 0x2FU));
}

s32 sccustom_getTextWidth(s32 arg0, s8 *arg1)
{
  s32 sp1C;
  f32 temp_f0;
  s32 new_var;
  s32 var_v1;
  new_var = string_length(arg1);
  sp1C = new_var;
  temp_f0 = _scinfobar_getSize(arg0);
  var_v1 = sp1C;
  if (var_v1 < 3)
  {
    var_v1 = 3;
  }
  var_v1 = var_v1 - ((unsigned long) 1);
  sp1C = (s32) (((24.0f * temp_f0) + 4.0f) + (8.0f * ((f32) var_v1)));
  return sp1C;
}


void sccustom_measureCountCounter(s32 arg0) {
    sccustom_getTextWidth(arg0, sccustom_getCountText(arg0));
}

s32 sccustom_measureSpecialCounter(s32 arg0)
{
  s32 sp1C;
  f32 temp_f0;
  s32 var_v1;
  if (_scinfobar_getCount() == 0x3E7)
  {
    sp1C = string_length((s8 *) D_80800920_sccustom);
    temp_f0 = _scinfobar_getSize(arg0);
    var_v1 = sp1C;
    if (var_v1 < 3)
    {
      var_v1 = 3;
    }
    var_v1 = var_v1 - 1;
    sp1C = var_v1;
    return (s32) (((24.0f * temp_f0) + 4.0f) + (10.0f * ((f32) sp1C)));
  }
  return sccustom_getTextWidth(arg0, sccustom_getCountText(arg0));
}

void sccustom_measureFractionCounter(s32 arg0) {
    sccustom_getTextWidth(arg0, sccustom_getFractionText(arg0, 0x2F));
}

extern char B_80800950_sccustom[];

char *sccustom_getTimeText(s32 arg0) {
    string_setNull(B_80800950_sccustom);
    time_to_string(B_80800950_sccustom, _scinfobar_getCount(arg0));
    return B_80800950_sccustom;
}


void sccustom_drawTimeCounter(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    sccustom_drawAnimatedText(arg0, arg1, arg2, arg3, sccustom_getTimeText(arg1));
}


void sccustom_measureTimeCounter(s32 arg0) {
    sccustom_getTextWidth(arg0, sccustom_getTimeText(arg0));
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/sc/custom/R_80800910_sccustom.s")
