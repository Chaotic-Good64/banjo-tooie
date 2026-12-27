#include "ch/mole.h"

extern MoveData D_808000C0_chmole_factory[];
extern ActorData D_808000F0_chmole_factory;

void chmole_factory_eventHandler(Actor* a0, u32 a1, u32 a2)
{
	_sumole_eventHandler(a0, a1, a2, D_808000C0_chmole_factory);
}

void chmole_factory_init(Actor* a0)
{
	_sumole_init(a0, 0);
	a0->unk74_7 = a0->unk74_7 - 0x32;
	a0->unk54 = a0->unk74_7;
}

void chmole_factory_update(Actor* a0)
{
	_sumole_update(a0, D_808000C0_chmole_factory);
}

ActorData* chmole_factory_getActorData()
{
	return &D_808000F0_chmole_factory;
}

