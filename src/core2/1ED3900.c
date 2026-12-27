#define MERGE_OWN_func_800FA9F4
#include "core2/1ED3900.h"

extern u8 D_801357B0;
extern s8 D_80123DC0[10];

void _scinfobar_updateCurrentValue(s32);
void _scinfobar_setValue(s32, s32);
s32 _scinfobar_isHidden(s32);
void _scinfobar_draw(GraphicsBuffers *, s32, s32, s32);

typedef struct {
    s16 unk0;
    s16 unk2;
    u8 unk4;
    u8 unk5;
    s16 unk6;
    s16 unk8;
    s8 unkA;
    s8 unkB;
    u8 unkC;
    s8 unkD;
    s8 unkE;
    s8 unkF;
    u8 unk10;
    u8 unk11;
    u8 unk12;
    s8 unk13;
    f32 unk14;
    s32 unk18;
}UNKD_80123880;

extern UNKD_80123880 D_80123880[];

void hud_initItemSlots(void) {
    f32 total;
    s32 i;

    total = 0.0f;
    for (i = 0; i < 48; i++) {
        D_80123880[i].unk10 = 0;
    }
    for (i = 0; i < sizeof(D_80123DC0); i++) {
        total += D_80123DC0[i];
    }
    for (i = 0; i < 48; i++) {
        D_80123880[i].unkA = (D_80123880[i].unk4 & 1) ? 0 : 1 - D_80123880[i].unk4;
        D_80123880[i].unkB = (D_80123880[i].unk4 & 1) ? D_80123880[i].unk4 - 2 : 0;
        D_80123880[i].unk6 = D_80123880[i].unk0 - D_80123880[i].unkA * total;
        D_80123880[i].unk8 = D_80123880[i].unk2 - D_80123880[i].unkB * total;
        D_80123880[i].unkC = 0;
        D_80123880[i].unk11 = 0;
        D_80123880[i].unk12 = 0;
    }
    D_801357B0 = 1;
}

void hud_setItemState(s32 arg0, s32 arg1) {
    if (arg1 != D_80123880[arg0].unkC) {
        D_80123880[arg0].unkC = arg1;
        switch (arg1) {
        case 1:
            if (D_80123880[arg0].unk18 == 0) {
                D_80123880[arg0].unk18 = _scinfobar_create(D_80123880[arg0].unkE, D_80123880[arg0].unk5, D_80123880[arg0].unk12);
            }
            break;
        case 2:
            if ((D_80123880[arg0].unk6 != D_80123880[arg0].unk0) || (D_80123880[arg0].unk8 != D_80123880[arg0].unk2)) {
                D_80123880[arg0].unk6 = D_80123880[arg0].unk0;
                D_80123880[arg0].unk8 = D_80123880[arg0].unk2;
            }
            if (D_80123880[arg0].unk11 == 0) {
                _scinfobar_setVisible(D_80123880[arg0].unk18, 1);
            }
            break;
        case 3:
            _scinfobar_setVisible(D_80123880[arg0].unk18, 0);
            break;
        case 0:
            if (D_80123880[arg0].unk18 != 0) {
                _scinfobar_free(D_80123880[arg0].unk18);
                D_80123880[arg0].unk18 = 0;
            }
            break;
        }
    }
}

void hud_setItemVisible(s32 arg0, s32 arg1) {
    UNKD_80123880 *entry = &D_80123880[arg0];

    entry->unk10 = arg1;
    switch (arg1) {
    case 0:
        if (entry->unkC != 0) {
            hud_setItemState(arg0, 3);
        }
        break;
    case 1:
        if (entry->unkC != 2) {
            hud_setItemState(arg0, 1);
        }
        break;
    }
}

int hud_isItemOnScreen(s32 arg0, s32 arg1);

