#include "common.h"
#include "gameflags.h"

void _gcfrontend_markEntryComplete(s32);

typedef struct {
    u8 pad0[0x48];
    f32 yaw;
    u8 pad4C[0x26];
    u16 unk72_10 : 6;
    u16 unk72_0 : 10;
    u8 pad74[2];
    u16 unk76_7 : 9;
    u16 pad76_0 : 7;
} Struct_chstadiumdoors_init;

void chstadiumdoors_init(Actor *this) {
    switch (((Struct_chstadiumdoors_init *)this)->unk76_7) {
        case 0x33:
            if (flag_getValue(FLAG_576_UNK)) {
                ((Struct_chstadiumdoors_init *)this)->unk72_10 = 3;
                ((Struct_chstadiumdoors_init *)this)->yaw = -85.0f;
                _gcfrontend_markEntryComplete(0x60);
            }
            break;
        case 0x34:
            if (flag_getValue(FLAG_05E_UNK)) {
                ((Struct_chstadiumdoors_init *)this)->unk72_10 = 3;
                ((Struct_chstadiumdoors_init *)this)->yaw = -85.0f;
                _gcfrontend_markEntryComplete(0x61);
            }
            break;
        case 0x35:
            if (flag_getValue(FLAG_05F_UNK)) {
                ((Struct_chstadiumdoors_init *)this)->unk72_10 = 3;
                ((Struct_chstadiumdoors_init *)this)->yaw = -85.0f;
                _gcfrontend_markEntryComplete(0x62);
            }
            break;
    }
}

void _subaddieaudioloop_update(Actor *, f32 *, s32, s32 *);
void sfxsource_playPackedAtPosition(s32, f32 *, s32);
void actor_turnToIdealYaw(Actor *, f32);
s32 actor_isNearIdealYaw(Actor *, f32);
extern s32 D_80800270_chstadiumdoors;

void chstadiumdoors_update(Actor *actor) {
    switch (actor->unk70_10) {
        case 1:
            switch (((Struct_chstadiumdoors_init *)actor)->unk76_7) {
                case 0x33:
                    if (flag_getValue(FLAG_576_UNK)) {
                        actor->unk70_10 = 2;
                        actor->unk54 = -85.0f;
                    }
                    break;
                case 0x34:
                    if (flag_getValue(FLAG_05E_UNK)) {
                        actor->unk70_10 = 2;
                        actor->unk54 = -85.0f;
                    }
                    break;
                case 0x35:
                    if (flag_getValue(FLAG_05F_UNK)) {
                        actor->unk70_10 = 2;
                        actor->unk54 = -85.0f;
                    }
                    break;
            }
            break;
        case 2:
            _subaddieaudioloop_update(actor, actor->position, 1, &D_80800270_chstadiumdoors);
            if (!actor_isNearIdealYaw(actor, 1.0f)) {
                actor_turnToIdealYaw(actor, 1.0f);
            } else {
                sfxsource_playPackedAtPosition(0x665194CC, actor->position, 0x138809C4);
                actor->unk70_10 = 3;
            }
            break;
    }
}

extern ActorData D_80800280_chstadiumdoors;
ActorData* chstadiumdoors_getActorData()
{
    return &D_80800280_chstadiumdoors;
}
