#include "sc/infobar.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 pad3[1];
    s16 unk4;
    s16 unk6;
    u8 pad8[2];
    u8 unkA;
    u8 padB[9];
    f32 unk14;
    u8 pad18[4];
    s32 unk1C;
    u8 pad20[0xC];
    s16 unk2C;
    s16 unk2E;
    s16 unk30;
    u8 unk32;
} Struct_scinfobar_144;

typedef struct {
    s32 (*func)(u8 *);
    u8 pad4[8];
} Struct_scinfobar_fn;

typedef struct {
    u8 unk0;
    u8 pad1[9];
    u8 unkA;
    u8 padB[9];
    f32 unk14;
    f32 unk18;
} Struct_scinfobar_2;

typedef struct {
    u8 unk0;
    u8 pad1;
    u8 unk2;
    u8 pad3;
    s16 unk4;
    s16 unk6;
    u8 pad8[0xC];
    f32 unk14;
    u8 pad18[4];
    s32 unk1C;
    u8 pad20[0x12];
    u8 unk32;
} Struct_scinfobar_24;

typedef struct {
    void (*unk0)(s32, Struct_scinfobar_24 *, s32, s32);
    u8 pad4[8];
} Struct_scinfobar_24_entry;

typedef struct {
    s16 unk0;
    s8 unk2;
    s8 unk3;
    s32 unk4_16 : 16;
    u32 unk4_15 : 1;
    s32 unk4_0 : 15;
    void *asset;
} Struct_scinfobar_resource;

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    u8 unkA;
    f32 unkC;
    f32 unk10;
    f32 unk14;
    f32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s16 unk2C;
    s16 unk2E;
    s16 unk30;
    u8 unk32;
} Struct_scinfobar;

extern f32 D_80800D5C_scinfobar[];
extern Struct_scinfobar_resource D_808008B0_scinfobar[];
extern Struct_scinfobar_fn D_80800D58_scinfobar[];
extern Struct_scinfobar_24_entry D_80800D54_scinfobar[];

void _fxdialog_setScale(f32);
s32 func_800E8C58(u8);
void func_80800608_scinfobar(s32, s32, s32, s32, s32, s32);
u8 func_800E8B74(u32);
void func_800E8D28(u8, f32);
void func_800E8D5C(u8, void *, s16);

void scinfobar_loadIcon(u8 *arg0, s32 arg1);
void scinfobar_resetDisplay(s16 *arg0);
void scinfobar_updateIcon(u8 *arg0);
void scinfobar_updateState(void *arg0, s32 state);
void scinfobar_setIcon(u8 *arg0, s32 arg1);
void scinfobar_setValueByType(u8 *arg0, s32 arg1);
void scinfobar_setTargetValue(u8 *arg0, s32 arg1);
void scinfobar_setSpeed(Struct_scinfobar *this, s32 arg1);
void scinfobar_drawHeader(GraphicsBuffers *arg0, u8 *arg1, s32 arg2, s32 arg3);

void scinfobar_loadIcon(u8 *arg0, s32 arg1) {
    f32 scale;

    if (D_808008B0_scinfobar[arg1].unk4_0 != 0) {
        scale = D_808008B0_scinfobar[arg1].unk4_0 * (1.0f / 256.0f);
        arg0[0x32] = func_800E8B74(D_808008B0_scinfobar[arg1].unk0);
        if (D_808008B0_scinfobar[arg1].asset != NULL) {
            func_800E8D5C(arg0[0x32], D_808008B0_scinfobar[arg1].asset, 0);
        }
        func_800E8D28(arg0[0x32], scale);
    } else {
        arg0[0x32] = 0;
    }
}

void scinfobar_resetDisplay(s16 *arg0) {
    arg0[0x18] = 0;
    arg0[0x16] = arg0[0x17] = arg0[0x18];
}

void scinfobar_updateIcon(u8 *arg0) {
    Struct_scinfobar_144 *data = (Struct_scinfobar_144 *)arg0;
    u8 alpha = data->unk32;
    data->unk4 = data->unk6;
    data->unk6 = -1;
    data->unk2 = 0;
    if (alpha != 0) {
        func_800E8C08(alpha);
    }
    scinfobar_loadIcon(arg0, data->unk4);
    scinfobar_setValueByType(arg0, data->unk2C);
    scinfobar_setTargetValue(arg0, data->unk2E);
    scinfobar_setIcon(arg0, data->unk30);
    scinfobar_resetDisplay((s16 *)arg0);
}

