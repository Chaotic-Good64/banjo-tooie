#include "core2/1EDA900.h"

extern f32 D_80135A70[3];
extern f32 D_80135A7C;
extern void* D_80135A80;

void event_setVector(f32* arg0)
{
    ml_vec3f_copy(D_80135A70, arg0);
}

void event_getVector(f32* arg0)
{
    ml_vec3f_copy(arg0, D_80135A70);
}

void event_setFloatArg(f32 arg0) {
    D_80135A7C = arg0;
}

f32 event_getFloatArg(void) {
    return D_80135A7C;
}

void event_setPointerArg(void* arg0) {
    D_80135A80 = arg0;
}

void* event_getPointerArg()
{
    return D_80135A80;
}

s32 event_sendToActor(Actor* actor, ActorEventId eventId, s32 arg2)
{
    s32 pad;
    s32 sp28;
    s32 sp24;
    s32 syscallIndex;

    if (actor->unk74_28)
    {
        syscallIndex = ovl_getSyscallIndex(actor->pointerToSyscallEntry);
        if (syscallIndex != 0)
        {
            sp24 = ovl_getSyscallState(syscallIndex);
        }
        else
        {
            sp24 = 0;
        }
        //Call the actor's event handler function
        sp28 = (actor_getActorData(actor))->eventHandler(actor, eventId, arg2);
        if ((syscallIndex != 0) && (sp24 == 0) && (sp28 <= 0))
        {
            ovl_unloadSyscall((Syscall*)actor->pointerToSyscallEntry);
        }
        return sp28;
    }
    return -1;
}

s32 event_sendToActorByMarker(ActorMarker* arg0, ActorEventId eventId, s32 arg2)
{
    return event_sendToActor(actorList_getFromMarker(arg0), eventId, arg2);
}

s32 event_sendToActorsOfType(s32 propId, ActorEventId eventId, s32 arg2)
{
    Actor* actorToCheck;
    s32 LastIndex;
    s32 temp_v0;
    s32 var_s0;

    var_s0 = 0;
    actorToCheck = actorList_getLast(&LastIndex);
    //Loop through the actors to find matching propIds to send events to
    while (actorToCheck != NULL)
    {
        if (!(actorToCheck->unk64_17) && (propId == actorToCheck->unk6C_9))
        {
            //Send the event to the actor's event handler
            temp_v0 = event_sendToActor(actorToCheck, eventId, arg2);
            if ((temp_v0 > 0) && (var_s0 == 0))
            {
                var_s0 = temp_v0;
            }
        }
        //Get the next Actor in the list
        actorToCheck = actorList_getNext(&LastIndex);
    }
    return var_s0;
}

s32 event_sendToAllActors(s32 eventId, s32 arg1) {
    s32 ret;
    s32 iter;
    s32 result;
    Actor *actor;

    ret = 0;
    actor = actorList_getLast(&iter);
    while (actor != NULL) {
        if (!actor->unk64_17) {
            result = event_sendToActor(actor, eventId, arg1);
            if ((result > 0) && (ret == 0)) {
                ret = result;
            }
        }
        actor = actorList_getNext(&iter);
    }
    return ret;
}

s32 event_sendToActorsInRadius(f32 *position, f32 radius, ActorEventId event, s32 arg3) {
    s32 ret;
    s32 iter;
    Actor *actor;
    s32 result;

    ret = 0;
    radius = radius * radius;
    for (actor = actorList_getLast(&iter); actor != NULL; actor = actorList_getNext(&iter)) {
        if (!actor->unk64_17 && (ml_vec3f_distance_sq(actor->position, position) < radius)) {
            result = event_sendToActor(actor, event, arg3);
            if ((result > 0) && (ret == 0)) {
                ret = result;
            }
        }
    }
    return ret;
}

typedef struct {
    ActorMarker *marker;
    s32 unk4;
    u32 unk8_1 : 31;
    u32 unk8_0 : 1;
} Struct_801013A8;

s32 *cube_getNearbyCubeList(f32 *);
s32 cube_getBoundary(void);
s32 cube_getSize(void);
Struct_801013A8 *cube_getProps(s32);
Struct_801013A8 *cube_getPropsEnd(s32);

s32 event_sendToNearbyCubes(f32 *position, s32 eventId, s32 arg2) {
    s32 *cubes;
    Struct_801013A8 *prop;
    Struct_801013A8 *end;
    s32 result;
    s32 ret;
    s32 cube;
    Struct_801013A8 *lastProp;
    Actor *actor;
    f32 dist;

    cubes = cube_getNearbyCubeList(position);
    ret = 0;
    for (; *cubes != 0; cubes++) {
        prop = cube_getProps(*cubes);
        end = cube_getPropsEnd(*cubes);
        for (; prop < end; prop++) {
            if (prop->unk8_0 && prop->marker->unk18_16) {
                result = event_sendToActorByMarker(prop->marker, eventId, arg2);
                if ((result > 0) && (ret == 0)) {
                    ret = result;
                }
            }
        }
    }
    if (&position) {}
    cube = cube_getBoundary();
    prop = cube_getProps(cube);
    lastProp = cube_getPropsEnd(cube);
    for (; prop < lastProp; prop++) {
        if (prop->unk8_0 && prop->marker->unk18_16) {
            actor = actorList_getFromMarker(prop->marker);
            dist = ml_vec3f_distance_sq(actor->position, position);
            if (dist < (1.5f * cube_getSize()) * (cube_getSize() * 1.5f)) {
                event_sendToActor(actor, eventId, arg2);
                if ((result > 0) && (ret == 0)) {
                    ret = result;
                }
            }
        }
    }
    return ret;
}
