#ifndef __CORE2_1EAF950_H__
#define __CORE2_1EAF950_H__

#include <common.h>
#include "ba/playerstate.h"

#include "ba/anim.h"
#include "ba/key.h"
#include "core1/1E29B60.h"
#include "core1/1E2B200.h"
#include "core1/1E32FE0.h"
#include "core2/1E691A0.h"
#include "core2/1E7E9A0.h"
#include "core2/1EA1270.h"
#include "core2/1EAAD80.h"
#include "core2/1EAED30.h"
#include "core2/1EB2840.h"
#include "core2/1EB3750.h"
#include "core2/1EB52C0.h"
#include "core2/1EC8070.h"
#include "core2/1ECB0F0.h"
#include "core2/1EDFED0.h"
#include "freelist.h"
#include "memory.h"
#include "vector.h"
#include "AssetStructs.h"




typedef struct {
    u32 unk0_5 : 27; // <<  5
    u32 unk0_1 : 4;  // <<  1
    u32 unk0_0 : 1;  // <<  0
    ModelBin* unk4; //Can be ModelBin but also other Asset structs
    u32 id : 14;       // << 18
    u32 unk8_17 : 1;   // << 17
    u32 unk8_16 : 1;   // << 16
    u32 unk8_12 : 4;   // << 12
    u32 unk8_8 : 4;    // <<  8
    u32 unk8_0 : 8;    // <<  0
} unkD_8012B800;

extern unkD_8012B800 D_8012B800[136];
extern s16 D_8012BE62;

s32 asset_addCacheSlot(s32);
void asset_removeCacheSlot(unkD_8012B800*);
s32 asset_findIndex(s32);
void func_800D62E4(AssetId);
s32 asset_releaseEntry(unkD_8012B800*);
void asset_initCache(void);
//Load Asset
void *asset_load(s32 a0);
void asset_freeUnused(void);
s32 asset_free(s32);
void asset_defragSome(void);
void asset_setLastLoadedLocked(s32);
s32 asset_setLocked(s32, s32);
void asset_setLastLoadedPinned(s32);
s32 asset_setPinned(s32, s32);
u8 asset_getModelVariant(s32);
s32 asset_getAssetType(s32);
void func_800D740C();
void *spline_get(s32);
void spline_defrag(void);
void spline_removeFacingTarget(s32 id);

#endif