#include "ch/mole.h"

extern MoveData D_808001E0_chmole_maya[];

extern ActorData D_80800210_chmole_maya;
extern ActorData D_80800258_chmole_maya;

void chmole_maya_eventHandler(Actor* a0, u32 a1, u32 a2)
{
	_sumole_eventHandler(a0, a1, a2, D_808001E0_chmole_maya);
}

void chmole_maya_init(Actor* a0)
{
	_sumole_init(a0, 0);
	a0->unk74_7 = a0->unk74_7 - 0x32;
	a0->unk54 = a0->unk74_7;
}

void chmole_maya_actor1A7_update(Actor* a0)
{
	_sumole_update(a0, D_808001E0_chmole_maya);
}

ActorData* chmole_maya_actor1A7_getActorData()
{
	return &D_80800210_chmole_maya;
}

void chmole_maya_startDialogue(Actor* actor)
{
    if ((actor_isWithinActiveRegion(actor) != 0) && (activePlayer_canPerformAction(-1, 0) != 0))
    {
        actor->unk7C_14 = 0;
        flag_setValueTrue(FLAG_506_FTT_CS_JAMJARS);
        _subaddiedialog_show(actor->marker, 0xDBFU, 0xCU, actor->position, 0x6FU);
        _capod_entrypoint_13(actor->marker, NULL, 0xBU, 0x20U);
    }
}

void chmole_maya_actor30B_free(s32 arg0) 
{

}

void chmole_maya_removeAfterCutscene(Actor* actor)
{
    if (flag_getValue(FLAG_506_FTT_CS_JAMJARS) != 0)
    {
        actor_mark_delete(actor);
    }
}

s32 chmole_maya_updateEvent(Actor* actor, s32 eventId, s32 arg2)
{
    switch (eventId)
    {
        case EVENT_2E_ACTOR_DIALOG_ENDED:
        {
            _capod_entrypoint_14();
            actor_mark_delete(actor);
            break;
        }
        default:
            return 0;
    }
    return 1;
}

ActorData* chmole_maya_actor30B_getActorData()
{
    return &D_80800258_chmole_maya;
}