void scinfobar_updateState(void *arg0, s32 state) {
    Struct_scinfobar_144 *data = (Struct_scinfobar_144 *)arg0;
    if (state == data->unk0) {
        return;
    }
    if (data->unk2 != 0 && data->unk2 == data->unk0) {
        scinfobar_updateIcon((u8 *)data);
    }
    data->unk0 = state;
    if (state == 0x64) {
        goto state64;
    }
    if (state == 0x65) {
        goto state65;
    }
    if (state == 0x66) {
        goto state66;
    }
    if (state != 0x67) {
        return;
    }
    return;

state65:
    {
        s32 index;
        s32 value;
        if (data->unk2 != 0) {
            index = data->unk30;
        } else {
            index = data->unk1C;
        }
        if (D_80800D58_scinfobar[index].func != NULL) {
            value = D_80800D58_scinfobar[index].func((u8 *)data);
            scinfobar_setSpeed((u8 *)data, value);
        }
        return;
    }
state66:
    data->unk14 = 1.0f;
    return;
state64:
    data->unk14 = 0.0f;
}

u8 *scinfobar_create(s32 arg0, s32 arg1, s32 arg2) {
    Struct_scinfobar *this = heap_alloc(sizeof(Struct_scinfobar));

    this->unk0 = 0x64;
    this->unk2 = 0;
    this->unk4 = arg0;
    this->unk6 = -1;
    this->unk1 = arg1;
    this->unk3 = 0;
    this->unkA = 0;
    this->unk14 = 0.0f;
    scinfobar_setIcon(this, arg2);
    scinfobar_setSpeed(this, 0xD8);
    this->unk24 = 0;
    this->unk28 = 0;
    this->unk20 = 0;
    scinfobar_resetDisplay(this);
    scinfobar_loadIcon(this, arg0);
    return this;
}

void scinfobar_free(u8 *arg0) {
    if (arg0[0x32] != 0) {
        func_800E8C08(arg0[0x32]);
    }
    heap_free(arg0);
}

void scinfobar_updateCurrentValue(Struct_scinfobar_2 *arg0) {
    f32 dt = time_getDelta();

    switch (arg0->unk0) {
        case 0x64:
        case 0x66:
            break;
        case 0x65:
            arg0->unk14 += dt * arg0->unk18;
            if (arg0->unk14 > 1.0f) {
                scinfobar_updateState(arg0, 0x66);
            }
            break;
        case 0x67:
            arg0->unk14 -= dt * arg0->unk18;
            if (arg0->unk14 < 0.0f) {
                scinfobar_updateState(arg0, 0x64);
            }
            break;
    }
    arg0->unkA = 0;
}

void scinfobar_setIcon(u8 *arg0, s32 arg1) {
    s32 idx = arg1 * 12;
    if (arg0[2] != 0) {
        *(s16 *)(arg0 + 0x30) = arg1;
    } else {
        *(s32 *)(arg0 + 0x1C) = arg1;
        *(f32 *)(arg0 + 0x0C) = *(f32 *)((u8 *)D_80800D5C_scinfobar + idx);
    }
}

void scinfobar_setValue(u8 *arg0, s32 arg1) {
    *(s32 *)(arg0 + 0x28) = arg1;
}

void scinfobar_entrypoint_5(u8 *arg0, s32 arg1) {
    *(u8 *)(arg0 + 0xA) = arg1;
}

void scinfobar_setVisible(u8 *arg0, s32 arg1) {
    if (arg1 != 0) {
        if (*arg0 != 0x66) {
            scinfobar_updateState(arg0, 0x65);
        }
    } else if (*arg0 != 0x64) {
        scinfobar_updateState(arg0, 0x67);
    }
}

typedef struct {
    u8 unk0;
    u8 pad1[0x1];
    u8 unk2;
    u8 pad3[0x1];
    s16 unk4;
    s16 unk6;
} Struct_sc_infobar_arg0;

s32 scinfobar_setQueuedIcon(Struct_sc_infobar_arg0 *arg0, s32 arg1) {
    u8 temp_v0;

    if (arg0->unk2 != 0) {
        return 0;
    }
    if ((arg1 == arg0->unk4) || (arg1 == arg0->unk6)) {
        return 1;
    }
    temp_v0 = arg0->unk0;
    arg0->unk6 = arg1;
    if ((temp_v0 == 0x66) || (temp_v0 == 0x65)) {
        arg0->unk2 = 0x67U;
    } else {
        arg0->unk2 = 0x65U;
    }
    return 1;
}

void scinfobar_setValueByType(u8 *arg0, s32 arg1) {
    if (arg0[2] != 0) {
        *(s16 *)(arg0 + 0x2C) = arg1;
        return;
    }
    *(s32 *)(arg0 + 0x20) = arg1;
}

