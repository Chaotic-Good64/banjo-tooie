#ifndef __BA_FLAMELINE__
#define __BA_FLAMELINE__


#include <ultra64.h>
#include "common.h"
#include "core1/1E29B60.h"
#include "core2/1E8DFA0.h"
#include "core2/1E93440.h"
#include "core2/1E97EF0.h"
#include "core2/1E9A960.h"
#include "core2/1EA1DA0.h"
#include "core2/1EA3AA0.h"
#include "core2/1EB5980.h"
#include "core2/1EC8070.h"
#include "core2/1EC9740.h"
#include "core2/1ECA640.h"

s32 _baflameline_getStructSize();
void _baflameline_spawnParticles(PlayerState*);
void _baflameline_spawnParticle(PlayerState*, f32*);
void _baflameline_free(PlayerState*);
void _baflameline_init(PlayerState*);
void _baflameline_setOrigin(PlayerState*, f32*);
void _baflameline_setDirection(PlayerState*, f32*);
void _baflameline_setLength(PlayerState*, f32);
void _baflameline_update(PlayerState*);

#endif // __BA_FLAMELINE__
