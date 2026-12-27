#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s32 unk4;
    void *unk8;
} Struct_801243A0;
extern Struct_801243A0 D_801243A0[5];

void *vtxList_getScratchBuffer(s32 arg0, s32 arg1) {
    Struct_801243A0 *entry = &D_801243A0[arg0];

    if (entry->unk8 == NULL) {
        entry->unk2 = arg1;
        entry->unk8 = heap_alloc(entry->unk0 * entry->unk2);
    } else if (entry->unk2 < arg1) {
        entry->unk2 = arg1;
        entry->unk8 = heap_realloc(entry->unk8, entry->unk0 * entry->unk2);
    }
    entry->unk4 = func_8001211C();
    return entry->unk8;
}

void func_8010052C(void) {
}

void vtxList_freeStaleBuffers(void) {
    int i;
    s32 now;

    now = func_8001211C();
    for (i = 0; i < 5; i++) {
        if (D_801243A0[i].unk8 != NULL && now - D_801243A0[i].unk4 > 30) {
            heap_free(D_801243A0[i].unk8);
            D_801243A0[i].unk8 = NULL;
            D_801243A0[i].unk2 = 0;
            D_801243A0[i].unk4 = 0;
        }
    }
}

void vtxList_defragBuffers(void) {
    int i;
    for (i = 0; i < 5; i++) {
        if (D_801243A0[i].unk8 != NULL) {
            D_801243A0[i].unk8 = defrag(D_801243A0[i].unk8);
        }
    }
}

void vtxList_freeBuffers(void) {
    int i;
    for (i = 0; i < 5; i++) {
        if (D_801243A0[i].unk8 != NULL) {
            heap_free(D_801243A0[i].unk8);
            D_801243A0[i].unk8 = NULL;
            D_801243A0[i].unk2 = 0;
            D_801243A0[i].unk4 = 0;
        }
    }
}

void vtxList_freeBuffersForHeap()
{
    vtxList_freeBuffers();
}

typedef struct {
    s32 unk0;
    s16 unk4;
    s16 unk6;
    u8 unk8;
    u8 unk9[3];
} Struct_801007B8_entry;

typedef struct {
    s32 unk0[2];
    u8 unk8;
    u8 unk9;
    u8 unkA;
} Struct_80100690_entry;

typedef struct {
    u8 pad0[0x14];
    u16 unk14;
    u16 unk16_1 : 15;
    u16 unk16_0 : 1;
} Struct_80100D24_vtx;

void vtxList_removeColorResource(s32);
void vtxList_removeBufferEntry(Struct_80100690_entry *, s32);
s32 _glpackvtx_createColoredVertices(void *, void *, s32 *);
void _glpackvtx_freeVertices(s32);
Struct_80100D24_vtx *vtxList_copy(void *, s32);
void vtxList_updateResourceTimers(void);

typedef struct {
    s32 unk0;
    void *unk4;
    s32 unk8;
} Struct_80135A60;

extern Struct_80135A60 D_80135A60;
extern void *D_80135A64;

Struct_80100690_entry *vtxList_addBufferEntry(s32 *arg0) {
    if (D_80135A60.unk0 == NULL) {
        D_80135A60.unk0 = freelist_new(0xC, 2);
    }
    return freelist_next(&D_80135A60.unk0, arg0);
}

Struct_801007B8_entry *vtxList_addColorResource(s32 *arg0) {
    if (D_80135A60.unk4 == NULL) {
        D_80135A60.unk4 = freelist_new(sizeof(Struct_801007B8_entry), 2);
    }
    return freelist_next(&D_80135A60.unk4, arg0);
}

int vtxList_isColorEqual(s32 *arg0, u8 *arg1) {
    if (arg0 != NULL) {
        return arg0[0] == arg1[0] && arg0[1] == arg1[1] && arg0[2] == arg1[2];
    }
    return arg1[0] == 0xFF && arg1[1] == 0xFF && arg1[2] == 0xFF;
}

void ml_vec3i_toVec3u8(u8 *, s32 *);
void ml_vec3u8_set(u8 *, s32, s32, s32);

