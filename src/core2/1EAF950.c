#include "core2/1EAF950.h"

// Path-following state of an actor.
typedef struct {
    s32 unk0_11 : 21;
    s32 unk0_1 : 10; // spline id, -1 for none
    u32 unk0_0 : 1;
    u8 pad4[8];
    f32 unkC; // position on the spline
    f32 unk10;
    f32 unk14; // speed
    u32 unk18_31 : 1;
    u32 unk18_30 : 1;
    u32 unk18_0 : 30;
    u8 pad1C[4];
    f32 unk20;
    u32 unk24_22 : 10;
    u32 unk24_16 : 6;
    u32 unk24_15 : 1;
    u32 unk24_14 : 1;
    u32 unk24_13 : 1;
    u32 unk24_9 : 4;
    u32 unk24_6 : 3;
    u32 unk24_0 : 6;
    u32 unk28_26 : 6;
    u32 unk28_18 : 8;
    u32 unk28_16 : 2;
    u32 unk28_7 : 9;
    u32 unk28_6 : 1;
    u32 unk28_0 : 6;
    f32 unk2C;
    f32 unk30;
    f32 unk34;
    f32 unk38;
    f32 unk3C;
    u32 unk40_23 : 9;
    u32 unk40_14 : 9;
    u32 unk40_5 : 9;
    u32 unk40_0 : 5;
    u32 unk44_31 : 1;
    u32 unk44_29 : 2;
    u32 unk44_20 : 9;
    u32 unk44_0 : 20;
} Struct_1EAF950_80105494;

typedef struct {
    s16 pad0[2];
    s16 unk4[3];
} Struct_8012C014_8_0;

typedef struct {
    Struct_8012C014_8_0 *unk0;
} Struct_8012C014_8;

typedef struct {
    s32 unk0_31 : 1;
    u32 unk0_30 : 1;
    u32 unk0_16 : 14;
    s16 unk2[3];
    Struct_8012C014_8 *unk8;
} Struct_8012C014;

typedef struct {
    u8 unk0[0x100];
    s32 unk100[33]; // actor markers
    s16 unk184;
    s16 unk186;
    s32 unk188;
    s32 unk18C;
    f32 unk190;
    f32 unk194;
    u8 pad198[4];
    void *unk19C;
    u8 pad1A0[4];
    Struct_8012C014 *unk1A4;
    u8 unk1A8;
} Struct_8012BE70;

typedef struct {
    f32 unk0;
    u8 pad4[0xC];
    u32 unk10_1 : 31;
    u32 unk10_0 : 1;
} SplineNode;

typedef struct {
    s32 count;
    SplineNode nodes[1];
} SplineNodeList;

s16 D_8011B910 = -1;
extern s32 D_8011B920;
extern s16 D_8012BE60;
extern s16 D_8012BE64;
extern Struct_8012BE70 D_8012BE70;

s32 _glsplinenode_trigger(Struct_8012BE70 *, Actor *, SplineNode *, SplineNodeList *);
f32 _glintrosyncDll_getTimeDelta(void);
s32 _seqdefine_getFlagId(s32);
s32 _capod_entrypoint_16(f32);
s32 func_800A9F14(s32);
s32 jiggyscore_isMemoryLow(void);
f32 spline_getSpeed(void *, s32, f32);
f32 spline_getEndProgress(Unk800C7A68 *);
f32 spline_advanceProgressTowardTarget(Unk800C7A68 *, f32, f32, s32 *);
void *asset_defragPointer(void *, s32);
s32 asset_getSize(s32);
s32 func_800D5E94(void *);
s32 asset_copyToBuffer(s32, void *, s32);
s32 asset_defragEntry(unkD_8012B800 *);
void asset_updateLockCount(s32, s32);
void asset_updatePinCount(s32, s32);
void func_800D7900(s32);
void spline_aimActorAtPoint(Actor *, f32[3]);

