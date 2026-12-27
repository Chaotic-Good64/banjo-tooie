#ifndef __SC_INFOBAR_H__
#define __SC_INFOBAR_H__

#include "common.h"
#include "core1/heap.h"
#include "core2/1EB2840.h"
#include "core2/1EC2350.h"
#include "fx/dialog.h"

void _scinfobar_setVisible(s32, s32);
s32 _scinfobar_setQueuedIcon(s32, s32);
s32 _scinfobar_getIcon(s32);
s32 _scinfobar_isVisible(s32);
s32 _scinfobar_isAppearing(s32);


#endif