s32 vtxList_getPackedColorResource(s32 arg0, s32 arg1, s32 arg2, s32 *arg3) {
    Struct_801007B8_entry *entry;
    s32 model;
    s32 index;

    if (D_80135A60.unk4 != NULL) {
        for (index = 1; index < freelist_capacity(D_80135A60.unk4); index++) {
            if (freelist_is_element_alive(D_80135A60.unk4, index)) {
                entry = (Struct_801007B8_entry *)freelist_at(D_80135A60.unk4, index);
                if (entry->unk4 == arg1 && entry->unk6 == arg2 && vtxList_isColorEqual(arg3, entry->unk9)) {
                    entry->unk8++;
                    return index;
                }
            }
        }
    }
    entry = vtxList_addColorResource(&index);
    model = arg2 ? asset_load(arg2) : 0;
    entry->unk0 = _glpackvtx_createColoredVertices(modelbin_getVtxList(arg0), model, arg3);
    entry->unk4 = arg1;
    entry->unk6 = arg2;
    entry->unk8 = 1;
    if (arg3 != NULL) {
        ml_vec3i_toVec3u8(entry->unk9, arg3);
    } else {
        ml_vec3u8_set(entry->unk9, 0xFF, 0xFF, 0xFF);
    }
    return index;
}

void vtxList_removeColorResource(s32 index) {
    u8 *entry = freelist_at(D_80135A64, index);

    entry[8]--;
    if (entry[8] == 0) {
        _glpackvtx_freeVertices(*(void **)entry);
        *(u32 *)entry = 0;
        *(u16 *)(entry + 4) = 0;
        freelist_erase(D_80135A64, index);
        if (freelist_used_count(D_80135A64) == 0) {
            freelist_free(D_80135A64);
            D_80135A64 = NULL;
        }
    }
}

void vtxList_removeBufferEntry(Struct_80100690_entry *entry, s32 index) {
    s32 i;

    for (i = 0; i < 2; i++) {
        if (entry->unk0[i] != 0) {
            vtxList_freeBufferMemory(entry->unk0[i]);
        }
    }
    if (entry->unk8) {
        vtxList_removeColorResource(entry->unk8);
    }
    entry->unk9 = 0;
    freelist_erase(D_80135A60.unk0, index);
    if (freelist_used_count(D_80135A60.unk0) == 0) {
        freelist_free(D_80135A60.unk0);
        D_80135A60.unk0 = NULL;
    }
}



s32 vtxList_getVertexBuffer(s16 arg0, s32 arg1) {
    u8 *p = freelist_at((void *)D_80135A60.unk0, arg0);

    return (p[9] != 0) ? ((s32 *)p)[arg1] : 0;
}

s32 vtxList_getColorList(s16 index) {
    Struct_801007B8_entry *entry = freelist_at(D_80135A60.unk0, index);
    Struct_801007B8_entry *resource;

    if (entry->unk8 == 0) {
        return 0;
    }
    resource = freelist_at(D_80135A64, entry->unk8);
    return resource->unk8 ? resource->unk0 : 0;
}

extern s32 D_80135A68;

void vtxList_initResourceSeed(void) {
    D_80135A68 = 0x3667;
}

void vtxList_freeAllResources(void) {
    s32 i;

    vtxList_updateResourceTimers();
    vtxList_updateResourceTimers();
    for (i = 1; D_80135A60.unk0 != NULL && i < freelist_capacity(D_80135A60.unk0); i++) {
        if (freelist_is_element_alive(D_80135A60.unk0, i)) {
            vtxList_removeBufferEntry(freelist_at(D_80135A60.unk0, i), i);
        }
    }
    if (D_80135A60.unk0 != NULL) {
        freelist_free(D_80135A60.unk0);
        D_80135A60.unk0 = NULL;
    }
    if (D_80135A60.unk4 != NULL) {
        for (i = 1; i < freelist_capacity(D_80135A60.unk4); i++) {
            if (freelist_is_element_alive(D_80135A60.unk4, i)) {
                _glpackvtx_freeVertices(((Struct_801007B8_entry *) freelist_at(D_80135A60.unk4, i))->unk0);
            }
        }
        freelist_free(D_80135A60.unk4);
        D_80135A60.unk4 = NULL;
    }
}

