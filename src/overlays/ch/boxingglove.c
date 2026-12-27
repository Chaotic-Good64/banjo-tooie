#include "common.h"
#include "gameflags.h"

typedef struct {
    u8 pad0[0x8];
    f32 unk8;
    u8 padC[0x1C];
    f32 unk28;
    u8 pad2C[0x10];
    s32 unk3C;
    u8 pad40[0x18];
    f32 unk58;
    u8 pad5C[0x9];
    u8 unk65;
} Struct_ch_boxingglove_arg0;

typedef struct {
    f32 position[3];
    f32 radius;
} Struct_ch_boxingglove_Blocker;

s32 ml_getYawBetweenIfDistinct(f32 *, f32 *, f32 *);
void player_predictPosition(s32, f32 *, f32);
s32 character_getActiveIndex(void);
s32 _subaddieaudioloop_update(Actor *, f32 *, u32, s32 *);
Actor *_subaddiefind_findActorByPropId(s32, s32);
f32 ml_map_f(f32, f32, f32, f32, f32);
Actor *actorList_getFromMarker(ActorMarker *);
f32 rand_fBounded(f32, f32);
void func_80102424(Actor *, s32);
void func_80101FDC(Actor *, u32);
void _subaddieaudioquick_playSound(Actor *, f32 *, s32 *);
s32 actor_enableCollision(Actor *);
s32 actor_disableCollision(Actor *);
void *actor_getAdditionalMem(Actor *, u32);
int ml_vec3f_within_horizontal_distance(f32 *, f32, f32 *);
void ml_vec3f_copy(f32 *, f32 *);
s32 mapModel_checkFloorCollision(f32 *, f32 *, f32 *, s32);
s32 _subaddiefind_findActorsByPropId(s32, Actor **, s32);
s32 actor_isAnimStopped(Actor *);
s32 activePlayer_getControlState(void);
s16 player_canCachedPlayerReadInput(void);
void player_getCachedCoords(f32 *);
s32 timer_reachedZero_dupe(f32 *);

void chboxingglove_setPairState(Actor *arg0, s32 arg1);
s32 chboxingglove_removeTriggeredPair(Struct_ch_boxingglove_arg0 *arg0);
s32 chboxingglove_isPositionValid(Actor *arg0, f32 *arg1);
void chboxingglove_updateBlockers(Actor *arg0);

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chboxingglove_Anim;

void chboxingglove_actor13E_update(Actor *actor);
void func_80105834(Actor *);
void func_80101870(Actor *, GraphicsBuffers *);
void chboxingglove_actor13E_init(Actor *arg0);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
void chboxingglove_actor36E_update(Actor *arg0);
void chboxingglove_actor36E_init(Struct_ch_boxingglove_arg0 *arg0);

Struct_chboxingglove_Anim D_808006E0_chboxingglove[5] = {
    { 0.0f, 0, 0 },
    { 1.5f, 0x20B, 68 },
    { 1.5f, 0x20B, 68 },
    { 1.5f, 0x20B, 2 },
    { 1.5f, 0x20B, 68 },
};

