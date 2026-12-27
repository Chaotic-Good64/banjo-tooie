#ifndef __CH_BOUNCE_H__
#define __CH_BOUNCE_H__

#include "common.h"
#include "props.h"

void _chbounce_setSpawnAngle(f32);
#ifndef MERGE_OWN__chbounce_entrypoint_5
Actor* _chbounce_spawnFromActor(u16, s32);
#endif
void _chbounce_spawnBundleAtCoords(s32, f32*);
Actor* _chbounce_spawnItemBundle(s32, f32*, PropId);
void _chbounce_updateMotion(Actor*);
s32 _chbounce_entrypoint_10(Actor*);

#endif
