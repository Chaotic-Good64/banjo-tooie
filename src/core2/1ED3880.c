#include "core2/1ED3880.h"

void mapModel_defragPointers(u8 *arg0, u8 *arg1)
{
  u32 temp_s1;
  u32 var_s0;
  void *temp_a0;
  var_s0 = arg0 + 8;
  temp_s1 = (((*((s32 *) (((s8 *) arg1) + 0x2C))) * 8) + arg0) + 8;
  if (var_s0 < temp_s1)
  {
    do
    {
      temp_a0 = *((void **) (((s8 *) var_s0) + 4));
      if (temp_a0 != NULL)
      {
        *((void **) (((s8 *) var_s0) + 4)) = defrag(temp_a0);
      }
      var_s0 += 8;
    }
    while (var_s0 < temp_s1);
  }
  defrag(arg0);
}
