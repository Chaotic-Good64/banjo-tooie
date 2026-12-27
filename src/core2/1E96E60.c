#include "core2/1E96E60.h"

typedef struct {
    s16 unk0[4];
} Cube_1E96E60;

typedef struct {
    Cube_1E96E60 *cubes;
    s32 min[3];
    s32 max[3];
    s32 stride[2];
    s32 count;
    s32 width[3];
    Cube_1E96E60 unk34;
    s16 unk3C;
    u8 unk3E;
    f32 unk40;
    u8 *unk44;
} CubeList_1E96E60;

extern CubeList_1E96E60 D_80128410;
extern u8 D_80128444[];
extern s32 D_80128434;
extern f32 D_80128450;
extern u8 D_8012844E;
extern s32 D_80128538[];
void *cube_getAtCoordinates(s32 *);
s32 cube_getNearbyCubes(s32 *, s32 *);
s32 cube_getNodePropCount(s16 *);
void cube_init()
{
    _gccubeDll_init(&D_80128410);
}

s32 map_hasSectionFlag(s32);
void actor_buildVisibleModelDrawLists(s32);
void cube_buildVisiblePropLists(s32, CubeList_1E96E60 *);
void cube_draw(s32 arg0) {
    if (map_hasSectionFlag(0x200) != 0) {
        actor_buildVisibleModelDrawLists(arg0);
    } else {
        cube_buildVisiblePropLists(arg0, &D_80128410);
    }
}

void cube_free()
{
    _gccubeDll_free(&D_80128410);
}

extern s32 D_80128454;
void cube_defragPropPools(void);
void mapCubeCount_defrag(void);
void cube_defrag(void) {
    D_80128410.cubes = defrag(D_80128410.cubes);
    D_80128454 = defrag(D_80128410.unk44);
    cube_defragPropPools();
    mapCubeCount_defrag();
}

void cube_getIndex(s32 *arg0, f32 *arg1) {
    s32 i;

    for (i = 0; i < 3; i++) {
        if (arg1[i] >= 0.0f) {
            arg0[i] = arg1[i] * D_80128410.unk40;
        } else {
            arg0[i] = arg1[i] * D_80128410.unk40 + -1.0f;
        }
        if (arg0[i] < D_80128410.min[i]) {
            arg0[i] = D_80128410.min[i];
        }
        if (D_80128410.max[i] < arg0[i]) {
            arg0[i] = D_80128410.max[i];
        }
    }
}

void cube_getBounds(s32 *min, s32 *max, f32 *arg2, f32 *arg3, f32 radius) {
    s32 i;
    f32 value;

    for (i = 0; i < 3; i++) {
        value = ((arg2[i] <= arg3[i]) ? arg2[i] : arg3[i]) - radius;
        if (value >= 0.0f) {
            min[i] = value * D_80128410.unk40;
        } else {
            min[i] = value * D_80128410.unk40 + -1.0f;
        }
        if (min[i] < D_80128410.min[i]) {
            min[i] = D_80128410.min[i];
        }
        value = ((arg3[i] <= arg2[i]) ? arg2[i] : arg3[i]) + radius;
        if (value >= 0.0f) {
            max[i] = value * D_80128410.unk40;
        } else {
            max[i] = value * D_80128410.unk40 + -1.0f;
        }
        if (D_80128410.max[i] < max[i]) {
            max[i] = D_80128410.max[i];
        }
    }
}

void cube_getCoordinates(s32 arg0, s32 arg1[3]) {
    s32 index;
    s32 rem;
    s32 i;

    index = (arg0 - (s32) D_80128410.cubes) >> 3;
    arg1[2] = index / D_80128410.stride[1];
    rem = index - arg1[2] * D_80128410.stride[1];
    arg1[1] = rem / D_80128410.stride[0];
    arg1[0] = rem - arg1[1] * D_80128410.stride[0];
    for (i = 0; i < 3; i++) {
        arg1[i] += D_80128410.min[i];
    }
}

s32 cube_getIndexFromPointer(Cube_1E96E60 *cube) {
    return (cube == &D_80128410.unk34) ? -1 : cube - D_80128410.cubes;
}

s32 cube_findIndex(s32* arg0)
{
	s32 sp3C[3];
	s32 sp30[3];
	s32 i;
	for (i = 0; i < 3; i++) 
	{
		if (arg0[i] >= 0)
		{
			sp3C[i] = (s32)(arg0[i] * D_80128450);
		}
		else
		{
			sp3C[i] = (s32)((arg0[i] * D_80128450) + -1.0f);
		}
	}
	if ((sp3C[0] < D_80128410.min[0]) || (sp3C[1] < D_80128410.min[1]) || (sp3C[2] < D_80128410.min[2]) || (D_80128410.max[0] < sp3C[0]) || (D_80128410.max[1] < sp3C[1]) || (D_80128410.max[2] < sp3C[2]))
	{
		return -1;
	}
	ml_getdiff_vec3i(sp30, sp3C, D_80128410.min);
	return sp30[0] + (sp30[1] * D_80128410.stride[0]) + (sp30[2] * D_80128410.stride[1]);
}