s32 asset_addCacheSlot(s32 arg0) {
    s32 index = 0;
    s32 hi = D_8012BE62 - 1;
    s32 lo = 0;
    s32 id;
    s32 count;

    while (lo <= hi) {
        index = (hi + lo) >> 1;
        id = D_8012B800[index].id;
        if (id < arg0) {
            lo = index + 1;
            if (lo < D_8012BE62) {
                if (arg0 < (s32) D_8012B800[lo].id) {
                    index = lo;
                    break;
                }
            } else {
                index = D_8012BE62;
                break;
            }
        } else {
            hi = index - 1;
            if (hi >= 0) {
                if ((s32) D_8012B800[hi].id < arg0) {
                    break;
                }
            } else {
                index = 0;
                break;
            }
        }
    }
    if (index < 0) {
        index = 0;
    } else if (index > D_8012BE62) {
        index = D_8012BE62;
    }
    if (index < D_8012BE62) {
        count = D_8012BE62 - index;
        aligned4_memmove(&D_8012B800[index + 1], &D_8012B800[index], count * sizeof(unkD_8012B800));
    }
    return index;
}

void asset_removeCacheSlot(unkD_8012B800 *arg0) {
    s32 count;

    count = D_8012BE62 - (arg0 - D_8012B800) - 1;
    if (count > 0) {
        aligned4_memmove(arg0, arg0 + 1, count * sizeof(unkD_8012B800));
    }
    D_8012BE62--;
    D_8012B800[D_8012BE62].unk0_1 = 0;
    D_8012B800[D_8012BE62].id = 0x3FFF;
}

//Binary Search through the asset table
s32 asset_findIndex(s32 asset_id)
{
    s32 temp_t6;
    s32 upperBound;
    s32 lowerBound;
    s32 tempId;
    upperBound = D_8012BE62 - 1;
    lowerBound = 0;
    while (upperBound >= lowerBound)
    {
        temp_t6 = (upperBound + lowerBound) >> 1;
        tempId = D_8012B800[temp_t6].id;
        if (asset_id > tempId)
        {
            lowerBound = temp_t6 + 1;
        }
        else if (asset_id < tempId)
        {
            upperBound = temp_t6 - 1;
        }
        else
        {
            return temp_t6;
        }
    }
    return -1;
}

void func_800D62E4(AssetId arg0) 
{
	unkD_8012B800* temp_v1;

	if (D_8012BE64 != 0)
	{
		temp_v1 = &D_8012B800[asset_findIndex(arg0)];
		if ((temp_v1->unk0_1 == 2) && (temp_v1->unk8_17) && !(temp_v1->unk8_16))
		{
			temp_v1->unk8_17 = 0;
		}
		D_8012BE64 = 0;
	}
}

s32 asset_freeEntry(unkD_8012B800 *arg0) {
    s32 sp24;

    switch (arg0->unk0_1) {
    case 1:
        break;
    case 2:
        sp24 = asset_release(arg0->unk4);
        if (arg0->unk8_0 != 0) {
            modelRender_freeTextureAnim(arg0->unk8_0);
            arg0->unk8_0 = 0;
        }
        break;
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
        sp24 = asset_release(arg0->unk4);
        break;
    }
    asset_removeCacheSlot(arg0);
    return sp24;
}

s32 asset_releaseEntry(unkD_8012B800* arg0) {
    s32 sp24;

    switch (arg0->unk0_1)
    {
        case 6:
        case 7:
            if ((s32)arg0->unk0_5 + 1 < func_8001211C())
            {
                sp24 = asset_release(arg0->unk4);
            }
            else
            {
                asset_freeDeferred(arg0->unk4);
                sp24 = -1;
            }
            break;
        case 2:
            if ((s32)arg0->unk0_5 + 1 < func_8001211C())
            {
                sp24 = asset_release(arg0->unk4);
            }
            else if (!arg0->unk8_17 && !arg0->unk8_16 && !(arg0->unk0_0))
            {
                sp24 = asset_release(arg0->unk4);
            }
            else
            {
                asset_freeDeferred(arg0->unk4);
                sp24 = -1;
            }
            if (arg0->unk8_0 != 0) {
                modelRender_freeTextureAnim(arg0->unk8_0);
                arg0->unk8_0 = 0U;
            }
            break;
        case 3:
        case 4:
        case 5:
        case 8:
        case 9:
            sp24 = asset_release(arg0->unk4);
            break;
        case 1:
            break;
    }
    asset_removeCacheSlot(arg0);
    return sp24;
}

