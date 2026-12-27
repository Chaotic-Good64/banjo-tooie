#include "su/baddiefind.h"

Actor* subaddiefind_findActorByVariant(s32, s32);

Actor* subaddiefind_findNearestActor(f32* arg0, s32 propId, s32 arg2, f32* arg3)
{
    Actor* var_v0;
    Actor* var_s3;
    f32 temp_f0;
    f32 var_f20;
    s32 sp54;
    //Set to True after finding the first object matching the necessary parameters
    s32 found;
    var_s3 = NULL;
    var_f20 = 0.0f;
    found = 0;
    var_v0 = actorList_getLast(&sp54);
    while (var_v0 != NULL)
    {
        if (((propId == var_v0->unk6C_9) || (propId < 0)) && (arg2 != (var_v0->unk70_10)) && (var_v0->unk6C_9 != 0x215) && (var_v0->unk6C_9 != 0x243) && !(var_v0->unk64_17))
        {
            //Get Distance between given coords and actor coords with matching propId
            temp_f0 = ml_vec3f_distance_sq(arg0, var_v0->position);
            //If this object is closer than the last stored distance
            if (temp_f0 < var_f20 || found == 0)
            {
                var_f20 = temp_f0;
                var_s3 = var_v0;
                found = 1;
            }
        }
        var_v0 = actorList_getNext(&sp54);
    }
    if (arg3 != NULL)
    {
        arg3[0] = sqrtf(var_f20);
    }
    return var_s3;
}

Actor* subaddiefind_findNearestOtherActor(Actor* arg0, s32 arg1, s32 arg2, f32* arg3)
{
    Actor* var_s5;
    Actor* var_v0;
    f32 temp_f0;
    s32 sp48;
    f32 var_f20;

    var_s5 = NULL;
    var_f20 = 1e10f;
    var_v0 = actorList_getLast(&sp48);
    while (var_v0 != NULL)
    {
        if (((arg1 == var_v0->unk6C_9) || (arg1 < 0)) && (arg2 != var_v0->unk70_10) && (var_v0->unk6C_9 != 0x215) && (var_v0->unk6C_9 != 0x243) && !(var_v0->unk64_17) && (var_v0->marker != arg0->marker))
        {
            temp_f0 = ml_vec3f_distance(arg0->position, var_v0->position);
            if (temp_f0 < var_f20)
            {
                var_f20 = temp_f0;
                var_s5 = var_v0;
            }
        }
        var_v0 = actorList_getNext(&sp48);
    }
    if (arg3 != NULL)
    {
        *arg3 = var_f20;
    }
    return var_s5;
}

Actor* subaddiefind_findActorByPropId(s32 propId, s32* arg1)
{
    Actor* var_v0;
    s32 sp20;

    var_v0 = actorList_getLast(&sp20);
    while (var_v0 != NULL)
    {
        if ((propId == var_v0->unk6C_9) && !(var_v0->unk64_17))
        {
            if (arg1 != NULL)
            {
                arg1[0] = sp20;
            }
            return var_v0;
        }
        var_v0 = actorList_getNext(&sp20);
    }
    return NULL;
}

Actor* subaddiefind_findNextActorByPropId(s32 propId, s32* arg1)
{
    Actor* var_v0;

    var_v0 = actorList_getNext(arg1);
    while (var_v0 != NULL)
    {
        if ((propId == var_v0->unk6C_9) && !(var_v0->unk64_17))
        {
            return var_v0;
        }
        var_v0 = actorList_getNext(arg1);
    }
    return NULL;
}

s32 subaddiefind_findActorsByPropId(s32 propId, Actor **out, s32 max) {
    s32 iter[2];
    s32 count = 0;
    Actor *actor;
    for (actor = actorList_getLast(iter); actor != NULL; actor = actorList_getNext(iter)) {
        if (actor->unk6C_9 == propId && !actor->unk64_17) {
            *out++ = actor;
            count++;
            if (count == max) {
                return count;
            }
        }
    }
    return count;
}

Actor *actorList_getLast(s32 *);
Actor *actorList_getNext(s32 *);

typedef struct {
    u8 pad0[0x64];
    u32 pad64_18 : 14;
    u32 unk64_17 : 1;
    u32 pad64_0 : 17;
    u8 pad68[4];
    u32 pad6C_21 : 11;
    u32 unk6C_9 : 12;
    u32 pad6C_0 : 9;
} Struct_subaddiefind_5;

s32 subaddiefind_findActorsNearPosition(s32 id, Actor **out, s32 max, f32 *pos, f32 dist, f32 (*distfn)(f32 *, f32 *)) {
    s32 iter[2];
    s32 n = 0;
    Actor *a;

    dist *= dist;
    for (a = actorList_getLast(iter); a != NULL; a = actorList_getNext(iter)) {
        if ((id == ((Struct_subaddiefind_5 *)a)->unk6C_9) && !((Struct_subaddiefind_5 *)a)->unk64_17) {
            if (distfn(pos, a->position) < dist) {
                n++;
                *out++ = a;
                if (n == max) {
                    return n;
                }
            }
        }
    }
    return n;
}

