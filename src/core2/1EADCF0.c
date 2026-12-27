#include "core2/1EADCF0.h"
#include "gameflags.h"

void collision_pushSphereOut(f32[3], f32[3], f32, f32, s32, s32);
void collision_resolveEdge(f32[3], f32[3], f32[3], f32[3], f32[3]);
s32 collision_moveAlongOffsetSegment(f32[3], f32[3], f32[3], s32, f32, f32);
f32 collisions_getGroundProbeHeight(UNKfunc_800C68A0_ARG0 *);
s32 collision_findOffsetSweepHit(f32 *, f32 *, f32, f32, s32, s32, s32);
void ml_getClosestPointOnTriangleEdges(f32 *, f32[3][3], f32 *);
void ml_projectPointOntoTriPlane(f32 *, f32 *, f32 *);
s32 ml_getLinePlaneIntersection(f32 *, f32 *, f32 *, f32 *);

void player_snapToGround(ba_unknown_94_s* arg0, f32* arg1, f32* arg2)
{
	f32 sp2C[3];
	f32 sp28;
	f32 temp_f0;
	u8 temp_v0;

	player_updateCollisionState(arg1, arg0);
	sp28 = collisions_getGroundHeight(arg0->unk0);
	collisions_getGroundNormal(arg0->unk0, sp2C);
	temp_v0 = arg0->unk56;
	arg0->unk56 = 0;
	if (!(sp2C[1] < 0.432f))
	{
		temp_f0 = arg1[1];
		if (temp_f0 <= sp28)
		{
			arg1[1] = sp28;
			arg0->unk56 = 1;
			return;
		}
		if ((temp_v0 != 0) && (arg2[1] < 0.0f))
		{
			if (sp2C[1] < 0.9f)
			{
				if (temp_f0 < (sp28 + 30.0f))
				{
					arg1[1] = sp28;
					arg0->unk56 = 1;
				}
			}
			else if (temp_f0 < (sp28 + 5.0f))
			{
				arg1[1] = sp28;
				arg0->unk56 = 1;
			}
		}
	}
}

typedef struct {
    s32 pad0[2];
    s32 unk8; // flags
} Struct_1EADCF0_floor;

s32 player_loadCollisionTriangle(s32 arg0, Struct_1EADCF0_floor *arg1) {
    if (arg1 == NULL) {
        return 0;
    }
    collision_getTrianglePositions(arg0);
    return 1;
}

void player_getCollisionTrianglePositions()
{
    collision_getTrianglePositions();
}

// One attempt at resolving a collision, the result is the start of the next one.
typedef struct {
    f32 unk0[3];
    f32 unkC[3];
    Struct_1EADCF0_floor *unk18;
    f32 unk1C[3];
    f32 unk28[3];
    f32 unk34[3];
    s32 unk40;
    f32 unk44[3][3];
    f32 unk68[3][3];
    s32 unk8C;
} Struct_1EADCF0_step;

