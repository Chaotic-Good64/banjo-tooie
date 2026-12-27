#include "common.h"

typedef struct {
    u8 pad0[0x14];
} Struct_gccubeDll_B8_A;

typedef struct {
    u8 pad0[0xC];
} Struct_gccubeDll_B8_8;

typedef struct {
    u8 pad0[0x14];
} Struct_gccubeDll_230_A;

typedef struct {
    u8 pad0[0xC];
} Struct_gccubeDll_230_8;

typedef struct {
    u8 pad0[8];
} Struct_gccubeDll_cube;

typedef struct {
    u8 pad0[0x10];
    u32 unk10_21 : 11;
    u32 pad10_0 : 21;
} Struct_gccubeDll_prop;

typedef struct {
    Struct_gccubeDll_cube *cubes;
    s32 min[3];
    s32 max[3];
    s32 stride[2];
    s32 count;
    s32 size[3];
    Struct_gccubeDll_cube unk34;
    s16 unk3C;
    f32 unk40;
    void *unk44;
} Struct_gccubeDll_map;

void mapModel_scaleBounds(s32 *, s32 *, s32);
s32 _gcmapDll_getCubeSize();
void cube_reset(Struct_gccubeDll_cube *, s32 *);
void mapCollision_setSearchRadius(f32);
void collision_setProviders(void *, void *, void *);
void mapCollision_findLineHit(void);
void mapCollision_findSweptSphereHit(void);
void mapCollision_findSphereHit(void);
void _gspropsDll_collectActorProps(Struct_gccubeDll_cube *, s32 *, s32 *);
void _gspropsDll_spawnPropActors(s32 *, s32);
void _gspropsDll_spawnPropEffects(Struct_gccubeDll_cube *, s32);
void cube_getRange(Struct_gccubeDll_cube **, Struct_gccubeDll_cube **);
Struct_gccubeDll_prop *cube_getNodeProps(Struct_gccubeDll_cube *);
Struct_gccubeDll_prop *cube_getNodePropsEnd(Struct_gccubeDll_cube *);
void ml_getdiff_vec3i(s32 *, s32 *, s32 *);
s32 map_getCurrent(void);
void gsPropCtrl_init(void);
void func_800E9708();
void gcbound_mergeBounds();
void gcbound_updateTables();
void gcbound_updateAllBounds();
void *heap_alloc(s32);
void heap_free(void *);
volatile unsigned short cube_clearProps(void *);
s32 gsPropCtrl_load();                                  /* extern */
s32 _gccollectDll_processCubeProps(s32);

void gccubeDll_loadMakerProps(s32 arg0, s32 arg1);
void gccubeDll_loadSavedProps(s32 arg0, s32 arg1);
void gccubeDll_readPropData(s32 file_ptr, s32 cube);
void gccubeDll_loadPropControls(s32 arg0, s32 arg1);

void gccubeDll_spawnPropActors(Struct_gccubeDll_map *map) {
    s32 i;
    s32 list[500];
    Struct_gccubeDll_cube *cube;
    s32 count;

    for (i = 0; i < 500; i++) {
        list[i] = 0;
    }
    count = 0;
    for (cube = map->cubes; cube < map->count + map->cubes; cube++) {
        _gspropsDll_collectActorProps(cube, list, &count);
    }
    _gspropsDll_spawnPropActors(list, count);
}

