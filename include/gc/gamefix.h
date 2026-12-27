#ifndef __GC_GAME_FIX_H__
#define __GC_GAME_FIX_H__

#include "core2/1EA9160.h"
#include "core2/1EAAD80.h"
#include "core2/1EB3750.h"
#include "jiggies.h"
#include "gameflags.h"

void _gcgamefix_apply(); 
void _gcgamefix_awardJinjoFamilies(s32 arg0);
void gcgamefix_syncProgressFlags(void);
void func_8080011C_gcgamefix(void);
void gcgamefix_restoreDippyJiggy(void);
#endif
