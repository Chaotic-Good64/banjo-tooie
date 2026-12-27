#include "common.h"

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E33E20/rarezip_inflateNoInterrupts.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E33E20/rarezip_inflate.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E33E20/inflate.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E33E20/inflate_block.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E33E20/inflate_dynamic.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E33E20/inflate_stored.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E33E20/inflate_fixed.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E33E20/huft_build.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E33E20/inflate_codes.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E33E20/rarezip_buildFixedTables.s")

extern s32 D_8007D158;

s32 func_8001D30C(void)
{
  s32 *new_var2;
  s32 *new_var3;
  s32 *new_var;
  new_var2 = &D_8007D158;
  new_var3 = new_var2;
  if (new_var3)
  {
    new_var3 = new_var2;
  }
  new_var = new_var3;
  return *new_var;
}

extern s32 D_8003F760;

s32 func_8001D31C(void)
{
  s32 *new_var2;
  s32 *new_var4;
  s32 *new_var3;
  s32 *new_var5;
  s32 *new_var;
  new_var2 = &D_8003F760;
  if (1)
  {
    new_var5 = new_var2;
    new_var4 = &(*new_var5);
    if (new_var5)
    {
    }
    new_var = new_var4;
    new_var3 = new_var;
    new_var2 = &D_8003F760;
  }
  return (*new_var3) ^ 0;
  ;
}

extern s32 D_8003F764;

s32 func_8001D32C(void)
{
  s32 *new_var;
  s32 *new_var2;
  s32 *new_var3;
  s32 *new_var4;
  new_var2 = (new_var = &D_8003F764);
  if ((new_var2 && new_var2) && new_var2)
  {
  }
  new_var = new_var2;
  new_var4 = new_var;
  if ((!new_var) && (!new_var4))
  {
  }
  new_var3 = new_var;
  new_var2 = new_var3;
  return *new_var2;
}