void vtxList_updateResourceTimers(void) {
    s32 index = 1;
    Struct_801007B8_entry *entry;

    if (D_80135A60.unk0 == NULL || freelist_capacity(D_80135A60.unk0) < 2) {
        return;
    }
    do {
        if (freelist_is_element_alive(D_80135A60.unk0, index)) {
            entry = freelist_at(D_80135A60.unk0, index);
            if (entry->unk9[1] != 0) {
                entry->unk9[1]--;
                if (entry->unk9[1] == 0) {
                    vtxList_removeBufferEntry(entry, index);
                }
            }
        }
        index++;
    } while (D_80135A60.unk0 != NULL && index < freelist_capacity(D_80135A60.unk0));
}

s16 vtxList_createBuffers(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 *arg5) {
    Struct_80100690_entry *entry;
    s32 index;
    s32 i;
    void *vtx_list;
    Struct_80100D24_vtx *vtx;

    entry = vtxList_addBufferEntry(&index);
    vtx_list = modelbin_getVtxList(arg0);
    for (i = 0; i < 2; i++) {
        if (i < arg2) {
            vtx = vtxList_copy(vtx_list, 0);
            entry->unk0[i] = (s32) vtx;
            vtx->unk16_0 = TRUE;
        } else {
            entry->unk0[i] = 0;
        }
    }
    if (arg3 != 0) {
        entry->unk8 = vtxList_getPackedColorResource(arg0, arg1, arg4, arg5);
    } else {
        entry->unk8 = 0;
    }
    entry->unk9 = 1;
    entry->unkA = 0;
    return index;
}



void vtxList_markBuffersForFree(s16 arg0) {
    (*(s8 *)((s8 *)(freelist_at(D_80135A60.unk0, arg0)) + 0xA)) = 2;
}


void vtxList_defragAll(void) {
    s32 *temp_v0;
    s32 var_s0;

    if ((*(s32 *)((s8 *)(&D_80135A60) + 0)) != 0) {
        (*(s32 *)((s8 *)(&D_80135A60) + 0)) = freelist_defrag((*(s32 *)((s8 *)(&D_80135A60) + 0)));
    }
    if ((*(s32 *)((s8 *)(&D_80135A60) + 4)) != 0) {
        var_s0 = 1;
        if (freelist_capacity((*(s32 *)((s8 *)(&D_80135A60) + 4))) >= 2) {
            do {
                if (freelist_is_element_alive((*(s32 *)((s8 *)(&D_80135A60) + 4)), var_s0) != 0) {
                    temp_v0 = freelist_at((*(s32 *)((s8 *)(&D_80135A60) + 4)), var_s0);
                    *temp_v0 = defrag(*temp_v0);
                }
                var_s0 += 1;
            } while (var_s0 < freelist_capacity((*(s32 *)((s8 *)(&D_80135A60) + 4))));
        }
        (*(s32 *)((s8 *)(&D_80135A60) + 4)) = freelist_defrag((*(s32 *)((s8 *)(&D_80135A60) + 4)));
    }
}

void vtxList_updatePalette(s16 arg0, void *arg1) {
    Struct_80100690_entry *entry;
    Struct_801007B8_entry *resource;
    void *model;
    s32 id;
    s32 index;

    entry = freelist_at(D_80135A60.unk0, arg0);
    if (entry->unk8 != 0) {
        resource = freelist_at(D_80135A64, entry->unk8);
        if (resource->unk8 != 0) {
            id = resource->unk4;
            if (resource->unk6 < 0x3666) {
                vtxList_removeColorResource(entry->unk8);
                resource = vtxList_addColorResource(&index);
                entry->unk8 = index;
            } else {
                _glpackvtx_freeVertices(resource->unk0);
            }
            model = asset_load(id);
            resource->unk0 = _glpackvtx_createColoredVertices(modelbin_getVtxList(model), arg1, NULL);
            resource->unk4 = id;
            resource->unk6 = D_80135A60.unk8;
            D_80135A60.unk8++;
            resource->unk8 = 1;
        }
    }
}
