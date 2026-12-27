#include "ch/climbbase.h"

s32 chclimbbase_findAnchor(Actor* arg0, f32* arg1)
{
	f32 sp44[3];
	f32 sp38[3];
	f32 sp34;
	s32 temp_v0;
	s32 var_v1;
	s32 temp;
	var_v1 = _gccubesearch_findNearestPositionHorizontal(sp44, 0x1FA, arg0->position);
	temp_v0 = _gccubesearch_findNearestPositionHorizontal(sp38, 0x1FB, arg0->position);
	if ((var_v1 == 0) && (temp_v0 == 0))
	{
		return 0;
	}
	if ((var_v1 != 0) && (temp_v0 != 0))
	{
		sp34 = ml_get_dist_horiz_vec3f(arg0->position, sp44);
		if (ml_get_dist_horiz_vec3f(arg0->position, sp38) < sp34)
		{
			var_v1 = 0;
		}
	}
	if (var_v1 != 0)
	{
		ml_vec3f_copy(arg1, sp44);
		arg0->unk6C_0 = 1;
	}
	else
	{
		ml_vec3f_copy(arg1, sp38);
		arg0->unk6C_0 = 2;
	}
	return 1;
}

s32 chclimbbase_getLevel(void) 
{
	if (_gclevel_hasLevelFlag(0x80) != 0) 
	{
		return 2;
	}
	return 1;
}

typedef struct {
    s32 id;
    f32 scale;
} Struct_chclimbbase_3B0;

extern Struct_chclimbbase_3B0 D_808003B0_chclimbbase[];

void chclimbbase_init(Actor *this) {
    Struct_chclimbbase_3B0 *p;

    chclimbbase_findAnchor(this, &this->actorDataf[0]);
    p = D_808003B0_chclimbbase;
    if (this->scale == 1.0f) {
        this->actorData[3] = chclimbbase_getLevel();
    } else {
        while (p->id != 4 && p->scale != this->scale) {
            p++;
        }
        this->actorData[3] = p->id;
    }
    this->unk7C = (s32)ml_vec3f_distance(this->position, &this->actorDataf[0]) + 500;
}

void chclimbbase_update(Actor* arg0)
{
	f32 sp4C[3];
	f32 sp48;
	f32 sp3C[3];

	sp48 = (((s32)arg0->unk74_7) + 0x19);
	player_getCachedCoords(sp3C);
	ml_getdiff_vec3f(sp4C, arg0->position, sp3C);
	if (((SQ(sp4C[0]) + SQ(sp4C[2])) < SQ(sp48)) && (arg0->position[1] < sp3C[1]) && (sp3C[1] <= (arg0->actorDataf)[1]))
	{
		switch (arg0->unk6C_9)
		{
			case PROP_1F9_CLIMB_POLE_BASE:
				character_startPoleClimb(character_getActiveIndex(), arg0->position, arg0->actorDataf, (f32)(arg0->unk74_7), arg0->unk6C_0, arg0->actorData[3]);
				break;
			case PROP_16E_CLIMB_LADDER_BASE:
				character_startLadderClimb(character_getActiveIndex(), arg0->position, arg0->actorDataf, (f32)(arg0->unk74_7), arg0->unk6C_0, arg0->actorData[3], arg0->rotation[1]);
				break;
		}
	}
}

//Pole
extern ActorData D_808003D0_chclimbbase;
ActorData* chclimbbase_actor1F9_getActorData()
{
    return &D_808003D0_chclimbbase;
}

//Ladder
extern ActorData D_80800418_chclimbbase;
ActorData* chclimbbase_actor16E_getActorData()
{
    return &D_80800418_chclimbbase;
}
