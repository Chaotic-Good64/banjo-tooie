#include "db/skeleton.h"


typedef struct { u8 pad0[4]; s16 unk4; u8 pad6[0xA]; } Struct_db4e;
typedef struct { u8 pad0[0x10]; Struct_db4e unk10[1]; } Struct_db4;


s16 dbskeleton_getBoneCount(SKELETON_STRUCT* arg0) {
	return arg0->unk4;
}

f32 dbskeleton_getScale(SKELETON_STRUCT* arg0) {
	return arg0->unk0;
}

s32 dbskeleton_getBonePosition(SKELETON_STRUCT* arg0, s32 arg1, f32 arg2[3])
{
	SKELETON_STRUCT_2* iter = arg0->unk8;
	SKELETON_STRUCT_2* end = arg0->unk4 + (SKELETON_STRUCT_2*)(&arg0->unk8);
	while (iter < end)
	{
		if (arg1 == iter->unkC)
		{
			ml_vec3f_copy(arg2, iter->unk0);
			return 1;
		}
		iter++;
	}
	ml_vec3f_clear(arg2);
	return 0;
}

s32 dbskeleton_isBonePresent(SKELETON_STRUCT* arg0, s32 arg1)
{
	SKELETON_STRUCT_2* start;
	SKELETON_STRUCT_2* iter;
	start = arg0->unk8;
	for (iter = start; iter < start + arg0->unk4; iter++)
	{
		if (arg1 == iter->unkC)
		{
			return 1;
		}
	}
	return 0;
}

s32 dbskeleton_getBoneId(SKELETON_STRUCT* arg0, s32 arg1)
{
	return arg0->unk8[arg1].unkC;
}