void hud_updateItemSlots(void) {
    s32 i;
    f32 delta[1];
    s32 step;

    delta[0] = time_getDelta();
    for (i = 0; i < 48; i++) {
        if (D_80123880[i].unk10 == 1 && hud_isItemOnScreen(i, D_80123880[i].unkE) && D_80123880[i].unk14 >= 0.0f) {
            D_80123880[i].unk14 -= delta[0];
            if (D_80123880[i].unk14 < 0.0f) {
                D_80123880[i].unk14 = 0.0f;
                hud_setItemVisible(i, 0);
            }
        }
    }
    for (i = 0; i < 48; i++) {
        if (D_80123880[i].unk18 != 0) {
            _scinfobar_updateCurrentValue(D_80123880[i].unk18);
        }
        switch (D_80123880[i].unkC) {
        case 1:
            if (D_80123880[i].unkD < sizeof(D_80123DC0)) {
                step = D_80123DC0[D_80123880[i].unkD];
                D_80123880[i].unk6 += D_80123880[i].unkA * step;
                D_80123880[i].unk8 += D_80123880[i].unkB * step;
                D_80123880[i].unkD++;
            }
            if (D_80123880[i].unkD >= sizeof(D_80123DC0)) {
                D_80123880[i].unkD = 10;
                hud_setItemState(i, 2);
            }
            break;
        case 2:
            if (_scinfobar_isHidden(D_80123880[i].unk18) && !D_80123880[i].unk11) {
                _scinfobar_setVisible(D_80123880[i].unk18, 1);
            }
            break;
        case 3:
            if (_scinfobar_isHidden(D_80123880[i].unk18)) {
                if (D_80123880[i].unkD > 0) {
                    D_80123880[i].unkD--;
                    step = D_80123DC0[D_80123880[i].unkD];
                    D_80123880[i].unk6 -= D_80123880[i].unkA * step;
                    D_80123880[i].unk8 -= D_80123880[i].unkB * step;
                }
                if (D_80123880[i].unkD <= 0) {
                    D_80123880[i].unkD = 0;
                    hud_setItemState(i, 0);
                }
            }
            break;
        }
    }
}

void hud_drawItemSlots(GraphicsBuffers *arg0) {
    s32 i;
    s32 flag;
    s32 visible;

    if (D_801357B0) {
        flag = game_isDemoActive() || func_800DB9B0();
        for (i = 0; i < 48; i++) {
            if (D_80123880[i].unk18 != 0) {
                visible = i != 11 && i != 10 && i != 45;
                if (!flag || !visible) {
                    _scinfobar_draw(arg0, D_80123880[i].unk18, D_80123880[i].unk6, D_80123880[i].unk8);
                }
            }
        }
    }
}

void hud_defragItems(void) {
    int i;
    for (i = 0; i < 48; i++) {
        if (*(void **) &D_80123880[i].unk18 != NULL) {
            *(void **) &D_80123880[i].unk18 = defrag(*(void **) &D_80123880[i].unk18);
        }
    }
}

void hud_clearItemSlots(void) {
    int i;
    for (i = 0; i < 48; i++) {
        if (D_80123880[i].unk18 != 0) {
            _scinfobar_free(D_80123880[i].unk18);
            D_80123880[i].unk18 = 0;
        }
    }
}

void hud_updateItemCount(s32 arg0, u32 arg1, u32 arg2)
{
  arg1 = D_80123880[arg0].unk18;
  _scinfobar_setIcon(arg1 ^ 0);
 if (1) { } _scinfobar_setValueByType(D_80123880[arg0].unk18, arg2);
}

