#include "ch/switch.h"
#include "gameflags.h"

typedef struct {
    u8 pad[0x64];
    u32 hi : 14;
    u32 b : 1;
    u32 lo : 17;
} BF_w64_17;

s32 func_8008FCF4(ActorMarker *);
void actor_callInitOnce(Actor*);
void func_80102424(Actor*, s32);

void chswitch_update(Actor* arg0);
void chswitch_updateFlagState(Actor *actor);
s32 chswitch_activateOnCollision(Actor *arg0);

void chswitch_toggleAfterContact(ActorMarker *arg0, s32 arg1);
void chswitch_toggleAfterCooldown(ActorMarker *arg0, s32 arg1);
void actor_applyHit(PlayerState *);
void chswitch_activateByPlayer(ActorMarker *arg0, ActorMarker *arg1);
void chswitch_init(ActorMarker *arg0, ActorMarker *arg1);

void *D_80800DB0_chswitch[5] = {
    chswitch_toggleAfterContact,
    NULL,
    chswitch_toggleAfterCooldown,
    actor_applyHit,
    NULL,
};

void *D_80800DC4_chswitch[5] = {
    chswitch_activateByPlayer,
    NULL,
    NULL,
    NULL,
    NULL,
};

void *D_80800DD8_chswitch[3] = {
    chswitch_init,
    NULL,
    NULL,
};

s32* chswitch_getContactCallbacks(void)
{
    return D_80800DB0_chswitch;
}

s32* chswitch_getPlayerActivationCallbacks(void) 
{
    return D_80800DC4_chswitch;
}

s32* chswitch_getInitCallbacks(void)
{
    return D_80800DD8_chswitch;
}

void chswitch_toggleAfterContact(ActorMarker *arg0, s32 arg1) {
    Actor *actor = actorList_getFromMarker(arg0);

    if (!(actor->unk58 > 0.0f) && (activePlayer_getActionForTarget(arg0) == 2)) {
        actor->unk64_20 = (s32)actor->unk64_20 ^ 1;
        actor->unk58 = 2.0f;
        func_80103110(actor, 1);
    }
}

void chswitch_toggleAfterCooldown(ActorMarker *arg0, s32 arg1) {
    Actor *actor = actorList_getFromMarker(arg0);

    if (!(actor->unk58 > 0.0f)) {
        actor->unk64_20 = (s32)actor->unk64_20 ^ 1;
        actor->unk58 = 2.0f;
        func_80103110(actor, 1);
    }
}

void chswitch_init(ActorMarker *arg0, ActorMarker *arg1) {
    Actor *actor = actorList_getFromMarker(arg0);

    if (activePlayer_getActionForTarget(arg0) == 1 && (s32)actor->unk70_10 == 1) {
        _gcaudiolist_play(0);
        func_80102424(actor, 2);
        actor->actorData[4] = arg1->unk18_5;
        character_setControlsLocked(actor->actorData[4], 1);
    }
}

s32 chswitch_initFromFlag(Actor* arg0, enum flag_e arg1)
{
    s32 temp_v0;

    temp_v0 = flag_getValue(arg1);
    arg0->actorData[7] = arg1;
    func_80103110(arg0, 0U);
    arg0->unk54 = 0.75f;
    actor_snapToGround(arg0);
    return temp_v0;
}

void chswitch_actor4DA_update(Actor* arg0)
{
    if (arg0->unk70_10 == 2 && actor_isAnimStopped(arg0) != 0 && !(arg0->unk64_20) && (timer_reachedZero(&arg0->unk54) != 0))
    {
        arg0->unk64_20 = 1;
        func_80102424(arg0, 3);
        func_80103110(arg0, 0U);
        character_setControlsLocked(arg0->actorData[4], 0);
        flag_setValueTrue((enum flag_e)arg0->actorData[7]);
        event_sendToActor(arg0, 7, 0);
    }
}

void chswitch_activateByPlayer(ActorMarker *arg0, ActorMarker *arg1) {
    Actor *actor = actorList_getFromMarker(arg0);

    if (func_8008FCF4(arg0) == 1) {
        _gcaudiolist_play(0);
        func_80102424(actor, 2);
        actor_disableCollision(actor);
        func_80103110(actor, 1);
        actor->actorData[4] = arg1->unk18_5;
        character_setControlsLocked(actor->actorData[4], 1);
    }
}

s32 chswitch_handleEvent(Actor* arg0, s32 arg1, u32 arg2)
{
    switch (arg1)
    {
    case 0x29:
        return chswitch_activateOnCollision(arg0);
    case EVENT_91_ACTOR_STOOD_ON:
        if (arg0->unk70_10 == 1)
        {
            _gcaudiolist_play(0);
            func_80102424(arg0, 2);
            actor_disableCollision(arg0);
            func_80103110(arg0, 1U);
            arg0->actorData[4] = arg2;
            character_setControlsLocked(arg2, 1);
            break;
        }
        return 0;
    case EVENT_95_ACTOR_SPAWNED:
        if (flag_getValue(arg0->actorData[7]) != 0)
        {
            func_80102424(arg0, 3);
            arg0->unk64_20 = 1;
            actor_disableCollision(arg0);
        }
        else
        {
            func_80102424(arg0, 1);
        }
        break;
    default:
        return 0;
    }
    return 1;
}

