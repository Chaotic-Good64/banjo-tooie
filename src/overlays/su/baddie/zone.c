#include "common.h"

void subaddiezone_update(Actor *actor) {
    if (!actor->unk70_18) {
        actor->unk78 = _glzone_updateContainingIndex(mapModel_getSectionCollisionData(0), actor->position, actor->unk78);
    }
}

void subaddiezone_isActorInZone(u8 *arg0) {
    _glzone_getFlag(mapModel_getZoneData(), arg0[0x78]);
}
