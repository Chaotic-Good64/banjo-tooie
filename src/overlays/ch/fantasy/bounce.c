#include "common.h"


void chfantasybounce_actor4C6_init(s32 arg0) {
    ml_vec3f_assign_value(arg0 + 4, 0xC62C8A36, 0x4604CA00, 0xC6149236);
}

extern ActorData D_80800060_chfantasybounce;
ActorData* chfantasybounce_actor4C6_getActorData()
{
    return &D_80800060_chfantasybounce;
}
extern ActorData D_808000A8_chfantasybounce;
ActorData* chfantasybounce_actor4C7_getActorData()
{
    return &D_808000A8_chfantasybounce;
}
