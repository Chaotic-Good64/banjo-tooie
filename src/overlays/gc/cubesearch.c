#include "gc/cubesearch.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} Struct_retry_800EB880;

typedef struct {
    s16 unk0;
    s16 unk2;
    s32 unk4_1 : 31;
    u32 unk4_0 : 1;
    u8 pad8[8];
    u32 unk10_21 : 11;
    u32 unk10_10 : 11;
    u32 pad10_0 : 10;
} Struct_gccubesearch_18_prop;

extern Prop* B_80800EB0_gccubesearch[];

void func_800BE554(s32 *, s32 *);
void cube_getIndex(s32 *, f32 *);
void *cube_getAtCoordinates(s32 *);
s32 mapCubeCount_hasProps(s32);
f32 ml_vec3f_distance_sq(f32 *, f32 *);
f32 ml_get_dist_sq_horiz_vec3f();
s16 **cube_getNearbyPropCubes(s32 *);
void cube_searchInit(Struct_retry_800EB880 *, s32, s32);
void cube_getRange(s32 *, s32 *);
void cube_searchProps(s32);
s32 cube_searchGetResult(s32 *, s32 *);
Prop *cube_getNodeProps(s16 *);
u32 cube_getNodePropsEnd(s16 *);
s32 cube_getNodePropCount(s16 *);
Struct_gccubesearch_18_prop *cube_getNodeProp(s16 *, s32);

Prop* nodeprop_findByActorIdAndActorPosition(PropId arg0, Actor* arg1);
Prop* nodeprop_findByActorIdAndPosition_f32(PropId arg0, f32 arg1[3]);
s32 nodeprop_findPositionFromActorId(PropId arg0, s32* arg1);
s32 gccubesearch_getDistanceSquared(s32 arg0, s32 arg1, s32 arg2);
s32 gccubesearch_findPropsByIds(PropId* arg0, Prop* arg1[], s32 arg2);
s32 gccubesearch_findPropsNearPosition(PropId *arg0, Prop **arg1, s32 arg2, f32 arg3[3]);
int gccubesearch_findNearestPosition(f32 arg0[3], PropId arg1, f32 arg2[3], f32(*arg3)(f32[3], f32[3]));
Prop* gccubesearch_findByActorIdNearPosition(PropId arg0, s32* arg1);


Prop* nodeprop_findByActorIdAndActorPosition(PropId arg0, Actor* arg1)
{
	s32 sp1C[3];
	s32* var_a1;

	if (arg1 != NULL)
	{
		sp1C[0] = (s32)arg1->position[0];
		sp1C[1] = (s32)arg1->position[1];
		sp1C[2] = (s32)arg1->position[2];
	}
	if (arg1 == NULL)
	{
		var_a1 = NULL;
	}
	else
	{
		var_a1 = &sp1C;
	}
	return gccubesearch_findByActorIdNearPosition(arg0, var_a1);
}

Prop* nodeprop_findByActorIdAndPosition_f32(PropId arg0, f32 arg1[3]) {
	s32 sp1C[3];

	sp1C[0] = (s32)arg1[0];
	sp1C[1] = (s32)arg1[1];
	sp1C[2] = (s32)arg1[2];
	return gccubesearch_findByActorIdNearPosition(arg0, &sp1C);
}

s32 nodeprop_findPositionFromActorId(PropId arg0, s32* arg1)
{
	Prop* temp_v0;

	temp_v0 = gccubesearch_findByActorIdNearPosition(arg0, NULL);
	if (temp_v0 != NULL)
	{
		arg1[0] = (s32)temp_v0->position[0];
		arg1[1] = (s32)temp_v0->position[1];
		arg1[2] = (s32)temp_v0->position[2];
		return 1;
	}
	return 0;
}

s32 gccubesearch_getPositionFromActorId(PropId arg0, f32 arg1[3]) 
{
	s32 sp1C[3];

	if (nodeprop_findPositionFromActorId(arg0, sp1C) == 0)
	{
		return 0;
	}
	ml_vec3i_to_vec3f(arg1, sp1C);
	return 1;
}