void *cube_getAtCoordinates(s32 *arg0) {
    if (arg0[0] < D_80128410.min[0] || arg0[1] < D_80128410.min[1] || arg0[2] < D_80128410.min[2] || D_80128410.max[0] < arg0[0] || D_80128410.max[1] < arg0[1] || D_80128410.max[2] < arg0[2]) {
        return D_80128444;
    }
    return (arg0[1] - D_80128410.min[1]) * D_80128410.stride[0] + ((arg0[0] - D_80128410.min[0]) + ((arg0[2] - D_80128410.min[2]) * D_80128410.stride[1] + D_80128410.cubes));
}

s32 cube_getFromIndex(s32 index) {
    s32 result;

    if (index < 0) {
        result = (s32)D_80128444;
    } else {
        result = (index << 3) + (s32)D_80128410.cubes;
    }
    return result;
}

void cube_getAtIntegerPosition(s32* arg0)
{
    cube_getFromIndex(cube_findIndex(arg0));
}

void func_800BDBEC(f32 *pos) {
    s32 pos_w[3];
    pos_w[0] = pos[0];
    pos_w[1] = pos[1];
    pos_w[2] = pos[2];
    cube_getAtIntegerPosition(pos_w);
}

void *cube_getBoundary(void) {
    return D_80128444;
}

s32 func_800BDC50()
{
    return D_80128434;
}

extern s16 D_8012844C;

s16 cube_getSize(void) {
    return D_8012844C;
}


void cube_initProps(s32 arg0) {
    _gccubeDll_loadCubeProps(&D_80128410, arg0);
}


void cube_loadProps(s32 arg0) {
    _gccubeDll_loadSavedCubeProps(&D_80128410, arg0);
}

void cube_updateProps()
{
    _gccubeDll_spawnPropActors(&D_80128410);
}

void cube_updateCollectables()
{
    _gccubeDll_updateCollectables(&D_80128410);
}

void cube_updatePropEffects()
{
    _gccubeDll_updatePropEffects(&D_80128410);
}

extern s32 D_80128458[];

