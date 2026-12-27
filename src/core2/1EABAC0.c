#include "core2/1EABAC0.h"

// An item counter on screen (the first one has id 0xC0).
typedef struct {
    u8 group;
    u8 unk1;
    u8 unk2;
    s16 value;
    s16 unk6;
    f32 shownValue; // follows value step by step
} Struct_8011AFB0;

// The screen slots an item group may use.
typedef struct {
    s32 count;
    u8 *slots;
} Struct_8011B45C;

extern Struct_8011AFB0 D_8011AFB0[91];
extern Struct_8011B45C D_8011B45C[];
extern s16 D_8012B2C0[48]; // item id per screen slot, -1 is free

Struct_8011AFB0 *func_800D21D0();
void hud_setItemCount(s32, u32);
int hud_isItemOnScreen(s32, s32);

Struct_8011AFB0 *func_800D21D0(id)
    s32 id;
{
    return &D_8011AFB0[id - 0xC0];
}

// Slot of the group that shows this id, or -1.
s32 hud_findSlot(s32 id, s32 group) {
    u8 *slot = D_8011B45C[group].slots;
    u8 *end = slot + D_8011B45C[group].count;
    s32 index;

    while (slot < end) {
        index = *slot++;
        if (D_8012B2C0[index] == id) {
            return index;
        }
    }
    return -1;
}

// Free slot of the group, or -1.
s32 hud_findFreeSlot(s32 group) {
    u8 *slot = D_8011B45C[group].slots;
    u8 *end = slot + D_8011B45C[group].count;
    s32 index;

    while (slot < end) {
        index = *slot++;
        if (D_8012B2C0[index] == -1) {
            return index;
        }
    }
    return -1;
}

s32 hud_getGroupStartSlot(s32 group) {
    return *D_8011B45C[group].slots;
}

s32 hud_assignSlot(Struct_8011AFB0 *item, s32 id) {
    s32 result = 0;
    s32 slot;

    slot = hud_findSlot(id, item->group);
    if (slot < 0) {
        slot = hud_findFreeSlot(item->group);
    }
    if (slot < 0) {
        slot = hud_getGroupStartSlot(item->group);
    }
    if (slot >= 0) {
        result = hud_assignItemSlot((s32) item->shownValue, slot, item->unk1, item->unk2);
        if (result != 0) {
            hud_setItemCount(slot, item->unk6);
            D_8012B2C0[slot] = id;
        }
    }
    return result;
}

int hud_isCounterActive(Struct_8011AFB0 *item, s32 id) {
    s32 slot = hud_findSlot(id, item->group);

    return (slot >= 0) && (hud_isItemActive(slot, item->unk1) == 1);
}

int hud_isCounterOnScreen(Struct_8011AFB0 *item, s32 id) {
    s32 slot = hud_findSlot(id, item->group);

    return (slot >= 0) && (hud_isItemOnScreen(slot, item->unk1) == 1);
}

void hud_initItems(void) {
    s32 i;

    for (i = 0; i < 91; i++) {
        D_8011AFB0[i].value = -1;
        D_8011AFB0[i].unk6 = 0;
        D_8011AFB0[i].shownValue = 0.0f;
    }
    for (i = 0; i < 48; i++) {
        D_8012B2C0[i] = -1;
    }
}

void hud_setItemValue(u32 id, u32 value, u32 arg2) {
    Struct_8011AFB0 *item = func_800D21D0(id);

    item->value = value;
    item->shownValue = (s32) value;
    item->unk6 = arg2;
    hud_assignSlot(item, id);
}

s32 func_800D24E8(s32 id, s32 value, s32 arg2) {
    s32 result;
    Struct_8011AFB0 *item = func_800D21D0(id);

    if (item->value < 0) {
        hud_setItemValue(id, value, arg2);
        return;
    }
    item->value = value;
    item->unk6 = arg2;
    result = hud_assignSlot(item, id);
    if (result == 0) {
        item->shownValue = item->value;
    }
    return result;
}

void hud_updateItems(void) {
    f32 delta = time_getDelta();
    f32 diff;
    f32 sign;
    s32 i;
    s32 slot;

    for (i = 0; i < 91; i++) {
        slot = hud_findSlot(i + 0xC0, D_8011AFB0[i].group);
        if (slot < 0) {
            continue;
        }
        if (hud_isItemActive(slot, D_8011AFB0[i].unk1) != 1) {
            D_8012B2C0[slot] = -1;
        } else if (hud_isItemOnScreen(slot, D_8011AFB0[i].unk1) && D_8011AFB0[i].value != (s32) D_8011AFB0[i].shownValue) {
            diff = D_8011AFB0[i].value - D_8011AFB0[i].shownValue;
            sign = (diff >= 0.0f) ? 1.0f : -1.0f;
            D_8011AFB0[i].shownValue += sign * MIN(1.0f, MAX(8.0f, diff) * delta);
            hud_assignSlot(&D_8011AFB0[i], i + 0xC0);
        }
    }
}

void hud_setItemIcon(s32 id, s32 arg1) {
    func_800D21D0(id)->unk1 = arg1;
}

void func_800D2770(s32 id, s32 value) {
    Struct_8011AFB0 *item = func_800D21D0(id);

    item->value = value;
    item->shownValue = value;
}

s32 hud_getItemIcon(s32 id) {
    return func_800D21D0(id)->unk1;
}

void hud_getItemSlot(s32 id) {
    hud_findSlot(id, func_800D21D0()->group);
}

s32 hud_isOnScreen(s32 id) {
    return hud_isCounterOnScreen(func_800D21D0(), id);
}

void func_800D2820(s32 id) {
    hud_isCounterActive(func_800D21D0(), id);
}

int hud_hideItem(u32 id) {
    Struct_8011AFB0 *item = func_800D21D0(id);
    s32 slot = hud_findSlot(id, item->group);

    return (slot >= 0) && (hud_hideItemSlot(slot, item->unk1) == 1);
}

s32 hud_triggerItemAnimation(s32 id) {
    s32 slot = hud_findSlot(id, func_800D21D0(id)->group);

    if (slot >= 0) {
        func_800FAA74(slot);
        return 1;
    }
    return 0;
}

u32 func_800D28E8(s32 id) {
    return func_800D21D0(id)->unk2;
}
