#ifndef __CH_PICKUPS_H__
#define __CH_PICKUPS_H__

#include "common.h"

#include "core2/1E691A0.h"
#include "core2/1EB2840.h"
#include "core2/1EE27C0.h"
#include "core2/1EDCA30.h"
#include "core2/1EC8070.h"
#include "core2/1EDB4D0.h"
#include "core2/1ED8C80.h"
#include "core2/1ED4E30.h"
#include "core2/1ECE0B0.h"
#include "core2/1EDA900.h"

#include "fx/sparkle.h"
#include "su/baddieaudioquick.h"

#include "ch/doubloon.h"
#include "su/deflect.h"

typedef struct {
    f32 unk0[3];
    f32 unkC;
    f32 unk10[3];
    f32 unk14;
    f32 unk18;
    f32 unk1C;
}PickupsData;

s32* _chpickups_actor1D9_getActorData(void);
s32* _chpickups_actor3CA_getActorData(void);
s32* _chpickups_actor3CB_getActorData(void);
s32* _chpickups_actor481_getActorData(void);
s32* _chpickups_actor4E2_getActorData(void);
s32* _chpickups_actor4E3_getActorData(void);
s32* _chpickups_actor4E4_getActorData(void);
s32* _chpickups_actor4D7_getActorData(void);
s32* _chpickups_actor515_getActorData(void);
s32* _chpickups_actor516_getActorData(void);
s32* _chpickups_actor4B7_getActorData(void);

void chpickups_collect(Actor* arg0);

#endif
