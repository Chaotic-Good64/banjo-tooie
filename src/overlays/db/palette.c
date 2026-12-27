#include "common.h"

void dbpalette_getColor(s32 arg0, s32 arg1, void *arg2)
{
  u32 *temp_v0;
  int new_var;
  new_var = arg0;
  new_var = new_var + (arg1 * 4);
  temp_v0 = new_var;
  *((s32 *) (((s8 *) arg2) + 0)) = (s32) ((*temp_v0) & 0xFF);
  *((s32 *) (((s8 *) arg2) + 4)) = (s32) ((((u32) (*temp_v0)) >> 8) & 0xFF);
  *((s32 *) (((s8 *) arg2) + 8)) = (s32) ((((u32) (*temp_v0)) >> 0x10) & 0xFF);
  *((s32 *) (((s8 *) arg2) + 0xC)) = (s32) (((*temp_v0) >> 0x18) & 0xFF);
}

void dbpalette_setColor(s32 *arg0, s32 arg1, s32 *arg2) {
    arg0[arg1] = 0;
    arg0[arg1] |= arg2[0];
    arg0[arg1] |= arg2[1] << 8;
    arg0[arg1] |= arg2[2] << 0x10;
    arg0[arg1] |= arg2[3] << 0x18;
}