s32 asset_defragEntry(unkD_8012B800 *arg0) {
    switch (arg0->unk0_1) {
        case 1:
        case 9:
            return 0;
        case 3:
        case 4:
        case 5:
        case 8:
            if (func_800D5E94(arg0->unk4) == 0) {
                arg0->unk4 = asset_defragPointer(arg0->unk4, 1);
            }
            return 1;
        case 6:
        case 7:
            if ((s32) (arg0->unk0_5 + 1) < func_8001211C()) {
                arg0->unk4 = asset_defragPointer(arg0->unk4, 1);
                return 1;
            }
            return 0;
        case 2:
            if ((s32) (arg0->unk0_5 + 1) < func_8001211C()) {
                if (func_800D5E94(arg0->unk4) == 0) {
                    arg0->unk4 = asset_defragPointer(arg0->unk4, 1);
                }
                break;
            }
            if (!arg0->unk8_17 && !arg0->unk8_16 && !arg0->unk0_0) {
                if (func_800D5E94(arg0->unk4) == 0) {
                    arg0->unk4 = asset_defragPointer(arg0->unk4, 1);
                }
                return 1;
            }
            return 0;
    }
    return 0;
}

void asset_initCache(void) {
    s32 i;

    for (i = 0; i < 136; i++) {
        D_8012B800[i].unk0_1 = 0;
        D_8012B800[i].id = 0x3FFF;
        D_8012B800[i].unk4 = NULL;
    }
    D_8011B910 = -1;
    D_8012BE62 = 0;
}

void* asset_load(s32 id) {
    s32 index; // sp34
    u32 sp30;
    unkD_8012B800* sp2C;
    void* sp28;
    void* sp24;

    index = asset_findIndex(id);
    // If the asset is already loaded, return it.
    if (index != -1) {
        D_8011B910 = index;
        D_8012BE64 = id;
        sp2C = &D_8012B800[index];
        if (sp2C->unk0_1 == 2) {
            if (func_8001211C() == sp2C->unk0_5) {
                if (sp2C->unk8_17) {
                    sp2C->unk8_16 = 1;
                }
                else {
                    sp2C->unk8_17 = 1;
                }
            }
            else {
                if (func_8001211C() == sp2C->unk0_5 + 1) {
                    sp2C->unk0_0 = sp2C->unk8_17 || sp2C->unk8_16;
                }
                sp2C->unk8_17 = 1;
                sp2C->unk8_16 = 0;
            }
        }
        sp2C->unk0_5 = func_8001211C();
        return sp2C->unk4;
    }
    // Otherwise, try to load the asset.
    else {
        // No free asset slots, so the asset can't be loaded.
        if (D_8012BE62 >= (u32)ARRLEN(D_8012B800) - 1) {
            return NULL;
        }
        sp30 = asset_getType(id);
        sp28 = asset_loadById(id);
        if (sp28 == 0) {
            D_8012BE64 = 0;
            return NULL;
        }
        index = asset_addCacheSlot(id);
        sp2C = &D_8012B800[index];
        D_8012BE62++;
        D_8011B910 = index;
        sp2C->unk0_5 = func_8001211C();
        sp2C->unk4 = sp28;
        sp2C->unk8_12 = 0;
        sp2C->unk8_8 = 0;
        sp2C->id = id;
        D_8012BE64 = id;
        switch (sp30) {
        case 0:
            sp2C->unk0_1 = 2;
            sp2C->unk8_17 = 1;
            sp2C->unk8_16 = 0;
            sp2C->unk8_0 = 0;
            if (sp2C->unk4->unk2C != 0) {
                sp24 = (u8*)sp2C->unk4 + sp2C->unk4->unk2C;
            }
            else {
                sp24 = NULL;
            }
            if (sp24 != NULL) {
                sp2C->unk8_0 = modelRender_newTextureAnim();
                modelRender_copyTextureAnim(sp2C->unk8_0, sp24);
            }
            break;
        case 1:
            sp2C->unk0_1 = 1;
            break;
        case 3:
        case 10:
            sp2C->unk0_1 = 4;
            break;
        case 5:
            sp2C->unk0_1 = 3;
            break;
        case 6:
            sp2C->unk0_1 = 5;
            break;
        case 7:
            sp2C->unk0_1 = 6;
            break;
        case 8:
            sp2C->unk0_1 = 7;
            break;
        case 2:
            sp2C->unk0_1 = 8;
            break;
        case 9:
            sp2C->unk0_1 = 9;
            break;
        }
        return sp28;
    }
}

