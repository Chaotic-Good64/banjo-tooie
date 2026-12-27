#include "ch/witchy/tents.h"

void chwitchytents_init(Actor* arg0) 
{
	if (map_getCurrent() == MAP_124_WW_SAUCER_OF_PERIL) 
	{
		actor_disableMarkerCollision(arg0);
	}
}
extern ActorData D_80800050_chwitchytents;
ActorData* chwitchytents_actor4C4_getActorData()
{
    return &D_80800050_chwitchytents;
}
extern ActorData D_80800098_chwitchytents;
ActorData* chwitchytents_actor4C5_getActorData()
{
    return &D_80800098_chwitchytents;
}
