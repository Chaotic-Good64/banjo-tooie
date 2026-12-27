#ifndef __BA_SUB__
#define __BA_SUB__


#include <ultra64.h>
#include "common.h"
#include "ba/playerstate.h"
#include "ba/egg/cursor.h"
#include "ba/egg/fire.h"
#include "ba/yaw.h"
#include "ba/wobble.h"
#include "ch/baddiesetup.h"
#include "ch/torpedo.h"
#include "core2/1E68670.h"
#include "core2/1E6B900.h"
#include "core2/1E6F080.h"
#include "core2/1E75710.h"
#include "core2/1E75920.h"
#include "core2/1E76CC0.h"
#include "core2/1E9A960.h"
#include "core2/1EB2840.h"
#include "core2/1EBA250.h"
#include "core2/1EC8070.h"
#include "core2/1ECA640.h"
#include "core2/1ECD170.h"
#include "core2/1ECE0B0.h"
#include "core2/1EDA900.h"
#include "core2/1EE7080.h"

void _basub_signalTorpedoes(PlayerState*);
f32 _basub_entrypoint_2(PlayerState*);
void _basub_entrypoint_3(PlayerState*, f32, f32);
void _basub_spawnPing(s32);
void _basub_startTorpedo(PlayerState*);
void _basub_handleTorpedoEvent(ActorMarker*, s32, s32);
void _basub_fireTorpedo(s32, s32);
void _basub_queueTorpedoRequest(PlayerState*, f32);
void _basub_end(PlayerState*);
void _basub_init(PlayerState*);
void _basub_setEnginePitch(PlayerState*, f32);
void _basub_entrypoint_12(PlayerState*, f32);
void _basub_setModelSpinSpeed(PlayerState*, f32);
void _basub_setTorpedoBurstUpgrade(PlayerState*, s32);

#endif // __BA_SUB__
