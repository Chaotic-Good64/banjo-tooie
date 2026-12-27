#include "ch/crackarchwall.h"

extern s32 D_808000F0_chcrackarchwall;
extern s32 D_80800130_chcrackarchwall;

s32 chcrackarchwall_updateEvent(Actor* arg0, s32 eventType, s32 arg2)
{
	switch (eventType)
	{
		case EVENT_95_ACTOR_SPAWNED:
			if (flag_getValue(arg0->unk74_7))
			{
				actor_mark_delete(arg0);
			}
			break;
		case 0x40:
			flag_setValueTrue(arg0->unk74_7);
			_chexploder_queueAtPosition(arg0, arg0->position, 0xCU);
			break;
		case 0x90:
			func_800BABB8(0, arg0->position, arg0->position, arg0->scale, &D_808000F0_chcrackarchwall);
			func_800C4AF0(arg0->position, &D_80800130_chcrackarchwall);
			break;

		default:
			return 0;
	}
	return 1;
}

extern ActorData D_80800144_chcrackarchwall;
ActorData* chcrackarchwall_getActorData()
{
    return &D_80800144_chcrackarchwall;
}