s32 gccubesearch_getDistanceSquared(s32 arg0, s32 arg1, s32 arg2)
{
    return SQ(arg0) + SQ(arg1) + SQ(arg2);
}

Prop* gccubesearch_findByActorId(PropId* propsToFind, f32 arg1[3], s32 arg2)
{
	Prop* var_s4;
	s32 temp_v0_2;
	s32 var_s1;
	s32 var_s2;
	s32 var_v0;
	Prop* sp4C[36];
	s16 sp34[12];

	var_s2 = 0x7FFFFFFF;
	var_s4 = NULL;
	sp34[0] = arg1[0];
	sp34[1] = arg1[1];
	sp34[2] = arg1[2];
	if (arg2 == 0)
	{
		var_v0 = gccubesearch_findPropsByIds(propsToFind, sp4C, 0x28);
	}
	else
	{
		var_v0 = gccubesearch_findPropsNearPosition(propsToFind, sp4C, 0x28, arg1);
	}
	if (var_v0 == 0)
	{
		return NULL;
	}

	for (var_s1 = 0; var_s1 < var_v0; var_s1++)
	{
		temp_v0_2 = gccubesearch_getDistanceSquared(sp34[0] - sp4C[var_s1]->position[0], sp34[1] - sp4C[var_s1]->position[1], sp34[2] - sp4C[var_s1]->position[2]);
		if (temp_v0_2 < var_s2)
		{
			var_s2 = temp_v0_2;
			var_s4 = sp4C[var_s1];
		}
	}

	return var_s4;
}

Prop* gccubesearch_findNearestProp(PropId* arg0, f32 arg1[3])
{
	return gccubesearch_findByActorId(arg0, arg1, 0);
}

Prop* gccubesearch_findNearestPropHorizontal(s32 arg0,s32 arg1)
{
    return gccubesearch_findByActorId(arg0,arg1,0x1);
}

s32 gccubesearch_findPropsByIds(PropId* arg0, Prop* arg1[], s32 arg2)
{
	s32 var_s0;
	u32 sp30;
	u32 sp2C;

	var_s0 = 0;
	cube_getRange(&sp30, &sp2C);
	while (sp30 < sp2C)
	{
		var_s0 += _gspropmarker_findPropsByActorIds((s16*)sp30, arg0, &arg1[var_s0], arg2 - var_s0);
		sp30 += 8;
	}
	return var_s0;
}

s32 gccubesearch_findPropsNearPosition(PropId *arg0, Prop **arg1, s32 arg2, f32 arg3[3]) {
    s16 **cube;
    s32 count = 0;
    s32 position[3];

    ml_vec3f_to_vec3i(position, arg3);
    for (cube = cube_getNearbyPropCubes(position); *cube != NULL; cube++) {
        count += _gspropmarker_findPropsByActorIds(*cube, arg0, &arg1[count], arg2 - count);
    }
    return count;
}

s32 gccubesearch_findPropsByActorId(PropId arg0, Prop** arg1, s32 arg2)
{
	PropId sp18[2];

	sp18[0] = arg0;
	sp18[1] = -1;
	return gccubesearch_findPropsByIds(sp18, arg1, arg2);
}

s32 gccubesearch_countPropsBeforeIndex(PropId arg0, u32 arg1)
{
	s32 numProps;
	s32 var_v1;

	numProps = gccubesearch_findPropsByActorId(arg0, B_80800EB0_gccubesearch, 0x28) - 1;
	var_v1 = 0;
	for (numProps; numProps >= 0; numProps--)
	{
		if (B_80800EB0_gccubesearch[numProps]->unk10_5 < arg1)
		{
			var_v1 += 1;
		}
	}
	return var_v1;
}

s32 gccubesearch_findPositionsByActorId(PropId arg0, f32 arg1[][3], s32 arg2)
{
	s32 var_s0;
	u32 sp38;
	u32 sp34;

	var_s0 = 0;
	cube_getRange(&sp38, &sp34);
	while (sp38 < sp34)
	{
		var_s0 += _gspropmarker_findPositionsByActorId((s16*)sp38, arg0, &arg1[var_s0], arg2 - var_s0);
		sp38 += 8;
	}
	return var_s0;
}

