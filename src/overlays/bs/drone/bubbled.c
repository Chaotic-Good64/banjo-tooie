#include "bs/drone/bubbled.h"

void bsdronebubbled_notifyActor(PlayerState* self) {
	event_sendToActorByMarker(self->unk54->unk48, 0x2C, self->unk184);
	self->unk54->unk48 = 0;
}

void bsdronebubbled_updateActor(PlayerState* self) {
	if (self->unk54->unk48 != 0) {
		bsdronebubbled_notifyActor(self);
	}
}

void bsdronebubbled_enter(PlayerState* self) {
	f32 sp2C;
	enum asset_e sp28;

	_badata_getDroneBubbleAnim(self, &sp28, &sp2C);
	baanim_playForDuration_loopSmooth(self, sp28, sp2C);
	self->unk54->unk44 = sp2C;
	self->unk54->unk40 = 0;
	player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_7_FREEZE);
	basfx_playStateSoundSequence(self);
}

void bsdronebubbled_handleInterrupt(PlayerState* self) {

	switch (bs_getInterruptType(self))
	{
	case 0x21:
		bainterrupt_applyDefaultReaction(self);
		return;
	case 0x6F:
		bs_setInterruptResponse(self, 1);
		return;
	case 0x70:
		bs_setState(self, _badata_entrypoint_34(self));
		return;
	case 0x7B:
		self->unk54->unk40 = ml_min_f(1.0f, self->unk54->unk40 + 0.2f);
		return;
	default:
		bainterrupt_applyDefaultReaction(self);
		return;
	}
}

void bsdronebubbled_update(PlayerState* self) {
	f32 sp24;

	sp24 = self->unk54->unk44;
	ml_timer_update(&self->unk54->unk40, time_getDelta() * 0.8333333f);
	anctrl_setDuration(baanim_getAnimCtrlPtr(self), ml_mapNormal_f(self->unk54->unk40, sp24, sp24 * 0.33333334f));
}

void bsdronebubbled_entrypoint_4(PlayerState* self) {}

void bsdronebubbled_entrypoint_5(PlayerState* self) {
	f32 sp24;
	enum asset_e sp20;

	_badata_getDroneBubbleAnim(self, &sp20, &sp24);
	sp24 = 2.0f * sp24;
	baanim_playForDuration_loopSmooth(self, sp20, sp24);
	player_setUpdateTypes(self, BAANIM_UPDATE_1_NORMAL, YAW_TYPE_1_DEFAULT, 3, BA_PHYSICS_7_FREEZE);
}

void bsdronebubbled_applyDefaultInterrupt(PlayerState* self)
{
    bainterrupt_applyDefaultReaction(self);
}

void bsdronebubbled_entrypoint_7(PlayerState* self) {

}