s32 hud_assignItemSlot(u32 amount, s32 positionSlot, s32 icon, u32 style)
{
    if ((icon != D_80123880[positionSlot].unkE) || (style != D_80123880[positionSlot].unk12))
    {
        if ((D_80123880[positionSlot].unk18 != 0) && (_scinfobar_isAppearing(D_80123880[positionSlot].unk18) != 0))
        {
            return 0;
        }
        if ((D_80123880[positionSlot].unk18 != 0) && (_scinfobar_setQueuedIcon(D_80123880[positionSlot].unk18, icon) == 0))
        {
            return 0;
        }
    }

    D_80123880[positionSlot].unk11 = 0;
    D_80123880[positionSlot].unkE = icon;
    D_80123880[positionSlot].unk12 = style;

    hud_setItemVisible(positionSlot, 1);
    D_80123880[positionSlot].unk14 = 2.0f;
    if ((_scinfobar_getIcon(D_80123880[positionSlot].unk18) != icon) && (_scinfobar_isVisible(D_80123880[positionSlot].unk18) != 0))
    {
        _scinfobar_setVisible(D_80123880[positionSlot].unk18, 0);
    }
    hud_updateItemCount(positionSlot, style, amount);
    return 1;
}

s32 hud_hideItemSlot(s32 arg0, s32 arg1) {
    UNKD_80123880 *entry = &D_80123880[arg0];

    if ((entry->unk18 == 0) || (arg1 != entry->unkE)) {
        return 0;
    }
    hud_setItemVisible(arg0, 0);
    return 1;
}

int hud_isItemOnScreen(s32 arg0, s32 arg1) {
    UNKD_80123880 *temp_v1;
    s32 temp_a2;
    s32 var_v0;

    temp_v1 = &D_80123880[arg0];
    temp_a2 = temp_v1->unk18;
    if ((temp_a2 == 0) || (arg1 != temp_v1->unkE)) {
        return 0;
    }
    return (temp_v1->unkC == 2) && (_scinfobar_isVisible(temp_a2) != 0);
}

s32 hud_isItemActive(s32 arg0, s32 arg1) {
    UNKD_80123880 *temp_v1 = &D_80123880[arg0];

    if ((temp_v1->unk18 == 0) || (arg1 != temp_v1->unkE)) {
        return -1;
    }
    return temp_v1->unkC != 0;
}

int hud_isItemHidden(s32 arg0, s32 arg1) {
    UNKD_80123880 *temp_v1;
    s32 temp_a2;

    temp_v1 = &D_80123880[arg0];
    temp_a2 = temp_v1->unk18;
    if ((temp_a2 == 0) || (arg1 != temp_v1->unkE)) {
        return -1;
    }
    return (temp_v1->unkC == 2) && (_scinfobar_isHidden(temp_a2) != 0);
}

void hud_setSlotUpdatesEnabled(s32 arg0) {
    D_801357B0 = arg0;
}

void hud_setItemCount(s32 arg0, u32 arg1) {
    if (D_80123880[arg0].unk18 != 0) {
        _scinfobar_setTargetValue(D_80123880[arg0].unk18, arg1);
    }
}

void hud_setItemFlag(s32 arg0, s32 arg1) {
    if (D_80123880[arg0].unk18 != 0) {
        _scinfobar_setValue(D_80123880[arg0].unk18, arg1);
    }
}

void func_800FAA34(s32 arg0) {
    if (D_80123880[arg0].unk18 != 0) {
        _scinfobar_entrypoint_5(D_80123880[arg0].unk18, 1);
    }
}

void func_800FAA74(s32 arg0) {
    if (D_80123880[arg0].unk18 != 0) {
        _scinfobar_entrypoint_5(D_80123880[arg0].unk18, 2);
    }
}

s32 hud_updateItemIcon(s32 arg0, s32 arg1) {
    UNKD_80123880 *entry;

    entry = &D_80123880[arg0];
    if (entry->unk18 == 0) {
        return 0;
    }
    entry->unkE = arg1;
    hud_setItemVisible(arg0, 1);
    if (_scinfobar_setQueuedIcon(entry->unk18, arg1) == 0) {
        return 0;
    }
    entry->unk14 = 2.0f;
    _scinfobar_setVisible(entry->unk18, 0);
    entry->unk11 = 1;
    return 1;
}