void gccubeDll_loadMakerProps(s32 arg0, s32 arg1) {
    u8 count;
    s32 i;
    Struct_gccubeDll_B8_A *sp34;
    Struct_gccubeDll_B8_8 *sp30;

    if (_gsmaker_readByteTag(arg0, 0xA, &count)) {
        sp34 = heap_alloc(count * sizeof(Struct_gccubeDll_B8_A));
        _gsmaker_readBytesTag(arg0, 0xB, sp34, count * sizeof(Struct_gccubeDll_B8_A));
        for (i = 0; i < count && !arg1; i++) {
            _gspropsDll_addNodeProp(&sp34[i]);
        }
        heap_free(sp34);
    }
    if (_gsmaker_readByteTag(arg0, 8, &count)) {
        sp30 = heap_alloc(count * sizeof(Struct_gccubeDll_B8_8));
        _gsmaker_readBytesTag(arg0, 9, sp30, count * sizeof(Struct_gccubeDll_B8_8));
        for (i = 0; i < count && !arg1; i++) {
            _gspropsDll_addSpriteProp(&sp30[i]);
        }
        heap_free(sp30);
    }
}

void gccubeDll_loadSavedProps(s32 arg0, s32 arg1) {
    s32 count;
    s32 i;
    Struct_gccubeDll_230_A *sp34;
    Struct_gccubeDll_230_8 *sp30;

    if (_gsmaker_readIntTag(arg0, 0xA, &count)) {
        sp34 = heap_alloc(count * sizeof(Struct_gccubeDll_230_A));
        _gsmaker_readBytes(arg0, sp34, count * sizeof(Struct_gccubeDll_230_A));
        for (i = 0; i < count && !arg1; i++) {
            _gspropsDll_addNodeProp(&sp34[i]);
        }
        heap_free(sp34);
    }
    if (_gsmaker_readIntTag(arg0, 8, &count)) {
        sp30 = heap_alloc(count * sizeof(Struct_gccubeDll_230_8));
        _gsmaker_readBytes(arg0, sp30, count * sizeof(Struct_gccubeDll_230_8));
        for (i = 0; i < count && !arg1; i++) {
            _gspropsDll_addSpriteProp(&sp30[i]);
        }
        heap_free(sp30);
    }
}

void gccubeDll_readPropData(s32 file_ptr, s32 cube) {
    s32 pad[3];

    while (!_gsmaker_isExpectedTag(file_ptr, 1)) {
        if (_gsmaker_readIntsTag(file_ptr, 0, pad, 3)) {
            _gsmaker_readInts(file_ptr, pad, 3);
        } else if (!_gsmaker_readIntsTag(file_ptr, 2, pad, 3)
                   && _gsmaker_isExpectedTag(file_ptr, 3)) {
            gccubeDll_loadMakerProps(file_ptr, cube);
        }
    }
}

void gccubeDll_init(Struct_gccubeDll_map *map) {
    s32 cur[3];
    s32 diff[3];
    s32 i;
    Struct_gccubeDll_cube *cube;

    map->unk3C = _gcmapDll_getCubeSize();
    map->unk40 = 1.0f / map->unk3C;
    mapModel_scaleBounds(map->min, map->max, map->unk3C);
    for (i = 0; i < 3; i++) {
        map->size[i] = map->max[i] - map->min[i] + 1;
    }
    map->stride[0] = map->size[0];
    map->stride[1] = map->stride[0] * map->size[1];
    map->count = map->stride[1] * map->size[2];
    map->cubes = heap_alloc(map->count * sizeof(Struct_gccubeDll_cube));
    map->unk44 = heap_alloc(map->count);
    for (cur[0] = map->min[0]; cur[0] <= map->max[0]; cur[0]++) {
        for (cur[1] = map->min[1]; cur[1] <= map->max[1]; cur[1]++) {
            for (cur[2] = map->min[2]; cur[2] <= map->max[2]; cur[2]++) {
                ml_getdiff_vec3i(diff, cur, map->min);
                cube = diff[1] * map->stride[0] + (diff[0] + (diff[2] * map->stride[1] + map->cubes));
                cube_reset(cube, cur);
            }
        }
    }
    cube_reset(&map->unk34, NULL);
    mapCollision_setSearchRadius(map_getCurrent() == 0xD7 ? 1000.0f : 200.0f);
    collision_setProviders(mapCollision_findLineHit, mapCollision_findSweptSphereHit, mapCollision_findSphereHit);
    gsPropCtrl_init();
    func_800E9708();
}