ActorData D_80800708_chboxingglove = {
    /*0x0*/ 0x1B4,
    /*0x2*/ 0x13E,
    /*0x4*/ 0x776,
    /*0x6*/ 1,
    /*0x8*/ D_808006E0_chboxingglove,
    /*0xC*/ chboxingglove_actor13E_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x301,
    /*0x26*/ 0x24,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0x40,
    /*0x32*/ 0,
    /*0x34*/ chboxingglove_actor13E_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2,
    /*0x40*/ NULL,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80800750_chboxingglove = {
    /*0x0*/ 0x1AD,
    /*0x2*/ 0x36E,
    /*0x4*/ 0x629,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chboxingglove_actor36E_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x804,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chboxingglove_actor36E_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2,
    /*0x40*/ NULL,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 D_80800798_chboxingglove[2] = { 0x001304D2, 0x00000000 };
s32 D_808007A0_chboxingglove[3] = { 0x00130508, 0x00180000, 0x00000000 };

ActorData* chboxingglove_actor13E_getActorData()
{
    return &D_80800708_chboxingglove;
}

ActorData* chboxingglove_actor36E_getActorData()
{
    return &D_80800750_chboxingglove;
}

void chboxingglove_actor13E_update(Actor *actor) {
    f32 sp24[3];

    switch (actor->unk70_10) {
        case 1:
            if (!chboxingglove_removeTriggeredPair(actor)
                && ((!activePlayer_getControlState() && player_canCachedPlayerReadInput()) || !actor->unk64_20)
                && timer_reachedZero_dupe(&actor->unk58)) {
                player_getCachedCoords(sp24);
                if ((sp24[1] < actor->actorDataf[4] + 500.0f) || !actor->unk64_20) {
                    chboxingglove_setPairState(actor, 2);
                }
            }
            break;
        case 2:
            if (timer_reachedZero_dupe(&actor->unk58)) {
                chboxingglove_setPairState(actor, 3);
            }
            break;
        case 3:
            if (actor_isAnimStopped(actor)) {
                chboxingglove_setPairState(actor, 4);
            }
            break;
        case 4:
            if (timer_reachedZero_dupe(&actor->unk58)) {
                chboxingglove_setPairState(actor, 1);
            }
            break;
    }
}

void chboxingglove_actor13E_init(Actor *arg0) {
    Actor *other;
    s32 found;

    arg0->unk64_16 = FALSE;
    arg0->unk58 = 1.0f;
    arg0->actorDataf[4] = arg0->position[1];
    other = _subaddiefind_findActorByPropId(0x36E, (s32) &found);
    arg0->unk3C = other->marker;
    other->unk3C = arg0->marker;
    chboxingglove_updateBlockers(arg0);
}

void chboxingglove_actor36E_update(Actor *arg0) {
    s32 moving = FALSE;

    switch (arg0->unk70_10) {
        case 2:
            timer_reachedZero_dupe(&arg0->unk58);
            arg0->position[1] = arg0->actorDataf[4] - ml_map_f(arg0->unk58, 0.0f, 1.5f, 0.0f, 70.0f);
            moving = TRUE;
            break;
        case 4:
            timer_reachedZero_dupe(&arg0->unk58);
            arg0->position[1] = arg0->actorDataf[4] - ml_map_f(arg0->unk58, 0.0f, 1.5f, 70.0f, 0.0f);
            moving = TRUE;
            break;
    }
    if (moving || (!moving && arg0->unk5F)) {
        _subaddieaudioloop_update(arg0, arg0->position, moving, D_80800798_chboxingglove);
    }
}

void chboxingglove_actor36E_init(Struct_ch_boxingglove_arg0 *arg0) {
    f32 temp_f0;

    temp_f0 = arg0->unk8;
    arg0->unk65 = (u8) (arg0->unk65 & 0xFFFE);
    arg0->unk8 = (f32) (temp_f0 - 70.0f);
    arg0->unk28 = temp_f0;
    arg0->unk58 = 1.0f;
}

void chboxingglove_setPairState(Actor *arg0, s32 arg1) {
    Actor *other;
    f32 target[3];
    f32 playerPosition[3];

    other = actorList_getFromMarker(arg0->unk3C);
    switch (arg1) {
        case 1:
            arg0->unk58 = rand_fBounded(2.0f, 3.0f);
            func_80102424(arg0, 1);
            func_80101FDC(other, arg1);
            other->unk64_16 = FALSE;
            break;
        case 2:
            if (arg0->unk64_20) {
                player_predictPosition(character_getActiveIndex(), target, 1.5f);
                if (!chboxingglove_isPositionValid(arg0, target)) {
                    player_getCachedCoords(target);
                    if (!chboxingglove_isPositionValid(arg0, target)) {
                        return;
                    }
                }
                arg0->position[0] = other->position[0] = target[0];
                arg0->position[2] = other->position[2] = target[2];
            } else {
                arg0->unk64_20 = TRUE;
            }
            arg0->unk58 = 1.5f;
            other->unk58 = 1.5f;
            func_80102424(arg0, arg1);
            func_80101FDC(other, arg1);
            other->unk64_16 = TRUE;
            break;
        case 3:
            _subaddieaudioquick_playSound(arg0, arg0->position, D_808007A0_chboxingglove);
            func_80102424(arg0, arg1);
            func_80101FDC(other, arg1);
            actor_enableCollision(arg0);
            arg0->unk64_16 = TRUE;
            player_getCachedCoords(playerPosition);
            ml_getYawBetweenIfDistinct(playerPosition, arg0->position, &arg0->rotation[1]);
            break;
        case 4:
            other->unk58 = arg0->unk58 = 1.5f;
            func_80102424(arg0, arg1);
            func_80101FDC(other, arg1);
            actor_disableCollision(arg0);
            arg0->unk64_16 = FALSE;
            chboxingglove_removeTriggeredPair(arg0);
            break;
    }
}

s32 chboxingglove_removeTriggeredPair(Struct_ch_boxingglove_arg0 *arg0) {
    if (flag_getValue(FLAG0_000_STATE_CANARY_MARY_CAGE_TRIGGER_DIALOG) != 0) {
        actor_mark_delete(arg0);
        actorMarker_mark_delete(arg0->unk3C);
        return 1;
    }
    return 0;
}

s32 chboxingglove_isPositionValid(Actor *arg0, f32 *arg1) {
    f32 top[3];
    f32 bottom[3];
    f32 hit[3];
    Struct_ch_boxingglove_Blocker *blockers;
    s32 i;
    s32 unused[2];

    blockers = actor_getAdditionalMem(arg0, 0);
    for (i = 0; i < 4; i++) {
        if (ml_vec3f_within_horizontal_distance(arg1, blockers[i].radius, blockers[i].position)) {
            return FALSE;
        }
    }
    ml_vec3f_copy(top, arg1);
    ml_vec3f_copy(bottom, arg1);
    top[1] = arg0->actorDataf[4] + 200.0f;
    bottom[1] = arg0->actorDataf[4] - 50.0f;
    return mapModel_checkFloorCollision(top, bottom, hit, arg0->unk14) ? TRUE : FALSE;
}

void chboxingglove_updateBlockers(Actor *arg0) {
    Actor *found[4];
    s32 count;
    s32 i;
    Struct_ch_boxingglove_Blocker *blockers;

    blockers = actor_getAdditionalMem(arg0, 0);
    count = _subaddiefind_findActorsByPropId(0x34D, found, 4);
    for (i = 0; i < count; i++) {
        ml_vec3f_copy(blockers[i].position, found[i]->position);
        blockers[i].radius = found[i]->scale * 150.0f;
    }
}
