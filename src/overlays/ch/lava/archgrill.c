#include "common.h"
#include "gameflags.h"

typedef struct {
    u8 pad0[0x8];
    f32 unk8;
    u8 padC[0x20];
    f32 unk2C;
} Struct_lava_archgrill_arg0;

typedef struct {
    u8 unk0;
    u16 unk2;
    u8 unk4;
    u8 unk5;
    u8 unk6;
    u8 unk7;
    u8 unk8;
    u8 unk9;
} Struct_chlavaarchgrill_event;

void _capod_entrypoint_13(ActorMarker *, s32, s32, s32);
s32 flag_getMultipleValue(GameFlag, s32);
void _capod_entrypoint_14(void);
void flag_setMultipleValue(GameFlag startIndex, s32 set, s32 length);
s32 event_sendToActorsOfType(s32, s32, s32);
f32 ml_mapEaseInOut_f(f32, f32, f32, f32, f32);
s32 _subaddieaudioloop_update(Actor *, f32 *, u32, u32 *);
void _subaddieaudioquick_playSound(Actor *, f32 *, s32 *);
void func_80101FDC(void *, s32);
s32 timer_reachedZero(s32);

void chlavaarchgrill_setNextState(u8 *arg0, s32 arg1);

void chlavaarchgrill_update(Actor *actor);
void func_80105834(Actor *);
void func_80101870(Actor *, GraphicsBuffers *);
void chlavaarchgrill_init(Struct_lava_archgrill_arg0 *arg0);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chlavaarchgrill_eventHandler(Actor *actor, s32 arg1, s32 arg2);

Struct_chlavaarchgrill_event D_80800610_chlavaarchgrill[12] = {
    { 50, 11, 32, 7, 7, 30, 2, 0 },
    { 50, 11, 63, 7, 7, 30, 2, 0 },
    { 51, 11, 30, 7, 7, 28, 4, 2 },
    { 50, 99, 0, 1, 2, 32, 1, 0 },
    { 50, 100, 0, 4, 8, 63, 1, 0 },
    { 50, 97, 0, 4, 5, 63, 1, 0 },
    { 51, 97, 0, 1, 2, 0, 3, 1 },
    { 51, 97, 0, 1, 2, 30, 1, 2 },
    { 51, 98, 0, 4, 8, 64, 1, 2 },
    { 51, 93, 0, 4, 5, 64, 1, 2 },
    { 51, 11, 64, 7, 7, 28, 4, 2 },
    { 52, 93, 0, 1, 10, 0, 5, 3 },
};

u32 D_80800688_chlavaarchgrill[4] = { 0x00130507, 0x00180002, 0x000A008C, 0x00000000 };
s32 D_80800698_chlavaarchgrill[3] = { 0x001304C7, 0x00180002, 0x00000000 };

