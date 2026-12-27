#ifndef __CH_FACTORYWORKER_DIRTY_H__
#define __CH_FACTORYWORKER_DIRTY_H__

#include "common.h"
#include "core2/1EE1510.h"
#include "core2/1ED8C80.h"
#include "core2/1EB3750.h"

void _chfactoryworkerdirty_setWorkerState(s32, s32);
void _chfactoryworkerdirty_sendWorkerVector(s32, f32*, f32);
void _chfactoryworkerdirty_sendWorkerValue(s32, f32);
void chfactoryworkerdirty_freeExpression(Actor* arg0);

#endif
