#include "common.h"

typedef struct {
    s8 unk0;
    s8 unk1;
    s16 unk2;
    f32 unk4;
    u8 unk8;
    u8 unk9;
    u8 unkA;
    s32 unkC[1];
} Struct_sumissilehome;

void _subaddielink_init(s32*);

void sumissilehome_init(Actor *actor, Struct_sumissilehome *arg1) {
    arg1->unk8 = 0;
    arg1->unk9 = 0;
    arg1->unk0 = -1;
    arg1->unk1 = -1;
    arg1->unk4 = 6000.0f;
    arg1->unkA = 2;
    _subaddielink_init(arg1->unkC);
}

void sumissilehome_setTargetProp(s32 arg0, Struct_sumissilehome *arg1, s32 arg2) {
    arg1->unk8 = 1;
    arg1->unk2 = arg2;
}

typedef struct {
    u8 pad0[0x4];
    f32 unk4;
    u8 pad8[0x2];
    s8 unkA;
} Struct_su_missilehome_arg1;

void sumissilehome_setTurnSpeed(s32 arg0, Struct_su_missilehome_arg1 *arg1, f32 arg2) {
    arg1->unkA = 1;
    arg1->unk4 = arg2;
}

void sumissilehome_setExcludedPlayer(s32 arg0, u8 *arg1, s32 arg2) {
    arg1[0] = arg2;
}

void sumissilehome_setPlayerHomingEnabled(s32 arg0, u8 *arg1, s32 arg2) {
    arg1[9] = arg2;
}

s32 actor_findHomingTarget(f32 *, f32 *, f32, f32, s32);

void _subaddielink_setMarker(s32*, s32);
s32 _subaddielink_getActor(s32*);
void actor_getClosestTargetPoint(s32, f32 *, f32 *);
void character_getCoords(s32, f32 *);
s32 map_hasSectionFlag(s32);
s32 player_findCharacterInCone(f32*, f32*, f32, f32, s32);

void sumissilehome_findTarget(Actor *actor, Struct_sumissilehome *arg1, f32 arg2, f32 arg3) {
    s32 sp34 = -1;

    if (arg1->unk8 || arg1->unk9) {
        if (arg1->unk8) {
            _subaddielink_setMarker(arg1->unkC, actor_findHomingTarget(actor->position, &actor->actorDataf[4], arg2, arg3, arg1->unk2));
            if (!_subaddielink_getActor(arg1->unkC)) {
                arg1->unk8 = 0;
            }
        }
        if (arg1->unk9) {
            if (!arg1->unk8 && map_hasSectionFlag(0x4000)) {
                sp34 = player_findCharacterInCone(actor->position, &actor->actorDataf[4], arg2, arg3, arg1->unk0);
            }
            arg1->unk1 = sp34;
        }
    }
}

f32 ml_vec3f_magnitude(f32 *);
void ml_vec3f_set_length(f32 *, f32);
void ml_getdiff_vec3f(f32 *, f32 *, f32 *);
void sumissilehome_steerToPosition(u8 *arg0, f32 *arg1) {
    f32 len = ml_vec3f_magnitude((f32 *)(arg0 + 0x28));

    ml_getdiff_vec3f((f32 *)(arg0 + 0x28), arg1, (f32 *)(arg0 + 4));
    ml_vec3f_set_length((f32 *)(arg0 + 0x28), len);
}

s32 ml_vec3f_add(f32 *, f32 *);
f32 time_getDelta();

void sumissilehome_steerVelocityToTarget(s32 arg0, f32 *arg1, f32 arg2)
{
  s32 *new_var;
  float new_var2;
  f32 sp24;
  f32 sp20;
  f32 *sp18;
  f32 *temp_a0;
  new_var = &arg0;
  temp_a0 = (*new_var) + 0x28;
  sp18 = temp_a0;
  sp20 = ml_vec3f_magnitude(temp_a0);
  ml_getdiff_vec3f(&sp24, arg1, arg0 + 4);
  new_var2 = time_getDelta() * arg2;
  ml_vec3f_set_length(&sp24, new_var2);
  ml_vec3f_add(sp18, &sp24);
  ml_vec3f_set_length(sp18, sp20);
}

void sumissilehome_update(Actor *actor, Struct_sumissilehome *mem)
{
    f32 position[3];

    if (mem->unk8 != 0) {
        register s32 link = _subaddielink_getActor(mem->unkC);
        if (link == 0) {
            mem->unk8 = 0;
            return;
        }
        actor_getClosestTargetPoint(link, position, actor->position);
    } else if (mem->unk9 != 0) {
        if (mem->unk1 < 0) {
            return;
        }
        character_getCoords(mem->unk1, position);
        position[1] += 60.0f;
    } else {
        return;
    }
    if (mem->unkA == 1) {
        sumissilehome_steerVelocityToTarget((s32)actor, position, mem->unk4);
    } else {
        sumissilehome_steerToPosition((u8 *)actor, position);
    }
}