void *asset_getLoaded(s32 arg0) {
    s32 index;

    index = asset_findIndex(arg0);
    if (index != -1) {
        D_8012BE64 = arg0;
        if (D_8012B800[index].unk0_1 == 2) {
            if (D_8012B800[index].unk0_5 == func_8001211C()) {
                if (D_8012B800[index].unk8_17) {
                    D_8012B800[index].unk8_16 = 1;
                } else {
                    D_8012B800[index].unk8_17 = 1;
                }
            } else {
                D_8012B800[index].unk8_17 = 1;
            }
        }
        D_8012B800[index].unk0_5 = func_8001211C();
        return D_8012B800[index].unk4;
    }
    return NULL;
}

s32 asset_isLoaded(s32 arg0) {
    if (asset_findIndex(arg0) != -1) {
        return 1;
    }
    return 0;
}

void asset_freeUnused(void) {
    s32 i;

    for (i = D_8012BE62 - 1; i >= 0; i--) {
        if ((s32)D_8012B800[i].id < 0x1DDD || (s32)D_8012B800[i].id >= 0x1ED8) {
            asset_releaseEntry(&D_8012B800[i]);
        }
    }
}

s32 asset_free(s32 asset_id)
{
    s32 temp_v0;

    temp_v0 = asset_findIndex(asset_id);
    if (temp_v0 != -1)
    {
        if ((D_8012B800[temp_v0].unk8_12) != 0)
        {
            return 1;
        }
        return asset_releaseEntry(&D_8012B800[temp_v0]);
    }
    return 2;
}

void asset_defragSome(void) {
    s32 i;
    s32 cnt;
    unkD_8012B800 *temp_a0;

    i = 0;
    cnt = 0;
    do {
        temp_a0 = &D_8012B800[D_8012BE60];
        if (temp_a0->id != 0x3FFF && temp_a0->unk8_8 == 0) {
            asset_defragEntry(temp_a0);
            cnt++;
        }
        D_8012BE60++;
        i++;
        if (D_8012BE60 >= D_8012BE62) {
            D_8012BE60 = 0;
        }
    } while (i < 0x20 && cnt < 8);
}

// Frees loaded files that have not been used for a while, a few per call.
void func_800D6E54(s32 arg0) {
    static s32 cursor = 0;
    s32 count;
    s32 frame;
    f32 ratio;
    unkD_8012B800 *asset;

    ratio = D_8012BE62 * 0.007352941f;
    if (ratio > 0.85f || !jiggyscore_isMemoryLow() || arg0 != 1) {
        frame = func_8001211C() - func_800A9F14(arg0);
        count = (arg0 == 1) ? 8 : D_8012BE62 - 1;
        for (; count >= 0; count--) {
            asset = &D_8012B800[cursor];
            if (asset->unk0_1 && !asset->unk8_12) {
                if ((s32) asset->unk0_5 < frame ||
                    (arg0 == 3 && (asset->unk0_1 == 1 || asset->unk0_1 == 2 || asset->unk0_1 == 6 || (s32) asset->unk0_1 == 7 || (s32) asset->unk0_1 == 5 || (s32) asset->unk0_1 == 8))) {
                    asset_freeEntry(asset);
                    if (cursor > 0) {
                        cursor--;
                    }
                }
            }
            if (cursor >= D_8012BE62 - 1) {
                cursor = 0;
            } else {
                cursor++;
            }
        }
    }
}

void asset_updateLockCount(s32 index, s32 arg1) {
    if (arg1 != 0) {
        D_8012B800[index].unk8_12++;
    } else {
        D_8012B800[index].unk8_12--;
    }
}

void asset_setLastLoadedLocked(s32 arg0) {
    asset_updateLockCount(D_8011B910, arg0);
}

s32 asset_setLocked(s32 arg0, s32 arg1) {
    s32 index = asset_findIndex(arg0);
    if (index != -1) {
        asset_updateLockCount(index, arg1);
        return 1;
    }
    return 0;
}

s32 asset_getLockCount(s32 arg0) {
    s32 index = asset_findIndex(arg0);
    if (index != -1) {
        return D_8012B800[index].unk8_12;
    }
    return -1;
}

void asset_updatePinCount(s32 index, s32 arg1) {
    if (arg1 != 0) {
        D_8012B800[index].unk8_8++;
    } else {
        D_8012B800[index].unk8_8--;
    }
}

