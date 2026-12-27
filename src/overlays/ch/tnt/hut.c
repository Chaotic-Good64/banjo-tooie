#include "common.h"
#include "gameflags.h"

void chtnthut_update(Actor *actor);
void func_80105834(Actor *);
void func_80101870(Actor *, GraphicsBuffers *);
void chtnthut_init(s32 arg0);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chtnthut_eventHandler(Actor *arg0, ActorEventId arg1, s32 arg2);

ActorData D_80800220_chtnthut = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x14A,
    /*0x4*/ 0x6A8,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chtnthut_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0xBB8,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x800,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chtnthut_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2C02,
    /*0x40*/ chtnthut_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 D_80800268_chtnthut[28] = {
    0x0410001D, 0x09DD002B, 0x08000A00, 0x00220200, 0x02800600, 0x08000015, 0x00000026, 0x00190000,
    0x0007002C, 0xFFEC0014, 0xFFEC0014, 0x00280014, 0x0020DEA7, 0x71C0000A, 0xFF060032, 0xFF0600FA,
    0x00C800FA, 0x041A0F10, 0x001D06A3, 0x0014002D, 0x01F402EE, 0x002200B3, 0x00CC0066, 0x0099001E,
    0x00500050, 0x000D0064, 0x0005FEA7, 0x0F1A0000,
};

s32 D_808002D8_chtnthut[6] = { 0x002A002B, 0x002C002D, 0x002E002F, 0x00300031, 0x00320033, 0x0034FFFF };

ActorData* chtnthut_getActorData()
{
    return &D_80800220_chtnthut;
}
void chtnthut_init(s32 arg0) 
{
}
void actor_mark_delete(Actor*);
void sfxsource_playAtPosition(s32, f32, s32, f32*, f32, f32);
f32 time_getDelta(void);

void chtnthut_update(Actor *actor) {
    if (actor->unk70_10 == 2) {
        actor->unk58 += time_getDelta();
        if (actor->unk58 > 0.5f) {
            sfxsource_playAtPosition(0x43F, 0.9f, 0x6D60, actor->position, 1250.0f, 2500.0f);
            actor_mark_delete(actor);
        }
    }
}

void ml_vec3f_copy(f32 *, f32 *);
void ml_translateAngleDist(f32 *, s32, f32);
s32 _chexploder_queueAtPosition(Actor *, f32 *, s32);
void chtnthut_break(u8 *);
void _chtntdetonator_linkOrDelete(Actor *, s32);

s32 chtnthut_eventHandler(Actor *arg0, ActorEventId arg1, s32 arg2) {
    f32 position[3];

    switch (arg1) {
        case 5:
            ml_vec3f_copy(position, arg0->position);
            ml_translateAngleDist(position, *(s32 *)&arg0->rotation[1], -100.0f);
            position[1] += 75.0f;
            _chexploder_queueAtPosition(arg0, position, 0);
            break;
        case 0x90:
            chtnthut_break((u8 *)arg0);
            break;
        case 0x95:
            _chtntdetonator_linkOrDelete(arg0, 0x84);
            break;
        default:
            return 0;
    }
    return 1;
}

s32 _chexploder_setActivePieces(s32, s32 *);
s32 _chexploder_setScaledCollisionRadius(s32, s32);
s32 _chexploder_setImpactSoundPreset(s32, s32);
s32 actorList_getFromMarker(s32);
s32 flag_setValueTrue(s32);
s32 func_800BABB8(s32, void *, s32, s32, s32 *);
s32 event_getPointerArg();
s32 func_80101FDC(void *, s32);
s32 func_80103110(void *, s32);

void chtnthut_break(u8 *arg0)
{
  s32 sp24;
  s32 temp_v0;
  temp_v0 = actorList_getFromMarker(event_getPointerArg());
  sp24 = temp_v0;
  _chexploder_setScaledCollisionRadius(temp_v0, 0x3C);
  _chexploder_setImpactSoundPreset(sp24, 4);
  _chexploder_setActivePieces(sp24, D_808002D8_chtnthut);
 do { func_800BABB8(0, arg0 + 4, sp24 + 0x18, *((s32 *) (((s8 *) arg0) + 0x38)), D_80800268_chtnthut); func_80101FDC(arg0, 2); } while (0);
  func_80103110(arg0, 1);
  flag_setValueTrue(FLAG_084_UNK);
}
