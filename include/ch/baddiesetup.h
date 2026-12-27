#ifndef __CH_BADDIE_SETUP_H__
#define __CH_BADDIE_SETUP_H__

#include "common.h"
#include "core2/1EE1510.h"
#include "core2/1E7F4D0.h"
#include "ch/bounce.h"

void _chbaddiesetup_addCallback(u32*);
void _chbaddiesetup_addCallbackWithArg(s32*, s32);
void _chbaddiesetup_addCallbackWithTwoArgs(s32*, ActorMarker*, s32);
void _chbaddiesetup_addCallbackWithFourArgs(void*, s32, s32, s32, s32);
void _chbaddiesetup_addCallbackWithFiveArgs(s32, s32, s32, s32, s32, s32);
void _chbaddiesetup_addCallbackWithSixArgs(s32*, s32, s32, s32, s32, u32, ActorMarker*);
void _spawnQueue_bundle_f32();
void _spawnQueue_bundleWithYaw_f32(); //unk ARGS
#endif
