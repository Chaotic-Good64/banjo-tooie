#include "common.h"
#include "vector.h"

typedef struct {
    s32 unk0;
    s16 key;
    u8 type;
    u8 active;
    u8 data[0xA0];
} Struct_idworld_entry;

typedef struct {
    u8 pad0[8];
    Vector *unk8;
} Struct_idworld_80127EF0;

extern Vector *D_80127EF8;
extern Struct_idworld_80127EF0 D_80127EF0;
extern void (*D_808002C0_idworld[])(void *, s32, s32);

void *idworld_findEntry(s32 key, s32 type) {
    Struct_idworld_entry *item;
    Struct_idworld_entry *end;
    if (D_80127EF8 == NULL) {
        return NULL;
    }
    end = vector_end(D_80127EF8);
    item = vector_begin(D_80127EF8);
    while (item < end) {
        if (item->type == type && item->key == key) {
            return item;
        }
        item = (Struct_idworld_entry *)((u8 *)item + 0xA8);
    }
    return NULL;
}

void *idworld_getGlowData(s32 arg0) {
    u8 *p = (u8 *)idworld_findEntry(arg0, 6);
    return (p != NULL) ? p + 8 : NULL;
}

void *idworld_getFlashData(s32 arg0) {
    u8 *p = (u8 *)idworld_findEntry(arg0, 8);
    return (p != NULL) ? p + 8 : NULL;
}

void *idworld_getTwinkleData(s32 arg0) {
    u8 *p = (u8 *)idworld_findEntry(arg0, 0xC);
    return (p != NULL) ? p + 8 : NULL;
}

void *idworld_getWorldObject(s32 arg0) {
    u8 *p = (u8 *)idworld_findEntry(arg0, 2);
    return (p != NULL) ? p + 8 : NULL;
}

void *idworld_getSectionWobbleData(s32 type, s32 key) {
    Struct_idworld_entry *item;
    Struct_idworld_entry *end;
    if (D_80127EF8 == NULL) {
        return NULL;
    }
    end = vector_end(D_80127EF8);
    item = vector_begin(D_80127EF8);
    while (item < end) {
        if (item->type == 10 && *(s32 *)item == type && item->key == key) {
            return (u8 *)item + 8;
        }
        item = (Struct_idworld_entry *)((u8 *)item + 0xA8);
    }
    return NULL;
}

void idworld_update(void) {
    Struct_idworld_entry *item;
    Struct_idworld_entry *end;
    end = vector_end(D_80127EF0.unk8);
    item = vector_begin(D_80127EF0.unk8);
    if (item < end) {
        do {
            if (item->active != 0) {
                D_808002C0_idworld[item->type]((u8 *)item + 8, item->unk0, item->key);
            }
            item = (Struct_idworld_entry *)((u8 *)item + 0xA8);
        } while (item < end);
    }
}
