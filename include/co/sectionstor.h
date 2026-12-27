#ifndef __CO_SECTION_STOR_H__
#define __CO_SECTION_STOR_H__

#include "memory.h"
#include "gc/collectDLL.h"
#include "core2/1EB3750.h"


void _cosectionstor_clear();
void _cosectionstor_free();
void _cosectionstor_defragment();
void _cosectionstor_save(s32);

#endif
