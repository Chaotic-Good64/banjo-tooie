#include "ch/mole.h"

extern MoveData D_80800190_chmole_overworld;
extern s32 D_808001E0_chmole_overworld[];

s32 chmole_overworld_eventHandler(Actor* arg0, s32 eventId, s32 arg2)
{
    switch (eventId)
    {
        case 0x2F:
            {
                if (((s16*)&arg2)[1] == 3)
                {
                    inventory_addValue(D_808001E0_chmole_overworld[(s32)arg0->unk54], inventory_getCapacity(D_808001E0_chmole_overworld[(s32)arg0->unk54]) - inventory_getValue(D_808001E0_chmole_overworld[(s32)arg0->unk54]));
                    break;
                }
                _sumole_eventHandler(arg0, eventId, (s32)arg2, &D_80800190_chmole_overworld);
                return;
            }
        default:
            _sumole_eventHandler(arg0, eventId, (s32)arg2, &D_80800190_chmole_overworld);
            return;
    }
    return 1;
}

void chmole_overworld_init(Actor* arg0) 
{
    _sumole_init(arg0, 0);
    arg0->unk74_7 = arg0->unk74_7 - 0x32;
    arg0->unk54 = arg0->unk74_7;
}

void chmole_overworld_update(Actor* arg0) {
    _sumole_update(arg0, &D_80800190_chmole_overworld);
}

extern ActorData D_808001F0_chmole_overworld;
ActorData* chmole_overworld_getActorData()
{
    return &D_808001F0_chmole_overworld;
}
