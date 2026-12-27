#ifndef __BA_EGG_SETUP__
#define __BA_EGG_SETUP__


#include "common.h"
#include "ba/playerstate.h"
#include "ba/babykaz.h"
#include "ch/baddiesetup.h"
#include "core1/1E2B200.h"
#include "core2/1E6B900.h"
#include "core2/1E75920.h"
#include "core2/1E76CC0.h"
#include "core2/1E77A20.h"
#include "core2/1E9A960.h"
#include "core2/1EA3AA0.h"
#include "core2/1EB5980.h"
#include "core2/1EC8070.h"
#include "core2/1ECD170.h"
#include "core2/1ECE0B0.h"
#include "core2/1EE7080.h"
#include "ch/egg/clockwork.h"
#include "ch/egg/fire.h"
#include "ch/egg/golden.h"
#include "ch/egg/grenade.h"
#include "ch/egg/ice.h"
#include "ch/egg/normal.h"
#include "ch/egg/proximity.h"

s32 baeggsetup_getStructSize();
// baeggsetup_isMoveAllowed
void _baeggsetup_spawnRearEgg(s32);
// baeggsetup_fireRearEgg
// baeggsetup_spawnEggOfType
void _baeggsetup_spawnStoredEgg(s32);
// baeggsetup_fireForwardEgg
void _baeggsetup_fireEggWithVectors(PlayerState*, s32, f32*, f32*, f32*);
// baeggsetup_queueCharacterCallback
void _baeggsetup_playEggTypeSound(PlayerState*, s32);
// baeggsetup_playRearEggSound
void _baeggsetup_playSelectionSound(PlayerState*);

#endif // __BA_EGG_SETUP__