void chswitch_update(Actor* arg0)
{
    s32 temp_v0;
    s32 temp;
    switch (arg0->unk70_10)
    {
    case 1:
        break;
    case 2:
        if (actor_isAnimStopped(arg0) != 0)
        {
            func_80102424(arg0, 3);
        }
        break;
    case 3:
        temp_v0 = _character_findCharOfTransform(*(s32*)&arg0->unk50);
        temp = temp_v0 + 1 == 0;
        if (!(arg0->unk64_20) && (temp == 0))
        {
            if (timer_reachedZero(&arg0->unk54) != 0)
            {
                character_setControlsLocked(temp_v0, 0);
                flag_setValueTrue((enum flag_e)arg0->actorData[7]);
                arg0->unk64_20 = 1;
                if (arg0->actorData[6] != 0)
                {
                    func_80103110(arg0, 0U);
                }
                event_sendToActor(arg0, 7, 0);
            }
        }
        else if (!arg0->unk6C_0 || temp != 0)
        {
            if (timer_reachedZero_dupe(&arg0->unk58) != 0)
            {
                _gcaudiolist_play(0U);
                func_80102424(arg0, 4);
                arg0->unk64_20 = 0;
                arg0->unk54 = 0.375f;
            }
        }
        else
        {
            arg0->unk58 = 0.15f;
        }
        break;
    case 4:
        if (actor_isAnimStopped(arg0) != 0)
        {
            func_80103110(arg0, 0U);
            func_80102424(arg0, 1);
            flag_setValueFalse((enum flag_e)arg0->actorData[7]);
            (s32)arg0->unk50 = 0;
            event_sendToActor(arg0, 8, 0);
        }
        break;
    }
    arg0->unk6C_0 = 0;
}

s32 chswitch_initWithAnimation(Actor* arg0, enum flag_e arg1)
{
    s32 temp_v0;

    temp_v0 = flag_getValue(arg1);
    arg0->actorData[7] = arg1;
    if (temp_v0 != 0)
    {
        arg0->unk54 = 0.0f;
        func_80102424(arg0, 3);
    }
    else
    {
        arg0->unk54 = 0.375f;
        func_80102424(arg0, 1);
    }
    arg0->actorData[5] = -1U;
    (s32)arg0->unk50 = 0;
    arg0->actorData[6] = 0;

    actor_snapToGround(arg0);
    return temp_v0;
}

void chswitch_setFlags(Actor* arg0, s32 arg1)
{
    arg0->actorData[5] = arg1;
}

void chswitch_entrypoint_9(Actor* arg0)
{
    arg0->actorData[6] = 1;
}

void chswitch_updateFlagState(Actor *actor) {

    f32 position[3];
    s32 character;
    s32 clear;

    if (flag_getValue(actor->actorData[7])) {
        character = _plsu_findNearestCharacter(position, (u32 *)actor->position);
        clear = actor->actorData[6] == 0;
        func_80103110(actor, clear);
        if (actor->unk6C_0 == 0) {
            func_80102424(actor, 3);
            if (actor->actorData[6] == 0 && character != -1) {
                actor->unk64_20 = TRUE;
                *(s32 *)&actor->unk50 = character_getTransform(character);
                actor->unk6C_0 = 1;
            }
        } else {
            *(s32 *)&actor->unk50 = character_getTransform(character);
        }
    }
}

s32 chswitch_actor33F_eventHandler(Actor *actor, s32 event, s32 character) {
    s32 i;
    s32 properties;
    s32 enabled;
    s32 transform;
    s32 found;

    switch (event) {
        case 0x29:
            return chswitch_activateOnCollision(actor);
        case 0x32:
            *(s32 *)&actor->unk50 = character_getTransform(character);
            actor->unk58 = 0.15f;
            _gcaudiolist_play(0);
            actor->unk54 = 0.375f;
            func_80102424(actor, 2);
            func_80103110(actor, 1);
            character_setControlsLocked(character, 1);
            return 1;
        case EVENT_91_ACTOR_STOOD_ON:
            properties = character_getFloorProperties(character) & 0x08000000;
            enabled = flag_getValue(FLAG3_9D4_UNK);
            actor->unk6C_0 = enabled;
            transform = character_getTransform(character);
            *(s32 *)&actor->unk50 = transform;
            if (!properties && actor->unk70_10 == 1 && character_includedInTransformMask(character, actor->actorData[5]) && flag_getValue(FLAG3_9D4_UNK) && character_getActiveIndex() == character) {
                found = FALSE;
                for (i = 0; i != 8; i++) {
                    if (func_800F6438(i) && i != character && character_isStable(i) && character_getFloorMarker(i) == actor->marker) {
                        found = TRUE;
                        break;
                    }
                }
                if (!found) {
                    character_interruptWithMarkerAndPosition(character, actor->marker, actor->position);
                }
            }
            return 1;
        case EVENT_95_ACTOR_SPAWNED:
            chswitch_updateFlagState(actor);
            break;
        default:
            return 0;
    }
    return 1;
}