s32 *cube_getNearbyPropCubes(s32 *arg0) {
    s32 pad;
    s32 count;
    s32 start;
    s32 sp58[3];
    s32 sp4C[3];
    s32 index;

    for (index = 0; index < 3; index++) {
        sp58[index] = ((arg0[index] >= 0) ? arg0[index] * D_80128450 : arg0[index] * D_80128450) - D_80128410.min[index];
    }
    count = 0;
    if (sp58[0] > 0 && sp58[0] < D_80128410.width[0] - 1 && sp58[1] > 0 && sp58[1] < D_80128410.width[1] - 1 && sp58[2] > 0 && sp58[2] < D_80128410.width[2] - 1) {
        start = sp58[0] - 1 + (sp58[1] - 1) * D_80128410.stride[0] + (sp58[2] - 1) * D_80128410.stride[1];
        index = start;
        for (sp4C[0] = 0; sp4C[0] < 3; sp4C[0]++, index = start) {
            for (sp4C[1] = 0; sp4C[1] < 3; sp4C[1]++) {
                for (sp4C[2] = 0; sp4C[2] < 3; sp4C[2]++) {
                    if (cube_getNodePropCount((s16 *) (D_80128410.cubes + index))) {
                        D_80128458[count++] = (s32) (D_80128410.cubes + index);
                    }
                    index++;
                }
                index += D_80128410.stride[0];
                index -= 3;
            }
            start += D_80128410.stride[1];
        }
    } else {
        for (sp4C[0] = sp58[0] - 1; sp4C[0] < sp58[0] + 2; sp4C[0]++) {
            if (sp4C[0] >= 0 && sp4C[0] < D_80128410.width[0]) {
                for (sp4C[1] = sp58[1] - 1; sp4C[1] < sp58[1] + 2; sp4C[1]++) {
                    if (sp4C[1] >= 0 && sp4C[1] < D_80128410.width[1]) {
                        for (sp4C[2] = sp58[2] - 1; sp4C[2] < sp58[2] + 2; sp4C[2]++) {
                            if (sp4C[2] >= 0 && sp4C[2] < D_80128410.width[2]) {
                                index = sp4C[0] + sp4C[1] * D_80128410.stride[0] + sp4C[2] * D_80128410.stride[1];
                                if (cube_getNodePropCount((s16 *) (D_80128410.cubes + index))) {
                                    D_80128458[count++] = (s32) (D_80128410.cubes + index);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    D_80128458[count] = 0;
    return D_80128458;
}

s32 cube_getNearbyCubes(s32 *arg0, s32 *arg1) {
    s32 pad;
    s32 count;
    s32 start;
    s32 sp58[3];
    s32 sp4C[3];
    s32 index;

    for (index = 0; index < 3; index++) {
        sp58[index] = ((arg1[index] >= 0) ? arg1[index] * D_80128450 : arg1[index] * D_80128450) - D_80128410.min[index];
    }
    count = 0;
    if (sp58[0] > 0 && sp58[0] < D_80128410.width[0] - 1 && sp58[1] > 0 && sp58[1] < D_80128410.width[1] - 1 && sp58[2] > 0 && sp58[2] < D_80128410.width[2] - 1) {
        start = sp58[0] - 1 + (sp58[1] - 1) * D_80128410.stride[0] + (sp58[2] - 1) * D_80128410.stride[1];
        index = start;
        for (sp4C[0] = 0; sp4C[0] < 3; sp4C[0]++, index = start) {
            for (sp4C[1] = 0; sp4C[1] < 3; sp4C[1]++) {
                for (sp4C[2] = 0; sp4C[2] < 3; sp4C[2]++) {
                    if (cube_getPropCount((s16 *) (D_80128410.cubes + index))) {
                        arg0[count++] = (s32) (D_80128410.cubes + index);
                    }
                    index++;
                }
                index += D_80128410.stride[0];
                index -= 3;
            }
            start += D_80128410.stride[1];
        }
    } else {
        for (sp4C[0] = sp58[0] - 1; sp4C[0] < sp58[0] + 2; sp4C[0]++) {
            if (sp4C[0] >= 0 && sp4C[0] < D_80128410.width[0]) {
                for (sp4C[1] = sp58[1] - 1; sp4C[1] < sp58[1] + 2; sp4C[1]++) {
                    if (sp4C[1] >= 0 && sp4C[1] < D_80128410.width[1]) {
                        for (sp4C[2] = sp58[2] - 1; sp4C[2] < sp58[2] + 2; sp4C[2]++) {
                            if (sp4C[2] >= 0 && sp4C[2] < D_80128410.width[2]) {
                                index = sp4C[0] + sp4C[1] * D_80128410.stride[0] + sp4C[2] * D_80128410.stride[1];
                                if (cube_getPropCount((s16 *) (D_80128410.cubes + index))) {
                                    arg0[count++] = (s32) (D_80128410.cubes + index);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return count;
}

extern s32 D_801284C8[];
s32 *cube_getNearbyCubeList(f32 arg0[3]) {
    s32 sp1C[3];

    ml_vec3f_to_vec3i(sp1C, arg0);
    D_801284C8[cube_getNearbyCubes(D_801284C8, sp1C)] = 0;
    return D_801284C8;
}

s32 *cube_getNearbyCubesWithBoundary(f32 *position) {
    s32 sp1C[3];
    s32 count;

    ml_vec3f_to_vec3i(sp1C, position);
    count = cube_getNearbyCubes(D_80128538, sp1C);
    if (cube_getPropCount(D_80128444)) {
        D_80128538[count] = (s32) D_80128444;
        count++;
    }
    D_80128538[count] = 0;
    return D_80128538;
}

void cube_relinkProps(void) {
    Cube_1E96E60 *cube;
    Cube_1E96E60 *end;

    cube = D_80128410.cubes;
    end = &D_80128410.cubes[D_80128410.count];
    for (; cube < end; cube++) {
        cube_relinkActorProps(cube);
    }
    cube_relinkActorProps(D_80128444);
}

void cube_getRange(s32 *start, s32 *end) {
    *start = (s32) D_80128410.cubes;
    *end = (s32) (D_80128410.cubes + D_80128410.count);
}

extern s32 D_80128414[3];
extern s32 D_80128420[3];
void func_800BE554(s32 arg0[3], s32 arg1[3]) {
    ml_vec3i_copy(arg0, D_80128414);
    ml_vec3i_copy(arg1, D_80128420);
}

extern s32 D_8012842C[3];
extern s32 D_80128438[3];
void cube_getWorldBounds(s32 arg0[3], s32 arg1[3]) {
    ml_vec3i_copy(arg0, D_80128438);
    ml_vec3i_copy(arg1, D_8012842C);
}

u8 *cube_getId(Cube_1E96E60 *cube) {
    if (cube == &D_80128410.unk34) {
        return &D_8012844E;
    }
    return (cube - D_80128410.cubes) + D_80128410.unk44;
}
