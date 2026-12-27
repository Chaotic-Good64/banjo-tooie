#include "common.h"
#include "ch/exploder.h"

void ml_vec3f_copy(f32 *, f32 *);
void ml_translateAngleDist(f32 *, f32, f32);
void _chtntdetonator_linkOrDelete(Actor *, s32);
void chtntminecelldoor_break(s32);
#include "gameflags.h"

void func_80102EC0(Actor *);
void func_80105834(Actor *);
void func_80101870(Actor *, GraphicsBuffers *);
void chtntminecelldoor_init(s32 arg0);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chtntminecelldoor_eventHandler(Actor *, ActorEventId, s32);

ActorData D_80800140_chtntminecelldoor = {
    /*0x0*/ 0xAC,
    /*0x2*/ 0x14B,
    /*0x4*/ 0x6AB,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ func_80102EC0,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chtntminecelldoor_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8008,
    /*0x3E*/ 0x2C02,
    /*0x40*/ chtntminecelldoor_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 D_80800188_chtntminecelldoor[17] = {
    0x0310001D, 0x09DD002B, 0x08000A00, 0x00220200, 0x02800600, 0x08000015, 0x00000026, 0x00190000,
    0x0007002D, 0x00320050, 0x0020DEA7, 0x71C0000A, 0xFFCE0019, 0xFFCE0032, 0x00280032, 0x031A0000,
    0x00000000,
};

ActorData* chtntminecelldoor_getActorData()
{
    return &D_80800140_chtntminecelldoor;
}
void chtntminecelldoor_init(s32 arg0)
{
    _subaddiefade_setColorFromIndex();
    actor_enableMarkerCollision(arg0);
}
s32 chtntminecelldoor_eventHandler(Actor *actor, ActorEventId event, s32 arg2) {
    f32 position[3];

    switch (event) {
        case 5:
            ml_vec3f_copy(position, actor->position);
            ml_translateAngleDist(position, actor->rotation[1], 100.0f);
            position[1] += 25.0f;
            _chexploder_queueAtPosition(actor, position, 0x28);
            break;
        case 0x90:
            chtntminecelldoor_break((s32)actor);
            break;
        case 0x95:
            _chtntdetonator_linkOrDelete(actor, 0x85);
            break;
        default:
            return 0;
    }
    return 1;
}

void chtntminecelldoor_break(s32 arg0) {
    s32 sp1C;
    s32 temp_v0;

    temp_v0 = actorList_getFromMarker(event_getPointerArg());
    sp1C = temp_v0;
    _chexploder_setImpactSoundPreset(temp_v0, 1);
    _chexploder_setScaledCollisionRadius(sp1C, 0x3C);
    flag_setValueTrue(FLAG_085_UNK);
}
