#ifndef __GC_FRONTEND_H__
#define __GC_FRONTEND_H__

#include "common.h"

void _gcfrontend_completeCategoryEntries();
void _gcfrontend_markEntryComplete(s32);
void _gcfrontend_resetCurrentAction();
void _gcfrontend_resetAction();
void _gcfrontend_resetCollectedJiggies();
void _gcfrontend_clearSaveSlot();

#endif
