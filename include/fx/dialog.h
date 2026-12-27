#ifndef __FX_DIALOG_H__
#define __FX_DIALOG_H__

#include "common.h"
#include "core2/1EAF950.h"
#include "core2/1EB5E70.h"
#include "core2/1EB93C0.h"
#include "core2/1EBB4F0.h"
#include "core2/1EC8070.h"
#include "core2/1EDD9C0.h"

void _fxdialog_reset(void);
void _fxdialog_setPosition(s32 arg0, s32 arg1);
void _fxdialog_setScale(f32);
void _fxdialog_drawGlyph(GraphicsBuffers*, f32, s32, s32);
void _fxdialog_drawIcon(GraphicsBuffers*, s32, s32, f32, f32, s32, s32);

#endif
