#include "ba/packctrl.h"

s32 bapackctrl_getMode(PlayerState*);
void bapackctrl_setMode(PlayerState*, s32);


                                 /* extern */


s32 bapackctrl_getStructSize() 
{
    return sizeof(BaPackCtrl);
}

void bapackctrl_updateModelPose(PlayerState* self)
{
    f32 sp1C[3];

    if (bapackctrl_getMode(self) != 0)
    {
        ml_vec3f_assign_value(sp1C, 1.7f, 1.7f, 2.6f);
    }
    else 
    {
        ml_vec3f_assign_value(sp1C, 1.0f, 1.0f, 1.0f);
    }
    player_setModelPoseColor(self, sp1C);
}

s32 bapackctrl_getMode(PlayerState* self)
{
    return bs_getPackMode();
}

void bapackctrl_reset(PlayerState* self)
{
    bapackctrl_setMode(self,0);
}

void bapackctrl_init(PlayerState* self)
{
    f32 temp_f0;

    temp_f0 = self->packctrl->unkC;
    self->packctrl->unk8 = temp_f0;
    self->packctrl->unk4 = temp_f0;
    self->packctrl->unk0 = temp_f0;
    ml_vec3f_clear(self->packctrl->unk10);
    bapackctrl_updateModelPose(self);
    self->packctrl->unk1C = 0.0f;
    bapackctrl_setMode(self, 1U);
}

void bapackctrl_setModeAndUpdatePose(PlayerState* self, s32 arg1)
{
    bs_setPackMode(arg1);
    bapackctrl_updateModelPose(self);
}

void bapackctrl_setMode(PlayerState* self, s32 arg1)
{
    f32 temp_f0;

    self->packctrl->unk1C = arg1;
    switch (arg1)
    {
    case 0:
        player_setModelPoseFlags(self, 0, 0);
        break;
    case 1:
        player_setModelPoseFlags(self, 0, 0);
        break;
    case 2:
        player_setModelPoseFlags(self, 1, 0);
        self->packctrl->unk0 = 80.0f;
        self->packctrl->unk4 = 13.0f;
        self->packctrl->unk8 = 50.0f;
        self->packctrl->unkC = 40.0f;
        break;
    case 3:
        player_setModelPoseFlags(self, 1, 1);
        self->packctrl->unk0 = 80.0f;
        self->packctrl->unk4 = 13.0f;
        self->packctrl->unk8 = 50.0f;
        self->packctrl->unkC = 40.0f;
        ml_vec3f_assign_value(self->packctrl->unk10, 0.0f, -0.2f, -0.4f);
        break;
    case 4:
        player_setModelPoseFlags(self, 1, 1);
        self->packctrl->unk0 = 50.0f;
        self->packctrl->unk4 = 13.0f;
        self->packctrl->unk8 = 50.0f;
        self->packctrl->unkC = 40.0f;
        ml_vec3f_assign_value(self->packctrl->unk10, 0.0f, -0.2f, -0.4f);
        break;
    case 5:
        player_setModelPoseFlags(self, 1, 1);
        self->packctrl->unkC = 0;
        temp_f0 = self->packctrl->unkC;
        self->packctrl->unk8 = temp_f0;
        self->packctrl->unk4 = temp_f0;
        self->packctrl->unk0 = temp_f0;
        ml_vec3f_clear(self->packctrl->unk10);
        break;
    }
    player_setModelPoseValues(self, self->packctrl->unk0, self->packctrl->unk4, self->packctrl->unk8, self->packctrl->unkC);
    player_setModelPoseOffset(self, self->packctrl->unk10);
}