int gccubesearch_findNearestPosition(f32 arg0[3], PropId arg1, f32 arg2[3], f32(*arg3)(f32[3], f32[3]))
{
	f32 sp50[40][3];
	f32 temp_f0;
	f32 var_f20;
	s32 var_s0;
	s32 temp_v0;

	ml_vec3f_clear(arg0);
	var_f20 = 3.4028235e38f;

	temp_v0 = gccubesearch_findPositionsByActorId(arg1, sp50, 0x28);
	if (temp_v0 == 0)
	{
		return 0;
	}

	for (var_s0 = 0; var_s0 < temp_v0; var_s0++)
	{
		temp_f0 = arg3(arg2, sp50[var_s0]);
		if (temp_f0 < var_f20)
		{
			var_f20 = temp_f0;
			ml_vec3f_copy(arg0, sp50[var_s0]);
		}
	}
	if (var_f20 == 3.4028235e38f)
	{
		return 0;
	}
	return 1;
}

s32 gccubesearch_findNearestPosition3D(f32 arg0[3], PropId arg1, f32 arg2[3])
{
	return gccubesearch_findNearestPosition(arg0, arg1, arg2, ml_vec3f_distance_sq);
}

s32 gccubesearch_findNearestPositionHorizontal(f32 arg0[3], PropId arg1, f32 arg2[3])
{
	return gccubesearch_findNearestPosition(arg0, arg1, arg2, ml_get_dist_sq_horiz_vec3f);
}

Prop* gccubesearch_findByActorIdNearPosition(PropId arg0, s32* arg1)
{
	s32 cube[3];
	Prop* prop;
	s32 min[3];
	s32 max[3];
	f32 position[3];
	s32 first[3];
	s32 last[3];
	s32 i;

	func_800BE554(min, max);
	if (arg1 != NULL)
	{
		position[0] = arg1[0];
		position[1] = arg1[1];
		position[2] = arg1[2];
		cube_getIndex(cube, position);
		for (i = 0; i < 3; i++)
		{
			first[i] = cube[i] - 1;
			last[i] = cube[i] + 1;
			if (first[i] < min[i])
			{
				first[i] = min[i];
			}
			if (max[i] < last[i])
			{
				last[i] = max[i];
			}
		}
		for (cube[0] = first[0]; cube[0] <= last[0]; cube[0]++)
		{
			for (cube[1] = first[1]; cube[1] <= last[1]; cube[1]++)
			{
				for (cube[2] = first[2]; cube[2] <= last[2]; cube[2]++)
				{
					prop = _gspropmarker_find(cube_getAtCoordinates(cube), arg0);
					if (prop != NULL)
					{
						return prop;
					}
				}
			}
		}
	}
	for (cube[1] = min[1]; cube[1] <= max[1]; cube[1]++)
	{
		if (mapCubeCount_hasProps(cube[1] - min[1]))
		{
			for (cube[0] = min[0]; cube[0] <= max[0]; cube[0]++)
			{
				for (cube[2] = min[2]; cube[2] <= max[2]; cube[2]++)
				{
					prop = _gspropmarker_find(cube_getAtCoordinates(cube), arg0);
					if (prop != NULL)
					{
						return prop;
					}
				}
			}
		}
	}
	return NULL;
}

Prop *gccubesearch_findByActorIdAtPosition(s32 arg0, s32 arg1, f32 *arg2) {
    s32 sp7C[3];
    Prop *prop;
    s32 sp6C[3];
    s32 sp60[3];
    s32 sp54[3];
    s32 sp48[3];
    s32 i;

    func_800BE554(sp54, sp48);
    cube_getIndex(sp7C, arg2);
    for (i = 0; i < 3; i++) {
        sp6C[i] = sp7C[i] - 1;
        sp60[i] = sp7C[i] + 1;
        if (sp6C[i] < sp54[i]) {
            sp6C[i] = sp54[i];
        }
        if (sp48[i] < sp60[i]) {
            sp60[i] = sp48[i];
        }
    }
    for (sp7C[0] = sp6C[0]; sp7C[0] <= sp60[0]; sp7C[0]++) {
        for (sp7C[1] = sp6C[1]; sp7C[1] <= sp60[1]; sp7C[1]++) {
            for (sp7C[2] = sp6C[2]; sp7C[2] <= sp60[2]; sp7C[2]++) {
                prop = _gspropmarker_find(cube_getAtCoordinates(sp7C), arg0);
                if (prop != NULL && (arg1 == 0 || arg1 == *(u32 *) ((u8 *) prop + 0x10) >> 21)) {
                    return prop;
                }
            }
        }
    }
    return NULL;
}