s32 subaddiefind_findActorsByPropIds(s16 *propIds, Actor **out, s32 max) {
    Actor *actor;
    s16 *p;
    s32 iter;
    s32 count;

    count = 0;
    for (actor = actorList_getLast(&iter); actor != NULL; actor = actorList_getNext(&iter)) {
        if (!actor->unk64_17) {
            for (p = propIds; *p != -1; p++) {
                if (actor->unk6C_9 == *p) {
                    count++;
                    *out++ = actor;
                    if (count == max) {
                        return count;
                    }
                }
            }
        }
    }
    return count;
}

s32 subaddiefind_linkNearestActor(Actor* arg0, s32 propId, s32 arg2)
{
    f32 sp24;
    Actor* temp_v0;

    temp_v0 = subaddiefind_findNearestActor(arg0->position, propId, -1, &sp24);
    if ((temp_v0 != NULL) && (sp24 < (f32)arg2))
    {
        arg0->unk3C = temp_v0->marker;
    }
    else
    {
        arg0->unk3C = 0;
    }
    return (s32)arg0->unk3C != 0 ? sp24 : -1.0f;
}

Actor* subaddiefind_findActorByMarkerId(s32 arg0)
{
    Actor* var_v0;
    s32 sp20;

    var_v0 = actorList_getLast(&sp20);
    while (var_v0 != NULL)
    {
        if ((arg0 == var_v0->marker->unk12_1) && !(var_v0->unk64_17))
        {
            return var_v0;
        }
        var_v0 = actorList_getNext(&sp20);
    }
    return NULL;
}

s32 subaddiefind_countActorsByPropId(s32 propId)
{
    Actor* var_v0;
    s32 var_s0;
    s32 sp2C;

    var_s0 = 0;
    var_v0 = actorList_getLast(&sp2C);
    while (var_v0 != NULL)
    {
        if (propId == var_v0->unk6C_9 && !var_v0->unk64_17)
        {
            var_s0 += 1;
        }
        var_v0 = actorList_getNext(&sp2C);
    }
    return var_s0;
}

s32 subaddiefind_linkActorByVariant(Actor* arg0, s32 propId, s32 arg2)
{
    Actor* temp_v0;
    temp_v0 = subaddiefind_findActorByVariant(propId, arg2);
    arg0->unk3C = (temp_v0 != NULL) ? temp_v0->marker : 0;
    return arg0->unk3C != 0 ? 1 : 0;
}

typedef struct { u8 pad0[0x76]; u16 unk76; } Struct_subaddiefind_11_actor;
Actor *subaddiefind_findActorByVariant(s32 propId, s32 target) {
    Actor *actors[20];
    s32 count = subaddiefind_findActorsByPropId(propId, actors, 20);
    s32 i;
    for (i = 0; i < count; i++) {
        if (target == ((u32)((Struct_subaddiefind_11_actor *)actors[i])->unk76 >> 7)) {
            return actors[i];
        }
    }
    return NULL;
}

Actor* subaddiefind_findActorBySplineId(s32 arg0)
{
    Actor* var_v0;
    s32 sp20;

    var_v0 = actorList_getLast(&sp20);
    while (var_v0 != NULL)
    {
        if (!(var_v0->unk64_17) && (arg0 == var_v0->unk6C_21))
        {
            return var_v0;
        }
        var_v0 = actorList_getNext(&sp20);
    }
    return NULL;
}

void *subaddietaxi_getActorList(void);
s32 **cube_getNearbyCubeList(s32);
void *cube_getProps(s32 *);
void *cube_getPropsEnd(s32 *);

typedef struct {
    ActorMarker *marker;
    u8 pad4[4];
    u32 flags;
} Struct_subaddiefind_13;

typedef struct {
    u8 pad0[0x64];
    u32 pad64_18 : 14;
    u32 unk64_17 : 1;
    u32 pad64_0 : 17;
} Struct_subaddiefind_13_a;

Actor **subaddiefind_getActorsInCube(s32 arg0) {
    Actor **out = subaddietaxi_getActorList();
    s32 n = 0;
    s32 **list = cube_getNearbyCubeList(arg0);
    Struct_subaddiefind_13 *it;
    Struct_subaddiefind_13 *end;
    Actor *a;

    for (; *list != NULL; list++) {
        it = cube_getProps(*list);
        end = cube_getPropsEnd(*list);
        for (; it < end; it++) {
            if ((it->flags & 1) && (*(u16 *)((u8 *)it->marker + 0x18) & 1)) {
                a = actorList_getFromMarker(it->marker);
                if (!((Struct_subaddiefind_13_a *)a)->unk64_17) {
                    out[n++] = a;
                }
            }
        }
    }
    out[n] = NULL;
    return out;
}
