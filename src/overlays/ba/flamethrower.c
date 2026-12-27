#include "ba/flamethrower.h"

void baflamethrower_update(PlayerState*);
void baflamethrower_setMode(PlayerState*, s32);

s32 baflamethrower_getStructSize(void) 
{
    return sizeof(BaFlameThrower);
}

void baflamethrower_update(PlayerState* self) {
    f32 sp2C[3];
    f32 sp20[3];

    self->flameThrower->unk0(self, sp2C, sp20);
    _baflameline_setOrigin(self, sp2C);
    _baflameline_setDirection(self, sp20);
    _baflameline_setLength(self, self->flameThrower->unk4);
    self->flameThrower->unk4 = ml_moveTowards_f(self->flameThrower->unk4, self->flameThrower->unk8, 20.0f);
}

void baflamethrower_setMode(PlayerState* self, s32 arg1)
{
    s32 temp_v1;

    temp_v1 = self->flameThrower->unkC;
    if ((((temp_v1 != 1) && (temp_v1 != 3)) || (arg1 != 3)) && (self->flameThrower->unkC = (u8)arg1, (arg1 != 0)))
    {
        switch (arg1)
        {
            case 1:
                self->flameThrower->unk8 = 0.0f;
                self->flameThrower->unk4 = self->flameThrower->unk8;
                baflamethrower_update(self);
                return;
            case 2:
                self->flameThrower->unk4 = 150.0f;
                self->flameThrower->unk8 = 300.0f;
                baflamethrower_update(self);
                return;
            case 3:
                self->flameThrower->unk8 = 150.0f;
                _baflameline_spawnParticles(self);
                break;
        }
    }
}
void baflamethrower_stop(PlayerState* self)
{
    baflamethrower_setMode(self, 0);
    _baflameline_free(self);
}

void baflamethrower_start(PlayerState* self, s32 arg1)
{
    _baflameline_init(self);
    self->flameThrower->unk0 = arg1;
    self->flameThrower->unkC = 0;
    baflamethrower_setMode(self, 1);
}

void baflamethrower_increase(PlayerState* self)
{
    baflamethrower_setMode(self, 0x2);
}

void baflamethrower_decrease(PlayerState* self)
{
    baflamethrower_setMode(self, 0x3);
}

void baflamethrower_updateState(PlayerState* self)
{

    switch (self->flameThrower->unkC)
    {
        case 1:
            break;
        case 2:
            baflamethrower_update(self);
            break;
        case 3:
            baflamethrower_update(self);
            if (self->flameThrower->unk4 == self->flameThrower->unk8)
            {
                baflamethrower_setMode(self, 1);
            }
            break;
    }
    _baflameline_update(self);
}