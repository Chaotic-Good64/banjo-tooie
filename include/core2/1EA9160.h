#ifndef __CORE2_1EA9160_H__
#define __CORE2_1EA9160_H__

#include "common.h"
#include "props.h"
#include "collectableTypes.h"

#include "ch/baddiesetup.h"
#include "ch/bounce.h"
#include "ch/nests.h"
#include "su/baddieDll.h"

#include "core2/1EA1DA0.h"
#include "core2/1EB3750.h"
#include "core2/1EB5980.h"

#include "core2/1EC8070.h"
#include "core2/1ED4E30.h"
#include "core2/1EDA900.h"
#include "core2/1EDC7B0.h"

#include "core2/1EDFED0.h"
#include "core2/1EE1510.h"

void collectable_setLevelIndexStart(s32);
s32 collectable_getLevelIndexStart();
void collectable_setLightParams(s32, s32, s32);
s32 collectable_setJinjoPattern();
void collectable_sendSpawnEvents(Actor*, s32, CollectableId, s32);
s32 collectable_getTotalInLevel(CollectableId, s32);
s32 collectable_isValidIdx(s32, CollectableId);
//Get Total Number of Given Object
s32 collectable_getCollectedInLevel(CollectableId, s32);
s32 collectable_getCollected(CollectableId);
void collectable_setSpawnMapForJiggy(u32, u32);
void collectable_setMapForJiggy(s32, CollectableId, s16);
void collectable_setMarkerForJiggy(s32, CollectableId, ActorMarker*);
ActorMarker* collectable_getMarkerForJiggy(s32, CollectableId);
s16 collectable_getSpawnMapForJiggy(s32, CollectableId);
//Get Associated Level Id of given item
s32 collectable_getItemFlag(s32 itemIndex, CollectableId itemType);
void collectable_setCoordsForJiggy(s32, s32, f32*);
void collectable_getJiggyCoords(s32, CollectableId, f32*);
//Check if collectable is valid type
s32 collectable_getStartIdx(CollectableId itemType);
s32 collectable_getTotalCount(CollectableId itemType);
s32 collectable_getSpawnFlag(s32, CollectableId);
s32 collectable_getCollectedFlag(s32, CollectableId);
//Is Item Spawned
s32 collectable_isSpawned(s32, CollectableId);
void collectable_setSpawnedTrue(s32, CollectableId);
void collectable_setSpawnedFalse(s32, CollectableId);
//Is Item Collected
s32 collectable_isCollected(s32, CollectableId);
void collectable_collectItem(s32, CollectableId);
void collectable_setJiggySpawnedAndCollected(s32, CollectableId, u32);
s32 collectable_getJinjoColor(s32);
ActorMarker* collectable_itemSetup(s32, f32*, s32, ActorMarker*);
//Spawn Collectable
void collectable_spawnItem(u32, CollectableId, f32*, u32, ActorMarker*);
ActorMarker *collectable_spawnUncollectedItem(s32, CollectableId, f32[3], s32, s32);
//Despawn Collectable
void collectable_despawn(s32, CollectableId);
void collectable_getJiggyActorPosition(s32, CollectableId, f32*);
void collectable_setJiggyActorPosition(s32, CollectableId, f32*);
//Get Total Number of Jinjos of Type
s32 collectable_getNumJinjoOfColor(u32);
//Get Total Number of Jinjos Collected of Type
s32 collectable_getNumJinjoCollectedColor(s32 JinjoColor);
s32 collectable_findNoteIndexByColor(s32, s32);

#endif
