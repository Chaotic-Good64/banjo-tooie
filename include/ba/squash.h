#ifndef __BA_SQUASH__
#define __BA_SQUASH__


#include <ultra64.h>
#include "common.h"
#include "ba/playerstate.h"
#include "ba/physics.h"
#include "core1/1E2B200.h"
#include "core2/1E6B900.h"
#include "core2/1E76CC0.h"
#include "core2/1EB2840.h"
#include "core2/1EBA250.h"
#include "core2/1ECA640.h"

s32 basquash_getStructSize();
// basquash_setState
void _basquash_entrypoint_1(PlayerState*);
void _basquash_entrypoint_2(PlayerState*);
// basquash_start
// basquash_updateSound
// basquash_updateScale
void _basquash_update(PlayerState*);

#endif // __BA_SQUASH__