void player_resolveCollision(ba_unknown_94_s *arg0, f32 arg1[3], f32 arg2[3], f32 arg3[3]) {
    f32 offset[3];
    f32 dot;
    f32 sp3E4[3];
    f32 y;
    f32 delta[3];
    f32 sp3C8[3];
    s32 i;
    f32 start[3];
    Struct_1EADCF0_step *prev;
    Struct_1EADCF0_step steps[5];
    s32 flags;
    Struct_1EADCF0_step *step;
    f32 height;

    if (flag_getValue(FLAG2_664_UNK)) {
        return;
    }
    flags = arg0->unk14;
    collision_pushSphereOut(arg1, sp3E4, arg0->unk8, arg0->unk4, 1, flags | 0x20020);
    for (i = 0; i < 5; i++) {
        step = &steps[i];
        prev = (i != 0) ? &steps[i - 1] : NULL;
        if (i != 0) {
            ml_vec3f_copy(step->unk0, prev->unk0);
            ml_vec3f_copy(step->unkC, prev->unkC);
        } else {
            ml_vec3f_copy(step->unk0, arg2);
            ml_vec3f_copy(step->unkC, arg1);
        }
        ml_vec3f_copy(start, step->unk0);
        ml_getdiff_vec3f(delta, step->unk0, step->unkC);
        if (delta[0] * delta[0] + delta[1] * delta[1] + delta[2] * delta[2] > 100.0f) {
            y = step->unk0[1];
            step->unk40 = collision_moveAlongOffsetSegment(step->unkC, step->unk0, step->unk44[0], flags | 0x20020, arg0->unk8 - 1.0f, arg0->unk4);
            if (step->unk40 != 0) {
                ml_vec3f_normalizeMagnitude(delta);
                dot = delta[0] * step->unk44[0][0] + delta[1] * step->unk44[0][1] + delta[2] * step->unk44[0][2];
                if (dot > 0) {
                    step->unk40 = 0;
                    ml_vec3f_copy(step->unk0, start);
                }
            }
            if (step->unk40 != 0) {
                if (step->unk44[0][1] >= 0 && step->unk44[0][1] < 0.02f) {
                    if (arg0->unk0 != NULL) {
                        height = collisions_getGroundProbeHeight(arg0->unk0) - 1.0f;
                        if (height <= mlAbsF(y - step->unk0[1])) {
                            step->unk40 = collision_moveAlongOffsetSegment(step->unkC, step->unk0, step->unk44[0], flags | 0x20020, arg0->unk8 - 1.0f, arg0->unk4);
                            y = step->unk0[1];
                        }
                    }
                    step->unk0[1] = y;
                }
            }
        } else {
            step->unk40 = 0;
        }
        if (arg0->unk0 != NULL) {
            player_snapToGround(arg0, step->unk0, arg3);
        }
        step->unk8C = arg0->unk56;

        step->unk34[0] = step->unkC[0];
        step->unk34[1] = step->unkC[1] + arg0->unk4;
        step->unk34[2] = step->unkC[2];

        step->unk28[0] = step->unk0[0];
        step->unk28[1] = step->unk0[1] + arg0->unk4;
        step->unk28[2] = step->unk0[2];

        step->unk18 = (Struct_1EADCF0_floor *) collision_findProviderSweepHit(step->unk34, step->unk28, arg0->unk8, (s32) step->unk1C, 3, flags | 0x20020);
        if (step->unk18 == NULL) {
            break;
        }
        player_getCollisionTrianglePositions(arg0->unk20);
        arg0->touchingWall++;
        arg0->unk1C = (s32) step->unk18;
        ml_vec3f_copy(arg0->wallNormal, step->unk1C);
        if (i == 2) {
            if (step->unk18 == steps[0].unk18 && step->unk18 != prev->unk18) {
                ml_vec3f_sum(delta, step->unk1C, prev->unk1C);
                ml_vec3f_normalizeMagnitude(delta);
                ml_vec3f_copy(step->unk1C, delta);
            }
        }
        if (i == 2) {
            if (step->unk18 == steps[0].unk18) {
                if (step->unk18 == prev->unk18 && player_loadCollisionTriangle((s32) step->unk68, step->unk18)) {
                    ml_projectPointOntoTriPlane(delta, step->unk68[0], step->unk0);
                    ml_getdiff_vec3f(offset, step->unk0, delta);
                    ml_vec3f_set_length(offset, arg0->unk8 + 1);
                    delta[0] += offset[0];
                    delta[1] += offset[1];
                    delta[2] += offset[2];
                    if (!(step->unk18->unk8 & 0x10000)) {
                        step->unk18 = (Struct_1EADCF0_floor *) collision_findOffsetSweepHit(delta, step->unk0, arg0->unk4, arg0->unk8, (s32) step->unk1C, 3, flags | 0x20020);
                    } else {
                        ml_vec3f_copy(step->unk0, delta);
                    }
                }
            }
        }
        if (step->unk8C == 0 && step->unk18 != NULL && arg3[1] < 0.0f) {
            if (mlAbsF(step->unk1C[1]) < 0.01f && player_loadCollisionTriangle((s32) step->unk68, step->unk18)) {
                ml_projectPointOntoTriPlane(delta, step->unk68[0], step->unk0);
                ml_getScaledVec3f(offset, step->unk1C, arg0->unk8 + 1);
                ml_vec3f_sum(sp3C8, delta, offset);
                step->unk18 = (Struct_1EADCF0_floor *) collision_findOffsetSweepHit(sp3C8, delta, arg0->unk4, arg0->unk8, (s32) step->unk1C, 3, flags | 0x20020);
                step->unk0[0] = delta[0];
                step->unk0[2] = delta[2];
            }
        }
        if (0.6f < step->unk1C[1]) {
            if (arg0->unk8 != arg0->unk4 && player_loadCollisionTriangle((s32) step->unk68, step->unk18)) {
                s32 isOutside = TRUE;
                f32 ground[3];
                f32 up[3];
                f32 unused[3];
                f32 from[3];
                f32 nearest[3];
                f32 push[3];
                f32 scale;

                ml_vec3f_copy(ground, step->unk0);
                ml_vec3f_assign_value(up, 0.0f, 1.0f, 0.0f);
                if (ml_getLinePlaneIntersection(ground, up, step->unk68[0], step->unk1C) && mlAbsF(step->unk0[1] - ground[1]) < 0.01f) {
                    isOutside = FALSE;
                }
                if (isOutside) {
                    ml_vec3f_copy(from, step->unkC);
                    ml_getClosestPointOnTriangleEdges(nearest, step->unk68, step->unk28);
                    ml_getdiff_vec3f(push, from, nearest);
                    push[1] = 0.0f;
                    ml_vec3f_normalizeMagnitude(push);
                    if (ml_vec3f_is_not_zero(push)) {
                        ml_vec3f_copy(step->unk1C, push);
                        ml_vec3f_copy(step->unkC, arg1);
                        scale = i + 1;
                        ml_vec3f_set_length(push, scale * scale * 2);
                        ml_vec3f_add(step->unk0, push);
                        ml_vec3f_add(step->unk28, push);
                    }
                }
            }
        }
        if (ml_vec3f_is_not_zero(step->unk1C)) {
            collision_resolveEdge(step->unkC, step->unk0, step->unk34, step->unk28, step->unk1C);
        }
    }
    if (i == 5 && !arg0->unk56 && arg0->unk1C != 0 && arg2[1] < arg1[1]) {
        arg0->unk54 = 1;
    }
    if (i == 5) {
        ml_vec3f_copy(arg2, sp3E4);
    } else {
        ml_vec3f_copy(arg2, step->unk0);
    }
}


void player_updateCollisionState(f32 *arg0, ba_unknown_94_s *arg1) {
    map_setPropHitCallback(arg1->unkC);
    arg1->unk10(arg1);
    collisions_setPosition(arg1->unk0, arg0);
    collisions_setGroundFilter(arg1->unk0, arg1->unk14);
    collisions_updateGroundState(arg1->unk0);
    map_clearPropHitCallback();
}
