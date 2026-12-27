#include "ba/deathmatch.h"

void badeathmatch_setTimer(PlayerState* self, f32 arg1);
extern u8 D_80800550_badeathmatch[];

void func_80800000_badeathmatch(PlayerState* self)
{
    self->deathmatch->unk20 = 1;
    self->deathmatch->unk21 = 0;
    self->deathmatch->unk22 = 0;
    self->deathmatch->unk23 = 0;
}

u8 badeathmatch_getNextEggType(s32 arg0) {
    return D_80800550_badeathmatch[arg0 - 1];
}

s32 badeathmatch_selectEggType(PlayerState *self)
{
  BaDeathmatch *deathmatch;
  s32 count;
  s32 max;
  u32 current;
  typedef struct 
  {
    s16 capacity[8];
    s16 available[8];
  } Inventory;
  deathmatch = self->deathmatch;
  current = deathmatch->unk20;
  count = 1;
  ;
  for (count = 1; count < 8; count++)
  {
    current = badeathmatch_getNextEggType(current);
    if (((Inventory *) deathmatch)->available[current] != 0)
    {
      break;
    }
  }

  while (((Inventory *) deathmatch)->capacity[current] == 0)
  {
    current = badeathmatch_getNextEggType(current);
  }

  self->deathmatch->unk20 = current;
  func_800FC6B0(_egg_getSwapSound(current));
  return current;
}

void badeathmatch_init(PlayerState* self)
{
    BaDeathmatch* temp_v0;

    if (map_hasSectionFlag(0x40) != 0)
    {
        temp_v0 = heap_alloc(0x30);
        self->deathmatch = temp_v0;
        aligned8_memset(temp_v0, 0U, 0x30);
        func_80800000_badeathmatch(self);
    }
}

void badeathmatch_free(PlayerState* self)
{
    if (self->deathmatch != NULL)
    {
        heap_free(self->deathmatch);
        self->deathmatch = NULL;
        gctransitionDll_startTransitionStyle(camera_getViewport(self), 9);
    }
}

void badeathmatch_update(PlayerState* self)
{
    if ((player_getTransformation(self) != TRANSFORM_11_CLOCKWORK) && (bs_getCurrentState(self) != 0xD7))
    {
        if (self->deathmatch->unk21 == 0)
        {
            if (((!self->deathmatch->unk23) & 1) && (bainput_func_80097D28(self) != 0))
            {
                badeathmatch_selectEggType(self);
            }
        }
        else if ((self->deathmatch->unk22 != 0) && (_batimer_decrement(self, 0xD) != 0))
        {
            badeathmatch_setTimer(self, 0.0f);
        }
    }
}

s32 badeathmatch_getInterruptItem(s32 arg0)
{
    switch (arg0)
    {
    case 0x40:
        return 1;
    case 0x41:
        return 2;
    case 0x42:
        return 3;
    case 0x43:
        return 4;
    case 0x44:
        return 5;
    case 0x45:
        return 6;
    default:
        return 0;
    }
}

s32 ml_clamp_i(s32, s32, s32);

s32 badeathmatch_updateInventory(PlayerState *self, s32 item, s32 amount) {
    typedef struct {
        s16 capacity[8];
        s16 available[8];
    } Inventory;
    s16 capacity;
    s32 total;
    s32 effect;

    capacity = ((Inventory *)self->deathmatch)->capacity[item];
    if (capacity < 0) {
        return 1;
    }
    total = ((Inventory *)self->deathmatch)->available[item] + amount;
    ((Inventory *)self->deathmatch)->available[item] = ml_clamp_i(total, 0, capacity);
    if (amount > 0) {
        effect = self->unk184 + (0, item * 0x10);
        if (((Inventory *)self->deathmatch)->available[self->deathmatch->unk20] == 0) {
            self->deathmatch->unk20 = item;
        }
        event_sendToAllActors(0x72, effect);
    }
    return ((Inventory *)self->deathmatch)->available[item];
}

int badeathmatch_getEggType(PlayerState* self)
{
    return self->deathmatch->unk21 ? 7 : self->deathmatch->unk20;
}

void badeathmatch_setEggType(PlayerState* self, s32 arg1)
{
    self->deathmatch->unk20 = arg1;
}

void badeathmatch_setTimer(PlayerState* self, f32 arg1)
{
    if (arg1 != 0.0f)
    {
        self->deathmatch->unk21 = 1;
    }
    else
    {
        self->deathmatch->unk21 = 0;
    }
    if (arg1 > 0.0f)
    {
        self->deathmatch->unk22 = 1;
    }
    else
    {
        self->deathmatch->unk22 = 0;
    }
    _batimer_set(self, 0xD, arg1);
    if (self->deathmatch->unk21 == 0)
    {
        event_sendToActorsOfType(0x1CD, 0x76, 0);
    }
}

s32 badeathmatch_getCount(PlayerState *self, s32 arg1) {
    s16 *entry;
    s16 value;
    s16 result;

    if (self->deathmatch->unk21 != 0) {
        return (s32)(_batimer_get(self, 0xD) + 0.5f);
    }
    entry = (s16 *)self->deathmatch + arg1;
    value = entry[0];
    result = entry[8];
    return value < 0 ? 1 : result;
}

void badeathmatch_setCapacity(PlayerState* self, s32 arg1, s32 arg2, s32 arg3)
{
    self->deathmatch->unk0[arg1 + 8] = arg2;
    self->deathmatch->unk0[arg1] = arg3;
}

void badeathmatch_entrypoint_11(PlayerState* self, s32 arg1, s32 arg2)
{
    if (arg2 != 0)
    {
        self->deathmatch->unk23 = (self->deathmatch->unk23 | arg1);
        return;
    }
    self->deathmatch->unk23 = (self->deathmatch->unk23 & ~arg1);
}