s32 chswitch_activateOnCollision(Actor *arg0) {
    s32 sp24;

    if (collision_getSourceKind(&sp24) == 1) {
        actor_callInitOnce(arg0);
        if (!(((BF_w64_17 *)(arg0))->b) && (flag_getValue((enum flag_e) arg0->actorData[7]) != 0)) {
            func_80102424(arg0, 3);
            actor_updateModelAnimation(arg0);
            ((Actor *)(arg0))->unk64_20 = 1;
            (*(u16 *)((s8 *)(arg0) + 0x6E)) = (u16) (((*(u16 *)((s8 *)(arg0) + 0x6E)) & 0xFE00) | 1);
        }
    }
    return 1;
}

void chswitch_updateAnimationState(Actor* arg0)
{
    switch (arg0->unk70_10)
    {
    case 2:
        if (actor_isAnimStopped(arg0) != 0)
        {
            flag_setValueTrue((enum flag_e)arg0->actorData[7]);
            func_80102424(arg0, 3);
            character_setControlsLocked(arg0->actorData[4], 0);
            event_sendToActor(arg0, 7, 0);
            return;
        }
    case 1:
        return;
    case 3:
        if (flag_getValue((enum flag_e)arg0->actorData[5]) != 0)
        {
            flag_setValueFalse((enum flag_e)arg0->actorData[5]);
            _gcaudiolist_play(0);
            func_80102424(arg0, 4);
            return;
        }
        break;
    case 4:
        if (actor_isAnimStopped(arg0) != 0)
        {
            flag_setValueFalse((enum flag_e)arg0->actorData[7]);
            func_80102424(arg0, 1);
            event_sendToActor(arg0, 8, 0);
        }
        break;
    }
}

void chswitch_initWithFlags(Actor* arg0, enum flag_e arg1, enum flag_e arg2)
{
    s32 temp_v0;
    s32 var_a1;

    temp_v0 = flag_getValue(arg1);
    arg0->actorData[7] = arg1;
    arg0->actorData[5] = arg2;
    if (arg2 != -1)
    {
        flag_setValueFalse(arg2);
    }
    if (temp_v0 != 0)
    {
        var_a1 = 3;
    }
    else
    {
        var_a1 = 1;
    }
    func_80102424(arg0, var_a1);
    actor_snapToGround(arg0);
}

void chswitch_updateTimedState(Actor* arg0)
{
    f32 sp24;
    f32 temp_f0;
    f32 temp_f0_2;

    sp24 = time_getDelta();
    switch (arg0->unk70_10)
    {
    case 1:
        if (arg0->unk64_20)
        {
            _gcaudiolist_play(0U);
            func_80102424(arg0, 2);
        }
        temp_f0 = arg0->unk58;
        if (temp_f0 <= 0.0f)
        {
            func_80103110(arg0, 0U);
            return;
        }
        arg0->unk58 = temp_f0 - sp24;
        return;
    case 2:
        if (actor_isAnimAt(arg0, 0.5f) != 0)
        {
            func_80102424(arg0, 3);
            actor_setAnimTimer(arg0, 0.5f);
            if (character_isUninterruptible(character_getActiveIndex()) == 0)
            {
                flag_setValueTrue((enum flag_e)arg0->actorData[7]);
                event_sendToActor(arg0, 7, 0);
                return;
            }
        }
        return;
    case 3:
        if (!(arg0->unk64_20))
        {
            _gcaudiolist_play(0U);
            func_80102424(arg0, 4);
        }
        temp_f0_2 = arg0->unk58;
        if (temp_f0_2 <= 0.0f)
        {
            func_80103110(arg0, 0U);
            return;
        }
        arg0->unk58 = temp_f0_2 - sp24;
        return;
    case 4:
        if (actor_isAnimStopped(arg0) != 0)
        {
            flag_setValueFalse((enum flag_e)arg0->actorData[7]);
            func_80102424(arg0, 1);
            event_sendToActor(arg0, 8, 0);
        }
        break;
    }
}

s32 chswitch_initStateFromFlag(Actor* arg0, enum flag_e arg1)
{
    s32 temp_v0;

    temp_v0 = flag_getValue(arg1);
    arg0->actorData[7] = arg1;
    if (temp_v0 != 0)
    {
        func_80102424(arg0, 3);
        actor_setAnimTimer(arg0, 0.5f);
    }
    else
    {
        func_80102424(arg0, 1);
    }
    arg0->unk64_20 = temp_v0;
    func_80103110(arg0, 0U);
    return temp_v0;
}