s32 gccubesearch_findPropsInRange(Struct_retry_800EB880 *arg0, s32 *arg1, s32 *arg2, s32 arg3, s32 arg4) {
    s32 start;
    s32 end;
    cube_searchInit(arg0, arg3, arg4);
    cube_getRange(&start, &end);
    while ((u32)start < (u32)end) {
        cube_searchProps(start);
        start += 8;
    }
    return cube_searchGetResult(arg1, arg2);
}

Prop *gccubesearch_findPropAndCubeByActorId(s32 arg0, s16 **arg1) {
    s32 sp4C[3];
    s16 *list;
    s32 sp3C[3];
    s32 sp30[3];
    Prop *prop;
    Prop *end;

    func_800BE554(sp3C, sp30);
    for (sp4C[1] = sp3C[1]; sp4C[1] <= sp30[1]; sp4C[1]++) {
        if (mapCubeCount_hasProps(sp4C[1] - sp3C[1])) {
            for (sp4C[0] = sp3C[0]; sp4C[0] <= sp30[0]; sp4C[0]++) {
                for (sp4C[2] = sp3C[2]; sp4C[2] <= sp30[2]; sp4C[2]++) {
                    list = cube_getAtCoordinates(sp4C);
                    if (list != NULL) {
                        prop = cube_getNodeProps(list);
                        end = (Prop *) cube_getNodePropsEnd(list);
                        for (; prop < end; prop++) {
                            if (arg0 == *(u32 *) ((u8 *) prop + 0x10) >> 21) {
                                if (arg1 != NULL) {
                                    *arg1 = list;
                                }
                                return prop;
                            }
                        }
                    }
                }
            }
        }
    }
    if (arg1 != NULL) {
        *arg1 = NULL;
    }
    return NULL;
}

s32 gccubesearch_getNextProp(s32 arg0, s32 *arg1, s32 *arg2, s32 *arg3, s32 *arg4, s32 *arg5, Struct_gccubesearch_18_prop **arg6) {
    s32 result;
    s16 *cube;
    s32 sp4C[3];
    s32 sp40[3];

    result = 0;
    func_800BE554(sp4C, sp40);
    if (arg0 == 0) {
        arg4[0] = sp4C[0];
        arg4[1] = sp4C[1];
        arg4[2] = sp4C[2];
        *arg5 = 0;
        return 0;
    }
    do {
        if (sp40[0] < arg4[0]) {
            return -1;
        }
        cube = cube_getAtCoordinates(arg4);
        if (cube != NULL && cube_getNodePropCount(cube) != 0) {
            *arg6 = cube_getNodeProp(cube, *arg5);
            result = (*arg6)->unk10_21;
            *arg2 = (*arg6)->unk10_10;
            *arg3 = (*arg6)->unk4_0;
            arg1[0] = (*arg6)->unk0;
            arg1[1] = (*arg6)->unk2;
            arg1[2] = ((s16 *) *arg6)[2];
            (*arg5)++;
        }
        if (cube == NULL || *arg5 >= cube_getNodePropCount(cube)) {
            *arg5 = 0;
            arg4[2]++;
            if (sp40[2] < arg4[2]) {
                arg4[2] = sp4C[2];
                arg4[1]++;
                if (sp40[1] < arg4[1]) {
                    arg4[1] = sp4C[1];
                    arg4[0]++;
                    if (sp40[0] < arg4[0]) {
                        return (result != 0) ? result : -1;
                    }
                }
            }
        }
    } while (result == 0);
    return result;
}
