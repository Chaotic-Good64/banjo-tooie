#ifndef __BA_SETUP__
#define __BA_SETUP__


#include <ultra64.h>
#include "common.h"
#include "ba/playerstate.h"
#include "ba/data.h"
#include "ba/drone.h"
#include "ba/setup.h"
#include "ba/shoes.h"
#include "ba/statetimer.h"
#include "ba/yaw.h"
#include "bs/state.h"
#include "core2/1E66990.h"
#include "core2/1E6B900.h"
#include "core2/1E77A20.h"
#include "core2/1E78170.h"
#include "core2/1E79FD0.h"
#include "core2/1E7BFA0.h"
#include "core2/1E831D0.h"
#include "core2/1EA0210.h"
#include "core2/1EA0690.h"
#include "core2/1EB3750.h"
#include "core2/1EB45C0.h"
#include "core2/1EC3810.h"
#include "core2/1EC8070.h"
#include "core2/1ECD170.h"
#include "core2/1ECE0B0.h"
#include "gc/level.h"
#include "gl/cutDll.h"
#include "gs/propctrl.h"
#include "pl/camera.h"
#include "su/deathmatch.h"

s32 basetup_getStructSize();
// basetup_initWaterState
// basetup_updateShoes
// basetup_snapPositionDown
// basetup_checkTrexExit
void _basetup_setFirstPersonState(s32, s32);
// basetup_initCharacterState
// basetup_updateCharacter
// basetup_checkSpawn
// basetup_findSpawnMarker
// basetup_findCharacterProp
// basetup_getTransformation
// basetup_initPlayer
void _basetup_entrypoint_3(PlayerState*);
void basetup_entrypoint_4(s32 arg0);
void _basetup_entrypoint_4(PlayerState*);

#endif // __BA_SETUP__
