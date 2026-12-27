#include "common.h"

typedef struct {
    ActorMarker *marker;
    s32 unk4;
} Struct_subaddielink;

Actor *actorList_getFromMarker(ActorMarker *);
Actor *_subaddiefind_findActorByMarkerId(s32);

void subaddielink_init(Struct_subaddielink *link) {
    link->unk4 = 0;
    link->marker = NULL;
}

void subaddielink_setMarker(Struct_subaddielink *link, ActorMarker *marker) {
    if (marker != NULL) {
        link->unk4 = marker->unk12_1;
        link->marker = marker;
    } else {
        subaddielink_init(link);
    }
}

s32 subaddielink_isValid(Struct_subaddielink *link) {
    if (link->marker != NULL) {
        if (link->unk4 == link->marker->unk12_1 && !actorList_getFromMarker(link->marker)->unk64_17) {
            return 1;
        }
        link->marker = NULL;
        link->unk4 = 0;
    }
    return 0;
}

s32 subaddielink_findMarker(s32 *link) {
    Actor *actor;

    link[0] = 0;
    if (link[1]) {
        actor = _subaddiefind_findActorByMarkerId(link[1]);
        if (actor) {
            link[0] = (s32)actor->marker;
        }
    }
    return link[0] != 0;
}

s32 subaddielink_getActor(s32 *arg0) {
    if (subaddielink_isValid(arg0) == 0) {
        return 0;
    }
    return actorList_getFromMarker(*arg0);
}

void subaddielink_copy(s32 *arg0, s32 *arg1) {
    arg1[0] = arg0[0];
    arg1[1] = arg0[1];
}