void asset_setLastLoadedPinned(s32 arg0) {
    asset_updatePinCount(D_8011B910, arg0);
}

s32 asset_setPinned(s32 arg0, s32 arg1) {
    s32 index = asset_findIndex(arg0);
    if (index != -1) {
        asset_updatePinCount(index, arg1);
        return 1;
    }
    return 0;
}

void *asset_copyToCache(s32 arg0) {
    s32 index;
    s32 pad[2];

    index = asset_findIndex(arg0);
    if (index == -1) {
        return asset_load(arg0);
    }
    D_8011B910 = index;
    D_8012B800[index].unk0_5 = func_8001211C();
    if (asset_copyToBuffer(arg0, D_8012B800[index].unk4, asset_getSize(arg0))) {
        return D_8012B800[index].unk4;
    }
    return NULL;
}

u8 asset_getModelVariant(s32 arg0) {
    s32 index;

    index = asset_findIndex(arg0);
    if (index != -1 && D_8012B800[index].unk0_1 == 2) {
        return D_8012B800[index].unk8_0;
    }
    return 0;
}

s32 asset_getAssetType(s32 arg0)
{
    return asset_getType(arg0);
}

void func_800D73AC()
{
    asset_isCompressed();
}

s32 asset_isCached(s32 id) {
    s32 ret;

    if (asset_findIndex(id) == -1) {
        ret = FALSE;
    } else {
        ret = TRUE;
    }
    return ret;
}

Struct_8012BE70 *spline_getContext(void) {
    return &D_8012BE70;
}

void func_800D740C(void) {
    D_8012BE70.unk18C = 0;
}

void spline_initSystem()
{
    _glsplineDll_init(&D_8012BE70);
}

void spline_freeSystem()
{
    _glsplineDll_free(&D_8012BE70);
}

void spline_reset()
{
    spline_freeSystem();
    spline_initSystem();
}

s32 spline_addEntry(s16 arg0, s16 arg1) {
    s16 *splines;
    s16 *nodes;

    D_8012BE70.unk188++;
    splines = heap_reallocHandle(D_8012BE70.unk184, D_8012BE70.unk188 * sizeof(s16));
    nodes = heap_reallocHandle(D_8012BE70.unk186, D_8012BE70.unk188 * sizeof(s16));
    splines[D_8012BE70.unk188 - 1] = arg0;
    nodes[D_8012BE70.unk188 - 1] = arg1;
    return D_8012BE70.unk188 - 1;
}

void *spline_get(s32 arg0) {
    if (arg0 == -1) {
        return NULL;
    }
    return heap_getHandlePointer(((s16 *)heap_getHandlePointer(D_8012BE70.unk184))[arg0]);
}

SplineNode *spline_getNodes(s32 arg0) {
    s16 *table;
    SplineNodeList *list;

    table = heap_getHandlePointer(D_8012BE70.unk186);
    if (arg0 == -1) {
        return NULL;
    }
    list = heap_getHandlePointer(table[arg0]);
    if (list->count == 0) {
        return NULL;
    }
    return list->nodes;
}

s32 spline_countNodesBefore(s32 arg0, f32 arg1) {
    s16 *table;
    SplineNodeList *list;
    SplineNode *node;
    SplineNode *end;
    s32 i;

    table = heap_getHandlePointer(D_8012BE70.unk186);
    if (arg0 == -1) {
        return 0;
    }
    list = heap_getHandlePointer(table[arg0]);
    if (list->count == 0) {
        return 0;
    }
    node = list->nodes;
    end = list->count + list->nodes;
    for (i = 0; node < end && (node->unk0 < arg1 || (arg1 == 1.0f && node->unk0 == 1.0f)); i++) {
        node++;
    }
    return i;
}

f32 spline_getSpeedForDuration(s32 arg0, s32 arg1, s32 arg2) {
    return spline_getSpeed(spline_get(arg0), arg1, 1.0f) / ((f32)arg2 / 4);
}

