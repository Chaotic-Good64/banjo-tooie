#ifndef __GL_DBSTRING_H__
#define __GL_DBSTRING_H__

#include "common.h"
#include "gl/dialog.h"
#include "core2/1EAF950.h"

char* _gldbstring_load(char* TextAddress, u32 asset_id);
char* _gldbstring_getLine(char* TextAddress, s16 index);
void _gldbstring_free(s32 asset_id);

#endif
