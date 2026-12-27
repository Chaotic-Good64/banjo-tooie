#include "ch/bonfirecavern.h"

void chbonfirecavern_update(Actor* arg0);
void _chfirefx_draw(Actor *, GraphicsBuffers *);
void chbonfirecavern_init(Actor* arg0);
s32 chbonfirecavern_eventHandler(Actor *this, s32 arg1, s32 arg2);

ActorData D_80800200_chbonfirecavern = {
    /*0x0*/ 0x311,
    /*0x2*/ 0x3A9,
    /*0x4*/ 0x6FB,
    /*0x6*/ 2,
    /*0x8*/ NULL,
    /*0xC*/ chbonfirecavern_update,
    /*0x10*/ func_80105834,
    /*0x14*/ _chfirefx_draw,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x400,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chbonfirecavern_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x4400,
    /*0x40*/ chbonfirecavern_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 D_80800248_chbonfirecavern[22] = {
    0x1010001D, 0x09DD0016, 0x0200002C, 0x000000FA, 0x00000000, 0x015E0000, 0x001B0064, 0x0096000B,
    0x0000012C, 0x0032FFF6, 0x0020C0C0, 0xC0C00022, 0x02000299, 0x01330166, 0x00150019, 0x0099002A,
    0x000C0019, 0x00CC0100, 0x0027FF9C, 0xFF9C0064, 0x00640028, 0x01CC0000,
};

s32 D_808002A0_chbonfirecavern[7] = { 0x001304DC, 0x000D00B3, 0x00CC0015, 0x00000080, 0x00660001, 0x03200FA0, 0x00000000 };

ActorData* chbonfirecavern_getActorData()
{
    return &D_80800200_chbonfirecavern;
}

void chbonfirecavern_init(Actor* arg0)
{
	_chfirefx_initFlameData(arg0, arg0->scale, arg0->unk74_7, 0x1E, 5);
	_chfirefx_setDistances(arg0, 0x1F4, 0xFA0);
	actor_setScale(arg0, 1.0f);
}

s32 chbonfirecavern_eventHandler(Actor *this, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 0x40: {
            ActorMarker *marker = *(ActorMarker **)&arg2;

            if (marker->unk18_16) {
                event_sendToActorByMarker(marker, 0x92, 0);
            }
            func_80101FDC(this, 2);
            break;
        }
        case 0x3F: {
            ActorMarker *marker = *(ActorMarker **)&arg2;

            if (marker->unk18_16) {
                event_sendToActorByMarker(marker, 0x92, 0);
            }
            if (this->unk70_10 == 2) {
                _subaddieaudioquick_playSound(this, this->position, D_808002A0_chbonfirecavern);
                func_800BABB8(0, this->position, NULL, 1.0f, D_80800248_chbonfirecavern);
            }
            func_80101FDC(this, 1);
            actor_disableCollision(this);
            this->actorDataf[3] = 6.0f;
            break;
        }
        default:
            return _chfirefx_actor3AC_eventHandler(this, arg1, arg2);
    }
    return 1;
}

void chbonfirecavern_update(Actor* arg0)
{
	s32 sp24;

	sp24 = timer_reachedZero(&arg0->actorDataf[3]);
	_chfirefx_updateFlameSpread(arg0);
	if ((sp24 != 0) && ((arg0->unk70_10) == 1))
	{
		func_80101FDC(arg0, 2U);
		actor_enableCollision(arg0);
	}
}