ActorData D_808006A4_chlavaarchgrill = {
    /*0x0*/ 0xAC,
    /*0x2*/ 0x288,
    /*0x4*/ 0x8D8,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chlavaarchgrill_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x800,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chlavaarchgrill_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2,
    /*0x40*/ chlavaarchgrill_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

void chlavaarchgrill_init(Struct_lava_archgrill_arg0 *arg0) {
    arg0->unk2C = (f32) arg0->unk8;
    flag_setMultipleValue(FLAG3_A1A_UNK, 0, 3);
    actor_setDrawListBit(arg0, 2);
}

s32 chlavaarchgrill_eventHandler(Actor *actor, s32 arg1, s32 arg2) {
    s32 value;
    s32 count;
    s32 result;
    s32 i;

    value = flag_getMultipleValue(FLAG3_A1A_UNK, 3);
    count = 12;
    for (i = 0; i < count; i++) {
        if (D_80800610_chlavaarchgrill[i].unk0 != actor->unk74_7) {
            continue;
        }
        if (D_80800610_chlavaarchgrill[i].unk2 != arg1) {
            continue;
        }
        if (D_80800610_chlavaarchgrill[i].unk5 == actor->unk70_10 && D_80800610_chlavaarchgrill[i].unk4 == arg2 && D_80800610_chlavaarchgrill[i].unk9 == value) {
            result = 1;
            func_80101FDC(actor, D_80800610_chlavaarchgrill[i].unk6);
            if (D_80800610_chlavaarchgrill[i].unk7) {
                if (D_80800610_chlavaarchgrill[i].unk4) {
                    _capod_entrypoint_14();
                    _capod_entrypoint_13(actor->marker, 0, D_80800610_chlavaarchgrill[i].unk7, 0x2010);
                    result = 4;
                } else {
                    _capod_entrypoint_13(actor->marker, 0, D_80800610_chlavaarchgrill[i].unk7, 0x10);
                }
            }
            switch (D_80800610_chlavaarchgrill[i].unk8) {
                case 1:
                    actor->actorDataf[0] = 0.75f;
                    break;
                case 2:
                    flag_setMultipleValue(FLAG3_A1A_UNK, 1, 3);
                    event_sendToActorsOfType(0x288, 0x61, 0);
                    break;
                case 3:
                    actor->actorDataf[0] = 0.75f;
                    flag_setMultipleValue(FLAG3_A1A_UNK, 2, 3);
                    break;
                case 4:
                    flag_setMultipleValue(FLAG3_A1A_UNK, 3, 3);
                    event_sendToActorsOfType(0x288, 0x5D, 0);
                    break;
                case 5:
                    actor->actorDataf[0] = 0.75f;
                    flag_setMultipleValue(FLAG3_A1A_UNK, 4, 3);
                    break;
            }
            return result;
        }
    }
    return 0;
}

void chlavaarchgrill_setNextState(u8 *arg0, s32 arg1)
{
  if (timer_reachedZero(arg0 + 0x18) != 0)
  {
    func_80101FDC(arg0, arg1);
    *((f32 *) (((s8 *) arg0) + 0x58)) = 2.0f;
  }
}

void chlavaarchgrill_update(Actor *actor) {
    switch (actor->unk70_10) {
        case 2:
            chlavaarchgrill_setNextState(actor, 3);
            break;
        case 3: {
            s32 done = timer_reachedZero(&actor->unk58);

            actor->position[1] = ml_mapEaseInOut_f(actor->unk58, 0.0f, 2.0f, actor->actorDataf[5] + 190.0f * actor->scale / 2, actor->actorDataf[5]);
            _subaddieaudioloop_update(actor, actor->position, 1, D_80800688_chlavaarchgrill);
            if (done) {
                func_80101FDC(actor, 4);
            }
            break;
        }
        case 5:
            chlavaarchgrill_setNextState(actor, 6);
            break;
        case 6: {
            s32 done = timer_reachedZero(&actor->unk58);

            actor->position[1] = ml_mapEaseInOut_f(actor->unk58, 0.0f, 2.0f, actor->actorDataf[5] + 190.0f * actor->scale, actor->actorDataf[5] + 190.0f * actor->scale / 2);
            _subaddieaudioloop_update(actor, actor->position, 1, D_80800688_chlavaarchgrill);
            if (done) {
                func_80101FDC(actor, 7);
                _subaddieaudioquick_playSound(actor, actor->position, D_80800698_chlavaarchgrill);
            }
            break;
        }
        case 8:
            chlavaarchgrill_setNextState(actor, 9);
            break;
        case 9: {
            s32 done = timer_reachedZero(&actor->unk58);

            actor->position[1] = ml_mapEaseInOut_f(actor->unk58, 2.0f, 0.0f, actor->actorDataf[5] + 190.0f * actor->scale / 2, actor->actorDataf[5]);
            _subaddieaudioloop_update(actor, actor->position, 1, D_80800688_chlavaarchgrill);
            if (done) {
                func_80101FDC(actor, 1);
                _subaddieaudioquick_playSound(actor, actor->position, D_80800698_chlavaarchgrill);
            }
            break;
        }
        case 10:
            if (timer_reachedZero(&actor->actorDataf[0])) {
                func_80101FDC(actor, 11);
                actor->unk58 = 4.0f;
            }
            break;
        case 11: {
            s32 done = timer_reachedZero(&actor->unk58);

            actor->position[1] = ml_mapEaseInOut_f(actor->unk58, 0.0f, 4.0f, actor->actorDataf[5] + 190.0f * actor->scale, actor->actorDataf[5]);
            _subaddieaudioloop_update(actor, actor->position, 1, D_80800688_chlavaarchgrill);
            if (done) {
                func_80101FDC(actor, 12);
            }
            break;
        }
    }
}

ActorData* chlavaarchgrill_getActorData()
{
    return &D_808006A4_chlavaarchgrill;
}
