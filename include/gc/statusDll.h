#ifndef __GC_STATUS_DLL__
#define __GC_STATUS_DLL__


#include <ultra64.h>
#include "common.h"

void _gcstatusDll_init();
// gcstatusDll_setPlayerCount
void _gcstatusDll_setConfiguredPlayerCount(s32);
s32 _gcstatusDll_setPlayerStatus(s32, s32);
// gcstatusDll_entrypoint_4
// gcstatusDll_setWinner
// gcstatusDll_setPlayerTeam
// gcstatusDll_setTimeLimitMinutes
// gcstatusDll_setTargetScore
// gcstatusDll_entrypoint_9
s32 _gcstatusDll_getConfiguredPlayerCount();
s32 _gcstatusDll_getPlayerCount(void);
// gcstatusDll_entrypoint_12
s32 _gcstatusDll_getPlayerCharacter();
// gcstatusDll_getPlayerCharacter
// gcstatusDll_getGameStatus
// gcstatusDll_getWinner
// gcstatusDll_getPlayerTeam
// gcstatusDll_getTimeLimitMinutes
// gcstatusDll_getTargetScore
// gcstatusDll_entrypoint_19
// gcstatusDll_isPlayerInDamageMatch

#endif // __GC_STATUS_DLL__
