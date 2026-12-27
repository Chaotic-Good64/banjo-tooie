#ifndef __CORE2_1E8EFC0_H__
#define __CORE2_1E8EFC0_H__

#include "common.h"
#include "fx/sparkle.h"
#include "core2/1E8DFA0.h"
#include "core2/1E8F430.h"
#include "core2/1E93440.h"
#include "core2/1EB2840.h"

s32 pem_getEmitterByIndex(u8);
s32 pem_allocEmitterSlot(s32);
void pem_free(u8);
void pem_defragAll(void);

#endif
