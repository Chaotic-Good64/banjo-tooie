#include "common.h"


void chfoodwarn_setPosition(s32 arg0, s32 arg1, s32 arg2) {
    _nodeprop_getPosition(_nodeprop_findByActorIdAndPosition_f32(arg1 + 0x521, arg0 + 4), arg2);
}

void chfoodwarn_init(s32 arg0) {
    chfoodwarn_setPosition(arg0, 0, arg0 + 0x28);
    chfoodwarn_setPosition(arg0, 1, arg0 + 0x18);
}

f32 ml_get_dist_sq_horiz_vec3f(s32, s32);

s32 chfoodwarn_isNearTarget(s32 arg0, s32 arg1) {
    if (ml_get_dist_sq_horiz_vec3f(arg1, arg0 + 0x28) < ml_get_dist_sq_horiz_vec3f(arg1, arg0 + 0x18)) {
        return 1;
    }
    return 0;
}

void player_getCachedCoords(f32 *);
void _subaddiedialog_tryStartConfiguredDialog(Actor *, f32 *, void *);

typedef struct {
    s16 unk0;
} Struct_chfoodwarn_dialog;

extern Struct_chfoodwarn_dialog D_80800270_chfoodwarn;
extern Struct_chfoodwarn_dialog D_8080028C_chfoodwarn;

void chfoodwarn_update(Actor *this) {
    f32 playerPos[3];
    s32 near;
    s32 hasFood;

    hasFood = inventory_getValue(0x4B) || inventory_getValue(0x4C);
    player_getCachedCoords(playerPos);
    near = actor_isWithinActiveRegion(this);
    if (near && this->unk6C_0 == 0) {
        this->unk64_20 = chfoodwarn_isNearTarget((s32)this, (s32)playerPos);
    }
    if (near) {
        if (this->unk64_20 && this->unk6C_0 == 0 && hasFood) {
            D_80800270_chfoodwarn.unk0 = this->unk74_7 + 0x541;
            _subaddiedialog_tryStartConfiguredDialog(this, this->position, &D_80800270_chfoodwarn);
        } else {
            _subaddiedialog_tryStartConfiguredDialog(this, this->position, &D_8080028C_chfoodwarn);
        }
    }
    this->unk6C_0 = near;
}

s32 chfoodwarn_eventHandler(u8 *arg0, s32 arg1, s32 arg2)
{
  if (arg1 != 0x2E)
  {
    if (arg1 == 0x95)
    {
      actor_updateShadowFromFloor();
      *((u16 *) (((s8 *) arg0) + 0x6E)) = (u16) (((*((u16 *) (((s8 *) arg0) + 0x6E))) & 0xFE00) | (((unsigned short) actor_isWithinActiveRegion(arg0)) & 0x1FF));
      goto block_4;
    }
    return 0;
  }
  block_4:
  return 1;

}

extern ActorData D_808002A8_chfoodwarn;
ActorData* chfoodwarn_getActorData()
{
    return &D_808002A8_chfoodwarn;
}
