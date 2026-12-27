#include "ba/egg/cursor.h"

typedef struct {
	f32 unk0;
	f32 unk4;
} Unk80800690;

void baeggcursor_setPosition(PlayerState*, f32, f32);
void baeggcursor_setState(PlayerState*, s32);
extern Unk80800690* D_80800690_baeggcursor[];

Unk80800690* baeggcursor_getScaleKeyframes(s32 arg0)
{
	return D_80800690_baeggcursor[arg0];
}

s32 baeggcursor_getStructSize() 
{
    return sizeof(BaCursor);
}

void baeggcursor_draw(PlayerState* self)
{
    s32 sp30[2];
    s32 sp2C;

    sp2C = map_getActiveViewport();
    if (camera_getViewport(self) == sp2C)
    {
        if ((self->cursor->unk8 != 0) && (self->cursor->unkA != 0) && (game_isDemoActive() == 0))
        {
            draw_setScale(self->cursor->unk18);
            draw_setAlpha(self->cursor->unk14);
            draw_setAlphaCompare(1);
            draw_setAspectCorrectionEnabled(1);
            sp30[0] = (self->cursor->unk0 * 4.0f);
            sp30[1] = (self->cursor->unk4 * 4.0f);
            draw_2D_Image(graphics_getGraphicsBuffer(), asset_load(ASSET_64E_SPRITE_AIM_CURSOR), 0, sp30);
        }
    }
}

u8 baeggcursor_getState(PlayerState* self) {
    return self->cursor->unk9;
}

void baeggcursor_getPosition(PlayerState* self, f32* arg1, f32* arg2) {
    *arg1 = self->cursor->unk0;
    *arg2 = self->cursor->unk4;
}

void baeggcursor_reset(PlayerState* self)
{
    baeggcursor_setState(self,0);
}

void baeggcursor_init(PlayerState* self)
{
    self->cursor->unk9 = 0;
    baeggcursor_setState(self, 1);
}

void baeggcursor_setDrawAllowed(PlayerState* self, s32 arg1) {
    self->cursor->unkA = arg1;
}

void baeggcursor_setState(PlayerState* self, s32 arg1)
{
    switch (self->cursor->unk9)
    {
    case 0:
        self->cursor->unk8 = 0;
        self->cursor->unkA = 1;
        break;
    case 1:
        self->cursor->unk8 = 1;
        self->cursor->unk14 = 0x78;
        break;
    case 3:
        self->cursor->unk14 = 0x78;
        break;
    }
    self->cursor->unk9 = arg1;
    switch (arg1)
    {
    case 0:
    case 1:
        func_8009ADF0(self, 8, 0);
        if (self->cursor->unk8 != 0)
        {
            self->cursor->unk8 = 0U;
            return;
        }
    default:
        return;
    case 2:
        func_8009ADF0(self, 8, 1);
        self->cursor->unk18 = 1.0f;
        self->cursor->unk14 = 0x78;
        return;
    case 3:
        func_8009ADF0(self, 8, 1);
        self->cursor->unkC = 0.3f;
        baeggcursor_setPosition(self, 152.0f, 114.0f);
        self->cursor->unk18 = 16.0f;
        self->cursor->unk14 = 0;
        return;
    case 4:
        func_8009ADF0(self, 8, 1);
        self->cursor->unkC = 0.2f;
        return;
    case 5:
        func_8009ADF0(self, 8, 1);
        self->cursor->unkC = 0.0f;
        self->cursor->unk10 = 0;
        break;
    }
}

void baeggcursor_ensureValidState(PlayerState* self)
{
    switch (self->cursor->unk9)
    {
    default:
        baeggcursor_setState(self, 5);
    case 0:
    case 1:
    case 4:
        break;
    }
}

s32 baeggcursor_isReadyToFire(PlayerState* self) {
    switch (self->cursor->unk9)
    {
    default:
        return 1;
    case 0:
    case 1:
    case 4:
        return 0;
    }
}

void baeggcursor_setPosition(PlayerState* self, f32 arg1, f32 arg2) {
    self->cursor->unk0 = arg1;
    self->cursor->unk4 = arg2;
}

void baeggcursor_update(PlayerState* self)
{
	f32 var_f0;
	f32 sp30;
	s32 index;
	Unk80800690* temp_v0_2;

	switch (self->cursor->unk9)
	{
	case 3:
		if (self->cursor->unkC < 0.1f)
		{
			var_f0 = ml_map_f(self->cursor->unkC, 0.0f, 0.1f, 1.0f, 0.8f);
		}
		else
		{
			var_f0 = ml_map_f(self->cursor->unkC, 0.1f, 0.3f, 0.8f, 16.0f);
		}
		self->cursor->unk18 = var_f0;
		self->cursor->unk14 = ml_map_f(self->cursor->unkC, 0.00f, 0.3f, 120.0f, 0.0f);
		if (timer_reachedZero(&self->cursor->unkC) != 0) {
			baeggcursor_setState(self, 2U);
			return;
		}
		return;
	case 4:
		self->cursor->unk18 = ml_map_f(self->cursor->unkC, 0.00f, 0.2f, 16.0f, 1.0f);
		self->cursor->unk14 = ml_map_f(self->cursor->unkC, 0.0f, 0.2f, 0/*.0f*/, 120.0f);
		if (timer_reachedZero(&self->cursor->unkC) != 0) {
			baeggcursor_setState(self, 1U);
			return;
		}
		break;
	case 5:
		sp30 = self->cursor->unkC;
		temp_v0_2 = baeggcursor_getScaleKeyframes((u8)self->cursor->unk10);
		index = 0;
		while (temp_v0_2[index].unk0 <= sp30) {
			if (temp_v0_2[index].unk4 == 0/*.0f*/)
			{
				baeggcursor_setState(self, 2);
				break;
			}
			index++;
		}
		self->cursor->unk18 = ml_map_f(sp30, temp_v0_2[index - 1].unk0, temp_v0_2[index].unk0, temp_v0_2[index - 1].unk4, temp_v0_2[index].unk4);
		timer_countUp(&self->cursor->unkC);
		break;
	}
}