void scinfobar_setTargetValue(u8 *arg0, s32 arg1) {
    if (arg0[2] != 0) {
        *(s16 *)(arg0 + 0x2E) = arg1;
        return;
    }
    *(s32 *)(arg0 + 0x24) = arg1;
}

void scinfobar_setSpeed(Struct_scinfobar *this, s32 arg1) {
    this->unk8 = arg1;
    this->unk10 = (f32)arg1 / (24 * this->unkC);
    this->unk18 = 250.0f / (f32)arg1;
}

s32 scinfobar_getAnimatedValue(u8 *arg0)
{
  s8 *new_var;
  return (s32) (((f32) (*((s16 *) (new_var = ((s8 *) arg0) + 8)))) * (*((f32 *) (((s8 *) arg0) + 0x14))));
}

s16 scinfobar_getValue(u8 *arg0) {
    return *(s16 *)(arg0 + 0x8);
}

f32 scinfobar_getScale(u8 *arg0) {
    return *(f32 *)(arg0 + 0x14);
}

s32 scinfobar_getStyle(u8 *arg0) {
    return *(s32 *)(arg0 + 0x28);
}

u8 scinfobar_getSide(u8 *arg0) {
    return *(u8 *)(arg0 + 0x1);
}

s16 scinfobar_getIcon(u8 *arg0) {
    return *(s16 *)(arg0 + 0x4);
}

u8 scinfobar_getState(u8 *arg0) {
    return *(u8 *)(arg0 + 0xA);
}

f32 scinfobar_getSize(u8 *arg0) {
    return *(f32 *)(arg0 + 0xC);
}

s32 scinfobar_getCount(u8 *arg0) {
    return *(s32 *)(arg0 + 0x20);
}

s32 scinfobar_getTotalValue(u8 *arg0) {
    return *(s32 *)(arg0 + 0x24);
}

s32 scinfobar_isHidden(u8 *arg0) {
    return *arg0 == 0x64;
}

s32 scinfobar_isVisible(u8 *arg0) {
    return *arg0 == 0x66;
}

s32 scinfobar_isAppearing(u8 *arg0) {
    return *arg0 == 0x65;
}

void func_80800608_scinfobar(arg0, arg1, arg2, arg3, arg4, arg5)
    s32 arg0;
    s32 arg1;
    s16 arg2;
    s16 arg3;
    s32 arg4;
    s32 arg5;
 {
    Struct_scinfobar_resource *item;
    s32 asset;

    if (arg1 >= 0 && arg1 < 0x64 && arg1 != 0) {
        item = &D_808008B0_scinfobar[arg1];
        if (item->unk4_16 != 0) {
            _fxdialog_setScale(item->unk4_16 * (1.0f / 256.0f));
        }
        asset = (arg5 != 0) ? func_800E8C58(arg5) : 0;
        _fxdialog_drawIcon(arg0, item->unk0, asset, item->unk2, item->unk3, arg4, item->unk4_15);
    }
}

void scinfobar_drawHeader(GraphicsBuffers *arg0, u8 *arg1, s32 arg2, s32 arg3)
{
  s8 *new_var;
  f32 *new_var2;
  new_var = ((s8 *) arg1) + 8;
  new_var2 = (f32 *) (((s8 *) arg1) + 0xC);
  _fxdialog_reset();
  _fxdialog_setPosition(arg2, arg3);
  _fxdialog_setScale(*new_var2);
  new_var = ((s8 *) arg1) + 8;
  _fxdialog_drawGlyph(arg0, ((f32) (*((s16 *) new_var))) * (*((f32 *) (((s8 *) arg1) + 0x14))), (s32) (*((u8 *) (((s8 *) arg1) + 1))), 0xFF);
}

void scinfobar_draw(s32 arg0, Struct_scinfobar_24 *arg1, s32 arg2, s32 arg3) {
    s32 alpha;
    u8 kind;

    scinfobar_drawHeader(arg0, arg1, arg2, arg3);
    if (arg1->unk0 != 0x64 && D_80800D54_scinfobar[arg1->unk1C].unk0 != NULL) {
        D_80800D54_scinfobar[arg1->unk1C].unk0(arg0, arg1, arg2, arg3);
    }
    if ((kind = arg1->unk2) && kind == arg1->unk0) {
        alpha = arg1->unk14 * 255.0f;
        if (kind == 0x65) {
            alpha = 0xFF - alpha;
        }
        func_80800608_scinfobar(arg0, arg1->unk4, arg2, arg3, alpha, arg1->unk32);
        func_80800608_scinfobar(arg0, arg1->unk6, arg2, arg3, 0xFF - alpha, 0);
    } else {
        func_80800608_scinfobar(arg0, arg1->unk4, arg2, arg3, 0xFF, arg1->unk32);
    }
}