void spline_setPathFacingMode(Actor *actor, s32 arg1) {
    Struct_1EAF950_80105494 *temp_v0 = (Struct_1EAF950_80105494 *)actor_getPathState(actor);

    switch (arg1) {
        case 1:
            temp_v0->unk28_0 = 0;
            temp_v0->unk24_6 = 0;
            temp_v0->unk24_13 = TRUE;
            temp_v0->unk24_15 = TRUE;
            temp_v0->unk24_14 = TRUE;
            break;
        case 2:
            temp_v0->unk28_0 = 0;
            temp_v0->unk24_6 = 0;
            temp_v0->unk24_13 = FALSE;
            temp_v0->unk24_15 = FALSE;
            break;
        case 3:
            temp_v0->unk28_0 = 0;
            temp_v0->unk24_6 = 0;
            temp_v0->unk24_13 = FALSE;
            temp_v0->unk24_15 = TRUE;
            break;
        case 4:
            temp_v0->unk28_0 = 0;
            temp_v0->unk24_6 = 0;
            temp_v0->unk24_13 = FALSE;
            temp_v0->unk24_14 = FALSE;
            break;
        case 5:
            temp_v0->unk28_0 = 0;
            temp_v0->unk24_6 = 0;
            temp_v0->unk24_13 = FALSE;
            temp_v0->unk24_14 = TRUE;
            break;
        case 6:
            temp_v0->unk28_0 = 0;
            temp_v0->unk24_6 = 0;
            temp_v0->unk24_13 = FALSE;
            temp_v0->unk24_15 = FALSE;
            temp_v0->unk24_14 = FALSE;
            break;
        case 7:
            temp_v0->unk28_0 = 0;
            temp_v0->unk24_6 = 0;
            temp_v0->unk24_13 = FALSE;
            temp_v0->unk24_15 = TRUE;
            temp_v0->unk24_14 = TRUE;
            break;
    }
}

void func_800D7900(s32 arg0) 
{
}
void spline_aimActorAtPoint(Actor *arg0, f32 arg1[3]) {
    f32 sp1C[3];

    camera_getLookRotation(sp1C, arg1, arg0->position);
    arg0->unk54 = sp1C[1];
    arg0->unk50 = sp1C[0];
}

void spline_updatePathFacing(Actor *arg0, s32 arg1, s32 arg2, s32 arg3) {
    Struct_1EAF950_80105494 *path;
    f32 sp70[3];
    f32 sp64[3];
    Struct_8012C014 *target;
    f32 sp54[3];
    s32 i;
    s32 pad;
    f32 sp40[3];
    f32 time;
    f32 ratio;

    path = (Struct_1EAF950_80105494 *)actor_getPathState(arg0);
    if (arg1 & 0x300) {
        spline_getFacing(spline_get(path->unk0_1), path->unkC, sp70, sp64);
        if (arg1 & 1) {
            if (arg1 & 0x100) {
                arg0->unk54 = sp64[1];
            }
            if (arg1 & 0x200) {
                arg0->unk50 = sp64[0];
            }
        } else {
            if (arg1 & 0x100) {
                if (sp64[1] >= 180.0f) {
                    arg0->unk54 = sp64[1] - 180.0f;
                } else {
                    arg0->unk54 = sp64[1] + 180.0f;
                }
            }
            if (arg1 & 0x200) {
                arg0->unk50 = 360.0f - sp64[0];
            }
        }
    }
    if (path->unk24_6 != 0) {
        target = D_8012BE70.unk1A4 - 1 + path->unk24_6;
        if (target->unk0_30) {
            for (i = 0; i < 3; i++) {
                sp54[i] = target->unk2[i];
            }
        } else {
            for (i = 0; i < 3; i++) {
                sp54[i] = target->unk8->unk0->unk4[i];
            }
        }
        spline_aimActorAtPoint(arg0, sp54);
    } else if (path->unk28_0 != 0) {
        spline_aimActorAtPoint(arg0, actorList_getFromMarker(D_8012BE70.unk100[path->unk28_0])->position);
    } else if (path->unk24_13) {
        activePlayer_getCoords(sp40);
        spline_aimActorAtPoint(arg0, sp40);
    } else {
        time = path->unk44_31 ? D_8012BE70.unk190 : path->unkC;
        if (path->unk38 <= time && time < path->unk3C) {
            ratio = (time - path->unk38) / (path->unk3C - path->unk38);
            if (path->unk44_29 & 1) {
                if (arg1 & 0x800) {
                    arg0->unk54 = ml_normalizeAngle_f(ml_balancedNormalizeAngle_diff_f(path->unk40_23, path->unk40_14) * ratio + path->unk40_14);
                }
                if (arg1 & 0x1000) {
                    arg0->unk50 = ml_normalizeAngle_f(ml_balancedNormalizeAngle_diff_f(path->unk44_20, path->unk40_5) * ratio + path->unk40_5);
                }
            }
            if (path->unk44_29 & 2) {
                path->unk14 = (path->unk34 - path->unk30) * ratio + path->unk30;
            }
        } else if (path->unk38 != 0.0f || path->unk3C != 0.0f) {
            path->unk38 = 0;
            path->unk44_31 = FALSE;
            path->unk3C = 0;
        }
    }
    func_800D7900(arg0);
    arg0->rotation[1] = arg0->unk54;
    arg0->rotation[0] = arg0->unk50;
}