void gccubeDll_free(u8 *arg0)
{
  s8 *new_var;
  u32 var_s0;
  var_s0 = *((u32 *) (((s8 *) arg0) + 0));
  if (var_s0 < ((u32) (((*((s32 *) (((s8 *) arg0) + 0x24))) * 8) + var_s0)))
  {
    do
    {
      cube_clearProps((void *) var_s0);
      var_s0 += 8;
    }
    while (var_s0 < ((u32) ((*((u32 *) (((s8 *) arg0) + 0))) + ((*((s32 *) (((s8 *) arg0) + 0x24))) * 8))));
  }
  cube_clearProps(arg0 + 0x34);
  heap_free((void *) (*((u32 *) (((s8 *) arg0) + 0))));
  *((u32 *) (((s8 *) arg0) + 0)) = 0U;
  heap_free(*((void **) (((s8 *) arg0) + 0x44)));
  new_var = (s8 *) arg0;
  if (!arg0)
  {
  }
  *((void **) (new_var + 0x44)) = NULL;
}

void gccubeDll_loadCubeProps(s32 arg0, s32 arg1) {
    s32 cur[3];
    s32 start[3];
    s32 end[3];

    _gsmaker_readIntsTag(arg1, 1, start, 3);
    _gsmaker_readInts(arg1, end, 3);
    for (cur[0] = start[0]; cur[0] <= end[0]; cur[0]++) {
        for (cur[1] = start[1]; cur[1] <= end[1]; cur[1]++) {
            for (cur[2] = start[2]; cur[2] <= end[2]; cur[2]++) {
                gccubeDll_readPropData(arg1, 0);
            }
        }
    }
    _gsmaker_isExpectedTag(arg1, 0);
    gccubeDll_loadPropControls(arg0, arg1);
}

void gccubeDll_loadSavedCubeProps(s32 arg0, s32 arg1) {
    gccubeDll_loadSavedProps(arg1, 0);
    _gsmaker_isExpectedTag(arg1, 1);
    gccubeDll_loadPropControls(arg0, arg1);
}

void gccubeDll_loadPropControls(s32 arg0, s32 arg1) {
    gsPropCtrl_load();
}

void gccubeDll_updateCollectables(u8 *arg0)
{
  int new_var;
  s32 var_s0;
  new_var = 1;
  var_s0 = 0;
  if ((*((s32 *) (((s8 *) arg0) + 0x24))) > 0)
  {
    do
    {
      _gccollectDll_processCubeProps((*((s32 *) (((s8 *) arg0) + 0))) + (var_s0 * 8));
      var_s0 += new_var;
    }
    while (var_s0 < (*((s32 *) (((s8 *) arg0) + 0x24))));
  }
}

void gccubeDll_updatePropEffects(Struct_gccubeDll_map *map) {
    s32 i;

    for (i = 0; i < map->count; i++) {
        _gspropsDll_spawnPropEffects(&map->cubes[i], 0);
    }
    gcbound_mergeBounds();
    for (i = 0; i < map->count; i++) {
        _gspropsDll_spawnPropEffects(&map->cubes[i], 1);
    }
    gcbound_updateTables();
    gcbound_updateAllBounds();
}

u32 gccubeDll_getMaxPropId(void) {
    u32 max = 0;
    Struct_gccubeDll_cube *cube;
    Struct_gccubeDll_cube *end;
    Struct_gccubeDll_prop *prop;
    Struct_gccubeDll_prop *propEnd;

    for (cube_getRange(&cube, &end); cube < end; cube++) {
        prop = cube_getNodeProps(cube);
        propEnd = cube_getNodePropsEnd(cube);
        for (; prop < propEnd; prop++) {
            if (max < prop->unk10_21) {
                max = prop->unk10_21;
            }
        }
    }
    return max;
}
