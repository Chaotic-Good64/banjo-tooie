#ifndef __GL_SAVEGAME_H__
#define __GL_SAVEGAME_H__

#include "common.h"

s32 _glgamedata_write(s32);
void* _glgamedata_read(void*);
s8 _glsavegame_save(s8);
void _glsavegame_load(s8);

#endif