s32 spline_getFacingFlags(Actor *arg0) {
    Struct_1EAF950_80105494 *path;

    path = (Struct_1EAF950_80105494 *)actor_getPathState(arg0);
    return (path->unk24_15 ? 0x800 : 0x100) + (path->unk24_14 ? 0x1000 : 0x200);
}

s32 spline_triggerNodes(Actor *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    s16 *table;
    Struct_1EAF950_80105494 *path;
    SplineNodeList *list;
    SplineNode *node;
    s32 result;
    SplineNode *end;
    f32 time;

    table = heap_getHandlePointer(D_8012BE70.unk186);
    result = 0;
    path = (Struct_1EAF950_80105494 *)actor_getPathState(arg0);
    list = heap_getHandlePointer(table[arg1]);
    if (list->count == 0) {
        return 0;
    }
    node = ((arg2 == -9999) ? list->count - 1 : arg2) + list->nodes;
    end = ((arg3 == -9999) ? list->count + arg4 : arg3) + list->nodes;
    for (; node != end && result != 1; node += arg5) {
        if ((arg5 > 0 && !node->unk10_0) || (arg5 < 0 && node->unk10_0 == 1)) {
            if (D_8011B920 == 1) {
                time = path->unkC;
            }
            result = _glsplinenode_trigger(&D_8012BE70, arg0, node, list);
            if (path->unk38 != 0.0f || path->unk3C != 0.0f) {
                if (!(path->unk38 <= path->unkC && path->unkC < path->unk3C)) {
                    path->unk38 = 0.0f;
                    path->unk3C = 0.0f;
                }
            }
        }
    }
    if (D_8011B920 == 1 && result == 1) {
        path->unkC = 0.00001f + time;
    }
    return result;
}

s32 spline_stepPath(Actor *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 sp5C;
    s32 sp58;
    s32 sp54;
    Struct_1EAF950_80105494 *path;
    f32 speed;
    Unk800C7A68 *spline;
    s32 pad;
    s32 sp40;
    s32 temp;

    sp54 = 0;
    path = (Struct_1EAF950_80105494 *)actor_getPathState(arg0);
    speed = path->unk14;
    if (path->unk0_1 == -1) {
        return 0;
    }
    path->unk10 = path->unkC;
    sp5C = spline_countNodesBefore(path->unk0_1, path->unkC);
    if (path->unk20 == 0.0f && path->unk24_9 == 0 && path->unk28_7 == 0 && path->unk28_18 == 0 && path->unk2C == 0.0f) {
        spline = heap_getHandlePointer(((s16 *)heap_getHandlePointer(D_8012BE70.unk184))[path->unk0_1]);
        path->unkC = spline_advanceProgressTowardTarget(spline, path->unkC, speed, &sp54);
        spline_getPointAtProgress(spline, path->unkC, arg0->position);
    } else {
        if (path->unk20 != 0.0f) {
            path->unk20 -= path->unk18_30 ? _glintrosyncDll_getTimeDelta() : time_getDelta();
            if (path->unk20 < 0.0f) {
                path->unk20 = 0.0f;
            }
        }
        if (path->unk28_7 != 0 && flag_getValue(_seqdefine_getFlagId(path->unk28_7 - 1))) {
            if (path->unk28_6) {
                path->unk28_6 = FALSE;
                flag_setValueFalse(_seqdefine_getFlagId(path->unk28_7 - 1));
            }
            path->unk28_7 = 0;
        }
        if (path->unk28_18 != 0 && D_8012BE70.unk0[path->unk28_18 - 1] == 0) {
            path->unk28_18 = 0;
        }
        if (path->unk2C > 0.0f && _capod_entrypoint_16(path->unk2C)) {
            path->unk2C = 0.0f;
        }
    }
    sp58 = spline_countNodesBefore(path->unk0_1, path->unkC);
    if (!path->unk0_0) {
        path->unk0_0 = TRUE;
        arg0->rotation[1] = arg0->unk54;
        arg0->rotation[0] = arg0->unk50;
    }
    if (sp5C == sp58 && sp54 == 0) {
        spline_updatePathFacing(arg0, arg1, arg2, arg3);
        return 1;
    }
    sp40 = spline_getFacingFlags(arg0);
    if (speed > 0.0f) {
        if (sp54 == 0) {
            if (spline_triggerNodes(arg0, path->unk0_1, sp5C, sp58, 0, 1) == 2) {
                D_8012BE70.unk18C = 1;
            }
        } else if (spline_triggerNodes(arg0, path->unk0_1, sp5C, -9999, 0, 1) == 0) {
            spline_triggerNodes(arg0, path->unk0_1, spline_countNodesBefore(path->unk0_1, spline_getEndProgress(spline_get(path->unk0_1))), sp58, 0, 1);
        }
    } else if (speed < 0.0f) {
        if (sp54 == 0) {
            spline_triggerNodes(arg0, path->unk0_1, sp5C - 1, sp58 - 1, 0, -1);
        } else if (spline_triggerNodes(arg0, path->unk0_1, sp5C - 1, -1, 0, -1) == 0) {
            spline_triggerNodes(arg0, path->unk0_1, -9999, sp58 - 1, 0, -1);
        }
    }
    temp = spline_getFacingFlags(arg0);
    if (sp40 == temp || (sp40 != temp && sp40 != (arg1 & 0x3F00))) {
        spline_updatePathFacing(arg0, arg1, arg2, arg3);
    } else {
        spline_updatePathFacing(arg0, (arg1 & ~0x3F00) | (temp & 0x3F00), arg2, arg3);
    }
    return 1;
}

