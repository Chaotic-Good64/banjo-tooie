#include "ch/factory/entrydoors.h"
#include "gameflags.h"

void _chdoormake_openAlongYaw(Actor *, f32, u32, s32);
void _chdoormake_setMotionSpeed(Actor *, f32);
void _chdoormake_setPreset(Actor *, u32);

void chfactoryentrydoors_open(Actor *this) {
    s32 pad;
    s32 flag;

    if (_sujiggy_isWorldDoorAvailable(5)) {
        flag_setValueTrue(FLAG_397_PROGRESS_OPENED_WORLD_GI);
    }
    if (cheat_isActive(0xB) && !_glcutDll_isCutsceneActive(0x7F)) {
        flag = -1;
        func_80101FDC(this, 4);
    } else {
        flag = 0x397;
    }
    _chdoormake_openAlongYaw(this, (this->unk74_7 == 0x33) ? -75.0f : 75.0f, 0, flag);
    _chdoormake_setPreset(this, 1);
    _chdoormake_setMotionSpeed(this, 0.0f);
}

typedef struct {
    u8 pad0[0x76];
    u16 unk76_7 : 9;
    u16 unk76_0 : 7;
} Struct_chfactoryentrydoors;

void chfactoryentrydoors_updateEvent(Actor *this, s32 arg1, s32 arg2) {
    s32 text;

    if (arg1 == 0x95) {
        text = (((Struct_chfactoryentrydoors *)this)->unk76_7 == 0x33) ? 0x971 : 0x972;
        func_80103140(this, (u16)text, *(u16 *)((u8 *)this->marker + 0x16));
    }
    _chdoor_eventHandler(this, arg1, arg2);
}

extern ActorData D_808002B0_chfactoryentrydoors;
ActorData* chfactoryentrydoors_actor48B_getActorData()
{
    return &D_808002B0_chfactoryentrydoors;
}

void chfactoryentrydoors_init(s32 arg0) {
    if (((flag_getValue(FLAG_397_PROGRESS_OPENED_WORLD_GI) != 0) || (cheat_isActive(0xB) != 0)) && (_glcutDll_isCutsceneActive(0x7F) == 0)) {
        actor_mark_delete(arg0);
    }
}

void chfactoryentrydoors_update(u8 *arg0)
{
  if (timer_reachedZero_dupe(arg0 + 0x58) != 0)
  {
    event_sendToActorsOfType(0x48B, 7, (s32) (*((f32 *) (((s8 *) arg0) + 0x34))));
    actor_mark_delete(arg0);
  }
}

s32 func_800BABB8(s32, s32, s32, s32, s32 *);
s32 func_800C4AF0(s32, s32 *);
s32 func_80103110(void *, s32);
extern s32 D_808002F8_chfactoryentrydoors;
extern s32 D_80800390_chfactoryentrydoors;

s32 chfactoryentrydoors_eventHandler(u8 *arg0, s32 arg1, s32 arg2)
{
  if (arg1 == 7)
  {
    arg1 = arg0 + 4;
    arg1 = arg1;
    func_800BABB8(0, arg1, arg1, *((s32 *) (((s8 *) arg0) + 0x38)), &D_808002F8_chfactoryentrydoors);
    func_800C4AF0(arg1, &D_80800390_chfactoryentrydoors);
    *((u8 *) (((s8 *) arg0) + 0x65)) = (u8) ((*((u8 *) (((s8 *) arg0) + 0x65))) & 0xFFFE);
    *((f32 *) (((s8 *) arg0) + 0x58)) = 2.0f;
    func_80103110(arg0, 1);
    *((f32 *) (((s8 *) arg0) + 0x34)) = (f32) arg2;
    return 1;
  }
  return 0;
}

extern ActorData D_808003A0_chfactoryentrydoors;
ActorData* chfactoryentrydoors_actor4DB_getActorData()
{
    return &D_808003A0_chfactoryentrydoors;
}