s32 spline_updatePath(Actor *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 pad_top;
    u8 *sp30;
    s32 var_s1;
    s32 var_v1;

    var_s1 = 0;
    sp30 = (u8 *)actor_getPathState(arg0);
    do {
        D_8012BE70.unk18C = 0;
        var_s1 += spline_stepPath(arg0, arg1, arg2, arg3);
    } while (D_8012BE70.unk18C != 0);
    if (*sp30 != 0) {
        _glsplinecs_updateScript(&D_8012BE70, arg0);
    }
    if (var_s1 != 0) {
        var_v1 = 1;
    } else {
        var_v1 = 0;
    }
    return var_v1;
}

void spline_setOrigin(s32 id, f32 *src) {
    ml_vec3f_copy((f32 *)((u8 *)spline_get(id) + 0x14), src);
}

void spline_defrag(void) {
    s32 i;

    if (D_8012BE70.unk1A4 != NULL) {
        D_8012BE70.unk1A4 = defrag(D_8012BE70.unk1A4);
    }
    i = 0;
    if (D_8012BE70.unk188 > 0) {
        do {
            i++;
        } while (i < D_8012BE70.unk188);
    }
    if (D_8012BE70.unk19C != NULL) {
        D_8012BE70.unk19C = defrag(D_8012BE70.unk19C);
    }
}

void spline_getPosition(s32 arg0, f32 arg1, f32 *arg2) {
    spline_getPointAtProgress(heap_getHandlePointer(((s16 *)heap_getHandlePointer(D_8012BE70.unk184))[arg0]), arg1, arg2);
}

void spline_updateTimer(void) {
    f32 delta;

    D_8012BE70.unk194 = D_8012BE70.unk190;
    if (D_8012BE70.unk1A8 != 0) {
        delta = _glintrosyncDll_getTimeDelta();
    } else {
        delta = time_getDelta();
    }
    D_8012BE70.unk190 += delta * 60.0f;
}

void spline_loadScripts()
{
    _glsplineDll_loadScripts(&D_8012BE70);
}

void spline_setTargetMarker(s32 *src, s32 i) {
    D_8012BE70.unk100[i] = *src;
}

s32 func_800D87EC(s32 i) {
    return D_8012BE70.unk100[i];
}

void func_800D8800(void) {
}

void spline_removeFacingTarget(s32 id) {
    if (id != 0) {
        D_8012BE70.unk1A4[id - 1].unk0_31 = FALSE;
    }
}
